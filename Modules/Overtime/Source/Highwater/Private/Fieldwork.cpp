#include "Works.h"
#include "EnhancedInputSubsystems.h"
#include "Discovery/AnomalyDiscovery.h"
#include "OutpostWorldState.h"
#include "OutpostCampaignSite.h"
#include "OutpostLayoutLibrary.h"
#include "IndustryProducerCompatibility.h"
#include "CampaignStartup.h"
#include "FGSaveSession.h"
#include "FGTutorialIntroManager.h"
#include "IndustryProviderRegistry.h"
#include "Civil.h"
#include "Equipment/FGBuildGun.h"
#include "Equipment/FGBuildGunBuild.h"
#include "Hologram/FGHologram.h"
#include "FGCharacterPlayer.h"
#include "Buildables/FGBuildableTradingPost.h"
#include "FGUnlockSubsystem.h"
#include "Engine/Level.h"
#include "FGPowerInfoComponent.h"
#include "WorksCatalog.h"
#include "FGSchematicManager.h"
#include "FGGamePhase.h"
#include "FGGamePhaseManager.h"
#include "FGInventoryComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/Texture2D.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "Blueprint/UserWidget.h"
#include "Components/PanelWidget.h"
#include "UObject/UObjectIterator.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "InputCoreTypes.h"
#include "Instrument.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SOverlay.h"
#include "Styling/CoreStyle.h"
#include "Misc/CommandLine.h"

#include "FGHUD.h"
#include "UI/FGGameUI.h"
#include "UI/FGInteractWidget.h"
#include "FGFactoryConnectionComponent.h"
#include "FGPipeConnectionComponent.h"
#include "Widgets/Layout/SBorder.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/NativeWidgetHost.h"
#include "Components/Image.h"
#include "OutputGuide.inl"

