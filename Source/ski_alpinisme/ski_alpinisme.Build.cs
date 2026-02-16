// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ski_alpinisme : ModuleRules
{
	public ski_alpinisme(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"Niagara",
			"Landscape"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"ski_alpinisme",
			"ski_alpinisme/Variant_Platforming",
			"ski_alpinisme/Variant_Platforming/Animation",
			"ski_alpinisme/Variant_Combat",
			"ski_alpinisme/Variant_Combat/AI",
			"ski_alpinisme/Variant_Combat/Animation",
			"ski_alpinisme/Variant_Combat/Gameplay",
			"ski_alpinisme/Variant_Combat/Interfaces",
			"ski_alpinisme/Variant_Combat/UI",
			"ski_alpinisme/Variant_SideScrolling",
			"ski_alpinisme/Variant_SideScrolling/AI",
			"ski_alpinisme/Variant_SideScrolling/Gameplay",
			"ski_alpinisme/Variant_SideScrolling/Interfaces",
			"ski_alpinisme/Variant_SideScrolling/UI",
			"ski_alpinisme/Variant_SkiAlpinisme",
			"ski_alpinisme/Variant_SkiAlpinisme/Terrain",
			"ski_alpinisme/Variant_SkiAlpinisme/Environment",
			"ski_alpinisme/Variant_SkiAlpinisme/Gameplay",
			"ski_alpinisme/Variant_SkiAlpinisme/Interfaces"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
