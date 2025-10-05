// GraphNodeAnalyzer.cpp
#include "GraphNodeAnalyzer.h"
#include "Engine/Blueprint.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

#include "EdGraph/EdGraph.h"
#include "EdGraph/EdGraphNode.h"
#include "EdGraph/EdGraphPin.h"
#include "EdGraph/EdGraphSchema.h"

// Blueprint Graph includes - these require the BlueprintGraph module
#if WITH_EDITOR
// Try these alternative paths if the above don't work
#include "K2Node.h"
#include "K2Node_VariableGet.h"
#include "K2Node_VariableSet.h"
#include "K2Node_CallFunction.h"
#include "K2Node_Event.h"
#include "K2Node_CustomEvent.h"
#include "K2Node_FunctionEntry.h"
#include "K2Node_FunctionResult.h"
#include "K2Node_Literal.h"
#include "K2Node_MakeArray.h"
#include "K2Node_MakeStruct.h"
#include "K2Node_IfThenElse.h"
#include "K2Node_MakeMap.h"
#include "K2Node_MakeSet.h"
#include "K2Node_BreakStruct.h"
#include "EdGraphNode_Comment.h"

// Flow control nodes
#include "K2Node_ExecutionSequence.h"
#include "K2Node_MultiGate.h"
#include "K2Node_DoOnceMultiInput.h"

// Switch and Select nodes
#include "K2Node_Switch.h"
#include "K2Node_Select.h"

// Cast nodes
#include "K2Node_DynamicCast.h"

// Actor spawning nodes
#include "K2Node_SpawnActor.h"
#include "K2Node_SpawnActorFromClass.h"

// Timeline nodes
#include "K2Node_Timeline.h"

// Delegate nodes
#include "K2Node_BaseMCDelegate.h"
#include "K2Node_AddDelegate.h"
#include "K2Node_RemoveDelegate.h"
#include "K2Node_CallDelegate.h"
#include "K2Node_AssignmentStatement.h"

// Macro and advanced nodes
#include "K2Node_MacroInstance.h"
#include "K2Node_Tunnel.h"
#include "K2Node_Composite.h"

// Additional commonly used nodes you might want to add later
#include "K2Node_CallArrayFunction.h"
#include "K2Node_CallMaterialParameterCollectionFunction.h"
#include "K2Node_GetInputAxisKeyValue.h"
#include "K2Node_GetInputAxisValue.h"
#include "K2Node_InputAction.h"
#include "K2Node_InputKey.h"
#include "K2Node_InputTouch.h"
#include "K2Node_Self.h"
#include "K2Node_AddComponent.h"
#include "K2Node_MathExpression.h"
#include "K2Node_InputAxisEvent.h"
#include "K2Node_GetClassDefaults.h"
#include "K2Node_GetDataTableRow.h"

// Utility includes
#include "KismetCompilerMisc.h"

#endif

#include "BPGraphEditorFunctionLibrary.h"

FGraphInfo FGraphNodeAnalyzer::AnalyzeGraph(UEdGraph* Graph)
{
	FGraphInfo GraphInfo;

	if (!Graph)
	{
		UE_LOG(LogBPGraphTools, Error, TEXT("Graph is null"));
		return GraphInfo;
	}

	// Set basic graph information
	GraphInfo.GraphName = Graph->GetName();
	GraphInfo.GraphType = Graph->GetClass()->GetName();
	GraphInfo.NodeCount = Graph->Nodes.Num();

	// Analyze each node
	for (UEdGraphNode* Node : Graph->Nodes)
	{
		if (Node)
		{
			FGraphNodeInfo NodeInfo = AnalyzeNode(Node);
			GraphInfo.Nodes.Add(NodeInfo);

			//// Count node types
			//if (GraphInfo.NodeTypeCount.Contains(NodeInfo.NodeType))
			//{
			//	GraphInfo.NodeTypeCount[NodeInfo.NodeType]++;
			//}
			//else
			//{
			//	GraphInfo.NodeTypeCount.Add(NodeInfo.NodeType, 1);
			//}
		}
	}

	return GraphInfo;
}

FGraphNodeInfo FGraphNodeAnalyzer::AnalyzeNode(UEdGraphNode* Node)
{
	FGraphNodeInfo NodeInfo;

	if (!Node)
	{
		return NodeInfo;
	}

	// Basic node information
	NodeInfo.NodeId = Node->GetName();
	NodeInfo.NodeClass = Node->GetClass()->GetName();
	NodeInfo.NodePosition = FVector2D(Node->NodePosX, Node->NodePosY);
	NodeInfo.NodeTitle = Node->GetNodeTitle(ENodeTitleType::FullTitle).ToString();
	NodeInfo.NodeTooltip = Node->GetTooltipText().ToString();

	// Analyze pins
	for (UEdGraphPin* Pin : Node->Pins)
	{
		if (Pin)
		{
			FGraphPinInfo PinInfo = AnalyzePin(Pin);
			if (PinInfo.bIsInput)
				NodeInfo.Inputs.Add(PinInfo);
			else if (PinInfo.bIsOutput)
				NodeInfo.Outputs.Add(PinInfo);
		}
	}

	// Extract node-specific data
	ExtractNodeSpecificData(Node, NodeInfo);

	return NodeInfo;
}

