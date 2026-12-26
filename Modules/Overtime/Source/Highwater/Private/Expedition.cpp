#include "WorksCatalog.h"
#include "OutpostCampaignSite.h"
#include "OutpostDelivery.h"
#include "WorkshopRemote.h"
#include "EngineUtils.h"
#include "OutpostOptions.h"
#include "Registry/ModContentRegistry.h"
#include "FGCharacterPlayer.h"
#include "FGGameUserSettings.h"
#include "FGInputLibrary.h"
#include "FGInventoryComponent.h"
#include "FGItemPickup.h"
#include "FGSchematicManager.h"
#include "FGGamePhaseManager.h"
#include "FGGamePhase.h"
#include "FGRecipeManager.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Buildables/FGBuildableStorage.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"
#include "Misc/CommandLine.h"
#include "Buildables/FGBuildable.h"
#include "OutpostSiteFootprint.h"
namespace Expedition {
 enum class ETrial : uint8 { None, Instrumentation, Synchronisation, Aperture };
 struct FStep{const TCHAR* Name;const TCHAR* Path;int32 Phase;ETrial Trial=ETrial::None;int32 InsertBefore=0;float Offset=0.f;bool EndsCampaign=false;};
 const FStep Steps[]={
 #include "ExpeditionSteps.inl"
 };
 constexpr int32 Count=UE_ARRAY_COUNT(Steps);
 FName TrialId(ETrial Trial)
 {
  switch(Trial){
   case ETrial::Instrumentation:return TEXT("Highwater.Trial.Instrumentation");
   case ETrial::Synchronisation:return TEXT("Highwater.Trial.Synchronisation");
   case ETrial::Aperture:return TEXT("Highwater.Trial.Aperture");
   default:return NAME_None;
  }
 }
 UClass* TrialClass(ETrial Trial)
 {
  switch(Trial){
   case ETrial::Instrumentation:return UHWRiftInstrumentation::StaticClass();
   case ETrial::Synchronisation:return UHWRiftSync::StaticClass();
   case ETrial::Aperture:return UHWRiftAperture::StaticClass();
   default:return nullptr;
  }
 }
 int Rings(int S){int N=0;for(int I=0;I<S&&I<Count;++I)if(!*Steps[I].Path)++N;return N;}
 UClass* OrderClass(int N){

  if(N==2)return UHWRiftCommission::StaticClass();
  return N>=0&&N<Count&&*Steps[N].Path?LoadClass<UFGSchematic>(nullptr,Steps[N].Path):nullptr;
 }
 // The rear work deck, causeway and stairs are above-ground structures.
 // Never run placement queries against the subterranean lining.
 template<class Sample>
 bool WorkshopFootprint(Sample Test){
  for(const auto& E:OutpostSiteFootprint::Extensions){
   const FVector Radial=E.Axis(),Side(-Radial.Y,Radial.X,0.);
   for(double Sign:{-1.,1.}){
    if(E.Yaw==0.){
     if(!Test(FVector(3393.8,E.Lateral+235.7*Sign,0.)))return false;
    }else if(FMath::Abs(E.Yaw)==120.){
     if(!Test(Radial*1650.+Side*(828.3*Sign)))return false;
     for(double X:{2230.,2810.,3390.,3970.})
      for(double Y:{319.,894.})if(!Test(Radial*X+Side*(Y*Sign)))return false;
     if(!Test(Radial*4270.+Side*(826.*Sign)))return false;
    }else{
     for(double X:{2258.,2826.,3394.,3900.})
      if(!Test(Radial*X+Side*(251.4*Sign)))return false;
    }
   }
  }
  for(double X:{-2325.,-2643.,-2919.,-3188.,-3510.})
   for(double Y:{-1780.,-1480.,-888.,-296.,0.,296.,888.,1480.,1780.})
    if(!Test(FVector(X,Y,0.)))return false;
  for(double Y:{-247.,0.,247.})
   for(double X:{-1930.,-3650.,-3885.})
    if(!Test(FVector(X,Y,0.)))return false;
  return true;
 }
 bool WalkPreview(){
  static const bool Enabled=FParse::Param(FCommandLine::Get(),TEXT("RiftWalk"))&&FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()).Contains(TEXT("HWPlay"));
  return Enabled;
 }
}

static FBill HWTrialBill(Expedition::ETrial Step);

void HWDescribeGuideRow(int32 Index, FFactoryDefinition& Row)
{
 using namespace Expedition;
 if(Index<0||Index>=Count)return;
 const auto& Step=Steps[Index];
 Row.Track=FHighwaterGuide::Track;
 Row.Title=FText::FromString(Step.Name);
 Row.bEndsTrack=Step.EndsCampaign;
 if(*Step.Path){
  Row.Schematic=TSoftClassPtr<UFGSchematic>(FSoftObjectPath(Step.Path));
  return;
 }
 Row.Shipment=Step.Phase?EFactoryShipmentAction::NativePhase:EFactoryShipmentAction::TrialPhase;
 Row.NativePhase=Step.Phase;
 Row.Order=TrialId(Step.Trial);
 Row.Movement=FName(*FString::Printf(TEXT("FactoryOutpost.Rift.Motion.%d"),Rings(Index)+1));
 if(Step.Trial!=ETrial::None){
  Row.TrialPhaseClass=TrialClass(Step.Trial);
  Row.TrialAfterNative=Step.InsertBefore;
  Row.TrialPriorityOffset=Step.Offset;
  for(const auto& Item:HWTrialBill(Step.Trial)){
   FFactoryOrderItem Entry;
   Entry.Item=Item.ItemClass.Get();
   Entry.Amount=Item.Amount;
   Row.ShipmentCost.Add(MoveTemp(Entry));
  }
 }
}

int32 HWGuideMotion(int32 Order) { return Expedition::Rings(Order); }
int32 HWGuideLength() { return Expedition::Count; }
int32 HWIntegratedBurners(int32 Lessons) { return FMath::Clamp(Lessons-3,0,2); }
#include "FGGameState.h"
#include "FGStorySubsystem.h"
#include "FGOnboardingStep.h"
#include "FGTutorialIntroManager.h"
#include "FGPlayerController.h"
#include "UI/FGGameUI.h"
#include "UI/FGInteractWidget.h"
#include "RiftList.inl"
#include "Components/TextBlock.h"
#include "Components/RichTextBlock.h"
#include "Internationalization/PolyglotTextData.h"
#include "Internationalization/TextLocalizationManager.h"
#include "Internationalization/Internationalization.h"
#include "Internationalization/Culture.h"

static void HWObjective(bool Packed,bool Ready)
{
 // The game writes this localized text again on every phase refresh. Use its
 // exact localization identity (including the spelling in the shipped key).
 static int32 Last=-1;
 const int32 Mode=Packed?0:Ready?2:1;
 if(Last==Mode)return;
 const FString Label=Packed?TEXT("Place the Outpost"):Ready?TEXT("Supply the Rift"):TEXT("Commission Rift I at the Outpost");
 auto Rename=[&](const TCHAR* Key,const TCHAR* Source){
  FPolyglotTextData Entry(ELocalizedTextSourceCategory::Game,TEXT("General_UI"),Key,Source,TEXT("en"));
  Entry.AddLocalizedString(TEXT("en"),Label);
  Entry.AddLocalizedString(FInternationalization::Get().GetCurrentLanguage()->GetName(),Label);
  FTextLocalizationManager::Get().RegisterPolyglotTextData(Entry);
 };
 Rename(TEXT("Game/ToDoList/BuildHUB"),TEXT("Build the HUB"));
 Rename(TEXT("Game/ToDoList/BuildSpaceElelvator"),TEXT("Build the Space Elevator"));
 Last=Mode;
}
#include "EnhancedInputSubsystems.h"
#include "EnhancedPlayerInput.h"
#include "InputAction.h"
#include "Buildables/FGBuildableGeneratorFuel.h"
#include "Buildables/FGBuildableTradingPost.h"
#include "FGBuildableSubsystem.h"
#include "FGPowerConnectionComponent.h"
#include "FGPowerInfoComponent.h"
#include "TimerManager.h"

bool AHWOutpostFoundation::CanDismantle_Implementation() const
{
 auto* Site=GetWorld()?GetWorld()->GetSubsystem<UHighwaterWorld>():nullptr;
 return Site&&Site->Book.IsValid()&&Site->Platform.Get()==this&&!Site->Book->bOutpostPacked;
}

void AHWOutpostFoundation::GetDismantleRefund_Implementation(TArray<FInventoryStack>& Refund,bool NoCost) const
{
 // The one-time pod salvage is the sole construction cost. The native
 // dismantler handles full inventories and the children's own contents.
 if(!NoCost)Refund.Emplace(1,UHWOutpostKit::StaticClass());
}

void AHWOutpostFoundation::GetChildDismantleActors_Implementation(TArray<AActor*>& OutChildren) const
{
 Super::GetChildDismantleActors_Implementation(OutChildren);
 auto* Site=GetWorld()?GetWorld()->GetSubsystem<UHighwaterWorld>():nullptr;
 if(!Site||Site->Platform.Get()!=this||!Site->Book.IsValid())return;
 // Only the two integrated generators belong to the platform. Placed
 // workshop stands, drills and storage are independent player buildings.
 for(auto& Burner:Site->Book->OutpostBurners)if(IsValid(Burner.Get()))OutChildren.AddUnique(Burner.Get());
}

void AHWOutpostFoundation::Dismantle_Implementation()
{
 if(HasAuthority()){
  if(!CanDismantle_Implementation())return;
  auto* W=GetWorld();
  auto* Site=W->GetSubsystem<UHighwaterWorld>();
  auto* Ledger=Site->Book.Get();
  Site->SaveSiteTiming(*Ledger);
  Site->bCustomMotionPlaying=false;
  Ledger->bOutpostPacked=true;
  Ledger->RiftFeed=nullptr;
  Ledger->RiftFeedIdentity={};
  Ledger->MotionFrom=Ledger->MotionTo=0;
  Ledger->MotionDelay=Ledger->PulseDelay=-100.;
  Ledger->OutpostBurners.Reset();
  W->GetTimerManager().ClearTimer(Site->RigTimer);
  RetirePlatform();
  Site->Platform.Reset();Site->Landing.Reset();

  Site->SiteStage=-1;Site->VisualOrder=0;Site->SiteRift=0;
  Site->SiteSequence=false;Site->SiteDeploy=Site->SitePulse=-100.;
  Site->ActiveDesk=0;Site->DeskOpen=false;
  Site->SiteText=TEXT("Outpost packed. Use the Build Gun to redeploy it.");
  AOutpostCampaignFoundation::SetCampaignMarker(W,Ledger->Site,true);
  if(Site->NativeRift.IsValid())Site->NativeRift->Destroy();
  if(Site->NativeHub.IsValid())Site->NativeHub->Destroy();
  Site->NativeRift.Reset();Site->NativeHub.Reset();
  if(auto* State=W->GetGameState<AFGGameState>()){
   State->SetIsTradingPostBuilt(false);
   State->SetIsSpaceElevatorBuilt(false);
  }
  UE_LOG(LogHighwater,Display,TEXT("Outpost packed at campaign order %d"),Ledger->Expedition);
 }
 Super::Dismantle_Implementation();
}

#include "RiftReward.inl"
#include "Industry.h"
#include "Industry.inl"
#include "Journey.inl"
#include "Narrative/FGMessage.h"
#include "AkAudioEvent.h"

