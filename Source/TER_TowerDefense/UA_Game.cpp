// Fill out your copyright notice in the Description page of Project Settings.


#include "UA_Game.h"
#include "LevelManager.h"
#include "MC.h"
#include "UA_SaveGame.h"
#include "PaperSprite.h"
#include "W_AchievementPopUpManager.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void UUA_Game::Init()
{
	Super::Init();
	
	MusicVolume = 0.5f;
	SFXVolume = 0.5f;
	bCheatEnabled = false;
	
	AllLevelTypes = {
		{ ELevelType::Invasion, 1 },
		//{ ELevelType::Rampart, 1 },
		{ ELevelType::BloodyChamber, 2 },
		{ ELevelType::MutationChamber, 2 },
		{ ELevelType::Refuge, 2 },
		{ ELevelType::Campfire, 3 },
	};
	
	FPlantData DataWall(TEXT("Wall"), 0, 150.f, 150.f, 0.f, 0.f, 50.f, 10.f, 0.f, 50, 50, 0,LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Entities/Allies/Wall/Protect_Sprite_0.Protect_Sprite_0")));
	DataWall.Upgrades.States[3] = 1;
	DataWall.Upgrades.States[7] = 1;
	DataWall.Upgrades.Icones.SetNum(8);
	DataWall.Upgrades.Icones[0] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataWall.Upgrades.Icones[1] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataWall.Upgrades.Icones[2] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataWall.Upgrades.Icones[3] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataWall.Upgrades.Icones[4] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataWall.Upgrades.Icones[5] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataWall.Upgrades.Icones[6] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataWall.Upgrades.Icones[7] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	
	DataWall.Upgrades.Names[0] = TEXT("Reinforced Structure");
	DataWall.Upgrades.Names[1] = TEXT("Iron Plating");
	DataWall.Upgrades.Names[2] = TEXT("Heavy Plating");
	DataWall.Upgrades.Names[3] = TEXT("Regeneration");
	DataWall.Upgrades.Names[4] = TEXT("Quick Deploy");
	DataWall.Upgrades.Names[5] = TEXT("Fortification");
	DataWall.Upgrades.Names[6] = TEXT("Mass Production");
	DataWall.Upgrades.Names[7] = TEXT("Punching Ball");

	DataWall.Upgrades.Descriptions[0] = TEXT("Grants an additional 75 health");
	DataWall.Upgrades.Descriptions[1] = TEXT("Grants 10 armor, reducing incoming damage");
	DataWall.Upgrades.Descriptions[2] = TEXT("Grants 10 armor, reducing incoming damage");
	DataWall.Upgrades.Descriptions[3] = TEXT("This unit slowly regenerates health over time");
	DataWall.Upgrades.Descriptions[4] = TEXT("Reduces the cooldown before redeployment");
	DataWall.Upgrades.Descriptions[5] = TEXT("Grants an additional 50 health");
	DataWall.Upgrades.Descriptions[6] = TEXT("Reduces the placement cost by half");
	DataWall.Upgrades.Descriptions[7] = TEXT("This unit retaliates when struck by an enemy");
	
	DataWall.PlantDescription = TEXT("A sturdy defensive unit that absorbs damage and protects the units behind it.");
	PlantsData.Add(TEXT("BP_PlantWall_C"), DataWall);
	
	FPlantData DataProducer(TEXT("Producer"), 1, 50.f, 50.f, 0.f, 5.f, 100.f, 2.f, 0.f, 50, 50, 0,LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Entities/Allies/Producer/Attack_2_Sprite_0.Attack_2_Sprite_0")));
	DataProducer.Upgrades.States[0] = 1;
	DataProducer.Upgrades.States[1] = 1;
	DataProducer.Upgrades.States[2] = 1;
	DataProducer.Upgrades.States[3] = 1;
	DataProducer.Upgrades.States[4] = 1;
	DataProducer.Upgrades.Icones.SetNum(8);
	DataProducer.Upgrades.Icones[0] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataProducer.Upgrades.Icones[1] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataProducer.Upgrades.Icones[2] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataProducer.Upgrades.Icones[3] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataProducer.Upgrades.Icones[4] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataProducer.Upgrades.Icones[5] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataProducer.Upgrades.Icones[6] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataProducer.Upgrades.Icones[7] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	
	DataProducer.Upgrades.Names[0] = TEXT("Solar Efficiency");
	DataProducer.Upgrades.Names[1] = TEXT("Overproduction");
	DataProducer.Upgrades.Names[2] = TEXT("Abundance");
	DataProducer.Upgrades.Names[3] = TEXT("Discount");
	DataProducer.Upgrades.Names[4] = TEXT("Armor");
	DataProducer.Upgrades.Names[5] = TEXT("Vitality");
	DataProducer.Upgrades.Names[6] = TEXT("Fast Reload");
	DataProducer.Upgrades.Names[7] = TEXT("Local product");

	DataProducer.Upgrades.Descriptions[0] = TEXT("Reduces the production interval by 15%");
	DataProducer.Upgrades.Descriptions[1] = TEXT("Reduces the production interval by an additional 20%");
	DataProducer.Upgrades.Descriptions[2] = TEXT("Increases resource output by 20%");
	DataProducer.Upgrades.Descriptions[3] = TEXT("Reduces the cost by half");
	DataProducer.Upgrades.Descriptions[4] = TEXT("Grants 2 additional armor");
	DataProducer.Upgrades.Descriptions[5] = TEXT("Doubles max health");
	DataProducer.Upgrades.Descriptions[6] = TEXT("Reduces the reload time by half");
	DataProducer.Upgrades.Descriptions[7] = TEXT("Reduces the cost by 75%");
	
	DataProducer.PlantDescription = TEXT("A resource-generating unit that passively produces supplies over time.");
	PlantsData.Add(TEXT("BP_PlantProducer_C"), DataProducer);
	
	FPlantData DataBullet(TEXT("Bullet"), 1, 75.f, 75.f, 0.f, 5.f, 100.f, 2.f, 7.f, 50, 50, 0,LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Entities/Allies/Bullet/Idle_Sprite_0.Idle_Sprite_0")));
	DataBullet.Upgrades.Icones.SetNum(8);
	DataBullet.Upgrades.Icones[0] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataBullet.Upgrades.Icones[1] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataBullet.Upgrades.Icones[2] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataBullet.Upgrades.Icones[3] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataBullet.Upgrades.Icones[4] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataBullet.Upgrades.Icones[5] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataBullet.Upgrades.Icones[6] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataBullet.Upgrades.Icones[7] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	
	DataBullet.Upgrades.Names[0] = TEXT("Quick Shot");
	DataBullet.Upgrades.Names[1] = TEXT("Rapid Fire");
	DataBullet.Upgrades.Names[2] = TEXT("Power Shot");
	DataBullet.Upgrades.Names[3] = TEXT("Double the trouble");
	DataBullet.Upgrades.Names[4] = TEXT("Armor");
	DataBullet.Upgrades.Names[5] = TEXT("Vitality");
	DataBullet.Upgrades.Names[6] = TEXT("Fast Reload");
	DataBullet.Upgrades.Names[7] = TEXT("Bargain");

	DataBullet.Upgrades.Descriptions[0] = TEXT("Reduces the fire rate by 15%");
	DataBullet.Upgrades.Descriptions[1] = TEXT("Reduces the fire rate by an additional 20%");
	DataBullet.Upgrades.Descriptions[2] = TEXT("Increases damage by 20%");
	DataBullet.Upgrades.Descriptions[3] = TEXT("Double the amount of projectile");
	DataBullet.Upgrades.Descriptions[4] = TEXT("Grants 2 additional armor");
	DataBullet.Upgrades.Descriptions[5] = TEXT("Doubles max health");
	DataBullet.Upgrades.Descriptions[6] = TEXT("Reduces the reload time by half");
	DataBullet.Upgrades.Descriptions[7] = TEXT("Reduces the cost by 75%");
	
	DataBullet.PlantDescription = TEXT("A reliable offensive unit that fires projectiles at approaching enemies. Effective at dealing consistent damage across a lane.");
	PlantsData.Add(TEXT("BP_PlantBullet_C"), DataBullet);	
	
	FPlantData DataPercing(TEXT("Percing"), 1, 75.f, 75.f, 0.f, 5.f, 100.f, 2.f, 5.f, 25, 50, 0,LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Entities/Allies/Percing/Idle_Sprite_0.Idle_Sprite_0")));
	DataPercing.Upgrades.Icones.SetNum(8);
	DataPercing.Upgrades.Icones[0] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataPercing.Upgrades.Icones[1] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataPercing.Upgrades.Icones[2] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataPercing.Upgrades.Icones[3] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataPercing.Upgrades.Icones[4] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataPercing.Upgrades.Icones[5] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataPercing.Upgrades.Icones[6] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataPercing.Upgrades.Icones[7] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	
	DataPercing.Upgrades.Names[0] = TEXT("Quick Shot");
	DataPercing.Upgrades.Names[1] = TEXT("Rapid Fire");
	DataPercing.Upgrades.Names[2] = TEXT("Power Shot");
	DataPercing.Upgrades.Names[3] = TEXT("Double the trouble");
	DataPercing.Upgrades.Names[4] = TEXT("Armor");
	DataPercing.Upgrades.Names[5] = TEXT("Vitality");
	DataPercing.Upgrades.Names[6] = TEXT("Fast Reload");
	DataPercing.Upgrades.Names[7] = TEXT("Bargain");

	DataPercing.Upgrades.Descriptions[0] = TEXT("Reduces the fire rate by 15%");
	DataPercing.Upgrades.Descriptions[1] = TEXT("Reduces the fire rate by an additional 20%");
	DataPercing.Upgrades.Descriptions[2] = TEXT("Increases damage by 20%");
	DataPercing.Upgrades.Descriptions[3] = TEXT("Double the amount of projectile");
	DataPercing.Upgrades.Descriptions[4] = TEXT("Grants 2 additional armor");
	DataPercing.Upgrades.Descriptions[5] = TEXT("Doubles max health");
	DataPercing.Upgrades.Descriptions[6] = TEXT("Reduces the reload time by half");
	DataPercing.Upgrades.Descriptions[7] = TEXT("Reduces the cost by 75%");
	
	DataPercing.PlantDescription = TEXT("An advanced shooter whose projectiles pierce through multiple enemies in a single shot. Fewer hits but devastating against groups.");
	PlantsData.Add(TEXT("BP_PlantPercing_C"), DataPercing);	
	
	FPlantData DataSlowing(TEXT("Slowing"), 1, 25.f, 25.f, 0.f, 5.f, 25.f, 2.f, 10.f, 100, 50, 0,LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Entities/Allies/Slowing/Idle_Sprite_0.Idle_Sprite_0")));
	DataSlowing.Upgrades.Icones.SetNum(8);
	DataSlowing.Upgrades.Icones[0] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataSlowing.Upgrades.Icones[1] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataSlowing.Upgrades.Icones[2] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataSlowing.Upgrades.Icones[3] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataSlowing.Upgrades.Icones[4] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataSlowing.Upgrades.Icones[5] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataSlowing.Upgrades.Icones[6] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	DataSlowing.Upgrades.Icones[7] = LoadObject<UPaperSprite>(nullptr, TEXT("/Game/Assets/Icones/64x64_Sprite_82"));
	
	DataSlowing.Upgrades.Names[0] = TEXT("Quick Freeze");
	DataSlowing.Upgrades.Names[1] = TEXT("Deep Freeze");
	DataSlowing.Upgrades.Names[2] = TEXT("Power Freeze");
	DataSlowing.Upgrades.Names[3] = TEXT("FrostBite");
	DataSlowing.Upgrades.Names[4] = TEXT("Discount");
	DataSlowing.Upgrades.Names[5] = TEXT("Vitality");
	DataSlowing.Upgrades.Names[6] = TEXT("Fast Reload");
	DataSlowing.Upgrades.Names[7] = TEXT("Winter is coming");

	DataSlowing.Upgrades.Descriptions[0] = TEXT("Reduces the fire rate by 15%");
	DataSlowing.Upgrades.Descriptions[1] = TEXT("Reduces the fire rate by an additional 20%");
	DataSlowing.Upgrades.Descriptions[2] = TEXT("Increases damage by 20%");
	DataSlowing.Upgrades.Descriptions[3] = TEXT("Increases greatly the damage dealt to slowed enemies");
	DataSlowing.Upgrades.Descriptions[4] = TEXT("Reduces the cost by half");
	DataSlowing.Upgrades.Descriptions[5] = TEXT("Doubles max health");
	DataSlowing.Upgrades.Descriptions[6] = TEXT("Reduces the reload time by half");
	DataSlowing.Upgrades.Descriptions[7] = TEXT("Increase greatly the slow effect of this unit");
	
	DataSlowing.PlantDescription = TEXT("A tactical unit that fires slowing projectiles, reducing enemy movement speed.");
	PlantsData.Add(TEXT("BP_PlantSlow_C"), DataSlowing);
}

void UUA_Game::SaveToSlot(int32 SlotIndex)
{
	UUA_SaveGame* SaveData = Cast<UUA_SaveGame>(
		UGameplayStatics::CreateSaveGameObject(UUA_SaveGame::StaticClass())
	);
	
	Achievements.Add(TEXT("Here we are again"), 0);
	Achievements.Add(TEXT("Still here ?"), 0);
	Achievements.Add(TEXT("First time"), 0);
	Achievements.Add(TEXT("Something feels wrong..."), 0);
	Achievements.Add(TEXT("Is it a Peashooter ? 1"), 0);
	Achievements.Add(TEXT("Is it a Peashooter ? 2"), 0);
	Achievements.Add(TEXT("Is it a Peashooter ? 3"), 0);
	Achievements.Add(TEXT("Is it a Peashooter ? 4"), 0);
	Achievements.Add(TEXT("Is it a DoublePeashooter now ?"), 0);
	Achievements.Add(TEXT("Is it a Peashooter ON SALE ?"), 0);
	Achievements.Add(TEXT("Is it a Sunflower ? 1"), 0);
	Achievements.Add(TEXT("Is it a Sunflower ? 2"), 0);
	Achievements.Add(TEXT("Is it a Sunflower ? 3"), 0);
	Achievements.Add(TEXT("Is it a Sunflower ? 4"), 0);
	Achievements.Add(TEXT("Is it a DoubleSunflower now ?"), 0);
	Achievements.Add(TEXT("Is it a Sunflower ON SALE ?"), 0);
	
	SaveData->Achievements = Achievements;
	SaveData->Trackers = Trackers;
	UGameplayStatics::SaveGameToSlot(SaveData, GetSlotName(SlotIndex), 0);
}

void UUA_Game::SaveToSlot()
{
	UUA_SaveGame* SaveData = Cast<UUA_SaveGame>(
		UGameplayStatics::CreateSaveGameObject(UUA_SaveGame::StaticClass())
	);
	
	SaveData->Achievements = Achievements;
	SaveData->Trackers = Trackers;

	UGameplayStatics::SaveGameToSlot(SaveData, GetSlotName(SavedSlotIndex), 0);
}

void UUA_Game::LoadFromSlot(int32 SlotIndex)
{
	UUA_SaveGame* SaveData = Cast<UUA_SaveGame>(
		UGameplayStatics::LoadGameFromSlot(GetSlotName(SlotIndex), 0)
	);
	if (!SaveData) return;

	for (auto& Pair : PlantsData)
	{
		Pair.Value.bIsReloading = false;
	}
	
	Achievements = SaveData->Achievements;
	Trackers = SaveData->Trackers;
	UE_LOG(LogTemp, Warning, TEXT("Trackers %d"), Trackers.NbOfEvolutionChamberTaken);
	
	SaveToSlot();
}

bool UUA_Game::IsSlotUsed(int32 SlotIndex)
{
	return UGameplayStatics::DoesSaveGameExist(GetSlotName(SlotIndex), 0);
}

void UUA_Game::UpdateAchievements()
{
	int32* AchievementValue;
	if (Trackers.NbOfWin >= 0)
	{
		AchievementValue = Achievements.Find("First time");
		if (AchievementValue && *AchievementValue == 0)
		{
			*AchievementValue = 1;
			UE_LOG(LogTemp, Warning, TEXT("First time"));
		
			TriggerAchievement(TEXT("First time"));
		}		
	}
	if (Trackers.NbOfWin >= 1)
	{
		AchievementValue = Achievements.Find("Here we are again");
		if (AchievementValue && *AchievementValue == 0)
		{
			*AchievementValue = 1;
			UE_LOG(LogTemp, Warning, TEXT("Here we are again"));
		
			TriggerAchievement(TEXT("Here we are again"));
		}		
	}
	if (Trackers.NbOfWin >= 2)
	{
		AchievementValue = Achievements.Find("Still here ?");
		if (AchievementValue && *AchievementValue == 0)
		{
			*AchievementValue = 1;
			UE_LOG(LogTemp, Warning, TEXT("Still here ?"));
		
			TriggerAchievement(TEXT("Still here ?"));
		}		
	}
	
	AchievementValue = Achievements.Find("Is it a Peashooter ? 1");
	if (AchievementValue && *AchievementValue == 0)	{
		UE_LOG(LogTemp, Warning, TEXT("Is it a Peashooter ? 1"));
		*AchievementValue = 1;
	}
	
	AchievementValue = Achievements.Find(TEXT("Something feels wrong..."));
	if (AchievementValue && *AchievementValue == 0 && Trackers.NbOfEvolutionChamberTaken > 0)	{
		UE_LOG(LogTemp, Warning, TEXT("Something feels wrong..."));
		*AchievementValue = 1;
	}
}

void UUA_Game::SetLevelManager(ALevelManager* NewLevelManager)
{
	UE_LOG(LogTemp, Warning, TEXT("Tried to setManager1 "));
	if (NewLevelManager)
	{
		LevelManager = NewLevelManager;
		if (MC.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("Tried to setMC to manager 2.1"));
			LevelManager->SetMC(MC.Get());
		}
	}
}

void UUA_Game::SetMC(AMC* NewMC)
{
	UE_LOG(LogTemp, Warning, TEXT("Tried to setMC 1"));
	if (NewMC)
	{
		MC = NewMC;
		if (LevelManager.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("Tried to setMc to manager 2.2"));
			LevelManager->SetMC(MC.Get());
		}
		MC->SetCurrentHealth(CurrentHealth);
	}
}

void UUA_Game::UnSetLevelManager()
{
	LevelManager.Reset();
}

void UUA_Game::UnSetMC()
{
	MC.Reset();
}

int32 UUA_Game::GetActualDifficulty()
{
	return ActualDifficulty;
}

void UUA_Game::MakeMapLevels()
{
	UE_LOG(LogTemp, Error, TEXT("bCheatEnabled (UA_Game) : %s"), bCheatEnabled ? TEXT("true") : TEXT("false"));
	if (bCheatEnabled)
	{
		CheatCodeEnabled();
	}
	else
	{
		SetPlantUnlockedUpgrades();
	}
	
	UE_LOG(LogTemp, Warning, TEXT("MakeMapLevels"));

	ActualLevel = 1;
	ActualDifficulty = 1;
	MaxHealth = 100;
	CurrentHealth = 100;

	MapLevels.Reset();
	
	// Gameplay types (type 1)
	TArray<FLevelTypeData> GameplayTypes;
	for (const FLevelTypeData& D : AllLevelTypes)
		if (D.Type == 1) GameplayTypes.Add(D);
	
	// Reward types (type 2)
	TArray<FLevelTypeData> RewardTypes;
	for (const FLevelTypeData& D : AllLevelTypes)
		if (D.Type == 2) RewardTypes.Add(D);

	FLevelTypeData Refuge = *AllLevelTypes.FindByPredicate([](const FLevelTypeData& D) {
		return D.LevelType == ELevelType::Refuge;
	});
	FLevelTypeData Campfire = *AllLevelTypes.FindByPredicate([](const FLevelTypeData& D) {
		return D.LevelType == ELevelType::Campfire;
	});

	for (int32 b = 0; b < NbBranches; b++)
	{
		FMapPath Path;
		int32 TotalNodes = FMath::RandRange(MinNodes, MaxNodes);

		Path.Nodes.Add(Refuge);
		Path.Nodes.Last().NodeIndex = 0;
		Path.Nodes.Last().BranchIndex = -1;
		Path.Nodes.Last().LastOfBranch = true;

		int32 MiddleNodes = TotalNodes - 3; // -3 pour Refuge + Campfire + Gameplay final
		int32 GroupNodes = MiddleNodes / 3; // groupes incomplets
		int32 LeftNodes = MiddleNodes % 3;

		for (int32 g = 0; g < GroupNodes; g++)
		{
			for (int32 i = 0; i < 2; i++)
			{
				Path.Nodes.Add(GameplayTypes[FMath::RandRange(0, GameplayTypes.Num() - 1)]);
				Path.Nodes.Last().NodeIndex = Path.Nodes.Num() - 1;
				Path.Nodes.Last().BranchIndex = b;
			}
			Path.Nodes.Add(RewardTypes[FMath::RandRange(0, RewardTypes.Num() - 1)]);
			Path.Nodes.Last().NodeIndex = Path.Nodes.Num() - 1;
			Path.Nodes.Last().BranchIndex = b;
		}
		switch (LeftNodes)
		{
			case 1:
				Path.Nodes.Add(GameplayTypes[FMath::RandRange(0, GameplayTypes.Num() - 1)]);
				Path.Nodes.Last().NodeIndex = Path.Nodes.Num() - 1;
				Path.Nodes.Last().BranchIndex = b;;break;
			case 2:
				Path.Nodes.Add(GameplayTypes[FMath::RandRange(0, GameplayTypes.Num() - 1)]);
				Path.Nodes.Last().NodeIndex = Path.Nodes.Num() - 1;
				Path.Nodes.Last().BranchIndex = b;
				Path.Nodes.Add(RewardTypes[FMath::RandRange(0, RewardTypes.Num() - 1)]);
				Path.Nodes.Last().NodeIndex = Path.Nodes.Num() - 1;
				Path.Nodes.Last().BranchIndex = b;break;
			default:;break;
		}
		Path.Nodes.Last().LastOfBranch = true;
		MapLevels.Add(Path);	
	}
	
	SharedCampfire = Campfire;
	SharedCampfire.BranchIndex = -2;
	SharedCampfire.NodeIndex = 0;
	
	SharedFinalGameplay = GameplayTypes[FMath::RandRange(0, GameplayTypes.Num() - 1)];
	SharedFinalGameplay.BranchIndex = -2;
	SharedFinalGameplay.NodeIndex = 1;
}

void UUA_Game::OpenMapSelection()
{
	UGameplayStatics::OpenLevel(this, TEXT("MapSelectionLevel"));
}

TArray<FMapPath> UUA_Game::GetMapLevels()
{
	return MapLevels;
}

FLevelTypeData UUA_Game::GetSharedCampfire()
{
	return SharedCampfire;
}

FLevelTypeData UUA_Game::GetSharedFinalGameplay()
{
	return SharedFinalGameplay;
}

ALevelManager* UUA_Game::GetLevelManager()
{
	return LevelManager.Get();
}

void UUA_Game::SetCurrentBranch(int32 BranchIndex)
{
	CurrentBranchIndex = BranchIndex;
}

void UUA_Game::SetCurrentNode(int32 NodeIndex)
{
	CurrentNodeIndex = NodeIndex;
}

void UUA_Game::AddCurrentNode()
{
	CurrentNodeIndex++;
}

int32 UUA_Game::GetCurrentBranchIndex()
{
	return CurrentBranchIndex;
}
int32 UUA_Game::GetCurrentNodeIndex()
{
	return CurrentNodeIndex;
}

void UUA_Game::AdvanceNode()
{
	CurrentNodeIndex++;
}

void UUA_Game::SetPlantUpgrades(FPlantData& PlantData)
{
	FString PlantName = PlantData.PlantName;
	TArray<int32> Upgrades = PlantData.Upgrades.States;
	UE_LOG(LogTemp, Warning, TEXT("Plant : %s"), *PlantName);
	if (PlantName.Equals(TEXT("Bullet")))
	{
		if (Upgrades[0] == 1)
		{
			PlantData.ActionInterval_1 *= 0.85f;
		}
		if (Upgrades[1] == 1)
		{
			PlantData.ActionInterval_1 *= 0.80f;
		}
		if (Upgrades[2] == 1)
		{
			PlantData.ActionValue_1 *= 1.20f;
		}
		if (Upgrades[4] == 1)
		{
			PlantData.Robustness += 2.0f;
		}
		if (Upgrades[5] == 1)
		{
			PlantData.MaxHealth *= 2.0f;
		}
		if (Upgrades[6] == 1)
		{
			PlantData.ReloadTime *= 0.5f;
		}
		if (Upgrades[7] == 1)
		{
			PlantData.CurrentCost *= 0.25f;
		}
	}
	else if (PlantName.Equals(TEXT("Percing")))
	{
		if (Upgrades[0] == 1)
		{
			PlantData.ActionInterval_1 *= 0.85f;
		}
		if (Upgrades[1] == 1)
		{
			PlantData.ActionInterval_1 *= 0.80f;
		}
		if (Upgrades[2] == 1)
		{
			PlantData.ActionValue_1 *= 1.20f;
		}
		if (Upgrades[4] == 1)
		{
			PlantData.Robustness += 2.0f;
		}
		if (Upgrades[5] == 1)
		{
			PlantData.MaxHealth *= 2.0f;
		}
		if (Upgrades[6] == 1)
		{
			PlantData.ReloadTime *= 0.5f;
		}
		if (Upgrades[7] == 1)
		{
			PlantData.CurrentCost *= 0.25f;
		}
	}
	else if (PlantName.Equals(TEXT("Slowing")))
	{
		if (Upgrades[0] == 1)
		{
			PlantData.ActionInterval_1 *= 0.85f;
		}
		if (Upgrades[1] == 1)
		{
			PlantData.ActionInterval_1 *= 0.80f;
		}
		if (Upgrades[2] == 1)
		{
			PlantData.ActionValue_1 *= 1.20f;
		}
		if (Upgrades[4] == 1)
		{
			PlantData.CurrentCost *= 0.5f;
		}
		if (Upgrades[5] == 1)
		{
			PlantData.MaxHealth *= 2.0f;
		}
		if (Upgrades[6] == 1)
		{
			PlantData.ReloadTime *= 0.5f;
		}
	}
	else if (PlantName.Equals(TEXT("Producer")))
	{
		if (Upgrades[0] == 1)
		{
			PlantData.ActionInterval_1 *= 0.85f;
		}
		if (Upgrades[1] == 1)
		{
			PlantData.ActionInterval_1 *= 0.80f;
		}
		if (Upgrades[2] == 1)
		{
			PlantData.ActionValue_1 *= 1.20f;
		}
		if (Upgrades[3] == 1)
		{
			PlantData.CurrentCost *= 0.5f;
		}
		if (Upgrades[4] == 1)
		{
			PlantData.Robustness += 2.0f;
		}
		if (Upgrades[5] == 1)
		{
			PlantData.MaxHealth *= 2.0f;
		}
		if (Upgrades[6] == 1)
		{
			PlantData.ReloadTime *= 0.5f;
		}
		if (Upgrades[7] == 1)
		{
			PlantData.CurrentCost *= 0.25f;
		}
	}
	else if (PlantName.Equals(TEXT("Wall")))
	{
		if (Upgrades[0] == 1)
		{
			PlantData.MaxHealth += 75.0f;
		}
		if (Upgrades[1] == 1)
		{
			PlantData.Robustness += 10.0f;
		}
		if (Upgrades[2] == 1)
		{
			PlantData.Robustness += 10.0f;
		}
		if (Upgrades[4] == 1)
		{
			PlantData.ReloadTime += 0.5f;
		}
		if (Upgrades[5] == 1)
		{
			PlantData.MaxHealth += 50.0f;
		}
		if (Upgrades[6] == 1)
		{
			PlantData.CurrentCost *= 0.5f;
		}
	}
}

void UUA_Game::SetPlantUnlockedUpgrades()
{
    FPlantData* Producer = PlantsData.Find(TEXT("BP_PlantProducer_C"));
    FPlantData* Bullet = PlantsData.Find(TEXT("BP_PlantBullet_C"));
    FPlantData* Percing = PlantsData.Find(TEXT("BP_PlantPercing_C"));
    FPlantData* Slowing = PlantsData.Find(TEXT("BP_PlantSlow_C"));
    FPlantData* Wall = PlantsData.Find(TEXT("BP_PlantWall_C"));

    // --- Producer ---
    if (Producer)
    {
        if (int32* Val = Achievements.Find(TEXT("Is it a Sunflower ? 1")))
            if (*Val == 1)
            {
                if (Producer->Upgrades.States[1] != 1)
                {
                    Producer->Upgrades.States[1] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Producer - Upgrade 1 unlocked (Is it a Sunflower ? 1)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Sunflower ? 2")))
            if (*Val == 1)
            {
                if (Producer->Upgrades.States[2] != 1)
                {
                    Producer->Upgrades.States[2] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Producer - Upgrade 2 unlocked (Is it a Sunflower ? 2)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Sunflower ? 3")))
            if (*Val == 1)
            {
                if (Producer->Upgrades.States[6] != 1)
                {
                    Producer->Upgrades.States[6] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Producer - Upgrade 3 unlocked (Is it a Sunflower ? 3)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Sunflower ? 4")))
            if (*Val == 1)
            {
                if (Producer->Upgrades.States[5] != 1)
                {
                    Producer->Upgrades.States[5] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Producer - Upgrade 5 unlocked (Is it a Sunflower ? 4)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a DoubleSunflower now ?")))
            if (*Val == 1)
            {
                if (Producer->Upgrades.States[3] != 1)
                {
                    Producer->Upgrades.States[3] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Producer - Upgrade 6 unlocked (Is it a DoubleSunflower now ?)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Sunflower ON SALE ?")))
            if (*Val == 1)
            {
                if (Producer->Upgrades.States[7] != 1)
                {
                    Producer->Upgrades.States[7] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Producer - Upgrade 7 unlocked (Is it a Sunflower ON SALE ?)"));
                }
            }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[Unlock] BP_PlantProducer_C not found in PlantsData"));
    }

    // --- Bullet ---
    if (Bullet)
    {
        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 1")))
            if (*Val == 1)
            {
                if (Bullet->Upgrades.States[1] != 1)
                {
                    Bullet->Upgrades.States[1] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Bullet - Upgrade 1 unlocked (Is it a Peashooter ? 1)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 2")))
            if (*Val == 1)
            {
                if (Bullet->Upgrades.States[2] != 1)
                {
                    Bullet->Upgrades.States[2] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Bullet - Upgrade 2 unlocked (Is it a Peashooter ? 2)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 3")))
            if (*Val == 1)
            {
                if (Bullet->Upgrades.States[6] != 1)
                {
                    Bullet->Upgrades.States[6] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Bullet - Upgrade 3 unlocked (Is it a Peashooter ? 3)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 4")))
            if (*Val == 1)
            {
                if (Bullet->Upgrades.States[5] != 1)
                {
                    Bullet->Upgrades.States[5] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Bullet - Upgrade 5 unlocked (Is it a Peashooter ? 4)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a DoublePeashooter now ?")))
            if (*Val == 1)
            {
                if (Bullet->Upgrades.States[3] != 1)
                {
                    Bullet->Upgrades.States[3] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Bullet - Upgrade 6 unlocked (Is it a DoublePeashooter now ?)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ON SALE ?")))
            if (*Val == 1)
            {
                if (Bullet->Upgrades.States[7] != 1)
                {
                    Bullet->Upgrades.States[7] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Bullet - Upgrade 7 unlocked (Is it a Peashooter ON SALE ?)"));
                }
            }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[Unlock] BP_PlantBullet_C not found in PlantsData"));
    }
    
    // --- Percing ---
    if (Percing)
    {
        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 1")))
            if (*Val == 1)
            {
                if (Percing->Upgrades.States[1] != 1)
                {
                    Percing->Upgrades.States[1] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Percing - Upgrade 1 unlocked (Is it a Peashooter ? 1)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 2")))
            if (*Val == 1)
            {
                if (Percing->Upgrades.States[2] != 1)
                {
                    Percing->Upgrades.States[2] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Percing - Upgrade 2 unlocked (Is it a Peashooter ? 2)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 3")))
            if (*Val == 1)
            {
                if (Percing->Upgrades.States[6] != 1)
                {
                    Percing->Upgrades.States[6] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Percing - Upgrade 3 unlocked (Is it a Peashooter ? 3)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 4")))
            if (*Val == 1)
            {
                if (Percing->Upgrades.States[5] != 1)
                {
                    Percing->Upgrades.States[5] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Percing - Upgrade 5 unlocked (Is it a Peashooter ? 4)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a DoublePeashooter now ?")))
            if (*Val == 1)
            {
                if (Percing->Upgrades.States[3] != 1)
                {
                    Percing->Upgrades.States[3] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Percing - Upgrade 6 unlocked (Is it a DoublePeashooter now ?)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ON SALE ?")))
            if (*Val == 1)
            {
                if (Percing->Upgrades.States[7] != 1)
                {
                    Percing->Upgrades.States[7] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Percing - Upgrade 7 unlocked (Is it a Peashooter ON SALE ?)"));
                }
            }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[Unlock] BP_PlantPercing_C not found in PlantsData"));
    }
    
    // --- Slowing ---
    if (Slowing)
    {
        if (int32* Val = Achievements.Find(TEXT("Is it a SlowPeashooter ? 1")))
            if (*Val == 1)
            {
                if (Slowing->Upgrades.States[1] != 1)
                {
                    Slowing->Upgrades.States[1] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Slowing - Upgrade 1 unlocked (Is it a Peashooter ? 1)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 2")))
            if (*Val == 1)
            {
                if (Slowing->Upgrades.States[2] != 1)
                {
                    Slowing->Upgrades.States[2] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Slowing - Upgrade 2 unlocked (Is it a Peashooter ? 2)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 3")))
            if (*Val == 1)
            {
                if (Slowing->Upgrades.States[6] != 1)
                {
                    Slowing->Upgrades.States[6] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Slowing - Upgrade 3 unlocked (Is it a Peashooter ? 3)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ? 4")))
            if (*Val == 1)
            {
                if (Slowing->Upgrades.States[5] != 1)
                {
                    Slowing->Upgrades.States[5] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Slowing - Upgrade 5 unlocked (Is it a Peashooter ? 4)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a DoublePeashooter now ?")))
            if (*Val == 1)
            {
                if (Slowing->Upgrades.States[3] != 1)
                {
                    Slowing->Upgrades.States[3] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Slowing - Upgrade 6 unlocked (Is it a WhiteWalker now ?)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ON SALE ?")))
            if (*Val == 1)
            {
                if (Slowing->Upgrades.States[7] != 1)
                {
                    Slowing->Upgrades.States[7] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Slowing - Upgrade 7 unlocked (Is it a StunningPeashooter ON SALE ?)"));
                }
            }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[Unlock] BP_PlantSlowing_C not found in PlantsData"));
    }
    
    // --- Wall ---
    if (Wall)
    {
        if (int32* Val = Achievements.Find(TEXT("Is it a WallNut ? 1")))
            if (*Val == 1)
            {
                if (Wall->Upgrades.States[1] != 1)
                {
                    Wall->Upgrades.States[1] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Wall - Upgrade 1 unlocked (Is it a WallNut ? 1)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a WallNut ? 2")))
            if (*Val == 1)
            {
                if (Wall->Upgrades.States[2] != 1)
                {
                    Wall->Upgrades.States[2] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Wall - Upgrade 2 unlocked (Is it a WallNut ? 2)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a WallNut ? 3")))
            if (*Val == 1)
            {
                if (Wall->Upgrades.States[6] != 1)
                {
                    Wall->Upgrades.States[6] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Wall - Upgrade 3 unlocked (Is it a WallNut ? 3)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a WallNut ? 4")))
            if (*Val == 1)
            {
                if (Wall->Upgrades.States[5] != 1)
                {
                    Wall->Upgrades.States[5] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Wall - Upgrade 5 unlocked (Is it a WallNut ? 4)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a DoublePeashooter now ?")))
            if (*Val == 1)
            {
                if (Wall->Upgrades.States[3] != 1)
                {
                    Wall->Upgrades.States[3] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Wall - Upgrade 6 unlocked (When does it dies ??)"));
                }
            }

        if (int32* Val = Achievements.Find(TEXT("Is it a Peashooter ON SALE ?")))
            if (*Val == 1)
            {
                if (Wall->Upgrades.States[7] != 1)
                {
                    Wall->Upgrades.States[7] = 0;
                    UE_LOG(LogTemp, Warning, TEXT("[Unlock] Wall - Upgrade 7 unlocked (Is it a SPICY WallNut ?)"));
                }
            }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[Unlock] BP_PlantWall_C not found in PlantsData"));
    }
}

void UUA_Game::TriggerAchievement(FString Name)
{
	if (!AchievementManager && AchievementManagerClass)
	{
		APlayerController* PC = GetFirstLocalPlayerController();
		if (PC)
		{
			AchievementManager = CreateWidget<UW_AchievementPopUpManager>(PC, AchievementManagerClass);
			AchievementManager->AddToViewport(50);
		}
	}
    
	if (AchievementManager)
		AchievementManager->AddAchievement(Name);
}

void UUA_Game::CheatCodeEnabled()
{
	for (auto& AchievementPair : Achievements)
	{
		AchievementPair.Value = 1;
	}
    
	for (auto& PlantData : PlantsData)
	{
		if (PlantData.Value.Upgrades.States.Num() < 8)
		{
			PlantData.Value.Upgrades.States.SetNum(8);
		}
        
		for (int i = 0; i < PlantData.Value.Upgrades.States.Num(); i++)
		{
			PlantData.Value.Upgrades.States[i] = 1;
		}
	}
    
	SaveToSlot();
    
	UE_LOG(LogTemp, Warning, TEXT("Cheat code enabled: All achievements and upgrades unlocked!"));
    TriggerAchievement(TEXT("CheatCode Enabled"));
}