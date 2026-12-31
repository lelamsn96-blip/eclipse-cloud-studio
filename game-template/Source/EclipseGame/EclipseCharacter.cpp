#include "EclipseCharacter.h"
#include "EclipseLocalizationLibrary.h"
#include "EclipseSaveGame.h"
#include "EclipseCheckpoint.h"

#include "Camera/CameraComponent.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Perception/AISense_Hearing.h"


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

    // Temporary readable third-person placeholder until authored character assets are added.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    const auto AddVisualPart = [this](const FName Name, UStaticMesh* Mesh, const FVector& Location, const FVector& Scale)
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Part->SetupAttachment(GetRootComponent());
        Part->SetStaticMesh(Mesh);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCastShadow(true);
    };
    if (CubeAsset.Succeeded())
    {
        AddVisualPart(TEXT("PlaceholderTorso"), CubeAsset.Object, FVector(0, 0, 8), FVector(0.34f, 0.24f, 0.48f));
        AddVisualPart(TEXT("PlaceholderLeftArm"), CubeAsset.Object, FVector(0, -38, 4), FVector(0.16f, 0.15f, 0.42f));
        AddVisualPart(TEXT("PlaceholderRightArm"), CubeAsset.Object, FVector(0, 38, 4), FVector(0.16f, 0.15f, 0.42f));
        AddVisualPart(TEXT("PlaceholderLeftLeg"), CubeAsset.Object, FVector(0, -17, -52), FVector(0.17f, 0.17f, 0.42f));
        AddVisualPart(TEXT("PlaceholderRightLeg"), CubeAsset.Object, FVector(0, 17, -52), FVector(0.17f, 0.17f, 0.42f));
    }
    if (SphereAsset.Succeeded())
        AddVisualPart(TEXT("PlaceholderHead"), SphereAsset.Object, FVector(0, 0, 62), FVector(0.22f, 0.22f, 0.25f));
}

void AEclipseCharacter::BeginPlay()
{
    Super::BeginPlay();
    CheckpointTransform = GetActorTransform();
    bHasCheckpoint = true;

    FEclipseItem StarterBlade;
    StarterBlade.ItemId = TEXT("ashen_blade");
    StarterBlade.DisplayName = FText::FromString(TEXT("Ashen Straightblade"));
    StarterBlade.Description = FText::FromString(TEXT("A balanced blade recovered from a forgotten watch post."));
    StarterBlade.Category = TEXT("Weapon");
    StarterBlade.WeaponClass = EEclipseWeaponClass::StraightSword;
    StarterBlade.AttackBonus = 7;
    StarterBlade.Rarity = EEclipseItemRarity::Uncommon;
    StarterBlade.Weight = 3.5f;
    AddInventoryItem(StarterBlade);

    FEclipseItem WandererMail;
    WandererMail.ItemId = TEXT("wanderer_mail");
    WandererMail.DisplayName = FText::FromString(TEXT("Wanderer's Mail"));
    WandererMail.Description = FText::FromString(TEXT("Worn armor offering modest protection."));
    WandererMail.Category = TEXT("Armor");
    WandererMail.DefenseBonus = 5;
    WandererMail.Rarity = EEclipseItemRarity::Common;
    WandererMail.Weight = 8.0f;
    AddInventoryItem(WandererMail);

    FEclipseItem EmberSigil;
    EmberSigil.ItemId = TEXT("ember_sigil");
    EmberSigil.DisplayName = FText::FromString(TEXT("Ember Sigil"));
    EmberSigil.Description = FText::FromString(TEXT("A relic that carries a trace of old heat."));
    EmberSigil.Category = TEXT("Relic");
    EmberSigil.AttackBonus = 3;
    EmberSigil.Rarity = EEclipseItemRarity::Rare;
    EmberSigil.Weight = 0.2f;
    AddInventoryItem(EmberSigil);

    FEclipseItem HealingFlask;
    HealingFlask.ItemId = TEXT("ashen_flask");
    HealingFlask.DisplayName = FText::FromString(TEXT("Ashen Flask"));
    HealingFlask.Description = FText::FromString(TEXT("A modest restorative draught."));
    HealingFlask.Category = TEXT("Consumable");
    HealingFlask.Quantity = 3;
    HealingFlask.HealAmount = 45.0f;
    HealingFlask.Weight = 0.4f;
    AddInventoryItem(HealingFlask);
    EquipInventoryItem(TEXT("ashen_blade"));
    EquipInventoryItem(TEXT("wanderer_mail"));
    EquipInventoryItem(TEXT("ember_sigil"));
    LoadProgress();
}

void AEclipseCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    DodgeCooldownRemaining = FMath::Max(0.0f, DodgeCooldownRemaining - DeltaSeconds);
    AttackCooldownRemaining = FMath::Max(0.0f, AttackCooldownRemaining - DeltaSeconds);
    ParryCooldownRemaining = FMath::Max(0.0f, ParryCooldownRemaining - DeltaSeconds);
    if (bIsGuarding)
    {
        GuardHoldSeconds += DeltaSeconds;
        CurrentStamina = FMath::Max(0.0f, CurrentStamina - GuardStaminaPerSecond * DeltaSeconds);
        if (CurrentStamina <= 0.0f) { bIsGuarding = false; GuardHoldSeconds = 0.0f; }
    }
    else GuardHoldSeconds = 0.0f;
    if (!bIsGuarding && !bIsHeavyCharging && DodgeCooldownRemaining <= 0.0f && CurrentStamina < MaxStamina)
        CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + StaminaRegenerationPerSecond * DeltaSeconds);
    if (MovementSlowRemaining > 0.0f)
    {
        MovementSlowRemaining = FMath::Max(0.0f, MovementSlowRemaining - DeltaSeconds);
        if (MovementSlowRemaining <= 0.0f) ClearMovementSlow();
    }
    const float CarryRatio = GetInventoryWeight() / 30.0f;
    const float MovementScale = CarryRatio > 1.0f ? 0.65f : (CarryRatio > 0.70f ? 0.85f : 1.0f);
    GetCharacterMovement()->MaxWalkSpeed = 420.0f * MovementScale * MovementSlowMultiplier;
    UpdateLockOn(DeltaSeconds);
}

float AEclipseCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (bDodgeIFramesActive) return 0.0f;
    if (bParryWindowActive && DamageCauser && DamageCauser->ActorHasTag(FName("Enemy")))
    {
        bParryWindowActive = false;
        GetWorldTimerManager().ClearTimer(ParryWindowTimerHandle);
        if (AEclipseEnemyBase* Attacker = Cast<AEclipseEnemyBase>(DamageCauser))
            Attacker->ApplyPoiseDamage(65.0f);
        return 0.0f;
    }
    float GuardedDamage = DamageAmount;
    const bool bAttackFromFront = DamageCauser &&
        FVector::DotProduct(GetActorForwardVector(), (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal()) > 0.15f;
    if (bIsGuarding && bAttackFromFront && DamageAmount > 0.0f)
    {
        const float GuardCost = FMath::Max(1.0f, DamageAmount * 0.55f);
        if (CurrentStamina >= GuardCost)
        {
            CurrentStamina -= GuardCost;
            GuardedDamage *= (1.0f - GuardDamageReduction);
        }
        else
        {
            bIsGuarding = false;
            GuardedDamage *= 1.15f;
        }
    }
    const float MitigatedDamage = GuardedDamage > 0.0f ? FMath::Max(1.0f, GuardedDamage - static_cast<float>(GetEquippedDefenseBonus())) : 0.0f;
    const float AppliedDamage = FMath::Clamp(MitigatedDamage, 0.0f, CurrentHealth);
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
    if (AppliedDamage > 0.0f) SaveProgress();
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
void AEclipseCharacter::Turn(float Value)
{
    if (!LockedTarget.IsValid())
        AddControllerYawInput(Value * UEclipseLocalizationLibrary::GetLookSensitivity());
}

void AEclipseCharacter::LookUp(float Value)
{
    if (!LockedTarget.IsValid())
        AddControllerPitchInput(Value * UEclipseLocalizationLibrary::GetLookSensitivity());
}

void AEclipseCharacter::Dodge()
{
    if (CurrentStamina < DodgeStaminaCost || DodgeCooldownRemaining > 0.0f || !GetCharacterMovement() || CurrentHealth <= 0.0f) return;
    FVector DodgeDirection = GetLastMovementInputVector().GetSafeNormal();
    if (DodgeDirection.IsNearlyZero() && Controller)
        DodgeDirection = FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::X);
    CurrentStamina -= DodgeStaminaCost;
    DodgeCooldownRemaining = 0.65f;
    bDodgeIFramesActive = true;
    GetWorldTimerManager().SetTimer(DodgeIFrameTimerHandle, this, &AEclipseCharacter::EndDodgeIFrames, 0.32f, false);
    bIsGuarding = false;
    const float CarryRatio = GetInventoryWeight() / 30.0f;
    const float DodgeScale = CarryRatio > 1.0f ? 0.72f : (CarryRatio > 0.70f ? 0.88f : 1.0f);
    LaunchCharacter(DodgeDirection * DodgeStrength * DodgeScale + FVector(0.0f, 0.0f, 90.0f), true, false);
    UAISense_Hearing::ReportNoiseEvent(GetWorld(), GetActorLocation(), 1.0f, this, 2200.0f, FName(TEXT("PlayerDodge")));
}

