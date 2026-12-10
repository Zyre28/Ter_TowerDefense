#include "CampFireManager.h"

#include "MC.h"
#include "UA_Game.h"
#include "W_PlantUpgradeMenu.h"
#include "Blueprint/UserWidget.h"

ACampFireManager::ACampFireManager()
{
}


void ACampFireManager::BeginPlay()
{
    Super::BeginPlay();

    FVector MeshOrigin, MeshExtent;
    VisualMesh->GetLocalBounds(MeshOrigin, MeshExtent);
    
    FVector WorldCenter = GetActorLocation();
    EventTrigger->SetWorldLocation(WorldCenter);
    EventTrigger->SetBoxExtent(MeshExtent);
    EventTrigger->OnComponentBeginOverlap.AddDynamic(this, &ACampFireManager::OnEventTrigger);
    EventTrigger->SetHiddenInGame(false);
    EventTrigger->ShapeColor = FColor::Red;
}

void ACampFireManager::OnEventTrigger(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult) 
{
    
    if (bPopupOpened)
    {
        return;
    }
    
    AMC* MC = Cast<AMC>(OtherActor);
    if (!MC) return;
    
    MC->SetCurrentHealth(50);
    
    EndOfLevel();
}

void ACampFireManager::EndOfLevel()
{
    Super::EndOfLevel();
}

void ACampFireManager::OnEndOfLevelTrigger(
        UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult)
{
}
