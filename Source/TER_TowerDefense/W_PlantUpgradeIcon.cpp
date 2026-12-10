#include "W_PlantUpgradeIcon.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetLayoutLibrary.h"

void UW_PlantUpgradeIcon::NativeConstruct()
{
    Super::NativeConstruct();

    if (Tooltip)
    {
        Tooltip->InitTooltipText(UpgradeDescription);
        Tooltip->SetVisibility(ESlateVisibility::Hidden);
    }

    if (ButtonText)
        ButtonText->SetText(UpgradeName);

    if (UpgradeButton)
    {
        UpgradeButton->OnHovered.AddDynamic(this, &UW_PlantUpgradeIcon::OnButtonHovered);
        UpgradeButton->OnUnhovered.AddDynamic(this, &UW_PlantUpgradeIcon::OnButtonUnhovered);
        UpgradeButton->OnClicked.AddDynamic(this, &UW_PlantUpgradeIcon::OnButtonClicked);
    }
}

void UW_PlantUpgradeIcon::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (Tooltip && Tooltip->GetVisibility() == ESlateVisibility::Visible)
    {
        FVector2D MousePosition;
        APlayerController* PC = GetOwningPlayer();
        if (!PC) return;

        PC->GetMousePosition(MousePosition.X, MousePosition.Y);
        float Scale = UWidgetLayoutLibrary::GetViewportScale(GetWorld());
        FVector2D ScaledPos = MousePosition / Scale + FVector2D(15.f, 15.f);
        Tooltip->SetPositionInViewport(ScaledPos, false);
    }
}

void UW_PlantUpgradeIcon::RefreshState(int32 State)
{
    CurrentState = State;

    if (State == -1)
    {
        SetVisibility(ESlateVisibility::Collapsed);
        return;
    }

    SetVisibility(ESlateVisibility::Visible);

    if (State == 0)
    {
        UpgradeButton->SetIsEnabled(true);
    }
    else if (State == 1)
    {
        UpgradeButton->SetIsEnabled(false);
        UpgradeButton->SetColorAndOpacity(FLinearColor(0.3f, 0.3f, 0.3f, 1.f));
    }
}

void UW_PlantUpgradeIcon::OnButtonHovered()
{
    if (Tooltip)
    {
        Tooltip->SetVisibility(ESlateVisibility::Visible);
    }
}

void UW_PlantUpgradeIcon::OnButtonUnhovered()
{
    if (Tooltip)
    {
        Tooltip->SetVisibility(ESlateVisibility::Hidden);
    }
}

void UW_PlantUpgradeIcon::OnButtonClicked()
{
    if (CurrentState == 0)
        OnUpgradeClicked.Broadcast(UpgradeIndex);
}