void AEclipseCharacter::EndDodgeIFrames() { bDodgeIFramesActive = false; }

void AEclipseCharacter::ToggleGuard()
{
    if (CurrentHealth <= 0.0f || bIsDead || bAttackInProgress || bIsHeavyCharging) return;
    bIsGuarding = !bIsGuarding;
    GuardHoldSeconds = 0.0f;
    if (bIsGuarding) bParryWindowActive = false;
}

void AEclipseCharacter::BeginHeavyCharge()
{
    if (CurrentHealth <= 0.0f || bIsDead || bAttackInProgress || bIsGuarding || bIsHeavyCharging) return;
    bIsHeavyCharging = true;
    HeavyChargeStartTime = GetWorld()->GetTimeSeconds();
}

void AEclipseCharacter::ReleaseHeavyCharge()
{
    if (!bIsHeavyCharging) return;
    const float HeldSeconds = GetWorld()->GetTimeSeconds() - HeavyChargeStartTime;
    const float ChargeRatio = FMath::Clamp(HeldSeconds / 1.25f, 0.0f, 1.0f);
    bIsHeavyCharging = false;
    StartWeaponAttack(true, 0, ChargeRatio);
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

void AEclipseCharacter::TriggerParry()
{
    if (CurrentHealth <= 0.0f || bIsDead || bAttackInProgress || ParryCooldownRemaining > 0.0f) return;
    bParryWindowActive = true;
    ParryCooldownRemaining = 0.85f;
    GetWorldTimerManager().SetTimer(ParryWindowTimerHandle, this, &AEclipseCharacter::EndParryWindow, 0.22f, false);
}

void AEclipseCharacter::EndParryWindow()
{
    bParryWindowActive = false;
}

void AEclipseCharacter::ApplyMovementSlow(float SpeedMultiplier, float DurationSeconds)
{
    if (CurrentHealth <= 0.0f || bIsDead || DurationSeconds <= 0.0f) return;
    MovementSlowMultiplier = FMath::Min(MovementSlowMultiplier, FMath::Clamp(SpeedMultiplier, 0.35f, 1.0f));
    MovementSlowRemaining = FMath::Max(MovementSlowRemaining, FMath::Clamp(DurationSeconds, 0.1f, 6.0f));
    OnMovementSlowChanged(true, MovementSlowRemaining);
}

void AEclipseCharacter::ClearMovementSlow()
{
    const bool bWasSlowed = MovementSlowRemaining > 0.0f;
    MovementSlowMultiplier = 1.0f;
    MovementSlowRemaining = 0.0f;
    if (bWasSlowed) OnMovementSlowChanged(false, 0.0f);
}

void AEclipseCharacter::RequestAttack()
{
    if (bAttackInProgress)
    {
        if (bComboInputOpen) bBufferedComboInput = true;
        return;
    }
    StartWeaponAttack(false, 0);
}

void AEclipseCharacter::RequestHeavyAttack()
{
    if (bAttackInProgress) return;
    StartWeaponAttack(true, 0);
}

void AEclipseCharacter::StartWeaponAttack(bool bHeavyAttack, int32 ComboStep, float ChargeRatio)
{
    if (CurrentHealth <= 0.0f || bIsDead) return;
    const FEclipseItem* Weapon = FindInventoryItem(EquippedWeaponId);
    const EEclipseWeaponClass WeaponClass = Weapon ? Weapon->WeaponClass : EEclipseWeaponClass::StraightSword;
    float Damage = bHeavyAttack ? 55.0f * (1.0f + 0.65f * ChargeRatio) : AttackDamage;
    float Stamina = bHeavyAttack ? 34.0f * (1.0f + 0.30f * ChargeRatio) : AttackStaminaCost;
    float Startup = bHeavyAttack ? 0.48f : 0.20f;
    float Recovery = bHeavyAttack ? 0.72f : 0.38f;
    float Radius = bHeavyAttack ? 225.0f : AttackRange;
    float DamageScale = 1.0f;
    float StaminaScale = 1.0f;
    float SpeedScale = 1.0f;
    float ReachScale = 1.0f;
    switch (WeaponClass)
    {
    case EEclipseWeaponClass::Dagger: DamageScale=0.72f; StaminaScale=0.55f; SpeedScale=0.62f; ReachScale=0.72f; Startup=0.10f; Recovery=0.22f; break;
    case EEclipseWeaponClass::Greatsword: DamageScale=1.55f; StaminaScale=1.65f; SpeedScale=1.45f; ReachScale=1.25f; Startup=0.42f; Recovery=0.68f; break;
    case EEclipseWeaponClass::Spear: DamageScale=0.90f; StaminaScale=1.10f; SpeedScale=1.10f; ReachScale=1.65f; Startup=0.28f; Recovery=0.44f; break;
    case EEclipseWeaponClass::Axe: DamageScale=1.25f; StaminaScale=1.35f; SpeedScale=1.20f; Startup=0.34f; Recovery=0.54f; break;
    case EEclipseWeaponClass::Hammer: DamageScale=1.45f; StaminaScale=1.60f; SpeedScale=1.35f; Startup=0.50f; Recovery=0.76f; break;
    case EEclipseWeaponClass::CurvedSword: DamageScale=0.90f; StaminaScale=0.80f; SpeedScale=0.75f; Startup=0.14f; Recovery=0.26f; break;
    default: break;
    }
    if (Weapon) StaminaScale *= FMath::Max(0.1f, Weapon->StaminaCostMultiplier);
    if (!bHeavyAttack && ComboStep > 0)
    {
        Damage *= (ComboStep == 1 ? 1.08f : 1.18f);
        Startup *= 0.90f;
        Recovery *= 0.90f;
    }
    Stamina *= StaminaScale;
    if (CurrentStamina < Stamina) return;
    CurrentStamina -= Stamina;
    PendingAttackDamage = (Damage + static_cast<float>(GetEquippedAttackBonus())) * DamageScale;
    PendingAttackRadius = Radius * ReachScale;
    PendingPoiseDamage = bHeavyAttack ? 42.0f * (1.0f + 0.75f * ChargeRatio) : 18.0f;
    if (WeaponClass == EEclipseWeaponClass::Hammer) PendingPoiseDamage *= 1.65f;
    else if (WeaponClass == EEclipseWeaponClass::Greatsword) PendingPoiseDamage *= 1.35f;
    else if (WeaponClass == EEclipseWeaponClass::Dagger) PendingPoiseDamage *= 0.55f;
    PendingAttackStartup = Startup * SpeedScale * (bHeavyAttack ? (1.0f + 0.35f * ChargeRatio) : 1.0f);
    PendingAttackRecovery = Recovery * SpeedScale;
    bAttackInProgress = true;
    ++CombatActionSerial;
    UAISense_Hearing::ReportNoiseEvent(GetWorld(), GetActorLocation(), bHeavyAttack ? 1.0f : 0.65f, this, bHeavyAttack ? 2600.0f : 1500.0f, FName(TEXT("PlayerWeaponAttack")));
    bAttackStartupActive = true;
    bCurrentAttackHeavy = bHeavyAttack;
    CurrentComboStep = ComboStep;
    bComboInputOpen = false;
    bBufferedComboInput = false;
    GetWorldTimerManager().SetTimer(AttackHitTimerHandle, this, &AEclipseCharacter::ResolveWeaponAttack, PendingAttackStartup, false);
    const float RecoveryStart = PendingAttackStartup + PendingAttackRecovery;
    GetWorldTimerManager().SetTimer(AttackRecoveryTimerHandle, this, &AEclipseCharacter::FinishWeaponAttack, RecoveryStart, false);
    if (!bHeavyAttack)
        GetWorldTimerManager().SetTimer(ComboWindowTimerHandle, this, &AEclipseCharacter::OpenComboInputWindow, PendingAttackStartup + PendingAttackRecovery * 0.45f, false);
}

void AEclipseCharacter::OpenComboInputWindow()
{
    if (bAttackInProgress && !bCurrentAttackHeavy) bComboInputOpen = true;
}

void AEclipseCharacter::ResolveWeaponAttack()
{
    if (!bAttackInProgress || CurrentHealth <= 0.0f) return;
    bAttackStartupActive = false;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    const FVector Forward = LockedTarget.IsValid() ? (LockedTarget->GetActorLocation() - Start).GetSafeNormal() : GetActorForwardVector();
    const FVector Center = Start + Forward * (PendingAttackRadius * 0.55f);
    FCollisionObjectQueryParams ObjectQuery;
    ObjectQuery.AddObjectTypesToQuery(ECC_Pawn);
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(EclipseMeleeAttack), false, this);
    TArray<FOverlapResult> Hits;
    GetWorld()->OverlapMultiByObjectType(Hits, Center, FQuat::Identity, ObjectQuery, FCollisionShape::MakeSphere(PendingAttackRadius * 0.55f), QueryParams);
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
    {
        UGameplayStatics::ApplyDamage(BestEnemy, PendingAttackDamage, GetController(), this, UDamageType::StaticClass());
        if (AEclipseEnemyBase* Enemy = Cast<AEclipseEnemyBase>(BestEnemy))
            Enemy->ApplyPoiseDamage(PendingPoiseDamage);
    }
}

