#include "MineHead.h"
#include "WorksPreview.h"
#include "IndustryDriveService.h"
#include "WorksCatalog.h"
#include "FGRecipeManager.h"
#include "Registry/ModContentRegistry.h"
#include "FGInventoryComponent.h"
#include "Buildables/FGBuildableResourceExtractorBase.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Net/UnrealNetwork.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UObject/UnrealType.h"

namespace HWMine
{
 constexpr const TCHAR* DrillHelp=TEXT("Place on or beside an unlocked ore node, within 7.5 m of its centre. Uses one shared drive. Collect ore by hand. Stops when full. 20 / 40 / 80 per minute by purity.");
 constexpr const TCHAR* GridHelp=TEXT("Snaps to the centre of a free ore node. Rotate to aim the conveyor output. Requires 5 MW. 30 / 60 / 120 per minute by purity.");
 struct FFieldJob {int32 Gate;UClass* Plan;UClass* Ore;UClass* Product;const TCHAR* Title;};
 static const TArray<FFieldJob>& Jobs()
 {
  static const TArray<FFieldJob> List={
   {1,UHWDrillSiderite::StaticClass(),UHWPartSiderite::StaticClass(),UFPMaterial_Siderite::StaticClass(),TEXT("Drill Siderite")},
   {1,UHWDrillChalcopyrite::StaticClass(),UHWPartChalcopyrite::StaticClass(),UFPMaterial_Chalcopyrite::StaticClass(),TEXT("Drill Chalcopyrite")},
   {1,UHWDrillMarl::StaticClass(),UHWPartMarl::StaticClass(),UFPMaterial_Marl::StaticClass(),TEXT("Drill Chalk")},
   {9,UHWDrillShale::StaticClass(),UHWPartShale::StaticClass(),UFPMaterial_Shale::StaticClass(),TEXT("Drill Bituminous Coal")},
   {6,UHWDrillQuartzite::StaticClass(),UHWPartQuartzite::StaticClass(),UFPMaterial_Quartzite::StaticClass(),TEXT("Drill Quartzite")},
   {6,UHWDrillBrimstone::StaticClass(),UHWPartBrimstone::StaticClass(),UFPMaterial_Brimstone::StaticClass(),TEXT("Drill Native Sulfur")},
   {6,UHWDrillAuriferite::StaticClass(),UHWPartAuriferite::StaticClass(),UFPMaterial_Auriferite::StaticClass(),TEXT("Drill Calaverite")},
   {6,UHWDrillBreccia::StaticClass(),UHWPartBreccia::StaticClass(),UFPMaterial_Breccia::StaticClass(),TEXT("Drill Fluorite")},
   {18,UHWDrillLaterite::StaticClass(),UHWPartLaterite::StaticClass(),UFPMaterial_Laterite::StaticClass(),TEXT("Drill Laterite")},
   {22,UHWDrillVeinstone::StaticClass(),UHWPartVeinstone::StaticClass(),UFPMaterial_Veinstone::StaticClass(),TEXT("Drill Uraninite")},
  };
  return List;
 }
 static int32 LessonGate(const FFieldJob& Job)
 {
  if(Job.Plan==UHWDrillChalcopyrite::StaticClass())return 4;
  if(Job.Plan==UHWDrillMarl::StaticClass())return 5;
  return 0;
 }
 static bool PrepareDrill()
 {
  if(!GetDefault<UHWPlaceFieldDrill>()->GetProducts().IsEmpty())return true;
  auto* Gun=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"));
  if(!Gun)return false;
  GetMutableDefault<UHWBuildFieldDrill>()->Setup(AHWFieldDrill::StaticClass(),TEXT("FieldDrill"),TEXT("Field Drill"),DrillHelp,1,UHWSectionExtraction::StaticClass(),false);
  GetMutableDefault<UHWPlaceFieldDrill>()->Setup(TEXT("Field Drill"),{},{FItemAmount(UHWBuildFieldDrill::StaticClass(),1)},1,Gun);
  GetMutableDefault<UHWBuildGridDrill>()->Setup(AHWGridDrill::StaticClass(),TEXT("GridDrill"),TEXT("Powered Miner"),GridHelp,2,UHWSectionExtraction::StaticClass(),false);
  GetMutableDefault<UHWPlaceGridDrill>()->Setup(TEXT("Powered Miner"),{{UFPMaterial_Sheet::StaticClass(),6},{UFPMaterial_Rivets::StaticClass(),12},{UFPProduct_Wire::StaticClass(),8}},{{UHWBuildGridDrill::StaticClass(),1}},1,Gun);
  for(const auto& Entry:Jobs())
   Entry.Plan->GetDefaultObject<UHWPlan>()->Setup(Entry.Title,{},{FItemAmount(Entry.Product,1)},1.5f,AHWFieldDrill::StaticClass(),nullptr,AHWGridDrill::StaticClass());
  return true;
 }
}
bool HWPrepareDrillRecipes() { return HWMine::PrepareDrill(); }

