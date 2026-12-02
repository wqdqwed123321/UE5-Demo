// Fill out your copyright notice in the Description page of Project Settings.

#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"

#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "HAL/PlatformProcess.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/PackageName.h"
#include "SocketSubsystem.h"
#include "Sockets.h"
#include "Containers/Ticker.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "GameMode/LobbyGameMode.h"
#include "PlayerController/GlobalPlayerController.h"

void UOnlineSessionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	GConfig->GetString(TEXT("PUBG.Online"), TEXT("PlayerName"), PlayerName, GGameIni);

	if (PlayerName.IsEmpty())
	{
		PlayerName = FPlatformProcess::ComputerName();
	}

	if (GetGameInstance() && GetGameInstance()->IsDedicatedServerInstance())
	{
		EnsureTicker();
	}
}

void UOnlineSessionSubsystem::Deinitialize()
{
	bHostingPool = false;
	bWaitingInPool = false;
	PoolWaiters.Empty();
	StopAdvertising();
	CloseSocket(SearchSocket);
	bSearchInProgress = false;
	Super::Deinitialize();
}

UOnlineSessionSubsystem* UOnlineSessionSubsystem::Get(const UObject* WorldContextObject)
{
	if (GEngine)
	{
		if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
		{
			return UGameInstance::GetSubsystem<UOnlineSessionSubsystem>(World->GetGameInstance());
		}
	}
	return nullptr;
}

void UOnlineSessionSubsystem::CreateGameSession(const FString& MapPath, int32 MaxPlayers, bool bLanOnly, bool bBattleMapPool)
{
	PendingMapPath = MapPath;
	PendingExtraOptions = TEXT("");

	AdHostName = PlayerName.IsEmpty() ? TEXT("Player") : PlayerName;
	AdMaxPlayers = MaxPlayers;
	bAdPool = bBattleMapPool;
	StartAdvertising();

	HandleCreateSessionComplete(NAME_GameSession, true);
}

void UOnlineSessionSubsystem::FindGameSessions(bool bLanOnly)
{

	if (bSearchInProgress)
	{
		bSearchInProgress = false;
		CloseSocket(SearchSocket);
	}

	UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Find sessions start"));

	ISocketSubsystem* SocketSub = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
	if (!SocketSub)
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGLAN: Find failed - no socket subsystem"));
		OnFindSessionsComplete.Broadcast(TArray<FSessionSearchResultInfo>(), false);
		return;
	}

	CloseSocket(SearchSocket);
	SearchSocket = SocketSub->CreateSocket(NAME_DGram, TEXT("PUBG_LAN_Search"), FNetworkProtocolTypes::IPv4);
	if (!SearchSocket)
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGLAN: Find failed - create socket failed"));
		OnFindSessionsComplete.Broadcast(TArray<FSessionSearchResultInfo>(), false);
		return;
	}
	SearchSocket->SetReuseAddr();
	SearchSocket->SetNonBlocking();
	SearchSocket->SetBroadcast();

	TSharedRef<FInternetAddr> BindAddr = SocketSub->CreateInternetAddr(FNetworkProtocolTypes::IPv4);
	BindAddr->SetAnyAddress();
	BindAddr->SetPort(0);
	if (!SearchSocket->Bind(*BindAddr))
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGLAN: Find failed - bind failed"));
		CloseSocket(SearchSocket);
		OnFindSessionsComplete.Broadcast(TArray<FSessionSearchResultInfo>(), false);
		return;
	}

	static const ANSICHAR QueryMsg[] = "PUBGQ";
	BroadcastDatagram(SearchSocket, reinterpret_cast<const uint8*>(QueryMsg), sizeof(QueryMsg) - 1);

	DiscoveryResults.Empty();
	bSearchInProgress = true;
	SearchElapsed = 0.f;
	SearchResendElapsed = 0.f;
	EnsureTicker();
}

void UOnlineSessionSubsystem::JoinGameSession(int32 SessionIndex)
{
	if (!DiscoveryResults.IsValidIndex(SessionIndex))
	{
		OnJoinSessionComplete.Broadcast(false, TEXT("InvalidSession"));
		return;
	}

	const FDiscoveryResult& Result = DiscoveryResults[SessionIndex];

	if (Result.Info.MaxPlayers > 0 && Result.Info.CurrentPlayers >= Result.Info.MaxPlayers)
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGLAN: join refused, party full (%d/%d)"), Result.Info.CurrentPlayers, Result.Info.MaxPlayers);
		OnJoinSessionComplete.Broadcast(false, TEXT("PartyFull"));
		return;
	}

	const FString ConnectIP = PickConnectIP(Result.ReplySourceIP, Result.CandidateIPs);

	if (APlayerController* PC = GetGameInstance()->GetFirstLocalPlayerController())
	{
		const FString ConnectString = FString::Printf(TEXT("%s:%d"), *ConnectIP, Result.Port);
		UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Join session %s"), *ConnectString);
		PC->ClientTravel(ConnectString, TRAVEL_Absolute);
		OnJoinSessionComplete.Broadcast(true, TEXT(""));
		return;
	}
	OnJoinSessionComplete.Broadcast(false, TEXT("NoLocalPlayer"));
}

