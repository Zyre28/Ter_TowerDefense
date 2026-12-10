// Fill out your copyright notice in the Description page of Project Settings.

#include "ProjectileSlowing.h"

#include "EnemyBase.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AProjectileSlowing::AProjectileSlowing()
{
}


void AProjectileSlowing::OnOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult)
{	
	//UE_LOG(LogTemp, Warning, TEXT("OnOverlap Projectile CALLED with"));
	if (!OtherActor || OtherActor == this || OtherActor == GetOwner()) return;
	//UE_LOG(LogTemp, Warning, TEXT("Projectile Overlapped : %s"), *OtherActor->GetName());
	
	
	AEnemyBase* Enemy = Cast<AEnemyBase>(OtherActor);
	if (Enemy)
	{
		
		if (bFrostBite && Enemy->bIsSlowed)
		{
			Damage *= FrostEffectPower;
		}
		
		//UE_LOG(LogTemp, Warning, TEXT("Projectile Overlapped an Enemy: %s"), *OtherActor->GetName());
		Enemy->TakeDamage_Enemy(Damage);
		
		if (!Enemy->bIsSlowed)
		{
			Enemy->MoveAmount *= SlowEffectPower;
			Enemy->bIsSlowed = true;
		}
		
		if (HitSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
		}
		Destroy();
	}
}
