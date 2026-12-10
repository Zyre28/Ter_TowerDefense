#include "W_MainMenuWidget.h"
#include "UA_Game.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "W_SettingsMainMenu.h"

void UW_MainMenuWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (APlayerController* PC = GetPC())
    {
        PC->bShowMouseCursor = true;
        FInputModeUIOnly InputMode;
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PC->SetInputMode(InputMode);
    }

    if (Start) Start->OnClicked.AddDynamic(this, &UW_MainMenuWidget::OnStartClicked);
    if (Quit) Quit->OnClicked.AddDynamic(this, &UW_MainMenuWidget::OnQuitClicked);
    if (Settings) Settings->OnClicked.AddDynamic(this, &UW_MainMenuWidget::OnSettingsClicked);

    if (Slot_0) Slot_0->OnClicked.AddDynamic(this, &UW_MainMenuWidget::OnSlot0Clicked);
    if (Slot_1) Slot_1->OnClicked.AddDynamic(this, &UW_MainMenuWidget::OnSlot1Clicked);
    if (Slot_2) Slot_2->OnClicked.AddDynamic(this, &UW_MainMenuWidget::OnSlot2Clicked);
    if (Back) Back->OnClicked.AddDynamic(this, &UW_MainMenuWidget::OnBackClicked);
    
    if (QuitSettings) 
    {
        QuitSettings->OnClicked.AddDynamic(this, &UW_MainMenuWidget::OnQuitSettingsClicked);
        QuitSettings->SetVisibility(ESlateVisibility::Collapsed);
    }

    ShowMenuView();
}

// --- Vues ---

void UW_MainMenuWidget::ShowMenuView()
{
    if (MenuBox) MenuBox->SetVisibility(ESlateVisibility::Visible);
    if (SlotsSaveBox) SlotsSaveBox->SetVisibility(ESlateVisibility::Collapsed);
    if (QuitSettings) QuitSettings->SetVisibility(ESlateVisibility::Collapsed);
    HideSettingsView();
}

void UW_MainMenuWidget::ShowSlotsView()
{
    if (MenuBox) MenuBox->SetVisibility(ESlateVisibility::Collapsed);
    if (SlotsSaveBox) SlotsSaveBox->SetVisibility(ESlateVisibility::Visible);
    if (QuitSettings) QuitSettings->SetVisibility(ESlateVisibility::Collapsed);
    HideSettingsView();
}

void UW_MainMenuWidget::ShowSettingsView()
{
    if (!SettingsWidgetClass)
    {
        UE_LOG(LogTemp, Error, TEXT("SettingsWidgetClass n'est pas assigné dans le Blueprint W_MainMenuWidget"));
        return;
    }
    
    if (MenuBox) MenuBox->SetVisibility(ESlateVisibility::Collapsed);
    if (SlotsSaveBox) SlotsSaveBox->SetVisibility(ESlateVisibility::Collapsed);
    
    if (QuitSettings) QuitSettings->SetVisibility(ESlateVisibility::Visible);
    
    if (!SettingsWidgetInstance)
    {
        SettingsWidgetInstance = CreateWidget<UW_SettingsMainMenu>(this, SettingsWidgetClass);
    }
    
    if (SettingsWidgetInstance && !SettingsWidgetInstance->IsInViewport())
    {
        SettingsWidgetInstance->AddToViewport();
    }
}

void UW_MainMenuWidget::HideSettingsView()
{
    if (SettingsWidgetInstance && SettingsWidgetInstance->IsInViewport())
    {
        SettingsWidgetInstance->RemoveFromParent();
    }
}

void UW_MainMenuWidget::OnQuitSettingsClicked()
{
    ShowMenuView();
}

// --- Menu principal ---

void UW_MainMenuWidget::OnStartClicked()
{
    ShowSlotsView();
}

void UW_MainMenuWidget::OnQuitClicked()
{
    UKismetSystemLibrary::QuitGame(this, GetPC(), EQuitPreference::Quit, false);
}

void UW_MainMenuWidget::OnSettingsClicked()
{
    ShowSettingsView();
}

void UW_MainMenuWidget::OnBackClicked()
{
    if (SettingsWidgetInstance && SettingsWidgetInstance->IsInViewport())
    {
        HideSettingsView();
        ShowMenuView(); 
    }
    else
    {
        ShowMenuView();
    }
}

// --- Slots ---

void UW_MainMenuWidget::OnSlot0Clicked() { HandleSlotClicked(0); }
void UW_MainMenuWidget::OnSlot1Clicked() { HandleSlotClicked(1); }
void UW_MainMenuWidget::OnSlot2Clicked() { HandleSlotClicked(2); }

void UW_MainMenuWidget::HandleSlotClicked(int32 SlotIndex)
{
    UUA_Game* Game = GetUA_Game();
    if (!Game) return;

    if (Game->IsSlotUsed(SlotIndex))
    {
        UE_LOG(LogTemp, Error, TEXT("SaveUsed"));
        Game->LoadFromSlot(SlotIndex);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("NewSave"));
        Game->SaveToSlot(SlotIndex);
    }
    GetUA_Game()->SavedSlotIndex = SlotIndex;
    GetUA_Game()->MakeMapLevels();

    if (APlayerController* PC = GetPC())
    {
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }

    UGameplayStatics::OpenLevel(this, TEXT("MapSelectionLevel"));
}

// --- Helpers ---

UUA_Game* UW_MainMenuWidget::GetUA_Game()
{
    return Cast<UUA_Game>(UGameplayStatics::GetGameInstance(this));
}

APlayerController* UW_MainMenuWidget::GetPC()
{
    return GetOwningPlayer();
}