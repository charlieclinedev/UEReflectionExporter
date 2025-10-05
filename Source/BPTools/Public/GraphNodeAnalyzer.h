// GraphNodeAnalyzer.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/Engine.h"

#include "GraphNodeAnalyzer.generated.h"

UENUM()
enum EGraphNodeType : int
{
	GET UMETA(DisplayName = "Get"),
	SET UMETA(DisplayName = "Set"),
	CALL_FUNCTION UMETA(DisplayName = "CallFunction"),
	EVENT UMETA(DisplayName = "Event"),
	CUSTOM_EVENT UMETA(DisplayName = "CustomEvent"),
	FUNCTION_ENTRY UMETA(DisplayName = "FunctionEntry"),
	FUNCTION_RESULT UMETA(DisplayName = "FunctionResult"),
	IF_ELSE UMETA(DisplayName = "IfElse"),

	// Confirmed existing node types in UE 5.4
	MAKE_STRUCT UMETA(DisplayName = "MakeStruct"),
	BREAK_STRUCT UMETA(DisplayName = "BreakStruct"),
	MAKE_ARRAY UMETA(DisplayName = "MakeArray"),
	MAKE_MAP UMETA(DisplayName = "MakeMap"),
	SEQUENCE UMETA(DisplayName = "Sequence"),
	MULTI_GATE UMETA(DisplayName = "MultiGate"),
	BRANCH UMETA(DisplayName = "Branch"),
	SWITCH UMETA(DisplayName = "Switch"),
	SELECT UMETA(DisplayName = "Select"),
	CAST UMETA(DisplayName = "Cast"),
	SPAWN_ACTOR UMETA(DisplayName = "SpawnActor"),
	TIMELINE UMETA(DisplayName = "Timeline"),
	BIND_EVENT UMETA(DisplayName = "BindEvent"),
	ASSIGN_DELEGATE UMETA(DisplayName = "AssignDelegate"),
	ADD_DELEGATE UMETA(DisplayName = "AddDelegate"),
	REMOVE_DELEGATE UMETA(DisplayName = "RemoveDelegate"),
	CALL_DELEGATE UMETA(DisplayName = "CallDelegate"),
	MACRO_INSTANCE UMETA(DisplayName = "MacroInstance"),
	TUNNEL_INSTANCE UMETA(DisplayName = "TunnelInstance"),
	COMPOSITE UMETA(DisplayName = "Composite"),
	COMMENT UMETA(DisplayName = "Comment"),
	MATH_EXPRESSION UMETA(DisplayName = "MathExpression"),
	ARRAY_FUNCTION UMETA(DisplayName = "ArrayFunction"),
	INPUT_ACTION UMETA(DisplayName = "InputAction"),
	INPUT_AXIS UMETA(DisplayName = "InputAxis"),
	INPUT_KEY UMETA(DisplayName = "InputKey"),
	LITERAL UMETA(DisplayName = "Literal"),
	SELF UMETA(DisplayName = "Self"),
	ADD_COMPONENT UMETA(DisplayName = "AddComponent"),
	GET_ENUM_VALUE UMETA(DisplayName = "GetEnumValue"),
	GET_CLASS_DEFAULTS UMETA(DisplayName = "GetClassDefaults"),
	GET_DATATABLE_ROW UMETA(DisplayName = "GetDataTableRow"),
	UNKNOWN UMETA(DisplayName = "Unknown")
};

// Structure to represent a pin
USTRUCT()
struct FPinConnectionInfo
{
	GENERATED_USTRUCT_BODY()
	UPROPERTY()
	TEnumAsByte<EGraphNodeType> Type;
	UPROPERTY()
	FString NodeName;
	UPROPERTY()
	FString NodeId;

	void PrintToLog() const
	{
		UE_LOG(LogTemp, Log, TEXT("PinConnectionInfo:"));
		UE_LOG(LogTemp, Log, TEXT("  Type: %d"), (int32)Type.GetValue());
		UE_LOG(LogTemp, Log, TEXT("  NodeName: %s"), *NodeName);
		UE_LOG(LogTemp, Log, TEXT("  NodeId: %s"), *NodeId);
	}
};

// Structure to represent a pin
USTRUCT()
struct FGraphPinInfo
{
	GENERATED_USTRUCT_BODY()
	UPROPERTY()
	FString PinId;
	UPROPERTY()
	FString PinName;
	UPROPERTY()
	FString PinType;
	UPROPERTY()
	FString PinCategory;
	UPROPERTY()
	FString DefaultValue;
	UPROPERTY()
	bool bIsInput;
	UPROPERTY()
	bool bIsOutput;
	UPROPERTY()
	bool bIsConnected;
	UPROPERTY()
	TArray<FPinConnectionInfo> ConnectedPins;

	FGraphPinInfo()
		: bIsInput(false)
		, bIsOutput(false)
		, bIsConnected(false)
	{
	}

	void PrintToLog() const
	{
		UE_LOG(LogTemp, Log, TEXT("GraphPinInfo:"));
		UE_LOG(LogTemp, Log, TEXT("  PinId: %s"), *PinId);
		UE_LOG(LogTemp, Log, TEXT("  PinName: %s"), *PinName);
		UE_LOG(LogTemp, Log, TEXT("  PinType: %s"), *PinType);
		UE_LOG(LogTemp, Log, TEXT("  PinCategory: %s"), *PinCategory);
		UE_LOG(LogTemp, Log, TEXT("  DefaultValue: %s"), *DefaultValue);
		UE_LOG(LogTemp, Log, TEXT("  bIsInput: %s"), bIsInput ? TEXT("true") : TEXT("false"));
		UE_LOG(LogTemp, Log, TEXT("  bIsOutput: %s"), bIsOutput ? TEXT("true") : TEXT("false"));
		UE_LOG(LogTemp, Log, TEXT("  bIsConnected: %s"), bIsConnected ? TEXT("true") : TEXT("false"));
		UE_LOG(LogTemp, Log, TEXT("  ConnectedPins Count: %d"), ConnectedPins.Num());
		for (int32 i = 0; i < ConnectedPins.Num(); i++)
		{
			UE_LOG(LogTemp, Log, TEXT("  ConnectedPin[%d]:"), i);
			ConnectedPins[i].PrintToLog();
		}
	}
};

