// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PUBGFastArray.h"
#include "PUBGType.h"
#include "Components/ActorComponent.h"
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"
#include "BackpackManagerComponent.generated.h"

class UBackpackItemDefinition;
class UBackpackItemInstance;
class APickupItem;
class ADeathBox;
class UAbilitySystemComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnterPickupRange, APickupItem*, PickupItemActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLeavePickupRange, APickupItem*, PickupItemActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponAttachmentsChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnNearbyContainerChanged);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PUBG_API UBackpackManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	int32 AddItemToBackpack(UBackpackItemDefinition* ItemDef, int32 Amount);

	bool AddItemToNearbyPickupItems(APickupItem* PickupItemActor);

	void AddNearbyDeathBox(ADeathBox* Box);

	UPROPERTY(ReplicatedUsing = OnRep_BackpackItems)
	FBackpackArrayData BackpackItems;

	bool CanAutoEquipAttachment(UBackpackItemDefinition* AttachDef) const;

	void ConsumeBackpackItem(UBackpackItemInstance* ItemInstance, int32 AmountToConsume);

	bool ConsumeWeaponSlotItem(int32 SlotIndex, int32 Amount);

	UPROPERTY(ReplicatedUsing = OnRep_EquipmentSlots)
	FBackpackArrayData EquipmentSlots;

	UBackpackItemInstance* FindWeaponForAttachment(UBackpackItemDefinition* AttachDef) const;

	TArray<UBackpackItemInstance*> GetBackpackItems() const;

	float GetCurrentWeight() const;

	UBackpackItemInstance* GetEquipmentItem(EEquipmentSlot SlotType) const;

	int32 GetInventoryVersion() const { return InventoryVersion; }

	float GetMaxWeight() const;

	TArray<ADeathBox*> GetNearbyDeathBoxes() const { return NearbyDeathBoxes; }

	TArray<APickupItem*> GetNearbyPickupItems() const { return NearbyPickupItems; }

	UBackpackItemInstance* GetWeaponSlotItem(int32 SlotIndex) const;

	void GiveInitialWeapon(TSubclassOf<UBackpackItemDefinition> WeaponClass);

	void MoveAllItemsToDeathBox(ADeathBox* Box);

	UPROPERTY()
	TArray<TObjectPtr<ADeathBox>> NearbyDeathBoxes;
	UPROPERTY()
	TArray<TObjectPtr<APickupItem>> NearbyPickupItems;

	void NotifyInventoryChanged()
	{
		++InventoryVersion;
		OnInventoryChanged.Broadcast();
	}

	UPROPERTY(BlueprintAssignable)
	FOnEnterPickupRange OnEnterPickupRange;

	void OnFastArrayItemAdded(UBackpackItemInstance* Item);

	void OnFastArrayItemChanged(UBackpackItemInstance* Item);

	void OnFastArrayItemRemoved(UBackpackItemInstance* Item);

	UPROPERTY(BlueprintAssignable)
	FOnInventoryChanged OnInventoryChanged;
	UPROPERTY(BlueprintAssignable)
	FOnLeavePickupRange OnLeavePickupRange;
	UPROPERTY(BlueprintAssignable)
	FOnNearbyContainerChanged OnNearbyContainerChanged;
	UFUNCTION()
	void OnRep_BackpackItems();

	UFUNCTION()
	void OnRep_EquipmentSlots();

	UFUNCTION()
	void OnRep_WeaponSlots();

	UPROPERTY(BlueprintAssignable)
	FOnWeaponAttachmentsChanged OnWeaponAttachmentsChanged;

	void RemoveItemFromNearbyPickupItems(APickupItem* PickupItemActor);

	void RemoveNearbyDeathBox(ADeathBox* Box);

	UFUNCTION(Server, Reliable)
	void Server_DropAttachment(UBackpackItemInstance* WeaponInstance, EAttachmentSlot TargetSlot);

	UFUNCTION(Server, Reliable)
	void Server_DropEquipmentSlot(EEquipmentSlot TargetSlot);

	UFUNCTION(Server, Reliable)
	void Server_DropItem(UBackpackItemInstance* ItemInstance);

	UFUNCTION(Server, Reliable)
	void Server_DropItemQuantity(UBackpackItemInstance* ItemInstance, int32 Quantity);

	UFUNCTION(Server, Reliable)
	void Server_DropWeaponSlot(int32 SlotIndex);

	UFUNCTION(Server, Reliable)
	void Server_EquipAttachmentToWeapon(UBackpackItemInstance* BagAttachment, UBackpackItemInstance* WeaponInstance, EAttachmentSlot TargetSlot);

	UFUNCTION(Server, Reliable)
	void Server_EquipBackpackItemToEquipmentSlot(UBackpackItemInstance* ItemInstance);

	UFUNCTION(Server, Reliable)
	void Server_EquipBackpackItemToWeaponSlot(UBackpackItemInstance* ItemInstance, int32 TargetSlotIndex);

	UFUNCTION(Server, Reliable)
	void Server_EquipGroundAttachmentToWeapon(APickupItem* GroundAttachment, UBackpackItemInstance* WeaponInstance, EAttachmentSlot TargetSlot);

	UFUNCTION(Server, Reliable)
	void Server_EquipGroundEquipmentToSlot(APickupItem* GroundItem, EEquipmentSlot TargetSlot);

	UFUNCTION(Server, Reliable)
	void Server_EquipGroundWeaponToSlot(APickupItem* GroundItem, int32 TargetSlotIndex);

	UFUNCTION(Server, Reliable)
	void Server_PickupFromBox(ADeathBox* Box, UBackpackItemInstance* ItemInstance);

	UFUNCTION(Server, Reliable)
	void Server_PickupItem(APickupItem* ItemToPickup);

	UFUNCTION(Server, Reliable)
	void Server_QuickPickupItem(APickupItem* ItemToPickup);

	UFUNCTION(Server, Reliable)
	void Server_SwapWeaponSlots(int32 IndexA, int32 IndexB);

	UFUNCTION(Server, Reliable)
	void Server_UnequipAttachmentPreferBackpack(UBackpackItemInstance* WeaponInstance, EAttachmentSlot TargetSlot);

	UFUNCTION(Server, Reliable)
	void Server_UnequipAttachmentToBackpack(UBackpackItemInstance* WeaponInstance, EAttachmentSlot TargetSlot);

	UFUNCTION(Server, Reliable)
	void Server_UnequipWeaponSlotToBackpack(int32 SlotIndex);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UBackpackManagerComponent();

	UPROPERTY(ReplicatedUsing = OnRep_WeaponSlots)
	FBackpackArrayData WeaponSlots;

