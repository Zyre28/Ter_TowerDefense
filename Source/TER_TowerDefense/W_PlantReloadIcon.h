// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_PlantReloadIcon.generated.h"

class UPaperSprite;
/**
 * 
 */
UCLASS()
class TER_TOWERDEFENSE_API UW_PlantReloadIcon : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void InitSlot(UPaperSprite* Icon, FText _PlantName, float _TotalReloadTime);

	UFUNCTION(BlueprintCallable)
	void StartReload(); 
	
	UFUNCTION()
	FString GetPlantName();

protected:
	UPROPERTY(meta = (BindWidget))
	class UImage* PlantIcon;
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* PlantName;

	UPROPERTY(meta = (BindWidget))
	class UImage* ReloadOverlay;

	UPROPERTY(meta = (BindWidget))
	class UProgressBar* ReloadBar;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	bool bIsReloading = false;
	float TotalReloadTime = 1.f;
	float RemainingTime = 0.f;
	
};