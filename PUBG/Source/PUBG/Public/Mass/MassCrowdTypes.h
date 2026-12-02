// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassCommonFragments.h"
#include "MassEntityQuery.h"
#include "MassEntityTraitBase.h"
#include "MassProcessor.h"
#include "MassCrowdTypes.generated.h"

USTRUCT()
struct PUBG_API FMassCrowdAgentFragment : public FMassFragment
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float Health = 10.f;

	UPROPERTY(EditAnywhere)
	float MoveSpeed = 180.f;

	UPROPERTY(EditAnywhere)
	float AttackRange = 40.f;

	UPROPERTY(EditAnywhere)
	float AttackRadius = 34.f;

	UPROPERTY(EditAnywhere)
	float AttackInterval = 0.5f;

	UPROPERTY(EditAnywhere)
	float AttackDamage = 15.f;

	UPROPERTY(EditAnywhere)
	float SeparationRadius = 80.f;


	UPROPERTY()
	FVector DesiredVelocity = FVector::ZeroVector;

	UPROPERTY()
	FVector SmoothedVelocity = FVector::ZeroVector;

	UPROPERTY()
	float DeathRemaining = 0.f;

	UPROPERTY()
	bool bIsAttacking = false;

	UPROPERTY()
	bool bStatsInitialized = false;

	UPROPERTY()
	float GroundCheckCooldown = 0.f;

	UPROPERTY()
	float StateTreeUpdateCooldown = 0.f;

};

UCLASS(meta = (DisplayName = "Mass Crowd Agent"))
class PUBG_API UMassCrowdAgentTrait : public UMassEntityTraitBase
{
	GENERATED_BODY()

protected:
	virtual void BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const override;

	UPROPERTY(EditAnywhere)
	float Health = 10.f;

	UPROPERTY(EditAnywhere)
	float MoveSpeed = 180.f;

	UPROPERTY(EditAnywhere)
	float AttackRange = 40.f;

	UPROPERTY(EditAnywhere)
	float AttackRadius = 34.f;

	UPROPERTY(EditAnywhere)
	float AttackInterval = 0.5f;

	UPROPERTY(EditAnywhere)
	float AttackDamage = 15.f;

	UPROPERTY(EditAnywhere)
	float SeparationRadius = 80.f;

};

UCLASS()
class PUBG_API UMassCrowdMovementProcessor : public UMassProcessor
{
	GENERATED_BODY()

public:
	UMassCrowdMovementProcessor();

protected:
	virtual void ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager) override;
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override;

private:
	FMassEntityQuery EntityQuery;
};
