#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EclipseCharacter.h"
#include "EclipseMerchant.generated.h"

USTRUCT(BlueprintType)
struct FEclipseMerchantOffer
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FEclipseItem Item;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="0"))
    int32 Price = 0;

    // -1 means unlimited stock.
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Stock = -1;
};

UCLASS()
class ECLIPSEGAME_API AEclipseMerchant : public AActor
{
    GENERATED_BODY()

public:
    AEclipseMerchant();

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Merchant")
    bool PurchaseItem(AEclipseCharacter* Buyer, FName ItemId);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Merchant")
    bool SellItem(AEclipseCharacter* Seller, FName ItemId, int32 Quantity, int32 UnitPrice);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Merchant")
    FString GetOfferList() const;

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Blacksmith")
    bool UpgradeWeapon(AEclipseCharacter* Buyer, FName WeaponItemId, EEclipseWeaponPath Path);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Blacksmith")
    FString GetUpgradeCostDescription(const AEclipseCharacter* Buyer, FName WeaponItemId) const;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Merchant")
    float InteractionRange = 350.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Merchant")
    TArray<FEclipseMerchantOffer> Offers;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Blacksmith")
    FName UpgradeMaterialItemId = TEXT("ember_shard");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Blacksmith", meta=(ClampMin="0"))
    int32 BaseUpgradeEchoesCost = 60;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Blacksmith", meta=(ClampMin="0"))
    int32 EchoesCostPerLevel = 45;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Blacksmith", meta=(ClampMin="1"))
    int32 BaseUpgradeMaterialCost = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Blacksmith", meta=(ClampMin="1"))
    int32 AttackIncreasePerUpgrade = 3;

private:
    UPROPERTY(VisibleAnywhere, Category="ECLIPSE|Merchant")
    TObjectPtr<USceneComponent> SceneRoot;
};
