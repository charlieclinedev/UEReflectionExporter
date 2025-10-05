// Copyright Epic Games, Inc. All Rights Reserved.

using System.Text.Json.Serialization;
using EpicGames.Core;
using EpicGames.UHT.Tables;
using EpicGames.UHT.Utils;
using EpicGames.UHT.Types;

namespace EmbeddingsExporter.Types
{
	/// <summary>
	/// Represents a UObject in the engine
	/// </summary>
	public abstract class EmObject : EmType
	{
		public EmObject(UhtObject objectType) : base(objectType)
		{
			InternalObjectFlags = objectType.InternalObjectFlags;
		}

        /// <inheritdoc/>
		public override string EngineClassName => "Object";

        /// <summary>
        /// Internal object flags.
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
		public EInternalObjectFlags InternalObjectFlags { get; set; } = EInternalObjectFlags.None;
	}
}
