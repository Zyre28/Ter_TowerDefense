#include "PlantWall.h"
#include "ResourceManager.h"

APlantWall::APlantWall()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APlantWall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsRecovering || StoredDmg <= 0.f)
	{
		return;
	}

	float Heal = HealRate * DeltaTime;

	Heal = FMath::Min(Heal, StoredDmg);

	UE_LOG(LogTemp, Warning, TEXT("Healed : %f"), Heal);
	CurrentHealth = FMath::Min(CurrentHealth + Heal, MaxHealth);
	StoredDmg -= Heal;

	if (StoredDmg <= 0.01f)
	{
		StoredDmg = 0.f;
		HealRate = 0.f;
	}
}

void APlantWall::TakeDamage_Plant(float Amount, AEnemyBase* Attacker)
{
	float OldHealth = CurrentHealth;

	Super::TakeDamage_Plant(Amount, Attacker);

	float DamageTaken = OldHealth - CurrentHealth;

	if (bIsCountering && Attacker)
	{
		Attacker->TakeDamage_Enemy(ActionValue_1);
		UE_LOG(LogTemp, Warning, TEXT("Countered : %f"), ActionValue_1);
	}
	else if(bIsRecovering)
	{
		StoredDmg += DamageTaken;
		HealRate = StoredDmg * 0.10f;
	}
}

void APlantWall::SetUniqueUpgrades(TArray<int32> Upgrades)
{
	Super::SetUniqueUpgrades(Upgrades);
	if (Upgrades[3] == 1)
	{
		bIsRecovering = true;
	}
	if (Upgrades[7] == 1)
	{
		bIsCountering = true;
	}
}
