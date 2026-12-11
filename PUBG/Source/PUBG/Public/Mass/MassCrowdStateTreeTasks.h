// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Mass/MassCrowdTypes.h"
#include "MassActorSubsystem.h"
#include "MassStateTreeTypes.h"
#include "MassCrowdStateTreeTasks.generated.h"

class UMassCrowdSubsystem;

namespace UE::MassBehavior
{
	struct FStateTreeDependencyBuilder;
}

USTRUCT()
struct FMassCrowdChaseTaskInstanceData
{
	GENERATED_BODY()
};

USTRUCT(meta = (DisplayName = "Mass Crowd Chase"))
struct PUBG_API FMassCrowdChaseTask : public FMassStateTreeTaskBase
{
	GENERATED_BODY()
	using FInstanceDataType = FMassCrowdChaseTaskInstanceData;

protected:
	virtual bool Link(FStateTreeLinker& Linker) override;

	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;

	virtual void GetDependencies(UE::MassBehavior::FStateTreeDependencyBuilder& Builder) const override;

	TStateTreeExternalDataHandle<FTransformFragment> TransformHandle;
	TStateTreeExternalDataHandle<FMassCrowdAgentFragment> AgentHandle;
	TStateTreeExternalDataHandle<UMassCrowdSubsystem> CrowdSubsystemHandle;
};

USTRUCT()
struct FMassCrowdPunchTaskInstanceData
{
	GENERATED_BODY()
	UPROPERTY()
	float ElapsedTime = 0.f;
	UPROPERTY()
	float CycleDuration = 0.f;
	UPROPERTY()
	bool bDamageApplied = false;
};

USTRUCT(meta = (DisplayName = "Mass Crowd Punch"))
struct PUBG_API FMassCrowdPunchTask : public FMassStateTreeTaskBase
{
	GENERATED_BODY()
	using FInstanceDataType = FMassCrowdPunchTaskInstanceData;

protected:
	virtual bool Link(FStateTreeLinker& Linker) override;

	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override;

	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override;

	virtual void GetDependencies(UE::MassBehavior::FStateTreeDependencyBuilder& Builder) const override;

	UPROPERTY(EditAnywhere, Category = Parameter)
	float DamageDelay = 0.25f;
	TStateTreeExternalDataHandle<FTransformFragment> TransformHandle;
	TStateTreeExternalDataHandle<FMassCrowdAgentFragment> AgentHandle;
	TStateTreeExternalDataHandle<FMassActorFragment> ActorHandle;
	TStateTreeExternalDataHandle<UMassCrowdSubsystem> CrowdSubsystemHandle;
};
