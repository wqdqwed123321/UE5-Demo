// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerController/GlobalPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "Mass/MassCrowdSubsystem.h"
#include "PUBGGameplayTag.h"
#include "Blueprint/UserWidget.h"
#include "CommonActivatableWidget/ActivatableWidget_KillMessage.h"
#include "CommonActivatableWidget/ActivatableWidget_DeathScreen.h"
#include "CommonActivatableWidget/ActivatableWidget_SearchingMatch.h"
#include "CommonActivatableWidget/ActivatableWidget_Chat.h"
#include "CommonActivatableWidget/ActivatableWidget_SystemMenu.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "CommonUserWidget/GameCommonUserWidget.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "GameMode/LobbyGameMode.h"
#include "GameMode/PlayGameMode.h"
#include "Actor/SpectatorCameraActor.h"
#include "Character/PlayerCharacter.h"
#include "PlayerState/GlobalPlayerState.h"
#include "GameFramework/GameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "EngineUtils.h"

bool AGlobalPlayerController::IsZombieMode() const
{
	return UGameplayStatics::GetCurrentLevelName(this) == TEXT("Test");
}

void AGlobalPlayerController::OnEnterPressed()
{
}

void AGlobalPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (!IsLocalController()) return;

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->RemoveMappingContext(IMC_Character);
		Subsystem->AddMappingContext(IMC_Character, 0);
	}

	if (InputComponent)
	{
		FInputKeyBinding& EscapeBinding = InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &AGlobalPlayerController::OnEscapePressed);
		EscapeBinding.bExecuteWhenPaused = true;
		EscapeBinding.bConsumeInput = false;

		FInputKeyBinding& EnterBinding = InputComponent->BindKey(EKeys::Enter, IE_Pressed, this, &AGlobalPlayerController::OnEnterPressed);
		EnterBinding.bConsumeInput = IsZombieMode();

		FInputKeyBinding& RmbBinding = InputComponent->BindKey(EKeys::RightMouseButton, IE_Pressed, this, &AGlobalPlayerController::OnSpectateRightClick);
		RmbBinding.bConsumeInput = false;

		FInputKeyBinding& TabBinding = InputComponent->BindKey(EKeys::Tab, IE_Pressed, this, &AGlobalPlayerController::OnSpectateToggleBackpack);
		TabBinding.bConsumeInput = false;
	}
}

void AGlobalPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController()) return;

	if (UOnlineSessionSubsystem* OnlineSub = UOnlineSessionSubsystem::Get(this))
	{
		if (!OnlineSub->GetPlayerName().IsEmpty())
		{
			Server_SetPlayerName(OnlineSub->GetPlayerName());
		}
	}

	if (!PrimaryLayoutClass) return;

	UGameCommonUserWidget* PrimaryLayout = CreateWidget<UGameCommonUserWidget>(this, PrimaryLayoutClass);
	if (!PrimaryLayout) return;
	PrimaryLayout->AddToViewport();

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub) return;
	UISub->RegisterCreatedPrimaryLayoutWidget(PrimaryLayout);

	const bool bInLobby = UGameplayStatics::GetCurrentLevelName(this) == TEXT("L_Lobby");
	UISub->SetMatchHUDVisible(true);

	if (!InitialHudClass.IsNull())
	{
		UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Hud, InitialHudClass, [](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget){});
	}

	if (bInLobby)
	{
		if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
		{
			if (SessionSub->ConsumePendingWaitingRoom())
			{
				static const FSoftClassPath WaitingRoomPath(TEXT("/Game/PUBG/Blueprint/UI/WBP_ActivatableWidget_WaitingRoom.WBP_ActivatableWidget_WaitingRoom_C"));
				UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Menu, TSoftClassPtr<UBaseCommonActivatableWidget>(WaitingRoomPath),
					[](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget) {});
			}
			else if (SessionSub->ConsumePendingMatchPool())
			{

				Client_MatchmakingStarted(0.f);
			}
			else
			{

				FString LeaderName;
				bool bAmLeader = false;
				if (SessionSub->ConsumePendingRejoinParty(LeaderName, bAmLeader))
				{
					if (bAmLeader)
					{
						if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
						{
							Oss->CreateGameSession(TEXT("/Game/PUBG/Level/L_Lobby"), SessionSub->GetRoomMaxPlayers(), true, false);
						}
						static const FSoftClassPath WaitingRoomPath(TEXT("/Game/PUBG/Blueprint/UI/WBP_ActivatableWidget_WaitingRoom.WBP_ActivatableWidget_WaitingRoom_C"));
						UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Menu, TSoftClassPtr<UBaseCommonActivatableWidget>(WaitingRoomPath),
							[](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget) {});
					}
					else
					{
						PendingRejoinLeaderName = LeaderName;
						GetWorldTimerManager().SetTimer(RejoinTimer, this, &AGlobalPlayerController::TryRejoinParty, 1.0f, true, 0.2f);
					}
				}
				else if (SessionSub->HasPartyToRestore())
				{
					SessionSub->ClearPersistentParty();
					SessionSub->ResetPersonalPartyID();
				}
			}
		}
	}
}

void AGlobalPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	SpectatePhase = EDeathSpectatePhase::None;
	FollowTarget = nullptr;
	GetWorldTimerManager().ClearTimer(AutoReturnToLobbyTimer);
	if (SpectatorCam)
	{
		SpectatorCam->Destroy();
		SpectatorCam = nullptr;
	}
}

void AGlobalPlayerController::Server_SetPlayerName_Implementation(const FString& InPlayerName)
{
	if (AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>())
	{
		PS->SetPlayerName(InPlayerName);
		if (APlayGameMode* PlayMode = GetWorld() ? GetWorld()->GetAuthGameMode<APlayGameMode>() : nullptr)
		{
			PlayMode->AssignTeam(PS);
		}
	}
}

AGlobalPlayerState* AGlobalPlayerController::GetViewedPlayerState() const
{
	if (APlayerCharacter* Target = GetSpectateTarget())
	{
		if (AGlobalPlayerState* TargetPS = Target->GetPlayerState<AGlobalPlayerState>())
		{
			return TargetPS;
		}
	}
	return GetPlayerState<AGlobalPlayerState>();
}

void AGlobalPlayerController::Client_MatchmakingStarted_Implementation(float CountdownDuration)
{

	if (IsValid(ActiveSearchingWidget) && ActiveSearchingWidget->IsActivated())
	{
		if (UActivatableWidget_SearchingMatch* SearchingWidget = Cast<UActivatableWidget_SearchingMatch>(ActiveSearchingWidget))
		{
			SearchingWidget->SetCountdownDuration(CountdownDuration);
		}
		return;
	}

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub || SearchingMatchWidgetClass.IsNull()) return;

	UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Menu, SearchingMatchWidgetClass,
		[this, CountdownDuration](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget)
		{
			if (State == EAsyncPushWidgetState::AfterPush)
			{
				ActiveSearchingWidget = Widget;
				if (UActivatableWidget_SearchingMatch* SearchingWidget = Cast<UActivatableWidget_SearchingMatch>(Widget))
				{
					SearchingWidget->SetCountdownDuration(CountdownDuration);
				}
			}
		});
}

void AGlobalPlayerController::Server_RequestStartMatch_Implementation()
{
	if (UWorld* World = GetWorld())
	{
		if (ALobbyGameMode* LobbyMode = World->GetAuthGameMode<ALobbyGameMode>())
		{

			if (LobbyMode->CanStartMatch())
			{
				LobbyMode->StartMatchmaking();

				Client_MatchmakingStarted(0.f);
			}
		}
	}
}

void AGlobalPlayerController::Client_MatchmakingEnded_Implementation()
{
	if (ActiveSearchingWidget)
	{
		ActiveSearchingWidget->DeactivateWidget();
		ActiveSearchingWidget = nullptr;
	}
}

void AGlobalPlayerController::Client_SystemMessage_Implementation(const FString& Message)
{
	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_Chat* ChatWidget = UISub->GetEmbeddedWidget<UActivatableWidget_Chat>())
		{
			ChatWidget->AddSystemLine(FText::FromString(Message));
		}
	}
}

