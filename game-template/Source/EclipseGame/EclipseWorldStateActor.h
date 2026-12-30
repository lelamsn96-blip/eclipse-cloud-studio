#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EclipseWorldStateActor.generated.h"

class UBoxComponent;
class USceneComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EEclipseWorldStateActorType : uint8
{
    Gate,
    Shortcut,
    Landmark,
    Region
};

UCLASS()
class ECLIPSEGAME_API AEclipseWorldStateActor : public AActor
{
    GENERATED_BODY()

public:
    AEclipseWorldStateActor();

    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    FName GetPersistentKey() const { return PersistentKey; }

    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    EEclipseWorldStateActorType GetWorldStateActorType() const { return ActorType; }

    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    FText GetDiscoveryDisplayName() const { return DiscoveryDisplayName; }

    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    FVector GetActivationExtent() const { return ActivationExtent; }

    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    FVector GetActivationExtent() const { return ActivationExtent; }

protected:
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    TObjectPtr<UStaticMeshComponent> WorldVisual;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    TObjectPtr<UBoxComponent> ActivationVolume;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State", meta=(ClampMin="100.0"))
    FVector ActivationExtent = FVector(260.0f, 260.0f, 180.0f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    EEclipseWorldStateActorType ActorType = EEclipseWorldStateActorType::Gate;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    FName PersistentKey = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    FName RequiredBossKey = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    FText DiscoveryDisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    bool bInitiallyUnlocked = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    bool bHideVisualWhenOpen = false;

    UFUNCTION(BlueprintImplementableEvent, Category="ECLIPSE|World State")
    void OnWorldStateChanged(bool bIsOpenOrDiscovered);

    UFUNCTION(BlueprintImplementableEvent, Category="ECLIPSE|World State")
    void OnRegionDiscovered(FName RegionKey, FText DisplayName);

private:
    UFUNCTION()
    void HandlePlayerEntered(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    void ApplyState();
    bool IsRequirementMet() const;
    bool IsOpenOrDiscovered() const;
    void UnlockOrDiscover();
};