void UOnlineSessionSubsystem::LeaveGameSession()
{
	StopAdvertising();
	if (bWaitingInPool)
	{
		LeaveMatchPool();
	}
	if (bHostingPool)
	{
		StopPoolHosting(false);
	}
	OnLeaveSessionComplete.Broadcast(true);
}

void UOnlineSessionSubsystem::SetPlayerName(const FString& InPlayerName)
{
	PlayerName = InPlayerName;

	GConfig->SetString(TEXT("PUBG.Online"), TEXT("PlayerName"), *PlayerName, GGameIni);
	GConfig->Flush(false, GGameIni);

	if (APlayerController* PC = GetGameInstance()->GetFirstLocalPlayerController())
	{
		if (APlayerState* PS = PC->GetPlayerState<APlayerState>())
		{
			PS->SetPlayerName(PlayerName);
		}
	}

	if (bAdvertising)
	{
		AdHostName = PlayerName.IsEmpty() ? TEXT("Player") : PlayerName;
	}
}

void UOnlineSessionSubsystem::EnsureListenSocket()
{
	if (AdvertiseSocket)
	{
		return;
	}

	ISocketSubsystem* SocketSub = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
	if (!SocketSub)
	{
		return;
	}

	AdvertiseSocket = SocketSub->CreateSocket(NAME_DGram, TEXT("PUBG_LAN_Adv"), FNetworkProtocolTypes::IPv4);
	if (!AdvertiseSocket)
	{
		return;
	}
	AdvertiseSocket->SetReuseAddr();
	AdvertiseSocket->SetNonBlocking();
	AdvertiseSocket->SetBroadcast();

	TSharedRef<FInternetAddr> BindAddr = SocketSub->CreateInternetAddr(FNetworkProtocolTypes::IPv4);
	BindAddr->SetAnyAddress();
	BindAddr->SetPort(DiscoveryPort);
	if (!AdvertiseSocket->Bind(*BindAddr))
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGLAN: Listen socket bind 15013 FAILED (another process holds it without reuse?)"));
		CloseSocket(AdvertiseSocket);
		return;
	}
	EnsureTicker();
}

void UOnlineSessionSubsystem::ShutdownListenSocketIfIdle()
{

	if (!bAdvertising && !bHostingPool && !bWaitingInPool)
	{
		CloseSocket(AdvertiseSocket);
	}
}

void UOnlineSessionSubsystem::BeginDedicatedHosting(UWorld* World)
{
	if (!World) return;

	if (World->URL.Port > 0)
	{
		ListenPortOverride = World->URL.Port;
	}

	AdHostName = FString::Printf(TEXT("DS_%s_%d"), FPlatformProcess::ComputerName(), ListenPortOverride);
	AdMaxPlayers = FMath::Max(AdMaxPlayers, 1);
	StartAdvertising();

	UE_LOG(LogTemp, Log, TEXT("PUBGDS: dedicated server started advertising (port %d, maxplayers %d)"),
		ListenPortOverride, AdMaxPlayers);
}

void UOnlineSessionSubsystem::StartAdvertising()
{
	EnsureListenSocket();
	if (!AdvertiseSocket)
	{
		return;
	}

	bAdvertising = true;
	AdSessionGuid = FGuid::NewGuid().ToString();
	EnsureTicker();
	UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Start advertising (%s, pool=%d)"), *AdHostName, bAdPool ? 1 : 0);
}

void UOnlineSessionSubsystem::SetAdvertisePoolMode(bool bPool, int32 MaxPlayers)
{
	bAdPool = bPool;
	AdMaxPlayers = MaxPlayers;
	UE_LOG(LogTemp, Log, TEXT("PUBGLAN: SetAdvertisePoolMode pool=%d advertising=%d"), bPool ? 1 : 0, bAdvertising ? 1 : 0);
	if (!bAdvertising)
	{
		AdHostName = PlayerName.IsEmpty() ? TEXT("Player") : PlayerName;
		StartAdvertising();
	}
}

