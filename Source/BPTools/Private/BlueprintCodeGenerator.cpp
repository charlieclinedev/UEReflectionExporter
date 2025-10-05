#include "BlueprintCodeGenerator.h"
#include "Engine/Engine.h"
#include "Misc/FileHelper.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/Paths.h"
#include "Runtime/JsonUtilities/Public/JsonObjectConverter.h"

#include "BPGraphEditorFunctionLibrary.h"

// Constructor
FBlueprintCodeWriter::FBlueprintCodeWriter()
{
	IndentLevel = 0;
	IndentString = TEXT("  ");
	Code = TEXT("");
}

// Private helper methods
FString FBlueprintCodeWriter::GetIndent() const
{
	FString Indent = TEXT("");
	for (int32 i = 0; i < IndentLevel; i++)
	{
		Indent += IndentString;
	}
	return Indent;
}

void FBlueprintCodeWriter::AppendLine(const FString& Line)
{
	Code += GetIndent() + Line + TEXT("\n");
}

// Configuration methods
void FBlueprintCodeWriter::SetIndentation(const FString& Indent)
{
	IndentString = Indent;
}

void FBlueprintCodeWriter::Clear()
{
	Code = TEXT("");
	IndentLevel = 0;
}

FString FBlueprintCodeWriter::GetCode() const
{
	return Code;
}

// Basic operations
void FBlueprintCodeWriter::AddLine(const FString& Line)
{
	AppendLine(Line);
}

void FBlueprintCodeWriter::AddEmptyLine()
{
	Code += TEXT("\n");
}

// Comments
void FBlueprintCodeWriter::AddComment(const FString& Comment)
{
	AppendLine(TEXT("// ") + Comment);
}

void FBlueprintCodeWriter::AddMultiLineComment(const TArray<FString>& Lines)
{
	AppendLine(TEXT("/**"));
	for (const FString& Line : Lines)
	{
		AppendLine(TEXT(" * ") + Line);
	}
	AppendLine(TEXT(" */"));
}

void FBlueprintCodeWriter::AddDescriptor(const FString& Name, const TArray<FString>& MetaData)
{
	FString DescriptorString = Name + TEXT("(") + FormatParams(MetaData);

	DescriptorString += TEXT(")");
	AppendLine(DescriptorString);
}

FString FBlueprintCodeWriter::FormatParams(const TArray<FString>& MetaData)
{
	FString ParamStr = TEXT("");
	for (int32 i = 0; i < MetaData.Num(); i++)
	{
		ParamStr += MetaData[i];
		if (i < (MetaData.Num() - 1))
		{
			ParamStr += TEXT(", ");
		}
	}
	return ParamStr;
}

// Block management
void FBlueprintCodeWriter::EndBlock()
{
	IndentLevel--;
	AppendLine(TEXT("}"));
}

void FBlueprintCodeWriter::AddEnum(const FString& Name, const TArray<FString>& Values)
{
	AppendLine(TEXT("enum ") + Name + TEXT(" {"));
	IndentLevel++;
	for (int32 i = 0; i < Values.Num(); i++)
	{
		FString Value = Values[i];
		if (i < Values.Num() - 1)
		{
			Value += TEXT(",");
		}
		AppendLine(Value);
	}
	IndentLevel--;
	AppendLine(TEXT("}"));
}

void FBlueprintCodeWriter::StartBlock(const FString& Type, const FString& Name, const TArray<FString>& MetaData)
{
	AddDescriptor(Type, MetaData);
	AppendLine(Name + TEXT(" {"));
	IndentLevel++;
}

///////////////////////////////////////////////////////////////////////////////////

FBlueprintCodeGenerator::FBlueprintCodeGenerator(const UBlueprint* InBp)
{
	Blueprint = InBp;
}

// File operations
bool FBlueprintCodeGenerator::SaveToFile(const FString& Filename) const
{
	FString FilePath = FPaths::ProjectDir() / TEXT("Generated") / Filename;

	// Ensure directory exists
	FString Directory = FPaths::GetPath(FilePath);
	IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();
	if (!PlatformFile.DirectoryExists(*Directory))
	{
		PlatformFile.CreateDirectoryTree(*Directory);
	}

	return FFileHelper::SaveStringToFile(CodeWriter.GetCode(), *FilePath, FFileHelper::EEncodingOptions::AutoDetect);
}

