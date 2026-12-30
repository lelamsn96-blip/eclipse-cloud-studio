#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EclipseCheckpoint.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS()
class ECLIPSEGAME_API AEclipseCheckpoint : public AActor
{
    GENERATED_BODY()

public:
    AEclipseCheckpoint();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Checkpoint")
    TObjectPtr<USphereComponent> ActivationSphere;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Checkpoint")
    TObjectPtr<UStaticMeshComponent> CheckpointVisual;

    UPROPERTY(EditAnywhere, Category = "ECLIPSE|Checkpoint", meta = (ClampMin = "100.0"))
    float ActivationRadius = 260.0f;

    UPROPERTY(EditAnywhere, Category = "ECLIPSE|Checkpoint")
    FName CheckpointId = TEXT("AM_CP01");

private:
    UFUNCTION()
    void HandlePlayerEntered(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandlePlayerLeft(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);

    bool bActivatedDuringVisit = false;
};
