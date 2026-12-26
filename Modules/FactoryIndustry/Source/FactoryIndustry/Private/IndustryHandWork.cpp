#include "IndustryMachinery.h"

#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "FactoryWorldPlan.h"
#include "FGCharacterPlayer.h"
#include "FGInventoryComponent.h"
#include "FGPlayerController.h"
#include "IndustryDriveService.h"
#include "Misc/SecureHash.h"
#include "Net/UnrealNetwork.h"
#include "ShoppingList/FGShoppingListComponent.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
FString RecipeRevision(TSubclassOf<UFGRecipe> Type)
{
    const auto* Recipe=Type.GetDefaultObject();
    if (!Recipe || !FMath::IsFinite(Recipe->GetManufacturingDuration()) || Recipe->GetManufacturingDuration()<=0.f ||
        Recipe->GetProducts().IsEmpty()) return {};
    FString Identity=Type->GetPathName();
    Identity.Appendf(TEXT("|%.9g|%.9g"),Recipe->GetManufacturingDuration(),Recipe->GetManualManufacturingDuration());
    for (const auto* Bill:{&Recipe->GetIngredients(),&Recipe->GetProducts()})
    {
        Identity.Appendf(TEXT("|%d"),Bill->Num());
        for (const auto& Row:*Bill)
        {
            if (!Row.ItemClass || Row.Amount<=0) return {};
            Identity.Appendf(TEXT("|%s=%d"),*Row.ItemClass->GetPathName(),Row.Amount);
        }
    }
    FTCHARToUTF8 Bytes(*Identity);
    FSHAHash Hash;
    FSHA1::HashBuffer(Bytes.Get(),Bytes.Length(),Hash.Hash);
    return Hash.ToString();
}
}

bool AIndustryHandMachine::IsJobSetCompatible(const TArray<TSubclassOf<UFGRecipe>>& Recipes,const TArray<int32>& Amounts,
    const TArray<FString>& Pins,bool bAllowLegacy,TArray<FString>& Validated,FString& Error)
{
    const bool bUnpinned=Pins.IsEmpty() && !Recipes.IsEmpty();
    if (Recipes.Num()!=Amounts.Num() || (bUnpinned ? !bAllowLegacy : Pins.Num()!=Recipes.Num()))
    {
        Error=TEXT("Workshop jobs need matching saved quantities and recipe revisions.");
        return false;
    }
    TArray<FString> Prepared;
    for (int32 Index=0;Index<Recipes.Num();++Index)
    {
        const FString Pin=RecipeRevision(Recipes[Index]);
        if (Pin.IsEmpty() || Amounts[Index]<=0 || (!bUnpinned && Pins[Index]!=Pin))
        {
            Error=FString::Printf(TEXT("Workshop job %s has an unsupported recipe revision or quantity."),
                *GetPathNameSafe(Recipes[Index].Get()));
            return false;
        }
        Prepared.Add(Pin);
    }
    Validated=MoveTemp(Prepared);
    Error.Reset();
    return true;
}

bool AIndustryHandMachine::PrepareJobPins(bool bAllowLegacy,TArray<FString>& Prepared,FString& Active,FString& Error) const
{
    if (!IsJobSetCompatible(PendingJobs,PendingAmounts,PendingJobRevisions,bAllowLegacy,Prepared,Error)) return false;
    const auto Current=GetCurrentRecipe();
    const FString Pin=RecipeRevision(Current);
    if ((!ActiveJobRevision.IsEmpty()&&ActiveJobRevision!=Pin) ||
        ((SavedBatches>0 || !PendingJobs.IsEmpty())&&Current&&ActiveJobRevision.IsEmpty()&&!bAllowLegacy))
    {
        Error=TEXT("The workshop's active recipe has a different saved revision.");
        return false;
    }
    Active=Pin;
    return true;
}

bool AIndustryHandMachine::CheckSavedJobs(bool bAllowLegacy,FString& Error) const
{
    TArray<FString> Prepared;
    FString Active;
    return PrepareJobPins(bAllowLegacy,Prepared,Active,Error);
}