void FBlueprintCodeGenerator::PrintToLog() const
{
	UE_LOG(LogBPGraphTools, Log, TEXT("Generated Code:\n%s"), *CodeWriter.GetCode());
}

void FBlueprintCodeGenerator::PrintToScreen(float Duration) const
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, Duration, FColor::Green, CodeWriter.GetCode());
	}
}

void FBlueprintCodeGenerator::AddBlueprintVariable(const FString& Name, const FString& Type, const FString& DefaultValue, const TArray<FString>& MetaData)
{
	CodeWriter.AddEmptyLine();
	CodeWriter.AddDescriptor(TEXT("PROPERTY"), MetaData);
	FString Declaration = FString::Printf(TEXT("%s %s"), *Type, *Name);
	if (!DefaultValue.IsEmpty())
	{
		Declaration += TEXT(" = ") + DefaultValue;
	}
	Declaration += TEXT(";");
	CodeWriter.AddLine(Declaration);
}

void FBlueprintCodeGenerator::AddFunction(const FString& Name, const TArray<FString>& InputParams, const TArray<FString>& OutputParams, const TArray<FString>& MetaData)
{
	CodeWriter.AddEmptyLine();
	CodeWriter.AddDescriptor(TEXT("FUNCTION"), MetaData);
	FString Declaration = FString::Printf(TEXT("{%s} %s(%s);"), *CodeWriter.FormatParams(OutputParams), *Name, *CodeWriter.FormatParams(InputParams));
	CodeWriter.AddLine(Declaration);
	CodeWriter.AddEmptyLine();
}


FGraphNodeInfo* FindNodeInfoByID(FString NodeId, FGraphInfo& GraphInfo)
{
	FGraphNodeInfo* OutNodeInfo = nullptr;

	for (FGraphNodeInfo& NodeInfo : GraphInfo.Nodes)
	{
		if (NodeInfo.NodeId == NodeId)
		{
			OutNodeInfo = &NodeInfo;
		}
	}
	return OutNodeInfo;
}

void FBlueprintCodeGenerator::ProcessNextNode(FGraphNodeInfo* NodeInfo, FGraphInfo& GraphInfo)
{
	for (FGraphPinInfo& PinInfo : NodeInfo->Outputs)
	{
		if (PinInfo.PinType == TEXT("exec"))
		{
			for (FPinConnectionInfo& ConInfo : PinInfo.ConnectedPins)
			{
				ProcessNode(FindNodeInfoByID(ConInfo.NodeId, GraphInfo), GraphInfo);
			}
		}
	}
}

