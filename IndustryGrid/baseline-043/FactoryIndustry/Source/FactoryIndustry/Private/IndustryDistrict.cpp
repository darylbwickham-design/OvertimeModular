#include "IndustryDistrict.h"

#include "IndustryEquipment.h"
#include "Engine/Texture2D.h"
#include "Registry/ModContentRegistry.h"

namespace
{
TSubclassOf<UFGItemDescriptor> Stock(const TCHAR* Relative)
{
    const FString Name=FString(Relative).RightChop(FString(Relative).Find(TEXT("/"),ESearchCase::CaseSensitive,ESearchDir::FromEnd)+1);
    return LoadClass<UFGItemDescriptor>(nullptr,*FString::Printf(TEXT("/Game/FactoryGame/Resource/%s.%s_C"),Relative,*Name));
}

UTexture2D* Icon(const TCHAR* Key)
{
    if (IsRunningDedicatedServer()) return nullptr;
    const FString Path=IndustryArtPath(FString(TEXT("I_"))+Key);
    return Path.IsEmpty()?nullptr:LoadObject<UTexture2D>(nullptr,*Path);
}

template<class Descriptor,class Placement,class Machine>
bool AddBuilding(TArray<TSubclassOf<UFGRecipe>>& Grants,const TCHAR* Id,const TCHAR* Name,const TArray<FItemAmount>& Cost,UClass* Gun)
{
    GetMutableDefault<Descriptor>()->Bind(Machine::StaticClass(),Icon(Id));
    if (!GetMutableDefault<Placement>()->Define(FName(*(FString(TEXT("FactoryIndustry.District.Build."))+Id)),
        FText::FromString(Name),Cost,{{Descriptor::StaticClass(),1}},1.f,{Gun})) return false;
    Grants.Add(Placement::StaticClass());
    return true;
}

template<class Recipe,class Machine>
bool AddProduction(TArray<TSubclassOf<UFGRecipe>>& Grants,const TCHAR* Id,const TCHAR* Name,
    const TArray<FItemAmount>& Cost,const TArray<FItemAmount>& Goods,float Seconds)
{
    if (!GetMutableDefault<Recipe>()->Define(FName(*(FString(TEXT("FactoryIndustry.District.Process."))+Id)),
        FText::FromString(Name),Cost,Goods,Seconds,{Machine::StaticClass()})) return false;
    Grants.Add(Recipe::StaticClass());
    return true;
}
}

