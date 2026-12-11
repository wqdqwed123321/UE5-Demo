// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_WaitingRoom.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "CommonTextBlock.h"
#include "Components/WrapBox.h"
#include "CommonUserWidget/CommonUserWidget_PlayerCard.h"
#include "CommonUserWidget/CommonUserWidget_PlayerContextMenu.h"
#include "GameFramework/GameStateBase.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "GameMode/LobbyGameMode.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PlayerState/GlobalPlayerState.h"
#include "PUBGGameplayTag.h"

UActivatableWidget_WaitingRoom::UActivatableWidget_WaitingRoom(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsFocusable = true;
}

FReply UActivatableWidget_WaitingRoom::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Enter || Key == EKeys::Escape)
	{
		CloseMenu();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UActivatableWidget_WaitingRoom::CloseMenu()
{
	if (AGlobalPlayerController* OwningPC = Cast<AGlobalPlayerController>(GetOwningPlayerController()))
	{
		FInputModeGameOnly InputMode;
		OwningPC->SetInputMode(InputMode);
		OwningPC->SetShowMouseCursor(false);
	}
	DeactivateWidget();

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		UISub->ClearStack(PUBGGameplayTag::PUBG_UI_Stack_Menu);
	}
}

void UActivatableWidget_WaitingRoom::NativeConstruct()
{
	Super::NativeConstruct();

	if (!bHandlersBound)
	{
		bHandlersBound = true;
		Button_LeaveRoom->OnClicked().AddUObject(this, &UActivatableWidget_WaitingRoom::HandleLeaveRoom);
		Button_Ready->OnClicked().AddUObject(this, &UActivatableWidget_WaitingRoom::HandleReadyClicked);
		Button_StartGame->OnClicked().AddUObject(this, &UActivatableWidget_WaitingRoom::HandleStartClicked);
	}

	Button_LeaveRoom->SetButtonLabel(NSLOCTEXT("PUBG", "Room_Leave", "离开队伍"));
	Button_Ready->SetButtonLabel(NSLOCTEXT("PUBG", "Room_Ready", "准备"));
	Button_StartGame->SetButtonLabel(NSLOCTEXT("PUBG", "Room_StartMatch", "开始匹配"));

	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		Text_RoomTitle->SetText(SessionSub->GetRoomTitle());
	}
}

void UActivatableWidget_WaitingRoom::NativeOnActivated()
{
	Super::NativeOnActivated();

	RefreshPlayerCards();
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(RefreshTimerHandle, this, &UActivatableWidget_WaitingRoom::RefreshPlayerCards, 0.5f, true);
	}
}

void UActivatableWidget_WaitingRoom::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RefreshTimerHandle);
	}
	if (ActiveContextMenu)
	{
		ActiveContextMenu->RemoveFromParent();
		ActiveContextMenu = nullptr;
	}
	Super::NativeDestruct();
}

void UActivatableWidget_WaitingRoom::HandleLeaveRoom()
{
	if (AGlobalPlayerController* OwningPC = Cast<AGlobalPlayerController>(GetOwningPlayerController()))
	{
		OwningPC->CancelPartyRejoin();
	}
	if (AGlobalPlayerState* PS = GetOwningPlayerState<AGlobalPlayerState>())
	{
		PS->ServerSetReady(false);
	}

	UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>();
	UOnlineSessionSubsystem* OnlineSub = UOnlineSessionSubsystem::Get(this);
	UWorld* World = GetWorld();

	if (World && World->GetNetMode() != NM_Client)
	{

		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(It->Get());
			if (PC && !PC->IsLocalController())
			{
				PC->Client_ReturnToOwnLobby(TEXT("Disbanded"));
			}
		}
		if (OnlineSub)
		{
			OnlineSub->LeaveGameSession();
		}
	}
	else
	{

		if (OnlineSub)
		{
			OnlineSub->LeaveGameSession();
		}
		if (APlayerController* PC = GetOwningPlayer())
		{
			PC->ClientTravel(TEXT("/Game/PUBG/Level/L_Lobby"), TRAVEL_Absolute);
		}
	}

	if (SessionSub)
	{
		SessionSub->ResetPersonalPartyID();
	}

	DeactivateWidget();
}

void UActivatableWidget_WaitingRoom::HandleReadyClicked()
{
	AGlobalPlayerState* PS = GetOwningPlayerState<AGlobalPlayerState>();
	if (!PS) return;

	const bool bNewReady = !PS->IsReady();
	PS->ServerSetReady(bNewReady);
	Button_Ready->SetButtonLabel(bNewReady ? NSLOCTEXT("PUBG", "Room_Unready", "取消准备") : NSLOCTEXT("PUBG", "Room_Ready", "准备"));
	RefreshPlayerCards();
}

void UActivatableWidget_WaitingRoom::HandleStartClicked()
{

	if (ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr)
	{
		if (LobbyMode->CanStartMatch())
		{
			LobbyMode->StartMatchmaking();

			if (AGlobalPlayerController* PC = GetOwningPlayerController())
			{
				PC->Client_MatchmakingStarted(0.f);
			}
		}
	}
	else if (AGlobalPlayerController* PC = GetOwningPlayerController())
	{
		PC->Server_RequestStartMatch();
	}
}

