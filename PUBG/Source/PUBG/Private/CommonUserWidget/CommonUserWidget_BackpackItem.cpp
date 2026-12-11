// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_BackpackItem.h"

#include "Actor/PickupItem.h"
#include "Actor/DeathBox.h"
#include "ActorComponent/BackpackManagerComponent.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "CommonActivatableWidget/ActivatableWidget_AmmoDrop.h"
#include "CommonActivatableWidget/ActivatableWidget_WeaponTooltip.h"
#include "Components/Border.h"
#include "Components/HorizontalBox.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "DragDropOperation/BackpackDragDropOperation.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "Object/BackpackItemDefinition.h"
#include "Object/BackpackItemFragment_Attachment.h"
#include "Object/BackpackItemFragment_Stackable.h"
#include "Object/BackpackItemInstance.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PlayerState/GlobalPlayerState.h"
#include "PUBGGameplayTag.h"
#include "UserWidget/UserWidget_DragVisual.h"

UCommonUserWidget_BackpackItem::UCommonUserWidget_BackpackItem()
{
	SetIsFocusable(false);
}

void UCommonUserWidget_BackpackItem::RefreshItemUI()
{
	if (!CachedListItemObject) return;

	int32 CurrentQuantity = 0;
	UBackpackItemDefinition* CurrentDef = nullptr;

	if (UBackpackItemInstance* ItemInstance = Cast<UBackpackItemInstance>(CachedListItemObject))
	{
		CurrentQuantity = ItemInstance->Quantity;
		CurrentDef = ItemInstance->Definition;
	}
	else if (APickupItem* PickupActor = Cast<APickupItem>(CachedListItemObject))
	{
		if (IsValid(PickupActor))
		{
			CurrentQuantity = PickupActor->Quantity;
			CurrentDef = PickupActor->ItemDefinition ? PickupActor->ItemDefinition.GetDefaultObject() : nullptr;
		}
	}

	if (TextBlock_Number && CurrentDef)
	{
		UBackpackItemFragment* StackFrag = UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentDef->GetClass(), UBackpackItemFragment_Stackable::StaticClass());
		if (StackFrag != nullptr)
		{
			TextBlock_Number->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
			const bool bUnlimitedAmmo = CurrentDef->ItemType == EItemType::Ammo
				&& GetWorld() && GetWorld()->GetMapName().Contains(TEXT("Test"));
			TextBlock_Number->SetText(bUnlimitedAmmo ? FText::FromString(TEXT("∞")) : FText::AsNumber(CurrentQuantity));
		}
		else
		{
			TextBlock_Number->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

void UCommonUserWidget_BackpackItem::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	CachedListItemObject = ListItemObject;

	if (Image_Picture) Image_Picture->SetBrushFromTexture(nullptr);
	if (TextBlock_Name) TextBlock_Name->SetText(FText::GetEmpty());
	if (TextBlock_Number) TextBlock_Number->SetVisibility(ESlateVisibility::Collapsed);
	SetToolTip(nullptr);

	if (!ListItemObject) return;

	UTexture2D* FinalIcon = nullptr;
	UBackpackItemDefinition* FinalDef = nullptr;
	FText FinalName;
	bool bIsValidItem = false;

	if (UBackpackItemInstance* ItemInstance = Cast<UBackpackItemInstance>(ListItemObject))
	{
		if (ItemInstance->Definition)
		{
			FinalDef = ItemInstance->Definition;
			FinalIcon = FinalDef->Icon;
			FinalName = FinalDef->ItemName;
			bIsValidItem = true;
		}
	}
	else if (APickupItem* PickupActor = Cast<APickupItem>(ListItemObject))
	{
		if (IsValid(PickupActor) && PickupActor->ItemDefinition)
		{
			FinalDef = PickupActor->ItemDefinition.GetDefaultObject();
			if (FinalDef)
			{
				FinalIcon = FinalDef->Icon;
				FinalName = FinalDef->ItemName;
				bIsValidItem = true;
			}
		}
	}

	if (bIsValidItem)
	{
		if (Image_Picture && FinalIcon)
		{
			Image_Picture->SetBrushFromTexture(FinalIcon);
		}

		if (TextBlock_Name)
		{
			TextBlock_Name->SetText(FinalName);
		}

		RefreshItemUI();
	}

	if (ActiveTooltip)
	{
		if (bIsValidItem && FinalDef)
		{
			UBackpackItemInstance* TooltipItem = Cast<UBackpackItemInstance>(ListItemObject);
			if (!TooltipItem)
			{
				TooltipItem = NewObject<UBackpackItemInstance>(this);
				TooltipItem->Definition = FinalDef;
				TooltipItem->Quantity = 1;
			}
			ActiveTooltip->SetupTooltip(TooltipItem);
			SetToolTip(ActiveTooltip);
		}
	}
}

UBackpackManagerComponent* UCommonUserWidget_BackpackItem::GetBackpackComp() const
{
	if (APlayerController* PC = GetOwningPlayer())
	{

		AGlobalPlayerState* PS = nullptr;
		if (const AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(PC))
		{
			PS = GPC->GetViewedPlayerState();
		}
		else
		{
			PS = PC->GetPlayerState<AGlobalPlayerState>();
		}
		if (PS)
		{
			return PS->FindComponentByClass<UBackpackManagerComponent>();
		}
	}
	return nullptr;
}

void UCommonUserWidget_BackpackItem::OpenAmmoDropDialog(UBackpackItemInstance* ItemInstance)
{
	if (AmmoDropDialogClass.IsNull()) return;
	if (UActivatableWidget_AmmoDrop::GetActiveDialog()) return;

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub) return;

	UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Modal, AmmoDropDialogClass,
		[ItemInstance](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget)
		{
			if (State == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				if (UActivatableWidget_AmmoDrop* Dialog = Cast<UActivatableWidget_AmmoDrop>(Widget))
				{
					Dialog->SetupDropItem(ItemInstance);
				}
			}
		});
}

