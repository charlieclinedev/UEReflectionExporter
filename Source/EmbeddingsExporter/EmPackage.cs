// Copyright Epic Games, Inc. All Rights Reserved.

using EpicGames.Core;
using EpicGames.UHT.Tables;
using EpicGames.UHT.Types;
using System;
using System.Collections.Generic;
using System.Text.Json.Serialization;

namespace EmbeddingsExporter.Types
{

	/// <summary>
	/// Represents a UPackage in the engine
	/// </summary>
	public class EmPackage : EmObject
	{
		public EmPackage(UhtPackage uhtPackage) : base(uhtPackage)
		{
			SourceName = uhtPackage.SourceName;

			// children
			foreach (UhtType type in uhtPackage.Children)
			{
                if (type is UhtClass classType)
                {
                    EmClass emClass = new EmClass(classType);
                    Classes.Add(emClass);
                }
                else if (type is UhtScriptStruct structType)
                {
                    EmScriptStruct emStruct = new EmScriptStruct(structType);
                    Structs.Add(emStruct);
                }
                else if (type is UhtEnum enumType)
                {
                    EmEnum emEnum = new EmEnum(enumType);
                    Enums.Add(emEnum);
                }
                else if (type is UhtFunction functionType)
                {
                    EmFunction emFunction = new EmFunction(functionType);
                    Functions.Add(emFunction);
                }
            }
        }

        public override string EngineClassName => "Package";
        public List<EmClass> Classes { get; } = new List<EmClass>();
        public List<EmStruct> Structs { get; } = new List<EmStruct>();
        public List<EmEnum> Enums { get; } = new List<EmEnum>();
        public List<EmFunction> Functions { get; } = new List<EmFunction>();

        /// <summary>
        /// Engine package flags
        /// </summary>
        [JsonConverter(typeof(JsonStringEnumConverter))]
		public EPackageFlags PackageFlags { get; set; } = EPackageFlags.None;
	}
}
