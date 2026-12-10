#include "PlantBullet.h"
#include "PlantPercing.h"

#include "ProjectilePercing.h"

APlantPercing::APlantPercing()
{
}

void APlantPercing::Fire()
{
	if (!BulletClass) return;

	PlayShootAnimation();
	//FVector Origin, Extent;
	//FlipbookComponent->GetLocalBounds(Origin, Extent);
    
	FVector SpawnLocation = GetActorLocation() + FVector(0.f, 0.f, BulletSpawnHeight);
	FRotator SpawnRotation = FRotationMatrix::MakeFromX(FVector::RightVector).Rotator();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;

	AProjectilePercing* Bullet = GetWorld()->SpawnActor<AProjectilePercing>(
		BulletClass,
		SpawnLocation,
		SpawnRotation,
		SpawnParams
	);

	if (Bullet)
	{
		Bullet->InitDirection(FVector::RightVector);
		Bullet->Damage = ActionValue_1;
		Bullet->NbOfHitMax = 2;
		//UE_LOG(LogTemp, Warning, TEXT("Plant [%d,%d] fired a bullet of %d damages"),
		//	GridRow, GridCol, FireAmount);
	}
}

void APlantPercing::SetUniqueUpgrades(TArray<int32> Upgrades)
{
	Super::SetUniqueUpgrades(Upgrades);
	if (Upgrades[3] == 1)
	{
		NumberOfBullets *= 2.0f;
	}
}