void UActivatableWidget_WaitingRoom::RefreshPlayerCards()
{
	if (!PlayerCardClass) return;

	const AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!GS) return;

	WrapBox_Players->ClearChildren();

	const AGlobalPlayerState* LocalPS = GetOwningPlayerState<AGlobalPlayerState>();
	bool bAllReady = true;
	bool bLocalLeader = false;
	TArray<FPartyMemberSnapshot> PartySnapshot;
	TSet<FString> PresentNames;

	int32 Index = 1;
	for (APlayerState* PS : GS->PlayerArray)
	{
		const AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS);
		if (!GPS) continue;

		const bool bLeader = GPS->IsPartyLeader();
		if (!bLeader && !GPS->IsReady())
		{
			bAllReady = false;
		}
		if (GPS == LocalPS)
		{
			bLocalLeader = bLeader;
			Button_Ready->SetButtonLabel(GPS->IsReady() ? NSLOCTEXT("PUBG", "Room_Unready", "取消准备") : NSLOCTEXT("PUBG", "Room_Ready", "准备"));
		}

		FPartyMemberSnapshot& Snapshot = PartySnapshot.AddDefaulted_GetRef();
		Snapshot.PlayerName = GPS->GetPlayerName();
		Snapshot.PlayerId = GPS->GetPlayerId();
		Snapshot.bIsLeader = bLeader;
		PresentNames.Add(Snapshot.PlayerName);

		UCommonUserWidget_PlayerCard* Card = CreateWidget<UCommonUserWidget_PlayerCard>(GetOwningPlayer(), PlayerCardClass);
		if (!Card) continue;

		Card->SetupPlayerCard(Index, GPS->GetPlayerName(), bLeader || GPS->IsReady(), bLeader, GPS->GetPlayerId(), GPS == LocalPS);
		Card->OnPlayerCardClicked.AddDynamic(this, &UActivatableWidget_WaitingRoom::HandlePlayerCardClicked);
		WrapBox_Players->AddChild(Card);
		++Index;
	}

	Button_Ready->SetIsEnabled(!bLocalLeader);
	Button_StartGame->SetIsEnabled(bLocalLeader && bAllReady && GS->PlayerArray.Num() > 0);

	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		const AGlobalPlayerState* LeaderPS = nullptr;
		for (APlayerState* PS : GS->PlayerArray)
		{
			const AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS);
			if (GPS && GPS->IsPartyLeader())
			{
				LeaderPS = GPS;
				break;
			}
		}
		if (LeaderPS && LeaderPS->GetPartyID().IsValid())
		{
			SessionSub->SetPersonalPartyID(LeaderPS->GetPartyID());
			SessionSub->RememberParty(LeaderPS->GetPlayerName(), bLocalLeader, PartySnapshot);
			if (!bLocalLeader)
			{
				if (AGlobalPlayerState* LocalPSMut = GetOwningPlayerState<AGlobalPlayerState>())
				{
					if (LocalPSMut->GetPartyID() != LeaderPS->GetPartyID())
					{
						LocalPSMut->ServerSetPartyID(LeaderPS->GetPartyID());
					}
				}
			}
		}

		if (SessionSub->HasPartyToRestore())
		{
			const ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr;
			const bool bMatchInProgress = LobbyMode && LobbyMode->IsMatchPool();
			for (const FPartyMemberSnapshot& Member : SessionSub->GetPersistentPartyMembers())
			{
				if (PresentNames.Contains(Member.PlayerName)) continue;

				UCommonUserWidget_PlayerCard* Card = CreateWidget<UCommonUserWidget_PlayerCard>(GetOwningPlayer(), PlayerCardClass);
				if (!Card) continue;
				Card->SetupPlayerCard(Index, Member.PlayerName, false, Member.bIsLeader, -1, false, bMatchInProgress);
				WrapBox_Players->AddChild(Card);
				++Index;
			}
		}
	}
}

void UActivatableWidget_WaitingRoom::HandlePlayerCardClicked(const FString& PlayerName, int32 PlayerId, bool bIsSelf)
{
	if (!PlayerContextMenuClass) return;

	if (bIsSelf || PlayerId < 0) return;

	if (ActiveContextMenu)
	{
		ActiveContextMenu->RemoveFromParent();
		ActiveContextMenu = nullptr;
	}

	UCommonUserWidget_PlayerContextMenu* Menu = CreateWidget<UCommonUserWidget_PlayerContextMenu>(GetOwningPlayer(), PlayerContextMenuClass);
	if (!Menu) return;

	const AGlobalPlayerState* LocalGPS = GetOwningPlayerState<AGlobalPlayerState>();
	const bool bIsLeader = LocalGPS && LocalGPS->IsPartyLeader();
	Menu->SetTargetPlayer(PlayerName, PlayerId, bIsLeader);

	FVector2D MousePos = FVector2D::ZeroVector;
	if (APlayerController* PC = GetOwningPlayer())
	{
		PC->GetMousePosition(MousePos.X, MousePos.Y);
	}
	Menu->AddToViewport(100);
	Menu->SetPositionInViewport(MousePos, true);
	ActiveContextMenu = Menu;
}

FReply UActivatableWidget_WaitingRoom::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (ActiveContextMenu)
	{
		ActiveContextMenu->RemoveFromParent();
		ActiveContextMenu = nullptr;
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}
