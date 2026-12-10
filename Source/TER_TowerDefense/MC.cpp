#include "MC.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/CapsuleComponent.h"
#include "GenerateManager.h"
#include "GridManager.h"
#include "InputActionValue.h"
#include "EngineUtils.h"
#include "UA_Game.h"
#include "PlantBase.h"
#include "ResourceManager.h"
#include "Blueprint/UserWidget.h"

AMC::AMC()
{
	PrimaryActorTick.bCanEverTick = true;

	// Movement 
	GetCharacterMovement()->bOrientRotationToMovement = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->RotationRate  = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed  = 500.f;
	GetCharacterMovement()->JumpZVelocity = 600.f;	
	GetMesh()->Deactivate();
	GetMesh()->Deactivate();
	GetMesh()->SetComponentTickEnabled(false);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	FlipbookComponent->SetupAttachment(GetCapsuleComponent());
	FlipbookComponent->SetRelativeRotation(FRotator(0.f, 0.f, 90.f));
}

void AMC::BeginPlay()
{
	Super::BeginPlay();
	GameInstance = Cast<UUA_Game>(GetGameInstance());
	if (GameInstance)
	{
		GameInstance->SetMC(this);
		PlantSlots.Init(-1, GameInstance->MaxSlot);
		//AssignPlantToSlot(0, 0); // Debugg only
		//AssignPlantToSlot(1, 1); 
	}
	
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		// Register mapping context Enhanced Input
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}

		PC->bShowMouseCursor  = true;
		PC->bEnableClickEvents = true;
	}
	if (!GenerateManager) {
		for (TActorIterator<AGridManager> It(GetWorld()); It; ++It) {
			GenerateManager = *It;
			UE_LOG(LogTemp, Warning, TEXT("Found GridManager: %s"), *GenerateManager->GetName());
			break;
		}
	}
	for (TActorIterator<AResourceManager> It(GetWorld()); It; ++It)
	{
		ResourceManager = *It;
		break;
	}
}

void AMC::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateFlipBookAnimation();
}

void AMC::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIC->BindAction(ActionDeplacer, ETriggerEvent::Triggered, this, &AMC::Move);
		EIC->BindAction(ActionSauter, ETriggerEvent::Started, this, &AMC::Jump_);

		if (ActionSpawnPlant_1)
			EIC->BindAction(ActionSpawnPlant_1, ETriggerEvent::Started, this, &AMC::SpawnPlantSlot0);
		if (ActionSpawnPlant_2)
			EIC->BindAction(ActionSpawnPlant_2, ETriggerEvent::Started, this, &AMC::SpawnPlantSlot1);
		if (ActionSpawnPlant_3)
			EIC->BindAction(ActionSpawnPlant_3, ETriggerEvent::Started, this, &AMC::SpawnPlantSlot2);
		if (ActionSpawnPlant_4)
			EIC->BindAction(ActionSpawnPlant_4, ETriggerEvent::Started, this, &AMC::SpawnPlantSlot3);
	}
}

void AMC::Move(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();

	if (Controller)
	{
		AddMovementInput(FVector::ForwardVector, Input.Y); // W/S → axis X 
		AddMovementInput(FVector::RightVector,   Input.X); // A/D → axis Y 
	}
}

void AMC::Jump_()
{
	Jump();
}