bool AIndustryHandMachine::RestoreJobPins(bool bAllowLegacy,FString& Error)
{
    TArray<FString> Prepared;
    FString Active;
    if (!PrepareJobPins(bAllowLegacy,Prepared,Active,Error)) return false;
    PendingJobRevisions=MoveTemp(Prepared);
    ActiveJobRevision=MoveTemp(Active);
    return true;
}
void AIndustryHandMachine::BeginPlay()
{
    Batches.Store(SavedBatches);
    FString Error;
    const auto* Plan=GetWorld()->GetSubsystem<UFactoryWorldPlan>();
    if (HasAuthority() && ((!Plan||!Plan->HasApplied()) || !RestoreJobPins(PermitLegacyJobPins(),Error)))
    {
        bValidJobs.Store(false);
        UE_LOG(LogTemp,Error,TEXT("Factory Industry %s: %s"),*GetPathName(),
            Error.IsEmpty()?TEXT("The selected world plan is unavailable."):*Error);
    }
    Super::BeginPlay();
    if (GetNetMode()!=NM_DedicatedServer)
        GetWorldTimerManager().SetTimer(ToolTimer,this,&AIndustryHandMachine::ToolMotion,1.f/45.f,true);
    DisplayDrive();
    if (!HasAuthority() || !bValidJobs.Load()) return;
    EnsureTrays();
    mCurrentRecipeChanged.AddUniqueDynamic(this,&AIndustryHandMachine::RecipeChanged);
    GetWorldTimerManager().SetTimer(WorkTimer,this,&AIndustryHandMachine::AdvanceQueuedWork,.25f,true);
    const auto* Service=GetWorld()->GetSubsystem<UIndustryDriveService>();
    if (RequiresSharedDrive() && Service && !Service->HasPendingConstruction(this)) RequestSharedDrive();
}

void AIndustryHandMachine::EndPlay(const EEndPlayReason::Type Reason)
{
    GetWorldTimerManager().ClearTimer(ToolTimer);
    GetWorldTimerManager().ClearTimer(WorkTimer);
    mCurrentRecipeChanged.RemoveDynamic(this,&AIndustryHandMachine::RecipeChanged);
    if (HasAuthority() && Reason==EEndPlayReason::Destroyed && RequiresSharedDrive()) ReturnSharedDrive();
    Drive.Store(false);
    Super::EndPlay(Reason);
}

void AIndustryHandMachine::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AIndustryHandMachine,bDriveInstalled);
}

void AIndustryHandMachine::DisplayDrive()
{
    Drive.Store(!RequiresSharedDrive() || bDriveInstalled);
    if (Pack) Pack->SetVisibility(bDriveInstalled);
}

void AIndustryHandMachine::InstallDrive(bool Enabled)
{
    if (bDriveInstalled==Enabled) return;
    bDriveInstalled=Enabled;
    DisplayDrive();
    ForceNetUpdate();
}

void AIndustryHandMachine::SetDriveSlot(int32 SessionSlot)
{
    if (!HasAuthority()) return;
    Slot=SessionSlot;
    InstallDrive(Slot>=0);
}

void AIndustryHandMachine::SuspendDrive()
{
    SetDriveSlot(-2);
}

FString AIndustryHandMachine::BindDriveIdentity(TArray<FString>& Owners)
{
    return UIndustryDriveService::BindSavedOwner(this,DriveIdentity,Owners,PermitLegacyJobPins());
}

void AIndustryHandMachine::ReconcileDrive(TArray<FString>& Owners,int32 Capacity)
{
    const auto* World=GetWorld();
    auto* Service=World?World->GetSubsystem<UIndustryDriveService>():nullptr;
    if (!HasAuthority() || !RequiresSharedDrive() || !bValidJobs.Load() || !Service ||
        IsActorBeingDestroyed() || !HasActorBegunPlay() || Service->HasPendingConstruction(this)) return;
    const FString DriveOwner=BindDriveIdentity(Owners);
    if (DriveOwner.IsEmpty() || Slot==-2) return;
    if (Slot>=0)
    {
        if (!Owners.IsValidIndex(Slot)||Owners[Slot]!=DriveOwner) SuspendDrive();
        else InstallDrive(Slot<Capacity);
        return;
    }
    const int32 Claimed=Service->ClaimSavedOwner(Owners,Capacity,DriveOwner);
    if (Claimed>=0 && Claimed<Capacity) SetDriveSlot(Claimed);
}

