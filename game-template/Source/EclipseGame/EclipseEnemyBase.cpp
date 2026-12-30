#include "EclipseEnemyBase.h"

#include "EclipseCharacter.h"
#include "EclipseItemPickup.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISense_Hearing.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "EngineUtils.h"

AEclipseEnemyBase::AEclipseEnemyBase()
{
    PrimaryActorTick.bCanEverTick = true;
    Tags.AddUnique(FName("Enemy"));
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    GetCharacterMovement()->MaxWalkSpeed = 265.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    CurrentPoise = MaxPoise;
    PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("EnemyPerception"));
    SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("EnemySightConfig"));
    HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("EnemyHearingConfig"));
    ConfigurePerception();
}

void AEclipseEnemyBase::BeginPlay()
{
    Super::BeginPlay();
    InitialSpawnTransform = GetActorTransform();
    PatrolHomeLocation = GetActorLocation();
    PatrolPauseRemaining = FMath::FRandRange(PatrolPauseMin, FMath::Max(PatrolPauseMin, PatrolPauseMax));
    GroupDecisionRefreshRemaining = static_cast<float>(GetUniqueID() % 7) * 0.035f;
    if (PerceptionComponent) PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &AEclipseEnemyBase::HandleTargetPerceptionUpdated);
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
    ConfigurePerception();
}

void AEclipseEnemyBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    CancelEnemyAttackTelegraph();
    GetWorldTimerManager().ClearTimer(StaggerTimerHandle);
    Super::EndPlay(EndPlayReason);
}

void AEclipseEnemyBase::ResetForCheckpoint()
{
    // Defeated enemies remain defeated. Their respawn requires a persistent spawn manager.
    if (CurrentHealth <= 0.0f || !GetWorld()) return;

    CancelEnemyAttackTelegraph();
    GetWorldTimerManager().ClearTimer(StaggerTimerHandle);
    if (AAIController* AI = Cast<AAIController>(GetController()))
        AI->StopMovement();

    SetActorTransform(InitialSpawnTransform, false, nullptr, ETeleportType::TeleportPhysics);
    CurrentHealth = MaxHealth;
    CurrentPoise = MaxPoise;
    PoiseRecoveryDelay = 0.0f;
    AttackTimer = 0.0f;
    EvasionCooldownRemaining = 0.0f;
    GroupDecisionRefreshRemaining = 0.0f;
    CachedGroupTacticalSlot = 0;
    PerceptionMemoryRemaining = 0.0f;
    bHasVisualContact = false;
    bHasHeardPlayer = false;
    bIsInvestigating = false;
    bIsStaggered = false;
    bIsBracing = false;
    bRetreating = false;
    bRetreatSpent = false;
    bAmbushReady = false;
    bAmbushAttackPending = false;
    bPatrolTargetValid = false;
    bPatrolWaiting = false;
    bPatrolMoveIssued = false;
    bRetreatMoveIssued = false;
    PatrolHomeLocation = InitialSpawnTransform.GetLocation();
    PatrolPauseRemaining = FMath::FRandRange(PatrolPauseMin, FMath::Max(PatrolPauseMin, PatrolPauseMax));
    if (AAIController* AI = Cast<AAIController>(GetController()))
        AI->ClearFocus(EAIFocusPriority::Gameplay);
}

void AEclipseEnemyBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!CanRunEnemyBrain() || CurrentHealth <= 0.0f) return;
    if (PoiseRecoveryDelay > 0.0f) PoiseRecoveryDelay = FMath::Max(0.0f, PoiseRecoveryDelay - DeltaSeconds);
    else if (!bIsStaggered && CurrentPoise < MaxPoise) CurrentPoise = FMath::Min(MaxPoise, CurrentPoise + PoiseRecoveryPerSecond * DeltaSeconds);
    if (bIsStaggered || bEnemyAttackTelegraphActive) return;
    if (PerceptionMemoryRemaining > 0.0f) PerceptionMemoryRemaining = FMath::Max(0.0f, PerceptionMemoryRemaining - DeltaSeconds);
    if (PerceptionMemoryRemaining <= 0.0f && !bHasVisualContact) { bHasHeardPlayer = false; bIsInvestigating = false; }
    AttackTimer = FMath::Max(0.0f, AttackTimer - DeltaSeconds);
    EvasionCooldownRemaining = FMath::Max(0.0f, EvasionCooldownRemaining - DeltaSeconds);
    AEclipseCharacter* Player = Cast<AEclipseCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!Player || Player->GetHealthPercent() <= 0.0f) return;
    const bool bCanSeePlayer = bHasVisualContact && HasLineOfSightTo(Player);
    if (bCanSeePlayer && bPatrolMoveIssued)
    {
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        bPatrolMoveIssued = false;
        bPatrolTargetValid = false;
        bPatrolWaiting = false;
    }
    if (!bCanSeePlayer && bRetreating)
    {
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        bRetreating = false;
        bRetreatMoveIssued = false;
        bRetreatSpent = true;
    }
    const FVector ToPlayer = (bCanSeePlayer ? Player->GetActorLocation() : LastKnownPlayerLocation) - GetActorLocation();
    const float Distance = ToPlayer.Size();
    const FVector ToAttackingPlayer = (Player->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    bIsBracing = EnemyBehavior == EEclipseEnemyBehavior::Guardian && bCanSeePlayer && Player->IsAttackStartupActive() &&
        FVector::DotProduct(GetActorForwardVector(), ToAttackingPlayer) > 0.35f;
    if (!bCanSeePlayer && !bIsInvestigating && !bHasHeardPlayer)
    {
        UpdatePatrol(DeltaSeconds);
        return;
    }
    if (!bCanSeePlayer && Distance < 125.0f)
    {
        bIsInvestigating = false;
        UpdatePatrol(DeltaSeconds);
        return;
    }
    if (bCanSeePlayer && TryRetreatFromPlayer(Player, ToPlayer, Distance)) return;
    const FVector TowardPlayer = ToPlayer.GetSafeNormal();
    const FVector SideDirection = FVector::CrossProduct(FVector::UpVector, TowardPlayer).GetSafeNormal();
    const float SideSign = (GetUniqueID() & 1) == 0 ? 1.0f : -1.0f;
    if (bCanSeePlayer && TryEvadePlayerAttack(Player, ToPlayer, Distance)) return;
    GroupDecisionRefreshRemaining -= DeltaSeconds;
    if (GroupDecisionRefreshRemaining <= 0.0f)
    {
        CachedGroupTacticalSlot = GetGroupTacticalSlot(Player);
        // Stagger decisions across actors to avoid every enemy scanning the full group on the same frame.
        GroupDecisionRefreshRemaining = 0.28f + static_cast<float>(GetUniqueID() % 5) * 0.035f;
    }
    const int32 GroupTacticalSlot = CachedGroupTacticalSlot;

    SetActorRotation(FRotator(0.0f, ToPlayer.Rotation().Yaw, 0.0f));

    if (GroupTacticalSlot == 1 || GroupTacticalSlot == 2)
    {
        // The two nearest support fighters take opposite flanking lanes.
        const float FlankSign = GroupTacticalSlot == 1 ? -1.0f : 1.0f;
        AddMovementInput(SideDirection * FlankSign, 0.88f);
        if (Distance > PreferredCombatDistance * 0.88f) AddMovementInput(TowardPlayer, 0.42f);
        else if (Distance < AttackRange * 0.72f) AddMovementInput(-TowardPlayer, 0.42f);
    }
    else if (GroupTacticalSlot >= 3)
    {
        // Reserve/support enemies hold a wider ring; ranged profiles preserve their preferred firing distance.
        const float HoldDistance = EnemyBehavior == EEclipseEnemyBehavior::Ranged
            ? PreferredCombatDistance : FMath::Max(PreferredCombatDistance, 620.0f);
        AddMovementInput(SideDirection * SideSign, EnemyBehavior == EEclipseEnemyBehavior::Ranged ? 0.28f : 0.42f);
        if (Distance > HoldDistance * 1.18f) AddMovementInput(TowardPlayer, 0.40f);
        else if (Distance < HoldDistance * 0.78f) AddMovementInput(-TowardPlayer, 0.48f);
    }
    else switch (EnemyBehavior)
    {
    case EEclipseEnemyBehavior::Flanker:
        if (Distance > AttackRange + 60.0f)
            AddMovementInput(TowardPlayer, 0.78f);
        else if (Distance < AttackRange * 0.72f)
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

    const FVector PlayerToEnemy = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal();
    const bool bPlayerFacingThisEnemy = FVector::DotProduct(Player->GetActorForwardVector(), PlayerToEnemy) > 0.25f;
    const bool bFlankerHasRearOpening = (GroupTacticalSlot == 1 || GroupTacticalSlot == 2) && !bPlayerFacingThisEnemy;
    const bool bReservePunishWindow = GroupTacticalSlot >= 3 &&
        Player->GetStaminaPercent() < 0.16f && Distance <= AttackRange;
    const bool bCanCommitAttack = GroupTacticalSlot == 0 || bFlankerHasRearOpening || bReservePunishWindow;
    if (bCanCommitAttack && bCanSeePlayer && Distance <= AttackRange && AttackTimer <= 0.0f)
    {
        AttackTimer = AttackInterval;
        PerformEnemyAttack(Player);
    }
}



void AEclipseEnemyBase::UpdatePatrol(float DeltaSeconds)
{
    if (!GetWorld() || bHasVisualContact || bIsInvestigating || bHasHeardPlayer || bRetreating) return;
    const float DistanceToTarget = bPatrolTargetValid ? FVector::Dist2D(GetActorLocation(), PatrolTargetLocation) : 0.0f;
    if (bPatrolTargetValid && DistanceToTarget < 110.0f)
    {
        if (!bPatrolWaiting)
        {
            bPatrolWaiting = true;
            PatrolPauseRemaining = FMath::FRandRange(PatrolPauseMin, FMath::Max(PatrolPauseMin, PatrolPauseMax));
            if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        }
        PatrolPauseRemaining = FMath::Max(0.0f, PatrolPauseRemaining - DeltaSeconds);
        if (PatrolPauseRemaining > 0.0f) return;
        bPatrolWaiting = false;
        bPatrolTargetValid = false;
        bPatrolMoveIssued = false;
    }
    if (!bPatrolTargetValid)
    {
        if (PatrolPauseRemaining > 0.0f)
        {
            PatrolPauseRemaining = FMath::Max(0.0f, PatrolPauseRemaining - DeltaSeconds);
            return;
        }
        const float Angle = FMath::FRandRange(0.0f, 2.0f * PI);
        const float Radius = FMath::Sqrt(FMath::FRand()) * PatrolRadius;
        PatrolTargetLocation = PatrolHomeLocation + FVector(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius, 0.0f);
        bPatrolTargetValid = true;
        bPatrolMoveIssued = false;
    }
    if (!bPatrolMoveIssued)
    {
        if (AAIController* AI = Cast<AAIController>(GetController()))
        {
            const EPathFollowingRequestResult::Type Result =
                AI->MoveToLocation(PatrolTargetLocation, 90.0f, true, true, false, false, nullptr, true);
            bPatrolMoveIssued = Result != EPathFollowingRequestResult::Failed;
        }
    }
}

bool AEclipseEnemyBase::TryRetreatFromPlayer(AEclipseCharacter* Player, const FVector& ToPlayer, float Distance)
{
    if (!Player || !bHasVisualContact) return false;
    const bool bRetreatRole = EnemyBehavior == EEclipseEnemyBehavior::Skirmisher ||
        EnemyBehavior == EEclipseEnemyBehavior::Ranged || EnemyBehavior == EEclipseEnemyBehavior::Hunter;
    if (!bRetreatRole || bRetreatSpent) return false;
    if (!bRetreating)
    {
        if (GetHealthPercent() > RetreatHealthThreshold) return false;
        bRetreating = true;
        bRetreatMoveIssued = false;
        RetreatCommitRemaining = 2.8f;
        const FVector Away = (-ToPlayer).GetSafeNormal2D();
        const FVector Side = FVector::CrossProduct(FVector::UpVector, Away).GetSafeNormal();
        const float SideSign = (GetUniqueID() & 1) == 0 ? 1.0f : -1.0f;
        RetreatTargetLocation = GetActorLocation() + Away * RetreatDistance + Side * 260.0f * SideSign;
    }
    RetreatCommitRemaining = FMath::Max(0.0f, RetreatCommitRemaining - GetWorld()->GetDeltaSeconds());
    if (!bRetreatMoveIssued)
    {
        if (AAIController* AI = Cast<AAIController>(GetController()))
        {
            const EPathFollowingRequestResult::Type Result =
                AI->MoveToLocation(RetreatTargetLocation, 100.0f, true, true, false, false, nullptr, true);
            bRetreatMoveIssued = Result != EPathFollowingRequestResult::Failed;
        }
    }
    if (Distance > RetreatDistance * 0.85f || RetreatCommitRemaining <= 0.0f)
    {
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        bRetreating = false;
        bRetreatMoveIssued = false;
        bRetreatSpent = true;
        AttackTimer = FMath::Max(AttackTimer, 1.0f);
    }
    return true;
}

void AEclipseEnemyBase::BeginAmbush(AEclipseCharacter* Player)
{
    if (!Player || bAmbushReady || CurrentHealth <= 0.0f) return;
    const FVector FromPlayerToEnemy = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal();
    const float PlayerFacingEnemy = FVector::DotProduct(Player->GetActorForwardVector(), FromPlayerToEnemy);
    const float Distance = FVector::Dist(Player->GetActorLocation(), GetActorLocation());
    const bool bAmbushProfile = EnemyBehavior == EEclipseEnemyBehavior::Hunter ||
        EnemyBehavior == EEclipseEnemyBehavior::Skirmisher || EnemyRank == EEclipseEnemyRank::Elite;
    if (bAmbushProfile && Distance <= 820.0f && PlayerFacingEnemy < 0.15f)
        bAmbushReady = true;
}

bool AEclipseEnemyBase::TryEvadePlayerAttack(AEclipseCharacter* Player, const FVector& ToPlayer, float Distance)
{
    if (!Player || EvasionCooldownRemaining > 0.0f || Distance > 460.0f) return false;
    if (!Player->IsAttackStartupActive() && !Player->IsHeavyCharging()) return false;

    const FVector ToEnemy = (GetActorLocation() - Player->GetActorLocation()).GetSafeNormal();
    const float PlayerFacing = FVector::DotProduct(Player->GetActorForwardVector(), ToEnemy);
    if (PlayerFacing < 0.30f) return false;

    float Chance = EnemyRank == EEclipseEnemyRank::Elite ? 0.13f : 0.065f;
    switch (EnemyBehavior)
    {
    case EEclipseEnemyBehavior::Hunter: Chance *= 1.45f; break;
    case EEclipseEnemyBehavior::Skirmisher: Chance *= 1.65f; break;
    case EEclipseEnemyBehavior::Guardian: Chance *= 0.35f; break;
    case EEclipseEnemyBehavior::Ranged: Chance *= 1.25f; break;
    default: break;
    }
    if (FMath::FRand() > Chance) return false;

    const FVector Side = FVector::CrossProduct(FVector::UpVector, ToPlayer.GetSafeNormal()).GetSafeNormal();
    const float SideSign = (GetUniqueID() & 1) == 0 ? 1.0f : -1.0f;
    const bool bHeavyIncoming = Player->IsCurrentAttackHeavy();
    // Heavy swings are harder to sidestep safely, so agile enemies retreat more than they circle.
    const float LateralWeight = bHeavyIncoming ? 0.48f : 0.92f;
    const float RetreatWeight = bHeavyIncoming ? 0.88f : 0.34f;
    const FVector EvadeDirection = (Side * SideSign * LateralWeight - ToPlayer.GetSafeNormal() * RetreatWeight).GetSafeNormal();
    const float BaseStrength = EnemyRank == EEclipseEnemyRank::Elite ? 520.0f : 410.0f;
    const float EvadeStrength = BaseStrength * (bHeavyIncoming ? 1.12f : 1.0f);
    LaunchCharacter(EvadeDirection * EvadeStrength + FVector(0.0f, 0.0f, 35.0f), true, false);
    EvasionCooldownRemaining = EnemyRank == EEclipseEnemyRank::Elite ? 1.65f : 2.35f;
    AttackTimer = FMath::Max(AttackTimer, 0.42f);
    return true;
}

int32 AEclipseEnemyBase::GetGroupTacticalSlot(const AEclipseCharacter* Player) const
{
    if (!Player || !GetWorld()) return 0;
    const FVector PlayerLocation = Player->GetActorLocation();
    const float MyDistanceSquared = FVector::DistSquared(GetActorLocation(), PlayerLocation);
    const float GroupRadiusSquared = FMath::Square(950.0f);
    int32 Slot = 0;

    for (TActorIterator<AEclipseEnemyBase> It(GetWorld()); It; ++It)
    {
        const AEclipseEnemyBase* Other = *It;
        if (!IsValid(Other) || Other == this || Other->CurrentHealth <= 0.0f ||
            (!Other->bHasVisualContact && !Other->bIsInvestigating && !Other->bHasHeardPlayer))
            continue;

        const float OtherDistanceSquared = FVector::DistSquared(Other->GetActorLocation(), PlayerLocation);
        if (OtherDistanceSquared > GroupRadiusSquared) continue;

        if (OtherDistanceSquared < MyDistanceSquared ||
            (FMath::IsNearlyEqual(OtherDistanceSquared, MyDistanceSquared) && Other->GetUniqueID() < GetUniqueID()))
            ++Slot;
    }
    return Slot;
}

void AEclipseEnemyBase::ConfigurePerception()
{
    if (!PerceptionComponent || !SightConfig || !HearingConfig) return;
    float SightRange = FMath::Max(100.0f, DetectionRange), LoseSightRange = FMath::Max(DetectionRange + 350.0f, DetectionRange), HearingRange = 2100.0f, PeripheralDegrees = 100.0f;
    if (EnemyRank == EEclipseEnemyRank::Elite) { SightRange *= 1.22f; LoseSightRange *= 1.22f; HearingRange *= 1.25f; }
    switch (EnemyBehavior)
    {
    case EEclipseEnemyBehavior::Hunter: PeripheralDegrees = 125.0f; HearingRange *= 1.35f; break;
    case EEclipseEnemyBehavior::Guardian: SightRange *= 0.82f; PeripheralDegrees = 82.0f; HearingRange *= 0.85f; break;
    case EEclipseEnemyBehavior::Flanker: PeripheralDegrees = 115.0f; break;
    case EEclipseEnemyBehavior::Ranged: SightRange *= 1.18f; PeripheralDegrees = 115.0f; break;
    default: break;
    }
    SightConfig->SightRadius = SightRange;
    SightConfig->LoseSightRadius = FMath::Max(SightRange + 100.0f, LoseSightRange);
    SightConfig->PeripheralVisionAngleDegrees = PeripheralDegrees;
    SightConfig->SetMaxAge(2.0f);
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
    HearingConfig->HearingRange = HearingRange;
    HearingConfig->SetMaxAge(5.0f);
    HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
    HearingConfig->DetectionByAffiliation.bDetectFriendlies = true;
    HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
    PerceptionComponent->ConfigureSense(*SightConfig);
    PerceptionComponent->ConfigureSense(*HearingConfig);
    PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
}

bool AEclipseEnemyBase::HasLineOfSightTo(const AActor* Target) const
{
    if (!Target || !GetWorld()) return false;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(EclipseEnemySight), false, this);
    FHitResult Hit;
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 65.0f);
    const FVector End = Target->GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    return !GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) || Hit.GetActor() == Target;
}

