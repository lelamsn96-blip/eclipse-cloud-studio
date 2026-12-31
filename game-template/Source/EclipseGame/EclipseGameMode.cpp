#include "EclipseGameMode.h"
#include "EclipseCharacter.h"
#include "EclipseMobileHUD.h"
#include "EclipseWorldBuilder.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "EngineUtils.h"

AEclipseGameMode::AEclipseGameMode()
{
    DefaultPawnClass = AEclipseCharacter::StaticClass();
}

void AEclipseGameMode::BeginPlay()
{
    Super::BeginPlay();

    // Build a first playable greybox environment in code; replace with authored maps later.
    if (UWorld* World = GetWorld())
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        World->SpawnActor<AEclipseWorldBuilder>(AEclipseWorldBuilder::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);

        for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
        {
            if (APlayerController* Player = It->Get())
            {
                if (APawn* Pawn = Player->GetPawn())
                    Pawn->SetActorLocation(FVector(0.0f, -650.0f, 110.0f), false, nullptr, ETeleportType::TeleportPhysics);
            }
        }
    }

    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        if (UEclipseMobileHUD* HUD = CreateWidget<UEclipseMobileHUD>(PC, UEclipseMobileHUD::StaticClass()))
        {
            HUD->AddToViewport(10);
        }
    }
}