void HWRegisterDrillRecipes(UModContentRegistry* Registry)
{
 for(const auto& Job:HWMine::Jobs())Registry->RegisterRecipe(TEXT("Highwater"),Job.Plan);
 Registry->RegisterRecipe(TEXT("Highwater"),UHWPlaceFieldDrill::StaticClass());
 Registry->RegisterRecipe(TEXT("Highwater"),UHWPlaceGridDrill::StaticClass());
}

UClass* HWInventoryOre(UClass* Deposit)
{
 for(const auto& Job:HWMine::Jobs())if(Job.Ore==Deposit)return Job.Product;
 return nullptr;
}

UClass* AHWMineHeadBase::DepositForProduct(UClass* Product) const
{
 for(const auto& Job:HWMine::Jobs())if(Job.Product==Product)return Job.Ore;
 return Product;
}

// Highwater decides which ore jobs the player's training has unlocked.
static AIndustryMineMachine::FOreRecipes HWAvailableOres(UWorld* World)
{
 AIndustryMineMachine::FOreRecipes Offers;
 if(auto* Manager=World?AFGRecipeManager::Get(World):nullptr)
  for(const auto& Job:HWMine::Jobs())
   if(Manager->GetAllAvailableRecipes().Contains(Job.Plan))Offers.Add(Job.Ore,Job.Plan);
 return Offers;
}
static FPlans HWLocalOres(UWorld* World,FVector Here,bool Portable,const AFGResourceNode* Own)
{
 return AIndustryMineMachine::LocalOreRecipes(World,Here,Portable,Own,HWAvailableOres(World));
}
AFGResourceNode* HWPoweredNode(UWorld* World,FVector Here,AFGResourceNode* Direct)
{
 return AIndustryMineMachine::FindPoweredNode(World,Here,Direct,HWAvailableOres(World));
}
bool HWDrillSite(UWorld* W,FVector At,bool Portable){
 if(Portable)return !HWLocalOres(W,At,true,nullptr).IsEmpty();
 auto* Node=HWPoweredNode(W,At,nullptr);
 return Node&&At.Equals(Node->GetPlacementLocation(Node->GetActorLocation()),2.)&&
        AIndustryMineMachine::InCompactReach(At,Node->GetActorLocation(),false);
}
void HWFilterDrillRecipes(const AFGBuildableManufacturer* Machine,FPlans& Recipes)
{
 if (const auto* Drill = Cast<AHWCompactDrill>(Machine)){
  Recipes=HWLocalOres(Drill->GetWorld(),Drill->GetActorLocation(),Drill->IsA<AHWFieldDrill>(),Drill->BoundOreNode());
 }
}
void AHWCompactDrill::DetectOre()
{
 SelectLocalRecipe(HWLocalOres(GetWorld(),GetActorLocation(),IsA<AHWFieldDrill>(),BoundOreNode()));
}
extern int HWTraining(UWorld* World);
void HWFieldDrillPlans(UWorld* World,int Order)
{
 if(!World||!HWMine::PrepareDrill()||World->GetNetMode()==NM_Client)return;
 auto* RM=AFGRecipeManager::Get(World);
 if(!RM)return;
 const auto& Available=RM->GetAllAvailableRecipes();
 TArray<TSubclassOf<UFGRecipe>> Retired;
 bool AddedOre = false;
 auto Grant=[&](UClass* Plan,int Gate){
  if(Available.Contains(Plan)){
   if(Order<Gate)Retired.Add(Plan);
  }else if(Order>=Gate){
   if(Plan==UHWPlaceFieldDrill::StaticClass())RM->AddAvailableItemDescriptor(UHWBuildFieldDrill::StaticClass());
   RM->AddAvailableRecipe(Plan);
  }
 };
 Grant(UHWPlaceFieldDrill::StaticClass(),1);
 const int Course=HWTraining(World);
 Grant(UHWPlaceGridDrill::StaticClass(),Course>=4?1:MAX_int32);
 for(const auto& Job:HWMine::Jobs()){
  const int Required=HWMine::LessonGate(Job);
  const bool WasAvailable = Available.Contains(Job.Plan);
  Grant(Job.Plan,Course>=Required?Job.Gate:MAX_int32);
  AddedOre |= !WasAvailable && Available.Contains(Job.Plan);
 }
 if(Retired.Num())RM->RemoveAvailableRecipes(Retired);
 // Legacy drills can load before the campaign grants their first ore recipe.
 if (AddedOre){
  for (TActorIterator<AHWCompactDrill> It(World); It; ++It)
   if (It->HasActorBegunPlay() && !It->GetIsDismantled() && !It->GetCurrentRecipe() && !It->BoundOreNode())
    It->DetectOre();
 }
}

