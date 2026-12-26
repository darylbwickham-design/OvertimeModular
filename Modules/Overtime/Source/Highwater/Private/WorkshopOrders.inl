#include "FGCharacterPlayer.h"

void AHWFieldStand::DescribeJobs(TArray<FIndustryWorkOffer>& Offers) const
{
 Offers.Add({UHWMakeFieldOrder::StaticClass(),true,UHWProductIronPlate::StaticClass(),1});
 Offers.Add({UHWMakeFieldTools::StaticClass(),true,nullptr,0});
 const auto* Manager=AFGSchematicManager::Get(GetWorld());
 if(Manager&&Manager->IsSchematicPurchased(UHWWorkshopDrives::StaticClass())){
  Offers.Add({UHWMakeFieldDPARepairKit::StaticClass()});
  Offers.Add({UHWMakeFieldDPUSurveytools::StaticClass()});
  Offers.Add({UHWMakeFieldGritBond::StaticClass()});
 }
 Offers.Add({UHWMakeFieldGauze::StaticClass()});
 for(UClass* Job:{UHWMakeFieldBlankPlate::StaticClass(),UHWMakeFieldSheet::StaticClass(),
   UHWMakeFieldBar::StaticClass(),UHWMakeFieldChannel::StaticClass(),UHWMakeFieldSpindle::StaticClass(),
   UHWMakeFieldGear::StaticClass(),UHWMakeFieldFlywheel::StaticClass(),UHWMakeFieldRivets::StaticClass(),
   UHWMakeFieldCable::StaticClass(),UHWMakeFieldWire::StaticClass(),UHWMakeFieldWireRod::StaticClass(),
   UHWMakeFieldMix::StaticClass(),UHWMakeFieldCutCore::StaticClass(),UHWMakeFieldMeal::StaticClass(),
   UHWMakeFieldCopper::StaticClass(),UHWMakeFieldCopperBreak::StaticClass(),
   UHWMakeFieldIron::StaticClass(),UHWMakeFieldCrush::StaticClass()})Offers.Add({Job});
}

FIndustryToolStroke AHWFieldStand::ToolStroke(TSubclassOf<UFGRecipe> Recipe) const
{
 if(Recipe==UHWMakeFieldWire::StaticClass()||Recipe==UHWMakeFieldCable::StaticClass()||
    Recipe==UHWMakeFieldWireRod::StaticClass())return {EIndustryToolMode::Wind,1};
 if(Recipe==UHWMakeFieldMix::StaticClass())return {EIndustryToolMode::Mix,1};
 if(Recipe==UHWMakeFieldOrder::StaticClass())return {EIndustryToolMode::Press,22};
 if(Recipe==UHWMakeFieldTools::StaticClass())return {EIndustryToolMode::Press,21};
 return {};
}

FString UHWWorkshopRemote::FitBelt()
{
 auto* PC=GetOwnerPlayerController();
 if(!PC)return TEXT("No controller.");
 FVector Eye;FRotator Facing;PC->GetPlayerViewPoint(Eye,Facing);
 FHitResult Hit;
 GetWorld()->LineTraceSingleByChannel(Hit,Eye,Eye+Facing.Vector()*1800.,ECC_Visibility,
  FCollisionQueryParams(SCENE_QUERY_STAT(WorkshopBelt),false,GetOwnerPlayerCharacter()));
 auto* Machine=Cast<AIndustryMachine>(Hit.GetActor());
 if(!Machine||Machine->IsA<AHWFieldStand>()||!Machine->GetCurrentRecipe())return TEXT("Aim at an Overtime factory machine with a recipe.");
 if(!Machine->GetCanChangePotential())return TEXT("This machine has a fixed speed.");
 const auto* Recipe=Machine->GetCurrentRecipe()->GetDefaultObject<UFGRecipe>();
 float Largest=0;
 for(auto In:Recipe->GetIngredients())if(UFGItemDescriptor::GetForm(In.ItemClass)==EResourceForm::RF_SOLID)
  Largest=FMath::Max(Largest,float(In.Amount));
 for(auto Out:Recipe->GetProducts())if(UFGItemDescriptor::GetForm(Out.ItemClass)==EResourceForm::RF_SOLID)
  Largest=FMath::Max(Largest,Out.Amount*(1.f+Machine->GetPendingProductionBoost()));
 if(Largest<=0)return TEXT("No solid ingredients or products.");
 const float Seconds=Machine->GetDefaultProductionCycleTime();
 if(Seconds<=0)return TEXT("Select a recipe first.");
 const float Rate=Largest*60.f/Seconds;
 const int32 Limits[]={60,120,270,480,780,1200};
 float Desired=1.f;
 int32 Selected=0;
 for(int32 Cap:Limits){
  const float Ratio=Cap/Rate;
  if(Ratio>=1.f||Ratio<Machine->GetCurrentMinPotential())continue;
  if(Machine->GetPendingPotential()>=.99999f||Ratio>Machine->GetPendingPotential()+.00001f){
   Desired=Ratio;Selected=Cap;break;
  }
 }
 Machine->SetPendingPotential(FMath::Clamp(Desired,Machine->GetCurrentMinPotential(),Machine->GetCurrentMaxPotential()));
 return FString::Printf(TEXT("%s   /   %.2f%%   /   %.1f items per minute"),
  Selected?*FString::Printf(TEXT("Belt %d"),Selected):TEXT("Full speed"),Machine->GetPendingPotential()*100.f,Rate*Machine->GetPendingPotential());
}