void AEclipseCharacter::FinishWeaponAttack()
{
    if (!bAttackInProgress) return;
    const bool bContinueCombo = bBufferedComboInput && !bCurrentAttackHeavy && CurrentComboStep < 2;
    const int32 NextComboStep = CurrentComboStep + 1;
    bAttackInProgress = false;
    bAttackStartupActive = false;
    bComboInputOpen = false;
    bBufferedComboInput = false;
    GetWorldTimerManager().ClearTimer(ComboWindowTimerHandle);
    if (bContinueCombo) StartWeaponAttack(false, NextComboStep);
}

void AEclipseCharacter::SetCheckpointTransform(const FTransform& NewCheckpoint)
{
    CheckpointTransform = NewCheckpoint;
    bHasCheckpoint = true;
    SaveProgress();
}

void AEclipseCharacter::RestAtCheckpoint(const FTransform& NewCheckpoint)
{
    if (bIsDead || !GetWorld()) return;

    SetCheckpointTransform(NewCheckpoint);
    CurrentHealth = MaxHealth;
    CurrentStamina = MaxStamina;
    DodgeCooldownRemaining = 0.0f;
    AttackCooldownRemaining = 0.0f;
    ParryCooldownRemaining = 0.0f;
    bIsGuarding = false;
    bIsHeavyCharging = false;
    bParryWindowActive = false;
    bDodgeIFramesActive = false;

    SaveProgress();
}

