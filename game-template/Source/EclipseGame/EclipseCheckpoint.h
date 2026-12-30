#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EclipseCheckpoint.generated.h"

class USphereComponent;

UCLASS()
class ECLIPSEGAME_API AEclipseCheckpoint : public AActor
{
    GENERATED_BODY()

public:
    AEclipseCheckpoint();

protected:
    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Checkpoint")
    TObjectPtr<USphereComponent> ActivationSphere;

    UFUNCTION()
    void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);
};