#include "EclipseCheckpoint.h"

#include "EclipseCharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AEclipseCheckpoint::AEclipseCheckpoint()
{
    PrimaryActorTick.bCanEverTick = false;

    ActivationSphere = CreateDefaultSubobject<USphereComponent>(TEXT("ActivationSphere"));
    RootComponent = ActivationSphere;
    ActivationSphere->InitSphereRadius(ActivationRadius);
    ActivationSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ActivationSphere->SetCollisionObjectType(ECC_WorldDynamic);
    ActivationSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    ActivationSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    ActivationSphere->SetGenerateOverlapEvents(true);

    CheckpointVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CheckpointVisual"));
    CheckpointVisual->SetupAttachment(RootComponent);
    CheckpointVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(
        TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderMesh.Succeeded())
    {
        CheckpointVisual->SetStaticMesh(CylinderMesh.Object);
        CheckpointVisual->SetRelativeScale3D(FVector(0.85f, 0.85f, 1.65f));
        CheckpointVisual->SetRelativeLocation(FVector(0.0f, 0.0f, 85.0f));
    }

    Tags.AddUnique(FName("MapCheckpoint"));
}

void AEclipseCheckpoint::BeginPlay()
{
    Super::BeginPlay();
    ActivationSphere->SetSphereRadius(ActivationRadius);
    ActivationSphere->OnComponentBeginOverlap.AddDynamic(this, &AEclipseCheckpoint::HandlePlayerEntered);
    ActivationSphere->OnComponentEndOverlap.AddDynamic(this, &AEclipseCheckpoint::HandlePlayerLeft);
}

void AEclipseCheckpoint::HandlePlayerEntered(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (bActivatedDuringVisit) return;

    AEclipseCharacter* Player = Cast<AEclipseCharacter>(OtherActor);
    if (!Player || Player->GetHealthPercent() <= 0.0f) return;

    bActivatedDuringVisit = true;
    Player->RestAtCheckpoint(GetActorTransform());
    UE_LOG(LogTemp, Log, TEXT("ECLIPSE checkpoint activated: %s"), *CheckpointId.ToString());
}

void AEclipseCheckpoint::HandlePlayerLeft(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex)
{
    if (Cast<AEclipseCharacter>(OtherActor))
        bActivatedDuringVisit = false;
}