void AEclipseCharacter::RespawnAtCheckpoint()
{
    ClearMovementSlow();
    const FTransform Destination = bHasCheckpoint ? CheckpointTransform : GetActorTransform();
    SetActorLocationAndRotation(Destination.GetLocation(), Destination.Rotator(), false, nullptr, ETeleportType::TeleportPhysics);
    if (GetWorld())
    {
        AEclipseCheckpoint* BestCheckpoint = nullptr;
        float BestDistance = TNumericLimits<float>::Max();
        for (TActorIterator<AEclipseCheckpoint> It(GetWorld()); It; ++It)
        {
            const float Distance = FVector::DistSquared(It->GetActorLocation(), Destination.GetLocation());
            if (Distance < BestDistance)
            {
                BestDistance = Distance;
                BestCheckpoint = *It;
            }
        }
        if (BestCheckpoint && BestDistance <= FMath::Square(500.0f))
            BestCheckpoint->RestoreCheckpointEnemies();
    }
    CurrentHealth = MaxHealth;
    CurrentStamina = MaxStamina;
    DodgeCooldownRemaining = 0.0f;
    AttackCooldownRemaining = 0.0f;
    bParryWindowActive = false;
    bDodgeIFramesActive = false;
    bIsGuarding = false;
    bIsHeavyCharging = false;
    GetWorldTimerManager().ClearTimer(DodgeIFrameTimerHandle);
    ParryCooldownRemaining = 0.0f;
    bAttackInProgress = false;
    bComboInputOpen = false;
    bBufferedComboInput = false;
    GetWorldTimerManager().ClearTimer(AttackHitTimerHandle);
    GetWorldTimerManager().ClearTimer(AttackRecoveryTimerHandle);
    GetWorldTimerManager().ClearTimer(ComboWindowTimerHandle);
    GetWorldTimerManager().ClearTimer(ParryWindowTimerHandle);
    LockedTarget.Reset();
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    GetCharacterMovement()->StopMovementImmediately();
    bIsDead = false;
    EnableInput(Cast<APlayerController>(GetController()));
    SaveProgress();
}


const FEclipseItem* AEclipseCharacter::FindInventoryItem(FName ItemId) const
{
    return Inventory.FindByPredicate([ItemId](const FEclipseItem& Item) { return Item.ItemId == ItemId; });
}