FReply UCommonUserWidget_BackpackItem::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{

	if (const AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(GetOwningPlayer()))
	{
		if (GPC->IsSpectating()) return FReply::Handled();
	}
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		if (InMouseEvent.IsControlDown())
		{
			if (UBackpackItemInstance* ItemInstance = Cast<UBackpackItemInstance>(CachedListItemObject))
			{
				if (!ItemInstance->OwningContainer && ItemInstance->Definition && ItemInstance->Quantity > 1
					&& UBackpackItemDefinition::FindBackpackItemFragmentByClass(ItemInstance->Definition->GetClass(), UBackpackItemFragment_Stackable::StaticClass()))
				{
					OpenAmmoDropDialog(ItemInstance);
				}
			}
			return FReply::Handled().ReleaseMouseCapture();
		}

		UBackpackManagerComponent* Comp = GetBackpackComp();
		if (Comp && CachedListItemObject)
		{
			if (APickupItem* PickupActor = Cast<APickupItem>(CachedListItemObject))
			{
				if (IsValid(PickupActor))
				{
					Comp->Server_QuickPickupItem(PickupActor);
				}
			}
			else if (UBackpackItemInstance* ItemInstance = Cast<UBackpackItemInstance>(CachedListItemObject))
			{
				if (ItemInstance->OwningContainer)
				{
					if (ADeathBox* Box = Cast<ADeathBox>(ItemInstance->OwningContainer))
					{
						Comp->Server_PickupFromBox(Box, ItemInstance);
					}
				}
				else if (ItemInstance->Definition)
				{
					switch (ItemInstance->Definition->ItemType)
					{
					case EItemType::MeleeWeapon:
						Comp->Server_EquipBackpackItemToWeaponSlot(ItemInstance, 3);
						break;
					case EItemType::Throwable:
						Comp->Server_EquipBackpackItemToWeaponSlot(ItemInstance, 4);
						break;
					case EItemType::Equipment:
						Comp->Server_EquipBackpackItemToEquipmentSlot(ItemInstance);
						break;
					case EItemType::Attachment:
						{
							UBackpackItemFragment_Attachment* AttachFrag = Cast<UBackpackItemFragment_Attachment>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(ItemInstance->Definition->GetClass(), UBackpackItemFragment_Attachment::StaticClass()));
							if (AttachFrag)
							{
								if (UBackpackItemInstance* Weapon = Comp->FindWeaponForAttachment(ItemInstance->Definition))
								{
									Comp->Server_EquipAttachmentToWeapon(ItemInstance, Weapon, AttachFrag->TargetSlot);
								}
							}
							break;
						}
					default:
						break;
					}
				}
			}
		}
		UWidgetBlueprintLibrary::SetFocusToGameViewport();
		return FReply::Handled().ReleaseMouseCapture();
	}
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		return FReply::Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply UCommonUserWidget_BackpackItem::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Tab)
	{
		if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
		{
			if (UBaseCommonActivatableWidget* TopWidget = UISub->GetTopWidgetInStack(PUBGGameplayTag::PUBG_UI_Stack_Menu))
			{
				TopWidget->DeactivateWidget();
				return FReply::Handled().ReleaseMouseCapture();
			}
		}
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UCommonUserWidget_BackpackItem::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	if (HorizontalBox_Image)
	{
		HorizontalBox_Image->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	if (Border_Item)
	{
		Border_Item->SetBrushColor(FLinearColor(0.33f, 0.33f, 0.33f, 1.f));
	}
}

void UCommonUserWidget_BackpackItem::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	if (HorizontalBox_Image)
	{
		HorizontalBox_Image->SetVisibility(ESlateVisibility::Collapsed);
	}

	if (Border_Item)
	{
		Border_Item->SetBrushColor(FLinearColor(0.33f, 0.33f, 0.33f, 0.3f));
	}
}