void UOnlineSessionSubsystem::StopAdvertising()
{
	if (bAdvertising)
	{
		UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Stop advertising"));
	}
	bAdvertising = false;
	ShutdownListenSocketIfIdle();
}

void UOnlineSessionSubsystem::CloseSocket(FSocket*& Socket)
{
	if (Socket)
	{
		if (ISocketSubsystem* SocketSub = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM))
		{
			SocketSub->DestroySocket(Socket);
		}
		Socket = nullptr;
	}
}

void UOnlineSessionSubsystem::EnsureTicker()
{
	if (bTickerRegistered)
	{
		return;
	}
	bTickerRegistered = true;
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this, &UOnlineSessionSubsystem::TickDiscovery), 0.05f);
}

bool UOnlineSessionSubsystem::TickDiscovery(float DeltaSeconds)
{
	ISocketSubsystem* SocketSub = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
	if (!SocketSub)
	{
		return false;
	}

	if (!bAdvertising)
	{
		UGameInstance* GameInstance = GetGameInstance();
		if (UWorld* World = GameInstance ? GameInstance->GetWorld() : nullptr)
		{
			if (World->GetNetMode() == NM_DedicatedServer)
			{
				BeginDedicatedHosting(World);
			}
		}
	}

	const double NowReal = FPlatformTime::Seconds();
	const float RealDelta = LastTickRealSeconds > 0.0
		? FMath::Min(static_cast<float>(NowReal - LastTickRealSeconds), 1.0f)
		: 0.05f;
	LastTickRealSeconds = NowReal;

	uint8 Buffer[2048];
	TSharedRef<FInternetAddr> FromAddr = SocketSub->CreateInternetAddr(FNetworkProtocolTypes::IPv4);

	if (AdvertiseSocket)
	{
		int32 Read = 0;
		while (AdvertiseSocket && AdvertiseSocket->RecvFrom(Buffer, sizeof(Buffer), Read, *FromAddr))
		{

			if (Read > 6 && FMemory::Memcmp(Buffer, "PUBGM|", 6) == 0)
			{
				Buffer[Read] = 0;
				HandlePoolMessage(FString(FUTF8ToTCHAR(reinterpret_cast<const ANSICHAR*>(Buffer), Read)), FromAddr->ToString(false));
				if (!AdvertiseSocket)
				{
					break;
				}
				continue;
			}

			if (!bAdvertising)
			{
				continue;
			}
			if (Read != 5 || FMemory::Memcmp(Buffer, "PUBGQ", 5) != 0)
			{
				continue;
			}

			UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Host received query from %s"), *FromAddr->ToString(false));

			int32 Port = ListenPortOverride;
			int32 Players = 1;
			if (UWorld* World = GetGameInstance()->GetWorld())
			{
				if (World->URL.Port > 0)
				{
					Port = World->URL.Port;
				}
				if (World->GetNetMode() != NM_Client)
				{
					Players = FMath::Max(1, World->GetNumPlayerControllers());
				}
			}

			if (bAdPool && bHostingPool)
			{
				Players += GetPoolWaitingPlayerCount();
			}

			FString DisplayName = AdHostName;
			if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
			{
				const FString Title = SessionSub->GetRoomTitle().ToString();
				if (!Title.IsEmpty())
				{
					DisplayName = Title;
				}
			}

			const FString CandidateIPs = BuildCandidateIPString();

			const FString Payload = FString::Printf(
				TEXT("PUBGH|%s|%d|%d|%d|%d|%s|%s"), *DisplayName, Players, AdMaxPlayers, Port, bAdPool ? 1 : 0, *CandidateIPs, *AdSessionGuid);
			FTCHARToUTF8 PayloadUtf8(*Payload);
			int32 Sent = 0;
			AdvertiseSocket->SendTo(reinterpret_cast<const uint8*>(PayloadUtf8.Get()), PayloadUtf8.Length(), Sent, *FromAddr);
			UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Host replied '%s' to %s (sent=%d)"), *Payload, *FromAddr->ToString(false), Sent);
		}
	}

	if (bSearchInProgress && SearchSocket)
	{
		SearchElapsed += RealDelta;

		SearchResendElapsed += RealDelta;
		if (SearchResendElapsed >= 0.5f)
		{
			SearchResendElapsed = 0.f;
			static const ANSICHAR QueryMsg[] = "PUBGQ";
			BroadcastDatagram(SearchSocket, reinterpret_cast<const uint8*>(QueryMsg), sizeof(QueryMsg) - 1);
		}

		TArray<FString> LocalIPs;
		GetLocalIPv4s(LocalIPs);
		const int32 OwnPort = [this]()
		{
			if (const UWorld* World = GetGameInstance()->GetWorld())
			{
				return World->URL.Port > 0 ? World->URL.Port : ListenPortOverride;
			}
			return ListenPortOverride;
		}();

		int32 Read = 0;
		while (SearchSocket->RecvFrom(Buffer, sizeof(Buffer) - 1, Read, *FromAddr))
		{
			Buffer[Read] = 0;
			const FString Msg(FUTF8ToTCHAR(reinterpret_cast<const ANSICHAR*>(Buffer), Read));
			if (!Msg.StartsWith(TEXT("PUBGH|")))
			{
				continue;
			}

			TArray<FString> Parts;
			Msg.ParseIntoArray(Parts, TEXT("|"));
			if (Parts.Num() < 6)
			{
				continue;
			}

			FDiscoveryResult Result;
			Result.Info.HostPlayerName = Parts[1];
			Result.Info.CurrentPlayers = FCString::Atoi(*Parts[2]);
			Result.Info.MaxPlayers = FCString::Atoi(*Parts[3]);
			Result.Port = FCString::Atoi(*Parts[4]);
			Result.Info.bIsPool = Parts[5] == TEXT("1");
			Result.CandidateIPs = Parts.Num() > 6 ? Parts[6] : TEXT("");
			Result.SessionGuid = Parts.Num() > 7 ? Parts[7] : TEXT("");
			Result.ReplySourceIP = FromAddr->ToString(false);

			if (!Result.SessionGuid.IsEmpty() && Result.SessionGuid == AdSessionGuid)
			{
				continue;
			}
			if (bAdvertising && Result.Port == OwnPort && LocalIPs.Contains(Result.ReplySourceIP))
			{
				continue;
			}

			if (!Result.SessionGuid.IsEmpty())
			{
				if (DiscoveryResults.ContainsByPredicate([&Result](const FDiscoveryResult& R)
					{
						return R.SessionGuid == Result.SessionGuid;
					}))
				{
					continue;
				}
			}
			else
			{
				const FString DedupeKey = Result.ReplySourceIP + TEXT(":") + Parts[4];
				if (DiscoveryResults.ContainsByPredicate([&DedupeKey](const FDiscoveryResult& R)
					{
						return R.ReplySourceIP + TEXT(":") + FString::FromInt(R.Port) == DedupeKey;
					}))
				{
					continue;
				}
			}
			DiscoveryResults.Add(Result);
			UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Client discovered room '%s' %d/%d addr=%s:%d pool=%d"),
				*Result.Info.HostPlayerName, Result.Info.CurrentPlayers, Result.Info.MaxPlayers,
				*Result.ReplySourceIP, Result.Port, Result.Info.bIsPool ? 1 : 0);
		}

		if (SearchElapsed >= SearchDurationSeconds)
		{
			FinishSearch();
		}
	}

	if (bWaitingInPool)
	{
		PoolPingElapsed += RealDelta;
		PoolPongSilence += RealDelta;
		if (PoolPingElapsed >= 2.0f)
		{
			PoolPingElapsed = 0.f;
			SendPoolBroadcast(FString::Printf(TEXT("PUBGM|PING|%s|%s|%d"), *MyPoolPartyID, *PoolHostIP, PoolHostGamePort));
		}
		if (PoolPongSilence >= 12.0f)
		{
			UE_LOG(LogTemp, Warning, TEXT("PUBGLAN: Pool host lost, becoming pool host myself"));
			bWaitingInPool = false;
			ShutdownListenSocketIfIdle();
			if (UWorld* World = GetGameInstance()->GetWorld())
			{
				if (ALobbyGameMode* LobbyMode = World->GetAuthGameMode<ALobbyGameMode>())
				{
					LobbyMode->StartMatchmaking();
				}
			}
		}
	}

	if (bHostingPool)
	{
		const double Now = FPlatformTime::Seconds();
		for (auto It = PoolWaiters.CreateIterator(); It; ++It)
		{
			if (Now - It.Value().LastHeardSeconds > 12.0)
			{
				UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Pool waiter %s timed out (%.1fs silence), removed"), *It.Key(), Now - It.Value().LastHeardSeconds);
				It.RemoveCurrent();
			}
		}

		PoolAnnounceElapsed += RealDelta;
		if (PoolAnnounceElapsed >= 3.0f)
		{
			PoolAnnounceElapsed = 0.f;
			int32 MyGamePort = ListenPortOverride;
			if (UWorld* World = GetGameInstance()->GetWorld())
			{
				if (World->URL.Port > 0)
				{
					MyGamePort = World->URL.Port;
				}
			}
			SendPoolBroadcast(FString::Printf(TEXT("PUBGM|POOL|%d"), MyGamePort));
		}
	}
	if (bPoolStartPending)
	{
		PoolStartResendElapsed += RealDelta;
		if (PoolStartResendElapsed >= 0.25f)
		{
			PoolStartResendElapsed = 0.f;
			const FString IPs = BuildCandidateIPString();
			for (const auto& Pair : PoolWaiters)
			{
				SendPoolBroadcast(FString::Printf(TEXT("PUBGM|START|%s|%s|%d"), *Pair.Key, *IPs, PoolStartGamePort));
			}
			if (--PoolStartResendLeft <= 0)
			{
				bPoolStartPending = false;
			}
		}
	}

	const bool bKeepGoing = bAdvertising || bSearchInProgress || bHostingPool || bWaitingInPool || bPoolStartPending;
	if (!bKeepGoing)
	{
		bTickerRegistered = false;
	}
	return bKeepGoing;
}

