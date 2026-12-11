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
	ALobbyGameMode();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	bool CanStartMatch() const;

	void DemoteFromPoolHost() { bMatchPool = false; bPendingMatchTravel = false; }

	UFUNCTION(BlueprintCallable)
	int32 GetReadyPlayerCount() const;

	UFUNCTION(BlueprintCallable)
	int32 GetTotalPlayerCount() const;

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	bool IsMatchPool() const { return bMatchPool; }

	UFUNCTION(BlueprintCallable)
	bool KickPlayerById(int32 PlayerId);

	virtual void Logout(AController* Exiting) override;

	UPROPERTY(EditAnywhere)
	float MatchmakingTimeout = 5.f;
	UPROPERTY(EditAnywhere)
	int32 MaxPartySize = 3;
	UPROPERTY(EditAnywhere)
	int32 MinPartiesToStart = 2;
	UPROPERTY(EditAnywhere)
	int32 MinPlayersToStart = 1;

	virtual void PostLogin(APlayerController* NewPlayer) override;

	virtual void PreLogin(const FString& Options, const FString& Address, const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override;

	UPROPERTY(EditAnywhere)
	float RespawnBelowZ = -500.f;

	void RespawnFromVoid(APawn* Pawn);

	UPROPERTY(EditAnywhere)
	float RespawnHeightOffset = 100.f;

	void StartMatchmaking();

	void StopMatchmaking();

	UPROPERTY(EditAnywhere)
	FString MatchMapURL = TEXT("/Game/BattleField_Desert/Maps/Map_Desert?listen");

	virtual void Tick(float DeltaSeconds) override;

	void TransferPartyLeader(int32 PlayerId);

	UFUNCTION(BlueprintCallable)
	bool TryStartMatch();

private:
	TSet<FString> AnnouncedJoinNames;

	void BroadcastSystemMessage(const FString& Message);

	double LastTickRealSeconds = 0.0;
	float MatchTravelDelay = 0.f;
	FGuid RoomID;

	void SnapshotParties();

	bool bMatchPool = false;
	bool bPendingMatchTravel = false;
};
