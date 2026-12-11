// Fill out your copyright notice in the Description page of Project Settings.

#include "Actor/DeathBox.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"
#include "Object/BackpackItemInstance.h"

ADeathBox::ADeathBox()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	bAlwaysRelevant = true;
	bReplicateUsingRegisteredSubObjectList = true;

	BoxMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoxMeshComponent"));
	SetRootComponent(BoxMeshComponent);
	BoxMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	RangeSphere = CreateDefaultSubobject<USphereComponent>(TEXT("RangeSphere"));
	RangeSphere->SetupAttachment(BoxMeshComponent);
	RangeSphere->InitSphereRadius(150.f);
	RangeSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	RangeSphere->SetCollisionObjectType(ECC_WorldDynamic);
	RangeSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	RangeSphere->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);
	RangeSphere->SetGenerateOverlapEvents(true);
}

void ADeathBox::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADeathBox, BoxMesh);
	DOREPLIFETIME(ADeathBox, ContainedItems);
}

void ADeathBox::SetBoxMesh(UStaticMesh* InMesh)
{
	BoxMesh = InMesh;
	OnRep_BoxMesh();
}

void ADeathBox::OnRep_BoxMesh()
{
	if (BoxMeshComponent && BoxMesh)
	{
		BoxMeshComponent->SetStaticMesh(BoxMesh);
	}
}

void ADeathBox::AddItem(UBackpackItemInstance* Item)
{
	if (!HasAuthority() || !Item) return;

	Item->OwningContainer = this;
	Item->Rename(nullptr, this);
	ContainedItems.Add(Item);
	AddReplicatedSubObject(Item);
	for (const FItemAttachment& Attach : Item->ItemAttachments)
	{
		if (Attach.ItemInstance) AddReplicatedSubObject(Attach.ItemInstance);
	}

	OnRep_ContainedItems();
}

bool ADeathBox::RemoveItem(UBackpackItemInstance* Item)
{
	if (!HasAuthority() || !Item) return false;
	if (!ContainedItems.Remove(Item)) return false;

	Item->OwningContainer = nullptr;
	RemoveReplicatedSubObject(Item);
	for (const FItemAttachment& Attach : Item->ItemAttachments)
	{
		if (Attach.ItemInstance) RemoveReplicatedSubObject(Attach.ItemInstance);
	}

	OnRep_ContainedItems();
	return true;
}

void ADeathBox::OnRep_ContainedItems()
{
	OnContentChanged.Broadcast();
}