FBill HWShipmentBill(const FFactoryDefinition& Definition,const UFGGamePhase* Native,TSubclassOf<UFGItemDescriptor> Reflector)
{
 FBill Bill;
 if(Definition.Shipment==EFactoryShipmentAction::NativePhase&&Native)Bill=Native->mCosts;
 if(Definition.Shipment==EFactoryShipmentAction::TrialPhase)
  for(const auto& Entry:Definition.ShipmentCost)Bill.Emplace(Entry.Item.LoadSynchronous(),Entry.Amount);
 if(!Reflector||Bill.IsEmpty())return {};
 Bill.RemoveAll([Reflector](const FItemAmount& Row){return Row.ItemClass==Reflector;});
 TSet<TSubclassOf<UFGItemDescriptor>> Seen;
 for(const auto& Row:Bill){
  if(!Row.ItemClass||Row.Amount<=0||Seen.Contains(Row.ItemClass))return {};
  Seen.Add(Row.ItemClass);
 }
 Bill.Emplace(Reflector,1);
 return Bill;
}

bool UHWRiftDeliveryGate::AreDependenciesMet(UObject* Context) const
{
 auto* World=Context?Context->GetWorld():nullptr;
 if(!World)return false;
 auto* Manager=AFGGamePhaseManager::Get(World);
 auto* Phase=Manager?Manager->GetCurrentGamePhase():nullptr;
 if(!Phase)return false;
 return Phase->mLastTierOfPhase>=Required+1;
}

void HWRegisterOutpostOrders(UModContentRegistry* Registry)
{
 using namespace Expedition;
 HWRebuildRewards();
 HWIndustry(Registry);
 // Keep the original schematic identities and paid amounts. The same
 // assignments drive the native tier tabs and the production route audit.
 auto Place=[](UClass* Schema,int Tier){
  if(!Schema)return;
  Expedition::PreviousTiers.FindOrAdd(Schema,UFGSchematic::GetTechTier(Schema));
  FindFProperty<FIntProperty>(Schema,TEXT("mTechTier"))->SetPropertyValue_InContainer(Schema->GetDefaultObject(),Tier);
 };
 #include "RiftTiers.inl"
 LimitTier(LoadObject<UFGGamePhase>(nullptr,TEXT("/Game/FactoryGame/GamePhases/GP_Project_Assembly_Phase_0.GP_Project_Assembly_Phase_0")),1);
 auto* Sphere=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C"));
 auto* Gun=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"));
 if(!Sphere||!Gun)return;
 GetMutableDefault<UHWRiftCommission>()->Setup(Steps[2].Name,
  TEXT("Craft the Object Scanner at the Equipment Workshop and select Mercer Sphere. Install one Sphere here to deploy the Rift. Send the Orbital Frame at the outdoor console to open Tier 2."),
  1,TEXT("RiftColumn1"),{{UHWPartSheet::StaticClass(),16},{UHWPartGear::StaticClass(),8},{UHWProductWire::StaticClass(),30},{UHWPartCore::StaticClass(),4},{Sphere,1}},
  {HWLesson(6)},{},0);
 Registry->RegisterSchematic(TEXT("Highwater"),OrderClass(2));
 const TCHAR* Detail=TEXT("A field-scale Rift receiver. Placement prototype only. Linking and transport are offline.");
 GetMutableDefault<UHWBuildPortableRift>()->Setup(AHWPortableRift::StaticClass(),TEXT("FieldFurnace"),TEXT("Portable Rift"),Detail,16,UHWSectionWorkshop::StaticClass(),false);
 GetMutableDefault<UHWPlacePortableRift>()->Setup(TEXT("Portable Rift"),{{Sphere,1},{UHWPartRack::StaticClass(),2},{UHWProductCable::StaticClass(),16},{UHWProductModularFrame::StaticClass(),4}},{{UHWBuildPortableRift::StaticClass(),1}},1,Gun);
 GetMutableDefault<UHWPortableSurvey>()->Setup(TEXT("Outpost / Portable receiver"),Detail,5,TEXT("P_V3_Mirror"),
  {{UHWPartRack::StaticClass(),1},{UHWProductCable::StaticClass(),12}},{OrderClass(12)},{UHWPlacePortableRift::StaticClass()},90);
 Registry->RegisterSchematic(TEXT("Highwater"),UHWPortableSurvey::StaticClass());
 // Retain the native identities for tutorial completion, saves and tier locks.
 auto Require=[](UClass* Schema,UClass* Parent){
  if(!Schema||!Parent)return;
  auto* CDO=Schema->GetDefaultObject();
  auto* Field=FindFProperty<FArrayProperty>(Schema,TEXT("mSchematicDependencies"));
  auto& Deps=*Field->ContainerPtrToValuePtr<TArray<TObjectPtr<UFGAvailabilityDependency>>>(CDO);
  if(!Deps.ContainsByPredicate([](const auto& Dep){return Dep&&Dep->IsA(UHWGate::StaticClass());})){
   auto* Gate=NewObject<UHWGate>(CDO);
   Gate->Link({Parent});
   Deps.Add(Gate);
  }
  if(auto* Flag=FindFProperty<FBoolProperty>(Schema,TEXT("mDependenciesBlocksSchematicAccess")))Flag->SetPropertyValue_InContainer(CDO,true);
 };
 // Retain the existing delivery gates on saves that already have them.
 for(int N:{21,25}){
  auto* Schema=OrderClass(N);
  auto* CDO=Schema->GetDefaultObject();
  auto* Field=FindFProperty<FArrayProperty>(Schema,TEXT("mSchematicDependencies"));
  auto& Deps=*Field->ContainerPtrToValuePtr<TArray<TObjectPtr<UFGAvailabilityDependency>>>(CDO);
  if(!Deps.ContainsByPredicate([](const auto& Dep){return Dep&&Dep->IsA(UHWRiftDeliveryGate::StaticClass());})){
   auto* Gate=NewObject<UHWRiftDeliveryGate>(CDO);
   Gate->Required=Rings(N);Deps.Add(Gate);
  }
  if(auto* Flag=FindFProperty<FBoolProperty>(Schema,TEXT("mDependenciesBlocksSchematicAccess")))Flag->SetPropertyValue_InContainer(CDO,true);
 }
 for(int N:{3,4,5,6,7,10,11,12,15,16,19})Require(OrderClass(N),OrderClass(N-1));
}

void HWGuideLanding(UWorld* W,bool Built)
{
 auto* Intro=AFGTutorialIntroManager::Get(W);
 if(!Intro||Intro->GetIsTutorialCompleted()||Intro->ShouldSkipOnboarding())return;
 auto* Step=Intro->GetCurrentOnboardingStep();
 using ID=EIntroTutorialSteps;
 const bool Landed=Intro->GetIsIntroSequenceDone();
 static TWeakObjectPtr<AFGTutorialIntroManager> LastIntro;
 static TWeakObjectPtr<UFGOnboardingStep> LastStep;
 static bool WasLanded=false;
 static double ChangedAt=0.;
 if(LastIntro.Get()!=Intro||LastStep.Get()!=Step||WasLanded!=Landed){
  // The pod can post its landing VO outside the narrative queue.
  if(Landed&&W->GetNetMode()!=NM_DedicatedServer&&(LastIntro.Get()!=Intro||!WasLanded||(Step&&Step->LegacyID==ID::ITS_INTRO))){
   if(auto* Msg=LoadObject<UFGMessage>(nullptr,TEXT("/Game/FactoryGame/Narrative/Onboarding/MSG_Onboarding_Landing.MSG_Onboarding_Landing")))
    if(auto* Event=Msg->mAudioEvent.LoadSynchronous())Event->ExecuteAction(EAkActionOnEventType::Stop,nullptr);
  }
  LastIntro=Intro;LastStep=Step;WasLanded=Landed;ChangedAt=W->GetTimeSeconds();
  UE_LOG(LogHighwater,Display,TEXT("Outpost onboarding step=%s id=%d landed=%d lessons=%d"),*GetNameSafe(Step),Step?int(Step->LegacyID):-1,int(Landed),HWTraining(W));
 }
 if(!Step)return;
 // A save made after the pod opened can have no pending message to
 // acknowledge. Only finish the initialisation step, never the tutorial.
 if(Step->LegacyID==ID::ITS_INTRO){
  auto* PC=Cast<AFGPlayerController>(W->GetFirstPlayerController());
  if(Landed&&Intro->HasAuthority()&&PC&&PC->GetPawn()&&!PC->IsPlayingIntroSequence()&&W->GetTimeSeconds()-ChangedAt>3.){
   ChangedAt=W->GetTimeSeconds();
   UE_LOG(LogHighwater,Display,TEXT("Outpost landing: releasing initialisation after pod exit"));
   Intro->CompleteOnboardingStep(Step);
  }
  return;
 }
 if(Step->LegacyID==ID::ITS_IRON_ORE){Intro->CompleteOnboardingStep(Step);return;}
 if(Step->LegacyID==ID::ITS_DISMANTLE_POD){
  Step->Title=FText::FromString(TEXT("Recover the Outpost Kit"));
  Step->Objectives={FText::FromString(TEXT("Dismantle the landing pod to recover one Outpost Kit."))};
  Step->ObjectivesGamepad=Step->Objectives;
  return;
 }
 const int I=int(Step->LegacyID)-int(ID::ITS_HUB);
 if(I<0||I>6)return;
 auto* Lesson=HWLesson(I);
 if(!Lesson)return;
 Step->Title=UFGSchematic::GetSchematicDisplayName(Lesson);
 FString Goal;
 if(I>0){
  for(const auto& Cost:UFGSchematic::GetCost(Lesson)){
   if(!Cost.ItemClass)continue;
   Goal+=Goal.IsEmpty()?TEXT("Deliver at the HUB: "):TEXT(", ");
   Goal+=FString::Printf(TEXT("%d %s"),Cost.Amount,*UFGItemDescriptor::GetItemName(Cost.ItemClass).ToString());
  }
  Goal+=TEXT(".\n");
 }
 if(auto* Description=FindFProperty<FTextProperty>(Lesson,TEXT("mDescription")))Goal+=Description->GetPropertyValue_InContainer(Lesson->GetDefaultObject()).ToString();
 Step->Objectives={FText::FromString(Goal)};
 Step->ObjectivesGamepad=Step->Objectives;
 Step->Hints.Reset();Step->HintsGamepad.Reset();
 if(!Built)return;
 const int Done=HWTraining(W);
 if(I<=Done){
  if(Intro->GetTradingPostLevel()<Done)Intro->SetTradingPostLevel(Done);
  if(Intro->GetCurrentOnboardingStep()==Step)Intro->CompleteOnboardingStep(Step);
 }
}

void AHWRiftDesk::UpgradeTowTruck_Implementation()
{
 if(!HasAuthority())return;
 if(auto* Site=GetWorld()->GetSubsystem<UHighwaterWorld>()){
  const auto* Goal=Site->Book.IsValid()?Site->Guide.Find(Site->Book->GuideTarget):nullptr;
  auto* Phases=AFGGamePhaseManager::Get(GetWorld());
  if(Goal&&Phases&&Site->RiftPhases.IsValidIndex(Goal->PhaseSlot)&&
     Phases->GetTargetGamePhase()==Site->RiftPhases[Goal->PhaseSlot]&&
     Site->NativeRift.Get()==this&&IsReadyToUpgrade())Site->RiftLaunch=true;
 }
}

