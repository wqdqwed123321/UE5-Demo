// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_PlayerCard.h"

#include "CommonTextBlock.h"

void UCommonUserWidget_PlayerCard::SetupPlayerCard(int32 InIndex, const FString& PlayerName, bool bReady, bool bHost, int32 InPlayerId, bool bInIsSelf, bool bInGame)
{
	SetVisibility(ESlateVisibility::Visible);

	CachedPlayerName = PlayerName;
	CachedPlayerId = InPlayerId;
	bCachedIsSelf = bInIsSelf;
	Text_Index->SetText(FText::AsNumber(InIndex));
	Text_PlayerName->SetText(FText::FromString(PlayerName));

	if (bInGame)
	{
		FText StatusText = NSLOCTEXT("PUBG", "PC_InGame", "游戏中");
		if (bHost)
		{
			StatusText = FText::Format(NSLOCTEXT("PUBG", "PC_LeaderFormat", "{0}{1}"),
				NSLOCTEXT("PUBG", "PC_Leader", "[队长] "), StatusText);
		}
		Text_Status->SetText(StatusText);
		Text_Status->SetColorAndOpacity(FLinearColor(0.95f, 0.7f, 0.2f));
		return;
	}

	const bool bShowReady = bReady || bHost;
	FText StatusText = bShowReady
		? NSLOCTEXT("PUBG", "PC_Ready", "已准备")
		: NSLOCTEXT("PUBG", "PC_NotReady", "未准备");
	if (bHost)
	{
		StatusText = FText::Format(NSLOCTEXT("PUBG", "PC_LeaderFormat", "{0}{1}"),
			NSLOCTEXT("PUBG", "PC_Leader", "[队长] "), StatusText);
	}
	Text_Status->SetText(StatusText);
	Text_Status->SetColorAndOpacity(bShowReady ? FLinearColor(0.3f, 0.9f, 0.3f) : FLinearColor(0.8f, 0.8f, 0.8f));
}

FReply UCommonUserWidget_PlayerCard::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		OnPlayerCardClicked.Broadcast(CachedPlayerName, CachedPlayerId, bCachedIsSelf);
		return FReply::Handled();
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}
