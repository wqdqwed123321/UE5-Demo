// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CommonUserWidget_PlayerContextMenu.generated.h"

class UCommonButton_General;

UCLASS()
class PUBG_API UCommonUserWidget_PlayerContextMenu : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	void SetTargetPlayer(const FString& PlayerName, int32 PlayerId, bool bIsLeader);

protected:
	UFUNCTION()
	void HandleTransferLeaderClicked();

	UFUNCTION()
	void HandleKickClicked();

	UFUNCTION()
	void HandleCancelClicked();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_TransferLeader;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_Kick;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_Cancel;

	FString TargetPlayerName;

	int32 TargetPlayerId = 0;

	bool bHandlersBound = false;
};
