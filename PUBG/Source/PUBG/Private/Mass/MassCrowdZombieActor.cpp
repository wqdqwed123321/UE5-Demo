// Fill out your copyright notice in the Description page of Project Settings.

#include "Mass/MassCrowdZombieActor.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerController/GlobalPlayerController.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AMassCrowdZombieActor::AMassCrowdZombieActor()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(SceneRoot);

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(SceneRoot);
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetGenerateOverlapEvents(false);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> Punch1(TEXT("/Game/PUBG/Animation/Motion/Unarmed_Combat_Upperbody_Attack_1_Take_001_Montage"));
	static ConstructorHelpers::FObjectFinder<UAnimMontage> Punch2(TEXT("/Game/PUBG/Animation/Motion/Unarmed_Combat_Upperbody_Attack_2_Take_001_Montage"));
	static ConstructorHelpers::FObjectFinder<UAnimMontage> Punch3(TEXT("/Game/PUBG/Animation/Motion/Unarmed_Combat_Upperbody_Attack_3_Take_001_Montage"));
	if (Punch1.Succeeded()) PunchMontages.Add(Punch1.Object);
	if (Punch2.Succeeded()) PunchMontages.Add(Punch2.Object);
	if (Punch3.Succeeded()) PunchMontages.Add(Punch3.Object);

	static ConstructorHelpers::FObjectFinder<UAnimMontage> HitFront(TEXT("/Game/PUBG/Animation/Motion/MM_HitReact_Front_Med_01_Montage"));
	static ConstructorHelpers::FObjectFinder<UAnimMontage> HitBack(TEXT("/Game/PUBG/Animation/Motion/MM_HitReact_Back_Med_01_Montage"));
	static ConstructorHelpers::FObjectFinder<UAnimMontage> HitLeft(TEXT("/Game/PUBG/Animation/Motion/MM_HitReact_Left_Med_01_Montage"));
	static ConstructorHelpers::FObjectFinder<UAnimMontage> HitRight(TEXT("/Game/PUBG/Animation/Motion/MM_HitReact_Right_Med_01_Montage"));
	if (HitFront.Succeeded()) HitReactMontageFront = HitFront.Object;
	if (HitBack.Succeeded()) HitReactMontageBack = HitBack.Object;
	if (HitLeft.Succeeded()) HitReactMontageLeft = HitLeft.Object;
	if (HitRight.Succeeded()) HitReactMontageRight = HitRight.Object;

	PunchSwingSounds.SetNum(3);
}

void AMassCrowdZombieActor::SetAnimationState(float InMoveSpeed, bool bInIsAttacking)
{
	MoveSpeed = InMoveSpeed;
	bIsAttacking = bInIsAttacking;
}

float AMassCrowdZombieActor::PlayPunchMontage()
{
	UAnimInstance* AnimInstance = Mesh ? Mesh->GetAnimInstance() : nullptr;
	if (!AnimInstance) return 0.f;

	TArray<UAnimMontage*> ValidMontages;
	for (UAnimMontage* Montage : PunchMontages)
	{
		if (!Montage) continue;
		if (AnimInstance->Montage_IsPlaying(Montage)) return Montage->GetPlayLength();
		ValidMontages.Add(Montage);
	}

	if (ValidMontages.Num() == 0) return 0.f;
	UAnimMontage* SelectedMontage = ValidMontages[FMath::RandRange(0, ValidMontages.Num() - 1)];
	AnimInstance->Montage_Play(SelectedMontage);

	TArray<USoundBase*> ValidSounds;
	for (USoundBase* Sound : PunchSwingSounds)
	{
		if (Sound) ValidSounds.Add(Sound);
	}
	PendingSwingSound = ValidSounds.Num() > 0 ? ValidSounds[FMath::RandRange(0, ValidSounds.Num() - 1)] : nullptr;

	if (PendingSwingSound && GetWorld())
	{
		if (PunchSoundDelay <= 0.f)
		{
			PlayPendingSwingSound();
		}
		else
		{
			GetWorldTimerManager().SetTimer(PunchSoundTimerHandle, this, &AMassCrowdZombieActor::PlayPendingSwingSound, PunchSoundDelay, false);
		}
	}

	return SelectedMontage->GetPlayLength();
}