void UHighwaterWorld::SyncOutpost(APlayerController* PC,bool Preview)
{
 using namespace Expedition;
 auto* W=GetWorld();
 auto* G=AFGGamePhaseManager::Get(W);
 auto* M=AFGSchematicManager::Get(W);
 auto* B=Book.Get();
 if(!B||B->bOutpostPacked||!G||!M||Original.Num()!=5)return;
 const int N=Preview?ShotIndex:B->Expedition;
 if(N<1||N>Count)return;
 const auto* Current=Guide.Find(Preview?AHWLogbook::GuideId(N):B->GuideTarget);
 auto* Intro=AFGTutorialIntroManager::Get(W);
 if(RiftPhases.IsEmpty()){
  if(Guide.Rows.IsEmpty())return;
  auto* Cache=FindFProperty<FArrayProperty>(G->GetClass(),TEXT("mCachedGamePhases"));
  auto* Sphere=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C"));
  if(!Cache||!Sphere)return;
  auto& Phases=*Cache->ContainerPtrToValuePtr<TArray<TObjectPtr<UFGGamePhase>>>(G);
  TArray<UFGGamePhase*> Main;
  for(int I=1;I<=5;++I){
   UFGGamePhase* Found=nullptr;
   for(auto& Pair:Original)if(Pair.Key.IsValid()&&Pair.Key->GetName().EndsWith(FString::FromInt(I)))Found=Pair.Key.Get();
   if(!Found||!Phases.Contains(Found))return;
   Main.Add(Found);
  }
  struct FPhaseSetup
  {
   const FHighwaterGuideRow* Row;
   UFGGamePhase* Phase;
   FBill Bill;
  };
  TArray<FPhaseSetup> Prepared;
  for(const auto& Row:Guide.Rows){
   if(Row.PhaseSlot==INDEX_NONE)continue;
   auto* Phase=Row.NativePhase?Main[Row.NativePhase-1]:Row.Trial->GetDefaultObject<UFGGamePhase>();
   FBill Bill=Row.NativePhase?Phase->mCosts:Row.Cost;
   Bill.RemoveAll([Sphere](const FItemAmount& Entry){return Entry.ItemClass==Sphere;});
   if(Bill.IsEmpty())return;
   Bill.Emplace(Sphere,1);
   if(Row.PhaseSlot!=Prepared.Num())return;
   Prepared.Add({&Row,Phase,MoveTemp(Bill)});
  }
  for(auto& Entry:Prepared){
   const auto& Row=*Entry.Row;
   auto* Phase=Entry.Phase;
   if(Row.Trial.IsValid()){
    auto* Anchor=Main[Row.PhaseAfter-1];
    Phase->mPriority=Anchor->mPriority+Row.PhaseOffset;
    Phase->mGamePhase=Anchor->mGamePhase;
    if(!Phases.Contains(Phase))Phases.Insert(Phase,Phases.IndexOfByKey(Main[Row.PhaseAfter]));
   }
   Phase->mCosts=MoveTemp(Entry.Bill);
   Phase->mDisplayName=Row.Title;
   RiftPhases.Add(Phase);
  }
  // Only native and trial phases advance the engine's tier mapping.
  for(int I=0;I<RiftPhases.Num();++I)LimitTier(RiftPhases[I].Get(),I+2);
  for(int T=1;T<=RiftPhases.Num()+1;++T){
   const auto* Phase=G->GetGamePhaseFromTechTier(T);
   if(!Phase||Phase->mLastTierOfPhase!=T)
    UE_LOG(LogHighwater,Error,TEXT("Tier %d phase mapping mismatch: %s"),T,*GetNameSafe(Phase));
  }
  UpdateDeskInput(PC);
  UE_LOG(LogHighwater,Display,TEXT("Outpost registered %d Rift phases, %d Use bindings"),RiftPhases.Num(),SiteUseKeys.Num());
 }
 if(W->GetNetMode()==NM_Client){
  bRiftInstalled=M->IsSchematicPurchased(OrderClass(2));
  SiteRift=FMath::Max(Rings(N),bRiftInstalled?1:0);
  return;
 }
 if(!Preview&&N==1&&Intro&&Intro->ShouldSkipOnboarding()&&PC&&PC->GetPawn()){
  for(int I=1;I<=6;++I)if(!M->IsSchematicPurchased(HWLesson(I)))M->GiveAccessToSchematic(HWLesson(I),Cast<AFGCharacterPlayer>(PC?PC->GetPawn():nullptr));
 }
 const bool Installed=Preview?(Rings(N)>0||(N>=0&&N<Count&&!*Steps[N].Path)):M->IsSchematicPurchased(OrderClass(2));
 if(!Preview&&Installed&&!bRiftInstalled&&Platform.IsValid()&&SiteRift==0&&SiteStage>0){
  BeginSiteMotion(1);
  UE_LOG(LogHighwater,Display,TEXT("Outpost commissioned Rift I"));
 }
 bRiftInstalled=!Preview&&Installed;
 if(W->GetNetMode()!=NM_DedicatedServer)AOutpostCampaignFoundation::SetCampaignMarker(W,B->SitePoint(FVector(2181,-356,208)));
 if(!Preview)if(auto* State=W->GetGameState<AFGGameState>()){
  if(!State->IsTradingPostBuilt())State->SetIsTradingPostBuilt(true);
  if(State->IsSpaceElevatorBuilt()!=Installed)State->SetIsSpaceElevatorBuilt(Installed);
 }
 if(!Preview&&Installed&&!B->bRiftStorySent){
  if(auto* Story=AFGStorySubsystem::Get(W)){
   Story->OnSpaceElevatorFullyBuilt();
   B->bRiftStorySent=true;
   UE_LOG(LogHighwater,Display,TEXT("Rift I credited as built Space Elevator"));
  }
 }
 if(!Preview&&Intro&&!Intro->HasTradingpostBeenBuilt()){
  Intro->TradingPostWasBuilt();
  if(!Intro->HasTradingpostBeenBuilt())
   if(auto* Built=FindFProperty<FBoolProperty>(Intro->GetClass(),TEXT("mTradingPostBuilt")))Built->SetPropertyValue_InContainer(Intro,true);
 }
 if(Platform.IsValid()){
  const int Burners=Preview?HWIntegratedBurners(6):HWIntegratedBurners(HWTraining(W));
  if (Burners || !B->OutpostBurners.IsEmpty())
   AOutpostCampaignFoundation::InstallBurners(Platform.Get(),FTransform(B->SiteRotation(),B->Site),EnsureDesk(true),B->OutpostBurners,Burners);
 }
 const int Tier=Rings(N);
 if(Preview){
  if(RiftPhases.IsValidIndex(Tier)&&G->GetTargetGamePhase()!=RiftPhases[Tier]){
   if(auto* Target=FindFProperty<FObjectPropertyBase>(G->GetClass(),TEXT("mTargetGamePhase")))
    Target->SetObjectPropertyValue_InContainer(G,RiftPhases[Tier]);
   if(auto* Paid=FindFProperty<FArrayProperty>(G->GetClass(),TEXT("mTargetGamePhasePaidOffCosts")))
    Paid->ContainerPtrToValuePtr<FBill>(G)->Reset();
  }
  return;
 }
 if(Tier>0&&RiftPhases.IsValidIndex(Tier)&&G->GetCurrentGamePhase()==RiftPhases[Tier-1]&&G->GetTargetGamePhase()!=RiftPhases[Tier]){
  // Old saves may still target the next original phase. Preserve any
  // existing payment and never move a completed campaign backwards.
  if(auto* Paid=FindFProperty<FArrayProperty>(G->GetClass(),TEXT("mTargetGamePhasePaidOffCosts"));Paid&&Paid->ContainerPtrToValuePtr<FBill>(G)->IsEmpty())
   if(auto* Target=FindFProperty<FObjectPropertyBase>(G->GetClass(),TEXT("mTargetGamePhase")))
    Target->SetObjectPropertyValue_InContainer(G,RiftPhases[Tier]);
 }
 if(N==1&&HWTraining(W)<6)return;
 if(N>2&&!Installed)return;
 if(!Preview&&ResumeCustomShipmentMotion())return;
 if(!Current||W->GetTimeSeconds()-SiteDeploy<RiftSeconds(SiteRift))return;
 if(Current->Action==EFactoryShipmentAction::Order)return;
 const bool Hub=Current->Action==EFactoryShipmentAction::None;
 if(Hub){
  auto* Target=Current->Gate.Get();
  if(!Target)return;
  if(!M->IsSchematicPurchased(Target)){
   if(!B->AcceptedByTarget.IsEmpty())for(const auto& Cost:UFGSchematic::GetCost(Target)){
    const FString Key=AHWLogbook::CreditKey(Current->Id,Cost.ItemClass.Get());
    int* Balance=B->AcceptedByTarget.Find(Key);
    if(!Balance||*Balance<=0)continue;
    auto Paid=[&](){for(const auto& C:M->GetPaidOffCostFor(Target))if(C.ItemClass==Cost.ItemClass)return C.Amount;return 0;};
    const int Before=Paid();
    FBill Offer={FItemAmount(Cost.ItemClass,*Balance)};
    M->PayOffOnSchematic(Target,Offer);
    *Balance-=FMath::Max(0,Paid()-Before);
    if(*Balance<=0)B->AcceptedByTarget.Remove(Key);
   }
   return;
  }
  if(N<=2)SitePulse=-100.;
  else{SitePulse=W->GetTimeSeconds();AnimateSite();}
 }else{
  if(!RiftPhases.IsValidIndex(Current->PhaseSlot)||!RiftPhases[Current->PhaseSlot])return;
  auto* Goal=RiftPhases[Current->PhaseSlot].Get();
  if(G->GetCurrentGamePhase()!=Goal){
   if(!RiftLaunch||G->GetTargetGamePhase()!=Goal||!G->ReadyToGoToNextGamePhase())return;
   if(!G->UpdateCurrentGamePhase(Goal,true))return;
  }
  RiftLaunch=false;
  if(Current->PhaseSlot==0&&bRiftInstalled&&SiteRift==1){
   SitePulse=W->GetTimeSeconds();
   if(Platform.IsValid())Platform->SharedSite->PulseRift(float(SitePulse));
  }
  else BeginSiteMotion(Current->Motion);
 }
 if(!B->AdvanceGuide(Guide,Current->Id))return;
 SiteRefresh=0;SiteRested=false;
 if(N==1&&Intro&&!Intro->ShouldSkipOnboarding()){UnlockChime();Queue(TEXT("Exp1"));}
 if(N>1)Queue(FString::Printf(TEXT("Exp%d"),N));
 UE_LOG(LogHighwater,Display,TEXT("Native delivery %s"),*Current->Title.ToString());
}

bool UHighwaterWorld::IsSitePreview() const{return VisualOrder||Expedition::WalkPreview();}

bool UHighwaterWorld::CanSubmitCustomShipment() const
{
 const double Now=GetWorld()->GetTimeSeconds();
 return bRiftInstalled&&Platform.IsValid()&&Book.IsValid()&&!Book->CustomMotionClip&&
        !Platform->SharedSite->HasMotionClip()&&Now-SiteDeploy>=RiftSeconds(SiteRift)&&Now-SitePulse>=7.2;
}

bool UHighwaterWorld::ResumeCustomShipmentMotion()
{
 auto* Ledger=Book.Get();
 if(!Ledger||!Ledger->HasAuthority()||!Ledger->CustomMotionClip)return false;
 if(!Platform.IsValid())return true;
 auto* Rig=Platform->SharedSite.Get();
 if(Rig->HasMotionClip()){
  bCustomMotionPlaying=true;
  return true;
 }
 if(!bCustomMotionPlaying){
  bCustomMotionPlaying=Rig->PlayMotionClip(Ledger->CustomMotionClip,Ledger->CustomMotionElapsed);
  return true;
 }
 bCustomMotionPlaying=false;
 Ledger->CustomMotionClip=0;
 Ledger->CustomMotionElapsed=0.f;
 return false;
}

