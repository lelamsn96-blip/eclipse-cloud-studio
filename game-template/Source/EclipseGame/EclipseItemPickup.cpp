#include "EclipseItemPickup.h"

#include "Components/SphereComponent.h"
#include "Components/PointLightComponent.h"

AEclipseItemPickup::AEclipseItemPickup()
{
    PrimaryActorTick.bCanEverTick = false;
    PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
    SetRootComponent(PickupSphere);
    PickupSphere->InitSphereRadius(105.0f);
    PickupSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    PickupSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    PickupSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    PickupSphere->SetGenerateOverlapEvents(true);

    PickupGlow = CreateDefaultSubobject<UPointLightComponent>(TEXT("PickupGlow"));
    PickupGlow->SetupAttachment(RootComponent);
    PickupGlow->SetIntensity(1800.0f);
    PickupGlow->SetAttenuationRadius(420.0f);
    PickupGlow->SetLightColor(FLinearColor(0.75f, 0.55f, 0.22f).ToFColor(true));

    PickupSphere->OnComponentBeginOverlap.AddDynamic(this, &AEclipseItemPickup::OnPickupOverlap);
}

void AEclipseItemPickup::BeginPlay()
{
    Super::BeginPlay();
}

void AEclipseItemPickup::InitializePickup(const FEclipseItem& InItem)
{
    ItemData = InItem;
}

void AEclipseItemPickup::OnPickupOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    AEclipseCharacter* Character = Cast<AEclipseCharacter>(OtherActor);
    if (!Character || !Character->AddInventoryItem(ItemData)) return;
    Destroy();
}