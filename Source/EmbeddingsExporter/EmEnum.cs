// Copyright Epic Games, Inc. All Rights Reserved.

using System;
using System.Collections.Generic;
using System.Diagnostics.CodeAnalysis;
using System.Text.Json.Serialization;
using System.Threading;
using EpicGames.Core;
using EpicGames.UHT.Parsers;
using EpicGames.UHT.Tables;
using EpicGames.UHT.Tokenizer;
using EpicGames.UHT.Utils;
using EpicGames.UHT.Types;

namespace EmbeddingsExporter.Types
{
	public class EmEnum : EmField
	{
		public EmEnum(UhtEnum enumType) : base(enumType)
		{
			EnumFlags = enumType.EnumFlags;
			CppForm = enumType.CppForm;
			UnderlyingType = enumType.UnderlyingType;
			CppType = enumType.CppType;
			EnumValues = enumType.EnumValues;
		}

        /// <summary>
        /// Engine enumeration flags
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public EEnumFlags EnumFlags { get; set; } = EEnumFlags.None;

        /// <summary>
        /// C++ form of the enumeration
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtEnumCppForm CppForm { get; set; } = UhtEnumCppForm.Regular;

        /// <summary>
        /// Underlying integer enumeration type
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtEnumUnderlyingType UnderlyingType { get; set; } = UhtEnumUnderlyingType.Uint8;

        /// <summary>
        /// Full enumeration type.  For namespace enumerations, this includes the namespace name and the enum type name
        /// </summary>
        public string CppType { get; set; } = String.Empty;

        /// <summary>
        /// Collection of enumeration values
        /// </summary>
        public List<UhtEnumValue> EnumValues { get; }

        /// <inheritdoc/>
        public override string EngineClassName => "Enum";
    }
}