void FBlueprintCodeGenerator::ProcessNode(FGraphNodeInfo* NodeInfo, FGraphInfo& GraphInfo)
{
	TArray<FGraphNodeInfo*> NodesToProcess;

	switch (NodeInfo->NodeType)
	{
	case EGraphNodeType::GET:
	{
		// Handle variable get operations
		FString NodeLine = FString::Printf(TEXT("=%s;"), *(NodeInfo->NodeName));
		CodeWriter.AddLine(NodeLine);
		ProcessNextNode(NodeInfo, GraphInfo);
		break;
	}
	case EGraphNodeType::SET:
	{
		// Handle variable set operations
		FString NodeLine = FString::Printf(TEXT("%s=;"), *(NodeInfo->NodeName));
		CodeWriter.AddLine(NodeLine);
		ProcessNextNode(NodeInfo, GraphInfo);
		break;
	}
	case EGraphNodeType::CALL_FUNCTION:
	{
		// Handle function call operations
		FString NodeLine = FString::Printf(TEXT("%s();"), *(NodeInfo->NodeName));
		CodeWriter.AddLine(NodeLine);
		ProcessNextNode(NodeInfo, GraphInfo);
		break;
	}
	case EGraphNodeType::EVENT:
		// Handle event nodes
		break;
	case EGraphNodeType::CUSTOM_EVENT:
		// Handle custom event nodes
		break;
	case EGraphNodeType::FUNCTION_ENTRY:
		// Handle function entry points
		break;
	case EGraphNodeType::FUNCTION_RESULT:
	{
		// Handle function return points
		TArray<FString> OutputVars;
		for (FGraphPinInfo& PinInfo : NodeInfo->Inputs)
		{
			if (PinInfo.PinType != TEXT("exec"))
			{
				OutputVars.Add(PinInfo.PinName);
			}
		}
		FString NodeLine = FString::Printf(TEXT("return %s;"), *CodeWriter.FormatParams(OutputVars));
		CodeWriter.AddLine(NodeLine);
	}
		break;
	case EGraphNodeType::IF_ELSE:
	{
		// Handle branch/if-else logic
		FString ConditionName = TEXT("");
		for (FGraphPinInfo& PinInfo : NodeInfo->Inputs)
		{
			if (PinInfo.PinType == TEXT("bool"))
			{
				for (FPinConnectionInfo& ConInfo : PinInfo.ConnectedPins)
				{
					FGraphNodeInfo* OutputNode = FindNodeInfoByID(ConInfo.NodeId, GraphInfo);

					for (FGraphPinInfo& OutputPinInfo : OutputNode->Outputs)
					{
						if (OutputPinInfo.PinType == TEXT("bool"))
						{
							ConditionName = OutputPinInfo.PinName;
						}
					}
				}
			}
		}

		FString NodeLine = FString::Printf(TEXT("if (%s) {"), *ConditionName);
		CodeWriter.AddLine(NodeLine);
		for (FGraphPinInfo& PinInfo : NodeInfo->Outputs)
		{
			if (PinInfo.PinType == TEXT("exec") && PinInfo.PinName == TEXT("then"))
			{
				for (FPinConnectionInfo& ConInfo : PinInfo.ConnectedPins)
				{
					FGraphNodeInfo* NextNode = FindNodeInfoByID(ConInfo.NodeId, GraphInfo);
					ProcessNode(NextNode, GraphInfo);
				}
			}
		}
		CodeWriter.EndBlock();
		CodeWriter.AddLine(TEXT("else {"));
		for (FGraphPinInfo& PinInfo : NodeInfo->Outputs)
		{
			if (PinInfo.PinType == TEXT("exec") && PinInfo.PinName == TEXT("else"))
			{
				for (FPinConnectionInfo& ConInfo : PinInfo.ConnectedPins)
				{
					FGraphNodeInfo* NextNode = FindNodeInfoByID(ConInfo.NodeId, GraphInfo);
					ProcessNode(NextNode, GraphInfo);
				}
			}
		}
		CodeWriter.EndBlock();
		break;
	}
	case EGraphNodeType::MAKE_STRUCT:
		// Handle struct creation nodes
		break;
	case EGraphNodeType::BREAK_STRUCT:
		// Handle struct breakdown nodes
		break;
	case EGraphNodeType::MAKE_ARRAY:
		// Handle array creation nodes
		break;
	case EGraphNodeType::MAKE_MAP:
		// Handle map creation nodes
		break;
	case EGraphNodeType::SEQUENCE:
		// Handle execution sequence nodes
		break;
	case EGraphNodeType::MULTI_GATE:
		// Handle multi-gate flow control
		break;
	case EGraphNodeType::BRANCH:
		// Handle branch nodes (if this is separate from IF_ELSE)
		break;
	case EGraphNodeType::SWITCH:
		// Handle switch statement nodes
		break;
	case EGraphNodeType::SELECT:
		// Handle select nodes
		break;
	case EGraphNodeType::CAST:
		// Handle cast operations
		break;
	case EGraphNodeType::SPAWN_ACTOR:
		// Handle actor spawning nodes
		break;
	case EGraphNodeType::TIMELINE:
		// Handle timeline nodes
		break;
	case EGraphNodeType::BIND_EVENT:
		// Handle event binding
		break;
	case EGraphNodeType::ASSIGN_DELEGATE:
		// Handle delegate assignment
		break;
	case EGraphNodeType::ADD_DELEGATE:
		// Handle delegate addition
		break;
	case EGraphNodeType::REMOVE_DELEGATE:
		// Handle delegate removal
		break;
	case EGraphNodeType::CALL_DELEGATE:
		// Handle delegate calling
		break;
	case EGraphNodeType::MACRO_INSTANCE:
		// Handle macro instance nodes
		break;
	case EGraphNodeType::TUNNEL_INSTANCE:
		// Handle tunnel instance nodes
		break;
	case EGraphNodeType::COMPOSITE:
		// Handle composite nodes
		break;
	case EGraphNodeType::COMMENT:
		// Handle comment nodes
		break;
	case EGraphNodeType::MATH_EXPRESSION:
		// Handle math expression nodes
		break;
	case EGraphNodeType::ARRAY_FUNCTION:
		// Handle array function calls (loops, etc.)
		break;
	case EGraphNodeType::INPUT_ACTION:
		// Handle input action nodes
		break;
	case EGraphNodeType::INPUT_AXIS:
		// Handle input axis nodes
		break;
	case EGraphNodeType::INPUT_KEY:
		// Handle input key nodes
		break;
	case EGraphNodeType::LITERAL:
		// Handle literal value nodes
		break;
	case EGraphNodeType::SELF:
		// Handle self reference nodes
		break;
	case EGraphNodeType::ADD_COMPONENT:
		// Handle component addition nodes
		break;
	case EGraphNodeType::GET_ENUM_VALUE:
		// Handle enum value retrieval
		break;
	case EGraphNodeType::GET_CLASS_DEFAULTS:
		// Handle class default access
		break;
	case EGraphNodeType::GET_DATATABLE_ROW:
		// Handle data table row access
		break;
	case EGraphNodeType::UNKNOWN:
		// Handle unknown or unrecognized node types
		break;
	default:
		// Handle any cases not explicitly covered
		UE_LOG(LogBPGraphTools, Warning, TEXT("Unhandled node type in switch statement: %d"), static_cast<int32>(NodeInfo->NodeType));
		break;
	}

	//for (FGraphPinInfo& PinInfo : NodeInfo->Outputs)
	//{
	//	if (PinInfo.PinType == TEXT("exec"))
	//	{
	//		for (FPinConnectionInfo& ConInfo : PinInfo.ConnectedPins)
	//		{
	//			NodesToProcess.Add(FindNodeInfoByID(ConInfo.NodeId, GraphInfo));
	//		}
	//	}
		//else
		//{
		//	FString NodeLine = FString::Printf(TEXT("%s %s = %s"), *PinInfo.PinType, *PinInfo.PinName, *PinInfo.DefaultValue);
		//	CodeWriter.AddLine(NodeLine);
		//	CodeWriter.AddEmptyLine();
		//}
		//for (FPinConnectionInfo& ConInfo : PinInfo.ConnectedPins)
		//{
		//	UE_LOG(LogBPGraphTools, Log, TEXT("Input Pin %s"), *ConInfo.NodeId);
		//	FGraphNodeInfo* ConnectedNode = FindNodeInfoByID(ConInfo.NodeId, GraphInfo);
		//	if (ConnectedNode)
		//	{
		//		UE_LOG(LogBPGraphTools, Log, TEXT("Node Name: %s"), *ConnectedNode->NodeName);
		//		FString NodeLine = ConnectedNode->NodeName + TEXT("(");

		//		FString OutputString = TEXT("");
		//		for (FGraphPinInfo& OutputPin : ConnectedNode->Outputs)
		//		{
		//			if (OutputPin.PinType != TEXT("exec"))
		//			{
		//				UE_LOG(LogBPGraphTools, Log, TEXT("Output Name: %s"), *OutputPin.PinName);
		//			}
		//		}

		//		TArray<FString> Inputs;
		//		for (FGraphPinInfo& InputPin : ConnectedNode->Inputs)
		//		{
		//			if (InputPin.PinType != TEXT("exec"))
		//			{
		//				UE_LOG(LogBPGraphTools, Log, TEXT("Output Name: %s"), *InputPin.PinName);
		//				Inputs.Add(FString::Printf(TEXT("%s:%s"), *InputPin.PinName, *InputPin.PinType));
		//			}
		//		}
		//		if (Inputs.Num() > 0)
		//		{
		//			NodeLine += CodeWriter.FormatParams(Inputs);
		//		}
		//		NodeLine += TEXT(");");
		//		CodeWriter.AddLine(NodeLine);
		//	}
	//	}
	//}

	//for (FGraphNodeInfo* Node : NodesToProcess)
	//{
	//	ProcessNode(Node, GraphInfo);
	//}
}

