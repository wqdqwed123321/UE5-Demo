// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayAbility/CharacterPunchGA.h"

#include "AbilitySystemComponent.h"
#include "Animation/AnimInstance.h"
#include "Character/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayEffect.h"
#include "Mass/MassCrowdSubsystem.h"
#include "PlayerState/GlobalPlayerState.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PUBGGameplayTag.h"
#include "PUBGType.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

UCharacterPunchGA::UCharacterPunchGA()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
	AbilityTags.AddTag(PUBGGameplayTag::PUBG_Ability_Combat_Punch);

	static ConstructorHelpers::FObjectFinder<USoundBase> DefaultHitSound(TEXT("/Game/S_Punch_Impact_Flesh_.S_Punch_Impact_Flesh_"));
	if (DefaultHitSound.Succeeded())
	{
		HitSound = DefaultHitSound.Object;
	}
}

bool UCharacterPunchGA::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags)) return false;

	const APlayerCharacter* Char = Cast<APlayerCharacter>(ActorInfo ? ActorInfo->AvatarActor.Get() : nullptr);
	if (!Char) return false;
	if (Char->GetLifeState() == ECharacterLifeState::Dead) return false;
	if (Char->bIsClimbing) return false;

	const UCharacterMovementComponent* Movement = Char->GetCharacterMovement();
	if (Movement && Movement->IsFalling() && Char->GetCharacterHeldSlot() == ECharacterHeldSlot::Unarmed)
	{
		UE_LOG(LogTemp, Verbose, TEXT("PUBGPunch: blocked, unarmed punch in air"));
		return false;
	}

	return true;
}

void UCharacterPunchGA::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	struct FPunchVariant
	{
		UAnimMontage* Montage = nullptr;
		USoundBase* SwingSound = nullptr;
	};

	TArray<FPunchVariant> Variants;
	for (int32 Index = 0; Index < PunchMontages.Num(); ++Index)
	{
		if (!PunchMontages[Index]) continue;

		FPunchVariant Variant;
		Variant.Montage = PunchMontages[Index];
		Variant.SwingSound = SwingSounds.IsValidIndex(Index) ? SwingSounds[Index].Get() : nullptr;

		if (!Variant.SwingSound && SwingSounds.Num() == 1)
		{
			Variant.SwingSound = SwingSounds[0].Get();
		}

		Variants.Add(Variant);
	}
	if (Variants.Num() == 0)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	int32 Seed = GetCurrentActivationInfo().GetActivationPredictionKey().Current;
	if (Seed == 0 && GetWorld())
	{
		Seed = static_cast<int32>(GetWorld()->GetTimeSeconds() * 1000.f);
	}
	FRandomStream Stream(Seed);
	const FPunchVariant& Picked = Variants[Stream.RandRange(0, Variants.Num() - 1)];
	UAnimMontage* Montage = Picked.Montage;
	USoundBase* SwingSound = Picked.SwingSound;

	APlayerCharacter* Char = Cast<APlayerCharacter>(ActorInfo ? ActorInfo->AvatarActor.Get() : nullptr);
	if (Char)
	{
		if (HasAuthority(&ActivationInfo))
		{

			Char->Multicast_PlayPunchMontage(Montage);

			Char->PlayPunchMontage(Montage);
		}
		else
		{

			Char->PlayPunchMontage(Montage);
		}

		PendingSwingSound = SwingSound;
	}

	if (GetWorld())
	{

		GetWorld()->GetTimerManager().SetTimer(MontageEndTimerHandle, this, &UCharacterPunchGA::FinishPunch, PunchLockoutTime, false);
	}

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(HitTraceTimerHandle, this, &UCharacterPunchGA::PerformHitTrace, HitTraceDelay, false);
	}
}

