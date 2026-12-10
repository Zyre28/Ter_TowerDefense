#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_AchievementPopUpManager.generated.h"

class UW_AchievementPopUpIcon;
class UCanvasPanel;

UCLASS()
class TER_TOWERDEFENSE_API UW_AchievementPopUpManager : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

public:
    UPROPERTY(meta = (BindWidget))
    UCanvasPanel* PopUpCanvas;

    UPROPERTY(EditDefaultsOnly, Category = "Achievement")
    TSubclassOf<UW_AchievementPopUpIcon> IconWidgetClass;

    UPROPERTY(EditDefaultsOnly, Category = "Achievement")
    float AutoSkipDelay = 3.f;

    void AddAchievement(FString Name);
    UFUNCTION()
    void ShowNext();

private:
    TArray<FString> AchievementQueue;
    bool bIsDisplaying = false;

    UPROPERTY()
    UW_AchievementPopUpIcon* CurrentIcon = nullptr;

    FTimerHandle AutoSkipTimer;

    UFUNCTION()
    void OnAutoSkip();
};