bool AEclipseCharacter::AddInventoryItem(const FEclipseItem& Item)
{
    if (Item.ItemId.IsNone() || Item.Quantity <= 0) return false;
    if (FEclipseItem* Existing = Inventory.FindByPredicate([&Item](const FEclipseItem& Entry) { return Entry.ItemId == Item.ItemId; }))
    {
        Existing->Quantity += Item.Quantity;
        SaveProgress();
        return true;
    }
    Inventory.Add(Item);
    SaveProgress();
    return true;
}

bool AEclipseCharacter::RemoveInventoryItem(FName ItemId, int32 Quantity)
{
    if (ItemId.IsNone() || Quantity <= 0) return false;
    if (ItemId == EquippedWeaponId || ItemId == EquippedArmorId || ItemId == EquippedRelicId) return false;
    FEclipseItem* Item = Inventory.FindByPredicate([ItemId](const FEclipseItem& Entry) { return Entry.ItemId == ItemId; });
    if (!Item || Item->Quantity < Quantity) return false;
    Item->Quantity -= Quantity;
    if (Item->Quantity == 0)
        Inventory.RemoveAll([ItemId](const FEclipseItem& Entry) { return Entry.ItemId == ItemId; });
    SaveProgress();
    return true;
}

int32 AEclipseCharacter::GetWeaponUpgradeLevel(FName ItemId) const
{
    const FEclipseItem* Weapon = FindInventoryItem(ItemId);
    return Weapon && Weapon->Category == TEXT("Weapon") ? Weapon->UpgradeLevel : INDEX_NONE;
}

bool AEclipseCharacter::UpgradeWeapon(FName ItemId, int32 EchoesCost, FName MaterialItemId, int32 MaterialCost, EEclipseWeaponPath Path)
{
    if (ItemId.IsNone() || MaterialItemId.IsNone() || ItemId == MaterialItemId ||
        EchoesCost < 0 || MaterialCost <= 0 || Echoes < EchoesCost ||
        (Path != EEclipseWeaponPath::Standard && Path != EEclipseWeaponPath::Heavy &&
         Path != EEclipseWeaponPath::Keen && Path != EEclipseWeaponPath::Fire &&
         Path != EEclipseWeaponPath::Arcane && Path != EEclipseWeaponPath::Lightning))
        return false;

    FEclipseItem* Weapon = Inventory.FindByPredicate([ItemId](const FEclipseItem& Entry) { return Entry.ItemId == ItemId; });
    FEclipseItem* Material = Inventory.FindByPredicate([MaterialItemId](const FEclipseItem& Entry) { return Entry.ItemId == MaterialItemId; });
    if (!Weapon || Weapon->Category != TEXT("Weapon") || Weapon->UpgradeLevel >= 10 ||
        !Material || Material->Quantity < MaterialCost)
        return false;

    if (Weapon->WeaponPath != EEclipseWeaponPath::Unset && Weapon->WeaponPath != Path)
        return false;

    // Validate everything before mutating either balance, so a failed upgrade costs nothing.
    Echoes -= EchoesCost;
    Material->Quantity -= MaterialCost;
    if (Material->Quantity <= 0)
        Inventory.RemoveAll([MaterialItemId](const FEclipseItem& Entry) { return Entry.ItemId == MaterialItemId; });

    // Reacquire the weapon after a possible array removal.
    Weapon = Inventory.FindByPredicate([ItemId](const FEclipseItem& Entry) { return Entry.ItemId == ItemId; });
    if (!Weapon) return false;
    ++Weapon->UpgradeLevel;
    Weapon->WeaponPath = Path;
    switch (Path)
    {
    case EEclipseWeaponPath::Standard:
        Weapon->AttackBonus += 3;
        break;
    case EEclipseWeaponPath::Heavy:
        Weapon->AttackBonus += 5;
        Weapon->StaminaCostMultiplier = 1.0f + 0.08f * Weapon->UpgradeLevel;
        break;
    case EEclipseWeaponPath::Keen:
        Weapon->AttackBonus += 4;
        break;
    case EEclipseWeaponPath::Fire:
        Weapon->AttackBonus += 2;
        Weapon->FireDamageBonus += 4;
        break;
    case EEclipseWeaponPath::Arcane:
        Weapon->AttackBonus += 2;
        Weapon->ArcaneDamageBonus += 4;
        break;
    case EEclipseWeaponPath::Lightning:
        Weapon->AttackBonus += 2;
        Weapon->LightningDamageBonus += 4;
        break;
    default:
        return false;
    }
    SaveProgress();
    return true;
}

