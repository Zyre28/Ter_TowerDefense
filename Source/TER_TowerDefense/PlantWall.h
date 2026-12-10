#pragma once

#include "PlantBase.h"
#include "PlantWall.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API APlantWall : public APlantBase
{
	GENERATED_BODY()

	bool bIsRecovering = false;
	bool bIsCountering = false;
	UPROPERTY()
	float StoredDmg = 0.0f;
	float HealRate  = 0.0f;

	UPROPERTY()
	float RegenPercentPerSecond = 0.10f;
	
public:
	APlantWall();
	
	virtual void Tick(float DeltaTime) override;
	
	virtual void TakeDamage_Plant(float Amount, AEnemyBase* Attacker) override;
	virtual void SetUniqueUpgrades(TArray<int32> Upgrades) override;
};
