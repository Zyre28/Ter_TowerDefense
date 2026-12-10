// Fill out your copyright notice in the Description page of Project Settings.

#include "W_SettingsMainMenu.h"

#include "UA_Game.h"
#include "Components/Slider.h"
#include "Components/CheckBox.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "GameFramework/GameUserSettings.h"

void UW_SettingsMainMenu::NativeConstruct()
{
    Super::NativeConstruct();

    GameInstance = Cast<UUA_Game>(GetGameInstance());
    if (!GameInstance)
    {
        return;
    }

    if (MusicSlider)
    {
        MusicSlider->OnValueChanged.AddDynamic(this, &UW_SettingsMainMenu::OnMusicSliderChanged);
        MusicSlider->SetValue(GameInstance->MusicVolume);
    }

    if (SFXSlider)
    {
        SFXSlider->SetValue(GameInstance->SFXVolume);
        SFXSlider->OnValueChanged.AddDynamic(this, &UW_SettingsMainMenu::OnSFXSliderChanged);
    }

    // Lier la case à cocher
    if (OptionCheckBox)
    {
        OptionCheckBox->OnCheckStateChanged.AddDynamic(this, &UW_SettingsMainMenu::OnOptionCheckBoxChanged);
        OptionCheckBox->SetIsChecked(GameInstance->bCheatEnabled);
    }

    // Mettre à jour l'affichage
    UpdateMusicValueText();
    UpdateSFXValueText();
    
    ApplyMusicVolume();
    ApplySFXVolume();
}

void UW_SettingsMainMenu::OnMusicSliderChanged(float Value)
{
    GameInstance->MusicVolume = Value;
    UpdateMusicVolume(Value);
    UpdateMusicValueText();
}

void UW_SettingsMainMenu::OnSFXSliderChanged(float Value)
{
    GameInstance->SFXVolume = Value;
    UpdateSFXVolume(Value);
    UpdateSFXValueText();
    PlayTestSound();
}

void UW_SettingsMainMenu::OnOptionCheckBoxChanged(bool bIsChecked)
{
    GameInstance->bCheatEnabled = bIsChecked;
    UE_LOG(LogTemp, Error, TEXT("bCheatEnabled (Settings) : %s"), GameInstance->bCheatEnabled ? TEXT("true") : TEXT("false"));
}

void UW_SettingsMainMenu::UpdateMusicVolume(float Value)
{
    GameInstance->MusicVolume = Value;
    ApplyMusicVolume();
}

void UW_SettingsMainMenu::UpdateSFXVolume(float Value)
{
    GameInstance->SFXVolume = Value;
    ApplySFXVolume();
}

void UW_SettingsMainMenu::ApplyMusicVolume()
{
    if (MusicSoundClass)
    {
        MusicSoundClass->Properties.Volume = GameInstance->MusicVolume;
    }
}

void UW_SettingsMainMenu::ApplySFXVolume()
{
    if (SFXSoundClass)
    {
        SFXSoundClass->Properties.Volume = GameInstance->SFXVolume;
    }
}

void UW_SettingsMainMenu::UpdateMusicValueText()
{
    if (MusicValueText)
    {
        int32 PercentValue = FMath::RoundToInt(GameInstance->MusicVolume * 100);
        MusicValueText->SetText(FText::FromString(FString::Printf(TEXT("%d%%"), PercentValue)));
    }
}

void UW_SettingsMainMenu::UpdateSFXValueText()
{
    if (SFXValueText)
    {
        int32 PercentValue = FMath::RoundToInt(GameInstance->SFXVolume * 100);
        SFXValueText->SetText(FText::FromString(FString::Printf(TEXT("%d%%"), PercentValue)));
    }
}

void UW_SettingsMainMenu::PlayTestSound()
{
    if (!TestSFXSound || !GameInstance) return;
    
    UGameplayStatics::PlaySound2D(this, TestSFXSound, GameInstance->SFXVolume);
}