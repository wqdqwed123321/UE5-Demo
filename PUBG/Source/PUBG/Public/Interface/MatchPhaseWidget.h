// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "MatchPhaseWidget.generated.h"

UINTERFACE(MinimalAPI)
class UMatchPhaseWidget : public UInterface
{
	GENERATED_BODY()
};

class PUBG_API IMatchPhaseWidget
{
	GENERATED_BODY()

public:

	virtual void SetMatchHUDVisible(bool bVisible) = 0;
};
