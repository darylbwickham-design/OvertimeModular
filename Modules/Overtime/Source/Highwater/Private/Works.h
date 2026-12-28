#pragma once
#include "OutpostCampaignFoundation.h"
#include "IndustryMachinery.h"
#include "IndustryCatalogue.h"
#include "FactoryWorldPlan.h"
#include "CampaignGuide.h"
#include "FactoryActorBinding.h"
#include "CoreMinimal.h"
#include "FGRecipe.h"
#include "FGItemCategory.h"
#include "FGBuildSubCategory.h"
#include "FGResearchTree.h"
#include "FGSchematic.h"
#include "AvailabilityDependencies/FGSchematicPurchasedDependency.h"
#include "Resources/FGResourceNode.h"
#include "Resources/FGResourceDescriptor.h"
#include "Resources/FGBuildingDescriptor.h"
#include "Buildables/FGBuildableManufacturer.h"
#include "Buildables/FGBuildableGenerator.h"
#include "Unlocks/FGUnlockRecipe.h"
#include "Unlocks/FGUnlockScannableResource.h"
#include "Subsystems/WorldSubsystem.h"
#include "Components/StaticMeshComponent.h"
#include "FGSaveInterface.h"
#include "FGGamePhase.h"
#include "Buildables/FGBuildableHubTerminal.h"
#include "Buildables/FGBuildableSpaceElevator.h"
#include "Works.generated.h"

class UModContentRegistry;
class UIndustryProducerCompatibility;
class UFGPowerConnectionComponent;
class UFGGamePhase;
class UFGPowerInfoComponent;
class UTexture2D;
class UStaticMesh;
class AAnomalyDiscoveryState;
class AOutpostWorldState;
DECLARE_LOG_CATEGORY_EXTERN(LogHighwater, Log, All);
using FPlans = TArray<TSubclassOf<UFGRecipe>>;
using FSteps = TArray<TSubclassOf<UFGSchematic>>;
using FBill = TArray<FItemAmount>;