void UOnlineSessionSubsystem::FinishSearch()
{
	bSearchInProgress = false;
	CloseSocket(SearchSocket);

	TArray<FSessionSearchResultInfo> Infos;
	for (int32 i = 0; i < DiscoveryResults.Num(); ++i)
	{
		FSessionSearchResultInfo Info = DiscoveryResults[i].Info;
		Info.SessionIndex = i;
		Info.HostPort = DiscoveryResults[i].Port;
		Info.ConnectIP = PickConnectIP(DiscoveryResults[i].ReplySourceIP, DiscoveryResults[i].CandidateIPs);
		Infos.Add(Info);
	}

	UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Find sessions finished, %d result(s)"), Infos.Num());
	OnFindSessionsComplete.Broadcast(Infos, true);
}

void UOnlineSessionSubsystem::GetLocalIPv4s(TArray<FString>& OutIPs)
{
	ISocketSubsystem* SocketSub = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
	if (!SocketSub)
	{
		return;
	}

	TArray<TSharedPtr<FInternetAddr>> Addrs;
	if (SocketSub->GetLocalAdapterAddresses(Addrs))
	{
		for (const TSharedPtr<FInternetAddr>& Addr : Addrs)
		{
			if (Addr.IsValid() && Addr->GetProtocolType() == FNetworkProtocolTypes::IPv4)
			{
				FString IPStr = Addr->ToString(false);

				const bool bIsApipa = IPStr.StartsWith(TEXT("169.254."));
				if (!IPStr.IsEmpty() && IPStr != TEXT("0.0.0.0") && !bIsApipa && !OutIPs.Contains(IPStr))
				{
					OutIPs.Add(IPStr);
				}
			}
		}
	}

	if (!OutIPs.Contains(TEXT("127.0.0.1")))
	{
		OutIPs.Add(TEXT("127.0.0.1"));
	}
}

