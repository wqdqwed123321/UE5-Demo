// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerState/GlobalPlayerState.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemComponent/CharacterAbilitySystemComponent.h"
#include "ActorComponent/BackpackManagerComponent.h"
#include "AttributeSet/CharacterAttributeSet.h"
#include "CommonActivatableWidget/ActivatableWidget_Chat.h"
#include "CommonActivatableWidget/ActivatableWidget_KillFeed.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "GameFramework/PlayerController.h"
#include "GameMode/PlayGameMode.h"
#include "Net/UnrealNetwork.h"

AGlobalPlayerState::AGlobalPlayerState()
{
	CharacterAbilitySystemComponent = CreateDefaultSubobject<UCharacterAbilitySystemComponent>(TEXT("CharacterAbilitySystemComponent"));
	CharacterAbilitySystemComponent->SetIsReplicated(true);
	CharacterAbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	CharacterAttributeSet = CreateDefaultSubobject<UCharacterAttributeSet>(TEXT("CharacterAttributeSet"));

	BackpackManagerComponent = CreateDefaultSubobject<UBackpackManagerComponent>(TEXT("BackpackManagerComponent"));
}

UAbilitySystemComponent* AGlobalPlayerState::GetAbilitySystemComponent() const
{
	return CharacterAbilitySystemComponent;
}

void AGlobalPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AGlobalPlayerState, TeamId);
	DOREPLIFETIME(AGlobalPlayerState, bReady);
	DOREPLIFETIME(AGlobalPlayerState, bIsPartyLeader);
	DOREPLIFETIME(AGlobalPlayerState, PartyID);
	DOREPLIFETIME(AGlobalPlayerState, MapMarker);
}

UCharacterAttributeSet* AGlobalPlayerState::GetCharacterAttributeSet() const
{
	return CharacterAttributeSet;
}

void AGlobalPlayerState::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetOwner()))
	{
		if (PC->IsLocalController())
		{
			if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
			{
				const FGuid TravelParty = SessionSub->GetTravelPartyID();
				ServerSetPartyID(TravelParty.IsValid() ? TravelParty : SessionSub->GetOrCreatePersonalPartyID());
			}
		}
	}
}

void AGlobalPlayerState::OnRep_PartyID()
{
	APlayerController* PC = Cast<APlayerController>(GetOwner());
	if (!PC || !PC->IsLocalController() || !PartyID.IsValid()) return;

	if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
	{
		SessionSub->SetTravelPartyID(PartyID);
	}
}

void AGlobalPlayerState::ServerSetPartyID_Implementation(const FGuid& InPartyID)
{
	if (!InPartyID.IsValid()) return;

	if (PartyID.IsValid() && PartyID != InPartyID)
	{
		return;
	}

	PartyID = InPartyID;

	if (APlayGameMode* PlayMode = GetWorld() ? GetWorld()->GetAuthGameMode<APlayGameMode>() : nullptr)
	{
		PlayMode->ReassignTeam(this);
	}
}

void AGlobalPlayerState::Server_SetMapMarker_Implementation(const FVector& InLocation)
{
	MapMarker.Location = InLocation;
	MapMarker.OwnerName = GetPlayerName();
	MapMarker.bHasMarker = true;
}

void AGlobalPlayerState::Server_ClearMapMarker_Implementation()
{
	MapMarker.bHasMarker = false;
}

void AGlobalPlayerState::ServerSetReady_Implementation(bool bNewReady)
{
	bReady = bNewReady;
	OnReadyChanged.Broadcast(bReady);
}

void AGlobalPlayerState::Server_SendChatMessage_Implementation(const FString& Message)
{
	if (Message.Len() > 0 && Message.Len() <= 200)
	{
		Multicast_ChatMessage(GetPlayerName(), Message);
	}
}

void AGlobalPlayerState::Multicast_ChatMessage_Implementation(const FString& SenderName, const FString& Message)
{
	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_Chat* ChatWidget = UISub->GetEmbeddedWidget<UActivatableWidget_Chat>())
		{
			ChatWidget->AddChatLine(FText::FromString(SenderName), FText::FromString(Message));
		}
	}
}

void AGlobalPlayerState::Multicast_SystemMessage_Implementation(const FString& Message)
{
	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_Chat* ChatWidget = UISub->GetEmbeddedWidget<UActivatableWidget_Chat>())
		{
			ChatWidget->AddSystemLine(FText::FromString(Message));
		}
	}
}

void AGlobalPlayerState::OnRep_bReady()
{
	OnReadyChanged.Broadcast(bReady);
}

void AGlobalPlayerState::Multicast_KillFeed_Implementation(const FString& KillerName, const FString& VictimName,
	EKillFeedType FeedType, bool bZoneDeath)
{
	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_KillFeed* KillFeed = UISub->GetEmbeddedWidget<UActivatableWidget_KillFeed>())
		{
			KillFeed->AddKill(KillerName, VictimName, FeedType, bZoneDeath);
		}
	}
}
