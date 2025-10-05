// Copyright Epic Games, Inc. All Rights Reserved.

using EpicGames.Core;
using EpicGames.UHT.Parsers;
using EpicGames.UHT.Tables;
using EpicGames.UHT.Tokenizer;
using EpicGames.UHT.Types;
using EpicGames.UHT.Utils;
using Newtonsoft.Json.Linq;
using System;
using System.Collections.Generic;
using System.Diagnostics.CodeAnalysis;
using System.Text.Json.Serialization;
using System.Threading;
using static System.Runtime.InteropServices.JavaScript.JSType;

namespace EmbeddingsExporter.Types
{
	/// <summary>
	/// Base class for all types that contain properties and functions.
	/// Also support the ability to specifier super class and base classes
	/// </summary>
	public abstract class EmStruct : EmField
	{
		public EmStruct(UhtStruct structType) : base(structType)
		{
			GeneratedCodeVersion = structType.GeneratedCodeVersion;
			Super = structType.Super;

			// children
			foreach (UhtType type in structType.Children)
			{
                if (type is UhtProperty propType)
                {
                    EmProperty prop = new EmProperty(propType);
                    Properties.Add(prop);
                }
                else if (type is UhtFunction funcType)
                {
                    EmFunction emFunction = new EmFunction(funcType);
                    Functions.Add(emFunction);
                }
                else
                {
                    Console.WriteLine("Struct SourceName : " +  SourceName);
                    Console.WriteLine("child : " + type.ToString());
                    Console.WriteLine("type : " + type.EngineType);
                }
            }
        }
        public List<EmProperty> Properties { get; } = new List<EmProperty>();
        public List<EmFunction> Functions { get; } = new List<EmFunction>();

        public override string EngineClassName => "Struct";

        /// <summary>
        /// Generated code version of the type.  Set via specifiers
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
		public EGeneratedCodeVersion GeneratedCodeVersion { get; set; } = EGeneratedCodeVersion.None;

		/// <summary>
		/// Super type
		/// </summary>
		[JsonConverter(typeof(UhtNullableTypeSourceNameJsonConverter<UhtStruct>))]
		public UhtStruct? Super { get; set; } = null;
	}
}
