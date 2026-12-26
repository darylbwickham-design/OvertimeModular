#include "WorkshopRemote.h"
#include "CampaignStartup.h"
#include "CampaignArt.h"
#include "IndustryDriveService.h"
#include "OutpostMountHost.h"
#include "WorksPreview.h"
#include "WorksCatalog.h"
#include "FGSchematicManager.h"
#include "FGInventoryComponent.h"
#include "FGPlayerController.h"
#include "Registry/RemoteCallObjectRegistry.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "InputCoreTypes.h"
#include "WorkshopOrders.inl"
#include "TimerManager.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Net/UnrealNetwork.h"

namespace {
 AHWLogbook* WorkshopBook(UWorld* W){
  const auto* Plan=W?W->GetSubsystem<UFactoryWorldPlan>():nullptr;
  if(!Plan||!Plan->HasApplied())return nullptr;
  for(TActorIterator<AHWLogbook> It(W);It;++It)return *It;
  return nullptr;
 }
 int32 Capacity(UWorld* W){
  auto* B=WorkshopBook(W);
  return 8+(B?(B->Expedition>=26?4:B->Expedition>=18?2:B->Expedition>=9?1:0):0);
 }
}
AHWLogbook::AHWLogbook()
{
 bReplicates=true;
 bAlwaysRelevant=true;
}
void AHWLogbook::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
 Super::GetLifetimeReplicatedProps(OutLifetimeProps);
 DOREPLIFETIME(AHWLogbook,DriveOwners);
 DOREPLIFETIME(AHWLogbook,Expedition);
 DOREPLIFETIME(AHWLogbook,BoundPlan);
 DOREPLIFETIME(AHWLogbook,GuideTarget);
 DOREPLIFETIME(AHWLogbook,bOutpostPacked);
 DOREPLIFETIME(AHWLogbook,Site);
 DOREPLIFETIME(AHWLogbook,SiteYaw);
 DOREPLIFETIME(AHWLogbook,Trials);
 DOREPLIFETIME(AHWLogbook,RiftFeed);
 DOREPLIFETIME(AHWLogbook,RiftFeedIdentity);
}
bool AHWFieldStand::HasFreeDrive(UWorld* W,int32& Used,int32& Total)
{
 Used=0;
 Total=Capacity(W);
 auto* Book=WorkshopBook(W);
 if(!Book)return false;
 for(const auto& Owner:Book->DriveOwners)if(!Owner.IsEmpty())++Used;
 const auto* Drives=W?W->GetSubsystem<UIndustryDriveService>():nullptr;
 return Drives&&Drives->Available(Book->DriveOwners,Total);
}
void AHWWorksPreview::CheckValidPlacement()
{
 Super::CheckValidPlacement();
 if(GetBuildClass()&&GetBuildClass()->IsChildOf(AHWCompactDrill::StaticClass())&&
    !HWDrillSite(GetWorld(),GetActorLocation(),GetBuildClass()->IsChildOf(AHWFieldDrill::StaticClass())))
  AddConstructDisqualifier(UHWNoDrillOre::StaticClass());
 int32 Used,Total;
 if(GetBuildClass() && (GetBuildClass()->IsChildOf(AHWFieldStand::StaticClass())||GetBuildClass()->IsChildOf(AHWFieldDrill::StaticClass())) &&
    !AHWFieldStand::HasFreeDrive(GetWorld(),Used,Total))AddConstructDisqualifier(UHWNoWorkshopDrive::StaticClass());
}
namespace {
bool HoldWorkshopSeat(const AHWWorksPreview& Preview, AActor* Requester,
                      UOutpostMountHost*& Host, FGuid& SeatToken, FName& SeatId)
{
  for(TActorIterator<AOutpostCampaignFoundation> It(Preview.GetWorld());It&&!Host;++It){
   auto* Candidate=It->FindComponentByClass<UOutpostMountHost>();
   if(!Candidate)continue;
   for(const auto& Seat:IFactoryMountHost::Execute_QueryFactorySeats(Candidate)){
    const FVector Local=Seat.WorldFrame.InverseTransformPosition(Preview.GetActorLocation());
    if(FMath::Abs(Local.X)>99.||FMath::Abs(Local.Y)>99.||FMath::Abs(Local.Z)>22.)continue;
    if(!Local.IsNearlyZero(5.))return false;
    FFactoryMountRequest Request;
    Request.Seat=Seat.Id;
    Request.EquipmentClass=Preview.GetBuildClass();
    Request.RequiredClearance=FBox(FVector(-96.,-96.,0.),FVector(96.,96.,190.));
    Request.Requester=Requester;
    FText Rejection;
    if(!IFactoryMountHost::Execute_TryHoldFactorySeat(Candidate,Request,SeatToken,Rejection))return false;
    Host=Candidate;
    SeatId=Seat.Id;
    break;
   }
  }
 return true;
}
}

