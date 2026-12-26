#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "IndustryDriveService.generated.h"

// Capacity is supplied by the selected provider. An absent policy imposes no cap.
// Owners is the caller's saved slot ledger. Transient holds never enter a save.
UCLASS()
class FACTORYINDUSTRY_API UIndustryDriveService : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    FGuid Hold(const AActor* Requester,TSubclassOf<AActor> Equipment,const TArray<FString>& Owners,int32 Capacity);
    bool BeginConstruction(FGuid Token);
    bool HasPendingConstruction(const AActor* Equipment) const;
    int32 Commit(FGuid Token,AActor* Equipment,TArray<FString>& Owners,int32 Capacity,const FString& PersistentId);
    void Cancel(FGuid Token);
    bool Available(const TArray<FString>& Owners,int32 Capacity) const;
    int32 ClaimSavedOwner(TArray<FString>& Owners,int32 Capacity,const FString& PersistentId);
    static FString BindSavedOwner(const AActor* Actor,FGuid& Identity,TArray<FString>& Owners,bool bAllowLegacy);
    bool ReleaseSavedOwner(TArray<FString>& Owners,const FString& PersistentId);
    virtual void Deinitialize() override;

private:
    struct FHold
    {
        TWeakObjectPtr<const AActor> Requester;
        TWeakObjectPtr<UClass> Equipment;
        double Expiry=0.;
        int32 Index=INDEX_NONE;
    };
    TMap<FGuid,FHold> Holds;
    FGuid Constructing;
    bool IsCurrent(const FHold& Entry) const;
    int32 FindFree(const TArray<FString>& Owners,int32 Capacity) const;
    void Expire();
};
