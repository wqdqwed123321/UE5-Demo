// Fill out your copyright notice in the Description page of Project Settings.

#include "Mass/MassCrowdVisualizationProcessors.h"

#include "MassExecutionContext.h"

UPUBGMassVisualizationLODProcessor::UPUBGMassVisualizationLODProcessor()
{
	bAutoRegisterWithProcessingPhases = true;
	ExecutionFlags = static_cast<uint8>(EProcessorExecutionFlags::Client | EProcessorExecutionFlags::Standalone);
}

UPUBGMassVisualizationProcessor::UPUBGMassVisualizationProcessor()
{
	bAutoRegisterWithProcessingPhases = true;
	ExecutionFlags = static_cast<uint8>(EProcessorExecutionFlags::Client | EProcessorExecutionFlags::Standalone);
}

