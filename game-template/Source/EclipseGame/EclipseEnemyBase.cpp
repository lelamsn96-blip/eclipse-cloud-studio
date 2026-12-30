#include "EclipseEnemyBase.h"

#include "EclipseCharacter.h"
#include "EclipseItemPickup.h"
#include "AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AEclipseEnemyBase::AEclipseEnemyBase()
{
    PrimaryActorTick.bCanEverTick = true;
    Tags.AddUnique(FName("Enemy"));
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 265.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    CurrentPoise = MaxPoise;
}

void AEclipseEnemyBase::BeginPlay()
{
    Super::BeginPlay();
    if (EnemyRank == EEclipseEnemyRank::Elite)
    {
        MaxHealth *= EliteHealthMultiplier;
        CurrentHealth = MaxHealth;
        MaxPoise *= ElitePoiseMultiplier;
        CurrentPoise = MaxPoise;
        AttackDamage *= EliteDamageMultiplier;
        AttackInterval *= 1.12f;
        GetCharacterMovement()->MaxWalkSpeed *= 1.08f;
    }
    else
    {
        CurrentHealth = MaxHealth;
        CurrentPoise = MaxPoise;
    }

    switch (EnemyBehavior)
    {
    case EEclipseEnemyBehavior::Flanker:
        PreferredCombatDistance = FMath::Max(PreferredCombatDistance, 330.0f);
        GetCharacterMovement()->MaxWalkSpeed *= 1.08f;
        break;
    case EEclipseEnemyBehavior::Guardian:
        GetCharacterMovement()->MaxWalkSpeed *= 0.82f;
        MaxPoise *= 1.25f;
        CurrentPoise = MaxPoise;
        AttackDamage *= 1.12f;
        break;
    case EEclipseEnemyBehavior::Hunter:
        GetCharacterMovement()->MaxWalkSpeed *= 1.18f;
        DetectionRange *= 1.20f;
        break;
    case EEclipseEnemyBehavior::Skirmisher:
        GetCharacterMovement()->MaxWalkSpeed *= 1.12f;
        AttackInterval *= 0.92f;
        break;
    case EEclipseEnemyBehavior::Ranged:
        PreferredCombatDistance = FMath::Max(PreferredCombatDistance, 520.0f);
        AttackRange = FMath::Max(AttackRange, 680.0f);
        AttackInterval *= 1.18f;
        GetCharacterMovement()->MaxWalkSpeed *= 0.90f;
        break;
    default:
        break;
    }
}

void AEclipseEnemyBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    CancelEnemyAttackTelegraph();
    GetWorldTimerManager().ClearTimer(StaggerTimerHandle);
    Super::EndPlay(EndPlayReason);
}

void AEclipseEnemyBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (CurrentHealth <= 0.0f) return;
    if (PoiseRecoveryDelay > 0.0f) PoiseRecoveryDelay = FMath::Max(0.0f, PoiseRecoveryDelay - DeltaSeconds);
    else if (!bIsStaggered && CurrentPoise < MaxPoise) CurrentPoise = FMath::Min(MaxPoise, CurrentPoise + PoiseRecoveryPerSecond * DeltaSeconds);
    if (bIsStaggered || bEnemyAttackTelegraphActive) return;
    AttackTimer = FMath::Max(0.0f, AttackTimer - DeltaSeconds);
    AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Player || Player->GetHealthPercent() <= 0.0f) return;
    const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
    const float Distance = ToPlayer.Size();
    if (Distance > DetectionRange) return;
    const FVector TowardPlayer = ToPlayer.GetSafeNormal();
    const FVector SideDirection = FVector::CrossProduct(FVector::UpVector, TowardPlayer).GetSafeNormal();
    const float SideSign = (GetUniqueID() & 1) == 0 ? 1.0f : -1.0f;

    SetActorRotation(FRotator(0.0f, ToPlayer.Rotation().Yaw, 0.0f));

    switch (EnemyBehavior)
    {
    case EEclipseEnemyBehavior::Flanker:
        if (Distance > AttackRange + 80.0f)
            AddMovementInput(TowardPlayer, 0.72f);
        else if (Distance < 235.0f)
            AddMovementInput(-TowardPlayer, 0.55f);
        AddMovementInput(SideDirection * SideSign, StrafeStrength);
        break;
    case EEclipseEnemyBehavior::Guardian:
        if (Distance > AttackRange * 0.88f) AddMovementInput(TowardPlayer, 0.82f);
        break;
    case EEclipseEnemyBehavior::Hunter:
        if (Distance > AttackRange * 0.85f) AddMovementInput(TowardPlayer, 1.0f);
        if (Player->GetStaminaPercent() < 0.28f) GetCharacterMovement()->MaxWalkSpeed = FMath::Max(GetCharacterMovement()->MaxWalkSpeed, 360.0f);
        break;
    case EEclipseEnemyBehavior::Skirmisher:
        if (Distance > AttackRange * 0.92f) AddMovementInput(TowardPlayer, 0.82f);
        else
        {
            AddMovementInput(SideDirection * SideSign, 0.82f);
            if (Distance < 180.0f) AddMovementInput(-TowardPlayer, 0.45f);
        }
        break;
    case EEclipseEnemyBehavior::Ranged:
        if (Distance > PreferredCombatDistance) AddMovementInput(TowardPlayer, 0.72f);
        else if (Distance < PreferredCombatDistance * 0.68f) AddMovementInput(-TowardPlayer, 0.82f);
        break;
    default:
        if (Distance > AttackRange) AddMovementInput(TowardPlayer, 1.0f);
        break;
    }

    if (Distance <= AttackRange && AttackTimer <= 0.0f)
    {
        AttackTimer = AttackInterval;
        PerformEnemyAttack(Player);
    }
}

void AEclipseEnemyBase::PerformEnemyAttack(AEclipseCharacter* Player)
{
    if (!Player || !GetWorld() || bEnemyAttackTelegraphActive) return;
    const bool bHeavyBeat = (AttackSequenceIndex % 3) == 2;
    if (EnemyBehavior == EEclipseEnemyBehavior::Ranged)
        CurrentAttackType = EEclipseEnemyAttackType::RangedBurst;
    else if (EnemyBehavior == EEclipseEnemyBehavior::Flanker || EnemyBehavior == EEclipseEnemyBehavior::Hunter)
        CurrentAttackType = (AttackSequenceIndex % 2) == 1 ? EEclipseEnemyAttackType::Lunge : EEclipseEnemyAttackType::Quick;
    else
        CurrentAttackType = bHeavyBeat ? EEclipseEnemyAttackType::Heavy : EEclipseEnemyAttackType::Quick;

    const float WarningSeconds = (EnemyRank == EEclipseEnemyRank::Elite ? 0.40f : 0.27f) *
        (CurrentAttackType == EEclipseEnemyAttackType::Heavy ? 1.32f : 1.0f);
    ++AttackSequenceIndex;
    TelegraphTarget = Player;
    bEnemyAttackTelegraphActive = true;
    OnEnemyAttackTelegraphStarted(CurrentAttackType, WarningSeconds, EnemyRank == EEclipseEnemyRank::Elite);
    GetWorldTimerManager().SetTimer(
        EnemyAttackTelegraphTimer,
        this,
        &AEclipseEnemyBase::ResolveEnemyAttackTelegraph,
        WarningSeconds,
        false
    );
}

