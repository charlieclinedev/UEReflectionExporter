#include "BPGraphEditorFunctionLibrary.h"
#include "Editor.h"

// NOTE: For debugging and understanding what's going on, you should add -LogCmds="LogBPGraphTools Verbose" to the command line.
DEFINE_LOG_CATEGORY(LogBPGraphTools);

bool UBPGraphEditorFunctionLibrary::ConvertBlueprintToCode(class UBlueprint* Blueprint)
{
	// properties
	for (const FBPVariableDescription& Variable : Blueprint->NewVariables)
	{
		UE_LOG(LogBPGraphTools, Log, TEXT("BP Variable: %s"), *Variable.FriendlyName);
	}

	return true;
}
