// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "OnlineSessionSubsystem.generated.h"

class FSocket;
class FInternetAddr;

USTRUCT(BlueprintType)
struct FSessionSearchResultInfo
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadOnly)
	int32 SessionIndex = 0;
	
	UPROPERTY(BlueprintReadOnly)
	FString SessionId;
	
	UPROPERTY(BlueprintReadOnly)
	FString HostPlayerName;
	
	UPROPERTY(BlueprintReadOnly)
	int32 CurrentPlayers = 0;
	
	UPROPERTY(BlueprintReadOnly)
	int32 MaxPlayers = 0;
	
	UPROPERTY(BlueprintReadOnly)
	int32 PingInMs = 0;
	
	UPROPERTY(BlueprintReadOnly)
	bool bIsPool = false;
	
	UPROPERTY(BlueprintReadOnly)
	FString ConnectIP;
	
	UPROPERTY(BlueprintReadOnly)
	int32 HostPort = 7777;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCreateSessionResult, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnFindSessionsResult, const TArray<FSessionSearchResultInfo>&, Sessions, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnJoinSessionResult, bool, bSuccess, const FString&, ErrorMessage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLeaveSessionResult, bool, bSuccess);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPoolMatchCancelled);

UCLASS()
class PUBG_API UOnlineSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void Deinitialize() override;

	static UOnlineSessionSubsystem* Get(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable)
	void CreateGameSession(const FString& MapPath, int32 MaxPlayers, bool bLanOnly, bool bBattleMapPool);

	UFUNCTION(BlueprintCallable)
	void FindGameSessions(bool bLanOnly);

	UFUNCTION(BlueprintCallable)
	void JoinGameSession(int32 SessionIndex);

	UFUNCTION(BlueprintCallable)
	void LeaveGameSession();

	UFUNCTION(BlueprintCallable)
	void SetPlayerName(const FString& InPlayerName);

	UFUNCTION(BlueprintPure)
	FString GetPlayerName() const { return PlayerName; }

	void StopAdvertising();

	void SetAdvertisePoolMode(bool bPool, int32 MaxPlayers);

	void SetListenPortOverride(int32 InPort) { ListenPortOverride = InPort; }

	int32 GetAdvertisedListenPort() const { return ListenPortOverride; }

	void JoinMatchPool(const FString& PoolIP, int32 PoolGamePort, int32 PartyPlayers);

	void LeaveMatchPool();

	bool IsWaitingInMatchPool() const { return bWaitingInPool; }

	bool IsAdvertising() const { return bAdvertising; }

	void StartPoolHosting();

	void StopPoolHosting(bool bNotifyWaiters);

	bool IsHostingMatchPool() const { return bHostingPool; }

	int32 GetPoolWaitingPlayerCount() const;

	int32 GetPoolWaitingPartyCount() const;

	void NotifyPoolMatchStart(int32 GamePort);

	FString BuildCandidateIPString() const;

	UPROPERTY(BlueprintAssignable)
	FOnPoolMatchCancelled OnPoolMatchCancelled;
	UPROPERTY(BlueprintAssignable)
	FOnCreateSessionResult OnCreateSessionComplete;
	UPROPERTY(BlueprintAssignable)
	FOnFindSessionsResult OnFindSessionsComplete;
	UPROPERTY(BlueprintAssignable)
	FOnJoinSessionResult OnJoinSessionComplete;
	UPROPERTY(BlueprintAssignable)
	FOnLeaveSessionResult OnLeaveSessionComplete;

private:
	struct FDiscoveryResult
	{
		FSessionSearchResultInfo Info;
		FString ReplySourceIP;
		FString CandidateIPs;
		FString SessionGuid;
		int32 Port = 7777;
	};

	void HandleCreateSessionComplete(FName InSessionName, bool bSuccess);

	void HandleFindSessionsComplete(bool bSuccess);

	void HandleJoinSessionComplete(FName InSessionName, int32 ResultCode);

	void StartAdvertising();

	void BeginDedicatedHosting(UWorld* World);

	void EnsureTicker();

	void CloseSocket(FSocket*& Socket);

	void FinishSearch();

	void EnsureListenSocket();

	void ShutdownListenSocketIfIdle();

	void SendPoolBroadcast(const FString& Msg);

	void BroadcastDatagram(FSocket* Socket, const uint8* Data, int32 Len);

	void HandlePoolMessage(const FString& Msg, const FString& FromIP);

	void TravelToMatchAsWaiter(const FString& FromIP, const FString& CandidateIPs, int32 Port);

	void DemotePoolToWaiter(const FString& HostIP, int32 HostGamePort);

	bool TickDiscovery(float DeltaSeconds);

	static FString PickConnectIP(const FString& ReplySourceIP, const FString& CandidateIPs);

	static void GetLocalIPv4s(TArray<FString>& OutIPs);

private:
	static constexpr int32 DiscoveryPort = 15013;
	static constexpr float SearchDurationSeconds = 2.0f;
	FString PlayerName;
	FString PendingMapPath;
	FString PendingExtraOptions;
	FSocket* AdvertiseSocket = nullptr;
	bool bAdvertising = false;
	FString AdHostName;
	FString AdSessionGuid;
	int32 AdMaxPlayers = 25;
	bool bAdPool = false;
	FSocket* SearchSocket = nullptr;
	bool bSearchInProgress = false;
	float SearchElapsed = 0.f;
	float SearchResendElapsed = 0.f;
	TArray<FDiscoveryResult> DiscoveryResults;
	bool bTickerRegistered = false;
	int32 ListenPortOverride = 7777;
	struct FPoolWaiter
	{
		FString PartyID;
		int32 NumPlayers = 1;
		double LastHeardSeconds = 0.0;
	};
	bool bHostingPool = false;
	TMap<FString, FPoolWaiter> PoolWaiters;
	bool bPoolStartPending = false;
	float PoolStartResendElapsed = 0.f;
	int32 PoolStartResendLeft = 0;
	int32 PoolStartGamePort = 0;
	bool bWaitingInPool = false;
	FString MyPoolPartyID;
	int32 MyPoolPartyPlayers = 1;
	FString PoolHostIP;
	int32 PoolHostGamePort = 0;
	float PoolPingElapsed = 0.f;
	float PoolPongSilence = 0.f;
	float PoolAnnounceElapsed = 0.f;
	double LastTickRealSeconds = 0.0;
};
