#include "Works.h"
#include "WorksCatalog.h"
#include "AvailabilityDependencies/FGItemPickedUpDependency.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/UnrealType.h"
#include "Engine/World.h"
#include "Buildables/FGBuildableGeneratorFuel.h"
#include "UObject/StrongObjectPtr.h"

namespace
{
struct FProductEdits
{
 TArray<TFunction<void()>> Undo;
 TMap<UObject*,TStrongObjectPtr<UObject>> Pins;

 void Keep(UObject* Object)
 {
  if(IsValid(Object)&&!Pins.Contains(Object))Pins.Emplace(Object,TStrongObjectPtr<UObject>(Object));
 }
};

FProductEdits& ProductEdits()
{
 static FProductEdits Edits;
 return Edits;
}

bool SameBill(const FBill& A,const FBill& B)
{
 if(A.Num()!=B.Num())return false;
 for(int32 Index=0;Index<A.Num();++Index)
  if(A[Index].ItemClass!=B[Index].ItemClass||A[Index].Amount!=B[Index].Amount)return false;
 return true;
}

void AdaptResearchPickups(const TMap<TObjectPtr<UClass>,TObjectPtr<UClass>>& Products)
{
 using FItems=TMap<TSubclassOf<UFGItemDescriptor>,int32>;
 const auto* Items=FindFProperty<FMapProperty>(UFGItemPickedUpDependency::StaticClass(),TEXT("mItems"));
 const auto* RequireAll=FindFProperty<FBoolProperty>(UFGItemPickedUpDependency::StaticClass(),TEXT("mRequireAllItemsToBePickedUp"));
 const auto* Remember=FindFProperty<FBoolProperty>(UFGItemDescriptor::StaticClass(),TEXT("mRememberPickUp"));
 if(!Items||!RequireAll||!Remember)return;
 // These native trees open when their first ore is collected. The campaign
 // replaces the deposit descriptors, so the new ores must also satisfy them.
 for(const TCHAR* Tree:{TEXT("Quartz"),TEXT("Caterium"),TEXT("Sulfur")}){
  const FString Name=FString(TEXT("BPD_ResearchTree_"))+Tree;
  LoadClass<UFGResearchTree>(nullptr,*FString::Printf(TEXT("/Game/FactoryGame/Schematics/Research/%s.%s_C"),*Name,*Name));
 }
 for(TObjectIterator<UFGItemPickedUpDependency> It;It;++It){
  auto* Dependency=*It;
  if(!Dependency->GetPathName().StartsWith(TEXT("/Game/FactoryGame/Schematics/Research/")))continue;
  auto& Current=*Items->ContainerPtrToValuePtr<FItems>(Dependency);
  const bool All=RequireAll->GetPropertyValue_InContainer(Dependency);
  if(All&&Current.Num()>1)continue;
  const auto Before=Current;
  auto After=Current;
  auto& Journal=ProductEdits();
  for(const auto& [Item,Amount]:Before){
   const auto* Alias=Products.Find(Item.Get());
   if(!Alias||!*Alias||!(*Alias)->IsChildOf(UFGItemDescriptor::StaticClass())||After.Contains(Alias->Get()))continue;
   After.Add(Alias->Get(),Amount);
   Journal.Keep(Item.Get());
   Journal.Keep(Alias->Get());
   auto* Defaults=(*Alias)->GetDefaultObject();
   if(!Remember->GetPropertyValue_InContainer(Defaults)){
    Journal.Keep(Defaults);
    Journal.Undo.Add([Defaults,Remember]{
     if(Remember->GetPropertyValue_InContainer(Defaults))Remember->SetPropertyValue_InContainer(Defaults,false);
    });
    Remember->SetPropertyValue_InContainer(Defaults,true);
   }
  }
  if(After.Num()==Before.Num())continue;
  Journal.Keep(Dependency);
  Journal.Undo.Add([Dependency,Items,RequireAll,All,Before,After]{
   auto& Live=*Items->ContainerPtrToValuePtr<FItems>(Dependency);
   if(!RequireAll->GetPropertyValue_InContainer(Dependency)&&Live.OrderIndependentCompareEqual(After)){
    Live=Before;
    RequireAll->SetPropertyValue_InContainer(Dependency,All);
   }
  });
  Current=MoveTemp(After);
  RequireAll->SetPropertyValue_InContainer(Dependency,false);
 }
}
}