void AIndustryHandMachine::EnsureTrays()
{
    if (!HasAuthority()) return;
    const auto* Recipe=GetCurrentRecipe().GetDefaultObject();
    const auto Fit=[](UFGInventoryComponent* Tray,int32 Needed)
    {
        if (Tray && Tray->GetSizeLinear()<Needed) Tray->Resize(Needed);
    };
    Fit(GetInputInventory(),Recipe?FMath::Max(1,Recipe->GetIngredients().Num()):1);
    Fit(GetOutputInventory(),Recipe?FMath::Max(1,Recipe->GetProducts().Num()):1);
    if (Recipe && GetOutputInventory())
    {
        auto* Tray=GetOutputInventory();
        const auto& Products=Recipe->GetProducts();
        for (int32 Index=0;Index<Tray->GetSizeLinear();++Index)
        {
            const TSubclassOf<UFGItemDescriptor> Allowed=Products.IsValidIndex(Index)?Products[Index].ItemClass:nullptr;
            if (Tray->GetAllowedItemOnIndex(Index)!=Allowed) Tray->SetAllowedItemOnIndex(Index,Allowed);
        }
    }
}

void AIndustryHandMachine::RecipeChanged(TSubclassOf<UFGRecipe> Recipe)
{
    if (!HasAuthority() || !bValidJobs.Load()) return;
    EnsureTrays();
    if (ChangingOrder) return;
    PendingJobs.Reset();
    PendingAmounts.Reset();
    PendingJobRevisions.Reset();
    ActiveJobRevision=RecipeRevision(Recipe);
    Batches.Store(-1);
    if (Recipe && Slot<0 && !IsProductionPaused()) Slot=-1;
    if (RequiresSharedDrive()) RequestSharedDrive();
}

bool AIndustryHandMachine::CanProduce_Implementation() const
{
    return bValidJobs.Load() && Drive.Load() && Batches.Load()!=0 && Super::CanProduce_Implementation();
}

void AIndustryHandMachine::Factory_ProductionCycleCompleted(float Rate)
{
    Super::Factory_ProductionCycleCompleted(Rate);
    int32 Left=Batches.Load();
    if (Left>0) Batches.CompareExchange(Left,Left-1);
}

void AIndustryHandMachine::SetIsProductionPaused(bool Paused)
{
    Super::SetIsProductionPaused(Paused);
    if (!HasAuthority() || !HasActorBegunPlay() || Paused || ChangingOrder || !bValidJobs.Load()) return;
    if (Batches.Load()==0) Batches.Store(1);
    if (RequiresSharedDrive() && Slot==-2)
    {
        Slot=-1;
        RequestSharedDrive();
    }
}

void AIndustryHandMachine::PreSaveGame_Implementation(int32 Version,int32 GameVersion)
{
    SavedBatches=Batches.Load();
    Super::PreSaveGame_Implementation(Version,GameVersion);
}

void AIndustryHandMachine::DescribeJobs(TArray<FIndustryWorkOffer>& Offers) const
{
    TArray<TSubclassOf<UFGRecipe>> Available;
    GetAvailableRecipes(Available);
    Available.Sort([](const auto& A,const auto& B){return GetPathNameSafe(A.Get())<GetPathNameSafe(B.Get());});
    for (const auto& Recipe:Available) Offers.Add({Recipe,false,nullptr,0});
}

