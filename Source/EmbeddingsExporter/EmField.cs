// Copyright Epic Games, Inc. All Rights Reserved.

using System.Text;
using EpicGames.UHT.Types;
using EpicGames.UHT.Utils;

namespace EmbeddingsExporter.Types
{

	/// <summary>
	/// Represents a UField
	/// </summary>
	public abstract class EmField : EmObject
	{
		public EmField(UhtField fieldType) : base(fieldType)
		{
			VerseModule = fieldType.VerseModule;
            VerseName = fieldType.VerseName;
        }
        public override string EngineClassName => "Field";

        /// <summary>
        /// Name of the module containing the type
        /// </summary>
        public string? VerseModule { get; set; } = null;

		/// <summary>
		/// Cased name of the verse field
		/// </summary>
		public string? VerseName { get; set; } = null;

		/// <summary>
		/// Returns true if field is a verse element
		/// </summary>
		public bool IsVerseField => VerseName != null;
	}
}
