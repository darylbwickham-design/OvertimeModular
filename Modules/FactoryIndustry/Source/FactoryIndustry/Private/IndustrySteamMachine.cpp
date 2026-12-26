#include "IndustryResourceMachines.h"
#include "FGInventoryComponent.h"
#include "FGPowerInfoComponent.h"

namespace IndustryThermal
{
 // At nominal speed each 8 mÂ³ charge delivers 900 MJ over six seconds.
 constexpr float RatedMW = 150.f;
 constexpr double BatchMJ = 900.;
 constexpr int32 SteamLitres = 8000;
 constexpr int32 ReturnLitres = 10000;
 // Allow carry across the integration step where successive charges meet.
 constexpr double MaxWorkMJ = BatchMJ + RatedMW;
}

AIndustrySteamMachine::AIndustrySteamMachine()
{
 // The native factory still registers a real power info node with 0 MW draw.
 OverridePowerConsumption(true);
 mCanChangeProductionBoost = false;
}

void AIndustrySteamMachine::BeginPlay()
{
 Super::BeginPlay();
 if (!HasAuthority()) return;
 RemainingWorkMJ = FMath::IsFinite(RemainingWorkMJ) ? FMath::Clamp(RemainingWorkMJ, 0., IndustryThermal::MaxWorkMJ) : 0.;
 if (mPowerInfo)
 {
  mPowerInfo->SetTargetConsumption(0.f);
  mPowerInfo->SetMaximumTargetConsumption(0.f);
  mPowerInfo->SetBaseProduction(0.f);
 }
}

void AIndustrySteamMachine::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
 if (HasAuthority()) Supply(0.f);
 Super::EndPlay(EndPlayReason);
}

void AIndustrySteamMachine::SetIsProductionPaused(bool bPaused)
{
 Super::SetIsProductionPaused(bPaused);
 if (bPaused && HasAuthority()) Supply(0.f);
}

bool AIndustrySteamMachine::Factory_HasPower() const
{
 // Steam can restart a cold circuit. Do not wait for a powered consumer
 // before admitting steam or force a tripped circuit breaker to reset.
 return mPowerInfo && mPowerInfo->IsConnected();
}

bool AIndustrySteamMachine::CanProduce_Implementation() const
{
 return Factory_HasPower() && SteamExpansionRecipe() && GetCurrentRecipe() == SteamExpansionRecipe() &&
  Super::CanProduce_Implementation();
}

void AIndustrySteamMachine::Factory_ConsumeIngredients()
{
 // Charge the shaft only when the stock manufacturer actually removes a
 // batch from the input. Selecting the recipe or inserting return water
 // cannot generate anything. The factory handles both ingredients once.
 auto* Inventory = GetInputInventory();
 const bool bMeter = Inventory && HasAuthority() && SteamExpansionRecipe() && GetCurrentRecipe() == SteamExpansionRecipe();
 const auto* Definition = bMeter ? SteamExpansionRecipe().GetDefaultObject() : nullptr;
 const auto Steam = Definition && !Definition->GetIngredients().IsEmpty() ? Definition->GetIngredients()[0].ItemClass : nullptr;
 const int32 Before = Steam ? Inventory->GetNumItems(Steam) : 0;
 Super::Factory_ConsumeIngredients();
 if (Steam && Before - Inventory->GetNumItems(Steam) == IndustryThermal::SteamLitres)
  RemainingWorkMJ = FMath::Min(IndustryThermal::MaxWorkMJ, RemainingWorkMJ + IndustryThermal::BatchMJ);
}

void AIndustrySteamMachine::Supply(float MW)
{
 if (mPowerInfo && mPowerInfo->GetBaseProduction() != MW) mPowerInfo->SetBaseProduction(MW);
}

void AIndustrySteamMachine::Factory_Tick(float DeltaSeconds)
{
 const auto* Definition = SteamExpansionRecipe().GetDefaultObject();
 const auto Return = Definition && !Definition->GetProducts().IsEmpty() ? Definition->GetProducts()[0].ItemClass : nullptr;
 const float Before = GetProductionProgress();
 Super::Factory_Tick(DeltaSeconds);
 if (!HasAuthority()) return;
 // A manufacturer's "producing" flag can stay set for a short coast period
 // with no material moving. Export only on actual work ticks, never on coast.
 if (!(DeltaSeconds > 0.f) || !Factory_HasPower() || IsProductionPaused() || !IsProducing() ||
     !SteamExpansionRecipe() || GetCurrentRecipe() != SteamExpansionRecipe() ||
     GetProductionProgress() == Before || RemainingWorkMJ <= 0. || !GetOutputInventory() ||
     (!Return || !GetOutputInventory()->HasEnoughSpaceForStack(FInventoryStack(IndustryThermal::ReturnLitres,Return))))
 {
  Supply(0.f);
  return;
 }
 const float Limit = IndustryThermal::RatedMW * FMath::Clamp(GetCurrentPotential(), 0.f, 2.5f);
 const float Power = FMath::Min(Limit, float(RemainingWorkMJ / double(DeltaSeconds)));
 RemainingWorkMJ = FMath::Max(0., RemainingWorkMJ - double(Power) * DeltaSeconds);
 Supply(Power);
}
