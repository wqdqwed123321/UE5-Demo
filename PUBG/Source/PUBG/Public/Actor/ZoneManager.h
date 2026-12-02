#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PUBGType.h"
#include "ZoneManager.generated.h"

class UGameplayEffect;

UCLASS()
class PUBG_API AZoneManager : public AActor
{
	GENERATED_BODY()

public:
	AZoneManager();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

public:
	FVector GetCurrentCenter() const { return CurrentCenter; }
	float GetCurrentRadius() const { return CurrentRadius; }
	FVector GetTargetCenter() const { return TargetCenter; }
	float GetTargetRadius() const { return TargetRadius; }
	EZoneState GetZoneState() const { return ZoneState; }
	float GetStateTimeRemaining() const { return StateTimeRemaining; }
	int32 GetPhaseIndex() const { return PhaseIndex; }

	void BeginMatch() { bMatchStarted = true; }

protected:
	void PickTargetCircle();
	void ApplyZoneDamage();
	float GetCurrentDamagePerSecond() const;

protected:
	UPROPERTY(EditAnywhere, meta = (DisplayName = "阶段表"))
	TArray<FZonePhaseInfo> Phases;

	UPROPERTY(EditAnywhere, meta = (DisplayName = "初始圈半径"))
	float InitialRadius = 71000.f;

	UPROPERTY(EditAnywhere, meta = (DisplayName = "伤害效果"))
	TSubclassOf<UGameplayEffect> DamageEffectClass;

protected:
	UPROPERTY(Replicated)
	FVector_NetQuantize CurrentCenter = FVector::ZeroVector;

	UPROPERTY(Replicated)
	float CurrentRadius = 71000.f;

	UPROPERTY(Replicated)
	FVector_NetQuantize TargetCenter = FVector::ZeroVector;

	UPROPERTY(Replicated)
	float TargetRadius = 71000.f;

	UPROPERTY(Replicated)
	EZoneState ZoneState = EZoneState::Waiting;

	UPROPERTY(Replicated)
	float StateTimeRemaining = 0.f;

	UPROPERTY(Replicated)
	int32 PhaseIndex = -1;

private:
	float ServerStateTimeLeft = 0.f;
	float RepTimer = 0.f;
	FVector ShrinkStartCenter = FVector::ZeroVector;
	float ShrinkStartRadius = 0.f;
	float ShrinkDuration = 1.f;

	bool bMatchStarted = true;

	FTimerHandle DamageTimerHandle;
};
