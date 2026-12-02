// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MassCrowdZombieActor.generated.h"

class USkeletalMeshComponent;
class UAnimMontage;
class USoundBase;

UCLASS(Blueprintable)
class PUBG_API AMassCrowdZombieActor : public APawn
{
	GENERATED_BODY()

public:
	AMassCrowdZombieActor();
	void SetAnimationState(float InMoveSpeed, bool bInIsAttacking);
	float PlayPunchMontage();
	void NotifyPunchHit();
	void PlayHitReaction(const FVector& SourceLocation);
	bool StartDeathRagdoll();
	float GetMoveSpeed() const { return MoveSpeed; }
	bool IsAttacking() const { return bIsAttacking; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<USkeletalMeshComponent> Mesh;

	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	float MoveSpeed = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Animation")
	bool bIsAttacking = false;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TArray<TObjectPtr<UAnimMontage>> PunchMontages;

	UPROPERTY(EditDefaultsOnly, Category = "Animation|Sound")
	TArray<TObjectPtr<USoundBase>> PunchSwingSounds;

	UPROPERTY(EditDefaultsOnly, Category = "Animation|Sound")
	TObjectPtr<USoundBase> PunchHitSound;

	UPROPERTY(EditDefaultsOnly, Category = "Animation|Sound")
	float PunchSoundDelay = 0.4f;

private:
	void PlayPendingSwingSound();
	void BroadcastPunchSound(USoundBase* Sound, const FVector& Location);

	FTimerHandle PunchSoundTimerHandle;
	TObjectPtr<USoundBase> PendingSwingSound;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontageFront;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontageBack;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontageLeft;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontageRight;

	float LastHitReactionTime = -100.f;
};
