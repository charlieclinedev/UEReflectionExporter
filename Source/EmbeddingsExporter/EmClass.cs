// Copyright Epic Games, Inc. All Rights Reserved.

using System;
using System.Collections.Generic;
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
	public class EmClass : EmStruct
	{
		public EmClass(UhtClass classType) : base(classType)
		{
			Config = classType.Config;
            SerializerDefineScope = classType.SerializerDefineScope;
            ClassFlags = classType.ClassFlags;
			ClassCastFlags = classType.ClassCastFlags;
			ClassExportFlags = classType.ClassExportFlags;
            ClassType = classType.ClassType;
            SerializerArchiveType = classType.SerializerArchiveType;
            PrologLineNumber = classType.PrologLineNumber;
			GeneratedBodyLineNumber = classType.GeneratedBodyLineNumber;
			GeneratedBodyAccessSpecifier = classType.GeneratedBodyAccessSpecifier;
			HasGeneratedBody = classType.HasGeneratedBody;
        }
        public override string EngineClassName => "Class";

        /// <summary>
        /// Configuration section
        /// </summary>
        public string Config { get; set; } = String.Empty;

		/// <summary>
		/// If needed, the #if block define for the serializer
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public UhtDefineScope SerializerDefineScope { get; set; } = UhtDefineScope.None;

		/// <summary>
		/// Class flags
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public EClassFlags ClassFlags { get; set; } = EClassFlags.None;

		/// <summary>
		/// Class cast flags
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public EClassCastFlags ClassCastFlags { get; set; } = EClassCastFlags.None;

		/// <summary>
		/// Export flags not present in the engine
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public UhtClassExportFlags ClassExportFlags { get; set; } = UhtClassExportFlags.None;

		/// <summary>
		/// Type of the class
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public UhtClassType ClassType { get; set; } = UhtClassType.Class;

		/// <summary>
		/// Type of archivers present
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public UhtSerializerArchiveType SerializerArchiveType { get; set; } = UhtSerializerArchiveType.None;

		/// <summary>
		/// Line number of the prolog
		/// </summary>
		public int PrologLineNumber { get; set; } = -1;

		/// <summary>
		/// Line number o the generated body statement
		/// </summary>
		public int GeneratedBodyLineNumber { get; set; } = -1;

		/// <summary>
		/// Access of the generated body
		/// </summary>
		[JsonConverter(typeof(JsonStringEnumConverter))]
		public UhtAccessSpecifier GeneratedBodyAccessSpecifier { get; set; } = UhtAccessSpecifier.None;

		/// <summary>
		/// True if GENERATED_BODY was used.  If false, GENERATED_UCLASS_BODY was used.
		/// </summary>
		public bool HasGeneratedBody { get; set; } = false;
	}
}
