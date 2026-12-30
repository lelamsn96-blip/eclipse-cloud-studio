#include "EclipseBossBase.h"

#include "EclipseCharacter.h"
#include "EclipseSaveGame.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "TimerManager.h"

AEclipseBossBase::AEclipseBossBase()
{
    MaxHealth = 1400.0f;
    CurrentHealth = MaxHealth;
    MaxPoise = 220.0f;
    CurrentPoise = MaxPoise;
    DetectionRange = 2600.0f;
    AttackRange = 220.0f;
    AttackDamage = 28.0f;
    AttackInterval = 2.1f;
    GetCharacterMovement()->MaxWalkSpeed = 300.0f;
    Tags.AddUnique(FName("Boss"));
}

void AEclipseBossBase::BeginPlay()
{
    Super::BeginPlay();

    // Stable keys are preferred; actor name is a fallback for early blockout testing.
    const FName StateKey = PersistentBossKey.IsNone() ? GetFName() : PersistentBossKey;
    if (UGameplayStatics::DoesSaveGameExist(TEXT("EclipseSaveSlot"), 0))
    {
        if (UEclipseSaveGame* Save = Cast<UEclipseSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("EclipseSaveSlot"), 0)))
        {
            if (Save->DefeatedBossKeys.Contains(StateKey))
            {
                Destroy();
                return;
            }
        }
    }

    CurrentHealth = MaxHealth;
    CurrentPoise = MaxPoise;

    switch (BossArchetype)
    {
    case EEclipseBossArchetype::DreadKnight:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Hollow Marshal"));
        AttackRange = 235.0f; AttackInterval = 1.75f; AttackDamage = 32.0f; break;
    case EEclipseBossArchetype::AshenBeast:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Mire-Crowned Matriarch"));
        AttackRange = 205.0f; AttackInterval = 2.35f; AttackDamage = 42.0f; GetCharacterMovement()->MaxWalkSpeed = 385.0f; break;
    case EEclipseBossArchetype::GraveColossus:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Bell-Tower Colossus"));
        AttackRange = 290.0f; AttackInterval = 3.1f; AttackDamage = 68.0f; MaxHealth = 2100.0f; CurrentHealth = MaxHealth; MaxPoise = 360.0f; CurrentPoise = MaxPoise; GetCharacterMovement()->MaxWalkSpeed = 185.0f; break;
    case EEclipseBossArchetype::RiftOracle:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Veiled Star-Seer"));
        AttackRange = 900.0f; AttackInterval = 2.8f; AttackDamage = 34.0f; MaxHealth = 1250.0f; CurrentHealth = MaxHealth; GetCharacterMovement()->MaxWalkSpeed = 220.0f; break;
    case EEclipseBossArchetype::StormWyvern:
        if (BossTitle.IsEmpty()) BossTitle = FText::FromString(TEXT("The Tempest Wyrm"));
        AttackRange = 820.0f; AttackInterval = 2.5f; AttackDamage = 48.0f; MaxHealth = 1850.0f; CurrentHealth = MaxHealth; GetCharacterMovement()->MaxWalkSpeed = 340.0f; break;
    case EEclipseBossArchetype::EclipseSovereign:
        BossTitle = FText::FromString(TEXT("The Eclipse Sovereign"));
        bIsFinalBoss = true;
        AttackRange = 760.0f; AttackInterval = 2.2f; AttackDamage = 54.0f; MaxHealth = 3200.0f; CurrentHealth = MaxHealth; MaxPoise = 420.0f; CurrentPoise = MaxPoise; GetCharacterMovement()->MaxWalkSpeed = 330.0f; break;
    default: break;
    }
}

void AEclipseBossBase::SetBossEncounterActive(bool bActive)
{
    bEncounterActive = bActive;
    if (!bActive)
    {
        CancelAttackTelegraph();
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
    }
}

void AEclipseBossBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateBossPhase();
}

void AEclipseBossBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    CancelAttackTelegraph();
    Super::EndPlay(EndPlayReason);
}

void AEclipseBossBase::UpdateBossPhase()
{
    if (CurrentHealth <= 0.0f || MaxHealth <= 0.0f) return;
    const float Ratio = CurrentHealth / MaxHealth;
    int32 NewPhase = 1;
    if (Ratio <= ThirdPhaseHealthRatio) NewPhase = 3;
    else if (Ratio <= SecondPhaseHealthRatio) NewPhase = 2;

    if (NewPhase > CurrentPhase)
    {
        CurrentPhase = NewPhase;
        if (CurrentPhase == 2)
        {
            AttackDamage *= PhaseTwoDamageMultiplier;
            AttackInterval *= 0.88f;
            GetCharacterMovement()->MaxWalkSpeed *= 1.12f;
        }
        else if (CurrentPhase == 3)
        {
            AttackDamage *= PhaseThreeDamageMultiplier / FMath::Max(1.0f, PhaseTwoDamageMultiplier);
            AttackInterval *= 0.78f;
            GetCharacterMovement()->MaxWalkSpeed *= 1.15f;
        }
        OnBossPhaseChanged(CurrentPhase);
    }
}

