#include "Works.h"
#include "CampaignStartup.h"
#include "UI/Message/FGMessageSender.h"
#include "FGPlayerController.h"
extern void HWEndPodPresentation(UWorld*,int32);
#include "Discovery/AnomalyDiscovery.h"
#include "CampaignArt.h"
#include "OutpostCampaignSite.h"
#include "OutpostProfileLibrary.h"
#include "OutpostSiteFootprint.h"
#include "OutpostLayoutLibrary.h"
#include "Buildables/FGBuildableFoundation.h"
#include "FGConstructDisqualifier.h"
#include "MineHead.h"
#include "FGRecipeManager.h"
#include "UI/FGGameUI.h"
#include "Narrative/FGMessage.h"
#include "FGTutorialIntroManager.h"
#include "FGOnboardingStep.h"
#include "FGStartingPod.h"
#include "FGInventoryComponent.h"
#include "Resources/FGResourceNode.h"
#include "FGCharacterPlayer.h"
#include "FGItemPickup_Spawnable.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "WorksCatalog.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "WorksPreview.h"
#include "Hologram/FGGenericBuildableHologram.h"
#include "FGClearanceData.h"
#include "FGAttachmentPoint.h"
#include "FGAttachmentPointComponent.h"
#include "FGLadderComponent.h"
#include "FGFactoryConnectionComponent.h"
#include "Hologram/FGConveyorBeltHologram.h"
#include "Patching/NativeHookManager.h"
#include "Equipment/FGBuildGunBuild.h"
#include "Hologram/FGHologram.h"
#include "FGPipeConnectionComponent.h"
#include "FGPipeConnectionFactory.h"
#include "FGPowerConnectionComponent.h"
#include "FGPowerInfoComponent.h"
#include "FGInventoryComponent.h"
#include "FGConveyorChainSubsystem.h"
#include "UObject/UnrealType.h"
#include "UObject/ConstructorHelpers.h"
#include "UObject/StrongObjectPtr.h"
#include "UObject/CoreRedirects.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

DEFINE_LOG_CATEGORY(LogHighwater);
UClass* HWInventoryOre(UClass* Deposit);
// Our descriptors are native classes, so a scan of Blueprint asset tags alone
// misses them. Supply the full list before either conveyor lookup is built.
class FHighwaterModule final : public FDefaultModuleImpl
{
 TArray<FCoreRedirect> SavedArtworkAliases;
 bool AliasesRegistered=false;
 FDelegateHandle BeltHandle;
 FDelegateHandle MessageHandle;
 FDelegateHandle PodExitHandle;
 FDelegateHandle HandMining;
 static void MineByHand(TCallScope<void(*)(AFGResourceNode*,AFGCharacterPlayer*,int32)>& Scope,
                       AFGResourceNode* Node,AFGCharacterPlayer* Player,int32 Amount)
 {
  if(!IsValid(Player)||!Player->HasAuthority()||!IsValid(Node)||!Node->GetWorld()||
     !Node->GetWorld()->GetSubsystem<UHighwaterWorld>())return;
  auto* Deposit=Node->GetResourceClass().Get();
  auto* Product=HWInventoryOre(Deposit);
  auto* Bag=Player->GetInventory();
  if(!Product||!IsValid(Bag))return;
  const int32 Before=Bag->GetNumItems(Deposit);
  Scope(Node,Player,Amount);
  if(!IsValid(Bag))return;
  // Preserve native depletion, mining speed, inventory limits and pickup effects.
  const int32 Received=Bag->GetNumItems(Deposit)-Before;
  if(Received<=0)return;
  Bag->Remove(Deposit,Received);
  const int32 Added=Bag->AddStack(FInventoryStack(Received,Product),true);
  if(Added<Received)Bag->AddStack(FInventoryStack(Received-Added,Deposit),true);
 }
 FDelegateHandle DrillHandle;
 FDelegateHandle ConstructHandle;

 static bool HasValidConstructionHolograms(const AFGHologram* Root)
 {
  if (!IsValid(Root) || Root->IsActorBeingDestroyed()) return false;
  for (const AFGHologram* Child : Root->GetHologramChildren())
   if (!HasValidConstructionHolograms(Child)) return false;
  return true;
 }

