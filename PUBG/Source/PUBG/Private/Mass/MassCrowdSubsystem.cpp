// Fill out your copyright notice in the Description page of Project Settings.

#include "Mass/MassCrowdSubsystem.h"

#include "AbilitySystemComponent.h"
#include "Actor/PickupItem.h"
#include "AttributeSet/CharacterAttributeSet.h"
#include "Character/PlayerCharacter.h"
#include "Engine/DataTable.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameMode/PlayGameMode.h"
#include "GameFramework/PlayerController.h"
#include "Mass/MassCrowdTypes.h"
#include "Mass/MassCrowdZombieActor.h"
#include "MassActorSubsystem.h"
#include "MassEntityManager.h"
#include "MassEntitySubsystem.h"
#include "MassSpawner.h"
#include "MassSpawnerSubsystem.h"
#include "MassSpawnerTypes.h"
#include "Object/BackpackItemDefinition.h"
#include "Object/BackpackItemFragment_Ammo.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PlayerState/GlobalPlayerState.h"
#include "PUBGType.h"

void UMassCrowdSubsystem::Tick(float DeltaTime)
{
	UWorld* World = GetWorld();
	if (!World) return;

	RefreshPlayers();
	CheckLevelProgress();
	ReplenishTime -= DeltaTime;
	if (ReplenishTime > 0.f) return;
	ReplenishTime = 1.f;

	{
	}
}

void UMassCrowdSubsystem::RefreshPlayers()
{
	UWorld* World = GetWorld();
	if (!World) return;

	const double CurrentTime = World->GetTimeSeconds();
	if (CurrentTime < NextPlayerRefreshTime) return;
	NextPlayerRefreshTime = CurrentTime + 0.2;
	Players.Reset();

	for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
	{
		const APlayerController* PlayerController = It->Get();
		APlayerCharacter* Player = PlayerController ? Cast<APlayerCharacter>(PlayerController->GetPawn()) : nullptr;
		if (Player && Player->GetLifeState() == ECharacterLifeState::Alive)
		{
			Players.Add(Player);
		}
	}
}

TStatId UMassCrowdSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UMassCrowdSubsystem, STATGROUP_Tickables);
}

APlayerCharacter* UMassCrowdSubsystem::FindNearestPlayer(const FVector& Location)
{
	RefreshPlayers();
	APlayerCharacter* Nearest = nullptr;
	double BestDistanceSquared = TNumericLimits<double>::Max();

	for (const TWeakObjectPtr<APlayerCharacter>& PlayerPtr : Players)
	{
		APlayerCharacter* Player = PlayerPtr.Get();
		if (!Player || Player->GetLifeState() != ECharacterLifeState::Alive) continue;

		const double DistanceSquared = FVector::DistSquared(Player->GetActorLocation(), Location);
		if (DistanceSquared < BestDistanceSquared)
		{
			BestDistanceSquared = DistanceSquared;
			Nearest = Player;
		}
	}

	return Nearest;
}

FVector UMassCrowdSubsystem::GetSeparationDirection(FMassEntityHandle Entity, const FVector& Location, float Radius) const
{
	if (Radius <= 0.f) return FVector::ZeroVector;

	const float RadiusSquared = FMath::Square(Radius);
	const FIntPoint CenterCell = GetCell(Location);
	FVector Separation = FVector::ZeroVector;

	for (int32 X = CenterCell.X - 1; X <= CenterCell.X + 1; ++X)
	{
		for (int32 Y = CenterCell.Y - 1; Y <= CenterCell.Y + 1; ++Y)
		{
			const TArray<FMassEntityHandle>* Entities = SpatialCells.Find(FIntPoint(X, Y));
			if (!Entities) continue;

			for (const FMassEntityHandle OtherEntity : *Entities)
			{
				if (OtherEntity == Entity) continue;
				const FVector* OtherLocation = AgentLocations.Find(OtherEntity);
				if (!OtherLocation) continue;

				FVector Offset = Location - *OtherLocation;
				Offset.Z = 0.f;
				const float DistanceSquared = Offset.SizeSquared();
				if (DistanceSquared >= RadiusSquared) continue;

				if (DistanceSquared <= KINDA_SMALL_NUMBER)
				{
					const float Angle = FMath::Fmod((Entity.Index * 31 + OtherEntity.Index * 17) * 0.0174533f, 2.f * PI);
					Separation += FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.f);
					continue;
				}

				const float Distance = FMath::Sqrt(DistanceSquared);
				Separation += Offset / Distance * (1.f - Distance / Radius);
			}
		}
	}

	return Separation.GetClampedToMaxSize(1.f);
}

