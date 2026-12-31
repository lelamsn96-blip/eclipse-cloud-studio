#include "EclipseWorldBuilder.h"

#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/PointLight.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/PlayerStart.h"

AEclipseWorldBuilder::AEclipseWorldBuilder()
{
    PrimaryActorTick.bCanEverTick = false;
    USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SceneRoot->SetMobility(EComponentMobility::Static);
    RootComponent = SceneRoot;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded()) CubeMesh = CubeAsset.Object;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereAsset.Succeeded()) SphereMesh = SphereAsset.Object;
}

void AEclipseWorldBuilder::BeginPlay()
{
    Super::BeginPlay();
    BuildRuinedSanctuary();
    BuildLighting();

    if (UWorld* World = GetWorld())
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), FVector(0.0f, -650.0f, 110.0f), FRotator(0.0f, 90.0f, 0.0f), Params);
    }
}

void AEclipseWorldBuilder::AddBlock(const FVector& Location, const FVector& Scale, const FRotator& Rotation)
{
    if (!CubeMesh || !GetWorld()) return;

    UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(this);
    if (!Mesh) return;
    Mesh->SetStaticMesh(CubeMesh);
    Mesh->SetMobility(EComponentMobility::Static);
    Mesh->SetWorldLocation(Location);
    Mesh->SetWorldRotation(Rotation);
    Mesh->SetWorldScale3D(Scale);
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    Mesh->RegisterComponent();
    Mesh->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);
}

void AEclipseWorldBuilder::BuildRuinedSanctuary()
{
    // A broad, walkable stone approach and a ruined ceremonial courtyard.
    AddBlock(FVector(0, 0, -70), FVector(42, 42, 1.4f));
    AddBlock(FVector(0, -950, -28), FVector(8, 13, 0.35f));
    AddBlock(FVector(0, 900, -28), FVector(8, 13, 0.35f));

    // Broken side walls.
    AddBlock(FVector(-1550, -150, 80), FVector(1.4f, 10, 2.2f));
    AddBlock(FVector(-1550, 1050, 80), FVector(1.4f, 8, 2.2f));
    AddBlock(FVector(1550, -350, 80), FVector(1.4f, 8, 2.2f));
    AddBlock(FVector(1550, 850, 80), FVector(1.4f, 10, 2.2f));

    // Tall, uneven pillars frame the main route.
    AddBlock(FVector(-650, -100, 210), FVector(1.25f, 1.25f, 2.8f));
    AddBlock(FVector(650, -100, 210), FVector(1.25f, 1.25f, 2.8f));
    AddBlock(FVector(-650, 650, 170), FVector(1.25f, 1.25f, 2.1f));
    AddBlock(FVector(650, 650, 250), FVector(1.25f, 1.25f, 3.2f));
    AddBlock(FVector(-1180, 1350, 160), FVector(1.1f, 1.1f, 2.0f));
    AddBlock(FVector(1180, 1350, 120), FVector(1.1f, 1.1f, 1.6f));

    // A fractured archway and a distant central monolith.
    AddBlock(FVector(-280, 1250, 520), FVector(0.8f, 4.2f, 0.7f), FRotator(0, 0, -8));
    AddBlock(FVector(280, 1250, 520), FVector(0.8f, 4.2f, 0.7f), FRotator(0, 0, 7));
    AddBlock(FVector(0, 2100, 360), FVector(2.0f, 1.4f, 5.0f));
    AddBlock(FVector(0, 2100, 900), FVector(2.8f, 1.8f, 0.35f));

    // Low broken masonry, scattered stones and raised dais.
    AddBlock(FVector(-980, 420, 10), FVector(3.0f, 1.2f, 0.55f), FRotator(0, 12, 4));
    AddBlock(FVector(1030, 250, 15), FVector(2.4f, 1.0f, 0.6f), FRotator(0, -18, -6));
    AddBlock(FVector(-1120, 1120, 5), FVector(2.0f, 1.0f, 0.5f), FRotator(0, 20, 0));
    AddBlock(FVector(900, 1450, 5), FVector(2.5f, 1.0f, 0.5f), FRotator(0, -25, 0));
    AddBlock(FVector(0, 1700, -5), FVector(5.5f, 5.5f, 0.35f));
    AddBlock(FVector(0, 1700, 55), FVector(4.4f, 4.4f, 0.45f));
    AddBlock(FVector(0, 1700, 135), FVector(3.0f, 3.0f, 0.35f));

    // Stone markers along the path.
    for (int32 Index = 0; Index < 7; ++Index)
    {
        const float Y = 250.0f + Index * 230.0f;
        AddBlock(FVector(-210.0f, Y, -5), FVector(0.55f, 0.55f, 0.9f));
        AddBlock(FVector(210.0f, Y + 90.0f, -5), FVector(0.55f, 0.55f, 0.9f));
    }
}

void AEclipseWorldBuilder::BuildLighting()
{
    if (!GetWorld()) return;

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    ADirectionalLight* Sun = GetWorld()->SpawnActor<ADirectionalLight>(
        ADirectionalLight::StaticClass(), FVector(0, 0, 1200), FRotator(-32, -35, 0), Params);
    if (Sun)
    {
        Sun->GetLightComponent()->SetMobility(EComponentMobility::Movable);
        Sun->GetLightComponent()->SetIntensity(2.0f);
        Sun->GetLightComponent()->SetLightColor(FLinearColor(0.62f, 0.68f, 0.82f));
    }

    ASkyLight* Sky = GetWorld()->SpawnActor<ASkyLight>(ASkyLight::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
    if (Sky)
    {
        Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
        Sky->GetLightComponent()->SetIntensity(0.35f);
    }

    APointLight* Beacon = GetWorld()->SpawnActor<APointLight>(
        APointLight::StaticClass(), FVector(0, 1650, 320), FRotator::ZeroRotator, Params);
    if (Beacon)
    {
        Beacon->GetLightComponent()->SetMobility(EComponentMobility::Movable);
        Beacon->GetLightComponent()->SetIntensity(6500.0f);
        Beacon->GetLightComponent()->SetAttenuationRadius(1800.0f);
        Beacon->GetLightComponent()->SetLightColor(FLinearColor(0.18f, 0.42f, 0.85f));
    }
}
