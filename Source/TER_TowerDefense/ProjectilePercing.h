// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ProjectileBase.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "ProjectilePercing.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API AProjectilePercing : public AProjectileBase
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectilePercing();
	int32 NbOfHitMax;

protected:
	// Called when the game starts or when spawned
	
	virtual void OnOverlap (
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	) override;

private:	
	// Called every frame
	int32 NbOfHitCurrent = 0;
	UPROPERTY()
	TArray<AActor*> HitEnemies;
};
