#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EclipseWorldStateActor.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EEclipseWorldStateActorType : uint8
{
    Gate,
    Shortcut,
    Landmark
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

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    TObjectPtr<UStaticMeshComponent> WorldVisual;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    TObjectPtr<UBoxComponent> ActivationVolume;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    EEclipseWorldStateActorType ActorType = EEclipseWorldStateActorType::Gate;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    FName PersistentKey = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    FName RequiredBossKey = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    bool bInitiallyUnlocked = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|World State")
    bool bHideVisualWhenOpen = false;

    UFUNCTION(BlueprintImplementableEvent, Category="ECLIPSE|World State")
    void OnWorldStateChanged(bool bIsOpenOrDiscovered);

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
