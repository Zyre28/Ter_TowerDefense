#pragma once

#include "PlantBase.h"
#include "PlantProducer.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API APlantProducer : public APlantBase
{
	GENERATED_BODY()

public:
	APlantProducer();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Producer")
	int32 ProducedResourceType = 0;
	virtual void Tick(float DeltaTime) override;
	virtual void SetUniqueUpgrades(TArray<int32> Upgrades) override;

private:
	float TimeSinceLastProduction = 0.f;
	void Produce();
};