 static void GuardConstruction(TCallScope<void(*)(UFGBuildGunStateBuild*, FNetConstructionID)>& Scope,
                               UFGBuildGunStateBuild* State, FNetConstructionID ID)
 {
  if (IsValid(State) && HasValidConstructionHolograms(State->GetHologram())){
   auto* Root = State->GetHologram();
   if (auto* Preview = Cast<AHWWorksPreview>(Root)){
    if (Preview->WithWorkshopReservation([&]{ Scope(State, ID); })) return;
   }else{
    auto* Outpost = Cast<AHWOutpostPreview>(Root);
    if (!Outpost || Outpost->CanDeploy()) return;
   }
   UE_LOG(LogHighwater, Warning, TEXT("Rejected %s before construction: placement or reservation unavailable"), *GetNameSafe(Root));
   Scope.Cancel();
   return;
  }
  UE_LOG(LogHighwater, Warning, TEXT("Skipped construction because its hologram is missing or being destroyed"));
  Scope.Cancel();
 }
 static void OnPodExit(AFGStartingPod* Pod)
 {
  auto* World=IsValid(Pod)?Pod->GetWorld():nullptr;
  if(!World||World->bIsTearingDown||World->GetNetMode()==NM_DedicatedServer)return;
  auto* Owner=Pod->GetOwnerPlayer();
  if(!IsValid(Owner)||!Owner->IsLocallyControlled())return;
  // CL 588266 starts the congratulations about 22.5 seconds after this cue.
  // Keep the exit sound effects, then fade the cinematic before its final VO.
  // Use game time and drop the callback on a skipped intro, teardown or travel.
  FTimerHandle Fade;
  World->GetTimerManager().SetTimer(Fade,FTimerDelegate::CreateWeakLambda(Pod,[Pod](){
   auto* W=Pod->GetWorld();
   if(!W||W->bIsTearingDown||Pod->IsActorBeingDestroyed()||!Pod->IsIntroSequencePlaying())return;
   auto* Player=Pod->GetOwnerPlayer();
   if(IsValid(Player)&&Player->IsLocallyControlled())HWEndPodPresentation(W,300);
  }),20.5f,false);
 }
 // Vanilla can store the speaker on the message, the legacy subtitles or
 // the individual dialogue lines. Overtime uses ADA's sender too.
 static bool ReplaceVanillaVoice(const UFGMessage* Msg)
 {
  if(!IsValid(Msg))return false;
  const FString Path=Msg->GetPathName();
  if(!Path.StartsWith(TEXT("/Game/FactoryGame/"))||
     Path.Contains(TEXT("/Narrative/IntroSequence/"))||Path.Contains(TEXT("/Narrative/OutroSequence/")))return false;
  bool Target=false,Other=false;
  auto Speaker=[&](const FString& Name){
   if(Name.IsEmpty())return;
   if(Name==TEXT("Sender_ADA_C")||Name==TEXT("Sender_ADA_Ficsmas_C")||
      Name==TEXT("Sender_ADA_Pelevator_C")||Name==TEXT("Sender_Aliens_C"))Target=true;
   else Other=true;
  };
  Speaker(Msg->mSenderClass.ToSoftObjectPath().GetAssetName());
  auto ReadSenders=[&](const auto& Lines){
   for(const auto& Line:Lines)if(auto* Sender=Line.SenderClass.Get())Speaker(Sender->GetName());
  };
  ReadSenders(Msg->mSubtitles);
  for(const auto& Dialogue:Msg->mDialogueData)ReadSenders(Dialogue.MessageSubtitles);
  if(Other)return false;
  // Older game messages sometimes specify only an audio event.
  return Target||Path.Contains(TEXT("/Narrative/Onboarding/"))||Path.Contains(TEXT("/Narrative/Alien/"))||
         (Path.Contains(TEXT("/Narrative/"))&&!Msg->mAudioEvent.IsNull());
 }
 static void FilterMessages(TCallScope<void(*)(UFGGameUI*,const TArray<UFGMessage*>&)>& Scope,UFGGameUI* UI,const TArray<UFGMessage*>& Messages)
 {
  auto* World=IsValid(UI)?UI->GetWorld():nullptr;
  if(!World||World->bIsTearingDown||World->GetMapName().Contains(TEXT("Menu")))return;
  auto Keep=Messages;
  if(!Keep.RemoveAll([](UFGMessage* Msg){return ReplaceVanillaVoice(Msg);}))return;
  UE_LOG(LogHighwater,Display,TEXT("Overtime radio: suppressed %d vanilla messages, retained %d"),Messages.Num()-Keep.Num(),Keep.Num());
  // Only landing needs a synthetic finish. Filtering continues in skipped,
  // completed and reloaded worlds, independently of the tutorial manager.
  auto* Intro=AFGTutorialIntroManager::Get(World);
  if(IsValid(Intro)&&!Intro->ShouldSkipOnboarding()&&!Intro->GetIsTutorialCompleted()){
   const auto* Field=FindFProperty<FObjectPropertyBase>(Intro->GetClass(),TEXT("mLandingOnboardingMessage"));
   auto* Landing=Field?Cast<UFGMessage>(Field->GetObjectPropertyValue_InContainer(Intro)):nullptr;
   if(Landing&&Messages.Contains(Landing)&&!Keep.Contains(Landing)){
    UE_LOG(LogHighwater,Display,TEXT("Outpost landing: replacing %s, retained %d messages"),*Landing->GetName(),Keep.Num());
    World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(UI,[UI,Pending=TWeakObjectPtr<UFGMessage>(Landing)](){
     if(auto* W=UI->GetWorld();W&&!W->bIsTearingDown&&Pending.IsValid())
      UI->mOnMessageFinishedDelegate.Broadcast(Pending.Get());
    }));
   }
  }
  if(Keep.IsEmpty())Scope.Cancel();else Scope(UI,Keep);
 }
 static UWorld* PickupWorld(AFGItemPickup* Drop)
 {
  // Streamed pickups can outlive their level's world for a tick. A weak
  // delegate only checks the actor, and AActor::GetWorldTimerManager
  // dereferences GetWorld() unconditionally.
  if(!IsValid(Drop)||Drop->IsActorBeingDestroyed())return nullptr;
  UWorld* World=Drop->GetWorld();
  return IsValid(World)&&World->IsGameWorld()&&!World->bIsTearingDown?World:nullptr;
 }
 static void FitDrop(AFGItemPickup* Drop,int Attempt)
 {
   UWorld* World=PickupWorld(Drop);
   if(!World)return;
   const bool Loose=Drop->IsA<AFGItemPickup_Spawnable>();
   UClass* Kind=Drop->GetPickupItemClass().Get();
   if(!Loose&&(!Kind||(!Kind->GetPathName().StartsWith(TEXT("/Game/FactoryGame/Resource/Parts/"))&&
      Kind->GetOutermost()!=UHWStock::StaticClass()->GetOutermost()&&
      Kind->GetOutermost()!=UFPMaterial_Gear::StaticClass()->GetOutermost())))return;
   // Crash-site loot can be a placed pickup with a scene root. Resolve
   // the actual item mesh, leaving plants, artifacts and scenery alone.
   auto* Expected=Kind?UFGItemDescriptor::GetItemMesh(Kind):nullptr;
   UStaticMeshComponent* Mesh=nullptr;
   TInlineComponentArray<UStaticMeshComponent*> Parts(Drop);
   for(auto* Part:Parts){
    if(!Part->IsRegistered()||!Part->GetStaticMesh())continue;
    if(Part->GetStaticMesh()==Expected){Mesh=Part;break;}
    if(Loose&&Part==Drop->GetRootComponent())Mesh=Part;
   }
   if(PickupWorld(Drop)!=World||(Kind&&Drop->HasActorBegunPlay()&&Drop->IsPickedUp()))return;
   if(!Kind||!Mesh||!Drop->HasActorBegunPlay()){
    if(Loose&&Attempt<4){
     FTimerHandle Retry;
     World->GetTimerManager().SetTimer(Retry,FTimerDelegate::CreateWeakLambda(Drop,[Drop,Attempt](){
      FitDrop(Drop,Attempt+1);
     }),.15f*(1<<Attempt),false);
    }
    return;
   }
   static const FName Tag(TEXT("HWLooseItemTarget"));
   TInlineComponentArray<UBoxComponent*> Boxes(Drop);
   for(auto* Box:Boxes)if(Box->ComponentHasTag(Tag))return;
   const auto Bounds=Mesh->GetStaticMesh()->GetBounds();
   auto* Target=NewObject<UBoxComponent>(Drop);
   Target->ComponentTags.Add(Tag);
   Target->SetMobility(Mesh->Mobility);
   Target->SetupAttachment(Mesh);
   Target->SetRelativeLocation(Bounds.Origin);
   Target->InitBoxExtent((Bounds.BoxExtent+FVector(2.)).ComponentMax(FVector(6.)));
   Target->SetGenerateOverlapEvents(false);
   Target->SetCanEverAffectNavigation(false);
   Target->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
   // Native drop placement needs a surface to trace against, as well as
   // an interaction target. The exported item meshes have no simple hull.
   Target->SetCollisionObjectType(ECC_WorldStatic);
   Target->SetCollisionResponseToAllChannels(ECR_Ignore);
   if(Loose&&Kind&&(Kind->GetOutermost()==UHWStock::StaticClass()->GetOutermost()||
      Kind->GetOutermost()==UFPMaterial_Gear::StaticClass()->GetOutermost())){
    Target->SetCollisionResponseToChannel(ECC_WorldStatic,ECR_Block);
    Target->SetCollisionResponseToChannel(ECC_WorldDynamic,ECR_Block);
    Target->SetCollisionResponseToChannel(ECC_GameTraceChannel3,ECR_Block);
   }
   Target->SetCollisionResponseToChannel(ECC_Visibility,ECR_Block);
   // FactoryGame 588266 DefaultEngine.ini maps Interact to trace channel 13.
   Target->SetCollisionResponseToChannel(ECC_GameTraceChannel13,ECR_Block);
   Target->RegisterComponent();
   UE_LOG(LogHighwater,Verbose,TEXT("Pickup target %s bounds %s"),*Kind->GetName(),*Bounds.BoxExtent.ToString());
 }
