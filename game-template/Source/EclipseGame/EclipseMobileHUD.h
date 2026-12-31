#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EclipseMobileHUD.generated.h"

class UProgressBar;
class UButton;
class UTextBlock;
class UWidget;
class UCanvasPanel;
class UBorder;

UCLASS()
class ECLIPSEGAME_API UEclipseMobileHUD : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UPROPERTY()
    TObjectPtr<UProgressBar> HealthBar;

    UPROPERTY()
    TObjectPtr<UProgressBar> StaminaBar;

    UPROPERTY() TObjectPtr<UProgressBar> BossHealthBar;
    UPROPERTY() TObjectPtr<UTextBlock> BossTitleText;
    UPROPERTY() TObjectPtr<UTextBlock> BossPhaseText;
    UPROPERTY() TObjectPtr<UTextBlock> BossAttackWarningText;
    UPROPERTY() TObjectPtr<UTextBlock> StatusEffectText;

    UPROPERTY()
    TObjectPtr<UTextBlock> HealthLabel;

    UPROPERTY()
    TObjectPtr<UTextBlock> StaminaLabel;

    UPROPERTY()
    TObjectPtr<UTextBlock> CompassText;

    UPROPERTY()
    TObjectPtr<UButton> DodgeButton;

    UPROPERTY()
    TObjectPtr<UButton> LockOnButton;

    UPROPERTY()
    TObjectPtr<UButton> AttackButton;

    UPROPERTY()
    TObjectPtr<UButton> HeavyAttackButton;

    UPROPERTY()
    TObjectPtr<UButton> ParryButton;
    UPROPERTY() TObjectPtr<UButton> GuardButton;

    UPROPERTY()
    TObjectPtr<UButton> FlaskButton;

    UPROPERTY()
    TObjectPtr<UButton> MenuButton;

    UPROPERTY()
    TObjectPtr<UButton> CloseMenuButton;

    UPROPERTY()
    TObjectPtr<UButton> LanguageButton;

    UPROPERTY()
    TObjectPtr<UTextBlock> LanguageButtonLabel;

    UPROPERTY()
    TObjectPtr<UButton> GraphicsButton;

    UPROPERTY()
    TObjectPtr<UTextBlock> GraphicsButtonLabel;

    UPROPERTY()
    TObjectPtr<UButton> SensitivityButton;

    UPROPERTY()
    TObjectPtr<UTextBlock> SensitivityButtonLabel;

    UPROPERTY()
    TObjectPtr<UWidget> MenuPanel;

    UPROPERTY()
    TObjectPtr<UWidget> SettingsPanel;

    UPROPERTY()
    TObjectPtr<UButton> CloseSettingsButton;

    UPROPERTY()
    TObjectPtr<UTextBlock> MenuDetailText;

    UPROPERTY()
    TObjectPtr<UWidget> WorldMapPanel;

    UPROPERTY()
    TObjectPtr<UTextBlock> MapPlayerMarker;

    UPROPERTY()
    TObjectPtr<UTextBlock> MapCoordinateText;

    UPROPERTY()
    TObjectPtr<UTextBlock> MapDiscoverySummary;

    UPROPERTY()
    TObjectPtr<UCanvasPanel> MapCanvas;

    UPROPERTY()
    TArray<TObjectPtr<UTextBlock>> MapLandmarkMarkers;

    UPROPERTY()
    TArray<TObjectPtr<UBorder>> MapRegionRevealTiles;

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|World Map")
    FVector2D MapWorldMin = FVector2D(-12000.0f, -9000.0f);

    UPROPERTY(EditDefaultsOnly, Category = "ECLIPSE|World Map")
    FVector2D MapWorldMax = FVector2D(12000.0f, 9000.0f);

    UFUNCTION()
    void HandleDodge();

    UFUNCTION()
    void HandleLockOn();

    UFUNCTION()
    void HandleAttack();

    UFUNCTION()
    void HandleHeavyAttack();

    UFUNCTION()
    void HandleParry();
    UFUNCTION() void HandleGuard();
    UFUNCTION() void HandleHeavyPressed();
    UFUNCTION() void HandleHeavyReleased();

    UFUNCTION()
    void HandleUseFlask();

    UFUNCTION()
    void HandleOpenMenu();

    UFUNCTION()
    void HandleCloseMenu();

    UFUNCTION()
    void HandleCloseSettings();

    UFUNCTION()
    void ShowInventory();

    UFUNCTION()
    void ShowEquipment();

    UFUNCTION()
    void ShowStatus();

    UFUNCTION()
    void ShowMap();

    UFUNCTION()
    void ShowSettings();

    UFUNCTION()
    void CycleLanguage();

    UFUNCTION()
    void CycleGraphicsQuality();

    UFUNCTION()
    void CycleLookSensitivity();

    void ApplyLocalization();
    void SetMenuDetail(const FString& Detail);
    void RefreshWorldMapMarkers();
};