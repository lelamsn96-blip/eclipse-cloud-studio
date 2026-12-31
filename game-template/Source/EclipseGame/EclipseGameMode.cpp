#include "EclipseGameMode.h"
#include "EclipseCharacter.h"
#include "EclipseEnemyBase.h"
#include "EclipseMobileHUD.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/StaticMesh.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/DirectionalLightComponent.h"
#include "UObject/ConstructorHelpers.h"

AEclipseGameMode::AEclipseGameMode()
{
    DefaultPawnClass = AEclipseCharacter::StaticClass();
}

void AEclipseGameMode::BeginPlay()
{
    Super::BeginPlay();

    BuildRuntimeTestArena();

    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        if (UEclipseMobileHUD* HUD = CreateWidget<UEclipseMobileHUD>(PC, UEclipseMobileHUD::StaticClass()))
        {
            HUD->AddToViewport(10);
        }
    }
}

void AEclipseGameMode::BuildRuntimeTestArena()
{
    UWorld* World = GetWorld();
    if (!World) return;

    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (!CubeMesh) return;

    const auto SpawnBlock = [World, CubeMesh](const FVector& Location, const FVector& Scale)
    {
        AStaticMeshActor* Block = World->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Location, FRotator::ZeroRotator);
        if (!Block) return;
        UStaticMeshComponent* Mesh = Block->GetStaticMeshComponent();
        Mesh->SetStaticMesh(CubeMesh);
        Mesh->SetCollisionProfileName(TEXT("BlockAll"));
        Block->SetActorScale3D(Scale);
    };

    // Temporary greybox arena: 30m x 30m floor, perimeter walls and combat pillars.
    SpawnBlock(FVector(0, 0, -60), FVector(30, 30, 1));
    SpawnBlock(FVector(0, 1500, 180), FVector(30, 1, 4));
    SpawnBlock(FVector(0, -1500, 180), FVector(30, 1, 4));
    SpawnBlock(FVector(1500, 0, 180), FVector(1, 30, 4));
    SpawnBlock(FVector(-1500, 0, 180), FVector(1, 30, 4));

    SpawnBlock(FVector(550, 450, 100), FVector(1.2f, 1.2f, 2));
    SpawnBlock(FVector(-550, 450, 100), FVector(1.2f, 1.2f, 2));
    SpawnBlock(FVector(550, -450, 100), FVector(1.2f, 1.2f, 2));
    SpawnBlock(FVector(-550, -450, 100), FVector(1.2f, 1.2f, 2));

    // One visible AI opponent for the first combat test.
    World->SpawnActor<AEclipseEnemyBase>(
        AEclipseEnemyBase::StaticClass(),
        FVector(720.0f, 0.0f, 100.0f),
        FRotator(0.0f, 180.0f, 0.0f));

    if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>())
    {
        Sun->SetActorRotation(FRotator(-48.0f, -32.0f, 0.0f));
        Sun->GetLightComponent()->SetIntensity(8.0f);
    }
}
