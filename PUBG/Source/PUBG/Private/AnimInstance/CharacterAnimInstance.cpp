// Fill out your copyright notice in the Description page of Project Settings.

#include "AnimInstance/CharacterAnimInstance.h"

#include "Character/PlayerCharacter.h"
#include "Mass/MassCrowdZombieActor.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCharacterAnimInstance::NativeBeginPlay()
{
	Super::NativeBeginPlay();

	PlayerCharacter = Cast<APlayerCharacter>(TryGetPawnOwner());
	if (PlayerCharacter)
	{
		CharacterYaw = PlayerCharacter->GetActorRotation().Yaw;
	}
}

void UCharacterAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (PlayerCharacter)
	{
		CharacterGait = PlayerCharacter->GetCharacterGait();
		CharacterAcceleration = PlayerCharacter->GetCharacterMovement()->GetCurrentAcceleration();
		CharacterVelocity = PlayerCharacter->GetVelocity();
		CharacterRotation = PlayerCharacter->GetActorRotation();
		bIsInAir = PlayerCharacter->GetCharacterMovement()->IsFalling();
		CharacterStance = PlayerCharacter->GetCharacterStance();
		ControllerRotator_Yaw = PlayerCharacter->GetControllerRotator_Yaw();
		ControllerRotator_Pitch = PlayerCharacter->GetControllerRotator_Pitch();
		HandIKAlpha = PlayerCharacter->ShouldEnableWeaponIK() ? 1.f : 0.f;
		CurrentLeanDirection = PlayerCharacter->GetCurrentLeanDirection();
		const bool bWantsUpperBody = PlayerCharacter->ShouldEnableUpperBodyAim() || PlayerCharacter->bIsPunching;
		UpperBodyBlendOutElapsed = bWantsUpperBody ? 0.f : UpperBodyBlendOutElapsed + DeltaSeconds;
		UpperBodyAlpha = FMath::FInterpTo(UpperBodyAlpha, UpperBodyBlendOutElapsed < UpperBodyBlendOutDelay ? 1.f : 0.f, DeltaSeconds, 12.f);
	}
	else if (const AMassCrowdZombieActor* Zombie = Cast<AMassCrowdZombieActor>(TryGetPawnOwner()))
	{
		CharacterGait = ECharacterGait::Jog;
		CharacterVelocity = Zombie->GetActorForwardVector() * Zombie->GetMoveSpeed();
		CharacterAcceleration = CharacterVelocity;
		CharacterRotation = Zombie->GetActorRotation();
		CharacterStance = ECharacterStance::Stand;
		ControllerRotator_Yaw = CharacterRotation.Yaw;
		ControllerRotator_Pitch = 0.f;
		CurrentLeanDirection = 0.f;
		HandIKAlpha = 0.f;
		bIsInAir = false;
		const bool bWantsUpperBody = Zombie->IsAttacking();
		UpperBodyBlendOutElapsed = bWantsUpperBody ? 0.f : UpperBodyBlendOutElapsed + DeltaSeconds;
		UpperBodyAlpha = FMath::FInterpTo(UpperBodyAlpha, UpperBodyBlendOutElapsed < UpperBodyBlendOutDelay ? 1.f : 0.f, DeltaSeconds, 12.f);
	}
}

void UCharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);

	bHasAccelerating = !CharacterAcceleration.IsNearlyZero();
	FVector DirectionSource = CharacterVelocity;
	if (!CharacterAcceleration.IsNearlyZero())
	{
		DirectionSource = CharacterAcceleration;
	}

	if (!DirectionSource.IsNearlyZero())
	{
		CharacterDirectionAngle = CalculateDirection(DirectionSource, CharacterRotation);
		float AbsAngle = FMath::Abs(CharacterDirectionAngle);

		if (AbsAngle < 50.f)
		{
			CharacterDirection = ECharacterDirection::Forward;
		}
		else if (AbsAngle > 130.f)
		{
			CharacterDirection = ECharacterDirection::Backward;
		}
		else if (CharacterDirectionAngle > 0.f)
		{
			CharacterDirection = ECharacterDirection::Right;
		}
		else
		{
			CharacterDirection = ECharacterDirection::Left;
		}
	}

	LastFrameCharacterYaw = CharacterYaw;
	CharacterYaw = CharacterRotation.Yaw;
	DeltaActorYaw = FMath::FindDeltaAngleDegrees(LastFrameCharacterYaw, CharacterYaw);
	CharacterLeanAngle = DeltaActorYaw / DeltaSeconds;
	if (CharacterDirection == ECharacterDirection::Backward)
	{
		CharacterLeanAngle *= -1.f;
	}
	CharacterLeanAngle = FMath::Clamp(CharacterLeanAngle, -90.f, 90.f);

	bIsCharacterStanceChanged = (LastFrameCharacterStance != CharacterStance);
	LastFrameCharacterStance = CharacterStance;

	CharacterAO_Yaw = FRotator::NormalizeAxis(ControllerRotator_Yaw - CharacterRotation.Yaw);
	CharacterAO_Pitch = FRotator::NormalizeAxis(ControllerRotator_Pitch - CharacterRotation.Pitch);

	if (bIsInAir)
	{
		if (bWasOnGround)
		{
			MaxFallingSpeed = 0.f;
			bWasOnGround = false;
		}

		if (CharacterVelocity.Z < 0.f)
		{
			float CurrentImpactSpeed = -CharacterVelocity.Z;

			if (CurrentImpactSpeed > MaxFallingSpeed)
			{
				MaxFallingSpeed = CurrentImpactSpeed;
			}
		}
	}
	else
	{
		bWasOnGround = true;
	}

	bIsRising = bIsInAir && CharacterVelocity.Z > 0.f;
	FallSpeed = bIsInAir ? FMath::Max(0.f, -CharacterVelocity.Z) : 0.f;
	FallHorizontalSpeed = bIsInAir ? CharacterVelocity.Size2D() : 0.f;
	bIsFallingStraightDown = bIsInAir && CharacterVelocity.Z < 0.f && FallHorizontalSpeed < 150.f;
	bIsKnockedAirborne = bIsInAir && FallHorizontalSpeed > 700.f;
}