bool UHighwaterWorld::PayCustomShipment(const FHighwaterGuideRow& Row,UFGInventoryComponent* Inventory)
{
 if(!IsValid(Inventory)||Inventory->GetWorld()!=GetWorld()||!Inventory->HasAuthority())return false;
 return SettleCustomShipment(Row,[Inventory](TSubclassOf<UFGItemDescriptor> Item,int32 Due)
 {
  const int32 Before=Inventory->GetNumItems(Item);
  const int32 Offered=FMath::Min(Due,Before);
  if(Offered<=0)return 0;
  Inventory->Remove(Item,Offered);
  return FMath::Clamp(Before-Inventory->GetNumItems(Item),0,Offered);
 });
}

bool UHighwaterWorld::SettleCustomShipment(const FHighwaterGuideRow& Row,
 TFunctionRef<int32(TSubclassOf<UFGItemDescriptor>,int32)> Accept)
{
 auto* Ledger=Book.Get();
 if(!Ledger||!Ledger->HasAuthority()||!Ledger->BoundPlan.Matches(ActivePlan)||Ledger->bOutpostPacked||
    Ledger->CustomMotionClip||bPayingCustomShipment||Guide.Find(Ledger->GuideTarget)!=&Row||
    Row.Action!=EFactoryShipmentAction::Order)return false;
 TGuardValue<bool> Guard(bPayingCustomShipment,true);
 bool Complete=true;
 for(const auto& Item:Row.Cost){
  const FString Key=AHWLogbook::CreditKey(Row.Id,Item.ItemClass.Get());
  int32 Paid=Ledger->AcceptedByTarget.FindRef(Key);
  const int32 Due=FMath::Max(0,Item.Amount-Paid);
  const int32 Accepted=Due>0?FMath::Clamp(Accept(Item.ItemClass,Due),0,Due):0;
  if(Accepted){
   Paid+=Accepted;
   Ledger->AcceptedByTarget.Add(Key,Paid);
  }
  Complete&=Paid==Item.Amount;
 }
 if(!Complete||!Ledger->AdvanceGuide(Guide,Row.Id))return false;
 Ledger->CustomMotionClip=Row.Motion;
 Ledger->CustomMotionElapsed=0.f;
 ResumeCustomShipmentMotion();
 SiteRefresh=0;
 SiteRested=false;
 if(!Ledger->CampaignEventSource.IsValid())Ledger->CampaignEventSource=FGuid::NewGuid();
 if(auto* Coordinator=GetWorld()->GetSubsystem<UFactoryWorldPlan>()){
  FFactoryCommittedEvent Event;
  Event.Id=Row.Order;Event.Source=Ledger->CampaignEventSource;Event.Transaction=FGuid::NewGuid();
  Coordinator->PublishCommitted(Event);
 }
 return true;
}

bool UHighwaterWorld::OpenOutpost(APlayerController* PC,int Desk)
{
 auto* Player=Cast<AFGPlayerController>(PC);
 auto* UI=Player?Player->GetGameUI():nullptr;
 if(!UI||UI->HasActiveInteractWidget()||!Book.IsValid())return false;
 const bool Hub=Desk==1;
 const int Order=Expedition::WalkPreview()?ShotIndex:Book->Expedition;
 const auto* Current=Guide.Find(Book->GuideTarget);
 if(!Expedition::WalkPreview()&&!Hub&&Current&&Current->Action==EFactoryShipmentAction::Order){
  if((PC->HasAuthority()&&TargetDesk(PC,false)!=Desk)||!CanSubmitCustomShipment())return false;
  if(auto* Character=Cast<AFGCharacterPlayer>(PC->GetPawn()); PC->HasAuthority()&&Character)
   PayCustomShipment(*Current,Character->GetInventory());
  bBoard=true;DeskOpen=true;SiteRefresh=0;
  return true;
 }
 if(!Hub&&(!RiftPhases.IsValidIndex(Expedition::Rings(Order))||Order>=Expedition::Count||
    (!Expedition::WalkPreview()&&!bRiftInstalled)))return false;
 return AOutpostCampaignFoundation::OpenTerminal(PC,EnsureDesk(Hub),Hub);
}
void UHighwaterWorld::SiteOrder(APlayerController* PC,bool Send,bool Auto)
{
 using namespace Expedition;
 auto* W=GetWorld();
 auto* P=PC?Cast<AFGCharacterPlayer>(PC->GetPawn()):nullptr;
 auto* M=AFGSchematicManager::Get(W);
 auto* G=AFGGamePhaseManager::Get(W);
 if(!M||!G||!Book.IsValid()||(!Auto&&(!P||!P->GetInventory())))return;
 const bool Preview=WalkPreview();
 auto* B=Book.Get();int32 S=Preview?ShotIndex:B->Expedition;
 if(!Preview&&S>2&&!bRiftInstalled)S=2;
 // Show the actual next phase bill at the outdoor terminal during inspection.
 if(Preview&&ActiveDesk==2)while(S<Count&&*Steps[S].Path)++S;
 if(S<0||S>Count)return;
 if(!Preview&&S>=2&&ActiveDesk==1&&BrowseSite&&!Auto){
  BrowseSite=false;
  TArray<TSubclassOf<UFGSchematic>> Choices;
  M->GetAvailableNonPurchasedSchematicsOfTypes({ESchematicType::EST_Milestone},Choices);
  const int Tier=1+Rings(S);
  Choices.RemoveAll([&](TSubclassOf<UFGSchematic> C){
   if(!C||UFGSchematic::GetTechTier(C)>Tier||UFGSchematic::GetCost(C).IsEmpty())return true;
   if(C==OrderClass(1)||C==OrderClass(2))return true;
   for(const auto& Row:Steps)if(C->GetPathName()==Row.Path)return true;
   return C->GetName().StartsWith(TEXT("HWHub"));
  });
  Choices.Sort([](TSubclassOf<UFGSchematic> A,TSubclassOf<UFGSchematic> D){
   int X=UFGSchematic::GetTechTier(A),Y=UFGSchematic::GetTechTier(D);
   return X==Y?A->GetName()<D->GetName():X<Y;
  });
  int Next=Choices.IndexOfByKey(SideOrder)+1;
  SideOrder=Choices.IsValidIndex(Next)?Choices[Next].Get():nullptr;
  Send=false;
 }
 bool Side=SideOrder&&!Auto;
 if(S==Count&&!Side){
  SiteText=TEXT("RIFT VIII   /   Alignment complete\nIndustrial orders at the Outpost desk");
  if(Preview)SiteText=ActiveDesk==1?TEXT("Outpost complete\nEnd   Replay the data cassette\nHome   Return to the landing platform"):TEXT("Rift VIII   /   Alignment\nInsert   Replay deployment\nPage Down   Previous stage");
  DeskText=SiteText;if(ActiveDesk==1&&!Preview)DeskText+=TEXT("\nShift + F8   Cycle orders");DeskProgress=1.f;return;
 }
 const auto* Row=Guide.Find(Preview?AHWLogbook::GuideId(S):B->GuideTarget);
 if(!Row)return;
 const bool Custom=Row->Action==EFactoryShipmentAction::Order;
 const bool AtHub=Side||Row->Action==EFactoryShipmentAction::None;
 const FString Title=Row->Title.ToString();
 SiteText=Title+TEXT("\n");
 if(!S){
  auto* Intro=AFGTutorialIntroManager::Get(W);
  auto* Current=Intro?Intro->GetCurrentOnboardingStep():nullptr;
  if(Current&&!Intro->GetIsTutorialCompleted()&&Current->LegacyID>=EIntroTutorialSteps::ITS_INTRO&&Current->LegacyID<EIntroTutorialSteps::ITS_HUB){
   SiteText+=Current->Title.ToString();
   if(!Current->Objectives.IsEmpty())SiteText+=TEXT("\n")+Current->Objectives[0].ToString();
  }else SiteText+=TEXT("Build Gun  /  Production  /  Field Workshop\nDeploy 1 Outpost Kit on clear ground.");
  return;
 }
 UClass* Target=Side?SideOrder.Get():Row->Gate.Get();
 if(!Side&&S==1){
  Target=HWLesson(FMath::Min(6,HWTraining(W)+1));
  SiteText=TEXT("INDUCTION   /   ")+UFGSchematic::GetSchematicDisplayName(Target).ToString()+TEXT("\n");
 }
 if(Side)SiteText=TEXT("WORKS   /   ")+UFGSchematic::GetSchematicDisplayName(Target).ToString()+TEXT("\n");
 FBill Bill;
 UFGGamePhase* Phase=nullptr;
 if(Target){
  Bill=UFGSchematic::GetCost(Target);
 }else if(RiftPhases.IsValidIndex(Row->PhaseSlot)){
  Phase=RiftPhases[Row->PhaseSlot];
  Bill=Phase->mCosts;
 }else Bill=Row->Cost;
 if(Bill.IsEmpty()){SiteText+=TEXT("Waiting for contract data");return;}
 if(!Side&&!AtHub&&!Custom){
  auto* Sphere=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C"));
  if(!Sphere){SiteText+=TEXT("Missing sphere descriptor");return;}
  if(!Bill.ContainsByPredicate([&](const FItemAmount& V){return V.ItemClass==Sphere;}))Bill.Emplace(Sphere,1);
 }
 bool Near=DeskOpen&&ActiveDesk==(AtHub?1:2);
 const bool SiteCycling=W->GetTimeSeconds()-SitePulse<7.2||W->GetTimeSeconds()-SiteDeploy<RiftSeconds(SiteRift);
 if(SiteCycling)Send=false;
 int64 Supplied=0,Needed=0;
 if(Auto&&AtHub)return;
 auto* Inv=Auto?FOutpostDelivery::LinkedInventory(W,B->RiftFeed.Get(),B->Site,3500.):P->GetInventory();
 if(!Inv)return;
 if(Auto)Near=true;
 if(Custom&&!Side&&Send&&Near&&!SiteCycling){
  if(CanSubmitCustomShipment())PayCustomShipment(*Row,Inv);
  return;
 }
 // A linked crate and the stock shipment UI share the same payment ledger.
 const int32 ShipmentIndex=Row->PhaseSlot;
 const bool Shipment=!Preview&&!AtHub&&RiftPhases.IsValidIndex(ShipmentIndex)&&G->GetTargetGamePhase()==RiftPhases[ShipmentIndex];
 TArray<FRemainingPhaseCost> Remaining;
 if(Shipment)G->GetRemainingPhaseCosts(Remaining);
 // Use the same payment ledger as the HUB.
 const bool NativeBill=!Preview&&Target&&!M->IsSchematicPurchased(Target);
 const FBill Credits=NativeBill?M->GetPaidOffCostFor(Target):FBill();
 bool Done=true;
 for(auto& Cost:Bill){
  if(!Cost.ItemClass||Cost.Amount<1){Done=false;continue;}
  const FString Key=AHWLogbook::CreditKey(Side?AHWLogbook::OrderId(Target):Row->Id,Cost.ItemClass.Get());
  int32 Paid=NativeBill&&!Side?0:B->AcceptedByTarget.FindRef(Key);
  if(NativeBill){
   for(const auto& Credit:Credits)if(Credit.ItemClass==Cost.ItemClass)Paid+=Credit.Amount;
  }
  if(Shipment){
   if(Paid>0){
    const int32 Moved=G->PayOffOnTargetGamePhase(FItemAmount(Cost.ItemClass,Paid));
    if(Moved>0){
     if(int32* Balance=B->AcceptedByTarget.Find(Key)){
      *Balance-=FMath::Min(Moved,*Balance);
      if(*Balance<=0)B->AcceptedByTarget.Remove(Key);
     }
     Remaining.Reset();
     G->GetRemainingPhaseCosts(Remaining);
    }
   }
   const auto* Due=Remaining.FindByPredicate([&](const FRemainingPhaseCost& V){return V.ItemClass==Cost.ItemClass;});
   Paid=Due?Due->TotalCost-Due->RemainingCost:Cost.Amount;
   if(Near&&Send&&Paid<Cost.Amount)
    Paid+=FOutpostDelivery::PayNative(Cast<AFGBuildableSpaceElevator>(EnsureDesk(false)),Inv,
     RiftPhases[ShipmentIndex],Cost.ItemClass);
  }
  Supplied+=Paid;Needed+=Cost.Amount;
  Done&=Paid>=Cost.Amount;
  SiteText+=FString::Printf(TEXT("%s   %d / %d\n"),*UFGItemDescriptor::GetItemName(Cost.ItemClass).ToString(),Paid,Cost.Amount);
 }
 if(Auto)return;
 const FVector Destination=B->SitePoint(FVector(AtHub?2181.:-3379.,AtHub?-356.:-592.,155.))-P->GetActorLocation();
 const FString Directions=FString::Printf(TEXT("%s    %.0f m    E %+.0f   S %+.0f"),AtHub?TEXT("HUB desk"):TEXT("Rift intake"),Destination.Size()/100,Destination.Y/100,Destination.X/100);
 if(Preview&&!ActiveDesk)SiteText=TEXT("Outpost upgrades   /   Desk inside the HUB wing\nRift phases   /   Far side of the workshop pads\n\n")+SiteText;
 if(Preview&&Near&&UHWOutpostOptions::PhaseControls(W))SiteText+=AtHub?TEXT("F5   Simulate Outpost delivery"):TEXT("F5   Simulate Rift shipment");
 else SiteText+=Near?TEXT("Use the terminal to deliver parts"):Directions;
 if(!Side&&S==1&&HWTraining(W)<5)SiteText+=TEXT("\nNext   ")+UFGSchematic::GetSchematicDisplayName(HWLesson(HWTraining(W)+2)).ToString();
 else if(!Side)if(const auto* Next=Guide.Find(Guide.Next(Row->Id)))SiteText+=TEXT("\nNext   ")+Next->Title.ToString();
 if(!Preview&&!Side&&S>=2)SiteText+=FString(TEXT("\n"))+HWRouteHint(S,M);
 if(!Preview&&S>=2&&(ActiveDesk==1||!ActiveDesk))SiteText+=TEXT("\nShift + F8   Cycle industrial orders");
 if(!Preview&&S>=3&&!AtHub)SiteText+=B->RiftFeedIdentity.IsBound()||IsValid(B->RiftFeed)?TEXT("\nAlt + F5   Disconnect Rift storage"):TEXT("\nAlt + F5   Link targeted storage");
 if(!Auto&&ActiveDesk){
  DeskProgress=Needed?float(Supplied)/float(Needed):0.f;
  DeskText=SiteText;
  if(!Near){
   DeskText=ActiveDesk==1?TEXT("Deliver the next phase at the outdoor Rift console.\n\n"):TEXT("Complete the next upgrade inside the Outpost.\n\n");
   DeskText+=Title+TEXT("\n")+Directions;
   if(!Preview&&ActiveDesk==1&&S>=3)DeskText+=TEXT("\n\nShift + F8   Cycle industrial orders");
  }
  if(SiteCycling)DeskText=FString(W->GetTimeSeconds()-SitePulse<7.2?TEXT("Transferring data to the cassette"):TEXT("Rift upgrade in progress"))+TEXT("\n\nNext order\n")+Title;
 }
 if(Preview){
  if(Send&&Near&&!SiteCycling){
   if(AtHub){SitePulse=W->GetTimeSeconds();AnimateSite();}
   else BeginSiteMotion(Row->Motion);
   ShotIndex=S+1;SiteRested=false;SiteRefresh=0;
   UE_LOG(LogHighwater,Display,TEXT("Rift walk simulated %s"),*Title);
  }
  return;
 }
 if(Shipment){
  if(Send&&Near&&Done&&G->ReadyToGoToNextGamePhase())RiftLaunch=true;
  return;
 }
}
// Only the isolated walk map may simulate shipments. Campaign controls drive
// the rig with a transient display index, never the logbook or phase manager.
bool UHighwaterWorld::PollPhaseControls(APlayerController* PC,int32& DisplayOrder,bool Walk)
{
  // Interacting with a live terminal exits the visual override, even if
  // controls remain enabled. The next preview starts at the paid tier.
  const bool Enabled=UHWOutpostOptions::PhaseControls(GetWorld())&&(Walk||!ActiveDesk||!DeskUseActive(PC));
  const double Now=GetWorld()->GetTimeSeconds();
  const int Orders[]={1,9,14,18,21,23,25,27,28};
  const int Keys=(PC->IsInputKeyDown(EKeys::PageUp)?1:0)|(PC->IsInputKeyDown(EKeys::PageDown)?2:0)|
    (PC->IsInputKeyDown(EKeys::Home)?4:0)|(PC->IsInputKeyDown(EKeys::End)?8:0)|(PC->IsInputKeyDown(EKeys::Insert)?16:0)|(PC->IsInputKeyDown(EKeys::F10)?32:0);
  const int Pressed=(!Enabled||PC->bShowMouseCursor)?0:Keys&~PhaseKeyMask;
  PhaseKeyMask=Keys;
  if(!Enabled){
   SiteQueued=-1;SiteSequence=false;
   if(!Walk&&VisualOrder){
    VisualOrder=0;
    SiteDeploy=SitePulse=-100.;
    SiteStage=Book->Expedition;
    BuildSite(SiteStage,Book->Site);
    SiteNext=SiteFrom=SiteRift;
    SiteRested=false;
    MoveSite(Now);
   }
   return false;
  }
  if(!Walk&&!VisualOrder){
   if(Pressed&&SiteRift==0&&!(Pressed&(1|8|32)))return false;
   if(!Pressed||SiteStage!=Book->Expedition||Now<SiteDeploy+RiftSeconds(SiteRift))return false;
   if(Pressed&8){SitePulse=Now;SiteRested=false;AnimateSite();}
   if(!(Pressed&~8))return false;
   VisualOrder=SiteStage;
  }
  const int Prior=FMath::Max(Expedition::Rings(DisplayOrder),(!Walk&&bRiftInstalled&&DisplayOrder<=8)?1:0);
  // Queue an absolute destination. Never interrupt a live deployment, even
  // if several presses arrive during the lock release or final discharge.
  constexpr int ResetDeck=-2,ReplayTier=-3;
  if(Pressed&(4|32)){
   SiteSequence=(Pressed&32)!=0;
   SiteQueued=ResetDeck;
  }else if(Pressed&16){
   SiteSequence=false;
   SiteQueued=ReplayTier;
  }else if((Pressed&3)||(Walk&&RiftLaunch)){
   SiteSequence=false;
   const int Start=SiteQueued>=0?SiteQueued:Prior;
   SiteQueued=FMath::Clamp(Start+((Pressed&2)?-1:1),0,8);
  }
  if(Walk)RiftLaunch=false;
  const bool Ready=SiteStage==DisplayOrder&&Now>=SiteDeploy+RiftSeconds(SiteRift)+(SiteRift==8?6.:0.);
  if(Ready){
   int Level=Prior;
   if(SiteQueued==ResetDeck){
    Level=0;SiteQueued=-1;
   }else if(SiteQueued==ReplayTier){
    Level=FMath::Max(0,Prior-1);
    SiteQueued=Prior>0?Prior:-1;
   }else if(SiteQueued>=0){
    Level+=FMath::Clamp(SiteQueued-Prior,-1,1);
    if(Level==SiteQueued)SiteQueued=-1;
   }else if(SiteSequence&&Now>=SiteDeploy+RiftSeconds(SiteRift)+1.){
    if(Prior<8)++Level;else SiteSequence=false;
   }
   if(Level!=Prior){
    DisplayOrder=Orders[Level];
    SiteRefresh=0;
    BeginSiteMotion(Level);SitePulse=-100.;SiteFrom=SiteRift;
    UE_LOG(LogHighwater,Display,TEXT("Rift preview requested tier %d"),Level);
   }
  }
  if(Now>=SiteDeploy&&SiteStage!=DisplayOrder){
   SiteStage=DisplayOrder;BuildSite(SiteStage,Book->Site);
  }
  if(Pressed&8){SitePulse=Now;SiteRested=false;AnimateSite();}
  return true;
}

