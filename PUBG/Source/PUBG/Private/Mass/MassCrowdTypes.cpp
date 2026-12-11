// Fill out your copyright notice in the Description page of Project Settings.

#include "Mass/MassCrowdTypes.h"

#include "Character/PlayerCharacter.h"
#include "Mass/MassCrowdSubsystem.h"
#include "Mass/MassCrowdZombieActor.h"
#include "MassActorSubsystem.h"
#include "MassCommonTypes.h"
#include "MassEntityTemplateRegistry.h"
#include "MassExecutionContext.h"
#include "MassSignalSubsystem.h"
#include "MassStateTreeTypes.h"
#include "CollisionQueryParams.h"
#include "Engine/World.h"

void UMassCrowdAgentTrait::BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const
{
	BuildContext.AddFragment<FTransformFragment>();
	FMassCrowdAgentFragment& Agent = BuildContext.AddFragment_GetRef<FMassCrowdAgentFragment>();
	Agent.Health = FMath::Max(0.f, Health);
	Agent.MoveSpeed = FMath::Max(0.f, MoveSpeed);
	Agent.AttackRange = FMath::Max(0.f, AttackRange);
	Agent.AttackRadius = FMath::Max(0.f, AttackRadius);
	Agent.AttackInterval = FMath::Max(0.1f, AttackInterval);
	Agent.AttackDamage = FMath::Max(0.f, AttackDamage);
	Agent.SeparationRadius = FMath::Max(0.f, SeparationRadius);
}

UMassCrowdMovementProcessor::UMassCrowdMovementProcessor()
	: EntityQuery(*this)
{
	bAutoRegisterWithProcessingPhases = true;
	bRequiresGameThreadExecution = true;
	ExecutionFlags = (int32)EProcessorExecutionFlags::AllNetModes;
	ExecutionOrder.ExecuteInGroup = UE::Mass::ProcessorGroupNames::Movement;
}

void UMassCrowdMovementProcessor::ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager)
{
	EntityQuery.AddRequirement<FTransformFragment>(EMassFragmentAccess::ReadWrite);
	EntityQuery.AddRequirement<FMassCrowdAgentFragment>(EMassFragmentAccess::ReadWrite);
	EntityQuery.AddRequirement<FMassActorFragment>(EMassFragmentAccess::ReadWrite);
}

void UMassCrowdMovementProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
	UWorld* World = Context.GetWorld();
	UMassCrowdSubsystem* CrowdSubsystem = World ? World->GetSubsystem<UMassCrowdSubsystem>() : nullptr;
	UMassSignalSubsystem* SignalSubsystem = World ? World->GetSubsystem<UMassSignalSubsystem>() : nullptr;
	const float DeltaTime = FMath::Min(Context.GetDeltaTimeSeconds(), 0.1f);

	EntityQuery.ForEachEntityChunk(Context, [this, World, CrowdSubsystem, SignalSubsystem, DeltaTime](FMassExecutionContext& ChunkContext)
	{
		const TArrayView<FTransformFragment> Transforms = ChunkContext.GetMutableFragmentView<FTransformFragment>();
		const TArrayView<FMassCrowdAgentFragment> Agents = ChunkContext.GetMutableFragmentView<FMassCrowdAgentFragment>();
		const TArrayView<FMassActorFragment> ActorFragments = ChunkContext.GetMutableFragmentView<FMassActorFragment>();

		for (FMassExecutionContext::FEntityIterator EntityIt = ChunkContext.CreateEntityIterator(); EntityIt; ++EntityIt)
		{
			FMassCrowdAgentFragment& Agent = Agents[EntityIt];
			FTransform& Transform = Transforms[EntityIt].GetMutableTransform();
			const FMassEntityHandle Entity = ChunkContext.GetEntity(EntityIt);

			if (Agent.Health <= 0.f)
			{
				Agent.DesiredVelocity = FVector::ZeroVector;
				Agent.SmoothedVelocity = FVector::ZeroVector;
				Agent.bIsAttacking = false;
				if (Agent.DeathRemaining > 0.f)
				{
					Agent.DeathRemaining -= DeltaTime;
					if (Agent.DeathRemaining > 0.f) continue;
				}
				if (CrowdSubsystem)
				{
					CrowdSubsystem->RemoveAgent(Entity);
				}
				ChunkContext.Defer().DestroyEntity(Entity);
				continue;
			}

			if (!Agent.bStatsInitialized)
			{
				Agent.bStatsInitialized = true;
				const FMassCrowdLevelConfig& LevelCfg = CrowdSubsystem ? CrowdSubsystem->GetLevelConfig(CrowdSubsystem->GetCurrentLevel()) : UMassCrowdSubsystem::GetDefaultLevelConfig(1);
				const float Variant = FMath::FRand();
				Agent.Health = FMath::Lerp(LevelCfg.HealthMin, LevelCfg.HealthMax, Variant);
				Agent.MoveSpeed = FMath::Lerp(LevelCfg.MoveSpeedMax, LevelCfg.MoveSpeedMin, Variant);
				Agent.AttackDamage = LevelCfg.AttackDamage;
			}

			const FVector Location = Transform.GetTranslation();
			APlayerCharacter* Target = CrowdSubsystem ? CrowdSubsystem->FindNearestPlayer(Location) : nullptr;
			FVector Direction = Target ? Target->GetActorLocation() - Location : FVector::ZeroVector;
			Direction.Z = 0.f;
			const float Distance = Direction.Size();
			const float AttackDistance = Agent.AttackRange + Agent.AttackRadius;
			const bool bInAttackRange = Target && Distance <= AttackDistance;
			const FVector MoveDirection = Direction.GetSafeNormal();
			const FVector Separation = CrowdSubsystem ? CrowdSubsystem->GetSeparationDirection(Entity, Location, Agent.SeparationRadius) : FVector::ZeroVector;

			FVector TargetVelocity = FVector::ZeroVector;
			if (Target && bInAttackRange)
			{
				Agent.SmoothedVelocity = FVector::ZeroVector;
			}
			else if (Target)
			{
				FVector Steering = MoveDirection + Separation * 1.2f;
				if (Steering.IsNearlyZero()) Steering = MoveDirection;
				TargetVelocity = Steering.GetSafeNormal() * Agent.MoveSpeed;
			}
			Agent.SmoothedVelocity = FMath::VInterpTo(Agent.SmoothedVelocity, TargetVelocity, DeltaTime, 6.f);
			Agent.DesiredVelocity = Agent.SmoothedVelocity;

			FVector Offset = Agent.DesiredVelocity * DeltaTime;
			Offset.Z = 0.f;
			if (Target && !bInAttackRange)
			{
				const float RemainingDistance = FMath::Max(0.f, Distance - AttackDistance);
				const float ForwardOffset = FVector::DotProduct(Offset, MoveDirection);
				if (ForwardOffset > RemainingDistance)
				{
					Offset += MoveDirection * (RemainingDistance - ForwardOffset);
				}
			}
			FVector NewLocation = Location + Offset;

			Agent.GroundCheckCooldown -= DeltaTime;
			if (World && Agent.GroundCheckCooldown <= 0.f)
			{
				Agent.GroundCheckCooldown = 0.2f + FMath::Fmod(Entity.Index * 0.017f, 0.05f);
				const FVector TraceStart(NewLocation.X, NewLocation.Y, NewLocation.Z + 100.f);
				const FVector TraceEnd(NewLocation.X, NewLocation.Y, NewLocation.Z - 10000.f);
				FCollisionObjectQueryParams ObjectQuery;
				ObjectQuery.AddObjectTypesToQuery(ECC_WorldStatic);
				ObjectQuery.AddObjectTypesToQuery(ECC_WorldDynamic);
				FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(MassCrowdGround), false);
				FHitResult GroundHit;
				if (World->LineTraceSingleByObjectType(GroundHit, TraceStart, TraceEnd, ObjectQuery, QueryParams))
				{
					NewLocation.Z = GroundHit.ImpactPoint.Z + 90.f;
				}
			}

			Transform.SetTranslation(NewLocation);
			FRotator TargetRotation = Transform.GetRotation().Rotator();
			if (Target && bInAttackRange && !MoveDirection.IsNearlyZero())
			{
				TargetRotation = MoveDirection.Rotation();
			}
			else if (!Agent.DesiredVelocity.IsNearlyZero())
			{
				TargetRotation = Agent.DesiredVelocity.Rotation();
			}
			const FRotator SmoothedRotation = FMath::RInterpTo(Transform.GetRotation().Rotator(), TargetRotation, DeltaTime, 8.f);
			Transform.SetRotation(SmoothedRotation.Quaternion());

			if (AMassCrowdZombieActor* Zombie = Cast<AMassCrowdZombieActor>(ActorFragments[EntityIt].GetMutable()))
			{
				Zombie->SetActorTransform(Transform, false, nullptr, ETeleportType::TeleportPhysics);
				Zombie->SetAnimationState(Agent.DesiredVelocity.Size(), Agent.bIsAttacking);
			}

			if (CrowdSubsystem)
			{
				CrowdSubsystem->UpdateAgent(Entity, Transform.GetTranslation());
			}

			Agent.StateTreeUpdateCooldown -= DeltaTime;
			if (SignalSubsystem && Agent.StateTreeUpdateCooldown <= 0.f)
			{
				Agent.StateTreeUpdateCooldown = 0.1f + FMath::Fmod(Entity.Index * 0.013f, 0.03f);
				SignalSubsystem->SignalEntityDeferred(ChunkContext, UE::Mass::Signals::NewStateTreeTaskRequired, Entity);
			}
		}
	});
}