FGraphPinInfo FGraphNodeAnalyzer::AnalyzePin(UEdGraphPin* Pin)
{
	FGraphPinInfo PinInfo;

	if (!Pin)
	{
		return PinInfo;
	}

	// Basic pin information
	PinInfo.PinName = Pin->PinName.ToString();
	PinInfo.PinType = GetPinTypeString(Pin->PinType);
	PinInfo.PinCategory = Pin->PinType.PinCategory.ToString();
	PinInfo.DefaultValue = Pin->DefaultValue;
	PinInfo.bIsInput = (Pin->Direction == EGPD_Input);
	PinInfo.bIsOutput = (Pin->Direction == EGPD_Output);
	PinInfo.bIsConnected = (Pin->LinkedTo.Num() > 0);

	// Get connected pins
	for (UEdGraphPin* LinkedPin : Pin->LinkedTo)
	{
		if (LinkedPin)
		{
			FPinConnectionInfo ConnectedPinId = GetConnectedPinIdentifier(LinkedPin);
			PinInfo.ConnectedPins.Add(ConnectedPinId);
		}
	}

	return PinInfo;
}

void FGraphNodeAnalyzer::ExtractNodeSpecificData(UEdGraphNode* Node, FGraphNodeInfo& NodeInfo)
{
	if (!Node)
	{
		return;
	}

	// Extract data specific to different node types
	if (UK2Node_VariableGet* VarGet = Cast<UK2Node_VariableGet>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::GET;
		NodeInfo.NodeName = VarGet->VariableReference.GetMemberName().ToString();
		NodeInfo.NodeSpecificData.Add(TEXT("VariableName"), VarGet->VariableReference.GetMemberName().ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("VariableGuid"), VarGet->VariableReference.GetMemberGuid().ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("IsSelfContext"), VarGet->VariableReference.IsSelfContext() ? TEXT("true") : TEXT("false"));
	}
	else if (UK2Node_VariableSet* VarSet = Cast<UK2Node_VariableSet>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::SET;
		NodeInfo.NodeName = VarSet->VariableReference.GetMemberName().ToString();
		NodeInfo.NodeSpecificData.Add(TEXT("VariableName"), VarSet->VariableReference.GetMemberName().ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("VariableGuid"), VarSet->VariableReference.GetMemberGuid().ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("IsSelfContext"), VarSet->VariableReference.IsSelfContext() ? TEXT("true") : TEXT("false"));
	}
	else if (UK2Node_CallFunction* FuncCall = Cast<UK2Node_CallFunction>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::CALL_FUNCTION;
		NodeInfo.NodeName = FuncCall->FunctionReference.GetMemberName().ToString();
		NodeInfo.NodeSpecificData.Add(TEXT("FunctionName"), FuncCall->FunctionReference.GetMemberName().ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("FunctionGuid"), FuncCall->FunctionReference.GetMemberGuid().ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("IsPure"), FuncCall->IsNodePure() ? TEXT("true") : TEXT("false"));
		NodeInfo.NodeSpecificData.Add(TEXT("IsCallOnMember"), FuncCall->FunctionReference.IsSelfContext() ? TEXT("false") : TEXT("true"));

		// Add function-specific information
		if (UFunction* Function = FuncCall->GetTargetFunction())
		{
			NodeInfo.NodeSpecificData.Add(TEXT("FunctionClass"), Function->GetOuterUClass()->GetName());
			NodeInfo.NodeSpecificData.Add(TEXT("IsStatic"), Function->HasAnyFunctionFlags(FUNC_Static) ? TEXT("true") : TEXT("false"));
			NodeInfo.NodeSpecificData.Add(TEXT("IsConst"), Function->HasAnyFunctionFlags(FUNC_Const) ? TEXT("true") : TEXT("false"));
		}
	}
	else if (UK2Node_CallArrayFunction* ArrayFunc = Cast<UK2Node_CallArrayFunction>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::ARRAY_FUNCTION;
		if (ArrayFunc->GetTargetFunction())
		{
			NodeInfo.NodeName = ArrayFunc->GetTargetFunction()->GetName();
			NodeInfo.NodeSpecificData.Add(TEXT("ArrayFunctionName"), ArrayFunc->GetTargetFunction()->GetName());
		}
		else
		{
			NodeInfo.NodeName = TEXT("Array Function");
		}
	}
	else if (UK2Node_CustomEvent* CustomEvent = Cast<UK2Node_CustomEvent>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::CUSTOM_EVENT;
		NodeInfo.NodeName = CustomEvent->CustomFunctionName.ToString();
		NodeInfo.NodeSpecificData.Add(TEXT("EventName"), CustomEvent->CustomFunctionName.ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("CallInEditor"), CustomEvent->bCallInEditor ? TEXT("true") : TEXT("false"));
	}
	else if (UK2Node_Event* Event = Cast<UK2Node_Event>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::EVENT;
		NodeInfo.NodeName = Event->EventReference.GetMemberName().ToString();
		NodeInfo.NodeSpecificData.Add(TEXT("EventName"), Event->EventReference.GetMemberName().ToString());
		if (UFunction* EventFunction = Event->FindEventSignatureFunction())
		{
			NodeInfo.NodeSpecificData.Add(TEXT("EventClass"), EventFunction->GetOuterUClass()->GetName());
		}
	}
	else if (Cast<UK2Node_FunctionEntry>(Node))
	{
		NodeInfo.NodeName = TEXT("Function Entry");
		NodeInfo.NodeType = EGraphNodeType::FUNCTION_ENTRY;
	}
	else if (Cast<UK2Node_FunctionResult>(Node))
	{
		NodeInfo.NodeName = TEXT("Function Result");
		NodeInfo.NodeType = EGraphNodeType::FUNCTION_RESULT;
	}
	else if (Cast<UK2Node_IfThenElse>(Node))
	{
		NodeInfo.NodeName = TEXT("Branch");
		NodeInfo.NodeType = EGraphNodeType::IF_ELSE;
	}
	// Struct manipulation nodes
	else if (UK2Node_MakeStruct* MakeStruct = Cast<UK2Node_MakeStruct>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::MAKE_STRUCT;
		if (MakeStruct->StructType)
		{
			NodeInfo.NodeName = FString::Printf(TEXT("Make %s"), *MakeStruct->StructType->GetName());
			NodeInfo.NodeSpecificData.Add(TEXT("StructType"), MakeStruct->StructType->GetName());
			NodeInfo.NodeSpecificData.Add(TEXT("StructPath"), MakeStruct->StructType->GetPathName());
		}
	}
	else if (UK2Node_BreakStruct* BreakStruct = Cast<UK2Node_BreakStruct>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::BREAK_STRUCT;
		if (BreakStruct->StructType)
		{
			NodeInfo.NodeName = FString::Printf(TEXT("Break %s"), *BreakStruct->StructType->GetName());
			NodeInfo.NodeSpecificData.Add(TEXT("StructType"), BreakStruct->StructType->GetName());
			NodeInfo.NodeSpecificData.Add(TEXT("StructPath"), BreakStruct->StructType->GetPathName());
		}
	}
	// Collection nodes
	else if (UK2Node_MakeArray* MakeArray = Cast<UK2Node_MakeArray>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::MAKE_ARRAY;
		NodeInfo.NodeName = TEXT("Make Array");
	}
	else if (UK2Node_MakeMap* MakeMap = Cast<UK2Node_MakeMap>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::MAKE_MAP;
		NodeInfo.NodeName = TEXT("Make Map");
	}
	// Flow control nodes
	else if (UK2Node_ExecutionSequence* Sequence = Cast<UK2Node_ExecutionSequence>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::SEQUENCE;
		NodeInfo.NodeName = TEXT("Sequence");
	}
	else if (UK2Node_MultiGate* MultiGate = Cast<UK2Node_MultiGate>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::MULTI_GATE;
		NodeInfo.NodeName = TEXT("MultiGate");
	}
	// Switch and Select nodes
	else if (UK2Node_Switch* Switch = Cast<UK2Node_Switch>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::SWITCH;
		NodeInfo.NodeName = FString::Printf(TEXT("Switch on %s"), *Switch->GetPinNameGivenIndex(0).ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("SwitchType"), Switch->GetClass()->GetName());
	}
	else if (UK2Node_Select* Select = Cast<UK2Node_Select>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::SELECT;
		NodeInfo.NodeName = TEXT("Select");
	}
	else if (UK2Node_DynamicCast* CastNode = Cast<UK2Node_DynamicCast>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::CAST;
		if (CastNode->TargetType)
		{
			NodeInfo.NodeName = FString::Printf(TEXT("Cast to %s"), *CastNode->TargetType->GetName());
			NodeInfo.NodeSpecificData.Add(TEXT("TargetClass"), CastNode->TargetType->GetName());
			NodeInfo.NodeSpecificData.Add(TEXT("TargetClassPath"), CastNode->TargetType->GetPathName());
			NodeInfo.NodeSpecificData.Add(TEXT("IsPure"), CastNode->IsNodePure() ? TEXT("true") : TEXT("false"));
		}
	}
	else if (UK2Node_SpawnActor* SpawnActor = Cast<UK2Node_SpawnActor>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::SPAWN_ACTOR;
		NodeInfo.NodeName = TEXT("Spawn Actor");
	}
	else if (UK2Node_SpawnActorFromClass* SpawnActorFromClass = Cast<UK2Node_SpawnActorFromClass>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::SPAWN_ACTOR;
		NodeInfo.NodeName = TEXT("Spawn Actor from Class");
	}
	// Timeline
	else if (UK2Node_Timeline* Timeline = Cast<UK2Node_Timeline>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::TIMELINE;
		NodeInfo.NodeName = FString::Printf(TEXT("Timeline %s"), *Timeline->TimelineName.ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("TimelineName"), Timeline->TimelineName.ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("bAutoPlay"), Timeline->bAutoPlay ? TEXT("true") : TEXT("false"));
		NodeInfo.NodeSpecificData.Add(TEXT("bLoop"), Timeline->bLoop ? TEXT("true") : TEXT("false"));
		NodeInfo.NodeSpecificData.Add(TEXT("bReplicated"), Timeline->bReplicated ? TEXT("true") : TEXT("false"));
	}
	// Delegate nodes
	else if (UK2Node_AddDelegate* AddDelegate = Cast<UK2Node_AddDelegate>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::ADD_DELEGATE;
		NodeInfo.NodeName = TEXT("Add Delegate");
	}
	else if (UK2Node_RemoveDelegate* RemoveDelegate = Cast<UK2Node_RemoveDelegate>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::REMOVE_DELEGATE;
		NodeInfo.NodeName = TEXT("Remove Delegate");
	}
	else if (UK2Node_CallDelegate* CallDelegate = Cast<UK2Node_CallDelegate>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::CALL_DELEGATE;
		NodeInfo.NodeName = TEXT("Call Delegate");
	}
	else if (UK2Node_AssignmentStatement* Assignment = Cast<UK2Node_AssignmentStatement>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::ASSIGN_DELEGATE;
		NodeInfo.NodeName = TEXT("Assign");
	}
	// Macro and advanced nodes
	else if (UK2Node_MacroInstance* MacroInstance = Cast<UK2Node_MacroInstance>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::MACRO_INSTANCE;
		if (MacroInstance->GetMacroGraph())
		{
			NodeInfo.NodeName = MacroInstance->GetMacroGraph()->GetName();
			NodeInfo.NodeSpecificData.Add(TEXT("MacroName"), MacroInstance->GetMacroGraph()->GetName());
		}
		else
		{
			NodeInfo.NodeName = TEXT("Macro Instance");
		}
	}
	else if (UK2Node_Tunnel* Tunnel = Cast<UK2Node_Tunnel>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::TUNNEL_INSTANCE;
		NodeInfo.NodeName = FString::Printf(TEXT("Tunnel %s"), *Node->GetNodeTitle(ENodeTitleType::ListView).ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("TunnelType"), Tunnel->GetClass()->GetName());
	}
	else if (UK2Node_Composite* Composite = Cast<UK2Node_Composite>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::COMPOSITE;
		NodeInfo.NodeName = TEXT("Composite");
	}
	// Math expression
	else if (UK2Node_MathExpression* MathExpr = Cast<UK2Node_MathExpression>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::MATH_EXPRESSION;
		NodeInfo.NodeName = FString::Printf(TEXT("Math: %s"), *MathExpr->Expression);
		NodeInfo.NodeSpecificData.Add(TEXT("Expression"), MathExpr->Expression);
	}
	// Input nodes
	else if (UK2Node_InputAction* InputAction = Cast<UK2Node_InputAction>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::INPUT_ACTION;
		NodeInfo.NodeName = FString::Printf(TEXT("Input Action: %s"), *InputAction->InputActionName.ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("ActionName"), InputAction->InputActionName.ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("ConsumeInput"), InputAction->bConsumeInput ? TEXT("true") : TEXT("false"));
		NodeInfo.NodeSpecificData.Add(TEXT("ExecuteWhenPaused"), InputAction->bExecuteWhenPaused ? TEXT("true") : TEXT("false"));
	}
	else if (UK2Node_InputKey* InputKey = Cast<UK2Node_InputKey>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::INPUT_KEY;
		NodeInfo.NodeName = FString::Printf(TEXT("Input Key: %s"), *InputKey->InputKey.ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("Key"), InputKey->InputKey.ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("ConsumeInput"), InputKey->bConsumeInput ? TEXT("true") : TEXT("false"));
		NodeInfo.NodeSpecificData.Add(TEXT("ExecuteWhenPaused"), InputKey->bExecuteWhenPaused ? TEXT("true") : TEXT("false"));
	}
	// Utility nodes
	else if (UK2Node_Literal* Literal = Cast<UK2Node_Literal>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::LITERAL;
		NodeInfo.NodeName = TEXT("Literal");
		if (UEdGraphPin* ValuePin = Literal->GetValuePin())
		{
			NodeInfo.NodeSpecificData.Add(TEXT("LiteralValue"), ValuePin->DefaultValue);
			NodeInfo.NodeSpecificData.Add(TEXT("LiteralType"), ValuePin->PinType.PinCategory.ToString());
		}
	}
	else if (UK2Node_Self* Self = Cast<UK2Node_Self>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::SELF;
		NodeInfo.NodeName = TEXT("Self");
	}
	else if (UK2Node_AddComponent* AddComp = Cast<UK2Node_AddComponent>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::ADD_COMPONENT;
		NodeInfo.NodeName = TEXT("Add Component");
	}
	// Class defaults
	else if (UK2Node_GetClassDefaults* GetClassDefaults = Cast<UK2Node_GetClassDefaults>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::GET_CLASS_DEFAULTS;
		NodeInfo.NodeName = TEXT("Get Class Defaults");
		if (GetClassDefaults->GetClass())
		{
			NodeInfo.NodeSpecificData.Add(TEXT("TargetClass"), GetClassDefaults->GetClass()->GetName());
		}
	}
	// Data table
	else if (UK2Node_GetDataTableRow* GetDTRow = Cast<UK2Node_GetDataTableRow>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::GET_DATATABLE_ROW;
		NodeInfo.NodeName = TEXT("Get Data Table Row");
	}
	// Comment node
	else if (UEdGraphNode_Comment* Comment = Cast<UEdGraphNode_Comment>(Node))
	{
		NodeInfo.NodeType = EGraphNodeType::COMMENT;
		NodeInfo.NodeName = Comment->NodeComment;
		NodeInfo.NodeSpecificData.Add(TEXT("CommentText"), Comment->NodeComment);
		NodeInfo.NodeSpecificData.Add(TEXT("CommentColor"), Comment->CommentColor.ToString());
		NodeInfo.NodeSpecificData.Add(TEXT("FontSize"), FString::Printf(TEXT("%d"), Comment->FontSize));
		NodeInfo.NodeSpecificData.Add(TEXT("bCommentBubbleVisible"), Comment->bCommentBubbleVisible ? TEXT("true") : TEXT("false"));
		NodeInfo.NodeSpecificData.Add(TEXT("bColorCommentBubble"), Comment->bColorCommentBubble ? TEXT("true") : TEXT("false"));
	}
	else
	{
		// Log unknown node types for debugging
		UE_LOG(LogBPGraphTools, Warning, TEXT("Unknown Node Type: %s"), *Node->GetClass()->GetName());
		NodeInfo.NodeType = EGraphNodeType::UNKNOWN;
		NodeInfo.NodeName = Node->GetClass()->GetName();
	}

	// Add common node data
	NodeInfo.NodeSpecificData.Add(TEXT("NodeWidth"), FString::Printf(TEXT("%.2f"), Node->NodeWidth));
	NodeInfo.NodeSpecificData.Add(TEXT("NodeHeight"), FString::Printf(TEXT("%.2f"), Node->NodeHeight));
	NodeInfo.NodeSpecificData.Add(TEXT("NodePosX"), FString::Printf(TEXT("%.2f"), Node->NodePosX));
	NodeInfo.NodeSpecificData.Add(TEXT("NodePosY"), FString::Printf(TEXT("%.2f"), Node->NodePosY));
	NodeInfo.NodeSpecificData.Add(TEXT("bHasCompilerMessage"), Node->bHasCompilerMessage ? TEXT("true") : TEXT("false"));

	// Add node comment if available
	if (!Node->NodeComment.IsEmpty())
	{
		NodeInfo.NodeSpecificData.Add(TEXT("NodeComment"), Node->NodeComment);
	}

	// Add node GUID for unique identification
	NodeInfo.NodeSpecificData.Add(TEXT("NodeGuid"), Node->NodeGuid.ToString());

	// Add advanced properties if enabled
	NodeInfo.NodeSpecificData.Add(TEXT("bCanRenameNode"), Node->bCanRenameNode ? TEXT("true") : TEXT("false"));
	NodeInfo.NodeSpecificData.Add(TEXT("bCommentBubblePinned"), Node->bCommentBubblePinned ? TEXT("true") : TEXT("false"));
	NodeInfo.NodeSpecificData.Add(TEXT("bCommentBubbleVisible"), Node->bCommentBubbleVisible ? TEXT("true") : TEXT("false"));
}

