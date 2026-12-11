// Fill out your copyright notice in the Description page of Project Settings.

#include "GameMode/PUBGGameHUD.h"

#include "GameFramework/PlayerController.h"
#include "UI/MassLevelWidget.h"

void APUBGGameHUD::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PlayerController = GetOwningPlayerController();
	if (!PlayerController) return;

	LevelWidget = CreateWidget<UMassLevelWidget>(PlayerController, UMassLevelWidget::StaticClass());
	if (LevelWidget)
	{
		LevelWidget->AddToViewport(100);
	}
}

void APUBGGameHUD::DrawHUD()
{
	Super::DrawHUD();

	if (LevelWidget)
	{
		LevelWidget->RefreshLevelDisplay();
	}
}
