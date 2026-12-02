// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "PlayGameMode.generated.h"

UCLASS()
class PUBG_API APlayGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

	virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;

	void RespawnFromVoid(APawn* Pawn);

	void AssignTeam(class AGlobalPlayerState* PlayerState);

	void ReassignTeam(class AGlobalPlayerState* PlayerState);

	void NotifyPlayerEliminated(class AGlobalPlayerState* PlayerState);

	bool IsMatchEnded() const { return bMatchEnded; }

	UPROPERTY(EditAnywhere)
	int32 NumTeams = 25;

	UPROPERTY(EditAnywhere)
	float RespawnBelowZ = -50000.f;

	UPROPERTY(EditAnywhere)
	float RespawnHeightOffset = 100.f;

	UPROPERTY(EditAnywhere)
	float ReturnToLobbyDelay = 8.f;

	UPROPERTY(EditAnywhere)
	FString LobbyMapURL = TEXT("/Game/PUBG/Level/L_Lobby?game=/Game/PUBG/Blueprint/BP_LobbyGameMode");

private:
	void CheckWinCondition();

	void ReturnEveryoneToLobby();

	int32 NextPlayerSlot = 0;
	int32 ExpectedMatchPlayers = 0;
	bool bAllExpectedPlayersJoined = false;
	bool bMatchEnded = false;
	FTimerHandle WinCheckTimer;
	FTimerHandle ReturnLobbyTimer;

	TMap<FGuid, uint8> TeamByParty;

	TSet<TWeakObjectPtr<AGlobalPlayerState>> EliminatedPlayers;

	int32 NextTeamIndex = 0;

	TArray<TObjectPtr<AActor>> UsedPlayerStarts;
};
