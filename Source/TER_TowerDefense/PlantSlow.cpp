#include "PlantBullet.h"
#include "PlantSlow.h"

#include "ProjectileSlowing.h"

APlantSlow::APlantSlow()
{
}

void APlantSlow::Fire()
{
	if (!BulletClass) return;

	PlayShootAnimation();
	//FVector Origin, Extent;
	//FlipbookComponent->GetLocalBounds(Origin, Extent);
    
	FVector SpawnLocation = GetActorLocation() + FVector(0.f, 0.f, BulletSpawnHeight);
	FRotator SpawnRotation = FRotationMatrix::MakeFromX(FVector::RightVector).Rotator();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;

	AProjectileSlowing* Bullet = GetWorld()->SpawnActor<AProjectileSlowing>(
		BulletClass,
		SpawnLocation,
		SpawnRotation,
		SpawnParams
	);

	if (Bullet)
	{
		Bullet->InitDirection(FVector::RightVector);
		Bullet->Damage = ActionValue_1;
		if (bBiggerFrost)
		{
			Bullet->SlowEffectPower = 0.1f;
		}
		if (bFrostBite)
		{
			Bullet->bFrostBite = true;
		}
		//UE_LOG(LogTemp, Warning, TEXT("Plant [%d,%d] fired a bullet of %d damages"),
		//	GridRow, GridCol, FireAmount);
	}
}

void APlantSlow::SetUniqueUpgrades(TArray<int32> Upgrades)
{
	Super::SetUniqueUpgrades(Upgrades);
	if (Upgrades[3] == 1)
	{
		bFrostBite = true;
	}
	if (Upgrades[7] == 1)
	{
		bBiggerFrost = true;
	}
}