#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EclipseBossEncounterController.generated.h"

class UBoxComponent;
class AEclipseBossBase;

UENUM(BlueprintType)
enum class EEclipseBossEncounterState : uint8
{
    Dormant,
    Active,
    Defeated
};

UCLASS()
class ECLIPSEGAME_API AEclipseBossEncounterController : public AActor
{
    GENERATED_BODY()

public:
    AEclipseBossEncounterController();

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Boss Encounter")
    EEclipseBossEncounterState GetEncounterState() const { return EncounterState; }

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Boss Encounter")
    void ActivateEncounter();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="ECLIPSE|Boss Encounter")
    TObjectPtr<UBoxComponent> EntranceTrigger;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="ECLIPSE|Boss Encounter")
    TObjectPtr<AEclipseBossBase> Boss;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|Boss Encounter|Persistence")
    FName BossPersistentKey = FName(TEXT("Boss_HollowMarshal"));

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="ECLIPSE|Boss Encounter|Persistence")
    FName DefeatUnlockKey = FName(TEXT("Gate_Cinderwatch_OuterSeal"));

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Boss Encounter")
    EEclipseBossEncounterState EncounterState = EEclipseBossEncounterState::Dormant;

    UFUNCTION(BlueprintImplementableEvent, Category="ECLIPSE|Boss Encounter")
    void OnEncounterStateChanged(EEclipseBossEncounterState NewState);

    UFUNCTION(BlueprintImplementableEvent, Category="ECLIPSE|Boss Encounter")
    void OnArenaSealChanged(bool bSealed);

private:
    UFUNCTION()
    void HandleEntranceOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    void CompleteEncounter();
};
