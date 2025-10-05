# UEReflectionExporter (BPGraphTools)

An Unreal Engine 5 editor plugin that:

- Exports C++ and Blueprint reflection metadata to JSON
- Converts Blueprints to a readable pseudo-code representation
- Exposes a Blueprint editor utility function to convert a specific Blueprint to code

The plugin ships with two commandlets and a small editor function library.

## Features

- **Reflection export to JSON**: Iterates native classes and Blueprints in your project and writes a consolidated JSON file with classes, properties (with metadata), and functions (with parameters).
- **Blueprint to code**: Walks Blueprint graphs and emits a text representation per Blueprint.
- **Editor callable function**: `UBPGraphEditorFunctionLibrary::ConvertBlueprintToCode` callable from Blueprints to convert a single asset.
- **Verbose logging**: Toggle category `LogBPGraphTools` for detailed tracing.

## Requirements

- Unreal Engine 5 (tested with UE5 editor commandlets)
- Editor build (module type: `Editor`)

## Installation

1. Copy this repository into your project's `Plugins` folder as `Plugins/BPTools` (or any name).
2. Open the project in Unreal Editor and enable the plugin if prompted (Friendly Name: `BPGraphTools`).
3. Build the project (the module depends on editor-only modules like `UnrealEd`, `BlueprintGraph`, `KismetCompiler`, `AssetRegistry`, `Json`, etc.).

## Usage

### 1) Reflection Export Commandlet

Generates a JSON file aggregating reflection from native classes and Blueprints.

**Output**: `Saved/reflection-data.json`

Run from a terminal (PowerShell on Windows):

```bash
"<UE_5.X>\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "<PathToProject>\YourProject.uproject" -run=ReflectionExport -unattended -nop4 -nosplash -LogCmds="LogBPGraphTools Verbose"
```

Notes:
- The commandlet waits for the Asset Registry to finish loading before exporting.
- Native classes are iterated with `TObjectIterator<UClass>`; abstract/deprecated classes are skipped.
- For each class/Blueprint the JSON includes: `ClassName`, `ClassPath`, `SuperClass`, `Properties` (with size, offset, and metadata), and `Functions` (with flags and parameters).

### 2) Blueprint To Code Commandlet

Converts Blueprints under a specific content path to a text representation.

**Default scan path**: `/Game/TestBpToCode`

**Output**: One file per Blueprint at `Saved/BpCode/<AssetName>.txt`

Run:

```bash
"<UE_5.X>\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "<PathToProject>\YourProject.uproject" -run=BlueprintToCode -unattended -nop4 -nosplash -LogCmds="LogBPGraphTools Verbose"
```

To change the scanned content path, update the filter in `UBlueprintToCodeCommandlet::ConvertAllBlueprints`:

```c++
Filter.PackagePaths.Add(TEXT("/Game/TestBpToCode"));
```

### 3) Blueprint Editor Function Library

You can also convert a single Blueprint to code from within the editor using the provided function library.

- Function: `UBPGraphEditorFunctionLibrary::ConvertBlueprintToCode(UBlueprint* InBlueprint)`
- Node Category: `BPGraph Editor`
- Effect: Writes the same per-asset output to `Saved/BpCode/<AssetName>.txt`

Tip: Enable verbose logging while testing:

```text
-LogCmds="LogBPGraphTools Verbose"
```

## Outputs

- `Saved/reflection-data.json`: Combined reflection data for native C++ classes and Blueprints.
- `Saved/BpCode/<AssetName>.txt`: Pseudo-code representation per Blueprint processed.

## Configuration

- Logging category: `LogBPGraphTools`
- Reflection export location: `Saved/reflection-data.json` (changeable in `UReflectionExportCommandlet::ExportAllReflection`).
- Blueprint-to-code path filter: `Filter.PackagePaths.Add(TEXT("/Game/TestBpToCode"))` inside `UBlueprintToCodeCommandlet`.

## Building From Source

The module `BPGraphTools` is `Editor`-only. It depends on typical editor subsystems and JSON utilities. The included `BPGraphTools.Build.cs` lists dependencies such as `UnrealEd`, `BlueprintGraph`, `KismetCompiler`, `Json`, `JsonUtilities`, and `AssetRegistry`.

## License

See `LICENSE` in this repository.

