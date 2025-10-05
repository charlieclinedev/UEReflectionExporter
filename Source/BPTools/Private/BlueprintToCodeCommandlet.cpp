// BlueprintToCodeCommandlet.cpp
#include "BlueprintToCodeCommandlet.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/IAssetRegistry.h"

#include "BlueprintCodeGenerator.h"
#include "GraphNodeAnalyzer.h"
#include "BPGraphEditorFunctionLibrary.h"

UBlueprintToCodeCommandlet::UBlueprintToCodeCommandlet()
{
    IsClient = false;
    IsEditor = true;
    IsServer = false;
    LogToConsole = true;
}

void UBlueprintToCodeCommandlet::IterateAssetsWhenReady()
{
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

    if (AssetRegistry.IsLoadingAssets())
    {
        // Wait for asset scanning to complete
        AssetRegistry.OnFilesLoaded().AddLambda([this]()
            {
                // Now iterate through assets
                this->ConvertAllBlueprints();
            });
    }
    else
    {
		ConvertAllBlueprints();
    }
}

void UBlueprintToCodeCommandlet::ConvertAllBlueprints()
{
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

    FARFilter Filter;
	Filter.PackagePaths.Add(TEXT("/Game/TestBpToCode"));
    Filter.ClassPaths.Add(UBlueprint::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;
    Filter.bRecursivePaths = true; // Include subdirectories

    // Get all assets
    TArray<FAssetData> AssetDataList;
    AssetRegistry.GetAssets(Filter, AssetDataList);


    for (const FAssetData& AssetData : AssetDataList)
    {
        if (AssetData.IsInstanceOf(UBlueprint::StaticClass()))
        {
            UE_LOG(LogBPGraphTools, Verbose, TEXT("AssetData"));
            UE_LOG(LogBPGraphTools, Verbose, TEXT("PackageName = %s"), *AssetData.PackageName.ToString());
            UE_LOG(LogBPGraphTools, Verbose, TEXT("PackagePath = %s"), *AssetData.PackagePath.ToString());
            UE_LOG(LogBPGraphTools, Verbose, TEXT("AssetName = %s"), *AssetData.AssetName.ToString());
            UE_LOG(LogBPGraphTools, Verbose, TEXT("AssetClassPath = %s"), *AssetData.AssetClassPath.ToString());
            UE_LOG(LogBPGraphTools, Verbose, TEXT("GetOptionalOuterPathName = %s"), *AssetData.GetOptionalOuterPathName().ToString());

            //UObject* AssetObj = AssetData.GetAsset();
            UBlueprint* Blueprint = Cast<UBlueprint>(AssetData.GetAsset());

			FBlueprintCodeGenerator CodeGen(Blueprint);
            CodeGen.Convert();
			FString OutputFile = FString::Printf(TEXT("Saved/BpCode/%s.txt"), *AssetData.AssetName.ToString());
			FString OutputPath = FPaths::ProjectDir() + OutputFile;
			CodeGen.SaveToFile(OutputPath);
			UE_LOG(LogBPGraphTools, Log, TEXT("Blueprint Code exported to: %s"), *OutputPath);
        }
    }

}

int32 UBlueprintToCodeCommandlet::Main(const FString& Params)
{
    UE_LOG(LogBPGraphTools, Log, TEXT("Starting Export Blueprint to Code..."));

    IterateAssetsWhenReady();

    return 0;
}