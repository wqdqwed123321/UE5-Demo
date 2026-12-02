// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_AmmoDrop.h"

#include "ActorComponent/BackpackManagerComponent.h"
#include "CommonButtonBase.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/Image.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Object/BackpackItemDefinition.h"
#include "Object/BackpackItemInstance.h"
#include "PlayerState/GlobalPlayerState.h"

TWeakObjectPtr<UActivatableWidget_AmmoDrop> UActivatableWidget_AmmoDrop::ActiveDialog;

void UActivatableWidget_AmmoDrop::NativeConstruct()
{
	Super::NativeConstruct();

	ActiveDialog = this;

	if (WBP_CommonButton_AmmoDrop)
	{
		WBP_CommonButton_AmmoDrop->OnClicked().AddUObject(this, &UActivatableWidget_AmmoDrop::HandleConfirm);
	}
	if (Button_Close)
	{
		Button_Close->OnClicked.AddDynamic(this, &UActivatableWidget_AmmoDrop::HandleClose);
	}
	if (Slider_NumberRatio)
	{
		Slider_NumberRatio->OnValueChanged.AddDynamic(this, &UActivatableWidget_AmmoDrop::HandleSliderChanged);
	}
	if (EditableTextBox_Number)
	{
		EditableTextBox_Number->OnTextCommitted.AddDynamic(this, &UActivatableWidget_AmmoDrop::HandleNumberCommitted);
	}
}

void UActivatableWidget_AmmoDrop::SetupDropItem(UBackpackItemInstance* InItemInstance)
{
	CachedItem = InItemInstance;
	if (!CachedItem || !CachedItem->Definition) return;

	const int32 MaxCount = GetMaxDropCount();

	if (Image_Picture && CachedItem->Definition->Icon)
	{
		Image_Picture->SetBrushFromTexture(CachedItem->Definition->Icon);
	}
	if (Text_Name)
	{
		Text_Name->SetText(CachedItem->Definition->ItemName);
	}
	if (TextBlock_TotalNumber)
	{
		TextBlock_TotalNumber->SetText(FText::FromString(FString::Printf(TEXT("/%d"), MaxCount)));
	}

	SetDropCount(FMath::Max(1, MaxCount / 2));
}

int32 UActivatableWidget_AmmoDrop::GetMaxDropCount() const
{
	return CachedItem ? FMath::Max(1, CachedItem->Quantity) : 1;
}

void UActivatableWidget_AmmoDrop::SetDropCount(int32 NewCount)
{
	const int32 MaxCount = GetMaxDropCount();
	CurrentCount = FMath::Clamp(NewCount, 1, MaxCount);

	if (!bSyncingUI)
	{
		bSyncingUI = true;

		if (EditableTextBox_Number)
		{
			EditableTextBox_Number->SetText(FText::AsNumber(CurrentCount));
		}
		if (Slider_NumberRatio && MaxCount > 0)
		{
			Slider_NumberRatio->SetValue(static_cast<float>(CurrentCount) / static_cast<float>(MaxCount));
		}

		bSyncingUI = false;
	}
}

void UActivatableWidget_AmmoDrop::HandleSliderChanged(float Value)
{
	if (bSyncingUI) return;

	SetDropCount(FMath::RoundToInt(Value * static_cast<float>(GetMaxDropCount())));
}

void UActivatableWidget_AmmoDrop::HandleNumberCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnCleared) return;
	if (Text.IsEmptyOrWhitespace())
	{
		SetDropCount(CurrentCount);
		return;
	}

	SetDropCount(FCString::Atoi(*Text.ToString()));
}

void UActivatableWidget_AmmoDrop::HandleConfirm()
{
	if (CachedItem)
	{
		if (APlayerController* PC = GetOwningPlayer())
		{
			if (AGlobalPlayerState* PS = PC->GetPlayerState<AGlobalPlayerState>())
			{
				if (UBackpackManagerComponent* Comp = PS->FindComponentByClass<UBackpackManagerComponent>())
				{
					Comp->Server_DropItemQuantity(CachedItem, CurrentCount);
				}
			}
		}
	}

	CloseDialog();
}

void UActivatableWidget_AmmoDrop::HandleClose()
{
	CloseDialog();
}

void UActivatableWidget_AmmoDrop::CloseDialog()
{
	if (ActiveDialog == this)
	{
		ActiveDialog = nullptr;
	}
	DeactivateWidget();
}

void UActivatableWidget_AmmoDrop::NativeDestruct()
{
	if (ActiveDialog == this)
	{
		ActiveDialog = nullptr;
	}
	Super::NativeDestruct();
}

UActivatableWidget_AmmoDrop* UActivatableWidget_AmmoDrop::GetActiveDialog()
{
	if (ActiveDialog.IsValid() && ActiveDialog->IsActivated())
	{
		return ActiveDialog.Get();
	}
	return nullptr;
}
