#include "EclipseGameMode.h"
#include "EclipseCharacter.h"
#include "EclipseMobileHUD.h"

AEclipseGameMode::AEclipseGameMode()
{
    DefaultPawnClass = AEclipseCharacter::StaticClass();
}

void AEclipseGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        if (UEclipseMobileHUD* HUD = CreateWidget<UEclipseMobileHUD>(PC, UEclipseMobileHUD::StaticClass()))
        {
            HUD->AddToViewport(10);
        }
    }
}
