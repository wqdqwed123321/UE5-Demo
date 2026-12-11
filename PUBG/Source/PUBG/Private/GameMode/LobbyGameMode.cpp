// Fill out your copyright notice in the Description page of Project Settings.

#include "GameMode/LobbyGameMode.h"

#include "HAL/PlatformTime.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerStart.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PlayerState/GlobalPlayerState.h"
#include "GameMode/PUBGGameHUD.h"

ALobbyGameMode::ALobbyGameMode()
{
	HUDClass = APUBGGameHUD::StaticClass();
}

void ALobbyGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	RoomID = FGuid::NewGuid();
	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		SessionSub->SetRoomID(RoomID);
		SessionSub->SetRoomPartyID(FGuid::NewGuid());
	}
}

void ALobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	AGlobalPlayerState* NewPS = NewPlayer ? NewPlayer->GetPlayerState<AGlobalPlayerState>() : nullptr;
	if (NewPS)
	{
		AGlobalPlayerState* ExistingLeader = nullptr;
		int32 OthersNum = 0;
		if (const AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr)
		{
			for (APlayerState* PS : GS->PlayerArray)
			{
				AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS);
				if (!GPS || GPS == NewPS) continue;

				++OthersNum;
				if (GPS->IsPartyLeader())
				{
					ExistingLeader = GPS;
				}
			}
		}

		const bool bBecomeLeader = (OthersNum == 0 && ExistingLeader == nullptr);
		NewPS->SetPartyLeader(bBecomeLeader);
		NewPS->ServerSetReady(bBecomeLeader);

		UMatchSessionSubsystem* SessionSub = GetGameInstance() ? GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>() : nullptr;
		FGuid SharedPartyID = SessionSub ? SessionSub->GetRoomPartyID() : FGuid();
		if (!SharedPartyID.IsValid() && ExistingLeader)
		{
			SharedPartyID = ExistingLeader->GetPartyID();
		}
		if (!SharedPartyID.IsValid() && NewPS->GetPartyID().IsValid())
		{
			SharedPartyID = NewPS->GetPartyID();
		}
		if (!SharedPartyID.IsValid())
		{
			SharedPartyID = FGuid::NewGuid();
			if (SessionSub) SessionSub->SetRoomPartyID(SharedPartyID);
		}

		NewPS->SetPartyID(SharedPartyID);
		if (SessionSub)
		{
			SessionSub->RegisterPlayerParty(NewPS->GetPlayerName(), SharedPartyID);
		}

		const FString JoinMessage = FText::Format(NSLOCTEXT("PUBG.Lobby", "PlayerJoined", "{0} 加入了队伍"), FText::FromString(NewPS->GetPlayerName())).ToString();
		const FString JoinName = NewPS->GetPlayerName();
		UWorld* World = GetWorld();
		if (World && !AnnouncedJoinNames.Contains(JoinName))
		{
			AnnouncedJoinNames.Add(JoinName);
			FTimerHandle JoinMessageTimer;
			World->GetTimerManager().SetTimer(JoinMessageTimer,
				FTimerDelegate::CreateWeakLambda(this, [this, JoinMessage]()
				{
					BroadcastSystemMessage(JoinMessage);
				}), 1.0f, false);
		}
	}

	if (bMatchPool)
	{
		if (AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(NewPlayer))
		{
			PC->Client_MatchmakingStarted(0.f);
		}
	}
}

void ALobbyGameMode::Logout(AController* Exiting)
{
	AGlobalPlayerState* ExitingPS = Exiting ? Exiting->GetPlayerState<AGlobalPlayerState>() : nullptr;
	const FString ExitingName = ExitingPS ? ExitingPS->GetPlayerName() : FString();

	Super::Logout(Exiting);

	if (!ExitingName.IsEmpty())
	{
		AnnouncedJoinNames.Remove(ExitingName);
		if (UMatchSessionSubsystem* SessionSub = GetGameInstance() ? GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>() : nullptr)
		{
			SessionSub->UnregisterPlayerParty(ExitingName);
		}
		BroadcastSystemMessage(FText::Format(NSLOCTEXT("PUBG.Lobby", "PlayerLeft", "{0} 离开了队伍"), FText::FromString(ExitingName)).ToString());
	}
}

