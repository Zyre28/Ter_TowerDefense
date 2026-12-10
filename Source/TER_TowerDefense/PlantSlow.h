#pragma once

#include "PlantShooter.h"
#include "PlantSlow.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API APlantSlow : public APlantShooter
{
	GENERATED_BODY()
public:
	APlantSlow();

	virtual void SetUniqueUpgrades(TArray<int32> Upgrades) override;
private:
	bool bFrostBite = false;
	bool bBiggerFrost = false;

protected:
	void Fire() override;
};