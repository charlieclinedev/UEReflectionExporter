// Copyright Epic Games, Inc. All Rights Reserved.

using System;
using System.Collections.Generic;
using System.Diagnostics.CodeAnalysis;
using System.Text;
using System.Text.Json.Serialization;
using System.Threading;
using EpicGames.UHT.Tables;
using EpicGames.UHT.Tokenizer;
using EpicGames.UHT.Types;
using EpicGames.UHT.Utils;

namespace EmbeddingsExporter.Types
{
	/// <summary>
	/// Base type for all UHT types.
	/// These mostly map to UnrealEngine types.
	/// </summary>
	public abstract class EmType
	{
		public EmType(UhtType type)
		{
			SourceName = type.SourceName;
			LineNumber = type.LineNumber;
		}

		/// <summary>
		/// The name of the type as it appears in the source file
		/// </summary>
		public string? SourceName { get; set; }

		/// <summary>
		/// The name of the engine's class for this type
		/// </summary>
		public abstract string EngineClassName { get; }

		/// <summary>
		/// The line number of where the definition began
		/// </summary>
		public int LineNumber { get; set; }
	}
}