UCLASS()
class UHWStockGroup : public UFGItemCategory
{
 GENERATED_BODY()
public:
 UHWStockGroup();
};
UCLASS()
class UHWBuildGroup : public UFGBuildCategory
{
 GENERATED_BODY()
public:
 UHWBuildGroup();
 void Icon(UTexture2D* Texture);
};
UCLASS()
class UHWPlantGroup : public UFGBuildSubCategory
{
 GENERATED_BODY()
public:
 UHWPlantGroup();
};
UCLASS(Abstract)
class UHWStock : public UFGItemDescriptor
{
 GENERATED_BODY()
public:
 void Setup(UClass* Peer,const TCHAR* Key,const TCHAR* Title,const TCHAR* Details,int32 Fluid);
 void Fabricate(UClass* Original,const TCHAR* Name,const TCHAR* Details,const TCHAR* Art);
};
UCLASS()
class UHWOutpostKit : public UHWStock
{
 GENERATED_BODY()
public:
 void Prepare(UClass* Peer){
  Setup(Peer,TEXT("P_V3_DPStructuralKit"),TEXT("Outpost Kit"),TEXT("The recovered landing pod systems and folding frame. Use the Build Gun to deploy your Outpost."),0);
  mStackSize=EStackSize::SS_ONE;
  mCanBeDiscarded=false;
  UpdateCachedStackSize();
 }
};
UCLASS()
class UHWCassiterite : public UFGResourceDescriptor
{
 GENERATED_BODY()
public:
 void Setup(UClass* Peer,const TCHAR* Details);
};
UCLASS(Abstract)
class UHWSeam : public UFGResourceDescriptor
{
 GENERATED_BODY()
public:
 void Setup(UClass* ParentOre,const TCHAR* Key,const TCHAR* Title,const TCHAR* Details);
};
UCLASS(Abstract)
class UHWBuilding : public UFGBuildingDescriptor
{
 GENERATED_BODY()
public:
 void Setup(UClass* Building,const TCHAR* Key,const TCHAR* Title,const TCHAR* Details,int32 SortIndex,TSubclassOf<UFGBuildSubCategory> Section,bool IsGenerator);
 virtual FText GetItemNameInternal() const override {return mDisplayName;}
 virtual FText GetItemDescriptionInternal() const override {return mDescription;}
};
UCLASS(Abstract)
class UHWPlan : public UIndustryProductionRecipe
{
 GENERATED_BODY()
public:
 void Setup(const TCHAR* Title,const FBill& Needs,const FBill& Goods,float Seconds,UClass* Producer,UClass* Manual=nullptr,UClass* Secondary=nullptr);
};
UCLASS()
class UHWBuildOutpost : public UHWBuilding
{
 GENERATED_BODY()
};
UCLASS()
class UHWPlaceOutpost : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class AHWOutpostFoundation : public AOutpostCampaignFoundation
{
 GENERATED_BODY()
public:
 AHWOutpostFoundation();
 virtual void BeginPlay() override;
 virtual bool ShouldSave_Implementation() const override {return true;}
 virtual bool CanSample_Implementation() const override {return true;}
 virtual TSubclassOf<UFGRecipe> GetSampledRecipe_Implementation() const override {return UHWPlaceOutpost::StaticClass();}
 virtual bool CanDismantle_Implementation() const override;
 virtual void GetChildDismantleActors_Implementation(TArray<AActor*>& OutChildren) const override;
 virtual void GetDismantleRefund_Implementation(TArray<FInventoryStack>& Refund,bool NoCost) const override;
 virtual void Dismantle_Implementation() override;
};
UCLASS(Abstract)
class AHWMachine : public AIndustryMachine
{
 GENERATED_BODY()
public:
 virtual void PostLoadGame_Implementation(int32 SaveVersion, int32 GameVersion) override;
 EIndustryFrame MachineFrame() const override;
protected:
 TSubclassOf<AFGFactoryHologram> PreviewClass() const override;
};
UCLASS(Abstract)
class AHWFieldStand : public AIndustryHandMachine
{
 GENERATED_BODY()
public:
 virtual void PostLoadGame_Implementation(int32 SaveVersion, int32 GameVersion) override;
 virtual void Dismantle_Implementation() override;
 static bool HasFreeDrive(UWorld* World,int32& Used,int32& Total);
 static void Reconcile(UWorld* World);
protected:
 bool RequiresSharedDrive() const override {return true;}
 void RequestSharedDrive() override;
 void ReturnSharedDrive() override;
 bool PermitLegacyJobPins() const override;
 void DescribeJobs(TArray<FIndustryWorkOffer>& Offers) const override;
 FIndustryToolStroke ToolStroke(TSubclassOf<UFGRecipe> Recipe) const override;
 TSubclassOf<AFGFactoryHologram> PreviewClass() const override;
};
UCLASS(Abstract)
class AHWGenerator : public AIndustryGenerator
{
 GENERATED_BODY()
};
UCLASS()
class UHWGate : public UFGSchematicPurchasedDependency
{
 GENERATED_BODY()
public:
 void Link(const FSteps& Parents){mSchematics=Parents;mRequireAllSchematicsToBePurchased=true;}
};
UCLASS()
class UHWRiftDeliveryGate : public UFGAvailabilityDependency
{
 GENERATED_BODY()
public:
 int32 Required=0;
 virtual bool AreDependenciesMet(UObject* Context) const override;
};
UCLASS()
class UHWGrant : public UFGUnlockRecipe
{
 GENERATED_BODY()
public:
 void Set(const FPlans& Grants){mRecipes=Grants;}
};
// Registration only. The campaign never purchases this custom schematic.
// Real unlocks stay on their individual milestone, research or workshop steps.
UCLASS()
class UHWIndustryCatalogue : public UFGSchematic
{
 GENERATED_BODY()
public:
 void Bind(const FPlans& Plans)
 {
  mType=ESchematicType::EST_Custom;
  mDisplayName=FText::FromString(TEXT("Overtime production catalogue"));
  mUnlocks.Reset();
  auto* Grant=NewObject<UHWGrant>(this);
  Grant->Set(Plans);
  mUnlocks.Add(Grant);
 }
};
UCLASS(Abstract)
class UHWStep : public UFGSchematic
{
 GENERATED_BODY()
public: friend class UHWTree;
 virtual FPrimaryAssetId GetPrimaryAssetId() const override {return FPrimaryAssetId(UFGSchematic::StaticClass()->GetFName(),GetClass()->GetFName());}
 void Setup(const TCHAR* Title,const TCHAR* Details,int32 Tier,const TCHAR* Icon,const FBill& Cost,const FSteps& Parents,const FPlans& Grants,int32 Index);
 FText Brief()const{return mDescription;}
};
UCLASS()
class UHWCompatibilityPressDescriptor : public UHWBuilding
{
 GENERATED_BODY()
};
UCLASS()
class UHWCompatibilityPressPlacement : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWCompatibilityMilestone : public UHWStep
{
 GENERATED_BODY()
};
UCLASS()
class UHWRiftCommission : public UHWStep
{
 GENERATED_BODY()
};
UCLASS()
class UHWPortableSurvey : public UHWStep
{
 GENERATED_BODY()
};
UCLASS()
class UHWPlacePortableRift : public UHWPlan
{
 GENERATED_BODY()
};
UCLASS()
class UHWBuildPortableRift : public UHWBuilding
{
 GENERATED_BODY()
};
UCLASS()
class AHWPortableRift : public AOutpostPortableReceiver
{
 GENERATED_BODY()
public:
 AHWPortableRift();
};
UCLASS()
class UHWOutpostCopper : public UHWStep
{
 GENERATED_BODY()
};
UCLASS()
class UHWOutpostMinerals : public UHWStep
{
 GENERATED_BODY()
};
void HWRegisterOutpostOrders(UModContentRegistry* Registry);
struct FHWNode{UClass* Step;int32 X;int32 Y;TArray<FIntPoint> Parents;};
UCLASS(Abstract)
class UHWTree : public UFGResearchTree
{
 GENERATED_BODY()
public:
 virtual FPrimaryAssetId GetPrimaryAssetId() const override {return FPrimaryAssetId(UFGResearchTree::StaticClass()->GetFName(),GetClass()->GetFName());}
 bool Layout(const TCHAR* Name,const TCHAR* Details,const TCHAR* Icon,const TArray<FHWNode>& List);
};
UCLASS()
class AHWLogbook : public AActor, public IFGSaveInterface
{
 GENERATED_BODY()
public:
 virtual bool ShouldSave_Implementation() const override {return true;}
 virtual bool NeedTransform_Implementation() override {return false;}
 void PreSaveGame_Implementation(int32 SaveVersion,int32 GameVersion) override;
 UPROPERTY(Replicated,SaveGame) int32 Trials=0;
 UPROPERTY(Replicated,SaveGame) int32 Expedition=0;
 // Older saves with progress but no serialised deck still require migration.
 UPROPERTY(Replicated,SaveGame) bool bOutpostPacked=false;
 bool NeedsOutpost() const {return Expedition==0||bOutpostPacked;}
 UPROPERTY(SaveGame) bool bRiftStorySent=false;
 UPROPERTY(SaveGame) bool bOutpostKitIssued=false;
 UPROPERTY(Replicated,SaveGame) FVector Site=FVector::ZeroVector;
 // Older sites were always aligned to the world axes.
 UPROPERTY(Replicated,SaveGame) double SiteYaw=0.;
 FRotator SiteRotation(double Offset=0.) const{return FRotator(0.,SiteYaw+Offset,0.);}
 FVector SitePoint(const FVector& Local) const{return Site+SiteRotation().RotateVector(Local);}
 UPROPERTY(SaveGame) TMap<FString,int32> Delivered;
 UPROPERTY(Replicated,SaveGame) FFactoryPlanStamp BoundPlan;
 UPROPERTY(Replicated,SaveGame) FName GuideTarget;
 UPROPERTY(SaveGame) TSet<FName> CompletedGuide;
 UPROPERTY(SaveGame) TMap<FString,int32> AcceptedByTarget;
 UPROPERTY(SaveGame) FName MigrationId;
 UPROPERTY(SaveGame) FGuid CampaignEventSource;
 UPROPERTY(SaveGame) int32 MotionFrom=0;
 UPROPERTY(SaveGame) int32 MotionTo=0;
 UPROPERTY(SaveGame) double MotionDelay=-100.0;
 UPROPERTY(SaveGame) double PulseDelay=-100.0;
 UPROPERTY(SaveGame) int32 CustomMotionClip=0;
 UPROPERTY(SaveGame) float CustomMotionElapsed=0.f;
 bool PrepareLegacyCredits(TMap<FString,int32>& Prepared,FString& Error) const;
 bool ValidateBoundProgress(const FFactoryPlanStamp& Plan,const FHighwaterGuide& Guide,FString& Error) const;
 void BindPlan(const FFactoryPlanStamp& Plan,const FHighwaterGuide& Guide,TMap<FString,int32>* Migrated=nullptr);
 void SetGuideIndex(int32 Index);
 bool AdvanceGuide(const FHighwaterGuide& Guide,FName Expected);
 static FName GuideId(int32 Index);
 static FName OrderId(const UClass* Schematic);
 static FString CreditKey(FName Target,const UClass* Item);
 void ClearGuideCredits(FName Target);
 UPROPERTY(SaveGame,Replicated) TObjectPtr<class AFGBuildableStorage> RiftFeed;
 UPROPERTY(SaveGame,Replicated) FFactoryActorBinding RiftFeedIdentity;
 // Save actor references, leaving fuel, wires and production to the native factories.
 UPROPERTY(SaveGame) TArray<TObjectPtr<class AFGBuildableGeneratorFuel>> OutpostBurners;
 UPROPERTY(SaveGame) FString LastMessage;
 UPROPERTY(SaveGame) bool bLandingAnnounced=false;
 UPROPERTY(SaveGame) bool bKitAnnounced=false;
 AHWLogbook();
 virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
 UPROPERTY(Replicated,SaveGame) TArray<FString> DriveOwners;
};

