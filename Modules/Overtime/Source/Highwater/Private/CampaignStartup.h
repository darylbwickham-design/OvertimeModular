#pragma once
#include "FactoryWorldPlan.h"
#include "Misc/CommandLine.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/Parse.h"

inline bool HWCampaignEnabled()
{
    return UFactoryWorldPlan::StartupSelection() == TEXT("Highwater");
}

inline bool HWKeepConstructor()
{
    if (FParse::Param(FCommandLine::Get(), TEXT("HighwaterKeepConstructor"))) return true;
    if (FParse::Param(FCommandLine::Get(), TEXT("HighwaterReplaceConstructor"))) return false;
    bool Keep = false;
    if (GConfig) GConfig->GetBool(TEXT("Highwater.Startup"), TEXT("KeepConstructor"), Keep, GGameIni);
    return Keep;
}
