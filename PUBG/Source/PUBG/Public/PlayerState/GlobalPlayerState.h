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

	void AddKillCount() { ++KillCount; }

	virtual void BeginPlay() override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UCharacterAttributeSet* GetCharacterAttributeSet() const;

	virtual FGenericTeamId GetGenericTeamId() const override { return TeamId; }

	int32 GetKillCount() const { return KillCount; }

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	const FMapMarkerInfo& GetMapMarker() const { return MapMarker; }

	const FGuid& GetPartyID() const { return PartyID; }

	FGenericTeamId GetTeamId() const { return TeamId; }

	bool IsPartyLeader() const { return bIsPartyLeader; }

	bool IsReady() const { return bReady; }

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_ChatMessage(const FString& SenderName, const FString& Message);

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_KillFeed(const FString& KillerName, const FString& VictimName, EKillFeedType FeedType, bool bZoneDeath = false);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_SystemMessage(const FString& Message);

	UPROPERTY(BlueprintAssignable)
	FOnPlayerReadyChanged OnReadyChanged;
	UFUNCTION(Server, Reliable)
	void ServerSetPartyID(const FGuid& InPartyID);

	UFUNCTION(Server, Reliable)
	void ServerSetReady(bool bNewReady);

	UFUNCTION(Server, Reliable)
	void Server_ClearMapMarker();

	UFUNCTION(Server, Reliable)
	void Server_SendChatMessage(const FString& Message);

	UFUNCTION(Server, Reliable)
	void Server_SetMapMarker(const FVector& InLocation);

	virtual void SetGenericTeamId(const FGenericTeamId& InTeamId) override { TeamId = InTeamId; }

	void SetPartyID(const FGuid& InPartyID) { PartyID = InPartyID; }

	void SetPartyLeader(bool bNewLeader) { bIsPartyLeader = bNewLeader; }

	void SetTeamId(FGenericTeamId InTeamId) { TeamId = InTeamId; }

protected:
	UFUNCTION()
	void OnRep_PartyID();

	UFUNCTION()
	void OnRep_bReady();

private:
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UBackpackManagerComponent> BackpackManagerComponent;
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UCharacterAbilitySystemComponent> CharacterAbilitySystemComponent;
	UPROPERTY()
	TObjectPtr<UCharacterAttributeSet> CharacterAttributeSet;
	int32 KillCount = 0;
	UPROPERTY(Replicated)
	FMapMarkerInfo MapMarker;
	UPROPERTY(ReplicatedUsing=OnRep_PartyID)
	FGuid PartyID;
	UPROPERTY(Replicated)
	FGenericTeamId TeamId = FGenericTeamId::NoTeam;
	UPROPERTY(Replicated)
	bool bIsPartyLeader = false;
	UPROPERTY(ReplicatedUsing=OnRep_bReady)
	bool bReady = false;
};
