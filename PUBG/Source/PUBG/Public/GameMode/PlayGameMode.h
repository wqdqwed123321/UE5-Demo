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
	APlayGameMode();

	void AssignTeam(class AGlobalPlayerState* PlayerState);

	virtual void BeginPlay() override;

	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	bool IsMatchEnded() const { return bMatchEnded; }

	static uint16 MakeTeamKey(const class AGlobalPlayerState* PS, int32 Index);

	void NotifyPlayerEliminated(class AGlobalPlayerState* PlayerState);

	UPROPERTY(EditAnywhere)
	int32 NumTeams = 25;

	virtual void PostLogin(APlayerController* NewPlayer) override;

	void ReassignTeam(class AGlobalPlayerState* PlayerState);

	UPROPERTY(EditAnywhere)
	float RespawnBelowZ = -50000.f;

	void RespawnFromVoid(APawn* Pawn);

	UPROPERTY(EditAnywhere)
	float RespawnHeightOffset = 100.f;
	UPROPERTY(EditAnywhere)
	float ReturnToLobbyDelay = 8.f;

	virtual APawn* SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform) override;

	UPROPERTY(EditAnywhere)
	FString LobbyMapURL = TEXT("/Game/PUBG/Level/L_Lobby?game=/Game/PUBG/Blueprint/BP_LobbyGameMode");

	virtual void Tick(float DeltaSeconds) override;

private:
	void CheckWinCondition();

	TSet<TWeakObjectPtr<AGlobalPlayerState>> EliminatedPlayers;
	int32 ExpectedMatchPlayers = 0;
	uint16 LastAliveTeamId = 65535;
	int32 NextPlayerSlot = 0;
	int32 NextTeamIndex = 0;

	void ReturnEveryoneToLobby();

	FTimerHandle ReturnLobbyTimer;
	TSet<uint16> SeenTeamKeys;
	TMap<FGuid, uint8> TeamByParty;
	TArray<TObjectPtr<AActor>> UsedPlayerStarts;
	FTimerHandle WinCheckTimer;
	bool bHasLastAliveTeam = false;
	bool bMatchEnded = false;
};