void ALobbyGameMode::BroadcastSystemMessage(const FString& Message)
{
	UWorld* World = GetWorld();
	if (!World) return;

	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		if (AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(It->Get()))
		{
			PC->Client_SystemMessage(Message);
		}
	}

}

void ALobbyGameMode::PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
	Super::PreLogin(Options, Address, UniqueId, ErrorMessage);
	if (!ErrorMessage.IsEmpty()) return;

	if (MaxPartySize > 0 && GetNumPlayers() >= MaxPartySize)
	{
		ErrorMessage = TEXT("PartyFull");
	}
}

void ALobbyGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UWorld* World = GetWorld();
	if (!World) return;

	const double NowReal = FPlatformTime::Seconds();
	const float RealDelta = LastTickRealSeconds > 0.0
		? FMath::Min(static_cast<float>(NowReal - LastTickRealSeconds), 1.0f)
		: DeltaSeconds;
	LastTickRealSeconds = NowReal;

	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		APawn* Pawn = PC ? PC->GetPawn() : nullptr;
		if (Pawn && Pawn->GetActorLocation().Z < RespawnBelowZ)
		{
			RespawnFromVoid(Pawn);
		}
	}

	UOnlineSessionSubsystem* Oss = GetGameInstance() ? GetGameInstance()->GetSubsystem<UOnlineSessionSubsystem>() : nullptr;

	if (bPendingMatchTravel)
	{
		MatchTravelDelay -= RealDelta;
		if (MatchTravelDelay <= 0.f)
		{
			bPendingMatchTravel = false;
			bMatchPool = false;

			int32 FinalPlayers = 0;
			if (const AGameStateBase* TravelGS = World->GetGameState())
			{
				FinalPlayers = TravelGS->PlayerArray.Num();
			}
			if (Oss)
			{
				FinalPlayers += Oss->GetPoolWaitingPlayerCount();
				Oss->StopAdvertising();
			}

			if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
			{
				SessionSub->SetExpectedMatchPlayers(FinalPlayers);
			}

			World->ServerTravel(MatchMapURL);
		}
		return;
	}

	if (!bMatchPool) return;

	int32 TotalPlayers = 0;
	int32 PartyCount = 0;
	TSet<FGuid> DistinctParties;
	if (const AGameStateBase* GS = World->GetGameState())
	{
		TotalPlayers = GS->PlayerArray.Num();
		for (APlayerState* PS : GS->PlayerArray)
		{
			if (const AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS))
			{
				if (GPS->GetPartyID().IsValid())
				{
					DistinctParties.Add(GPS->GetPartyID());
				}
				else
				{
					++PartyCount;
				}
			}
		}
	}

	PartyCount += DistinctParties.Num();

	if (Oss)
	{
		TotalPlayers += Oss->GetPoolWaitingPlayerCount();
		PartyCount += Oss->GetPoolWaitingPartyCount();
	}

	if (MinPartiesToStart > 0 && PartyCount >= MinPartiesToStart)
	{
		bPendingMatchTravel = true;
		MatchTravelDelay = MatchmakingTimeout;
	}
}

void ALobbyGameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World) return;

	const FString CurrentMap = UGameplayStatics::GetCurrentLevelName(World, true);
	if (!CurrentMap.Equals(TEXT("L_Lobby"), ESearchCase::IgnoreCase))
	{
		return;
	}

	if (World->GetNetMode() == NM_Standalone && World->WorldType != EWorldType::PIE)
	{
		UMatchSessionSubsystem* SessionSub = GetGameInstance() ? GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>() : nullptr;
		const bool bWaitingRejoin = SessionSub && SessionSub->HasPartyToRestore() && !SessionSub->IsPersistentPartyLeader();
		static bool bLobbyListenTravelDone = false;
		if (!bLobbyListenTravelDone && !bWaitingRejoin)
		{
			bLobbyListenTravelDone = true;
			World->ServerTravel(TEXT("/Game/PUBG/Level/L_Lobby?listen"));
		}
	}
}