FString AIndustryHandMachine::PlanList(AFGPlayerController* PC,AFGCharacterPlayer* Player)
{
    if (!HasAuthority() || !bValidJobs.Load() || !PC || !Player || PC->GetPawn()!=Player ||
        PC->GetWorld()!=GetWorld()) return TEXT("No eligible player or saved workshop job.");
    if (!PendingJobs.IsEmpty()) return TEXT("A work order is already queued.");
    if (IsProducing() || GetProductionProgress()>.0001f || !GetInputInventory() || !GetOutputInventory() ||
        !GetInputInventory()->IsEmpty() || !GetOutputInventory()->IsEmpty()) return TEXT("Finish the cycle and empty both trays first.");
    const auto* List=UFGShoppingListComponent::GetShoppingListComponent(PC);
    if (!List) return TEXT("Shopping list unavailable.");
    TMap<UClass*,int64> Need;
    for (const auto& Row:List->GetShoppingListCost())
        if (Row.ItemClass && Row.Amount>0) Need.FindOrAdd(Row.ItemClass.Get())+=Row.Amount;
    TSet<UClass*> Accounted;
    const auto* Bag=Player->GetInventory();
    const auto Deficit=[&](UClass* Item)
    {
        int64& Count=Need.FindOrAdd(Item);
        if (Bag && !Accounted.Contains(Item))
        {
            Accounted.Add(Item);
            Count-=Bag->GetNumItems(Item);
        }
        return FMath::Max<int64>(0,Count);
    };
    TArray<TSubclassOf<UFGRecipe>> Available;
    GetAvailableRecipes(Available);
    TArray<FIndustryWorkOffer> Offers;
    DescribeJobs(Offers);
    for (const auto& Offer:Offers)
    {
        if (!Available.Contains(Offer.Recipe)) continue;
        const FString Pin=RecipeRevision(Offer.Recipe);
        if (Pin.IsEmpty()) continue;
        const auto* Recipe=Offer.Recipe.GetDefaultObject();
        int64 Runs=MAX_int64;
        for (const auto& Output:Recipe->GetProducts())
        {
            const int32 Produced=Output.Amount-(Offer.SpareItem==Output.ItemClass?Offer.SpareCount:0);
            if (Produced<=0) { Runs=0; break; }
            const int64 Count=Deficit(Output.ItemClass.Get());
            Runs=FMath::Min(Runs,Offer.WholeDemand?Count/Produced:FMath::DivideAndRoundUp(Count,int64(Produced)));
        }
        if (Runs<=0 || Runs>MAX_int32) continue;
        for (const auto& Output:Recipe->GetProducts()) Need.FindOrAdd(Output.ItemClass.Get())-=Runs*Output.Amount;
        for (const auto& Input:Recipe->GetIngredients()) Need.FindOrAdd(Input.ItemClass.Get())+=Runs*Input.Amount;
        PendingJobs.Insert(Offer.Recipe,0);
        PendingAmounts.Insert(int32(Runs),0);
        PendingJobRevisions.Insert(Pin,0);
    }
    if (PendingJobs.IsEmpty()) return TEXT("No outstanding supported items for this workshop.");
    Batches.Store(0);
    StartNextOrder();
    return TEXT("Shopping list loaded. Feed only the displayed amount.");
}

void AIndustryHandMachine::AdvanceQueuedWork()
{
    if (HasAuthority() && bValidJobs.Load() && !ChangingOrder && Batches.Load()==0 && !IsProductionPaused()) StartNextOrder();
}

void AIndustryHandMachine::StartNextOrder()
{
    if (PendingJobs.IsEmpty() || IsProducing() || !GetInputInventory() || !GetOutputInventory() ||
        !GetInputInventory()->IsEmpty() || !GetOutputInventory()->IsEmpty()) return;
    TArray<FString> Verified;
    FString Error;
    if (!IsJobSetCompatible(PendingJobs,PendingAmounts,PendingJobRevisions,false,Verified,Error))
    {
        bValidJobs.Store(false);
        UE_LOG(LogTemp,Error,TEXT("%s"),*Error);
        return;
    }
    const auto Job=PendingJobs[0];
    TArray<TSubclassOf<UFGRecipe>> Available;
    GetAvailableRecipes(Available);
    if (!Available.Contains(Job)) return;
    TGuardValue<bool> Guard(ChangingOrder,true);
    if (GetCurrentRecipe()!=Job) SetRecipe(Job);
    if (GetCurrentRecipe()!=Job) return;
    ActiveJobRevision=Verified[0];
    Batches.Store(PendingAmounts[0]);
    PendingJobs.RemoveAt(0);
    PendingAmounts.RemoveAt(0);
    PendingJobRevisions.RemoveAt(0);
    if (Slot<0) Slot=-1;
    if (IsProductionPaused()) SetIsProductionPaused(false);
}

