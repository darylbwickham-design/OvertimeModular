#include "IndustryRecipeDefinitions.h"

namespace
{
#include "IndustryRecipeValues.inl"
}

TConstArrayView<FIndustryRecipeDefinition> GetIndustryRecipeDefinitions()
{
    static const TArray<FIndustryRecipeDefinition> Definitions=BuildRecipeDefinitions();
    return MakeArrayView(Definitions);
}

bool ResolveIndustryRecipe(const FIndustryRecipeDefinition& Definition, const FIndustryClassBindings& Bindings,
    FIndustryResolvedRecipe& Resolved, FString& Error)
{
    FIndustryResolvedRecipe Result{Definition.Id, Definition.Title, {}, {}, Definition.Seconds, {}};
    const auto ResolveItems = [&](const TArray<FIndustryIngredient>& Source, TArray<FItemAmount>& Destination)
    {
        Destination.Reserve(Source.Num());
        for (const auto& [Id, Amount] : Source)
        {
            auto* Item = Bindings.FindRef(Id);
            if (!Item || !Item->IsChildOf(UFGItemDescriptor::StaticClass()) || Amount <= 0)
            {
                Error = FString::Printf(TEXT("%s has an invalid or unresolved item %s"),
                    *Definition.Id.ToString(), *Id.ToString());
                return false;
            }
            Destination.Emplace(Item, Amount);
        }
        return true;
    };
    if (!Definition.Title || !*Definition.Title || Definition.Id.IsNone() || Definition.Outputs.IsEmpty() ||
        Definition.Producers.IsEmpty() || Definition.Seconds <= 0 || !FMath::IsFinite(Definition.Seconds))
    {
        Error = FString::Printf(TEXT("Invalid production definition %s"), *Definition.Id.ToString());
        return false;
    }
    if (!ResolveItems(Definition.Inputs, Result.Inputs) || !ResolveItems(Definition.Outputs, Result.Outputs)) return false;
    for (FName Id : Definition.Producers)
    {
        auto* Producer = Bindings.FindRef(Id);
        if (!Producer)
        {
            Error = FString::Printf(TEXT("%s has an unresolved producer %s"), *Definition.Id.ToString(), *Id.ToString());
            return false;
        }
        Result.Producers.Add(Producer);
    }
    Resolved = MoveTemp(Result);
    Error.Reset();
    return true;
}
