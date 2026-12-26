#pragma once

#include "FGRecipe.h"

struct FACTORYINDUSTRY_API FIndustryIngredient
{
    FName Item;
    int32 Amount;
};

struct FACTORYINDUSTRY_API FIndustryRecipeDefinition
{
    FName Id;
    const TCHAR* Title;
    TArray<FIndustryIngredient> Inputs;
    TArray<FIndustryIngredient> Outputs;
    float Seconds;
    TArray<FName> Producers;
};

struct FACTORYINDUSTRY_API FIndustryResolvedRecipe
{
    FName Id;
    const TCHAR* Title;
    TArray<FItemAmount> Inputs;
    TArray<FItemAmount> Outputs;
    float Seconds;
    TArray<TSubclassOf<UObject>> Producers;
};

using FIndustryClassBindings = TMap<FName, UClass*>;

FACTORYINDUSTRY_API TConstArrayView<FIndustryRecipeDefinition> GetIndustryRecipeDefinitions();
FACTORYINDUSTRY_API bool ResolveIndustryRecipe(const FIndustryRecipeDefinition& Definition,
    const FIndustryClassBindings& Bindings, FIndustryResolvedRecipe& Resolved, FString& Error);