#if WITH_EDITOR
#include "Dom/JsonObject.h"
void HWAuditFieldResources(FJsonObject& Data)
{
 HWMine::PrepareDrill();
 TArray<TSharedPtr<FJsonValue>> Nodes;
 for(const auto& Job:HWMine::Jobs()){
  auto Row=MakeShared<FJsonObject>();
  Row->SetStringField(TEXT("node"),Job.Ore->GetPathName());
  Row->SetStringField(TEXT("item"),Job.Product->GetPathName());
  Row->SetStringField(TEXT("recipe"),Job.Plan->GetPathName());
  Row->SetNumberField(TEXT("guide"),Job.Gate);
  Row->SetNumberField(TEXT("lesson"),HWMine::LessonGate(Job));
  Nodes.Add(MakeShared<FJsonValueObject>(Row));
 }
 Data.SetArrayField(TEXT("fieldOres"),MoveTemp(Nodes));
}
#endif

AHWCompactDrill::AHWCompactDrill()
{
 const bool Powered=IsA<AHWGridDrill>();
 InitCompactDrill(Powered,Powered?HWMine::GridHelp:HWMine::DrillHelp);
}
void AHWCompactDrill::BeginPlay()
{
 HWMine::PrepareDrill();
 Super::BeginPlay();
 if (HasAuthority()){
  mCurrentRecipeChanged.AddUniqueDynamic(this, &AHWCompactDrill::SyncOreOutput);
  SyncOreOutput(GetCurrentRecipe());
 }
}

void AHWCompactDrill::SyncOreOutput(TSubclassOf<UFGRecipe> Recipe)
{
 // Restored compact drills can retain the manufacturer's placeholder filter.
 // Match only the assigned single-product job and leave stored stacks intact.
 auto* Output = GetOutputInventory();
 if (!HasAuthority() || !Recipe || !Output || Output->GetSizeLinear() < 1) return;
 const auto& Products = Recipe.GetDefaultObject()->GetProducts();
 if (Products.Num() == 1 && Products[0].ItemClass &&
     Output->GetAllowedItemOnIndex(0) != Products[0].ItemClass)
  Output->SetAllowedItemOnIndex(0, Products[0].ItemClass);
}

void AHWFieldDrill::BeginPlay()
{
 Super::BeginPlay();
 SyncDrive();
 if(HasAuthority())AHWFieldStand::Reconcile(GetWorld());
}
void AHWFieldDrill::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
 Super::GetLifetimeReplicatedProps(OutLifetimeProps);
 DOREPLIFETIME(AHWFieldDrill,bHasDrive);
}
void AHWFieldDrill::SyncDrive(){Drive.Store(bHasDrive);ShowCartridge(bHasDrive);}
void AHWFieldDrill::SetDrive(bool Enabled)
{
 if(bHasDrive==Enabled)return;
 bHasDrive=Enabled;
 SyncDrive();
 ForceNetUpdate();
}
void AHWFieldDrill::ReserveDrive(AHWLogbook* Book,int32 Limit)
{
 if(Retired||IsActorBeingDestroyed()||GetIsDismantled()||GetIsPendingDismantleRemoval())return;
 auto& Pool=Book->DriveOwners;
 auto* Service=GetWorld()->GetSubsystem<UIndustryDriveService>();
 if(!Service||Service->HasPendingConstruction(this))return;
 const int32 Slot=Service->ClaimSavedOwner(Pool,Limit,BindDriveIdentity(Pool));
 SetDrive(Slot>=0&&Slot<Limit);
}
FString AHWFieldDrill::BindDriveIdentity(TArray<FString>& Owners)
{
 return UIndustryDriveService::BindSavedOwner(this,DriveIdentity,Owners,
  FParse::Param(FCommandLine::Get(),TEXT("HighwaterMigrateLegacy")));
}
void AHWFieldDrill::ReturnDrive()
{
 if(!HasAuthority()||Retired)return;
 Retired=true;
 SetDrive(false);
 if(auto* Service=GetWorld()->GetSubsystem<UIndustryDriveService>())
  for(TActorIterator<AHWLogbook> It(GetWorld());It;++It)Service->ReleaseSavedOwner(It->DriveOwners,SlotName());
}
void AHWFieldDrill::Dismantle_Implementation()
{
 ReturnDrive();
 Super::Dismantle_Implementation();
}
void AHWFieldDrill::EndPlay(const EEndPlayReason::Type Reason)
{
 if(Reason==EEndPlayReason::Destroyed)ReturnDrive();
 Super::EndPlay(Reason);
}
EIndustryFrame AHWMineHeadBase::MachineFrame() const
{
 if(IsA<AHWFieldDrill>()) return EIndustryFrame::FieldDrill;
 if(IsA<AHWGridDrill>()) return EIndustryFrame::GridDrill;
 return EIndustryFrame::Powered;
}
TSubclassOf<AFGFactoryHologram> AHWMineHeadBase::PreviewClass() const
{
 return AHWWorksPreview::StaticClass();
}
