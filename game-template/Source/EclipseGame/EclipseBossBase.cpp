#include "EclipseBossBase.h"
#include "EclipseWorldStateLibrary.h"

#include "EclipseCharacter.h"
#include "EclipseSaveGame.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "Engine/OverlapResult.h"
#include "Math/RotationMatrix.h"
#include "TimerManager.h"
#include "Components/SkeletalMeshComponent.h"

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
        GetWorldTimerManager().ClearTimer(ThreefoldFollowupTimer);
        GetWorldTimerManager().ClearTimer(BossAttackRecoveryTimer);
        GetWorldTimerManager().ClearTimer(BossPhaseTransitionTimer);
        bPhaseTransitionActive = false;
        ThreefoldHitsRemaining = 0;
        bAttackRecoveryActive = false;
        CancelAttackTelegraph();
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
    }
}

void AEclipseBossBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bAttackTelegraphActive)
        AttackTelegraphDisplayRemaining = FMath::Max(0.0f, AttackTelegraphDisplayRemaining - DeltaSeconds);
    UpdateBossPhase();
    GuardPunishCooldownRemaining = FMath::Max(0.0f, GuardPunishCooldownRemaining - DeltaSeconds);
    AttackPressureMemorySeconds = FMath::Max(0.0f, AttackPressureMemorySeconds - DeltaSeconds);
    if (AttackPressureMemorySeconds <= 0.0f) RecentPlayerAttackCount = 0;

    AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || Player->GetHealthPercent() <= 0.0f) return;
    const FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
    const float Distance = FVector::Dist2D(GetActorLocation(), Player->GetActorLocation());
    const int32 ActionSerial = Player->GetCombatActionSerial();
    if (ActionSerial > LastObservedCombatActionSerial)
    {
        RecentPlayerAttackCount = FMath::Min(6, RecentPlayerAttackCount + ActionSerial - LastObservedCombatActionSerial);
        LastObservedCombatActionSerial = ActionSerial;
        AttackPressureMemorySeconds = 5.0f;
    }
    if (Distance >= 180.0f && Distance <= 1250.0f && !PreviousPlayerDirection.IsNearlyZero())
    {
        const float CrossZ = PreviousPlayerDirection.X * ToPlayer.Y - PreviousPlayerDirection.Y * ToPlayer.X;
        const float Dot = FVector::DotProduct(PreviousPlayerDirection, ToPlayer);
        PlayerOrbitDegrees += FMath::Abs(FMath::RadiansToDegrees(FMath::Atan2(CrossZ, Dot)));
        OrbitObservationSeconds += DeltaSeconds;
    }
    else if (Distance > 1250.0f || Distance < 140.0f)
    {
        PlayerOrbitDegrees = FMath::Max(0.0f, PlayerOrbitDegrees - DeltaSeconds * 35.0f);
        OrbitObservationSeconds = FMath::Max(0.0f, OrbitObservationSeconds - DeltaSeconds);
    }
    PreviousPlayerDirection = ToPlayer;
    if (OrbitObservationSeconds > 2.0f) { PlayerOrbitDegrees *= 0.5f; OrbitObservationSeconds *= 0.5f; }
}

void AEclipseBossBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(ThreefoldFollowupTimer);
    GetWorldTimerManager().ClearTimer(BossAttackRecoveryTimer);
    GetWorldTimerManager().ClearTimer(BossPhaseTransitionTimer);
    bPhaseTransitionActive = false;
    ThreefoldHitsRemaining = 0;
    bAttackRecoveryActive = false;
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
        GetWorldTimerManager().ClearTimer(ThreefoldFollowupTimer);
        GetWorldTimerManager().ClearTimer(BossAttackRecoveryTimer);
        ThreefoldHitsRemaining = 0;
        bAttackRecoveryActive = false;
        CancelAttackTelegraph();
        bPhaseTransitionActive = true;
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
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
        OnBossPhaseTransitionStarted(CurrentPhase, PhaseTransitionDuration);
        OnBossPhaseChanged(CurrentPhase);
        GetWorldTimerManager().SetTimer(BossPhaseTransitionTimer, this, &AEclipseBossBase::FinishBossPhaseTransition, PhaseTransitionDuration, false);
    }
}