void AEclipseBossBase::PerformEnemyAttack(AEclipseCharacter* Player)
{
    if (!Player || bAttackTelegraphActive || CurrentHealth <= 0.0f) return;
    BeginAttackTelegraph(Player);
}

EEclipseBossAttackPattern AEclipseBossBase::ChooseAttackPattern() const
{
    const AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    // Bosses pressure a sustained guard, but do not receive hidden player-state information.
    if (Player && Player->IsGuarding())
        return EEclipseBossAttackPattern::HeavyImpact;
    if (Player && Player->IsDodgeInvulnerable())
        return EEclipseBossAttackPattern::QuickStrike;
    switch (BossArchetype)
    {
    case EEclipseBossArchetype::DreadKnight:
        if (CurrentPhase == 1) return EEclipseBossAttackPattern::QuickStrike;
        return FMath::RandRange(0, 2) == 0 ? EEclipseBossAttackPattern::QuickStrike : EEclipseBossAttackPattern::HeavyImpact;
    case EEclipseBossArchetype::AshenBeast:
        return FMath::RandRange(0, 2) == 0 ? EEclipseBossAttackPattern::QuickStrike : EEclipseBossAttackPattern::Lunge;
    case EEclipseBossArchetype::GraveColossus:
        return FMath::RandRange(0, 3) == 0 ? EEclipseBossAttackPattern::QuickStrike : EEclipseBossAttackPattern::HeavyImpact;
    case EEclipseBossArchetype::RiftOracle:
        return CurrentPhase >= 3 && FMath::RandBool() ? EEclipseBossAttackPattern::EclipseWave : EEclipseBossAttackPattern::ArcaneBurst;
    case EEclipseBossArchetype::StormWyvern:
        return FMath::RandBool() ? EEclipseBossAttackPattern::WingSweep : EEclipseBossAttackPattern::Lunge;
    case EEclipseBossArchetype::EclipseSovereign:
        if (CurrentPhase == 1) return EEclipseBossAttackPattern::QuickStrike;
        return FMath::RandBool() ? EEclipseBossAttackPattern::EclipseWave : EEclipseBossAttackPattern::HeavyImpact;
    default:
        return EEclipseBossAttackPattern::QuickStrike;
    }
}

float AEclipseBossBase::GetAttackWarningDuration() const
{
    float Warning = 0.68f;
    switch (BossArchetype)
    {
    case EEclipseBossArchetype::DreadKnight: Warning = 0.44f; break;
    case EEclipseBossArchetype::AshenBeast: Warning = 0.38f; break;
    case EEclipseBossArchetype::GraveColossus: Warning = 0.72f; break;
    case EEclipseBossArchetype::RiftOracle: Warning = 0.55f; break;
    case EEclipseBossArchetype::StormWyvern: Warning = 0.62f; break;
    case EEclipseBossArchetype::EclipseSovereign: Warning = CurrentPhase >= 3 ? 0.46f : 0.58f; break;
    default: break;
    }
    if (CurrentPhase >= 3) Warning *= 0.88f;
    return FMath::Clamp(Warning, 0.28f, 0.8f);
}

void AEclipseBossBase::BeginAttackTelegraph(AEclipseCharacter* Player)
{
    if (!Player || !GetWorld()) return;
    CurrentAttackPattern = ChooseAttackPattern();
    const float Warning = GetAttackWarningDuration();
    TelegraphTarget = Player;
    bAttackTelegraphActive = true;
    OnBossAttackTelegraphStarted(CurrentAttackPattern, Warning, CurrentPhase);
    GetWorldTimerManager().SetTimer(BossAttackTelegraphTimer, this, &AEclipseBossBase::ResolveTelegraphedAttack, Warning, false);
}