FIntPoint UMassCrowdSubsystem::GetCell(const FVector& Location) const
{
	return FIntPoint(FMath::FloorToInt(Location.X / CellSize), FMath::FloorToInt(Location.Y / CellSize));
}

void UMassCrowdSubsystem::RemoveFromCell(FMassEntityHandle Entity, const FIntPoint& Cell)
{
	TArray<FMassEntityHandle>* Entities = SpatialCells.Find(Cell);
	if (!Entities) return;

	Entities->RemoveSingleSwap(Entity);
	if (Entities->Num() == 0)
	{
		SpatialCells.Remove(Cell);
	}
}

void UMassCrowdSubsystem::UpdateAgent(FMassEntityHandle Entity, const FVector& Location)
{
	const FIntPoint NewCell = GetCell(Location);
	if (FVector* PreviousLocation = AgentLocations.Find(Entity))
	{
		const FIntPoint PreviousCell = GetCell(*PreviousLocation);
		if (PreviousCell != NewCell)
		{
			RemoveFromCell(Entity, PreviousCell);
			SpatialCells.FindOrAdd(NewCell).Add(Entity);
		}
		*PreviousLocation = Location;
		return;
	}

	AgentLocations.Add(Entity, Location);
	SpatialCells.FindOrAdd(NewCell).Add(Entity);
}

void UMassCrowdSubsystem::RemoveAgent(FMassEntityHandle Entity)
{
	FVector Location;
	if (AgentLocations.RemoveAndCopyValue(Entity, Location))
	{
		RemoveFromCell(Entity, GetCell(Location));
	}
}

namespace
{
	const FMassCrowdLevelConfig GLevelConfigs[UMassCrowdSubsystem::MaxLevels] =
	{
		{ 50,    5.f,   20.f,  40.f, 380.f, 1.f },
		{ 70,    10.f,  30.f,  40.f, 375.f, 2.f },
		{ 100,   15.f,  40.f,  40.f, 370.f, 3.f },
		{ 130,   20.f,  50.f,  40.f, 365.f, 4.f },
		{ 170,   25.f,  60.f,  40.f, 360.f, 5.f },
		{ 220,   30.f,  70.f,  40.f, 355.f, 6.f },
		{ 280,   35.f,  80.f,  40.f, 350.f, 7.f },
		{ 350,   40.f,  90.f,  40.f, 345.f, 8.f },
		{ 430,   45.f, 100.f,  40.f, 340.f, 9.f },
		{ 520,   50.f, 110.f,  40.f, 335.f, 10.f },
		{ 620,   55.f, 120.f,  40.f, 330.f, 11.f },
		{ 740,   60.f, 130.f,  40.f, 325.f, 12.f },
		{ 880,   65.f, 140.f,  40.f, 320.f, 13.f },
		{ 1030,  70.f, 150.f,  40.f, 315.f, 14.f },
		{ 1200,  75.f, 165.f,  40.f, 310.f, 15.f },
		{ 1400,  80.f, 180.f,  40.f, 305.f, 16.f },
		{ 1620,  85.f, 195.f,  40.f, 300.f, 17.f },
		{ 1870,  90.f, 210.f,  40.f, 295.f, 18.f },
		{ 2150,  95.f, 225.f,  40.f, 290.f, 19.f },
		{ 2450, 100.f, 240.f,  40.f, 285.f, 20.f },
		{ 2800, 105.f, 255.f,  40.f, 275.f, 21.f },
		{ 3200, 110.f, 270.f,  40.f, 265.f, 22.f },
		{ 3650, 115.f, 285.f,  40.f, 255.f, 23.f },
		{ 4150, 120.f, 300.f,  40.f, 245.f, 24.f },
		{ 4700, 125.f, 320.f,  40.f, 235.f, 25.f },
		{ 5300, 130.f, 340.f,  40.f, 225.f, 26.f },
		{ 6000, 135.f, 360.f,  40.f, 215.f, 27.f },
		{ 6800, 140.f, 400.f,  40.f, 205.f, 28.f },
		{ 8200, 145.f, 500.f,  40.f, 180.f, 29.f },
		{ 10000, 150.f, 600.f, 40.f, 150.f, 30.f },
	};
}