void AMC::SpawnPlantInGrid(TSubclassOf<class APlantBase> PlantClass) {
	if (!PlantClass || !GenerateManager || !ResourceManager) return;
	
	AGridManager* GridManager = Cast<AGridManager>(GenerateManager);
	if (!GridManager) return;

	FPlantData* Data = GameInstance->PlantsData.Find(*PlantClass->GetName());

	if (!Data)
	{
		UE_LOG(LogTemp, Error,
			TEXT("PlantData not found for %s"),
			*PlantClass->GetName());
		return;
	}
	
	int32 col = 0; int32 row = 0;
	if (GridManager->WorldToGrid(GetActorLocation(), row, col)) {
		UE_LOG(LogTemp, Warning, TEXT("Player is on grid cell [%d,%d]"), row, col);
		FGridCell* Cell = GridManager->GetCellFromWorld(GetActorLocation());
		if (!Cell || !Cell->IsEmpty())
		{
			UE_LOG(LogTemp, Warning, TEXT("Case [%d,%d] occupied"), row, col);
			return;
		}
		FPlantData ModifiedData = *Data;
		GameInstance->SetPlantUpgrades(ModifiedData);
		if (Data->bIsReloading)
		{
			UE_LOG(LogTemp, Warning, TEXT("ISSS reloading"));
		}
		else if (ResourceManager->SpendResources(ModifiedData.CurrentCost, ModifiedData.TypeResource) && ResourceManager->ReloadTimer(*Data, ModifiedData.ReloadTime))
		{
			APlantBase* SpawnedPlant = GridManager->SpawnPlant(PlantClass, row, col);

			if (SpawnedPlant)
			{
				SpawnedPlant->InitFromPlantData(ModifiedData);
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("You are poor : %d"), ResourceManager->GetResource(ModifiedData.TypeResource));
		}
	} else {
		UE_LOG(LogTemp, Warning, TEXT("Player is NOT on a valid grid cell"));
	}
}

int32 AMC::GetCurrentHealth()
{
	return GameInstance->CurrentHealth;
}

void AMC::TakeDamage_MC(float DamageAmount)
{
	UE_LOG(LogTemp, Warning, TEXT("MC took : %f damages"), DamageAmount);
	float health = GameInstance->CurrentHealth - (DamageAmount - DamageAmount * Robustness);
	GameInstance->CurrentHealth = health > 0 ? health : 0;
	if (GameInstance->CurrentHealth == 0)
	{
		OnDeath();
	}
}

void AMC::OnDeath()
{
	UE_LOG(LogTemp, Warning, TEXT("MC died"));
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.f,
			FColor::Red,
			FString::Printf(TEXT("MC died"))
		);
	}
	bIsDead = true;
	GameInstance->Trackers.NbOfDeath++;
	GameInstance->SaveToSlot();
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

void AMC::AssignPlantToSlot(int32 SlotIndex, int32 PlantIndex)
{
	if (!PlantSlots.IsValidIndex(SlotIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("SlotIndex %d invalid"), SlotIndex);
		return;
	}
	if (!AvailablePlants.IsValidIndex(PlantIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("PlantIndex %d invalid"), PlantIndex);
		return;
	}
	if (GameInstance)
	{
		FString PlantName = AvailablePlants[PlantIndex]->GetName();
		UE_LOG(LogTemp, Warning, TEXT(" UE name : %s"), *PlantName);
		FString PlantClassName = AvailablePlants[PlantIndex]->GetClass()->GetName();
		UE_LOG(LogTemp, Warning, TEXT(" UE name : %s"), *PlantClassName);

		FPlantData* Data = GameInstance->PlantsData.Find(PlantName);
		if (!Data)
		{
			UE_LOG(LogTemp, Error, TEXT("Plant not found: %s"), *PlantName);
			return;
		}

		if (Data->Availability != 2)
		{
			UE_LOG(LogTemp, Warning, TEXT("%s not equipped"), *PlantName);
			return;
		}
	}

	PlantSlots[SlotIndex] = PlantIndex;
	UE_LOG(LogTemp, Warning, TEXT("Slot %d → %s"), SlotIndex, *AvailablePlants[PlantIndex]->GetName());
}

void AMC::ClearSlot(int32 SlotIndex)
{
	if (!PlantSlots.IsValidIndex(SlotIndex))
	{
		return;
	}
	PlantSlots[SlotIndex] = -1;
}

void AMC::SpawnPlantAtSlot(int32 SlotIndex)
{
	if (!PlantSlots.IsValidIndex(SlotIndex))
	{
		return;
	}

	int32 PlantIndex = PlantSlots[SlotIndex];
	if (PlantIndex == -1)
	{
		UE_LOG(LogTemp, Warning, TEXT("Slot %d si empty"), SlotIndex);
		return;
	}

	if (!AvailablePlants.IsValidIndex(PlantIndex))
	{
		return;
	}

	SpawnPlantInGrid(AvailablePlants[PlantIndex]);
}

TObjectPtr<AGenerateManager> AMC::GetGenerateManager()
{
	return GenerateManager;
}

void AMC::SetCurrentHealth(int32 _CurrentHealth)
{
	GameInstance->CurrentHealth = FMath::Min(GameInstance->CurrentHealth, GameInstance->MaxHealth);
}

