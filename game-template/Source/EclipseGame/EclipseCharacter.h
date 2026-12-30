#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EclipseCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UENUM(BlueprintType)
enum class EEclipseItemRarity : uint8
{
    Common,
    Uncommon,
    Rare,
    Epic,
    Legendary,
    Mythic
};

UENUM(BlueprintType)
enum class EEclipseWeaponPath : uint8
{
    Unset,
    Standard,
    Heavy,
    Keen,
    Fire,
    Arcane,
    Lightning
};

UENUM(BlueprintType)
enum class EEclipseWeaponClass : uint8
{
    None,
    StraightSword,
    Greatsword,
    Dagger,
    Spear,
    Axe,
    Hammer,
    CurvedSword
};

USTRUCT(BlueprintType)
struct FEclipseItem
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName ItemId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName Category = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 AttackBonus = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 DefenseBonus = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Upgrade")
    int32 UpgradeLevel = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon")
    EEclipseWeaponClass WeaponClass = EEclipseWeaponClass::None;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon")
    EEclipseWeaponPath WeaponPath = EEclipseWeaponPath::Unset;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon")
    int32 FireDamageBonus = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon")
    int32 ArcaneDamageBonus = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon")
    int32 LightningDamageBonus = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "ECLIPSE|Weapon")
    float StaminaCostMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Quantity = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EEclipseItemRarity Rarity = EEclipseItemRarity::Common;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Weight = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float HealAmount = 0.0f;
};

