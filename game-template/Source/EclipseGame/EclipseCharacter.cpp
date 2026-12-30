#include "EclipseCharacter.h"

#include "Camera/CameraComponent.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "TimerManager.h"

AEclipseCharacter::AEclipseCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    CheckpointTransform = FTransform::Identity;
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 68.0f));
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 520.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = 420.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;
}

void AEclipseCharacter::BeginPlay()
{
    Super::BeginPlay();
    CheckpointTransform = GetActorTransform();
    bHasCheckpoint = true;
}

void AEclipseCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    DodgeCooldownRemaining = FMath::Max(0.0f, DodgeCooldownRemaining - DeltaSeconds);
    AttackCooldownRemaining = FMath::Max(0.0f, AttackCooldownRemaining - DeltaSeconds);
    if (DodgeCooldownRemaining <= 0.0f && CurrentStamina < MaxStamina)
        CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + StaminaRegenerationPerSecond * DeltaSeconds);
    UpdateLockOn(DeltaSeconds);
}

float AEclipseCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = FMath::Clamp(DamageAmount, 0.0f, CurrentHealth);
    CurrentHealth -= AppliedDamage;
    if (CurrentHealth <= 0.0f)
    {
        CurrentHealth = 0.0f;
        if (!bIsDead)
        {
            bIsDead = true;
            DisableInput(Cast<APlayerController>(GetController()));
            GetCharacterMovement()->DisableMovement();
            GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &AEclipseCharacter::RespawnAtCheckpoint, 2.5f, false);
        }
    }
    return AppliedDamage;
}

void AEclipseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AEclipseCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AEclipseCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AEclipseCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AEclipseCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Dodge"), IE_Pressed, this, &AEclipseCharacter::Dodge);
    PlayerInputComponent->BindAction(TEXT("LockOn"), IE_Pressed, this, &AEclipseCharacter::ToggleLockOn);
    PlayerInputComponent->BindAction(TEXT("Attack"), IE_Pressed, this, &AEclipseCharacter::RequestAttack);
}

void AEclipseCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}
void AEclipseCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}
void AEclipseCharacter::Turn(float Value) { if (!LockedTarget.IsValid()) AddControllerYawInput(Value); }
void AEclipseCharacter::LookUp(float Value) { if (!LockedTarget.IsValid()) AddControllerPitchInput(Value); }

void AEclipseCharacter::Dodge()
{
    if (CurrentStamina < DodgeStaminaCost || DodgeCooldownRemaining > 0.0f || !GetCharacterMovement() || CurrentHealth <= 0.0f) return;
    FVector DodgeDirection = GetLastMovementInputVector().GetSafeNormal();
    if (DodgeDirection.IsNearlyZero() && Controller)
        DodgeDirection = FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::X);
    CurrentStamina -= DodgeStaminaCost;
    DodgeCooldownRemaining = 0.65f;
    LaunchCharacter(DodgeDirection * DodgeStrength + FVector(0.0f, 0.0f, 90.0f), true, false);
}

void AEclipseCharacter::ToggleLockOn()
{
    if (LockedTarget.IsValid()) { LockedTarget.Reset(); return; }
    AActor* BestTarget = nullptr;
    float BestDistanceSquared = FMath::Square(LockOnRange);
    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        AActor* Candidate = *It;
        if (!Candidate || Candidate == this || !Candidate->ActorHasTag(FName("Enemy"))) continue;
        const float DistanceSquared = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
        if (DistanceSquared < BestDistanceSquared) { BestDistanceSquared = DistanceSquared; BestTarget = Candidate; }
    }
    LockedTarget = BestTarget;
}

void AEclipseCharacter::UpdateLockOn(float DeltaSeconds)
{
    AActor* Target = LockedTarget.Get();
    if (!IsValid(Target) || FVector::DistSquared(GetActorLocation(), Target->GetActorLocation()) > FMath::Square(LockOnRange * 1.25f))
    { LockedTarget.Reset(); return; }
    if (Controller)
    {
        const FVector AimPoint = Target->GetActorLocation() + FVector(0.0f, 0.0f, 70.0f);
        const FRotator DesiredRotation = (AimPoint - GetPawnViewLocation()).Rotation();
        Controller->SetControlRotation(FMath::RInterpTo(Controller->GetControlRotation(), DesiredRotation, DeltaSeconds, 8.0f));
    }
}

void AEclipseCharacter::RequestAttack()
{
    ExecuteMeleeAttack(AttackDamage, AttackStaminaCost, AttackCooldown, AttackRange);
}

void AEclipseCharacter::RequestHeavyAttack()
{
    ExecuteMeleeAttack(55.0f, 34.0f, 1.05f, 225.0f);
}

void AEclipseCharacter::ExecuteMeleeAttack(float Damage, float StaminaCost, float Cooldown, float Radius)
{
    if (CurrentHealth <= 0.0f || AttackCooldownRemaining > 0.0f || CurrentStamina < StaminaCost) return;
    CurrentStamina -= StaminaCost;
    AttackCooldownRemaining = Cooldown;

    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    const FVector Forward = LockedTarget.IsValid()
        ? (LockedTarget->GetActorLocation() - Start).GetSafeNormal()
        : GetActorForwardVector();
    const FVector Center = Start + Forward * (Radius * 0.55f);
    FCollisionObjectQueryParams ObjectQuery;
    ObjectQuery.AddObjectTypesToQuery(ECC_Pawn);
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(EclipseMeleeAttack), false, this);
    TArray<FOverlapResult> Hits;
    GetWorld()->OverlapMultiByObjectType(Hits, Center, FQuat::Identity, ObjectQuery, FCollisionShape::MakeSphere(Radius * 0.55f), QueryParams);

    AActor* BestEnemy = nullptr;
    float BestDistance = TNumericLimits<float>::Max();
    for (const FOverlapResult& Hit : Hits)
    {
        AActor* Candidate = Hit.GetActor();
        if (!Candidate || !Candidate->ActorHasTag(FName("Enemy"))) continue;
        const float Distance = FVector::DistSquared(Start, Candidate->GetActorLocation());
        if (Distance < BestDistance) { BestDistance = Distance; BestEnemy = Candidate; }
    }
    if (BestEnemy)
        UGameplayStatics::ApplyDamage(BestEnemy, Damage, GetController(), this, UDamageType::StaticClass());
}

void AEclipseCharacter::SetCheckpointTransform(const FTransform& NewCheckpoint)
{
    CheckpointTransform = NewCheckpoint;
    bHasCheckpoint = true;
}

void AEclipseCharacter::RespawnAtCheckpoint()
{
    const FTransform Destination = bHasCheckpoint ? CheckpointTransform : GetActorTransform();
    SetActorLocationAndRotation(Destination.GetLocation(), Destination.Rotator(), false, nullptr, ETeleportType::TeleportPhysics);
    CurrentHealth = MaxHealth;
    CurrentStamina = MaxStamina;
    DodgeCooldownRemaining = 0.0f;
    AttackCooldownRemaining = 0.0f;
    LockedTarget.Reset();
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    GetCharacterMovement()->StopMovementImmediately();
    bIsDead = false;
    EnableInput(Cast<APlayerController>(GetController()));
}
