#pragma once

#include "PlantShooter.h"
#include "PlantPercing.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API APlantPercing : public APlantShooter
{
	GENERATED_BODY()
public:
	APlantPercing();

	virtual void SetUniqueUpgrades(TArray<int32> Upgrades) override;
protected:
	
	void Fire() override;
};