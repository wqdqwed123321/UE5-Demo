// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_MainLobby.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "CommonTextBlock.h"
#include "CommonActivatableWidget/ActivatableWidget_Chat.h"
#include "Components/EditableTextBox.h"
#include "Components/ListView.h"
#include "Components/Slider.h"
#include "Components/WidgetSwitcher.h"
#include "Engine/AssetManager.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Object/RoomListEntryObject.h"
#include "GameMode/LobbyGameMode.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PUBGGameplayTag.h"
#include "GameFramework/PlayerState.h"

UActivatableWidget_MainLobby::UActivatableWidget_MainLobby(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsFocusable = true;
	JoinConfirmDialogClass = TSoftClassPtr<UBaseCommonActivatableWidget>(FSoftObjectPath(TEXT("/Game/PUBG/Blueprint/UI/WBP_ActivatableWidget_ConfirmDialog.WBP_ActivatableWidget_ConfirmDialog_C")));
}

FReply UActivatableWidget_MainLobby::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Enter)
	{
		DeactivateWidget();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UActivatableWidget_MainLobby::NativeConstruct()
{
	Super::NativeConstruct();

	if (!WaitingRoomClass.IsNull())
	{
		UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(WaitingRoomClass.ToSoftObjectPath());
	}

	if (!JoinConfirmDialogClass.IsNull())
	{
		UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(JoinConfirmDialogClass.ToSoftObjectPath());
	}

	if (!bHandlersBound)
	{
		bHandlersBound = true;
		Button_QuickStart->OnClicked().AddUObject(this, &UActivatableWidget_MainLobby::HandleQuickStart);
		if (Button_Play)
		{
			Button_Play->OnClicked().AddUObject(this, &UActivatableWidget_MainLobby::HandlePlay);
		}
		Button_RoomList->OnClicked().AddUObject(this, &UActivatableWidget_MainLobby::HandleShowRoomList);
		Button_CreateRoom->OnClicked().AddUObject(this, &UActivatableWidget_MainLobby::HandleShowCreateRoom);
		Button_RefreshRooms->OnClicked().AddUObject(this, &UActivatableWidget_MainLobby::HandleRefreshRooms);
		Button_ConfirmCreate->OnClicked().AddUObject(this, &UActivatableWidget_MainLobby::HandleConfirmCreate);
		Slider_MaxPlayers->OnValueChanged.AddDynamic(this, &UActivatableWidget_MainLobby::HandleMaxPlayersChanged);

		ListView_Rooms->OnItemClicked().AddUObject(this, &UActivatableWidget_MainLobby::HandleRoomItemClicked);

		if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
		{
			Oss->OnCreateSessionComplete.AddDynamic(this, &UActivatableWidget_MainLobby::HandleCreateSessionComplete);
			Oss->OnFindSessionsComplete.AddDynamic(this, &UActivatableWidget_MainLobby::HandleFindSessionsComplete);
			Oss->OnJoinSessionComplete.AddDynamic(this, &UActivatableWidget_MainLobby::HandleJoinSessionComplete);
		}
	}

	Button_QuickStart->SetButtonLabel(NSLOCTEXT("PUBG", "Lobby_QuickStart", "快速开始"));
	if (Button_Play) Button_Play->SetButtonLabel(NSLOCTEXT("PUBG", "Lobby_Play", "丧尸模式"));
	Button_RoomList->SetButtonLabel(NSLOCTEXT("PUBG", "Lobby_RoomList", "组队列表"));
	Button_CreateRoom->SetButtonLabel(NSLOCTEXT("PUBG", "Lobby_CreateRoom", "创建队伍"));
	Button_RefreshRooms->SetButtonLabel(NSLOCTEXT("PUBG", "Lobby_Refresh", "刷新"));
	Button_ConfirmCreate->SetButtonLabel(NSLOCTEXT("PUBG", "Lobby_ConfirmCreate", "确认创建"));
	Text_CreateTitle->SetText(NSLOCTEXT("PUBG", "Lobby_CreateRoom", "创建队伍"));
	Text_RoomNameLabel->SetText(NSLOCTEXT("PUBG", "Lobby_RoomNameLabel", "队伍名称"));
	Text_MaxPlayersLabel->SetText(NSLOCTEXT("PUBG", "Lobby_MaxPlayersLabel", "最大人数"));

	Slider_MaxPlayers->SetMinValue(1.f);
	Slider_MaxPlayers->SetMaxValue(3.f);
	Slider_MaxPlayers->SetStepSize(1.f);
	Slider_MaxPlayers->SetValue(3.f);
	Text_MaxPlayersValue->SetText(FText::AsNumber(3));
}

void UActivatableWidget_MainLobby::HandlePlay()
{
	if (Button_Play) Button_Play->SetIsEnabled(false);
	UGameplayStatics::SetGamePaused(this, false);
	ClearChatHistory();
	UE_LOG(LogTemp, Log, TEXT("PUBGLobby: zombie mode requested, opening /Game/PUBG/Level/Test"));
	UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/PUBG/Level/Test")), true,
		TEXT("game=/Game/PUBG/Blueprint/BP_PlayGameMode"));
}

