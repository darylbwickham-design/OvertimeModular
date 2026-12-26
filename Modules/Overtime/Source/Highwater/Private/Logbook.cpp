#include "Works.h"
#include "CampaignArt.h"
#include "MineHead.h"
#include "WorksCatalog.h"
#include "FGGamePhase.h"
#include "FGGamePhaseManager.h"
#include "FGInventoryComponent.h"
#include "FGSchematicManager.h"
#include "FGCharacterPlayer.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "EngineUtils.h"

void UHighwaterWorld::Sample()
{
 UWorld* W=GetWorld();
 if(!Book.IsValid())
 {
  for(TActorIterator<AHWLogbook> It(W);It;++It){Book=*It;break;}
  if(!Book.IsValid()){
   Book=W->SpawnActor<AHWLogbook>();
   if(Book.IsValid())Book->BindPlan(ActivePlan,Guide);
  }
  if(!Book.IsValid()||!Book->BoundPlan.Matches(ActivePlan))return;
  RefreshStudies();
  if(auto* Ph=AFGGamePhaseManager::Get(W)){
   Ph->mOnCurrentGamePhaseUpdated.AddUniqueDynamic(this,&UHighwaterWorld::Advanced);
   Ph->mOnGameCompleted.AddUniqueDynamic(this,&UHighwaterWorld::Completed);
  }
 }
 if(!Book->BoundPlan.Matches(ActivePlan))return;
 AHWFieldStand::Reconcile(W);
 FHWSample Now;
 const TSubclassOf<UFGItemDescriptor> Monitored[]={UHWPartCrush::StaticClass(), UHWPartKilngas::StaticClass(),
  UHWPartWornDie::StaticClass(), UHWPartEmptyTray::StaticClass(), UHWPartFilterFrame::StaticClass(), UHWPartSpentCell::StaticClass()};
 for(TActorIterator<AIndustryMachine> It(W);It;++It)
 {
  for(int32 J=0;J<UE_ARRAY_COUNT(Monitored);++J)Now.Output[J]+=It->ReadOutputCount(Monitored[J]);
 }
 for(int32 J=0;J<6;++J)Rolling.Output[J]+=Now.Output[J]-History[Cursor].Output[J];
 History[Cursor]=Now;
 Cursor=(Cursor+1)%UE_ARRAY_COUNT(History);
 Elapsed=FMath::Min(120,Elapsed+1);
}
FString UHighwaterWorld::Orders() const
{
 auto* Ph=AFGGamePhaseManager::Get(GetWorld());

 FString Result;
 auto* Order=Ph?Ph->GetTargetGamePhase():nullptr;
 if(Ph&&Ph->GetGameIsCompleted())Result=TEXT("Project Assembly complete");
 else if(Order&&Original.Contains(Order))
 {
  Result=Order->mDisplayName.ToString()+TEXT("    /    Elevator");
  TArray<FRemainingPhaseCost> Due;Ph->GetRemainingPhaseCosts(Due);
  for(auto& D:Due)if(D.ItemClass)Result+=FString::Printf(TEXT("\n%s    %d / %d"),*UFGItemDescriptor::GetItemName(D.ItemClass).ToString(),D.TotalCost-D.RemainingCost,D.TotalCost);
 }
 else Result=TEXT("Rift    /    awaiting contract");
 if(GetWorld()->GetNetMode()==NM_Client)return Result;
 const float Window=FMath::Max(1,Elapsed);
 Result+=FString::Printf(TEXT("\n\nMATERIAL FLOW     /     last %d s"),Elapsed);
 Result+=FString::Printf(TEXT("\nCrusher feedstock    %.1f / min\nKiln exhaust    %.1f m3 / min"),Rolling.Output[0]*60.f/Window,Rolling.Output[1]*.06f/Window);
 static const TCHAR* Names[]={TEXT("Worn dies"),TEXT("Quench racks"),TEXT("Filter baskets"),TEXT("Discharged cells")};
 bool HasLoop=false;
 for(int J=0;J<4;++J){
  if(!Rolling.Output[J+2])continue;
  if(!HasLoop)Result+=TEXT("\n\nRETURN BELTS     /     released per min");
  HasLoop=true;
  Result+=FString::Printf(TEXT("\n%s    %.1f"),Names[J],Rolling.Output[J+2]*60.f/Window);
 }
 if(!HasLoop)Result+=TEXT("\n\nNo return loads in this sample.");
 Result+=TEXT("\n\nF7    Machine Diagnostics");
 return Result;
}