void AEclipseEnemyBase::HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
    AEclipseCharacter* Player = Cast<AEclipseCharacter>(Actor);
    if (!Player || Player->GetHealthPercent() <= 0.0f) return;
    const FAISenseID SightId = UAISense::GetSenseID<UAISense_Sight>();
    const FAISenseID HearingId = UAISense::GetSenseID<UAISense_Hearing>();
    if (Stimulus.Type == SightId)
    {
        const bool bPreviouslySawPlayer = bHasVisualContact;
        bHasVisualContact = Stimulus.WasSuccessfullySensed();
        if (bHasVisualContact)
        {
            if (!bPreviouslySawPlayer) BeginAmbush(Player);
        }
        if (bHasVisualContact)
        {
            LastKnownPlayerLocation = Player->GetActorLocation();
            bIsInvestigating = false;
            bHasHeardPlayer = false;
            PerceptionMemoryRemaining = 10.0f;
            ShareAlertWithNearbyAllies(LastKnownPlayerLocation);
        }
        else { bIsInvestigating = true; PerceptionMemoryRemaining = 8.0f; }
    }
    else if (Stimulus.Type == HearingId && Stimulus.WasSuccessfullySensed())
    {
        LastKnownPlayerLocation = Stimulus.StimulusLocation;
        bHasHeardPlayer = true;
        bIsInvestigating = true;
        PerceptionMemoryRemaining = 7.0f;
        ShareAlertWithNearbyAllies(LastKnownPlayerLocation);
    }
    OnPlayerPerceptionChanged(bHasVisualContact, bHasHeardPlayer, LastKnownPlayerLocation);
}

