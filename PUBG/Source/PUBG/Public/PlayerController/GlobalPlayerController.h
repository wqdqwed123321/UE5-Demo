// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PUBGType.h"
#include "GenericTeamAgentInterface.h"
#include "GameFramework/PlayerController.h"
#include "GlobalPlayerController.generated.h"

class UBaseCommonActivatableWidget;
class UGameCommonUserWidget;
class UInputMappingContext;
class ASpectatorCameraActor;
class APlayerCharacter;
class AGlobalPlayerState;
class USoundBase;

UENUM()
enum class EDeathSpectatePhase : uint8
{
	None		UMETA(DisplayName = "None"),
	DeathCam	UMETA(DisplayName = "DeathCam"),
	Spectating	UMETA(DisplayName = "Spectating"),
};

UCLASS()
class PUBG_API AGlobalPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	void CancelPartyRejoin();

	UFUNCTION(Client, Reliable)
	void Client_ArmLobbyWaitingRoom();

	UFUNCTION(Client, Reliable)
	void Client_EnterMatchWaiting(int32 AliveTeammates);

	UFUNCTION(Client, Unreliable)
	void Client_KillMessage(const FString& KillerName, const FString& VictimName, const FString& WeaponName, bool bKnock, bool bFriendlyFire, int32 KillCount, EKillMessageRole InRole, bool bZoneDeath);

	UFUNCTION(Client, Reliable)
	void Client_MatchResult(bool bWinner);

	UFUNCTION(Client, Reliable)
	void Client_MatchmakingEnded();

	UFUNCTION(Client, Reliable)
	void Client_MatchmakingStarted(float CountdownDuration);

	UFUNCTION(Client, Unreliable)
	void Client_PlaySoundAtLocation(USoundBase* Sound, FVector Location);

	UFUNCTION(Client, Reliable)
	void Client_ReturnToOwnLobby(const FString& Reason);

	UFUNCTION(Client, Reliable)
	void Client_SystemMessage(const FString& Message);

	UFUNCTION(Client, Reliable)
	void Client_TravelToAddress(const FString& ConnectString);

	UFUNCTION(Client, Reliable)
	void Client_ZombieKillMessage(const FString& WeaponName, int32 KillCount);

	APlayerCharacter* GetSpectateTarget() const
	{
		return SpectatePhase == EDeathSpectatePhase::Spectating ? FollowTarget : nullptr;
	}

	AGlobalPlayerState* GetViewedPlayerState() const;

	bool IsInMatchWaiting() const { return bInMatchWaiting; }

	bool IsSpectating() const { return GetSpectateTarget() != nullptr; }

	bool IsZombieMode() const;

	void RequestSpectate();

	UFUNCTION(Server, Reliable)
	void Server_RequestKickPlayer(int32 PlayerId);

	UFUNCTION(Server, Reliable)
	void Server_RequestLeaveMatchWait();

	UFUNCTION(Server, Reliable)
	void Server_RequestReturnToLobby();

	UFUNCTION(Server, Reliable)
	void Server_RequestStartMatch();

	UFUNCTION(Server, Reliable)
	void Server_RequestTransferLeader(int32 PlayerId);

	UFUNCTION(Server, Reliable)
	void Server_SetPlayerName(const FString& InPlayerName);

	void ShowDeathScreen();

	void StartDeathCamSequence();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

	virtual void OnPossess(APawn* InPawn) override;

	virtual void SetupInputComponent() override;

	virtual bool ShouldFlushKeysWhenViewportFocusChanges() const override;

private:
	UPROPERTY()
	TObjectPtr<UBaseCommonActivatableWidget> ActiveSearchingWidget;

	void AutoReturnToLobby();

	UPROPERTY(EditDefaultsOnly)
	float AutoReturnToLobbyTime = 30.f;
	FTimerHandle AutoReturnToLobbyTimer;
	FString CachedPlayerName;
	FVector CorpseFocus = FVector::ZeroVector;

	void CycleSpectateTarget();

	UPROPERTY(EditDefaultsOnly)
	float DeathCamDuration = 1.5f;
	float DeathCamElapsed = 0.f;
	UPROPERTY(EditDefaultsOnly)
	float DeathCamRise = 300.f;
	FVector DeathCamStart = FVector::ZeroVector;
	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> DeathScreenClass;

	void EnterSpectating();

	UPROPERTY()
	TObjectPtr<APlayerCharacter> FollowTarget;

	TArray<APlayerCharacter*> GetAliveCharactersOfTeam(FGenericTeamId TeamId) const;

	UFUNCTION()
	void HandleRejoinFindComplete(const TArray<FSessionSearchResultInfo>& Sessions, bool bSuccess);

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> IMC_Character;
	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> InitialHudClass;

	void OnEnterPressed();

	void OnEscapePressed();

	void OnSpectateRightClick();

	void OnSpectateToggleBackpack();

	FString PendingRejoinLeaderName;

	APlayerCharacter* PickInitialSpectateTarget() const;

	APlayerCharacter* PickRandomAlivePlayer() const;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameCommonUserWidget> PrimaryLayoutClass;
	FTimerHandle RejoinTimer;
	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> SearchingMatchWidgetClass;
	UPROPERTY(EditDefaultsOnly)
	float SpectateAnchorInterpSpeed = 10.f;
	UPROPERTY(EditDefaultsOnly)
	float SpectateCamDistance = 300.f;
	UPROPERTY(EditDefaultsOnly)
	float SpectateCamDistanceInterpSpeed = 12.f;
	UPROPERTY(EditDefaultsOnly)
	float SpectateCamHeight = 60.f;
	UPROPERTY(EditDefaultsOnly)
	float SpectateMouseSensitivity = 1.f;
	EDeathSpectatePhase SpectatePhase = EDeathSpectatePhase::None;
	FVector SpectateSmoothAnchor = FVector::ZeroVector;
	float SpectateSmoothDistance = 0.f;
	UPROPERTY()
	TObjectPtr<ASpectatorCameraActor> SpectatorCam;

	void TryRejoinParty();

	bool bHadLivingTeammate = false;
	bool bInMatchWaiting = false;
	bool bMatchEndedLocal = false;
	bool bRejoinDelegateBound = false;
	bool bRejoinSearchPending = false;
	bool bReturnToLobbyPending = false;
	bool bSpectateSmoothInit = false;
};