void UHighwaterWorld::PollSite(APlayerController* PC)
{
 if(!PC||!PC->GetPawn())return;
 const bool Remote=GetWorld()->GetNetMode()==NM_Client;
 if(Remote&&!Book.IsValid())for(TActorIterator<AHWLogbook> It(GetWorld());It;++It){Book=*It;break;}
 if(!Book.IsValid())return;
 auto* W=GetWorld();auto* B=Book.Get();
 bool Held=PC->IsInputKeyDown(EKeys::F5);
 bool Send=Held&&!SiteHeld&&!PC->bShowMouseCursor&&B->Expedition>0;SiteHeld=Held;
 const bool Walk=Expedition::WalkPreview();
 if(!Remote&&W->GetTimeSeconds()>=NextOutpostMenu){
  NextOutpostMenu=W->GetTimeSeconds()+.75;MaintainOutpostMenu();
  HWObjective(Walk?ShotIndex==0:(B->bOutpostPacked||B->Expedition==0),Walk?ShotIndex>=8:bRiftInstalled);
  if(Walk&&ShotIndex>0)if(auto* RM=AFGRecipeManager::Get(W)){
   for(UClass* Plan:{UHWPlaceFieldCrusher::StaticClass(),UHWPlaceFieldFurnace::StaticClass(),UHWPlaceFieldPress::StaticClass()})
    if(!RM->GetAllAvailableRecipes().Contains(Plan))RM->AddAvailableRecipe(Plan);
  }
 }
 if(B->bOutpostPacked){
  SiteText=TEXT("Outpost packed. Build Gun / Production / Field Workshop / Outpost");
  return;
 }
 if((Walk?ShotIndex:B->Expedition)>0&&W->GetTimeSeconds()>=NativeCheck){
  if(auto* FPC=Cast<AFGPlayerController>(PC))if(auto* UI=FPC->GetGameUI()){
   auto Stack=UI->GetInteractWidgetStack();
   if(!Stack.IsEmpty()&&IsValid(Stack.Last())&&Stack.Last()->GetClass()->GetName()==TEXT("BPW_SpaceElevator_C")){
    auto* Phases=AFGGamePhaseManager::Get(W);
    const int32 Target=Phases?RiftPhases.IndexOfByKey(Phases->GetTargetGamePhase()):INDEX_NONE;
    HWFitRiftList(Stack.Last(),Target==INDEX_NONE?FMath::Clamp(Expedition::Rings(Walk?ShotIndex:B->Expedition)+1,1,8):Target+1);
   }
  }
  NativeCheck=W->GetTimeSeconds()+.25;
  if(Remote||Walk)SyncOutpost(PC,Walk);
 }
 const bool Inspect=!Remote&&!Walk&&B->Expedition>0&&Platform.IsValid()&&PollPhaseControls(PC,VisualOrder,false);
 if((Walk?ShotIndex:B->Expedition)>0&&!SiteLens.IsValid()){
  const FTransform Frame(B->SiteRotation(),B->Site);
  const FVector Local=Frame.InverseTransformPosition(PC->GetPawn()->GetActorLocation());
  const int8 Location=TargetDesk(PC,Walk);
  if(ActiveDesk!=Location){
   ActiveDesk=Location;DeskOpen=Walk&&Location!=0;SiteRefresh=0;SideOrder=nullptr;BrowseSite=false;
   if(Location)bBoard=false;
   if(Walk)UE_LOG(LogHighwater,Display,TEXT("Rift walk terminal %d at %s"),int(Location),*Local.ToString());
  }
 }
 UpdateDeskInput(PC);
 const bool Use=DeskUseActive(PC);
 LastDeskPoll = W->GetRealTimeSeconds();
 const bool Interact=Use&&!SiteUseHeld&&!PC->bShowMouseCursor;
 SiteUseHeld=Use;
 if(Remote){
  if(auto* Player=Cast<AFGPlayerController>(PC))
   if(auto* R=Player->GetRemoteCallObjectOfClass<UHWWorkshopRemote>()){
    if(ActiveDesk&&Interact)R->ServerOutpostDesk(ActiveDesk);
    if(Send&&(PC->IsInputKeyDown(EKeys::LeftAlt)||PC->IsInputKeyDown(EKeys::RightAlt)))R->ServerToggleRiftStorage();
   }
  return;
 }
 if(ActiveDesk&&Interact){
  if(OpenOutpost(PC,ActiveDesk)){Send=false;return;}
 }
 if(Inspect){MoveSite(W->GetTimeSeconds());return;}
 if(Walk&&ShotIndex>0){
  Send=Send&&UHWOutpostOptions::PhaseControls(W);
  // First-person inspection in the isolated test map. Never grant campaign unlocks.
  const double Now=W->GetTimeSeconds();
  // Opt-in unattended check in the disposable walk world only.
  if(FParse::Param(FCommandLine::Get(),TEXT("RiftDeskCheck"))&&Now>19.){
   const int Step=FMath::Clamp(int((Now-19.)/2.),0,4);
   if(Step>=4){
    if(!FParse::Param(FCommandLine::Get(),TEXT("RiftForgeCheck"))){FPlatformMisc::RequestExit(false);return;}
    // Exercise the actual installed meshes and effects in the disposable walk map.
    // Hold each shot for lighting history and a full generation of airborne sparks.
    struct FProof {int Order;double Fraction;FVector View,Focus;};
    static const FProof Shots[]={
     {9,1.,{4540,354,860},{3030,0,275}},
     {9,1.,{-7920,1750,5830},{-995,0,0}},
     {9,.67,{1100,546,962},{0,0,310}},
     {14,.801,{921,412,769},{0,0,570}},
     {18,.851,{1208,622,1170},{0,0,830}},
     {21,.49,{-8280,2540,3680},{-1100,0,470}},
     {21,.806,{-1350,730,1710},{0,0,1240}},
     {23,.863,{-2710,985,3285},{0,0,2380}},
     {25,.789,{-4780,2390,8840},{0,0,7830}},
     {25,1.,{-8430,2470,4360},{-900,0,1580}},
     {27,.489,{-6080,3070,15980},{0,0,14200}},
     {28,.309,{-10350,-3550,4100},{-1100,0,2720}},
     {28,.81,{-7940,3110,25940},{0,0,23600}},
     {28,1.,{-14900,5920,5820},{-1050,0,4370}},
     {28,1.,{-46500,28600,31900},{0,0,15500}}
    };
    if(FScreenshotRequest::IsScreenshotRequested())return;
    const int Index=ReelFrame-4;
    if(Index<0||Index>=int(UE_ARRAY_COUNT(Shots))){FPlatformMisc::RequestExit(false);return;}
    const auto& Shot=Shots[Index];
    if(!SiteLens.IsValid())SiteLens=W->SpawnActor<ACameraActor>();
    if(ShotTime<=0.){
     ShotIndex=SiteStage=Shot.Order;BuildSite(Shot.Order,B->Site);
     SiteFrom=SiteRift-1;SiteNext=SiteRift;SitePulse=-100.;
     SiteLens->SetActorLocationAndRotation(B->Site+Shot.View,(Shot.Focus-Shot.View).Rotation());
     SiteLens->GetCameraComponent()->SetFieldOfView(63);
     PC->bAutoManageActiveCameraTarget=false;PC->SetViewTarget(SiteLens.Get());
     ShotTime=Now+1.25;
    }
    SiteDeploy=Now-Shot.Fraction*RiftSeconds(SiteRift);
    SiteRested=false;MoveSite(Now);
    if(Now>=ShotTime){
     FString File=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/FString::Printf(TEXT("Forge%02d.png"),Index));
     FScreenshotRequest::RequestScreenshot(File,false,false);
     UE_LOG(LogHighwater,Display,TEXT("RiftForge shot %d %s"),Index,*File);
     ++ReelFrame;ShotTime=0.;
    }
    return;
   }
   if(ReelFrame==Step){
    ++ReelFrame;
    auto* UI=CastChecked<AFGPlayerController>(PC)->GetGameUI();
    if(Step==0){
     if(auto* Manager=AFGSchematicManager::Get(W)){
      for(int I=0;I<=6;++I){
       auto* Card=HWLesson(I);
       FString Plans;
       for(auto* Reward:UFGSchematic::GetUnlocks(Card))if(auto* Grant=Cast<UFGUnlockRecipe>(Reward))
        for(auto Plan:Grant->GetRecipesToUnlock())if(Plan)Plans+=TEXT(" ")+Plan->GetName();
       UE_LOG(LogHighwater,Display,TEXT("Induction %d %s paid=%d grants=%s"),I,*UFGSchematic::GetSchematicDisplayName(Card).ToString(),int(Manager->IsSchematicPurchased(Card)),*Plans);
      }
      if(FParse::Param(FCommandLine::Get(),TEXT("RiftGuidedCheck"))){
       const int Initial=HWTraining(W);
       int Valid=0;
       for(int I=1;I<=6;++I){
        if(HWTraining(W)!=I-1)break;
        Manager->GiveAccessToSchematic(HWLesson(I),Cast<AFGCharacterPlayer>(PC?PC->GetPawn():nullptr));
        if(HWTraining(W)==I)++Valid;
       }
       UE_LOG(LogHighwater,Display,TEXT("RiftDeskCheck guided initial=%d delivered=%d"),Initial,Valid);
      }
      auto* First=Expedition::OrderClass(2);
      int Reflections=0,Checked=0,Faults=0;
      auto CheckCost=[&](const FBill& Bill){
       int Units=0;
       for(const auto& Cost:Bill)if(Cost.ItemClass==SphereKind.Get())Units+=Cost.Amount;
       Reflections+=Units;
       if(Units!=1)++Faults;
      };
      CheckCost(UFGSchematic::GetCost(First));
      for(const auto& Phase:RiftPhases)CheckCost(Phase->mCosts);
      for(TActorIterator<AFGItemPickup> It(W);It;++It){
       if(It->IsPickedUp()||It->GetPickupItemClass().Get()!=SphereKind.Get()||!It->GetClass()->GetName().StartsWith(TEXT("BP_WAT2")))continue;
       ++Checked;
       int Metal=0;
       TInlineComponentArray<UStaticMeshComponent*> Pieces(*It);
       for(auto* C:Pieces){
        if(!C->IsRegistered()||!C->IsVisible()||C->bHiddenInGame||!C->bRenderInMainPass)continue;
        UStaticMesh* Shape=C->GetStaticMesh();
        if(Shape&&Shape->GetName().StartsWith(TEXT("SM_Mercer_Ring")))++Faults;
        if(Shape&&Shape==LegacySphere.Get()&&GetNameSafe(C->GetMaterial(0))==TEXT("AlienArtifact_03_Inst"))++Metal;
       }
       if(Metal!=1)++Faults;
      }
      UE_LOG(LogHighwater,Display,TEXT("RiftDeskCheck sphere units=%d wild=%d faults=%d"),Reflections,Checked,Faults);
      TArray<TSubclassOf<UFGSchematic>> Choices;
      Manager->GetAvailableNonPurchasedSchematicsOfTypes({ESchematicType::EST_Milestone},Choices);
      int32 OpenBranches=0;
      for(auto Choice:Choices)if(Choice&&Choice->GetName().StartsWith(TEXT("HWIndustry"))&&Manager->CanSetAsActiveSchematic(Choice))++OpenBranches;
      UE_LOG(LogHighwater,Display,TEXT("RiftDeskCheck selectable industrial branches=%d"),OpenBranches);
      UE_LOG(LogHighwater,Display,TEXT("RiftDeskCheck Rift offered=%d selectable=%d costs=%d feed=%d controls=%d"),
       int(Choices.Contains(First)),int(Manager->CanSetAsActiveSchematic(First)),UFGSchematic::GetCost(First).Num(),
       UFGSchematic::GetCost(Expedition::OrderClass(7)).Num(),int(UHWOutpostOptions::PhaseControls(W)));
     }
    }
    if(Step==0||Step==2){
     if(ActiveDesk==(Step==0?1:2))OpenOutpost(PC,ActiveDesk);
     else UE_LOG(LogHighwater,Warning,TEXT("RiftDeskCheck sight mismatch step %d desk %d"),Step,int(ActiveDesk));
    }
    else if(UI){
     auto Stack=UI->GetInteractWidgetStack();
     UE_LOG(LogHighwater,Display,TEXT("RiftDeskCheck %d stack %d %s"),Step,Stack.Num(),Stack.IsEmpty()?TEXT("none"):*Stack.Last()->GetClass()->GetName());
     if(!Stack.IsEmpty())UI->PopWidget(Stack.Last());
     if(Step==3&&!FParse::Param(FCommandLine::Get(),TEXT("RiftForgeCheck"))){
      // Disposable HWPlay world only. Exercise the same receipt path as a
      // paid contract, after the terminal interaction tests have finished.
      auto* Manager=AFGSchematicManager::Get(W);
      auto* State=W->GetGameState<AFGGameState>();
      if(Manager&&State){
       B->SetGuideIndex(2);
       SyncOutpost(PC,false);
       const bool Before=State->IsSpaceElevatorBuilt();
       Manager->GiveAccessToSchematic(Expedition::OrderClass(2),Cast<AFGCharacterPlayer>(PC?PC->GetPawn():nullptr));
       SyncOutpost(PC,false);
       UE_LOG(LogHighwater,Display,TEXT("RiftDeskCheck elevator before=%d after=%d story=%d hardware=%d"),int(Before),int(State->IsSpaceElevatorBuilt()),int(B->bRiftStorySent),int(bRiftInstalled));
      }
     }
     if(Step==1){
      PC->GetPawn()->SetActorLocation(B->SitePoint(FVector(-3193,-592,230)),false,nullptr,ETeleportType::TeleportPhysics);
      PC->SetControlRotation(FRotator(-12.,B->SiteYaw+180.,0.));
     }
    }
   }
   return;
  }
  PollPhaseControls(PC,ShotIndex,true);
  if(Send&&ActiveDesk&&!DeskOpen){DeskOpen=true;Send=false;SiteRefresh=0;}
  if(Send&&!ActiveDesk)bBoard=true;
  if((ActiveDesk||bBoard)&&(Send||Now>=SiteRefresh)){
   SiteRefresh=Now+.35;
   SiteOrder(PC,Send);
  }
  MoveSite(Now);
  if(ShotTime>0&&Now>=ShotTime){
   UE_LOG(LogHighwater,Display,TEXT("Rift walk pawn %s relative %s view %s"),*PC->GetPawn()->GetName(),*(PC->GetPawn()->GetActorLocation()-B->Site).ToString(),*GetNameSafe(PC->GetViewTarget()));
   ShotTime=0;
  }
  return;
 }
 if(Walk||(FParse::Param(FCommandLine::Get(),TEXT("RiftGallery"))&&FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()).Contains(TEXT("HWPlay")))){
  double Now=W->GetTimeSeconds();
  if(Now<12)return;
  auto ClearEye=[&](FVector Wanted){
   // Keep ridges and rock pillars out of the camera path at every stage.
   const FVector Delta=Wanted-B->Site;
   FCollisionQueryParams Probe(SCENE_QUERY_STAT(RiftTestLens),false,PC->GetPawn());
   if(Platform.IsValid())Probe.AddIgnoredActor(Platform.Get());
   for(int K=0;K<30;++K){
    const FVector Choice=B->Site+Delta.RotateAngleAxis((K%2?1.:-1.)*12.*((K+1)/2),FVector::UpVector);
    bool Open=true;
    for(double Height:{105.,.56*Delta.Z,Delta.Z}){
     for(double Offset:{-1140.,0.,1140.}){
      if(W->LineTraceTestByChannel(B->Site+FVector(0,Offset,Height),Choice,ECC_Visibility,Probe)){Open=false;break;}
     }
     if(!Open)break;
    }
    if(Open)return Choice;
   }
   return Wanted;
  };
  if(FParse::Param(FCommandLine::Get(),TEXT("CoreGallery"))&&ShotIndex==28&&ShotTime>=0&&Now>=ShotTime&&!FScreenshotRequest::IsScreenshotRequested()){
   // Fixed-pose capture uses the same animated joints as a paid order. Isolated QA world only.
   const int Frame=ReelFrame++;
   if(Frame>=4032){FPlatformMisc::RequestExit(false);return;}
   static constexpr int Cuts[]={0,400,800,1200,1600,2000,2608,3296,4032};
   static constexpr int Orders[]={1,9,14,18,21,23,25,27,28};
   int Next=1;while(Frame>=Cuts[Next])++Next;
   const int Offset=Frame-Cuts[Next-1];
   const double T=Offset*.03125-(Next>=7?6.75:3.875);
   const int Order=Orders[T<0.?Next-1:Next];
   if(SiteStage!=Order){
    B->SetGuideIndex(Order);BuildSite(Order,B->Site);SiteStage=Order;
   }
   SiteNext=Next;SiteFoldSeconds=Next>=7?6.4:3.6;SiteDeploy=Now-T;SitePulse=-100.;SiteRested=false;
   const double Tall[]={0.,500.,700.,1000.,1600.,3400.,9600.,18600.,31600.};
   const double Reach[]={0.,1590.,1840.,2160.,5240.,6700.,17250.,31500.,53200.};
   const double D=Reach[Next];
   const FVector Aim=B->Site+FVector(0,0,Tall[Next]*.48+45.);
   static FVector SequenceEye;
   if(!Offset)SequenceEye=ClearEye(Aim+FVector(Next<4?.72*D:-.96*D,(Next<4?.46:.305)*D,Next<=4?.46*D:.23*D));
   const FVector Eye=SequenceEye;
   SiteLens->SetActorLocationAndRotation(Eye,(Aim-Eye).Rotation());
   MoveSite(Now);
   FString File=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/FString::Printf(TEXT("Reel%03d.png"),Frame));
   FScreenshotRequest::RequestScreenshot(File,false,false);
   return;
  }
  if(ReelFrame>0)return;
  if(ShotTime<0&&Now>=-ShotTime){
   FString File=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/FString::Printf(TEXT("Core%02d.png"),ShotIndex));
   FScreenshotRequest::RequestScreenshot(File,false,false);
   UE_LOG(LogHighwater,Display,TEXT("Gallery %s"),*File);
   ShotTime=Now+.4;
  }
  if(ShotTime>=0&&Now>=ShotTime&&!FScreenshotRequest::IsScreenshotRequested()){
   if(ShotIndex>=29){FPlatformMisc::RequestExit(false);return;}
   ++ShotIndex;
   if(FParse::Param(FCommandLine::Get(),TEXT("CoreGallery"))){
    while(ShotIndex<29&&ShotIndex>4&&ShotIndex!=22&&ShotIndex!=26&&ShotIndex!=9&&ShotIndex!=10&&ShotIndex!=11&&ShotIndex!=19&&ShotIndex!=24&&ShotIndex!=14&&ShotIndex!=18&&ShotIndex!=21&&ShotIndex!=23&&ShotIndex!=25&&ShotIndex!=27&&ShotIndex!=28)++ShotIndex;
   }
   ShotTime=-(Now+3.5);
   if(ShotIndex>28){FPlatformMisc::RequestExit(false);return;}
   if(ShotIndex<=28){
    UE_LOG(LogHighwater,Display,TEXT("Preparing gallery view %d"),ShotIndex);
    if(ShotIndex==1){
     // Pick a clear patch in the loaded part of this throwaway world. Never move a real save.
     const FVector Origin=PC->GetPawn()->GetActorLocation();
     if(!Walk)PC->GetPawn()->SetActorHiddenInGame(true);
     FCollisionQueryParams Probe(SCENE_QUERY_STAT(RiftTestFooting),false,PC->GetPawn());
     auto Ground=[&](const FVector& At,FVector& Out){
      FHitResult Hit;
      if(!W->LineTraceSingleByChannel(Hit,At+FVector(0,0,4100),At-FVector(0,0,6700),ECC_Visibility,Probe))return false;
      Out=Hit.ImpactPoint;
      return Hit.ImpactNormal.Z>.91;
     };
     double Best=1.e20;
     // Check both terminals off-axis in the disposable regression map.
     if(Walk&&FParse::Param(FCommandLine::Get(),TEXT("RiftDeskCheck"))&&!FParse::Param(FCommandLine::Get(),TEXT("RiftForgeCheck")))B->SiteYaw=45.;
     B->Site=Origin-FVector(4900,0,0);
     for(int N=0;N<198;++N){
      const FVector Test=Origin+FRotator(0.,137.50776*N,0.).Vector()*(4800.+52.*N);
      FVector Centre;
      if(!Ground(Test,Centre))continue;
      double Score=0.,Above=0.;
      for(int K=0;K<24;++K){
       const FVector TestPoint=Centre+FRotator(0.,30.*K,0.).Vector()*(K<12?1350.:2730.);
       FVector Sample;
       if(!Ground(TestPoint,Sample)){Score+=3000.;continue;}
       const double Change=Sample.Z-Centre.Z;
       Score+=FMath::Abs(Change)+FMath::Max(0.,Change-40.)*5.;
       Above=FMath::Max(Above,Change);
      }
      if(Score>=Best)continue;
      // Sample the exact same rear surface as the player's placement test.
      Expedition::WorkshopFootprint([&](FVector Offset){
       FVector Sample;
       if(!Ground(Centre+B->SiteRotation().RotateVector(Offset),Sample)){Score+=5000.;return true;}
       const double Change=Sample.Z-Centre.Z;
       Score+=.48*FMath::Abs(Change)+FMath::Max(0.,Change-40.)*6.;
       Above=FMath::Max(Above,Change);
       return true;
      });
      if(Score<Best){
       Best=Score;
       B->Site=Centre+FVector(0,0,FMath::Max(Above-21.,OutpostSiteFootprint::DeckRise));
      }
     }
     UE_LOG(LogHighwater,Display,TEXT("Outpost gallery ground %s yaw %.1f"),*B->Site.ToString(),B->SiteYaw);
     if(Walk){
      SiteStage=9;ShotIndex=9;ShotTime=Now+3.;bBoard=false;
      BuildSite(SiteStage,B->Site);MoveSite(Now);
      const FVector Eye=B->SitePoint(FVector(1965.,-289.,211.));
      const FRotator Look=(B->SitePoint(FVector(2181,-356,222))-Eye).Rotation();
      PC->GetPawn()->SetActorLocation(Eye,false,nullptr,ETeleportType::TeleportPhysics);
      PC->SetControlRotation(Look);
      return;
     }
    }
    B->SetGuideIndex(ShotIndex);
    if(ShotIndex<28){
     SiteOrder(PC,false);
     UE_LOG(LogHighwater,Display,TEXT("Rift contract %d: %s"),ShotIndex,*SiteText.Replace(TEXT("\n"),TEXT(" | ")));
    }
    if(!SiteLens.IsValid())SiteLens=W->SpawnActor<ACameraActor>();
    double Heights[]={500,500,700,1000,1600,3400,9600,18600,31600};
    double H=Heights[Expedition::Rings(ShotIndex)];
    double D=FMath::Max(4020.,H*1.68);
    FVector Aim=B->Site+FVector(0,0,H*.46+95.);
    FVector Eye=Aim+FVector(1.03*D,.49*D,ShotIndex<22?2860.:.19*D);
    if(FParse::Param(FCommandLine::Get(),TEXT("CoreGallery"))){
     SiteDeploy=SitePulse=-100.;SiteRested=false;
     if(ShotIndex==1){Aim=B->Site+FVector(-550,0,100);Eye=Aim+FVector(-5850,3900,8500);}
     if(ShotIndex==2){Aim=B->Site+FVector(2110,0,319);Eye=Aim+FVector(-1740,830,480);}
     if(ShotIndex==3){Aim=B->Site+FVector(2173,-158,237);Eye=B->Site+FVector(1711,76,246);}
     if(ShotIndex==4){Aim=B->Site+FVector(-3379,-592,149);Eye=Aim+FVector(498,139,128);}
     if(ShotIndex==9){Aim=B->Site+FVector(0,0,272);Eye=Aim+FVector(1192,580,689);}
     if(ShotIndex==10){Aim=B->Site+FVector(214,0,381);Eye=Aim+FVector(198,57,46);}
     if(ShotIndex==11){Aim=B->Site+FVector(2093,-356,194);Eye=Aim+FVector(-246,156,67);SitePulse=Now-2.68;}
     if(ShotIndex==14){Aim=B->Site+FVector(0,0,351);Eye=Aim+FVector(1460,-431,642);}
     if(ShotIndex==18){Aim=B->Site+FVector(0,0,553);Eye=Aim+FVector(1906,657,840);}
     if(ShotIndex==19){Aim=B->Site+FVector(0,0,630);Eye=Aim+FVector(1206,621,366);SitePulse=Now-.81;}
     if(ShotIndex==21){Aim=B->Site+FVector(0,0,815);Eye=Aim+FVector(2930,822,1460);}
     if(ShotIndex==22){Aim=B->Site+FVector(-340,0,522);Eye=Aim+FVector(-2750,2870,1350);SiteDeploy=Now-5.54;}
     if(ShotIndex==24){Aim=B->Site+FVector(-430,0,1500);Eye=Aim+FVector(-5250,1530,1030);SiteDeploy=Now-6.42;}
     if(ShotIndex==26){Aim=B->Site+FVector(-440,0,1870);Eye=Aim+FVector(-6110,1780,2170);}
     if(ShotIndex==28){SiteDeploy=Now-12.62;}
    }
    if(ShotIndex==1||ShotIndex==23||ShotIndex==24||ShotIndex==25||ShotIndex>=27)Eye=ClearEye(Eye);
    SiteLens->SetActorLocationAndRotation(Eye,(Aim-Eye).Rotation());
    SiteLens->GetCameraComponent()->SetFieldOfView(63);
    SiteLens->GetCameraComponent()->SetConstraintAspectRatio(false);
    PC->bAutoManageActiveCameraTarget=false;PC->SetViewTarget(SiteLens.Get());
   }
  }
 }
 const bool Link=PC->IsInputKeyDown(EKeys::LeftAlt)||PC->IsInputKeyDown(EKeys::RightAlt);
 if(Send&&(PC->IsInputKeyDown(EKeys::LeftControl)||PC->IsInputKeyDown(EKeys::RightControl)||PC->IsInputKeyDown(EKeys::LeftShift)||PC->IsInputKeyDown(EKeys::RightShift)))Send=false;
 if(Send&&Link&&bRiftInstalled){
  ToggleRiftStorage(PC);
  bBoard=true;Send=false;SiteRefresh=0;
 }
 // Alt + F5 only links storage. Manual transactions go through native UI.
 Send=false;
 if(Walk&&(SiteStage!=B->Expedition||(bRiftInstalled&&B->Expedition>0&&SiteRift==0))){
  if(SiteStage<0&&!B->Expedition)bBoard=true;
  if(SiteStage>0&&W->GetTimeSeconds()<SiteDeploy){MoveSite(W->GetTimeSeconds());return;}
  BuildSite(B->Expedition,B->Site);
  SiteStage=B->Expedition;
 }
 if(W->GetTimeSeconds()>=SiteRefresh){
  SiteRefresh=W->GetTimeSeconds()+.75;


  if(bBoard||DeskOpen)SiteOrder(PC,false);

 }
 if(!B->Expedition)return;
 MoveSite(W->GetTimeSeconds());
}

