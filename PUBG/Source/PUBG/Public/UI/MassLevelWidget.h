// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MassLevelWidget.generated.h"

class UTextBlock;

UCLASS()
class PUBG_API UMassLevelWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void RefreshLevelDisplay();

protected:
	UPROPERTY()
	TObjectPtr<UTextBlock> LevelText = nullptr;

	virtual TSharedRef<SWidget> RebuildWidget() override;
};