bool RegisterIndustryDistrict(UModContentRegistry* Registry,FName Owner,bool bGrant)
{
    if (!Registry) return false;
    auto* Gun=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"));
    const auto Iron=Stock(TEXT("RawResources/OreIron/Desc_OreIron"));
    const auto Copper=Stock(TEXT("RawResources/OreCopper/Desc_OreCopper"));
    const auto Stone=Stock(TEXT("RawResources/Stone/Desc_Stone"));
    const auto IronIngot=Stock(TEXT("Parts/IronIngot/Desc_IronIngot"));
    const auto CopperIngot=Stock(TEXT("Parts/CopperIngot/Desc_CopperIngot"));
    const auto Plate=Stock(TEXT("Parts/IronPlate/Desc_IronPlate"));
    const auto Rod=Stock(TEXT("Parts/IronRod/Desc_IronRod"));
    const auto Wire=Stock(TEXT("Parts/Wire/Desc_Wire"));
    const auto Concrete=Stock(TEXT("Parts/Cement/Desc_Cement"));
    const auto Screw=Stock(TEXT("Parts/IronScrew/Desc_IronScrew"));
    const auto Frame=Stock(TEXT("Parts/ModularFrame/Desc_ModularFrame"));
    const auto Rotor=Stock(TEXT("Parts/Rotor/Desc_Rotor"));
    const auto Cable=Stock(TEXT("Parts/Cable/Desc_Cable"));
    if (!Gun||!Iron||!Copper||!Stone||!IronIngot||!CopperIngot||!Plate||!Rod||!Wire||!Concrete||!Screw||!Frame||!Rotor||!Cable) return false;
    TArray<TSubclassOf<UFGRecipe>> District, Wind;
    const TArray<FItemAmount> FrameCost={{Plate,12},{Rod,12},{Wire,16},{Concrete,8}};
    const bool Ready =
        AddBuilding<UIndustryDistrictBreakerDescriptor,UIndustryDistrictBreakerPlacement,AIndustryPlantBreaker>(District,TEXT("Breaker"),TEXT("Ore Crusher"),FrameCost,Gun)&&
        AddBuilding<UIndustryDistrictHearthDescriptor,UIndustryDistrictHearthPlacement,AIndustryPlantHearth>(District,TEXT("Hearth"),TEXT("Smelting Furnace"),FrameCost,Gun)&&
        AddBuilding<UIndustryDistrictRollstandDescriptor,UIndustryDistrictRollstandPlacement,AIndustryPlantRollstand>(District,TEXT("Rollstand"),TEXT("Rolling Mill"),FrameCost,Gun)&&
        AddBuilding<UIndustryDistrictToolbenchDescriptor,UIndustryDistrictToolbenchPlacement,AIndustryPlantToolbench>(District,TEXT("Toolbench"),TEXT("Machining Center"),FrameCost,Gun)&&
        AddBuilding<UIndustryDistrictFittingtableDescriptor,UIndustryDistrictFittingtablePlacement,AIndustryPlantFittingtable>(District,TEXT("Fittingtable"),TEXT("Mechanical Assembler"),FrameCost,Gun)&&
        AddBuilding<UIndustryDistrictKilnDescriptor,UIndustryDistrictKilnPlacement,AIndustryPlantKiln>(District,TEXT("Kiln"),TEXT("Rotary Kiln"),FrameCost,Gun)&&
        AddBuilding<UIndustryDistrictDPCoilWinderDescriptor,UIndustryDistrictDPCoilWinderPlacement,AIndustryPlantDPCoilWinder>(District,TEXT("DPCoilWinder"),TEXT("Coil Winder"),FrameCost,Gun)&&
        AddBuilding<UIndustryDistrictFieldPressDescriptor,UIndustryDistrictFieldPressPlacement,AIndustryPlantFieldPress>(District,TEXT("FieldPress"),TEXT("Hand-fed Workshop Press"),{{Plate,8},{Rod,8}},Gun)&&
        AddProduction<UIndustryDistrictBreakerRecipe,AIndustryPlantBreaker>(District,TEXT("CrushIron"),TEXT("Crush Iron Ore"),{{Iron,2}},{{UIndustryCrushedIron::StaticClass(),2}},4.f)&&
        AddProduction<UIndustryDistrictHearthRecipe,AIndustryPlantHearth>(District,TEXT("SmeltCopper"),TEXT("Smelt Copper Ore"),{{Copper,2}},{{CopperIngot,2}},4.f)&&
        AddProduction<UIndustryDistrictRollstandRecipe,AIndustryPlantRollstand>(District,TEXT("RollPlate"),TEXT("Roll Iron Plate"),{{IronIngot,3}},{{Plate,2}},6.f)&&
        AddProduction<UIndustryDistrictToolbenchRecipe,AIndustryPlantToolbench>(District,TEXT("CutScrew"),TEXT("Cut Screws"),{{Rod,1}},{{Screw,4}},6.f)&&
        AddProduction<UIndustryDistrictFittingtableRecipe,AIndustryPlantFittingtable>(District,TEXT("FitRotor"),TEXT("Assemble Rotor"),{{Rod,5},{Screw,25}},{{Rotor,1}},15.f)&&
        AddProduction<UIndustryDistrictKilnRecipe,AIndustryPlantKiln>(District,TEXT("FireConcrete"),TEXT("Fire Limestone"),{{Stone,3}},{{Concrete,1}},4.f)&&
        AddProduction<UIndustryDistrictDPCoilWinderRecipe,AIndustryPlantDPCoilWinder>(District,TEXT("WindCable"),TEXT("Wind Cable"),{{Wire,2}},{{Cable,1}},3.f)&&
        AddProduction<UIndustryDistrictFieldPressRecipe,AIndustryPlantFieldPress>(District,TEXT("HandPressPlate"),TEXT("Press Iron Plate by Hand"),{{IronIngot,3}},{{Plate,2}},8.f)&&
        AddBuilding<UIndustryDistrictRidgeRotorDescriptor,UIndustryDistrictRidgeRotorPlacement,AIndustryPlantRidgeRotor>(Wind,TEXT("RidgeRotor"),TEXT("Wind Turbine Mk.1"),{{Rotor,12},{Frame,8},{Cable,30}},Gun)&&
        AddBuilding<UIndustryDistrictHighMastDescriptor,UIndustryDistrictHighMastPlacement,AIndustryPlantHighMast>(Wind,TEXT("HighMast"),TEXT("Wind Turbine Mk.2"),{{Rotor,36},{Frame,40},{Cable,60}},Gun);
    if (!Ready) return false;
    auto* Processing=GetMutableDefault<UIndustryDistrictMilestone>();
    auto* Generators=GetMutableDefault<UIndustryWindMilestone>();
    if (!Processing->Bind({{Plate,50},{Rod,50},{Concrete,30}},District,Icon(TEXT("Toolbench")))||
        !Generators->Bind({{Rotor,20},{Frame,20},{Cable,40}},Wind,Icon(TEXT("RidgeRotor")))) return false;
    Processing->Describe(NSLOCTEXT("FactoryIndustry","District","Factory Processing"),
        NSLOCTEXT("FactoryIndustry","DistrictDetails","Add powered and hand-fed equipment for common stock materials."),2);
    Generators->Describe(NSLOCTEXT("FactoryIndustry","Wind","Factory Wind Power"),
        NSLOCTEXT("FactoryIndustry","WindDetails","Build two freestanding wind generators."),3);
    if (bGrant)
    {
        Registry->RegisterSchematic(Owner,UIndustryDistrictMilestone::StaticClass());
        Registry->RegisterSchematic(Owner,UIndustryWindMilestone::StaticClass());
    }
    return true;
}
