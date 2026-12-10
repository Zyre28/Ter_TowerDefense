#include "GridManager.h"

#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "EnemyBase.h"
#include "Engine/World.h"
#include "PlantBase.h"
#include "ResourceManager.h"
#include "Blueprint/UserWidget.h"

float AGridManager::CellSizeXGlobal = 0.f;
float AGridManager::CellSizeYGlobal = 0.f;

AGridManager::AGridManager()
{
}

void AGridManager::BeginPlay()
{
    Super::BeginPlay();
    
    FVector MeshOrigin, MeshExtent;
    VisualMesh->GetLocalBounds(MeshOrigin, MeshExtent);

    CellSizeXGlobal = (MeshExtent.X * 2.f) / NumCols;
    CellSizeYGlobal = (MeshExtent.Y * 2.f) / NumRows;
    GridOrigin = GetActorLocation() - FVector(MeshExtent.X, MeshExtent.Y, 0.f);
    float GridZ = GetActorLocation().Z + MeshExtent.Z;
    GridOrigin.Z = GridZ; 

    UE_LOG(LogTemp, Warning, TEXT("MeshExtent: %s"), *MeshExtent.ToString());
    UE_LOG(LogTemp, Warning, TEXT("GridOrigin: %s"), *GridOrigin.ToString());
    UE_LOG(LogTemp, Warning, TEXT("CellSize: %f x %f"), CellSizeXGlobal, CellSizeYGlobal);

    Cells.SetNum(NumRows * NumCols);
    for (int32 R = 0; R < NumRows; R++)
    {
        for (int32 C = 0; C < NumCols; C++)
        {
            FGridCell& Cell = Cells[R * NumCols + C];
            Cell.Row = R;
            Cell.Col = C;
        }
    }

    for (const FGridCell& Cell : Cells)
    {
        FVector Center = Cell.GetWorldCenter(GridOrigin, CellSizeXGlobal, CellSizeYGlobal);
        DrawDebugBox(GetWorld(), Center,
            FVector(CellSizeXGlobal * 0.5f, CellSizeYGlobal * 0.5f, 1.f),
            FColor::Green, false, 30.f, 0, 0.3f);
    }
    
    FVector EventTriggerPos = GridOrigin + FVector(
        (NumCols * CellSizeXGlobal) * 0.5f,
        -CellSizeYGlobal * 0.5f - 50,
        0.f
    );
    
    EventTrigger->SetWorldLocation(EventTriggerPos);
    EventTrigger->SetBoxExtent(FVector(NumCols * CellSizeXGlobal * 0.5f, CellSizeYGlobal * 0.5f, 20.f));
    EventTrigger->OnComponentBeginOverlap.AddDynamic(this, &AGridManager::OnEventTrigger);
    EventTrigger->SetHiddenInGame(false);
    EventTrigger->ShapeColor = FColor::Red;
}

void AGridManager::InitGameplay()
{
}

bool AGridManager::IsValidCell(int32 Row, int32 Col) const
{
    return Row >= 0 && Row < NumRows && Col >= 0 && Col < NumCols;
}

FGridCell* AGridManager::GetCellFromWorld(FVector WorldPos)
{
    int32 Col = FMath::FloorToInt((WorldPos.X - GridOrigin.X) / CellSizeXGlobal);
    int32 Row = FMath::FloorToInt((WorldPos.Y - GridOrigin.Y) / CellSizeYGlobal);

    if (!IsValidCell(Row, Col))
        return nullptr;

    return &Cells[Row * NumCols + Col];
}

FVector AGridManager::SnapToGrid(FVector WorldPos)
{
    FGridCell* Cell = GetCellFromWorld(WorldPos);
    if (!Cell)
        return WorldPos;

    return Cell->GetWorldCenter(GridOrigin, CellSizeXGlobal, CellSizeYGlobal);
}

bool AGridManager::PlacePlant(APlantBase* Plant, int32 Row, int32 Col)
{
    if (!IsValidCell(Row, Col))
        return false;

    FGridCell& Cell = Cells[Row * NumCols + Col];
    if (!Cell.IsEmpty())
        return false;

    Cell.OccupyingPlant = Plant;
    return true;
}

void AGridManager::RemovePlant(int32 Row, int32 Col)
{
    if (!IsValidCell(Row, Col))
        return;

    Cells[Row * NumCols + Col].OccupyingPlant = nullptr;
}

