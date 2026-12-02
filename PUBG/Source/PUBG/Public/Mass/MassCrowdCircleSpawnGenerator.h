// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassEntitySpawnDataGeneratorBase.h"
#include "MassCrowdCircleSpawnGenerator.generated.h"

UCLASS(meta = (DisplayName = "Mass Crowd Circle Spawn"))
class PUBG_API UMassCrowdCircleSpawnGenerator : public UMassEntitySpawnDataGeneratorBase
{
	GENERATED_BODY()

public:
	virtual void Generate(UObject& QueryOwner, TConstArrayView<FMassSpawnedEntityType> EntityTypes, int32 Count, FFinishedGeneratingSpawnDataSignature& FinishedGeneratingSpawnPointsDelegate) const override;

protected:
	UPROPERTY(EditAnywhere, Category = "Circle Spawn", meta = (ClampMin = 0.0f))
	float Radius = 2000.f;

	UPROPERTY(EditAnywhere, Category = "Circle Spawn", meta = (ClampMin = 0.0f))
	float InnerRadius = 0.f;
};
