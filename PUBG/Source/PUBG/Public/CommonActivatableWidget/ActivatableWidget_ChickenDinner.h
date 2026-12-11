// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_ChickenDinner.generated.h"

UCLASS()
class PUBG_API UActivatableWidget_ChickenDinner : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UActivatableWidget_ChickenDinner(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;

	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	UFUNCTION()
	void ReturnToLobby();

private:
	bool bHandlersBound = false;
};
