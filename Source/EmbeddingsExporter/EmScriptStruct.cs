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
	public class EmScriptStruct : EmStruct
	{
        public EmScriptStruct(UhtScriptStruct structType) : base(structType)
        {
            ScriptStructFlags = structType.ScriptStructFlags;
			ScriptStructExportFlags = structType.ScriptStructExportFlags;
			MacroDeclaredLineNumber = structType.MacroDeclaredLineNumber;
			RigVMStructInfo = structType.RigVMStructInfo;
        }

        /// <summary>
        /// Script struct engine flags
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public EStructFlags ScriptStructFlags { get; set; } = EStructFlags.NoFlags;

        /// <summary>
        /// UHT only script struct falgs
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtScriptStructExportFlags ScriptStructExportFlags { get; set; } = UhtScriptStructExportFlags.None;

        /// <summary>
        /// Line number where GENERATED_BODY/GENERATED_USTRUCT_BODY macro was found
        /// </summary>
        public int MacroDeclaredLineNumber { get; set; } = -1;

        /// <summary>
        /// RigVM structure info
        /// </summary>
        public UhtRigVMStructInfo? RigVMStructInfo { get; set; } = null;
        public override string EngineClassName => "ScriptStruct";

        /// <summary>
        /// Super struct
        /// </summary>
        [JsonConverter(typeof(UhtNullableTypeSourceNameJsonConverter<UhtScriptStruct>))]
        public UhtScriptStruct? SuperScriptStruct => (UhtScriptStruct?)Super;
    }
}