FString UOnlineSessionSubsystem::PickConnectIP(const FString& ReplySourceIP, const FString& CandidateIPs)
{
	TArray<FString> LocalIPs;
	GetLocalIPv4s(LocalIPs);

	TArray<FString> Candidates;
	CandidateIPs.ParseIntoArray(Candidates, TEXT(";"));

	bool bPeerIsLocal = ReplySourceIP == TEXT("127.0.0.1") || LocalIPs.Contains(ReplySourceIP);
	if (!bPeerIsLocal)
	{

		for (const FString& IP : Candidates)
		{
			if (IP != TEXT("127.0.0.1") && LocalIPs.Contains(IP))
			{
				bPeerIsLocal = true;
				break;
			}
		}
	}
	if (bPeerIsLocal)
	{
		for (const FString& IP : Candidates)
		{
			if (IP == TEXT("127.0.0.1"))
			{
				return IP;
			}
		}
	}

	for (const FString& IP : Candidates)
	{
		for (const FString& Local : LocalIPs)
		{
			if (IP == Local)
			{
				continue;
			}
			int32 LastDotIP = INDEX_NONE;
			int32 LastDotLocal = INDEX_NONE;
			if (IP.FindChar(TEXT('.'), LastDotIP) && Local.FindChar(TEXT('.'), LastDotLocal))
			{

				int32 Dots = 0;
				int32 Idx = 0;
				bool bSameSubnet = true;
				while (Dots < 3 && Idx < IP.Len() && Idx < Local.Len())
				{
					if (IP[Idx] != Local[Idx])
					{
						bSameSubnet = false;
						break;
					}
					if (IP[Idx] == TEXT('.'))
					{
						++Dots;
					}
					++Idx;
				}
				if (bSameSubnet && Dots == 3)
				{
					return IP;
				}
			}
		}
	}

	if (!ReplySourceIP.IsEmpty())
	{
		return ReplySourceIP;
	}

	return Candidates.Num() > 0 ? Candidates[0] : ReplySourceIP;
}

