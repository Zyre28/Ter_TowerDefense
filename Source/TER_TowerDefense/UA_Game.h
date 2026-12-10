// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "LevelType.h"
#include "UA_Game.generated.h"

class UW_AchievementPopUpManager;
class UPaperSprite;
class ALevelManager;
class AMC;

USTRUCT(BlueprintType)
struct FMapPath
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FLevelTypeData> Nodes;
};

USTRUCT(BlueprintType)
struct FUpgradeData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int32> States;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UPaperSprite*> Icones;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FString> Names;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FString> Descriptions;
};

USTRUCT(BlueprintType)
struct FPlantData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString PlantName = "";
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString PlantDescription = "hello";
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Availability = 0; //TODO -1 if not obtainable 
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHealth = 100;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentHealth = 100.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Robustness = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ActionInterval_1 = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ActionValue_1 = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ActionInterval_2 = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ActionValue_2 = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ReloadTime = 5.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Range = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsReloading = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTimerHandle ReloadHandle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 InitialCost = 50;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentCost = 50;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 TypeResource = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UPaperSprite* Icon = nullptr;
	
	UPROPERTY()
	FUpgradeData Upgrades;
	
	FPlantData()
	{
		Upgrades.States.Init(-1, 8);
		Upgrades.States[0] = 0;
		Upgrades.States[4] = 0;
	}
	
	FPlantData(FString _PlantName)
	{
		PlantName = _PlantName;
		Upgrades.States.Init(-1, 8);
		Upgrades.States[0] = 0;
		Upgrades.States[4] = 0;
	}
	
	FPlantData(FString _PlantName, int32 _Availability)
	{
		PlantName = _PlantName;
		Availability = _Availability;
		Upgrades.States.Init(-1, 8);
		Upgrades.States[0] = 0;
		Upgrades.States[4] = 0;
	}
	
	FPlantData(FString _PlantName, int32 _Availability, float _MaxHealth, float _CurrentHealth, float _Robustness, float _ActionInterval_1, float _ActionValue_1, float _ReloadTime, float _Range, int32 _InitialCost, int32 _CurrentCost, int32 _TypeResource, UPaperSprite* _Icon)
	: PlantName(_PlantName), Availability(_Availability), MaxHealth(_MaxHealth), CurrentHealth(_CurrentHealth), Robustness(_Robustness), ActionInterval_1(_ActionInterval_1), ActionValue_1(_ActionValue_1), ReloadTime(_ReloadTime), Range(_Range), InitialCost(_InitialCost), CurrentCost(_CurrentCost), TypeResource(_TypeResource), Icon(_Icon)
	{
		Upgrades.States.Init(-1, 8);
		Upgrades.Names.Init("hello", 8);
		Upgrades.Descriptions.Init("bye", 8);
		Upgrades.States[0] = 0;
		Upgrades.States[4] = 0;    
	}

	FPlantData(FString _PlantName, FString _PlantDescription, int32 _Availability, float _MaxHealth, float _CurrentHealth, float _Robustness, float _ActionInterval_1, float _ActionValue_1, float _ActionInterval_2, float _ActionValue_2, float _ReloadTime, float _Range, int32 _InitialCost, int32 _CurrentCost, int32 _TypeResource, TArray<int32> _Upgrades, UPaperSprite* _Icon)
	: PlantName(_PlantName), PlantDescription(_PlantDescription), Availability(_Availability), MaxHealth(_MaxHealth), CurrentHealth(_CurrentHealth), Robustness(_Robustness), ActionInterval_1(_ActionInterval_1), ActionValue_1(_ActionValue_1), ActionInterval_2(_ActionInterval_2), ActionValue_2(_ActionValue_2), ReloadTime(_ReloadTime), Range(_Range), InitialCost(_InitialCost), CurrentCost(_CurrentCost), TypeResource(_TypeResource), Icon(_Icon)
	{
		Upgrades.States.Init(-1, 8);
		Upgrades.Names.Init("hello", 8);
		Upgrades.Descriptions.Init("bye", 8);
		Upgrades.States[0] = 0;
		Upgrades.States[4] = 0;
	}
};

