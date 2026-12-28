#pragma once
#include "Commandlets/Commandlet.h"
#include "CampaignOutpostCommandlet.generated.h"
UCLASS()
class UCampaignOutpostCommandlet : public UCommandlet
{
 GENERATED_BODY()
public:
 virtual int32 Main(const FString& Params) override;
};
