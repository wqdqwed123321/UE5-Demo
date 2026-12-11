// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_DeathScreen.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "CommonTextBlock.h"
#include "GameFramework/PlayerController.h"
#include "PlayerController/GlobalPlayerController.h"

TOptional<FUIInputConfig> UActivatableWidget_DeathScreen::GetDesiredInputConfig() const
{

	FUIInputConfig Config(ECommonInputMode::All, EMouseCaptureMode::NoCapture, false);
	return Config;
}

void UActivatableWidget_DeathScreen::NativeOnActivated()
{
	Super::NativeOnActivated();

	if (APlayerController* PC = GetOwningPlayer())
	{
		PC->SetShowMouseCursor(true);
	}
}

void UActivatableWidget_DeathScreen::NativeOnDeactivated()
{

	if (APlayerController* PC = GetOwningPlayer())
	{
		PC->SetShowMouseCursor(false);
	}

	Super::NativeOnDeactivated();
}

void UActivatableWidget_DeathScreen::NativeConstruct()
{
	Super::NativeConstruct();

	TextBlock_Title = Cast<UCommonTextBlock>(GetWidgetFromName(TEXT("TextBlock_Title")));
	TextBlock_SubInfo = Cast<UCommonTextBlock>(GetWidgetFromName(TEXT("TextBlock_SubInfo")));
	Button_ReturnLobby = Cast<UCommonButton_General>(GetWidgetFromName(TEXT("Button_ReturnLobby")));
	Button_Spectate = Cast<UCommonButton_General>(GetWidgetFromName(TEXT("Button_Spectate")));

	if (Button_ReturnLobby)
	{
		Button_ReturnLobby->SetButtonLabel(NSLOCTEXT("PUBG.DeathScreen", "ReturnLobby", "返回至大厅"));
	}
	if (Button_Spectate)
	{
		Button_Spectate->SetButtonLabel(NSLOCTEXT("PUBG.DeathScreen", "Spectate", "观战"));
		if (AGlobalPlayerController* PC = GetOwningPlayer<AGlobalPlayerController>())
		{
			if (PC->IsZombieMode()) Button_Spectate->SetIsEnabled(false);
		}
	}

	if (!bHandlersBound)
	{
		bHandlersBound = true;
		if (Button_ReturnLobby)
		{
			Button_ReturnLobby->OnClicked().AddUObject(this, &UActivatableWidget_DeathScreen::ReturnToLobby);
		}
		if (Button_Spectate)
		{
			Button_Spectate->OnClicked().AddUObject(this, &UActivatableWidget_DeathScreen::HandleSpectate);
		}
	}
}

void UActivatableWidget_DeathScreen::SetupDeathScreen(const FString& PlayerName, bool bTeamAlive)
{
	if (TextBlock_Title)
	{
		TextBlock_Title->SetText(FText::FromString(PlayerName));
	}
	if (TextBlock_SubInfo)
	{
		TextBlock_SubInfo->SetText(bTeamAlive
			? NSLOCTEXT("PUBG.DeathScreen", "TeamAlive", "您的队伍仍存活")
			: NSLOCTEXT("PUBG.DeathScreen", "GoodLuck", "祝下次好运!"));
	}
	if (Button_Spectate)
	{
		Button_Spectate->SetButtonLabel(NSLOCTEXT("PUBG.DeathScreen", "Spectate", "观战"));
		Button_Spectate->SetVisibility(ESlateVisibility::Visible);
		Button_Spectate->SetIsEnabled(true);
	}
}

void UActivatableWidget_DeathScreen::SetupMatchWaiting(int32 AliveTeammates)
{
	bWaitingMode = true;

	if (TextBlock_Title)
	{
		TextBlock_Title->SetText(NSLOCTEXT("PUBG.DeathScreen", "WaitingTitle", "已退出比赛"));
	}
	if (TextBlock_SubInfo)
	{
		TextBlock_SubInfo->SetText(FText::FromString(AliveTeammates > 0
			? FString::Printf(TEXT("还有 %d 名队友在战斗"), AliveTeammates)
			: TEXT("等待比赛结束")));
	}
	if (Button_ReturnLobby)
	{
		Button_ReturnLobby->SetButtonLabel(NSLOCTEXT("PUBG.DeathScreen", "LeaveMatch", "离开比赛"));
	}
	if (Button_Spectate)
	{
		Button_Spectate->SetButtonLabel(NSLOCTEXT("PUBG.DeathScreen", "SpectateTeammate", "观战队友"));
		Button_Spectate->SetVisibility(AliveTeammates > 0 ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UActivatableWidget_DeathScreen::ReturnToLobby()
{
	AGlobalPlayerController* PC = GetOwningPlayerController();
	if (!PC) return;

	if (Button_ReturnLobby) Button_ReturnLobby->SetIsEnabled(false);
	if (Button_Spectate) Button_Spectate->SetIsEnabled(false);

	if (bWaitingMode)
	{
		PC->Server_RequestLeaveMatchWait();
		return;
	}

	PC->Server_RequestReturnToLobby();
}

void UActivatableWidget_DeathScreen::HandleSpectate()
{
	AGlobalPlayerController* PC = GetOwningPlayerController();
	if (!PC || PC->IsZombieMode()) return;

	if (Button_Spectate) Button_Spectate->SetIsEnabled(false);
	PC->RequestSpectate();
	DeactivateWidget();
}
