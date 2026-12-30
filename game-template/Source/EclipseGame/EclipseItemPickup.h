#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EclipseCharacter.h"
#include "EclipseItemPickup.generated.h"

class USphereComponent;
class UPointLightComponent;

UCLASS()
class ECLIPSEGAME_API AEclipseItemPickup : public AActor
{
    GENERATED_BODY()

public:
    AEclipseItemPickup();
    void InitializePickup(const FEclipseItem& InItem);

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USphereComponent> PickupSphere;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UPointLightComponent> PickupGlow;

    UPROPERTY(EditAnywhere, Category = "ECLIPSE|Loot")
    FEclipseItem ItemData;

    UFUNCTION()
    void OnPickupOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};