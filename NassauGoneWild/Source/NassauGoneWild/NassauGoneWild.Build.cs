// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class NassauGoneWild : ModuleRules
{
	public NassauGoneWild(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"NassauGoneWild",
			"NassauGoneWild/Variant_Platforming",
			"NassauGoneWild/Variant_Platforming/Animation",
			"NassauGoneWild/Variant_Combat",
			"NassauGoneWild/Variant_Combat/AI",
			"NassauGoneWild/Variant_Combat/Animation",
			"NassauGoneWild/Variant_Combat/Gameplay",
			"NassauGoneWild/Variant_Combat/Interfaces",
			"NassauGoneWild/Variant_Combat/UI",
			"NassauGoneWild/Variant_SideScrolling",
			"NassauGoneWild/Variant_SideScrolling/AI",
			"NassauGoneWild/Variant_SideScrolling/Gameplay",
			"NassauGoneWild/Variant_SideScrolling/Interfaces",
			"NassauGoneWild/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
