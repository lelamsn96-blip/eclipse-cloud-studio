#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "EclipseWorldStateLibrary.generated.h"

UENUM(BlueprintType)
enum class EEclipseWorldMapMarkerType : uint8
{
    Region,
    Landmark,
    Checkpoint,
    Boss,
    Gate,
    Shortcut
};

USTRUCT(BlueprintType)
struct FEclipseWorldMapMarkerData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FName Key = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FText DisplayName;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    EEclipseWorldMapMarkerType Type = EEclipseWorldMapMarkerType::Landmark;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FVector WorldLocation = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FVector2D NormalizedPosition = FVector2D::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FVector2D NormalizedHalfExtent = FVector2D::ZeroVector;
};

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

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Map")
    static bool IsCheckpointDiscovered(FName Key);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Map")
    static bool IsBossDiscovered(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Map")
    static bool SetBossDiscovered(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Map")
    static bool SetCheckpointDiscovered(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Map", meta=(WorldContext="WorldContextObject"))
    static TArray<FEclipseWorldMapMarkerData> GetDiscoveredMapMarkers(const UObject* WorldContextObject, FVector2D MapMinXY, FVector2D MapSizeXY);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Map")
    static FVector2D ProjectWorldPositionToMap(FVector WorldPosition, FVector2D MapMinXY, FVector2D MapSizeXY);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|World State")
    static bool SetBossDefeated(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|World State")
    static bool SetShortcutUnlocked(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|World State")
    static bool SetLandmarkDiscovered(FName Key);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|World State")
    static bool SetRegionDiscovered(FName Key);
};