void AGlobalPlayerController::Client_ReturnToOwnLobby_Implementation(const FString& Reason)
{	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		SessionSub->ConsumePendingMatchPool();

		const bool bRemoveParty = Reason == TEXT("Kicked") || Reason == TEXT("Disbanded");
		bool bKeepParty = false;
		if (!bRemoveParty)
		{
			if (AGlobalPlayerState* MyPS = GetPlayerState<AGlobalPlayerState>())
			{
				const FGuid ReplicatedPartyID = MyPS->GetPartyID();
				const FGuid LocalPartyID = ReplicatedPartyID.IsValid() ? ReplicatedPartyID : SessionSub->GetOrCreatePersonalPartyID();
				const FGenericTeamId LocalTeamID = MyPS->GetTeamId();
				if (LocalPartyID.IsValid() || LocalTeamID != FGenericTeamId::NoTeam)
				{
					FString LeaderName;
					FGuid LeaderPartyID;
					TArray<FPartyMemberSnapshot> PartySnapshot;
					if (AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr)
					{
						for (APlayerState* PS : GS->PlayerArray)
						{
							if (AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS))
							{
								const bool bSameParty = LocalPartyID.IsValid() && GPS->GetPartyID() == LocalPartyID;
								const bool bSameTeam = LocalTeamID != FGenericTeamId::NoTeam && GPS->GetTeamId() == LocalTeamID;
								if (bSameParty || bSameTeam)
								{
									FPartyMemberSnapshot& Snapshot = PartySnapshot.AddDefaulted_GetRef();
									Snapshot.PlayerName = GPS->GetPlayerName();
									Snapshot.PlayerId = GPS->GetPlayerId();
									Snapshot.bIsLeader = GPS->IsPartyLeader();
									if (Snapshot.bIsLeader)
									{
										LeaderName = Snapshot.PlayerName;
										LeaderPartyID = GPS->GetPartyID();
									}
								}
							}
						}
					}

					if (LeaderName.IsEmpty() && PartySnapshot.Num() > 1)
					{
						FString BestName;
						for (const FPartyMemberSnapshot& Member : PartySnapshot)
						{
							if (BestName.IsEmpty() || Member.PlayerName < BestName)
							{
								BestName = Member.PlayerName;
							}
						}
						LeaderName = BestName;
					}

					if (!LocalPartyID.IsValid() && LeaderPartyID.IsValid())
					{
						SessionSub->SetPersonalPartyID(LeaderPartyID);
					}
					const bool bAmLeaderNow = !LeaderName.IsEmpty() && LeaderName == MyPS->GetPlayerName();
					SessionSub->RememberParty(LeaderName, bAmLeaderNow, PartySnapshot);
					if (LeaderName.IsEmpty() && SessionSub->HasPartyToRestore())
					{
						LeaderName = SessionSub->GetPersistentPartyLeaderName();
					}
					if (LeaderName.IsEmpty() && MyPS->IsPartyLeader())
					{
						LeaderName = MyPS->GetPlayerName();
					}

					bKeepParty = PartySnapshot.Num() > 1 || SessionSub->HasPartyToRestore();
					const bool bAmLeaderFinal = !LeaderName.IsEmpty() && LeaderName == MyPS->GetPlayerName();
					if (bKeepParty && !LeaderName.IsEmpty())
					{
						SessionSub->SetPendingRejoinParty(LeaderName, bAmLeaderFinal);
					}
					else
					{
						bKeepParty = false;
					}
				}
			}
		}
		if (!bKeepParty)
		{
			SessionSub->ResetPersonalPartyID();
		}
	}
	if (IsZombieMode() && GetWorld() && GetWorld()->GetNetMode() == NM_Standalone)
	{
		UGameplayStatics::SetGamePaused(this, false);
		UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/PUBG/Level/L_Lobby")), true,
			TEXT("game=/Game/PUBG/Blueprint/BP_LobbyGameMode"));
		return;
	}
	if (UOnlineSessionSubsystem* OnlineSub = UOnlineSessionSubsystem::Get(this))
	{
		OnlineSub->LeaveGameSession();
	}

	bInMatchWaiting = false;
	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		UISub->SetMatchHUDVisible(true);
	}

	const FString LobbyOptions = TEXT("game=/Game/PUBG/Blueprint/BP_LobbyGameMode.BP_LobbyGameMode_C");
	const bool bWasServer = GetNetMode() != NM_Client;
	if (bWasServer)
	{
		FTimerHandle HostLobbyTravelTimer;
		GetWorldTimerManager().SetTimer(HostLobbyTravelTimer, FTimerDelegate::CreateWeakLambda(this, [this, LobbyOptions]()
		{
			UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/PUBG/Level/L_Lobby")), true, LobbyOptions + TEXT("?listen"));
		}), 1.f, false);
	}
	else
	{
		UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/PUBG/Level/L_Lobby")), true, LobbyOptions);
	}
}

void AGlobalPlayerController::Client_ArmLobbyWaitingRoom_Implementation()
{
	if (UMatchSessionSubsystem* SessionSub = GetGameInstance() ? GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>() : nullptr)
	{
		SessionSub->SetPendingWaitingRoom(true);
	}
}

void AGlobalPlayerController::Server_RequestKickPlayer_Implementation(int32 PlayerId)
{
	AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>();
	ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr;
	if (PS && PS->IsPartyLeader() && LobbyMode)
	{
		LobbyMode->KickPlayerById(PlayerId);
	}
}

void AGlobalPlayerController::Server_RequestTransferLeader_Implementation(int32 PlayerId)
{
	AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>();
	ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr;
	if (PS && PS->IsPartyLeader() && LobbyMode)
	{
		LobbyMode->TransferPartyLeader(PlayerId);
	}
}

void AGlobalPlayerController::Client_KillMessage_Implementation(const FString& KillerName, const FString& VictimName, const FString& WeaponName, bool bKnock, bool bFriendlyFire, int32 KillCount, EKillMessageRole InRole, bool bZoneDeath)
{
	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_KillMessage* Msg = UISub->GetEmbeddedWidget<UActivatableWidget_KillMessage>())
		{
			Msg->InitMessage(KillerName, VictimName, WeaponName, bKnock, bFriendlyFire, KillCount, InRole, false, bZoneDeath);
		}
	}
}

