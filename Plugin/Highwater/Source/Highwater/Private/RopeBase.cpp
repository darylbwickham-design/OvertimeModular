#include "RopeBase.h"
#include "WorksCatalog.h"
#include "Civil.h"
#include "FGInventoryComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "TimerManager.h"

namespace HWRope
{
 static bool Opposite(UClass* A,UClass* B)
 {
  if(!A||!B)return false;
  struct FLine{UClass* Out;UClass* Back;};
  static const FLine Lines[]={
#include "WorksRoutes.inl"
  };
  for(auto& Pair:Lines)if((A==Pair.Out&&B==Pair.Back)||(B==Pair.Out&&A==Pair.Back))return true;
  return false;
 }
 bool LinkedNear(UWorld* W,const FVector& At,double RadiusCm)
 {
  for(TActorIterator<AHWRopeBase> It(W);It;++It)
   if(It->Connected()&&FVector::DistSquared(At,It->GetActorLocation())<=RadiusCm*RadiusCm)return true;
  return false;
 }
 void Poll(APlayerController* PC)
 {
  if(!PC||!PC->GetPawn()||PC->GetWorld()->GetNetMode()!=NM_Standalone)return;
  static TWeakObjectPtr<AHWRopeBase> Origin;
  static bool HeldKey=false;
  const bool Press=PC->IsInputKeyDown(EKeys::J);
  const bool Tap=Press&&!HeldKey;
  HeldKey=Press;
  if(!Tap||PC->bShowMouseCursor||(!PC->IsInputKeyDown(EKeys::LeftControl)&&!PC->IsInputKeyDown(EKeys::RightControl)))return;
  auto* W=PC->GetWorld();
  if(Origin.IsValid()&&Origin->GetWorld()!=W)Origin.Reset();
  FVector Eye;FRotator Face;PC->GetPlayerViewPoint(Eye,Face);
  FHitResult Hit;
  W->LineTraceSingleByChannel(Hit,Eye,Eye+Face.Vector()*3000.,ECC_Visibility,FCollisionQueryParams(SCENE_QUERY_STAT(HWRopePair),false,PC->GetPawn()));
  auto* End=Cast<AHWRopeBase>(Hit.GetActor());
  FString Message;
  if(PC->IsInputKeyDown(EKeys::LeftShift)||PC->IsInputKeyDown(EKeys::RightShift)){
   Origin.Reset();
   if(End)End->DisconnectSpan();
   Message=End?TEXT("Line removed. Undelivered freight stays in the sending terminal."):TEXT("Selection cleared.");
  }else if(!End)Message=TEXT("Aim at a terminal within 30 m. Press Ctrl + J again at its partner.");
  else if(End->Connected())Message=End->RopeStatus();
  else if(Origin.Get()==End){Origin.Reset();Message=TEXT("Selection cleared.");}
  else if(!Origin.IsValid()){
   Origin=End;
   Message=TEXT("First terminal selected. Aim at another and press Ctrl + J. Choose the same freight with opposite directions.");
  }else if(Origin->Link(End,Message))Origin.Reset();
  if(auto* Desk=AHWStockyard::Get(W))Desk->Show(Message,true);
 }
}

bool AHWRopeBase::RecipesMatch(UClass* First,UClass* Second) const
{
 return HWRope::Opposite(First,Second);
}
