// Fill out your copyright notice in the Description page of Project Settings.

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
#include "GameMode/PUBGGameHUD.h"

APlayGameMode::APlayGameMode()
{
	HUDClass = APUBGGameHUD::StaticClass();
}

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
		return;
	}

	const FString MapName = GetWorld() ? GetWorld()->GetMapName() : FString();
	if (MapName.Contains(TEXT("Untitled")))
	{
		PlayerState->SetTeamId(FGenericTeamId(1));
		return;
	}

	FGuid PartyID = FGuid();
	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		PartyID = SessionSub->GetPartyIDForPlayer(UMatchSessionSubsystem::GetPlayerKey(PlayerState));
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
		return;
	}

	const uint8 NewTeam = static_cast<uint8>(1 + NextTeamIndex);
	NextTeamIndex++;
	TeamByParty.Add(PartyID, NewTeam);
	PlayerState->SetTeamId(FGenericTeamId(NewTeam));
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

	const uint8 CurrentTeam = PlayerState->GetTeamId().GetId();
	if (!TeamByParty.Contains(PartyID))
	{
		TeamByParty.Add(PartyID, CurrentTeam);
	}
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

	GetWorldTimerManager().SetTimer(WinCheckTimer, this, &APlayGameMode::CheckWinCondition, 2.f, true, 3.f);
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
	CheckWinCondition();
}

uint16 APlayGameMode::MakeTeamKey(const AGlobalPlayerState* PS, int32 Index)
{
	if (!PS) return 65535;

	const FGuid PartyId = PS->GetPartyID();
	if (PartyId.IsValid())
	{
		return static_cast<uint16>(1000 + GetTypeHash(PartyId) % 30000);
	}

	const FGenericTeamId TeamId = PS->GetTeamId();
	if (TeamId.GetId() != FGenericTeamId::NoTeam.GetId())
	{
		return TeamId.GetId();
	}

	return static_cast<uint16>(40000 + Index % 50);
}

void APlayGameMode::CheckWinCondition()
{
	if (bMatchEnded || !GetWorld()) return;

	TMap<uint16, int32> AliveByTeam;
	int32 AliveTotal = 0;
	int32 PlayerIndex = 0;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		AGlobalPlayerState* PS = PC ? PC->GetPlayerState<AGlobalPlayerState>() : nullptr;
		if (!PS)
		{
			++PlayerIndex;
			continue;
		}

		const uint16 TeamKey = APlayGameMode::MakeTeamKey(PS, PlayerIndex);
		SeenTeamKeys.Add(TeamKey);

		APlayerCharacter* Char = Cast<APlayerCharacter>(PC->GetPawn());
		if (!Char || EliminatedPlayers.Contains(PS))
		{
			++PlayerIndex;
			continue;
		}

		if (Char->GetLifeState() != ECharacterLifeState::Dead)
		{
			AliveByTeam.FindOrAdd(TeamKey)++;
			AliveTotal++;
		}
		++PlayerIndex;
	}


	if (SeenTeamKeys.Num() < 2) return;

	if (AliveByTeam.Num() > 1) return;

	uint16 WinTeamId = 0;
	if (AliveByTeam.Num() == 1)
	{
		WinTeamId = AliveByTeam.begin().Key();
		bHasLastAliveTeam = true;
		LastAliveTeamId = WinTeamId;
	}
	else if (bHasLastAliveTeam)
	{
		WinTeamId = LastAliveTeamId;
	}
	else
	{
		return;
	}

	bMatchEnded = true;
	GetWorldTimerManager().ClearTimer(WinCheckTimer);


	const bool bAllEliminated = AliveByTeam.Num() == 0;

	int32 WinnerIndex = 0;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(It->Get());
		AGlobalPlayerState* PS = PC ? PC->GetPlayerState<AGlobalPlayerState>() : nullptr;
		const bool bSameTeam = PS && APlayGameMode::MakeTeamKey(PS, WinnerIndex) == WinTeamId;
		const bool bWinner = bSameTeam && (bAllEliminated || !EliminatedPlayers.Contains(PS));
		if (PC) PC->Client_MatchResult(bWinner);
		++WinnerIndex;
	}

	GetWorldTimerManager().SetTimer(ReturnLobbyTimer, this, &APlayGameMode::ReturnEveryoneToLobby, ReturnToLobbyDelay, false);
}

void APlayGameMode::ReturnEveryoneToLobby()
{
	UWorld* World = GetWorld();
	if (!World) return;


	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		if (AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(It->Get()))
		{
			PC->Client_ReturnToOwnLobby(TEXT("MatchEnded"));
		}
	}
}
