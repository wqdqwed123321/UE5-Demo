// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PUBGType.h"
#include "Animation/AnimInstance.h"
#include "CharacterAnimInstance.generated.h"

class APlayerCharacter;

UCLASS()
class PUBG_API UCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeBeginPlay() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

public:
	ECharacterGait GetCharacterGait() const { return CharacterGait; }
	ECharacterStance GetCharacterStance() const { return CharacterStance; }
	ECharacterDirection GetCharacterDirection() const { return CharacterDirection; }
	FVector GetCharacterVelocity() const { return CharacterVelocity; }
	float GetCharacterDirectionAngle() const { return CharacterDirectionAngle; }
	float GetCharacterLeanAngle() const { return CharacterLeanAngle; }
	float GetCharacterAO_Yaw() const { return CharacterAO_Yaw; }
	float GetCharacterAO_Pitch() const { return CharacterAO_Pitch; }
	float GetTurnYawCurveDeltaValue() const { return TurnYawCurveDeltaValue; }
	bool GetIsCharacterStanceChanged() const { return bIsCharacterStanceChanged; }
	float GetCurrentLeanDirection() const { return CurrentLeanDirection; }
	float GetMaxFallingSpeed() const { return MaxFallingSpeed; }

protected:
	UPROPERTY(BlueprintReadOnly)
	bool bHasAccelerating;

	UPROPERTY(BlueprintReadOnly)
	bool bIsInAir;

	UPROPERTY(BlueprintReadOnly)
	float MaxFallingSpeed;

	UPROPERTY(BlueprintReadOnly)
	float FallSpeed = 0.f;

	UPROPERTY(BlueprintReadOnly)
	float FallHorizontalSpeed = 0.f;

	UPROPERTY(BlueprintReadOnly)
	bool bIsRising = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsFallingStraightDown = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsKnockedAirborne = false;

	UPROPERTY(BlueprintReadOnly)
	FVector CharacterVelocity;

	UPROPERTY(BlueprintReadOnly)
	ECharacterDirection CharacterDirection = ECharacterDirection::Forward;

	UPROPERTY(BlueprintReadOnly)
	float CharacterAO_Yaw;

	UPROPERTY(BlueprintReadOnly)
	float UpperBodyAlpha;

	UPROPERTY(BlueprintReadWrite)
	float TurnYawCurveDeltaValue;

	UPROPERTY(BlueprintReadOnly)
	float HandIKAlpha = 0.f;

private:
	UPROPERTY()
	TObjectPtr<APlayerCharacter> PlayerCharacter;

private:

	float UpperBodyBlendOutElapsed = 0.f;

	ECharacterGait CharacterGait;
	ECharacterStance CharacterStance;
	ECharacterStance LastFrameCharacterStance;
	FVector CharacterAcceleration;
	FRotator CharacterRotation;
	float CharacterDirectionAngle;
	float CharacterYaw;
	float LastFrameCharacterYaw;
	float DeltaActorYaw;
	float CharacterAO_Pitch;
	float CharacterLeanAngle;
	float ControllerRotator_Yaw;
	float ControllerRotator_Pitch;
	float CurrentLeanDirection;
	bool bIsCharacterStanceChanged;
	bool bWasOnGround = true;

public:

	UPROPERTY(EditDefaultsOnly)
	float UpperBodyBlendOutDelay = 0.1f;
};