void AGlobalPlayerController::Client_PlaySoundAtLocation_Implementation(USoundBase* Sound, FVector Location)
{
	if (Sound && GetWorld())
	{
		UGameplayStatics::PlaySoundAtLocation(this, Sound, Location);
	}
}

void AGlobalPlayerController::Client_ZombieKillMessage_Implementation(const FString& WeaponName, int32 KillCount)
{
	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_KillMessage* Msg = UISub->GetEmbeddedWidget<UActivatableWidget_KillMessage>())
		{
			Msg->InitMessage(FString(), NSLOCTEXT("PUBG", "KML_Zombie", "一个丧尸").ToString(), WeaponName, false, false, KillCount, EKillMessageRole::Killer, true, false);
		}
	}
}

void AGlobalPlayerController::StartDeathCamSequence()
{
	if (!IsLocalController() || SpectatePhase != EDeathSpectatePhase::None) return;

	APawn* MyPawn = GetPawn();
	if (!MyPawn || !GetWorld()) return;

	if (APlayerCharacter* MyChar = Cast<APlayerCharacter>(MyPawn))
	{
		bHadLivingTeammate = MyChar->HasLivingTeammate();
	}
	if (const APlayerState* PS = GetPlayerState<APlayerState>())
	{
		CachedPlayerName = PS->GetPlayerName();
	}

	CorpseFocus = MyPawn->GetActorLocation();

	FVector StartLoc;
	FRotator StartRot;
	GetPlayerViewPoint(StartLoc, StartRot);

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpectatorCam = GetWorld()->SpawnActor<ASpectatorCameraActor>(StartLoc, StartRot, SpawnParams);
	if (!SpectatorCam)
	{
		ShowDeathScreen();
		GetWorldTimerManager().SetTimer(AutoReturnToLobbyTimer, this, &AGlobalPlayerController::AutoReturnToLobby, AutoReturnToLobbyTime, false);
		return;
	}

	DeathCamStart = StartLoc;
	DeathCamElapsed = 0.f;
	SpectatePhase = EDeathSpectatePhase::DeathCam;

	SetViewTargetWithBlend(SpectatorCam, 0.5f, EViewTargetBlendFunction::VTBlend_Cubic);
}

void AGlobalPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!IsLocalController() || SpectatePhase == EDeathSpectatePhase::None || !SpectatorCam) return;

	if (SpectatePhase == EDeathSpectatePhase::DeathCam)
	{
		DeathCamElapsed += DeltaSeconds;
		const float Alpha = FMath::Clamp(DeathCamElapsed / DeathCamDuration, 0.f, 1.f);
		const float Ease = Alpha * Alpha * (3.f - 2.f * Alpha);

		const FVector NewLoc = DeathCamStart + FVector(0.f, 0.f, DeathCamRise * Ease);
		SpectatorCam->SetActorLocation(NewLoc);
		SpectatorCam->SetActorRotation(UKismetMathLibrary::FindLookAtRotation(NewLoc, CorpseFocus));

		if (Alpha >= 1.f)
		{
			SpectatePhase = EDeathSpectatePhase::None;
			ShowDeathScreen();

			GetWorldTimerManager().SetTimer(AutoReturnToLobbyTimer, this, &AGlobalPlayerController::AutoReturnToLobby, AutoReturnToLobbyTime, false);
		}
	}
	else if (SpectatePhase == EDeathSpectatePhase::Spectating)
	{
		if (!IsValid(FollowTarget))
		{
			FollowTarget = nullptr;
		}
		if (!FollowTarget || FollowTarget->GetLifeState() == ECharacterLifeState::Dead)
		{
			CycleSpectateTarget();
			if (!IsValid(FollowTarget))
			{
				FollowTarget = nullptr;
				bSpectateSmoothInit = false;

				if (bMatchEndedLocal && !bReturnToLobbyPending)
				{
					Server_RequestReturnToLobby();
					bReturnToLobbyPending = true;
					return;
				}

				float FreeMouseX = 0.f, FreeMouseY = 0.f;
				GetInputMouseDelta(FreeMouseX, FreeMouseY);
				if (!FMath::IsNearlyZero(FreeMouseX) || !FMath::IsNearlyZero(FreeMouseY))
				{
					FRotator FreeRot = GetControlRotation();
					FreeRot.Yaw += FreeMouseX * SpectateMouseSensitivity;
					FreeRot.Pitch = FMath::ClampAngle(FreeRot.Pitch - FreeMouseY * SpectateMouseSensitivity, -80.f, 80.f);
					FreeRot.Roll = 0.f;
					SetControlRotation(FreeRot);
				}
				if (SpectatorCam)
				{
					SpectatorCam->SetActorRotation(GetControlRotation());
				}
				return;
			}
		}

		float MouseX = 0.f, MouseY = 0.f;
		GetInputMouseDelta(MouseX, MouseY);
		if (!FMath::IsNearlyZero(MouseX) || !FMath::IsNearlyZero(MouseY))
		{
			FRotator CtrlRot = GetControlRotation();
			CtrlRot.Yaw += MouseX * SpectateMouseSensitivity;
			CtrlRot.Pitch = FMath::ClampAngle(CtrlRot.Pitch - MouseY * SpectateMouseSensitivity, -80.f, 80.f);
			CtrlRot.Roll = 0.f;
			SetControlRotation(CtrlRot);
		}

		const FRotator ViewRot = GetControlRotation();

		const FVector RawAnchor = FollowTarget->GetActorLocation() + FVector(0.f, 0.f, SpectateCamHeight);
		if (!bSpectateSmoothInit)
		{
			SpectateSmoothAnchor = RawAnchor;
			SpectateSmoothDistance = SpectateCamDistance;
			bSpectateSmoothInit = true;
		}

		const FVector TargetVel = FollowTarget->GetVelocity().GetClampedToMaxSize(1000.f);
		SpectateSmoothAnchor += TargetVel * DeltaSeconds;
		SpectateSmoothAnchor = FMath::VInterpTo(SpectateSmoothAnchor, RawAnchor, DeltaSeconds, FMath::Max(1.f, SpectateAnchorInterpSpeed));

		const FVector BaseLoc = SpectateSmoothAnchor;
		const FVector DesiredCamLoc = BaseLoc - ViewRot.Vector() * SpectateCamDistance;

		float DesiredDist = SpectateCamDistance;
		FHitResult CameraHit;
		FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SpectateCamera), false, FollowTarget);
		if (GetWorld()->SweepSingleByChannel(CameraHit, BaseLoc, DesiredCamLoc, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(20.f), QueryParams))
		{
			const FVector HitLoc = CameraHit.Location + CameraHit.Normal * 20.f;
			DesiredDist = FMath::Max(0.f, static_cast<float>(FVector::Dist(BaseLoc, HitLoc)));
		}

		if (DesiredDist < SpectateSmoothDistance)
		{
			SpectateSmoothDistance = DesiredDist;
		}
		else
		{
			SpectateSmoothDistance = FMath::FInterpTo(SpectateSmoothDistance, DesiredDist, DeltaSeconds, FMath::Max(1.f, SpectateCamDistanceInterpSpeed));
		}

		const FVector CamLoc = BaseLoc - ViewRot.Vector() * SpectateSmoothDistance;
		SpectatorCam->SetActorLocation(CamLoc);
		SpectatorCam->SetActorRotation(UKismetMathLibrary::FindLookAtRotation(CamLoc, BaseLoc));
	}
}

void AGlobalPlayerController::EnterSpectating()
{
	SpectatePhase = EDeathSpectatePhase::Spectating;
	FollowTarget = PickInitialSpectateTarget();
	bSpectateSmoothInit = false;
	if (IsValid(FollowTarget))
	{
		SetControlRotation(FollowTarget->GetActorRotation());
	}

	if (!SpectatorCam && GetWorld())
	{
		FVector StartLoc;
		FRotator StartRot;
		GetPlayerViewPoint(StartLoc, StartRot);
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpectatorCam = GetWorld()->SpawnActor<ASpectatorCameraActor>(StartLoc, StartRot, SpawnParams);
	}

	if (!SpectatorCam)
	{
		FollowTarget = nullptr;
		SpectatePhase = EDeathSpectatePhase::None;
		ShowDeathScreen();
		GetWorldTimerManager().SetTimer(AutoReturnToLobbyTimer, this, &AGlobalPlayerController::AutoReturnToLobby, AutoReturnToLobbyTime, false);
		return;
	}

	SetViewTarget(SpectatorCam);

	if (IsValid(FollowTarget))
	{
		const FVector Anchor = FollowTarget->GetActorLocation() + FVector(0.f, 0.f, SpectateCamHeight);
		const FVector CamLoc = Anchor - GetControlRotation().Vector() * SpectateCamDistance;
		SpectateSmoothAnchor = Anchor;
		SpectateSmoothDistance = SpectateCamDistance;
		bSpectateSmoothInit = true;
		SpectatorCam->SetActorLocation(CamLoc);
		SpectatorCam->SetActorRotation(UKismetMathLibrary::FindLookAtRotation(CamLoc, Anchor));
	}

	SetShowMouseCursor(false);
	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(false);
	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);
}

