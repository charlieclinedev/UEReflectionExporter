// Copyright Epic Games, Inc. All Rights Reserved.

using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json.Serialization;
using EpicGames.Core;
using EpicGames.UHT.Parsers;
using EpicGames.UHT.Tables;
using EpicGames.UHT.Tokenizer;
using EpicGames.UHT.Utils;
using EpicGames.UHT.Types;

namespace EmbeddingsExporter.Types
{
	/// <summary>
	/// Represents a UFUNCTION/delegate
	/// </summary>
	public class EmFunction : EmStruct
	{
		public EmFunction(UhtFunction func) : base(func)
		{
			FunctionFlags = func.FunctionFlags;
			FunctionExportFlags = func.FunctionExportFlags;
			FunctionType = func.FunctionType;
			MacroLineNumber = func.MacroLineNumber;
			SparseOwningClassName = func.SparseOwningClassName;
			SparseDelegateName = func.SparseDelegateName;
			RPCId = func.RPCId;
			RPCResponseId = func.RPCResponseId;
			CppImplName = func.CppImplName;
			CppValidationImplName = func.CppValidationImplName;
			MarshalAndCallName = func.MarshalAndCallName;
			UnMarshalAndCallName = func.UnMarshalAndCallName;
			EndpointName = func.EndpointName;

        }

		/// <summary>
		/// Suffix added to delegate engine names 
		/// </summary>
		public static readonly string GeneratedDelegateSignatureSuffix = "__DelegateSignature";

		/// <summary>
		/// Engine function flags
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public EFunctionFlags FunctionFlags { get; set; } = EFunctionFlags.None;

		/// <summary>
		/// UHT specific function flags
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public UhtFunctionExportFlags FunctionExportFlags { get; set; } = UhtFunctionExportFlags.None;

		/// <summary>
		/// The type of function
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public UhtFunctionType FunctionType { get; set; } = UhtFunctionType.Function;

		/// <summary>
		/// The line number for the macro.
		/// </summary>
		public int MacroLineNumber { get; set; } = 1;

		/// <summary>
		/// Owning class name for sparse functions
		/// </summary>
		public string? SparseOwningClassName { get; set; } = null;

		/// <summary>
		/// Sparse delegate name
		/// </summary>
		public string? SparseDelegateName { get; set; } = null;

		/// <summary>
		/// Identifier for an RPC call to a platform service
		/// </summary>
		public ushort RPCId { get; set; } = 0;

		/// <summary>
		/// Identifier for an RPC call expecting a response
		/// </summary>
		public ushort RPCResponseId { get; set; } = 0;

		/// <summary>
		/// Name of the actual implementation
		/// </summary>
		public string CppImplName { get; set; } = String.Empty;

		/// <summary>
		/// Name of the actual validation implementation
		/// </summary>
		public string CppValidationImplName { get; set; } = String.Empty;

		/// <summary>
		/// Name of the wrapper function that marshals the arguments and does the indirect call
		/// </summary>
		public string MarshalAndCallName { get; set; } = String.Empty;

		/// <summary>
		/// Name for callback-style names
		/// </summary>
		public string UnMarshalAndCallName { get; set; } = String.Empty;

		/// <summary>
		/// Endpoint name
		/// </summary>
		public string EndpointName { get; set; } = String.Empty;
	}
}
