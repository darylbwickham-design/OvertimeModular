#pragma once

#include "CoreMinimal.h"
#include "Buildables/FGBuildableManufacturer.h"
#include "Registry/ModContentRegistry.h"
#include "IndustryProducerCompatibility.generated.h"

USTRUCT(BlueprintType)
struct FACTORYINDUSTRY_API FIndustryProducerRule
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<AFGBuildableManufacturer> Retired;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSubclassOf<AFGBuildableManufacturer> Substitute;

    // These limits describe the substitute's validated solid inventory and fittings.
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 InputSlots = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 OutputSlots = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSet<TSubclassOf<UFGRecipe>> OptOut;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FIndustryRecipeRouteMissing,
    TSubclassOf<UFGRecipe>, Recipe, const FText&, Reason);

// Owned by the selected provider. A standalone Industry world never creates this binding.
UCLASS(BlueprintType)
class FACTORYINDUSTRY_API UIndustryProducerCompatibility : public UObject
{
    GENERATED_BODY()

public:
    // The provider verifies placement, power and gate reachability in the selected plan first.
    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Factory Industry|Compatibility")
    bool Start(UModContentRegistry* Registry, FName Provider, const TArray<FIndustryProducerRule>& Rules, FText& Failure);

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Factory Industry|Compatibility")
    void Stop();

    UPROPERTY(BlueprintAssignable)
    FIndustryRecipeRouteMissing OnRecipeRouteMissing;

private:
    UFUNCTION()
    void OnRecipeRegistered(FGameObjectRegistration Registration);

    UPROPERTY(Transient)
    TObjectPtr<UModContentRegistry> ActiveRegistry;

    UPROPERTY(Transient)
    TMap<TSubclassOf<AFGBuildableManufacturer>, FIndustryProducerRule> Routes;

    UPROPERTY(Transient)
    TMap<TSubclassOf<UFGRecipe>, TSoftClassPtr<UObject>> Added;

    FName PolicyProvider;
};
