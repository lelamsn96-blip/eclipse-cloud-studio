#include "EclipseWorldStateLibrary.h"
#include "EclipseSaveGame.h"
#include "EclipseWorldStateActor.h"
#include "EclipseCheckpoint.h"
#include "EclipseBossBase.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"

namespace
{
    UEclipseSaveGame* LoadWorldSave()
    {
        if (!UGameplayStatics::DoesSaveGameExist(TEXT("EclipseSaveSlot"), 0))
            return nullptr;
        return Cast<UEclipseSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("EclipseSaveSlot"), 0));
    }

    bool ContainsKey(const TArray<FName>& Keys, FName Key)
    {
        return !Key.IsNone() && Keys.Contains(Key);
    }

}

bool UEclipseWorldStateLibrary::IsBossDefeated(FName Key)
{
    const UEclipseSaveGame* Save = LoadWorldSave();
    return Save && ContainsKey(Save->DefeatedBossKeys, Key);
}

bool UEclipseWorldStateLibrary::IsShortcutUnlocked(FName Key)
{
    const UEclipseSaveGame* Save = LoadWorldSave();
    return Save && ContainsKey(Save->UnlockedShortcutKeys, Key);
}

bool UEclipseWorldStateLibrary::IsLandmarkDiscovered(FName Key)
{
    const UEclipseSaveGame* Save = LoadWorldSave();
    return Save && ContainsKey(Save->DiscoveredLandmarkKeys, Key);
}

bool UEclipseWorldStateLibrary::IsRegionDiscovered(FName Key)
{
    const UEclipseSaveGame* Save = LoadWorldSave();
    return Save && ContainsKey(Save->DiscoveredRegionKeys, Key);
}

bool UEclipseWorldStateLibrary::IsCheckpointDiscovered(FName Key)
{
    const UEclipseSaveGame* Save = LoadWorldSave();
    return Save && ContainsKey(Save->DiscoveredCheckpointKeys, Key);
}

bool UEclipseWorldStateLibrary::IsBossDiscovered(FName Key)
{
    const UEclipseSaveGame* Save = LoadWorldSave();
    return Save && ContainsKey(Save->DiscoveredBossKeys, Key);
}

bool UEclipseWorldStateLibrary::SetBossDefeated(FName Key)
{
    UEclipseSaveGame* Save = LoadWorldSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save || Key.IsNone()) return false;
    Save->DefeatedBossKeys.AddUnique(Key);
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
}

bool UEclipseWorldStateLibrary::SetShortcutUnlocked(FName Key)
{
    UEclipseSaveGame* Save = LoadWorldSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save || Key.IsNone()) return false;
    Save->UnlockedShortcutKeys.AddUnique(Key);
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
}

bool UEclipseWorldStateLibrary::SetLandmarkDiscovered(FName Key)
{
    UEclipseSaveGame* Save = LoadWorldSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save || Key.IsNone()) return false;
    Save->DiscoveredLandmarkKeys.AddUnique(Key);
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
}

bool UEclipseWorldStateLibrary::SetRegionDiscovered(FName Key)
{
    UEclipseSaveGame* Save = LoadWorldSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save || Key.IsNone()) return false;
    Save->DiscoveredRegionKeys.AddUnique(Key);
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
}


bool UEclipseWorldStateLibrary::SetCheckpointDiscovered(FName Key)
{
    UEclipseSaveGame* Save = LoadWorldSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save || Key.IsNone()) return false;
    Save->DiscoveredCheckpointKeys.AddUnique(Key);
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
}

bool UEclipseWorldStateLibrary::SetBossDiscovered(FName Key)
{
    UEclipseSaveGame* Save = LoadWorldSave();
    if (!Save) Save = Cast<UEclipseSaveGame>(UGameplayStatics::CreateSaveGameObject(UEclipseSaveGame::StaticClass()));
    if (!Save || Key.IsNone()) return false;
    Save->DiscoveredBossKeys.AddUnique(Key);
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("EclipseSaveSlot"), 0);
}

FVector2D UEclipseWorldStateLibrary::ProjectWorldPositionToMap(FVector WorldPosition, FVector2D MapMinXY, FVector2D MapSizeXY)
{
    const float SafeWidth = FMath::Max(1.0f, MapSizeXY.X);
    const float SafeHeight = FMath::Max(1.0f, MapSizeXY.Y);
    return FVector2D(
        FMath::Clamp((WorldPosition.X - MapMinXY.X) / SafeWidth, 0.0f, 1.0f),
        1.0f - FMath::Clamp((WorldPosition.Y - MapMinXY.Y) / SafeHeight, 0.0f, 1.0f)
    );
}

