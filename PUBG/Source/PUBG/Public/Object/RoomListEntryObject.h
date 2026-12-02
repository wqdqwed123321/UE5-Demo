// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "RoomListEntryObject.generated.h"

UCLASS(BlueprintType)
class PUBG_API URoomListEntryObject : public UObject
{
	GENERATED_BODY()

public:
	void Setup(const FText& InTitle, int32 InCurrentPlayers, int32 InMaxPlayers)
	{
		RoomTitle = InTitle;
		CurrentPlayers = InCurrentPlayers;
		MaxPlayers = InMaxPlayers;
	}

	int32 SessionIndex = INDEX_NONE;

	UPROPERTY(BlueprintReadOnly)
	FText RoomTitle;

	UPROPERTY(BlueprintReadOnly)
	int32 CurrentPlayers = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 MaxPlayers = 5;
};