void UCharacterPunchGA::FinishPunch()
{
	MontageEndTimerHandle.Invalidate();

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UCharacterPunchGA::PlayDelayedSwingSound()
{
	SwingSoundTimerHandle.Invalidate();

	USoundBase* SwingSound = PendingSwingSound;
	PendingSwingSound = nullptr;
	if (!SwingSound) return;

	APlayerCharacter* Char = Cast<APlayerCharacter>(GetCurrentActorInfo() ? GetCurrentActorInfo()->AvatarActor.Get() : nullptr);
	if (!Char || Char->GetLifeState() == ECharacterLifeState::Dead) return;
	if (!Char->GetWorld()) return;

	const FVector SwingLocation = Char->GetActorLocation()
		+ FVector(0.f, 0.f, HitHeightOffset)
		+ Char->GetActorForwardVector() * (HitRange * 0.6f);

	Char->PlayPunchSwingSound(SwingSound, SwingLocation, bSkipOwningClientOfSwing);
}

void UCharacterPunchGA::PlayMissSwingSound(APlayerCharacter* Char)
{
	if (!Char || !PendingSwingSound || !GetWorld()) return;

	bSkipOwningClientOfSwing = !IsZombieMode();

	if (SwingSoundDelay <= 0.f)
	{
		PlayDelayedSwingSound();
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(SwingSoundTimerHandle, this, &UCharacterPunchGA::PlayDelayedSwingSound, SwingSoundDelay, false);
}

bool UCharacterPunchGA::IsZombieMode() const
{
	const APlayerCharacter* Char = Cast<APlayerCharacter>(GetCurrentActorInfo() ? GetCurrentActorInfo()->AvatarActor.Get() : nullptr);
	const AGlobalPlayerController* PC = Char ? Cast<AGlobalPlayerController>(Char->GetController()) : nullptr;
	return PC && PC->IsZombieMode();
}

void UCharacterPunchGA::PerformHitTrace()
{
	HitTraceTimerHandle.Invalidate();

	APlayerCharacter* Char = Cast<APlayerCharacter>(GetCurrentActorInfo() ? GetCurrentActorInfo()->AvatarActor.Get() : nullptr);
	if (!Char || Char->GetLifeState() == ECharacterLifeState::Dead) return;

	UWorld* World = Char->GetWorld();
	if (!World) return;

	const UCapsuleComponent* Capsule = Char->GetCapsuleComponent();
	const float Radius = Capsule ? Capsule->GetScaledCapsuleRadius() : 34.f;
	const FVector Forward = Char->GetActorForwardVector();

	const FVector Center = Char->GetActorLocation() + FVector(0.f, 0.f, HitHeightOffset) + Forward * (HitRange * 0.5f);
	const float HalfHeight = HitRange * 0.5f + Radius;

	const FQuat CapsuleRot = FRotationMatrix::MakeFromZ(Forward).ToQuat();

	FCollisionObjectQueryParams ObjParams(ECC_Pawn);
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(PunchTrace), false, Char);

	TArray<FHitResult> Hits;
	World->SweepMultiByObjectType(Hits, Center, Center, CapsuleRot, ObjParams, FCollisionShape::MakeCapsule(Radius, HalfHeight), QueryParams);

	APlayerCharacter* Victim = nullptr;
	double BestDistSq = TNumericLimits<double>::Max();
	for (const FHitResult& Hit : Hits)
	{
		APlayerCharacter* Candidate = Cast<APlayerCharacter>(Hit.GetActor());
		if (!Candidate || Candidate == Char) continue;
		if (Candidate->GetLifeState() == ECharacterLifeState::Dead) continue;
		const double DistSq = FVector::DistSquared(Candidate->GetActorLocation(), Char->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			Victim = Candidate;
		}
	}
	const bool bAuthority = HasAuthority(&CurrentActivationInfo);

	if (!Victim)
	{
		if (bAuthority)
		{
			bool bHitZombie = false;
			if (UMassCrowdSubsystem* CrowdSubsystem = World->GetSubsystem<UMassCrowdSubsystem>())
			{
				bHitZombie = CrowdSubsystem->ApplyPunchDamage(Char, HitRange, Radius, PunchDamage);
				if (bHitZombie)
				{
					Char->Multicast_PlayImpactSound(HitSound, Char->GetActorLocation() + Forward * HitRange);
				}
			}

			if (!bHitZombie)
			{
				PlayMissSwingSound(Char);
			}
		}
		else if (!IsZombieMode())
		{
			PlayMissSwingSound(Char);
		}
		return;
	}

	PendingSwingSound = nullptr;

	if (!bAuthority) return;

	Victim->Multicast_PlayHitReaction(Char->GetActorLocation());

	Char->Multicast_PlayImpactSound(HitSound, Victim->GetActorLocation());

	if (!DamageEffectClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGPunch: %s 没有配 DamageEffectClass，伤害不会生效"), *Char->GetName());
		return;
	}
	if (Victim->GetLifeState() != ECharacterLifeState::Alive && Victim->GetLifeState() != ECharacterLifeState::Downed)
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGPunch: %s 状态=%d 不允许受击"), *Victim->GetName(), (int32)Victim->GetLifeState());
		return;
	}


	UAbilitySystemComponent* SourceASC = Char->GetAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = Victim->GetAbilitySystemComponent();
	if (!SourceASC || !TargetASC)
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGPunch: %s 打到 %s 但 ASC 缺失（Source=%d Target=%d）"),
			*Char->GetName(), *Victim->GetName(), SourceASC != nullptr, TargetASC != nullptr);
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("PUBGPunch: %s 打中 %s（状态=%d）伤害=%.1f"),
		*Char->GetName(), *Victim->GetName(), (int32)Victim->GetLifeState(), PunchDamage);

	FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();

	ContextHandle.AddInstigator(Char, Char);
	FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, 1.f, ContextHandle);
	if (!SpecHandle.IsValid()) return;

	SpecHandle.Data->SetSetByCallerMagnitude(PUBGGameplayTag::PUBG_GE_Damage, -PunchDamage);
	TargetASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);

}
