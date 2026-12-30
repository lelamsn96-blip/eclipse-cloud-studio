#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EclipseCharacter.h"
#include "EclipseEnemyBase.generated.h"

UCLASS()
class ECLIPSEGAME_API AEclipseEnemyBase : public ACharacter
{
    GENERATED_BODY()

public:
    AEclipseEnemyBase();
    virtual void Tick(float DeltaSeconds) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Enemy")
    float GetHealthPercent() const { return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f; }

protected:
    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float MaxHealth = 90.0f;

    UPROPERTY(VisibleInstanceOnly, Category = "ECLIPSE|Enemy")
    float CurrentHealth = 90.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float DetectionRange = 1100.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float AttackRange = 155.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float AttackDamage = 12.0f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Enemy")
    float AttackInterval = 1.5f;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Loot")
    TSubclassOf<class AEclipseItemPickup> LootPickupClass;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Loot")
    FEclipseItem LootItem;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|Loot", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float LootDropChance = 0.65f;

private:
    float AttackTimer = 0.0f;
};