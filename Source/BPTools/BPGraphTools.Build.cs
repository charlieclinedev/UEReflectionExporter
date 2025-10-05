// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BPGraphTools : ModuleRules
{
	public BPGraphTools(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicIncludePaths.AddRange(
			new string[] {
				// ... add public include paths required here ...
			}
			);
				
		
		PrivateIncludePaths.AddRange(
			new string[] {
				// ... add other private include paths required here ...
			}
			);
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"UnrealEd",
				"AssetTools",
				"ContentBrowser",
				"ToolMenus",
				"BlueprintGraph",
				"KismetCompiler",
				"ToolWidgets"
			}
			);
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"EditorStyle",
				"EditorWidgets",
				"GraphEditor",
				"Kismet",
				"KismetWidgets",
				"PropertyEditor",
				"Slate",
				"SlateCore",
				"ToolWidgets",
				"Slate",
				"SlateCore",
				"Json",
				"JsonUtilities",
				"AssetRegistry",
				"UnrealEd",
				"InputCore"
				// ... add private dependencies that you statically link with here ...	
			}
			);
		
		
		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				// ... add any modules that your module loads dynamically here ...
			}
			);
	}
}
