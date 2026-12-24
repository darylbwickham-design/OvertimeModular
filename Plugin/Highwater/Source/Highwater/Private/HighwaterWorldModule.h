#pragma once

#include "Module/GameWorldModule.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "HighwaterWorldModule.generated.h"

UCLASS()
class UHighwaterWorldModule : public UGameWorldModule
{
    GENERATED_BODY()

public:
    UHighwaterWorldModule() { bRootModule=true; }
    void DispatchLifecycleEvent(ELifecyclePhase Phase) override;
};

UCLASS()
class UHighwaterDefinitionAudit : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="Highwater|Development")
    static FString CaptureEffectiveDefinitions(const TArray<FString>& Paths);
    UFUNCTION(BlueprintCallable, Category="Highwater|Development")
    static FString VerifyLegacyReplay();
    UFUNCTION(BlueprintCallable, Category="Highwater|Development")
    static FString VerifyResolvedShipment();
};
