#pragma once
#include "IndustryResourceMachines.h"
#include "RopeBase.generated.h"

namespace HWRope
{
 void Poll(APlayerController* PC);
 bool LinkedNear(UWorld* World,const FVector& At,double RadiusCm);
}

UCLASS(Abstract)
class AHWRopeBase : public AIndustryRopeMachine
{
 GENERATED_BODY()
protected:
 bool RecipesMatch(UClass* First,UClass* Second) const override;
};
