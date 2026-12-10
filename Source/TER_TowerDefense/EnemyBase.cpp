#include "EnemyBase.h"

#include "PlantBase.h"
#include "MC.h"
#include "PaperFlipbookComponent.h"
#include "PaperFlipbook.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;

	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("MeshComponent"));
	RootComponent = FlipbookComponent;
	
	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	Sphere->SetupAttachment(RootComponent);
	Sphere->InitSphereRadius(70.f);
	Sphere->SetCollisionProfileName(TEXT("ProjectilePreset"));
	Sphere->SetGenerateOverlapEvents(true);
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &AEnemyBase::OnOverlap);
	Sphere->OnComponentEndOverlap.AddDynamic(this, &AEnemyBase::EndOverlap);
}

void AEnemyBase::InitOnGrid(int32 Row, int32 Col, FVector WorldCenter)
{
	GridRow = Row;
	GridCol = Col;
	WorldCenter.Z += 50.f;
	SetActorLocation(WorldCenter);

	// Debug : sphere verte au centre de la case
	DrawDebugSphere(GetWorld(), WorldCenter, 4.f, 8, FColor::Red, false, 30.f, 0, 0.5f);

	//UE_LOG(LogTemp, Warning, TEXT("Enemy placed at Row=%d Col=%d Pos=%s"),
	//	Row, Col, *WorldCenter.ToString());
}

void AEnemyBase::TakeDamage_Enemy(float DamageAmount)
{
	//UE_LOG(LogTemp, Warning, TEXT("Enemy [%d,%d] took : %f damages"), GridRow, GridCol, DamageAmount);
	CurrentHealth = (CurrentHealth - (DamageAmount - DamageAmount * Robustness)) > 0 ? (CurrentHealth - (DamageAmount - DamageAmount * Robustness)) : 0;
	if (CurrentHealth == 0)
	{
		OnDeath();
	}
}

void AEnemyBase::OnDeath()
{
	UE_LOG(LogTemp, Warning, TEXT("Enemy [%d,%d] died"), GridRow, GridCol);
	OnDeathDelegate.ExecuteIfBound();
	Destroy();
}


void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	UE_LOG(LogTemp, Warning, TEXT("Overlap enabled for enemy: %d"), FlipbookComponent->GetGenerateOverlapEvents());
	SetActorRotation(FRotator(0.f, -90.f, 0.f)); // adapte les valeurs

    // Rend la sphere de collision visible
    Sphere->SetHiddenInGame(false);
    Sphere->SetVisibility(true);
    Sphere->ShapeColor = FColor::Green;
	PlayWalkAnimation();
	
}

void AEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	TimeSinceMove += DeltaTime;

	if (TimeSinceMove >= MoveInterval)
	{
		TimeSinceMove = 0.f;
		Move();
	}
	
	if (bIsAttackingMC || bIsAttackingPlant)
	{
		TimeRemaining -= DeltaTime;
		if (TimeRemaining <= 0.f)
		{
			TimeRemaining = AttackSpeed;
			TriggerAttack(); // nouvelle fonction
		}
	}
}

void AEnemyBase::TriggerAttack()
{
	// Joue l'animation une fois
	if (FlipbookComponent && AttackFlipbook)
	{
		FlipbookComponent->SetFlipbook(AttackFlipbook);
		FlipbookComponent->SetLooping(false);
		FlipbookComponent->Play();
	}

	// Applique le damage à mi-animation
	float HitDelay = AttackFlipbook ? AttackFlipbook->GetTotalDuration() * 0.5f : 0.1f;
	FTimerHandle HitTimer;
	GetWorld()->GetTimerManager().SetTimer(HitTimer, [this]()
	{
		if (bIsAttackingMC && MC)
			MC->TakeDamage_MC(Damage);
		else if (bIsAttackingPlant && Plant)
			Plant->TakeDamage_Plant(Damage, this);
	}, HitDelay, false);

	// Retour à walk après la fin de l'animation
	float AttackDuration = AttackFlipbook ? AttackFlipbook->GetTotalDuration() : 0.2f;
	GetWorld()->GetTimerManager().SetTimer(ReturnToWalkTimer, this, &AEnemyBase::ReturnToWalkAnimation, AttackDuration, false);
}

