#include "IndustryResourceMachines.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Buildables/FGBuildableResourceExtractorBase.h"
#include "Engine/World.h"
#include "Engine/Level.h"
#include "EngineUtils.h"
#include "FGInventoryComponent.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "UObject/UnrealType.h"

namespace IndustryMine
{
 constexpr double Reach=2400.;
 // Count the Field Drill's footplate when the cursor is on a ledge at
 // the edge of a deposit. Powered heads still need a centred connection.
 static int32 Debit(const UFGRecipe* Plan,bool Dry)
 {
  const auto& Goods=Plan->GetProducts();
  if(Dry)return Goods.Num()==1&&Plan->GetIngredients().IsEmpty()?Goods[0].Amount:0;
  if(Goods.Num()!=2||Goods[0].Amount<=0||Goods[1].Amount<=0)return 0;
  return Goods[0].Amount+Goods[1].Amount;
 }
 static bool Enough(AFGResourceNode* Node,int32 Amount)
 {
  if(!Node->HasAnyResources())return false;
  if(Node->GetResourceAmount()==RA_Infinite)return true;
  // The SDK exposes formatted text but no numeric getter for a finite
  // node. Never drain a short last batch that could not produce its ore.
  const auto* Left=FindFProperty<FIntProperty>(Node->GetClass(),TEXT("mResourcesLeft"));
  return Left&&Left->GetPropertyValue_InContainer(Node)>=Amount;
 }
 static bool HasStockExtractor(AFGResourceNode* Node)
 {
  for(TActorIterator<AFGBuildableResourceExtractorBase> It(Node->GetWorld());It;++It)
   if(!It->GetIsDismantled()&&It->GetExtractableResource().GetObject()==Node)return true;
  return false;
 }
}

bool AIndustryMineMachine::InCompactReach(FVector Here,FVector Node,bool bPortable)
{
 const double Radius=bPortable?750.:450.;
 const double Height=bPortable?350.:240.;
 return FMath::Abs(Here.Z-Node.Z)<=Height&&FVector::DistSquared2D(Here,Node)<=Radius*Radius;
}

TArray<TSubclassOf<UFGRecipe>> AIndustryMineMachine::LocalOreRecipes(UWorld* World,FVector Here,bool bPortable,
 const AFGResourceNode* Own,const FOreRecipes& Available)
{
 TArray<TSubclassOf<UFGRecipe>> Result;
 if(!World||Available.IsEmpty())return Result;
 double Closest=DBL_MAX;
 for(TActorIterator<AFGResourceNode> It(World);It;++It){
  auto* Node=*It;
  if(!InCompactReach(Here,Node->GetActorLocation(),bPortable)||!Node->CanPlaceResourceExtractor()||
     !Node->CanBecomeOccupied()||!Node->HasAnyResources()||(!bPortable&&Node!=Own&&Node->IsOccupied()))continue;
  const auto* Recipe=Available.Find(Node->GetResourceClass());
  if(!Recipe||!*Recipe)continue;
  const int32 Index=Result.AddUnique(*Recipe);
  const double Distance=FVector::DistSquared(Here,Node->GetActorLocation());
  if(Distance<Closest){Closest=Distance;Result.Swap(0,Index);}
 }
 return Result;
}

AFGResourceNode* AIndustryMineMachine::FindPoweredNode(UWorld* World,FVector Here,AFGResourceNode* Direct,
 const FOreRecipes& Available)
{
 const auto Open=[&](const AFGResourceNode* Node){
  return IsValid(Node)&&Node->GetWorld()==World&&!Node->IsOccupied()&&Node->CanBecomeOccupied()&&
    Node->CanPlaceResourceExtractor()&&Node->HasAnyResources()&&Available.Contains(Node->GetResourceClass());
 };
 if(!World||Available.IsEmpty())return nullptr;
 if(Direct)return Open(Direct)?Direct:nullptr;
 AFGResourceNode* Best=nullptr;
 double Nearest=DBL_MAX;
 for(TActorIterator<AFGResourceNode> It(World);It;++It){
  auto* Node=*It;
  if(!InCompactReach(Here,Node->GetActorLocation(),true))continue;
  const double Distance=FVector::DistSquared(Here,Node->GetPlacementLocation(Node->GetActorLocation()));
  if(Distance<Nearest&&Open(Node)){Best=Node;Nearest=Distance;}
 }
 return Best;
}