void AEclipseBossBase::ResolveTelegraphedAttack()
{
    bAttackTelegraphActive = false;
    AEclipseCharacter* Player = TelegraphTarget.Get();
    TelegraphTarget.Reset();
    bool bHitTarget = false;

    if (CurrentHealth > 0.0f && IsValid(Player) && Player->GetHealthPercent() > 0.0f)
    {
        const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
        const float Distance = ToPlayer.Size();
        const float Facing = FVector::DotProduct(GetActorForwardVector(), ToPlayer.GetSafeNormal());
        float RequiredRange = AttackRange;
        float DamageMultiplier = 1.0f;

        switch (CurrentAttackPattern)
        {
        case EEclipseBossAttackPattern::QuickStrike:
            RequiredRange = AttackRange + 35.0f;
            DamageMultiplier = BossArchetype == EEclipseBossArchetype::DreadKnight ? 0.85f : 1.0f;
            break;
        case EEclipseBossAttackPattern::HeavyImpact:
            RequiredRange = AttackRange + 65.0f;
            DamageMultiplier = BossArchetype == EEclipseBossArchetype::GraveColossus ? 1.45f : 1.3f;
            break;
        case EEclipseBossAttackPattern::Lunge:
            RequiredRange = AttackRange + 110.0f;
            DamageMultiplier = 1.15f;
            break;
        case EEclipseBossAttackPattern::ArcaneBurst:
            RequiredRange = FMath::Max(AttackRange, 900.0f);
            DamageMultiplier = 1.0f;
            break;
        case EEclipseBossAttackPattern::WingSweep:
            RequiredRange = FMath::Max(AttackRange, 900.0f);
            DamageMultiplier = 1.25f;
            break;
        case EEclipseBossAttackPattern::EclipseWave:
            RequiredRange = FMath::Max(AttackRange, 980.0f);
            DamageMultiplier = CurrentPhase >= 3 ? 1.65f : 1.4f;
            break;
        default:
            break;
        }

        const bool bRequiresFacing = CurrentAttackPattern == EEclipseBossAttackPattern::QuickStrike ||
            CurrentAttackPattern == EEclipseBossAttackPattern::HeavyImpact ||
            CurrentAttackPattern == EEclipseBossAttackPattern::Lunge ||
            CurrentAttackPattern == EEclipseBossAttackPattern::WingSweep;
        // A boss attack must not damage the player through solid level geometry.
        const bool bHasClearPath = HasBossLineOfSight(Player);
        if (Distance <= RequiredRange && (!bRequiresFacing || Facing > 0.05f) && bHasClearPath)
        {
            UGameplayStatics::ApplyDamage(Player, AttackDamage * DamageMultiplier, GetController(), this, UDamageType::StaticClass());
            bHitTarget = true;
        }
    }
    OnBossAttackResolved(CurrentAttackPattern, bHitTarget);
}

bool AEclipseBossBase::HasBossLineOfSight(const AActor* Target) const
{
    if (!Target || !GetWorld()) return false;

    FCollisionQueryParams Params(SCENE_QUERY_STAT(EclipseBossAttackSight), false, this);
    Params.AddIgnoredActor(this);
    FHitResult Hit;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 90.0f);
    const FVector End = Target->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    return !GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) ||
        Hit.GetActor() == Target;
}

void AEclipseBossBase::CancelEnemyAttackTelegraph()
{
    CancelAttackTelegraph();
    AEclipseEnemyBase::CancelEnemyAttackTelegraph();
}

void AEclipseBossBase::CancelAttackTelegraph()
{
    if (GetWorld()) GetWorldTimerManager().ClearTimer(BossAttackTelegraphTimer);
    if (bAttackTelegraphActive)
    {
        bAttackTelegraphActive = false;
        TelegraphTarget.Reset();
        OnBossAttackTelegraphCancelled();
    }
}

float AEclipseBossBase::GetAttackTelegraphRemaining() const
{
    return GetWorld() ? GetWorldTimerManager().GetTimerRemaining(BossAttackTelegraphTimer) : 0.0f;
}

FText AEclipseBossBase::GetAttackTelegraphLabel() const
{
    switch (CurrentAttackPattern)
    {
    case EEclipseBossAttackPattern::QuickStrike: return FText::FromString(TEXT("QUICK STRIKE"));
    case EEclipseBossAttackPattern::HeavyImpact: return FText::FromString(TEXT("HEAVY IMPACT"));
    case EEclipseBossAttackPattern::Lunge: return FText::FromString(TEXT("LUNGE"));
    case EEclipseBossAttackPattern::ArcaneBurst: return FText::FromString(TEXT("ARCANE BURST"));
    case EEclipseBossAttackPattern::WingSweep: return FText::FromString(TEXT("WING SWEEP"));
    case EEclipseBossAttackPattern::EclipseWave: return FText::FromString(TEXT("ECLIPSE WAVE"));
    default: return FText::FromString(TEXT("INCOMING"));
    }
}

float AEclipseBossBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float PreviousHealth = CurrentHealth;
    const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (PreviousHealth > 0.0f && CurrentHealth <= 0.0f)
    {
        CancelAttackTelegraph();
        if (AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
        {
            Player->AddExperience(bIsFinalBoss ? 2500 : 500);
            Player->AddEchoes(bIsFinalBoss ? 5000 : 900);
        }

        // Record the defeat in the same save slot as player progression.
        UEclipseSaveGame* Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
        if (UGameplayStatics::DoesSaveGameExist(TEXT("EclipseSaveSlot"), 0))
        {
            if (UEclipseSaveGame* Existing = Cast<UEclipseSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("EclipseSaveSlot"), 0)))
                Save = Existing;
        }
        if (Save)
        {
            const FName StateKey = PersistentBossKey.IsNone() ? GetFName() : PersistentBossKey;
            Save->DefeatedBossKeys.AddUnique(StateKey);
            UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
        }
    }
    return Applied;
}
