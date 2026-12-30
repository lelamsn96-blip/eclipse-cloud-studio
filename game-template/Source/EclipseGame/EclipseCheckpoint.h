#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EclipseEnemyBase.h"
#include "EclipseCheckpoint.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

USTRUCT()
struct FEclipseCheckpointEnemyRecord
{
    GENERATED_BODY()

    UPROPERTY()
    TSubclassOf<AEclipseEnemyBase> EnemyClass;

    UPROPERTY()
    FTransform SpawnTransform = FTransform::Identity;

    UPROPERTY()
    TWeakObjectPtr<AEclipseEnemyBase> LiveActor;

    UPROPERTY()
    bool bRespawnAfterDefeat = true;
};

UCLASS()
class ECLIPSEGAME_API AEclipseCheckpoint : public AActor
{
    GENERATED_BODY()

public:
    AEclipseCheckpoint();

    UFUNCTION(BlueprintCallable, Category = "ECLIPSE|Checkpoint")
    void RestoreCheckpointEnemies();

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Checkpoint")
    FName GetCheckpointId() const { return CheckpointId; }

    UFUNCTION(BlueprintPure, Category = "ECLIPSE|Checkpoint")
    FText GetCheckpointDisplayName() const { return CheckpointDisplayName.IsEmpty() ? FText::FromName(CheckpointId) : CheckpointDisplayName; }

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category = "ECLIPSE|Checkpoint", meta = (ClampMin = "500.0"))
    float EnemyRespawnCaptureRadius = 4200.0f;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Checkpoint")
    TObjectPtr<USphereComponent> ActivationSphere;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Checkpoint")
    TObjectPtr<UStaticMeshComponent> CheckpointVisual;

    UPROPERTY(EditAnywhere, Category = "ECLIPSE|Checkpoint", meta = (ClampMin = "100.0"))
    float ActivationRadius = 260.0f;

    UPROPERTY(EditAnywhere, Category = "ECLIPSE|Checkpoint")
    FName CheckpointId = TEXT("AM_CP01");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ECLIPSE|Checkpoint")
    FText CheckpointDisplayName;

private:
    UFUNCTION()
    void HandlePlayerEntered(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    UFUNCTION()
    void HandlePlayerLeft(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);

    bool bActivatedDuringVisit = false;
    TArray<FEclipseCheckpointEnemyRecord> EnemyRoster;
    void CaptureEnemyRoster();
    void RestoreEnemyRoster();
};