void ALobbyGameMode::RespawnFromVoid(APawn* Pawn)
{
	if (!Pawn) return;

	AActor* StartSpot = FindPlayerStart(Pawn->GetController());
	const FVector RespawnLocation = StartSpot ? StartSpot->GetActorLocation() + FVector(0.f, 0.f, RespawnHeightOffset) : FVector::ZeroVector;
	const FRotator RespawnRotation = StartSpot ? StartSpot->GetActorRotation() : FRotator::ZeroRotator;

	Pawn->TeleportTo(RespawnLocation, RespawnRotation);
	if (AController* PawnController = Pawn->GetController())
	{
		PawnController->SetControlRotation(RespawnRotation);
	}
	if (ACharacter* Character = Cast<ACharacter>(Pawn))
	{
		if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
		{
			Movement->Velocity = FVector::ZeroVector;
			Movement->SetMovementMode(MOVE_Walking);
		}
	}
}

int32 ALobbyGameMode::GetReadyPlayerCount() const
{
	const AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!GS) return 0;

	int32 Count = 0;
	for (APlayerState* PS : GS->PlayerArray)
	{
		if (const AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS))
		{
			if (GPS->IsReady())
			{
				++Count;
			}
		}
	}
	return Count;
}

int32 ALobbyGameMode::GetTotalPlayerCount() const
{
	const AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	return GS ? GS->PlayerArray.Num() : 0;
}

bool ALobbyGameMode::CanStartMatch() const
{
	const AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!GS) return false;

	const int32 Total = GS->PlayerArray.Num();
	if (Total < MinPlayersToStart) return false;

	for (APlayerState* PS : GS->PlayerArray)
	{
		if (const AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS))
		{
			if (GPS->IsPartyLeader()) continue;
			if (!GPS->IsReady()) return false;
		}
	}
	return true;
}

void ALobbyGameMode::SnapshotParties()
{
	UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>();
	const AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!SessionSub || !GS) return;

	for (APlayerState* PS : GS->PlayerArray)
	{
		if (const AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS))
		{
			SessionSub->RegisterPlayerParty(UMatchSessionSubsystem::GetPlayerKey(GPS), GPS->GetPartyID());
		}
	}
}

bool ALobbyGameMode::TryStartMatch()
{
	if (!CanStartMatch()) return false;

	StartMatchmaking();
	return true;
}

void ALobbyGameMode::StartMatchmaking()
{
	if (bMatchPool) return;
	SnapshotParties();
	bMatchPool = true;

	if (UOnlineSessionSubsystem* Oss = GetGameInstance()->GetSubsystem<UOnlineSessionSubsystem>())
	{
		Oss->SetAdvertisePoolMode(true, 31);
		Oss->StartPoolHosting();
	}

	if (UWorld* World = GetWorld())
	{
		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(It->Get());
			if (PC && !PC->IsLocalController())
			{
				PC->Client_MatchmakingStarted(0.f);
			}
		}
	}
}

void ALobbyGameMode::StopMatchmaking()
{
	if (!bMatchPool) return;
	bMatchPool = false;
	bPendingMatchTravel = false;

	if (UOnlineSessionSubsystem* Oss = GetGameInstance()->GetSubsystem<UOnlineSessionSubsystem>())
	{

		Oss->StopPoolHosting(true);
		Oss->StopAdvertising();
	}

	if (UWorld* World = GetWorld())
	{
		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(It->Get());
			if (PC && !PC->IsLocalController())
			{
				PC->Client_MatchmakingEnded();
			}
		}
	}
}

void ALobbyGameMode::TransferPartyLeader(int32 PlayerId)
{
	const AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!GS) return;

	for (APlayerState* PS : GS->PlayerArray)
	{
		if (AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS))
		{
			if (GPS->IsPartyLeader())
			{
				GPS->SetPartyLeader(false);
			}
			if (GPS->GetPlayerId() == PlayerId)
			{
				GPS->SetPartyLeader(true);
			}
		}
	}
}

bool ALobbyGameMode::KickPlayerById(int32 PlayerId)
{
	const AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!GS) return false;

	for (APlayerState* PS : GS->PlayerArray)
	{
		if (PS && PS->GetPlayerId() == PlayerId)
		{
			if (AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(PS->GetOwner()))
			{

				PC->Client_ReturnToOwnLobby(TEXT("Kicked"));
				return true;
			}
		}
	}
	return false;
}
