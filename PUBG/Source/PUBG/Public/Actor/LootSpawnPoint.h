// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PUBGType.h"
#include "LootSpawnPoint.generated.h"

class UBillboardComponent;

UCLASS()
class PUBG_API ALootSpawnPoint : public AActor
{
	GENERATED_BODY()

public:
	ALootSpawnPoint();

	float GetSpawnChance() const { return SpawnChance; }

	EItemType GetCategoryFilter() const { return CategoryFilter; }

	float GetGoodLootBias() const { return GoodLootBias; }

private:
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<USceneComponent> RootScene;
#if WITH_EDITORONLY_DATA
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UBillboardComponent> EditorSprite;
#endif
	UPROPERTY(EditAnywhere, meta = (DisplayName = "刷出几率", ClampMin = "0.0", ClampMax = "1.0"))
	float SpawnChance = 0.7f;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "类别过滤（None=不限）"))
	EItemType CategoryFilter = EItemType::None;
	UPROPERTY(EditAnywhere, meta = (DisplayName = "高级物资权重加成", ClampMin = "0.0"))
	float GoodLootBias = 0.f;
};
