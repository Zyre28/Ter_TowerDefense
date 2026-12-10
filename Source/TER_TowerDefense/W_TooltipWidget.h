#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_TooltipWidget.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API UW_TooltipWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitTooltipText(const FText& TooltipText);
	
protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TooltipTextBlock;

	virtual void NativeConstruct() override;
};