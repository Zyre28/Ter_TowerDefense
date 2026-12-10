#pragma once
#include "PlantShooter.h"
#include "PlantBullet.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API APlantBullet : public APlantShooter
{
	GENERATED_BODY()
public:
	APlantBullet();
	virtual void SetUniqueUpgrades(TArray<int32> Upgrades) override;
protected:
	virtual void Fire() override;
};