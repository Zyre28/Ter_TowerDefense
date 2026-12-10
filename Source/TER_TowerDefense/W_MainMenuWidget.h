#pragma once

#pragma once
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_MainMenuWidget.generated.h"

class UUA_Game;
class UW_SettingsMainMenu;

UCLASS()
class TER_TOWERDEFENSE_API UW_MainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	
	virtual void NativeConstruct() override;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<class UHorizontalBox> MenuBox;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* Start;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* Quit;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* QuitSettings;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* Settings;

	// --- Vue Slots ---
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UHorizontalBox* SlotsSaveBox;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* Slot_0;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* Slot_1;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* Slot_2;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	class UButton* Back;
	
	// Référence au widget Settings (à assigner dans le Blueprint)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings")
	TSubclassOf<UW_SettingsMainMenu> SettingsWidgetClass;

	// Instance du widget Settings
	UPROPERTY()
	TObjectPtr<UW_SettingsMainMenu> SettingsWidgetInstance;

private:
	UFUNCTION()
	void OnStartClicked();

	UFUNCTION()
	void OnQuitClicked();

	UFUNCTION()
	void OnSettingsClicked();

	UFUNCTION()
	void OnBackClicked();

	UFUNCTION()
	void OnSlot0Clicked();

	UFUNCTION()
	void OnSlot1Clicked();

	UFUNCTION()
	void OnSlot2Clicked();

	void HandleSlotClicked(int32 SlotIndex);
	void ShowMenuView();
	void ShowSlotsView();
	
	void ShowSettingsView();
	void HideSettingsView();
	
	UFUNCTION()
	void OnQuitSettingsClicked();

	UUA_Game* GetUA_Game();
	APlayerController* GetPC();
};