void HWWritePatchedObject(UObject* Object,const FObjectPropertyBase* Field,UObject* NewValue)
{
 if(!IsValid(Object)||!Field||!IsValid(NewValue))return;
 auto* Prior=Field->GetObjectPropertyValue_InContainer(Object);
 if(Prior==NewValue)return;
 auto& Journal=ProductEdits();
 Journal.Keep(Object);
 Journal.Keep(Prior);
 Journal.Keep(NewValue);
 Journal.Undo.Add([Object,Field,Prior,NewValue]{
  if(Field->GetObjectPropertyValue_InContainer(Object)==NewValue)Field->SetObjectPropertyValue_InContainer(Object,Prior);
 });
 Field->SetObjectPropertyValue_InContainer(Object,NewValue);
}

void HWRestoreProductEdits()
{
 auto& Journal=ProductEdits();
 for(int32 Index=Journal.Undo.Num()-1;Index>=0;--Index)Journal.Undo[Index]();
 Journal.Undo.Reset();
 Journal.Pins.Reset();
}

void UHighwaterWorld::PatchProducts()
{
 AdaptResearchPickups(Products);
 // Reconcile inherited alternates, build-gun bills, MAM costs and unedited outputs.
 // Never rewrite player inventories, live conveyors, or a third-party mod.
 // Existing stacks retain their original class and quantity. Mirror only the
 // visual fields of mapped factory goods so old stacks use the same art.
 for(const auto& Pair:Products){
  if(!Pair.Key||!Pair.Value)continue;
  UObject* OriginalItem=Pair.Key->GetDefaultObject();
  UObject* NewItem=Pair.Value->GetDefaultObject();
  for(const TCHAR* FieldName:{TEXT("mSmallIcon"),TEXT("mPersistentBigIcon"),TEXT("mConveyorMesh")}){
   auto* Property=FindFProperty<FObjectProperty>(UFGItemDescriptor::StaticClass(),FieldName);
   if(Property)HWWritePatchedObject(OriginalItem,Property,Property->GetObjectPropertyValue_InContainer(NewItem));
  }
 }
 int32 Updated=0;
 auto Remap=[&](UObject* Object,const TCHAR* Field){
  auto* Array=FindFProperty<FArrayProperty>(Object->GetClass(),Field);
  auto* Element=Array?CastField<FStructProperty>(Array->Inner):nullptr;
  if(!Element||Element->Struct!=FItemAmount::StaticStruct())return false;
  auto& Rows=*Array->ContainerPtrToValuePtr<FBill>(Object);
  const auto Before=Rows;
  bool Changed=false;
  for(auto& Part:Rows)if(auto* Match=Products.Find(Part.ItemClass.Get())){
   Part.ItemClass=Match->Get();Changed=true;++Updated;
  }
  if(Changed){
   auto& Journal=ProductEdits();
   Journal.Keep(Object);
   for(const auto& Row:Before)Journal.Keep(Row.ItemClass.Get());
   for(const auto& Row:Rows)Journal.Keep(Row.ItemClass.Get());
   Journal.Undo.Add([Object,Array,Before,After=Rows]{
    auto& Current=*Array->ContainerPtrToValuePtr<FBill>(Object);
    if(SameBill(Current,After))Current=Before;
   });
  }
  return Changed;
 };
 for(TObjectIterator<UClass> It;It;++It){
  UClass* Type=*It;
  if(Type->HasAnyClassFlags(CLASS_Abstract|CLASS_Deprecated))continue;
  if(Type->IsChildOf(AFGBuildableGeneratorFuel::StaticClass())&&Type->GetPathName().StartsWith(TEXT("/Game/FactoryGame/"))){
   const auto* Defaults=FindFProperty<FArrayProperty>(Type,TEXT("mDefaultFuelClasses"));
   if(Defaults&&CastField<FSoftClassProperty>(Defaults->Inner)){
    auto* CDO=Type->GetDefaultObject();
    using FFuels=TArray<TSoftClassPtr<UFGItemDescriptor>>;
    auto& Fuels=*Defaults->ContainerPtrToValuePtr<FFuels>(CDO);
    const auto Before=Fuels;
    for(const auto& Fuel:Before)for(const auto& Pair:Products)
     if(Fuel.ToSoftObjectPath()==FSoftObjectPath(Pair.Key.Get()))
      Fuels.AddUnique(TSoftClassPtr<UFGItemDescriptor>(Pair.Value.Get()));
    if(Fuels!=Before){
     ProductEdits().Keep(CDO);
     ProductEdits().Undo.Add([CDO,Defaults,Before,After=Fuels]{
      auto& Current=*Defaults->ContainerPtrToValuePtr<FFuels>(CDO);
      if(Current==After)Current=Before;
     });
    }
   }
   continue;
  }
  if(!Type->IsChildOf(UFGRecipe::StaticClass())&&!Type->IsChildOf(UFGSchematic::StaticClass()))continue;
  if(!Type->GetPathName().StartsWith(TEXT("/Game/FactoryGame/")))continue;
  auto* Object=Type->GetDefaultObject();
  if(Type->IsChildOf(UFGSchematic::StaticClass())){Remap(Object,TEXT("mCost"));continue;}
  Remap(Object,TEXT("mIngredients"));
  if(Remap(Object,TEXT("mProduct"))&& !Type->GetName().StartsWith(TEXT("Recipe_Alternate_"))){
   if(auto* Flag=FindFProperty<FBoolProperty>(Type,TEXT("mDisplayNameOverride"));Flag&&Flag->GetPropertyValue_InContainer(Object)){
    ProductEdits().Keep(Object);
    ProductEdits().Undo.Add([Object,Flag]{
     if(!Flag->GetPropertyValue_InContainer(Object))Flag->SetPropertyValue_InContainer(Object,true);
    });
    Flag->SetPropertyValue_InContainer(Object,false);
   }
  }
 }
 UE_LOG(LogHighwater,Display,TEXT("Highwater product references changed=%d classes=%d"),Updated,Products.Num());
}