// The native build gun iterates the returned actors without a null check.
// Acquire once before entering the gun, keep both holds across Super::Construct,
// and unwind any unconsumed hold if a later hook cancels the operation.
struct FHWWorkshopReservation
{
 UIndustryDriveService* Drives = nullptr;
 AHWLogbook* Ledger = nullptr;
 UOutpostMountHost* Host = nullptr;
 FGuid DriveToken, SeatToken;
 FName SeatId;
 int32 Limit = 0;

 ~FHWWorkshopReservation()
 {
  if (SeatToken.IsValid() && IsValid(Host))
   IFactoryMountHost::Execute_CancelFactoryHold(Host, SeatToken);
  if (DriveToken.IsValid() && IsValid(Drives)) Drives->Cancel(DriveToken);
 }

 void Commit(AActor* Built)
 {
  auto* Stand = Cast<AHWFieldStand>(Built);
  auto* Drill = Cast<AHWFieldDrill>(Built);
  if (!Stand && !Drill) return;
  if (Host){
   if (IsValid(Host) && IFactoryMountHost::Execute_CommitFactorySeat(Host, SeatToken, Built))
    SeatToken.Invalidate();
   else
    UE_LOG(LogHighwater, Error, TEXT("Workshop %s lost its pad reservation on %s"), *GetNameSafe(Built), *SeatId.ToString());
  }
  if (!IsValid(Ledger) || !IsValid(Drives)) return;
  auto& Owners = Ledger->DriveOwners;
  const FString Id = Stand ? Stand->BindDriveIdentity(Owners) : Drill->BindDriveIdentity(Owners);
  int32 Slot = Drives->Commit(DriveToken, Built, Owners, Limit, Id);
  if (Slot == INDEX_NONE){
   // A restored owner may already have claimed this identity during BeginPlay.
   // Never destroy a constructed actor while the build gun still owns its result.
   Drives->Cancel(DriveToken);
   Slot = Drives->ClaimSavedOwner(Owners, Limit, Id);
   UE_LOG(LogHighwater, Warning, TEXT("Reconciled drive for %s after construction, slot %d"), *GetNameSafe(Built), Slot);
  }
  DriveToken.Invalidate();
  if (Stand) Stand->SetDriveSlot(Slot);
  else Drill->SetDriveSlot(Slot < Limit ? Slot : INDEX_NONE);
 }
};

