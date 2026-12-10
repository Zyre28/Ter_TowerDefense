#include "W_AchievementPopUpManager.h"
#include "W_AchievementPopUpIcon.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"

void UW_AchievementPopUpManager::NativeConstruct()
{
    Super::NativeConstruct();
}

void UW_AchievementPopUpManager::AddAchievement(FString Name)
{
    UE_LOG(LogTemp, Warning, TEXT("AddAchievement: %s"), *Name);
    AchievementQueue.Add(Name);

    if (!bIsDisplaying)
    {
        ShowNext();
    }
}

void UW_AchievementPopUpManager::ShowNext()
{
    UE_LOG(LogTemp, Warning, TEXT("ShowNext: Queue=%d | IconWidgetClass=%s"),
        AchievementQueue.Num(),
        IconWidgetClass ? *IconWidgetClass->GetName() : TEXT("NULL"));
    
    if (CurrentIcon)
    {
        CurrentIcon->RemoveFromParent();
        CurrentIcon = nullptr;
    }

    if (AchievementQueue.Num() == 0)
    {
        bIsDisplaying = false;
        RemoveFromParent();
        return;
    }

    bIsDisplaying = true;
    FString Name = AchievementQueue[0];
    AchievementQueue.RemoveAt(0);

    if (!IconWidgetClass) return;

    CurrentIcon = CreateWidget<UW_AchievementPopUpIcon>(this, IconWidgetClass);
    if (!CurrentIcon) return;

    CurrentIcon->InitPopUp(Name);
    CurrentIcon->OnIconFinished.AddDynamic(this, &UW_AchievementPopUpManager::ShowNext);

    CurrentIcon->AddToViewport(10000);
    
    int32 ViewportWidth = 0;
    int32 ViewportHeight = 0;
    if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
    {
        PC->GetViewportSize(ViewportWidth, ViewportHeight);
    }
    
    float XPos = (ViewportWidth - 400.f) / 2.f;
    float YPos = 100.f;
    
    CurrentIcon->SetPositionInViewport(FVector2D(XPos, YPos));
    CurrentIcon->StartAnimation();
}

void UW_AchievementPopUpManager::OnAutoSkip()
{
    if (CurrentIcon)
        CurrentIcon->SkipAnimation();
}