void UActivatableWidget_MainLobby::HandleQuickStart()
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (World->GetNetMode() == NM_Client)
	{
		return;
	}

	if (ALobbyGameMode* LobbyMode = World->GetAuthGameMode<ALobbyGameMode>())
	{
		if (LobbyMode->IsMatchPool())
		{
			return;
		}

		if (LobbyMode->GetTotalPlayerCount() > 1)
		{
			if (LobbyMode->CanStartMatch())
			{
				if (AGlobalPlayerController* PC = GetOwningPlayerController())
				{
					PC->Client_MatchmakingStarted(0.f);
				}
				LobbyMode->StartMatchmaking();
			}
			return;
		}
	}

	ClearChatHistory();

	UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>();
	if (SessionSub)
	{
		SessionSub->SetPendingQuickStart(true);
		SessionSub->ConsumeQuickStartSearchCancel();
	}

	if (AGlobalPlayerController* PC = GetOwningPlayerController())
	{
		PC->Client_MatchmakingStarted(0.f);
	}

	if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
	{
		bQuickStartPending = true;
		Oss->FindGameSessions(true);
		return;
	}

	bQuickStartPending = false;
	if (ALobbyGameMode* LobbyMode = World->GetAuthGameMode<ALobbyGameMode>())
	{
		LobbyMode->StartMatchmaking();
	}
}

void UActivatableWidget_MainLobby::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(AutoRefreshTimerHandle);
	}
	Super::NativeDestruct();
}

void UActivatableWidget_MainLobby::HandleShowRoomList()
{
	Switcher_Pages->SetActiveWidgetIndex(0);
	HandleRefreshRooms();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(AutoRefreshTimerHandle);
		World->GetTimerManager().SetTimer(AutoRefreshTimerHandle, this, &UActivatableWidget_MainLobby::HandleRefreshRooms, 3.0f, true, 3.0f);
	}
}

void UActivatableWidget_MainLobby::HandleShowCreateRoom()
{
	Switcher_Pages->SetActiveWidgetIndex(1);
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(AutoRefreshTimerHandle);
	}
}

void UActivatableWidget_MainLobby::HandleRefreshRooms()
{

	bQuickStartPending = false;

	if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
	{
		Oss->FindGameSessions(true);
	}
}

void UActivatableWidget_MainLobby::HandleConfirmCreate()
{
	ClearChatHistory();

	FText RoomName = EditableText_RoomName->GetText();
	if (RoomName.IsEmptyOrWhitespace())
	{
		const FString PlayerName = GetOwningPlayerState() ? GetOwningPlayerState()->GetPlayerName() : TEXT("Player");
		RoomName = FText::Format(NSLOCTEXT("PUBG", "Lobby_DefaultRoomName", "{0}的队伍"), FText::FromString(PlayerName));
	}
	const int32 MaxPlayers = FMath::RoundToInt(Slider_MaxPlayers->GetValue());
	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		SessionSub->SetRoomTitle(RoomName);
		SessionSub->SetRoomMaxPlayers(MaxPlayers);
	}
	CreateOwnRoom(MaxPlayers);
}

void UActivatableWidget_MainLobby::HandleMaxPlayersChanged(float Value)
{
	Text_MaxPlayersValue->SetText(FText::AsNumber(FMath::RoundToInt(Value)));
}