const FMassCrowdLevelConfig& UMassCrowdSubsystem::GetDefaultLevelConfig(int32 LevelIndex)
{
	const int32 Index = FMath::Clamp(LevelIndex, 1, MaxLevels) - 1;
	return GLevelConfigs[Index];
}

const FMassCrowdLevelConfig& UMassCrowdSubsystem::GetLevelConfig(int32 LevelIndex)
{
	if (!LevelTable)
	{
		LevelTable = LoadObject<UDataTable>(nullptr, TEXT("/Game/PUBG/DataTable/DT_MassLevel.DT_MassLevel"));
	}

	if (LevelTable)
	{
		const FName RowName(*FString::FromInt(FMath::Clamp(LevelIndex, 1, MaxLevels)));
		if (const FMassCrowdLevelConfig* Row = LevelTable->FindRow<FMassCrowdLevelConfig>(RowName, TEXT("MassLevel"), false))
		{
			return *Row;
		}
	}

	return GetDefaultLevelConfig(LevelIndex);
}

void UMassCrowdSubsystem::StartLevel(int32 LevelIndex)
{
	CurrentLevel = FMath::Clamp(LevelIndex, 1, MaxLevels);
	TargetCount = GetLevelConfig(CurrentLevel).Count;
	LevelStartTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0;
	NextLevelTime = -1.0;
	ReplenishTime = 0.5f;
	ReplenishAgents();
}

void UMassCrowdSubsystem::CheckLevelProgress()
{
	UWorld* World = GetWorld();
	if (!World || World->GetNetMode() == NM_Client) return;
	if (TargetCount <= 0 || AgentLocations.Num() > 0 || CurrentLevel >= MaxLevels)
	{
		NextLevelTime = -1.0;
		return;
	}

	const double Now = World->GetTimeSeconds();
	if (Now - LevelStartTime < 2.0) return;
	if (NextLevelTime < 0.0) NextLevelTime = Now + 2.0;
	if (Now >= NextLevelTime) StartLevel(CurrentLevel + 1);
}

void UMassCrowdSubsystem::RegisterSpawner(AMassSpawner* Spawner, int32 InTargetCount, FMassEntityTemplateID InTemplateID, float InOuterRadius, float InInnerRadius)
{
	if (!Spawner || InTargetCount <= 0 || !InTemplateID.IsValid()) return;

	RegisteredSpawner = Spawner;
	TargetCount = InTargetCount;
	CrowdTemplateID = InTemplateID;
	SpawnOuterRadius = FMath::Max(InOuterRadius, InInnerRadius);
	SpawnInnerRadius = FMath::Max(0.f, FMath::Min(InInnerRadius, SpawnOuterRadius));
	ReplenishTime = 2.f;
	LevelStartTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0;
	NextLevelTime = -1.0;
}

