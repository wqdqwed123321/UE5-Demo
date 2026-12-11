// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class PUBG : ModuleRules
{
	public PUBG(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			"UMG",
			"CommonUI",
			"NetCore",
			"MotionWarping",
			"SlateCore",
			"Slate",
			"Niagara",
			"ProceduralMeshComponent",
			"PhysicsCore",
			"AIModule",
			"MassEntity",
			"MassCommon",
				"MassActors",
			"MassSpawner",
			"MassSignals",
			"MassAIBehavior",
			"MassRepresentation",
			"MassSimulation",
			"StateTreeModule"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {
			"OnlineSubsystem",
			"OnlineSubsystemUtils",
			"Sockets"
		});

	}
}