void AEnemyBase::OnOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Warning, TEXT("OnOverlap Enemy CALLED with: %s"), *OtherActor->GetName());
	if (!OtherActor || OtherActor == this || OtherActor == GetOwner()) return;
	UE_LOG(LogTemp, Warning, TEXT("Enemy Overlapped"));

	AMC* _MC = Cast<AMC>(OtherActor);
	
	if (_MC)
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy TargetMC"));
		bIsAttackingMC = true;
		TimeRemaining = 0;
		this->MC = _MC;
	}
	
	APlantBase* _Plant = Cast<APlantBase>(OtherActor);
	
	if (_Plant && OtherComp == _Plant->Sphere)
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy TargetPlant"));
		bIsAttackingPlant = true;
		TimeRemaining = 0;
		this->Plant = _Plant;
	}
}

void AEnemyBase::EndOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex)
{
	UE_LOG(LogTemp, Warning, TEXT("Enemy END Overlapped"));
	if (!OtherActor || OtherActor == this || OtherActor == GetOwner()) return;
	UE_LOG(LogTemp, Warning, TEXT("Enemy END Overlapped"));

	AMC* _MC = Cast<AMC>(OtherActor);
	
	if (_MC != nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy UnTargetMC"));
		bIsAttackingMC = false;
		this->MC = nullptr;
		ReturnToWalkAnimation();
	}
	
	APlantBase* _Plant = Cast<APlantBase>(OtherActor);
	
	if (_Plant != nullptr && OtherComp == _Plant->Sphere)
	{
		UE_LOG(LogTemp, Warning, TEXT("Enemy UnTargetPlant"));
		bIsAttackingPlant = false;
		this->Plant = nullptr;
		ReturnToWalkAnimation();
	}
}

void AEnemyBase::Move()
{
	if (!(bIsAttackingMC || bIsAttackingPlant))
	{
		FVector NewLocation = GetActorLocation() + FVector(0.f, -MoveAmount, 0.f);
		SetActorLocation(NewLocation);

		UE_LOG(LogTemp, Warning, TEXT("Enemy moved to %s"), *NewLocation.ToString());
	}
}

void AEnemyBase::SetId(int32 _Id)
{
	Id = _Id;
}

int32 AEnemyBase::GetId()
{
	return Id;
}

void AEnemyBase::PlayWalkAnimation()
{
	if (FlipbookComponent && WalkFlipbook)
	{
		FlipbookComponent->SetFlipbook(WalkFlipbook);
		FlipbookComponent->SetLooping(true);
		FlipbookComponent->Play();
	}
}

void AEnemyBase::PlayAttackAnimation()
{
	if (!FlipbookComponent || !AttackFlipbook) return;
	
	// Jouer l'animation d'attaque une fois
	FlipbookComponent->SetFlipbook(AttackFlipbook);
	FlipbookComponent->SetLooping(false);
	FlipbookComponent->Play();
	
	// Programmer le retour à l'animation walk
	if (GetWorld())
	{
		// Annuler le timer précédent
		if (ReturnToWalkTimer.IsValid())
		{
			GetWorld()->GetTimerManager().ClearTimer(ReturnToWalkTimer);
		}
		
		// Revenir à walk après la durée de l'animation d'attaque
		float AttackDuration = AttackFlipbook->GetTotalDuration();
		GetWorld()->GetTimerManager().SetTimer(ReturnToWalkTimer, this, &AEnemyBase::ReturnToWalkAnimation, AttackDuration, false);
	}
}

void AEnemyBase::ReturnToWalkAnimation()
{
	PlayWalkAnimation();
}