// Structure to represent a node
USTRUCT()
struct FGraphNodeInfo
{
	GENERATED_USTRUCT_BODY()
	UPROPERTY()
	FString NodeId;
	UPROPERTY()
	FString NodeName;
	UPROPERTY()
	TEnumAsByte<EGraphNodeType> NodeType;
	UPROPERTY()
	FString NodeClass;
	UPROPERTY()
	FVector2D NodePosition;
	UPROPERTY()
	FString NodeTitle;
	UPROPERTY()
	FString NodeTooltip;
	UPROPERTY()
	TArray<FGraphPinInfo> Inputs;
	UPROPERTY()
	TArray<FGraphPinInfo> Outputs;
	UPROPERTY()
	TMap<FString, FString> NodeSpecificData;

	FGraphNodeInfo()
		: NodePosition(FVector2D::ZeroVector)
	{
	}

	void PrintToLog() const
	{
		UE_LOG(LogTemp, Log, TEXT("GraphNodeInfo:"));
		UE_LOG(LogTemp, Log, TEXT("  NodeId: %s"), *NodeId);
		UE_LOG(LogTemp, Log, TEXT("  NodeName: %s"), *NodeName);
		UE_LOG(LogTemp, Log, TEXT("  NodeType: %d"), (int32)NodeType.GetValue());
		UE_LOG(LogTemp, Log, TEXT("  NodeClass: %s"), *NodeClass);
		UE_LOG(LogTemp, Log, TEXT("  NodePosition: X=%f, Y=%f"), NodePosition.X, NodePosition.Y);
		UE_LOG(LogTemp, Log, TEXT("  NodeTitle: %s"), *NodeTitle);
		UE_LOG(LogTemp, Log, TEXT("  NodeTooltip: %s"), *NodeTooltip);

		UE_LOG(LogTemp, Log, TEXT("  Input Pins Count: %d"), Inputs.Num());
		for (int32 i = 0; i < Inputs.Num(); i++)
		{
			UE_LOG(LogTemp, Log, TEXT("  Input[%d]:"), i);
			Inputs[i].PrintToLog();
		}

		UE_LOG(LogTemp, Log, TEXT("  Output Pins Count: %d"), Outputs.Num());
		for (int32 i = 0; i < Outputs.Num(); i++)
		{
			UE_LOG(LogTemp, Log, TEXT("  Output[%d]:"), i);
			Outputs[i].PrintToLog();
		}

		UE_LOG(LogTemp, Log, TEXT("  NodeSpecificData Count: %d"), NodeSpecificData.Num());
		for (const auto& Pair : NodeSpecificData)
		{
			UE_LOG(LogTemp, Log, TEXT("  NodeSpecificData[%s]: %s"), *Pair.Key, *Pair.Value);
		}
	}
};

// Structure to represent the entire graph
USTRUCT()
struct FGraphInfo
{
	GENERATED_USTRUCT_BODY()
	UPROPERTY()
	FString GraphName;
	UPROPERTY()
	FString GraphType;
	UPROPERTY()
	TArray<FGraphNodeInfo> Nodes;
	UPROPERTY()
	int32 NodeCount;
	UPROPERTY()
	TMap<FString, int32> NodeTypeCount;

	FGraphInfo()
		: NodeCount(0)
	{
	}

	void PrintToLog() const
	{
		UE_LOG(LogTemp, Log, TEXT("GraphInfo:"));
		UE_LOG(LogTemp, Log, TEXT("  GraphName: %s"), *GraphName);
		UE_LOG(LogTemp, Log, TEXT("  GraphType: %s"), *GraphType);
		UE_LOG(LogTemp, Log, TEXT("  NodeCount: %d"), NodeCount);

		UE_LOG(LogTemp, Log, TEXT("  NodeTypeCount:"));
		for (const auto& Pair : NodeTypeCount)
		{
			UE_LOG(LogTemp, Log, TEXT("    %s: %d"), *Pair.Key, Pair.Value);
		}

		UE_LOG(LogTemp, Log, TEXT("  Nodes Count: %d"), Nodes.Num());
		for (int32 i = 0; i < Nodes.Num(); i++)
		{
			UE_LOG(LogTemp, Log, TEXT("  Node[%d]:"), i);
			Nodes[i].PrintToLog();
		}
	}
};

// Main analyzer class
class BPGraphTOOLS_API FGraphNodeAnalyzer
{
public:
	// Main function to analyze a graph
	static FGraphInfo AnalyzeGraph(class UEdGraph* Graph);

	// Helper functions
	static FGraphNodeInfo AnalyzeNode(class UEdGraphNode* Node);
	static FGraphPinInfo AnalyzePin(class UEdGraphPin* Pin);
	static void ExtractNodeSpecificData(class UEdGraphNode* Node, FGraphNodeInfo& NodeInfo);

	// Utility functions
	static FString GetPinTypeString(const FEdGraphPinType& PinType);
	static FPinConnectionInfo GetConnectedPinIdentifier(UEdGraphPin* Pin);
	//static void LogGraphInfo(const FGraphInfo& GraphInfo);
	//static FString SerializeGraphInfoToJson(const FGraphInfo& GraphInfo);
};