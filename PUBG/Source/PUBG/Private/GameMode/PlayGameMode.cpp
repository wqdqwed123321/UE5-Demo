#include "GameMode/PlayGameMode.h"

#include "Actor/ZoneManager.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerStart.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "PlayerState/GlobalPlayerState.h"
#include "PlayerController/GlobalPlayerController.h"
#include "Character/PlayerCharacter.h"
#include "EngineUtils.h"

void APlayGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	TeamByParty.Empty();

	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		ExpectedMatchPlayers = SessionSub->GetExpectedMatchPlayers();
	}

	if (UOnlineSessionSubsystem* Oss = GetGameInstance()->GetSubsystem<UOnlineSessionSubsystem>())
	{
		Oss->StopAdvertising();
	}
}

void APlayGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (AGlobalPlayerState* PS = NewPlayer->GetPlayerState<AGlobalPlayerState>())
	{
		AssignTeam(PS);
		NextPlayerSlot++;
	}
}

void APlayGameMode::AssignTeam(AGlobalPlayerState* PlayerState)
{
	if (!PlayerState) return;

	if (PlayerState->GetTeamId() != FGenericTeamId::NoTeam)
	{
		UE_LOG(LogTemp, Log, TEXT("PUBGTeam: %s 已分配 team %d, 跳过重复分配"), *PlayerState->GetPlayerName(), (int32)PlayerState->GetTeamId().GetId());
		return;
	}

	const FString MapName = GetWorld() ? GetWorld()->GetMapName() : FString();
	if (MapName.Contains(TEXT("Untitled")))
	{
		PlayerState->SetTeamId(FGenericTeamId(1));
		UE_LOG(LogTemp, Log, TEXT("PUBGTeam: %s 测试图 -> 强制 team 1"), *PlayerState->GetPlayerName());
		return;
	}

	FGuid PartyID = FGuid();
	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		PartyID = SessionSub->GetPartyIDForPlayer(PlayerState->GetPlayerName());
	}
	if (!PartyID.IsValid())
	{
		PartyID = PlayerState->GetPartyID();
	}
	if (!PartyID.IsValid())
	{
		PartyID = FGuid::NewGuid();
	}
	PlayerState->SetPartyID(PartyID);

	if (const uint8* ExistingTeam = TeamByParty.Find(PartyID))
	{
		PlayerState->SetTeamId(FGenericTeamId(*ExistingTeam));
		UE_LOG(LogTemp, Log, TEXT("PUBGTeam: %s PartyID=%s -> existing team %d"), *PlayerState->GetPlayerName(), *PartyID.ToString(), (int32)*ExistingTeam);
		return;
	}

	const uint8 NewTeam = static_cast<uint8>(1 + NextTeamIndex);
	NextTeamIndex++;
	TeamByParty.Add(PartyID, NewTeam);
	PlayerState->SetTeamId(FGenericTeamId(NewTeam));
	UE_LOG(LogTemp, Log, TEXT("PUBGTeam: %s PartyID=%s -> new team %d"), *PlayerState->GetPlayerName(), *PartyID.ToString(), (int32)NewTeam);
}

void APlayGameMode::ReassignTeam(AGlobalPlayerState* PlayerState)
{
	if (!PlayerState) return;

	if (PlayerState->GetTeamId() == FGenericTeamId::NoTeam)
	{
		AssignTeam(PlayerState);
		return;
	}

	const FGuid PartyID = PlayerState->GetPartyID();
	if (!PartyID.IsValid()) return;

	if (const uint8* ExistingTeam = TeamByParty.Find(PartyID))
	{
		const uint8 CurrentTeam = PlayerState->GetTeamId().GetId();
		PlayerState->SetTeamId(FGenericTeamId(*ExistingTeam));
		UE_LOG(LogTemp, Log, TEXT("PUBGTeam: %s PartyID=%s -> merged team %d (was %d)"), *PlayerState->GetPlayerName(), *PartyID.ToString(), (int32)*ExistingTeam, (int32)CurrentTeam);
		return;
	}

	TeamByParty.Add(PartyID, PlayerState->GetTeamId().GetId());
	UE_LOG(LogTemp, Log, TEXT("PUBGTeam: %s PartyID=%s -> keep team %d"), *PlayerState->GetPlayerName(), *PartyID.ToString(), (int32)PlayerState->GetTeamId().GetId());
}

AActor* APlayGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	TArray<AActor*> AllStarts;
	UGameplayStatics::GetAllActorsOfClass(this, APlayerStart::StaticClass(), AllStarts);
	if (AllStarts.Num() == 0)
	{
		return Super::ChoosePlayerStart_Implementation(Player);
	}

	TArray<AActor*> FreeStarts;
	for (AActor* Start : AllStarts)
	{
		if (!Start || UsedPlayerStarts.Contains(Start))
		{
			continue;
		}

		bool bOccupied = false;
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			APawn* OtherPawn = (It->Get()) ? It->Get()->GetPawn() : nullptr;
			if (OtherPawn && FVector::DistSquared(OtherPawn->GetActorLocation(), Start->GetActorLocation()) < FMath::Square(200.f))
			{
				bOccupied = true;
				break;
			}
		}
		if (!bOccupied)
		{
			FreeStarts.Add(Start);
		}
	}

	TArray<AActor*>& Pool = (FreeStarts.Num() > 0) ? FreeStarts : AllStarts;
	AActor* Chosen = Pool[FMath::RandRange(0, Pool.Num() - 1)];
	UsedPlayerStarts.Add(Chosen);
	return Chosen;
}

void APlayGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (UOnlineSessionSubsystem* Oss = GetGameInstance()->GetSubsystem<UOnlineSessionSubsystem>())
	{
		int32 GamePort = 7777;
		if (GetWorld()->URL.Port > 0)
		{
			GamePort = GetWorld()->URL.Port;
		}
		Oss->NotifyPoolMatchStart(GamePort);
	}

	GetWorldTimerManager().SetTimer(WinCheckTimer, this, &APlayGameMode::CheckWinCondition, 2.f, true, 10.f);
}

void APlayGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (UWorld* World = GetWorld())
	{
		for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
		{
			APlayerController* PC = It->Get();
			APawn* Pawn = PC ? PC->GetPawn() : nullptr;
			if (Pawn && Pawn->GetActorLocation().Z < RespawnBelowZ)
			{
				RespawnFromVoid(Pawn);
			}
		}
	}
}

APawn* APlayGameMode::SpawnDefaultPawnAtTransform_Implementation(AController* NewPlayer, const FTransform& SpawnTransform)
{
	FActorSpawnParameters SpawnInfo;
	SpawnInfo.Instigator = GetInstigator();
	SpawnInfo.ObjectFlags |= RF_Transient;

	SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	UClass* PawnClass = GetDefaultPawnClassForController(NewPlayer);
	APawn* ResultPawn = GetWorld()->SpawnActor<APawn>(PawnClass, SpawnTransform, SpawnInfo);
	if (!ResultPawn)
	{
		UE_LOG(LogGameMode, Warning, TEXT("SpawnDefaultPawnAtTransform: Couldn't spawn Pawn of type %s at %s"), *GetNameSafe(PawnClass), *SpawnTransform.ToHumanReadableString());
	}
	return ResultPawn;
}

void APlayGameMode::RespawnFromVoid(APawn* Pawn)
{
	if (!Pawn) return;

	AActor* StartSpot = FindPlayerStart(Pawn->GetController());
	const FVector RespawnLocation = StartSpot ? StartSpot->GetActorLocation() + FVector(0.f, 0.f, RespawnHeightOffset) : FVector::ZeroVector;
	const FRotator RespawnRotation = StartSpot ? StartSpot->GetActorRotation() : FRotator::ZeroRotator;

	Pawn->TeleportTo(RespawnLocation, RespawnRotation);
	if (AController* PawnController = Pawn->GetController())
	{
		PawnController->SetControlRotation(RespawnRotation);
	}
	if (ACharacter* Character = Cast<ACharacter>(Pawn))
	{
		if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
		{
			Movement->Velocity = FVector::ZeroVector;
			Movement->SetMovementMode(MOVE_Walking);
		}
	}
}

void APlayGameMode::NotifyPlayerEliminated(AGlobalPlayerState* PlayerState)
{
	if (!PlayerState) return;

	EliminatedPlayers.Add(PlayerState);
	UE_LOG(LogTemp, Log, TEXT("PUBGPlay: %s 离开比赛，按淘汰处理"), *PlayerState->GetPlayerName());
	CheckWinCondition();
}

void APlayGameMode::CheckWinCondition()
{
	if (bMatchEnded || !GetWorld()) return;

	TMap<uint8, int32> AliveByTeam;
	int32 AliveTotal = 0;
	int32 PlayerIndex = 0;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		AGlobalPlayerState* PS = PC ? PC->GetPlayerState<AGlobalPlayerState>() : nullptr;
		APlayerCharacter* Char = PC ? Cast<APlayerCharacter>(PC->GetPawn()) : nullptr;
		if (!PS || !Char)
		{
			++PlayerIndex;
			continue;
		}
		if (EliminatedPlayers.Contains(PS))
		{
			++PlayerIndex;
			continue;
		}

		if (Char->GetLifeState() != ECharacterLifeState::Dead)
		{
			uint8 TeamKey = PS->GetTeamId().GetId();
			if (TeamKey == FGenericTeamId::NoTeam.GetId())
			{
				TeamKey = static_cast<uint8>(200 + PlayerIndex % 50);
			}

			AliveByTeam.FindOrAdd(TeamKey)++;
			AliveTotal++;
		}
		++PlayerIndex;
	}

	UE_LOG(LogTemp, Log, TEXT("PUBGPlay: win-check alive=%d teams=%d joined=%d/%d"), AliveTotal, AliveByTeam.Num(), NextPlayerSlot, ExpectedMatchPlayers);

	if (!bAllExpectedPlayersJoined)
	{
		if (NextPlayerSlot < ExpectedMatchPlayers) return;
		bAllExpectedPlayersJoined = true;
	}

	if (AliveTotal <= 0 || AliveByTeam.Num() != 1) return;

	bMatchEnded = true;
	GetWorldTimerManager().ClearTimer(WinCheckTimer);
	const uint8 WinTeamId = AliveByTeam.begin().Key();

	UE_LOG(LogTemp, Log, TEXT("PUBGPlay: match ended, team %d wins"), (int32)WinTeamId);

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(It->Get());
		if (!PC) continue;
		AGlobalPlayerState* PS = PC->GetPlayerState<AGlobalPlayerState>();
		const bool bWinner = PS && !EliminatedPlayers.Contains(PS) && PS->GetTeamId().GetId() == WinTeamId;
		PC->Client_MatchResult(bWinner);
	}

	GetWorldTimerManager().SetTimer(ReturnLobbyTimer, this, &APlayGameMode::ReturnEveryoneToLobby, ReturnToLobbyDelay, false);
}

void APlayGameMode::ReturnEveryoneToLobby()
{
	UWorld* World = GetWorld();
	if (!World) return;

	UE_LOG(LogTemp, Log, TEXT("PUBGPlay: match ended, returning everyone to lobby (%s)"), *LobbyMapURL);
	World->ServerTravel(LobbyMapURL, false);
}