public:
 static UOutpostProfile* CampaignHardware(UObject* Outer)
 {
  auto* Profile=UOutpostProfileLibrary::MakeVanillaProfile(Outer);
  Profile->Id=TEXT("Highwater.Hardware.821");
  for(auto Feature:{EOutpostFeature::CraftBench,EOutpostFeature::Storage,EOutpostFeature::Locker,
      EOutpostFeature::Toilet,EOutpostFeature::Calendar,EOutpostFeature::MiniGame,
      EOutpostFeature::MilestoneShip,EOutpostFeature::ConveyorInputs})
  {
   auto& Rule=Profile->Features.AddDefaulted_GetRef();
   Rule.Feature=Feature;Rule.Override=EOutpostOverride::Disabled;
  }
  for(auto Feature:{EOutpostFeature::LinkedStorage,EOutpostFeature::PackDockedRift,EOutpostFeature::SharedDockMarker})
  {
   auto& Rule=Profile->Features.AddDefaulted_GetRef();
   Rule.Feature=Feature;Rule.Override=EOutpostOverride::Enabled;
  }
  return Profile;
 }
public:
 static void TargetDrop(AActor* Actor)
 {
  auto* Drop=Cast<AFGItemPickup>(Actor);
  if(auto* World=PickupWorld(Drop))
   World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(Drop,[Drop](){FitDrop(Drop,0);}));
 }
public:
 FDelegateHandle InstallTargets(UWorld* World)
 {
  if(!DrillHandle.IsValid())DrillHandle=SUBSCRIBE_METHOD_AFTER(AFGBuildableManufacturer::GetAvailableRecipes,&HWFilterDrillRecipes);
  if(!HandMining.IsValid())HandMining=SUBSCRIBE_METHOD_VIRTUAL(AFGResourceNode::ExtractResourceAndGiveToPlayer,GetMutableDefault<AFGResourceNode>(),&FHighwaterModule::MineByHand);
  if(!MessageHandle.IsValid())MessageHandle=SUBSCRIBE_METHOD(UFGGameUI::AddPendingMessages,&FHighwaterModule::FilterMessages);
  if(!PodExitHandle.IsValid())PodExitHandle=SUBSCRIBE_METHOD_AFTER(AFGStartingPod::RequestDropPodExit,&FHighwaterModule::OnPodExit);
  if(!World||!World->IsGameWorld())return {};
  const auto Handle=World->AddOnActorSpawnedHandler(FOnActorSpawned::FDelegate::CreateStatic(&TargetDrop));
  for(TActorIterator<AFGItemPickup> It(World);It;++It)TargetDrop(*It);
  return Handle;
 }
 static void GatherSolids(UWorld*,TSet<TSubclassOf<UFGItemDescriptor>>& Items)
 {
  UClass* const Solids[]={
   #include "WorksSolids.inl"
  };
  for(UClass* Kind:Solids)Items.Add(Kind);
 }
