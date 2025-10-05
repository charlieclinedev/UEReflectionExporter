// Copyright Epic Games, Inc. All Rights Reserved.

using System;
using System.Collections.Generic;
using System.IO;
using System.Security.Cryptography.X509Certificates;
using System.Text.Json.Serialization;
using EpicGames.Core;
using EpicGames.UHT.Utils;
using UnrealBuildBase;
using EpicGames.UHT.Types;

namespace EmbeddingsExporter.Types
{

	/// <summary>
	/// Represents a UHT module
	/// </summary>
	public class EmModule
	{
		public EmModule()
		{
			ShortName = string.Empty;
		}

		public EmModule(UhtModule uHTModule)
		{
			ShortName += uHTModule.ShortName;
            foreach (UhtPackage uhtPackage in uHTModule.Packages)
			{
				EmPackage emPackage = new EmPackage(uhtPackage);
				Packages.Add(emPackage);
            }
        }

		public List<EmPackage> Packages { get; } = new List<EmPackage>();

		/// <summary>
		/// Name of the module based on the script package name with out the "/Script/" prefix
		/// </summary>
		public string ShortName { get; set; }
	}
}
