// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "CommonButton_General.generated.h"

class UTextBlock;

UCLASS()
class PUBG_API UCommonButton_General : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void SetButtonLabel(const FText& InText);

	UFUNCTION(BlueprintCallable)
	void SetButtonLabelColor(const FLinearColor& InColor);

protected:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TextBlock_Label;
};
