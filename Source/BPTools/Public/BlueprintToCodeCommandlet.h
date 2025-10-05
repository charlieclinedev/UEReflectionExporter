// BlueprintToCodeCommandlet.h
#pragma once

#include "CoreMinimal.h"
#include "Commandlets/Commandlet.h"
#include "Engine/Engine.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "BlueprintToCodeCommandlet.generated.h"

UCLASS()
class BPGraphTOOLS_API UBlueprintToCodeCommandlet : public UCommandlet
{
    GENERATED_BODY()

public:
    UBlueprintToCodeCommandlet();
    virtual int32 Main(const FString& Params) override;

private:
    void IterateAssetsWhenReady();
    void ConvertAllBlueprints();
};