void AEclipseBossBase::FinishBossPhaseTransition()
{
    bPhaseTransitionActive = false;
    if (CurrentHealth > 0.0f)
        OnBossPhaseTransitionFinished(CurrentPhase);
}

void AEclipseBossBase::PerformEnemyAttack(AEclipseCharacter* Player)
{
    if (!Player || bPhaseTransitionActive || bAttackTelegraphActive || bAttackRecoveryActive || CurrentHealth <= 0.0f) return;
    BeginAttackTelegraph(Player);
}

EEclipseBossAttackPattern AEclipseBossBase::ChooseAttackPattern()
{
    AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    TArray<EEclipseBossAttackPattern> Candidates;

    // Build only attacks belonging to this boss and its current phase.
    switch (BossArchetype)
    {
    case EEclipseBossArchetype::DreadKnight:
        if (CurrentPhase == 1)
        {
            Candidates = { EEclipseBossAttackPattern::QuickStrike, EEclipseBossAttackPattern::HeavyImpact,
                EEclipseBossAttackPattern::Lunge, EEclipseBossAttackPattern::PommelCheck };
        }
        else if (CurrentPhase == 2)
        {
            Candidates = { EEclipseBossAttackPattern::ShieldFeint, EEclipseBossAttackPattern::CrossingStep,
                EEclipseBossAttackPattern::StandardBreaker, EEclipseBossAttackPattern::HeavyImpact };
        }
        else
        {
            Candidates = { EEclipseBossAttackPattern::FallingStandard, EEclipseBossAttackPattern::ThreefoldOath,
                EEclipseBossAttackPattern::LastCommand, EEclipseBossAttackPattern::Lunge };
        }
        break;
    case EEclipseBossArchetype::AshenBeast:
        Candidates = CurrentPhase == 1
            ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::QuickStrike, EEclipseBossAttackPattern::Lunge, EEclipseBossAttackPattern::BurrowRush }
            : (CurrentPhase == 2
                ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::BogSlam, EEclipseBossAttackPattern::RootSnare, EEclipseBossAttackPattern::BurrowRush }
                : TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::BogSlam, EEclipseBossAttackPattern::RootSnare, EEclipseBossAttackPattern::Lunge });
        break;
    case EEclipseBossArchetype::GraveColossus:
        Candidates = CurrentPhase == 1
            ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::QuickStrike, EEclipseBossAttackPattern::HeavyImpact, EEclipseBossAttackPattern::ChainDrag }
            : (CurrentPhase == 2
                ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::BellQuake, EEclipseBossAttackPattern::ChainDrag, EEclipseBossAttackPattern::HeavyImpact }
                : TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::BellQuake, EEclipseBossAttackPattern::ChainDrag, EEclipseBossAttackPattern::FallingStandard });
        break;
    case EEclipseBossArchetype::RiftOracle:
        Candidates = CurrentPhase == 1
            ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::ArcaneBurst, EEclipseBossAttackPattern::RiftStep }
            : (CurrentPhase == 2
                ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::ArcaneBurst, EEclipseBossAttackPattern::RiftStep, EEclipseBossAttackPattern::Starfall }
                : TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::RiftStep, EEclipseBossAttackPattern::Starfall, EEclipseBossAttackPattern::EclipseWave });
        break;
    case EEclipseBossArchetype::StormWyvern:
        Candidates = CurrentPhase == 1
            ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::WingSweep, EEclipseBossAttackPattern::Lunge, EEclipseBossAttackPattern::TempestBreath }
            : (CurrentPhase == 2
                ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::WingSweep, EEclipseBossAttackPattern::StormDive, EEclipseBossAttackPattern::TempestBreath }
                : TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::StormDive, EEclipseBossAttackPattern::TempestBreath, EEclipseBossAttackPattern::EclipseWave });
        break;
    case EEclipseBossArchetype::EclipseSovereign:
        Candidates = CurrentPhase == 1
            ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::QuickStrike, EEclipseBossAttackPattern::HeavyImpact, EEclipseBossAttackPattern::SovereignRend }
            : (CurrentPhase == 2
                ? TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::SovereignRend, EEclipseBossAttackPattern::EclipseWave, EEclipseBossAttackPattern::RiftStep }
                : TArray<EEclipseBossAttackPattern>{ EEclipseBossAttackPattern::SovereignRend, EEclipseBossAttackPattern::EclipseWave, EEclipseBossAttackPattern::EclipseNova });
        break;
    default:
        Candidates.Add(EEclipseBossAttackPattern::QuickStrike);
        break;
    }

    // Respond to readable player behaviour: guarding and spacing, never private dodge-button state.
    if (Player)
    {
        const float Distance = FVector::Dist2D(GetActorLocation(), Player->GetActorLocation());
        if (Player->IsGuarding() && Player->GetGuardHoldSeconds() >= 0.85f && GuardPunishCooldownRemaining <= 0.0f)
        {
            if (BossArchetype == EEclipseBossArchetype::DreadKnight ||
                BossArchetype == EEclipseBossArchetype::GraveColossus ||
                BossArchetype == EEclipseBossArchetype::EclipseSovereign)
                Candidates.Add(EEclipseBossAttackPattern::HeavyImpact);
        }
        if (Distance > AttackRange * 1.45f &&
            (BossArchetype == EEclipseBossArchetype::DreadKnight ||
             BossArchetype == EEclipseBossArchetype::AshenBeast ||
             BossArchetype == EEclipseBossArchetype::StormWyvern))
            Candidates.Add(EEclipseBossAttackPattern::Lunge);

        if (PlayerOrbitDegrees >= 72.0f && OrbitObservationSeconds >= 0.45f &&
            (BossArchetype == EEclipseBossArchetype::DreadKnight || BossArchetype == EEclipseBossArchetype::EclipseSovereign))
            Candidates.Add(EEclipseBossAttackPattern::CrossingStep);

        if (RecentPlayerAttackCount >= 3 && GuardPunishCooldownRemaining <= 0.0f &&
            (BossArchetype == EEclipseBossArchetype::DreadKnight || BossArchetype == EEclipseBossArchetype::GraveColossus))
            Candidates.Add(EEclipseBossAttackPattern::HeavyImpact);
    }

    // Avoid repeating the previous move when another valid option exists.
    if (bHasPreviousAttackPattern && Candidates.Num() > 1)
        Candidates.Remove(PreviousAttackPattern);

    const int32 Pick = FMath::RandRange(0, Candidates.Num() - 1);
    const EEclipseBossAttackPattern Selected = Candidates.IsValidIndex(Pick)
        ? Candidates[Pick] : EEclipseBossAttackPattern::QuickStrike;
    PreviousAttackPattern = Selected;
    bHasPreviousAttackPattern = true;
    if (Selected == EEclipseBossAttackPattern::HeavyImpact &&
        ((Player && Player->IsGuarding()) || RecentPlayerAttackCount >= 3))
    {
        GuardPunishCooldownRemaining = 4.0f;
        RecentPlayerAttackCount = 0;
        AttackPressureMemorySeconds = 0.0f;
    }
    if (Selected == EEclipseBossAttackPattern::CrossingStep)
    {
        PlayerOrbitDegrees = 0.0f;
        OrbitObservationSeconds = 0.0f;
    }
    return Selected;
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
    if (BossArchetype == EEclipseBossArchetype::DreadKnight)
    {
        switch (CurrentAttackPattern)
        {
        case EEclipseBossAttackPattern::QuickStrike: Warning = 0.48f; break;
        case EEclipseBossAttackPattern::HeavyImpact: Warning = 0.72f; break;
        case EEclipseBossAttackPattern::Lunge: Warning = 0.60f; break;
        case EEclipseBossAttackPattern::PommelCheck: Warning = 0.42f; break;
        case EEclipseBossAttackPattern::ShieldFeint: Warning = 0.68f; break;
        case EEclipseBossAttackPattern::CrossingStep: Warning = 0.58f; break;
        case EEclipseBossAttackPattern::StandardBreaker: Warning = 0.76f; break;
        case EEclipseBossAttackPattern::FallingStandard: Warning = 0.82f; break;
        case EEclipseBossAttackPattern::ThreefoldOath: Warning = 0.70f; break;
        case EEclipseBossAttackPattern::LastCommand: Warning = 0.88f; break;
        default: break;
        }
    }
    switch (CurrentAttackPattern)
    {
    case EEclipseBossAttackPattern::BurrowRush: Warning = 0.82f; break;
    case EEclipseBossAttackPattern::BogSlam: Warning = 0.90f; break;
    case EEclipseBossAttackPattern::RootSnare: Warning = 0.78f; break;
    case EEclipseBossAttackPattern::BellQuake: Warning = 0.94f; break;
    case EEclipseBossAttackPattern::ChainDrag: Warning = 0.76f; break;
    case EEclipseBossAttackPattern::Starfall: Warning = 0.92f; break;
    case EEclipseBossAttackPattern::RiftStep: Warning = 0.60f; break;
    case EEclipseBossAttackPattern::StormDive: Warning = 0.88f; break;
    case EEclipseBossAttackPattern::TempestBreath: Warning = 0.95f; break;
    case EEclipseBossAttackPattern::SovereignRend: Warning = 0.84f; break;
    case EEclipseBossAttackPattern::EclipseNova: Warning = 0.95f; break;
    default: break;
    }
    if (CurrentPhase >= 3) Warning *= 0.94f;
    return FMath::Clamp(Warning, 0.32f, 0.95f);
}