public:
 void StartupModule() override
 {
  if(!HWCampaignEnabled()||IsRunningCommandlet())return;
  HWStartDiscovery();
  ConstructHandle = SUBSCRIBE_METHOD(UFGBuildGunStateBuild::InternalConstructHologram, &FHighwaterModule::GuardConstruction);
  static const struct {const TCHAR* Old;const TCHAR* Current;} ArtAliases[]={
#include "CampaignAssetRedirects.inl"
  };
  SavedArtworkAliases.Reserve(UE_ARRAY_COUNT(ArtAliases));
  for(const auto& Alias:ArtAliases)SavedArtworkAliases.Emplace(ECoreRedirectFlags::Type_Package,Alias.Old,Alias.Current);
  static const struct {const TCHAR* Old;const TCHAR* Current;} StockAliases[]={
#include "CampaignStockRedirects.inl"
   {TEXT("/Script/FactoryAnomalies.AnomalyDiscoveryState"),TEXT("/Script/Highwater.AnomalyDiscoveryState")}
  };
  for(const auto& Alias:StockAliases)SavedArtworkAliases.Emplace(ECoreRedirectFlags::Type_Class,Alias.Old,Alias.Current);
  AliasesRegistered=FCoreRedirects::AddRedirectList(SavedArtworkAliases,TEXT("Highwater retained artwork paths"));
  BeltHandle=AFGConveyorChainSubsystem::GetAdditionalItemDescriptors.AddStatic(&FHighwaterModule::GatherSolids);
 }
 void ShutdownModule() override
 {
  HWStopDiscovery();
  if(AliasesRegistered)FCoreRedirects::RemoveRedirectList(SavedArtworkAliases,TEXT("Highwater retained artwork paths"));
  if(ConstructHandle.IsValid())UNSUBSCRIBE_METHOD(UFGBuildGunStateBuild::InternalConstructHologram, ConstructHandle);
  if(DrillHandle.IsValid())UNSUBSCRIBE_METHOD(AFGBuildableManufacturer::GetAvailableRecipes,DrillHandle);
  if(HandMining.IsValid())UNSUBSCRIBE_METHOD(AFGResourceNode::ExtractResourceAndGiveToPlayer,HandMining);
  if(MessageHandle.IsValid())UNSUBSCRIBE_METHOD(UFGGameUI::AddPendingMessages,MessageHandle);
  if(PodExitHandle.IsValid())UNSUBSCRIBE_METHOD(AFGStartingPod::RequestDropPodExit,PodExitHandle);
  AFGConveyorChainSubsystem::GetAdditionalItemDescriptors.Remove(BeltHandle);

 }
};
IMPLEMENT_MODULE(FHighwaterModule, Highwater)
UOutpostProfile* HWCampaignHardware(UObject* Outer)
{
 return FHighwaterModule::CampaignHardware(Outer);
}
FDelegateHandle HWInstallTargets(UWorld* World)
{
 if(auto* Module=FModuleManager::GetModulePtr<FHighwaterModule>(TEXT("Highwater")))return Module->InstallTargets(World);
 return {};
}
void HWStreamedDrop(AActor* Actor){FHighwaterModule::TargetDrop(Actor);}

