#include "EclipseMapLibrary.h"

#include "EclipseWorldStateActor.h"
#include "Engine/Engine.h"
#include "EclipseWorldStateLibrary.h"
#include "Engine/World.h"
#include "EngineUtils.h"

FVector2D UEclipseMapLibrary::WorldToNormalizedMapPosition(FVector WorldLocation,
    FVector2D MapOrigin, FVector2D MapSize)
{
    const float SafeWidth = FMath::Max(1.0f, MapSize.X);
    const float SafeHeight = FMath::Max(1.0f, MapSize.Y);
    return FVector2D(
        FMath::Clamp((WorldLocation.X - MapOrigin.X) / SafeWidth, 0.0f, 1.0f),
        FMath::Clamp((WorldLocation.Y - MapOrigin.Y) / SafeHeight, 0.0f, 1.0f));
}

void UEclipseMapLibrary::GetDiscoveredMapMarkers(const UObject* WorldContextObject,
    FVector2D MapOrigin, FVector2D MapSize, TArray<FEclipseMapMarker>& OutMarkers)
{
    OutMarkers.Reset();
    if (!IsValid(WorldContextObject)) return;

    UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(
        WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
    if (!World) return;

    for (TActorIterator<AEclipseWorldStateActor> It(World); It; ++It)
    {
        const AEclipseWorldStateActor* MarkerActor = *It;
        if (!IsValid(MarkerActor)) continue;

        const FName Key = MarkerActor->GetPersistentKey();
        const EEclipseWorldStateActorType ActorType = MarkerActor->GetWorldStateActorType();
        bool bDiscovered = false;
        EEclipseMapMarkerType MarkerType = EEclipseMapMarkerType::Region;

        if (ActorType == EEclipseWorldStateActorType::Region)
        {
            bDiscovered = UEclipseWorldStateLibrary::IsRegionDiscovered(Key);
            MarkerType = EEclipseMapMarkerType::Region;
        }
        else if (ActorType == EEclipseWorldStateActorType::Landmark)
        {
            bDiscovered = UEclipseWorldStateLibrary::IsLandmarkDiscovered(Key);
            MarkerType = EEclipseMapMarkerType::Landmark;
        }

        if (!bDiscovered) continue;

        FEclipseMapMarker Marker;
        Marker.PersistentKey = Key;
        Marker.DisplayName = MarkerActor->GetDiscoveryDisplayName();
        if (Marker.DisplayName.IsEmpty())
            Marker.DisplayName = FText::FromName(Key);
        Marker.MarkerType = MarkerType;
        Marker.WorldLocation = MarkerActor->GetActorLocation();
        Marker.NormalizedMapPosition = WorldToNormalizedMapPosition(
            Marker.WorldLocation, MapOrigin, MapSize);
        OutMarkers.Add(Marker);
    }

    OutMarkers.Sort([](const FEclipseMapMarker& A, const FEclipseMapMarker& B)
    {
        if (A.MarkerType != B.MarkerType)
            return static_cast<uint8>(A.MarkerType) < static_cast<uint8>(B.MarkerType);
        return A.PersistentKey.LexicalLess(B.PersistentKey);
    });
}

float UEclipseMapLibrary::GetRegionDiscoveryProgress(const UObject* WorldContextObject,
    int32& OutDiscoveredRegions, int32& OutTotalRegions)
{
    OutDiscoveredRegions = 0;
    OutTotalRegions = 0;
    if (!IsValid(WorldContextObject) || !GEngine) return 0.0f;

    UWorld* World = GEngine->GetWorldFromContextObject(
        WorldContextObject, EGetWorldErrorMode::ReturnNull);
    if (!World) return 0.0f;

    for (TActorIterator<AEclipseWorldStateActor> It(World); It; ++It)
    {
        const AEclipseWorldStateActor* RegionActor = *It;
        if (!IsValid(RegionActor) ||
            RegionActor->GetWorldStateActorType() != EEclipseWorldStateActorType::Region)
            continue;

        ++OutTotalRegions;
        if (UEclipseWorldStateLibrary::IsRegionDiscovered(RegionActor->GetPersistentKey()))
            ++OutDiscoveredRegions;
    }

    return OutTotalRegions > 0
        ? static_cast<float>(OutDiscoveredRegions) / static_cast<float>(OutTotalRegions)
        : 0.0f;
}
