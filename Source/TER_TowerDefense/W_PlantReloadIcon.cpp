// Fill out your copyright notice in the Description page of Project Settings.


#include "W_PlantReloadIcon.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "PaperSprite.h"
#include "Components/TextBlock.h"

void UW_PlantReloadIcon::InitSlot(UPaperSprite* Icon, FText _PlantName, float _TotalReloadTime)
{
	ReloadBar->SetPercent(0);
	
	PlantName->SetText(_PlantName);
	TotalReloadTime = _TotalReloadTime;
	
	if (PlantIcon && Icon)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(Icon);
		PlantIcon->SetBrush(Brush);
	}
}

void UW_PlantReloadIcon::StartReload()
{
	if (ReloadBar)
	{
		UE_LOG(LogTemp, Warning, TEXT("InitIcon : is reloading"));
		ReloadBar->SetPercent(1);
		RemainingTime = TotalReloadTime;
		bIsReloading = true;
	}
}

void UW_PlantReloadIcon::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	//UE_LOG(LogTemp, Warning, TEXT("InitIcon : is reloading %hhd"), bIsReloading);
	if (bIsReloading)
	{
		RemainingTime -= InDeltaTime;
		RemainingTime = FMath::Max(0.f, RemainingTime);
		if (RemainingTime == 0.f)
		{
			UE_LOG(LogTemp, Warning, TEXT("InitIcon : reloading ended"));
			bIsReloading = false;
		}
		float percent = RemainingTime / TotalReloadTime;
		ReloadBar->SetPercent(percent);
	}
}

FString UW_PlantReloadIcon::GetPlantName()
{
	return PlantName->GetText().ToString();
}