struct FHWSample{int32 Output[6]={};};
// Stable class-default paths for the three intermediate Rift shipments.
UCLASS()
class UHWRiftInstrumentation : public UFGGamePhase { GENERATED_BODY() };
UCLASS()
class UHWRiftSync : public UFGGamePhase { GENERATED_BODY() };
UCLASS()
class UHWRiftAperture : public UFGGamePhase { GENERATED_BODY() };

// UI owners only. The platform owns the visuals and the save record.
UCLASS(Transient)
class AHWOutpostDesk : public AOutpostCampaignHubTerminal
{
 GENERATED_BODY()
public:
 virtual void BeginPlay() override;
};
UCLASS(Transient)
class AHWRiftDesk : public AOutpostCampaignRiftTerminal
{
 GENERATED_BODY()
public:
 virtual void BeginPlay() override;
 virtual void UpgradeTowTruck_Implementation() override;
};

UCLASS()
class UHighwaterWorld : public UWorldSubsystem
{
 GENERATED_BODY()
 bool bRecipesPrepared = false;
 friend class UHighwaterWorldModule;
 bool PrepareProductionRecipes();
 UPROPERTY(Transient) TObjectPtr<UIndustryProducerCompatibility> ConstructorCompatibility;
public:
 bool ShouldCreateSubsystem(UObject* Outer) const override;
 void Initialize(FSubsystemCollectionBase& Collection) override;
 bool PrepareActivation(const FFactoryResolvedPlan& Plan,FString& Failure);
 bool ActivateCampaign(FString& Failure);
 void UndoCampaignActivation();
 void OnWorldBeginPlay(UWorld& World) override;
 void Deinitialize() override;
 UFUNCTION() void Purchased(TSubclassOf<UFGSchematic> Step);
 UFUNCTION() void ActiveMilestoneChanged(TSubclassOf<UFGSchematic> Step);
 void ReconcileMilestoneRows();
 FTimerHandle MilestoneRefresh;
 UFUNCTION() void Advanced(UFGGamePhase* Phase,bool Suppressed);
 UFUNCTION() void Completed(bool Suppressed);
 int32 Certificates() const {return Book.IsValid()?Book->Trials:0;}
 int32 RollingCount(int32 Slot) const {return Slot>=0&&Slot<6?Rolling.Output[Slot]:0;}
 void Queue(const FString& Key);
private:
 friend class UHighwaterDefinitionAudit;
 friend class AHWLogbook;
 void InstallCampaign();
 static FString CaptureEffectiveDefinitions(const TArray<FString>& Paths);
 void BuildCampaignDefinitions(UModContentRegistry* Registry);
 bool bMigrateLedger=false;
 bool ValidateLoadedCampaignState(const AOutpostWorldState* Outpost,const AAnomalyDiscoveryState* Discoveries,
     bool bAllowLegacy,FString& Failure) const;
 FFactoryPlanStamp ActivePlan;
 FHighwaterGuide Guide;
 TMap<FString,int32> MigrationCredits;
 FDelegateHandle CampaignSpawnHandle;
 void Sample();
 FString Orders() const;
 void PollKeys();
 friend class AHWRiftDesk;
 friend class AHWOutpostPreview;
 friend bool HWSnapWorkshop(AActor*,const FHitResult&);
 UPROPERTY(Transient) TMap<TSubclassOf<UFGRecipe>,int32> LandingOrders;
 double NextOutpostMenu=0.;
 TSharedPtr<class STextBlock> UseHint;
 void MaintainOutpostMenu();
 bool PollPhaseControls(APlayerController* PC,int32& DisplayOrder,bool Walk);
 friend class UHWWorkshopRemote;
 void PollSite(APlayerController* PC);
 void ServerSiteTick();
 bool ToggleRiftStorage(APlayerController* PC);
 FTimerHandle ServerSiteTimer;
 double NextLinkedCheck=0.;
 int32 TargetDesk(APlayerController* PC,bool Walk) const;
 AFGBuildable* EnsureDesk(bool Hub);
 void SyncOutpost(APlayerController* PC,bool Preview);
 bool OpenOutpost(APlayerController* PC,int Desk);
 bool PayCustomShipment(const FHighwaterGuideRow& Row,UFGInventoryComponent* Inventory);
 bool SettleCustomShipment(const FHighwaterGuideRow& Row,
     TFunctionRef<int32(TSubclassOf<UFGItemDescriptor>,int32)> Accept);
 bool CanSubmitCustomShipment() const;
 bool ResumeCustomShipmentMotion();
 bool bPayingCustomShipment=false;
 bool bCustomMotionPlaying=false;
 bool RiftLaunch=false,SiteUseHeld=false;
 TWeakObjectPtr<AHWRiftDesk> NativeRift;
 TWeakObjectPtr<AHWOutpostDesk> NativeHub;
 UPROPERTY(Transient) TArray<TObjectPtr<UFGGamePhase>> RiftPhases;
 UPROPERTY(Transient) TArray<FKey> SiteUseKeys;
 UPROPERTY(Transient) TObjectPtr<class UInputAction> DeskUseAction;
 TWeakObjectPtr<class UEnhancedInputLocalPlayerSubsystem> DeskInput;
 TArray<FKey> DeskQuickSwitchChord;
 bool bDeskGunEquipped = false;
 float LastDeskPoll = 0.f;
 UFUNCTION() void RefreshDeskBindings();
 void UpdateDeskInput(APlayerController* PC);
 bool DeskUseActive(APlayerController* PC) const;
 double NativeCheck=0;
 void BuildSite(int32 Stage,FVector At);
 void SiteOrder(APlayerController* PC,bool Send,bool Auto=false);
 double SiteRefresh=0;
 bool BrowseSite=false;
 UPROPERTY(Transient) TSubclassOf<UFGSchematic> SideOrder;
 double MastGround=-70.;
 double AnchorGround[4]={},PreviousGround[4]={};
 bool SiteSequence=false,bRiftInstalled=false;
 int SiteQueued=-1;
 static double RiftSeconds(int Level);
 int32 ShotIndex=0,ReelFrame=0;
 double ShotTime=0;
 TWeakObjectPtr<class ACameraActor> SiteLens;
 bool SiteHeld=false;
 int8 ActiveDesk=0;
 bool DeskOpen=false;
 float DeskProgress=0;
 FString DeskText;
 int32 SiteStage=-1;
 FString SiteText;
 int32 VisualOrder=0,PhaseKeyMask=0;
 friend class AHWOutpostFoundation;
 TWeakObjectPtr<AHWOutpostFoundation> Landing;
 TWeakObjectPtr<AHWOutpostFoundation> Platform;


