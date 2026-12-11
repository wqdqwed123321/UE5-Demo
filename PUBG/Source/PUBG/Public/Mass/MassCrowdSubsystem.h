// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassEntityHandle.h"
#include "MassEntityTemplate.h"
#include "MassSubsystemBase.h"
#include "Mass/MassCrowdTypes.h"
#include "MassCrowdSubsystem.generated.h"

class AMassSpawner;
class APlayerCharacter;
class UDataTable;

UCLASS()
class PUBG_API UMassCrowdSubsystem : public UMassTickableSubsystemBase
{
	GENERATED_BODY()

public:
	bool ApplyPunchDamage(APlayerCharacter* Instigator, float Range, float Radius, float Damage);

	bool DamageAgent(FMassEntityHandle Entity, float Damage, const FVector& SourceLocation, APlayerCharacter* Instigator = nullptr, const FString& WeaponName = FString());

	bool DamagePlayer(APlayerCharacter* Target, const FVector& SourceLocation, const FVector& SourceForward, float Range, float Radius, float Damage);

	APlayerCharacter* FindNearestPlayer(const FVector& Location);

	int32 GetCurrentLevel() const { return CurrentLevel; }

	static const FMassCrowdLevelConfig& GetDefaultLevelConfig(int32 LevelIndex);

	const FMassCrowdLevelConfig& GetLevelConfig(int32 LevelIndex);

	int32 GetLevelMaxCount() const { return TargetCount; }

	double GetLevelStartTime() const { return LevelStartTime; }

	int32 GetRemainingCount() const { return AgentLocations.Num(); }

	FVector GetSeparationDirection(FMassEntityHandle Entity, const FVector& Location, float Radius) const;

	virtual TStatId GetStatId() const override;

	bool IsCrowdModeActive() const { return RegisteredSpawner.IsValid(); }

	static constexpr int32 MaxLevels = 30;

	void RegisterSpawner(AMassSpawner* Spawner, int32 InTargetCount, FMassEntityTemplateID InTemplateID, float InOuterRadius, float InInnerRadius);

	void RemoveAgent(FMassEntityHandle Entity);

	void StartLevel(int32 LevelIndex);

	virtual void Tick(float DeltaTime) override;

	bool TraceBullet(const FVector& Start, const FVector& End, FMassEntityHandle& OutEntity, FVector& OutHitLocation) const;

	void UpdateAgent(FMassEntityHandle Entity, const FVector& Location);

private:
	TMap<FMassEntityHandle, FVector> AgentLocations;
	static constexpr float CellSize = 200.f;

	void CheckLevelProgress();

	FMassEntityTemplateID CrowdTemplateID;
	int32 CurrentLevel = 1;

	FIntPoint GetCell(const FVector& Location) const;

	double LevelStartTime = 0.0;
	UPROPERTY()
	TObjectPtr<UDataTable> LevelTable = nullptr;
	double NextLevelTime = -1.0;
	double NextPlayerRefreshTime = 0.0;

	void NotifyZombieKilled(APlayerCharacter* Instigator, const FString& WeaponName);

	UPROPERTY()
	TArray<TWeakObjectPtr<APlayerCharacter>> Players;

	void RefreshPlayers();

	UPROPERTY()
	TWeakObjectPtr<AMassSpawner> RegisteredSpawner;

	void RemoveFromCell(FMassEntityHandle Entity, const FIntPoint& Cell);

	void ReplenishAgents();

	float ReplenishTime = 0.f;
	TMap<FIntPoint, TArray<FMassEntityHandle>> SpatialCells;

	void SpawnDeathLoot(const FVector& Location);

	float SpawnInnerRadius = 0.f;
	float SpawnOuterRadius = 0.f;
	int32 TargetCount = 0;
};
