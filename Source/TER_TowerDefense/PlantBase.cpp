#include "PlantBase.h"
#include "UA_Game.h"
#include "PaperFlipbookComponent.h"
#include "PaperFlipbook.h"

APlantBase::APlantBase()
{
	PrimaryActorTick.bCanEverTick = true;

	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("FlipbookComponent"));
	RootComponent = FlipbookComponent;

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	Sphere->SetupAttachment(RootComponent);
	Sphere->InitSphereRadius(70.f);
	Sphere->SetCollisionProfileName(TEXT("PlantPreset"));
	Sphere->SetGenerateOverlapEvents(true);
}

void APlantBase::InitFromPlantData(const FPlantData& Data)
{
	MaxHealth = Data.MaxHealth;
	CurrentHealth = Data.CurrentHealth;
	Robustness = Data.Robustness;

	ActionInterval_1 = Data.ActionInterval_1;
	ActionValue_1 = Data.ActionValue_1;

	ReloadTime = Data.ReloadTime;

	InitialCost = Data.InitialCost;
	ActualCost = Data.CurrentCost;

	TypeResource = Data.TypeResource;
	
	SetUniqueUpgrades(Data.Upgrades.States);
	UE_LOG(LogTemp, Warning, TEXT("Upgraded"));
}

void APlantBase::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	FlipbookComponent->SetWorldRotation(FRotator(0.f, 90.f, 0.f));
	PlayIdleAnimation();
}

void APlantBase::InitOnGrid(int32 Row, int32 Col, FVector WorldCenter)
{
	GridRow = Row;
	GridCol = Col;
	WorldCenter += FVector(0.f, 0.f, 70.f);
	SetActorLocation(WorldCenter);

	// Debug : sphere verte au centre de la case
	DrawDebugSphere(GetWorld(), WorldCenter, 4.f, 8, FColor::Green, false, 30.f, 0, 0.5f);

	UE_LOG(LogTemp, Warning, TEXT("Plant placed at Row=%d Col=%d Pos=%s"),
		Row, Col, *WorldCenter.ToString());
}

void APlantBase::TakeDamage_Plant(float Amount, AEnemyBase* Attacker)
{
	float Absorbed = FMath::Min(Robustness / 100.f, 1.f) * 0.8f;
	CurrentHealth -= Amount * (1.f - Absorbed);

	UE_LOG(LogTemp, Warning, TEXT("Plant [%d,%d] took %.1f dmg, HP=%.1f"),
		GridRow, GridCol, Amount - Absorbed, CurrentHealth);

	if (CurrentHealth <= 0.f)
		OnDeath();
}

void APlantBase::OnDeath()
{
	UE_LOG(LogTemp, Warning, TEXT("Plant [%d,%d] died"), GridRow, GridCol);
	OnDeathDelegate.ExecuteIfBound(GridRow, GridCol);
	Destroy();
}

void APlantBase::PlayIdleAnimation()
{
	if (IdleFlipbook)
		FlipbookComponent->SetFlipbook(IdleFlipbook);
}

void APlantBase::PlayShootAnimation()
{
	if (!ActionFlipbook) return;

	FlipbookComponent->SetFlipbook(ActionFlipbook);

	float Duration = ActionFlipbook->GetTotalDuration();
	GetWorldTimerManager().SetTimer(
		ShootAnimTimerHandle,
		this, &APlantBase::PlayIdleAnimation,
		Duration, false
	);
}