void UActivatableWidget_MainLobby::OpenWaitingRoom()
{
	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub || WaitingRoomClass.IsNull()) return;

	UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Menu, WaitingRoomClass,
		[](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget){});
}

void UActivatableWidget_MainLobby::ClearChatHistory()
{

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_Chat* Chat = UISub->GetEmbeddedWidget<UActivatableWidget_Chat>())
		{
			Chat->ClearChatLines();
		}
	}
}

void UActivatableWidget_MainLobby::CreateOwnRoom(int32 MaxPlayers, bool bShowWaitingRoom)
{

	if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
	{
		if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
		{
			SessionSub->SetPendingWaitingRoom(bShowWaitingRoom);
			SessionSub->SetRoomMaxPlayers(MaxPlayers);
		}
		Oss->CreateGameSession(TEXT("/Game/PUBG/Level/L_Lobby"), MaxPlayers, true, false);
		return;
	}
	if (bShowWaitingRoom)
	{
		OpenWaitingRoom();
	}
}

void UActivatableWidget_MainLobby::CreateLobbyPool()
{

	if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
	{
		Oss->CreateGameSession(TEXT("/Game/PUBG/Level/L_Lobby"), 31, true, true);
		return;
	}
	if (ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr)
	{
		LobbyMode->StartMatchmaking();
	}
}

void UActivatableWidget_MainLobby::JoinRoomByIndex(int32 SessionIndex, const FString& HostName, bool bShowWaitingRoom)
{
	if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
	{
		if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
		{
			SessionSub->SetPendingWaitingRoom(bShowWaitingRoom);
			SessionSub->SetRoomTitle(FText::FromString(HostName));
		}
		Oss->JoinGameSession(SessionIndex);
	}
}

void UActivatableWidget_MainLobby::HandleCreateSessionComplete(bool bSuccess)
{
	UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>();

	if (!bSuccess)
	{

		if (SessionSub && SessionSub->IsQuickStartPending())
		{
			SessionSub->SetPendingQuickStart(false);
			if (ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr)
			{
				LobbyMode->StartMatchmaking();
			}
			return;
		}

		if (SessionSub)
		{
			SessionSub->SetPendingWaitingRoom(false);
		}
		OpenWaitingRoom();
		return;
	}

	if (SessionSub && SessionSub->ConsumePendingQuickStart())
	{
		if (ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr)
		{
			LobbyMode->StartMatchmaking();
		}
		return;
	}

	UWorld* World = GetWorld();
	if (World && World->GetNetMode() != NM_Standalone)
	{
		const FString CurrentMap = UGameplayStatics::GetCurrentLevelName(this);
		if (CurrentMap == TEXT("L_Lobby") && SessionSub && SessionSub->ConsumePendingWaitingRoom())
		{
			OpenWaitingRoom();
		}
	}
}

void UActivatableWidget_MainLobby::HandleFindSessionsComplete(const TArray<FSessionSearchResultInfo>& Sessions, bool bSuccess)
{
	if (!bSuccess)
	{
		if (bQuickStartPending)
		{
			bQuickStartPending = false;

			if (ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr)
			{
				LobbyMode->StartMatchmaking();
			}
		}
		return;
	}

	ListView_Rooms->ClearListItems();
	for (const FSessionSearchResultInfo& Info : Sessions)
	{

		if (!bQuickStartPending && Info.bIsPool) continue;

		URoomListEntryObject* Entry = NewObject<URoomListEntryObject>(this);
		Entry->RoomTitle = FText::FromString(Info.HostPlayerName);
		Entry->CurrentPlayers = Info.CurrentPlayers;
		Entry->MaxPlayers = Info.MaxPlayers;
		Entry->SessionIndex = Info.SessionIndex;
		ListView_Rooms->AddItem(Entry);
	}

	if (bQuickStartPending)
	{
		bQuickStartPending = false;

		if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
		{
			if (SessionSub->ConsumeQuickStartSearchCancel()) return;
		}
		for (const FSessionSearchResultInfo& Info : Sessions)
		{
			UE_LOG(LogTemp, Log, TEXT("PUBGLobby: QuickStart sees session pool=%d name=%s players=%d/%d addr=%s:%d"),
				Info.bIsPool ? 1 : 0, *Info.HostPlayerName, Info.CurrentPlayers, Info.MaxPlayers, *Info.ConnectIP, Info.HostPort);
			if (Info.bIsPool && Info.CurrentPlayers < Info.MaxPlayers)
			{

				if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
				{
					Oss->JoinMatchPool(Info.ConnectIP, Info.HostPort, 1);
				}
				return;
			}
		}
		CreateLobbyPool();
	}
}