bool AGlobalPlayerController::ShouldFlushKeysWhenViewportFocusChanges() const
{
	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (UISub && UISub->GetTopWidgetInStack(PUBGGameplayTag::PUBG_UI_Stack_Menu))
	{
		return false;
	}

	return Super::ShouldFlushKeysWhenViewportFocusChanges();
}
void AGlobalPlayerController::RequestSpectate()
{
	if (!IsLocalController() || IsZombieMode()) return;
	if (SpectatePhase == EDeathSpectatePhase::Spectating && IsValid(FollowTarget)) return;

	SpectatePhase = EDeathSpectatePhase::None;
	FollowTarget = nullptr;
	SetIgnoreMoveInput(false);
	SetIgnoreLookInput(false);
	GetWorldTimerManager().ClearTimer(AutoReturnToLobbyTimer);
	EnterSpectating();
}

void AGlobalPlayerController::AutoReturnToLobby()
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (World->GetMapName().Contains(TEXT("Untitled"))) return;

	const APlayGameMode* PlayMode = World->GetAuthGameMode<APlayGameMode>();
	const bool bZombieStandalone = IsZombieMode() && World->GetNetMode() == NM_Standalone;
	if (PlayMode && !PlayMode->IsMatchEnded())
	{
		return;
	}
	if (!PlayMode && !bZombieStandalone)
	{
		return;
	}

	Server_RequestReturnToLobby();
}

void AGlobalPlayerController::ShowDeathScreen()
{
	if (!IsLocalController() || DeathScreenClass.IsNull()) return;

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		const bool bTeamAlive = bHadLivingTeammate;
		const FString PlayerName = CachedPlayerName;
		UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Menu, DeathScreenClass,
			[bTeamAlive, PlayerName](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget)
			{
				if (State == EAsyncPushWidgetState::OnCreatedBeforePush)
				{
					if (UActivatableWidget_DeathScreen* DeathScreen = Cast<UActivatableWidget_DeathScreen>(Widget))
					{
						DeathScreen->SetupDeathScreen(PlayerName, bTeamAlive);
					}
				}
			});
	}
}

void AGlobalPlayerController::Server_RequestReturnToLobby_Implementation()
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (bReturnToLobbyPending) return;

	const bool bZombieStandalone = IsZombieMode() && World->GetNetMode() == NM_Standalone;
	if (bZombieStandalone)
	{
		bReturnToLobbyPending = true;
		Client_ReturnToOwnLobby(TEXT("MatchEnded"));
		return;
	}

	APlayGameMode* PlayMode = World->GetAuthGameMode<APlayGameMode>();
	if (!PlayMode) return;

	bReturnToLobbyPending = true;

	PlayMode->NotifyPlayerEliminated(GetPlayerState<AGlobalPlayerState>());

	Client_ReturnToOwnLobby(TEXT("LeftMatch"));
}

void AGlobalPlayerController::Client_EnterMatchWaiting_Implementation(int32 AliveTeammates)
{
	if (!IsLocalController()) return;

	bInMatchWaiting = true;
	bReturnToLobbyPending = true;

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	SetShowMouseCursor(true);
	if (APawn* MyPawn = GetPawn())
	{
		MyPawn->DisableInput(this);
	}

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		UISub->SetMatchHUDVisible(false);

		UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Menu, DeathScreenClass,
			[AliveTeammates](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget)
			{
				if (State == EAsyncPushWidgetState::OnCreatedBeforePush)
				{
					if (UActivatableWidget_DeathScreen* DeathScreen = Cast<UActivatableWidget_DeathScreen>(Widget))
					{
						DeathScreen->SetupMatchWaiting(AliveTeammates);
					}
				}
			});
	}
}

void AGlobalPlayerController::Server_RequestLeaveMatchWait_Implementation()
{
	if (UWorld* World = GetWorld())
	{
		if (APlayGameMode* PlayMode = World->GetAuthGameMode<APlayGameMode>())
		{
			PlayMode->NotifyPlayerEliminated(GetPlayerState<AGlobalPlayerState>());
		}
	}

	Client_ReturnToOwnLobby(TEXT("LeftMatch"));
}

void AGlobalPlayerController::OnEscapePressed()
{
	if (!IsLocalController() || !IsZombieMode() || !UGameplayStatics::IsGamePaused(this)) return;

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub)
	{
		UGameplayStatics::SetGamePaused(this, false);
		return;
	}

	if (UBaseCommonActivatableWidget* ModalWidget = UISub->GetTopWidgetInStack(PUBGGameplayTag::PUBG_UI_Stack_Modal))
	{
		ModalWidget->DeactivateWidget();
		return;
	}

	UBaseCommonActivatableWidget* TopWidget = UISub->GetTopWidgetInStack(PUBGGameplayTag::PUBG_UI_Stack_Menu);
	if (!TopWidget)
	{
		UGameplayStatics::SetGamePaused(this, false);
		return;
	}

	const bool bClosingSystemMenu = TopWidget->IsA<UActivatableWidget_SystemMenu>();
	TopWidget->DeactivateWidget();
	if (bClosingSystemMenu)
	{
		UGameplayStatics::SetGamePaused(this, false);
	}
}