void AEclipseBossBase::BeginAttackTelegraph(AEclipseCharacter* Player)
{
    if (!Player || !GetWorld()) return;
    if (!PersistentBossKey.IsNone() && !UEclipseWorldStateLibrary::IsBossDiscovered(PersistentBossKey))
        UEclipseWorldStateLibrary::SetBossDiscovered(PersistentBossKey);
    CurrentAttackPattern = ChooseAttackPattern();
    const float Warning = GetAttackWarningDuration();
    const FVector ToPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
    if (CurrentAttackPattern == EEclipseBossAttackPattern::CrossingStep ||
        CurrentAttackPattern == EEclipseBossAttackPattern::RiftStep)
    {
        // Readable lateral reposition; the boss still respects CharacterMovement collision.
        const FVector SideDirection(-ToPlayer.Y, ToPlayer.X, 0.0f);
        const float SideSign = FVector::DotProduct(Player->GetActorRightVector(), SideDirection) >= 0.0f ? -1.0f : 1.0f;
        const float DashStrength = CurrentAttackPattern == EEclipseBossAttackPattern::RiftStep ? 560.0f : 390.0f;
        LaunchCharacter((SideDirection * SideSign * DashStrength) + (ToPlayer * 100.0f) + FVector(0.0f, 0.0f, 20.0f), true, false);
    }
    else if (CurrentAttackPattern == EEclipseBossAttackPattern::BurrowRush ||
        CurrentAttackPattern == EEclipseBossAttackPattern::ChainDrag ||
        CurrentAttackPattern == EEclipseBossAttackPattern::SovereignRend)
    {
        const float RushStrength = CurrentAttackPattern == EEclipseBossAttackPattern::BurrowRush ? 470.0f :
            (CurrentAttackPattern == EEclipseBossAttackPattern::ChainDrag ? 300.0f : 420.0f);
        LaunchCharacter(ToPlayer * RushStrength + FVector(0.0f, 0.0f, 25.0f), true, false);
    }
    else if (CurrentAttackPattern == EEclipseBossAttackPattern::StormDive)
    {
        LaunchCharacter(ToPlayer * 300.0f + FVector(0.0f, 0.0f, 470.0f), true, false);
    }
    TelegraphTarget = Player;
    bAttackTelegraphActive = true;
    AttackTelegraphDisplayRemaining = Warning;
    OnBossAttackTelegraphStarted(CurrentAttackPattern, Warning, CurrentPhase);

    // In notify mode the montage notify resolves the hit; this watchdog prevents a missing
    // or incorrectly placed notify from leaving the boss permanently stuck in telegraph state.
    const float ResolveDelay = bUseAnimationNotifiesForAttacks
        ? Warning + FMath::Clamp(AnimationNotifyFallbackGrace, 0.2f, 3.0f)
        : Warning;
    GetWorldTimerManager().SetTimer(
        BossAttackTelegraphTimer, this, &AEclipseBossBase::ResolveTelegraphedAttack, ResolveDelay, false);
}

