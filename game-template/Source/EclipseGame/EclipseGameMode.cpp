#include "EclipseGameMode.h"
#include "EclipseCharacter.h"
#include "EclipseMobileHUD.h"
#include "Blueprint/UserWidget.h"

AEclipseGameMode::AEclipseGameMode()
{
    DefaultPawnClass = AEclipseCharacter::StaticClass();
    HUDClass = nullptr;
}

void AEclipseGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        if (TSubclassOf<UUserWidget> WidgetClass = UEclipseMobileHUD::StaticClass())
        {
            UUserWidget* HUD = CreateWidget<UUserWidget>(PC, WidgetClass);
            if (HUD) HUD->AddToViewport(10);
        }
    }
}