TArray<FEclipseWorldMapMarkerData> UEclipseWorldStateLibrary::GetDiscoveredMapMarkers(const UObject* WorldContextObject, FVector2D MapMinXY, FVector2D MapSizeXY)
{
    TArray<FEclipseWorldMapMarkerData> Markers;
    if (!WorldContextObject) return Markers;
    UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull) : nullptr;
    if (!World) return Markers;

    for (TActorIterator<AEclipseWorldStateActor> It(World); It; ++It)
    {
        const AEclipseWorldStateActor* StateActor = *It;
        if (!IsValid(StateActor)) continue;
        const FName Key = StateActor->GetPersistentKey();
        FEclipseWorldMapMarkerData Marker;
        Marker.Key = Key;
        Marker.DisplayName = StateActor->GetDiscoveryDisplayName().IsEmpty()
            ? FText::FromName(Key) : StateActor->GetDiscoveryDisplayName();
        Marker.WorldLocation = StateActor->GetActorLocation();
        Marker.NormalizedPosition = ProjectWorldPositionToMap(Marker.WorldLocation, MapMinXY, MapSizeXY);
        const FVector RegionExtent = StateActor->GetActivationExtent();
        Marker.NormalizedHalfExtent = FVector2D(
            RegionExtent.X / FMath::Max(1.0f, MapSizeXY.X),
            RegionExtent.Y / FMath::Max(1.0f, MapSizeXY.Y));

        switch (StateActor->GetWorldStateActorType())
        {
        case EEclipseWorldStateActorType::Region:
            if (!IsRegionDiscovered(Key)) continue;
            Marker.Type = EEclipseWorldMapMarkerType::Region;
            {
                const FVector Extent = StateActor->GetActivationExtent();
                Marker.NormalizedHalfExtent = FVector2D(
                    FMath::Clamp(Extent.X / FMath::Max(1.0f, MapSizeXY.X), 0.0f, 0.5f),
                    FMath::Clamp(Extent.Y / FMath::Max(1.0f, MapSizeXY.Y), 0.0f, 0.5f));
            }
            break;
        case EEclipseWorldStateActorType::Landmark:
            if (!IsLandmarkDiscovered(Key)) continue;
            Marker.Type = EEclipseWorldMapMarkerType::Landmark;
            break;
        case EEclipseWorldStateActorType::Gate:
            if (!IsBossDefeated(Key) && !IsShortcutUnlocked(Key)) continue;
            Marker.Type = EEclipseWorldMapMarkerType::Gate;
            break;
        case EEclipseWorldStateActorType::Shortcut:
            if (!IsShortcutUnlocked(Key)) continue;
            Marker.Type = EEclipseWorldMapMarkerType::Shortcut;
            break;
        default:
            continue;
        }
        Markers.Add(Marker);
    }

    for (TActorIterator<AEclipseBossBase> It(World); It; ++It)
    {
        const AEclipseBossBase* Boss = *It;
        if (!IsValid(Boss)) continue;
        const FName Key = Boss->GetPersistentBossKey();
        if (!IsBossDiscovered(Key)) continue;
        FEclipseWorldMapMarkerData Marker;
        Marker.Key = Key;
        Marker.DisplayName = Boss->GetBossTitle();
        Marker.Type = EEclipseWorldMapMarkerType::Boss;
        Marker.WorldLocation = Boss->GetActorLocation();
        Marker.NormalizedPosition = ProjectWorldPositionToMap(Marker.WorldLocation, MapMinXY, MapSizeXY);
        Markers.Add(Marker);
    }

    for (TActorIterator<AEclipseCheckpoint> It(World); It; ++It)
    {
        const AEclipseCheckpoint* Checkpoint = *It;
        if (!IsValid(Checkpoint)) continue;
        const FName Key = Checkpoint->GetCheckpointId();
        if (!IsCheckpointDiscovered(Key)) continue;
        FEclipseWorldMapMarkerData Marker;
        Marker.Key = Key;
        Marker.DisplayName = Checkpoint->GetCheckpointDisplayName();
        Marker.Type = EEclipseWorldMapMarkerType::Checkpoint;
        Marker.WorldLocation = Checkpoint->GetActorLocation();
        Marker.NormalizedPosition = ProjectWorldPositionToMap(Marker.WorldLocation, MapMinXY, MapSizeXY);
        Markers.Add(Marker);
    }
    return Markers;
}
