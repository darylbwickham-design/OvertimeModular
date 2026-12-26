#pragma once

#include "FGRecipe.h"
#include "FGSchematic.h"
#include "Module/GameWorldModule.h"
#include "Module/GameInstanceModule.h"
#include "Command/ChatCommandInstance.h"
#include "Resources/FGBuildingDescriptor.h"
#include "IndustryCatalogue.generated.h"

struct FIndustryResolvedRecipe;

UCLASS(Blueprintable, Abstract)
class FACTORYINDUSTRY_API UIndustryProductionRecipe : public UFGRecipe
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category = "Factory Industry|Recipes")
    bool Define(FName StableId, const FText& Name, const TArray<FItemAmount>& Inputs,
        const TArray<FItemAmount>& Outputs, float Seconds, const TArray<TSubclassOf<UObject>>& Producers);
    bool BindResolved(const FIndustryResolvedRecipe& Definition, float ManualMultiplier = 1.f);

    UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Factory Industry")
    FName DefinitionId;
};

UCLASS(Abstract)
class UIndustryWorkshopDescriptor : public UFGBuildingDescriptor
{
    GENERATED_BODY()
public:
    void Bind(TSubclassOf<AFGBuildable> Building, class UTexture2D* Icon);
};

UCLASS()
class UIndustryCrusherDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryCrucibleDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryPressDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryBuildCrusher : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryBuildCrucible : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryBuildPress : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryCrushIron : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryFireIron : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryPressIron : public UIndustryProductionRecipe { GENERATED_BODY() };

UCLASS()
class UIndustryCrushedIron : public UFGItemDescriptor
{
    GENERATED_BODY()
public:
    void Bind(TSubclassOf<UFGItemDescriptor> Ore, class UTexture2D* Icon, class UStaticMesh* Mesh);
};

UCLASS()
class UIndustryWorkshopMilestone : public UFGSchematic
{
    GENERATED_BODY()
public:
    virtual FPrimaryAssetId GetPrimaryAssetId() const override;
    bool Bind(const TArray<FItemAmount>& Cost, const TArray<TSubclassOf<UFGRecipe>>& Recipes, class UTexture2D* Icon);
    void Describe(const FText& Name,const FText& Description,int32 Tier);
};

UCLASS()
class UIndustryWorldModule : public UGameWorldModule
{
    GENERATED_BODY()
public:
    UIndustryWorldModule();
    virtual void DispatchLifecycleEvent(ELifecyclePhase Phase) override;
};

UCLASS()
class UIndustryGameInstanceModule : public UGameInstanceModule
{
    GENERATED_BODY()
public:
    UIndustryGameInstanceModule() { bRootModule = true; }
    void DispatchLifecycleEvent(ELifecyclePhase Phase) override;
};

UCLASS()
class AIndustrySettingsCommand : public AChatCommandInstance
{
    GENERATED_BODY()
public:
    AIndustrySettingsCommand();
    EExecutionStatus ExecuteCommand_Implementation(UCommandSender* Sender, const TArray<FString>& Arguments,
        const FString& Label) override;
};
