// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PUBGType.h"
#include "Actor/ZoneWallActor.h"
#include "Actor/ZoneBlueCameraModifier.h"
#include "ZoneManager.generated.h"

class UGameplayEffect;

UCLASS()
class PUBG_API AZoneManager : public AActor
{
	GENERATED_BODY()

public:
	AZoneManager();

	void BeginMatch() { bMatchStarted = true; }

	virtual void BeginPlay() override;

	FVector GetCurrentCenter() const { return CurrentCenter; }

	float GetCurrentRadius() const { return CurrentRadius; }

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	int32 GetPhaseIndex() const { return PhaseIndex; }

	float GetStateTimeRemaining() const { return StateTimeRemaining; }

	FVector GetTargetCenter() const { return TargetCenter; }

	float GetTargetRadius() const { return TargetRadius; }

	EZoneState GetZoneState() const { return ZoneState; }

	virtual void Tick(float DeltaTime) override;

protected:
	void ApplyZoneDamage();

	UPROPERTY(Replicated)
	FVector_NetQuantize CurrentCenter = FVector::ZeroVector;
	UPROPERTY(Replicated)
	float CurrentRadius = 71000.f;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "伤害效果"))
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	void EnsureZoneWall();

	float GetCurrentDamagePerSecond() const;

	UPROPERTY(EditAnywhere, meta = (DisplayName = "初始圈半径"))
	float InitialRadius = 71000.f;
	UPROPERTY(Transient)
	TObjectPtr<UZoneBlueCameraModifier> LocalBlueTintModifier;
	UPROPERTY(Replicated)
	int32 PhaseIndex = -1;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "阶段表"))
	TArray<FZonePhaseInfo> Phases;

	void PickTargetCircle();

	UPROPERTY(Replicated)
	float StateTimeRemaining = 0.f;
	UPROPERTY(Replicated)
	FVector_NetQuantize TargetCenter = FVector::ZeroVector;
	UPROPERTY(Replicated)
	float TargetRadius = 71000.f;

	void TickLocalBlueTint();

	void TickZoneWall();

	UPROPERTY(Replicated)
	EZoneState ZoneState = EZoneState::Waiting;
	UPROPERTY()
	TObjectPtr<AZoneWallActor> ZoneWall;
	UPROPERTY(EditAnywhere, Category = "ZoneWall", meta = (DisplayName = "蓝墙类"))
	TSubclassOf<AZoneWallActor> ZoneWallClass;
	UPROPERTY(EditAnywhere, Category = "ZoneWall", meta = (DisplayName = "在世界中绘制蓝墙"))
	bool bDrawZoneWall = true;

private:
	FTimerHandle DamageTimerHandle;
	float RepTimer = 0.f;
	float ServerStateTimeLeft = 0.f;
	float ShrinkDuration = 1.f;
	FVector ShrinkStartCenter = FVector::ZeroVector;
	float ShrinkStartRadius = 0.f;
	bool bMatchStarted = true;
};
