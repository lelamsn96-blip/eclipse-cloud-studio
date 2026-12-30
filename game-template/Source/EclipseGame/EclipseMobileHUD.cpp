#include "EclipseMobileHUD.h"

#include "EclipseCharacter.h"
#include "EclipseBossBase.h"
#include "EclipseWorldStateActor.h"
#include "EclipseWorldStateLibrary.h"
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
#include "Math/RotationMatrix.h"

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

    BossPhaseText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("BossPhaseText"));
    BossPhaseText->SetJustification(ETextJustify::Center);
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(BossPhaseText))
    {
        Slot->SetAnchors(FAnchors(0.5f, 0.105f, 0.5f, 0.105f));
        Slot->SetAlignment(FVector2D(0.5f, 0.0f));
        Slot->SetPosition(FVector2D(0.0f, 10.0f));
        Slot->SetSize(FVector2D(260.0f, 22.0f));
    }
    BossPhaseText->SetVisibility(ESlateVisibility::Collapsed);

    BossAttackWarningText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("BossAttackWarningText"));
    BossAttackWarningText->SetJustification(ETextJustify::Center);
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(BossAttackWarningText))
    {
        Slot->SetAnchors(FAnchors(0.5f, 0.13f, 0.5f, 0.13f));
        Slot->SetAlignment(FVector2D(0.5f, 0.0f));
        Slot->SetPosition(FVector2D(0.0f, 10.0f));
        Slot->SetSize(FVector2D(360.0f, 24.0f));
    }
    BossAttackWarningText->SetVisibility(ESlateVisibility::Collapsed);


    StatusEffectText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("StatusEffectText"));
    StatusEffectText->SetText(FText::GetEmpty());
    if (UCanvasPanelSlot* Slot = RootCanvas->AddChildToCanvas(StatusEffectText))
    {
        Slot->SetAnchors(FAnchors(0.03f, 0.16f, 0.03f, 0.16f));
        Slot->SetPosition(FVector2D(0.0f, 0.0f));
        Slot->SetSize(FVector2D(220.0f, 24.0f));
    }
    StatusEffectText->SetVisibility(ESlateVisibility::Collapsed);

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

    // Native, touch-friendly world map overlay. Region names are illustrative until level
    // designers place and register the corresponding world landmarks.
    UBorder* MapFrame = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("WorldMapPanel"));
    MapFrame->SetBrushColor(FLinearColor(0.025f, 0.035f, 0.045f, 0.98f));
    MapFrame->SetPadding(FMargin(18.0f));
    if (UCanvasPanelSlot* MapFrameSlot = RootCanvas->AddChildToCanvas(MapFrame))
    {
        MapFrameSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
        MapFrameSlot->SetAlignment(FVector2D(0.5f, 0.5f));
        MapFrameSlot->SetSize(FVector2D(620.0f, 560.0f));
    }
    WorldMapPanel = MapFrame;

    UVerticalBox* MapContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("WorldMapContent"));
    MapFrame->SetContent(MapContent);

    UTextBlock* MapTitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("WorldMapTitle"));
    MapTitle->SetText(FText::FromString(TEXT("ASHEN MARCH  |  FIELD SURVEY")));
    MapTitle->SetJustification(ETextJustify::Center);
    MapContent->AddChildToVerticalBox(MapTitle);

    MapCoordinateText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MapCoordinateText"));
    MapCoordinateText->SetText(FText::FromString(TEXT("CURRENT POSITION  |  -- , --")));
    MapCoordinateText->SetJustification(ETextJustify::Center);
    MapContent->AddChildToVerticalBox(MapCoordinateText);

    MapDiscoverySummary = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MapDiscoverySummary"));
    MapDiscoverySummary->SetJustification(ETextJustify::Center);
    MapDiscoverySummary->SetText(FText::FromString(TEXT("REGIONS DISCOVERED  0")));
    MapContent->AddChildToVerticalBox(MapDiscoverySummary);

    UCanvasPanel* MapCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("WorldMapCanvas"));
    this->MapCanvas = MapCanvas;
    if (UVerticalBoxSlot* CanvasSlot = MapContent->AddChildToVerticalBox(MapCanvas))
    {
        CanvasSlot->SetPadding(FMargin(0.0f, 12.0f, 0.0f, 12.0f));
        CanvasSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
    }

    UBorder* MapSurface = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("WorldMapSurface"));
    MapSurface->SetBrushColor(FLinearColor(0.12f, 0.13f, 0.12f, 1.0f));
    if (UCanvasPanelSlot* SurfaceSlot = MapCanvas->AddChildToCanvas(MapSurface))
    {
        SurfaceSlot->SetAnchors(FAnchors(0.0f, 0.0f, 1.0f, 1.0f));
        SurfaceSlot->SetOffsets(FMargin(0.0f));
    }

    // Region labels are generated only from placed, discovered region actors.
    // No fictional/unvisited regions are pre-revealed on the prototype map.

    MapPlayerMarker = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MapPlayerMarker"));
    MapPlayerMarker->SetText(FText::FromString(TEXT("◆")));
    if (UCanvasPanelSlot* PlayerMarkerSlot = MapCanvas->AddChildToCanvas(MapPlayerMarker))
    {
        PlayerMarkerSlot->SetPosition(FVector2D(270.0f, 185.0f));
        PlayerMarkerSlot->SetSize(FVector2D(30.0f, 30.0f));
    }

    UButton* CloseMapButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("CloseWorldMapButton"));
    UTextBlock* CloseMapLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("CloseWorldMapLabel"));
    CloseMapLabel->SetText(FText::FromString(TEXT("RETURN")));
    CloseMapButton->AddChild(CloseMapLabel);
    MapContent->AddChildToVerticalBox(CloseMapButton);
    CloseMapButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleCloseMenu);
    WorldMapPanel->SetVisibility(ESlateVisibility::Collapsed);
}

void UEclipseMobileHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    if (WorldMapPanel && WorldMapPanel->GetVisibility() == ESlateVisibility::Visible)
    {
        if (const APawn* MapPawn = GetOwningPlayerPawn())
        {
            const FVector WorldLocation = MapPawn->GetActorLocation();
            const float WorldWidth = FMath::Max(1.0f, MapWorldMax.X - MapWorldMin.X);
            const float WorldHeight = FMath::Max(1.0f, MapWorldMax.Y - MapWorldMin.Y);
            const float U = FMath::Clamp((WorldLocation.X - MapWorldMin.X) / WorldWidth, 0.0f, 1.0f);
            const float V = FMath::Clamp((WorldLocation.Y - MapWorldMin.Y) / WorldHeight, 0.0f, 1.0f);
            if (MapPlayerMarker)
            {
                if (UCanvasPanelSlot* MarkerSlot = Cast<UCanvasPanelSlot>(MapPlayerMarker->Slot))
                    MarkerSlot->SetPosition(FVector2D(12.0f + U * 536.0f, 12.0f + (1.0f - V) * 336.0f));
            }
            if (MapCoordinateText)
                MapCoordinateText->SetText(FText::FromString(FString::Printf(TEXT("CURRENT POSITION  |  X %.0f   Y %.0f"), WorldLocation.X, WorldLocation.Y)));
        }
    }
    if (const AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn()))
    {
        if (StaminaBar) StaminaBar->SetPercent(Character->GetStaminaPercent());
        if (HealthBar) HealthBar->SetPercent(Character->GetHealthPercent());
        if (StatusEffectText)
        {
            if (Character->IsMovementSlowed())
            {
                StatusEffectText->SetText(FText::FromString(FString::Printf(
                    TEXT("SLOWED  %.1fs"), Character->GetMovementSlowRemaining())));
                StatusEffectText->SetVisibility(ESlateVisibility::Visible);
            }
            else
            {
                StatusEffectText->SetVisibility(ESlateVisibility::Collapsed);
            }
        }
        if (GuardButton)
        {
            if (UTextBlock* GuardLabel = Cast<UTextBlock>(GuardButton->GetChildAt(0)))
                GuardLabel->SetText(FText::FromString(Character->IsGuarding() ? TEXT("GUARD ON") : TEXT("GUARD")));
        }
    }
    AEclipseBossBase* ActiveBoss = nullptr;
    float NearestBossDistanceSquared = TNumericLimits<float>::Max();
    const APawn* PlayerPawn = GetOwningPlayerPawn();
    for (TActorIterator<AEclipseBossBase> It(GetWorld()); It; ++It)
    {
        AEclipseBossBase* Candidate = *It;
        if (!IsValid(Candidate) || Candidate->GetHealthPercent() <= 0.0f) continue;

        // A boss bar is shown only after its encounter controller activates the boss.
        if (!Candidate->IsBossEncounterActive()) continue;
        if (!Candidate->HasVisualContact() && !Candidate->IsAttackTelegraphActive()) continue;
        const float DistanceSquared = PlayerPawn
            ? FVector::DistSquared(PlayerPawn->GetActorLocation(), Candidate->GetActorLocation())
            : 0.0f;
        if (DistanceSquared < NearestBossDistanceSquared)
        {
            NearestBossDistanceSquared = DistanceSquared;
            ActiveBoss = Candidate;
        }
    }
    if (ActiveBoss)
    {
        BossTitleText->SetText(ActiveBoss->GetBossTitle());
        BossTitleText->SetVisibility(ESlateVisibility::Visible);
        BossHealthBar->SetPercent(ActiveBoss->GetHealthPercent());
        BossHealthBar->SetVisibility(ESlateVisibility::Visible);
        if (BossPhaseText)
        {
            const int32 Phase = ActiveBoss->GetBossPhase();
            BossPhaseText->SetText(FText::FromString(ActiveBoss->IsPhaseTransitionActive()
                ? TEXT("PHASE TRANSITION")
                : FString::Printf(TEXT("PHASE %d"), Phase)));
            BossPhaseText->SetVisibility(ESlateVisibility::Visible);
        }
        if (BossAttackWarningText)
        {
            if (ActiveBoss->IsAttackTelegraphActive())
            {
                BossAttackWarningText->SetText(FText::FromString(FString::Printf(
                    TEXT("%s  |  %.1fs"),
                    *ActiveBoss->GetAttackTelegraphLabel().ToString(),
                    ActiveBoss->GetAttackTelegraphRemaining())));
                BossAttackWarningText->SetVisibility(ESlateVisibility::Visible);
            }
            else
            {
                BossAttackWarningText->SetVisibility(ESlateVisibility::Collapsed);
            }
        }
    }
    else
    {
        BossTitleText->SetVisibility(ESlateVisibility::Collapsed);
        BossHealthBar->SetVisibility(ESlateVisibility::Collapsed);
        if (BossPhaseText) BossPhaseText->SetVisibility(ESlateVisibility::Collapsed);
        if (BossAttackWarningText) BossAttackWarningText->SetVisibility(ESlateVisibility::Collapsed);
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
    if (WorldMapPanel) WorldMapPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (APlayerController* PC = GetOwningPlayer())
    {
        UGameplayStatics::SetGamePaused(this, false);
        PC->SetInputMode(FInputModeGameOnly());
        PC->SetShowMouseCursor(false);
    }
}