void AIndustryMineMachine::InitCompactDrill(bool bPowered,const TCHAR* Description)
{
 InitWorks(bPowered?TEXT("GridDrill"):TEXT("FieldDrill"),bPowered?TEXT("Powered Miner"):TEXT("Field Drill"),
  Description,504,468,470,bPowered?5:0,0,bPowered?1:0,0,0);
 const auto Part=[this](const TCHAR* Name,const TCHAR* Asset,FVector Position){
  auto* Component=CreateDefaultSubobject<UStaticMeshComponent>(FName(Name));
  Component->SetupAttachment(GetRootComponent());
  Component->SetMobility(EComponentMobility::Movable);
  Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  Component->SetGenerateOverlapEvents(false);
  Component->SetCanEverAffectNavigation(false);
  ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(*IndustryArtPath(Asset));
  Component->SetStaticMesh(Mesh.Object);
  Component->SetRelativeLocation(Position);
  return Component;
 };
 Auger=Part(TEXT("CuttingFlight"),TEXT("SM_FieldAuger"),FVector(-102,0,0));
 Cartridge=Part(TEXT("PortableDrive"),TEXT("SM_FieldMotor"),FVector(57,-158,120));
 ShowCartridge(bPowered);
 mCanChangePotential=false;
 mCanChangeProductionBoost=false;
 if(!bPowered)OverridePowerConsumption(false);
}

void AIndustryMineMachine::ShowCartridge(bool Visible){if(Cartridge)Cartridge->SetVisibility(Visible);}

void AIndustryMineMachine::SpinDrill()
{
 if(!Auger||!WasRecentlyRendered(.35f)||!IsProducing())return;
 const double Turn=2.*PI*FMath::Clamp(double(GetProductionProgress()),0.,1.);
 Auger->SetRelativeLocationAndRotation(FVector(-102,0,6.*(FMath::Cos(Turn)-1.)),FQuat(FVector::UpVector,-Turn*4.));
}

void AIndustryMineMachine::SelectLocalRecipe(const TArray<TSubclassOf<UFGRecipe>>& Choices)
{
 if(HasAuthority()&&!Choices.IsEmpty()&&!Choices.Contains(GetCurrentRecipe())&&
    (!mOutputInventory||mOutputInventory->IsEmpty()))SetRecipe(Choices[0]);
}