void UOnlineSessionSubsystem::HandleCreateSessionComplete(FName InSessionName, bool bSuccess)
{
	if (bSuccess && !PendingMapPath.IsEmpty())
	{
		if (UWorld* World = GetGameInstance()->GetWorld())
		{

			FString DesiredShortName = PendingMapPath;
			int32 QueryIdx = INDEX_NONE;
			if (DesiredShortName.FindChar(TEXT('?'), QueryIdx))
			{
				DesiredShortName = DesiredShortName.Left(QueryIdx);
			}
			DesiredShortName = FPackageName::GetShortName(DesiredShortName);

			const FString CurrentMap = UGameplayStatics::GetCurrentLevelName(World);
			const bool bSameMap = CurrentMap.Equals(DesiredShortName, ESearchCase::IgnoreCase);
			const bool bListening = World->GetNetMode() != NM_Standalone;

			if (!bSameMap || !bListening)
			{
				FString TravelURL = PendingMapPath + TEXT("?listen") + PendingExtraOptions;
				World->ServerTravel(TravelURL);
			}
		}
	}
	OnCreateSessionComplete.Broadcast(bSuccess);
}

void UOnlineSessionSubsystem::HandleFindSessionsComplete(bool bSuccess)
{

}

void UOnlineSessionSubsystem::HandleJoinSessionComplete(FName InSessionName, int32 ResultCode)
{

}

FString UOnlineSessionSubsystem::BuildCandidateIPString() const
{
	TArray<FString> LocalIPs;
	GetLocalIPv4s(LocalIPs);
	FString CandidateIPs;
	for (const FString& IP : LocalIPs)
	{
		if (!CandidateIPs.IsEmpty())
		{
			CandidateIPs += TEXT(";");
		}
		CandidateIPs += IP;
	}
	return CandidateIPs;
}

void UOnlineSessionSubsystem::SendPoolBroadcast(const FString& Msg)
{
	EnsureListenSocket();
	if (!AdvertiseSocket)
	{
		return;
	}

	FTCHARToUTF8 MsgUtf8(*Msg);
	BroadcastDatagram(AdvertiseSocket, reinterpret_cast<const uint8*>(MsgUtf8.Get()), MsgUtf8.Length());
}

void UOnlineSessionSubsystem::BroadcastDatagram(FSocket* Socket, const uint8* Data, int32 Len)
{
	ISocketSubsystem* SocketSub = ISocketSubsystem::Get(PLATFORM_SOCKETSUBSYSTEM);
	if (!SocketSub || !Socket)
	{
		return;
	}

	{
		TSharedRef<FInternetAddr> BroadcastAddr = SocketSub->CreateInternetAddr(FNetworkProtocolTypes::IPv4);
		BroadcastAddr->SetBroadcastAddress();
		BroadcastAddr->SetPort(DiscoveryPort);
		int32 Sent = 0;
		Socket->SendTo(Data, Len, Sent, *BroadcastAddr);
	}

	TArray<FString> LocalIPs;
	GetLocalIPv4s(LocalIPs);
	for (const FString& IP : LocalIPs)
	{
		if (IP == TEXT("127.0.0.1"))
		{
			continue;
		}
		int32 LastDot = INDEX_NONE;
		if (!IP.FindLastChar(TEXT('.'), LastDot) || LastDot <= 0)
		{
			continue;
		}
		const FString DirectedBroadcast = IP.Left(LastDot) + TEXT(".255");

		TSharedRef<FInternetAddr> DirectedAddr = SocketSub->CreateInternetAddr(FNetworkProtocolTypes::IPv4);
		bool bValidIp = false;
		DirectedAddr->SetIp(*DirectedBroadcast, bValidIp);
		if (!bValidIp)
		{
			continue;
		}
		DirectedAddr->SetPort(DiscoveryPort);
		int32 Sent = 0;
		Socket->SendTo(Data, Len, Sent, *DirectedAddr);
	}
}

