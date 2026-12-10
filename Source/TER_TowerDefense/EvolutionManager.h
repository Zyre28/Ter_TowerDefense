#pragma once

#include "CoreMinimal.h"
#include "GenerateManager.h"
#include "EvolutionManager.generated.h"

struct FPlantData;

UCLASS()
class TER_TOWERDEFENSE_API AEvolutionManager : public AGenerateManager
{
	
	GENERATED_BODY()

public:

	AEvolutionManager();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generator|Refuge")
	UBoxComponent* EndOfLevelTrigger;
	
	FPlantData* FindPlantToUpgrade();
	
	virtual void OnEventTrigger (
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult);
	bool bPopupOpened = false;
	
	UFUNCTION(BlueprintCallable, Category = "Generator|Refuge")
	virtual void OnEndOfLevelTrigger(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generator|Refuge")
	UStaticMeshComponent* EndOfLevelMesh;
	
	virtual void EndOfLevel() override;

protected:
	
	virtual void BeginPlay() override;
};
