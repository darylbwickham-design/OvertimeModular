#pragma once

#include "IndustryMachinery.h"

inline FString HWArtPath(const FString& Object)
{
 FString Owned=IndustryArtPath(Object);
 return Owned.IsEmpty() ? FString::Printf(TEXT("/Highwater/Works/%s.%s"),*Object,*Object) : MoveTemp(Owned);
}