void AIndustryMineMachine::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
 Super::GetLifetimeReplicatedProps(OutLifetimeProps);
 DOREPLIFETIME(AIndustryMineMachine,HeadGrade);
 DOREPLIFETIME(AIndustryMineMachine,HasSeam);
}
void AIndustryMineMachine::ApplyGrade()
{
 mManufacturingSpeed=NodeFactor()*((MachineFrame()==EIndustryFrame::GridDrill)?1.5f:1.f);
}
int32 AIndustryMineMachine::ReservedOre() const
{
 return FPlatformAtomics::AtomicRead(&ChargeInDrill);
}
FString AIndustryMineMachine::MineStatus() const
{
 if(IsCompact()&&HasSeam&&!HeadGrade)return TEXT("Assigned ore node unavailable. Check the node or replace the drill.");
 if(IsCompact()&&!HeadGrade)return TEXT("Place the drill on an unlocked ore node.");
 if(!GetCurrentRecipe())return TEXT("Select the ore under the drill.");
 if(!HeadGrade)return TEXT("No free matching node within 24 m. Check the ore and clear other miners.");
 const TCHAR* Grade=HeadGrade==1?TEXT("Impure"):HeadGrade==4?TEXT("Pure"):TEXT("Normal");
 return FString::Printf(TEXT("%s node connected   %.0f ore/min at 100%%"),Grade,((MachineFrame()==EIndustryFrame::FieldDrill)?40.f:(MachineFrame()==EIndustryFrame::GridDrill)?60.f:180.f)*NodeFactor());
}
void AIndustryMineMachine::BeginPlay()
{
 Super::BeginPlay();
 if(Auger&&GetNetMode()!=NM_DedicatedServer)
  GetWorldTimerManager().SetTimer(DrillTimer,this,&AIndustryMineMachine::SpinDrill,1.f/30.f,true);
 if(!HasAuthority())return;
 if(IsCompact()){
  if(mInputInventory&&mInputInventory->GetSizeLinear()<1)mInputInventory->Resize(1);
  if(mOutputInventory&&mOutputInventory->GetSizeLinear()<1)mOutputInventory->Resize(1);
  if (!GetCurrentRecipe()){
   if (HasSeam && BoreJob) SetRecipe(BoreJob);
   else if (!HasSeam) DiscoverLocalOre();
  }
  if (GetCurrentRecipe() && !BoreJob) BoreJob = GetCurrentRecipe();
  RestoreCompactNode(nullptr, GetWorld());
  FWorldDelegates::LevelAddedToWorld.AddUObject(this, &AIndustryMineMachine::RestoreCompactNode);
 }
 mCurrentRecipeChanged.AddUniqueDynamic(this,&AIndustryMineMachine::JobChanged);
 GetWorldTimerManager().SetTimer(ServiceHandle,this,&AIndustryMineMachine::ServiceDrill,.25f,true,.5f);
}
void AIndustryMineMachine::EndPlay(const EEndPlayReason::Type Reason)
{
 GetWorldTimerManager().ClearTimer(DrillTimer);
 StopDrill();
 Super::EndPlay(Reason);
}
void AIndustryMineMachine::Dismantle_Implementation()
{
 StopDrill();
 Super::Dismantle_Implementation();
}
void AIndustryMineMachine::StopDrill()
{
 if(!HasAuthority())return;
 FWorldDelegates::LevelAddedToWorld.RemoveAll(this);
 GetWorldTimerManager().ClearTimer(ServiceHandle);
 mCurrentRecipeChanged.RemoveDynamic(this,&AIndustryMineMachine::JobChanged);
 ReleaseDrill(false);
}
void AIndustryMineMachine::ReleaseDrill(bool Forget)
{
 HeadGrade=0;
 ApplyGrade();
 auto* Former=OreNode.Get();
 OreNode.Reset();
 if(!(MachineFrame()==EIndustryFrame::FieldDrill)&&IsValid(Former)&&Former->IsOccupied()&&!IndustryMine::HasStockExtractor(Former))
  Former->SetIsOccupied(false);
 if(Forget){
  HasSeam=false;
  BoreJob=nullptr;
  FPlatformAtomics::InterlockedExchange(&ChargeInDrill,0);
 }
 ScanAfter=0.;
}
void AIndustryMineMachine::JobChanged(TSubclassOf<UFGRecipe> Job)
{
 if (!IsInGameThread() || !HasAuthority() || BoreJob == Job) return;
 if (IsCompact()){
  // A recipe change must never transfer already extracted ore to another job.
  if (!HasSeam && Job){
   BoreJob = Job;
   RestoreCompactNode(nullptr, GetWorld());
  }
  return;
 }
 ReleaseDrill(true);
}

bool AIndustryMineMachine::AttachNode(AFGResourceNode* Node)
{
 if (!IsValid(Node)) return false;
 if (MachineFrame() != EIndustryFrame::FieldDrill){
  if (Node->IsOccupied() || IndustryMine::HasStockExtractor(Node)) return false;
  Node->SetIsOccupied(true);
  if (!Node->IsOccupied()) return false;
 }
 bSingleItemCycle = IsCompact() && BoreJob && IndustryMine::Debit(BoreJob->GetDefaultObject<UFGRecipe>(), true) == 1;
 OreNode = Node;
 HasSeam = true;
 SeamLocation = Node->GetActorLocation();
 HeadGrade = Node->GetResourcePurity() == RP_Pure ? 4 : Node->GetResourcePurity() == RP_Inpure ? 1 : 2;
 ApplyGrade();
 ForceNetUpdate();
 return true;
}

