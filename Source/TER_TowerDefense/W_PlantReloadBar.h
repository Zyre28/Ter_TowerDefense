// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_PlantReloadBar.generated.h"

struct FPlantData;
class UW_PlantReloadIcon;
/**
 * 
 */
UCLASS()
class TER_TOWERDEFENSE_API UW_PlantReloadBar : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void InitBar();

	UFUNCTION(BlueprintCallable)
	UW_PlantReloadIcon* GetSlot(int32 Index);

protected:
	
	virtual void NativeConstruct() override;
	
	UPROPERTY(meta = (BindWidget))
	class UVerticalBox* PlantsBar;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UW_PlantReloadIcon> SlotWidgetClass;

private:
	UPROPERTY()
	TArray<UW_PlantReloadIcon*> Slots;
	
	UFUNCTION()
	void OnPlantReloading(FString PlantName);
};
