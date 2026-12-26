#include "IndustryResourceMachines.h"
#include "FGInventoryComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "TimerManager.h"

namespace IndustryRope
{
 constexpr int32 Segments=16;
 constexpr float Step=.05f;
}

bool UIndustryRopeRoutes::RegisterPair(TSubclassOf<UFGRecipe> Send, TSubclassOf<UFGRecipe> Receive)
{
 if (!Send || !Receive || Send==Receive) return false;
 if (Partners.Contains(Send) || Partners.Contains(Receive)) return Partners.FindRef(Send)==Receive;
 Partners.Add(Send,Receive);
 Partners.Add(Receive,Send);
 return true;
}

bool UIndustryRopeRoutes::ArePaired(UClass* First,UClass* Second) const
{
 return First && Second && Partners.FindRef(First).Get()==Second;
}

bool AIndustryRopeMachine::RecipesMatch(UClass* First,UClass* Second) const
{
 const auto* Routes=GetWorld()?GetWorld()->GetSubsystem<UIndustryRopeRoutes>():nullptr;
 return Routes && Routes->ArePaired(First,Second);
}

void AIndustryRopeMachine::BeginPlay()
{
 Super::BeginPlay();
 mCanChangePotential=false;mCanChangeProductionBoost=false;
 if(HasAuthority()&&GetWorld()->GetNetMode()==NM_Standalone)
  GetWorldTimerManager().SetTimer(DispatchTimer,this,&AIndustryRopeMachine::DispatchSkip,IndustryRope::Step,true,.25f);
}
void AIndustryRopeMachine::EndPlay(const EEndPlayReason::Type Reason)
{
 GetWorldTimerManager().ClearTimer(DispatchTimer);
 ClearLine();
 Super::EndPlay(Reason);
}
void AIndustryRopeMachine::Dismantle_Implementation()
{
 DisconnectSpan();
 Super::Dismantle_Implementation();
}
bool AIndustryRopeMachine::Connected() const
{
 return IsValid(Peer.Get())&&Peer.Get()!=this&&Peer->Peer.Get()==this&&Master!=Peer->Master;
}
void AIndustryRopeMachine::ResetLeg()
{
 Manifest=0;Booked=nullptr;InTransit=false;LegSeconds=0;Travel.Store(0);
}
void AIndustryRopeMachine::DisconnectSpan()
{
 if(Connected()){
  auto* Other=Peer.Get();
  Other->Running.Store(false);Other->ClearLine();Other->ResetLeg();
  Other->Peer=nullptr;Other->Returning=Other->Master=false;
 }
 Running.Store(false);ClearLine();ResetLeg();Peer=nullptr;Returning=Master=false;
}
FVector AIndustryRopeMachine::Point(double T) const
{
 const FVector A=GetActorLocation(),B=Peer->GetActorLocation();
 return A+(B-A)*T+FVector(0,0,1626.-4.*T*(1.-T)*FMath::Min(400.,.015*FVector::Dist2D(A,B)));
}
bool AIndustryRopeMachine::ClearPath() const
{
 FCollisionQueryParams Q(SCENE_QUERY_STAT(HWLine),false,this);
 Q.AddIgnoredActor(Peer.Get());
 // Leave room below the wire for the entire suspended carrier.
 for(int i=0;i<IndustryRope::Segments;i++){
  FVector Down(0,0,132.);
  if(GetWorld()->SweepTestByChannel(Point(double(i)/IndustryRope::Segments)-Down,Point(double(i+1)/IndustryRope::Segments)-Down,
      FQuat::Identity,ECC_WorldStatic,FCollisionShape::MakeBox(FVector(132.,132.,154.)),Q))return false;
 }
 return true;
}
double AIndustryRopeMachine::Duration(bool Back) const
{
 const FVector D=Peer->GetActorLocation()-GetActorLocation();
 return 3.+(D.Size()+.5*FMath::Max(0.,Back?-D.Z:D.Z))/1500.;
}
bool AIndustryRopeMachine::Link(AIndustryRopeMachine* Other,FString& Message)
{
 if(!IsValid(Other)||Other==this||Other->GetWorld()!=GetWorld()||Connected()||Other->Connected()||
    GetWorld()->GetNetMode()!=NM_Standalone||!HasAuthority()){
  Message=TEXT("Select two unused terminals in a local game.");return false;
 }
 const auto D=Other->GetActorLocation()-GetActorLocation();
 if(D.Size2D()<3600.||D.Size()>60000.||FMath::Abs(D.Z)>D.Size2D()*.8){
  Message=TEXT("Allow at least 36 m horizontally and 600 m maximum span. Limit the slope to 80%.");return false;
 }
 Peer=Other;
 if(!ClearPath()){Peer=nullptr;Message=TEXT("Obstruction in the freight path. Raise a terminal or reroute the line.");return false;}
 Other->Peer=this;Master=true;Other->Master=false;
 ResetLeg();Other->ResetLeg();Returning=false;NextCheck=0.;
 Message=FString::Printf(TEXT("Linked %.0f m    /    %.1f s round trip\nSet matching Loading and Receiving jobs. Power both ends."),D.Size()/100.,Duration(false)+Duration(true));
 ShowLine();return true;
}
FString AIndustryRopeMachine::RopeStatus() const
{
 if(!Connected())return TEXT("Ropeway Terminal\nCtrl + J at each end to connect.");
 const auto* A=Master?this:Peer.Get();
 const double Seconds=A->Duration(false)+A->Duration(true);
 FString S=FString::Printf(TEXT("Ropeway    %.0f m    /    %.1f s return\n%s"),FVector::Dist(GetActorLocation(),Peer->GetActorLocation())/100.,Seconds,*A->State);
 if(auto R=GetCurrentRecipe()){
  const auto& Ingredients=R->GetDefaultObject<UFGRecipe>()->GetIngredients();
  if(Ingredients.Num())S+=FString::Printf(TEXT("\nSend up to %.1f/min    %s"),60.*Ingredients[0].Amount/Seconds,*UFGItemDescriptor::GetItemName(Ingredients[0].ItemClass).ToString());
 }
 return S+TEXT("\nCtrl + Shift + J to unlink");
}
void AIndustryRopeMachine::ClearLine()
{
 for(auto& Part:LineParts)if(IsValid(Part.Get()))Part->DestroyComponent();
 LineParts.Reset();
 if(IsValid(Skip.Get()))Skip->DestroyComponent();
 Skip=nullptr;
}
void AIndustryRopeMachine::ShowLine()
{
 if(!FApp::CanEverRender()||!Master||!Connected())return;
 if(!Skip){
  auto Make=[this](UStaticMesh* Mesh){
   auto* Part=NewObject<UStaticMeshComponent>(this);
   Part->SetMobility(EComponentMobility::Movable);
   Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
   Part->SetCanEverAffectNavigation(false);
   Part->SetStaticMesh(Mesh);Part->RegisterComponent();
   return Part;
  };
  auto* Wire=LoadObject<UStaticMesh>(nullptr,*IndustryArtPath(TEXT("SM_Span")));
  auto* Basket=LoadObject<UStaticMesh>(nullptr,*IndustryArtPath(TEXT("SM_P_HaulSkip")));
  if(!Wire||!Basket)return;
  for(int i=0;i<IndustryRope::Segments;i++){
   auto P=Point(double(i)/IndustryRope::Segments),Q=Point(double(i+1)/IndustryRope::Segments);
   auto* Part=Make(Wire);
   Part->SetWorldTransform(FTransform(FRotationMatrix::MakeFromZ(Q-P).ToQuat(),(P+Q)*.5,FVector(1.,1.,((Q-P).Size()+.4)/100.)));
   LineParts.Add(Part);
  }
  Skip=Make(Basket);
 }
 const double Frac=FMath::Clamp((LegSeconds-1.5)/(Duration(Returning)-3.),0.,1.);
 const double T=Returning?1.-Frac:Frac;
 const FVector Span=Peer->GetActorLocation()-GetActorLocation();
 const double Scale=2.65;
 // The cradle locks against the uphill side of the sheave, never inside it.
 const double Offset=FMath::Min(.2,390./Span.Size2D());
 const double U=Offset+T*(1.-2.*Offset);
 Skip->SetWorldTransform(FTransform(FRotator(0,Span.Rotation().Yaw,0),Point(U)-FVector(0,0,84.*Scale),FVector(Scale)));
}
void AIndustryRopeMachine::StopBoth(const TCHAR* Why)
{
 Running.Store(false);Peer->Running.Store(false);State=Why;
}
void AIndustryRopeMachine::DispatchSkip()
{
 if(!Connected()){Running.Store(false);if(Skip)ClearLine();return;}
 if(!Master)return;
 if(!Skip)ShowLine();
 const double Time=GetWorld()->GetTimeSeconds();
 if(NextCheck<=Time){NextCheck=Time+1.5;Blocked=!ClearPath();}
 if(Blocked){StopBoth(TEXT("Obstructed span"));return;}
 if(!RecipesMatch(GetCurrentRecipe().Get(),Peer->GetCurrentRecipe().Get())||
    (InTransit&&Booked.Get()!=(Returning?Peer.Get():this)->GetCurrentRecipe().Get())){
  ResetLeg();Peer->Travel.Store(0.f);Returning=false;ShowLine();
  StopBoth(TEXT("Select matching Loading and Receiving jobs"));return;
 }
 if(IsProductionPaused()||Peer->IsProductionPaused()){StopBoth(TEXT("Terminal on standby"));return;}
 if(!HasPower()||!Peer->HasPower()){StopBoth(TEXT("Power required at both ends"));return;}
 auto* From=Returning?Peer.Get():this;
 auto* To=Returning?this:Peer.Get();
 auto* Source=From->GetInputInventory();auto* Sink=To->GetOutputInventory();
 auto* Reverse=To->GetInputInventory();
 if(!Source||!Sink||!Reverse){StopBoth(TEXT("Initializing"));return;}
 auto Job=From->GetCurrentRecipe();
 const auto& Bill=Job->GetDefaultObject<UFGRecipe>()->GetIngredients();
 const auto& Reply=To->GetCurrentRecipe()->GetDefaultObject<UFGRecipe>()->GetIngredients();
 if(Bill.Num()!=1||Reply.Num()!=1){StopBoth(TEXT("No freight specified"));return;}
 const auto Item=Bill[0].ItemClass;
 const int32 Stock=Source->GetNumItems(Item);
 if(!InTransit){
  if(Stock<=0&&Reverse->GetNumItems(Reply[0].ItemClass)<=0){StopBoth(TEXT("Waiting for freight"));return;}
  const int32 Proposed=FMath::Min(Stock,Bill[0].Amount);
  if(Proposed>0&&!Sink->HasEnoughSpaceForStack(FInventoryStack(Proposed,Item))){
   StopBoth(TEXT("Clear the receiving belt"));return;
  }
  Manifest=Proposed;Booked=Job;InTransit=true;
 }
 // Top up from the inbound belt during loading. An empty crossing collects
 // a load at the far end even if no return supplies have been requested.
 if(LegSeconds<1.5f)Manifest=FMath::Min(Stock,Bill[0].Amount);
 Running.Store(true);Peer->Running.Store(true);
 LegSeconds+=IndustryRope::Step;
 const double Limit=Duration(Returning);
 float Fraction=float(FMath::Min(1.,LegSeconds/Limit));
 Travel.Store(Fraction);Peer->Travel.Store(Fraction);
 State=FString::Printf(TEXT("%s    %d aboard    %.1f s"),From==this?TEXT("Outbound"):TEXT("Inbound"),Manifest,FMath::Max(0.,Limit-LegSeconds));
 ShowLine();
 if(LegSeconds<Limit)return;
 // Inventory edits are serialized on the game thread. Anything withdrawn
 // while the skip travels is absent from the delivery. Never duplicate a
 // reserved stack, even if the player unlinks or dismantles mid-span.
 const int32 Amount=FMath::Min(Manifest,Stock);
 if(Amount>0){
  const FInventoryStack Load(Amount,Item);
  if(!Sink->HasEnoughSpaceForStack(Load)){LegSeconds=float(Limit);StopBoth(TEXT("Clear the receiving belt"));return;}
  const int32 Added=Sink->AddStack(Load,false);
  if(Added>0)Source->Remove(Item,Added);
  if(Added!=Amount){Manifest-=Added;StopBoth(TEXT("Unloading"));return;}
 }
 ResetLeg();Returning=!Returning;Peer->Travel.Store(0.f);
}
