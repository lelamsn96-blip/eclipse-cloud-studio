#include "EclipseWorldStateLibrary.h"
#include "EclipseSaveGame.h"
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
