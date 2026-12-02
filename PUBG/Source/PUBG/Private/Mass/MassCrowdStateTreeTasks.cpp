// Fill out your copyright notice in the Description page of Project Settings.

#include "Mass/MassCrowdStateTreeTasks.h"

#include "Character/PlayerCharacter.h"
#include "Mass/MassCrowdSubsystem.h"
#include "Mass/MassCrowdZombieActor.h"
#include "MassActorSubsystem.h"
#include "MassStateTreeDependency.h"
#include "MassStateTreeExecutionContext.h"
#include "StateTreeLinker.h"

bool FMassCrowdChaseTask::Link(FStateTreeLinker& Linker)
{
	Linker.LinkExternalData(TransformHandle);
	Linker.LinkExternalData(AgentHandle);
	Linker.LinkExternalData(CrowdSubsystemHandle);
	return true;
}

void FMassCrowdChaseTask::GetDependencies(UE::MassBehavior::FStateTreeDependencyBuilder& Builder) const
{
	Builder.AddReadWrite<FTransformFragment>();
	Builder.AddReadWrite<FMassCrowdAgentFragment>();
	Builder.AddReadWrite<UMassCrowdSubsystem>();
}

EStateTreeRunStatus FMassCrowdChaseTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FMassStateTreeExecutionContext& MassContext = static_cast<FMassStateTreeExecutionContext&>(Context);
	FMassCrowdAgentFragment& Agent = MassContext.GetExternalData(AgentHandle);
	Agent.DesiredVelocity = FVector::ZeroVector;
	Agent.bIsAttacking = false;
	return EStateTreeRunStatus::Running;
}

void FMassCrowdChaseTask::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FMassStateTreeExecutionContext& MassContext = static_cast<FMassStateTreeExecutionContext&>(Context);
	FMassCrowdAgentFragment& Agent = MassContext.GetExternalData(AgentHandle);
	Agent.DesiredVelocity = FVector::ZeroVector;
}

EStateTreeRunStatus FMassCrowdChaseTask::Tick(FStateTreeExecutionContext& Context, const float) const
{
	const FMassStateTreeExecutionContext& MassContext = static_cast<FMassStateTreeExecutionContext&>(Context);
	FTransformFragment& Transform = MassContext.GetExternalData(TransformHandle);
	FMassCrowdAgentFragment& Agent = MassContext.GetExternalData(AgentHandle);
	UMassCrowdSubsystem& CrowdSubsystem = MassContext.GetExternalData(CrowdSubsystemHandle);

	if (Agent.Health <= 0.f) return EStateTreeRunStatus::Failed;

	const FVector Location = Transform.GetTransform().GetLocation();
	APlayerCharacter* Target = CrowdSubsystem.FindNearestPlayer(Location);
	if (!Target)
	{
		Agent.DesiredVelocity = FVector::ZeroVector;
		return EStateTreeRunStatus::Running;
	}

	FVector Direction = Target->GetActorLocation() - Location;
	Direction.Z = 0.f;
	const float Distance = Direction.Size();
	const float AttackDistance = Agent.AttackRange + Agent.AttackRadius;
	const bool bInAttackRange = Distance <= AttackDistance;
	Agent.DesiredVelocity = bInAttackRange ? FVector::ZeroVector : Direction / FMath::Max(Distance, KINDA_SMALL_NUMBER) * Agent.MoveSpeed;

	return bInAttackRange ? EStateTreeRunStatus::Succeeded : EStateTreeRunStatus::Running;
}

bool FMassCrowdPunchTask::Link(FStateTreeLinker& Linker)
{
	Linker.LinkExternalData(TransformHandle);
	Linker.LinkExternalData(AgentHandle);
	Linker.LinkExternalData(ActorHandle);
	Linker.LinkExternalData(CrowdSubsystemHandle);
	return true;
}

void FMassCrowdPunchTask::GetDependencies(UE::MassBehavior::FStateTreeDependencyBuilder& Builder) const
{
	Builder.AddReadWrite<FTransformFragment>();
	Builder.AddReadWrite<FMassCrowdAgentFragment>();
	Builder.AddReadWrite<FMassActorFragment>();
	Builder.AddReadWrite<UMassCrowdSubsystem>();
}

