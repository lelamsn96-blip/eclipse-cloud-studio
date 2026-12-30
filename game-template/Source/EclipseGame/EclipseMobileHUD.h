#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EclipseMobileHUD.generated.h"

class UProgressBar;
class UButton;
class UTextBlock;
class UWidget;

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
    UPROPERTY() TObjectPtr<UTextBlock> BossWarningText;

    UPROPERTY()
    TObjectPtr<UTextBlock> HealthLabel;

    UPROPERTY()
    TObjectPtr<UTextBlock> StaminaLabel;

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
    TObjectPtr<UWidget> MenuPanel;

    UPROPERTY()
    TObjectPtr<UTextBlock> MenuDetailText;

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
    void ShowInventory();

    UFUNCTION()
    void ShowEquipment();

    UFUNCTION()
    void ShowStatus();

    UFUNCTION()
    void ShowMap();

    UFUNCTION()
    void ShowSettings();

    void SetMenuDetail(const FString& Detail);
};