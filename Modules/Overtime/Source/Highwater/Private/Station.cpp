#include "Works.h"
#include "WorksPreview.h"
#include "MineHead.h"
#include "RiftArtwork.h"
#include "Engine/Texture2D.h"
#include "Components/BoxComponent.h"
#include "OutpostSiteFootprint.h"
#include "FGFactoryColoringTypes.h"
#include "FGItemPickup.h"
#include "FGPlayerStartTradingPost.h"
#include "Components/ChildActorComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "OutpostCampaignSite.h"
#include "OutpostLayoutLibrary.h"
int32 HWGuideMotion(int32 Order);
void HWWritePatchedObject(UObject* Object,const FObjectPropertyBase* Field,UObject* NewValue);
void UHighwaterWorld::PrepareSpheres()
{
 UClass* Kind=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C"));
 if(!Kind)return;
 SphereKind=Kind;
 // Inventory and milestone previews share the supplied Early Access icon.
 if(auto* Icon=HWRiftArtwork::MercerSphere()){
  for(const TCHAR* Name:{TEXT("mSmallIcon"),TEXT("mPersistentBigIcon")})
   if(auto* Field=FindFProperty<FObjectPropertyBase>(Kind,Name))
    HWWritePatchedObject(Kind->GetDefaultObject(),Field,Icon);
 }
 // Resolve against the player's installation. The SDK editor meshes are placeholder cubes.
 LegacySphere=LoadObject<UStaticMesh>(nullptr,TEXT("/Game/FactoryGame/World/Benefit/AlienArtifact/Mesh/AlienArtifact_03_static.AlienArtifact_03_static"));
 if(!LegacySphere){UE_LOG(LogHighwater,Warning,TEXT("Outpost legacy Sphere unavailable"));return;}
 if(auto* Field=FindFProperty<FObjectPropertyBase>(UFGItemDescriptor::StaticClass(),TEXT("mConveyorMesh")))
  HWWritePatchedObject(Kind->GetDefaultObject(),Field,LegacySphere.Get());
 UE_LOG(LogHighwater,Display,TEXT("Outpost reflector mesh %s"),*LegacySphere->GetName());
 for(TActorIterator<AFGItemPickup> It(GetWorld());It;++It)CommissionSphere(*It);
 GetWorld()->AddOnActorSpawnedHandler(FOnActorSpawned::FDelegate::CreateUObject(this,&UHighwaterWorld::CommissionSphere));
}

void UHighwaterWorld::CommissionSphere(AActor* Actor)
{
 auto* Pickup=Cast<AFGItemPickup>(Actor);
 if(!IsValid(Pickup)||Pickup->GetWorld()!=GetWorld())return;
 const auto PickupClass=Pickup->GetClass()->GetFName();
 if((PickupClass==TEXT("BP_WAT1_C")||PickupClass==TEXT("BP_WAT2_C"))&&
    Pickup->GetClass()->GetPathName().StartsWith(TEXT("/Game/FactoryGame/Prototype/WAT/"))&&
    GetWorld()->GetNetMode()!=NM_DedicatedServer)ProximitySpeakers.Add(Pickup);
 if(!LegacySphere)return;
 if(!Pickup->GetClass()->GetName().StartsWith(TEXT("BP_WAT2"))&&Pickup->GetPickupItemClass().Get()!=SphereKind.Get())return;
 if(WildSpheres.Contains(Actor))return;
 WildSpheres.Add(Actor);
 // Batch all pickups loaded by the same partition on the next tick.
 if(!SphereRefreshQueued){
  SphereRefreshQueued=true;
  GetWorld()->GetTimerManager().SetTimerForNextTick(this,&UHighwaterWorld::RefreshSpheres);
 }
}

void UHighwaterWorld::RefreshSpheres()
{
 SphereRefreshQueued=false;
 // Replication and significance changes can restore native visuals. Only
 // revisit the loaded candidates during the existing deposit survey.
 for(auto It=WildSpheres.CreateIterator();It;++It){
  auto* Item=Cast<AFGItemPickup>((*It).Get());
  if(!Item||Item->GetWorld()!=GetWorld()){It.RemoveCurrent();continue;}
  if(!Item->HasActorBegunPlay()||Item->IsPickedUp()||Item->GetPickupItemClass().Get()!=SphereKind.Get())continue;
  // BP_WAT2 already carries the metallic pickup on its native interaction
  // root. Keep that component's scale, pivot, collision and outline together.
  // Dropped inventory uses its own component and the descriptor mesh.
  if(!Item->GetClass()->GetName().StartsWith(TEXT("BP_WAT2")))continue;
  auto* Model=Cast<UStaticMeshComponent>(Item->GetRootComponent());
  if(!Model||!Model->IsRegistered()||Model->GetStaticMesh()!=LegacySphere.Get())continue;
  if(Model->GetMaterial(0)!=LegacySphere->GetMaterial(0))
   Model->SetMaterial(0,LegacySphere->GetMaterial(0));
  Model->SetRenderInMainPass(true);
  Model->SetRenderInDepthPass(true);
  Model->SetVisibility(true,false);
  Model->SetHiddenInGame(false,false);
  TInlineComponentArray<UStaticMeshComponent*> Pieces(Item);
  for(auto* C:Pieces){
   if(C==Model||!C->GetStaticMesh()||!C->GetStaticMesh()->GetName().StartsWith(TEXT("SM_Mercer_Ring")))continue;
   C->SetRenderInMainPass(false);C->SetRenderInDepthPass(false);
   C->SetHiddenInGame(true,false);C->SetCastShadow(false);
  }
 }
}

