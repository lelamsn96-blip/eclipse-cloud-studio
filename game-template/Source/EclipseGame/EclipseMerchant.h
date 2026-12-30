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

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Merchant")
    float InteractionRange = 350.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="ECLIPSE|Merchant")
    TArray<FEclipseMerchantOffer> Offers;

private:
    UPROPERTY(VisibleAnywhere, Category="ECLIPSE|Merchant")
    TObjectPtr<USceneComponent> SceneRoot;
};