void AGlobalPlayerController::OnSpectateRightClick()
{
	if (SpectatePhase == EDeathSpectatePhase::Spectating)
	{
		CycleSpectateTarget();
	}
}

void AGlobalPlayerController::OnSpectateToggleBackpack()
{

	if (!IsSpectating()) return;

	if (APlayerCharacter* MyChar = Cast<APlayerCharacter>(GetPawn()))
	{
		MyChar->ToggleBackpackUI();
	}
}

void AGlobalPlayerController::Client_TravelToAddress_Implementation(const FString& ConnectString)
{
	ClientTravel(*ConnectString, TRAVEL_Absolute);
}

void AGlobalPlayerController::CancelPartyRejoin()
{
	PendingRejoinLeaderName.Empty();
	bRejoinSearchPending = false;
	GetWorldTimerManager().ClearTimer(RejoinTimer);
}

void AGlobalPlayerController::TryRejoinParty()
{
	if (PendingRejoinLeaderName.IsEmpty())
	{
		GetWorldTimerManager().ClearTimer(RejoinTimer);
		return;
	}
	if (bRejoinSearchPending) return;

	UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this);
	if (!Oss) return;

	if (!bRejoinDelegateBound)
	{
		bRejoinDelegateBound = true;
		Oss->OnFindSessionsComplete.AddDynamic(this, &AGlobalPlayerController::HandleRejoinFindComplete);
	}

	bRejoinSearchPending = true;
	Oss->FindGameSessions(true);
}

void AGlobalPlayerController::HandleRejoinFindComplete(const TArray<FSessionSearchResultInfo>& Sessions, bool bSuccess)
{
	if (!bRejoinSearchPending) return;
	bRejoinSearchPending = false;

	if (PendingRejoinLeaderName.IsEmpty()) return;

	for (const FSessionSearchResultInfo& Info : Sessions)
	{

		if (!Info.bIsPool && Info.HostPlayerName.Contains(PendingRejoinLeaderName))
		{
			PendingRejoinLeaderName.Empty();
			GetWorldTimerManager().ClearTimer(RejoinTimer);

			if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
			{
				SessionSub->SetPendingWaitingRoom(true);
			}
			if (UOnlineSessionSubsystem* Oss = UOnlineSessionSubsystem::Get(this))
			{
				Oss->JoinGameSession(Info.SessionIndex);
			}
			return;
		}
	}
}

TArray<APlayerCharacter*> AGlobalPlayerController::GetAliveCharactersOfTeam(FGenericTeamId TeamId) const
{
	TArray<APlayerCharacter*> Result;
	UWorld* World = GetWorld();
	if (!World) return Result;

	for (TActorIterator<APlayerCharacter> It(World); It; ++It)
	{
		APlayerCharacter* Char = *It;
		if (!Char || Char->GetLifeState() == ECharacterLifeState::Dead) continue;
		const AGlobalPlayerState* GPS = Char->GetPlayerState<AGlobalPlayerState>();
		if (!GPS || GPS->GetTeamId() != TeamId) continue;
		Result.Add(Char);
	}

	Result.Sort([](const APlayerCharacter& A, const APlayerCharacter& B)
	{
		const APlayerState* PSA = A.GetPlayerState();
		const APlayerState* PSB = B.GetPlayerState();
		return (PSA ? PSA->GetPlayerId() : 0) < (PSB ? PSB->GetPlayerId() : 0);
	});
	return Result;
}

APlayerCharacter* AGlobalPlayerController::PickRandomAlivePlayer() const
{
	TArray<APlayerCharacter*> Candidates;
	UWorld* World = GetWorld();
	if (!World) return nullptr;

	const APawn* MyPawn = GetPawn();
	for (TActorIterator<APlayerCharacter> It(World); It; ++It)
	{
		APlayerCharacter* Char = *It;
		if (!Char || Char == MyPawn) continue;
		if (Char->GetLifeState() != ECharacterLifeState::Dead)
		{
			Candidates.Add(Char);
		}
	}

	if (Candidates.Num() == 0) return nullptr;
	return Candidates[FMath::RandRange(0, Candidates.Num() - 1)];
}