void UHighwaterWorld::DressNode(AFGResourceNode* Node)
{
 if(!Node||GetWorld()->GetNetMode()==NM_DedicatedServer)return;
 UClass* Resource=Node->GetResourceClass().Get();
 if(!Resource||!Resource->IsChildOf(UHWSeam::StaticClass()))return;
 UMaterialInstanceDynamic* Strata=VeinMaterials.FindRef(Resource);
 if(!Strata){
  struct FColorPair { UClass* Kind; uint32 Rock; uint32 Vein; };
  const FColorPair Palette[]={
   {UHWPartSiderite::StaticClass(),0x563728,0xe5ab78},
   {UHWPartChalcopyrite::StaticClass(),0x175053,0xe7b342},
   {UHWPartMarl::StaticClass(),0x968c78,0xfff6dc},
   {UHWPartShale::StaticClass(),0x111317,0x545868},
   {UHWPartQuartzite::StaticClass(),0x866270,0xffebeb},
   {UHWPartLaterite::StaticClass(),0x762e20,0xe8a16a},
   {UHWPartBrimstone::StaticClass(),0x776326,0xffe04a},
   {UHWPartAuriferite::StaticClass(),0x433a30,0xd7ad51},
   {UHWPartBreccia::StaticClass(),0x3b3054,0xad8fdf},
   {UHWPartVeinstone::StaticClass(),0x263127,0x9ac45d}};
  auto* Base=LoadObject<UMaterialInterface>(nullptr,TEXT("/Highwater/Works/M_HWStrata.M_HWStrata"));
  if(!Base)return;
  auto Color=[](uint32 V){return FLinearColor::FromSRGBColor(FColor(uint8(V>>16),uint8(V>>8),uint8(V),255));};
  for(const auto& Row:Palette)if(Resource==Row.Kind){
   Strata=UMaterialInstanceDynamic::Create(Base,this);
   Strata->SetVectorParameterValue(TEXT("Rock"),Color(Row.Rock));
   Strata->SetVectorParameterValue(TEXT("Vein"),Color(Row.Vein));
   VeinMaterials.Add(Resource,Strata);break;
  }
 }
 if(!Strata)return;
 auto Paint=[Strata](AActor* Owner){
  if(!IsValid(Owner))return;
  TInlineComponentArray<UStaticMeshComponent*> Components(Owner);
  for(auto* Mesh:Components)if(Mesh->GetStaticMesh()&&Mesh->IsVisible())
   for(int32 Slot=0;Slot<Mesh->GetNumMaterials();++Slot)
    if(Mesh->GetMaterial(Slot)!=Strata)Mesh->SetMaterial(Slot,Strata);
 };
 Paint(Node);
 static const FSoftObjectProperty* Link=FindFProperty<FSoftObjectProperty>(AFGResourceNodeBase::StaticClass(),TEXT("mMeshActor"));
 if(Link)Paint(Cast<AActor>(Link->GetObjectPropertyValue_InContainer(Node)));
}