int32 AIndustryHandMachine::CycleBatches()
{
    const int32 Before=Batches.Load();
    if (!HasAuthority() || !bValidJobs.Load() || !GetCurrentRecipe()) return Before;
    PendingJobs.Reset();
    PendingAmounts.Reset();
    PendingJobRevisions.Reset();
    const int32 Next=Before<0?1:Before<5?5:Before<10?10:-1;
    Batches.Store(Next);
    if (Before==0) SetIsProductionPaused(false);
    return Next;
}

FString AIndustryHandMachine::DescribeWork() const
{
    if (!bValidJobs.Load()) return TEXT("This saved job requires its original recipe revision.");
    const auto Recipe=GetCurrentRecipe();
    if (!Recipe) return TEXT("Select a recipe in the workshop first.");
    const int32 Left=Batches.Load();
    const auto* Definition=Recipe.GetDefaultObject();
    FString Description=UFGRecipe::GetRecipeName(Recipe).ToString();
    int32 Ready=MAX_int32;
    for (const auto& Row:Definition->GetIngredients())
    {
        const int32 Have=GetInputInventory()?GetInputInventory()->GetNumItems(Row.ItemClass):0;
        Ready=FMath::Min(Ready,Have/FMath::Max(1,Row.Amount));
        Description.Appendf(TEXT("\nIn   %d / %lld   %s"),Have,int64(Row.Amount)*FMath::Max(1,Left),
            *UFGItemDescriptor::GetItemName(Row.ItemClass).ToString());
    }
    for (const auto& Row:Definition->GetProducts())
        Description.Appendf(TEXT("\nOut   %d   %s"),GetOutputInventory()?GetOutputInventory()->GetNumItems(Row.ItemClass):0,
            *UFGItemDescriptor::GetItemName(Row.ItemClass).ToString());
    Description+=Left<0?TEXT("\nRepeat while stocked"):FString::Printf(TEXT("\n%d batches remaining"),Left);
    Description.Appendf(TEXT("   /   %d loaded   /   %.0f s this cycle"),Ready==MAX_int32?0:Ready,
        GetProductionCycleTime()*(1.f-GetProductionProgress()));
    if (!PendingJobs.IsEmpty()) Description.Appendf(TEXT("\n%d more jobs. Empty both trays between jobs."),PendingJobs.Num());
    return Description;
}

FIndustryToolStroke AIndustryHandMachine::ToolStroke(TSubclassOf<UFGRecipe>) const
{
    return {};
}

