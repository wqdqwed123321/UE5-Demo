// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassEntityHandle.h"
#include "MassEntityTemplate.h"
#include "MassSubsystemBase.h"
#include "MassCrowdSubsystem.generated.h"

class AMassSpawner;
class APlayerCharacter;

UCLASS()
class PUBG_API UMassCrowdSubsystem : public UMassTickableSubsystemBase
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

	APlayerCharacter* FindNearestPlayer(const FVector& Location);
	bool IsCrowdModeActive() const { return RegisteredSpawner.IsValid(); }
	FVector GetSeparationDirection(FMassEntityHandle Entity, const FVector& Location, float Radius) const;
	void UpdateAgent(FMassEntityHandle Entity, const FVector& Location);
	void RemoveAgent(FMassEntityHandle Entity);
	void RegisterSpawner(AMassSpawner* Spawner, int32 InTargetCount, FMassEntityTemplateID InTemplateID, float InOuterRadius, float InInnerRadius);
	bool ApplyPunchDamage(APlayerCharacter* Instigator, float Range, float Radius, float Damage);
	bool TraceBullet(const FVector& Start, const FVector& End, FMassEntityHandle& OutEntity, FVector& OutHitLocation) const;
	bool DamageAgent(FMassEntityHandle Entity, float Damage, const FVector& SourceLocation, APlayerCharacter* Instigator = nullptr, const FString& WeaponName = FString());
	bool DamagePlayer(APlayerCharacter* Target, const FVector& SourceLocation, const FVector& SourceForward, float Range, float Radius, float Damage);

private:
	void RefreshPlayers();
	FIntPoint GetCell(const FVector& Location) const;
	void RemoveFromCell(FMassEntityHandle Entity, const FIntPoint& Cell);
	void ReplenishAgents();
	void SpawnDeathLoot(const FVector& Location);
	void NotifyZombieKilled(APlayerCharacter* Instigator, const FString& WeaponName);

	UPROPERTY()
	TArray<TWeakObjectPtr<APlayerCharacter>> Players;

	UPROPERTY()
	TWeakObjectPtr<AMassSpawner> RegisteredSpawner;

	TMap<FMassEntityHandle, FVector> AgentLocations;
	TMap<FIntPoint, TArray<FMassEntityHandle>> SpatialCells;

	FMassEntityTemplateID CrowdTemplateID;
	int32 TargetCount = 0;
	float SpawnOuterRadius = 0.f;
	float SpawnInnerRadius = 0.f;
	double NextPlayerRefreshTime = 0.0;
	float ReplenishTime = 0.f;
	static constexpr float CellSize = 200.f;
};
