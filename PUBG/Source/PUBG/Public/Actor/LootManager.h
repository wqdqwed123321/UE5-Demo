// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PUBGType.h"
#include "LootManager.generated.h"

class UBackpackItemDefinition;
class ALootSpawnPoint;

UCLASS()
class PUBG_API ALootManager : public AActor
{
	GENERATED_BODY()

public:
	ALootManager();

protected:
	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

private:
	void SpawnLoot();

	const FLootTableRow* RollLootRow(EItemType CategoryFilter, float GoodLootBias = 0.f) const;

	void SpawnMatchingAmmo(TSubclassOf<UBackpackItemDefinition> WeaponDefinition, const FVector& NearLocation);

private:
	UPROPERTY(EditAnywhere, meta = (DisplayName = "掉落表"))
	TObjectPtr<UDataTable> DT_LootTable;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "武器附带弹药几率", ClampMin = "0.0", ClampMax = "1.0"))
	float WeaponAmmoChance = 0.8f;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "附带弹药最少堆数", ClampMin = "1"))
	int32 AmmoStackMin = 1;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "附带弹药最多堆数", ClampMin = "1"))
	int32 AmmoStackMax = 2;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "每帧生成点数上限", ClampMin = "1"))
	int32 SpawnsPerTick = 150;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "每帧时间预算(ms)", ClampMin = "0.1"))
	float SpawnTimeBudgetMs = 1.5f;

private:
	TArray<TObjectPtr<ALootSpawnPoint>> PendingPoints;
	int32 SpawnCursor = 0;
	int32 SkippedByChance = 0;
	int32 SpawnedCount = 0;
	int32 BadRowCount = 0;
};