bool AHWWorksPreview::WithWorkshopReservation(TFunctionRef<void()> Build)
{
 const auto BuildClass = GetBuildClass();
 if (!BuildClass || PendingReservation) return false;
 if (!HasAuthority()){ Build(); return true; }
 const bool Stand = BuildClass->IsChildOf(AHWFieldStand::StaticClass());
 const bool Drill = BuildClass->IsChildOf(AHWFieldDrill::StaticClass());
 auto* World = GetWorld();
 if (BuildClass->IsChildOf(AHWCompactDrill::StaticClass()) &&
     !HWDrillSite(World, GetActorLocation(), Drill)) return false;
 if (!Stand && !Drill){ Build(); return true; }

 FHWWorkshopReservation Hold;
 Hold.Ledger = WorkshopBook(World);
 Hold.Drives = World->GetSubsystem<UIndustryDriveService>();
 if (!Hold.Ledger || !Hold.Drives) return false;
 Hold.Limit = Capacity(World);
 if (Stand && !HoldWorkshopSeat(*this, GetConstructionInstigator(), Hold.Host, Hold.SeatToken, Hold.SeatId))
  return false;
 Hold.DriveToken = Hold.Drives->Hold(this, BuildClass, Hold.Ledger->DriveOwners, Hold.Limit);
 if (!Hold.DriveToken.IsValid() || !Hold.Drives->BeginConstruction(Hold.DriveToken)) return false;
 TGuardValue<FHWWorkshopReservation*> Active(PendingReservation, &Hold);
 Build();
 return true;
}

AActor* AHWWorksPreview::Construct(TArray<AActor*>& OutActors, FNetConstructionID ID)
{
 AActor* Built = nullptr;
 auto ConstructNow = [&]{
  Built = Super::Construct(OutActors, ID);
  if (IsValid(Built) && PendingReservation) PendingReservation->Commit(Built);
 };
 if (PendingReservation || !HasAuthority() || (GetBuildClass() &&
     !GetBuildClass()->IsChildOf(AHWFieldStand::StaticClass()) &&
     !GetBuildClass()->IsChildOf(AHWFieldDrill::StaticClass()))) ConstructNow();
 else WithWorkshopReservation(ConstructNow); // Direct construction outside the gun.
 return Built;
}

void AHWFieldStand::Dismantle_Implementation()
{
 // A dismantled machine can remain alive during its effect. Free the exact
 // socket and drive synchronously, before the player can reuse this pad.
 if (HasAuthority()){
  for (TActorIterator<AOutpostCampaignFoundation> It(GetWorld()); It; ++It){
   auto* Host = It->FindComponentByClass<UOutpostMountHost>();
   if (!Host) continue;
   for (const auto& Seat : IFactoryMountHost::Execute_QueryFactorySeats(Host)){
    if (Seat.Occupant == this){
     IFactoryMountHost::Execute_ReleaseFactorySeat(Host, Seat.Id, this);
     break;
    }
   }
  }
  SuspendDrive();
  ReturnSharedDrive();
 }
 Super::Dismantle_Implementation();
}

bool AHWFieldStand::PermitLegacyJobPins() const
{
 return FParse::Param(FCommandLine::Get(),TEXT("HighwaterMigrateLegacy"));
}
void AHWFieldStand::RequestSharedDrive()
{
 Reconcile(GetWorld());
}
void AHWFieldStand::ReturnSharedDrive()
{
 auto* World=GetWorld();
 auto* Service=World?World->GetSubsystem<UIndustryDriveService>():nullptr;
 if(Service)if(auto* Ledger=WorkshopBook(World))Service->ReleaseSavedOwner(Ledger->DriveOwners,SlotName());
}
void AHWFieldStand::Reconcile(UWorld* World)
{
 if(!World||World->GetNetMode()==NM_Client)return;
 auto* Ledger=WorkshopBook(World);
 if(!Ledger)return;
 const int32 Limit=Capacity(World);
 if(Ledger->DriveOwners.Num()<Limit)Ledger->DriveOwners.SetNum(Limit);
 for(TActorIterator<AHWFieldDrill> It(World);It;++It)It->ReserveDrive(Ledger,Limit);
 TArray<AHWFieldStand*> Stands;
 for(TActorIterator<AHWFieldStand> It(World);It;++It)
  if(!It->GetIsDismantled()&&!It->GetIsPendingDismantleRemoval())Stands.Add(*It);
 Stands.Sort([](const AHWFieldStand& A,const AHWFieldStand& B){return A.GetFName().LexicalLess(B.GetFName());});
 for(auto* Stand:Stands)Stand->ReconcileDrive(Ledger->DriveOwners,Limit);
}

