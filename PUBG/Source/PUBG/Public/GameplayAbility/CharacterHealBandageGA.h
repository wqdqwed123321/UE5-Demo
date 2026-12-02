// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "CharacterHealBandageGA.generated.h"

class APlayerCharacter;

UCLASS()
class PUBG_API UCharacterHealBandageGA : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UCharacterHealBandageGA();

	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	UFUNCTION()
	void OnHealTimerFinished();

private:

	UPROPERTY(EditDefaultsOnly)
	float HealAmount = 10.f;

	UPROPERTY(EditDefaultsOnly)
	float MaxHealthLimitRatio = 0.75f;

	UPROPERTY(EditDefaultsOnly)
	float FallbackUseTime = 3.0f;

	FTimerHandle HealTimerHandle;
};
