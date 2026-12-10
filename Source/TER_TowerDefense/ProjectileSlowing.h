// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ProjectileBase.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "ProjectileSlowing.generated.h"

UCLASS()
class TER_TOWERDEFENSE_API AProjectileSlowing : public AProjectileBase
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectileSlowing();
	UPROPERTY()
	float SlowEffectPower = 0.5;
	bool bFrostBite = false;
	UPROPERTY()
	float FrostEffectPower = 3;
	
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
	UPROPERTY()
	TArray<AActor*> HitEnemies;
};