namespace HWPlant
{
 template<typename T> T* Art(const TCHAR* Kind,const TCHAR* Key)
 {
  FString File=FString(Kind)+Key;
  // Native class defaults may be outside the GC traversal. Keep runtime-loaded icons
  // and belt meshes alive for as long as the corresponding descriptor exists.
  static TMap<FString,TStrongObjectPtr<T>> Library;
  if(auto* Found=Library.Find(File))return Found->Get();
  auto* Object=LoadObject<T>(nullptr,*HWArtPath(File));
  if(Object)Library.Emplace(File,TStrongObjectPtr<T>(Object));
  else {UE_LOG(LogHighwater,Error,TEXT("Missing artwork %s"),*File);}
  return Object;
 }
 UTexture2D* ResearchIcon(const TCHAR* Key)
 {
  bool MayLoad=!IsRunningDedicatedServer();
#if WITH_EDITOR
  MayLoad|=IsRunningCommandlet()&&FParse::Param(FCommandLine::Get(),TEXT("HighwaterAuditResearchArtwork"));
#endif
  return Key && *Key && MayLoad ? Art<UTexture2D>(TEXT("I_"), Key) : nullptr;
 }
}
UHWStockGroup::UHWStockGroup(){mDisplayName=FText::FromString(TEXT("Overtime"));mMenuPriority=12;}
UHWBuildGroup::UHWBuildGroup(){mDisplayName=FText::FromString(TEXT("Overtime"));mMenuPriority=12;}
void UHWBuildGroup::Icon(UTexture2D* Texture){mCategoryIcon.SetResourceObject(Texture);mCategoryIcon.ImageSize=FVector2D(128,128);}
UHWPlantGroup::UHWPlantGroup(){mDisplayName=FText::FromString(TEXT("Industrial machinery"));mMenuPriority=1;}
void UHWStock::Setup(UClass* Peer,const TCHAR* Key,const TCHAR* Title,const TCHAR* Details,int32 Fluid)
{
 mUseDisplayNameAndDescription=true;
 mDisplayName=FText::FromString(Title);mDescription=FText::FromString(Details);
 mForm=Fluid==2?EResourceForm::RF_GAS:Fluid?EResourceForm::RF_LIQUID:EResourceForm::RF_SOLID;
 mStackSize=Fluid?EStackSize::SS_FLUID:EStackSize::SS_BIG;
 UpdateCachedStackSize();
 mCategory=UFGItemDescriptor::GetCategory(Peer);mCanBeDiscarded=true;
 mSmallIcon=mPersistentBigIcon=HWPlant::Art<UTexture2D>(TEXT("I_"),Key);
 mConveyorMesh=HWPlant::Art<UStaticMesh>(TEXT("SM_"),Key);
 mFluidColor=mGasColor=FString(Key).Contains(TEXT("SmelterGas"))?FColor(192,199,78):Fluid==2?FColor(198,177,141):FString(Key).Contains(TEXT("Coolant"))?FColor(38,215,184):FString(Key).Contains(TEXT("iron"))?FColor(246,80,15):FColor(218,175,65);
 if(Fluid && (FString(Key).StartsWith(TEXT("P_OT_DP")) || FString(Key).StartsWith(TEXT("P_V3_DP")))){
  const FString Part(Key);
  if(Part.Contains(TEXT("Water")))mFluidColor=Part.Contains(TEXT("Waste"))?FColor(106,126,92):Part.Contains(TEXT("Warm"))?FColor(83,186,179):FColor(60,145,220);
  else if(Part.Contains(TEXT("Sludge"))||Part.Contains(TEXT("BlackLiquor")))mFluidColor=FColor(84,66,54);
  else if(Part.Contains(TEXT("Glass")))mFluidColor=FColor(255,121,34);
  else if(Part.Contains(TEXT("Oil")))mFluidColor=Part.Contains(TEXT("Vegetable"))?FColor(222,198,61):FColor(111,77,41);
  else if(Part.Contains(TEXT("Brine")))mFluidColor=FColor(80,169,161);
  else if(Part.Contains(TEXT("Oxygen")))mFluidColor=FColor(96,173,235);
  else if(Part.Contains(TEXT("Nitrogen")))mFluidColor=FColor(139,115,199);
  else if(Part.Contains(TEXT("Chlorine")))mFluidColor=FColor(181,210,52);
  else if(Part.Contains(TEXT("Steam"))||Part.Contains(TEXT("Air")))mFluidColor=FColor(202,218,233);
  mGasColor=mFluidColor;
 }
}
void UHWCassiterite::Setup(UClass* Peer,const TCHAR* Details)
{
 mUseDisplayNameAndDescription=true;
 mDisplayName=FText::FromString(TEXT("Cassiterite"));
 mDescription=FText::FromString(Details);
 mForm=EResourceForm::RF_SOLID;mStackSize=EStackSize::SS_BIG;mCanBeDiscarded=true;mCategory=UFGItemDescriptor::GetCategory(Peer);
 UpdateCachedStackSize();
 mCompassTexture=mSmallIcon=mPersistentBigIcon=HWPlant::Art<UTexture2D>(TEXT("I_"),TEXT("P_V3_Cassiterite"));
 mConveyorMesh=HWPlant::Art<UStaticMesh>(TEXT("SM_"),TEXT("P_V3_Cassiterite"));
 mDepositMesh=HWPlant::Art<UStaticMesh>(TEXT("SM_"),TEXT("Outcrop"));
 mCollectSpeedMultiplier=1;mPingColor=FLinearColor(.15f,.91f,.74f);
}
void UHWSeam::Setup(UClass* ParentOre,const TCHAR* Key,const TCHAR* Title,const TCHAR* Details)
{
 // Keep the map's authored geology, collection effects and resource-specific hazards.
 // No asset is reimported or distributed from the game.
 auto* Host=ParentOre->GetDefaultObject<UFGResourceDescriptor>();
 for(TFieldIterator<FProperty> P(UFGResourceDescriptor::StaticClass());P;++P)
 {
  if(P->GetOwnerStruct()==UFGResourceDescriptor::StaticClass()||P->GetFName()==TEXT("mRadioactiveDecay")||P->GetFName()==TEXT("mEnergyValue"))
   P->CopyCompleteValue_InContainer(this,Host);
 }
 mUseDisplayNameAndDescription=true;
 mDisplayName=FText::FromString(Title);mDescription=FText::FromString(Details);
 mForm=EResourceForm::RF_SOLID;mStackSize=EStackSize::SS_BIG;mCanBeDiscarded=true;mCategory=UFGItemDescriptor::GetCategory(ParentOre);
 UpdateCachedStackSize();
 mCompassTexture=mSmallIcon=mPersistentBigIcon=HWPlant::Art<UTexture2D>(TEXT("I_"),Key);
 mConveyorMesh=HWPlant::Art<UStaticMesh>(TEXT("SM_"),Key);
}
void UHWBuilding::Setup(UClass* Building,const TCHAR* Key,const TCHAR* Title,const TCHAR* Details,int32 SortIndex,TSubclassOf<UFGBuildSubCategory> Section,bool IsGenerator)
{
 mBuildableClass=Building;mUseDisplayNameAndDescription=true;
 mDisplayName=FText::FromString(Title);mDescription=FText::FromString(Details);
 const auto* NativeBody=FindObjectFast<UStaticMeshComponent>(Building->GetDefaultObject(),TEXT("HighwaterBody"));
 FString BodyName=NativeBody&&NativeBody->GetStaticMesh()?NativeBody->GetStaticMesh()->GetName():FString(Key);
 BodyName.RemoveFromStart(TEXT("SM_"));
 mSmallIcon=mPersistentBigIcon=HWPlant::Art<UTexture2D>(TEXT("I_"),BodyName.StartsWith(TEXT("Grid9_"))?Key:*BodyName);
 if(Building==AHWPortableRift::StaticClass())mSmallIcon=mPersistentBigIcon=HWPlant::Art<UTexture2D>(TEXT("I_"),TEXT("P_V3_Mirror"));
 if(Building==AHWOutpostFoundation::StaticClass()){
  if(auto* Icon=LoadObject<UTexture2D>(nullptr,TEXT("/FactoryOutpost/Icons/Outpost.Outpost")))
   mSmallIcon=mPersistentBigIcon=Icon;
 }
 // Retain the top-level Production and Power tabs. Every machine gets a specific submenu.
 const TCHAR* Peer=IsGenerator?TEXT("/Game/FactoryGame/Buildable/Factory/GeneratorCoal/Desc_GeneratorCoal.Desc_GeneratorCoal_C"):TEXT("/Game/FactoryGame/Buildable/Factory/ConstructorMk1/Desc_ConstructorMk1.Desc_ConstructorMk1_C");
 auto* Template=LoadClass<UFGItemDescriptor>(nullptr,Peer);
 if(Template)mCategory=UFGItemDescriptor::GetCategory(Template);
 if(!mCategory)mCategory=UHWBuildGroup::StaticClass();
 mSubCategories.Reset();
 mSubCategories.Add(Section);
 mMenuPriority=SortIndex+20;
}
void UHWPlan::Setup(const TCHAR* Title,const FBill& Needs,const FBill& Goods,float Seconds,UClass* Producer,UClass* Manual,UClass* Secondary)
{
 mDisplayNameOverride=true;mDisplayName=FText::FromString(Title);
 mIngredients=Needs;mProduct=Goods;mManufactoringDuration=Seconds;mManualManufacturingMultiplier=.5f;
 mProducedIn.Reset();mProducedIn.Emplace(Producer);if(Manual)mProducedIn.Emplace(Manual);if(Secondary)mProducedIn.Emplace(Secondary);
}
int32 AHWWorksPreview::GetRotationStep() const
{
 // Zero lets the build gun apply its normal free-standing rotation step.
 // A miner always pivots on ore, even when the cursor crosses a foundation.
 if(mBuildClass&&mBuildClass->IsChildOf(AHWGridDrill::StaticClass()))return 0;
 return Super::GetRotationStep();
}
bool AHWWorksPreview::TrySnapToActor(const FHitResult& Hit)
{
 if(mBuildClass&&mBuildClass->IsChildOf(AHWGridDrill::StaticClass())){
  extern AFGResourceNode* HWPoweredNode(UWorld*,FVector,AFGResourceNode*);
  auto* Node=HWPoweredNode(GetWorld(),Hit.ImpactPoint,Cast<AFGResourceNode>(Hit.GetActor()));
  if(!Node)return false;
  // Drop any previous floor alignment before applying the saved scroll angle.
  // The resource node is the only support excluded from clearance checks.
  mSnappedBuilding=nullptr;
  mSnappedFloor=nullptr;
  mSnappedWall=nullptr;
  const auto Socket=Node->GetPlacementLocation(Node->GetActorLocation());
  const auto BaseYaw=Node->GetPlacementRotation(Node->GetActorLocation()).Yaw;
  SetActorLocationAndRotation(Socket,FRotator(0.,ApplyScrollRotationTo(BaseYaw),0.));
  return true;
 }
 extern bool HWSnapWorkshop(AActor*,const FHitResult&);
 if(mBuildClass&&mBuildClass->IsChildOf(AHWFieldStand::StaticClass())&&HWSnapWorkshop(this,Hit))return true;
 auto* Stand=Cast<AHWFieldStand>(Hit.GetActor());
 if(!Stand||!mSnapToGuideLines||!mBuildClass||!mBuildClass->IsChildOf(AHWFieldStand::StaticClass()))
  return Super::TrySnapToActor(Hit);
 const auto& Frame=Stand->GetActorTransform();
 const FVector P=Frame.InverseTransformPositionNoScale(Hit.ImpactPoint);
 const FVector Step=FMath::Abs(P.X)>FMath::Abs(P.Y)?FVector(P.X<0?-200:200,0,0):FVector(0,P.Y<0?-200:200,0);
 SetActorLocationAndRotation(Frame.TransformPositionNoScale(Step),Frame.GetRotation());
 return true;
}
EIndustryFrame AHWMachine::MachineFrame() const
{
 if(IsA<AHWFieldDrill>()) return EIndustryFrame::FieldDrill;
 if(IsA<AHWGridDrill>()) return EIndustryFrame::GridDrill;
 return EIndustryFrame::Powered;
}
TSubclassOf<AFGFactoryHologram> AHWMachine::PreviewClass() const
{
 return AHWWorksPreview::StaticClass();
}
TSubclassOf<AFGFactoryHologram> AHWFieldStand::PreviewClass() const
{
 return AHWWorksPreview::StaticClass();
}
void UHWStock::Fabricate(UClass* Original,const TCHAR* Name,const TCHAR* Details,const TCHAR* Art)
{
 auto* Host=Original->GetDefaultObject<UFGItemDescriptor>();
 // Preserve the physical stack, radiation and presentation defaults for compatible parts.
 for(TFieldIterator<FProperty> P(UFGItemDescriptor::StaticClass());P;++P)
  if(P->GetOwnerStruct()==UFGItemDescriptor::StaticClass()&&!P->HasAnyPropertyFlags(CPF_Transient|CPF_InstancedReference|CPF_ContainsInstancedReference))
   P->CopyCompleteValue_InContainer(this,Host);
 mUseDisplayNameAndDescription=true;
 mDisplayName=FText::FromString(Name);
 mDescription=FText::FromString(Details);
 mCategory=UFGItemDescriptor::GetCategory(Original);
 if(*Art){
  mSmallIcon=mPersistentBigIcon=HWPlant::Art<UTexture2D>(TEXT("I_"),Art);
  mConveyorMesh=HWPlant::Art<UStaticMesh>(TEXT("SM_"),Art);
 }
 UpdateCachedStackSize();
}



