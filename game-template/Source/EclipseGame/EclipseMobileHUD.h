#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EclipseMobileHUD.generated.h"

class UProgressBar;
class UButton;
class UTextBlock;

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

    UFUNCTION()
    void HandleDodge();

    UFUNCTION()
    void HandleLockOn();

    UFUNCTION()
    void HandleAttack();

    UFUNCTION()
    void HandleHeavyAttack();
};