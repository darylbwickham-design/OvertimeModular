#include "CampaignGuide.h"

#include "FGGamePhase.h"
#include "FGSchematic.h"
#include "OutpostLayoutLibrary.h"
#include "Resources/FGItemDescriptor.h"
#include "Works.h"

int32 HWGuideLength();

const FName FHighwaterGuide::Track(TEXT("Highwater.Guide"));
const FName FHighwaterGuide::Complete(TEXT("Highwater.Guide.complete"));

bool FHighwaterGuide::Resolve(const FFactoryResolvedPlan& Plan, FString& Error)
{
    FHighwaterGuide Draft;
    Draft.LegacyEnd = HWGuideLength();
    TMap<FName, int32> Legacy;
    for (int32 Position = 0; Position < Draft.LegacyEnd; ++Position)
        Legacy.Add(AHWLogbook::GuideId(Position), Position);
    const auto Course = Plan.Track(Track);
    TSet<UClass*> Trials;
    TSet<FName> OrderIds;
    int32 NextNative = 1;
    int32 PhaseSlot = 0;
    int32 NextLegacy = 0;
    float LastTrialOffset = 0.f;
    const auto Reject = [&Error](FName Id, const TCHAR* Reason)
    {
        Error = Id.ToString() + TEXT(" — ") + Reason;
        return false;
    };
    if (Course.IsEmpty() || !Course.Last()->bEndsTrack)
        return Reject(Track, TEXT("a resolved ending is required."));
    for (const auto* Definition : Course)
    {
        auto& Row = Draft.Rows.AddDefaulted_GetRef();
        Row.Id = Definition->Id;
        Row.Order = Definition->Order;
        Row.Title = Definition->Title;
        Row.Action = Definition->Shipment;
        Row.NativePhase = Definition->NativePhase;
        Row.bEndsTrack = Definition->bEndsTrack;
        Draft.Index.Add(Row.Id, Draft.Rows.Num() - 1);
        Row.LegacyPosition = NextLegacy;
        if (const int32* Position = Legacy.Find(Row.Id))
        {
            if (*Position != NextLegacy)
                return Reject(Row.Id, TEXT("the original actionable guide rows must keep their prerequisite order."));
            ++NextLegacy;
        }
        else if (Row.Action != EFactoryShipmentAction::Order || NextLegacy < 3)
            return Reject(Row.Id, TEXT("an added guide row must be a custom shipment after commissioning."));

        if (Row.Action == EFactoryShipmentAction::None)
        {
            Row.Gate.Reset(Definition->Schematic.LoadSynchronous());
            if (!Row.Gate.IsValid() || Row.bEndsTrack)
                return Reject(Row.Id, TEXT("a schematic gate with a loadable class is required."));
            continue;
        }

        for (int32 Motion = 1; Motion <= UOutpostLayoutLibrary::GetMotionStageCount(); ++Motion)
            if (Definition->Movement == FName(*FString::Printf(TEXT("FactoryOutpost.Rift.Motion.%d"), Motion)))
                Row.Motion = Motion;
        if (!Row.Motion) return Reject(Row.Id, TEXT("the shipment requests an unavailable Rift motion."));
        if (!Row.Order.IsNone())
        {
            if (OrderIds.Contains(Row.Order)) return Reject(Row.Id, TEXT("the shipment order ID is already in use."));
            OrderIds.Add(Row.Order);
        }
        if (Row.Action == EFactoryShipmentAction::NativePhase)
        {
            // The five native Project Assembly milestones have immutable engine identities.
            if (Row.NativePhase != NextNative || Row.NativePhase > 5 ||
                Row.bEndsTrack != (Row.NativePhase == 5))
                return Reject(Row.Id, TEXT("the native Project Assembly phase or ending is incorrect."));
            ++NextNative;
            LastTrialOffset = 0.f;
            Row.PhaseSlot = PhaseSlot++;
            continue;
        }
        if (Row.bEndsTrack) return Reject(Row.Id, TEXT("only the final native phase may end Highwater."));
        if (Row.Action == EFactoryShipmentAction::TrialPhase)
        {
            Row.Trial.Reset(Definition->TrialPhaseClass.LoadSynchronous());
            Row.PhaseAfter = Definition->TrialAfterNative;
            Row.PhaseOffset = Definition->TrialPriorityOffset;
            if (!Row.Trial.IsValid() || Trials.Contains(Row.Trial.Get()) || Row.PhaseAfter != NextNative - 1 ||
                Row.PhaseAfter <= 0 || Row.PhaseAfter >= 5 ||
                !FMath::IsFinite(Row.PhaseOffset) || Row.PhaseOffset <= LastTrialOffset || Row.PhaseOffset >= 1.f)
                return Reject(Row.Id, TEXT("the trial phase class, anchor or priority is invalid."));
            Trials.Add(Row.Trial.Get());
            LastTrialOffset = Row.PhaseOffset;
            Row.PhaseSlot = PhaseSlot++;
        }
        if (Definition->ShipmentCost.IsEmpty() || Definition->ShipmentCost.Num() > 64)
            return Reject(Row.Id, TEXT("a shipment bill must contain between one and 64 distinct items."));
        TSet<UClass*> Seen;
        for (const auto& Entry : Definition->ShipmentCost)
        {
            auto* Item = Entry.Item.LoadSynchronous();
            if (!Item || Entry.Amount <= 0 || Seen.Contains(Item))
                return Reject(Row.Id, TEXT("the shipment bill contains an unknown, invalid or repeated item."));
            Seen.Add(Item);
            Draft.Items.Emplace(Item);
            Row.Cost.Emplace(Item, Entry.Amount);
        }
    }
    if (NextLegacy != Draft.LegacyEnd || NextNative != 6)
        return Reject(Track, TEXT("a required legacy row or native phase is missing."));
    *this = MoveTemp(Draft);
    return true;
}

const FHighwaterGuideRow* FHighwaterGuide::Find(FName Id) const
{
    const int32* Position = Index.Find(Id);
    return Position ? &Rows[*Position] : nullptr;
}

FName FHighwaterGuide::Next(FName Id) const
{
    const int32* Position = Index.Find(Id);
    if (!Position) return NAME_None;
    return Rows.IsValidIndex(*Position + 1) ? Rows[*Position + 1].Id : Complete;
}

bool FHighwaterGuide::Prefix(FName Id, TSet<FName>& Completed) const
{
    if (Id != Complete && !Index.Contains(Id)) return false;
    TSet<FName> Prefix;
    for (const auto& Row : Rows)
    {
        if (Row.Id == Id) break;
        Prefix.Add(Row.Id);
    }
    Completed = MoveTemp(Prefix);
    return true;
}

int32 FHighwaterGuide::LegacyPosition(FName Id) const
{
    if (Id == Complete) return LegacyEnd;
    const auto* Row = Find(Id);
    return Row ? Row->LegacyPosition : INDEX_NONE;
}