bool AEclipseCharacter::EquipInventoryItem(FName ItemId)
{
    const FEclipseItem* Item = FindInventoryItem(ItemId);
    if (!Item) return false;
    if (Item->Category == TEXT("Weapon")) EquippedWeaponId = ItemId;
    else if (Item->Category == TEXT("Armor")) EquippedArmorId = ItemId;
    else if (Item->Category == TEXT("Relic")) EquippedRelicId = ItemId;
    else return false;
    SaveProgress();
    return true;
}

int32 AEclipseCharacter::GetEquippedDefenseBonus() const
{
    if (const FEclipseItem* Item = FindInventoryItem(EquippedArmorId)) return Item->DefenseBonus;
    return 0;
}

float AEclipseCharacter::GetInventoryWeight() const
{
    float Total = 0.0f;
    for (const FEclipseItem& Item : Inventory) Total += Item.Weight * static_cast<float>(Item.Quantity);
    return Total;
}

int32 AEclipseCharacter::GetEquippedAttackBonus() const
{
    int32 Bonus = 0;
    if (const FEclipseItem* Item = FindInventoryItem(EquippedWeaponId)) Bonus += Item->AttackBonus;
    if (const FEclipseItem* Item = FindInventoryItem(EquippedRelicId)) Bonus += Item->AttackBonus;
    return Bonus;
}

FString AEclipseCharacter::GetInventoryDescription() const
{
    FString Result = UEclipseLocalizationLibrary::Localize(TEXT("inventory_title")).ToString() + TEXT("\n");
    for (const FEclipseItem& Item : Inventory)
    {
        Result += FString::Printf(TEXT("%s  x%d\n%s: %d | %s: %.1f\n%s\n\n"),
            *Item.DisplayName.ToString(), Item.Quantity,
            *UEclipseLocalizationLibrary::Localize(TEXT("rarity")).ToString(),
            static_cast<int32>(Item.Rarity),
            *UEclipseLocalizationLibrary::Localize(TEXT("weight")).ToString(),
            Item.Weight, *Item.Description.ToString());
    }
    return Result;
}

FString AEclipseCharacter::GetEquipmentDescription() const
{
    const FEclipseItem* Weapon = FindInventoryItem(EquippedWeaponId);
    const FEclipseItem* Armor = FindInventoryItem(EquippedArmorId);
    const FEclipseItem* Relic = FindInventoryItem(EquippedRelicId);
    return FString::Printf(TEXT("%s: %s\n%s: %s\n%s: %s\n%s: +%d\n%s: +%d\n%s: %.1f"),
        *UEclipseLocalizationLibrary::Localize(TEXT("weapon")).ToString(),
        Weapon ? *FString::Printf(TEXT("%s +%d"), *Weapon->DisplayName.ToString(), Weapon->UpgradeLevel) : *UEclipseLocalizationLibrary::Localize(TEXT("none")).ToString(),
        *UEclipseLocalizationLibrary::Localize(TEXT("armor")).ToString(),
        Armor ? *Armor->DisplayName.ToString() : *UEclipseLocalizationLibrary::Localize(TEXT("none")).ToString(),
        *UEclipseLocalizationLibrary::Localize(TEXT("relic")).ToString(),
        Relic ? *Relic->DisplayName.ToString() : *UEclipseLocalizationLibrary::Localize(TEXT("none")).ToString(),
        *UEclipseLocalizationLibrary::Localize(TEXT("attack_bonus")).ToString(), GetEquippedAttackBonus(),
        *UEclipseLocalizationLibrary::Localize(TEXT("defense")).ToString(), GetEquippedDefenseBonus(),
        *UEclipseLocalizationLibrary::Localize(TEXT("carried_weight")).ToString(), GetInventoryWeight());
}


bool AEclipseCharacter::UseInventoryItem(FName ItemId)
{
    FEclipseItem* Item = Inventory.FindByPredicate([ItemId](const FEclipseItem& Entry) { return Entry.ItemId == ItemId; });
    if (!Item || Item->Category != TEXT("Consumable") || Item->Quantity <= 0 || Item->HealAmount <= 0.0f || CurrentHealth >= MaxHealth) return false;
    CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + Item->HealAmount);
    --Item->Quantity;
    if (Item->Quantity <= 0) Inventory.RemoveAll([ItemId](const FEclipseItem& Entry) { return Entry.ItemId == ItemId; });
    SaveProgress();
    return true;
}