EStateTreeRunStatus FMassCrowdPunchTask::EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	InstanceData.ElapsedTime = 0.f;
	InstanceData.CycleDuration = 0.f;
	InstanceData.bDamageApplied = false;

	const FMassStateTreeExecutionContext& MassContext = static_cast<FMassStateTreeExecutionContext&>(Context);
	FTransformFragment& Transform = MassContext.GetExternalData(TransformHandle);
	FMassCrowdAgentFragment& Agent = MassContext.GetExternalData(AgentHandle);
	FMassActorFragment& ActorFragment = MassContext.GetExternalData(ActorHandle);
	UMassCrowdSubsystem& CrowdSubsystem = MassContext.GetExternalData(CrowdSubsystemHandle);
	Agent.DesiredVelocity = FVector::ZeroVector;

	APlayerCharacter* Target = CrowdSubsystem.FindNearestPlayer(Transform.GetTransform().GetLocation());
	if (!Target || Agent.Health <= 0.f) return EStateTreeRunStatus::Succeeded;

	Agent.bIsAttacking = true;
	FVector Direction = Target->GetActorLocation() - Transform.GetTransform().GetLocation();
	Direction.Z = 0.f;
	if (!Direction.IsNearlyZero())
	{
		Transform.GetMutableTransform().SetRotation(Direction.Rotation().Quaternion());
	}

	if (AMassCrowdZombieActor* Zombie = Cast<AMassCrowdZombieActor>(ActorFragment.GetMutable()))
	{
		InstanceData.CycleDuration = Zombie->PlayPunchMontage();
	}
	InstanceData.CycleDuration = FMath::Max(Agent.AttackInterval, InstanceData.CycleDuration);

	return EStateTreeRunStatus::Running;
}

void FMassCrowdPunchTask::ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const
{
	const FMassStateTreeExecutionContext& MassContext = static_cast<FMassStateTreeExecutionContext&>(Context);
	FMassCrowdAgentFragment& Agent = MassContext.GetExternalData(AgentHandle);
	Agent.DesiredVelocity = FVector::ZeroVector;
	Agent.bIsAttacking = false;
}

EStateTreeRunStatus FMassCrowdPunchTask::Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const
{
	FInstanceDataType& InstanceData = Context.GetInstanceData(*this);
	const FMassStateTreeExecutionContext& MassContext = static_cast<FMassStateTreeExecutionContext&>(Context);
	FTransformFragment& Transform = MassContext.GetExternalData(TransformHandle);
	FMassCrowdAgentFragment& Agent = MassContext.GetExternalData(AgentHandle);
	FMassActorFragment& ActorFragment = MassContext.GetExternalData(ActorHandle);
	UMassCrowdSubsystem& CrowdSubsystem = MassContext.GetExternalData(CrowdSubsystemHandle);

	if (Agent.Health <= 0.f) return EStateTreeRunStatus::Failed;

	const FVector Location = Transform.GetTransform().GetLocation();
	APlayerCharacter* Target = CrowdSubsystem.FindNearestPlayer(Location);
	if (!Target) return EStateTreeRunStatus::Succeeded;

	FVector Direction = Target->GetActorLocation() - Location;
	Direction.Z = 0.f;
	const float Distance = Direction.Size();
	const float AttackDistance = Agent.AttackRange + Agent.AttackRadius;
	if (Distance > AttackDistance * 1.25f) return EStateTreeRunStatus::Succeeded;

	if (!Direction.IsNearlyZero())
	{
		Transform.GetMutableTransform().SetRotation(Direction.Rotation().Quaternion());
	}

	Agent.bIsAttacking = true;
	InstanceData.ElapsedTime += DeltaTime;
	if (!InstanceData.bDamageApplied && InstanceData.ElapsedTime >= DamageDelay)
	{
		const FVector Forward = Transform.GetTransform().GetUnitAxis(EAxis::X);
		const bool bHit = CrowdSubsystem.DamagePlayer(Target, Location, Forward, Agent.AttackRange, Agent.AttackRadius, Agent.AttackDamage);
		InstanceData.bDamageApplied = true;

		if (bHit)
		{
			if (AMassCrowdZombieActor* Zombie = Cast<AMassCrowdZombieActor>(ActorFragment.GetMutable()))
			{
				Zombie->NotifyPunchHit();
			}
		}
	}

	if (InstanceData.ElapsedTime >= FMath::Max(DamageDelay, InstanceData.CycleDuration))
	{
		InstanceData.ElapsedTime = 0.f;
		InstanceData.bDamageApplied = false;
		InstanceData.CycleDuration = 0.f;
		if (AMassCrowdZombieActor* Zombie = Cast<AMassCrowdZombieActor>(ActorFragment.GetMutable()))
		{
			InstanceData.CycleDuration = Zombie->PlayPunchMontage();
		}
		InstanceData.CycleDuration = FMath::Max(Agent.AttackInterval, InstanceData.CycleDuration);
	}

	return EStateTreeRunStatus::Running;
}
