#include "W_AchievementPopUpIcon.h"
#include "Components/TextBlock.h"
#include "Components/CanvasPanel.h"
#include "Framework/Application/SlateApplication.h"

void UW_AchievementPopUpIcon::NativeConstruct()
{
	Super::NativeConstruct();
	
	SetVisibility(ESlateVisibility::Visible);
}

FReply UW_AchievementPopUpIcon::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	SkipAnimation();
	return FReply::Handled();
}

void UW_AchievementPopUpIcon::InitPopUp(FString _AchievementName)
{
	if (AchievementName)
	{
		AchievementName->SetText(FText::FromString(_AchievementName));
		UE_LOG(LogTemp, Warning, TEXT("Achievement text set to: %s"), *_AchievementName);
	}
}

void UW_AchievementPopUpIcon::StartAnimation()
{
	UE_LOG(LogTemp, Warning, TEXT("StartAnimation called - Achievement displayed"));
	bIsVisible = true;
	SetVisibility(ESlateVisibility::Visible);
}

void UW_AchievementPopUpIcon::SkipAnimation()
{
	if (bIsVisible)
	{
		bIsVisible = false;
		OnIconFinished.Broadcast();
	}
}