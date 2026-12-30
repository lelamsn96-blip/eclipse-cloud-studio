#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "EclipseWorldStateLibrary.generated.h"

UCLASS()
class ECLIPSEGAME_API UEclipseWorldStateLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    static bool IsBossDefeated(FName Key);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    static bool IsShortcutUnlocked(FName Key);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    static bool IsLandmarkDiscovered(FName Key);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|World State")
    static bool IsRegionDiscovered(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|World State")
    static bool SetBossDefeated(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|World State")
    static bool SetShortcutUnlocked(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|World State")
    static bool SetLandmarkDiscovered(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|World State")
    static bool SetRegionDiscovered(FName Key);
};
