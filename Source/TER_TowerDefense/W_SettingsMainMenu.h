// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_SettingsMainMenu.generated.h"

class UUA_Game;
/**
 * 
 */
UCLASS()
class TER_TOWERDEFENSE_API UW_SettingsMainMenu : public UUserWidget
{
    GENERATED_BODY()

public:

    UFUNCTION(BlueprintCallable, Category = "Settings")
    void UpdateMusicVolume(float Value);
    
    UFUNCTION(BlueprintCallable, Category = "Settings")
    void UpdateSFXVolume(float Value);

protected:
    virtual void NativeConstruct() override;
    
    UPROPERTY(meta = (BindWidget))
    class USlider* MusicSlider;
    
    UPROPERTY(meta = (BindWidget))
    class USlider* SFXSlider;
    
    UPROPERTY(meta = (BindWidget))
    class UCheckBox* OptionCheckBox;
    
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* MusicValueText;
    
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* SFXValueText;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    USoundClass* MusicSoundClass;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
    USoundClass* SFXSoundClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio|Test")
    USoundBase* TestSFXSound;

    UPROPERTY()
    UUA_Game* GameInstance;
    
    UFUNCTION()
    void OnMusicSliderChanged(float Value);
    
    UFUNCTION()
    void OnSFXSliderChanged(float Value);
    
    UFUNCTION()
    void OnOptionCheckBoxChanged(bool bIsChecked);

private:
    void UpdateMusicValueText();
    void UpdateSFXValueText();
    
    void ApplyMusicVolume();
    void ApplySFXVolume();
    void PlayTestSound();
};