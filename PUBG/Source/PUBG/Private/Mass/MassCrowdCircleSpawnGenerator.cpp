// Fill out your copyright notice in the Description page of Project Settings.

#include "Mass/MassCrowdCircleSpawnGenerator.h"

#include "GameFramework/Actor.h"
#include "Mass/MassCrowdSubsystem.h"
#include "MassEntityConfigAsset.h"
#include "MassProcessor.h"
#include "MassSpawner.h"
#include "MassSpawnerTypes.h"

void UMassCrowdCircleSpawnGenerator::Generate(UObject& QueryOwner, TConstArrayView<FMassSpawnedEntityType> EntityTypes, int32 Count, FFinishedGeneratingSpawnDataSignature& FinishedGeneratingSpawnPointsDelegate) const
{
	TArray<FMassEntitySpawnDataGeneratorResult> Results;
	AActor* OwnerActor = Cast<AActor>(&QueryOwner);
	if (!OwnerActor || Count <= 0)
	{
		FinishedGeneratingSpawnPointsDelegate.Execute(Results);
		return;
	}

	AMassSpawner* Spawner = Cast<AMassSpawner>(OwnerActor);
	UWorld* World = OwnerActor->GetWorld();
	UMassCrowdSubsystem* CrowdSubsystem = World ? World->GetSubsystem<UMassCrowdSubsystem>() : nullptr;
	int32 LevelCount = Count;
	if (CrowdSubsystem)
	{
		LevelCount = CrowdSubsystem->GetLevelConfig(CrowdSubsystem->GetCurrentLevel()).Count;
	}
	if (Spawner && CrowdSubsystem)
	{
		for (const FMassSpawnedEntityType& EntityType : EntityTypes)
		{
			const UMassEntityConfigAsset* EntityConfig = EntityType.GetEntityConfig();
			if (!EntityConfig) continue;

			const FMassEntityTemplate& EntityTemplate = EntityConfig->GetOrCreateEntityTemplate(*World);
			CrowdSubsystem->RegisterSpawner(Spawner, LevelCount, EntityTemplate.GetTemplateID(), Radius, InnerRadius);
			break;
		}
	}

	BuildResultsFromEntityTypes(LevelCount, EntityTypes, Results);
	FRandomStream RandomStream(GetRandomSelectionSeed());
	const FVector Center = OwnerActor->GetActorLocation();
	const float OuterRadius = FMath::Max(Radius, InnerRadius);
	const float InnerRadiusSquared = FMath::Square(FMath::Min(InnerRadius, OuterRadius));
	const float OuterRadiusSquared = FMath::Square(OuterRadius);
	TSubclassOf<UMassProcessor> SpawnLocationProcessor = LoadClass<UMassProcessor>(nullptr, TEXT("/Script/MassSpawner.MassSpawnLocationProcessor"));

	for (FMassEntitySpawnDataGeneratorResult& Result : Results)
	{
		Result.SpawnDataProcessor = SpawnLocationProcessor;
		Result.SpawnData.InitializeAs<FMassTransformsSpawnData>();
		FMassTransformsSpawnData& SpawnData = Result.SpawnData.GetMutable<FMassTransformsSpawnData>();
		SpawnData.bRandomize = false;
		SpawnData.Transforms.Reserve(Result.NumEntities);

		for (int32 Index = 0; Index < Result.NumEntities; ++Index)
		{
			const float Angle = RandomStream.FRandRange(0.f, 2.f * PI);
			const float Distance = FMath::Sqrt(FMath::Lerp(InnerRadiusSquared, OuterRadiusSquared, RandomStream.FRand()));
			const FVector Location = Center + FVector(FMath::Cos(Angle) * Distance, FMath::Sin(Angle) * Distance, 0.f);
			FTransform& Transform = SpawnData.Transforms.AddDefaulted_GetRef();
			Transform.SetLocation(Location);
			Transform.SetRotation(FRotator(0.f, RandomStream.FRandRange(0.f, 360.f), 0.f).Quaternion());
		}
	}

	FinishedGeneratingSpawnPointsDelegate.Execute(Results);
}
