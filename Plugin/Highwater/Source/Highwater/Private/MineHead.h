#pragma once
#include "Works.h"
#include "IndustryResourceMachines.h"
#include "MineHead.generated.h"

// An adjacent extraction rig. Placement uses normal factory clearances,
// while the ore lease belongs to the node and excludes stock extractors.
UCLASS(Abstract)
class AHWMineHeadBase : public AIndustryMineMachine
{
 GENERATED_BODY()
public:
 EIndustryFrame MachineFrame() const override;
protected:
 TSubclassOf<AFGFactoryHologram> PreviewClass() const override;
};
// Dry rigs share the auger and local ore discovery. Only the powered
// model leases a seam and has a conveyor connector.
UCLASS(Abstract)
class AHWCompactDrill : public AHWMineHeadBase
{
 GENERATED_BODY()
public:
 AHWCompactDrill();
 virtual void BeginPlay() override;
 virtual bool AssignInputAccessIndices(TSubclassOf<UFGRecipe>) override {return true;}
 void DetectOre();
protected:
 void DiscoverLocalOre() override { DetectOre(); }
};
UCLASS()
class AHWGridDrill : public AHWCompactDrill
{
 GENERATED_BODY()
};
UCLASS()
class UHWBuildGridDrill : public UHWBuilding
{
 GENERATED_BODY()
};
UCLASS()
class UHWPlaceGridDrill : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class AHWFieldDrill : public AHWCompactDrill
{
 GENERATED_BODY()
public:
 virtual void BeginPlay() override;
 virtual void EndPlay(const EEndPlayReason::Type Reason) override;
 virtual void Dismantle_Implementation() override;
 virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
 virtual bool Factory_HasPower() const override {return Drive.Load();}
 virtual bool AssignOutputAccessIndices(TSubclassOf<UFGRecipe>) override {return true;}
 virtual bool CanProduce_Implementation() const override {return Drive.Load()&&Super::CanProduce_Implementation();}
 void ReserveDrive(AHWLogbook* Book,int32 Limit);
 FString SlotName() const {return DriveIdentity.IsValid()?DriveIdentity.ToString(EGuidFormats::Digits):GetName();}
 FString BindDriveIdentity(TArray<FString>& Owners);
 void SetDriveSlot(int32 SessionSlot) {SetDrive(SessionSlot>=0);}
private:
 void ReturnDrive();
 void SetDrive(bool Enabled);
 UFUNCTION() void SyncDrive();
 UPROPERTY(ReplicatedUsing=SyncDrive) bool bHasDrive=false;
 UPROPERTY(SaveGame) FGuid DriveIdentity;
 TAtomic<bool> Drive{false};
 bool Retired=false;
};
UCLASS()
class UHWBuildFieldDrill : public UHWBuilding
{
 GENERATED_BODY()
};
UCLASS()
class UHWPlaceFieldDrill : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillSiderite : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillChalcopyrite : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillMarl : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillShale : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillQuartzite : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillBrimstone : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillAuriferite : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillBreccia : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillLaterite : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWDrillVeinstone : public UHWPlan
{
 GENERATED_BODY()
};

bool HWDrillSite(UWorld* World,FVector At,bool Portable);
void HWFilterDrillRecipes(const AFGBuildableManufacturer* Machine,FPlans& Recipes);
void HWFieldDrillPlans(UWorld* World,int Order);
