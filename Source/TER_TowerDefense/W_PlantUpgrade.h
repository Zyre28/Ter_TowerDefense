// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_PlantUpgrade.generated.h"

class UUA_Game;
struct FPlantData;
class UButton;
/**
 * 
 */
UCLASS()
class TER_TOWERDEFENSE_API UW_PlantUpgrade : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;

public:
    UPROPERTY(meta = (BindWidget))
    UButton* Button_0;

    UPROPERTY(meta = (BindWidget))
    UButton* Button_1;

    UPROPERTY(meta = (BindWidget))
    UButton* Button_2;

    UPROPERTY(meta = (BindWidget))
    UButton* Button_3;

    UPROPERTY(meta = (BindWidget))
    UButton* Button_4;

    UPROPERTY(meta = (BindWidget))
    UButton* Button_5;

    UPROPERTY(meta = (BindWidget))
    UButton* Button_6;

    UPROPERTY(meta = (BindWidget))
    UButton* Button_7;

    UPROPERTY(meta = (BindWidget))
    UButton* CloseButton;

    FPlantData* PlantData = nullptr;
    bool bUpgradeDoneThisSession = false;

    UFUNCTION(BlueprintCallable)
    void InitWidget(FPlantData& _PlantData);

private:
    UPROPERTY()
    UUA_Game* GameInstance;
    
    void RefreshButtons();
    bool CanUnlock(int32 Index) const;

    UFUNCTION() void OnButton0Clicked();
    UFUNCTION() void OnButton1Clicked();
    UFUNCTION() void OnButton2Clicked();
    UFUNCTION() void OnButton3Clicked();
    UFUNCTION() void OnButton4Clicked();
    UFUNCTION() void OnButton5Clicked();
    UFUNCTION() void OnButton6Clicked();
    UFUNCTION() void OnButton7Clicked();

    void TryUnlock(int32 Index);
    UFUNCTION() void OnCloseClicked();
};