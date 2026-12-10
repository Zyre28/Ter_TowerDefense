// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "UA_Game.h" 
#include "UA_SaveGame.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API UUA_SaveGame : public USaveGame
{
	GENERATED_BODY()

public:

	UPROPERTY()
	FTrackers Trackers;
	
	UPROPERTY()
	TMap<FString, int32> Achievements;
};