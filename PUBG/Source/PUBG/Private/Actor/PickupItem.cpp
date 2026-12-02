// Fill out your copyright notice in the Description page of Project Settings.

#include "Actor/PickupItem.h"

#include "Net/UnrealNetwork.h"
#include "Object/BackpackItemDefinition.h"

APickupItem::APickupItem()
{

	PrimaryActorTick.bCanEverTick = false;

	NetCullDistanceSquared = FMath::Square(5000.f);
	bAlwaysRelevant = false;

	NetUpdateFrequency = 10.f;
	MinNetUpdateFrequency = 2.f;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	StaticMesh->SetCollisionObjectType(ECC_WorldDynamic);
	StaticMesh->SetCollisionResponseToAllChannels(ECR_Block);
	StaticMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	StaticMesh->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ECR_Overlap);
	StaticMesh->SetGenerateOverlapEvents(true);
	StaticMesh->SetIsReplicated(true);
	RootComponent = StaticMesh;

	bReplicates = true;
}

void APickupItem::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		OnRep_ItemDefinition();

		if (StaticMesh)
		{
			StaticMesh->SetSimulatePhysics(true);
		}
	}
}

void APickupItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APickupItem::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APickupItem, Quantity);
	DOREPLIFETIME(APickupItem, ItemDefinition);
	DOREPLIFETIME(APickupItem, SavedAttachments);
	DOREPLIFETIME(APickupItem, SavedAttributes);
}

void APickupItem::OnRep_ItemDefinition()
{
	if (ItemDefinition && StaticMesh)
	{
		UBackpackItemDefinition* Def = ItemDefinition.GetDefaultObject();
		if (Def && Def->WorldMesh && StaticMesh)
		{
			StaticMesh->SetStaticMesh(nullptr);
			StaticMesh->SetStaticMesh(Def->WorldMesh);
		}
	}
}

void APickupItem::InitItemData(TSubclassOf<UBackpackItemDefinition> InDefinition, int32 InQuantity)
{
	ItemDefinition = InDefinition;
	Quantity = InQuantity;

	if (ItemDefinition && StaticMesh)
	{
		UBackpackItemDefinition* Def = ItemDefinition.GetDefaultObject();
		if (Def && Def->WorldMesh)
		{
			StaticMesh->SetStaticMesh(Def->WorldMesh);
		}
	}
}
