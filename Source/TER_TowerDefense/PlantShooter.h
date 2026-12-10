#pragma once

#include "PlantBase.h"
#include "Components/BoxComponent.h"
#include "PlantShooter.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API APlantShooter : public APlantBase
{
	GENERATED_BODY()

public:
	APlantShooter();

	virtual void Tick(float DeltaTime) override;
	virtual void InitFromPlantData(const FPlantData& Data) override;
	virtual void SetUniqueUpgrades(TArray<int32> Upgrades) override;

	UPROPERTY(EditAnywhere, Category = "Plant|Bullet")
	TSubclassOf<AActor> BulletClass;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Plant|Combat")
	float BulletSpawnHeight = 0.f;

	UPROPERTY(EditDefaultsOnly, Category = "Plant|Combat")
	float Range = 0.f;

	int32 NumberOfBullets = 1;
	float TimeSinceLastBullet = 0.f;

	virtual void Fire() {}

private:
	UPROPERTY(VisibleAnywhere)
	UBoxComponent* DetectionBox;

	UPROPERTY()
	bool bEnemyInRange = false;

	UPROPERTY()
	int32 EnemiesInRange = 0;

	UFUNCTION()
	void OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnDetectionEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};