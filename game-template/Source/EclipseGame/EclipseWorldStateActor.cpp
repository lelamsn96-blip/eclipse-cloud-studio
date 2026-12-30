#include "EclipseWorldStateActor.h"
#include "EclipseWorldStateLibrary.h"
#include "EclipseCharacter.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AEclipseWorldStateActor::AEclipseWorldStateActor()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    RootComponent = SceneRoot;
    WorldVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WorldVisual"));
    WorldVisual->SetupAttachment(SceneRoot);
    WorldVisual->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    WorldVisual->SetCollisionResponseToAllChannels(ECR_Block);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        WorldVisual->SetStaticMesh(CubeMesh.Object);
        WorldVisual->SetRelativeScale3D(FVector(2.0f, 0.35f, 3.0f));
    }

    ActivationVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("ActivationVolume"));
    ActivationVolume->SetupAttachment(RootComponent);
    ActivationVolume->SetBoxExtent(ActivationExtent);
    ActivationVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ActivationVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    ActivationVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    ActivationVolume->SetGenerateOverlapEvents(true);
}

void AEclipseWorldStateActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    if (ActivationVolume)
        ActivationVolume->SetBoxExtent(ActivationExtent);
}

void AEclipseWorldStateActor::BeginPlay()
{
    Super::BeginPlay();
    if (ActivationVolume) ActivationVolume->SetBoxExtent(ActivationExtent);
    ActivationVolume->OnComponentBeginOverlap.AddDynamic(this, &AEclipseWorldStateActor::HandlePlayerEntered);
    if (ActorType == EEclipseWorldStateActorType::Landmark)
        Tags.AddUnique(FName(TEXT("MapLandmark")));
    else if (ActorType == EEclipseWorldStateActorType::Region)
        Tags.AddUnique(FName(TEXT("MapRegion")));
    else if (ActorType == EEclipseWorldStateActorType::Gate)
        Tags.AddUnique(FName(TEXT("MapBossGate")));
    ApplyState();
}

bool AEclipseWorldStateActor::IsRequirementMet() const
{
    return RequiredBossKey.IsNone() || UEclipseWorldStateLibrary::IsBossDefeated(RequiredBossKey);
}

bool AEclipseWorldStateActor::IsOpenOrDiscovered() const
{
    if (ActorType == EEclipseWorldStateActorType::Landmark)
        return UEclipseWorldStateLibrary::IsLandmarkDiscovered(PersistentKey);
    if (ActorType == EEclipseWorldStateActorType::Region)
        return UEclipseWorldStateLibrary::IsRegionDiscovered(PersistentKey);
    return UEclipseWorldStateLibrary::IsShortcutUnlocked(PersistentKey) || bInitiallyUnlocked;
}

void AEclipseWorldStateActor::ApplyState()
{
    const bool bActive = IsOpenOrDiscovered();
    if (ActorType == EEclipseWorldStateActorType::Landmark || ActorType == EEclipseWorldStateActorType::Region)
    {
        WorldVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        WorldVisual->SetHiddenInGame(ActorType == EEclipseWorldStateActorType::Region);
    }
    else
    {
        const bool bPassable = bActive;
        WorldVisual->SetCollisionEnabled(bPassable ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);
        WorldVisual->SetHiddenInGame(bPassable && bHideVisualWhenOpen);
    }
    OnWorldStateChanged(bActive);
}

void AEclipseWorldStateActor::UnlockOrDiscover()
{
    if (PersistentKey.IsNone()) return;
    if (ActorType == EEclipseWorldStateActorType::Landmark)
        UEclipseWorldStateLibrary::SetLandmarkDiscovered(PersistentKey);
    else if (ActorType == EEclipseWorldStateActorType::Region)
    {
        if (UEclipseWorldStateLibrary::SetRegionDiscovered(PersistentKey))
            OnRegionDiscovered(PersistentKey, DiscoveryDisplayName);
    }
    else if (IsRequirementMet())
        UEclipseWorldStateLibrary::SetShortcutUnlocked(PersistentKey);
    ApplyState();
}

void AEclipseWorldStateActor::HandlePlayerEntered(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!Cast<AEclipseCharacter>(OtherActor)) return;
    if ((ActorType == EEclipseWorldStateActorType::Landmark || ActorType == EEclipseWorldStateActorType::Region) && !IsOpenOrDiscovered())
        UnlockOrDiscover();
    else if (!IsOpenOrDiscovered())
        UnlockOrDiscover();
}