int32 UHighwaterWorld::TargetDesk(APlayerController* PC,bool Walk) const
{
 auto* W=GetWorld();
 auto* B=Book.Get();
 if(!B||B->bOutpostPacked||!Platform.IsValid()||!PC||!PC->GetPawn()||(!Walk&&B->Expedition<1))return 0;
 const FTransform Frame(B->SiteRotation(),B->Site);
 const bool RiftAvailable=SiteRift>0&&(Walk||bRiftInstalled)&&(Walk?ShotIndex:B->Expedition)<Expedition::Count&&
    (SiteFrom>0||W->GetTimeSeconds()>=SiteDeploy+.535*RiftSeconds(1));
 return AOutpostCampaignFoundation::TargetTerminal(PC,Frame,RiftAvailable);
}
AFGBuildable* UHighwaterWorld::EnsureDesk(bool Hub)
{
 if(!Book.IsValid()||Book->bOutpostPacked)return nullptr;
 if(GetWorld()->GetNetMode()==NM_Client)
  return Hub?static_cast<AFGBuildable*>(NativeHub.Get()):static_cast<AFGBuildable*>(NativeRift.Get());
 const FTransform Frame(Book->SiteRotation(),Book->Site);
 if(Hub&&!NativeHub.IsValid())
  NativeHub=Cast<AHWOutpostDesk>(AOutpostCampaignFoundation::SpawnTerminal(GetWorld(),AHWOutpostDesk::StaticClass(),Frame,true,Platform.Get()));
 if(!Hub&&!NativeRift.IsValid())
  NativeRift=Cast<AHWRiftDesk>(AOutpostCampaignFoundation::SpawnTerminal(GetWorld(),AHWRiftDesk::StaticClass(),Frame,false,Platform.Get()));
 return Hub?static_cast<AFGBuildable*>(NativeHub.Get()):static_cast<AFGBuildable*>(NativeRift.Get());
}
void UHWWorkshopRemote::ServerOutpostDesk_Implementation(uint8 Desk)
{
 auto* P=GetOwnerPlayerCharacter();
 if(!P||Desk<1||Desk>2||GetWorld()->GetTimeSeconds()-LastRequest<.2)return;
 LastRequest=GetWorld()->GetTimeSeconds();
 auto* PC=Cast<APlayerController>(P->GetController());
 auto* Site=GetWorld()->GetSubsystem<UHighwaterWorld>();
 if(!Site||Site->TargetDesk(PC,false)!=Desk)return;
 const auto* Current=Site->Book.IsValid()?Site->Guide.Find(Site->Book->GuideTarget):nullptr;
 if(Desk==2&&Current&&Current->Action==EFactoryShipmentAction::Order){
  if(Site->CanSubmitCustomShipment())Site->PayCustomShipment(*Current,P->GetInventory());
  return;
 }
 if(auto* Terminal=Site->EnsureDesk(Desk==1))ClientOutpostDesk(Terminal);
}
void UHWWorkshopRemote::ClientOutpostDesk_Implementation(AActor* Desk)
{
 auto* P=GetOwnerPlayerCharacter();
 auto* Site=GetWorld()->GetSubsystem<UHighwaterWorld>();
 if(!P||!Site||!IsValid(Desk))return;
 if(auto* Hub=Cast<AHWOutpostDesk>(Desk))Site->NativeHub=Hub;
 else if(auto* Rift=Cast<AHWRiftDesk>(Desk))Site->NativeRift=Rift;
 else return;
 Site->OpenOutpost(Cast<APlayerController>(P->GetController()),Desk->IsA<AHWOutpostDesk>()?1:2);
}
void UHighwaterWorld::ServerSiteTick()
{
 auto* W=GetWorld();
 if(!Book.IsValid()||VisualOrder||Expedition::WalkPreview()||W->GetNetMode()==NM_Client)return;
 auto* B=Book.Get();
 if(W->GetNetMode()==NM_DedicatedServer)MaintainOutpostMenu();
 if(B->bOutpostPacked||B->Expedition<1)return;
 auto* PC=W->GetFirstPlayerController();
 SyncOutpost(PC,false);
 const double Now=W->GetTimeSeconds();
 if(SiteStage!=B->Expedition||(bRiftInstalled&&SiteRift==0)){
  if(SiteStage>0&&Now<SiteDeploy)return;
  BuildSite(B->Expedition,B->Site);
  if(Platform.IsValid())SiteStage=B->Expedition;
 }
 if(Now>=NextLinkedCheck){
  NextLinkedCheck=Now+.75;
  if(IsValid(B->RiftFeed)&&!B->RiftFeedIdentity.IsBound())B->RiftFeedIdentity.Bind(B->RiftFeed.Get(),W);
  B->RiftFeed=Cast<AFGBuildableStorage>(B->RiftFeedIdentity.Resolve(W,B->RiftFeed.Get()));
  if(IsValid(B->RiftFeed)&&B->RiftFeed->GetIsDismantled()){
   B->RiftFeed=nullptr;
   B->RiftFeedIdentity={};
   B->ForceNetUpdate();
  }
  const auto* Current=Guide.Find(B->GuideTarget);
  if(IsValid(B->RiftFeed)&&Current&&Current->Action!=EFactoryShipmentAction::None)
   SiteOrder(nullptr,true,true);
 }
}

