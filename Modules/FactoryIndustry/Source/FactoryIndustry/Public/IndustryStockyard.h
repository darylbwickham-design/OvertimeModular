#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FGSaveInterface.h"
#include "FactoryActorBinding.h"
#include "ItemAmount.h"
#include "IndustryStockyard.generated.h"

class AFGBuildableStorage;
class AFGCharacterPlayer;

// One ledger per save. The items themselves are always in native inventories.
// A reference follows the specific container, never coordinates or class alone.
UCLASS()
class FACTORYINDUSTRY_API AIndustryStockyard : public AActor, public IFGSaveInterface
{
 GENERATED_BODY()
public:
 AIndustryStockyard();
 virtual bool ShouldSave_Implementation() const override { return Stores.Num()>0 || Lots!=1; }
 virtual bool NeedTransform_Implementation() override { return false; }
 virtual void PreSaveGame_Implementation(int32 SaveVersion,int32 GameVersion) override;
 virtual void GatherDependencies_Implementation(TArray<UObject*>& Out) override;
 virtual void EndPlay(const EEndPlayReason::Type Reason) override;
 static AIndustryStockyard* Find(UWorld* World,TSubclassOf<AIndustryStockyard> Type,bool bCreate=false);
 static void Start(UWorld* World,TSubclassOf<AIndustryStockyard> Type);
 void StopPolling();
 void BeginPolling();
 void Show(const FString& Body,bool Rope=false);
 bool Toggle(AFGBuildableStorage* Bin);
 int32 CycleLots();
 int32 Request(AFGCharacterPlayer* Worker,const TArray<FItemAmount>& Cost,bool SurveyOnly,FString& Out);
 int32 GetLimit(AFGBuildableStorage* Bin) const;
 int32 GetLots() const {return Lots;}
 bool IsMarked(AFGBuildableStorage* Bin) const;
protected:
 virtual FText Banner(bool bRope) const;
private:
 UPROPERTY(SaveGame) TArray<TObjectPtr<AFGBuildableStorage>> Stores;
 UPROPERTY(SaveGame) TArray<FFactoryActorBinding> StoreIdentities;
 UPROPERTY(SaveGame) int32 Lots=1;
 FTimerHandle PollTimer,MessageTimer;
 bool bDown=false,bMoving=false;
 void Prune();
 void Poll();

 void Hide();
 TSharedPtr<class SWidget> Display;
};