void AEclipseBossBase::NotifyBossAttackImpact()
{
    if (!bAttackTelegraphActive || !bUseAnimationNotifiesForAttacks) return;
    GetWorldTimerManager().ClearTimer(BossAttackTelegraphTimer);
    ResolveTelegraphedAttack();
}

void AEclipseBossBase::ResolveTelegraphedAttack()
{
    bAttackTelegraphActive = false;
    AttackTelegraphDisplayRemaining = 0.0f;
    AEclipseCharacter* Player = TelegraphTarget.Get();
    TelegraphTarget.Reset();
    bool bHitTarget = false;

    if (CurrentHealth > 0.0f && IsValid(Player) && Player->GetHealthPercent() > 0.0f)
    {
        float Range = AttackRange + 35.0f;
        float HalfWidth = 85.0f;
        float DamageMultiplier = 1.0f;
        bool bGroundArea = false;

        switch (CurrentAttackPattern)
        {
        case EEclipseBossAttackPattern::QuickStrike:
            Range = AttackRange + 45.0f;
            DamageMultiplier = 0.85f;
            HalfWidth = 90.0f;
            break;
        case EEclipseBossAttackPattern::HeavyImpact:
            Range = AttackRange + 65.0f;
            DamageMultiplier = 1.30f;
            HalfWidth = 125.0f;
            break;
        case EEclipseBossAttackPattern::Lunge:
            Range = AttackRange + 150.0f;
            DamageMultiplier = 1.15f;
            HalfWidth = 62.0f;
            break;
        case EEclipseBossAttackPattern::PommelCheck:
            Range = 155.0f;
            DamageMultiplier = 0.72f;
            HalfWidth = 105.0f;
            break;
        case EEclipseBossAttackPattern::ShieldFeint:
            Range = AttackRange + 40.0f;
            DamageMultiplier = 1.08f;
            HalfWidth = 100.0f;
            break;
        case EEclipseBossAttackPattern::CrossingStep:
            Range = AttackRange + 75.0f;
            DamageMultiplier = 1.12f;
            HalfWidth = 78.0f;
            break;
        case EEclipseBossAttackPattern::StandardBreaker:
            Range = AttackRange + 85.0f;
            DamageMultiplier = 1.38f;
            HalfWidth = 135.0f;
            break;
        case EEclipseBossAttackPattern::FallingStandard:
            Range = 310.0f;
            DamageMultiplier = 1.42f;
            HalfWidth = 190.0f;
            bGroundArea = true;
            break;
        case EEclipseBossAttackPattern::ThreefoldOath:
            Range = AttackRange + 80.0f;
            DamageMultiplier = 1.52f;
            HalfWidth = 115.0f;
            break;
        case EEclipseBossAttackPattern::LastCommand:
            Range = 390.0f;
            DamageMultiplier = 1.62f;
            HalfWidth = 235.0f;
            bGroundArea = true;
            break;
        case EEclipseBossAttackPattern::BurrowRush:
            Range = AttackRange + 250.0f; DamageMultiplier = 1.22f; HalfWidth = 105.0f; break;
        case EEclipseBossAttackPattern::BogSlam:
            Range = 360.0f; DamageMultiplier = 1.48f; HalfWidth = 210.0f; bGroundArea = true; break;
        case EEclipseBossAttackPattern::RootSnare:
            Range = 470.0f; DamageMultiplier = 0.92f; HalfWidth = 165.0f; break;
        case EEclipseBossAttackPattern::BellQuake:
            Range = 440.0f; DamageMultiplier = 1.58f; HalfWidth = 255.0f; bGroundArea = true; break;
        case EEclipseBossAttackPattern::ChainDrag:
            Range = AttackRange + 180.0f; DamageMultiplier = 1.30f; HalfWidth = 115.0f; break;
        case EEclipseBossAttackPattern::Starfall:
            Range = 760.0f; DamageMultiplier = 1.32f; HalfWidth = 235.0f; bGroundArea = true; break;
        case EEclipseBossAttackPattern::RiftStep:
            Range = 300.0f; DamageMultiplier = 1.18f; HalfWidth = 145.0f; break;
        case EEclipseBossAttackPattern::StormDive:
            Range = 560.0f; DamageMultiplier = 1.68f; HalfWidth = 225.0f; bGroundArea = true; break;
        case EEclipseBossAttackPattern::TempestBreath:
            Range = 760.0f; DamageMultiplier = 1.24f; HalfWidth = 190.0f; break;
        case EEclipseBossAttackPattern::SovereignRend:
            Range = AttackRange + 150.0f; DamageMultiplier = 1.52f; HalfWidth = 175.0f; break;
        case EEclipseBossAttackPattern::EclipseNova:
            Range = 520.0f; DamageMultiplier = 1.82f; HalfWidth = 310.0f; bGroundArea = true; break;
        case EEclipseBossAttackPattern::ArcaneBurst:
            Range = 900.0f;
            DamageMultiplier = 1.0f;
            HalfWidth = 260.0f;
            break;
        case EEclipseBossAttackPattern::WingSweep:
            Range = 900.0f;
            DamageMultiplier = 1.25f;
            HalfWidth = 300.0f;
            break;
        case EEclipseBossAttackPattern::EclipseWave:
            Range = 980.0f;
            DamageMultiplier = CurrentPhase >= 3 ? 1.65f : 1.4f;
            HalfWidth = 320.0f;
            break;
        default:
            break;
        }

        if (CurrentAttackPattern == EEclipseBossAttackPattern::Lunge)
        {
            // A committed forward burst; CharacterMovement collision prevents a direct teleport through geometry.
            const FVector LungeDirection = GetActorForwardVector();
            LaunchCharacter(LungeDirection * 520.0f + FVector(0.0f, 0.0f, 35.0f), true, false);
        }

        bHitTarget = TraceBossAttack(Player, Range, HalfWidth, DamageMultiplier, bGroundArea);
        if (bHitTarget && CurrentAttackPattern == EEclipseBossAttackPattern::RootSnare)
            Player->ApplyMovementSlow(0.58f, 2.4f);
        if (CurrentAttackPattern == EEclipseBossAttackPattern::ThreefoldOath)
        {
            ThreefoldHitsRemaining = 2;
            GetWorldTimerManager().SetTimer(ThreefoldFollowupTimer, this, &AEclipseBossBase::ResolveThreefoldFollowup, 0.30f, true);
        }
    }
    OnBossAttackResolved(CurrentAttackPattern, bHitTarget);
    if (CurrentAttackPattern != EEclipseBossAttackPattern::ThreefoldOath)
        BeginAttackRecovery(GetAttackRecoveryDuration());
}