bool UHighwaterWorld::ToggleRiftStorage(APlayerController* PC)
{
 auto* Ledger=Book.Get();
 if(!PC||!PC->GetPawn()||!Ledger||!Ledger->HasAuthority()||Ledger->bOutpostPacked||
    !Platform.IsValid()||!bRiftInstalled||FVector::DistSquared(PC->GetPawn()->GetActorLocation(),Ledger->Site)>FMath::Square(8500.))return false;
 if(IsValid(Ledger->RiftFeed)||Ledger->RiftFeedIdentity.IsBound()){
  Ledger->RiftFeed=nullptr;
  Ledger->RiftFeedIdentity={};
 }
 else{
  auto* Storage=FOutpostDelivery::TargetStorage(PC);
  if(!FOutpostDelivery::LinkedInventory(GetWorld(),Storage,Ledger->Site,3500.)||
     !Ledger->RiftFeedIdentity.Bind(Storage,GetWorld()))return false;
  Ledger->RiftFeed=Storage;
 }
 Ledger->ForceNetUpdate();
 NextLinkedCheck=0.;
 return true;
}

void UHWWorkshopRemote::ServerToggleRiftStorage_Implementation()
{
 auto* P=GetOwnerPlayerCharacter();
 if(!P||GetWorld()->GetTimeSeconds()-LastRequest<.2)return;
 LastRequest=GetWorld()->GetTimeSeconds();
 if(auto* Site=GetWorld()->GetSubsystem<UHighwaterWorld>())
  Site->ToggleRiftStorage(Cast<APlayerController>(P->GetController()));
}

