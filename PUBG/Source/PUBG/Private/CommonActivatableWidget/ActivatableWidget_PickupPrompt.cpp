// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_PickupPrompt.h"

#include "CommonTextBlock.h"
#include "Actor/PickupItem.h"
#include "ActorComponent/BackpackManagerComponent.h"
#include "Character/PlayerCharacter.h"
#include "Components/Overlay.h"
#include "Object/BackpackItemDefinition.h"
#include "PlayerState/GlobalPlayerState.h"

void UActivatableWidget_PickupPrompt::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	TraceAccumulator += InDeltaTime;
	if (TraceAccumulator >= 0.1f)
	{
		TraceAccumulator = 0.f;
		RefreshPrompt();
	}
}

void UActivatableWidget_PickupPrompt::RefreshPrompt()
{
	APlayerCharacter* Char = Cast<APlayerCharacter>(GetOwningPlayerPawn());
	if (!Char)
	{
		CurrentItem = nullptr;
		Overlay->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	if (Char->GetLifeState() != ECharacterLifeState::Alive)
	{
		CurrentItem = nullptr;
		Overlay->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	if (Char->IsReviving())
	{
		CurrentItem = nullptr;
		Text_Action->SetText(NSLOCTEXT("PUBG", "Revive_Cancel", "取消"));
		Text_ItemName->SetText(NSLOCTEXT("PUBG", "Revive_Doing", "救援中"));
		Overlay->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		return;
	}

	if (APlayerCharacter* ReviveTarget = Char->FindDownedTeammateForRevive())
	{
		CurrentItem = nullptr;

		FString TargetName;
		if (const APlayerState* TargetPS = ReviveTarget->GetPlayerState())
		{
			TargetName = TargetPS->GetPlayerName();
		}

		Text_Action->SetText(NSLOCTEXT("PUBG", "Revive_Action", "救援"));
		Text_ItemName->SetText(FText::FromString(TargetName));
		Overlay->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
		return;
	}

	APickupItem* Item = Char->GetPickupItemUnderCrosshair();

	if (!Item || !Item->ItemDefinition)
	{
		CurrentItem = nullptr;
		Overlay->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	if (Item != CurrentItem.Get())
	{
		CurrentItem = Item;
		UBackpackItemDefinition* Def = Item->ItemDefinition.GetDefaultObject();

		FString Action = NSLOCTEXT("PUBG", "Pickup_Pickup", "拾取").ToString();
		switch (Def->ItemType)
		{
		case EItemType::Weapon:
		case EItemType::MeleeWeapon:
		case EItemType::Throwable:
		case EItemType::Equipment:
			Action = NSLOCTEXT("PUBG", "Pickup_Equip", "装备").ToString();
			break;
		case EItemType::Attachment:
			if (AGlobalPlayerState* PS = Char->GetPlayerState<AGlobalPlayerState>())
			{
				if (UBackpackManagerComponent* Manager = PS->FindComponentByClass<UBackpackManagerComponent>())
				{
					if (Manager->CanAutoEquipAttachment(Def))
					{
						Action = NSLOCTEXT("PUBG", "Pickup_Equip", "装备").ToString();
					}
				}
			}
			break;
		default:
			break;
		}

		Text_Action->SetText(FText::FromString(Action));
		Text_ItemName->SetText(Def->ItemName);
	}

	Overlay->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}
