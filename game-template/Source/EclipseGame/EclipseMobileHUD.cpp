#include "EclipseMobileHUD.h"

#include "EclipseCharacter.h"
#include "EclipseBossBase.h"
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
    MapTitle->SetText(FText::FromString(TEXT("THE SHATTERED REALM")));
    MapTitle->SetJustification(ETextJustify::Center);
    MapContent->AddChildToVerticalBox(MapTitle);

    MapCoordinateText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("MapCoordinateText"));
    MapCoordinateText->SetText(FText::FromString(TEXT("CURRENT POSITION  |  -- , --")));
    MapCoordinateText->SetJustification(ETextJustify::Center);
    MapContent->AddChildToVerticalBox(MapCoordinateText);

    UCanvasPanel* MapCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("WorldMapCanvas"));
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

    const auto AddMapLabel = [this, MapCanvas](const FName Name, const FString& Caption, const FVector2D Position, const FVector2D Size)
    {
        UTextBlock* Label = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), Name);
        Label->SetText(FText::FromString(Caption));
        if (UCanvasPanelSlot* Slot = MapCanvas->AddChildToCanvas(Label))
        {
            Slot->SetPosition(Position);
            Slot->SetSize(Size);
        }
    };
    AddMapLabel(TEXT("MapRegionNorth"), TEXT("CROWN OF ASH"), FVector2D(190.0f, 28.0f), FVector2D(180.0f, 28.0f));
    AddMapLabel(TEXT("MapRegionWest"), TEXT("DROWNED MARCH"), FVector2D(18.0f, 155.0f), FVector2D(170.0f, 28.0f));
    AddMapLabel(TEXT("MapRegionEast"), TEXT("VEILED HIGHLANDS"), FVector2D(365.0f, 150.0f), FVector2D(180.0f, 28.0f));
    AddMapLabel(TEXT("MapRegionSouth"), TEXT("HOLLOW LOWLANDS"), FVector2D(190.0f, 300.0f), FVector2D(180.0f, 28.0f));
    AddMapLabel(TEXT("MapRegionCenter"), TEXT("ECLIPSE HEART"), FVector2D(205.0f, 165.0f), FVector2D(150.0f, 28.0f));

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
    }
    else
    {
        BossTitleText->SetVisibility(ESlateVisibility::Collapsed);
        BossHealthBar->SetVisibility(ESlateVisibility::Collapsed);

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
    const AEclipseCharacter* Character = Cast<AEclipseCharacter>(GetOwningPlayerPawn());
    if (!Character)
    {
        SetMenuDetail(TEXT("WORLD MAP\\n\\nPLAYER POSITION UNAVAILABLE."));
        return;
    }

    const FVector PlayerLocation = Character->GetActorLocation();
    const FRotator PlayerRotation = Character->GetActorRotation();
    const FVector Forward = PlayerRotation.Vector();
    const FVector Right = FRotationMatrix(PlayerRotation).GetScaledAxis(EAxis::Y);

    FString Map = TEXT("E C L I P S E  |  WORLD ATLAS\\n");
    Map += FString::Printf(TEXT("YOU  ◆  X %.0f  Y %.0f  Z %.0f\\n"), PlayerLocation.X, PlayerLocation.Y, PlayerLocation.Z);
    Map += FString::Printf(TEXT("FACING  %s\\n\\n"), *FString::SanitizeFloat(PlayerRotation.Yaw));
    Map += TEXT("NEARBY MARKED LOCATIONS\\n");
    Map += TEXT("────────────────────────\\n");

    struct FMapEntry
    {
        float Distance = 0.0f;
        FString Name;
        FString Type;
        FString Direction;
    };
    TArray<FMapEntry> Entries;

    for (TActorIterator<AActor> It(GetWorld()); It; ++It)
    {
        AActor* Actor = *It;
        if (!IsValid(Actor) || Actor == Character) continue;

        FString Type;
        if (Actor->ActorHasTag(TEXT("MapCheckpoint"))) Type = TEXT("CHECKPOINT  ◇");
        else if (Actor->ActorHasTag(TEXT("MapBossGate"))) Type = TEXT("BOSS GATE  ▲");
        else if (Actor->ActorHasTag(TEXT("MapLandmark"))) Type = TEXT("LANDMARK  ●");
        else continue;

        const FVector Offset = Actor->GetActorLocation() - PlayerLocation;
        const float Distance = Offset.Size();
        if (Distance > 3500.0f) continue;

        const float ForwardDot = FVector::DotProduct(Offset.GetSafeNormal(), Forward);
        const float RightDot = FVector::DotProduct(Offset.GetSafeNormal(), Right);
        FString Direction = ForwardDot > 0.35f ? TEXT("FRONT") : (ForwardDot < -0.35f ? TEXT("BEHIND") : TEXT("SIDE"));
        Direction += RightDot > 0.25f ? TEXT(" / RIGHT") : (RightDot < -0.25f ? TEXT(" / LEFT") : TEXT(""));

        FMapEntry& Entry = Entries.AddDefaulted_GetRef();
        Entry.Distance = Distance;
        Entry.Name = Actor->GetActorNameOrLabel();
        Entry.Type = Type;
        Entry.Direction = Direction;
    }

    Entries.Sort([](const FMapEntry& A, const FMapEntry& B) { return A.Distance < B.Distance; });
    if (Entries.IsEmpty())
    {
        Map += TEXT("No marked locations discovered nearby.\\n");
    }
    else
    {
        const int32 Count = FMath::Min(Entries.Num(), 12);
        for (int32 Index = 0; Index < Count; ++Index)
        {
            const FMapEntry& Entry = Entries[Index];
            Map += FString::Printf(TEXT("%02d  %s\\n    %s  |  %.0f m  |  %s\\n"),
                Index + 1, *Entry.Name, *Entry.Type, Entry.Distance / 100.0f, *Entry.Direction);
        }
    }

    Map += TEXT("\\nMAP LEGEND\\n◆ YOU   ◇ CHECKPOINT   ▲ BOSS GATE   ● LANDMARK\\n");
    Map += TEXT("Markers within 3,500 Unreal units use live world positions. Add one of these tags to placed level actors: MapCheckpoint, MapBossGate, MapLandmark.\\n");
    Map += TEXT("This is the first live atlas pass; a drawn terrain map, fog-of-war reveal and persistent discovery still require authored map assets and save integration.");
    SetMenuDetail(Map);
}

void UEclipseMobileHUD::ShowSettings()
{
    SetMenuDetail(TEXT("SETTINGS | Graphics, audio, accessibility and touch controls will be implemented as separate settings pages."));
}