void AEclipseBossBase::ResolveThreefoldFollowup()
{
    AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (CurrentHealth <= 0.0f || !IsValid(Player) || Player->GetHealthPercent() <= 0.0f || ThreefoldHitsRemaining <= 0)
    {
        GetWorldTimerManager().ClearTimer(ThreefoldFollowupTimer);
        ThreefoldHitsRemaining = 0;
        return;
    }

    const bool bHit = TraceBossAttack(Player, AttackRange + 80.0f, 115.0f, 0.58f, false);
    --ThreefoldHitsRemaining;
    OnBossAttackResolved(EEclipseBossAttackPattern::ThreefoldOath, bHit);
    if (ThreefoldHitsRemaining <= 0)
    {
        GetWorldTimerManager().ClearTimer(ThreefoldFollowupTimer);
        BeginAttackRecovery(GetAttackRecoveryDuration());
    }
}

float AEclipseBossBase::GetAttackRecoveryDuration() const
{
    float Recovery = 0.72f;
    switch (CurrentAttackPattern)
    {
    case EEclipseBossAttackPattern::QuickStrike: Recovery = 0.58f; break;
    case EEclipseBossAttackPattern::HeavyImpact: Recovery = 1.05f; break;
    case EEclipseBossAttackPattern::Lunge: Recovery = 1.18f; break;
    case EEclipseBossAttackPattern::PommelCheck: Recovery = 0.82f; break;
    case EEclipseBossAttackPattern::ShieldFeint: Recovery = 0.92f; break;
    case EEclipseBossAttackPattern::CrossingStep: Recovery = 0.88f; break;
    case EEclipseBossAttackPattern::StandardBreaker: Recovery = 1.22f; break;
    case EEclipseBossAttackPattern::FallingStandard: Recovery = 1.30f; break;
    case EEclipseBossAttackPattern::ThreefoldOath: Recovery = 1.42f; break;
    case EEclipseBossAttackPattern::LastCommand: Recovery = 1.65f; break;
    case EEclipseBossAttackPattern::ArcaneBurst: Recovery = 1.00f; break;
    case EEclipseBossAttackPattern::WingSweep: Recovery = 1.15f; break;
    case EEclipseBossAttackPattern::EclipseWave: Recovery = 1.35f; break;
    case EEclipseBossAttackPattern::BurrowRush: Recovery = 1.12f; break;
    case EEclipseBossAttackPattern::BogSlam: Recovery = 1.38f; break;
    case EEclipseBossAttackPattern::RootSnare: Recovery = 1.05f; break;
    case EEclipseBossAttackPattern::BellQuake: Recovery = 1.62f; break;
    case EEclipseBossAttackPattern::ChainDrag: Recovery = 1.34f; break;
    case EEclipseBossAttackPattern::Starfall: Recovery = 1.42f; break;
    case EEclipseBossAttackPattern::RiftStep: Recovery = 0.82f; break;
    case EEclipseBossAttackPattern::StormDive: Recovery = 1.55f; break;
    case EEclipseBossAttackPattern::TempestBreath: Recovery = 1.30f; break;
    case EEclipseBossAttackPattern::SovereignRend: Recovery = 1.48f; break;
    case EEclipseBossAttackPattern::EclipseNova: Recovery = 1.82f; break;
    default: break;
    }
    if (CurrentPhase == 1) Recovery *= 1.08f;
    else if (CurrentPhase == 3) Recovery *= 0.92f;
    return FMath::Clamp(Recovery, 0.45f, 1.85f);
}

