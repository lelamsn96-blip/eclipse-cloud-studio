#include "EclipseMobileHUD.h"

#include "EclipseCharacter.h"
#include "EclipseBossBase.h"
#include "EclipseWorldStateActor.h"
#include "EclipseWorldStateLibrary.h"
#include "EclipseLocalizationLibrary.h"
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
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"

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

    CompassText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("CompassText"));
    CompassText->SetText(FText::FromString(TEXT("N  |  000°")));
    CompassText->SetJustification(ETextJustify::Center);
    if (UCanvasPanelSlot* CompassSlot = RootCanvas->AddChildToCanvas(CompassText))
    {
        CompassSlot->SetAnchors(FAnchors(0.5f, 0.025f, 0.5f, 0.025f));
        CompassSlot->SetAlignment(FVector2D(0.5f, 0.0f));
        CompassSlot->SetPosition(FVector2D(0.0f, 0.0f));
        CompassSlot->SetSize(FVector2D(180.0f, 28.0f));
    }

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
        FSlateFontInfo ActionFont = Text->GetFont();
        ActionFont.Size = 15;
        Text->SetFont(ActionFont);
        Text->SetColorAndOpacity(FSlateColor(FLinearColor(0.90f, 0.86f, 0.73f, 1.0f)));
        Button->SetBackgroundColor(FLinearColor(0.035f, 0.045f, 0.060f, 0.92f));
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
        PanelSlot->SetSize(FVector2D(340.0f, 600.0f));
    }
    MenuPanel = Panel;

    UVerticalBox* MenuContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("MenuContent"));
    Panel->SetContent(MenuContent);

    UTextBlock* MenuTitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MenuTitle"));
    MenuTitle->SetText(FText::FromString(TEXT("E C L I P S E")));
    MenuContent->AddChildToVerticalBox(MenuTitle);

    MenuDetailText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MenuDetailText"));
    MenuDetailText->SetText(UEclipseLocalizationLibrary::Localize(TEXT("choose_section")));
    MenuContent->AddChildToVerticalBox(MenuDetailText);

    const auto AddMenuEntry = [this, MenuContent](const FName Name, const FString Caption)
    {
        UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), Name);
        UTextBlock* Label = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), FName(*(Name.ToString() + TEXT("_Label"))));
        Label->SetText(FText::FromString(Caption));
        FSlateFontInfo MenuFont = Label->GetFont();
        MenuFont.Size = 16;
        Label->SetFont(MenuFont);
        Label->SetColorAndOpacity(FSlateColor(FLinearColor(0.88f, 0.83f, 0.69f, 1.0f)));
        Button->SetBackgroundColor(FLinearColor(0.06f, 0.07f, 0.085f, 0.96f));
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

    LanguageButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("LanguageButton"));
    LanguageButtonLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("LanguageButton_Label"));
    LanguageButton->AddChild(LanguageButtonLabel);
    if (UVerticalBoxSlot* LanguageSlot = MenuContent->AddChildToVerticalBox(LanguageButton))
        LanguageSlot->SetPadding(FMargin(0.0f, 5.0f));
    LanguageButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::CycleLanguage);

    GraphicsButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("GraphicsButton"));
    GraphicsButtonLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("GraphicsButton_Label"));
    GraphicsButton->AddChild(GraphicsButtonLabel);
    if (UVerticalBoxSlot* GraphicsSlot = MenuContent->AddChildToVerticalBox(GraphicsButton))
        GraphicsSlot->SetPadding(FMargin(0.0f, 5.0f));
    GraphicsButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::CycleGraphicsQuality);

    SensitivityButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("SensitivityButton"));
    SensitivityButtonLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SensitivityButton_Label"));
    SensitivityButton->AddChild(SensitivityButtonLabel);
    if (UVerticalBoxSlot* SensitivitySlot = MenuContent->AddChildToVerticalBox(SensitivityButton))
        SensitivitySlot->SetPadding(FMargin(0.0f, 5.0f));
    SensitivityButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::CycleLookSensitivity);

    // Settings live on a separate page so the main pause menu remains uncluttered.
    UBorder* SettingsFrame = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("SettingsPanel"));
    SettingsFrame->SetBrushColor(FLinearColor(0.035f, 0.045f, 0.065f, 0.98f));
    SettingsFrame->SetPadding(FMargin(20.0f));
    if (UCanvasPanelSlot* SettingsSlot = RootCanvas->AddChildToCanvas(SettingsFrame))
    {
        SettingsSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
        SettingsSlot->SetAlignment(FVector2D(0.5f, 0.5f));
        SettingsSlot->SetSize(FVector2D(340.0f, 390.0f));
    }
    SettingsPanel = SettingsFrame;

    UVerticalBox* SettingsContent = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("SettingsContent"));
    SettingsFrame->SetContent(SettingsContent);
    UTextBlock* SettingsTitle = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("SettingsTitle"));
    SettingsTitle->SetText(UEclipseLocalizationLibrary::Localize(TEXT("settings")));
    SettingsTitle->SetJustification(ETextJustify::Center);
    SettingsContent->AddChildToVerticalBox(SettingsTitle);

    LanguageButton->RemoveFromParent();
    GraphicsButton->RemoveFromParent();
    SensitivityButton->RemoveFromParent();
    for (UButton* SettingButton : { LanguageButton, GraphicsButton, SensitivityButton })
    {
        SettingButton->SetBackgroundColor(FLinearColor(0.06f, 0.07f, 0.085f, 0.96f));
        if (UVerticalBoxSlot* SettingSlot = SettingsContent->AddChildToVerticalBox(SettingButton))
            SettingSlot->SetPadding(FMargin(0.0f, 12.0f));
    }

    CloseSettingsButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("CloseSettingsButton"));
    UTextBlock* CloseSettingsLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("CloseSettingsLabel"));
    CloseSettingsButton->AddChild(CloseSettingsLabel);
    if (UVerticalBoxSlot* BackSlot = SettingsContent->AddChildToVerticalBox(CloseSettingsButton))
        BackSlot->SetPadding(FMargin(0.0f, 18.0f, 0.0f, 0.0f));
    CloseSettingsButton->OnClicked.AddDynamic(this, &UEclipseMobileHUD::HandleCloseSettings);
    SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);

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
    MapPlayerMarker->SetText(FText::FromString(TEXT("↑")));
    MapPlayerMarker->SetColorAndOpacity(FSlateColor(FLinearColor(0.95f, 0.78f, 0.32f, 1.0f)));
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
    ApplyLocalization();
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
                MapCoordinateText->SetText(FText::FromString(FString::Printf(
                    TEXT("%s  |  X %.0f   Y %.0f"),
                    *UEclipseLocalizationLibrary::Localize(TEXT("current_position")).ToString(),
                    WorldLocation.X, WorldLocation.Y)));
            if (MapPlayerMarker)
            {
                static const TCHAR* MapArrows[] = {
                    TEXT("↑"), TEXT("↗"), TEXT("→"), TEXT("↘"),
                    TEXT("↓"), TEXT("↙"), TEXT("←"), TEXT("↖")
                };
                const float MapYaw = FMath::Fmod(MapPawn->GetActorRotation().Yaw + 360.0f, 360.0f);
                const int32 ArrowIndex = FMath::RoundToInt(MapYaw / 45.0f) % 8;
                MapPlayerMarker->SetText(FText::FromString(MapArrows[ArrowIndex]));
            }
        }
    }
    if (const APawn* CompassPawn = GetOwningPlayerPawn())
    {
        if (CompassText)
        {
            static const TCHAR* Directions[] = {
                TEXT("N"), TEXT("NE"), TEXT("E"), TEXT("SE"),
                TEXT("S"), TEXT("SW"), TEXT("W"), TEXT("NW")
            };
            const float Yaw = FMath::Fmod(CompassPawn->GetActorRotation().Yaw + 360.0f, 360.0f);
            const int32 DirectionIndex = FMath::RoundToInt(Yaw / 45.0f) % 8;
            CompassText->SetText(FText::FromString(FString::Printf(
                TEXT("%s  |  %03.0f°"), Directions[DirectionIndex], Yaw)));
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
                    TEXT("%s  %.1fs"), *UEclipseLocalizationLibrary::Localize(TEXT("slowed")).ToString(),
                    Character->GetMovementSlowRemaining())));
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
                GuardLabel->SetText(UEclipseLocalizationLibrary::Localize(
                    Character->IsGuarding() ? TEXT("guard_on") : TEXT("guard")));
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
                ? UEclipseLocalizationLibrary::Localize(TEXT("phase_transition")).ToString()
                : FString::Printf(TEXT("%s %d"),
                    *UEclipseLocalizationLibrary::Localize(TEXT("phase")).ToString(), Phase)));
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
    if (SettingsPanel) SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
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
    if (SettingsPanel) SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (WorldMapPanel) WorldMapPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (APlayerController* PC = GetOwningPlayer())
    {
        UGameplayStatics::SetGamePaused(this, false);
        PC->SetInputMode(FInputModeGameOnly());
        PC->SetShowMouseCursor(false);
    }
}

