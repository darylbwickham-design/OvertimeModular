#include "IndustryProducerCompatibility.h"
#include "Engine/World.h"
#include "FGRecipe.h"
#include "Resources/FGItemDescriptor.h"

DEFINE_LOG_CATEGORY_STATIC(LogIndustryRecipeRoutes, Log, All);

namespace
{
    TArray<TSoftClassPtr<UObject>>* Producers(UFGRecipe& Definition)
    {
        const auto* Field = FindFProperty<FArrayProperty>(UFGRecipe::StaticClass(), TEXT("mProducedIn"));
        return Field && CastField<FSoftClassProperty>(Field->Inner)
            ? Field->ContainerPtrToValuePtr<TArray<TSoftClassPtr<UObject>>>(&Definition) : nullptr;
    }

    bool FitsSolidItems(const TArray<FItemAmount>& Items, int32 Available)
    {
        TMap<TSubclassOf<UFGItemDescriptor>, int64> Quantities;
        for (const auto& Item : Items)
        {
            if (!Item.ItemClass || Item.Amount <= 0 || UFGItemDescriptor::GetForm(Item.ItemClass) != EResourceForm::RF_SOLID)
                return false;
            Quantities.FindOrAdd(Item.ItemClass) += Item.Amount;
        }
        int64 Needed = 0;
        for (const auto& Item : Quantities)
        {
            const int32 PerStack = UFGItemDescriptor::GetStackSize(Item.Key);
            if (PerStack <= 0) return false;
            Needed += (Item.Value + PerStack - 1) / PerStack;
        }
        return Needed <= Available;
    }
}

bool UIndustryProducerCompatibility::Start(UModContentRegistry* Registry, FName Provider,
                                           const TArray<FIndustryProducerRule>& Rules, FText& Failure)
{
    Failure = FText::GetEmpty();
    if (ActiveRegistry || !IsValid(Registry) || !Registry->GetWorld() ||
        Registry->GetWorld()->GetNetMode() == NM_Client || Provider.IsNone())
    {
        Failure = NSLOCTEXT("FactoryIndustry", "InvalidCompatibilityOwner", "An inactive binding and an authoritative provider are required.");
        return false;
    }
    TMap<TSubclassOf<AFGBuildableManufacturer>, FIndustryProducerRule> Validated;
    for (const auto& Rule : Rules)
    {
        if (!Rule.Retired || !Rule.Substitute || Rule.Retired == Rule.Substitute ||
            Rule.Substitute->HasAnyClassFlags(CLASS_Abstract) || Rule.InputSlots < 1 || Rule.OutputSlots < 1 ||
            Validated.Contains(Rule.Retired))
        {
            Failure = NSLOCTEXT("FactoryIndustry", "InvalidCompatibilityRule", "Invalid or duplicate producer compatibility rule.");
            return false;
        }
        Validated.Add(Rule.Retired, Rule);
    }
    for (const auto& Pair : Validated)
        if (Validated.Contains(Pair.Value.Substitute))
        {
            Failure = NSLOCTEXT("FactoryIndustry", "RetiredSubstitute", "A substitute cannot itself be retired.");
            return false;
        }
    Routes = MoveTemp(Validated);
    ActiveRegistry = Registry;
    PolicyProvider = Provider;
    Registry->OnRecipeRegistered.AddUniqueDynamic(this, &UIndustryProducerCompatibility::OnRecipeRegistered);
    for (const auto& Recipe : Registry->GetRegisteredRecipes()) OnRecipeRegistered(Recipe);
    return true;
}

void UIndustryProducerCompatibility::OnRecipeRegistered(FGameObjectRegistration Registration)
{
    const FName Owner = Registration.OwnedByModReference;
    auto* Class = Cast<UClass>(Registration.RegisteredObject.Get());
    if (!Class || !Class->IsChildOf<UFGRecipe>() || Owner.IsNone() || Owner == PolicyProvider ||
        Owner == TEXT("FactoryGame") || Owner == TEXT("SML") || Owner == TEXT("FactoryParts") ||
        Owner == TEXT("FactoryOutpost") || Owner == TEXT("FactoryIndustry") ||
        Owner == TEXT("FactoryAnomalies") || Owner == TEXT("FactorySounds") || Added.Contains(Class))
        return;
    const FIndustryProducerRule* Selected = nullptr;
    for (const auto& Producer : UFGRecipe::GetProducedIn(Class))
    {
        const auto* Rule = Routes.Find(Producer.Get());
        if (!Rule) return; // At least one of the original producers remains.
        if (Selected && Selected->Substitute != Rule->Substitute)
        {
            OnRecipeRouteMissing.Broadcast(Class,
                NSLOCTEXT("FactoryIndustry", "AmbiguousRecipeRoute", "The retired producers have different substitutes."));
            return;
        }
        Selected = Rule;
    }
    if (!Selected) return;
    auto* Definition = Class->GetDefaultObject<UFGRecipe>();
    auto* Current = Producers(*Definition);
    if (Selected->OptOut.Contains(Class) || !FMath::IsFinite(Definition->GetManufacturingDuration()) ||
        Definition->GetManufacturingDuration() <= 0.f || !Current ||
        !FitsSolidItems(Definition->GetIngredients(), Selected->InputSlots) ||
        !FitsSolidItems(Definition->GetProducts(), Selected->OutputSlots))
    {
        UE_LOG(LogIndustryRecipeRoutes, Warning, TEXT("No compatible replacement producer for %s from %s"),
            *Class->GetPathName(), *Owner.ToString());
        OnRecipeRouteMissing.Broadcast(Class,
            NSLOCTEXT("FactoryIndustry", "IncompatibleRecipe", "Keep the original producer available for this recipe."));
        return;
    }
    const TSoftClassPtr<UObject> Substitute(Selected->Substitute.Get());
    if (!Current->Contains(Substitute))
    {
        Current->Add(Substitute);
        Added.Add(Class, Substitute);
    }
}

void UIndustryProducerCompatibility::Stop()
{
    if (IsValid(ActiveRegistry))
        ActiveRegistry->OnRecipeRegistered.RemoveDynamic(this, &UIndustryProducerCompatibility::OnRecipeRegistered);
    for (const auto& Pair : Added)
        if (Pair.Key)
            if (auto* Current = Producers(*Pair.Key->GetDefaultObject<UFGRecipe>()))
                Current->RemoveSingle(Pair.Value);
    Added.Reset();
    Routes.Reset();
    ActiveRegistry = nullptr;
    PolicyProvider = NAME_None;
}
