#include "W_PlantUpgradeMenu.h"

#include "GenerateManager.h"
#include "W_PlantUpgradeIcon.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "PaperSprite.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"


void UW_PlantUpgradeMenu::NativeConstruct()
{
    Super::NativeConstruct();

    if (QuitButton)
    {
        QuitButton->OnClicked.AddDynamic(this, &UW_PlantUpgradeMenu::OnQuitClicked);
    }
}

void UW_PlantUpgradeMenu::InitUpgradeMenu(FPlantData& PlantData)
{
    CurrentPlantData = &PlantData;
    UpgradeIcons.Empty();
    UpgradeCanvas->ClearChildren();

    TArray<FVector2D> Positions = GetIconPositions();

    for (int32 i = 0; i < 8; i++)
    {
        UW_PlantUpgradeIcon* Icon = CreateWidget<UW_PlantUpgradeIcon>(this, IconWidgetClass);
        if (!Icon) continue;

        Icon->UpgradeIndex = i;
        Icon->UpgradeName = FText::FromString(PlantData.Upgrades.Names[i]);
        Icon->UpgradeDescription = FText::FromString(PlantData.Upgrades.Descriptions[i]);
        Icon->OnUpgradeClicked.AddDynamic(this, &UW_PlantUpgradeMenu::OnUpgradeClicked);

        if (PlantData.Upgrades.Icones.IsValidIndex(i) && Icon->UpgradeButton)
        {
            FSlateBrush Brush;
            Brush.SetResourceObject(PlantData.Upgrades.Icones[i]);
            FButtonStyle Style = Icon->UpgradeButton->GetStyle();
            Style.Normal = Brush;
            Style.Hovered = Brush;
            Style.Pressed = Brush;
            Icon->UpgradeButton->SetStyle(Style);
        }
        
        UCanvasPanelSlot* _Slot = UpgradeCanvas->AddChildToCanvas(Icon);
        _Slot->SetAnchors(FAnchors(0.5f, 0.5f));
        _Slot->SetAlignment(FVector2D(0.5f, 0.5f));
        _Slot->SetPosition(Positions[i]);
        _Slot->SetSize(IconSize);

        UpgradeIcons.Add(Icon);
    }
    
    UImage* PlantIconWidget = NewObject<UImage>(UpgradeCanvas);
    if (PlantIconWidget && PlantData.Icon)
    {
        FSlateBrush Brush;
        Brush.SetResourceObject(PlantData.Icon);
        PlantIconWidget->SetBrush(Brush);

        UCanvasPanelSlot* IconSlot = UpgradeCanvas->AddChildToCanvas(PlantIconWidget);
        IconSlot->SetAnchors(FAnchors(0.5f, 0.5f));
        IconSlot->SetAlignment(FVector2D(0.5f, 0.5f));

        IconSlot->SetPosition(FVector2D(0.f, -350.f));
        IconSlot->SetSize(IconSize);
    }
    
    UTextBlock* PlantName = NewObject<UTextBlock>(UpgradeCanvas);
    if (PlantName)
    {
        PlantName->SetText(FText::FromString(PlantData.PlantName));
        UCanvasPanelSlot* NameSlot = UpgradeCanvas->AddChildToCanvas(PlantName);
        NameSlot->SetAnchors(FAnchors(0.5f, 0.5f));
        NameSlot->SetAlignment(FVector2D(0.5f, 0.f));
        NameSlot->SetPosition(FVector2D(0.f, -350.f + IconSize.Y * 0.5f + 10.f));
    }
    
    TArray<FVector2D> Pos = GetIconPositions();
    
    auto Bottom = [&](FVector2D P) { return P + FVector2D(0.f, IconSize.Y * 0.5f); };
    auto Top = [&](FVector2D P) { return P - FVector2D(0.f, IconSize.Y * 0.5f); };

    Arrows.Empty();
    Arrows.Add(SpawnArrow(Bottom(Pos[0]), Top(Pos[1])));
    Arrows.Add(SpawnArrow(Bottom(Pos[0]), Top(Pos[2])));
    Arrows.Add(SpawnArrow(Bottom(Pos[1]), Top(Pos[3])));
    Arrows.Add(SpawnArrow(Bottom(Pos[2]), Top(Pos[3])));
    Arrows.Add(SpawnArrow(Bottom(Pos[4]), Top(Pos[5])));
    Arrows.Add(SpawnArrow(Bottom(Pos[4]), Top(Pos[6])));
    Arrows.Add(SpawnArrow(Bottom(Pos[5]), Top(Pos[7])));
    Arrows.Add(SpawnArrow(Bottom(Pos[6]), Top(Pos[7])));

    RefreshAllStates();
}