void UEclipseMobileHUD::HandleCloseSettings()
{
    if (SettingsPanel) SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (MenuPanel) MenuPanel->SetVisibility(ESlateVisibility::Visible);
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
                TEXT("%s  |  X %.0f   Y %.0f"),
                *UEclipseLocalizationLibrary::Localize(TEXT("current_position")).ToString(),
                Location.X, Location.Y)));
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

    const FVector2D MapSize = MapWorldMax - MapWorldMin;
    TArray<FEclipseWorldMapMarkerData> DiscoveredMarkers =
        UEclipseWorldStateLibrary::GetDiscoveredMapMarkers(this, MapWorldMin, MapSize);

    int32 TotalRegions = 0;
    int32 DiscoveredRegions = 0;
    for (TActorIterator<AEclipseWorldStateActor> It(GetWorld()); It; ++It)
    {
        const AEclipseWorldStateActor* Region = *It;
        if (!IsValid(Region) || Region->GetWorldStateActorType() != EEclipseWorldStateActorType::Region)
            continue;
        ++TotalRegions;
        if (UEclipseWorldStateLibrary::IsRegionDiscovered(Region->GetPersistentKey()))
            ++DiscoveredRegions;
    }

    if (MapDiscoverySummary)
        MapDiscoverySummary->SetText(FText::FromString(FString::Printf(
            TEXT("%s  %d / %d    |    %s  %d"),
            *UEclipseLocalizationLibrary::Localize(TEXT("regions_discovered")).ToString(),
            DiscoveredRegions, TotalRegions,
            *UEclipseLocalizationLibrary::Localize(TEXT("map_markers")).ToString(),
            DiscoveredMarkers.Num())));

    const APawn* Pawn = GetOwningPlayerPawn();
    const FVector PlayerLocation = Pawn ? Pawn->GetActorLocation() : FVector::ZeroVector;
    DiscoveredMarkers.Sort([PlayerLocation](const FEclipseWorldMapMarkerData& A, const FEclipseWorldMapMarkerData& B)
    {
        const bool AIsRegion = A.Type == EEclipseWorldMapMarkerType::Region;
        const bool BIsRegion = B.Type == EEclipseWorldMapMarkerType::Region;
        if (AIsRegion != BIsRegion) return AIsRegion;
        return FVector::DistSquared(A.WorldLocation, PlayerLocation) <
            FVector::DistSquared(B.WorldLocation, PlayerLocation);
    });

    // Paint discovered-region footprints first; undiscovered regions stay hidden.
    for (const FEclipseWorldMapMarkerData& Data : DiscoveredMarkers)
    {
        if (Data.Type != EEclipseWorldMapMarkerType::Region) continue;
        UBorder* RevealTile = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), NAME_None);
        RevealTile->SetBrushColor(FLinearColor(0.42f, 0.45f, 0.34f, 0.34f));
        if (UCanvasPanelSlot* TileSlot = MapCanvas->AddChildToCanvas(RevealTile))
        {
            const float TileWidth = FMath::Clamp(Data.NormalizedHalfExtent.X * 2.0f * 536.0f, 8.0f, 536.0f);
            const float TileHeight = FMath::Clamp(Data.NormalizedHalfExtent.Y * 2.0f * 336.0f, 8.0f, 336.0f);
            const float CenterX = 12.0f + Data.NormalizedPosition.X * 536.0f;
            const float CenterY = 12.0f + Data.NormalizedPosition.Y * 336.0f;
            TileSlot->SetPosition(FVector2D(
                FMath::Clamp(CenterX - TileWidth * 0.5f, 0.0f, 536.0f - TileWidth),
                FMath::Clamp(CenterY - TileHeight * 0.5f, 0.0f, 336.0f - TileHeight)));
            TileSlot->SetSize(FVector2D(TileWidth, TileHeight));
        }
        MapRegionRevealTiles.Add(RevealTile);
    }

    if (MapPlayerMarker)
    {
        if (UCanvasPanelSlot* PlayerSlot = Cast<UCanvasPanelSlot>(MapPlayerMarker->Slot))
            PlayerSlot->SetZOrder(120);
    }

    int32 Added = 0;
    for (const FEclipseWorldMapMarkerData& Data : DiscoveredMarkers)
    {
        if (Added >= 24) break;
        FName KindKey = TEXT("location");
        switch (Data.Type)
        {
        case EEclipseWorldMapMarkerType::Region: KindKey = TEXT("region"); break;
        case EEclipseWorldMapMarkerType::Landmark: KindKey = TEXT("landmark"); break;
        case EEclipseWorldMapMarkerType::Checkpoint: KindKey = TEXT("rest_point"); break;
        case EEclipseWorldMapMarkerType::Boss: KindKey = TEXT("boss"); break;
        case EEclipseWorldMapMarkerType::Gate: KindKey = TEXT("gate"); break;
        case EEclipseWorldMapMarkerType::Shortcut: KindKey = TEXT("shortcut"); break;
        default: break;
        }
        const FString Kind = UEclipseLocalizationLibrary::Localize(KindKey).ToString();

        const float DistanceMeters = FVector::Dist2D(PlayerLocation, Data.WorldLocation) / 100.0f;
        UTextBlock* Marker = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), NAME_None);
        Marker->SetText(FText::FromString(FString::Printf(
            TEXT("%s  %s  %.0fm"), *Kind, *Data.DisplayName.ToString(), DistanceMeters)));
        Marker->SetJustification(UEclipseLocalizationLibrary::GetLanguageCode() == FName(TEXT("ar"))
            ? ETextJustify::Right : ETextJustify::Left);
        if (UCanvasPanelSlot* Slot = MapCanvas->AddChildToCanvas(Marker))
        {
            Slot->SetPosition(FVector2D(
                FMath::Clamp(12.0f + Data.NormalizedPosition.X * 500.0f, 8.0f, 360.0f),
                FMath::Clamp(12.0f + Data.NormalizedPosition.Y * 300.0f, 8.0f, 310.0f)));
            Slot->SetSize(FVector2D(220.0f, 24.0f));
            Slot->SetZOrder(110);
        }
        MapLandmarkMarkers.Add(Marker);
        ++Added;
    }
}

