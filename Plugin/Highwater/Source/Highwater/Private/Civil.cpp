#include "Civil.h"

void HWCivil::Start(UWorld* World)
{
 AIndustryStockyard::Start(World,AHWStockyard::StaticClass());
}

AHWStockyard* AHWStockyard::Get(UWorld* World)
{
 return Cast<AHWStockyard>(Find(World,StaticClass(),true));
}

FText AHWStockyard::Banner(bool bRope) const
{
 return FText::FromString(bRope?TEXT("HW    ROPEWAY                                         CTRL + J"):
  TEXT("HW    SITE SUPPLY                                          F6"));
}