void UMassCrowdSubsystem::ReplenishAgents()
{
	UWorld* World = GetWorld();
	if (!World || World->GetNetMode() == NM_Client) return;

	AMassSpawner* Spawner = RegisteredSpawner.Get();
	if (!Spawner || TargetCount <= 0 || !CrowdTemplateID.IsValid()) return;

	const int32 MissingCount = TargetCount - AgentLocations.Num();
	if (MissingCount <= 0) return;

	UMassSpawnerSubsystem* SpawnerSubsystem = World->GetSubsystem<UMassSpawnerSubsystem>();
	if (!SpawnerSubsystem) return;

	TSubclassOf<UMassProcessor> SpawnLocationProcessor = LoadClass<UMassProcessor>(nullptr, TEXT("/Script/MassSpawner.MassSpawnLocationProcessor"));
	if (!SpawnLocationProcessor) return;

	FMassTransformsSpawnData SpawnData;
	SpawnData.bRandomize = false;
	SpawnData.Transforms.Reserve(MissingCount);

	FRandomStream RandomStream(FMath::Rand());
	const FVector Center = Spawner->GetActorLocation();
	const float InnerRadiusSquared = FMath::Square(SpawnInnerRadius);
	const float OuterRadiusSquared = FMath::Square(SpawnOuterRadius);

	for (int32 Index = 0; Index < MissingCount; ++Index)
	{
		const float Angle = RandomStream.FRandRange(0.f, 2.f * PI);
		const float Distance = FMath::Sqrt(FMath::Lerp(InnerRadiusSquared, OuterRadiusSquared, RandomStream.FRand()));
		const FVector Location = Center + FVector(FMath::Cos(Angle) * Distance, FMath::Sin(Angle) * Distance, 0.f);
		FTransform& Transform = SpawnData.Transforms.AddDefaulted_GetRef();
		Transform.SetLocation(Location);
		Transform.SetRotation(FRotator(0.f, RandomStream.FRandRange(0.f, 360.f), 0.f).Quaternion());
	}

	TArray<FMassEntityHandle> SpawnedEntities;
	SpawnerSubsystem->SpawnEntities(CrowdTemplateID, static_cast<uint32>(MissingCount), FConstStructView::Make(SpawnData), SpawnLocationProcessor, SpawnedEntities);
}

bool UMassCrowdSubsystem::TraceBullet(const FVector& Start, const FVector& End, FMassEntityHandle& OutEntity, FVector& OutHitLocation) const
{
	constexpr float Radius = 45.f;
	const FVector Segment = End - Start;
	const float SegmentLengthSquared = Segment.X * Segment.X + Segment.Y * Segment.Y;
	if (SegmentLengthSquared <= KINDA_SMALL_NUMBER) return false;

	const FIntPoint MinCell = GetCell(FVector(FMath::Min(Start.X, End.X) - Radius, FMath::Min(Start.Y, End.Y) - Radius, 0.f));
	const FIntPoint MaxCell = GetCell(FVector(FMath::Max(Start.X, End.X) + Radius, FMath::Max(Start.Y, End.Y) + Radius, 0.f));
	float BestTime = TNumericLimits<float>::Max();

	for (int32 X = MinCell.X; X <= MaxCell.X; ++X)
	{
		for (int32 Y = MinCell.Y; Y <= MaxCell.Y; ++Y)
		{
			const TArray<FMassEntityHandle>* Entities = SpatialCells.Find(FIntPoint(X, Y));
			if (!Entities) continue;

			for (const FMassEntityHandle Entity : *Entities)
			{
				const FVector* Location = AgentLocations.Find(Entity);
				if (!Location) continue;

				FVector ToAgent = *Location - Start;
				ToAgent.Z = 0.f;
				const float Time = FMath::Clamp((ToAgent.X * Segment.X + ToAgent.Y * Segment.Y) / SegmentLengthSquared, 0.f, 1.f);
				if (Time >= BestTime) continue;

				const FVector HitLocation = Start + Segment * Time;
				const float ClosestZ = FMath::Clamp(HitLocation.Z, Location->Z - 80.f, Location->Z + 80.f);
				const float DeltaX = HitLocation.X - Location->X;
				const float DeltaY = HitLocation.Y - Location->Y;
				const float DeltaZ = HitLocation.Z - ClosestZ;
				if (DeltaX * DeltaX + DeltaY * DeltaY + DeltaZ * DeltaZ > FMath::Square(Radius)) continue;

				BestTime = Time;
				OutEntity = Entity;
				OutHitLocation = HitLocation;
			}
		}
	}

	return BestTime != TNumericLimits<float>::Max();
}

