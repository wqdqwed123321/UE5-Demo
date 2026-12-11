// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PUBGGameHUD.generated.h"

class UMassLevelWidget;

UCLASS()
class PUBG_API APUBGGameHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	virtual void DrawHUD() override;

protected:
	UPROPERTY()
	TObjectPtr<UMassLevelWidget> LevelWidget = nullptr;
};