void AIndustryHandMachine::FitHandTools(USceneComponent* Frame,const TCHAR* Key)
{
 auto Part=[&](const TCHAR* Label,const TCHAR* Asset,FVector Origin){
  auto* C=CreateDefaultSubobject<UStaticMeshComponent>(FName(Label));
  C->SetupAttachment(Frame);
  C->SetMobility(EComponentMobility::Movable);
  C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  C->SetGenerateOverlapEvents(false);
  C->SetCanEverAffectNavigation(false);
  ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(*IndustryArtPath(FString(TEXT("SM_Field"))+Asset));
  C->SetStaticMesh(Mesh.Object);
  C->SetRelativeLocation(Origin);
  return C;
 };
 bool Crusher=FCString::Strcmp(Key,TEXT("FieldCrusher"))==0;
 bool Furnace=FCString::Strcmp(Key,TEXT("FieldFurnace"))==0;
 Pack=Part(TEXT("PortableDrive"),TEXT("Motor"),Crusher?FVector(57,-35,65):Furnace?FVector(44,-35,60):FVector(55,-28,60));
 Pack->SetVisibility(false);
 if(Crusher){
  Tools.Add(Part(TEXT("JawA"),TEXT("Roll"),FVector(-16,0,87)));
  Tools.Add(Part(TEXT("JawB"),TEXT("Roll"),FVector(16,0,87)));
  Tools.Add(Part(TEXT("OreFeed"),TEXT("Stock"),FVector(0,0,126)));
 }else if(Furnace){
  Tools.Add(Part(TEXT("Trunnion"),TEXT("Pot"),FVector(0,0,118)));
  Tools.Add(Part(TEXT("CastStream"),TEXT("Pour"),FVector(0,-32,108)));
 }else{
  Tools.Add(Part(TEXT("PressDie"),TEXT("Ram"),FVector(0,-12,95)));
  Tools.Add(Part(TEXT("Mandrel"),TEXT("Winder"),FVector(0,-12,66.5)));
  Tools.Add(Part(TEXT("Agitator"),TEXT("Mixer"),FVector(0,-12,66.5)));
  Tools.Add(Part(TEXT("WorkBlank"),TEXT("Blank"),FVector(0,-12,66.5)));
  Tools[1]->SetVisibility(false);
  Tools[2]->SetVisibility(false);
 }
 Tools.Last()->SetVisibility(false);
}
void AIndustryHandMachine::ToolMotion()
{
 if(Tools.IsEmpty()||!IsValid(Tools[0]))return;
 if(!WasRecentlyRendered(.35f)&&GetWorld()->GetTimeSeconds()>2.)return;
 const bool Live=Drive.Load()&&IsProducing();
 const double P=FMath::Clamp(double(GetProductionProgress()),0.,1.);
 auto Ease=[](double X){X=FMath::Clamp(X,0.,1.);return X*X*(3.-2.*X);};
 if(Tools.Num()==3){
  for(int32 I=0;I<2;I++)Tools[I]->SetRelativeRotation(FQuat(FVector::RightVector,(I?1.:-1.)*P*8.*PI));
  const double Feed=FMath::Frac(P*4.);
  Tools[2]->SetVisibility(Live&&Feed<.88);
  Tools[2]->SetRelativeLocation(FVector(0,0,132.-40.*Ease(Feed/.88)));
  Tools[2]->SetRelativeRotation(FRotator(Feed*98,Feed*28,0));
  Tools[2]->SetRelativeScale3D(FVector(1.-.97*Ease((Feed-.64)/.24)));
 }else if(Tools.Num()==2){
  const double T=1.07*(Ease((P-.45)/.22)-Ease((P-.84)/.16));
  Tools[0]->SetRelativeRotation(FQuat(FVector::ForwardVector,T));
  const double Z=118.-28.*FMath::Sin(T)+19.*FMath::Cos(T);
  const double Y=-28.*FMath::Cos(T)-19.*FMath::Sin(T);
  const double Flow=Ease((P-.628)/.05)-Ease((P-.81)/.045);
  Tools[1]->SetVisibility(Live&&Flow>.001);
  Tools[1]->SetRelativeLocation(FVector(0,Y,Z));
  Tools[1]->SetRelativeScale3D(FVector(Flow,Flow,FMath::Max(.01,(Z-72.)*Flow)));
 }else{
  const auto Motion=ToolStroke(GetCurrentRecipe());
  const bool Wind=Motion.Mode==EIndustryToolMode::Wind;
  const bool Mix=Motion.Mode==EIndustryToolMode::Mix;
  Tools[1]->SetVisibility(Wind);
  Tools[2]->SetVisibility(Mix);
  Tools[3]->SetVisibility(!Wind&&!Mix&&Live);
  if(Wind||Mix){
   Tools[0]->SetRelativeLocation(FVector(0,-12,Mix?98.:95.));
   Tools[Mix?2:1]->SetRelativeRotation(FQuat(FVector::UpVector,P*PI*(Mix?12.:18.)));
  }else{
   const int32 Count=FMath::Max(1,Motion.Strokes);
   const double F=FMath::Frac(Count*P);
   const double Close=Ease((F-.24)/.32),Open=Ease((F-.61)/.21);
   const double Spread=Ease((F-.50)/.06);
   Tools[0]->SetRelativeLocation(FVector(0,-12,95.-24.8*(Close-Open)-1.75*Spread*(1.-Open)));
   Tools[3]->SetRelativeLocation(FVector(0,-12+34*(1.-Ease(F/.24))-29.*Ease((F-.82)/.18),66.5));
   Tools[3]->SetRelativeScale3D(FVector(1.+.42*Spread,1.+.52*Spread,1.-.54*Spread));
  }
 }
}