void AEclipseEnemyBase::ResolveEnemyAttackTelegraph()
{
    bEnemyAttackTelegraphActive = false;
    AEclipseCharacter* Player = TelegraphTarget.Get();
    TelegraphTarget.Reset();
    bool bHitTarget = false;

    if (CurrentHealth > 0.0f && !bIsStaggered && IsValid(Player) && Player->GetHealthPercent() > 0.0f)
    {
        const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
        const float Distance = ToPlayer.Size();
        const float Facing = FVector::DotProduct(GetActorForwardVector(), ToPlayer.GetSafeNormal());
        const float EffectiveRange = AttackRange + (EnemyRank == EEclipseEnemyRank::Elite ? 45.0f : 15.0f);
        if (Distance <= EffectiveRange && Facing > 0.1f)
        {
            float PatternMultiplier = 1.0f;
            float PatternRangeBonus = 0.0f;
            switch (CurrentAttackType)
            {
            case EEclipseEnemyAttackType::Heavy: PatternMultiplier = 1.42f; PatternRangeBonus = 30.0f; break;
            case EEclipseEnemyAttackType::Lunge: PatternMultiplier = 1.18f; PatternRangeBonus = 95.0f; break;
            case EEclipseEnemyAttackType::RangedBurst: PatternMultiplier = 1.22f; PatternRangeBonus = 180.0f; break;
            default: break;
            }
            const float DamageMultiplier = (EnemyRank == EEclipseEnemyRank::Elite ? 1.15f : 1.0f) * PatternMultiplier;
            if (Distance <= EffectiveRange + PatternRangeBonus)
            {
                UGameplayStatics::ApplyDamage(Player, AttackDamage * DamageMultiplier, GetController(), this, UDamageType::StaticClass());
                bHitTarget = true;
            }
        }
    }
    OnEnemyAttackResolved(CurrentAttackType, bHitTarget);
}

float AEclipseEnemyBase::GetEnemyAttackTelegraphRemaining() const
{
    return GetWorld() ? GetWorldTimerManager().GetTimerRemaining(EnemyAttackTelegraphTimer) : 0.0f;
}

void AEclipseEnemyBase::CancelEnemyAttackTelegraph()
{
    GetWorldTimerManager().ClearTimer(EnemyAttackTelegraphTimer);
    if (bEnemyAttackTelegraphActive)
    {
        bEnemyAttackTelegraphActive = false;
        TelegraphTarget.Reset();
    }
}

void AEclipseEnemyBase::ApplyPoiseDamage(float Amount)
{
    if (CurrentHealth <= 0.0f || bIsStaggered || Amount <= 0.0f) return;
    CurrentPoise = FMath::Max(0.0f, CurrentPoise - Amount);
    PoiseRecoveryDelay = 3.0f;
    if (CurrentPoise <= 0.0f)
    {
        bIsStaggered = true;
        CancelEnemyAttackTelegraph();
        AttackTimer = FMath::Max(AttackTimer, StaggerDuration);
        GetCharacterMovement()->StopMovementImmediately();
        GetCharacterMovement()->DisableMovement();
        GetWorldTimerManager().SetTimer(StaggerTimerHandle, this, &AEclipseEnemyBase::EndStagger, StaggerDuration, false);
    }
}

void AEclipseEnemyBase::EndStagger()
{
    if (CurrentHealth <= 0.0f) return;
    bIsStaggered = false;
    CurrentPoise = MaxPoise;
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}

float AEclipseEnemyBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (CurrentHealth <= 0.0f) return 0.0f;
    float AdjustedDamage = DamageAmount;
    if (EnemyBehavior == EEclipseEnemyBehavior::Guardian && DamageCauser)
    {
        const FVector ToAttacker = (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal();
        if (FVector::DotProduct(GetActorForwardVector(), ToAttacker) > 0.35f)
            AdjustedDamage *= 0.62f;
    }
    const float AppliedDamage = FMath::Clamp(AdjustedDamage, 0.0f, CurrentHealth);
    CurrentHealth -= AppliedDamage;
    if (CurrentHealth <= 0.0f)
    {
        CurrentHealth = 0.0f;
        CancelEnemyAttackTelegraph();
        GetWorldTimerManager().ClearTimer(StaggerTimerHandle);
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
        if (AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0))) Player->AddExperience(35);
        if (LootPickupClass && !LootItem.ItemId.IsNone() && FMath::FRand() <= LootDropChance)
        {
            const FVector DropLocation = GetActorLocation() + FVector(0.0f, 0.0f, 35.0f);
            AEclipseItemPickup* Pickup = GetWorld()->SpawnActor<AEclipseItemPickup>(LootPickupClass, DropLocation, FRotator::ZeroRotator);
            if (Pickup) Pickup->InitializePickup(LootItem);
        }
        SetLifeSpan(2.5f);
    }
    return AppliedDamage;
}