void AEclipseBossBase::BeginAttackRecovery(float RecoverySeconds)
{
    if (!GetWorld() || !bEncounterActive) return;
    bAttackRecoveryActive = true;
    GetWorldTimerManager().SetTimer(BossAttackRecoveryTimer, this, &AEclipseBossBase::EndAttackRecovery, FMath::Max(0.1f, RecoverySeconds), false);
}

void AEclipseBossBase::EndAttackRecovery()
{
    bAttackRecoveryActive = false;
}

bool AEclipseBossBase::TraceBossAttack(AEclipseCharacter* Player, float Range, float HalfWidth, float DamageMultiplier, bool bGroundArea) const
{
    if (!Player || !GetWorld()) return false;

    FCollisionQueryParams Params(SCENE_QUERY_STAT(EclipseBossAttackTrace), false, this);
    Params.AddIgnoredActor(this);

    const FVector Forward = GetActorForwardVector();
    FVector Center;
    FQuat Rotation = FRotationMatrix::MakeFromX(Forward).ToQuat();
    FCollisionShape Shape;

    if (bGroundArea)
    {
        Center = GetActorLocation() + Forward * (Range * 0.48f) + FVector(0.0f, 0.0f, 55.0f);
        Rotation = FQuat::Identity;
        Shape = FCollisionShape::MakeSphere(HalfWidth);
    }
    else
    {
        const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 65.0f) + Forward * 65.0f;
        const FVector End = Start + Forward * Range;
        Center = (Start + End) * 0.5f;
        Shape = FCollisionShape::MakeBox(FVector(Range * 0.5f, HalfWidth, 85.0f));
    }

    TArray<FOverlapResult> Overlaps;
    const bool bOverlapping = GetWorld()->OverlapMultiByChannel(
        Overlaps, Center, Rotation, ECC_Pawn, Shape, Params);

    bool bHit = false;
    if (bOverlapping)
    {
        for (const FOverlapResult& Result : Overlaps)
        {
            if (Result.GetActor() == Player)
            {
                bHit = true;
                break;
            }
        }
    }

    if (bHit && HasBossLineOfSight(Player))
        UGameplayStatics::ApplyDamage(Player, AttackDamage * DamageMultiplier, GetController(), const_cast<AEclipseBossBase*>(this), UDamageType::StaticClass());
    else
        bHit = false;

    return bHit;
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
    GetWorldTimerManager().ClearTimer(ThreefoldFollowupTimer);
    ThreefoldHitsRemaining = 0;
    CancelAttackTelegraph();
    AEclipseEnemyBase::CancelEnemyAttackTelegraph();
}

