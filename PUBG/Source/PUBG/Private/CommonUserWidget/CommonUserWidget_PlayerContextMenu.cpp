// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_PlayerContextMenu.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "PlayerController/GlobalPlayerController.h"

void UCommonUserWidget_PlayerContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (!bHandlersBound)
	{
		bHandlersBound = true;
		Button_TransferLeader->OnClicked().AddUObject(this, &UCommonUserWidget_PlayerContextMenu::HandleTransferLeaderClicked);
		Button_Kick->OnClicked().AddUObject(this, &UCommonUserWidget_PlayerContextMenu::HandleKickClicked);
		Button_Cancel->OnClicked().AddUObject(this, &UCommonUserWidget_PlayerContextMenu::HandleCancelClicked);
	}
	Button_TransferLeader->SetButtonLabel(NSLOCTEXT("PUBG", "CM_Transfer", "转让队长"));
	Button_Kick->SetButtonLabel(NSLOCTEXT("PUBG", "CM_Kick", "踢出队伍"));
	Button_Cancel->SetButtonLabel(NSLOCTEXT("PUBG", "CM_Cancel", "取消"));
}

void UCommonUserWidget_PlayerContextMenu::SetTargetPlayer(const FString& PlayerName, int32 PlayerId, bool bIsLeader)
{
	TargetPlayerName = PlayerName;
	TargetPlayerId = PlayerId;
	const ESlateVisibility LeaderVisibility = bIsLeader ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;
	Button_TransferLeader->SetVisibility(LeaderVisibility);
	Button_Kick->SetVisibility(LeaderVisibility);
}

void UCommonUserWidget_PlayerContextMenu::HandleTransferLeaderClicked()
{
	if (AGlobalPlayerController* PC = GetOwningPlayer<AGlobalPlayerController>())
	{
		PC->Server_RequestTransferLeader(TargetPlayerId);
	}
	RemoveFromParent();
}

void UCommonUserWidget_PlayerContextMenu::HandleKickClicked()
{
	if (AGlobalPlayerController* PC = GetOwningPlayer<AGlobalPlayerController>())
	{
		PC->Server_RequestKickPlayer(TargetPlayerId);
	}
	RemoveFromParent();
}

void UCommonUserWidget_PlayerContextMenu::HandleCancelClicked()
{
	RemoveFromParent();
}