void UEclipseMobileHUD::ShowSettings()
{
    if (MenuPanel) MenuPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (WorldMapPanel) WorldMapPanel->SetVisibility(ESlateVisibility::Collapsed);
    if (SettingsPanel) SettingsPanel->SetVisibility(ESlateVisibility::Visible);
    ApplyLocalization();
}

void UEclipseMobileHUD::CycleLanguage()
{
    const TArray<FName> Languages = UEclipseLocalizationLibrary::GetSupportedLanguageCodes();
    if (Languages.IsEmpty()) return;
    const FName Current = UEclipseLocalizationLibrary::GetLanguageCode();
    int32 Index = Languages.IndexOfByKey(Current);
    Index = (Index + 1) % Languages.Num();
    if (UEclipseLocalizationLibrary::SetLanguageCode(Languages[Index]))
    {
        ApplyLocalization();
        ShowSettings();
    }
}

void UEclipseMobileHUD::CycleLookSensitivity()
{
    const float Current = UEclipseLocalizationLibrary::GetLookSensitivity();
    const TArray<float> Steps = { 0.75f, 1.0f, 1.25f, 1.5f };
    int32 Index = 0;
    for (int32 i = 0; i < Steps.Num(); ++i)
        if (FMath::IsNearlyEqual(Current, Steps[i], 0.03f)) { Index = i; break; }
    UEclipseLocalizationLibrary::SetLookSensitivity(Steps[(Index + 1) % Steps.Num()]);
    ApplyLocalization();
    ShowSettings();
}

