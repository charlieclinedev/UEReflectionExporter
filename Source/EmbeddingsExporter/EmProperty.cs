// Copyright Epic Games, Inc. All Rights Reserved.

using System.Text.Json.Serialization;
using EpicGames.Core;
using EpicGames.UHT.Tables;
using EpicGames.UHT.Utils;
using EpicGames.UHT.Types;
using System;

namespace EmbeddingsExporter.Types
{
	public class EmProperty : EmType
	{
		public EmProperty(UhtProperty other) : base(other)
		{
            VerseName = other.VerseName;
            PropertyCategory = other.PropertyCategory;
            PropertyFlags = other.PropertyFlags;
            PropertyCaps = other.PropertyCaps;
            DisallowPropertyFlags = other.DisallowPropertyFlags;
            PropertyExportFlags = other.PropertyExportFlags;
            RefQualifier = other.RefQualifier;
            PointerType = other.PointerType;
            Allocator = other.Allocator;
            RepNotifyName = other.RepNotifyName;
            ArrayDimensions = other.ArrayDimensions;
            Setter = other.Setter;
            Getter = other.Getter;
            IsBitfield = other.IsBitfield;
        }

        public override string EngineClassName => "Property";

        public string VerseName { get; set; } = String.Empty;

        /// <summary>
        /// Property category
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtPropertyCategory PropertyCategory { get; set; } = UhtPropertyCategory.Member;

        /// <summary>
        /// Engine property flags
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public EPropertyFlags PropertyFlags { get; set; }

        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtPropertyCaps PropertyCaps { get; set; }

        [JsonConverter(typeof(JsonStringEnumConverter))]
        public EPropertyFlags DisallowPropertyFlags { get; set; } = EPropertyFlags.None;

        /// <summary>
        /// UHT specified property flags
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtPropertyExportFlags PropertyExportFlags { get; set; } = UhtPropertyExportFlags.Public;

        /// <summary>
        /// Reference type of the property
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtPropertyRefQualifier RefQualifier { get; set; } = UhtPropertyRefQualifier.None;

        /// <summary>
        /// Pointer type of the property
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtPointerType PointerType { get; set; } = UhtPointerType.None;

        /// <summary>
        /// Allocator to be used with containers
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
        public UhtPropertyAllocator Allocator { get; set; } = UhtPropertyAllocator.Default;

        /// <summary>
        /// Replication notify name
        /// </summary>
        public string? RepNotifyName { get; set; } = null;

        /// <summary>
        /// Fixed array size
        /// </summary>
        public string? ArrayDimensions { get; set; } = null;

        /// <summary>
        /// Property setter
        /// </summary>
        public string? Setter { get; set; } = null;

        /// <summary>
        /// Property getter
        /// </summary>
        public string? Getter { get; set; } = null;
        public bool IsBitfield { get; set; } = false;
    }
}