void UCommonUserWidget_BackpackItem::NativeOnDragDetected(const FGeometry& InGeometry,
	const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	if (!CachedListItemObject) return;

	UBackpackDragDropOperation* DragOp = NewObject<UBackpackDragDropOperation>(this);
	DragOp->Payload = CachedListItemObject;

	UBackpackItemInstance* ItemInstanceForDrag = nullptr;

	if (APickupItem* PickupActor = Cast<APickupItem>(CachedListItemObject))
	{
		DragOp->DragSource = EBackpackDragSource::Ground;
		if (PickupActor->ItemDefinition)
		{
			ItemInstanceForDrag = NewObject<UBackpackItemInstance>(this);
			ItemInstanceForDrag->Definition = PickupActor->ItemDefinition.GetDefaultObject();
		}
	}
	else if (UBackpackItemInstance* ItemInstance = Cast<UBackpackItemInstance>(CachedListItemObject))
	{
		DragOp->DragSource = ItemInstance->OwningContainer ? EBackpackDragSource::Ground : EBackpackDragSource::Backpack;
		ItemInstanceForDrag = ItemInstance;
	}

	if (ItemInstanceForDrag && DragVisualClass)
	{
		UUserWidget_DragVisual* DragWidget = CreateWidget<UUserWidget_DragVisual>(GetOwningPlayer(), DragVisualClass);
		if (DragWidget)
		{
			DragWidget->SetupEquipmentSlot(ItemInstanceForDrag);
			DragOp->DefaultDragVisual = DragWidget;
			DragOp->Pivot = EDragPivot::CenterCenter;
		}
	}

	OutOperation = DragOp;
}

void UCommonUserWidget_BackpackItem::NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent,
	UDragDropOperation* InOperation)
{
	Super::NativeOnDragCancelled(InDragDropEvent, InOperation);

	UWidgetBlueprintLibrary::SetFocusToGameViewport();
}

void UCommonUserWidget_BackpackItem::NativeConstruct()
{
	Super::NativeConstruct();

	if (TooltipClass)
	{
		ActiveTooltip = CreateWidget<UActivatableWidget_WeaponTooltip>(GetOwningPlayer(), TooltipClass);
		if (ActiveTooltip)
		{
			ActiveTooltip->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
	}
}
