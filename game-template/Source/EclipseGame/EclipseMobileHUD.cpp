#include "EclipseMobileHUD.h"

#include "EclipseCharacter.h"
#include "EclipseBossBase.h"
#include "EclipseEnemyBase.h"
#include "EngineUtils.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

void UEclipseMobileHUD::NativeConstruct()
{
    Super::NativeConstruct();

    UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
    WidgetTree->RootWidget = RootCanvas;

    HealthLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HealthLabel"));
    HealthLabel->SetText(FText::FromString(TEXT("VITALITY")));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(HealthLabel))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.025f, 0.03f, 0.025f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(180.0f, 22.0f));
    }

    HealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("HealthBar"));
    HealthBar->SetPercent(1.0f);
    HealthBar->SetFillColorAndOpacity(FLinearColor(0.55f, 0.08f, 0.09f, 1.0f));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(HealthBar))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.065f, 0.03f, 0.065f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(230.0f, 17.0f));
    }

    StaminaLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StaminaLabel"));
    StaminaLabel->SetText(FText::FromString(TEXT("ENDURANCE")));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(StaminaLabel))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.092f, 0.03f, 0.092f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(180.0f, 22.0f));
    }

    BossTitleText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("BossTitleText"));
    BossTitleText->SetJustification(ETextJustify::Center);
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(BossTitleText))
    {
        Slot->SetAnchors(FAnchors(0.5f, 0.055f, 0.5f, 0.055f));
        Slot->SetAlignment(FVector2D(0.5f, 0.5f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(420.0f, 28.0f));
    }
    BossHealthBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("BossHealthBar"));
    BossHealthBar->SetPercent(1.0f);
    BossHealthBar->SetFillColorAndOpacity(FLinearColor(0.62f, 0.08f, 0.07f, 1.0f));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(BossHealthBar))
    {
        Slot->SetAnchors(FAnchors(0.5f, 0.085f, 0.5f, 0.085f));
        Slot->SetAlignment(FVector2D(0.5f, 0.5f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(420.0f, 13.0f));
    }
    BossTitleText->SetVisibility(ESlateVisibility::Collapsed);
    BossHealthBar->SetVisibility(ESlateVisibility::Collapsed);

    BossWarningText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("BossWarningText"));
    BossWarningText->SetJustification(ETextJustify::Center);
    BossWarningText->SetColorAndOpacity(FSlateColor(FLinearColor(1.0f, 0.22f, 0.12f, 1.0f)));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(BossWarningText))
    {
        Slot->SetAnchors(FAnchors(0.5f, 0.115f, 0.5f, 0.115f));
        Slot->SetAlignment(FVector2D(0.5f, 0.5f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(420.0f, 26.0f));
    }
    BossWarningText->SetVisibility(ESlateVisibility::Collapsed);

    StaminaBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("StaminaBar"));
    StaminaBar->SetPercent(1.0f);
    StaminaBar->SetFillColorAndOpacity(FLinearColor(0.72f, 0.58f, 0.24f, 1.0f));
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(StaminaBar))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.132f, 0.03f, 0.132f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(230.0f, 17.0f));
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
    ParryButton = AddActionButton(TEXT("ParryButton"), TEXT("PARRY"), FVector2D(-176.0f, -209.0f), FVector2D(112.0f, 58.0f));
    GuardButton = AddActionButton(TEXT("GuardButton"), TEXT("GUARD"), FVector2D(-304.0f, -132.0f), FVector2D(112.0f, 64.0f));
    FlaskButton = AddActionButton(TEXT("FlaskButton"), TEXT("FLASK"), FVector2D(-48.0f, -209.0f), FVector2D(112.0f, 58.0f));

    DodgeButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleDodge);
    LockOnButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleLockOn);
    AttackButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleAttack);
    HeavyAttackButton->OnPressed.AddDynamic(this, &UEclipseMobileHUD::HandleHeavyPressed);
    HeavyAttackButton->OnReleased.AddDynamic(this, &UEclipseMobileHUD::HandleHeavyReleased);
    ParryButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleParry);
    GuardButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleGuard);
    FlaskButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleUseFlask);

    MenuButton = AddActionButton(TEXT("MenuButton"), TEXT("MENU"), FVector2D(-24.0f, -24.0f), FVector2D(100.0f, 48.0f));
    MenuButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleOpenMenu);

    UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("MenuPanel"));
    Panel->SetBrushColor(FLinearColor(0.035f, 0.045f, 0.065f, 0.97f));
    Panel->SetPadding(FMargin(20.0f));
    if (UCanvasPanelSlot* PanelSlot = RootCanvas->AddChildToCanvas(Panel))
    {
        PanelSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
        PanelSlot->SetAlignment(FVector2D(0.5f, 0.5f));
        PanelSlot->SetSize(FVector2D(340.0f, 460.0f));
    }
    MenuPanel = Panel;

    UVerticalBox* MenuContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("MenuContent"));
    Panel->SetContent(MenuContent);

    UTextBlock* MenuTitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MenuTitle"));
    MenuTitle->SetText(FText::FromString(TEXT("E C L I P S E")));
    MenuContent->AddChildToVerticalBox(MenuTitle);

    MenuDetailText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MenuDetailText"));
    MenuDetailText->SetText(FText::FromString(TEXT("Choose a section. Game data screens are being connected.")));
    MenuContent->AddChildToVerticalBox(MenuDetailText);

    const auto AddMenuEntry = [this, MenuContent](const FName Name, const FString Caption)
    {
        UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
        UTextBlock* Label = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), FName(*(Name.ToString() + TEXT("_Label"))));
        Label->SetText(FText::FromString(Caption));
        Button->AddChild(Label);
        if (UVerticalBoxSlot* Slot = MenuContent->AddChildToVerticalBox(Button))
        {
            Slot->SetPadding(FMargin(0.0f, 5.0f));
        }
        return Button;
    };

    UButton* InventoryEntry = AddMenuEntry(TEXT("InventoryEntry"), TEXT("INVENTORY"));
    UButton* EquipmentEntry = AddMenuEntry(TEXT("EquipmentEntry"), TEXT("EQUIPMENT"));
    UButton* StatusEntry = AddMenuEntry(TEXT("StatusEntry"), TEXT("CHARACTER STATUS"));
    UButton* MapEntry = AddMenuEntry(TEXT("MapEntry"), TEXT("WORLD MAP"));
    UButton* SettingsEntry = AddMenuEntry(TEXT("SettingsEntry"), TEXT("SETTINGS"));
    InventoryEntry->OnClicked.AddDynamic(this, &UEclipseMobileHUD::ShowInventory);
    EquipmentEntry->OnClicked.AddDynamic(this, &UEclipseMobileHUD::ShowEquipment);
    StatusEntry->OnClicked.AddDynamic(this, &UEclipseMobileHUD::ShowStatus);
    MapEntry->OnClicked.AddDynamic(this, &UEclipseMobileHUD::ShowMap);
    SettingsEntry->OnClicked.AddDynamic(this, &UEclipseMobileHUD::ShowSettings);

    CloseMenuButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("CloseMenuButton"));
    UTextBlock* CloseLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("CloseMenuLabel"));
    CloseLabel->SetText(FText::FromString(TEXT("RETURN TO GAME")));
    CloseMenuButton->AddChild(CloseLabel);
    if (UVerticalBoxSlot* Slot = MenuContent->AddChildToVerticalBox(CloseMenuButton))
    {
        Slot->SetPadding(FMargin(0.0f, 12.0f, 0.0f, 0.0f));
    }
    CloseMenuButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleCloseMenu);
    MenuPanel->SetVisibility(ESlateVisibility::Collapsed);
}

void UEclipseMobileHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (const AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        if (StaminaBar) StaminaBar->SetPercent(Character->GetStaminaPercent());
        if (HealthBar) HealthBar->SetPercent(Character->GetHealthPercent());
        if (GuardButton)
        {
            if (UTextBlock* GuardLabel = Cast<UTextBlock>(GuardButton->GetChildAt(0)))
                GuardLabel->SetText(FText::FromString(Character->IsGuarding() ? TEXT("GUARD ON") : TEXT("GUARD")));
        }
    }
    AEclipseBossBase* ActiveBoss = nullptr;
    for (TActorIterator<AEclipseBossBase> It(GetWorld()); It; ++It)
    {
        if (IsValid(*It) && (*It)->GetHealthPercent() > 0.0f) { ActiveBoss = *It; break; }
    }
    if (ActiveBoss)
    {
        BossTitleText->SetText(ActiveBoss->GetBossTitle());
        BossTitleText->SetVisibility(ESlateVisibility::Visible);
        BossHealthBar->SetPercent(ActiveBoss->GetHealthPercent());
        BossHealthBar->SetVisibility(ESlateVisibility::Visible);
        if (BossWarningText && ActiveBoss->IsAttackTelegraphActive())
        {
            const float Remaining = ActiveBoss->GetAttackTelegraphRemaining();
            const FString Warning = FString::Printf(TEXT("%s  |  PHASE %d  |  %.1f"), *ActiveBoss->GetAttackTelegraphLabel().ToString(), ActiveBoss->GetBossPhase(), FMath::Max(0.0f, Remaining));
            BossWarningText->SetText(FText::FromString(Warning));
            BossWarningText->SetVisibility(ESlateVisibility::Visible);
        }
        else if (BossWarningText)
        {
            BossWarningText->SetVisibility(ESlateVisibility::Collapsed);
        }
    }
    else
    {
        BossTitleText->SetVisibility(ESlateVisibility::Collapsed);
        BossHealthBar->SetVisibility(ESlateVisibility::Collapsed);

        AEclipseEnemyBase* TelegraphEnemy = nullptr;
        float NearestDistanceSquared = TNumericLimits<float>::Max();
        const APawn* PlayerPawn = GetOwningPlayerPawn();
        if (PlayerPawn)
        {
            for (TActorIterator<AEclipseEnemyBase> It(GetWorld()); It; ++It)
            {
                AEclipseEnemyBase* Candidate = *It;
                if (!IsValid(Candidate) || Candidate->GetHealthPercent() <= 0.0f || !Candidate->IsEnemyAttackTelegraphActive()) continue;
                const float DistanceSquared = FVector::DistSquared(PlayerPawn->GetActorLocation(), Candidate->GetActorLocation());
                if (DistanceSquared < NearestDistanceSquared)
                {
                    NearestDistanceSquared = DistanceSquared;
                    TelegraphEnemy = Candidate;
                }
            }
        }

        if (BossWarningText && TelegraphEnemy)
        {
            const bool bElite = TelegraphEnemy->GetEnemyRank() == EEclipseEnemyRank::Elite;
            const FString Label = bElite ? TEXT("ELITE ATTACK") : TEXT("ENEMY ATTACK");
            const FString Warning = FString::Printf(TEXT("%s  |  %.1f"), *Label, FMath::Max(0.0f, TelegraphEnemy->GetEnemyAttackTelegraphRemaining()));
            BossWarningText->SetText(FText::FromString(Warning));
            BossWarningText->SetVisibility(ESlateVisibility::Visible);
        }
        else if (BossWarningText)
        {
            BossWarningText->SetVisibility(ESlateVisibility::Collapsed);
        }
    }
}