void AEclipseEnemyBase::ShareAlertWithNearbyAllies(const FVector& AlertLocation)
{
    if (!GetWorld()) return;
    const float AlertRadiusSquared = FMath::Square(AlertShareRadius);

    for (TActorIterator<AEclipseEnemyBase> It(GetWorld()); It; ++It)
    {
        AEclipseEnemyBase* Ally = *It;
        if (!IsValid(Ally) || Ally == this || Ally->CurrentHealth <= 0.0f || Ally->bHasVisualContact)
            continue;
        if (FVector::DistSquared(GetActorLocation(), Ally->GetActorLocation()) > AlertRadiusSquared)
            continue;

        Ally->LastKnownPlayerLocation = AlertLocation;
        Ally->bHasHeardPlayer = true;
        Ally->bIsInvestigating = true;
        Ally->PerceptionMemoryRemaining = FMath::Max(Ally->PerceptionMemoryRemaining, 6.0f);
        Ally->OnPlayerPerceptionChanged(false, true, AlertLocation);
    }
}

void AEclipseEnemyBase::PerformEnemyAttack(AEclipseCharacter* Player)
{
    if (!Player || !GetWorld() || bEnemyAttackTelegraphActive) return;
    const bool bHeavyBeat = (AttackSequenceIndex % 3) == 2;
    // Adapt the next move to the player's currently visible defensive commitment.
    if (bAmbushReady)
        CurrentAttackType = EEclipseEnemyAttackType::Lunge;
    else if (Player->IsGuarding())
        CurrentAttackType = EEclipseEnemyAttackType::Heavy;
    else if (Player->IsDodgeInvulnerable())
        CurrentAttackType = EEclipseEnemyAttackType::Quick;
    else if (Player->GetStaminaPercent() < 0.22f)
        CurrentAttackType = EEclipseEnemyAttackType::Lunge;
    else if (EnemyBehavior == EEclipseEnemyBehavior::Ranged)
        CurrentAttackType = EEclipseEnemyAttackType::RangedBurst;
    else if (EnemyBehavior == EEclipseEnemyBehavior::Flanker || EnemyBehavior == EEclipseEnemyBehavior::Hunter)
        CurrentAttackType = (AttackSequenceIndex % 2) == 1 ? EEclipseEnemyAttackType::Lunge : EEclipseEnemyAttackType::Quick;
    else
        CurrentAttackType = bHeavyBeat ? EEclipseEnemyAttackType::Heavy : EEclipseEnemyAttackType::Quick;

    float WarningSeconds = EnemyRank == EEclipseEnemyRank::Elite ? 0.40f : 0.27f;
    switch (CurrentAttackType)
    {
    case EEclipseEnemyAttackType::Quick: WarningSeconds *= 1.0f; break;
    case EEclipseEnemyAttackType::Heavy: WarningSeconds *= 1.32f; break;
    case EEclipseEnemyAttackType::Lunge: WarningSeconds *= 1.18f; break;
    case EEclipseEnemyAttackType::RangedBurst: WarningSeconds *= 1.62f; break;
    default: break;
    }
    WarningSeconds = FMath::Clamp(WarningSeconds, 0.24f, 0.78f);
    ++AttackSequenceIndex;
    bAmbushAttackPending = bAmbushReady;
    bAmbushReady = false;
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
        float PatternMultiplier = 1.0f;
        float PatternRangeBonus = 0.0f;
        switch (CurrentAttackType)
        {
        case EEclipseEnemyAttackType::Heavy: PatternMultiplier = 1.42f; PatternRangeBonus = 30.0f; break;
        case EEclipseEnemyAttackType::Lunge: PatternMultiplier = 1.18f; PatternRangeBonus = 95.0f; break;
        case EEclipseEnemyAttackType::RangedBurst: PatternMultiplier = 1.22f; PatternRangeBonus = 180.0f; break;
        default: break;
        }
        const float DamageMultiplier = (EnemyRank == EEclipseEnemyRank::Elite ? 1.15f : 1.0f) * PatternMultiplier * (bAmbushAttackPending ? 1.35f : 1.0f);
        if (Distance <= EffectiveRange + PatternRangeBonus && Facing > 0.1f && HasLineOfSightTo(Player))
        {
            UGameplayStatics::ApplyDamage(Player, AttackDamage * DamageMultiplier, GetController(), this, UDamageType::StaticClass());
            bHitTarget = true;
        }
    }
    bAmbushAttackPending = false;
    OnEnemyAttackResolved(CurrentAttackType, bHitTarget);
}

float AEclipseEnemyBase::GetEnemyAttackTelegraphRemaining() const
{
    return GetWorld() ? GetWorldTimerManager().GetTimerRemaining(EnemyAttackTelegraphTimer) : 0.0f;
}

void AEclipseEnemyBase::CancelEnemyAttackTelegraph()
{
    GetWorldTimerManager().ClearTimer(EnemyAttackTelegraphTimer);
    bAmbushAttackPending = false;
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
            AdjustedDamage *= bIsBracing ? 0.42f : 0.62f;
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
