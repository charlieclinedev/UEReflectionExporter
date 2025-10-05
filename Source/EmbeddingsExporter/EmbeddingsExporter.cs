using EpicGames.Core;
using EpicGames.UHT.Tables;
using EpicGames.UHT.Types;
using EpicGames.UHT.Utils;
using System;
using System.Collections.Generic;
using System.IO;
using System.Text.Json;
using System.Text.Json.Serialization;
using System.Threading.Tasks;
using static System.Runtime.InteropServices.JavaScript.JSType;
using EmbeddingsExporter.Types;

namespace EmbeddingsExporter
{
    [UnrealHeaderTool]
    class EmbeddingsExporter
    {
        [UhtExporter(Name = "Embeddings", ModuleName = "BPGraphTools", 
                    Options = UhtExporterOptions.Default,
                    Description = "Exports comprehensive metadata for embeddings generation")]

		public static void RunExport(IUhtExportFactory factory)
		{
			new EmbeddingsExporter(factory).Export();
		}

		public readonly IUhtExportFactory Factory;
		public UhtSession Session => Factory.Session;

		private EmbeddingsExporter(IUhtExportFactory factory)
		{
			this.Factory = factory;
        }
        private static string GetFullName(UhtType type)
        {
            var parts = new List<string>();
            var current = type;

            while (current != null)
            {
                parts.Add(current.EngineName);
                current = current.Outer;
            }

            parts.Reverse();
            return string.Join("::", parts);
        }

        private void Export()
        {
            if (Session == null)
            {
                Console.WriteLine("Session is null");
                return;
            }
            if (Factory == null)
            {
                Console.WriteLine("Factory is null");
                return;
            }
            if (Session.ProjectDirectory == null)
            {
                Console.WriteLine("ProjectDirectory is null");
                return;
            }

            Session.LogInfo("EmbeddingsExporter: Starting metadata extraction...");
            List<Task?> generatedPackages = new(Session.PackageTypeCount);
            foreach (UhtModule Module in Session.Modules)
            {
                generatedPackages.Add(Factory.CreateTask(
                    (IUhtExportFactory factory) =>
                    {
                        EmModule emModule = new EmModule(Module);
                        var OutputPath = Path.Combine(Session.ProjectDirectory, "Saved", "CompileData", Module.ShortName + "metadata.json");
                        JsonSerializerOptions options = new() { WriteIndented = true, DefaultIgnoreCondition = JsonIgnoreCondition.WhenWritingNull };
                        Factory.CommitOutput(OutputPath, JsonSerializer.Serialize(emModule, options));
                    }));
            }

            // Wait for all the packages to complete
            List<Task> packageTasks = new(Session.PackageTypeCount);
            foreach (Task? output in generatedPackages)
            {
                if (output != null)
                {
                    packageTasks.Add(output);
                }
            }
            Task.WaitAll(packageTasks.ToArray());
        }
    }
}