#include "OutpostSiteFootprint.h"


AHWOutpostFoundation::AHWOutpostFoundation()
{
 mHologramClass=AHWOutpostPreview::StaticClass();
}

void AHWOutpostPreview::CheckValidPlacement()
{
 const bool TerrainFits=UOutpostLayoutLibrary::FitPlatformToTerrain(*this,nullptr,!IsHologramLocked());
 Super::CheckValidPlacement();
 if(!TerrainFits){
  AddConstructDisqualifier(UFGCDInvalidPlacement::StaticClass());
 }else{
  TArray<TSubclassOf<UFGConstructDisqualifier>> Reasons;
  GetConstructDisqualifiers(Reasons);
  if(Reasons.Remove(UFGCDInvalidFloor::StaticClass())){
   // The stock check expects direct contact. The fitted deck is carried by its supports.
   const FVector Centre=GetActorLocation();
   FHitResult Hit;
   const bool HasSupport=GetWorld()->LineTraceSingleByChannel(Hit,Centre+FVector(0.,0.,190.),
    Centre-FVector(0.,0.,1800.),ECC_Visibility,FCollisionQueryParams(SCENE_QUERY_STAT(HighwaterOutpostSupport),false,this))
    && Hit.ImpactNormal.Z>=.55 && Hit.GetComponent()
    && (Cast<AFGBuildableFoundation>(Hit.GetActor())
     || (!Cast<AFGBuildable>(Hit.GetActor()) && Hit.GetComponent()->Mobility==EComponentMobility::Static));
   if(HasSupport){
    ResetConstructDisqualifiers();
    for(const auto& Reason:Reasons)AddConstructDisqualifier(Reason);
   }
  }
 }
 auto* Site=GetWorld()->GetSubsystem<UHighwaterWorld>();
 if(GetWorld()->GetNetMode()==NM_Client&&(!Site||!Site->Book.IsValid()))return;
 if(!CanDeploy()) AddConstructDisqualifier(UHWOneOutpost::StaticClass());
}

