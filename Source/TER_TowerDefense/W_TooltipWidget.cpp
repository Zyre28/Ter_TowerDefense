#include "W_TooltipWidget.h"
#include "Components/TextBlock.h"

void UW_TooltipWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UW_TooltipWidget::InitTooltipText(const FText& TooltipText)
{
	if (TooltipTextBlock)
		TooltipTextBlock->SetText(TooltipText);
}
