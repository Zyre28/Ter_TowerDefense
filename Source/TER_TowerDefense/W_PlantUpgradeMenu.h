#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "TER_TowerDefense/UA_Game.h" // adapte le chemin
#include "W_PlantUpgradeMenu.generated.h"

class UTextBlock;
class UImage;
class UButton;
class UCanvasPanel;
class USizeBox;
class UW_PlantUpgradeIcon;

UCLASS()
class TER_TOWERDEFENSE_API UW_PlantUpgradeMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	void NativeDestruct();

public:
	UPROPERTY(EditDefaultsOnly, Category = "Upgrade")
	TSubclassOf<UW_PlantUpgradeIcon> IconWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Upgrade")
	UTexture2D* ArrowTexture;

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* UpgradeCanvas;

	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton;
	
	UPROPERTY(EditDefaultsOnly)
	FVector2D IconSize = FVector2D(130.f, 130.f);

	void InitUpgradeMenu(FPlantData& PlantData);

	int32 NumberOfUpgrades = 1;
private:
	// Référence à la PlantData courante pour mettre à jour les states
	FPlantData* CurrentPlantData = nullptr;
	
	UPROPERTY()
	TArray<UImage*> Arrows;

	// Les 8 icônes indexées
	UPROPERTY()
	TArray<UW_PlantUpgradeIcon*> UpgradeIcons;
	
	UPROPERTY(EditDefaultsOnly)
	FVector2D ArrowSize = FVector2D(80.f, 80.f);
	
	UImage* SpawnArrow(FVector2D From, FVector2D To);

	// Positions relatives des 8 boutons sur le Canvas
	// Arbre gauche : 0, 1, 2, 3 — Arbre droit : 4, 5, 6, 7
	TArray<FVector2D> GetIconPositions() const;

	UFUNCTION()
	void OnUpgradeClicked(int32 UpgradeIndex);

	UFUNCTION()
	void OnQuitClicked();
	
	// Recalcule et applique les states selon les dépendances
	void RefreshAllStates();
};