bool AHWOutpostPreview::CanDeploy() const
{
 auto* Site = GetWorld()->GetSubsystem<UHighwaterWorld>();
 return Site && Site->Book.IsValid() && Site->Book->NeedsOutpost() &&
        !Site->Landing.IsValid() && !Site->Platform.IsValid();
}

AActor* AHWOutpostPreview::Construct(TArray<AActor*>& OutActors,FNetConstructionID ID)
{
 auto* Site=GetWorld()->GetSubsystem<UHighwaterWorld>();
 auto* Built=Super::Construct(OutActors,ID);
 if(Built&&HasAuthority()&&Site&&Site->Book.IsValid()){
  Site->Book->Site=Built->GetActorLocation()+FVector(0,0,OutpostSiteFootprint::DeckRise);
  Site->Book->SiteYaw=Built->GetActorRotation().Yaw;
  Site->Book->SetGuideIndex(FMath::Max(1,Site->Book->Expedition));
  Site->Book->bOutpostPacked=false;
  Site->SiteStage=-1;
  Site->NativeCheck=0;
  Site->SiteRefresh=0;
  Site->bBoard=false;

  // Keep the native save and swatch owner. Only the preview shell retires.
  Site->Landing=Cast<AHWOutpostFoundation>(Built);
 }
 return Built;
}

bool HWRetiredPlan(FName Key)
{
 if(Key==TEXT("Recipe_ConstructorMk1_C")&&HWKeepConstructor())return false;
 static const TSet<FName> Retired={
  TEXT("Recipe_TradingPost_C"),TEXT("Recipe_SpaceElevator_C"),TEXT("Recipe_WorkBench_C"),
  TEXT("Recipe_MinerMk1_C"),TEXT("Recipe_MinerMk2_C"),TEXT("Recipe_MinerMk3_C"),
  TEXT("Recipe_PortableMiner_C"),TEXT("Recipe_Alternate_AutomatedMiner_C"),
  TEXT("Recipe_ConstructorMk1_C"),TEXT("Recipe_SmelterBasicMk1_C"),TEXT("Recipe_SmelterMk1_C"),
  TEXT("Recipe_AssemblerMk1_C"),TEXT("Recipe_ManufacturerMk1_C"),TEXT("Recipe_OilRefinery_C"),
  TEXT("Recipe_Packager_C"),TEXT("Recipe_Blender_C"),TEXT("Recipe_HadronCollider_C"),
  TEXT("Recipe_Converter_C"),TEXT("Recipe_QuantumEncoder_C"),TEXT("Recipe_GeneratorAlienPower_C")
 };
 return Retired.Contains(Key);
}
extern void HWGuideLanding(UWorld*,bool);
extern int HWTraining(UWorld* World);
extern UClass* HWLesson(int Index);
extern void HWOutpostUtilities(UWorld* World,int Order);

// Replace the ore at its source. Never exchange stacks already carried by a
// player or touch the salvage on exploration wrecks.
static void HWLandingKit(UWorld* World,AHWLogbook* Ledger)
{
 if(!Ledger||!Ledger->HasAuthority()||Ledger->Expedition||Ledger->bOutpostKitIssued)return;
 auto* Intro=AFGTutorialIntroManager::Get(World);
 if(!Intro)return;
 auto* Kit=UHWOutpostKit::StaticClass();
 const auto* PodField=FindFProperty<FObjectPropertyBase>(Intro->GetClass(),TEXT("mStartingPod"));
 auto* Pod=PodField?Cast<AFGStartingPod>(PodField->GetObjectPropertyValue_InContainer(Intro)):nullptr;
 if(!IsValid(Pod)&&!Intro->GetIsTutorialCompleted()){
  for(TActorIterator<AFGStartingPod> It(World);It;++It){Pod=*It;break;}
 }
 if(IsValid(Pod)&&!Pod->IsActorBeingDestroyed()){
  const auto* Loot=FindFProperty<FArrayProperty>(Pod->GetClass(),TEXT("mDismantleStacks"));
  const auto* Entry=Loot?CastField<FStructProperty>(Loot->Inner):nullptr;
  if(Entry&&Entry->Struct==FInventoryStack::StaticStruct()){
   auto& Stacks=*Loot->ContainerPtrToValuePtr<TArray<FInventoryStack>>(Pod);
   bool Found=false;
   for(auto& Stack:Stacks){
    auto* Item=Stack.Item.GetItemClass().Get();
    if(Item==Kit)return;
    if(!Item||Item->GetFName()!=TEXT("Desc_OreIron_C"))continue;
    Stack=FInventoryStack(1,Kit);
    Found=true;
    break;
   }
   if(Found){
    TArray<FInventoryStack> Refund;
    IFGDismantleInterface::Execute_GetDismantleRefund(Pod,Refund,false);
    int Kits=0,Iron=0;
    for(const auto& Stack:Refund){
     auto* Item=Stack.Item.GetItemClass().Get();
     if(Item==Kit)Kits+=Stack.NumItems;
     if(Item&&Item->GetFName()==TEXT("Desc_OreIron_C"))Iron+=Stack.NumItems;
    }
    UE_LOG(LogHighwater,Display,TEXT("Outpost pod salvage kits=%d iron=%d"),Kits,Iron);
   }
  }
  return;
 }
 // Older pre-placement saves and skipped onboarding have no pod left.
 // Let the native starting inventory/refund win, and retry a full bag.
 auto* Dismantled=FindFProperty<FBoolProperty>(Intro->GetClass(),TEXT("mDidDismantleDropPod"));
 if(!Intro->GetIsTutorialCompleted()&&!(Dismantled&&Dismantled->GetPropertyValue_InContainer(Intro)))return;
 auto* PC=World->GetFirstPlayerController();
 auto* Player=PC?Cast<AFGCharacterPlayer>(PC->GetPawn()):nullptr;
 auto* Bag=Player?Player->GetInventory():nullptr;
 if(!Bag)return;
 const int Have=Bag->GetNumItems(Kit);
 if(!Have&&Bag->AddStack(FInventoryStack(1,Kit),false)!=1)return;
 Ledger->bOutpostKitIssued=true;
 UE_LOG(LogHighwater,Display,TEXT("Outpost kit available=%d fallback=%d"),Bag->GetNumItems(Kit),int(!Have));
}

