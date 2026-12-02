// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CommonUserWidget_PlayerCard.generated.h"

class UCommonTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnPlayerCardClicked, const FString&, PlayerName, int32, PlayerId, bool, bIsSelf);

UCLASS()
class PUBG_API UCommonUserWidget_PlayerCard : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	void SetupPlayerCard(int32 InIndex, const FString& PlayerName, bool bReady, bool bHost, int32 InPlayerId, bool bInIsSelf, bool bInGame = false);

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UPROPERTY(BlueprintAssignable)
	FOnPlayerCardClicked OnPlayerCardClicked;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_Index;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_PlayerName;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_Status;

	FString CachedPlayerName;

	int32 CachedPlayerId = 0;
	bool bCachedIsSelf = false;
};