APlantBase* AGridManager::SpawnPlant(TSubclassOf<APlantBase> PlantClass, int32 Row, int32 Col)
{
    UE_LOG(LogTemp, Warning, TEXT("SpawnPlant called [%d,%d]"), Row, Col);
    if (!IsValidCell(Row, Col) || !PlantClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("Cell already used [%d,%d]"), Row, Col);
        return nullptr;
    }

    FGridCell& Cell = Cells[Row * NumCols + Col];

    FVector WorldCenter = Cell.GetWorldCenter(GridOrigin, CellSizeXGlobal, CellSizeYGlobal);
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    APlantBase* NewPlant = GetWorld()->SpawnActor<APlantBase>(
        PlantClass, WorldCenter, FRotator::ZeroRotator, Params);

    if (NewPlant)
    {   
        NewPlant->InitOnGrid(Row, Col, WorldCenter);
        Cell.OccupyingPlant = NewPlant;
        NewPlant->OnDeathDelegate.BindUObject(this, &AGridManager::RemovePlant);


        UE_LOG(LogTemp, Warning, TEXT("Spawned %s at [%d,%d]"),
            *PlantClass->GetName(), Row, Col);
        
        NewPlant->SetResourceManager(ResourceManager);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Spawn FAILED at [%d,%d]"), Row, Col);
    }
    return NewPlant;
}

AEnemyBase* AGridManager::SpawnEnemy(TSubclassOf<AEnemyBase> EnemyClass, int32 Row, int32 Col)
{
    UE_LOG(LogTemp, Warning, TEXT("SpawnPlant called [%d,%d]"), Row, Col);
    if (!IsValidCell(Row, Col) || !EnemyClass)
        return nullptr;

    FGridCell& Cell = Cells[Row * NumCols + Col];

    FVector WorldCenter = Cell.GetWorldCenter(GridOrigin, CellSizeXGlobal, CellSizeYGlobal);
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AEnemyBase* NewEnemy = GetWorld()->SpawnActor<AEnemyBase>(
        EnemyClass, WorldCenter, FRotator::ZeroRotator, Params);

    if (NewEnemy)
    {   
        NewEnemy->InitOnGrid(Row, Col, WorldCenter);

        UE_LOG(LogTemp, Warning, TEXT("Spawned %s at [%d,%d]"),
            *EnemyClass->GetName(), Row, Col);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Spawn FAILED at [%d,%d]"), Row, Col);
    }
    return NewEnemy;
}

AEnemyBase* AGridManager::SpawnEnemy(TSubclassOf<AEnemyBase> EnemyClass)
{
    int32 Col = FMath::RandRange(0, NumCols - 1);
    return SpawnEnemy(EnemyClass, NumRows - 1, Col);
}

bool AGridManager::WorldToGrid(FVector WorldPos, int32& OutRow, int32& OutCol)
{
    FVector LocalPos = WorldPos - GridOrigin;

    OutCol = FMath::FloorToInt(LocalPos.X / CellSizeXGlobal);
    OutRow = FMath::FloorToInt(LocalPos.Y / CellSizeYGlobal);

    return IsValidCell(OutRow, OutCol);
}

#if WITH_EDITOR
void AGridManager::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    FVector MeshOrigin, MeshExtent;
    VisualMesh->GetLocalBounds(MeshOrigin, MeshExtent);

    float SizeX = (MeshExtent.X * 2.f) / NumCols;
    float SizeY = (MeshExtent.Y * 2.f) / NumRows;

    float GridZ = GetActorLocation().Z + MeshExtent.Z;

    FVector Origin = GetActorLocation() + MeshOrigin - FVector(MeshExtent.X, MeshExtent.Y, 0.f);
    Origin.Z = GridZ;

    for (int32 R = 0; R < NumRows; R++)
    {
        for (int32 C = 0; C < NumCols; C++)
        {
            FVector Center = Origin + FVector(
                (C + 0.5f) * SizeX,
                (R + 0.5f) * SizeY,
                0.f
            );
            DrawDebugBox(GetWorld(), Center,
                FVector(SizeX * 0.5f, SizeY * 0.5f, 1.f),
                FColor::Cyan, false, 5.f, 0, 0.3f);
        }
    }
}
#endif

void AGridManager::OnEventTrigger(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    AEnemyBase* Enemy = Cast<AEnemyBase>(OtherActor);
    if (!Enemy) return;

    UE_LOG(LogTemp, Warning, TEXT("GameOver"));
    
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (PC && WidgetClass)
    {
        UUserWidget* Widget = CreateWidget<UUserWidget>(PC, WidgetClass);
        if (Widget)
        {
            Widget->AddToViewport();
            PC->SetPause(true);
            PC->bShowMouseCursor = true;
            PC->SetInputMode(FInputModeUIOnly());
        }
    }
}