void UOnlineSessionSubsystem::HandlePoolMessage(const FString& Msg, const FString& FromIP)
{
	TArray<FString> Parts;
	Msg.ParseIntoArray(Parts, TEXT("|"));
	if (Parts.Num() < 3)
	{
		return;
	}
	const FString& Verb = Parts[1];

	if (Verb == TEXT("POOL"))
	{

		if (!bHostingPool || bPoolStartPending)
		{
			return;
		}
		int32 MyGamePort = ListenPortOverride;
		int32 MyPlayers = 1;
		if (UWorld* World = GetGameInstance()->GetWorld())
		{
			if (World->URL.Port > 0)
			{
				MyGamePort = World->URL.Port;
			}
			if (World->GetNetMode() != NM_Client)
			{
				MyPlayers = FMath::Max(1, World->GetNumPlayerControllers());
			}
		}
		const int32 TheirPort = FCString::Atoi(*Parts[2]);
		if (TheirPort == MyGamePort)
		{
			return;
		}
		TArray<FString> LocalIPs;
		GetLocalIPv4s(LocalIPs);
		const FString MyIP = LocalIPs.Num() > 0 ? LocalIPs[0] : TEXT("127.0.0.1");
		const FString TheirKey = FString::Printf(TEXT("%s:%d"), *FromIP, TheirPort);
		const FString SelfKey = FString::Printf(TEXT("%s:%d"), *MyIP, MyGamePort);
		if (SelfKey < TheirKey)
		{
			return;
		}
		UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Another pool host %s wins, demoting myself to waiter"), *TheirKey);
		DemotePoolToWaiter(FromIP, TheirPort);
		return;
	}

	if (Verb == TEXT("JOIN") || Verb == TEXT("PING"))
	{

		const bool bJoin = (Verb == TEXT("JOIN"));
		const int32 NeedParts = bJoin ? 6 : 5;
		if (!bHostingPool || Parts.Num() < NeedParts)
		{
			return;
		}
		const FString& PoolIP = bJoin ? Parts[4] : Parts[3];
		const int32 PoolPort = FCString::Atoi(bJoin ? *Parts[5] : *Parts[4]);

		int32 MyGamePort = ListenPortOverride;
		if (UWorld* World = GetGameInstance()->GetWorld())
		{
			if (World->URL.Port > 0)
			{
				MyGamePort = World->URL.Port;
			}
		}
		if (PoolPort != MyGamePort)
		{
			return;
		}
		TArray<FString> LocalIPs;
		GetLocalIPv4s(LocalIPs);
		if (!LocalIPs.Contains(PoolIP))
		{

			UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Pool %s names foreign pool IP %s, accepting by port match (local IPs: %s)"),
				*Verb, *PoolIP, *FString::Join(LocalIPs, TEXT(";")));
		}

		const FString& PartyID = Parts[2];
		const bool bNewWaiter = !PoolWaiters.Contains(PartyID);
		FPoolWaiter& Waiter = PoolWaiters.FindOrAdd(PartyID);
		Waiter.PartyID = PartyID;
		if (bJoin)
		{
			Waiter.NumPlayers = FMath::Max(1, FCString::Atoi(*Parts[3]));
			if (bNewWaiter)
			{
				UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Pool waiter joined, party=%s players=%d (total waiters=%d)"), *PartyID, Waiter.NumPlayers, PoolWaiters.Num());
			}
		}
		Waiter.LastHeardSeconds = FPlatformTime::Seconds();

		SendPoolBroadcast(FString::Printf(TEXT("PUBGM|PONG|%s"), *PartyID));
		return;
	}

	if (Verb == TEXT("LEAVE"))
	{
		if (!bHostingPool || Parts.Num() < 6)
		{
			return;
		}
		PoolWaiters.Remove(Parts[2]);
		return;
	}

	if (Verb == TEXT("PONG"))
	{

		if (bWaitingInPool && Parts[2] == MyPoolPartyID)
		{
			PoolPongSilence = 0.f;
		}
		return;
	}

	if (Verb == TEXT("START"))
	{

		if (bWaitingInPool && Parts.Num() >= 5 && Parts[2] == MyPoolPartyID)
		{
			bWaitingInPool = false;
			ShutdownListenSocketIfIdle();
			TravelToMatchAsWaiter(FromIP, Parts[3], FCString::Atoi(*Parts[4]));
		}
		return;
	}

	if (Verb == TEXT("CANCEL"))
	{

		if (bWaitingInPool && Parts[2] == MyPoolPartyID)
		{
			bWaitingInPool = false;
			ShutdownListenSocketIfIdle();
			OnPoolMatchCancelled.Broadcast();
		}
		return;
	}
}

