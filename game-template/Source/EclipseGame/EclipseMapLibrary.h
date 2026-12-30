#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "EclipseMapLibrary.generated.h"

UENUM(BlueprintType)
enum class EEclipseMapMarkerType : uint8
{
    Region,
    Landmark
};

USTRUCT(BlueprintType)
struct FEclipseMapMarker
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FName PersistentKey = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FText DisplayName;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    EEclipseMapMarkerType MarkerType = EEclipseMapMarkerType::Region;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FVector WorldLocation = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FVector2D NormalizedMapPosition = FVector2D::ZeroVector;
};

UCLASS()
class ECLIPSEGAME_API UEclipseMapLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    // Returns only region/landmark actors already discovered in the persistent save.
    // MapOrigin is the lower-left world XY corner; MapSize is the world width/height in cm.
    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Map", meta=(WorldContext="WorldContextObject"))
    static void GetDiscoveredMapMarkers(const UObject* WorldContextObject,
        FVector2D MapOrigin, FVector2D MapSize, TArray<FEclipseMapMarker>& OutMarkers);

    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Map", meta=(WorldContext="WorldContextObject"))
    static float GetRegionDiscoveryProgress(const UObject* WorldContextObject,
        int32& OutDiscoveredRegions, int32& OutTotalRegions);

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Map")
    static FVector2D WorldToNormalizedMapPosition(FVector WorldLocation,
        FVector2D MapOrigin, FVector2D MapSize);
};
