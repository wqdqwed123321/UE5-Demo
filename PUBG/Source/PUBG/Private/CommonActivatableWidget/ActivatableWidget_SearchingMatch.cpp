// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_SearchingMatch.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "CommonTextBlock.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"
#include "GameMode/LobbyGameMode.h"
#include "Kismet/GameplayStatics.h"

UActivatableWidget_SearchingMatch::UActivatableWidget_SearchingMatch(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsFocusable = true;
}

void UActivatableWidget_SearchingMatch::NativeConstruct()
{
	Super::NativeConstruct();

	if (!bHandlersBound)
	{
		bHandlersBound = true;
		Button_CancelMatch->OnClicked().AddUObject(this, &UActivatableWidget_SearchingMatch::HandleCancelMatch);

		if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
		{
			Oss->OnPoolMatchCancelled.AddDynamic(this, &UActivatableWidget_SearchingMatch::HandlePoolCancelled);
		}
	}
	Text_Status->SetText(NSLOCTEXT("PUBG", "Search_Matching", "正在匹配…"));
	Button_CancelMatch->SetButtonLabel(NSLOCTEXT("PUBG", "Search_Cancel", "取消匹配"));
}

void UActivatableWidget_SearchingMatch::NativeOnActivated()
{
	Super::NativeOnActivated();

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		UISub->SetMatchHUDVisible(false);
	}

	SearchElapsed = 0.0f;
	Text_Status->SetText(NSLOCTEXT("PUBG", "Search_Matching", "正在匹配…"));
}

void UActivatableWidget_SearchingMatch::NativeOnDeactivated()
{
	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		UISub->SetMatchHUDVisible(true);
	}

	Super::NativeOnDeactivated();
}

void UActivatableWidget_SearchingMatch::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	SearchElapsed += InDeltaTime;
	const int32 TotalSeconds = FMath::FloorToInt(SearchElapsed);
	const int32 Minutes = TotalSeconds / 60;
	const int32 Seconds = TotalSeconds % 60;
	Text_Status->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds)));
}

FReply UActivatableWidget_SearchingMatch::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UActivatableWidget_SearchingMatch::HandlePoolCancelled()
{
	DeactivateWidget();
}

void UActivatableWidget_SearchingMatch::HandleCancelMatch()
{
	UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>();

	if (SessionSub && SessionSub->IsQuickStartPending())
	{
		SessionSub->CancelQuickStart();
		DeactivateWidget();
		return;
	}

	if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
	{
		if (Oss->IsWaitingInMatchPool())
		{
			Oss->LeaveMatchPool();
			DeactivateWidget();
			return;
		}
	}

	if (ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr)
	{
		if (LobbyMode->IsMatchPool())
		{
			LobbyMode->StopMatchmaking();
			DeactivateWidget();
			return;
		}
	}

	DeactivateWidget();
}