namespace HWField
{
 // A key cap and action label share the reticle, without taking keyboard or mouse focus.
 class SUsePrompt final : public SCompoundWidget
 {
 public:
  SLATE_BEGIN_ARGS(SUsePrompt) {} SLATE_END_ARGS()
  void Construct(const FArguments&,TSharedPtr<STextBlock>& OutKey,TFunction<int32()> InDesk)
  {
   Desk=MoveTemp(InDesk);
   const auto* White=FCoreStyle::Get().GetBrush("WhiteBrush");
   const auto Font=FCoreStyle::GetDefaultFontStyle("Regular",14);
   ChildSlot
   [
    SNew(SBorder).BorderImage(White).BorderBackgroundColor(FLinearColor(0,0,0,.76f)).Padding(FMargin(12,5))
    [
     SNew(SHorizontalBox)
     +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
     [SNew(STextBlock).Font(Font).ColorAndOpacity(FLinearColor::White).Text(NSLOCTEXT("Overtime","DeskPress","Press"))]
     +SHorizontalBox::Slot().AutoWidth().Padding(7,0)
     [
      SNew(SBorder).BorderImage(White).BorderBackgroundColor(FLinearColor(.98f,.37f,.055f)).Padding(FMargin(8,2))
      [SAssignNew(KeyLabel,STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",14)).ColorAndOpacity(FLinearColor::Black)]
     ]
     +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
     [SNew(STextBlock).Font(Font).ColorAndOpacity(FLinearColor::White).Text_Lambda([this](){
       return Desk()==1?NSLOCTEXT("Overtime","OpenOutpost","to open the Outpost HUB"):NSLOCTEXT("Overtime","OpenRift","to open Rift deliveries");
     })]
    ]
   ];
   OutKey=KeyLabel;
   KeyLabel->SetVisibility(EVisibility::Collapsed);
  }
  int32 OnPaint(const FPaintArgs& Args,const FGeometry& G,const FSlateRect& Clip,FSlateWindowElementList& Draw,
                int32 Layer,const FWidgetStyle& Style,bool Enabled) const override
  {
   if(!KeyLabel->GetVisibility().IsVisible()||!Desk())return Layer;
   const int32 LastLayer=SCompoundWidget::OnPaint(Args,G,Clip,Draw,Layer,Style,Enabled);
   const int32 Id=Desk();
   if(!(Painted&(1<<Id))&&G.GetLocalSize().X>0&&G.GetLocalSize().Y>0){
    Painted|=1<<Id;
    UE_LOG(LogHighwater,Display,TEXT("Outpost prompt painted desk %d key %s size %.0fx%.0f"),
      Id,*KeyLabel->GetText().ToString(),G.GetLocalSize().X,G.GetLocalSize().Y);
   }
   return LastLayer;
  }
 private:
  TFunction<int32()> Desk;
  TSharedPtr<STextBlock> KeyLabel;
  mutable int32 Painted=0;
 };
 FString Quantity(TSubclassOf<UFGItemDescriptor> Item,int32 Count)
 {
  return UFGItemDescriptor::GetForm(Item)==EResourceForm::RF_SOLID?FString::FromInt(Count):FString::Printf(TEXT("%d L"),Count);
 }
 FString Stock(const FBill& Bill,UFGInventoryComponent* Store)
 {
  if(!Store)return TEXT("Unavailable");
  TArray<FString> Lines;
  for(const auto& Item:Bill)
  {
   int32 Held=Store->GetNumItems(Item.ItemClass);
   Lines.Add(UFGItemDescriptor::GetItemName(Item.ItemClass).ToString()+TEXT(" ")+Quantity(Item.ItemClass,Held));
  }
  return FString::Join(Lines,TEXT("    "));
 }
}
bool UHighwaterWorld::ShouldCreateSubsystem(UObject* Outer) const
{
 return HWCampaignEnabled()&&Super::ShouldCreateSubsystem(Outer);
}

bool UHighwaterWorld::ValidateLoadedCampaignState(const AOutpostWorldState* Outpost,
 const AAnomalyDiscoveryState* Discoveries,bool bAllowLegacy,FString& Failure) const
{
 // Workshop pins are local to a machine. Industry checks them in BeginPlay
 // after recipe binding and blocks production and queue changes on failure.
 if(Book.IsValid()){
  const int32 Clip=Book->CustomMotionClip;
  if(Clip<0||Clip>UOutpostLayoutLibrary::GetMotionStageCount()||
     !FMath::IsFinite(Book->CustomMotionElapsed)||Book->CustomMotionElapsed<0.f||
     (Clip&&Book->CustomMotionElapsed>=UOutpostCampaignSite::StageDuration(Clip))){
   Failure=TEXT("The saved custom Rift motion is unavailable or invalid.");
   return false;
  }
  TSet<FString> Seen;
  for(const FString& Drive:Book->DriveOwners){
   if(Drive.IsEmpty())continue;
   if(Seen.Contains(Drive)){
    Failure=TEXT("Duplicate saved workshop drive owner ")+Drive;
    return false;
   }
   Seen.Add(Drive);
  }
  if(Book->RiftFeedIdentity.IsBound()&&Book->RiftFeed&&!Book->RiftFeedIdentity.Matches(Book->RiftFeed,GetWorld())){
   Failure=TEXT("The saved Rift storage link does not match the loaded container.");
   return false;
  }
 }
 return (!Outpost||Outpost->ValidateSavedSites(bAllowLegacy,Failure))&&
        (!Discoveries||Discoveries->ValidateSavedClaims(Failure));
}

void UHighwaterWorld::OnWorldBeginPlay(UWorld& World)
{
 Super::OnWorldBeginPlay(World);
 // Only the unattended test copy may create a disposable round-trip save.
 if(FParse::Param(FCommandLine::Get(),TEXT("HighwaterSmoke")) &&
    FParse::Param(FCommandLine::Get(),TEXT("SavesUseProjectSavedDir")) &&
    FParse::Param(FCommandLine::Get(),TEXT("nosound")) &&
    FParse::Param(FCommandLine::Get(),TEXT("unattended")) &&
    FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()).Contains(TEXT("/.stage/game/")) &&
    World.GetMapName().Contains(TEXT("Persistent_Level"))){
  FTimerHandle Probe;
  World.GetTimerManager().SetTimer(Probe,FTimerDelegate::CreateWeakLambda(this,[this](){
   auto* W=GetWorld();
   auto* Intro=AFGTutorialIntroManager::Get(W);
   auto* Factory=W->GetSubsystem<UIndustryProviderRegistry>();
   auto* Plan=W->GetSubsystem<UFactoryWorldPlan>();
   auto* PC=W->GetFirstPlayerController();
   int32 Ledgers=0,Claims=0,Sites=0;
   for(TActorIterator<AHWLogbook> It(W);It;++It)++Ledgers;
   for(TActorIterator<AAnomalyDiscoveryState> It(W);It;++It)++Claims;
   for(TActorIterator<AOutpostWorldState> It(W);It;++It)++Sites;
   UE_LOG(LogHighwater,Display,TEXT("HW smoke applied=%d ready=%d vanilla=%d pawn=%s skip=%d books=%d discoveries=%d sites=%d kit=%d guide=%d bound=%d"),
    Plan&&Plan->HasApplied(),bReady,Factory&&Factory->UsesVanilla(),*GetNameSafe(PC?PC->GetPawn():nullptr),
    Intro&&Intro->ShouldSkipOnboarding(),Ledgers,Claims,Sites,Book.IsValid()&&Book->bOutpostKitIssued,
    Book.IsValid()?Book->Expedition:-1,Book.IsValid()&&Book->BoundPlan.IsBound());
   if(bReady&&Book.IsValid()&&FParse::Param(FCommandLine::Get(),TEXT("HighwaterSmokeSave"))){
    if(auto* Session=UFGSaveSession::Get(W)){
     Session->SaveGame(TEXT("OvertimeSmoke"),FOnSaveGameComplete::CreateLambda([](bool Ok,const FText& Why,void*){
      UE_LOG(LogHighwater,Display,TEXT("HW smoke saved=%d %s"),Ok,*Why.ToString());
      FPlatformMisc::RequestExit(false);
     }),nullptr);
     return;
    }
   }
   FPlatformMisc::RequestExit(false);
  }),25.f,false);
 }
 auto* Coordinator=World.GetSubsystem<UFactoryWorldPlan>();
 if(!bReady||!Coordinator||!Coordinator->HasApplied())return;
 FString LedgerError;
 bool Valid=PrepareActivation(*Coordinator->GetPlan(),LedgerError);
 if(Valid&&World.GetNetMode()!=NM_Client){
  const auto* Outpost=AOutpostWorldState::Get(&World);
  const auto* Discoveries=AAnomalyDiscoveryState::Get(&World);
  if(!Outpost)for(TActorIterator<AOutpostWorldState> It(&World);It;++It){Outpost=*It;break;}
  if(!Discoveries)for(TActorIterator<AAnomalyDiscoveryState> It(&World);It;++It){Discoveries=*It;break;}
  Valid=ValidateLoadedCampaignState(Outpost,Discoveries,bMigrateLedger,LedgerError);
 }
 if(!Valid){
  UE_LOG(LogHighwater,Error,TEXT("%s"),*LedgerError);
  Coordinator->RejectAppliedWorld(LedgerError);
  bReady=false;
  return;
 }
 if(Book.IsValid()&&Book->HasAuthority()){
  Book->BindPlan(ActivePlan,Guide,bMigrateLedger?&MigrationCredits:nullptr);
  RestoreSiteTiming(*Book.Get());
 }
 if(auto* Phase=AFGGamePhaseManager::Get(&World)){
  Phase->mOnCurrentGamePhaseUpdated.AddUniqueDynamic(this,&UHighwaterWorld::Advanced);
  Phase->mOnGameCompleted.AddUniqueDynamic(this,&UHighwaterWorld::Completed);
 }
 PatchProducts();
 if(World.GetNetMode()!=NM_Client){
  int32 Checked=0,Incompatible=0;
  for(TActorIterator<AHWFieldStand> It(&World);It;++It){
   ++Checked;
   FString JobError;
   if(!It->CheckSavedJobs(FParse::Param(FCommandLine::Get(),TEXT("HighwaterMigrateLegacy")),JobError)){
    ++Incompatible;
    UE_LOG(LogHighwater,Warning,TEXT("Workshop %s failed preflight: %s Keeping campaign active. Factory Industry will recheck before production."),*It->GetName(),*JobError);
   }
  }
  UE_LOG(LogHighwater,Display,TEXT("Campaign active: %d workshops checked, %d incompatible at preflight."),Checked,Incompatible);
 }
 PrepareSpheres();
 // Change the scanner grants themselves before they are purchased. The
 // subsystem pass also handles imported unlocks and delayed replication.
 for(TObjectIterator<UFGUnlockScannableResource> Reward;Reward;++Reward)
  MapScanner(*Reward,TEXT("mResourcePairsToAddToScanner"));
 Survey();
 FWorldDelegates::LevelAddedToWorld.AddUObject(this,&UHighwaterWorld::MapSites);
 World.GetTimerManager().SetTimer(SurveyTimer,this,&UHighwaterWorld::Survey,3.f,true,.5f);
 HWCivil::Start(&World);
 if(auto* M=AFGSchematicManager::Get(&World)){
  M->PurchasedSchematicDelegate.AddUniqueDynamic(this,&UHighwaterWorld::Purchased);
  if(World.GetNetMode()!=NM_DedicatedServer){
   M->mOnActiveSchematicChanged.AddUniqueDynamic(this,&UHighwaterWorld::ActiveMilestoneChanged);
   ActiveMilestoneChanged(M->GetActiveSchematic());
  }
 }
 RefreshStudies();
 if(World.GetNetMode()!=NM_Client)
 {

  World.GetTimerManager().SetTimer(ServerSiteTimer,this,&UHighwaterWorld::ServerSiteTick,.25f,true,1.25f);
  World.GetTimerManager().SetTimer(MeterTimer,this,&UHighwaterWorld::Sample,1.f,true,1.f);
 }
 if(World.GetNetMode()!=NM_DedicatedServer)
 {
  World.GetTimerManager().SetTimer(InstrumentTimer,this,&UHighwaterWorld::UpdateInstrument,.125f,true,2.f);
  World.GetTimerManager().SetTimer(KeyTimer,this,&UHighwaterWorld::PollKeys,.025f,true,2.f);
 }
 if(FParse::Param(FCommandLine::Get(),TEXT("HighwaterCheck")))
 {
  SelfCheck();
  // Recheck lifetime after map startup without reloading anything by path.
  TArray<TWeakObjectPtr<UObject>> Art;
  for(TObjectIterator<UTexture2D> It;It;++It)if(It->GetPathName().StartsWith(TEXT("/Highwater/Works/I_")))Art.Add(*It);
  for(TObjectIterator<UStaticMesh> It;It;++It)if(It->GetPathName().StartsWith(TEXT("/Highwater/Works/SM_")))Art.Add(*It);
  FTimerHandle Audit;
  World.GetTimerManager().SetTimer(Audit,FTimerDelegate::CreateWeakLambda(this,[this,Art](){
   CheckFieldProducts();
   int32 Alive=0;for(auto Ref:Art)Alive+=Ref.IsValid();
   UE_LOG(LogHighwater,Display,TEXT("HighwaterCheck retained %d/%d meshes and icons"),Alive,Art.Num());
  }),7.f,false);
 }
}
void UHighwaterWorld::Deinitialize()
{
 if (DeskInput.IsValid())
  DeskInput->ControlMappingsRebuiltDelegate.RemoveDynamic(this, &UHighwaterWorld::RefreshDeskBindings);
 DeskInput.Reset();
 UndoCampaignActivation();
 if(auto* W=GetWorld())
 {
  FWorldDelegates::LevelAddedToWorld.RemoveAll(this);
  W->GetTimerManager().ClearTimer(SurveyTimer);
  W->GetTimerManager().ClearTimer(MilestoneRefresh);
  if(auto* Manager=AFGSchematicManager::Get(W))
   Manager->mOnActiveSchematicChanged.RemoveDynamic(this,&UHighwaterWorld::ActiveMilestoneChanged);
  W->GetTimerManager().ClearTimer(InstrumentTimer);
  W->GetTimerManager().ClearTimer(ServerSiteTimer);
  W->GetTimerManager().ClearTimer(MeterTimer);
  W->GetTimerManager().ClearTimer(KeyTimer);
  W->GetTimerManager().ClearTimer(RigTimer);
  Silence();
  if(bReady)if(auto* Phase=AFGGamePhaseManager::Get(W)){
   Phase->mOnCurrentGamePhaseUpdated.RemoveDynamic(this,&UHighwaterWorld::Advanced);
   Phase->mOnGameCompleted.RemoveDynamic(this,&UHighwaterWorld::Completed);
  }
  if(bReady)
   if(auto* M=AFGSchematicManager::Get(W))M->PurchasedSchematicDelegate.RemoveDynamic(this,&UHighwaterWorld::Purchased);
  if(auto* View=W->GetGameViewport();View&&Overlay.IsValid())View->RemoveViewportWidgetContent(Overlay.ToSharedRef());
 }
 UseHint.Reset();Panel.Reset();Board.Reset();SiteDesk.Reset();Receiver.Reset();Overlay.Reset();RouteRows.Reset();LastRowKey.Reset();
 Original.Empty();Super::Deinitialize();
}
void UHighwaterWorld::RefreshStudies()
{
 auto* Manager=AFGSchematicManager::Get(GetWorld());if(!Manager)return;
 Manager->PurchasedSchematicDelegate.AddUniqueDynamic(this,&UHighwaterWorld::Purchased);
 UClass* Studies[]={UHWStudy01::StaticClass(),UHWStudy02::StaticClass(),UHWStudy03::StaticClass(),UHWStudy04::StaticClass(),UHWStudy05::StaticClass(),UHWStudy06::StaticClass(),UHWStudy07::StaticClass(),UHWStudy08::StaticClass(),UHWStudy09::StaticClass(),UHWStudy10::StaticClass(),UHWStudy11::StaticClass(),UHWStudy12::StaticClass()};
 Known=0;
 for(int32 Index=0;Index<UE_ARRAY_COUNT(Studies);++Index)
  if(Manager->IsSchematicPurchased(Studies[Index]))Known|=1<<Index;
}
void UHighwaterWorld::ActiveMilestoneChanged(TSubclassOf<UFGSchematic> Step)
{
 auto* W=GetWorld();
 if(!W||W->bIsTearingDown||W->GetNetMode()==NM_DedicatedServer)return;
 auto& Timers=W->GetTimerManager();
 Timers.ClearTimer(MilestoneRefresh);
 MilestoneRefresh=Timers.SetTimerForNextTick(this,&UHighwaterWorld::ReconcileMilestoneRows);
}

void UHighwaterWorld::ReconcileMilestoneRows()
{
 auto* W=GetWorld();
 if(!W||W->bIsTearingDown)return;
 auto* Manager=AFGSchematicManager::Get(W);
 if(!Manager)return;
 const auto Active=Manager->GetActiveSchematic();
 const int32 Count=Active?UFGSchematic::GetCost(Active).Num():0;
 auto* Cost=FindObject<UClass>(nullptr,TEXT("/Game/FactoryGame/Interface/UI/InGame/ShoppingList/Widget_ActiveSchematicCost.Widget_ActiveSchematicCost_C"));
 if(!Cost)return;
 const auto* Handle=FindFProperty<FStructProperty>(Cost,TEXT("mUpdateHandle"));
 if(!Handle||Handle->Struct!=FTimerHandle::StaticStruct())return;
 // Native UMG rebuilds on selection. Removed rows can retain world timers
 // even after their panel has detached them and the cached cost is empty.
 TArray<UUserWidget*> Stale;
 for(TObjectIterator<UUserWidget> It;It;++It){
  auto* Row=*It;
  if(!IsValid(Row)||Row->GetClass()!=Cost||Row->GetWorld()!=W)continue;
  auto* Box=Row->GetParent();
  if(!Box||!Count||Box->GetChildIndex(Row)>=Count)Stale.Add(Row);
 }
 for(auto* Row:Stale){
  if(!IsValid(Row))continue;
  auto* Timer=Handle->ContainerPtrToValuePtr<FTimerHandle>(Row);
  W->GetTimerManager().ClearTimer(*Timer);
  Row->RemoveFromParent();
 }
 if(Stale.Num())UE_LOG(LogHighwater,Display,TEXT("Retired %d stale milestone cost rows"),Stale.Num());
}

void UHighwaterWorld::Purchased(TSubclassOf<UFGSchematic> Step)
{
 ActiveMilestoneChanged(Step);
 MapScanner(AFGUnlockSubsystem::Get(GetWorld()),TEXT("mScannableResourcesPairs"));
 if(!ShotIndex&&Step&&Book.IsValid()&&Book->Expedition>0&&
    (Step.Get()==UHWRiftCommission::StaticClass()||Step->GetPathName().StartsWith(TEXT("/Game/FactoryGame/Schematics/Progression/"))))UnlockChime();
 if(!Step||!Step->IsChildOf(UHWStep::StaticClass()))return;
 RefreshStudies();
 Queue(Step->GetName().RightChop(2));
}
void UHighwaterWorld::UpdateInstrument()
{
 auto* W=GetWorld();auto* View=W->GetGameViewport();
 auto* PC=W->GetFirstPlayerController();
 if(!PC||!View||!PC->IsLocalController())return;
 if(!Overlay.IsValid())
 {
  RefreshStudies();
  Overlay=SNew(SOverlay)
    +SOverlay::Slot()[SAssignNew(RouteRows,SOverlay)]
    +SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center).Padding(0,152,0,0)
    [SNew(HWField::SUsePrompt,UseHint,[Weak=TWeakObjectPtr<UHighwaterWorld>(this)](){
      return Weak.IsValid()?int32(Weak->ActiveDesk):0;
    })]
    +SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Center).Padding(42,80,30,124)
    [
     SNew(SScaleBox).Stretch(EStretch::ScaleToFit).StretchDirection(EStretchDirection::DownOnly)
     [SAssignNew(SiteDesk,SHWConsole,3)]
    ]
    +SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Center).Padding(23,68,23,56)
    [
     SNew(SScaleBox).Stretch(EStretch::ScaleToFit).StretchDirection(EStretchDirection::DownOnly)
     [
      SNew(SVerticalBox)
       +SVerticalBox::Slot().AutoHeight()[SAssignNew(Panel,SHWConsole,0)]
       +SVerticalBox::Slot().AutoHeight().Padding(0,11,0,0)[SAssignNew(Board,SHWConsole,1)]
     ]
    ]
    +SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Bottom).Padding(26,35,26,143)
    [
     SNew(SScaleBox).Stretch(EStretch::ScaleToFit).StretchDirection(EStretchDirection::DownOnly)
     [SAssignNew(Receiver,SHWConsole,2)]
    ];
  Overlay->SetVisibility(EVisibility::Collapsed);
  View->AddViewportWidgetContent(Overlay.ToSharedRef(),6);
 }
 TArray<HWOutputGuide::FRow> Rows;
 const bool ShowRoutes=HWOutputGuide::Current(PC,Rows,Overlay->GetCachedGeometry());
 FString RowKey;
 for(const auto& R:Rows)RowKey+=FString::Printf(TEXT("%s/%s/%d/%d/%d;"),*R.Label,*R.Pattern,FMath::RoundToInt(R.At.X),FMath::RoundToInt(R.At.Y),FMath::RoundToInt(R.Scale*100));
 if(RowKey!=LastRowKey){
  LastRowKey=RowKey;
  RouteRows->ClearChildren();
  for(const auto& R:Rows){
   RouteRows->AddSlot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(float(R.At.X),float(R.At.Y),0,0)
   [SNew(HWOutputGuide::SOutlet,R)];
  }
 }
 Dispatch();
 FString Msg;
 float Progress=0;
 const bool RadioOpen=!bInterrupted&&!Notice.IsEmpty()&&NoticeEnds>W->GetTimeSeconds();
 auto* LocalHUD=Cast<AFGHUD>(PC->GetHUD());
 auto* LocalUI=LocalHUD?LocalHUD->GetGameUI():nullptr;
 const bool ShowUse=ActiveDesk&&!PC->bShowMouseCursor&&!SiteUseKeys.IsEmpty()&&
    !(IsValid(LocalUI)&&LocalUI->HasActiveInteractWidget());
 if(UseHint.IsValid()){
  UseHint->SetVisibility(ShowUse?EVisibility::HitTestInvisible:EVisibility::Collapsed);
  if(ShowUse){
   FString Keys;
   for(const FKey& K:SiteUseKeys)if(K.IsValid()&&!K.IsGamepadKey()){
    if(!Keys.IsEmpty())Keys+=TEXT(" / ");
    Keys+=K.GetDisplayName().ToString();
   }
   if(Keys.IsEmpty())for(const FKey& K:SiteUseKeys)if(K.IsValid()){Keys=K.GetDisplayName().ToString();break;}
   if(UseHint->GetText().ToString()!=Keys)UseHint->SetText(FText::FromString(Keys));
  }
 }
 const bool AtDesk=ActiveDesk&&DeskOpen&&!PC->bShowMouseCursor&&!(IsValid(LocalUI)&&LocalUI->HasActiveInteractWidget());
 const bool LogOpen=bBoard&&!AtDesk&&!PC->bShowMouseCursor;
 SiteDesk->Display(AtDesk?DeskText:FString(),DeskProgress,ActiveDesk);
 Receiver->Display(RadioOpen?Notice.Mid(Notice.Find(TEXT("\n"))+1):FString(),float(1.-(NoticeEnds-W->GetTimeSeconds())/NoticeDuration));
 Board->Display(LogOpen&&!SiteText.IsEmpty()?SiteText:(LogOpen?Orders():FString()),Book.IsValid()?Book->Expedition/28.f:0.f,0);
 if(bMeter&&PC->GetPawn()&&!PC->bShowMouseCursor)
 {
  FVector Eye;FRotator Face;PC->GetPlayerViewPoint(Eye,Face);
  FHitResult Contact;
  W->LineTraceSingleByChannel(Contact,Eye,Eye+Face.Vector()*2400,ECC_Visibility,FCollisionQueryParams(SCENE_QUERY_STAT(HighwaterInspect),false,PC->GetPawn()));
  AFGBuildableManufacturer* Plant=Cast<AFGBuildableManufacturer>(Contact.GetActor());
  if(Plant!=Subject.Get()){Subject=Plant;Observed=Busy=Idle=Longest=0;}
  if(Plant)Progress=Plant->GetProductionProgress();
  UClass* Recipe=Plant?Plant->GetCurrentRecipe().Get():nullptr;
  if(Cast<AFGBuildableTradingPost>(Contact.GetActor()))
  {
   Msg=TEXT("HIGHWATER     /     WORKS DISPATCH");
   auto* M=AFGSchematicManager::Get(W);
   if(M&&M->GetActiveSchematic()){
    auto Contract=M->GetActiveSchematic();
    Msg+=TEXT("\n")+UFGSchematic::GetSchematicDisplayName(Contract).ToString();
    int32 Total=0,Unpaid=0;
    for(const auto& X:UFGSchematic::GetCost(Contract))Total+=X.Amount;
    for(const auto& X:M->GetRemainingCostFor(Contract)){
     Unpaid+=X.Amount;
     Msg+=TEXT("\n")+UFGItemDescriptor::GetItemName(X.ItemClass).ToString()+TEXT("   ")+FString::FromInt(X.Amount);
    }
    Progress=Total?1.f-float(Unpaid)/Total:1.f;
   }else Msg+=TEXT("\nSelect a shipment at the terminal.");
  }
  else if(auto* End=Cast<AHWRopeBase>(Plant))Msg=End->RopeStatus();
  else if(Recipe)
  {
   bool Active=Plant->IsProducing();
   Observed+=.125f;
   if(Active){Busy+=.125f;Idle=0;}else Idle+=.125f;
   Longest=FMath::Max(Idle,Longest);
   Msg+=FString::Printf(TEXT("%s    %.0f%%    %s"),*UFGRecipe::GetRecipeName(Recipe).ToString(),100*Plant->GetCurrentPotential(),Active?TEXT("running"):TEXT("waiting"));
   if(auto* Head=Cast<AHWMineHeadBase>(Plant))Msg+=TEXT("\n")+Head->MineStatus();
   if(auto* Engine=Cast<AHWSteamBase>(Plant))Msg+=FString::Printf(TEXT("\nAlternator    %.1f MW"),Engine->GetPowerInfo()?Engine->GetPowerInfo()->GetBaseProduction():0.f);
   const float Cycle=Plant->GetProductionCycleTime();
   if(Cycle>0.f&&FMath::IsFinite(Cycle)){
    Msg+=FString::Printf(TEXT("\n%.1f s per batch"),Cycle);
    if(Active)Msg+=FString::Printf(TEXT("    %.1f s left"),Cycle*(1.f-Progress));
    for(auto Out:Recipe->GetDefaultObject<UFGRecipe>()->GetProducts()){
     const bool Liquid=UFGItemDescriptor::GetForm(Out.ItemClass)!=EResourceForm::RF_SOLID;
     Msg+=FString::Printf(TEXT("\nRated    %.2f%s/min    %s"),60.*Out.Amount/(Cycle*(Liquid?1000.:1.)),Liquid?TEXT(" mÃ‚Â³"):TEXT(""),*UFGItemDescriptor::GetItemName(Out.ItemClass).ToString());
    }
   }
   if(!Active)
   {
    FString Reason;
    if(Plant->IsProductionPaused())Reason=TEXT("Standby");
    else if(!Plant->HasPower())Reason=TEXT("No power");
    else if(auto* Input=Plant->GetInputInventory()){
     auto* R=Recipe->GetDefaultObject<UFGRecipe>();
     for(auto I:R->GetIngredients()){
      const int32 Missing=I.Amount-Input->GetNumItems(I.ItemClass);
      if(Missing<=0)continue;
      if(!Reason.IsEmpty())Reason+=TEXT("\n");
      Reason+=TEXT("Needs ")+HWField::Quantity(I.ItemClass,Missing)+TEXT(" more    ")+UFGItemDescriptor::GetItemName(I.ItemClass).ToString();
     }
     if(auto* Output=Plant->GetOutputInventory())for(auto I:R->GetProducts())if(Output->GetNumItems(I.ItemClass)+I.Amount>UFGItemDescriptor::GetStackSize(I.ItemClass)){if(!Reason.IsEmpty())Reason+=TEXT("\n");Reason+=TEXT("Clear ")+UFGItemDescriptor::GetItemName(I.ItemClass).ToString()+TEXT(" outlet");break;}
    }
    if(!Reason.IsEmpty())Msg+=TEXT("\n")+Reason;
   }
   if(Known&2)Msg+=FString::Printf(TEXT("\nActive %.0f%% over %.1f s"),100*Busy/Observed,Observed);
   if(Known&256)Msg+=FString::Printf(TEXT("    Longest stop %.1f s"),Longest);
   if(Known&4)
   {
    auto* Plan=Recipe->GetDefaultObject<UFGRecipe>();
    Msg+=TEXT("\nIn    ")+HWField::Stock(Plan->GetIngredients(),Plant->GetInputInventory());
    Msg+=TEXT("\nOut    ")+HWField::Stock(Plan->GetProducts(),Plant->GetOutputInventory());
   }
  }
  else Msg+=Plant?TEXT("Select a recipe"):TEXT("Look at a production machine within 24 m");
  if(Known&8)
  {
   const double Z=PC->GetPawn()->GetActorLocation().Z;
   Msg+=FString::Printf(TEXT("\nElevation %.1f m"),Z*.01);
   if(Contact.bBlockingHit)Msg+=FString::Printf(TEXT("    Target %+.1f m"),(Contact.ImpactPoint.Z-Z)*.01);
  }
  if(Known&2048)
  {
   double Best=DBL_MAX;FVector Target=FVector::ZeroVector;
   for(TActorIterator<AFGResourceNode> It(W);It;++It)
   {
    if(It->GetResourceClass()!=UFPMaterial_Siderite::StaticClass()||!It->CanPlaceResourceExtractor())continue;
    double D=FVector::Distance(Eye,It->GetActorLocation());if(D<Best){Best=D;Target=It->GetActorLocation();}
   }
   Msg+=(Best<DBL_MAX?FString::Printf(TEXT("\nTin-bearing siderite    %.0f m    (%.0f, %.0f)"),Best*.01,Target.X*.01,Target.Y*.01):FString(TEXT("\nNo tin-bearing seams in survey range")));
  }
 }
 else{Subject.Reset();Observed=Busy=Idle=Longest=0;}
 if(WorkshopOpen&&!PC->bShowMouseCursor){Msg=WorkshopDisplay;Progress=0;}
 if(!WorkshopOpen && !PC->bShowMouseCursor){
  auto* Worker=Cast<AFGCharacterPlayer>(PC->GetPawn());
  auto* Gun=Worker?Worker->GetBuildGun():nullptr;
  auto* Build=Gun&&Gun->IsEquipped()?Cast<UFGBuildGunStateBuild>(Gun->GetCurrentState()):nullptr;
  auto* Holo=Build?Build->GetHologram():nullptr;
  if(Holo && Holo->GetBuildClass() && Holo->GetBuildClass()->IsChildOf(AHWFieldStand::StaticClass())){
   int32 Used,Total;
   AHWFieldStand::HasFreeDrive(W,Used,Total);
   Msg=FString::Printf(TEXT("Portable drives   %d / %d in use"),Used,Total);
   Progress=0;
  }
 }
 Panel->Display(Msg,Progress);
 Overlay->SetVisibility(!ShowUse&&!ShowRoutes&&Msg.IsEmpty()&&!RadioOpen&&!LogOpen&&!AtDesk?EVisibility::Collapsed:EVisibility::HitTestInvisible);
}
void UHighwaterWorld::MapSites(ULevel* Level,UWorld* World)
{
 if(!Level||World!=GetWorld())return;
 extern void HWStreamedDrop(AActor*);
 for(AActor* A:Level->Actors){CommissionSphere(A);HWStreamedDrop(A);}
 for(AActor* A:Level->Actors)if(auto* N=Cast<AFGResourceNode>(A))
  {if(auto** New=SeamTypes.Find(N->GetResourceClass().Get()))N->SetResourceClass(*New);DressNode(N);}
}
int32 UHighwaterWorld::MapScanner(UObject* Owner,FName Field)
{
 if(!Owner)return 0;
 auto* Prop=FindFProperty<FArrayProperty>(Owner->GetClass(),Field);
 auto* Inner=Prop?CastField<FStructProperty>(Prop->Inner):nullptr;
 if(!Inner||Inner->Struct!=FScannableResourcePair::StaticStruct())return 0;
 auto& Pairs=*Prop->ContainerPtrToValuePtr<TArray<FScannableResourcePair>>(Owner);
 int32 Changed=0;
 for(auto& Pair:Pairs)
  if(auto** New=SeamTypes.Find(Pair.ResourceDescriptor.Get())){Pair.ResourceDescriptor=*New;++Changed;}
 // Replay of a stock unlock on a restored save must not add a second entry.
 if(Changed)for(int32 I=Pairs.Num()-1;I>0;--I)
  for(int32 J=0;J<I;++J)
   if(Pairs[I].ResourceDescriptor==Pairs[J].ResourceDescriptor&&Pairs[I].ResourceNodeType==Pairs[J].ResourceNodeType){Pairs.RemoveAt(I);break;}
 return Changed;
}
void UHighwaterWorld::Survey()
{
 UWorld* W=GetWorld();
 RefreshSpheres();
 // Catch deferred deposit initialization, including deposits restored by a save.
 // SetResourceClass leaves location, mesh, occupancy, amount and purity alone.
 int32 Changed=0,Failed=0,Remapped=0;
 for(TActorIterator<AFGResourceNode> It(W);It;++It)
 {
  auto** New=SeamTypes.Find(It->GetResourceClass().Get());
  if(New)It->SetResourceClass(*New);
  DressNode(*It);if(!New)continue;
  if(It->GetResourceClass().Get()!=*New)++Failed;else ++Changed;
 }
 // Keep the game's progression for each scanner entry, including later unlocks.
 Remapped=MapScanner(AFGUnlockSubsystem::Get(W),TEXT("mScannableResourcesPairs"));
 if(Changed||Remapped)UE_LOG(LogHighwater,Display,TEXT("Highwater seams changed=%d scanner=%d failed=%d"),Changed,Remapped,Failed);
}
