// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MatchSessionSubsystem.generated.h"

class APlayerState;

USTRUCT()
struct FPartyMemberSnapshot
{
	GENERATED_BODY()

	FString PlayerName;

	int32 PlayerId = 0;

	bool bIsLeader = false;
};

UCLASS()
class PUBG_API UMatchSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	void SetRoomID(const FGuid& InRoomID) { RoomID = InRoomID; }

	const FGuid& GetRoomID() const { return RoomID; }

	void SetRoomTitle(const FText& InTitle) { RoomTitle = InTitle; }

	FText GetRoomTitle() const { return RoomTitle; }

	void SetRoomMaxPlayers(int32 InMaxPlayers) { RoomMaxPlayers = InMaxPlayers; }

	int32 GetRoomMaxPlayers() const { return RoomMaxPlayers; }

	void SetExpectedMatchPlayers(int32 InCount) { ExpectedMatchPlayers = InCount; }

	int32 GetExpectedMatchPlayers() const { return ExpectedMatchPlayers; }

	void RegisterPlayerParty(const FString& PlayerKey, const FGuid& PartyID);

	void UnregisterPlayerParty(const FString& PlayerKey);

	FGuid GetPartyIDForPlayer(const FString& PlayerKey) const;

	void SetRoomPartyID(const FGuid& InPartyID) { RoomPartyID = InPartyID; }

	FGuid GetRoomPartyID() const { return RoomPartyID; }

	void SetTravelPartyID(const FGuid& InPartyID) { TravelPartyID = InPartyID; }

	FGuid GetTravelPartyID() const { return TravelPartyID; }

	int32 GetPartyMemberCount(const FGuid& PartyID) const;

	static FString GetPlayerKey(const APlayerState* PlayerState);

	void SetPendingWaitingRoom(bool bInPending) { bPendingWaitingRoom = bInPending; }

	bool ConsumePendingWaitingRoom()
	{
		const bool bResult = bPendingWaitingRoom;
		bPendingWaitingRoom = false;
		return bResult;
	}

	void SetPendingQuickStart(bool bInPending) { bPendingQuickStart = bInPending; }

	bool ConsumePendingQuickStart()
	{
		const bool bResult = bPendingQuickStart;
		bPendingQuickStart = false;
		return bResult;
	}

	bool IsQuickStartPending() const { return bPendingQuickStart; }

	void CancelQuickStart() { bPendingQuickStart = false; bQuickStartSearchCancelled = true; }

	bool ConsumeQuickStartSearchCancel()
	{
		const bool bResult = bQuickStartSearchCancelled;
		bQuickStartSearchCancelled = false;
		return bResult;
	}

	const FGuid& GetOrCreatePersonalPartyID()
	{
		if (!PersonalPartyID.IsValid())
		{
			PersonalPartyID = FGuid::NewGuid();
		}
		return PersonalPartyID;
	}

	void SetPersonalPartyID(const FGuid& InPartyID) { PersonalPartyID = InPartyID; }

	void RememberParty(const FString& LeaderName, bool bAmLeader, const TArray<FPartyMemberSnapshot>& Members)
	{
		if (LeaderName.IsEmpty() || Members.Num() <= 1) return;
		PersistentPartyLeaderName = LeaderName;
		bPersistentPartyLeader = bAmLeader;
		PersistentPartyMembers = Members;
	}

	bool HasPartyToRestore() const
	{
		return !PersistentPartyLeaderName.IsEmpty() && PersistentPartyMembers.Num() > 1;
	}

	const FString& GetPersistentPartyLeaderName() const { return PersistentPartyLeaderName; }

	bool IsPersistentPartyLeader() const { return bPersistentPartyLeader; }

	const TArray<FPartyMemberSnapshot>& GetPersistentPartyMembers() const { return PersistentPartyMembers; }

	void ClearPersistentParty()
	{
		PersistentPartyLeaderName.Empty();
		PersistentPartyMembers.Empty();
		bPersistentPartyLeader = false;
	}

	void ResetPersonalPartyID()
	{
		PersonalPartyID = FGuid::NewGuid();
		ClearPersistentParty();
		bPendingRejoinParty = false;
		PendingPartyLeaderName.Empty();
		bPendingRejoinAsLeader = false;
	}

	void SetPendingMatchPool(bool bInPending) { bPendingMatchPool = bInPending; }

	bool ConsumePendingMatchPool()
	{
		const bool bResult = bPendingMatchPool;
		bPendingMatchPool = false;
		return bResult;
	}

	bool IsPendingMatchPool() const { return bPendingMatchPool; }

	void SetPendingRejoinParty(const FString& LeaderName, bool bAmLeader)
	{
		bPendingRejoinParty = true;
		PendingPartyLeaderName = LeaderName;
		bPendingRejoinAsLeader = bAmLeader;
	}

	bool ConsumePendingRejoinParty(FString& OutLeaderName, bool& bOutAmLeader)
	{
		const bool bResult = bPendingRejoinParty;
		bPendingRejoinParty = false;
		OutLeaderName = PendingPartyLeaderName;
		bOutAmLeader = bPendingRejoinAsLeader;
		return bResult;
	}

private:
	FGuid RoomID;

	FText RoomTitle;

	int32 RoomMaxPlayers = 3;

	int32 ExpectedMatchPlayers = 0;

	bool bPendingWaitingRoom = false;

	bool bPendingQuickStart = false;

	bool bQuickStartSearchCancelled = false;

	bool bPendingMatchPool = false;

	FGuid PersonalPartyID;

	FString PersistentPartyLeaderName;

	bool bPersistentPartyLeader = false;

	TArray<FPartyMemberSnapshot> PersistentPartyMembers;

	bool bPendingRejoinParty = false;

	FString PendingPartyLeaderName;

	bool bPendingRejoinAsLeader = false;

	TMap<FString, FGuid> PartyByPlayer;

	FGuid RoomPartyID;

	FGuid TravelPartyID;
};
