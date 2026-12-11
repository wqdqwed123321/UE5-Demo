// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PUBGType.h"
#include "BackpackItemInstance.generated.h"

class UBackpackItemDefinition;

UCLASS()
class PUBG_API UBackpackItemInstance : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(Replicated, BlueprintReadOnly)
	TObjectPtr<UBackpackItemDefinition> Definition;
	UFUNCTION(BlueprintCallable, BlueprintPure)
	UBackpackItemInstance* GetItemAttachment(EAttachmentSlot Slot) const;

	UFUNCTION(BlueprintCallable, BlueprintPure)
	float GetItemAttribute(FGameplayTag AttributeTag) const;

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	virtual bool IsSupportedForNetworking() const override { return true; }

	UPROPERTY(Replicated, BlueprintReadOnly)
	TArray<FItemAttachment> ItemAttachments;
	UPROPERTY(Replicated, BlueprintReadOnly)
	TArray<FItemAttribute> ItemAttributes;
	UPROPERTY(Replicated, BlueprintReadOnly)
	TObjectPtr<AActor> OwningContainer;
	UPROPERTY(Replicated, BlueprintReadOnly)
	int32 Quantity = 1;
	UFUNCTION(BlueprintCallable)
	void SetAttribute(FGameplayTag AttributeTag, float Value);

	UFUNCTION(BlueprintCallable)
	void SetItemAttachment(EAttachmentSlot Slot, UBackpackItemInstance* InAttachment);

	UFUNCTION(BlueprintCallable, Category = "Backpack|Prediction")
	void SetPendingPickup(bool bInPending) { bPendingPickup = bInPending; }

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Backpack|Prediction")
	bool bPendingPickup = false;
};