void UHighwaterWorld::UpdateDeskInput(APlayerController* PC)
{
 if (!PC || !PC->IsLocalController()) return;
 auto* Input = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
 const auto* Character = Cast<AFGCharacterPlayer>(PC->GetPawn());
 const bool GunEquipped = Character && Character->IsBuildGunEquipped();
 if (DeskInput.Get() == Input && GunEquipped == bDeskGunEquipped) return;
 bDeskGunEquipped = GunEquipped;
 if (DeskInput.Get() != Input){
  if (DeskInput.IsValid())
   DeskInput->ControlMappingsRebuiltDelegate.RemoveDynamic(this, &UHighwaterWorld::RefreshDeskBindings);
  DeskInput = Input;
  if (Input){
   DeskUseAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/FactoryGame/Inputs/Player/Actions/IA_Use.IA_Use"));
   if (!DeskUseAction) UE_LOG(LogHighwater, Error, TEXT("Outpost cannot load IA_Use"));
   Input->ControlMappingsRebuiltDelegate.AddUniqueDynamic(this, &UHighwaterWorld::RefreshDeskBindings);
  }
 }
 RefreshDeskBindings();
}

void UHighwaterWorld::RefreshDeskBindings()
{
 SiteUseKeys.Reset();
 DeskQuickSwitchChord.Reset();
 if (!DeskInput.IsValid() || !DeskUseAction) return;
 SiteUseKeys = DeskInput->QueryKeysMappedToAction(DeskUseAction);
 auto* Settings = UFGGameUserSettings::GetFGGameUserSettings();
 if (!Settings) return;
 FFGCustomInputActionMapping Mapping;
 if (Settings->GetPlayerMappedKey(TEXT("PlayerActions_Use"), Mapping)){
  SiteUseKeys.RemoveAll([](const FKey& Key){ return !Key.IsGamepadKey(); });
  if (Mapping.PrimaryKey.IsValid()) SiteUseKeys.AddUnique(Mapping.PrimaryKey);
 }
 if (bDeskGunEquipped && Settings->GetPlayerMappedKey(TEXT("BuildGun_QuickSwitch"), Mapping) &&
     SiteUseKeys.Contains(Mapping.PrimaryKey)){
  DeskQuickSwitchChord = Mapping.ModifierKeys;
  DeskQuickSwitchChord.AddUnique(Mapping.PrimaryKey);
  if (Mapping.ModifierKeys.IsEmpty()) SiteUseKeys.Remove(Mapping.PrimaryKey);
 }
}

bool UHighwaterWorld::DeskUseActive(APlayerController* PC) const
{
 if (!PC || !DeskInput.IsValid() || !DeskUseAction || SiteUseKeys.IsEmpty()) return false;
 const auto* Input = DeskInput->GetPlayerInput();
 if (!Input) return false;
 // Use the game's action state so remaps, modifiers, and input contexts apply.
 const auto* State = Input->FindActionInstanceData(DeskUseAction.Get());
 // PollKeys runs at 40 Hz. A one-frame trigger can fall between polls.
 if (!State || (State->GetTriggerEvent() != ETriggerEvent::Triggered &&
                (LastDeskPoll <= 0.f || State->GetLastTriggeredWorldTime() <= LastDeskPoll))) return false;
 if (!DeskQuickSwitchChord.IsEmpty() &&
     !DeskQuickSwitchChord.ContainsByPredicate([PC](const FKey& Key){ return !PC->IsInputKeyDown(Key); })) return false;
 return SiteUseKeys.ContainsByPredicate([PC](const FKey& Key){ return PC->IsInputKeyDown(Key); });
}
