// ReflectionExportCommandlet.h
#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "Engine/Engine.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "ReflectionExportCommandlet.generated.h"

UCLASS()
class BPGraphTOOLS_API UReflectionExportCommandlet : public UCommandlet
{
    GENERATED_BODY()

public:
    UReflectionExportCommandlet();
    virtual int32 Main(const FString& Params) override;

private:

	void IterateAllAssets(TArray<UClass*>& ClassList);
	void IterateAssetsWhenReady();
	void ExportAllReflection();
    void ExportClassReflectionData(UClass* Class, TSharedPtr<FJsonObject> JsonObject);
    void ExportBlueprintReflectionData(const FAssetData& AssetData, TSharedPtr<FJsonObject> JsonObject);
    void ExportPropertyData(FProperty* Property, TSharedPtr<FJsonObject> PropertyObject);
    void ExportBlueprintPropertyData(const FBPVariableDescription& Variable, TSharedPtr<FJsonObject> PropertyObject);
    void ExportFunctionData(UFunction* Function, TSharedPtr<FJsonObject> FunctionObject);
};