void FBlueprintCodeGenerator::ProcessGraph(FGraphInfo& GraphInfo)
{
	TArray<FString> MetaData;
	MetaData.Add(GraphInfo.GraphType);
	CodeWriter.StartBlock(TEXT("GRAPH"), GraphInfo.GraphName, MetaData);

	FGraphNodeInfo* FunctionEntry = nullptr;

	for (FGraphNodeInfo& NodeInfo : GraphInfo.Nodes)
	{
		if (NodeInfo.NodeType == EGraphNodeType::FUNCTION_ENTRY)
		{
			FunctionEntry = &NodeInfo;
			break;
		}
	}

	if (FunctionEntry)
	{
		ProcessNode(FunctionEntry, GraphInfo);
	}
	
	//for (FGraphNodeInfo& NodeInfo : GraphInfo.Nodes)
	//{
	//	ProcessNode(&NodeInfo, GraphInfo);
	//}
	//	AddDescriptor(TEXT("NODE"), MetaData);
	//	AppendLine(FString::Printf(TEXT("%s::%s"), *NodeInfo.NodeName, *NodeInfo.NodeType));
	//	IndentLevel++;
	//	
	//	for (FGraphPinInfo PinInfo : NodeInfo.Pins)
	//	{
	//		FString InOutStr;
	//		if (PinInfo.bIsInput)
	//		{
	//			InOutStr = TEXT("INPUT");
	//		}
	//		else if (PinInfo.bIsOutput)
	//		{
	//			InOutStr = TEXT("OUTPUT");
	//		}
	//		TArray<FString> PinMetaData;
	//		PinMetaData.Add(FString::Printf(TEXT("%s:%s"), *PinInfo.PinName, *PinInfo.PinType));
	//		AddDescriptor(*InOutStr, PinMetaData);

	//		if (PinInfo.bIsConnected)
	//		{
	//			for (FGraphConnectedPinInfo ConPinInfo : PinInfo.ConnectedPins)
	//			{
	//				UEnum* TypeEnum = StaticEnum<EGraphNodeType>();
	//				FString DisplayName = TypeEnum->GetMetaData(TEXT("DisplayName"), (int)ConPinInfo.PinType);

	//				if (PinInfo.bIsOutput || PinInfo.bIsInput)
	//				{
	//					switch (ConPinInfo.PinType)
	//					{
	//					case EGraphNodeType::GET:
	//					case EGraphNodeType::SET:
	//					case EGraphNodeType::CALL_FUNCTION:
	//					case EGraphNodeType::EVENT:
	//					case EGraphNodeType::CUSTOM_EVENT:
	//						AppendLine(FString::Printf(TEXT("%s(%s)"), *DisplayName, *ConPinInfo.PinName));
	//						break;
	//					case EGraphNodeType::FUNCTION_ENTRY:
	//					case EGraphNodeType::FUNCTION_RESULT:
	//					case EGraphNodeType::UNKONWN:
	//						break;
	//					}
	//				}
	//			}
	//		}
	//	}
	//	IndentLevel--;
	//}
	CodeWriter.EndBlock();
}

