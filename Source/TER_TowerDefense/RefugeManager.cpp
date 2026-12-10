#include "RefugeManager.h"

#include "MC.h"
#include "W_NewPlantPopUp.h"
#include "W_PlantChoice.h"
#include "UA_Game.h"
#include "W_PlantUpgradeMenu.h"
#include "Blueprint/UserWidget.h"

ARefugeManager::ARefugeManager()
{/*
    EndOfLevelTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("EndOfLevelTrigger"));
    EndOfLevelTrigger->SetupAttachment(RootComponent);
    EndOfLevelTrigger->SetGenerateOverlapEvents(true);*/
}


void ARefugeManager::BeginPlay()
{
    Super::BeginPlay();

    FVector MeshOrigin, MeshExtent;
    VisualMesh->GetLocalBounds(MeshOrigin, MeshExtent);
    
    FVector WorldCenter = GetActorLocation();
    EventTrigger->SetWorldLocation(WorldCenter);
    EventTrigger->SetBoxExtent(MeshExtent);
    EventTrigger->OnComponentBeginOverlap.AddDynamic(this, &ARefugeManager::OnEventTrigger);
    EventTrigger->SetHiddenInGame(false);
    EventTrigger->ShapeColor = FColor::Red;
    
    
    /*EndOfLevelMesh->GetLocalBounds(MeshOrigin, MeshExtent);
    
    EndOfLevelTrigger->SetWorldLocation(WorldCenter);
    EndOfLevelTrigger->SetBoxExtent(MeshExtent);
    EndOfLevelTrigger->OnComponentBeginOverlap.AddDynamic(this, &ARefugeManager::OnEndOfLevelTrigger);
    EndOfLevelTrigger->SetHiddenInGame(false);
    EndOfLevelTrigger->ShapeColor = FColor::Red;*/
}

void ARefugeManager::OnEventTrigger(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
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
        UW_NewPlantPopUp* Widget = CreateWidget<UW_NewPlantPopUp>(PC, WidgetClass);
        if (Widget)
        {
            UE_LOG(LogTemp, Warning, TEXT("Widget added to viewport"));
            if (PC)
            {
                Widget->AddToViewport();
                
                FPlantData* Data = FindPlantToUnlock();
                if (Data)
                {
                    UE_LOG(LogTemp, Warning, TEXT("Data found : InitPopUp"));
                    Widget->InitPopUp(Data->PlantName, *Data);
                }
                else
                {
                    UE_LOG(LogTemp, Error, TEXT("Data is NULL"));
                }
                
                PC->SetShowMouseCursor(true);
                PC->SetInputMode(FInputModeUIOnly());
                PC->FlushPressedKeys();
                bPopupOpened = true;
            }
        }
    }
}

void ARefugeManager::EndOfLevel()
{
    Super::EndOfLevel();
}

void ARefugeManager::OnEndOfLevelTrigger(
        UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult)
{
}


FPlantData* ARefugeManager::FindPlantToUnlock()
{
    UUA_Game* GameInstance = Cast<UUA_Game>(GetGameInstance());
    if (!GameInstance) return nullptr;

    TArray<FPlantData*> AvailablePlants;

    for (auto& Pair : GameInstance->PlantsData)
    {
        UE_LOG(LogTemp, Warning, TEXT("KEY: %s | Name: %s | Availability: %d | Addr: %p"),
            *Pair.Key,
            *Pair.Value.PlantName,
            Pair.Value.Availability,
            &Pair.Value);
        
        FPlantData& Plant = Pair.Value;

        if (Plant.Availability == 0)
        {
            AvailablePlants.Add(&Plant);
        }
    }

    if (AvailablePlants.Num() == 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Nothing found"));

        FPlantData* Data = GameInstance->PlantsData.Find(TEXT("BP_PlantBullet_C"));
        return Data;
    }

    int32 RandomIndex = FMath::RandRange(0, AvailablePlants.Num() - 1);
    
    return AvailablePlants[RandomIndex];
}