#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "EclipseCharacter.h"
#include "EclipseSaveGame.generated.h"

UCLASS()
class ECLIPSEGAME_API UEclipseSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    TArray<FEclipseItem> SavedInventory;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    FName SavedWeaponId = NAME_None;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    FName SavedArmorId = NAME_None;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    FName SavedRelicId = NAME_None;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    int32 SavedLevel = 1;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    int32 SavedExperience = 0;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    int32 SavedExperienceToNextLevel = 100;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    int32 SavedEchoes = 0;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    float SavedMaxHealth = 150.0f;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    float SavedMaxStamina = 100.0f;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save|World")
    TArray<FName> DefeatedBossKeys;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save|World")
    TArray<FName> UnlockedShortcutKeys;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save|World")
    TArray<FName> DiscoveredLandmarkKeys;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save|World")
    TArray<FName> DiscoveredRegionKeys;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save|World")
    TArray<FName> DiscoveredCheckpointKeys;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save|World")
    TArray<FName> DiscoveredBossKeys;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save|Settings")
    FName SavedLanguageCode = TEXT("en");

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save|Settings")
    float SavedLookSensitivity = 1.0f;

    UPROPERTY(VisibleAnywhere, Category = "ECLIPSE|Save")
    FTransform SavedCheckpoint = FTransform::Identity;
};