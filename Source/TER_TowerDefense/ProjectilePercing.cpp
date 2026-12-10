// Fill out your copyright notice in the Description page of Project Settings.

#include "ProjectilePercing.h"

#include "EnemyBase.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AProjectilePercing::AProjectilePercing()
{
}


void AProjectilePercing::OnOverlap(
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
	
	if (HitEnemies.Contains(OtherActor))
	{
		return; 
	}
	
	AEnemyBase* Enemy = Cast<AEnemyBase>(OtherActor);
	if (Enemy)
	{
		//UE_LOG(LogTemp, Warning, TEXT("Projectile Overlapped an Enemy: %s"), *OtherActor->GetName());
		Enemy->TakeDamage_Enemy(Damage);
		HitEnemies.Add(OtherActor);
		
		if (HitSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
		}
		NbOfHitCurrent++;
		if (NbOfHitCurrent >= NbOfHitMax)
		{
			Destroy();
		}
	}
}