void AIndustryMineMachine::RestoreCompactNode(ULevel* Level, UWorld* World)
{
 if (World != GetWorld() || OreNode.IsValid() || !BoreJob || GetIsDismantled()) return;
 const auto* Recipe = BoreJob->GetDefaultObject<UFGRecipe>();
 const int32 Amount = IndustryMine::Debit(Recipe, true);
 if (Amount <= 0) return;
 auto* Kind = Recipe->GetProducts()[0].ItemClass.Get();
 if (!HasSeam){
  // New placements and legacy saves without a stored location bind once.
  if (!Level) AttachNode(SelectSeam(Kind, Amount));
  return;
 }
 // A streamed-in level may contain the saved deposit. Never choose a neighbour.
 auto Matches = [&](AFGResourceNode* Node){
  return IsValid(Node) && Node->GetResourceClass().Get() == Kind &&
         Node->GetActorLocation().Equals(SeamLocation, 2.) && Node->CanPlaceResourceExtractor() &&
         Node->CanBecomeOccupied() && (ReservedOre() || IndustryMine::Enough(Node, Amount));
 };
 if (Level){
  for (AActor* Actor : Level->Actors){
   if (!IsValid(Actor)) continue;
   auto* Node = Cast<AFGResourceNode>(Actor);
   if (Matches(Node) && AttachNode(Node)) return;
  }
 }else{
  for (TActorIterator<AFGResourceNode> It(World); It; ++It)
   if (Matches(*It) && AttachNode(*It)) return;
 }
}

