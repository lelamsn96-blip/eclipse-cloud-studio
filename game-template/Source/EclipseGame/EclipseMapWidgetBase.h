#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EclipseWorldStateLibrary.h"
#include "EclipseMapWidgetBase.generated.h"

UCLASS(Abstract, Blueprintable)
class ECLIPSEGAME_API UEclipseMapWidgetBase : public UUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="ECLIPSE|Map")
    void RefreshMapData();

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Map")
    const TArray<FEclipseMapMarkerData>& GetCachedMapMarkers() const { return CachedMapMarkers; }

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Map")
    FVector2D GetPlayerNormalizedMapPosition() const { return PlayerNormalizedMapPosition; }

    UFUNCTION(BlueprintPure, Category="ECLIPSE|Map")
    bool HasPlayerMapPosition() const { return bHasPlayerMapPosition; }

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="ECLIPSE|Map")
    FVector2D MapMinXY = FVector2D(-12000.0f, -9000.0f);

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="ECLIPSE|Map")
    FVector2D MapSizeXY = FVector2D(24000.0f, 18000.0f);

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    TArray<FEclipseMapMarkerData> CachedMapMarkers;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    FVector2D PlayerNormalizedMapPosition = FVector2D::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category="ECLIPSE|Map")
    bool bHasPlayerMapPosition = false;

    virtual void NativeConstruct() override;

    UFUNCTION(BlueprintImplementableEvent, Category="ECLIPSE|Map")
    void OnMapDataUpdated(const TArray<FEclipseMapMarkerData>& Markers, FVector2D PlayerPosition, bool bHasPlayerPosition);
};
