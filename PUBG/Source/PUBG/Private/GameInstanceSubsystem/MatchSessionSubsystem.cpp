// Fill out your copyright notice in the Description page of Project Settings.

#include "GameInstanceSubsystem/MatchSessionSubsystem.h"

#include "GameFramework/PlayerState.h"

void UMatchSessionSubsystem::RegisterPlayerParty(const FString& PlayerKey, const FGuid& PartyID)
{
	if (!PlayerKey.IsEmpty() && PartyID.IsValid())
	{
		PartyByPlayer.Add(PlayerKey, PartyID);
	}
}

FGuid UMatchSessionSubsystem::GetPartyIDForPlayer(const FString& PlayerKey) const
{
	const FGuid* Found = PartyByPlayer.Find(PlayerKey);
	return Found ? *Found : FGuid();
}

void UMatchSessionSubsystem::UnregisterPlayerParty(const FString& PlayerKey)
{
	if (!PlayerKey.IsEmpty())
	{
		PartyByPlayer.Remove(PlayerKey);
	}
}

int32 UMatchSessionSubsystem::GetPartyMemberCount(const FGuid& PartyID) const
{
	if (!PartyID.IsValid()) return 0;

	int32 Count = 0;
	for (const TPair<FString, FGuid>& Pair : PartyByPlayer)
	{
		if (Pair.Value == PartyID)
		{
			++Count;
		}
	}
	return Count;
}

FString UMatchSessionSubsystem::GetPlayerKey(const APlayerState* PlayerState)
{
	if (!PlayerState) return FString();

	const FUniqueNetIdRepl& UniqueId = PlayerState->GetUniqueId();
	if (UniqueId.IsValid())
	{
		return UniqueId->ToString();
	}
	return FString::Printf(TEXT("PID_%d"), PlayerState->GetPlayerId());
}
