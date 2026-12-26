#pragma once

#include "FactoryWorldPlan.h"
#include "ItemAmount.h"
#include "UObject/StrongObjectPtr.h"

class UFGGamePhase;
class UFGSchematic;

struct FHighwaterGuideRow
{
    FName Id;
    FName Order;
    FText Title;
    EFactoryShipmentAction Action = EFactoryShipmentAction::None;
    TStrongObjectPtr<UClass> Gate;
    TStrongObjectPtr<UClass> Trial;
    TArray<FItemAmount> Cost;
    int32 NativePhase = 0;
    int32 PhaseAfter = 0;
    float PhaseOffset = 0.f;
    int32 PhaseSlot = INDEX_NONE;
    int32 LegacyPosition = INDEX_NONE;
    int32 Motion = 0;
    bool bEndsTrack = false;
};

// The old integer remains a projection for old equipment gates and authoring
// data. Payments, ordering and completion use the stable resolved row IDs.
struct FHighwaterGuide
{
    static const FName Track;
    static const FName Complete;

    bool Resolve(const FFactoryResolvedPlan& Plan, FString& Error);
    const FHighwaterGuideRow* Find(FName Id) const;
    FName Next(FName Id) const;
    bool Prefix(FName Id, TSet<FName>& Completed) const;
    int32 LegacyPosition(FName Id) const;
    TArray<FHighwaterGuideRow> Rows;

private:
    TMap<FName, int32> Index;
    TArray<TStrongObjectPtr<UClass>> Items;
    int32 LegacyEnd = 0;
};

FFactoryProvider HWMakeCampaignProvider(FName Plugin);