bool HWPrepareOutpostRecipe()
{
 if(GetDefault<UHWPlaceOutpost>()->GetProducts().IsEmpty()){
  auto* Gun=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"));
  if(!Gun)return false;
  GetMutableDefault<UHWBuildOutpost>()->Setup(AHWOutpostFoundation::StaticClass(),TEXT("FieldCrusher"),TEXT("Outpost"),TEXT("Deploy the HUB, two biomass burner bays, workshop platforms and Rift terminal. One per world."),0,UHWSectionWorkshop::StaticClass(),false);
  GetMutableDefault<UHWPlaceOutpost>()->Setup(TEXT("Outpost"),{FItemAmount(UHWOutpostKit::StaticClass(),1)},{FItemAmount(UHWBuildOutpost::StaticClass(),1)},1,Gun);
 }
 return !GetDefault<UHWPlaceOutpost>()->GetProducts().IsEmpty();
}

void UHighwaterWorld::MaintainOutpostMenu()
{

 auto* RM=AFGRecipeManager::Get(GetWorld());
 if(!RM)return;
 auto* Recipe=UHWPlaceOutpost::StaticClass();
 if (!HWPrepareOutpostRecipe()) return;
 // The engine may grant the full tutorial set when the drop sequence is skipped.
 // Reconstruct the build menu from saved Outpost progress instead of accepting
 // those grants as evidence of delivered shipments.
 const int Order=FMath::Max(Book.IsValid()?Book->Expedition:0,ShotIndex);
 const auto& List=RM->GetAllAvailableRecipes();
 if(!ShotIndex){
  HWLandingKit(GetWorld(),Book.Get());
  HWGuideLanding(GetWorld(),Order>0);
 }
 const int Course=ShotIndex>0?6:(Order>0?HWTraining(GetWorld()):-1);
 if(!ShotIndex&&Book.IsValid()&&Order<=1){
  auto* Intro=AFGTutorialIntroManager::Get(GetWorld());
  if(Intro){
   const bool Skip=Intro->ShouldSkipOnboarding();
   if(!Order&&!Skip&&!Intro->GetIsTutorialCompleted()){
    auto* PC=Cast<AFGPlayerController>(GetWorld()->GetFirstPlayerController());
    auto* Step=Intro->GetCurrentOnboardingStep();
    if(Book->bOutpostKitIssued&&!KitSpoken&&!Book->bKitAnnounced){
     KitSpoken=true;
     Inbox.Remove(TEXT("Exp33"));
     Queue(TEXT("Exp34"));
    }else if(!Book->bOutpostKitIssued&&!LandingSpoken&&!Book->bLandingAnnounced&&Intro->GetIsIntroSequenceDone()
             &&PC&&!PC->IsPlayingIntroSequence()&&Step&&Step->LegacyID!=EIntroTutorialSteps::ITS_INTRO){
     UE_LOG(LogHighwater,Display,TEXT("Outpost landing: pod sequence complete, queuing Exp33 at %s"),*Step->GetName());
     LandingSpoken=true;
     Queue(TEXT("Exp33"));
    }
   }
   if(Order==1&&LastInduction!=Course){
    const int32 Previous=LastInduction;
    LastInduction=Course;
    if(Previous<0){
     Inbox.Remove(TEXT("Exp33"));Inbox.Remove(TEXT("Exp34"));
     if(Skip)Queue(TEXT("Exp35"));
     else if(Course==0)Queue(TEXT("Exp0"));
    }else if(!Skip&&Course>Previous&&Course<6){
     UnlockChime();
     Queue(FString::Printf(TEXT("Exp%d"),27+Course));
    }
   }
  }
 }
 if(LandingOrders.IsEmpty()){
  for(int Gate=0;Gate<=6;++Gate){
   auto* Schema=HWLesson(Gate);
   if(!Schema)continue;
   for(auto* Reward:UFGSchematic::GetUnlocks(Schema))if(auto* Unlock=Cast<UFGUnlockRecipe>(Reward))
    for(auto Plan:Unlock->GetRecipesToUnlock())if(Plan&&!LandingOrders.Contains(Plan))LandingOrders.Add(Plan,Gate);
  }
 }
 FPlans Hide;
 for(auto Plan:List)if(Plan&&(HWRetiredPlan(Plan->GetFName())||(LandingOrders.Contains(Plan)&&Course<LandingOrders.FindRef(Plan))))Hide.Add(Plan);
 if(Hide.Num())RM->RemoveAvailableRecipes(Hide);
 for(const auto& Entry:LandingOrders)if(Course>=Entry.Value&&!List.Contains(Entry.Key))RM->AddAvailableRecipe(Entry.Key);
 extern void HWScannerAccess(UWorld*,int);
 HWScannerAccess(GetWorld(),Course);
 HWFieldDrillPlans(GetWorld(),Order);
 HWOutpostUtilities(GetWorld(),Order);
 // Sampling also looks up the available recipe. Enforce uniqueness in the
 // hologram and authoritative construct path, never by hiding the recipe.
 if(!List.Contains(Recipe)){
  RM->AddAvailableItemDescriptor(UHWOutpostKit::StaticClass());
  RM->AddAvailableItemDescriptor(UHWBuildOutpost::StaticClass());
  RM->AddAvailableRecipe(Recipe);
  UE_LOG(LogHighwater,Display,TEXT("Outpost Build Gun entry %d, retired %d original entries"),int(List.Contains(Recipe)),Hide.Num());
 }
}
