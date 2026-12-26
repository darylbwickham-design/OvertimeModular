#include "IndustryDriveService.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"

bool UIndustryDriveService::IsCurrent(const FHold& Entry) const
{
    return Entry.Requester.IsValid()&&Entry.Equipment.IsValid()&&GetWorld()&&GetWorld()->GetTimeSeconds()<=Entry.Expiry;
}

void UIndustryDriveService::Expire()
{
    for (auto It=Holds.CreateIterator();It;++It)
        if (!IsCurrent(It.Value()))
        {
            if (Constructing==It.Key()) Constructing.Invalidate();
            It.RemoveCurrent();
        }
}

int32 UIndustryDriveService::FindFree(const TArray<FString>& Owners,int32 Capacity) const
{
    for (int32 I=0;I<Capacity;++I)
    {
        if (Owners.IsValidIndex(I)&&!Owners[I].IsEmpty()) continue;
        bool Reserved=false;
        for (const auto& Pair:Holds) if (Pair.Value.Index==I&&IsCurrent(Pair.Value)) { Reserved=true; break; }
        if (!Reserved) return I;
    }
    return INDEX_NONE;
}

bool UIndustryDriveService::Available(const TArray<FString>& Owners,int32 Capacity) const
{
    return FindFree(Owners,Capacity)!=INDEX_NONE;
}

FGuid UIndustryDriveService::Hold(const AActor* Requester,TSubclassOf<AActor> Equipment,const TArray<FString>& Owners,int32 Capacity)
{
    if (!IsInGameThread()||!IsValid(Requester)||!Requester->HasAuthority()||Requester->GetWorld()!=GetWorld()||!Equipment) return {};
    Expire();
    for (const auto& Pair:Holds)
        if (Pair.Value.Requester.Get()==Requester) return Pair.Value.Equipment.Get()==Equipment.Get()?Pair.Key:FGuid();
    const int32 Slot=FindFree(Owners,Capacity);
    if (Slot==INDEX_NONE) return {};
    const FGuid Token=FGuid::NewGuid();
    Holds.Add(Token,{Requester,Equipment.Get(),GetWorld()->GetTimeSeconds()+5.,Slot});
    return Token;
}

bool UIndustryDriveService::BeginConstruction(FGuid Token)
{
    Expire();
    if (Constructing.IsValid()||!Holds.Contains(Token)) return false;
    Constructing=Token;
    return true;
}

bool UIndustryDriveService::HasPendingConstruction(const AActor* Equipment) const
{
    const auto* Entry=Holds.Find(Constructing);
    return Entry&&IsCurrent(*Entry)&&IsValid(Equipment)&&Equipment->GetWorld()==GetWorld()&&
        Equipment->GetClass()==Entry->Equipment.Get();
}

int32 UIndustryDriveService::Commit(FGuid Token,AActor* Equipment,TArray<FString>& Owners,int32 Capacity,const FString& PersistentId)
{
    if (Token!=Constructing||!HasPendingConstruction(Equipment)||!Equipment->HasAuthority()||PersistentId.IsEmpty()) return INDEX_NONE;
    const int32 Slot=Holds.FindChecked(Token).Index;
    if (Slot<0||Slot>=Capacity||(Owners.IsValidIndex(Slot)&&!Owners[Slot].IsEmpty())||Owners.Contains(PersistentId)) return INDEX_NONE;
    if (Owners.Num()<Capacity) Owners.SetNum(Capacity);
    Owners[Slot]=PersistentId;
    Cancel(Token);
    return Slot;
}

void UIndustryDriveService::Cancel(FGuid Token)
{
    Holds.Remove(Token);
    if (Token==Constructing) Constructing.Invalidate();
}

int32 UIndustryDriveService::ClaimSavedOwner(TArray<FString>& Owners,int32 Capacity,const FString& PersistentId)
{
    if (!IsInGameThread()||PersistentId.IsEmpty()||!GetWorld()||GetWorld()->GetNetMode()==NM_Client) return INDEX_NONE;
    const int32 Existing=Owners.IndexOfByKey(PersistentId);
    if (Existing!=INDEX_NONE) return Existing;
    Expire();
    const int32 Slot=FindFree(Owners,Capacity);
    if (Slot==INDEX_NONE) return INDEX_NONE;
    if (Owners.Num()<Capacity) Owners.SetNum(Capacity);
    Owners[Slot]=PersistentId;
    return Slot;
}

FString UIndustryDriveService::BindSavedOwner(const AActor* Actor,FGuid& Identity,TArray<FString>& Owners,bool bAllowLegacy)
{
    if (!IsValid(Actor)||!Actor->HasAuthority()||!IsInGameThread()) return {};
    if (Identity.IsValid()) return Identity.ToString(EGuidFormats::Digits);
    const FString Alias=Actor->GetName();
    const int32 Existing=Owners.IndexOfByKey(Alias);
    if (Existing!=INDEX_NONE && (!bAllowLegacy ||
        Owners.FindLastByPredicate([&](const FString& Entry){return Entry==Alias;})!=Existing)) return {};
    Identity=FGuid::NewGuid();
    const FString Stable=Identity.ToString(EGuidFormats::Digits);
    if (Existing!=INDEX_NONE) Owners[Existing]=Stable;
    return Stable;
}

bool UIndustryDriveService::ReleaseSavedOwner(TArray<FString>& Owners,const FString& PersistentId)
{
    if (!IsInGameThread()||PersistentId.IsEmpty()||!GetWorld()||GetWorld()->GetNetMode()==NM_Client) return false;
    if (FString* Entry=Owners.FindByKey(PersistentId)) { Entry->Reset(); return true; }
    return false;
}

void UIndustryDriveService::Deinitialize()
{
    Holds.Reset();
    Constructing.Invalidate();
    Super::Deinitialize();
}
