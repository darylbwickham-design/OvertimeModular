#pragma once
#include "IndustryStockyard.h"
#include "Civil.generated.h"

namespace HWCivil { void Start(UWorld* World); }

// Preserve the class path written by the original campaign.
UCLASS()
class AHWStockyard final : public AIndustryStockyard
{
 GENERATED_BODY()
public:
 static AHWStockyard* Get(UWorld* World);
protected:
 FText Banner(bool bRope) const override;
};