APlayerCharacter* AGlobalPlayerController::PickInitialSpectateTarget() const
{
	AGlobalPlayerState* MyPS = GetPlayerState<AGlobalPlayerState>();

	if (MyPS && MyPS->GetTeamId() != FGenericTeamId::NoTeam)
	{
		for (APlayerCharacter* TeammateChar : GetAliveCharactersOfTeam(MyPS->GetTeamId()))
		{
			if (TeammateChar && TeammateChar->GetPlayerState() != MyPS)
			{
				return TeammateChar;
			}
		}
	}

	FGuid LocalPartyID = MyPS ? MyPS->GetPartyID() : FGuid();
	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		const FGuid& PersistentParty = SessionSub->GetOrCreatePersonalPartyID();
		if (!LocalPartyID.IsValid() && PersistentParty.IsValid())
		{
			LocalPartyID = PersistentParty;
		}
	}
	if (LocalPartyID.IsValid() && GetWorld())
	{
		for (TActorIterator<APlayerCharacter> It(GetWorld()); It; ++It)
		{
			APlayerCharacter* TeammateChar = *It;
			if (!TeammateChar || TeammateChar == GetPawn() || TeammateChar->GetLifeState() == ECharacterLifeState::Dead) continue;
			const AGlobalPlayerState* TeammatePS = TeammateChar->GetPlayerState<AGlobalPlayerState>();
			if (TeammatePS && TeammatePS != MyPS && TeammatePS->GetPartyID() == LocalPartyID)
			{
				return TeammateChar;
			}
		}
	}

	if (APlayerCharacter* MyChar = Cast<APlayerCharacter>(GetPawn()))
	{
		AGlobalPlayerState* KillerPS = Cast<AGlobalPlayerState>(MyChar->GetLastKillerPS());
		const bool bValidEnemyKiller = KillerPS && KillerPS != MyPS
			&& (!MyPS || KillerPS->GetTeamId() != MyPS->GetTeamId());
		if (bValidEnemyKiller)
		{
			if (APlayerCharacter* KillerChar = Cast<APlayerCharacter>(KillerPS->GetPawn()))
			{
				if (KillerChar->GetLifeState() != ECharacterLifeState::Dead)
				{
					return KillerChar;
				}
			}
		}
	}

	return PickRandomAlivePlayer();
}

void AGlobalPlayerController::CycleSpectateTarget()
{
	bSpectateSmoothInit = false;
	if (!IsValid(FollowTarget))
	{
		FollowTarget = nullptr;
	}
	AGlobalPlayerState* CurPS = FollowTarget ? FollowTarget->GetPlayerState<AGlobalPlayerState>() : nullptr;
	const FGenericTeamId CurTeam = CurPS ? CurPS->GetTeamId() : FGenericTeamId::NoTeam;

	TArray<APlayerCharacter*> Alive = GetAliveCharactersOfTeam(CurTeam);
	if (Alive.Num() > 0)
	{
		const int32 CurIdx = Alive.IndexOfByKey(FollowTarget);
		APlayerCharacter* NextChar = Alive[(CurIdx + 1) % Alive.Num()];
		if (IsValid(NextChar))
		{
			FollowTarget = NextChar;
			return;
		}
	}

	if (IsValid(FollowTarget))
	{
		AGlobalPlayerState* KillerPS = Cast<AGlobalPlayerState>(FollowTarget->GetLastKillerPS());
		const bool bValidKiller = KillerPS && KillerPS != CurPS && KillerPS->GetTeamId() != CurTeam;
		if (bValidKiller)
		{
			if (APlayerCharacter* KillerChar = Cast<APlayerCharacter>(KillerPS->GetPawn()))
			{
				if (KillerChar->GetLifeState() != ECharacterLifeState::Dead)
				{
					FollowTarget = KillerChar;
					return;
				}
			}
		}
	}

	FollowTarget = PickRandomAlivePlayer();
}

void AGlobalPlayerController::Client_MatchResult_Implementation(bool bWinner)
{
	GetWorldTimerManager().ClearTimer(AutoReturnToLobbyTimer);

	bMatchEndedLocal = true;

	if (!bWinner) return;

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (bInMatchWaiting)
		{
			if (UBaseCommonActivatableWidget* Top = UISub->GetTopWidgetInStack(PUBGGameplayTag::PUBG_UI_Stack_Menu))
			{
				Top->DeactivateWidget();
			}
			bInMatchWaiting = false;
			bReturnToLobbyPending = false;
			SetShowMouseCursor(true);
		}
		UISub->SetMatchHUDVisible(true);
		static const FSoftClassPath ChickenDinnerPath(TEXT("/Game/PUBG/Blueprint/UI/WBP_ActivatableWidget_ChickenDinner.WBP_ActivatableWidget_ChickenDinner_C"));
		UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Menu, TSoftClassPtr<UBaseCommonActivatableWidget>(ChickenDinnerPath),
			[](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget){});
	}
}
