#include "EclipseMobileHUD.h"

#include "EclipseCharacter.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UEclipseMobileHUD::NativeConstruct()
{
    Super::NativeConstruct();

    UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
    WidgetTree->RootWidget = RootCanvas;

    HealthLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HealthLabel"));
    HealthLabel->SetText(FText::FromString(TEXT("VITALITY")));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(HealthLabel))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.035f, 0.03f, 0.035f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(180.0f, 24.0f));
    }

    StaminaLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StaminaLabel"));
    StaminaLabel->SetText(FText::FromString(TEXT("ENDURANCE")));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(StaminaLabel))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.04f, 0.03f, 0.04f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(180.0f, 28.0f));
    }

    HealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("HealthBar"));
    HealthBar->SetPercent(1.0f);
    HealthBar->SetFillColorAndOpacity(FLinearColor(0.55f, 0.08f, 0.09f, 1.0f));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(HealthBar))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.115f, 0.03f, 0.115f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(230.0f, 18.0f));
    }

    StaminaBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("StaminaBar"));
    StaminaBar->SetPercent(1.0f);
    StaminaBar->SetFillColorAndOpacity(FLinearColor(0.72f, 0.58f, 0.24f, 1.0f));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(StaminaBar))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.075f, 0.03f, 0.075f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(230.0f, 18.0f));
    }

    const auto AddActionButton = [this, RootCanvas](const FName Name, const FString Caption, const FVector2D Position, const FVector2D Size)
    {
        UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
        UTextBlock* Text = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), FName(*(Name.ToString() + TEXT("_Text"))));
        Text->SetText(FText::FromString(Caption));
        Button->AddChild(Text);
        if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(Button))
        {
            Slot->SetAnchors(FAnchors(1.0f, 1.0f, 1.0f, 1.0f));
            Slot->SetAlignment(FVector2D(1.0f, 1.0f));
            Slot->SetPosition(Position);
            Slot->SetSize(Size);
        }
        return Button;
    };

    DodgeButton = AddActionButton(TEXT("DodgeButton"), TEXT("DODGE"), FVector2D(-48.0f, -55.0f), FVector2D(112.0f, 64.0f));
    LockOnButton = AddActionButton(TEXT("LockOnButton"), TEXT("LOCK"), FVector2D(-176.0f, -55.0f), FVector2D(112.0f, 64.0f));
    AttackButton = AddActionButton(TEXT("AttackButton"), TEXT("LIGHT"), FVector2D(-48.0f, -132.0f), FVector2D(112.0f, 64.0f));
    HeavyAttackButton = AddActionButton(TEXT("HeavyAttackButton"), TEXT("HEAVY"), FVector2D(-176.0f, -132.0f), FVector2D(112.0f, 64.0f));

    DodgeButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleDodge);
    LockOnButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleLockOn);
    AttackButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleAttack);
    HeavyAttackButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleHeavyAttack);
}

void UEclipseMobileHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (const AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        if (StaminaBar)
        {
            StaminaBar->SetPercent(Character->GetStaminaPercent());
        }
        if (HealthBar)
        {
            HealthBar->SetPercent(Character->GetHealthPercent());
        }
    }
}

void UEclipseMobileHUD::HandleDodge()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        Character->PerformDodge();
    }
}

void UEclipseMobileHUD::HandleLockOn()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        Character->ToggleTargetLock();
    }
}

void UEclipseMobileHUD::HandleAttack()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        Character->RequestAttack();
    }
}

void UEclipseMobileHUD::HandleHeavyAttack()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        Character->RequestHeavyAttack();
    }
}
