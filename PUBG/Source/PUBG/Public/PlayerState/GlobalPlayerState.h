// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GenericTeamAgentInterface.h"
#include "PUBGType.h"
#include "GameFramework/PlayerState.h"
#include "GlobalPlayerState.generated.h"

class UCharacterAbilitySystemComponent;
class UBackpackManagerComponent;
class UCharacterAttributeSet;
class UAbilitySystemComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerReadyChanged, bool, bReady);

UCLASS()
class PUBG_API AGlobalPlayerState : public APlayerState, public IAbilitySystemInterface, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:
	AGlobalPlayerState();

public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	UCharacterAttributeSet* GetCharacterAttributeSet() const;
	virtual FGenericTeamId GetGenericTeamId() const override { return TeamId; }
	virtual void SetGenericTeamId(const FGenericTeamId& InTeamId) override { TeamId = InTeamId; }
	FGenericTeamId GetTeamId() const { return TeamId; }
	void SetTeamId(FGenericTeamId InTeamId) { TeamId = InTeamId; }
	virtual void BeginPlay() override;
	int32 GetKillCount() const { return KillCount; }
	void AddKillCount() { ++KillCount; }

	const FMapMarkerInfo& GetMapMarker() const { return MapMarker; }

	UFUNCTION(Server, Reliable)
	void Server_SetMapMarker(const FVector& InLocation);

	UFUNCTION(Server, Reliable)
	void Server_ClearMapMarker();

	UFUNCTION(Server, Reliable)
	void ServerSetReady(bool bNewReady);

	UFUNCTION(Server, Reliable)
	void ServerSetPartyID(const FGuid& InPartyID);

	const FGuid& GetPartyID() const { return PartyID; }

	void SetPartyID(const FGuid& InPartyID) { PartyID = InPartyID; }

	UFUNCTION(Server, Reliable)
	void Server_SendChatMessage(const FString& Message);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ChatMessage(const FString& SenderName, const FString& Message);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_SystemMessage(const FString& Message);

	bool IsReady() const { return bReady; }

	bool IsPartyLeader() const { return bIsPartyLeader; }

	void SetPartyLeader(bool bNewLeader) { bIsPartyLeader = bNewLeader; }

	UPROPERTY(BlueprintAssignable)
	FOnPlayerReadyChanged OnReadyChanged;

protected:
	UFUNCTION()
	void OnRep_bReady();

	UFUNCTION()
	void OnRep_PartyID();

public:
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_KillFeed(const FString& KillerName, const FString& VictimName, EKillFeedType FeedType);

private:
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UCharacterAbilitySystemComponent> CharacterAbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UCharacterAttributeSet> CharacterAttributeSet;

	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UBackpackManagerComponent> BackpackManagerComponent;

private:
	UPROPERTY(Replicated)
	FGenericTeamId TeamId = FGenericTeamId::NoTeam;

	UPROPERTY(ReplicatedUsing=OnRep_bReady)
	bool bReady = false;

	UPROPERTY(Replicated)
	bool bIsPartyLeader = false;

	UPROPERTY(ReplicatedUsing=OnRep_PartyID)
	FGuid PartyID;

	UPROPERTY(Replicated)
	FMapMarkerInfo MapMarker;

private:
	int32 KillCount = 0;
};
