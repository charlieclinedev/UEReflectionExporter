// ReflectionExportCommandlet.cpp
#include "ReflectionExportCommandlet.h"
#include "HAL/FileManager.h"
#include "Misc/FileHelper.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/IAssetRegistry.h"

#include "BPGraphEditorFunctionLibrary.h"

UReflectionExportCommandlet::UReflectionExportCommandlet()
{
    IsClient = false;
    IsEditor = true;
    IsServer = false;
    LogToConsole = true;
}

void UReflectionExportCommandlet::IterateAssetsWhenReady()
{
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

    if (AssetRegistry.IsLoadingAssets())
    {
        // Wait for asset scanning to complete
        AssetRegistry.OnFilesLoaded().AddLambda([this]()
            {
                // Now iterate through assets
                this->ExportAllReflection();
            });
    }
    else
    {
        ExportAllReflection();
    }
}

void UReflectionExportCommandlet::ExportAllReflection()
{
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

    FARFilter Filter;
    Filter.ClassPaths.Add(UBlueprint::StaticClass()->GetClassPathName());
    Filter.bRecursiveClasses = true;
    Filter.bRecursivePaths = true; // Include subdirectories

    // Get all assets
    TArray<FAssetData> AssetDataList;
    AssetRegistry.GetAssets(Filter, AssetDataList);

    TSharedPtr<FJsonObject> RootObject = MakeShareable(new FJsonObject);
    TArray<TSharedPtr<FJsonValue>> ClassesArray;

    for (TObjectIterator<UClass> ClassIt; ClassIt; ++ClassIt)
    {
        UClass* Class = *ClassIt;

        // Skip abstract and deprecated classes if desired
        if (Class->HasAnyClassFlags(CLASS_Abstract | CLASS_Deprecated))
            continue;

        TSharedPtr<FJsonObject> ClassObject = MakeShareable(new FJsonObject);
        ExportClassReflectionData(Class, ClassObject);
        ClassesArray.Add(MakeShareable(new FJsonValueObject(ClassObject)));
    }

    for (const FAssetData& AssetData : AssetDataList)
    {
        UE_LOG(LogBPGraphTools, Verbose, TEXT("asset data: %s"), *AssetData.PackageName.ToString());
        if (AssetData.IsInstanceOf(UBlueprint::StaticClass()))
        {
            TSharedPtr<FJsonObject> ClassObject = MakeShareable(new FJsonObject);
            ExportBlueprintReflectionData(AssetData, ClassObject);
            ClassesArray.Add(MakeShareable(new FJsonValueObject(ClassObject)));
        }
    }

    RootObject->SetArrayField(TEXT("Classes"), ClassesArray);

    // Write to JSON file
    FString OutputString;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
    FJsonSerializer::Serialize(RootObject.ToSharedRef(), Writer);

    FString OutputPath = FPaths::ProjectDir() + TEXT("Saved/reflection-data.json");
    FFileHelper::SaveStringToFile(OutputString, *OutputPath);

    UE_LOG(LogBPGraphTools, Verbose, TEXT("Reflection data exported to: %s"), *OutputPath);
}

int32 UReflectionExportCommandlet::Main(const FString& Params)
{
    UE_LOG(LogBPGraphTools, Verbose, TEXT("Starting Reflection Export..."));

    IterateAssetsWhenReady();

    return 0;
}

void UReflectionExportCommandlet::ExportBlueprintPropertyData(const FBPVariableDescription& Variable, TSharedPtr<FJsonObject> PropertyObject)
{
    PropertyObject->SetStringField(TEXT("Name"), Variable.VarName.ToString());
    PropertyObject->SetStringField(TEXT("Type"), Variable.VarType.PinCategory.ToString());
    PropertyObject->SetNumberField(TEXT("Size"), 0);
    PropertyObject->SetNumberField(TEXT("Offset"), 0);

    // Export metadata
    TSharedPtr<FJsonObject> MetaDataObject = MakeShareable(new FJsonObject);
    //const TMap<FName, FString>* MetaDataMap = Property->GetMetaDataMap();
    for (const FBPVariableMetaDataEntry& MetaPair : Variable.MetaDataArray)
    {
        MetaDataObject->SetStringField(MetaPair.DataKey.ToString(), MetaPair.DataValue);
    }
    PropertyObject->SetObjectField(TEXT("MetaData"), MetaDataObject);
}