double UHighwaterWorld::RiftSeconds(int Level){return UOutpostCampaignSite::StageDuration(Level);}

void AHWLogbook::PreSaveGame_Implementation(int32 SaveVersion,int32 GameVersion)
{
 if(auto* World=GetWorld())
  if(const auto* Campaign=World->GetSubsystem<UHighwaterWorld>())Campaign->SaveSiteTiming(*this);
}

void UHighwaterWorld::SaveSiteTiming(AHWLogbook& Ledger) const
{
 if(Book.Get()!=&Ledger||Ledger.bOutpostPacked||!GetWorld()||IsSitePreview())return;
 const double Now=GetWorld()->GetTimeSeconds();
 Ledger.MotionFrom=SiteFrom;
 Ledger.MotionTo=SiteNext;
 Ledger.MotionDelay=FMath::Clamp(SiteDeploy-Now,-100.,100.);
 Ledger.PulseDelay=FMath::Clamp(SitePulse-Now,-100.,0.);
 if(Ledger.CustomMotionClip&&Platform.IsValid()&&bCustomMotionPlaying){
  const float ClipElapsed=Platform->SharedSite->MotionClipElapsed();
  if(ClipElapsed>=0.f)Ledger.CustomMotionElapsed=ClipElapsed;
  else{
   Ledger.CustomMotionClip=0;
   Ledger.CustomMotionElapsed=0.f;
  }
 }
}

void UHighwaterWorld::RestoreSiteTiming(const AHWLogbook& Ledger)
{
 const int32 Stages=UOutpostLayoutLibrary::GetMotionStageCount();
 if(!GetWorld()||Ledger.bOutpostPacked||Ledger.MotionFrom<0||Ledger.MotionFrom>Stages||
    Ledger.MotionTo<0||Ledger.MotionTo>Stages||!FMath::IsFinite(Ledger.MotionDelay)||
    !FMath::IsFinite(Ledger.PulseDelay)||Ledger.MotionDelay < -100.||Ledger.MotionDelay > 100.||
    Ledger.PulseDelay < -100.||Ledger.PulseDelay>0.)return;
 const double Now=GetWorld()->GetTimeSeconds();
 SiteFrom=Ledger.MotionFrom;
 SiteNext=Ledger.MotionTo;
 SiteDeploy=Now+Ledger.MotionDelay;
 SitePulse=Now+Ledger.PulseDelay;
 bCustomMotionPlaying=false;
}

void UHighwaterWorld::BeginSiteMotion(int NextTier)
{
 SiteNext=NextTier;
 SiteFoldSeconds=NextTier<SiteRift?RiftSeconds(SiteRift)*.63:4.;
 SiteDeploy=GetWorld()->GetTimeSeconds()+SiteFoldSeconds+4.;
 SiteRested=false;
 AnimateSite();
}

void UHighwaterWorld::AnimateSite()
{
 // Only run at render cadence during a deployment or a data exchange.
 FTimerManagerTimerParameters Rate;
 Rate.bLoop=true;Rate.bMaxOncePerFrame=true;
 GetWorld()->GetTimerManager().SetTimer(RigTimer,FTimerDelegate::CreateWeakLambda(this,[this](){
  auto* World=GetWorld();if(!World)return;
  const double Now=World->GetTimeSeconds();
  if(!Platform.IsValid()||Now>FMath::Max(SiteDeploy+42.2,SitePulse+7.4)){
   World->GetTimerManager().ClearTimer(RigTimer);return;
  }
  if(Now>=SiteDeploy&&SiteNext!=SiteRift&&Now<SiteDeploy+.25)return;
  if(SiteLastUpdate!=Now)MoveSite(Now);
 }),.005f,Rate);
}

// The two transient desks belong to the one built platform. Give them its
// construction identity before native BeginPlay tries legacy save repair.
void AHWOutpostDesk::BeginPlay()
{
 SetBuiltWithRecipe(UHWPlaceOutpost::StaticClass());
 Super::BeginPlay();
}

void AHWRiftDesk::BeginPlay()
{
 SetBuiltWithRecipe(UHWPlaceOutpost::StaticClass());
 Super::BeginPlay();
}

void AHWOutpostFoundation::BeginPlay()
{
 SetBuiltWithRecipe(UHWPlaceOutpost::StaticClass());
 Super::BeginPlay();
 if(auto* Site=GetWorld()->GetSubsystem<UHighwaterWorld>())Site->Landing=Site->Platform=this;
}

