// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_Backpack.h"

#include "CommonActivatableWidget/ActivatableWidget_AmmoDrop.h"
#include "CommonActivatableWidget/ActivatableWidget_BackpackList.h"
#include "CommonActivatableWidget/ActivatableWidget_Equipment.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/SViewport.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "PUBGGameplayTag.h"

TOptional<FUIInputConfig> UActivatableWidget_Backpack::GetDesiredInputConfig() const
{
	FUIInputConfig Config(ECommonInputMode::All, EMouseCaptureMode::NoCapture, false);
	Config.bIgnoreLookInput = true;
	Config.bIgnoreMoveInput  = false;

	return Config;
}

void UActivatableWidget_Backpack::NativeOnDeactivated()
{
	if (UWidgetBlueprintLibrary::IsDragDropping())
	{
		UWidgetBlueprintLibrary::CancelDragDrop();
	}

	Super::NativeOnDeactivated();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(FocusWatchdogTimer);
	}

	if (!GetWorld()) return;
	GetWorld()->GetTimerManager().SetTimerForNextTick(
		FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
			if (UISub && (UISub->GetTopWidgetInStack(PUBGGameplayTag::PUBG_UI_Stack_Menu)
				|| UISub->GetTopWidgetInStack(PUBGGameplayTag::PUBG_UI_Stack_Modal))) return;

			if (APlayerController* PC = GetOwningPlayer())
			{
				PC->FlushPressedKeys();
				PC->SetShowMouseCursor(false);
				PC->SetInputMode(FInputModeGameOnly());
			}
		}));
}

void UActivatableWidget_Backpack::NativeOnActivated()
{
	Super::NativeOnActivated();

	if (UTextBlock* NearbyText = Cast<UTextBlock>(GetWidgetFromName(TEXT("TextBlock_184"))))
	{
		NearbyText->SetText(NSLOCTEXT("PUBG.Backpack", "Nearby", "附近"));
	}
	if (UTextBlock* InventoryText = Cast<UTextBlock>(GetWidgetFromName(TEXT("TextBlock_83"))))
	{
		InventoryText->SetText(NSLOCTEXT("PUBG.Backpack", "Inventory", "库存"));
	}

	NearbyList->InitBackpackList();
	InventoryList->InitBackpackList();
	EquipmentPanel->InitEquipment();
}

void UActivatableWidget_Backpack::RestoreGameInputFocus()
{
}

void UActivatableWidget_Backpack::NativeDestruct()
{
	if (UWidgetBlueprintLibrary::IsDragDropping())
	{
		UWidgetBlueprintLibrary::CancelDragDrop();
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(FocusWatchdogTimer);
	}

	Super::NativeDestruct();
}

bool UActivatableWidget_Backpack::NativeOnHandleBackAction(){
	if (UActivatableWidget_AmmoDrop* Dialog = UActivatableWidget_AmmoDrop::GetActiveDialog())
	{
		Dialog->CloseDialog();
		return true;
	}
	return Super::NativeOnHandleBackAction();
}
