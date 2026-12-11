// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "CharacterClimbVaultGA.generated.h"

class APlayerCharacter;

struct FClimbVaultDetectResult
{
	FVector LedgePoint = FVector::ZeroVector;
	FVector FinalFeetLocation = FVector::ZeroVector;
	float ObstacleHeight = 0.f;
	bool bIsVault = false;
	bool bIsCliffVault = false;
	float WallDistance = 0.f;
};

UCLASS()
class PUBG_API UCharacterClimbVaultGA : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UCharacterClimbVaultGA();

public:
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	UFUNCTION()
	void OnMontageFinished();

protected:
	bool DetectClimbTarget(const APlayerCharacter* Char, FClimbVaultDetectResult& OutResult) const;

	UAnimMontage* SelectTierMontage(float Height, bool bVault, int32* OutTierIdx = nullptr) const;

private:
	UPROPERTY(EditDefaultsOnly)
	float MinHeight = 40.f;
	UPROPERTY(EditDefaultsOnly)
	float MaxHeight = 240.f;
	UPROPERTY(EditDefaultsOnly)
	float ClimbForwardDistance = 65.f;
	UPROPERTY(EditDefaultsOnly)
	float VaultMaxDrop = 300.f;
	UPROPERTY(EditDefaultsOnly)
	float MinOpeningHeight = 100.f;
	UPROPERTY(EditDefaultsOnly)
	float LandingZOffset = 2.f;
	UPROPERTY(EditDefaultsOnly)
	float HandLedgeOffset = 15.f;
	UPROPERTY(EditDefaultsOnly)
	FName WarpTargetName = TEXT("ClimbTarget");

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> VaultMontage60;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> VaultMontage90;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> VaultMontage120;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> VaultMontage160;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> VaultMontage200;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> ClimbMontage60;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> ClimbMontage90;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> ClimbMontage120;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> ClimbMontage160;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> ClimbMontage200;
};