void AEclipseCharacter::AddExperience(int32 Amount)
{
    if (Amount <= 0) return;
    CurrentExperience += Amount;
    AddEchoes(Amount);
    while (CurrentExperience >= ExperienceToNextLevel)
    {
        CurrentExperience -= ExperienceToNextLevel;
        ++CharacterLevel;
        ExperienceToNextLevel = 100 + (CharacterLevel - 1) * 50;
        MaxHealth += 12.0f;
        MaxStamina += 4.0f;
        CurrentHealth = MaxHealth;
        CurrentStamina = MaxStamina;
    }
    SaveProgress();
}

bool AEclipseCharacter::TrySpendEchoes(int32 Amount)
{
    if (Amount < 0 || Echoes < Amount) return false;
    if (Amount == 0) return true;
    Echoes -= Amount;
    SaveProgress();
    return true;
}

void AEclipseCharacter::AddEchoes(int32 Amount)
{
    if (Amount <= 0) return;
    const int64 NewBalance = static_cast<int64>(Echoes) + static_cast<int64>(Amount);
    Echoes = static_cast<int32>(FMath::Clamp<int64>(NewBalance, 0, MAX_int32));
    SaveProgress();
}

FString AEclipseCharacter::GetStatusDescription() const
{
    return FString::Printf(TEXT("%s: %d\n%s: %d / %d\n%s: %d\n%s: %.0f / %.0f\n%s: %.0f / %.0f\n%s: %d\n%s: %d"),
        *UEclipseLocalizationLibrary::Localize(TEXT("level")).ToString(), CharacterLevel,
        *UEclipseLocalizationLibrary::Localize(TEXT("experience")).ToString(), CurrentExperience, ExperienceToNextLevel,
        *UEclipseLocalizationLibrary::Localize(TEXT("echoes")).ToString(), Echoes,
        *UEclipseLocalizationLibrary::Localize(TEXT("vitality")).ToString(), CurrentHealth, MaxHealth,
        *UEclipseLocalizationLibrary::Localize(TEXT("endurance")).ToString(), CurrentStamina, MaxStamina,
        *UEclipseLocalizationLibrary::Localize(TEXT("attack")).ToString(), static_cast<int32>(AttackDamage) + GetEquippedAttackBonus(),
        *UEclipseLocalizationLibrary::Localize(TEXT("defense")).ToString(), GetEquippedDefenseBonus());
}


void AEclipseCharacter::SaveProgress()
{
    UEclipseSaveGame* Save = nullptr;
    if (UGameplayStatics::DoesSaveGameExist(TEXT("EclipseSaveSlot"), 0))
        Save = Cast<UEclipseSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("EclipseSaveSlot"), 0));
    if (!Save)
        Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save) return;
    Save->SavedInventory = Inventory;
    Save->SavedWeaponId = EquippedWeaponId;
    Save->SavedArmorId = EquippedArmorId;
    Save->SavedRelicId = EquippedRelicId;
    Save->SavedLevel = CharacterLevel;
    Save->SavedExperience = CurrentExperience;
    Save->SavedExperienceToNextLevel = ExperienceToNextLevel;
    Save->SavedEchoes = Echoes;
    Save->SavedMaxHealth = MaxHealth;
    Save->SavedMaxStamina = MaxStamina;
    Save->SavedCheckpoint = CheckpointTransform;
    UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
}

void AEclipseCharacter::LoadProgress()
{
    if (!UGameplayStatics::DoesSaveGameExist(TEXT("EclipseSaveSlot"), 0)) return;
    UEclipseSaveGame* Save = Cast<UEclipseSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("EclipseSaveSlot"), 0));
    if (!Save) return;
    Inventory = Save->SavedInventory;
    EquippedWeaponId = Save->SavedWeaponId;
    EquippedArmorId = Save->SavedArmorId;
    EquippedRelicId = Save->SavedRelicId;
    CharacterLevel = FMath::Max(1, Save->SavedLevel);
    CurrentExperience = FMath::Max(0, Save->SavedExperience);
    ExperienceToNextLevel = FMath::Max(1, Save->SavedExperienceToNextLevel);
    Echoes = FMath::Max(0, Save->SavedEchoes);
    MaxHealth = FMath::Max(1.0f, Save->SavedMaxHealth);
    MaxStamina = FMath::Max(1.0f, Save->SavedMaxStamina);
    CheckpointTransform = Save->SavedCheckpoint;
    bHasCheckpoint = true;
    CurrentHealth = MaxHealth;
    CurrentStamina = MaxStamina;
}