UCLASS()
class ECLIPSEGAME_API AEclipseCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AEclipseCharacter();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Stamina")
    float GetStaminaPercent() const { return MaxStamina > 0.0f ? CurrentStamina / MaxStamina : 0.0f; }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Health")
    float GetHealthPercent() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Actions")
    void PerformDodge() { Dodge(); }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Actions")
    void ToggleTargetLock() { ToggleLockOn(); }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Combat")
    void RequestAttack();

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Combat")
    void RequestHeavyAttack();

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Combat")
    void TriggerParry();
    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Combat") void ToggleGuard();
    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Combat") void BeginHeavyCharge();
    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Combat") void ReleaseHeavyCharge();
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat") bool IsGuarding() const { return bIsGuarding; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat|Telemetry") float GetGuardHoldSeconds() const { return GuardHoldSeconds; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat|Telemetry") int32 GetCombatActionSerial() const { return CombatActionSerial; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat") bool IsDodgeInvulnerable() const { return bDodgeIFramesActive; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat") bool IsHeavyCharging() const { return bIsHeavyCharging; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat") bool IsAttacking() const { return bAttackInProgress; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat") bool IsAttackStartupActive() const { return bAttackStartupActive; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat") bool IsCurrentAttackHeavy() const { return bCurrentAttackHeavy; }
    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Combat") FVector GetCurrentAttackDirection() const { return LockedTarget.IsValid() ? (LockedTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal() : GetActorForwardVector(); }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Inventory")
    bool AddInventoryItem(const FEclipseItem& Item);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Inventory")
    bool RemoveInventoryItem(FName ItemId, int32 Quantity);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Inventory")
    bool EquipInventoryItem(FName ItemId);

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Upgrade")
    int32 GetWeaponUpgradeLevel(FName ItemId) const;

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Upgrade")
    bool UpgradeWeapon(FName ItemId, int32 EchoesCost, FName MaterialItemId, int32 MaterialCost, EEclipseWeaponPath Path);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Inventory")
    FString GetInventoryDescription() const;

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Inventory")
    FString GetEquipmentDescription() const;

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Inventory")
    float GetInventoryWeight() const;

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Inventory")
    bool UseInventoryItem(FName ItemId);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Progression")
    void AddExperience(int32 Amount);

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Economy")
    int32 GetEchoes() const { return Echoes; }

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Economy")
    bool TrySpendEchoes(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Economy")
    void AddEchoes(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Progression")
    FString GetStatusDescription() const;

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Save")
    void SaveProgress();

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Save")
    void LoadProgress();

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Checkpoint")
    void SetCheckpointTransform(const FTransform& NewCheckpoint);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Checkpoint")
    void RestAtCheckpoint(const FTransform& NewCheckpoint);

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Checkpoint")
    void RespawnAtCheckpoint();

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Status")
    void ApplyMovementSlow(float SpeedMultiplier, float DurationSeconds);

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Status")
    bool IsMovementSlowed() const { return MovementSlowRemaining > 0.0f; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Status")
    float GetMovementSlowRemaining() const { return MovementSlowRemaining; }

    UFUNCTION(BlueprintImplementableEvent, Category = "ECLIPSE|Status")
    void OnMovementSlowChanged(bool bIsSlowed, float RemainingSeconds);

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Health")
    float MaxHealth = 150.0f;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Health")
    float CurrentHealth = 150.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Stamina")
    float MaxStamina = 100.0f;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Stamina")
    float CurrentStamina = 100.0f;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Progression")
    int32 CharacterLevel = 1;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Progression")
    int32 CurrentExperience = 0;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Progression")
    int32 ExperienceToNextLevel = 100;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Progression")
    int32 Echoes = 0;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Stamina")
    float StaminaRegenerationPerSecond = 18.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Dodge")
    float DodgeStaminaCost = 25.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Dodge")
    float DodgeStrength = 720.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|LockOn")
    float LockOnRange = 1800.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Combat")
    float AttackDamage = 28.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Combat")
    float AttackStaminaCost = 18.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Combat")
    float AttackRange = 190.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Combat")
    float AttackCooldown = 0.55f;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Inventory")
    TArray<FEclipseItem> Inventory;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Inventory")
    FName EquippedWeaponId = NAME_None;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Inventory")
    FName EquippedArmorId = NAME_None;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Inventory")
    FName EquippedRelicId = NAME_None;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|LockOn")
    TWeakObjectPtr<AActor> LockedTarget;

    float DodgeCooldownRemaining = 0.0f;
    float AttackCooldownRemaining = 0.0f;

    FTransform CheckpointTransform;
    bool bHasCheckpoint = false;
    bool bIsDead = false;
    FTimerHandle RespawnTimerHandle;

    const FEclipseItem* FindInventoryItem(FName ItemId) const;
    int32 GetEquippedAttackBonus() const;
    int32 GetEquippedDefenseBonus() const;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void Dodge();
    void ToggleLockOn();
    void UpdateLockOn(float DeltaSeconds);
    void ExecuteMeleeAttack(float Damage, float StaminaCost, float Cooldown, float Radius);
    void StartWeaponAttack(bool bHeavyAttack, int32 ComboStep, float ChargeRatio = 0.0f);
    void EndDodgeIFrames();
    void ResolveWeaponAttack();
    void FinishWeaponAttack();
    void OpenComboInputWindow();
    void EndParryWindow();
    void ClearMovementSlow();

    FTimerHandle AttackHitTimerHandle;
    FTimerHandle AttackRecoveryTimerHandle;
    FTimerHandle ComboWindowTimerHandle;
    FTimerHandle ParryWindowTimerHandle;
    FTimerHandle DodgeIFrameTimerHandle;
    bool bAttackInProgress = false;
    bool bAttackStartupActive = false;
    bool bComboInputOpen = false;
    bool bBufferedComboInput = false;
    bool bParryWindowActive = false;
    bool bDodgeIFramesActive = false;
    bool bIsGuarding = false;
    bool bIsHeavyCharging = false;
    float HeavyChargeStartTime = 0.0f;
    float GuardStaminaPerSecond = 16.0f;
    float GuardHoldSeconds = 0.0f;
    float MovementSlowMultiplier = 1.0f;
    float MovementSlowRemaining = 0.0f;
    int32 CombatActionSerial = 0;
    float GuardDamageReduction = 0.68f;
    float ParryCooldownRemaining = 0.0f;
    bool bCurrentAttackHeavy = false;
    int32 CurrentComboStep = 0;
    float PendingAttackDamage = 0.0f;
    float PendingAttackRadius = 0.0f;
    float PendingAttackStartup = 0.0f;
    float PendingAttackRecovery = 0.0f;
    float PendingPoiseDamage = 0.0f;
};