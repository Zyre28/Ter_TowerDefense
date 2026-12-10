#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_TooltipWidget.h"
#include "W_PlantUpgradeIcon.generated.h"

class UImage;
class UButton;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpgradeClicked, int32, UpgradeIndex);

UCLASS()
class TER_TOWERDEFENSE_API UW_PlantUpgradeIcon : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
    UPROPERTY(meta = (BindWidget))
    UButton* UpgradeButton;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button")
    FText UpgradeDescription;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Button")
    FText UpgradeName;

    UPROPERTY(BlueprintReadWrite, Category = "Upgrade")
    int32 UpgradeIndex = 0;

    UPROPERTY(BlueprintAssignable)
    FOnUpgradeClicked OnUpgradeClicked;

    void RefreshState(int32 State);

protected:
    

    UPROPERTY(meta = (BindWidget))
    UTextBlock* ButtonText;

    UPROPERTY(meta = (BindWidget))
    UW_TooltipWidget* Tooltip;

private:
    int32 CurrentState = -1;

    UFUNCTION()
    void OnButtonHovered();

    UFUNCTION()
    void OnButtonUnhovered();

    UFUNCTION()
    void OnButtonClicked();
};