void AMassCrowdZombieActor::NotifyPunchHit()
{
	if (GetWorld())
	{
		GetWorldTimerManager().ClearTimer(PunchSoundTimerHandle);
	}
	PendingSwingSound = nullptr;

	if (PunchHitSound)
	{
		BroadcastPunchSound(PunchHitSound, GetActorLocation());
	}
}

void AMassCrowdZombieActor::PlayPendingSwingSound()
{
	GetWorldTimerManager().ClearTimer(PunchSoundTimerHandle);

	USoundBase* Sound = PendingSwingSound;
	PendingSwingSound = nullptr;
	if (!Sound) return;

	BroadcastPunchSound(Sound, GetActorLocation());
}

void AMassCrowdZombieActor::BroadcastPunchSound(USoundBase* Sound, const FVector& Location)
{
	if (!Sound || !GetWorld()) return;

	if (HasAuthority())
	{
		constexpr float MaxHearDistance = 3000.f;
		const float MaxHearDistSq = FMath::Square(MaxHearDistance);
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(It->Get());
			if (!PC || !PC->GetPawn()) continue;
			if (FVector::DistSquared(PC->GetPawn()->GetActorLocation(), Location) > MaxHearDistSq) continue;
			PC->Client_PlaySoundAtLocation(Sound, Location);
		}
		return;
	}

	UGameplayStatics::PlaySoundAtLocation(this, Sound, Location);
}

void AMassCrowdZombieActor::PlayHitReaction(const FVector& SourceLocation)
{
	UAnimInstance* AnimInstance = Mesh ? Mesh->GetAnimInstance() : nullptr;
	if (!AnimInstance || Mesh->IsSimulatingPhysics()) return;

	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	if (Now - LastHitReactionTime < 0.2f) return;

	FVector ToSource = SourceLocation - GetActorLocation();
	ToSource.Z = 0.f;
	if (ToSource.IsNearlyZero()) ToSource = GetActorForwardVector();
	ToSource.Normalize();

	const float ForwardDot = FVector::DotProduct(GetActorForwardVector(), ToSource);
	const float RightDot = FVector::DotProduct(GetActorRightVector(), ToSource);
	UAnimMontage* MontageToPlay = HitReactMontageFront;
	if (ForwardDot < -0.5f) MontageToPlay = HitReactMontageBack;
	else if (ForwardDot <= 0.5f && RightDot > 0.f) MontageToPlay = HitReactMontageRight;
	else if (ForwardDot <= 0.5f) MontageToPlay = HitReactMontageLeft;

	if (!MontageToPlay) return;
	AnimInstance->Montage_Play(MontageToPlay);
	LastHitReactionTime = Now;
}

bool AMassCrowdZombieActor::StartDeathRagdoll()
{
	if (!Mesh || !Mesh->GetSkeletalMeshAsset() || !Mesh->GetPhysicsAsset()) return false;
	if (Mesh->IsSimulatingPhysics()) return true;

	if (UAnimInstance* AnimInstance = Mesh->GetAnimInstance())
	{
		AnimInstance->Montage_Stop(0.f);
	}
	Mesh->SetAnimationMode(EAnimationMode::AnimationCustomMode);
	Mesh->SetCollisionProfileName(TEXT("Ragdoll"));
	Mesh->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	Mesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	Mesh->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	Mesh->SetAllBodiesSimulatePhysics(true);
	Mesh->SetSimulatePhysics(true);
	Mesh->WakeAllRigidBodies();
	return Mesh->IsSimulatingPhysics();
}