void UHighwaterWorld::BuildSite(int32 S,FVector At)
{
 if(!S || (Book.IsValid()&&Book->bOutpostPacked))return;
 if(!Platform.IsValid())Platform=Landing;
 if(!Platform.IsValid()&&GetWorld()->GetNetMode()!=NM_Client){
  const FTransform Anchor(Book.IsValid()?Book->SiteRotation():FRotator::ZeroRotator,At);
  Platform=Cast<AHWOutpostFoundation>(AOutpostCampaignFoundation::RecoverFoundation(GetWorld(),AHWOutpostFoundation::StaticClass(),Anchor));
 }
 if(!Platform.IsValid())return;
 SiteFrom=SiteRift;
 SiteRift=FMath::Max(HWGuideMotion(S),(bRiftInstalled&&!VisualOrder)?1:0);
 if(!IsSitePreview()){
  Platform->SharedSite->SetInstallationStage(SiteRift,float(SiteDeploy));
  Platform->SharedSite->ResumeAnimation();
 }
 SiteRested=false;
 MoveSite(GetWorld()->GetTimeSeconds());
}
void UHighwaterWorld::MoveSite(double Now)
{
 if(!Platform.IsValid())return;
 SiteLastUpdate=Now;
 if(!IsSitePreview())return;
 const double Age=Now-SiteDeploy;
 const bool Reverse=Age<0 && SiteNext<SiteRift;
 const float Progress=Reverse?FMath::Clamp(float(-Age/FMath::Max(0.01,double(SiteFoldSeconds))),0.f,1.f):
  Age<0 || SiteFrom>SiteRift?1.f:FMath::Clamp(float(Age/RiftSeconds(SiteRift)),0.f,1.f);
 Platform->SharedSite->PreviewMotion(SiteRift,Progress);
 SiteRested=Progress>=1.f;
}
bool HWSnapWorkshop(AActor* Ghost,const FHitResult& Hit)
{
 return AOutpostCampaignFoundation::SnapWorkshop(Ghost,Hit);
}

bool AHWWorksPreview::IsValidHitResult(const FHitResult& Hit) const
{
 if(mBuildClass&&mBuildClass->IsChildOf(AHWCompactDrill::StaticClass())&&Cast<AFGResourceNode>(Hit.GetActor()))return true;
 FTransform Deck;
 if(mBuildClass&&mBuildClass->IsChildOf(AHWFieldStand::StaticClass())&&AOutpostCampaignFoundation::HitPad(Hit,Deck))return true;
 return Super::IsValidHitResult(Hit);
}
void AHWWorksPreview::SetHologramLocationAndRotation(const FHitResult& Hit)
{
 // Factory holograms also use this path when native attachment snapping is off.
 if(mBuildClass&&mBuildClass->IsChildOf(AHWGridDrill::StaticClass())&&TrySnapToActor(Hit))return;
 if(mBuildClass&&mBuildClass->IsChildOf(AHWFieldStand::StaticClass())&&HWSnapWorkshop(this,Hit))return;
 Super::SetHologramLocationAndRotation(Hit);
}
void AHWOutpostPreview::GetIgnoredClearanceActors(TSet<AActor*>& IgnoredActors) const
{
 Super::GetIgnoredClearanceActors(IgnoredActors);
 if(!GetWorld())return;
 // Replacing the platform under workshops left on their original pads is safe.
 const auto* Base=GetDefault<AHWOutpostFoundation>();
 const auto Deck=Base->DeckFrame->GetRelativeTransform()*GetActorTransform();
 AOutpostCampaignFoundation::IgnoreInstalledWorkshops(GetWorld(),AHWFieldStand::StaticClass(),Deck,IgnoredActors);
}
void AHWWorksPreview::GetIgnoredClearanceActors(TSet<AActor*>& IgnoredActors) const
{
 Super::GetIgnoredClearanceActors(IgnoredActors);
 if(mBuildClass&&mBuildClass->IsChildOf(AHWGridDrill::StaticClass())){
  extern AFGResourceNode* HWPoweredNode(UWorld*,FVector,AFGResourceNode*);
  if(auto* Node=HWPoweredNode(GetWorld(),GetActorLocation(),nullptr))
   if(Node->GetPlacementLocation(Node->GetActorLocation()).Equals(GetActorLocation(),2.))IgnoredActors.Add(Node);
  return;
 }
 if(!mBuildClass||!mBuildClass->IsChildOf(AHWFieldStand::StaticClass())||!GetWorld())return;
 // The Outpost reserves the entire workshop wing, including the air over the pads.
 // Exempt only its own volume at a docked origin. Occupants still block duplicates.
 if(auto* Support=AOutpostCampaignFoundation::FindWorkshopPlatform(GetWorld(),GetActorLocation()))
  IgnoredActors.Add(Support);
}

AHWPortableRift::AHWPortableRift()=default;
