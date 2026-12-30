#include "EclipseCheckpoint.h"

#include "EclipseCharacter.h"
#include "Components/SphereComponent.h"

AEclipseCheckpoint::AEclipseCheckpoint()
{
    PrimaryActorTick.bCanEverTick = false;
    ActivationSphere = CreateDefaultSubobject<USphereComponent>(TEXT("ActivationSphere"));
    SetRootComponent(ActivationSphere);
    ActivationSphere->InitSphereRadius(180.0f);
    ActivationSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    ActivationSphere->SetCollisionObjectType(ECC_WorldDynamic);
    ActivationSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    ActivationSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    ActivationSphere->SetGenerateOverlapEvents(true);
    ActivationSphere->OnComponentBeginOverlap.AddDynamic(this, &AEclipseCheckpoint::HandleOverlap);
}

void AEclipseCheckpoint::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (AEclipseCharacter* Player = Cast<AEclipseCharacter>(OtherActor))
    {
        const FVector SafeLocation = GetActorLocation() + FVector(0.0f, 0.0f, 100.0f);
        Player->SetCheckpointTransform(FTransform(GetActorRotation(), SafeLocation, FVector::OneVector));
    }
}
