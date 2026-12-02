// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "LobbyGameMode.generated.h"

UCLASS()
class PUBG_API ALobbyGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;
	virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void RespawnFromVoid(APawn* Pawn);

	UFUNCTION(BlueprintCallable)
	int32 GetReadyPlayerCount() const;

	UFUNCTION(BlueprintCallable)
	int32 GetTotalPlayerCount() const;

	UFUNCTION(BlueprintCallable)
	bool CanStartMatch() const;

	UFUNCTION(BlueprintCallable)
	bool TryStartMatch();

	void StartMatchmaking();

	void StopMatchmaking();

	void DemoteFromPoolHost() { bMatchPool = false; bPendingMatchTravel = false; }

	bool IsMatchPool() const { return bMatchPool; }

	UFUNCTION(BlueprintCallable)
	bool KickPlayerById(int32 PlayerId);

	void TransferPartyLeader(int32 PlayerId);

	UPROPERTY(EditAnywhere)
	float RespawnBelowZ = -500.f;

	UPROPERTY(EditAnywhere)
	float RespawnHeightOffset = 100.f;

	UPROPERTY(EditAnywhere)
	FString MatchMapURL = TEXT("/Game/BattleField_Desert/Maps/Map_Desert?listen");

	UPROPERTY(EditAnywhere)
	int32 MinPlayersToStart = 1;

	UPROPERTY(EditAnywhere)
	int32 MaxPartySize = 3;

	UPROPERTY(EditAnywhere)
	float MatchmakingTimeout = 5.f;

	UPROPERTY(EditAnywhere)
	int32 MinPartiesToStart = 2;

private:
	void SnapshotParties();

	void BroadcastSystemMessage(const FString& Message);

	TSet<FString> AnnouncedJoinNames;

	FGuid RoomID;

	bool bMatchPool = false;

	bool bPendingMatchTravel = false;
	float MatchTravelDelay = 0.f;

	double LastTickRealSeconds = 0.0;
};