protected:
	void AddGroundItemToBackpack(APickupItem* GroundItem);

	void ApplyBackpackCapacityGE(float InDeltaCapacity);

	void ApplyMaxBackpackCapacityGE(float DeltaCapacity);

	virtual void BeginPlay() override;

	UBackpackItemInstance* CreateWeaponInstance(UBackpackItemDefinition* ItemDef, int32 Quantity);

	int32 FindEmptyWeaponSlotForItem(UBackpackItemDefinition* ItemDef) const;

	UAbilitySystemComponent* GetASC() const;

	float GetBackpackExtraCapacity(UBackpackItemDefinition* ItemDef) const;

	EEquipmentSlot GetEquipmentSlotForItem(UBackpackItemDefinition* ItemDef) const;

	float GetItemUnitWeight(UBackpackItemDefinition* ItemDef) const;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual bool ReplicateSubobjects(UActorChannel* Channel, FOutBunch* Bunch, FReplicationFlags* RepFlags) override;

	void SpawnDropItem(UBackpackItemDefinition* ItemDef, int32 Quantity);

	bool TryAutoEquipGroundAttachment(APickupItem* GroundAttachment);

private:
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag CapacitySetByCallerTag;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<APickupItem> DropItemClass;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> GE_BackpackCapacity_SetByCaller;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> GE_MaxBackpackCapacity_SetByCaller;
	int32 InventoryVersion = 0;
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag MaxCapacitySetByCallerTag;
};