void UEclipseMobileHUD::SetMenuDetail(const FString& Detail)
{
    if (WorldMapPanel) WorldMapPanel->SetVisibility(ESlateVisibility::Collapsed);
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
    if (!WorldMapPanel) return;
    RefreshWorldMapMarkers();

    MenuPanel->SetVisibility(ESlateVisibility::Collapsed);
    WorldMapPanel->SetVisibility(ESlateVisibility::Visible);

    if (const APawn* Pawn = GetOwningPlayerPawn())
    {
        const FVector Location = Pawn->GetActorLocation();
        const float WorldWidth = FMath::Max(1.0f, MapWorldMax.X - MapWorldMin.X);
        const float WorldHeight = FMath::Max(1.0f, MapWorldMax.Y - MapWorldMin.Y);
        const float U = FMath::Clamp((Location.X - MapWorldMin.X) / WorldWidth, 0.0f, 1.0f);
        const float V = FMath::Clamp((Location.Y - MapWorldMin.Y) / WorldHeight, 0.0f, 1.0f);

        if (MapPlayerMarker)
        {
            if (UCanvasPanelSlot* MarkerSlot = Cast<UCanvasPanelSlot>(MapPlayerMarker->Slot))
                MarkerSlot->SetPosition(FVector2D(12.0f + U * 536.0f, 12.0f + (1.0f - V) * 336.0f));
        }
        if (MapCoordinateText)
            MapCoordinateText->SetText(FText::FromString(FString::Printf(
                TEXT("CURRENT POSITION  |  X %.0f   Y %.0f"), Location.X, Location.Y)));
    }

    if (APlayerController* PC = GetOwningPlayer())
    {
        FInputModeGameAndUI InputMode;
        InputMode.SetWidgetToFocus(WorldMapPanel->TakeWidget());
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PC->SetInputMode(InputMode);
        PC->SetShowMouseCursor(true);
    }
}

