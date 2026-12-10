#include "PlantShooter.h"
#include "GridManager.h"
#include "UA_Game.h"
#include "EnemyBase.h"

APlantShooter::APlantShooter()
{
    PrimaryActorTick.bCanEverTick = true;

    DetectionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DetectionBox"));
    DetectionBox->SetupAttachment(RootComponent);
    DetectionBox->SetGenerateOverlapEvents(true);
    DetectionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    DetectionBox->OnComponentBeginOverlap.AddDynamic(this, &APlantShooter::OnDetectionBeginOverlap);
    DetectionBox->OnComponentEndOverlap.AddDynamic(this, &APlantShooter::OnDetectionEndOverlap);
}

void APlantShooter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bEnemyInRange) return;

    TimeSinceLastBullet += DeltaTime;
    if (TimeSinceLastBullet >= ActionInterval_1)
    {
        TimeSinceLastBullet = 0.f;
        for (int32 i = 0; i < NumberOfBullets; i++)
        {
            Fire();
        }
    }
}

void APlantShooter::InitFromPlantData(const FPlantData& Data)
{
    Super::InitFromPlantData(Data);
    Range = Data.Range;

    float ExtentX = AGridManager::CellSizeXGlobal * Range * 0.5f;
    float ExtentY = AGridManager::CellSizeYGlobal * 0.33f;

    DetectionBox->SetBoxExtent(FVector(ExtentX, ExtentY, 100.f));
    DetectionBox->SetRelativeLocation(FVector(ExtentX, 0.f, 0.f));
    DetectionBox->SetHiddenInGame(false);
    DetectionBox->ShapeColor = FColor::Yellow;

    TArray<AActor*> OverlappingActors;
    DetectionBox->GetOverlappingActors(OverlappingActors, AEnemyBase::StaticClass());
    EnemiesInRange = OverlappingActors.Num();
    bEnemyInRange = EnemiesInRange > 0;
}

void APlantShooter::SetUniqueUpgrades(TArray<int32> Upgrades)
{
    Super::SetUniqueUpgrades(Upgrades);
}

void APlantShooter::OnDetectionBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!Cast<AEnemyBase>(OtherActor)) return;
    EnemiesInRange++;
    bEnemyInRange = true;
}

void APlantShooter::OnDetectionEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (!Cast<AEnemyBase>(OtherActor)) return;
    EnemiesInRange = FMath::Max(0, EnemiesInRange - 1);
    if (EnemiesInRange == 0)
        bEnemyInRange = false;
}