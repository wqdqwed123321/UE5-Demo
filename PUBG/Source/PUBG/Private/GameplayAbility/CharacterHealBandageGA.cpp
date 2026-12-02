// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayAbility/CharacterHealBandageGA.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemComponent/CharacterAbilitySystemComponent.h"
#include "AttributeSet/CharacterAttributeSet.h"
#include "Character/PlayerCharacter.h"
#include "Engine/World.h"
#include "PUBGGameplayTag.h"
#include "PUBGType.h"

UCharacterHealBandageGA::UCharacterHealBandageGA()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	AbilityTags.AddTag(PUBGGameplayTag::PUBG_Ability_HealItem_Bandage);
}

bool UCharacterHealBandageGA::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags)) return false;

	const APlayerCharacter* Char = Cast<APlayerCharacter>(ActorInfo ? ActorInfo->AvatarActor.Get() : nullptr);
	if (!Char) return false;
	if (Char->GetLifeState() != ECharacterLifeState::Alive) return false;
	if (Char->bIsClimbing) return false;
	if (Char->IsHealing()) return false;

	if (const UAbilitySystemComponent* ASC = Char->GetAbilitySystemComponent())
	{
		const float MaxHealth = ASC->GetNumericAttribute(UCharacterAttributeSet::GetMaxHealthAttribute());
		const float Health = ASC->GetNumericAttribute(UCharacterAttributeSet::GetHealthAttribute());
		if (MaxHealth > 0.f && Health >= MaxHealth * MaxHealthLimitRatio - KINDA_SMALL_NUMBER) return false;
	}

	return true;
}

void UCharacterHealBandageGA::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	APlayerCharacter* Char = Cast<APlayerCharacter>(ActorInfo ? ActorInfo->AvatarActor.Get() : nullptr);
	if (!Char)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("PUBGHeal: Bandage GA activated on %s"), *Char->GetName());

	const float UseTime = FallbackUseTime;

	Char->SetHealing(true);

	if (HasAuthority(&ActivationInfo))
	{

		if (UCharacterAbilitySystemComponent* CharASC = Cast<UCharacterAbilitySystemComponent>(Char->GetAbilitySystemComponent()))
		{
			CharASC->Client_OnHealStarted(UseTime, HealAmount, MaxHealthLimitRatio);
		}
	}

	if (UWorld* World = GetWorld(); World && HasAuthority(&ActivationInfo))
	{
		World->GetTimerManager().SetTimer(HealTimerHandle, this, &UCharacterHealBandageGA::OnHealTimerFinished, UseTime, false);
	}
}

void UCharacterHealBandageGA::OnHealTimerFinished()
{
	HealTimerHandle.Invalidate();

	if (HasAuthority(&CurrentActivationInfo))
	{
		APlayerCharacter* Char = Cast<APlayerCharacter>(GetCurrentActorInfo() ? GetCurrentActorInfo()->AvatarActor.Get() : nullptr);
		if (Char && Char->GetLifeState() == ECharacterLifeState::Alive)
		{
			if (UAbilitySystemComponent* ASC = Char->GetAbilitySystemComponent())
			{
				const float MaxHealth = ASC->GetNumericAttribute(UCharacterAttributeSet::GetMaxHealthAttribute());
				const float Health = ASC->GetNumericAttribute(UCharacterAttributeSet::GetHealthAttribute());
				const float Cap = MaxHealth * MaxHealthLimitRatio;
				ASC->SetNumericAttributeBase(UCharacterAttributeSet::GetHealthAttribute(), FMath::Min(Health + HealAmount, Cap));
			}

			if (UCharacterAbilitySystemComponent* CharASC = Cast<UCharacterAbilitySystemComponent>(Char->GetAbilitySystemComponent()))
			{
				CharASC->Client_OnHealFinished(true);
			}
		}
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UCharacterHealBandageGA::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(HealTimerHandle);
	}

	APlayerCharacter* Char = Cast<APlayerCharacter>(ActorInfo ? ActorInfo->AvatarActor.Get() : nullptr);
	if (Char)
	{
		Char->SetHealing(false);

		if (bWasCancelled && HasAuthority(&ActivationInfo))
		{

			if (UCharacterAbilitySystemComponent* CharASC = Cast<UCharacterAbilitySystemComponent>(Char->GetAbilitySystemComponent()))
			{
				CharASC->Client_OnHealFinished(false);
			}
		}
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
