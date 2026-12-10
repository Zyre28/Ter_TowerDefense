// Fill out your copyright notice in the Description page of Project Settings.


#include "W_PlantReloadBar.h"

#include "ResourceManager.h"
#include "W_PlantReloadIcon.h"
#include "UA_Game.h"
#include "W_PlantUpgradeMenu.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "PaperSprite.h"
#include "Kismet/GameplayStatics.h"

void UW_PlantReloadBar::NativeConstruct()
{
	Super::NativeConstruct();

	AResourceManager* RM = Cast<AResourceManager>(
		UGameplayStatics::GetActorOfClass(GetWorld(), AResourceManager::StaticClass())
	);

	if (RM)
		RM->OnPlantReloading.AddDynamic(this, &UW_PlantReloadBar::OnPlantReloading);
}

void UW_PlantReloadBar::InitBar()
{
	PlantsBar->ClearChildren();
	Slots.Empty();

	UUA_Game* GameInstance = Cast<UUA_Game>(GetGameInstance());
	if (!GameInstance){
		UE_LOG(LogTemp, Error, TEXT("InitBar: GameInstance is NULL"));
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("InitBar: SelectedPlants count = %d"), GameInstance->SelectedPlants.Num());
	for (const FString& PlantName : GameInstance->SelectedPlants)
	{
		FPlantData* Data = GameInstance->PlantsData.Find(PlantName);
		if (!Data) 
		{
			UE_LOG(LogTemp, Error, TEXT("InitBar: PlantData not found for %s"), *PlantName);
			continue;
		}
		UE_LOG(LogTemp, Warning, TEXT("InitBar: SlotWidgetClass is %s"),
			SlotWidgetClass ? *SlotWidgetClass->GetName() : TEXT("NULL"))

		UW_PlantReloadIcon* _Slot = CreateWidget<UW_PlantReloadIcon>(this, SlotWidgetClass);
		if (!_Slot)
		{
			UE_LOG(LogTemp, Error, TEXT("InitBar: CreateWidget failed"));
			continue;
		}

		_Slot->InitSlot(Data->Icon, FText::FromString(Data->PlantName), Data->ReloadTime);
		UE_LOG(LogTemp, Warning, TEXT("InitBar: Slot created for %s"), *PlantName);
		UVerticalBoxSlot* BoxSlot = PlantsBar->AddChildToVerticalBox(_Slot);
		if (BoxSlot)
		{
			UE_LOG(LogTemp, Warning, TEXT("InitBar: BoxSlot  %s"), *PlantName);
			BoxSlot->SetPadding(FMargin(50.f, 20.f));
			BoxSlot->SetHorizontalAlignment(HAlign_Fill);
		}

		Slots.Add(_Slot);
	}
}

void UW_PlantReloadBar::OnPlantReloading(FString PlantName)
{
	for (UW_PlantReloadIcon* _Slot : Slots)
	{
		UE_LOG(LogTemp, Warning, TEXT("InitBar: PlantName  %s"), *PlantName);
		UE_LOG(LogTemp, Warning, TEXT("InitBar: _SlotName  %s"), *_Slot->GetPlantName());
		if (_Slot->GetPlantName() == PlantName)
		{
			UE_LOG(LogTemp, Warning, TEXT("InitBar: PlantName == _SlotName  %s"), *PlantName);
			_Slot->StartReload();
		}
	}
}

UW_PlantReloadIcon* UW_PlantReloadBar::GetSlot(int32 Index)
{
	if (Slots.IsValidIndex(Index))
		return Slots[Index];
	return nullptr;
}
