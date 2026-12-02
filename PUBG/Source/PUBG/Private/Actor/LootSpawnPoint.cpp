// Fill out your copyright notice in the Description page of Project Settings.

#include "Actor/LootSpawnPoint.h"

#include "Components/BillboardComponent.h"

ALootSpawnPoint::ALootSpawnPoint()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	SetRootComponent(RootScene);

#if WITH_EDITORONLY_DATA
	EditorSprite = CreateDefaultSubobject<UBillboardComponent>(TEXT("EditorSprite"));
	EditorSprite->SetupAttachment(RootScene);
	EditorSprite->SetHiddenInGame(true);
#endif
}