void UOnlineSessionSubsystem::JoinMatchPool(const FString& PoolIP, int32 PoolGamePort, int32 PartyPlayers)
{

	bWaitingInPool = false;

	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		MyPoolPartyID = SessionSub->GetOrCreatePersonalPartyID().ToString();
	}
	if (MyPoolPartyID.IsEmpty())
	{
		MyPoolPartyID = FGuid::NewGuid().ToString();
	}

	MyPoolPartyPlayers = FMath::Max(1, PartyPlayers);
	PoolHostIP = PoolIP;
	PoolHostGamePort = PoolGamePort;
	PoolPingElapsed = 0.f;
	PoolPongSilence = 0.f;
	bWaitingInPool = true;

	EnsureListenSocket();
	EnsureTicker();

	SendPoolBroadcast(FString::Printf(TEXT("PUBGM|JOIN|%s|%d|%s|%d"), *MyPoolPartyID, MyPoolPartyPlayers, *PoolHostIP, PoolHostGamePort));
	UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Joined match pool %s:%d as party %s (%d players)"), *PoolHostIP, PoolGamePort, *MyPoolPartyID, MyPoolPartyPlayers);
}

void UOnlineSessionSubsystem::LeaveMatchPool()
{
	if (!bWaitingInPool)
	{
		return;
	}
	SendPoolBroadcast(FString::Printf(TEXT("PUBGM|LEAVE|%s|%s|%d"), *MyPoolPartyID, *PoolHostIP, PoolHostGamePort));
	bWaitingInPool = false;
	ShutdownListenSocketIfIdle();
	UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Left match pool"));
}

void UOnlineSessionSubsystem::StartPoolHosting()
{
	PoolWaiters.Empty();
	bPoolStartPending = false;
	bHostingPool = true;
	EnsureListenSocket();
	EnsureTicker();
}

void UOnlineSessionSubsystem::StopPoolHosting(bool bNotifyWaiters)
{
	if (!bHostingPool)
	{
		return;
	}
	if (bNotifyWaiters)
	{
		for (const auto& Pair : PoolWaiters)
		{
			SendPoolBroadcast(FString::Printf(TEXT("PUBGM|CANCEL|%s"), *Pair.Key));
		}
	}
	bHostingPool = false;
	bPoolStartPending = false;
	PoolWaiters.Empty();
	ShutdownListenSocketIfIdle();
}

int32 UOnlineSessionSubsystem::GetPoolWaitingPlayerCount() const
{
	int32 Total = 0;
	for (const auto& Pair : PoolWaiters)
	{
		Total += Pair.Value.NumPlayers;
	}
	return Total;
}

int32 UOnlineSessionSubsystem::GetPoolWaitingPartyCount() const
{
	return PoolWaiters.Num();
}

void UOnlineSessionSubsystem::DemotePoolToWaiter(const FString& HostIP, int32 HostGamePort)
{

	int32 MyPlayers = 1;
	if (UWorld* World = GetGameInstance()->GetWorld())
	{
		if (World->GetNetMode() != NM_Client)
		{
			MyPlayers = FMath::Max(1, World->GetNumPlayerControllers());
		}

		if (ALobbyGameMode* LobbyMode = World->GetAuthGameMode<ALobbyGameMode>())
		{
			LobbyMode->DemoteFromPoolHost();
		}
	}

	StopPoolHosting(false);
	StopAdvertising();
	JoinMatchPool(HostIP, HostGamePort, MyPlayers);
}

void UOnlineSessionSubsystem::NotifyPoolMatchStart(int32 GamePort)
{
	if (!bHostingPool)
	{
		return;
	}

	bPoolStartPending = true;
	PoolStartResendLeft = 3;
	PoolStartResendElapsed = 0.25f;
	PoolStartGamePort = GamePort;
	bHostingPool = false;
	UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Pool match start, notifying %d waiter parties"), PoolWaiters.Num());
}

void UOnlineSessionSubsystem::TravelToMatchAsWaiter(const FString& FromIP, const FString& CandidateIPs, int32 Port)
{
	const FString ConnectIP = PickConnectIP(FromIP, CandidateIPs);
	const FString ConnectString = FString::Printf(TEXT("%s:%d"), *ConnectIP, Port);
	UE_LOG(LogTemp, Log, TEXT("PUBGLAN: Pool match started, traveling to %s"), *ConnectString);

	UWorld* World = GetGameInstance()->GetWorld();
	if (!World)
	{
		return;
	}

	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		if (AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(It->Get()))
		{
			if (!GPC->IsLocalController())
			{
				GPC->Client_TravelToAddress(ConnectString);
			}
		}
	}

	TWeakObjectPtr<UOnlineSessionSubsystem> WeakThis(this);
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([WeakThis, ConnectString](float) -> bool
	{
		if (WeakThis.IsValid())
		{
			if (APlayerController* PC = WeakThis->GetGameInstance()->GetFirstLocalPlayerController())
			{
				PC->ClientTravel(ConnectString, TRAVEL_Absolute);
			}
		}
		return false;
	}), 0.35f);
}
