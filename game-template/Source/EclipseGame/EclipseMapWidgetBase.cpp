#include "EclipseMapWidgetBase.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"

void UEclipseMapWidgetBase::NativeConstruct()
{
    Super::NativeConstruct();
    RefreshMapData();
}

void UEclipseMapWidgetBase::RefreshMapData()
{
    CachedMapMarkers = UEclipseWorldStateLibrary::GetDiscoveredMapMarkers(this, MapMinXY, MapSizeXY);

    bHasPlayerMapPosition = false;
    PlayerNormalizedMapPosition = FVector2D::ZeroVector;

    if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0))
    {
        PlayerNormalizedMapPosition = UEclipseWorldStateLibrary::ProjectWorldPositionToMap(
            PlayerPawn->GetActorLocation(), MapMinXY, MapSizeXY);
        bHasPlayerMapPosition = true;
    }

    OnMapDataUpdated(CachedMapMarkers, PlayerNormalizedMapPosition, bHasPlayerMapPosition);
}