bool UMassCrowdSubsystem::DamageAgent(FMassEntityHandle Entity, float Damage, const FVector& SourceLocation, APlayerCharacter* Instigator, const FString& WeaponName)
{
	if (Damage <= 0.f) return false;

	UMassEntitySubsystem* EntitySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UMassEntitySubsystem>() : nullptr;
	if (!EntitySubsystem) return false;

	FMassEntityManager& EntityManager = EntitySubsystem->GetMutableEntityManager();
	if (!EntityManager.IsEntityActive(Entity)) return false;

	FMassCrowdAgentFragment* Agent = EntityManager.GetFragmentDataPtr<FMassCrowdAgentFragment>(Entity);
	if (!Agent || Agent->Health <= 0.f) return false;

	Agent->Health = FMath::Max(0.f, Agent->Health - Damage);
	Agent->DesiredVelocity = FVector::ZeroVector;
	Agent->bIsAttacking = false;

	AMassCrowdZombieActor* Zombie = nullptr;
	if (FMassActorFragment* ActorFragment = EntityManager.GetFragmentDataPtr<FMassActorFragment>(Entity))
	{
		Zombie = Cast<AMassCrowdZombieActor>(ActorFragment->GetMutable());
	}

	if (Agent->Health <= 0.f)
	{
		RemoveAgent(Entity);
		bool bKeepCorpse = false;
		if (Zombie)
		{
			SpawnDeathLoot(Zombie->GetActorLocation());
			bKeepCorpse = Zombie->StartDeathRagdoll();
		}
		if (bKeepCorpse) Agent->DeathRemaining = 5.f;
		else EntityManager.DestroyEntity(Entity);
		NotifyZombieKilled(Instigator, WeaponName);
	}
	else if (Zombie)
	{
		Zombie->PlayHitReaction(SourceLocation);
	}

	return true;
}

void UMassCrowdSubsystem::NotifyZombieKilled(APlayerCharacter* Instigator, const FString& WeaponName)
{
	if (!Instigator || !Instigator->HasAuthority()) return;

	AGlobalPlayerState* PS = Instigator->GetPlayerState<AGlobalPlayerState>();
	AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(Instigator->GetController());
	if (!PS || !PC) return;

	PS->AddKillCount();
	PC->Client_ZombieKillMessage(WeaponName, PS->GetKillCount());
}

bool UMassCrowdSubsystem::ApplyPunchDamage(APlayerCharacter* Instigator, float Range, float Radius, float Damage)
{
	if (!Instigator || Damage <= 0.f) return false;

	const FVector Forward = Instigator->GetActorForwardVector();
	const FVector Origin = Instigator->GetActorLocation() + FVector(0.f, 0.f, 40.f);
	const float SearchExtent = Range + Radius;
	const FIntPoint MinCell = GetCell(Origin - FVector(SearchExtent, SearchExtent, 0.f));
	const FIntPoint MaxCell = GetCell(Origin + FVector(SearchExtent, SearchExtent, 0.f));

	FMassEntityHandle BestEntity;
	double BestDistanceSquared = TNumericLimits<double>::Max();

	for (int32 X = MinCell.X; X <= MaxCell.X; ++X)
	{
		for (int32 Y = MinCell.Y; Y <= MaxCell.Y; ++Y)
		{
			const TArray<FMassEntityHandle>* Entities = SpatialCells.Find(FIntPoint(X, Y));
			if (!Entities) continue;

			for (const FMassEntityHandle Entity : *Entities)
			{
				const FVector* Location = AgentLocations.Find(Entity);
				if (!Location) continue;

				const FVector ToTarget = *Location + FVector(0.f, 0.f, 40.f) - Origin;
				const float Along = FVector::DotProduct(ToTarget, Forward);
				if (Along < -Radius || Along > Range + Radius) continue;

				const FVector ClosestPoint = Forward * FMath::Clamp(Along, 0.f, Range);
				if (FVector::DistSquared(ToTarget, ClosestPoint) > FMath::Square(Radius)) continue;

				const double DistanceSquared = ToTarget.SizeSquared();
				if (DistanceSquared < BestDistanceSquared)
				{
					BestDistanceSquared = DistanceSquared;
					BestEntity = Entity;
				}
			}
		}
	}

	if (BestDistanceSquared == TNumericLimits<double>::Max()) return false;

	return DamageAgent(BestEntity, Damage, Instigator->GetActorLocation(), Instigator, NSLOCTEXT("PUBG", "Weapon_Fists", "拳头").ToString());
}

