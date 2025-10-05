#pragma once

#include "CoreMinimal.h"
#include "Engine/Engine.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/FileHelper.h"
#include "GraphNodeAnalyzer.h"

#include "BlueprintCodeGenerator.generated.h"

USTRUCT()
struct BPGraphTOOLS_API FBlueprintCodeWriter
{
	GENERATED_USTRUCT_BODY()

private:
	FString Code;

	int32 IndentLevel;

	FString IndentString;

	// Private helper methods
	FString GetIndent() const;
	void AppendLine(const FString& Line);

public:
	FBlueprintCodeWriter();

	void AddDescriptor(const FString& Name, const TArray<FString>& MetaData);
	FString FormatParams(const TArray<FString>& MetaData);

	// Configuration
	void SetIndentation(const FString& Indent);

	FString GetCode() const;
	void Clear();

	// Block management
	void StartBlock(const FString& Type, const FString& Name, const TArray<FString>& MetaData);
	void EndBlock();

	// Basic operations
	void AddLine(const FString& Line);
	void AddEmptyLine();

	// Comments
	void AddComment(const FString& Comment);
	void AddMultiLineComment(const TArray<FString>& Lines);
	void AddEnum(const FString& Name, const TArray<FString>& Values);
};

USTRUCT()
struct BPGraphTOOLS_API FBlueprintCodeGenerator
{
	GENERATED_USTRUCT_BODY()

private:
	TArray<FGraphInfo*> Graphs;
	const class UBlueprint* Blueprint;
	FBlueprintCodeWriter CodeWriter;

public:
	FBlueprintCodeGenerator(const class UBlueprint* InBp);
	FBlueprintCodeGenerator() { }

	void Convert();

	// File operations
	bool SaveToFile(const FString& Filename) const;
	void PrintToLog() const;
	void PrintToScreen(float Duration = 5.0f) const;

	void ProcessNode(FGraphNodeInfo* NodeInfo, FGraphInfo& GraphInfo);
	void AddBlueprintVariable(const FString& Name, const FString& Type, const FString& DefaultValue, const TArray<FString>& MetaData);
	void AddFunction(const FString& Name, const TArray<FString>& InputParams, const TArray<FString>& OutputParams, const TArray<FString>& MetaData);
	void ProcessGraph(FGraphInfo& GraphInfo);

	void ProcessNextNode(FGraphNodeInfo* NodeInfo, FGraphInfo& GraphInfo);

	//void BeginEvent();
	//void EndEvent();
};