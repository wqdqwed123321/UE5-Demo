// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "LagCompensationSubsystem.generated.h"

USTRUCT()
struct FRewindSample
{
	GENERATED_BODY()
	UPROPERTY()
	FVector Location = FVector::ZeroVector;
	UPROPERTY()
	float ServerTime = 0.f;
};

UCLASS()
class PUBG_API ULagCompensationSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	float GetMaxRewindSeconds() const { return HistorySeconds; }

	FVector GetRewoundLocation(const AActor* Target, float RewindTime) const;

	virtual TStatId GetStatId() const override;

	bool HasHistoryFor(const AActor* Target) const;

	bool RewindTraceHit(const AActor* Shooter, const FVector& Start, const FVector& End, float RewindTime, FHitResult& OutHit) const;

	virtual void Tick(float DeltaTime) override;

protected:
	TMap<TWeakObjectPtr<AActor>, TArray<FRewindSample>> History;
	UPROPERTY(EditDefaultsOnly, Category = "LagCompensation")
	float HistorySeconds = 1.2f;
	float SampleAccumulator = 0.f;
	UPROPERTY(EditDefaultsOnly, Category = "LagCompensation")
	float SampleInterval = 0.033f;
};