void AMC::Healing(int32 _CurrentHealth)
{
	GameInstance->CurrentHealth = FMath::Min(GameInstance->CurrentHealth + _CurrentHealth, GameInstance->MaxHealth);
}

void AMC::RefreshSlotsFromGameInstance()
{
	if (!GameInstance)
	{
		return;
	}
	
	for (int32 i = 0; i < AvailablePlants.Num(); i++)
	{
		if (!AvailablePlants[i]) continue;
    
		FString DisplayName = AvailablePlants[i]->GetName();
		FString ClassName = AvailablePlants[i]->GetClass()->GetName();
		FString PathName = AvailablePlants[i]->GetClass()->GetPathName();
    
		UE_LOG(LogTemp, Warning, TEXT("Plant[%d]: Display='%s' | Class='%s' | Path='%s'"), 
			i, *DisplayName, *ClassName, *PathName);
	}

	for (int32 i = 0; i < GameInstance->MaxSlot; i++)
	{
		ClearSlot(i);
	}

	for (int32 SlotIndex = 0; SlotIndex < GameInstance->SelectedPlants.Num(); SlotIndex++)
	{
		FString PlantKey = GameInstance->SelectedPlants[SlotIndex];

		if (PlantKey.IsEmpty())
		{
			continue;
		}

		int32 PlantIndex = -1;

		for (int32 i = 0; i < AvailablePlants.Num(); i++)
		{
			if (AvailablePlants[i] && AvailablePlants[i]->GetName() == PlantKey)
			{
				PlantIndex = i;
				break;
			}
		}

		if (PlantIndex != -1)
		{
			PlantSlots[SlotIndex] = PlantIndex;

			UE_LOG(LogTemp, Warning,
				TEXT("Slot %d -> %s"),
				SlotIndex,
				*PlantKey);
		}
	}
}

void AMC::UpdateFlipBookAnimation()
{
	if (!FlipbookComponent) return;

	FVector Velocity = GetVelocity();
	float VX = Velocity.X; // Forward
	float VY = Velocity.Y; // Right

	UPaperFlipbook* TargetFlipbook = FB_Idle;

	if (Velocity.SizeSquared() > 0.f)
	{
		// Seuil pour détecter les diagonales
		const float DiagThreshold = 0.4f;

		float NX = FMath::Abs(VX) > KINDA_SMALL_NUMBER ? FMath::Sign(VX) : 0.f;
		float NY = FMath::Abs(VY) > KINDA_SMALL_NUMBER ? FMath::Sign(VY) : 0.f;

		// Normalise les magnitudes pour comparer
		float AbsX = FMath::Abs(VX);
		float AbsY = FMath::Abs(VY);
		float Total = AbsX + AbsY;
		float RatioX = AbsX / Total;
		float RatioY = AbsY / Total;

		bool bHasX = RatioX > DiagThreshold;
		bool bHasY = RatioY > DiagThreshold;

		if (bHasX && bHasY)
		{
			// Diagonale
			if (NX > 0 && NY > 0) TargetFlipbook = FB_Walk_UpRight;
			else if (NX > 0 && NY < 0) TargetFlipbook = FB_Walk_UpLeft;
			else if (NX < 0 && NY > 0) TargetFlipbook = FB_Walk_DownRight;
			else                        TargetFlipbook = FB_Walk_DownLeft;
		}
		else if (bHasX)
		{
			TargetFlipbook = NX > 0 ? FB_Walk_Up : FB_Walk_Down;
		}
		else
		{
			TargetFlipbook = NY > 0 ? FB_Walk_Right : FB_Walk_Left;
		}
	}

	if (FlipbookComponent->GetFlipbook() != TargetFlipbook)
	{
		FlipbookComponent->SetFlipbook(TargetFlipbook);
	}

	// Reset le scale — plus besoin de flip horizontal puisque chaque direction a son flipbook
	FlipbookComponent->SetRelativeScale3D(FVector(1.f, 1.f, 1.f));
}

AMC::~AMC()
{
	if (GameInstance && IsValid(GameInstance))
	{
		UE_LOG(LogTemp, Warning, TEXT("AMC destruction"));
		GameInstance->UnSetMC();	
	}
}