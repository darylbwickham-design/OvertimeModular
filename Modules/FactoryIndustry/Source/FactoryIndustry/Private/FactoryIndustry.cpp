#include "Modules/ModuleManager.h"
#include "IndustryMachinery.h"
#include "FGFactoryConnectionComponent.h"
#include "Hologram/FGConveyorBeltHologram.h"
#include "Patching/NativeHookManager.h"

class FFactoryIndustryModule final : public FDefaultModuleImpl
{
 static void AllowRecessedEnds(const AFGConveyorBeltHologram* Preview,TSet<AActor*>& Ignored)
 {
  // The belt enters the housing at its actual snapped endpoint.
  // Keep clearance checks against every unrelated building.
  for(auto* Building:const_cast<AFGConveyorBeltHologram*>(Preview)->GetAnyConnectedBuildables()){
   if(Cast<AIndustryMachine>(Building))Ignored.Add(Building);
  }
 }
 static void AimBelt(TCallScope<bool(*)(AFGConveyorBeltHologram*,const FHitResult&)>& Scope,AFGConveyorBeltHologram* Preview,const FHitResult& Hit)
 {
  auto* Plant=Cast<AIndustryMachine>(Hit.GetActor());
  if(!Plant)return;
  TInlineComponentArray<UFGFactoryConnectionComponent*> Ports(Plant);
  UFGFactoryConnectionComponent* Best=nullptr;
  double Score=DBL_MAX;
  const auto Direction=Preview->GetActiveConnectionDirection();
  for(auto* Port:Ports){
   if(Port->IsConnected())continue;
   if(Direction!=EFactoryConnectionDirection::FCD_ANY && Port->GetDirection()!=Direction)continue;
   const FVector Mouth=Port->GetComponentLocation()+Port->GetForwardVector()*200.;
   const FVector Delta=Port->GetComponentTransform().InverseTransformVectorNoScale(Hit.ImpactPoint-Mouth);
   if(FMath::Abs(Delta.X)>130 || FMath::Abs(Delta.Y)>120 || Delta.Z < -100 || Delta.Z>235)continue;
   const double Distance=Delta.SizeSquared();
   if(Distance<Score){Best=Port;Score=Distance;}
  }
  if(!Best)return;
  FHitResult Aim=Hit;
  Aim.Location=Aim.ImpactPoint=Best->GetComponentLocation();
  Aim.Normal=Aim.ImpactNormal=Best->GetForwardVector();
  if(!Scope(Preview,Aim))Scope(Preview,Hit);
 }
    FDelegateHandle SnapHandle;
    FDelegateHandle ClearanceHandle;
public:
    void StartupModule() override
    {
#if !WITH_EDITOR
        if (const auto* Sample = GetDefault<AFGConveyorBeltHologram>())
        {
            SnapHandle = SUBSCRIBE_METHOD_VIRTUAL(AFGConveyorBeltHologram::TrySnapToActor, Sample, &FFactoryIndustryModule::AimBelt);
            ClearanceHandle = SUBSCRIBE_METHOD_VIRTUAL_AFTER(AFGConveyorBeltHologram::GetIgnoredClearanceActors,
                Sample, &FFactoryIndustryModule::AllowRecessedEnds);
        }
#endif
    }

    void ShutdownModule() override
    {
#if !WITH_EDITOR
        if (SnapHandle.IsValid()) UNSUBSCRIBE_METHOD(AFGConveyorBeltHologram::TrySnapToActor, SnapHandle);
        if (ClearanceHandle.IsValid()) UNSUBSCRIBE_METHOD(AFGConveyorBeltHologram::GetIgnoredClearanceActors, ClearanceHandle);
#endif
    }
};

IMPLEMENT_MODULE(FFactoryIndustryModule, FactoryIndustry)
