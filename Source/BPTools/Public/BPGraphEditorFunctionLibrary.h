#pragma once

#include "CoreMinimal.h"

#include "BPGraphEditorFunctionLibrary.generated.h"

// NOTE: For debugging and understanding what's going on, you should add -LogCmds="LogBPGraphTools Verbose" to the command line.
DECLARE_LOG_CATEGORY_EXTERN(LogBPGraphTools, Log, All);

/** Aperion's Blueprint Function Library */
UCLASS()
class BPGraphTOOLS_API UBPGraphEditorFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category = "BPGraph Editor")
	static bool ConvertBlueprintToCode(class UBlueprint* InBlueprint);
};