void UEclipseMobileHUD::RefreshWorldMapMarkers()
{
    if (!MapCanvas || !WidgetTree || !GetWorld()) return;

    for (UTextBlock* Marker : MapLandmarkMarkers)
        if (IsValid(Marker)) Marker->RemoveFromParent();
    MapLandmarkMarkers.Reset();
    for (UBorder* Tile : MapRegionRevealTiles)
        if (IsValid(Tile)) Tile->RemoveFromParent();
    MapRegionRevealTiles.Reset();

    TArray<AEclipseWorldStateActor*> DiscoveredRegions;
    TArray<AActor*> OtherLocations;
    int32 TotalRegions = 0;

    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        AActor* Actor = *It;
        if (!IsValid(Actor)) continue;

        if (Actor->ActorHasTag(FName(TEXT("MapRegion"))))
        {
            AEclipseWorldStateActor* Region = Cast<AEclipseWorldStateActor>(Actor);
            if (!Region) continue;
            ++TotalRegions;
            if (UEclipseWorldStateLibrary::IsRegionDiscovered(Region->GetPersistentKey()))
                DiscoveredRegions.Add(Region);
            continue;
        }

        if (Actor->ActorHasTag(FName(TEXT("MapLandmark"))))
        {
            const AEclipseWorldStateActor* Landmark = Cast<AEclipseWorldStateActor>(Actor);
            if (!Landmark || !UEclipseWorldStateLibrary::IsLandmarkDiscovered(Landmark->GetPersistentKey()))
                continue;
        }

        if (Actor->ActorHasTag(FName(TEXT("MapCheckpoint"))) ||
            Actor->ActorHasTag(FName(TEXT("MapBossGate"))) ||
            Actor->ActorHasTag(FName(TEXT("MapLandmark"))))
            OtherLocations.Add(Actor);
    }

    const int32 DiscoveredCount = DiscoveredRegions.Num();
    if (MapDiscoverySummary)
        MapDiscoverySummary->SetText(FText::FromString(FString::Printf(
            TEXT("REGIONS DISCOVERED  %d / %d"), DiscoveredCount, FMath::Max(9, TotalRegions))));

    const APawn* Pawn = GetOwningPlayerPawn();
    const FVector PlayerLocation = Pawn ? Pawn->GetActorLocation() : FVector::ZeroVector;
    const float WorldWidth = FMath::Max(1.0f, MapWorldMax.X - MapWorldMin.X);
    const float WorldHeight = FMath::Max(1.0f, MapWorldMax.Y - MapWorldMin.Y);

    DiscoveredRegions.Sort([PlayerLocation](const AEclipseWorldStateActor* A, const AEclipseWorldStateActor* B)
    {
        if (!IsValid(A)) return false;
        if (!IsValid(B)) return true;
        return FVector::DistSquared(A->GetActorLocation(), PlayerLocation) <
            FVector::DistSquared(B->GetActorLocation(), PlayerLocation);
    });
    OtherLocations.Sort([PlayerLocation](const AActor* A, const AActor* B)
    {
        if (!IsValid(A)) return false;
        if (!IsValid(B)) return true;
        return FVector::DistSquared(A->GetActorLocation(), PlayerLocation) <
            FVector::DistSquared(B->GetActorLocation(), PlayerLocation);
    });

    // Reveal approximate survey patches only for regions the player has visited.
    for (AEclipseWorldStateActor* Region : DiscoveredRegions)
    {
        if (!IsValid(Region)) continue;
        const FVector Location = Region->GetActorLocation();
        const FVector Extent = Region->GetActivationExtent();
        const float U = FMath::Clamp((Location.X - MapWorldMin.X) / WorldWidth, 0.0f, 1.0f);
        const float V = FMath::Clamp((Location.Y - MapWorldMin.Y) / WorldHeight, 0.0f, 1.0f);
        const float TileWidth = FMath::Max(8.0f, (Extent.X * 2.0f / WorldWidth) * 536.0f);
        const float TileHeight = FMath::Max(8.0f, (Extent.Y * 2.0f / WorldHeight) * 336.0f);

        UBorder* Tile = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), NAME_None);
        Tile->SetBrushColor(FLinearColor(0.42f, 0.45f, 0.34f, 0.34f));
        if (UCanvasPanelSlot* TileSlot = MapCanvas->AddChildToCanvas(Tile))
        {
            const float CenterX = 12.0f + U * 536.0f;
            const float CenterY = 12.0f + (1.0f - V) * 336.0f;
            TileSlot->SetPosition(FVector2D(
                FMath::Clamp(CenterX - TileWidth * 0.5f, 0.0f, 536.0f - TileWidth),
                FMath::Clamp(CenterY - TileHeight * 0.5f, 0.0f, 336.0f - TileHeight)));
            TileSlot->SetSize(FVector2D(TileWidth, TileHeight));
        }
        MapRegionRevealTiles.Add(Tile);
    }

    // Keep the existing player marker above newly-created survey patches.
    if (MapPlayerMarker)
    {
        if (UCanvasPanelSlot* PlayerSlot = Cast<UCanvasPanelSlot>(MapPlayerMarker->Slot))
        {
            const float U = FMath::Clamp((PlayerLocation.X - MapWorldMin.X) / WorldWidth, 0.0f, 1.0f);
            const float V = FMath::Clamp((PlayerLocation.Y - MapWorldMin.Y) / WorldHeight, 0.0f, 1.0f);
            PlayerSlot->SetPosition(FVector2D(12.0f + U * 536.0f, 12.0f + (1.0f - V) * 336.0f));
            PlayerSlot->SetZOrder(100);
        }
    }

    // Show every discovered region first; secondary points use the remaining space.
    int32 Added = 0;
    for (AEclipseWorldStateActor* Region : DiscoveredRegions)
    {
        if (!IsValid(Region)) continue;
        const FVector Location = Region->GetActorLocation();
        const float U = FMath::Clamp((Location.X - MapWorldMin.X) / WorldWidth, 0.0f, 1.0f);
        const float V = FMath::Clamp((Location.Y - MapWorldMin.Y) / WorldHeight, 0.0f, 1.0f);
        UTextBlock* Marker = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), NAME_None);
        Marker->SetText(FText::FromString(FString::Printf(TEXT("◈ %s"), *Region->GetDiscoveryDisplayName().ToString())));
        if (UCanvasPanelSlot* Slot = MapCanvas->AddChildToCanvas(Marker))
        {
            Slot->SetPosition(FVector2D(FMath::Clamp(12.0f + U * 500.0f, 8.0f, 360.0f),
                FMath::Clamp(12.0f + (1.0f - V) * 300.0f, 8.0f, 310.0f)));
            Slot->SetSize(FVector2D(190.0f, 24.0f));
            Slot->SetZOrder(110);
        }
        MapLandmarkMarkers.Add(Marker);
        ++Added;
    }

    for (AActor* Actor : OtherLocations)
    {
        if (Added >= 20 || !IsValid(Actor)) break;
        const FVector Location = Actor->GetActorLocation();
        const float U = FMath::Clamp((Location.X - MapWorldMin.X) / WorldWidth, 0.0f, 1.0f);
        const float V = FMath::Clamp((Location.Y - MapWorldMin.Y) / WorldHeight, 0.0f, 1.0f);
        const float DistanceMeters = FVector::Dist2D(PlayerLocation, Location) / 100.0f;
        const FString Kind = Actor->ActorHasTag(FName(TEXT("MapCheckpoint"))) ? TEXT("CHECKPOINT") :
            (Actor->ActorHasTag(FName(TEXT("MapBossGate"))) ? TEXT("BOSS GATE") : TEXT("LANDMARK"));

        UTextBlock* Marker = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), NAME_None);
        Marker->SetText(FText::FromString(FString::Printf(TEXT("◆ %s  %.0fm"), *Kind, DistanceMeters)));
        if (UCanvasPanelSlot* Slot = MapCanvas->AddChildToCanvas(Marker))
        {
            Slot->SetPosition(FVector2D(FMath::Clamp(12.0f + U * 500.0f, 8.0f, 360.0f),
                FMath::Clamp(12.0f + (1.0f - V) * 300.0f, 8.0f, 310.0f)));
            Slot->SetSize(FVector2D(190.0f, 24.0f));
            Slot->SetZOrder(110);
        }
        MapLandmarkMarkers.Add(Marker);
        ++Added;
    }
}

void UEclipseMobileHUD::ShowSettings()
{
    SetMenuDetail(TEXT("SETTINGS | Graphics, audio, accessibility and touch controls will be implemented as separate settings pages."));
}