void UReflectionExportCommandlet::ExportBlueprintReflectionData(const FAssetData& AssetData, TSharedPtr<FJsonObject> JsonObject)
{
    //UObject* AssetObj = AssetData.GetAsset();
    UBlueprint* Blueprint = Cast<UBlueprint>(AssetData.GetAsset());

    JsonObject->SetStringField(TEXT("ClassName"), AssetData.PackageName.ToString());
    JsonObject->SetStringField(TEXT("ClassPath"), AssetData.PackagePath.ToString());
    JsonObject->SetBoolField(TEXT("BlueprintOnly"), true);

    if (Blueprint->ParentClass)
    {
        JsonObject->SetStringField(TEXT("SuperClass"), Blueprint->ParentClass->GetName());
    }

    // Export Properties
    TArray<TSharedPtr<FJsonValue>> PropertiesArray;
    for (const FBPVariableDescription& Variable : Blueprint->NewVariables)
    {
        TSharedPtr<FJsonObject> PropertyObject = MakeShareable(new FJsonObject);
        ExportBlueprintPropertyData(Variable, PropertyObject);
        PropertiesArray.Add(MakeShareable(new FJsonValueObject(PropertyObject)));
    }
    JsonObject->SetArrayField(TEXT("Properties"), PropertiesArray);
    // Export Functions
    TArray<TSharedPtr<FJsonValue>> FunctionsArray;
    if (Blueprint->SkeletonGeneratedClass)
    {
        for (TFieldIterator<UFunction> FuncIt(Blueprint->SkeletonGeneratedClass); FuncIt; ++FuncIt)
        {
            UFunction* Function = *FuncIt;
            if (Function->HasAnyFunctionFlags(FUNC_BlueprintCallable) && Function->GetOuter() == Blueprint->SkeletonGeneratedClass) // Only Blueprint functions, not inherited
            {
                TSharedPtr<FJsonObject> FunctionObject = MakeShareable(new FJsonObject);
                ExportFunctionData(Function, FunctionObject);
                FunctionsArray.Add(MakeShareable(new FJsonValueObject(FunctionObject)));
            }
        }
    }
    JsonObject->SetArrayField(TEXT("Functions"), FunctionsArray);
}

void UReflectionExportCommandlet::ExportClassReflectionData(UClass* Class, TSharedPtr<FJsonObject> JsonObject)
{
    JsonObject->SetStringField(TEXT("ClassName"), Class->GetName());
    JsonObject->SetStringField(TEXT("ClassPath"), Class->GetPathName());
    JsonObject->SetBoolField(TEXT("BlueprintOnly"), false);

    if (Class->GetSuperClass())
    {
        JsonObject->SetStringField(TEXT("SuperClass"), Class->GetSuperClass()->GetName());
    }

    // Export Properties
    TArray<TSharedPtr<FJsonValue>> PropertiesArray;
    for (TFieldIterator<FProperty> PropIt(Class, EFieldIteratorFlags::ExcludeSuper); PropIt; ++PropIt)
    {
        FProperty* Property = *PropIt;
        TSharedPtr<FJsonObject> PropertyObject = MakeShareable(new FJsonObject);
        ExportPropertyData(Property, PropertyObject);
        PropertiesArray.Add(MakeShareable(new FJsonValueObject(PropertyObject)));
    }
    JsonObject->SetArrayField(TEXT("Properties"), PropertiesArray);

    // Export Functions
    TArray<TSharedPtr<FJsonValue>> FunctionsArray;
    for (TFieldIterator<UFunction> FuncIt(Class, EFieldIteratorFlags::ExcludeSuper); FuncIt; ++FuncIt)
    {
        UFunction* Function = *FuncIt;
        TSharedPtr<FJsonObject> FunctionObject = MakeShareable(new FJsonObject);
        ExportFunctionData(Function, FunctionObject);
        FunctionsArray.Add(MakeShareable(new FJsonValueObject(FunctionObject)));
    }
    JsonObject->SetArrayField(TEXT("Functions"), FunctionsArray);
}

void UReflectionExportCommandlet::ExportPropertyData(FProperty* Property, TSharedPtr<FJsonObject> PropertyObject)
{
    PropertyObject->SetStringField(TEXT("Name"), Property->GetName());
    PropertyObject->SetStringField(TEXT("Type"), Property->GetClass()->GetName());
    PropertyObject->SetNumberField(TEXT("Size"), Property->GetSize());
    PropertyObject->SetNumberField(TEXT("Offset"), Property->GetOffset_ForGC());

    // Export metadata
    TSharedPtr<FJsonObject> MetaDataObject = MakeShareable(new FJsonObject);
    const TMap<FName, FString>* MetaDataMap = Property->GetMetaDataMap();
    if (MetaDataMap)
    {
        for (const auto& MetaPair : *MetaDataMap)
        {
            MetaDataObject->SetStringField(MetaPair.Key.ToString(), MetaPair.Value);
        }
    }
    PropertyObject->SetObjectField(TEXT("MetaData"), MetaDataObject);
}

void UReflectionExportCommandlet::ExportFunctionData(UFunction* Function, TSharedPtr<FJsonObject> FunctionObject)
{
    FunctionObject->SetStringField(TEXT("Name"), Function->GetName());
    FunctionObject->SetBoolField(TEXT("IsStatic"), Function->HasAnyFunctionFlags(FUNC_Static));
    FunctionObject->SetBoolField(TEXT("IsBlueprintCallable"), Function->HasAnyFunctionFlags(FUNC_BlueprintCallable));

    // Export parameters
    TArray<TSharedPtr<FJsonValue>> ParametersArray;
    for (TFieldIterator<FProperty> ParamIt(Function); ParamIt; ++ParamIt)
    {
        FProperty* Param = *ParamIt;
        TSharedPtr<FJsonObject> ParamObject = MakeShareable(new FJsonObject);
        ExportPropertyData(Param, ParamObject);
        ParametersArray.Add(MakeShareable(new FJsonValueObject(ParamObject)));
    }
    FunctionObject->SetArrayField(TEXT("Parameters"), ParametersArray);
}