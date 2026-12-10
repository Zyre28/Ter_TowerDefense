// Fill out your copyright notice in the Description page of Project Settings.


#include "W_PlantUpgrade.h"

#include "UA_Game.h"
#include "Components/Button.h"
#include "Components/Image.h"


void UW_PlantUpgrade::NativeConstruct()
{
    Super::NativeConstruct();
    GameInstance = Cast<UUA_Game>(GetGameInstance());

    Button_0->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnButton0Clicked);
    Button_1->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnButton1Clicked);
    Button_2->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnButton2Clicked);
    Button_3->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnButton3Clicked);
    Button_4->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnButton4Clicked);
    Button_5->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnButton5Clicked);
    Button_6->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnButton6Clicked);
    Button_7->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnButton7Clicked);
    CloseButton->OnClicked.AddDynamic(this, &UW_PlantUpgrade::OnCloseClicked);
}

void UW_PlantUpgrade::InitWidget(FPlantData& _PlantData)
{
    PlantData = &_PlantData;
    bUpgradeDoneThisSession = false;
    RefreshButtons();
}

bool UW_PlantUpgrade::CanUnlock(int32 Index) const
{
    if (!PlantData) return false;
    if (bUpgradeDoneThisSession) return false;
    if (PlantData->Upgrades.States[Index] == 1) return false; // déjà acheté

    const TArray<int32>& U = PlantData->Upgrades.States;

    switch (Index)
    {
        case 0: return true;
        case 4: return true;
        case 1: return U[0] == 1;
        case 2: return U[0] == 1;
        case 5: return U[4] == 1;
        case 6: return U[4] == 1;
        case 3: return U[1] == 1 && U[2] == 1;
        case 7: return U[5] == 1 && U[6] == 1;
        default: return false;
    }
}

void UW_PlantUpgrade::RefreshButtons()
{
    if (!PlantData) return;

    TArray<UButton*> Buttons = { Button_0, Button_1, Button_2, Button_3, Button_4, Button_5, Button_6, Button_7 };

    for (int32 i = 0; i < Buttons.Num(); i++)
    {
        if (!Buttons[i]) continue;
        bool bAlreadyBought = PlantData->Upgrades.States[i] == 1;
        bool bCanBuy = CanUnlock(i);

        Buttons[i]->SetIsEnabled(bCanBuy);
    }
}

void UW_PlantUpgrade::TryUnlock(int32 Index)
{
    if (!CanUnlock(Index)) return;
    PlantData->Upgrades.States[Index] = 1;
    bUpgradeDoneThisSession = true;
    RefreshButtons();
}

void UW_PlantUpgrade::OnButton0Clicked() { TryUnlock(0); }
void UW_PlantUpgrade::OnButton1Clicked() { TryUnlock(1); }
void UW_PlantUpgrade::OnButton2Clicked() { TryUnlock(2); }
void UW_PlantUpgrade::OnButton3Clicked() { TryUnlock(3); }
void UW_PlantUpgrade::OnButton4Clicked() { TryUnlock(4); }
void UW_PlantUpgrade::OnButton5Clicked() { TryUnlock(5); }
void UW_PlantUpgrade::OnButton6Clicked() { TryUnlock(6); }
void UW_PlantUpgrade::OnButton7Clicked() { TryUnlock(7); }

void UW_PlantUpgrade::OnCloseClicked()
{
    RemoveFromParent();
}