void UMassCrowdSubsystem::SpawnDeathLoot(const FVector& Location)
{
	UWorld* World = GetWorld();
	if (!World) return;

	UDataTable* LootTable = LoadObject<UDataTable>(nullptr, TEXT("/Game/PUBG/DataTable/DT_LootTable.DT_LootTable"));
	if (!LootTable) return;

	TArray<const FLootTableRow*> Candidates;
	TArray<float> Weights;
	float TotalWeight = 0.f;
	for (const TPair<FName, uint8*>& Pair : LootTable->GetRowMap())
	{
		const FLootTableRow* Row = reinterpret_cast<const FLootTableRow*>(Pair.Value);
		if (!Row || !Row->ItemDefinition || Row->Weight <= 0.f) continue;
		if (Row->Category == EItemType::Ammo) continue;

		const float Weight = Row->Weight;
		if (Row->Category != EItemType::Attachment && Row->Category != EItemType::Equipment && Row->Category != EItemType::Throwable)
		{
			continue;
		}

		Candidates.Add(Row);
		Weights.Add(Weight);
		TotalWeight += Weight;
	}
	if (Candidates.IsEmpty() || TotalWeight <= 0.f) return;

	float Roll = FMath::FRandRange(0.f, TotalWeight);
	const FLootTableRow* SelectedRow = Candidates.Last();
	for (int32 Index = 0; Index < Candidates.Num(); ++Index)
	{
		Roll -= Weights[Index];
		if (Roll <= 0.f)
		{
			SelectedRow = Candidates[Index];
			break;
		}
	}

	const bool bAmmo = SelectedRow->Category == EItemType::Ammo;
	const int32 Quantity = bAmmo ? FMath::RandRange(15, 30)
		: FMath::RandRange(SelectedRow->MinQuantity, FMath::Max(SelectedRow->MinQuantity, SelectedRow->MaxQuantity));
	const FVector DropLocation = Location + FVector(FMath::FRandRange(-45.f, 45.f), FMath::FRandRange(-45.f, 45.f), -80.f);
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	if (APickupItem* Pickup = World->SpawnActor<APickupItem>(APickupItem::StaticClass(), DropLocation, FRotator::ZeroRotator, SpawnParams))
	{
		Pickup->InitItemData(SelectedRow->ItemDefinition, Quantity);
	}
}

bool UMassCrowdSubsystem::DamagePlayer(APlayerCharacter* Target, const FVector& SourceLocation, const FVector& SourceForward, float Range, float Radius, float Damage)
{
	if (!Target || !Target->HasAuthority() || Damage <= 0.f || Range < 0.f || Radius < 0.f) return false;
	if (Target->GetLifeState() != ECharacterLifeState::Alive) return false;

	UWorld* World = Target->GetWorld();
	const APlayGameMode* PlayGameMode = World ? World->GetAuthGameMode<APlayGameMode>() : nullptr;
	if (PlayGameMode && PlayGameMode->IsMatchEnded()) return false;

	const FVector Forward = SourceForward.GetSafeNormal2D();
	if (Forward.IsNearlyZero()) return false;

	const FVector Origin = SourceLocation + FVector(0.f, 0.f, 40.f);
	const FVector ToTarget = Target->GetActorLocation() + FVector(0.f, 0.f, 40.f) - Origin;
	constexpr float AttackTolerance = 20.f;
	const float Along = FVector::DotProduct(ToTarget, Forward);
	if (Along < -Radius || Along > Range + Radius + AttackTolerance) return false;

	const FVector ClosestPoint = Forward * FMath::Clamp(Along, 0.f, Range);
	if (FVector::DistSquared(ToTarget, ClosestPoint) > FMath::Square(Radius + AttackTolerance)) return false;

	UAbilitySystemComponent* ASC = Target->GetAbilitySystemComponent();
	if (!ASC) return false;

	Target->SetLastKillerPS(nullptr);
	const float Health = ASC->GetNumericAttribute(UCharacterAttributeSet::GetHealthAttribute());
	const float MaxHealth = ASC->GetNumericAttribute(UCharacterAttributeSet::GetMaxHealthAttribute());
	const float NewHealth = FMath::Clamp(Health - Damage, 0.f, MaxHealth);
	ASC->SetNumericAttributeBase(UCharacterAttributeSet::GetHealthAttribute(), NewHealth);
	Target->Multicast_PlayHitReaction(SourceLocation);

	if (NewHealth <= 0.f)
	{
		Target->HandleHealthZero();
	}

	return true;
}
