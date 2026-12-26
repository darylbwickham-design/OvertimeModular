#pragma once
#include "IndustryResourceMachines.h"
#include "SteamBase.generated.h"

UCLASS(Abstract)
class AHWSteamBase : public AIndustrySteamMachine
{
 GENERATED_BODY()
protected:
 TSubclassOf<UFGRecipe> SteamExpansionRecipe() const override;
};
