#pragma once

#include "CoreMinimal.h"
#include "EclipseEnemyBase.h"
#include "EclipseBossBase.generated.h"

UENUM(BlueprintType)
enum class EEclipseBossArchetype : uint8
{
    DreadKnight,
    AshenBeast,
    GraveColossus,
    RiftOracle,
    StormWyvern,
    EclipseSovereign
};

UENUM(BlueprintType)
enum class EEclipseBossAttackPattern : uint8
{
    QuickStrike,
    HeavyImpact,
    Lunge,
    ArcaneBurst,
    WingSweep,
    EclipseWave,
    PommelCheck,
    ShieldFeint,
    CrossingStep,
    StandardBreaker,
    FallingStandard,
    ThreefoldOath,
    LastCommand
};

UCLASS()
class ECLIPSEGAME_API AEclipseBossBase : public AEclipseEnemyBase
{
    GENERATED_BODY()

public:
    AEclipseBossBase();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual bool ShouldRespawnAfterDefeatAtCheckpoint() const override { return false; }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Boss|Encounter")
    void SetBossEncounterActive(bool bActive);

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Boss|Encounter")
    bool IsBossEncounterActive() const { return bEncounterActive; }
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Boss")
    FText GetBossTitle() const { return BossTitle; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Boss")
    int32 GetBossPhase() const { return CurrentPhase; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Boss")
    bool IsFinalBoss() const { return bIsFinalBoss; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Boss|Telegraph")
    bool IsAttackTelegraphActive() const { return bAttackTelegraphActive; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Boss|Telegraph")
    float GetAttackTelegraphRemaining() const;

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Boss|Telegraph")
    FText GetAttackTelegraphLabel() const;

    // Call from an AnimNotify at the exact impact frame when notify-driven attacks are enabled.
    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Boss|Animation")
    void NotifyBossAttackImpact();

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Boss|Weapon Trace")
    void BeginBossWeaponTrace(FName InnerSocket, FName OuterSocket, float DamageMultiplier, float TraceRadius);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Boss|Weapon Trace")
    void TickBossWeaponTrace(FName InnerSocket, FName OuterSocket);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Boss|Weapon Trace")
    void EndBossWeaponTrace();

protected:
    virtual bool CanRunEnemyBrain() const override { return bEncounterActive; }
    virtual void PerformEnemyAttack(AEclipseCharacter* Player) override;
    virtual void CancelEnemyAttackTelegraph() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ECLIPSE|Boss")
    EEclipseBossArchetype BossArchetype = EEclipseBossArchetype::DreadKnight;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ECLIPSE|Boss|Persistence")
    FName PersistentBossKey = NAME_None;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ECLIPSE|Boss")
    FText BossTitle;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ECLIPSE|Boss")
    bool bIsFinalBoss = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ECLIPSE|Boss|Animation")
    bool bUseAnimationNotifiesForAttacks = false;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Boss|Phases", meta = (ClampMin = "0.1", ClampMax = "0.95"))
    float SecondPhaseHealthRatio = 0.65f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Boss|Phases", meta = (ClampMin = "0.05", ClampMax = "0.8"))
    float ThirdPhaseHealthRatio = 0.30f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Boss|Phases")
    float PhaseTwoDamageMultiplier = 1.25f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Boss|Phases")
    float PhaseThreeDamageMultiplier = 1.55f;

    UFUNCTION(BlueprintImplementableEvent, Category = "ECLIPSE|Boss")
    void OnBossPhaseChanged(int32 NewPhase);

    UFUNCTION(BlueprintImplementableEvent, Category = "ECLIPSE|Boss|Telegraph")
    void OnBossAttackTelegraphStarted(EEclipseBossAttackPattern AttackPattern, float WarningSeconds, int32 Phase);

    UFUNCTION(BlueprintImplementableEvent, Category = "ECLIPSE|Boss|Telegraph")
    void OnBossAttackResolved(EEclipseBossAttackPattern AttackPattern, bool bHitTarget);

    UFUNCTION(BlueprintImplementableEvent, Category = "ECLIPSE|Boss|Telegraph")
    void OnBossAttackTelegraphCancelled();

private:
    bool bEncounterActive = true;
    int32 CurrentPhase = 1;
    bool bAttackTelegraphActive = false;
    EEclipseBossAttackPattern CurrentAttackPattern = EEclipseBossAttackPattern::QuickStrike;
    TWeakObjectPtr<AEclipseCharacter> TelegraphTarget;
    FTimerHandle BossAttackTelegraphTimer;
    FTimerHandle ThreefoldFollowupTimer;
    FTimerHandle BossAttackRecoveryTimer;
    int32 ThreefoldHitsRemaining = 0;
    bool bAttackRecoveryActive = false;
    bool bHasPreviousAttackPattern = false;
    EEclipseBossAttackPattern PreviousAttackPattern = EEclipseBossAttackPattern::QuickStrike;
    FVector PreviousPlayerDirection = FVector::ZeroVector;
    float PlayerOrbitDegrees = 0.0f;
    float OrbitObservationSeconds = 0.0f;
    float GuardPunishCooldownRemaining = 0.0f;
    int32 LastObservedCombatActionSerial = 0;
    int32 RecentPlayerAttackCount = 0;
    float AttackPressureMemorySeconds = 0.0f;
    bool bBossWeaponTraceActive = false;
    bool bBossWeaponTraceHitPlayer = false;
    FName BossTraceInnerSocket = NAME_None;
    FName BossTraceOuterSocket = NAME_None;
    FVector PreviousInnerSocketLocation = FVector::ZeroVector;
    FVector PreviousOuterSocketLocation = FVector::ZeroVector;
    float BossWeaponTraceDamageMultiplier = 1.0f;
    float BossWeaponTraceRadius = 12.0f;

    void UpdateBossPhase();
    void BeginAttackTelegraph(AEclipseCharacter* Player);
    void ResolveTelegraphedAttack();
    void ResolveThreefoldFollowup();
    void BeginAttackRecovery(float RecoverySeconds);
    void EndAttackRecovery();
    float GetAttackRecoveryDuration() const;
    bool HasBossLineOfSight(const AActor* Target) const;
    bool TraceBossAttack(AEclipseCharacter* Player, float Range, float HalfWidth, float DamageMultiplier, bool bGroundArea) const;
    void CancelAttackTelegraph();
    EEclipseBossAttackPattern ChooseAttackPattern();
    float GetAttackWarningDuration() const;
};
