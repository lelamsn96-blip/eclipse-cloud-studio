#include "EclipseCharacter.h"

#include "Camera/CameraComponent.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"

AEclipseCharacter::AEclipseCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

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

void AEclipseCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (DodgeCooldownRemaining > 0.0f)
    {
        DodgeCooldownRemaining = FMath::Max(0.0f, DodgeCooldownRemaining - DeltaSeconds);
    }

    if (DodgeCooldownRemaining <= 0.0f && CurrentStamina < MaxStamina)
    {
        CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + StaminaRegenerationPerSecond * DeltaSeconds);
    }

    UpdateLockOn(DeltaSeconds);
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

void AEclipseCharacter::Turn(float Value)
{
    if (!LockedTarget.IsValid())
    {
        AddControllerYawInput(Value);
    }
}

void AEclipseCharacter::LookUp(float Value)
{
    if (!LockedTarget.IsValid())
    {
        AddControllerPitchInput(Value);
    }
}

void AEclipseCharacter::Dodge()
{
    if (CurrentStamina < DodgeStaminaCost || DodgeCooldownRemaining > 0.0f || !GetCharacterMovement())
    {
        return;
    }

    FVector DodgeDirection = GetLastMovementInputVector().GetSafeNormal();
    if (DodgeDirection.IsNearlyZero() && Controller)
    {
        DodgeDirection = FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::X);
    }

    CurrentStamina -= DodgeStaminaCost;
    DodgeCooldownRemaining = 0.65f;
    LaunchCharacter(DodgeDirection * DodgeStrength + FVector(0.0f, 0.0f, 90.0f), true, false);
}

void AEclipseCharacter::ToggleLockOn()
{
    if (LockedTarget.IsValid())
    {
        LockedTarget.Reset();
        return;
    }

    AActor* BestTarget = nullptr;
    float BestDistanceSquared = FMath::Square(LockOnRange);

    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        AActor* Candidate = *It;
        if (!Candidate || Candidate == this || !Candidate->ActorHasTag(FName("Enemy")))
        {
            continue;
        }

        const float DistanceSquared = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
        if (DistanceSquared < BestDistanceSquared)
        {
            BestDistanceSquared = DistanceSquared;
            BestTarget = Candidate;
        }
    }

    LockedTarget = BestTarget;
}

void AEclipseCharacter::UpdateLockOn(float DeltaSeconds)
{
    AActor* Target = LockedTarget.Get();
    if (!IsValid(Target) || FVector::DistSquared(GetActorLocation(), Target->GetActorLocation()) > FMath::Square(LockOnRange * 1.25f))
    {
        LockedTarget.Reset();
        return;
    }

    if (Controller)
    {
        const FVector AimPoint = Target->GetActorLocation() + FVector(0.0f, 0.0f, 70.0f);
        const FRotator DesiredRotation = (AimPoint - GetPawnViewLocation()).Rotation();
        const FRotator SmoothedRotation = FMath::RInterpTo(Controller->GetControlRotation(), DesiredRotation, DeltaSeconds, 8.0f);
        Controller->SetControlRotation(SmoothedRotation);
    }
}