void UActivatableWidget_MainLobby::HandleJoinSessionComplete(bool bSuccess, const FString& ErrorMessage)
{
	if (!bSuccess)
	{
		if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
		{
			SessionSub->SetPendingWaitingRoom(false);
		}
		UE_LOG(LogTemp, Warning, TEXT("PUBGLobby: Join session failed: %s"), *ErrorMessage);
	}

}

void UActivatableWidget_MainLobby::HandleRoomItemClicked(UObject* Item)
{
	const URoomListEntryObject* Entry = Cast<URoomListEntryObject>(Item);
	if (!Entry || Entry->SessionIndex == INDEX_NONE) return;

	if (Entry->CurrentPlayers >= Entry->MaxPlayers) return;

	ShowJoinRoomConfirm(Entry);
}

void UActivatableWidget_MainLobby::ShowJoinRoomConfirm(const URoomListEntryObject* Entry)
{
	if (!Entry || bJoinDialogPending) return;

	PendingJoinSessionIndex = Entry->SessionIndex;
	PendingJoinHostName = Entry->RoomTitle.ToString();

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub || JoinConfirmDialogClass.IsNull())
	{
		const int32 JoinIndex = PendingJoinSessionIndex;
		const FString JoinHost = PendingJoinHostName;
		PendingJoinSessionIndex = INDEX_NONE;
		PendingJoinHostName.Reset();
		JoinRoomByIndex(JoinIndex, JoinHost);
		return;
	}

	bJoinDialogPending = true;
	UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Modal, JoinConfirmDialogClass,
		[this](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget)
		{
			if (State == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				if (UActivatableWidget_ConfirmDialog* Dialog = Cast<UActivatableWidget_ConfirmDialog>(Widget))
				{
					Dialog->SetupDialog(
						NSLOCTEXT("PUBG.Lobby", "JoinRoomTitle", "加入队伍"),
						FText::Format(NSLOCTEXT("PUBG.Lobby", "JoinRoomBody", "确认加入“{0}”的队伍？"), FText::FromString(PendingJoinHostName)),
						EConfirmDialogType::ConfirmCancel,
						NSLOCTEXT("PUBG.Lobby", "JoinRoomConfirm", "加入"),
						FText::GetEmpty(),
						NSLOCTEXT("PUBG.Lobby", "JoinRoomCancel", "取消"));
					Dialog->OnResult.RemoveAll(this);
					Dialog->OnResult.AddDynamic(this, &UActivatableWidget_MainLobby::HandleJoinConfirmResult);
					Dialog->OnDeactivated().RemoveAll(this);
					Dialog->OnDeactivated().AddUObject(this, &UActivatableWidget_MainLobby::HandleJoinDialogClosed);
				}
			}
		});
}

void UActivatableWidget_MainLobby::HandleJoinConfirmResult(EConfirmDialogResult Result)
{
	bJoinDialogPending = false;

	if (Result == EConfirmDialogResult::Confirmed && PendingJoinSessionIndex != INDEX_NONE)
	{
		const int32 JoinIndex = PendingJoinSessionIndex;
		const FString JoinHost = PendingJoinHostName;
		PendingJoinSessionIndex = INDEX_NONE;
		PendingJoinHostName.Reset();
		JoinRoomByIndex(JoinIndex, JoinHost);
		return;
	}

	PendingJoinSessionIndex = INDEX_NONE;
	PendingJoinHostName.Reset();
}

void UActivatableWidget_MainLobby::HandleJoinDialogClosed()
{
	bJoinDialogPending = false;
	PendingJoinSessionIndex = INDEX_NONE;
	PendingJoinHostName.Reset();
}
