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
	void StartDeathCamSequence();

	void RequestSpectate();
	void ShowDeathScreen();
	void CancelPartyRejoin();

	APlayerCharacter* GetSpectateTarget() const
	{
		return SpectatePhase == EDeathSpectatePhase::Spectating ? FollowTarget : nullptr;
	}

	AGlobalPlayerState* GetViewedPlayerState() const;

	bool IsSpectating() const { return GetSpectateTarget() != nullptr; }
	bool IsZombieMode() const;

	bool IsInMatchWaiting() const { return bInMatchWaiting; }

	UFUNCTION(Server, Reliable)
	void Server_RequestReturnToLobby();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void SetupInputComponent() override;
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	virtual bool ShouldFlushKeysWhenViewportFocusChanges() const override;

public:
	UFUNCTION(Client, Unreliable)
	void Client_KillMessage(const FString& KillerName, const FString& VictimName, const FString& WeaponName, bool bKnock, bool bFriendlyFire, int32 KillCount, EKillMessageRole InRole, bool bZoneDeath);

	UFUNCTION(Client, Unreliable)
	void Client_PlaySoundAtLocation(USoundBase* Sound, FVector Location);

	UFUNCTION(Client, Reliable)
	void Client_ZombieKillMessage(const FString& WeaponName, int32 KillCount);

	UFUNCTION(Client, Reliable)
	void Client_MatchResult(bool bWinner);

	UFUNCTION(Server, Reliable)
	void Server_SetPlayerName(const FString& InPlayerName);

	UFUNCTION(Client, Reliable)
	void Client_MatchmakingStarted(float CountdownDuration);

	UFUNCTION(Client, Reliable)
	void Client_MatchmakingEnded();

	UFUNCTION(Server, Reliable)
	void Server_RequestStartMatch();

	UFUNCTION(Client, Reliable)
	void Client_ReturnToOwnLobby(const FString& Reason);

	UFUNCTION(Client, Reliable)
	void Client_SystemMessage(const FString& Message);

	UFUNCTION(Client, Reliable)
	void Client_EnterMatchWaiting(int32 AliveTeammates);

	UFUNCTION(Server, Reliable)
	void Server_RequestLeaveMatchWait();

	UFUNCTION(Server, Reliable)
	void Server_RequestKickPlayer(int32 PlayerId);

	UFUNCTION(Server, Reliable)
	void Server_RequestTransferLeader(int32 PlayerId);

	UFUNCTION(Client, Reliable)
	void Client_TravelToAddress(const FString& ConnectString);

private:
	void OnEscapePressed();
	void OnEnterPressed();
	void OnSpectateRightClick();
	void OnSpectateToggleBackpack();
	void EnterSpectating();
	void CycleSpectateTarget();
	void AutoReturnToLobby();
	APlayerCharacter* PickInitialSpectateTarget() const;
	APlayerCharacter* PickRandomAlivePlayer() const;
	TArray<APlayerCharacter*> GetAliveCharactersOfTeam(FGenericTeamId TeamId) const;

	void TryRejoinParty();
	UFUNCTION()
	void HandleRejoinFindComplete(const TArray<FSessionSearchResultInfo>& Sessions, bool bSuccess);

private:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputMappingContext> IMC_Character;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameCommonUserWidget> PrimaryLayoutClass;

	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> InitialHudClass;

	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> SearchingMatchWidgetClass;

	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> DeathScreenClass;

private:
	UPROPERTY()
	TObjectPtr<UBaseCommonActivatableWidget> ActiveSearchingWidget;

private:
	EDeathSpectatePhase SpectatePhase = EDeathSpectatePhase::None;

	UPROPERTY()
	TObjectPtr<ASpectatorCameraActor> SpectatorCam;

	UPROPERTY()
	TObjectPtr<APlayerCharacter> FollowTarget;

	FVector DeathCamStart = FVector::ZeroVector;
	FVector CorpseFocus = FVector::ZeroVector;
	float DeathCamElapsed = 0.f;

	UPROPERTY(EditDefaultsOnly)
	float DeathCamDuration = 1.5f;

	UPROPERTY(EditDefaultsOnly)
	float DeathCamRise = 300.f;

	UPROPERTY(EditDefaultsOnly)
	float SpectateCamDistance = 300.f;

	UPROPERTY(EditDefaultsOnly)
	float SpectateCamHeight = 60.f;

	UPROPERTY(EditDefaultsOnly)
	float SpectateMouseSensitivity = 1.f;

	UPROPERTY(EditDefaultsOnly)
	float SpectateAnchorInterpSpeed = 10.f;

	UPROPERTY(EditDefaultsOnly)
	float SpectateCamDistanceInterpSpeed = 12.f;

	UPROPERTY(EditDefaultsOnly)
	float AutoReturnToLobbyTime = 30.f;

	bool bHadLivingTeammate = false;

	bool bMatchEndedLocal = false;

	FString CachedPlayerName;

	bool bReturnToLobbyPending = false;
	bool bInMatchWaiting = false;

	FTimerHandle AutoReturnToLobbyTimer;

	FString PendingRejoinLeaderName;
	bool bRejoinSearchPending = false;
	bool bRejoinDelegateBound = false;
	FTimerHandle RejoinTimer;

	FVector SpectateSmoothAnchor = FVector::ZeroVector;
	float SpectateSmoothDistance = 0.f;
	bool bSpectateSmoothInit = false;
};