FString FGraphNodeAnalyzer::GetPinTypeString(const FEdGraphPinType& PinType)
{
	FString TypeString = PinType.PinCategory.ToString();

	if (PinType.PinSubCategory != NAME_None)
	{
		TypeString += FString::Printf(TEXT(".%s"), *PinType.PinSubCategory.ToString());
	}

	if (PinType.PinSubCategoryObject.IsValid())
	{
		TypeString += FString::Printf(TEXT("<%s>"), *PinType.PinSubCategoryObject->GetName());
	}

	if (PinType.IsArray())
	{
		TypeString += TEXT("[]");
	}

	if (PinType.bIsReference)
	{
		TypeString += TEXT("&");
	}

	return TypeString;
}

FPinConnectionInfo FGraphNodeAnalyzer::GetConnectedPinIdentifier(UEdGraphPin* Pin)
{
	FPinConnectionInfo PinInfo;
	if (!Pin || !Pin->GetOwningNode())
	{
		return PinInfo;
	}

	UEdGraphNode* Node = Pin->GetOwningNode();
	PinInfo.NodeId = Node->GetName();

	// Check for specific K2Node types
	if (UK2Node_VariableGet* VarGet = Cast<UK2Node_VariableGet>(Node))
	{
		PinInfo.Type = EGraphNodeType::GET;
		PinInfo.NodeName = VarGet->VariableReference.GetMemberName().ToString();
	}
	else if (UK2Node_VariableSet* VarSet = Cast<UK2Node_VariableSet>(Node))
	{
		PinInfo.Type = EGraphNodeType::SET;
		PinInfo.NodeName = VarSet->VariableReference.GetMemberName().ToString();
	}
	else if (UK2Node_CallFunction* FuncCall = Cast<UK2Node_CallFunction>(Node))
	{
		PinInfo.Type = EGraphNodeType::CALL_FUNCTION;
		PinInfo.NodeName = FuncCall->FunctionReference.GetMemberName().ToString();
	}
	else if (UK2Node_Event* Event = Cast<UK2Node_Event>(Node))
	{
		PinInfo.Type = EGraphNodeType::EVENT;
		PinInfo.NodeName = Event->EventReference.GetMemberName().ToString();
	}
	else if (UK2Node_CustomEvent* CustomEvent = Cast<UK2Node_CustomEvent>(Node))
	{
		PinInfo.Type = EGraphNodeType::CUSTOM_EVENT;
		PinInfo.NodeName = CustomEvent->CustomFunctionName.ToString();
	}
	else if (Cast<UK2Node_FunctionEntry>(Node))
	{
		PinInfo.Type = EGraphNodeType::FUNCTION_ENTRY;
		PinInfo.NodeName = TEXT("Function Entry");
	}
	else if (Cast<UK2Node_FunctionResult>(Node))
	{
		PinInfo.Type = EGraphNodeType::FUNCTION_RESULT;
		PinInfo.NodeName = TEXT("Function Result");
	}
	else if (Cast<UK2Node_IfThenElse>(Node))
	{
		PinInfo.Type = EGraphNodeType::IF_ELSE;
		PinInfo.NodeName = TEXT("Branch");
	}
	// Struct manipulation nodes
	else if (UK2Node_MakeStruct* MakeStruct = Cast<UK2Node_MakeStruct>(Node))
	{
		PinInfo.Type = EGraphNodeType::MAKE_STRUCT;
		if (MakeStruct->StructType)
		{
			PinInfo.NodeName = FString::Printf(TEXT("Make %s"), *MakeStruct->StructType->GetName());
		}
	}
	else if (UK2Node_BreakStruct* BreakStruct = Cast<UK2Node_BreakStruct>(Node))
	{
		PinInfo.Type = EGraphNodeType::BREAK_STRUCT;
		if (BreakStruct->StructType)
		{
			PinInfo.NodeName = FString::Printf(TEXT("Break %s"), *BreakStruct->StructType->GetName());
		}
	}
	// Array/Collection nodes
	else if (UK2Node_MakeArray* MakeArray = Cast<UK2Node_MakeArray>(Node))
	{
		PinInfo.Type = EGraphNodeType::MAKE_ARRAY;
		PinInfo.NodeName = TEXT("Make Array");
	}
	else if (UK2Node_MakeMap* MakeMap = Cast<UK2Node_MakeMap>(Node))
	{
		PinInfo.Type = EGraphNodeType::MAKE_MAP;
		PinInfo.NodeName = TEXT("Make Map");
	}
	// Array function calls (For Each Loop, etc. are now array functions)
	else if (UK2Node_CallArrayFunction* ArrayFunc = Cast<UK2Node_CallArrayFunction>(Node))
	{
		PinInfo.Type = EGraphNodeType::ARRAY_FUNCTION;
		if (ArrayFunc->GetTargetFunction())
		{
			PinInfo.NodeName = ArrayFunc->GetTargetFunction()->GetName();
		}
		else
		{
			PinInfo.NodeName = TEXT("Array Function");
		}
	}
	// Flow control nodes
	else if (UK2Node_ExecutionSequence* Sequence = Cast<UK2Node_ExecutionSequence>(Node))
	{
		PinInfo.Type = EGraphNodeType::SEQUENCE;
		PinInfo.NodeName = TEXT("Sequence");
	}
	else if (UK2Node_MultiGate* MultiGate = Cast<UK2Node_MultiGate>(Node))
	{
		PinInfo.Type = EGraphNodeType::MULTI_GATE;
		PinInfo.NodeName = TEXT("MultiGate");
	}
	// Switch nodes
	else if (UK2Node_Switch* Switch = Cast<UK2Node_Switch>(Node))
	{
		PinInfo.Type = EGraphNodeType::SWITCH;
		PinInfo.NodeName = FString::Printf(TEXT("Switch on %s"), *Switch->GetPinNameGivenIndex(0).ToString());
	}
	else if (UK2Node_Select* Select = Cast<UK2Node_Select>(Node))
	{
		PinInfo.Type = EGraphNodeType::SELECT;
		PinInfo.NodeName = TEXT("Select");
	}
	// Cast node
	else if (UK2Node_DynamicCast* CastNode = Cast<UK2Node_DynamicCast>(Node))
	{
		PinInfo.Type = EGraphNodeType::CAST;
		if (CastNode->TargetType)
		{
			PinInfo.NodeName = FString::Printf(TEXT("Cast to %s"), *CastNode->TargetType->GetName());
		}
	}
	// Actor spawning
	else if (UK2Node_SpawnActor* SpawnActor = Cast<UK2Node_SpawnActor>(Node))
	{
		PinInfo.Type = EGraphNodeType::SPAWN_ACTOR;
		PinInfo.NodeName = TEXT("Spawn Actor");
	}
	else if (UK2Node_SpawnActorFromClass* SpawnActorFromClass = Cast<UK2Node_SpawnActorFromClass>(Node))
	{
		PinInfo.Type = EGraphNodeType::SPAWN_ACTOR;
		PinInfo.NodeName = TEXT("Spawn Actor from Class");
	}
	// Timeline
	else if (UK2Node_Timeline* Timeline = Cast<UK2Node_Timeline>(Node))
	{
		PinInfo.Type = EGraphNodeType::TIMELINE;
		PinInfo.NodeName = FString::Printf(TEXT("Timeline %s"), *Timeline->TimelineName.ToString());
	}
	// Delegate nodes
	else if (UK2Node_BaseMCDelegate* MCDelegate = Cast<UK2Node_BaseMCDelegate>(Node))
	{
		if (UK2Node_AddDelegate* AddDelegate = Cast<UK2Node_AddDelegate>(Node))
		{
			PinInfo.Type = EGraphNodeType::ADD_DELEGATE;
			PinInfo.NodeName = TEXT("Add Delegate");
		}
		else if (UK2Node_RemoveDelegate* RemoveDelegate = Cast<UK2Node_RemoveDelegate>(Node))
		{
			PinInfo.Type = EGraphNodeType::REMOVE_DELEGATE;
			PinInfo.NodeName = TEXT("Remove Delegate");
		}
		else if (UK2Node_CallDelegate* CallDelegate = Cast<UK2Node_CallDelegate>(Node))
		{
			PinInfo.Type = EGraphNodeType::CALL_DELEGATE;
			PinInfo.NodeName = TEXT("Call Delegate");
		}
		else
		{
			PinInfo.Type = EGraphNodeType::BIND_EVENT;
			PinInfo.NodeName = TEXT("Bind Event");
		}
	}
	else if (UK2Node_AssignmentStatement* Assignment = Cast<UK2Node_AssignmentStatement>(Node))
	{
		PinInfo.Type = EGraphNodeType::ASSIGN_DELEGATE;
		PinInfo.NodeName = TEXT("Assign");
	}
	// Macro and Composite nodes
	else if (UK2Node_MacroInstance* MacroInstance = Cast<UK2Node_MacroInstance>(Node))
	{
		PinInfo.Type = EGraphNodeType::MACRO_INSTANCE;
		if (MacroInstance->GetMacroGraph())
		{
			PinInfo.NodeName = MacroInstance->GetMacroGraph()->GetName();
		}
		else
		{
			PinInfo.NodeName = TEXT("Macro Instance");
		}
	}
	else if (UK2Node_Tunnel* Tunnel = Cast<UK2Node_Tunnel>(Node))
	{
		PinInfo.Type = EGraphNodeType::TUNNEL_INSTANCE;
		PinInfo.NodeName = FString::Printf(TEXT("Tunnel %s"), *Node->GetNodeTitle(ENodeTitleType::ListView).ToString());
	}
	else if (UK2Node_Composite* Composite = Cast<UK2Node_Composite>(Node))
	{
		PinInfo.Type = EGraphNodeType::COMPOSITE;
		PinInfo.NodeName = TEXT("Composite");
	}
	// Math expression
	else if (UK2Node_MathExpression* MathExpr = Cast<UK2Node_MathExpression>(Node))
	{
		PinInfo.Type = EGraphNodeType::MATH_EXPRESSION;
		PinInfo.NodeName = FString::Printf(TEXT("Math: %s"), *MathExpr->Expression);
	}
	// Input nodes
	else if (UK2Node_InputAction* InputAction = Cast<UK2Node_InputAction>(Node))
	{
		PinInfo.Type = EGraphNodeType::INPUT_ACTION;
		PinInfo.NodeName = FString::Printf(TEXT("Input Action: %s"), *InputAction->InputActionName.ToString());
	}
	else if (UK2Node_InputAxisEvent* InputAxis = Cast<UK2Node_InputAxisEvent>(Node))
	{
		PinInfo.Type = EGraphNodeType::INPUT_AXIS;
		PinInfo.NodeName = FString::Printf(TEXT("Input Axis: %s"), *InputAxis->InputAxisName.ToString());
	}
	else if (UK2Node_InputKey* InputKey = Cast<UK2Node_InputKey>(Node))
	{
		PinInfo.Type = EGraphNodeType::INPUT_KEY;
		PinInfo.NodeName = FString::Printf(TEXT("Input Key: %s"), *InputKey->InputKey.ToString());
	}
	// Utility nodes
	else if (UK2Node_Literal* Literal = Cast<UK2Node_Literal>(Node))
	{
		PinInfo.Type = EGraphNodeType::LITERAL;
		PinInfo.NodeName = TEXT("Literal");
	}
	else if (UK2Node_Self* Self = Cast<UK2Node_Self>(Node))
	{
		PinInfo.Type = EGraphNodeType::SELF;
		PinInfo.NodeName = TEXT("Self");
	}
	else if (UK2Node_AddComponent* AddComp = Cast<UK2Node_AddComponent>(Node))
	{
		PinInfo.Type = EGraphNodeType::ADD_COMPONENT;
		PinInfo.NodeName = TEXT("Add Component");
	}
	// Comment node
	else if (UEdGraphNode_Comment* Comment = Cast<UEdGraphNode_Comment>(Node))
	{
		PinInfo.Type = EGraphNodeType::COMMENT;
		PinInfo.NodeName = Comment->NodeComment;
	}
	else
	{
		// Log unknown node types for debugging
		UE_LOG(LogBPGraphTools, Warning, TEXT("Unknown Node Type: %s"), *Node->GetClass()->GetName());
		PinInfo.Type = EGraphNodeType::UNKNOWN;
		PinInfo.NodeName = Node->GetClass()->GetName();
	}

	return PinInfo;
}

