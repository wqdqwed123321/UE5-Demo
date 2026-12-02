// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_DeathScreen.generated.h"

class UCommonTextBlock;
class UCommonButton_General;

UCLASS()
class PUBG_API UActivatableWidget_DeathScreen : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:

	void SetupDeathScreen(const FString& PlayerName, bool bTeamAlive);

	void SetupMatchWaiting(int32 AliveTeammates);

	void ReturnToLobby();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

private:
	void HandleSpectate();

private:

	UPROPERTY(Transient)
	TObjectPtr<UCommonTextBlock> TextBlock_Title;

	UPROPERTY(Transient)
	TObjectPtr<UCommonTextBlock> TextBlock_SubInfo;

	UPROPERTY(Transient)
	TObjectPtr<UCommonButton_General> Button_ReturnLobby;

	UPROPERTY(Transient)
	TObjectPtr<UCommonButton_General> Button_Spectate;

	bool bHandlersBound = false;
	bool bWaitingMode = false;
};
