// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "CharacterPunchGA.generated.h"

class APlayerCharacter;

UCLASS()
class PUBG_API UCharacterPunchGA : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UCharacterPunchGA();

	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr, FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
	UFUNCTION()
	void FinishPunch();

	void PerformHitTrace();

private:
	UPROPERTY(EditDefaultsOnly)
	TArray<TObjectPtr<UAnimMontage>> PunchMontages;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UGameplayEffect> DamageEffectClass;

	UPROPERTY(EditDefaultsOnly)
	float PunchDamage = 15.f;

	UPROPERTY(EditDefaultsOnly)
	float HitRange = 40.f;

	UPROPERTY(EditDefaultsOnly)
	float HitHeightOffset = 40.f;

	UPROPERTY(EditDefaultsOnly)
	float HitTraceDelay = 0.22f;

	UPROPERTY(EditDefaultsOnly, Category = "Punch|Sound")
	TObjectPtr<USoundBase> HitSound;

	UPROPERTY(EditDefaultsOnly, Category = "Punch|Sound", meta = (DisplayName = "SwingSounds(与动作顺序对应)"))
	TArray<TObjectPtr<USoundBase>> SwingSounds;

	UPROPERTY(EditDefaultsOnly, Category = "Punch|Sound")
	float SwingSoundDelay = 0.f;

	UFUNCTION()
	void PlayDelayedSwingSound();

	void PlayMissSwingSound(APlayerCharacter* Char);

	bool IsZombieMode() const;

	bool bSkipOwningClientOfSwing = true;

	FTimerHandle HitTraceTimerHandle;

	FTimerHandle MontageEndTimerHandle;

	FTimerHandle SwingSoundTimerHandle;

	UPROPERTY(Transient)
	TObjectPtr<USoundBase> PendingSwingSound;

	UPROPERTY(EditDefaultsOnly)
	float PunchLockoutTime = 0.5f;
};
