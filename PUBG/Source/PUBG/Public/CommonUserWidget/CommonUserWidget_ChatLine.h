// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CommonUserWidget_ChatLine.generated.h"

class UCommonTextBlock;

UCLASS()
class PUBG_API UCommonUserWidget_ChatLine : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	void SetupChatLine(const FText& SenderName, const FText& Message);

	void SetupSystemLine(const FText& Message);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_Sender;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_Message;
};
