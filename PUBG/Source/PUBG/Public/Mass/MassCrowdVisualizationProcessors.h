// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MassEntityQuery.h"
#include "MassProcessor.h"
#include "MassRepresentationProcessor.h"
#include "MassVisualizationLODProcessor.h"
#include "MassCrowdVisualizationProcessors.generated.h"

UCLASS()
class PUBG_API UPUBGMassVisualizationLODProcessor : public UMassVisualizationLODProcessor
{
	GENERATED_BODY()

public:
	UPUBGMassVisualizationLODProcessor();
};

UCLASS()
class PUBG_API UPUBGMassVisualizationProcessor : public UMassVisualizationProcessor
{
	GENERATED_BODY()

public:
	UPUBGMassVisualizationProcessor();
};