void AEclipseBossBase::CancelAttackTelegraph()
{
    if (GetWorld()) GetWorldTimerManager().ClearTimer(BossAttackTelegraphTimer);
    if (bAttackTelegraphActive)
    {
        bAttackTelegraphActive = false;
        AttackTelegraphDisplayRemaining = 0.0f;
        TelegraphTarget.Reset();
        OnBossAttackTelegraphCancelled();
    }
}

float AEclipseBossBase::GetAttackTelegraphRemaining() const
{
    return AttackTelegraphDisplayRemaining;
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
    case EEclipseBossAttackPattern::PommelCheck: return FText::FromString(TEXT("POMMEL CHECK"));
    case EEclipseBossAttackPattern::ShieldFeint: return FText::FromString(TEXT("SHIELD FEINT"));
    case EEclipseBossAttackPattern::CrossingStep: return FText::FromString(TEXT("CROSSING STEP"));
    case EEclipseBossAttackPattern::StandardBreaker: return FText::FromString(TEXT("STANDARD BREAKER"));
    case EEclipseBossAttackPattern::FallingStandard: return FText::FromString(TEXT("FALLING STANDARD"));
    case EEclipseBossAttackPattern::ThreefoldOath: return FText::FromString(TEXT("THREEFOLD OATH"));
    case EEclipseBossAttackPattern::LastCommand: return FText::FromString(TEXT("LAST COMMAND"));
    case EEclipseBossAttackPattern::BurrowRush: return FText::FromString(TEXT("BURROW RUSH"));
    case EEclipseBossAttackPattern::BogSlam: return FText::FromString(TEXT("BOG SLAM"));
    case EEclipseBossAttackPattern::RootSnare: return FText::FromString(TEXT("ROOT SNARE"));
    case EEclipseBossAttackPattern::BellQuake: return FText::FromString(TEXT("BELL QUAKE"));
    case EEclipseBossAttackPattern::ChainDrag: return FText::FromString(TEXT("CHAIN DRAG"));
    case EEclipseBossAttackPattern::Starfall: return FText::FromString(TEXT("STARFALL"));
    case EEclipseBossAttackPattern::RiftStep: return FText::FromString(TEXT("RIFT STEP"));
    case EEclipseBossAttackPattern::StormDive: return FText::FromString(TEXT("STORM DIVE"));
    case EEclipseBossAttackPattern::TempestBreath: return FText::FromString(TEXT("TEMPEST BREATH"));
    case EEclipseBossAttackPattern::SovereignRend: return FText::FromString(TEXT("SOVEREIGN REND"));
    case EEclipseBossAttackPattern::EclipseNova: return FText::FromString(TEXT("ECLIPSE NOVA"));
    default: return FText::FromString(TEXT("INCOMING"));
    }
}

float AEclipseBossBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    const float PreviousHealth = CurrentHealth;
    const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (PreviousHealth > 0.0f && CurrentHealth <= 0.0f)
    {
        GetWorldTimerManager().ClearTimer(BossPhaseTransitionTimer);
        bPhaseTransitionActive = false;
        GetWorldTimerManager().ClearTimer(ThreefoldFollowupTimer);
        ThreefoldHitsRemaining = 0;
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