 UPROPERTY(Transient) TObjectPtr<UStaticMesh> LegacySphere;
 UPROPERTY(Transient) TObjectPtr<UClass> SphereKind;
 TSet<TWeakObjectPtr<AActor>> WildSpheres;
 bool SphereRefreshQueued=false;
 void RefreshSpheres();
 void CommissionSphere(AActor* A);
 void PrepareSpheres();
 void MoveSite(double Now);
 bool IsSitePreview() const;
 double SitePulse=-100.,SiteDeploy=-100.,SiteLastUpdate=-100.;
 int SiteFrom=0,SiteNext=0;
 double SiteFoldSeconds=3.6;
 void BeginSiteMotion(int NextTier);
 void SaveSiteTiming(AHWLogbook& Ledger) const;
 void RestoreSiteTiming(const AHWLogbook& Ledger);
 int SiteRift=0;
 bool SiteRested=false;
 void PollWorkshop(APlayerController* PC);
 bool WorkshopHeld=false,WorkshopOpen=false,BeltHeld=false;
 double ReadWorkshopAt=0;
 FString WorkshopDisplay;
 void Dispatch();
 void UnlockChime();
 int32 LastInduction=-1;
 bool LandingSpoken=false,KitSpoken=false;
 void Silence();
 void PollLures();
 TSet<TWeakObjectPtr<AActor>> ProximitySpeakers;
 TWeakObjectPtr<AActor> LureSource;
 FString LureId;
 double LureStarted=0,LureRetry=0,LureScan=0;
 int32 LastLure=0;
 int32 CheckRadio();
 void AnimateSite();
 FTimerHandle MeterTimer,KeyTimer,RigTimer;
 TWeakObjectPtr<AHWLogbook> Book;
 FHWSample History[120],Rolling;
 int32 Cursor=0,Elapsed=0;
 bool bBoard=false,bBoardHeld=false,bInterrupted=false;
 TArray<FString> Inbox;
 UPROPERTY(Transient) TObjectPtr<class UAudioComponent> Radio;
 double InterruptedAt=0;
 void Survey();
 int32 MapScanner(UObject* Owner,FName Field);
 void UpdateInstrument();
 void SelfCheck();
 void AdaptPhase(int32 Number,const TCHAR* Title,const FBill& Bill);
 bool bReady=false;
 bool bMeter=false;
 TSharedPtr<class SWidget> Overlay;
 TSharedPtr<class SOverlay> RouteRows;
 FString LastRowKey;
 TSharedPtr<class SHWConsole> Panel,Board,Receiver,SiteDesk;
 FString Notice;
 double NoticeEnds=0;
 double NoticeDuration=1;
 TMap<UClass*,UClass*> SeamTypes;
 UPROPERTY(Transient) TMap<TObjectPtr<UClass>,TObjectPtr<UClass>> Products;
 void PatchProducts();
 void CheckFieldProducts();
 void DressNode(AFGResourceNode* Node);
 UPROPERTY(Transient) TMap<TObjectPtr<UClass>,TObjectPtr<class UMaterialInstanceDynamic>> VeinMaterials;
 void MapSites(ULevel* Level,UWorld* World);
 bool bHeld=false;
 void RefreshStudies();
 int32 Known=0;
 float Observed=0,Busy=0,Idle=0,Longest=0;
 TWeakObjectPtr<AFGBuildableManufacturer> Subject;
 FTimerHandle SurveyTimer, InstrumentTimer;
 TMap<TWeakObjectPtr<UFGGamePhase>,TPair<FText,FBill>> Original;
 UPROPERTY(Transient) TArray<TObjectPtr<UObject>> PhaseAssets;
};