//void FGraphNodeAnalyzer::LogGraphInfo(const FGraphInfo& GraphInfo)
//{
//	UE_LOG(LogBPGraphTools, Verbose, TEXT("=== Graph Analysis Results ==="));
//	UE_LOG(LogBPGraphTools, Verbose, TEXT("Graph Name: %s"), *GraphInfo.GraphName);
//	UE_LOG(LogBPGraphTools, Verbose, TEXT("Graph Type: %s"), *GraphInfo.GraphType);
//	UE_LOG(LogBPGraphTools, Verbose, TEXT("Total Nodes: %d"), GraphInfo.NodeCount);
//
//	// Log node type counts
//	UE_LOG(LogBPGraphTools, Verbose, TEXT("Node Type Distribution:"));
//	for (const auto& Pair : GraphInfo.NodeTypeCount)
//	{
//		UE_LOG(LogBPGraphTools, Verbose, TEXT("  %s: %d"), *Pair.Key, Pair.Value);
//	}
//
//	// Log detailed node information
//	for (const FGraphNodeInfo& NodeInfo : GraphInfo.Nodes)
//	{
//		UE_LOG(LogBPGraphTools, Verbose, TEXT("Node: %s [%s] at (%.2f, %.2f)"),
//			*NodeInfo.NodeName, *NodeInfo.NodeType,
//			NodeInfo.NodePosition.X, NodeInfo.NodePosition.Y);
//
//		//for (const FGraphPinInfo& PinInfo : NodeInfo.Pins)
//		//{
//		//	UE_LOG(LogBPGraphTools, Verbose, TEXT("  Pin: %s [%s] %s"),
//		//		*PinInfo.PinName, *PinInfo.PinType,
//		//		PinInfo.bIsInput ? TEXT("IN") : TEXT("OUT"));
//		//}
//	}
//}
//
//FString FGraphNodeAnalyzer::SerializeGraphInfoToJson(const FGraphInfo& GraphInfo)
//{
//	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
//
//	// Basic graph info
//	JsonObject->SetStringField(TEXT("GraphName"), GraphInfo.GraphName);
//	JsonObject->SetStringField(TEXT("GraphType"), GraphInfo.GraphType);
//	JsonObject->SetNumberField(TEXT("NodeCount"), GraphInfo.NodeCount);
//
//	// Node type counts
//	TSharedPtr<FJsonObject> NodeTypeCountObj = MakeShareable(new FJsonObject);
//	for (const auto& Pair : GraphInfo.NodeTypeCount)
//	{
//		NodeTypeCountObj->SetNumberField(Pair.Key, Pair.Value);
//	}
//	JsonObject->SetObjectField(TEXT("NodeTypeCount"), NodeTypeCountObj);
//
//	// Nodes array
//	TArray<TSharedPtr<FJsonValue>> NodesArray;
//	for (const FGraphNodeInfo& NodeInfo : GraphInfo.Nodes)
//	{
//		TSharedPtr<FJsonObject> NodeObj = MakeShareable(new FJsonObject);
//		NodeObj->SetStringField(TEXT("NodeName"), NodeInfo.NodeName);
//		NodeObj->SetStringField(TEXT("NodeType"), NodeInfo.NodeType);
//		NodeObj->SetStringField(TEXT("NodeClass"), NodeInfo.NodeClass);
//		NodeObj->SetStringField(TEXT("NodeTitle"), NodeInfo.NodeTitle);
//
//		// Position
//		TSharedPtr<FJsonObject> PosObj = MakeShareable(new FJsonObject);
//		PosObj->SetNumberField(TEXT("X"), NodeInfo.NodePosition.X);
//		PosObj->SetNumberField(TEXT("Y"), NodeInfo.NodePosition.Y);
//		NodeObj->SetObjectField(TEXT("Position"), PosObj);
//
//		// Pins
//		TArray<TSharedPtr<FJsonValue>> PinsArray;
//		for (const FGraphPinInfo& PinInfo : NodeInfo.Pins)
//		{
//			TSharedPtr<FJsonObject> PinObj = MakeShareable(new FJsonObject);
//			PinObj->SetStringField(TEXT("PinName"), PinInfo.PinName);
//			PinObj->SetStringField(TEXT("PinType"), PinInfo.PinType);
//			PinObj->SetStringField(TEXT("DefaultValue"), PinInfo.DefaultValue);
//			PinObj->SetBoolField(TEXT("IsInput"), PinInfo.bIsInput);
//			PinObj->SetBoolField(TEXT("IsConnected"), PinInfo.bIsConnected);
//
//			//TArray<TSharedPtr<FJsonValue>> ConnectionsArray;
//			//for (const FString& Connection : PinInfo.ConnectedPins)
//			//{
//			//	ConnectionsArray.Add(MakeShareable(new FJsonValueString(Connection)));
//			//}
//			//PinObj->SetArrayField(TEXT("Connections"), ConnectionsArray);
//
//			PinsArray.Add(MakeShareable(new FJsonValueObject(PinObj)));
//		}
//		NodeObj->SetArrayField(TEXT("Pins"), PinsArray);
//
//		// Node specific data
//		TSharedPtr<FJsonObject> SpecificDataObj = MakeShareable(new FJsonObject);
//		for (const auto& Pair : NodeInfo.NodeSpecificData)
//		{
//			SpecificDataObj->SetStringField(Pair.Key, Pair.Value);
//		}
//		NodeObj->SetObjectField(TEXT("SpecificData"), SpecificDataObj);
//
//		NodesArray.Add(MakeShareable(new FJsonValueObject(NodeObj)));
//	}
//	JsonObject->SetArrayField(TEXT("Nodes"), NodesArray);
//
//	// Serialize to string
//	FString OutputString;
//	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
//	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);
//
//	return OutputString;
//}
//
//// Usage example function
//void ExampleUsage(UEdGraph* Graph)
//{
//	// Analyze the graph
//	FGraphInfo GraphInfo = FGraphNodeAnalyzer::AnalyzeGraph(Graph);
//
//	// Log the results
//	FGraphNodeAnalyzer::LogGraphInfo(GraphInfo);
//
//	// Serialize to JSON
//	FString JsonString = FGraphNodeAnalyzer::SerializeGraphInfoToJson(GraphInfo);
//	UE_LOG(LogBPGraphTools, Verbose, TEXT("JSON Output: %s"), *JsonString);
//
//	// Access specific data
//	for (const FGraphNodeInfo& NodeInfo : GraphInfo.Nodes)
//	{
//		if (NodeInfo.NodeType.StartsWith(TEXT("VariableSet")))
//		{
//			UE_LOG(LogBPGraphTools, Verbose, TEXT("Found Variable Set Node: %s"), *NodeInfo.NodeName);
//
//			// Access node-specific data
//			if (NodeInfo.NodeSpecificData.Contains(TEXT("VariableName")))
//			{
//				FString VarName = NodeInfo.NodeSpecificData[TEXT("VariableName")];
//				UE_LOG(LogBPGraphTools, Verbose, TEXT("  Variable Name: %s"), *VarName);
//			}
//		}
//	}
//}