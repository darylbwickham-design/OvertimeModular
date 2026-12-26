#include "SteamBase.h"
#include "WorksCatalog.h"

TSubclassOf<UFGRecipe> AHWSteamBase::SteamExpansionRecipe() const
{
 return UHWMakeExpandSteam::StaticClass();
}
