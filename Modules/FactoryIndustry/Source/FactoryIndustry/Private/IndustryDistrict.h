#pragma once
#include "IndustryCatalogue.h"
#include "IndustryDistrict.generated.h"

UCLASS()
class UIndustryDistrictBreakerDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictBreakerPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictBreakerRecipe : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictHearthDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictHearthPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictHearthRecipe : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictRollstandDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictRollstandPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictRollstandRecipe : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictToolbenchDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictToolbenchPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictToolbenchRecipe : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictFittingtableDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictFittingtablePlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictFittingtableRecipe : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictKilnDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictKilnPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictKilnRecipe : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictDPCoilWinderDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictDPCoilWinderPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictDPCoilWinderRecipe : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictFieldPressDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictFieldPressPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictFieldPressRecipe : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictRidgeRotorDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictRidgeRotorPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictHighMastDescriptor : public UIndustryWorkshopDescriptor { GENERATED_BODY() };
UCLASS()
class UIndustryDistrictHighMastPlacement : public UIndustryProductionRecipe { GENERATED_BODY() };

UCLASS()
class UIndustryDistrictMilestone : public UIndustryWorkshopMilestone { GENERATED_BODY() };
UCLASS()
class UIndustryWindMilestone : public UIndustryWorkshopMilestone { GENERATED_BODY() };

bool RegisterIndustryDistrict(class UModContentRegistry* Registry,FName Owner,bool bGrant);
