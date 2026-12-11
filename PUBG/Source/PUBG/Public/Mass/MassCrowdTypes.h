// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassCommonFragments.h"
#include "MassEntityQuery.h"
#include "MassEntityTraitBase.h"
#include "MassProcessor.h"
#include "MassCrowdTypes.generated.h"

USTRUCT(BlueprintType)
struct PUBG_API FMassCrowdLevelConfig
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackDamage = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Count = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HealthMax = 20.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HealthMin = 10.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MoveSpeedMax = 400.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MoveSpeedMin = 40.f;
};

USTRUCT()
struct PUBG_API FMassCrowdAgentFragment : public FMassFragment
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)
	float AttackDamage = 1.f;
	UPROPERTY(EditAnywhere)
	float AttackInterval = 0.5f;
	UPROPERTY(EditAnywhere)
	float AttackRadius = 34.f;
	UPROPERTY(EditAnywhere)
	float AttackRange = 40.f;
	UPROPERTY()
	float DeathRemaining = 0.f;
	UPROPERTY()
	FVector DesiredVelocity = FVector::ZeroVector;
	UPROPERTY()
	float GroundCheckCooldown = 0.f;
	UPROPERTY(EditAnywhere)
	float Health = 10.f;
	UPROPERTY(EditAnywhere)
	float MoveSpeed = 180.f;
	UPROPERTY(EditAnywhere)
	float SeparationRadius = 80.f;
	UPROPERTY()
	FVector SmoothedVelocity = FVector::ZeroVector;
	UPROPERTY()
	float StateTreeUpdateCooldown = 0.f;
	UPROPERTY()
	bool bIsAttacking = false;
	UPROPERTY()
	bool bStatsInitialized = false;
};

UCLASS(meta = (DisplayName = "Mass Crowd Agent"))
class PUBG_API UMassCrowdAgentTrait : public UMassEntityTraitBase
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditAnywhere)
	float AttackDamage = 1.f;
	UPROPERTY(EditAnywhere)
	float AttackInterval = 0.5f;
	UPROPERTY(EditAnywhere)
	float AttackRadius = 34.f;
	UPROPERTY(EditAnywhere)
	float AttackRange = 40.f;

	virtual void BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const override;

	UPROPERTY(EditAnywhere)
	float Health = 10.f;
	UPROPERTY(EditAnywhere)
	float MoveSpeed = 180.f;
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
