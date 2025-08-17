// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ProjectD : ModuleRules
{
	public ProjectD(ReadOnlyTargetRules Target) : base(Target)
	{
		PrivateDependencyModuleNames.AddRange(new string[] { "Niagara", "AnimGraphRuntime" });
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
			"GameplayAbilities", "GameplayTags", "GameplayTasks","AIModule",
			"UMG", "Slate", "SlateCore","NavigationSystem","EngineCameras",
			"PhysicsCore", "LevelSequence",
			"MovieScene", "MediaAssets","MovieSceneTracks"
		});

		PublicIncludePaths.AddRange(new string[]
		{
			"ProjectD",
			"ProjectD/Util",
			"ProjectD/Tags",
			"ProjectD/Components",
			"ProjectD/GAS",
			"ProjectD/GAS/ATTR",
			"ProjectD/GAS/GA",
			"ProjectD/GAS/AT",
			"ProjectD/Data",
			"ProjectD/Common",
			"ProjectD/Player",
		});
	}
}