void UHWWorkshopRegistry::Initialize(FSubsystemCollectionBase& Collection)
{
 Super::Initialize(Collection);
 if(!HWCampaignEnabled())return;
 if(auto* R=Collection.InitializeDependency<URemoteCallObjectRegistry>())R->RegisterRemoteCallObject(UHWWorkshopRemote::StaticClass());
}
void UHWWorkshopRemote::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
 Super::GetLifetimeReplicatedProps(OutLifetimeProps);
 DOREPLIFETIME(UHWWorkshopRemote,Ready);
}
void UHWWorkshopRemote::ClientWorkshop_Implementation(const FString& Report){ReportText=Report;}
void UHWWorkshopRemote::ServerWorkshop_Implementation(uint8 Action)
{
 auto* W=GetWorld();
 if(!W||Action>5||!GetOwnerPlayerCharacter())return;
 double Now=W->GetTimeSeconds();
 if(Now-LastRequest<.04)return;
 LastRequest=Now;
 if(Action==5){Feedback=FitBelt();FeedbackUntil=Now+4.;Action=0;}
 auto* Book=WorkshopBook(W);
 if(!Book)return;
 auto& Pool=Book->DriveOwners;
 TArray<FString> Names;
 TMap<FString,AHWFieldStand*> Loaded;
 TMap<FString,AHWFieldDrill*> Drills;
 for(TActorIterator<AHWFieldDrill> It(W);It;++It)if(!It->IsActorBeingDestroyed()&&!It->GetIsDismantled()){
  Names.Add(It->SlotName());
  Drills.Add(It->SlotName(),*It);
 }
 for(TActorIterator<AHWFieldStand> It(W);It;++It)if(!It->IsActorBeingDestroyed()){
  Names.Add(It->SlotName());
  Loaded.Add(It->SlotName(),*It);
 }
 for(const auto& Id:Pool)if(!Id.IsEmpty())Names.AddUnique(Id);
 Names.Sort();
 int32 Index=Names.IndexOfByKey(Selection);
 if(Action==1||Index<0){
  Confirm.Reset();
  Index=Names.Num()?(Index+1)%Names.Num():-1;
  Selection=Index<0?FString():Names[Index];
  Action=0;
 }
 auto* S=Loaded.FindRef(Selection);
 auto* Drill=Drills.FindRef(Selection);
 FString Note;
 if(Action==2&&!Selection.IsEmpty()){
  if(Drill){
   Drill->SetIsProductionPaused(!Drill->IsProductionPaused());
   Note=Drill->IsProductionPaused()?TEXT("Paused. Drive stays installed."):TEXT("Drill resumed.");
  }else if(S){
   S->SetIsProductionPaused(!S->IsProductionPaused());
   Note=S->IsProductionPaused()?TEXT("Paused. Drive stays installed."):TEXT("Stand resumed.");
  }
  AHWFieldStand::Reconcile(W);
 }
 if(Action==3&&S&&S->GetCurrentRecipe()){
  Confirm.Reset();
  S->CycleBatches();
 }
 if(Action==4&&S){
  Confirm.Reset();
  Feedback=S->PlanList(GetOwnerPlayerController(),GetOwnerPlayerCharacter());
  FeedbackUntil=Now+5.;
 }
 if(!Note.IsEmpty()){Feedback=Note;FeedbackUntil=Now+4.;}
 if(FeedbackUntil>Now)Note=Feedback;
 int32 Used=0;
 for(const auto& Id:Pool)if(!Id.IsEmpty())++Used;
 FString Text=FString::Printf(TEXT("FIELD WORKSHOP    %d / %d drives in use\n"),Used,Capacity(W));
 if(S){
  const auto P=S->GetActorLocation()/100.;
  const TCHAR* Name=S->IsA<AHWPlantFieldCrusher>()?TEXT("Sample Crusher"):S->IsA<AHWPlantFieldFurnace>()?TEXT("Crucible Furnace"):TEXT("Workshop Press");
  Text+=FString::Printf(TEXT("%d of %d   %s   (%.0f, %.0f, %.0f) m\n"),Index+1,Names.Num(),Name,P.X,P.Y,P.Z);
  Text+=S->GetDriveSlot()>=0?FString::Printf(TEXT("Drive %d installed"),S->GetDriveSlot()+1):FString(TEXT("Waiting for a drive"));
  Text+=TEXT("\n")+S->DescribeWork();
 }else if(Drill){
  const auto P=Drill->GetActorLocation()/100.;
  Text+=FString::Printf(TEXT("%d of %d   Field Drill   (%.0f, %.0f, %.0f) m\n"),Index+1,Names.Num(),P.X,P.Y,P.Z);
  const int32 Slot=Pool.IndexOfByKey(Selection);
  Text+=Slot<0?FString(TEXT("Waiting for a drive")):FString::Printf(TEXT("Drive %d installed"),Slot+1);
  Text+=TEXT("\n")+Drill->MineStatus();
  if(Drill->IsProductionPaused())Text+=TEXT("\nPaused");
 }else Text+=Selection.IsEmpty()?TEXT("Place a stand under Field Workshop."):TEXT("Unloaded workshop or drill   ")+Selection;

 Text+=TEXT("\n")+Note+TEXT("\nF6 next    Ctrl+F6 pause / resume    Alt+F6 close");
 if(!Drill)Text+=TEXT("\nShift+F6 batches    Ctrl+Shift+F6 load list    Ctrl+F9 belt speed");
 ClientWorkshop(Text);
}
void UHighwaterWorld::PollWorkshop(APlayerController* PC)
{
 bool Held=PC->IsInputKeyDown(EKeys::F6);
 bool Tap=Held&&!WorkshopHeld&&!PC->bShowMouseCursor;
 WorkshopHeld=Held;
 if(Tap&&(PC->IsInputKeyDown(EKeys::LeftAlt)||PC->IsInputKeyDown(EKeys::RightAlt))){WorkshopOpen=false;return;}
 const bool Ctrl=PC->IsInputKeyDown(EKeys::LeftControl)||PC->IsInputKeyDown(EKeys::RightControl);
 const bool Shift=PC->IsInputKeyDown(EKeys::LeftShift)||PC->IsInputKeyDown(EKeys::RightShift);
 const bool Belt=PC->IsInputKeyDown(EKeys::F9)&&Ctrl;
 const bool Speed=Belt&&!BeltHeld&&!PC->bShowMouseCursor;
 BeltHeld=Belt;
 if(!WorkshopOpen&&!Tap&&!Speed)return;
 uint8 Action=0;
 if(Tap&&WorkshopOpen)Action=PC->IsInputKeyDown(EKeys::LeftControl)||PC->IsInputKeyDown(EKeys::RightControl)?2:
   PC->IsInputKeyDown(EKeys::LeftShift)||PC->IsInputKeyDown(EKeys::RightShift)?3:1;
 if(Tap&&WorkshopOpen&&Shift&&Ctrl)Action=4;
 if(Speed){Action=5;Tap=true;}
 WorkshopOpen=true;
 auto* Controller=Cast<AFGPlayerController>(PC);
 auto* R=Controller?Controller->GetRemoteCallObjectOfClass<UHWWorkshopRemote>():nullptr;
 if(!R){WorkshopDisplay=TEXT("Waiting for workshop connection.    Alt+F6 close");return;}
 double Now=GetWorld()->GetTimeSeconds();
 if(Tap||Now>=ReadWorkshopAt){ReadWorkshopAt=Now+1.;R->ServerWorkshop(Action);}
 WorkshopDisplay=R->ReportText;
}
