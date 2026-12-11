// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DeathBox.generated.h"

class UStaticMesh;
class UStaticMeshComponent;
class USphereComponent;
class UBackpackItemInstance;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathBoxContentChanged);

UCLASS()
class PUBG_API ADeathBox : public AActor
{
	GENERATED_BODY()

public:
	ADeathBox();

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	void SetBoxMesh(UStaticMesh* InMesh);

	void AddItem(UBackpackItemInstance* Item);

	bool RemoveItem(UBackpackItemInstance* Item);

	const TArray<TObjectPtr<UBackpackItemInstance>>& GetContainedItems() const { return ContainedItems; }

	UPROPERTY(BlueprintAssignable)
	FOnDeathBoxContentChanged OnContentChanged;

protected:
	UFUNCTION()
	void OnRep_BoxMesh();

	UFUNCTION()
	void OnRep_ContainedItems();

	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> BoxMeshComponent;
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<USphereComponent> RangeSphere;
	UPROPERTY(ReplicatedUsing = OnRep_BoxMesh)
	TObjectPtr<UStaticMesh> BoxMesh;
	UPROPERTY(ReplicatedUsing = OnRep_ContainedItems)
	TArray<TObjectPtr<UBackpackItemInstance>> ContainedItems;
};