void UEclipseMobileHUD::CycleGraphicsQuality()
{
    if (!GEngine) return;
    UGameUserSettings* Settings = GEngine->GetGameUserSettings();
    if (!Settings) return;
    const int32 NextQuality = (Settings->GetOverallScalabilityLevel() + 1) % 4;
    Settings->SetOverallScalabilityLevel(NextQuality);
    Settings->ApplySettings(false);
    Settings->SaveSettings();
    ApplyLocalization();
    ShowSettings();
}

void UEclipseMobileHUD::ApplyLocalization()
{
    auto SetTextByName = [this](const FName WidgetName, const FName Key)
    {
        if (UTextBlock* TextWidget = Cast<UTextBlock>(WidgetTree->FindWidget(WidgetName)))
            TextWidget->SetText(UEclipseLocalizationLibrary::Localize(Key));
    };

    SetTextByName(TEXT("HealthLabel"), TEXT("vitality"));
    SetTextByName(TEXT("StaminaLabel"), TEXT("endurance"));
    SetTextByName(TEXT("DodgeButton_Text"), TEXT("dodge"));
    SetTextByName(TEXT("LockOnButton_Text"), TEXT("lock"));
    SetTextByName(TEXT("AttackButton_Text"), TEXT("light"));
    SetTextByName(TEXT("HeavyAttackButton_Text"), TEXT("heavy"));
    SetTextByName(TEXT("ParryButton_Text"), TEXT("parry"));
    SetTextByName(TEXT("GuardButton_Text"), TEXT("guard"));
    SetTextByName(TEXT("FlaskButton_Text"), TEXT("flask"));
    SetTextByName(TEXT("MenuButton_Text"), TEXT("menu"));
    SetTextByName(TEXT("InventoryEntry_Label"), TEXT("inventory"));
    SetTextByName(TEXT("EquipmentEntry_Label"), TEXT("equipment"));
    SetTextByName(TEXT("StatusEntry_Label"), TEXT("status"));
    SetTextByName(TEXT("MapEntry_Label"), TEXT("world_map"));
    SetTextByName(TEXT("SettingsEntry_Label"), TEXT("settings"));
    SetTextByName(TEXT("CloseMenuLabel"), TEXT("return_game"));
    SetTextByName(TEXT("CloseWorldMapLabel"), TEXT("return"));
    SetTextByName(TEXT("CloseSettingsLabel"), TEXT("return"));
    if (UTextBlock* SettingsTitle = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("SettingsTitle"))))
        SettingsTitle->SetText(UEclipseLocalizationLibrary::Localize(TEXT("settings")));
    if (UTextBlock* MapTitle = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("WorldMapTitle"))))
        MapTitle->SetText(FText::FromString(FString::Printf(TEXT("%s  |  %s"),
            *UEclipseLocalizationLibrary::Localize(TEXT("ashen_march")).ToString(),
            *UEclipseLocalizationLibrary::Localize(TEXT("field_survey")).ToString())));
    if (MapCoordinateText)
        MapCoordinateText->SetText(FText::FromString(FString::Printf(TEXT("%s  |  -- , --"),
            *UEclipseLocalizationLibrary::Localize(TEXT("current_position")).ToString())));
    if (MapDiscoverySummary)
        MapDiscoverySummary->SetText(FText::FromString(FString::Printf(TEXT("%s  0  |  %s  0"),
            *UEclipseLocalizationLibrary::Localize(TEXT("regions_discovered")).ToString(),
            *UEclipseLocalizationLibrary::Localize(TEXT("map_markers")).ToString())));
    if (LanguageButtonLabel)
        LanguageButtonLabel->SetText(FText::Format(
            FText::FromString(TEXT("{0}: {1}")),
            UEclipseLocalizationLibrary::Localize(TEXT("language")),
            UEclipseLocalizationLibrary::GetLanguageDisplayName(UEclipseLocalizationLibrary::GetLanguageCode())));
    if (SensitivityButtonLabel)
        SensitivityButtonLabel->SetText(FText::Format(
            FText::FromString(TEXT("{0}: {1}%")),
            UEclipseLocalizationLibrary::Localize(TEXT("camera_sensitivity")),
            FText::AsNumber(FMath::RoundToInt(UEclipseLocalizationLibrary::GetLookSensitivity() * 100.0f))));
    if (GraphicsButtonLabel)
    {
        const UGameUserSettings* Settings = GEngine ? GEngine->GetGameUserSettings() : nullptr;
        const int32 Quality = Settings ? FMath::Clamp(Settings->GetOverallScalabilityLevel(), 0, 3) : 1;
        const FName QualityKey = Quality == 0 ? FName(TEXT("low"))
            : Quality == 1 ? FName(TEXT("medium"))
            : Quality == 2 ? FName(TEXT("high")) : FName(TEXT("epic"));
        GraphicsButtonLabel->SetText(FText::Format(
            FText::FromString(TEXT("{0}: {1}")),
            UEclipseLocalizationLibrary::Localize(TEXT("graphics_quality")),
            UEclipseLocalizationLibrary::Localize(QualityKey)));
    }

    const bool bArabic = UEclipseLocalizationLibrary::GetLanguageCode() == FName(TEXT("ar"));
    const ETextJustify::Type FlowJustification = bArabic ? ETextJustify::Right : ETextJustify::Left;
    for (const FName Name : {
        FName(TEXT("HealthLabel")), FName(TEXT("StaminaLabel")), FName(TEXT("StatusEffectText")),
        FName(TEXT("MapCoordinateText")), FName(TEXT("MapDiscoverySummary")), FName(TEXT("MenuDetailText")),
        FName(TEXT("LanguageButton_Label")), FName(TEXT("GraphicsButton_Label")), FName(TEXT("SensitivityButton_Label")),
        FName(TEXT("DodgeButton_Text")), FName(TEXT("LockOnButton_Text")), FName(TEXT("AttackButton_Text")),
        FName(TEXT("HeavyAttackButton_Text")), FName(TEXT("ParryButton_Text")), FName(TEXT("GuardButton_Text")),
        FName(TEXT("FlaskButton_Text")), FName(TEXT("InventoryEntry_Label")), FName(TEXT("EquipmentEntry_Label")),
        FName(TEXT("StatusEntry_Label")), FName(TEXT("MapEntry_Label")), FName(TEXT("SettingsEntry_Label")),
        FName(TEXT("CloseMenuLabel")), FName(TEXT("CloseWorldMapLabel")), FName(TEXT("CloseSettingsLabel")) })
    {
        if (UTextBlock* TextWidget = Cast<UTextBlock>(WidgetTree->FindWidget(Name)))
            TextWidget->SetJustification(FlowJustification);
    }
}