void FBlueprintCodeGenerator::Convert()
{
	TArray<FString> BpMetaData;

	if (Blueprint->ParentClass)
	{
		BpMetaData.Add(FString::Printf(TEXT("ParentClass=%s"), *Blueprint->ParentClass->GetName()));
	}
	if (Blueprint->bGenerateAbstractClass)
	{
		BpMetaData.Add(TEXT("abstract"));
	}
	if (Blueprint->bGenerateConstClass)
	{
		BpMetaData.Add(TEXT("const"));
	}

	CodeWriter.StartBlock(TEXT("BLUEPRINT"), Blueprint->GetName(), BpMetaData);

	// Export Properties
	for (const FBPVariableDescription& Variable : Blueprint->NewVariables)
	{
		UE_LOG(LogBPGraphTools, Verbose, TEXT("Variable Data"));
		UE_LOG(LogBPGraphTools, Verbose, TEXT("VarName = %s"), *Variable.VarName.ToString());
		UE_LOG(LogBPGraphTools, Verbose, TEXT("DefaultValue = %s"), *Variable.DefaultValue);

		FString VarTypeString = Variable.VarType.PinCategory.ToString();
		if (Variable.VarType.IsArray())
		{
			VarTypeString = FString::Printf(TEXT("Array<%s>"), *Variable.VarType.PinCategory.ToString());
		}
		TArray<FString> PropMetaData;
		PropMetaData.Add(FString::Printf(TEXT("Category=%s"), *Variable.Category.ToString()));
		PropMetaData.Add(FString::Printf(TEXT("FriendlyName=%s"), *Variable.FriendlyName));

		//Variable.MetaDataArray;
		//Variable.PropertyFlags;
		//Variable.ReplicationCondition;
		//Variable.RepNotifyFunc;

		AddBlueprintVariable(Variable.VarName.ToString(), VarTypeString, Variable.DefaultValue, PropMetaData);
	}

	CodeWriter.AddEmptyLine();

	// Export Functions
	TArray<TSharedPtr<FJsonValue>> FunctionsArray;
	if (Blueprint->SkeletonGeneratedClass)
	{
		for (TFieldIterator<UFunction> FuncIt(Blueprint->SkeletonGeneratedClass); FuncIt; ++FuncIt)
		{
			UFunction* Function = *FuncIt;
			if (Function->HasAnyFunctionFlags(FUNC_BlueprintCallable) && Function->GetOuter() == Blueprint->SkeletonGeneratedClass) // Only Blueprint functions, not inherited
			{
				TArray<FString> FuncParams;
				TArray<FString> OutParams;
				for (TFieldIterator<FProperty> ParamIt(Function); ParamIt; ++ParamIt)
				{
					FProperty* Param = *ParamIt;

					if (ParamIt->PropertyFlags & CPF_OutParm)
					{
						OutParams.Add(FString::Printf(TEXT("%s : %s"), *Param->GetName(), *Param->GetClass()->GetName()));
					}
					else
					{
						FuncParams.Add(FString::Printf(TEXT("%s : %s"), *Param->GetName(), *Param->GetClass()->GetName()));
					}
				}
				TArray<FString> FuncMetaData;
				AddFunction(Function->GetName(), FuncParams, OutParams, FuncMetaData);
			}
		}
	}

	CodeWriter.AddEmptyLine();

	// Export Graphs
	for (UEdGraph* FunctionGraph : Blueprint->FunctionGraphs)
	{
		UE_LOG(LogBPGraphTools, Verbose, TEXT("function graph : %s"), *FunctionGraph->GetName());

		FGraphInfo GraphInfo = FGraphNodeAnalyzer::AnalyzeGraph(FunctionGraph);

		UE_LOG(LogBPGraphTools, Verbose, TEXT("Function Graph %s"), *GraphInfo.GraphName);

		ProcessGraph(GraphInfo);
		//FString OutputString;
		//FJsonObjectConverter::UStructToJsonObjectString<FGraphInfo>(GraphInfo, OutputString, 0, 0, 0, nullptr, true);
		//

		//FString OutputPath = FString::Printf(TEXT("%s/Saved/Graphs/%s/%s.json"), *FPaths::ProjectDir(), *Blueprint->GetName(), *GraphInfo.GraphName);
		//FFileHelper::SaveStringToFile(OutputString, *OutputPath);
	}

	CodeWriter.EndBlock();
}