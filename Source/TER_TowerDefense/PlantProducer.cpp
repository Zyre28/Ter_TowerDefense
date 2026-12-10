#include "PlantProducer.h"
#include "ResourceManager.h"
APlantProducer::APlantProducer()
{
	PrimaryActorTick.bCanEverTick = true;
	ActionInterval_1 = 5.f;
	ActionValue_1 = 25;
}

void APlantProducer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TimeSinceLastProduction += DeltaTime;
	if (TimeSinceLastProduction >= ActionInterval_1)
	{
		TimeSinceLastProduction = 0.f;
		Produce();
	}
}

void APlantProducer::Produce()
{
	if (!ResourceManager)
	{
		UE_LOG(LogTemp, Error, TEXT("PlantProducer [%d,%d]: ResourceManager failed"),
			GridRow, GridCol);
		return;
	}
	
	PlayShootAnimation();
	ResourceManager->AddResources(ActionValue_1, ProducedResourceType);
	UE_LOG(LogTemp, Warning, TEXT("PlantProducer [%d,%d] produced %f resources"),
		GridRow, GridCol, ActionValue_1);

	// Debug : flash cyan each Production
	DrawDebugSphere(GetWorld(), GetActorLocation(), 6.f, 8,
		FColor::Cyan, false, 1.f, 0, 1.f);
}

void APlantProducer::SetUniqueUpgrades(TArray<int32> Upgrades)
{
	Super::SetUniqueUpgrades(Upgrades);
}