AFGResourceNode* AIndustryMineMachine::SelectSeam(UClass* Kind,int32 Charge) const
{
 const FVector Here=GetActorLocation();
 AFGResourceNode* Best=nullptr;
 double Limit=IndustryMine::Reach*IndustryMine::Reach;
 for(TActorIterator<AFGResourceNode> It(GetWorld());It;++It){
  auto* N=*It;
  const double D=FVector::DistSquared(Here,N->GetActorLocation());
  if(IsCompact()&&!InCompactReach(Here,N->GetActorLocation(),MachineFrame()==EIndustryFrame::FieldDrill))continue;
  if(D>Limit||N->GetResourceClass().Get()!=Kind||(!(MachineFrame()==EIndustryFrame::FieldDrill)&&N->IsOccupied())||
     !N->CanBecomeOccupied()||!N->CanPlaceResourceExtractor())continue;
  if(HasSeam&&!N->GetActorLocation().Equals(SeamLocation,2.))continue;
  if(!ReservedOre()&&!IndustryMine::Enough(N,Charge))continue;
  // When loading several heads, a waiting head must not steal the seam
  // of a saved neighbour whose first service timer has not fired yet.
  if((MachineFrame()==EIndustryFrame::FieldDrill)){Best=N;Limit=D;continue;}
  bool Taken=false;
  for(TActorIterator<AIndustryMineMachine> Other(GetWorld());Other;++Other){
   if(*Other==this||(Other->MachineFrame()==EIndustryFrame::FieldDrill)||Other->GetIsDismantled()||!Other->HasSeam)continue;
   if(Other->SeamLocation.Equals(N->GetActorLocation(),2.)&&
      (!HasSeam||Other->BoundOreNode()==N||Other->GetName()<GetName())){Taken=true;break;}
  }
  if(Taken||IndustryMine::HasStockExtractor(N))continue;
  if(!Best||D<Limit||N->GetName()<Best->GetName()){Best=N;Limit=D;}
 }
 return Best;
}
void AIndustryMineMachine::ServiceDrill()
{
 if(!HasAuthority()||GetIsDismantled()||GetIsPendingDismantleRemoval())return;
 const auto Job = GetCurrentRecipe();
 if (IsCompact()){
  if (!OreNode.IsValid()){
   if (HeadGrade) ReleaseDrill(false);
   return;
  }
  if (Job != BoreJob) return;
 }else if (Job != BoreJob){
  ReleaseDrill(true);
  BoreJob = Job;
 }
 if(!Job)return;
 const auto* Recipe=Job->GetDefaultObject<UFGRecipe>();
 const bool Dry=IsCompact();
 const int32 Amount=IndustryMine::Debit(Recipe,Dry);
 if(Amount<=0)return;
 if((MachineFrame()==EIndustryFrame::FieldDrill)&&!Factory_HasPower()){
  // A temporary power loss does not release the assigned seam.
  return;
 }
 auto* Kind=Recipe->GetProducts()[0].ItemClass.Get();
 auto* N=OreNode.Get();
 if (!IsCompact() && (!N || N->GetResourceClass().Get() != Kind || !N->IsOccupied() ||
     FVector::DistSquared(N->GetActorLocation(), GetActorLocation()) > IndustryMine::Reach * IndustryMine::Reach)){
  if (N || HeadGrade) ReleaseDrill(false);
  const double Now = GetWorld()->GetTimeSeconds();
  if (Now < ScanAfter) return;
  ScanAfter = Now + 1.25;
  N = SelectSeam(Kind, Amount);
  if (!AttachNode(N)) return;
 }
 // Prepay the next one-item cycle on infinite deposits. Finite deposits
 // reserve only the current batch, and output space covers all reserved items.
 const bool BufferNext = bSingleItemCycle && N->GetResourceAmount() == RA_Infinite;
 const int32 Pending=ReservedOre();
 if(Pending>0&&(!BufferNext||Pending>=2))return;
 if (!IndustryMine::Enough(N,Amount)){
  if (!IsCompact()) ReleaseDrill(true);
  return;
 }
 if(!HasPower()||IsProductionPaused()||(!Dry&&!mInputInventory)||!mOutputInventory)return;
 for(const auto& Cost:Recipe->GetIngredients())
  if(mInputInventory->GetNumItems(Cost.ItemClass)<Cost.Amount)return;
 TArray<FInventoryStack> Result;
 for(const auto& Part:Recipe->GetProducts())Result.Emplace(Part.Amount+Pending,Part.ItemClass);
 if(!mOutputInventory->HasEnoughSpaceForStacks(Result))return;
 // Only this server-side game-thread routine can extract ore. The factory
 // thread consumes paid batches without touching the node or the world.
 const int32 Mined=N->ExtractResource(Amount);
 if(Mined>=Amount)FPlatformAtomics::InterlockedAdd(&ChargeInDrill,Amount);
 else if (!IsCompact()) ReleaseDrill(true);
}
bool AIndustryMineMachine::HasCharge() const
{
 return HeadGrade!=0&&BoreJob&&BoreJob==GetCurrentRecipe()&&ReservedOre()>0;
}
bool AIndustryMineMachine::CanProduce_Implementation() const
{
 return HasCharge()&&Super::CanProduce_Implementation();
}
void AIndustryMineMachine::Factory_TickProducing(float DeltaSeconds)
{
 if(!HasCharge())return;
 // The shortest compact cycle is 0.5 s on a pure powered node.
 Super::Factory_TickProducing(FMath::Min(DeltaSeconds,.5f));
}
void AIndustryMineMachine::Factory_ProductionCycleCompleted(float Rate)
{
 // Use the manufacturer's actual completion event. Progress can wrap
 // between samples and the game thread may refill the buffer concurrently.
 if(IsCompact() && bSingleItemCycle){
  for(int32 Paid=ReservedOre();Paid>0;Paid=ReservedOre())
   if(FPlatformAtomics::InterlockedCompareExchange(&ChargeInDrill,Paid-1,Paid)==Paid)break;
 }else{
  FPlatformAtomics::InterlockedExchange(&ChargeInDrill,0);
 }
 Super::Factory_ProductionCycleCompleted(Rate);
}