USTRUCT(BlueprintType)
struct FTrackers
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NbOfNodeFinished = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NbOfDeath = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NbOfWin = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NbOfEvolutionChamberTaken = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NbOfBloodyChamberTaken = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NbOfRefugeTaken = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 NbOfCampFireTaken = 0;
};

UCLASS()
class TER_TOWERDEFENSE_API UUA_Game : public UGameInstance
{
	GENERATED_BODY()
	
	TArray<FLevelTypeData> AllLevelTypes;
	
	TArray<FMapPath> MapLevels;
	
	FLevelTypeData SharedCampfire;
	FLevelTypeData SharedFinalGameplay;

	
public:
	virtual void Init() override;
	
	static FString GetSlotName(int32 SlotIndex) { return FString::Printf(TEXT("SaveSlot_%d"), SlotIndex); }
	
	UFUNCTION(BlueprintCallable)
	void SaveToSlot(int32 SlotIndex);
	void SaveToSlot();
	
	UPROPERTY()
	int32 SavedSlotIndex;
	
	UFUNCTION(BlueprintCallable)
	void LoadFromSlot(int32 SlotIndex);

	UFUNCTION(BlueprintCallable)
	bool IsSlotUsed(int32 SlotIndex);
	
	UPROPERTY()
	FTrackers Trackers;
	
	UPROPERTY()
	TMap<FString, int32> Achievements;
	
	UPROPERTY()
	UW_AchievementPopUpManager* AchievementManager = nullptr;
	
	UPROPERTY(EditDefaultsOnly, Category = "Achievement")
	TSubclassOf<UW_AchievementPopUpManager> AchievementManagerClass;
	
	UFUNCTION(BlueprintCallable)
	void TriggerAchievement(FString Name);
	
	UPROPERTY()
	TArray<FString> SelectedPlants;
	
	UFUNCTION(BlueprintCallable)
	void UpdateAchievements();
	
	int32 NbBranches = 3;
	int32 MinNodes = 6;  // Refuge + 1 groupe(3) + Campfire + Gameplay = 7 minimum
	int32 MaxNodes = 9;
	
	float MaxHealth = 100.f;
	
	float CurrentHealth = 100.f;
	
	int32 MaxSlot = 4;
	
	int32 CurrentNodeIndex = 0;
	int32 CurrentBranchIndex = -1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Level")
	TWeakObjectPtr<ALevelManager> LevelManager;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Level")
	int32 NbLevels;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Level")
    int32 ActualLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|Level")
	int32 ActualDifficulty = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game|MC")
	TWeakObjectPtr<AMC> MC;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TMap<FString, FPlantData> PlantsData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Settings")
	float MusicVolume;
    
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Settings")
	float SFXVolume;
    
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Settings")
	bool bCheatEnabled;
	
	UFUNCTION(BlueprintCallable, Category="Game|Level")
	void SetLevelManager(ALevelManager* NewLevelManager);
	
	UFUNCTION(BlueprintCallable, Category="Game|MC")
	void SetMC(AMC* NewMC);
	
	UFUNCTION(BlueprintCallable, Category="Game|Level")
	void UnSetLevelManager();
	
	UFUNCTION(BlueprintCallable, Category="Game|MC")
	void UnSetMC();
	
	UFUNCTION(BlueprintCallable, Category="Map")
	void OpenMapSelection();
	
	void MakeMapLevels();
	
	void SetCurrentBranch(int32 BranchIndex);
	void SetCurrentNode(int32 BranchIndex);
	void AddCurrentNode();
	int32 GetCurrentBranchIndex();
	int32 GetCurrentNodeIndex();
	void AdvanceNode();
	
	TArray<FMapPath> GetMapLevels();
	FLevelTypeData GetSharedCampfire();
	FLevelTypeData GetSharedFinalGameplay();
	ALevelManager* GetLevelManager();
	
	int32 GetActualDifficulty();
	void SetPlantUpgrades(FPlantData& PlantData);
	void SetPlantUnlockedUpgrades();
	void CheatCodeEnabled();
};
