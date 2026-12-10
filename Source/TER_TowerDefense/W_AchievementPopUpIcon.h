#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_AchievementPopUpIcon.generated.h"

class UTextBlock;
class UCanvasPanel;
class UW_AchievementPopUpManager;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnIconAnimationFinished);

UCLASS()
class TER_TOWERDEFENSE_API UW_AchievementPopUpIcon : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

public:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AchievementName;

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* PopUpCanvas;

	UPROPERTY()
	FOnIconAnimationFinished OnIconFinished;

	void InitPopUp(FString _AchievementName);
	void StartAnimation();
	void SkipAnimation();

private:
	bool bIsVisible = false;
};