void UEclipseMobileHUD::HandleDodge()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) Character->PerformDodge();
}

void UEclipseMobileHUD::HandleLockOn()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) Character->ToggleTargetLock();
}

void UEclipseMobileHUD::HandleAttack()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) Character->RequestAttack();
}

void UEclipseMobileHUD::HandleHeavyAttack()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) Character->RequestHeavyAttack();
}

void UEclipseMobileHUD::HandleHeavyPressed() { if (AEclipseCharacter* C = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) C->BeginHeavyCharge(); }
void UEclipseMobileHUD::HandleHeavyReleased() { if (AEclipseCharacter* C = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) C->ReleaseHeavyCharge(); }
void UEclipseMobileHUD::HandleGuard() { if (AEclipseCharacter* C = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) C->ToggleGuard(); }

void UEclipseMobileHUD::HandleParry()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) Character->TriggerParry();
}

void UEclipseMobileHUD::HandleUseFlask()
{
    if (AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        Character->UseInventoryItem(TEXT("ashen_flask"));
    }
}

void UEclipseMobileHUD::HandleOpenMenu()
{
    if (!MenuPanel) return;
    MenuPanel->SetVisibility(ESlateVisibility::Visible);
    if (APlayerController* PC = GetOwningPlayer())
    {
        UGameplayStatics::SetGamePaused(this, true);
        FInputModeGameAndUI InputMode;
        InputMode.SetWidgetToFocus(MenuPanel->TakeWidget());
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PC->SetInputMode(InputMode);
        PC->SetShowMouseCursor(true);
    }
}

void UEclipseMobileHUD::HandleCloseMenu()
{
    if (MenuPanel) MenuPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (APlayerController* PC = GetOwningPlayer())
    {
        UGameplayStatics::SetGamePaused(this, false);
        PC->SetInputMode(FInputModeGameOnly());
        PC->SetShowMouseCursor(false);
    }
}

void UEclipseMobileHUD::SetMenuDetail(const FString& Detail)
{
    if (MenuDetailText) MenuDetailText->SetText(FText::FromString(Detail));
}

void UEclipseMobileHUD::ShowInventory()
{
    if (const AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) SetMenuDetail(Character->GetInventoryDescription());
}

void UEclipseMobileHUD::ShowEquipment()
{
    if (const AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) SetMenuDetail(Character->GetEquipmentDescription());
}

void UEclipseMobileHUD::ShowStatus()
{
    if (const AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn())) SetMenuDetail(Character->GetStatusDescription());
}

void UEclipseMobileHUD::ShowMap()
{
    SetMenuDetail(TEXT("WORLD MAP | Discovered regions, landmarks and checkpoints will be connected to world data."));
}

void UEclipseMobileHUD::ShowSettings()
{
    SetMenuDetail(TEXT("SETTINGS | Graphics, audio, accessibility and touch controls will be implemented as separate settings pages."));
}
