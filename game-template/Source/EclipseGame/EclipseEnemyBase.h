#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EclipseCharacter.h"
#include "Perception/AIPerceptionTypes.h"
#include "EclipseEnemyBase.generated.h"

UENUM(BlueprintType)
enum class EEclipseEnemyRank : uint8
{
    Common,
    Elite
};

UENUM(BlueprintType)
enum class EEclipseEnemyBehavior : uint8
{
    Pursuer,
    Flanker,
    Guardian,
    Hunter,
    Skirmisher,
    Ranged
};

UENUM(BlueprintType)
enum class EEclipseEnemyAttackType : uint8
{
    Quick,
    Heavy,
    Lunge,
    RangedBurst
};

UCLASS()
class ECLIPSEGAME_API AEclipseEnemyBase : public ACharacter
{
    GENERATED_BODY()

public:
    AEclipseEnemyBase();
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void Tick(float DeltaSeconds) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Enemy|Perception") bool HasVisualContact() const { return bHasVisualContact; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Enemy|Perception") FVector GetLastKnownPlayerLocation() const { return LastKnownPlayerLocation; }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Enemy")
    float GetHealthPercent() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Enemy")
    void ApplyPoiseDamage(float Amount);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Enemy|Checkpoint")
    void ResetForCheckpoint();

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Enemy|Checkpoint")
    bool IsDefeated() const { return CurrentHealth <= 0.0f; }
    virtual bool ShouldRespawnAfterDefeatAtCheckpoint() const { return true; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Enemy")
    float GetPoisePercent() const { return MaxPoise > 0.0f ? CurrentPoise / MaxPoise : 0.0f; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Enemy")
    EEclipseEnemyRank GetEnemyRank() const { return EnemyRank; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Enemy|Telegraph")
    bool IsEnemyAttackTelegraphActive() const { return bEnemyAttackTelegraphActive; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Enemy|Telegraph")
    float GetEnemyAttackTelegraphRemaining() const;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ECLIPSE|Enemy|Rank")
    EEclipseEnemyRank EnemyRank = EEclipseEnemyRank::Common;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Rank", meta = (ClampMin = "1.0"))
    float EliteHealthMultiplier = 1.45f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Rank", meta = (ClampMin = "1.0"))
    float EliteDamageMultiplier = 1.3f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Rank", meta = (ClampMin = "1.0"))
    float ElitePoiseMultiplier = 1.5f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ECLIPSE|Enemy|Behavior")
    EEclipseEnemyBehavior EnemyBehavior = EEclipseEnemyBehavior::Pursuer;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Behavior", meta = (ClampMin = "100.0"))
    float PreferredCombatDistance = 460.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Behavior", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float StrafeStrength = 0.68f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Patrol", meta = (ClampMin = "100.0"))
    float PatrolRadius = 850.0f;
    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Patrol", meta = (ClampMin = "0.5"))
    float PatrolPauseMin = 1.5f;
    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Patrol", meta = (ClampMin = "0.5"))
    float PatrolPauseMax = 4.0f;
    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Retreat", meta = (ClampMin = "0.05", ClampMax = "0.8"))
    float RetreatHealthThreshold = 0.18f;
    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Retreat", meta = (ClampMin = "200.0"))
    float RetreatDistance = 1050.0f;

    UFUNCTION(BlueprintImplementableEvent, Category = "ECLIPSE|Enemy|Perception") void OnPlayerPerceptionChanged(bool bCanSeePlayer, bool bHeardPlayer, FVector LastKnownLocation);

    UFUNCTION(BlueprintImplementableEvent, Category = "ECLIPSE|Enemy|Telegraph")
    void OnEnemyAttackTelegraphStarted(EEclipseEnemyAttackType AttackType, float WarningSeconds, bool bIsElite);

    UFUNCTION(BlueprintImplementableEvent, Category = "ECLIPSE|Enemy|Telegraph")
    void OnEnemyAttackResolved(EEclipseEnemyAttackType AttackType, bool bHitTarget);

    virtual void PerformEnemyAttack(class AEclipseCharacter* Player);

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float MaxHealth = 90.0f;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Enemy")
    float CurrentHealth = 90.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float DetectionRange = 3600.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float AttackRange = 155.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float AttackDamage = 12.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float AttackInterval = 1.5f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Perception", meta = (ClampMin = "100.0"))
    float AlertShareRadius = 1250.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Poise")
    float MaxPoise = 60.0f;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Enemy|Poise")
    float CurrentPoise = 60.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Poise")
    float PoiseRecoveryPerSecond = 12.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy|Poise")
    float StaggerDuration = 1.15f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Loot")
    TSubclassOf<class AEclipseItemPickup> LootPickupClass;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Loot")
    FEclipseItem LootItem;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Loot", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float LootDropChance = 0.65f;

private:
    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Enemy|Perception") TObjectPtr<class UAIPerceptionComponent> PerceptionComponent;
    UPROPERTY() TObjectPtr<class UAISenseConfig_Sight> SightConfig;
    UPROPERTY() TObjectPtr<class UAISenseConfig_Hearing> HearingConfig;
    UFUNCTION() void HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
    void ConfigurePerception();
    bool HasLineOfSightTo(const AActor* Target) const;
    void ShareAlertWithNearbyAllies(const FVector& AlertLocation);
    bool ShouldCommitGroupAttack(const AEclipseCharacter* Player) const;
    bool TryEvadePlayerAttack(AEclipseCharacter* Player, const FVector& ToPlayer, float Distance);
    void UpdatePatrol(float DeltaSeconds);
    bool TryRetreatFromPlayer(AEclipseCharacter* Player, const FVector& ToPlayer, float Distance);
    void BeginAmbush(AEclipseCharacter* Player);
    bool bHasVisualContact = false;
    bool bHasHeardPlayer = false;
    bool bIsInvestigating = false;
    FVector LastKnownPlayerLocation = FVector::ZeroVector;
    float PerceptionMemoryRemaining = 0.0f;
    float AttackTimer = 0.0f;
    float EvasionCooldownRemaining = 0.0f;
    float GroupDecisionRefreshRemaining = 0.0f;
    bool bCachedGroupAttacker = false;
    FTransform InitialSpawnTransform = FTransform::Identity;
    FVector PatrolHomeLocation = FVector::ZeroVector;
    FVector PatrolTargetLocation = FVector::ZeroVector;
    float PatrolPauseRemaining = 0.0f;
    float RetreatCommitRemaining = 0.0f;
    FVector RetreatTargetLocation = FVector::ZeroVector;
    bool bPatrolTargetValid = false;
    bool bPatrolWaiting = false;
    bool bPatrolMoveIssued = false;
    bool bRetreatMoveIssued = false;
    bool bAmbushReady = false;
    bool bAmbushAttackPending = false;
    bool bRetreating = false;
    bool bRetreatSpent = false;
    bool bEnemyAttackTelegraphActive = false;
    EEclipseEnemyAttackType CurrentAttackType = EEclipseEnemyAttackType::Quick;
    int32 AttackSequenceIndex = 0;
    TWeakObjectPtr<AEclipseCharacter> TelegraphTarget;
    FTimerHandle EnemyAttackTelegraphTimer;
    float PoiseRecoveryDelay = 0.0f;
    bool bIsStaggered = false;
    bool bIsBracing = false;
    FTimerHandle StaggerTimerHandle;
    void EndStagger();
    void ResolveEnemyAttackTelegraph();

protected:
    virtual bool CanRunEnemyBrain() const { return true; }
    virtual void CancelEnemyAttackTelegraph();
};