#include "EngineUtils.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "Camera/CameraActor.h"
#include "GameFramework/PlayerController.h"
#include "HAL/PlatformMisc.h"
#include "Misc/Paths.h"
#include "TimerManager.h"
#include "UnrealClient.h"
void UHighwaterWorld::CheckFieldProducts()
{
 int32 Bad=0,Seen=0,Visible=0,Painted=0;
 for(TObjectIterator<UClass> It;It;++It){
  UClass* Kind=*It;
  if(Kind->HasAnyClassFlags(CLASS_Abstract|CLASS_Deprecated))continue;
  if(!Kind->IsChildOf(UFGRecipe::StaticClass())&&!Kind->IsChildOf(UFGSchematic::StaticClass()))continue;
  if(!Kind->GetPathName().StartsWith(TEXT("/Game/FactoryGame/"))&&!Kind->GetPathName().StartsWith(TEXT("/Script/Highwater.")))continue;
  auto Check=[&](const FBill& Rows){
   for(const auto& Part:Rows)if(Products.Contains(Part.ItemClass.Get())){
    if(Bad<8)UE_LOG(LogHighwater,Warning,TEXT("HighwaterCheck stale %s in %s"),*GetNameSafe(Part.ItemClass.Get()),*Kind->GetName());
    ++Bad;
   }
  };
  if(Kind->IsChildOf(UFGRecipe::StaticClass())){
   auto* R=Kind->GetDefaultObject<UFGRecipe>();
   Check(R->GetIngredients());Check(R->GetProducts());
  }else Check(UFGSchematic::GetCost(Kind));
  ++Seen;
 }
 for(TActorIterator<AFGResourceNode> It(GetWorld());It;++It){
  auto* Expected=VeinMaterials.FindRef(It->GetResourceClass().Get()).Get();
  if(!Expected)continue;
  auto CheckMesh=[&](AActor* Owner){
   if(!IsValid(Owner))return;
   TInlineComponentArray<UStaticMeshComponent*> Meshes(Owner);
   for(auto* M:Meshes)if(M->GetStaticMesh()&&M->IsVisible()&&M->GetNumMaterials()){
    ++Visible;if(M->GetMaterial(0)==Expected)++Painted;
   }
  };
  CheckMesh(*It);
  if(auto* Link=FindFProperty<FSoftObjectProperty>(AFGResourceNodeBase::StaticClass(),TEXT("mMeshActor")))CheckMesh(Cast<AActor>(Link->GetObjectPropertyValue_InContainer(*It)));
 }
 const auto* Rod=GetDefault<UFPMaterial_CuRod>();
 auto* MeshField=FindFProperty<FObjectPropertyBase>(UFGItemDescriptor::StaticClass(),TEXT("mConveyorMesh"));
 auto* Mesh=MeshField?MeshField->GetObjectPropertyValue_InContainer(Rod):nullptr;
 UE_LOG(LogHighwater,Display,TEXT("HighwaterCheck records=%d stale=%d strata=%d painted=%d/%d rod=%s"),Seen,Bad,VeinMaterials.Num(),Painted,Visible,*GetNameSafe(Mesh));
 if(!FParse::Param(FCommandLine::Get(),TEXT("HighwaterSeamShot"))||
    !FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()).Contains(TEXT("HWPlayQA")))return;
 auto* World=GetWorld();
 auto* Player=World->GetFirstPlayerController();
 if(!Player||!Player->GetPawn())return;
 UStaticMeshComponent* Chosen=nullptr;
 double Distance=MAX_dbl;
 const auto* Link=FindFProperty<FSoftObjectProperty>(AFGResourceNodeBase::StaticClass(),TEXT("mMeshActor"));
 for(TActorIterator<AFGResourceNode> Node(World);Node;++Node){
  auto* Material=VeinMaterials.FindRef(Node->GetResourceClass().Get()).Get();
  if(!Material)continue;
  AActor* MeshOwner=Link?Cast<AActor>(Link->GetObjectPropertyValue_InContainer(*Node)):nullptr;
  for(auto* Owner:{static_cast<AActor*>(*Node),MeshOwner}){
   if(!Owner)continue;
   TInlineComponentArray<UStaticMeshComponent*> Meshes(Owner);
   for(auto* Part:Meshes){
    if(!Part->IsVisible()||!Part->GetStaticMesh()||!Part->GetStaticMesh()->HasValidNaniteData()||Part->GetMaterial(0)!=Material)continue;
    const double Range=FVector::DistSquared(Player->GetPawn()->GetActorLocation(),Part->Bounds.Origin);
    if(Range>=Distance)continue;
    Distance=Range;Chosen=Part;
   }
  }
 }
 if(Chosen){
  const FVector Target=Chosen->Bounds.Origin;
  const double Radius=FMath::Max(Chosen->Bounds.SphereRadius,125.);
  FCollisionQueryParams Query(SCENE_QUERY_STAT(HighwaterSeamLens),false,Chosen->GetOwner());
  for(double Yaw:{45.,135.,225.,315.}){
   const FVector Eye=Target+(FRotator(0.,Yaw,0.).Vector()+FVector(0.,0.,.85))*Radius*2.15;
   if(World->LineTraceTestByChannel(Eye,Target,ECC_Visibility,Query))continue;
   auto* Camera=World->SpawnActor<ACameraActor>(Eye,(Target-Eye).Rotation());
   if(!Camera)break;
   Player->SetViewTarget(Camera);
   UE_LOG(LogHighwater,Display,TEXT("Highwater seam capture mesh=%s material=%s target=%s"),
    *GetNameSafe(Chosen->GetStaticMesh()),*GetNameSafe(Chosen->GetMaterial(0)),*Target.ToString());
   FTimerHandle Capture;
   World->GetTimerManager().SetTimer(Capture,FTimerDelegate::CreateLambda([](){
    FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("seam.png"),false,false);
   }),2.f,false);
   break;
  }
 }
 FTimerHandle Exit;
 World->GetTimerManager().SetTimer(Exit,FTimerDelegate::CreateLambda([](){FPlatformMisc::RequestExit(false);}),7.f,false);
}