TArray<FVector2D> UW_PlantUpgradeMenu::GetIconPositions() const
{
    FVector2D ViewportSize = UWidgetLayoutLibrary::GetViewportSize(GetWorld());
    FVector2D Center = FVector2D(0.f, -0.f);
    const float H = 150.f;
    const float W = 150.f;

    return {
        Center + FVector2D(-W * 1.5f, -H * 1.5f),
        Center + FVector2D(-W * 2.5f, 0.f),
        Center + FVector2D(-W * 0.5f, 0.f),
        Center + FVector2D(-W * 1.5f, H * 1.5f),

        Center + FVector2D(W * 1.5f, -H * 1.5f),
        Center + FVector2D(W * 0.5f, 0.f),
        Center + FVector2D(W * 2.5f, 0.f),
        Center + FVector2D(W * 1.5f, H * 1.5f),
    };
}

UImage* UW_PlantUpgradeMenu::SpawnArrow(FVector2D From, FVector2D To)
{
    if (!ArrowTexture) return nullptr;

    UImage* Arrow = NewObject<UImage>(UpgradeCanvas);
    if (!Arrow) return nullptr;

    FSlateBrush Brush;
    Brush.SetResourceObject(ArrowTexture);
    Arrow->SetBrush(Brush);

    UCanvasPanelSlot* _Slot = UpgradeCanvas->AddChildToCanvas(Arrow);
    if (!_Slot) return nullptr;

    FVector2D Mid = (From + To) * 0.5f;
    float Distance = FVector2D::Distance(From, To);
    FVector2D Dir = To - From;
    float Angle = FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X));

    _Slot->SetAnchors(FAnchors(0.5f, 0.5f));
    _Slot->SetAlignment(FVector2D(0.5f, 0.5f));
    _Slot->SetPosition(Mid);
    _Slot->SetSize(FVector2D(Distance, 30.f));

    Arrow->SetRenderTransformAngle(Angle);
    return Arrow;
}

void UW_PlantUpgradeMenu::OnUpgradeClicked(int32 UpgradeIndex)
{
    if (!CurrentPlantData) return;

    TArray<int32>& States = CurrentPlantData->Upgrades.States;

    // Vérifie les conditions avant d'activer
    bool bCanUnlock = false;
    switch (UpgradeIndex)
    {
        case 0: bCanUnlock = true; break;
        case 4: bCanUnlock = true; break;
        case 1: bCanUnlock = (States[0] == 1); break;
        case 2: bCanUnlock = (States[0] == 1); break;
        case 5: bCanUnlock = (States[4] == 1); break;
        case 6: bCanUnlock = (States[4] == 1); break;
        case 3: bCanUnlock = (States[1] == 1 && States[2] == 1); break;
        case 7: bCanUnlock = (States[5] == 1 && States[6] == 1); break;
        default: break;
    }

    if (bCanUnlock && NumberOfUpgrades > 0)
    {
        NumberOfUpgrades--;
        States[UpgradeIndex] = 1;
        RefreshAllStates();
    }
}

void UW_PlantUpgradeMenu::RefreshAllStates()
{
    if (!CurrentPlantData) return;

    TArray<int32>& States = CurrentPlantData->Upgrades.States;

    // Applique les états sur chaque icône
    for (int32 i = 0; i < UpgradeIcons.Num(); i++)
    {
        if (UpgradeIcons[i])
            UpgradeIcons[i]->RefreshState(States[i]);
    }
    TArray<int32> ArrowTargets = { 1, 2, 3, 3, 5, 6, 7, 7 };
    for (int32 i = 0; i < Arrows.Num(); i++)
    {
        if (!Arrows[i]) continue;
        int32 TargetIndex = ArrowTargets[i];
        bool bVisible = States[TargetIndex] != -1;
        Arrows[i]->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    }
}

void UW_PlantUpgradeMenu::OnQuitClicked()
{
    UUA_Game* GameInstance = Cast<UUA_Game>(GetGameInstance());
    if (GameInstance)
    {
		
        AGenerateManager* GenerateManager = Cast<AGenerateManager>(
            UGameplayStatics::GetActorOfClass(GetWorld(), AGenerateManager::StaticClass()));
        if (GenerateManager)
        {
            GenerateManager->EndOfLevel();
        }
		
        RemoveFromParent();
        APlayerController* PC = GetWorld()->GetFirstPlayerController();
        if (PC)
        {
            PC->SetInputMode(FInputModeGameOnly());
            PC->SetShowMouseCursor(false);
        }
    }
}

void UW_PlantUpgradeMenu::NativeDestruct()
{
    Super::NativeDestruct();

    for (UW_PlantUpgradeIcon* Icon : UpgradeIcons)
    {
        if (Icon)
        {
            Icon->RemoveFromParent();
        }
    }

    UpgradeIcons.Empty();
}