#include "EvolutionManager.h"

#include "MC.h"
#include "UA_Game.h"
#include "W_PlantUpgradeMenu.h"
#include "Blueprint/UserWidget.h"

AEvolutionManager::AEvolutionManager()
{
}


void AEvolutionManager::BeginPlay()
{
    Super::BeginPlay();

    FVector MeshOrigin, MeshExtent;
    VisualMesh->GetLocalBounds(MeshOrigin, MeshExtent);
    
    FVector WorldCenter = GetActorLocation();
    EventTrigger->SetWorldLocation(WorldCenter);
    EventTrigger->SetBoxExtent(MeshExtent);
    EventTrigger->OnComponentBeginOverlap.AddDynamic(this, &AEvolutionManager::OnEventTrigger);
    EventTrigger->SetHiddenInGame(false);
    EventTrigger->ShapeColor = FColor::Red;
}

void AEvolutionManager::OnEventTrigger(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult) 
{
    
    if (bPopupOpened)
    {
        return;
    }
    
    AMC* MC = Cast<AMC>(OtherActor);
    if (!MC) return;
    
    APlayerController* PC = GetWorld()->GetFirstPlayerController();
    if (PC && WidgetClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("EventTriggered"));
        UW_PlantUpgradeMenu* Widget = CreateWidget<UW_PlantUpgradeMenu>(PC, WidgetClass);
        if (Widget)
        {
            UUA_Game* GameInstance = Cast<UUA_Game>(PC->GetGameInstance());
            if (GameInstance)
            {
                FPlantData* PlantToUpgrade = FindPlantToUpgrade();
                if (PlantToUpgrade)
                {
                    Widget->AddToViewport();
                    PC->SetShowMouseCursor(true);
                    PC->SetInputMode(FInputModeUIOnly());
                    PC->FlushPressedKeys();
                    Widget->InitUpgradeMenu(*PlantToUpgrade);
                    bPopupOpened = true;
                }
            }
        }
    }
}

void AEvolutionManager::EndOfLevel()
{
    Super::EndOfLevel();
}

void AEvolutionManager::OnEndOfLevelTrigger(
        UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult)
{
}


FPlantData* AEvolutionManager::FindPlantToUpgrade()
{
    UUA_Game* GameInstance = Cast<UUA_Game>(GetGameInstance());
    if (!GameInstance)
    {
        UE_LOG(LogTemp, Error, TEXT("FindPlantToUpgrade: GameInstance NULL"));
        return nullptr;
    }

    UE_LOG(LogTemp, Warning, TEXT("PlantsData count: %d"), GameInstance->PlantsData.Num());
    
    TArray<FPlantData*> AvailablePlants;
    for (auto& Pair : GameInstance->PlantsData)
    {
        UE_LOG(LogTemp, Warning, TEXT("Plant: %s | Availability: %d"), *Pair.Key, Pair.Value.Availability);
        if (Pair.Value.Availability >= 1)
            AvailablePlants.Add(&Pair.Value);
    }

    if (AvailablePlants.Num() == 0)
    {
        UE_LOG(LogTemp, Error, TEXT("FindPlantToUpgrade: No available plants"));
        return nullptr;
    }

    return AvailablePlants[FMath::RandRange(0, AvailablePlants.Num() - 1)];
}