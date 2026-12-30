#include "EclipseBossEncounterController.h"

#include "EclipseBossBase.h"
#include "EclipseCharacter.h"
#include "EclipseWorldStateLibrary.h"
#include "Components/BoxComponent.h"

AEclipseBossEncounterController::AEclipseBossEncounterController()
{
    PrimaryActorTick.bCanEverTick = true;

    EntranceTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("EntranceTrigger"));
    RootComponent = EntranceTrigger;
    EntranceTrigger->SetBoxExtent(FVector(350.0f, 500.0f, 220.0f));
    EntranceTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    EntranceTrigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    EntranceTrigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    EntranceTrigger->SetGenerateOverlapEvents(true);
}

void AEclipseBossEncounterController::BeginPlay()
{
    Super::BeginPlay();
    EntranceTrigger->OnComponentBeginOverlap.AddDynamic(this, &AEclipseBossEncounterController::HandleEntranceOverlap);

    // Restore the completed encounter even when the defeated boss actor destroys itself on load.
    if (!BossPersistentKey.IsNone() && UEclipseWorldStateLibrary::IsBossDefeated(BossPersistentKey))
    {
        EncounterState = EEclipseBossEncounterState::Defeated;
        if (!DefeatUnlockKey.IsNone())
            UEclipseWorldStateLibrary::SetShortcutUnlocked(DefeatUnlockKey);
        OnEncounterStateChanged(EncounterState);
        OnArenaSealChanged(false);
        EntranceTrigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        return;
    }

    if (!IsValid(Boss))
    {
        UE_LOG(LogTemp, Warning, TEXT("ECLIPSE boss encounter controller %s has no Boss assigned."), *GetName());
        SetActorTickEnabled(false);
        return;
    }

    if (Boss->IsDefeated())
    {
        CompleteEncounter();
        return;
    }

    Boss->SetBossEncounterActive(false);
    EncounterState = EEclipseBossEncounterState::Dormant;
    OnEncounterStateChanged(EncounterState);
    OnArenaSealChanged(false);
}

void AEclipseBossEncounterController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (EncounterState == EEclipseBossEncounterState::Active && IsValid(Boss) && Boss->IsDefeated())
        CompleteEncounter();
}

void AEclipseBossEncounterController::HandleEntranceOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (Cast<AEclipseCharacter>(OtherActor))
        ActivateEncounter();
}

void AEclipseBossEncounterController::ActivateEncounter()
{
    if (EncounterState != EEclipseBossEncounterState::Dormant || !IsValid(Boss) || Boss->IsDefeated())
        return;

    EncounterState = EEclipseBossEncounterState::Active;
    Boss->SetBossEncounterActive(true);
    OnArenaSealChanged(true);
    OnEncounterStateChanged(EncounterState);
}

void AEclipseBossEncounterController::CompleteEncounter()
{
    if (EncounterState != EEclipseBossEncounterState::Active)
        return;

    EncounterState = EEclipseBossEncounterState::Defeated;
    if (IsValid(Boss))
        Boss->SetBossEncounterActive(false);

    if (!DefeatUnlockKey.IsNone())
        UEclipseWorldStateLibrary::SetShortcutUnlocked(DefeatUnlockKey);

    OnArenaSealChanged(false);
    OnEncounterStateChanged(EncounterState);
    EntranceTrigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
