// Modular campaign catalogue. Native production targets live in CampaignRecipeTargets.inl.
#include "WorksCatalog.h"
#include "IndustryRecipeDefinitions.h"
#include "FactoryItemLibrary.h"
#include "IndustryProviderRegistry.h"
#include "Module/GameWorldModule.h"
#include "OutpostCampaignSite.h"
#include "CampaignStartup.h"
#include "IndustryProducerCompatibility.h"
#include "IndustryWorkshop.h"
#include "Registry/ModContentRegistry.h"
#include "Engine/Texture2D.h"
#include "FGGamePhase.h"
#include "FGSchematicManager.h"
#include "Engine/World.h"
#include "UObject/StrongObjectPtr.h"
UHWSectionPreparation::UHWSectionPreparation(){mDisplayName=FText::FromString(TEXT("Ore Preparation"));mMenuPriority=10;}
UHWSectionSmelting::UHWSectionSmelting(){mDisplayName=FText::FromString(TEXT("Smelting"));mMenuPriority=11;}
UHWSectionCasting::UHWSectionCasting(){mDisplayName=FText::FromString(TEXT("Converting and Casting"));mMenuPriority=12;}
UHWSectionForming::UHWSectionForming(){mDisplayName=FText::FromString(TEXT("Rolling and Forging"));mMenuPriority=13;}
UHWSectionMachineTools::UHWSectionMachineTools(){mDisplayName=FText::FromString(TEXT("Machining"));mMenuPriority=14;}
UHWSectionAssembly::UHWSectionAssembly(){mDisplayName=FText::FromString(TEXT("Assembly"));mMenuPriority=15;}
UHWSectionFieldTools::UHWSectionFieldTools(){mDisplayName=FText::FromString(TEXT("Workbenches and Field Equipment"));mMenuPriority=16;}
UHWSectionTimber::UHWSectionTimber(){mDisplayName=FText::FromString(TEXT("Timber and Fibre"));mMenuPriority=17;}
UHWSectionMinerals::UHWSectionMinerals(){mDisplayName=FText::FromString(TEXT("Minerals and Cement"));mMenuPriority=18;}
UHWSectionGlass::UHWSectionGlass(){mDisplayName=FText::FromString(TEXT("Glassmaking"));mMenuPriority=19;}
UHWSectionWater::UHWSectionWater(){mDisplayName=FText::FromString(TEXT("Water Treatment"));mMenuPriority=20;}
UHWSectionSteam::UHWSectionSteam(){mDisplayName=FText::FromString(TEXT("Steam and Gases"));mMenuPriority=21;}
UHWSectionOil::UHWSectionOil(){mDisplayName=FText::FromString(TEXT("Oil and Carbon"));mMenuPriority=22;}
UHWSectionChemical::UHWSectionChemical(){mDisplayName=FText::FromString(TEXT("Chemical Processing"));mMenuPriority=23;}
UHWSectionElectrical::UHWSectionElectrical(){mDisplayName=FText::FromString(TEXT("Electrical Components"));mMenuPriority=24;}
UHWSectionElectronics::UHWSectionElectronics(){mDisplayName=FText::FromString(TEXT("Electronics"));mMenuPriority=25;}
UHWSectionConstruction::UHWSectionConstruction(){mDisplayName=FText::FromString(TEXT("Construction and Freight"));mMenuPriority=26;}
UHWSectionAdvanced::UHWSectionAdvanced(){mDisplayName=FText::FromString(TEXT("Advanced Physics"));mMenuPriority=27;}
UHWSectionExtraction::UHWSectionExtraction(){mDisplayName=FText::FromString(TEXT("Extraction"));mMenuPriority=28;}
UHWSectionGeneration::UHWSectionGeneration(){mDisplayName=FText::FromString(TEXT("Generation"));mMenuPriority=29;}
UHWSectionWorkshop::UHWSectionWorkshop(){mDisplayName=FText::FromString(TEXT("Field Workshop"));mMenuPriority=1;}
#include "CampaignEquipment.inl"
static void HWSetupCatalogue40(UClass* BaseBandedore, UClass* BaseWater, UClass* BaseHardDrive, UClass* BaseDesc_Rotor_C, UClass* BaseDesc_CopperIngot_C, UClass* BaseDesc_CircuitBoard_C, UClass* BaseDesc_QuartzCrystal_C, UClass* BaseDesc_Cement_C, UClass* BaseDesc_Plastic_C, UClass* BaseDesc_Fabric_C, UClass* BaseDesc_CrystalOscillator_C, UClass* BaseDesc_SpaceElevatorPart_1_C)
{
 GetMutableDefault<UHWCassiterite>()->Setup(BaseBandedore,TEXT("A dense tin oxide mineral that collects in the heavy fraction of washed sand."));
}
static void HWSetupCatalogue200(UClass* BaseBandedore, UClass* BaseCopperore, UClass* BaseCoal, UClass* BaseQuartz, UClass* BaseBauxite, UClass* BaseLimestone, UClass* BaseHardDrive, UClass* BaseIronPlate, UClass* BaseWire, UClass* BaseDesc_Rotor_C, UClass* BaseDesc_PetroleumCoke_C, UClass* BaseDesc_CircuitBoard_C, UClass* BaseDesc_QuartzCrystal_C, UClass* BaseDesc_Cement_C, UClass* BaseDesc_CrystalOscillator_C, UClass* BaseDesc_Sulfur_C, UClass* BaseDesc_OreGold_C, UClass* BaseDesc_SAM_C, UClass* BaseDesc_OreUranium_C)
{
 GetMutableDefault<UHWPartSiderite>()->Setup(BaseBandedore,TEXT("P_V3_Siderite"),TEXT("Siderite"),TEXT("A dense iron carbonate. Weathered surfaces develop a rusty brown coating."));
 GetMutableDefault<UHWPartChalcopyrite>()->Setup(BaseCopperore,TEXT("P_V3_Chalcopyrite"),TEXT("Chalcopyrite"),TEXT("A brassy copper and iron sulphide with a characteristic metallic sheen."));
 GetMutableDefault<UHWPartMarl>()->Setup(BaseLimestone,TEXT("P_V3_Marl"),TEXT("Chalk"),TEXT("A soft carbonate rock composed largely of fine calcite grains."));
 GetMutableDefault<UHWPartShale>()->Setup(BaseCoal,TEXT("P_V3_Shale"),TEXT("Bituminous Coal"),TEXT("A dark sedimentary fuel with alternating dull and glossy bands."));
 GetMutableDefault<UHWPartQuartzite>()->Setup(BaseQuartz,TEXT("P_V3_Quartzite"),TEXT("Quartzite"),TEXT("A hard rock composed of tightly interlocking quartz grains."));
 GetMutableDefault<UHWPartLaterite>()->Setup(BaseBauxite,TEXT("P_V3_Laterite"),TEXT("Laterite"),TEXT("A deeply weathered, iron-stained deposit rich in aluminium minerals."));
 GetMutableDefault<UHWPartBrimstone>()->Setup(BaseDesc_Sulfur_C,TEXT("P_V3_Brimstone"),TEXT("Native Sulfur"),TEXT("Bright yellow crystals of elemental sulphur embedded in the host rock."));
 GetMutableDefault<UHWPartAuriferite>()->Setup(BaseDesc_OreGold_C,TEXT("P_V3_Auriferite"),TEXT("Calaverite"),TEXT("A gold telluride with fine inclusions of caterium in local deposits."));
 GetMutableDefault<UHWPartBreccia>()->Setup(BaseDesc_SAM_C,TEXT("P_V3_Breccia"),TEXT("Fluorite"),TEXT("Purple fluorite crystals enclosing scattered pockets of SAM."));
 GetMutableDefault<UHWPartVeinstone>()->Setup(BaseDesc_OreUranium_C,TEXT("P_V3_Veinstone"),TEXT("Uraninite"),TEXT("A dense, radioactive oxide mineral with a dark, pitch-like lustre."));
}
static void HWSetupCatalogue400()
{
 GetMutableDefault<UHWBuildBreaker>()->Setup(AHWPlantBreaker::StaticClass(),TEXT("Breaker"),TEXT("Ore Crusher"),TEXT("Crushes ore, chalk and spent refractory. A second belt carries fines or aggregate."),0,UHWSectionPreparation::StaticClass(),false);
}
static void HWSetupCatalogue440()
{
 GetMutableDefault<UHWBuildHearth>()->Setup(AHWPlantHearth::StaticClass(),TEXT("Hearth"),TEXT("Smelting Furnace"),TEXT("Smelts crushed ore and remelts scrap. Charcoal improves iron recovery, with slag discharged on a second belt. The furnace also carbonises sawn timber."),1,UHWSectionSmelting::StaticClass(),false);
 GetMutableDefault<UHWBuildRollstand>()->Setup(AHWPlantRollstand::StaticClass(),TEXT("Rollstand"),TEXT("Rolling Mill"),TEXT("Rolls billets into sheet, bar and structural sections. A second belt collects offcuts and mill scale."),2,UHWSectionForming::StaticClass(),false);
 GetMutableDefault<UHWBuildToolbench>()->Setup(AHWPlantToolbench::StaticClass(),TEXT("Toolbench"),TEXT("Machining Center"),TEXT("Cuts gears, shafts, contacts and fasteners. A separate outlet collects swarf and trimmings."),3,UHWSectionMachineTools::StaticClass(),false);
 GetMutableDefault<UHWBuildFittingtable>()->Setup(AHWPlantFittingtable::StaticClass(),TEXT("Fittingtable"),TEXT("Mechanical Assembler"),TEXT("Brings parts from four conveyors together at a single assembly fixture. Output amplification is disabled to prevent duplicate returns."),4,UHWSectionAssembly::StaticClass(),false);
 GetMutableDefault<UHWBuildShaker>()->Setup(AHWPlantShaker::StaticClass(),TEXT("Shaker"),TEXT("Ore Separator"),TEXT("Sorts ore and salvaged parts. Three discharge belts keep crushed siderite, heavy sand and aggregate separate. Output amplification is disabled to prevent duplicate returns."),5,UHWSectionPreparation::StaticClass(),false);
 GetMutableDefault<UHWBuildAlloypot>()->Setup(AHWPlantAlloypot::StaticClass(),TEXT("Alloypot"),TEXT("Alloy Furnace"),TEXT("Melts and casts alloys in a tilting ladle. Slag or spent moulding sand leaves on a separate belt."),6,UHWSectionSmelting::StaticClass(),false);
 GetMutableDefault<UHWBuildKiln>()->Setup(AHWPlantKiln::StaticClass(),TEXT("Kiln"),TEXT("Rotary Kiln"),TEXT("Calcines chalk, fires ceramics and sinters ferrite in a rotating drum. A pipe collects exhaust or condensate. Output amplification is disabled to prevent duplicate returns."),7,UHWSectionMinerals::StaticClass(),false);
 GetMutableDefault<UHWBuildGantry>()->Setup(AHWPlantGantry::StaticClass(),TEXT("Gantry"),TEXT("Assembly Gantry"),TEXT("Lifts heavy components into position to assemble compressors, traction units and cloud engines. Output amplification is disabled to prevent duplicate returns."),8,UHWSectionAssembly::StaticClass(),false);
 GetMutableDefault<UHWBuildMelttower>()->Setup(AHWPlantMelttower::StaticClass(),TEXT("Melttower"),TEXT("Induction Furnace"),TEXT("Melts iron concentrate and delivers molten iron to a continuous caster by pipe."),9,UHWSectionSmelting::StaticClass(),false);
 GetMutableDefault<UHWBuildCastingwheel>()->Setup(AHWPlantCastingwheel::StaticClass(),TEXT("Castingwheel"),TEXT("Continuous Caster"),TEXT("Cools a continuous stream of molten iron and cuts the solid metal into billets."),10,UHWSectionCasting::StaticClass(),false);
 GetMutableDefault<UHWBuildStill>()->Setup(AHWPlantStill::StaticClass(),TEXT("Still"),TEXT("Solvent Still"),TEXT("Distils prepared feedstocks into fuels and solvents and recovers residual solids. Output amplification is disabled to prevent duplicate returns."),11,UHWSectionChemical::StaticClass(),false);
 GetMutableDefault<UHWBuildMixer>()->Setup(AHWPlantMixer::StaticClass(),TEXT("Mixer"),TEXT("Industrial Mixer"),TEXT("Blends graded aggregate into backfill and mixes mineral slurries, pulp and industrial fluids. Output amplification is disabled to prevent duplicate returns."),12,UHWSectionChemical::StaticClass(),false);
 GetMutableDefault<UHWBuildCleanbench>()->Setup(AHWPlantCleanbench::StaticClass(),TEXT("Cleanbench"),TEXT("Precision Assembler"),TEXT("Holds circuit boards, connectors and optical components in alignment during assembly."),13,UHWSectionElectronics::StaticClass(),false);
 GetMutableDefault<UHWBuildWetassembly>()->Setup(AHWPlantWetassembly::StaticClass(),TEXT("Wetassembly"),TEXT("Hydraulic Press"),TEXT("Presses components together under hydraulic load. Three conveyor inputs and a pipe supply the press. Output amplification is disabled to prevent duplicate returns."),14,UHWSectionForming::StaticClass(),false);
 GetMutableDefault<UHWBuildWashdeck>()->Setup(AHWPlantWashdeck::StaticClass(),TEXT("Washdeck"),TEXT("Ore Washer"),TEXT("Washes ore, leaches ash and cleans filter cloth. A drain carries wastewater separately from recovered solids. Output amplification is disabled to prevent duplicate returns."),15,UHWSectionPreparation::StaticClass(),false);
 GetMutableDefault<UHWBuildCylindermill>()->Setup(AHWPlantCylindermill::StaticClass(),TEXT("Cylindermill"),TEXT("Paper Mill"),TEXT("Processes mineral pulp into felt and card stock using water and kiln gas."),16,UHWSectionTimber::StaticClass(),false);
 GetMutableDefault<UHWBuildRidgeRotor>()->Setup(AHWPlantRidgeRotor::StaticClass(),TEXT("RidgeRotor"),TEXT("Wind Turbine Mk.1"),TEXT("A compact wind turbine rated at 24 MW."),17,UHWSectionGeneration::StaticClass(),true);
 GetMutableDefault<UHWBuildHighMast>()->Setup(AHWPlantHighMast::StaticClass(),TEXT("HighMast"),TEXT("Wind Turbine Mk.2"),TEXT("A 150 MW wind turbine with a battery-backed governor."),18,UHWSectionGeneration::StaticClass(),true);
 GetMutableDefault<UHWBuildSettler>()->Setup(AHWPlantSettler::StaticClass(),TEXT("Settler"),TEXT("Settling Tank"),TEXT("Separates water from crude oil. Both outlets must drain before the next batch can settle."),19,UHWSectionWater::StaticClass(),false);
 GetMutableDefault<UHWBuildPreheater>()->Setup(AHWPlantPreheater::StaticClass(),TEXT("Preheater"),TEXT("Feed Heater"),TEXT("Heats oil before fractionation. Heat recovery reduces the demand for fresh water."),20,UHWSectionOil::StaticClass(),false);
}
static void HWSetupCatalogue480()
{
 GetMutableDefault<UHWBuildFractionator>()->Setup(AHWPlantFractionator::StaticClass(),TEXT("Fractionator"),TEXT("Fractionating Column"),TEXT("Separates heated oil into naphtha and heavy oil residue. Each fraction leaves through its own pipe."),21,UHWSectionOil::StaticClass(),false);
 GetMutableDefault<UHWBuildReactor>()->Setup(AHWPlantReactor::StaticClass(),TEXT("Reactor"),TEXT("Process Reactor"),TEXT("Controls the temperature of a stirred batch to produce polymers or recover process chemicals. Output amplification is disabled to prevent duplicate returns."),22,UHWSectionChemical::StaticClass(),false);
 GetMutableDefault<UHWBuildFiller>()->Setup(AHWPlantFiller::StaticClass(),TEXT("Filler"),TEXT("Filling Station"),TEXT("Fills and empties containers of liquid or gas. Empty containers leave by conveyor. Output amplification is disabled to prevent duplicate returns."),23,UHWSectionChemical::StaticClass(),false);
 GetMutableDefault<UHWBuildOilMill>()->Setup(AHWPlantOilMill::StaticClass(),TEXT("OilMill"),TEXT("Wet Machining Center"),TEXT("Machines parts under a stream of cutting fluid. Used fluid leaves through a separate outlet for recovery. Output amplification is disabled to prevent duplicate returns."),24,UHWSectionMachineTools::StaticClass(),false);
 GetMutableDefault<UHWBuildAccelerator>()->Setup(AHWPlantAccelerator::StaticClass(),TEXT("Accelerator"),TEXT("Induction Ring"),TEXT("Circulates a charge through a ring of electromagnets. Draws 500 MW while operating."),25,UHWSectionAdvanced::StaticClass(),false);
 GetMutableDefault<UHWBuildTransmuter>()->Setup(AHWPlantTransmuter::StaticClass(),TEXT("Transmuter"),TEXT("Matter Separator"),TEXT("Separates material in an alternating field. A dedicated pipe carries process fluid."),26,UHWSectionAdvanced::StaticClass(),false);
 GetMutableDefault<UHWBuildImprinter>()->Setup(AHWPlantImprinter::StaticClass(),TEXT("Imprinter"),TEXT("Quantum Imprinter"),TEXT("Aligns successive layers in a field chamber. Each active chamber draws 1 GW."),27,UHWSectionAdvanced::StaticClass(),false);
 GetMutableDefault<UHWBuildMineHead>()->Setup(AHWPlantMineHead::StaticClass(),TEXT("MineHead"),TEXT("Mine Head"),TEXT("Extracts material from a matching seam within 24 m. Output depends on node purity. Requires tools, process fluid and two clear output belts."),28,UHWSectionExtraction::StaticClass(),false);
 GetMutableDefault<UHWBuildBoiler>()->Setup(AHWPlantBoiler::StaticClass(),TEXT("Boiler"),TEXT("Water-Tube Boiler"),TEXT("Raises steam with solid, liquid or gaseous fuel. Separate pipes supply water and fuel. Ash leaves by conveyor. Output amplification is disabled to prevent duplicate returns."),29,UHWSectionSteam::StaticClass(),false);
 GetMutableDefault<UHWBuildSteamTurbine>()->Setup(AHWPlantSteamTurbine::StaticClass(),TEXT("SteamTurbine"),TEXT("Steam Turbine"),TEXT("Generates 150 MW from steam and cooling water. The condensate can be treated and returned to the boiler."),30,UHWSectionGeneration::StaticClass(),true);
 GetMutableDefault<UHWBuildRopeway>()->Setup(AHWPlantRopeway::StaticClass(),TEXT("Ropeway"),TEXT("Ropeway Terminal"),TEXT("Carries freight between powered terminals 36 to 600 m apart. Set one end to send and the other to receive. Press Ctrl+J while aiming at each terminal to link them, or Ctrl+Shift+J to disconnect."),31,UHWSectionConstruction::StaticClass(),false);
 GetMutableDefault<UHWBuildDPMechanicalAssembler>()->Setup(AHWPlantDPMechanicalAssembler::StaticClass(),TEXT("DPMechanicalAssembler"),TEXT("Assembly Line"),TEXT("Fits components into mechanical assemblies and forms flexible stock."),32,UHWSectionAssembly::StaticClass(),false);
 GetMutableDefault<UHWBuildDPBlastFurnace>()->Setup(AHWPlantDPBlastFurnace::StaticClass(),TEXT("DPBlastFurnace"),TEXT("Blast Furnace"),TEXT("Reduces crushed siderite with coke and flux. The gas main carries fuel gas away from the iron and slag outlets."),33,UHWSectionSmelting::StaticClass(),false);
 GetMutableDefault<UHWBuildDPSteelConverter>()->Setup(AHWPlantDPSteelConverter::StaticClass(),TEXT("DPSteelConverter"),TEXT("Steel Converter"),TEXT("Refines pig iron with oxygen. Lime binds impurities into the slag."),34,UHWSectionCasting::StaticClass(),false);
 GetMutableDefault<UHWBuildDPForgingHammer>()->Setup(AHWPlantDPForgingHammer::StaticClass(),TEXT("DPForgingHammer"),TEXT("Forging Hammer"),TEXT("Shapes hot billets into axles and wheel blanks under repeated blows."),35,UHWSectionForming::StaticClass(),false);
 GetMutableDefault<UHWBuildDPWheelLathe>()->Setup(AHWPlantDPWheelLathe::StaticClass(),TEXT("DPWheelLathe"),TEXT("Wheel Lathe"),TEXT("Cuts the tread and flange on a forged railway wheel."),36,UHWSectionForming::StaticClass(),false);
 GetMutableDefault<UHWBuildDPMatteSmelter>()->Setup(AHWPlantDPMatteSmelter::StaticClass(),TEXT("DPMatteSmelter"),TEXT("Matte Smelter"),TEXT("Concentrates copper into matte and collects sulfur-bearing offgas."),37,UHWSectionSmelting::StaticClass(),false);
 GetMutableDefault<UHWBuildDPCopperConverter>()->Setup(AHWPlantDPCopperConverter::StaticClass(),TEXT("DPCopperConverter"),TEXT("Copper Converter"),TEXT("Blows air through copper matte to separate iron into slag."),38,UHWSectionCasting::StaticClass(),false);
 GetMutableDefault<UHWBuildDPContinuousCaster>()->Setup(AHWPlantDPContinuousCaster::StaticClass(),TEXT("DPContinuousCaster"),TEXT("Billet Caster"),TEXT("Refines and casts copper bars into billets. Trim returns to the remelt line."),39,UHWSectionCasting::StaticClass(),false);
 GetMutableDefault<UHWBuildDPLimeSlaker>()->Setup(AHWPlantDPLimeSlaker::StaticClass(),TEXT("DPLimeSlaker"),TEXT("Lime Slaker"),TEXT("Hydrates quicklime with a measured water charge."),40,UHWSectionMinerals::StaticClass(),false);
}
static void HWSetupCatalogue520()
{
 GetMutableDefault<UHWBuildDPClinkerCooler>()->Setup(AHWPlantDPClinkerCooler::StaticClass(),TEXT("DPClinkerCooler"),TEXT("Clinker Cooler"),TEXT("Draws air through hot clinker before grinding."),41,UHWSectionMinerals::StaticClass(),false);
 GetMutableDefault<UHWBuildDPCementMill>()->Setup(AHWPlantDPCementMill::StaticClass(),TEXT("DPCementMill"),TEXT("Cement Mill"),TEXT("Grinds clinker and gypsum into cement, with an optional slag addition."),42,UHWSectionMinerals::StaticClass(),false);
 GetMutableDefault<UHWBuildDPPrecastBed>()->Setup(AHWPlantDPPrecastBed::StaticClass(),TEXT("DPPrecastBed"),TEXT("Precast Bed"),TEXT("Holds reinforcement and concrete in position while each section cures."),43,UHWSectionConstruction::StaticClass(),false);
 GetMutableDefault<UHWBuildDPSlagGranulator>()->Setup(AHWPlantDPSlagGranulator::StaticClass(),TEXT("DPSlagGranulator"),TEXT("Slag Granulator"),TEXT("Cools slag rapidly in water to produce a granular cement additive."),44,UHWSectionMinerals::StaticClass(),false);
 GetMutableDefault<UHWBuildDPTunnelKiln>()->Setup(AHWPlantDPTunnelKiln::StaticClass(),TEXT("DPTunnelKiln"),TEXT("Tunnel Kiln"),TEXT("Fires shaped clay and refractory pieces in a continuous hot zone."),45,UHWSectionMinerals::StaticClass(),false);
 GetMutableDefault<UHWBuildDPGlassFurnace>()->Setup(AHWPlantDPGlassFurnace::StaticClass(),TEXT("DPGlassFurnace"),TEXT("Glass Furnace"),TEXT("Melts silica and flux into a continuous glass stream. Broken glass can return to the charge."),46,UHWSectionGlass::StaticClass(),false);
 GetMutableDefault<UHWBuildDPFloatBath>()->Setup(AHWPlantDPFloatBath::StaticClass(),TEXT("DPFloatBath"),TEXT("Float Bath"),TEXT("Spreads molten glass into a flat ribbon on a liquid metal bath."),47,UHWSectionGlass::StaticClass(),false);
 GetMutableDefault<UHWBuildDPAnnealingLehr>()->Setup(AHWPlantDPAnnealingLehr::StaticClass(),TEXT("DPAnnealingLehr"),TEXT("Annealing Lehr"),TEXT("Cools the glass ribbon gradually to relieve stress before cutting."),48,UHWSectionGlass::StaticClass(),false);
 GetMutableDefault<UHWBuildDPFibreBushing>()->Setup(AHWPlantDPFibreBushing::StaticClass(),TEXT("DPFibreBushing"),TEXT("Fibre Bushing"),TEXT("Draws glass through fine openings into continuous strands."),49,UHWSectionGlass::StaticClass(),false);
 GetMutableDefault<UHWBuildDPTimberSplitter>()->Setup(AHWPlantDPTimberSplitter::StaticClass(),TEXT("DPTimberSplitter"),TEXT("Timber Splitter"),TEXT("Separates usable timber and plant fibre from collected vegetation. Seed stock leaves on a second belt."),50,UHWSectionTimber::StaticClass(),false);
 GetMutableDefault<UHWBuildDPPropagationNursery>()->Setup(AHWPlantDPPropagationNursery::StaticClass(),TEXT("DPPropagationNursery"),TEXT("Propagation Nursery"),TEXT("Grows timber and fibre crops with compost and water. Seed returns through a separate outlet."),51,UHWSectionTimber::StaticClass(),false);
 GetMutableDefault<UHWBuildDPPaperMill>()->Setup(AHWPlantDPPaperMill::StaticClass(),TEXT("DPPaperMill"),TEXT("Sheet Former"),TEXT("Forms pulp into sheet stock and applies insulating or mineral coatings."),52,UHWSectionTimber::StaticClass(),false);
 GetMutableDefault<UHWBuildDPFilterPress>()->Setup(AHWPlantDPFilterPress::StaticClass(),TEXT("DPFilterPress"),TEXT("Filter Press"),TEXT("Forces liquid through cloth and retains suspended solids in a compact cake."),53,UHWSectionWater::StaticClass(),false);
 GetMutableDefault<UHWBuildDPSettlingTank>()->Setup(AHWPlantDPSettlingTank::StaticClass(),TEXT("DPSettlingTank"),TEXT("Clarifier"),TEXT("Separates suspended solids and immiscible liquids into individual streams."),54,UHWSectionWater::StaticClass(),false);
 GetMutableDefault<UHWBuildDPCokeOvenBattery>()->Setup(AHWPlantDPCokeOvenBattery::StaticClass(),TEXT("DPCokeOvenBattery"),TEXT("Coke Oven Battery"),TEXT("Heats coal in sealed chambers. Gas, tar and fine coke leave separately."),55,UHWSectionOil::StaticClass(),false);
 GetMutableDefault<UHWBuildDPGasScrubber>()->Setup(AHWPlantDPGasScrubber::StaticClass(),TEXT("DPGasScrubber"),TEXT("Gas Scrubber"),TEXT("Removes tar from fuel gas or captures sulfur compounds in a lime slurry."),56,UHWSectionSteam::StaticClass(),false);
 GetMutableDefault<UHWBuildDPTarStill>()->Setup(AHWPlantDPTarStill::StaticClass(),TEXT("DPTarStill"),TEXT("Tar Still"),TEXT("Separates coal tar into pitch, oils and chemical feedstocks."),57,UHWSectionOil::StaticClass(),false);
 GetMutableDefault<UHWBuildDPRecoveryBoiler>()->Setup(AHWPlantDPRecoveryBoiler::StaticClass(),TEXT("DPRecoveryBoiler"),TEXT("Recovery Boiler"),TEXT("Recovers heat from byproducts and pulping chemicals from black liquor."),58,UHWSectionSteam::StaticClass(),false);
 GetMutableDefault<UHWBuildDPProcessReactor>()->Setup(AHWPlantDPProcessReactor::StaticClass(),TEXT("DPProcessReactor"),TEXT("Reaction Train"),TEXT("Controls temperature and mixing across several sealed reaction stages."),59,UHWSectionChemical::StaticClass(),false);
 GetMutableDefault<UHWBuildDPAcidPlant>()->Setup(AHWPlantDPAcidPlant::StaticClass(),TEXT("DPAcidPlant"),TEXT("Acid Plant"),TEXT("Converts sulfur-bearing offgas into a liquid acid stream."),60,UHWSectionChemical::StaticClass(),false);
}
static void HWSetupCatalogue560()
{
 GetMutableDefault<UHWBuildDPSolventStill>()->Setup(AHWPlantDPSolventStill::StaticClass(),TEXT("DPSolventStill"),TEXT("Extraction Still"),TEXT("Separates volatile solvents from resins and used process liquids."),61,UHWSectionChemical::StaticClass(),false);
 GetMutableDefault<UHWBuildDPFibreGrader>()->Setup(AHWPlantDPFibreGrader::StaticClass(),TEXT("DPFibreGrader"),TEXT("Fibre Grader"),TEXT("Sorts plant fibre by length for paper, rope and filtration products."),62,UHWSectionTimber::StaticClass(),false);
 GetMutableDefault<UHWBuildDPPulpDigester>()->Setup(AHWPlantDPPulpDigester::StaticClass(),TEXT("DPPulpDigester"),TEXT("Pulp Digester"),TEXT("Separates wood fibres from the compounds that bind them together."),63,UHWSectionTimber::StaticClass(),false);
 GetMutableDefault<UHWBuildDPFeedHeater>()->Setup(AHWPlantDPFeedHeater::StaticClass(),TEXT("DPFeedHeater"),TEXT("Feedwater Evaporator"),TEXT("Uses steam to concentrate feedwater and dry saturated cartridges."),64,UHWSectionWater::StaticClass(),false);
 GetMutableDefault<UHWBuildDPFractionatingColumn>()->Setup(AHWPlantDPFractionatingColumn::StaticClass(),TEXT("DPFractionatingColumn"),TEXT("Vacuum Column"),TEXT("Splits washed refinery residue into four fractions under reduced pressure."),65,UHWSectionOil::StaticClass(),false);
 GetMutableDefault<UHWBuildDPRubberCalender>()->Setup(AHWPlantDPRubberCalender::StaticClass(),TEXT("DPRubberCalender"),TEXT("Rubber Calender"),TEXT("Works rubber into sheet stock and reincorporates clean trimmings."),66,UHWSectionOil::StaticClass(),false);
 GetMutableDefault<UHWBuildDPCoilWinder>()->Setup(AHWPlantDPCoilWinder::StaticClass(),TEXT("DPCoilWinder"),TEXT("Coil Winder"),TEXT("Draws and winds conductors for coils and foil capacitors."),67,UHWSectionElectrical::StaticClass(),false);
 GetMutableDefault<UHWBuildDPPrecisionAssembler>()->Setup(AHWPlantDPPrecisionAssembler::StaticClass(),TEXT("DPPrecisionAssembler"),TEXT("Electronics Line"),TEXT("Fits delicate electrical and mechanical components into instruments and controls."),68,UHWSectionElectronics::StaticClass(),false);
 GetMutableDefault<UHWBuildDPCalibrationBench>()->Setup(AHWPlantDPCalibrationBench::StaticClass(),TEXT("DPCalibrationBench"),TEXT("Calibration Bench"),TEXT("Sets the operating range of process instruments and protective trips."),69,UHWSectionFieldTools::StaticClass(),false);
 GetMutableDefault<UHWBuildDPEtchingLine>()->Setup(AHWPlantDPEtchingLine::StaticClass(),TEXT("DPEtchingLine"),TEXT("Etching Line"),TEXT("Removes unmasked copper from circuit panels and collects the spent solution."),70,UHWSectionElectronics::StaticClass(),false);
 GetMutableDefault<UHWBuildDPElectrolyticRecoveryCell>()->Setup(AHWPlantDPElectrolyticRecoveryCell::StaticClass(),TEXT("DPElectrolyticRecoveryCell"),TEXT("Electrolytic Recovery Cell"),TEXT("Recovers dissolved copper from used etchant."),71,UHWSectionElectronics::StaticClass(),false);
 GetMutableDefault<UHWBuildDPAirCompressor>()->Setup(AHWPlantDPAirCompressor::StaticClass(),TEXT("DPAirCompressor"),TEXT("Air Compressor"),TEXT("Compresses filtered ambient air and dries it for pneumatic controls."),72,UHWSectionSteam::StaticClass(),false);
 GetMutableDefault<UHWBuildDPAirCondenser>()->Setup(AHWPlantDPAirCondenser::StaticClass(),TEXT("DPAirCondenser"),TEXT("Air Condenser"),TEXT("Condenses low-pressure steam using ambient air."),73,UHWSectionWater::StaticClass(),false);
 GetMutableDefault<UHWBuildDPSurfaceCondenser>()->Setup(AHWPlantDPSurfaceCondenser::StaticClass(),TEXT("DPSurfaceCondenser"),TEXT("Surface Condenser"),TEXT("Transfers heat between separate steam and cooling-water circuits."),74,UHWSectionWater::StaticClass(),false);
 GetMutableDefault<UHWBuildDPCoolingTower>()->Setup(AHWPlantDPCoolingTower::StaticClass(),TEXT("DPCoolingTower"),TEXT("Cooling Tower"),TEXT("Rejects heat to the atmosphere and bleeds off concentrated salts."),75,UHWSectionWater::StaticClass(),false);
 GetMutableDefault<UHWBuildDPPressureSwingSeparator>()->Setup(AHWPlantDPPressureSwingSeparator::StaticClass(),TEXT("DPPressureSwingSeparator"),TEXT("Pressure Swing Separator"),TEXT("Separates compressed air into oxygen-rich and nitrogen-rich streams."),76,UHWSectionSteam::StaticClass(),false);
 GetMutableDefault<UHWBuildDPWorkshopBench>()->Setup(AHWPlantDPWorkshopBench::StaticClass(),TEXT("DPWorkshopBench"),TEXT("Workshop Bench"),TEXT("Makes small batches of wire and round bar, assembles survey instruments and packs filters and seed stock."),77,UHWSectionFieldTools::StaticClass(),false);
 GetMutableDefault<UHWBuildDPTransportWorkshop>()->Setup(AHWPlantDPTransportWorkshop::StaticClass(),TEXT("DPTransportWorkshop"),TEXT("Transport Workshop"),TEXT("Assembles road vehicles and trailers for freight orders."),78,UHWSectionConstruction::StaticClass(),false);
 GetMutableDefault<UHWBuildDPRailServiceDepot>()->Setup(AHWPlantDPRailServiceDepot::StaticClass(),TEXT("DPRailServiceDepot"),TEXT("Rail Service Depot"),TEXT("Fits running gear to freight bodies and assembles track sections."),79,UHWSectionConstruction::StaticClass(),false);
 GetMutableDefault<UHWBuildFieldCrusher>()->Setup(AHWPlantFieldCrusher::StaticClass(),TEXT("FieldCrusher"),TEXT("Sample Crusher"),TEXT("Hand-fed. Eight portable drives are shared across the world. Each stand holds one until dismantled. F6 opens the drive panel. No belts or grid connection."),80,UHWSectionWorkshop::StaticClass(),false);
}
static void HWSetupCatalogue600()
{
 GetMutableDefault<UHWBuildFieldFurnace>()->Setup(AHWPlantFieldFurnace::StaticClass(),TEXT("FieldFurnace"),TEXT("Crucible Furnace"),TEXT("Hand-fed. Eight portable drives are shared across the world. Each stand holds one until dismantled. F6 opens the drive panel. No belts or grid connection."),81,UHWSectionWorkshop::StaticClass(),false);
 GetMutableDefault<UHWBuildFieldPress>()->Setup(AHWPlantFieldPress::StaticClass(),TEXT("FieldPress"),TEXT("Workshop Press"),TEXT("Hand-fed. Eight portable drives are shared across the world. Each stand holds one until dismantled. F6 opens the drive panel. No belts or grid connection."),82,UHWSectionWorkshop::StaticClass(),false);
}
static void HWSetupCatalogue1440(UClass* BaseHub3, UClass* BaseHub4, UClass* BaseHub5, UClass* BaseHub6, UClass* BaseHub7, UClass* BaseHub8, UClass* BaseHub9, UClass* BaseHub10)
{
 GetMutableDefault<UHWHub0>()->Setup(TEXT("Landing kit"),TEXT("Place the Outpost on clear ground with the Build Gun under Production, Field Workshop."),1,TEXT("P_V3_Siderite"),{},{},{},0);
 GetMutableDefault<UHWHub1>()->Setup(TEXT("Outpost 3 / Mechanical handling"),TEXT("Build the Ore Separator and make a Cable Drum. Unlock Strip punching to make support frames. Heavy sand separation recovers grit and black sand."),1,TEXT("P_V3_Gear"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),40), FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPMaterial_CuRod::StaticClass(),20)},{},{UHWMakeTrestle::StaticClass(), UHWMakeDrum::StaticClass(), UHWMakePierce::StaticClass(), UHWMakeUpset::StaticClass(), UHWMakeBlankRod::StaticClass(), UHWMakeStackedPlate::StaticClass(), UHWMakeIdlerTrain::StaticClass(), UHWMakeTapCabinet::StaticClass(), UHWMakeWindSand::StaticClass(), UHWMakeKilnFlux::StaticClass(), UHWMakeStarterScreen::StaticClass(), UHWMakeDryMix::StaticClass(), UHWMakeGritMix::StaticClass(), UHWMakeTinStarter::StaticClass(), UHWMakeTinBatch::StaticClass(), UHWMakeTinnedWire::StaticClass(), UHWPlaceShaker::StaticClass()},1);
 GetMutableDefault<UHWHub2>()->Setup(TEXT("Outpost 4 / Structural deck"),TEXT("Roll channels and crush chalk for the concrete crew. Use Tubular stock and Wire cloth for pump components. Combine Wire cloth with Cable termination to unlock Harness loom."),1,TEXT("P_V3_Channel"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),30), FItemAmount(UFPMaterial_Channel::StaticClass(),20), FItemAmount(UFPProduct_Cement::StaticClass(),60)},{},{UHWMakeTube::StaticClass(), UHWMakeCasing::StaticClass(), UHWMakeSpring::StaticClass(), UHWMakeGauze::StaticClass(), UHWMakeCheckvalve::StaticClass(), UHWMakeLiftpump::StaticClass(), UHWMakeCablehoist::StaticClass(), UHWMakeShim::StaticClass(), UHWMakeCableEnds::StaticClass(), UHWMakeTieLoom::StaticClass(), UHWMakeFieldGauze::StaticClass()},2);
 GetMutableDefault<UHWHub3>()->Setup(TEXT("Outpost 4 / Assembly line"),TEXT("Fit the first pump and commission the mechanical shop. Interchangeable fittings adds alternative production routes."),2,TEXT("P_V3_Jig"),{FItemAmount(UFPMaterial_Trestle::StaticClass(),6), FItemAmount(UFPMaterial_Casing::StaticClass(),6), FItemAmount(UFPMaterial_Flywheel::StaticClass(),8), FItemAmount(UFPMaterial_Loom::StaticClass(),4)},{},{UHWMakeSumppack::StaticClass(), UHWMakeBeltBush::StaticClass(), UHWMakeSpunSpring::StaticClass(), UHWMakeStampedCase::StaticClass(), UHWMakeCartridge::StaticClass(), UHWMakeIndexJig::StaticClass()},3);
 GetMutableDefault<UHWHub4>()->Setup(TEXT("Outpost 5 / Ironworks"),TEXT("Use Gravity concentration and Bearing bronze for bearings. Switch contacts supplies the next rolling upgrade."),3,TEXT("P_V3_Liner"),{FItemAmount(UFPProduct_ModularFrame::StaticClass(),20), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),80), FItemAmount(UFPProduct_Rotor::StaticClass(),20), FItemAmount(UFPMaterial_Jig::StaticClass(),3)},{},{UHWMakeLeantin::StaticClass(), UHWMakeGravitysplit::StaticClass(), UHWMakeRecoveredtin::StaticClass(), UHWMakeRichironsmelt::StaticClass(), UHWMakeBronze::StaticClass(), UHWMakeBearingset::StaticClass(), UHWMakeCoil::StaticClass(), UHWMakeRibbon::StaticClass(), UHWMakeContact::StaticClass(), UHWMakeSwitchblock::StaticClass(), UHWMakeEscapement::StaticClass(), UHWMakeFieldsurvey::StaticClass(), UHWMakeDecodesurvey::StaticClass(), UHWMakeCassiteritereduction::StaticClass(), UHWMakeCableReel::StaticClass(), UHWMakeGauzeSieve::StaticClass(), UHWMakeTinSolder::StaticClass(), UHWMakeCastPin::StaticClass(), UHWMakeHotRoll::StaticClass(), UHWMakeSkelp::StaticClass(), UHWMakeRemelt::StaticClass(), UHWMakeOxideCement::StaticClass(), UHWMakeFerriteBake::StaticClass(), UHWMakeDirectFerrite::StaticClass(), UHWMakeMagnetise::StaticClass(), UHWMakeScrapLath::StaticClass(), UHWMakeRoughShaft::StaticClass(), UHWMakeHone::StaticClass(), UHWMakeBakeCoke::StaticClass(), UHWMakeFiredConcrete::StaticClass(), UHWMakeFormCore::StaticClass(), UHWMakeTruss::StaticClass(), UHWMakePanTin::StaticClass(), UHWMakeRoastMatte::StaticClass(), UHWMakeCleanCopper::StaticClass(), UHWMakeFireLiner::StaticClass(), UHWMakeBackplaneFrame::StaticClass(), UHWMakeCopperTubeDraw::StaticClass(), UHWMakeWeaveCopper::StaticClass(), UHWMakeSolderCast::StaticClass(), UHWMakeStampContacts::StaticClass(), UHWMakeReturnTrim::StaticClass(), UHWMakeScrapSolder::StaticClass(), UHWMakeSolderLeads::StaticClass(), UHWMakeShieldLoom::StaticClass(), UHWMakeScreenIron::StaticClass(), UHWPlaceWashdeck::StaticClass()},4);
 GetMutableDefault<UHWHub5>()->Setup(TEXT("Outpost 6 / Heavy rolling"),TEXT("Smelt tin from sand and alloy it with copper. Machine the races before assembling the bearings."),4,TEXT("P_V3_Bearingset"),{FItemAmount(UFPProduct_SteelPipe::StaticClass(),60), FItemAmount(UFPMaterial_Bearingset::StaticClass(),12), FItemAmount(UFPProduct_ModularFrame::StaticClass(),30), FItemAmount(UFPMaterial_Contact::StaticClass(),24), FItemAmount(UFPMaterial_Loom::StaticClass(),4)},{},{UHWMakeFieldcage::StaticClass(), UHWMakeGovernor::StaticClass(), UHWMakePoweredwinch::StaticClass(), UHWMakeCopperSeal::StaticClass(), UHWMakeOakum::StaticClass(), UHWMakePowderBearing::StaticClass(), UHWMakeToolGrind::StaticClass(), UHWMakeMountBroach::StaticClass(), UHWMakeDrawShaft::StaticClass(), UHWMakeWetGrind::StaticClass(), UHWMakeReface::StaticClass(), UHWMakeBearingBlend::StaticClass(), UHWMakeAlloyBearing::StaticClass(), UHWMakeCastRace::StaticClass(), UHWMakeJournal::StaticClass(), UHWMakeWheelForge::StaticClass(), UHWMakeWindRotor::StaticClass(), UHWMakeMagneticMotor::StaticClass(), UHWPlaceRidgeRotor::StaticClass()},5);
 GetMutableDefault<UHWHub6>()->Setup(TEXT("Outpost 7 / Chemical works"),TEXT("Settle the crude, recover heat and feed the column. Reserve space for both fractions."),5,TEXT("P_V3_Manifold"),{FItemAmount(UFPProduct_Motor::StaticClass(),30), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),50), FItemAmount(UFPMaterial_Sumppack::StaticClass(),8), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),10), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),32), FItemAmount(UFPMaterial_LeafChain::StaticClass(),16), FItemAmount(UFPMaterial_Liner::StaticClass(),6)},{},{UHWMakeClinker::StaticClass(), UHWMakeGastopup::StaticClass(), UHWMakeInsulator::StaticClass(), UHWMakeMotor::StaticClass(), UHWMakeValvechest::StaticClass(), UHWMakeManifold::StaticClass(), UHWMakeTripplate::StaticClass(), UHWMakeCarbonatedConcrete::StaticClass(), UHWMakeCokeClinker::StaticClass(), UHWMakeSaltRoast::StaticClass(), UHWMakePermeable::StaticClass(), UHWMakeSintered::StaticClass(), UHWMakeBraid::StaticClass(), UHWMakeMaintenance::StaticClass(), UHWMakeGasketTank::StaticClass(), UHWMakeClayForm::StaticClass(), UHWMakePorcelainLiner::StaticClass(), UHWMakeMachineOil::StaticClass(), UHWMakeCutBearing::StaticClass(), UHWMakeCutGear::StaticClass(), UHWMakeCutAxle::StaticClass(), UHWMakeSettle::StaticClass(), UHWMakeBrakeFuel::StaticClass(), UHWMakeExtrude::StaticClass(), UHWMakeTarRecovery::StaticClass(), UHWMakeSoftPitch::StaticClass(), UHWMakePetroleumPitch::StaticClass(), UHWMakeLampblack::StaticClass(), UHWMakePressFines::StaticClass(), UHWMakeWashFines::StaticClass(), UHWMakePressCarbon::StaticClass(), UHWMakeGraphitise::StaticClass(), UHWMakeBrushPair::StaticClass(), UHWMakeLiningBrick::StaticClass(), UHWMakeSteamCarbon::StaticClass(), UHWMakeCarbonPolish::StaticClass(), UHWMakeCleanTar::StaticClass(), UHWMakeSteamStrip::StaticClass(), UHWMakeBreakCarbon::StaticClass(), UHWMakeBrineLeach::StaticClass(), UHWMakeLimeBurn::StaticClass(), UHWMakeChlorAlkali::StaticClass(), UHWMakeSetRetarder::StaticClass(), UHWMakeBleachScrub::StaticClass(), UHWMakeAlkaliConcrete::StaticClass(), UHWMakeLaminatePress::StaticClass(), UHWMakeFreshBath::StaticClass(), UHWMakePanelEtching::StaticClass(), UHWMakeStripCopper::StaticClass(), UHWMakeCopperPress::StaticClass(), UHWMakeFeedWater::StaticClass(), UHWMakeFeedHeat::StaticClass(), UHWMakeCutCrude::StaticClass(), UHWMakeBeads::StaticClass(), UHWMakeLatex::StaticClass(), UHWMakeQuartzSaw::StaticClass(), UHWMakeCopperLap::StaticClass(), UHWMakeMineQuartz::StaticClass(), UHWMakePetcokeSteam::StaticClass(), UHWMakeLiftQuartzLoad::StaticClass(), UHWMakeLiftQuartzReturn::StaticClass(), UHWPlaceStill::StaticClass(), UHWPlaceCleanbench::StaticClass(), UHWPlaceSettler::StaticClass(), UHWPlacePreheater::StaticClass(), UHWPlaceFractionator::StaticClass(), UHWPlaceReactor::StaticClass(), UHWPlaceOilMill::StaticClass()},6);
 GetMutableDefault<UHWHub7>()->Setup(TEXT("Outpost 8 / Heavy industry"),TEXT("Interlock the gantry drives and plumb the manifold before lifting heavy frames."),6,TEXT("P_V3_Rack"),{FItemAmount(UFPProduct_ModularFrame::StaticClass(),60), FItemAmount(UFPProduct_Motor::StaticClass(),30), FItemAmount(UFPProduct_CircuitBoard::StaticClass(),24), FItemAmount(UFPMaterial_Manifold::StaticClass(),10), FItemAmount(UFPMaterial_Rack::StaticClass(),4)},{},{UHWMakePressurebed::StaticClass(), UHWMakeTriprelay::StaticClass(), UHWMakeCompressor::StaticClass(), UHWMakeMineralpulp::StaticClass(), UHWMakeCardstock::StaticClass(), UHWMakeFelt::StaticClass(), UHWMakeSurveyroll::StaticClass(), UHWMakeSteel::StaticClass(), UHWMakeWafer::StaticClass(), UHWMakePublishatlas::StaticClass(), UHWMakePaperCircuitBoard::StaticClass(), UHWMakeImpregnatedFelt::StaticClass(), UHWMakePleatedFilter::StaticClass(), UHWMakeInsulatedStator::StaticClass(), UHWMakeWeldedHeavyFrame::StaticClass(), UHWMakeFibreBraid::StaticClass(), UHWMakePaperSpacer::StaticClass(), UHWMakeShredRag::StaticClass(), UHWMakeBypassPulp::StaticClass(), UHWMakeEncasedPressure::StaticClass(), UHWMakeDegrease::StaticClass(), UHWMakeInverterModule::StaticClass(), UHWMakeCompactInverter::StaticClass(), UHWMakeLapPad::StaticClass(), UHWMakePackCatalyst::StaticClass(), UHWMakeCrackResidue::StaticClass(), UHWMakeWashCatalyst::StaticClass(), UHWMakeTyreRubber::StaticClass(), UHWMakeCarbonCanister::StaticClass(), UHWMakeCopperInk::StaticClass(), UHWMakeBathReturn::StaticClass(), UHWMakeFilmCoat::StaticClass(), UHWMakeFilmEtching::StaticClass(), UHWMakeSolventCut::StaticClass(), UHWMakeFilterPaper::StaticClass(), UHWMakeCarbonFilter::StaticClass(), UHWMakeWaferPolish::StaticClass(), UHWMakeSolventReclaim::StaticClass(), UHWMakeSolventKiln::StaticClass(), UHWMakeBleachedStock::StaticClass(), UHWMakeRaffinate::StaticClass(), UHWMakeSolderBoard::StaticClass(), UHWMakeClothCartridge::StaticClass(), UHWMakeGritBond::StaticClass(), UHWPlaceCylindermill::StaticClass()},7);
 GetMutableDefault<UHWHub8>()->Setup(TEXT("Outpost 9 / Alloy casting"),TEXT("Screen laterite into bauxite and grit. Route the grit back to the kiln and wash the bauxite separately."),7,TEXT("P_V3_Laterite"),{FItemAmount(UFPProduct_Computer::StaticClass(),30), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),40), FItemAmount(UFPMaterial_Tractionunit::StaticClass(),10), FItemAmount(UFPMaterial_Pressurebed::StaticClass(),40), FItemAmount(UFPMaterial_DrivePack::StaticClass(),8)},{},{UHWMakeLiquidiron::StaticClass(), UHWMakeContinuousiron::StaticClass(), UHWMakeOilsplit::StaticClass(), UHWMakeCoolant::StaticClass(), UHWMakeSeal::StaticClass(), UHWMakeSightglass::StaticClass(), UHWMakeSightpack::StaticClass(), UHWMakeJacket::StaticClass(), UHWMakeHeatstack::StaticClass(), UHWMakeLightOilCoking::StaticClass(), UHWMakeBlendedFuel::StaticClass(), UHWMakeResinExtraction::StaticClass(), UHWMakeRubberCompounding::StaticClass(), UHWMakeRegulatedCrystal::StaticClass(), UHWMakeSaltAcid::StaticClass(), UHWMakeAnodeStack::StaticClass(), UHWMakeSinterRing::StaticClass(), UHWMakeDepositGlass::StaticClass(), UHWMakeGlassCast::StaticClass(), UHWMakeGlassPreform::StaticClass(), UHWMakeCutLens::StaticClass(), UHWMakeLapLens::StaticClass(), UHWMakeUsedPad::StaticClass(), UHWMakeSplitPad::StaticClass(), UHWMakeOpticalGauge::StaticClass(), UHWMakeBauxiteBrick::StaticClass(), UHWMakeGraphiteLining::StaticClass(), UHWMakeCrackTar::StaticClass(), UHWMakeStripCatalyst::StaticClass(), UHWMakeCreosoteResin::StaticClass(), UHWMakeSolventStill::StaticClass(), UHWMakeOilSolvent::StaticClass(), UHWMakeBayerCharge::StaticClass(), UHWMakeBayerReturn::StaticClass(), UHWMakeBayerCement::StaticClass(), UHWMakeDesilicate::StaticClass(), UHWMakeMineBauxite::StaticClass(), UHWMakeLiftBauxiteLoad::StaticClass(), UHWMakeLiftBauxiteReturn::StaticClass(), UHWMakeCoiledJacket::StaticClass(), UHWMakeBauxiteScreen::StaticClass(), UHWPlaceMelttower::StaticClass(), UHWPlaceCastingwheel::StaticClass(), UHWPlaceAccelerator::StaticClass()},8);
 GetMutableDefault<UHWHub9>()->Setup(TEXT("Outpost 9 / Precision works"),TEXT("Fit a cooling jacket around the hot end. Keep the return circuit clear."),8,TEXT("P_V3_Jacket"),{FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),32), FItemAmount(UFPProduct_AluminumCasing::StaticClass(),150), FItemAmount(UFPMaterial_Jacket::StaticClass(),12), FItemAmount(UFPMaterial_Heatstack::StaticClass(),12)},{},{UHWMakeColdhead::StaticClass(), UHWMakeLinecondenser::StaticClass(), UHWMakeSwitchLimiter::StaticClass(), UHWMakeRelayConnector::StaticClass(), UHWMakeSurveyRadio::StaticClass(), UHWMakeOpticalComputer::StaticClass(), UHWMakeBrazedHeatSink::StaticClass(), UHWMakeJacketCooling::StaticClass(), UHWMakeNitrogenColdHead::StaticClass(), UHWMakeWetBattery::StaticClass(), UHWMakeRelayRack::StaticClass(), UHWMakeBauxiteScrub::StaticClass(), UHWMakeSulfurScrub::StaticClass(), UHWMakeSpentWash::StaticClass(), UHWMakeFlexConnector::StaticClass(), UHWMakePhotoLimiter::StaticClass(), UHWMakeFormJacket::StaticClass(), UHWPlaceHighMast::StaticClass()},9);
 GetMutableDefault<UHWHub10>()->Setup(TEXT("Outpost 11 / Matter processing"),TEXT("Align the optics and supply the final process cells with power and cooling."),9,TEXT("P_V3_Mirror"),{FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),32), FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),75), FItemAmount(UFPMaterial_Linecondenser::StaticClass(),12), FItemAmount(UFPMaterial_Mirror::StaticClass(),12)},{},{UHWMakeAlumina::StaticClass(), UHWMakeAluminium::StaticClass(), UHWMakeSlewring::StaticClass(), UHWMakePotting::StaticClass(), UHWMakeServoboard::StaticClass(), UHWMakePrism::StaticClass(), UHWMakeServodrive::StaticClass(), UHWMakeSlewframe::StaticClass(), UHWMakeTrimvane::StaticClass(), UHWMakeSkyrudder::StaticClass(), UHWMakeCloudlouvre::StaticClass(), UHWMakeSilicaRecovery::StaticClass(), UHWMakeCalcinedAluminum::StaticClass(), UHWMakeCooledBattery::StaticClass(), UHWMakeRingFrame::StaticClass(), UHWMakeThermalFiller::StaticClass(), UHWPlaceTransmuter::StaticClass(), UHWPlaceImprinter::StaticClass()},10);
 GetMutableDefault<UHWStudy01>()->Setup(TEXT("Machine Diagnostics"),TEXT("Project research. Inspect a production machine at close range with F7 to reveal its active recipe and dial setting."),0,TEXT("P_V3_Gear"),{FItemAmount(UFPMaterial_Gear::StaticClass(),12), FItemAmount(UFPMaterial_Spring::StaticClass(),6), FItemAmount(UFPMaterial_Lead::StaticClass(),4)},{BaseHub3},{},11);
 GetMutableDefault<UHWStudy02>()->Setup(TEXT("Production Monitor"),TEXT("Project research. The inspector measures the share of recent time a machine spent producing."),0,TEXT("P_V3_Governor"),{FItemAmount(UFPMaterial_Governor::StaticClass(),6), FItemAmount(UFPMaterial_Switchblock::StaticClass(),6), FItemAmount(UFPMaterial_Loom::StaticClass(),2)},{BaseHub5, UHWStudy01::StaticClass()},{},12);
 GetMutableDefault<UHWStudy03>()->Setup(TEXT("Inventory Monitor"),TEXT("Show inlet and outlet stock on the inspector, including fluid quantities. Also requires Switchgear."),0,TEXT("P_V3_Triprelay"),{FItemAmount(UFPMaterial_Triprelay::StaticClass(),4), FItemAmount(UFPMaterial_Insulator::StaticClass(),8)},{BaseHub7, UHWStudy02::StaticClass(), UHWSwitchgear::StaticClass()},{},13);
 GetMutableDefault<UHWStudy04>()->Setup(TEXT("Altimeter"),TEXT("Project research. The inspector now gives your elevation and the vertical difference to the target."),0,TEXT("P_V3_Sumppack"),{FItemAmount(UFPMaterial_Sumppack::StaticClass(),4), FItemAmount(UFPMaterial_Tube::StaticClass(),12)},{BaseHub3},{},14);
 GetMutableDefault<UHWStudy05>()->Setup(TEXT("Mineral Recovery"),TEXT("Quicklime binds carbon dioxide from kiln exhaust into a fine mineral filler."),0,TEXT("P_V3_Manifold"),{FItemAmount(UFPMaterial_Manifold::StaticClass(),6), FItemAmount(UFPMaterial_Pressurebed::StaticClass(),4)},{BaseHub7, UHWExchange::StaticClass()},{UHWMakeFillerrecovery::StaticClass(), UHWMakeFilledpressurebed::StaticClass(), UHWMakeFilledCanister::StaticClass()},15);
 GetMutableDefault<UHWStudy06>()->Setup(TEXT("Atmospheric Condensation"),TEXT("A chilled intake condenses atmospheric moisture. Filter media and coolant keep the intake working. Also requires Cold Traps."),0,TEXT("P_V3_Coldhead"),{FItemAmount(UFPMaterial_Coldhead::StaticClass(),3), FItemAmount(UFPMaterial_Sightglass::StaticClass(),12)},{BaseHub9, UHWStudy05::StaticClass(), UHWTrap::StaticClass()},{UHWMakeMistcollection::StaticClass()},16);
 GetMutableDefault<UHWStudy07>()->Setup(TEXT("Palletized Freight"),TEXT("Pack idlers, junction boxes or girders for delivery. Unload them on an Ore Separator. Route its second outlet back to the loading site. Hoists can travel in their own crates."),0,TEXT("P_V3_Poweredwinch"),{FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),4), FItemAmount(UFPMaterial_Trestle::StaticClass(),12)},{BaseHub5, UHWChain::StaticClass()},{UHWMakePackHoistcrate::StaticClass(), UHWMakeOpenHoistcrate::StaticClass(), UHWMakeCratedWinches::StaticClass(), UHWMakeSkid::StaticClass(), UHWMakePackBeltLoad::StaticClass(), UHWMakeEmptyBeltLoad::StaticClass(), UHWMakePackGridLoad::StaticClass(), UHWMakeEmptyGridLoad::StaticClass(), UHWMakePackTrussLoad::StaticClass(), UHWMakeEmptyTrussLoad::StaticClass(), UHWMakeLiftIdlersLoad::StaticClass(), UHWMakeLiftIdlersReturn::StaticClass(), UHWMakeLiftElectricalLoad::StaticClass(), UHWMakeLiftElectricalReturn::StaticClass(), UHWMakeLiftGirdersLoad::StaticClass(), UHWMakeLiftGirdersReturn::StaticClass()},17);
 GetMutableDefault<UHWStudy08>()->Setup(TEXT("Prefabricated Shipments"),TEXT("An Assembly Gantry can make and load idlers, junction boxes or lattice girders in a single pass. One Ore Separator keeps up. Return empty pallets on its second belt. Compressors travel four to a skid. Also requires Variable Speed Drives."),0,TEXT("P_V3_Tractionunit"),{FItemAmount(UFPMaterial_Tractionunit::StaticClass(),6), FItemAmount(UFPMaterial_Tripplate::StaticClass(),10)},{BaseHub7, UHWStudy07::StaticClass(), UHWTraction::StaticClass()},{UHWMakePackCompressorskid::StaticClass(), UHWMakeOpenCompressorskid::StaticClass(), UHWMakeSkidTraction::StaticClass(), UHWMakeYardIdlers::StaticClass(), UHWMakeYardTerminals::StaticClass(), UHWMakeYardGirders::StaticClass()},18);
 GetMutableDefault<UHWStudy09>()->Setup(TEXT("Downtime Monitor"),TEXT("The inspector records the longest interruption while you watch a machine. Also requires Inventory Monitor."),0,TEXT("P_V3_Skyrudder"),{FItemAmount(UFPMaterial_Skyrudder::StaticClass(),2), FItemAmount(UFPMaterial_Servoboard::StaticClass(),6)},{BaseHub10, UHWStudy08::StaticClass(), UHWStudy03::StaticClass()},{},19);
 GetMutableDefault<UHWStudy10>()->Setup(TEXT("Gauge Testing"),TEXT("Project research. Set up a gauge inspection route. Prepare a gauge, check it at the mechanical assembler and redeem the record for a stamp. Also requires Machine Diagnostics."),0,TEXT("P_V3_Bearingset"),{FItemAmount(UFPMaterial_Bearingset::StaticClass(),12), FItemAmount(UFPMaterial_Escapement::StaticClass(),4), FItemAmount(UFPMaterial_Log::StaticClass(),1), FItemAmount(UFPMaterial_Jig::StaticClass(),2)},{BaseHub5, UHWStudy01::StaticClass(), UHWPetrology::StaticClass()},{UHWMakeMakegauge::StaticClass(), UHWMakeInspectgauge::StaticClass(), UHWMakeCertifysurvey::StaticClass(), UHWMakeQuartzSort::StaticClass()},20);
 GetMutableDefault<UHWStudy11>()->Setup(TEXT("Batch Testing"),TEXT("Project research. Batch four inspection records per pass in the precision assembler. Also requires Vacuum Deposition."),0,TEXT("P_V3_Sightpack"),{FItemAmount(UFPMaterial_Sightpack::StaticClass(),8), FItemAmount(UFPMaterial_Triprelay::StaticClass(),4), FItemAmount(UFPMaterial_Rack::StaticClass(),1), FItemAmount(UFPMaterial_Section::StaticClass(),4)},{BaseHub9, UHWStudy10::StaticClass(), UHWCoating::StaticClass()},{UHWMakeParallelinspection::StaticClass(), UHWMakeTestedManifold::StaticClass()},21);
 GetMutableDefault<UHWStudy12>()->Setup(TEXT("Tin Prospecting"),TEXT("The field instrument locates the nearest tin-bearing siderite. Classify the ore, then pan heavy sand for cassiterite."),0,TEXT("P_V3_Prism"),{FItemAmount(UFPMaterial_Prism::StaticClass(),3), FItemAmount(UFPMaterial_Potting::StaticClass(),3), FItemAmount(UFPMaterial_Trimvane::StaticClass(),3), FItemAmount(UFPMaterial_Log::StaticClass(),6)},{BaseHub10, UHWStudy11::StaticClass(), UHWStudy06::StaticClass(), UHWEmission::StaticClass()},{},22);
 GetMutableDefault<UHWFamily1>()->Setup(TEXT("Sheet-Metal Works"),TEXT("Feed awkward castings from a copper-rich sheet shop. Also requires Gauge Testing."),0,TEXT("P_V3_Sheet"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),24), FItemAmount(UFPMaterial_Ribbon::StaticClass(),24), FItemAmount(UFPMaterial_Pattern::StaticClass(),1)},{BaseHub5, UHWStudy10::StaticClass(), UHWArchive::StaticClass()},{UHWMakeFoldedcasing::StaticClass(), UHWMakeSeamedtube::StaticClass(), UHWMakeJigGear::StaticClass()},23);
 GetMutableDefault<UHWFamily2>()->Setup(TEXT("Instrument Wire"),TEXT("Use strip windings in place of a separate stator core. Pair contact plating with rolled spring stock to rebalance the sorter. Also requires Gauge Testing."),0,TEXT("P_V3_Spring"),{FItemAmount(UFPMaterial_Spring::StaticClass(),40), FItemAmount(UFPMaterial_Gauze::StaticClass(),20), FItemAmount(UFPMaterial_Pattern::StaticClass(),1)},{BaseHub5, UHWStudy10::StaticClass(), UHWArchive::StaticClass()},{UHWMakeContactspring::StaticClass(), UHWMakePlatedcontacts::StaticClass(), UHWMakeWindCore::StaticClass(), UHWMakeRackRewire::StaticClass()},24);
 GetMutableDefault<UHWFamily3>()->Setup(TEXT("Porcelain Works"),TEXT("Save tin at the cost of more kiln capacity. Also requires Sealed Terminals."),0,TEXT("P_V3_Insulator"),{FItemAmount(UFPMaterial_Insulator::StaticClass(),20), FItemAmount(UFPMaterial_Bearingset::StaticClass(),12), FItemAmount(UFPMaterial_Pattern::StaticClass(),2)},{BaseHub7, UHWFamily1::StaticClass(), UHWFamily2::StaticClass(), UHWFeedthrough::StaticClass()},{UHWMakeCeramicbearing::StaticClass(), UHWMakeGlazedswitch::StaticClass()},25);
 GetMutableDefault<UHWFamily4>()->Setup(TEXT("Mountain Haulage"),TEXT("Use iron near the incline to shave copper and water freight. Also requires Palletized Freight."),0,TEXT("P_V3_Motor"),{FItemAmount(UFPMaterial_Motor::StaticClass(),8), FItemAmount(UFPMaterial_Pressurebed::StaticClass(),8), FItemAmount(UFPMaterial_Pattern::StaticClass(),1)},{BaseHub7, UHWStudy07::StaticClass(), UHWArchive::StaticClass()},{UHWMakeChannelbed::StaticClass(), UHWMakeInertiamotor::StaticClass()},26);
 GetMutableDefault<UHWFamily5>()->Setup(TEXT("Dry Cooling"),TEXT("Trade water for fuel. The still may have resin left over. Also requires Vacuum Pumps."),0,TEXT("P_V3_Sightglass"),{FItemAmount(UFPMaterial_Sightglass::StaticClass(),24), FItemAmount(UFPMaterial_Seal::StaticClass(),10), FItemAmount(UFPMaterial_Pattern::StaticClass(),2)},{BaseHub9, UHWFamily4::StaticClass(), UHWPump::StaticClass()},{UHWMakeAircooledglass::StaticClass(), UHWMakeOilcoolant::StaticClass(), UHWMakeCoilHeat::StaticClass()},27);
 GetMutableDefault<UHWFamily6>()->Setup(TEXT("Airframe Shop"),TEXT("Exchange quarry or bauxite demand for local thermal capacity. Also requires Vacuum Deposition."),0,TEXT("P_V3_Prism"),{FItemAmount(UFPMaterial_Prism::StaticClass(),6), FItemAmount(UFPMaterial_Trimvane::StaticClass(),2), FItemAmount(UFPMaterial_Pattern::StaticClass(),3)},{BaseHub10, UHWFamily5::StaticClass(), UHWCoating::StaticClass()},{UHWMakeFramedprism::StaticClass(), UHWMakeSteelspar::StaticClass()},28);
 GetMutableDefault<UHWFamily7>()->Setup(TEXT("Mineral Paper"),TEXT("Insulate the electrical works with felt and card. The mill and the cold heads want the same kiln gas. Also requires Capacitor Winding."),0,TEXT("P_V3_Surveyroll"),{FItemAmount(UFPMaterial_Surveyroll::StaticClass(),10), FItemAmount(UFPMaterial_Triprelay::StaticClass(),2), FItemAmount(UFPMaterial_Pattern::StaticClass(),2)},{BaseHub7, UHWFamily2::StaticClass(), UHWWinding::StaticClass()},{UHWMakeFeltwoundcage::StaticClass(), UHWMakePrintedrelay::StaticClass(), UHWMakePhotoPattern::StaticClass()},29);
 GetMutableDefault<UHWCycle1>()->Setup(TEXT("Closed-die forming"),TEXT("A hard die stamps several gears from one billet charge. A worn die keeps its steel. Dress the face with abrasive and send it back. Also requires Machine Diagnostics."),0,TEXT("P_V3_Die"),{FItemAmount(UFPProduct_SteelPlate::StaticClass(),12), FItemAmount(UFPMaterial_Gear::StaticClass(),20), FItemAmount(UFPProduct_Cement::StaticClass(),30), FItemAmount(UFPMaterial_Jig::StaticClass(),3)},{BaseHub4, UHWStudy01::StaticClass()},{UHWMakeDieCut::StaticClass(), UHWMakeChargeDie::StaticClass(), UHWMakeStampGears::StaticClass(), UHWMakeDressDie::StaticClass()},30);
 GetMutableDefault<UHWCycle2>()->Setup(TEXT("Water hardening"),TEXT("Cool entire racks of bearing races to harden the surface. The rack leaves the washer on its own belt. Also requires Altimeter."),0,TEXT("P_V3_BearingTray"),{FItemAmount(UFPMaterial_Bearingset::StaticClass(),6), FItemAmount(UFPProduct_SteelPipe::StaticClass(),20), FItemAmount(UFPMaterial_Spring::StaticClass(),8)},{BaseHub4, UHWStudy04::StaticClass()},{UHWMakeBendTray::StaticClass(), UHWMakeTurnRace::StaticClass(), UHWMakeAlloyRace::StaticClass(), UHWMakeLoadTray::StaticClass(), UHWMakeImmerse::StaticClass()},31);
 GetMutableDefault<UHWCycle3>()->Setup(TEXT("Copper filtration"),TEXT("A reusable filter recovers copper and mineral salts from wet ore. Use the smelting furnace directly where water is scarce. Also requires Ion Exchange."),0,TEXT("P_V3_FilterFrame"),{FItemAmount(UFPProduct_CopperSheet::StaticClass(),20), FItemAmount(UFPMaterial_Clinker::StaticClass(),12), FItemAmount(UFPMaterial_Gauze::StaticClass(),15), FItemAmount(UFPMaterial_CopperMatte::StaticClass(),6)},{BaseHub6, UHWExchange::StaticClass()},{UHWMakeWetCopper::StaticClass(), UHWMakeFilterPress::StaticClass(), UHWMakePackFilter::StaticClass(), UHWMakeStripFilter::StaticClass(), UHWMakeSaltLeach::StaticClass(), UHWMakeSaltResin::StaticClass(), UHWMakeGoldWash::StaticClass()},32);
 GetMutableDefault<UHWCycle4>()->Setup(TEXT("Electroforming"),TEXT("Transfer electrical work between sites in rechargeable cells. Return the discharged cell to the acid plant. Also requires Switchgear."),0,TEXT("P_V3_ChargedCell"),{FItemAmount(UFPMaterial_CellStack::StaticClass(),4), FItemAmount(UFPProduct_AluminumCasing::StaticClass(),12), FItemAmount(UFPProduct_CircuitBoard::StaticClass(),10)},{BaseHub8, UHWSwitchgear::StaticClass()},{UHWMakeNewCell::StaticClass(), UHWMakeChargeCell::StaticClass(), UHWMakeFitCore::StaticClass(), UHWMakeElectroMotor::StaticClass()},33);
 GetMutableDefault<UHWBrick>()->Setup(TEXT("Firebrick"),TEXT("Project research. Separate the clay fraction from wet chalk. Divert the excess meal to cement or precast work. Also requires Altimeter."),0,TEXT("P_V3_Fireclay"),{FItemAmount(UFPMaterial_Marl::StaticClass(),48), FItemAmount(UFPMaterial_Sumppack::StaticClass(),2), FItemAmount(UFPMaterial_Coke::StaticClass(),6), FItemAmount(UFPMaterial_Flux::StaticClass(),4)},{BaseHub4, UHWStudy04::StaticClass()},{UHWMakeElutriate::StaticClass(), UHWMakePressBrick::StaticClass(), UHWMakeFireBrick::StaticClass()},34);
 GetMutableDefault<UHWPackFire>()->Setup(TEXT("Pack Hardening"),TEXT("Project research. Pack steel pins in carbon, fire the case and break the seal in an Ore Separator. Route spent cases back to the workshop. Also requires Machine Diagnostics."),0,TEXT("P_V3_Saggar"),{FItemAmount(UFPMaterial_Fireclay::StaticClass(),10), FItemAmount(UFPMaterial_Spindle::StaticClass(),12), FItemAmount(UFPMaterial_CoalFines::StaticClass(),16)},{UHWBrick::StaticClass(), UHWStudy01::StaticClass()},{UHWMakeBuildCase::StaticClass(), UHWMakeSealCase::StaticClass(), UHWMakeShakeOut::StaticClass(), UHWMakeReline::StaticClass()},35);
 GetMutableDefault<UHWMortar>()->Setup(TEXT("Kiln Repairs"),TEXT("Fire in an ash bed or bind chipped brick into lining. Useful where boiler ash accumulates."),0,TEXT("P_V3_Greenware"),{FItemAmount(UFPMaterial_Fireclay::StaticClass(),8), FItemAmount(UFPMaterial_FlyAsh::StaticClass(),12), FItemAmount(UFPMaterial_Liner::StaticClass(),3)},{UHWBrick::StaticClass()},{UHWMakeAshBrick::StaticClass(), UHWMakePatch::StaticClass()},36);
 GetMutableDefault<UHWReface>()->Setup(TEXT("Case Rebuilding"),TEXT("Rebuild cases in pairs from unfired stock. A second route empties the return belt into a cement line."),0,TEXT("P_V3_SpentCase"),{FItemAmount(UFPMaterial_SpentCase::StaticClass(),4), FItemAmount(UFPMaterial_Greenware::StaticClass(),12)},{UHWPackFire::StaticClass(), UHWMortar::StaticClass()},{UHWMakeRefacePair::StaticClass(), UHWMakeGrog::StaticClass(), UHWMakeLinerReclaim::StaticClass()},37);
}
static void HWSetupCatalogue1480(UClass* BaseHardDrive, UClass* BaseHub1, UClass* BaseHub4, UClass* BaseHub6, UClass* BaseHub7, UClass* BaseHub8, UClass* BaseHub9, UClass* BaseHub10, UClass* BaseHub11)
{
 GetMutableDefault<UHWGlazing>()->Setup(TEXT("Salt Glaze"),TEXT("Project research. Mill quartz into slip with recovered salt and softened water. Fire two porcelain shells at a time. Also requires Ion Exchange."),0,TEXT("P_V3_Porcelain"),{FItemAmount(UFPMaterial_Clay::StaticClass(),20), FItemAmount(UFPMaterial_SaltBlock::StaticClass(),8), FItemAmount(UFPMaterial_CeramicBed::StaticClass(),8)},{UHWPackFire::StaticClass(), UHWExchange::StaticClass()},{UHWMakeGlazeMill::StaticClass(), UHWMakePorcelainFire::StaticClass()},38);
 GetMutableDefault<UHWFeedthrough>()->Setup(TEXT("Sealed Terminals"),TEXT("Project research. A copper conductor passes through the shell. The same sealed terminal fits a switchboard or a vacuum chamber. Also requires Production Monitor."),0,TEXT("P_V3_Bushing"),{FItemAmount(UFPMaterial_Porcelain::StaticClass(),8), FItemAmount(UFPMaterial_Contact::StaticClass(),12), FItemAmount(UFPMaterial_TapBox::StaticClass(),4)},{UHWGlazing::StaticClass(), UHWStudy02::StaticClass()},{UHWMakeInsert::StaticClass()},39);
 GetMutableDefault<UHWPorous>()->Setup(TEXT("Porous Ceramics"),TEXT("Make hard filter media at a ceramic works. Spent exchange medium supplies the pore former. Also requires Copper filtration."),0,TEXT("P_V3_CeramicBed"),{FItemAmount(UFPMaterial_Porcelain::StaticClass(),6), FItemAmount(UFPMaterial_FilterFrame::StaticClass(),4), FItemAmount(UFPMaterial_Fireclay::StaticClass(),8)},{UHWFeedthrough::StaticClass(), UHWCycle3::StaticClass()},{UHWMakeBedFire::StaticClass(), UHWMakePorousFilter::StaticClass()},40);
 GetMutableDefault<UHWChain>()->Setup(TEXT("Chain Drives"),TEXT("Project research. Pin paired links together. Use lifting chains for grid assembly and traction equipment. Also requires Pack Hardening."),0,TEXT("P_V3_LeafChain"),{FItemAmount(UFPMaterial_HardenedPin::StaticClass(),18), FItemAmount(UFPMaterial_StripCoil::StaticClass(),8), FItemAmount(UFPMaterial_Sheave::StaticClass(),2)},{BaseHub4, UHWPackFire::StaticClass()},{UHWMakeHangSkip::StaticClass(), UHWMakePinLinks::StaticClass()},41);
 GetMutableDefault<UHWRigging>()->Setup(TEXT("Lifting Frames"),TEXT("Assemble chain hoists or assemble skips without a separate sheave line."),0,TEXT("P_V3_HaulSkip"),{FItemAmount(UFPMaterial_LeafChain::StaticClass(),12), FItemAmount(UFPMaterial_Hoistcrate::StaticClass(),1)},{UHWStudy07::StaticClass()},{UHWMakeChainSkip::StaticClass(), UHWMakeChainWinch::StaticClass()},42);
 GetMutableDefault<UHWHoistTest>()->Setup(TEXT("Load Testing"),TEXT("Measure the pins under load. The test consumes the pins and saves a check valve per record. Also requires Chain Drives."),0,TEXT("P_V3_HardenedPin"),{FItemAmount(UFPMaterial_LeafChain::StaticClass(),4), FItemAmount(UFPMaterial_Gauge::StaticClass(),4), FItemAmount(UFPMaterial_Jig::StaticClass(),2)},{UHWStudy10::StaticClass(), UHWChain::StaticClass()},{UHWMakePinTest::StaticClass()},43);
 GetMutableDefault<UHWFailure>()->Setup(TEXT("Condition Monitoring"),TEXT("Build a governor and a service kit around a common stock of hardened pins. Also requires Load Testing."),0,TEXT("P_V3_Gauge"),{FItemAmount(UFPMaterial_Testrecord::StaticClass(),10), FItemAmount(UFPMaterial_Governor::StaticClass(),4)},{UHWStudy02::StaticClass(), UHWHoistTest::StaticClass()},{UHWMakePinGovernor::StaticClass(), UHWMakePinKit::StaticClass()},44);
 GetMutableDefault<UHWExchange>()->Setup(TEXT("Ion Exchange"),TEXT("Project research. Soften water for glaze and paper. Regenerate exhausted beds with brine. Evaporation leaves a salt cake for the ceramic works."),0,TEXT("P_V3_Zeolite"),{FItemAmount(UFPMaterial_FlyAsh::StaticClass(),30), FItemAmount(UFPMaterial_MineralSalt::StaticClass(),20), FItemAmount(UFPMaterial_Quicklime::StaticClass(),10)},{BaseHub6, UHWStudy04::StaticClass()},{UHWMakeGrowBed::StaticClass(), UHWMakeSoften::StaticClass(), UHWMakeRechargeBed::StaticClass(), UHWMakeCrystallise::StaticClass(), UHWMakeRedox::StaticClass()},45);
 GetMutableDefault<UHWPolishWater>()->Setup(TEXT("Brine Recovery"),TEXT("Dissolve salt cake to reduce the fresh brine requirement. Leave enough for porcelain."),0,TEXT("P_V3_SaltBlock"),{FItemAmount(UFPMaterial_WetZeolite::StaticClass(),4), FItemAmount(UFPMaterial_SaltBlock::StaticClass(),12)},{UHWExchange::StaticClass()},{UHWMakeSaltReturn::StaticClass(), UHWMakeAshless::StaticClass()},46);
 GetMutableDefault<UHWTailWater>()->Setup(TEXT("Tailings Recovery"),TEXT("Divert water treatment waste into chemical production or use it to recover clay from bauxite residue."),0,TEXT("P_V3_WetZeolite"),{FItemAmount(UFPMaterial_Gypsum::StaticClass(),24), FItemAmount(UFPMaterial_Mineralfiller::StaticClass(),8)},{BaseHub8, UHWPolishWater::StaticClass(), UHWStudy05::StaticClass()},{UHWMakeClayReturn::StaticClass(), UHWMakeGypsumReturn::StaticClass()},47);
 GetMutableDefault<UHWThinStrip>()->Setup(TEXT("Foil Rolling"),TEXT("Project research. Roll thin copper for wound elements. Recover etching flakes as foil at the alloy furnace. Also requires Gauge Testing."),0,TEXT("P_V3_Foil"),{FItemAmount(UFPProduct_CopperSheet::StaticClass(),24), FItemAmount(UFPMaterial_Gauge::StaticClass(),6)},{BaseHub6, UHWStudy10::StaticClass()},{UHWMakeRollFoil::StaticClass(), UHWMakeCastFoil::StaticClass()},48);
 GetMutableDefault<UHWLacquer>()->Setup(TEXT("Electrical Insulation"),TEXT("Project research. Dissolve pitch in solvent. Saturate mineral paper in varnish with softened rinse water. Also requires Ion Exchange."),0,TEXT("P_V3_Dielectric"),{FItemAmount(UFPMaterial_Cardstock::StaticClass(),20), FItemAmount(UFPMaterial_Bleach::StaticClass(),8), FItemAmount(UFPMaterial_Foil::StaticClass(),8)},{BaseHub7, UHWThinStrip::StaticClass(), UHWExchange::StaticClass()},{UHWMakeMakeVarnish::StaticClass(), UHWMakeCoatStock::StaticClass()},49);
 GetMutableDefault<UHWArcBreak>()->Setup(TEXT("Arc Control"),TEXT("Project research. Combine a spring return and a coil with sealed contacts. Switchboards use two contactors. Also requires Sealed Terminals."),0,TEXT("P_V3_Contactor"),{FItemAmount(UFPMaterial_Bushing::StaticClass(),6), FItemAmount(UFPMaterial_Coil::StaticClass(),12), FItemAmount(UFPMaterial_Contact::StaticClass(),16)},{UHWThinStrip::StaticClass(), UHWFeedthrough::StaticClass()},{UHWMakeArcSwitch::StaticClass()},50);
 GetMutableDefault<UHWSequencing>()->Setup(TEXT("Switch Interlocks"),TEXT("Project research. Wire a contactor to an etched control panel for a compact trip relay."),0,TEXT("P_V3_Triprelay"),{FItemAmount(UFPMaterial_Contactor::StaticClass(),4), FItemAmount(UFPMaterial_Governor::StaticClass(),4)},{UHWArcBreak::StaticClass(), BaseHub7},{UHWMakeInterlocked::StaticClass()},51);
 GetMutableDefault<UHWWinding>()->Setup(TEXT("Capacitor Winding"),TEXT("Project research. Wind the paper between copper strips. Terminate the roll and seal it in a casing. Also requires Sealed Terminals."),0,TEXT("P_V3_WoundFoil"),{FItemAmount(UFPMaterial_Dielectric::StaticClass(),12), FItemAmount(UFPMaterial_Foil::StaticClass(),24), FItemAmount(UFPMaterial_Contact::StaticClass(),8)},{UHWLacquer::StaticClass(), UHWFeedthrough::StaticClass()},{UHWMakeSpiralWind::StaticClass(), UHWMakeCloseCan::StaticClass()},52);
 GetMutableDefault<UHWSwitchgear>()->Setup(TEXT("Switchgear"),TEXT("Project research. Build switchgear for freight terminals and high-power plant. Keep some capacitors on a separate belt for drives."),0,TEXT("P_V3_Cubicle"),{FItemAmount(UFPMaterial_Contactor::StaticClass(),4), FItemAmount(UFPMaterial_Capacitor::StaticClass(),4), FItemAmount(UFPMaterial_TapBox::StaticClass(),6), FItemAmount(UFPMaterial_Rack::StaticClass(),2)},{UHWWinding::StaticClass(), UHWSequencing::StaticClass()},{UHWMakeBreakerPanel::StaticClass()},53);
 GetMutableDefault<UHWTraction>()->Setup(TEXT("Variable Speed Drives"),TEXT("Project research. Pair a control cabinet with an inverter. Send complete drives to the gantry for traction units. Also requires Chain Drives."),0,TEXT("P_V3_DrivePack"),{FItemAmount(UFPMaterial_Inverter::StaticClass(),3), FItemAmount(UFPMaterial_Cubicle::StaticClass(),2), FItemAmount(UFPMaterial_LeafChain::StaticClass(),4)},{UHWSwitchgear::StaticClass(), UHWChain::StaticClass()},{UHWMakeTractionunit::StaticClass(), UHWMakeSpeedDrive::StaticClass()},54);
 GetMutableDefault<UHWOilFilm>()->Setup(TEXT("Film Capacitors"),TEXT("Wind polymer film instead of mineral paper. Impregnate the winding with insulating varnish on a wet assembly line. Also requires Mineral Paper."),0,TEXT("P_V3_Capacitor"),{FItemAmount(UFPMaterial_MaskFilm::StaticClass(),8), FItemAmount(UFPMaterial_WoundFoil::StaticClass(),4)},{UHWWinding::StaticClass(), UHWFamily7::StaticClass()},{UHWMakeFilmWind::StaticClass(), UHWMakeWetCan::StaticClass()},55);
 GetMutableDefault<UHWBusbars>()->Setup(TEXT("Busbar Assembly"),TEXT("Plate a branch of the distribution grid with copper reclaimed from etching. Save wire at the junction box line. Also requires Copper filtration."),0,TEXT("P_V3_TapBox"),{FItemAmount(UFPMaterial_CopperFlake::StaticClass(),10), FItemAmount(UFPMaterial_Contactor::StaticClass(),4)},{UHWSwitchgear::StaticClass(), UHWCycle3::StaticClass()},{UHWMakeBusTap::StaticClass(), UHWMakeBusSwitch::StaticClass()},56);
 GetMutableDefault<UHWFormSeal>()->Setup(TEXT("Flexible Seals"),TEXT("Project research. Form a corrugated coupling so a pump can run without shaking the chamber. Also requires Variable Speed Drives."),0,TEXT("P_V3_Bellows"),{FItemAmount(UFPProduct_AluminumCasing::StaticClass(),16), FItemAmount(UFPMaterial_Seal::StaticClass(),8), FItemAmount(UFPMaterial_DrivePack::StaticClass(),1)},{BaseHub8, UHWTraction::StaticClass()},{UHWMakeHydroform::StaticClass()},57);
 GetMutableDefault<UHWPump>()->Setup(TEXT("Vacuum Pumps"),TEXT("Project research. Pair a compression stage with its drive and a flexible inlet. Share pump production with the orbital order. Also requires Chain Drives."),0,TEXT("P_V3_BackingPump"),{FItemAmount(UFPMaterial_Bellows::StaticClass(),6), FItemAmount(UFPMaterial_HardenedPin::StaticClass(),12), FItemAmount(UFPMaterial_DriveShaft::StaticClass(),4)},{UHWFormSeal::StaticClass(), UHWChain::StaticClass()},{UHWMakeVacPump::StaticClass()},58);
 GetMutableDefault<UHWWindow>()->Setup(TEXT("Optical Seals"),TEXT("Project research. Seal a polished optical flat against the metal bellows. Reserve viewports for the coating chamber. Also requires Sealed Terminals."),0,TEXT("P_V3_Viewport"),{FItemAmount(UFPMaterial_Bushing::StaticClass(),4), FItemAmount(UFPMaterial_OpticalFlat::StaticClass(),6), FItemAmount(UFPMaterial_Seal::StaticClass(),8)},{UHWFormSeal::StaticClass(), UHWFeedthrough::StaticClass()},{UHWMakeSealGlass::StaticClass()},59);
 GetMutableDefault<UHWTrap>()->Setup(TEXT("Cold Traps"),TEXT("Project research. Condense vapour before it reaches the pump. Feed the trap with coolant from the jacket line."),0,TEXT("P_V3_ColdTrap"),{FItemAmount(UFPMaterial_BackingPump::StaticClass(),2), FItemAmount(UFPMaterial_Coldhead::StaticClass(),2), FItemAmount(UFPMaterial_Jacket::StaticClass(),6)},{BaseHub9, UHWPump::StaticClass()},{UHWMakeTrapVapour::StaticClass()},60);
 GetMutableDefault<UHWOpticalTools>()->Setup(TEXT("Mirror Blanks"),TEXT("Project research. Bond a polished flat to a stiff aluminium carrier. The chamber puts the reflective film on the front face."),0,TEXT("P_V3_MirrorBlank"),{FItemAmount(UFPMaterial_Viewport::StaticClass(),2), FItemAmount(UFPMaterial_Interferometer::StaticClass(),1), FItemAmount(UFPMaterial_OpticalFlat::StaticClass(),8)},{UHWWindow::StaticClass()},{UHWMakeMountBlank::StaticClass(), UHWMakeVeinMirror::StaticClass()},61);
 GetMutableDefault<UHWCoating>()->Setup(TEXT("Vacuum Deposition"),TEXT("Project research. Evacuate the chamber and deposit aluminium onto blanks. Clean and return the chamber after each batch. Also requires Thin Film Sources."),0,TEXT("P_V3_VacuumBench"),{FItemAmount(UFPMaterial_MirrorBlank::StaticClass(),4), FItemAmount(UFPMaterial_ColdTrap::StaticClass(),2), FItemAmount(UFPMaterial_Viewport::StaticClass(),2)},{UHWTrap::StaticClass(), UHWOpticalTools::StaticClass(), UHWEvaporation::StaticClass()},{UHWMakeChamber::StaticClass(), UHWMakeChargeChamber::StaticClass(), UHWMakeReleaseMirrors::StaticClass()},62);
 GetMutableDefault<UHWEmission>()->Setup(TEXT("Emission Spectroscopy"),TEXT("Project research. Align a prism with two front-surface mirrors. The last orbital shipment needs instruments for material analysis. Also requires Alloy Sampling."),0,TEXT("P_V3_Spectrometer"),{FItemAmount(UFPMaterial_Mirror::StaticClass(),6), FItemAmount(UFPMaterial_Prism::StaticClass(),3), FItemAmount(UFPMaterial_Testrecord::StaticClass(),8)},{BaseHub10, UHWSampling::StaticClass()},{UHWMakeCloudengine::StaticClass(), UHWMakeSpectrum::StaticClass(), UHWMakeMeasure::StaticClass()},63);
 GetMutableDefault<UHWOpticalSort>()->Setup(TEXT("Optical Inspection"),TEXT("Adapt finished optics to guidance systems or reject flaws on a second pass through the clean room. Also requires Tin Scanner."),0,TEXT("P_V3_Mirror"),{FItemAmount(UFPMaterial_Spectrometer::StaticClass(),2), FItemAmount(UFPMaterial_Testrecord::StaticClass(),6), FItemAmount(UFPMaterial_Section::StaticClass(),5)},{UHWEmission::StaticClass(), UHWStudy12::StaticClass()},{UHWMakeMirrorDrive::StaticClass(), UHWMakeSpectralTest::StaticClass(), UHWMakeCoreRead::StaticClass(), UHWMakeGradedSand::StaticClass()},64);
 GetMutableDefault<UHWEvaporation>()->Setup(TEXT("Thin Film Sources"),TEXT("Project research. Line a ceramic dish with graphite. Fill the dish with aluminium and prepare a fresh getter for each vacuum cycle. Also requires Optical Seals."),0,TEXT("P_V3_Crucible"),{FItemAmount(UFPMaterial_Fireclay::StaticClass(),10), FItemAmount(UFPMaterial_GraphiteRod::StaticClass(),8), FItemAmount(UFPMaterial_Viewport::StaticClass(),2)},{UHWFeedthrough::StaticClass(), UHWWindow::StaticClass()},{UHWMakeFireCup::StaticClass(), UHWMakeSource::StaticClass(), UHWMakeGetterStack::StaticClass()},65);
 GetMutableDefault<UHWGetterReturn>()->Setup(TEXT("Getter Recycling"),TEXT("Strip the spent filters from oil refining. Clean their housings and repack them as getter cartridges for the coating line. Also requires Thin Film Sources."),0,TEXT("P_V3_Getter"),{FItemAmount(UFPMaterial_Getter::StaticClass(),4), FItemAmount(UFPMaterial_Crucible::StaticClass(),4)},{BaseHub9, UHWCycle4::StaticClass(), UHWEvaporation::StaticClass()},{UHWMakeGetterCharge::StaticClass(), UHWMakeReturnGetter::StaticClass(), UHWMakeCleanGetter::StaticClass()},66);
 GetMutableDefault<UHWSampling>()->Setup(TEXT("Alloy Sampling"),TEXT("Project research. Section bearing steel and establish an optical reference for the first spectrometer."),0,TEXT("P_V3_Sample"),{FItemAmount(UFPMaterial_Interferometer::StaticClass(),2), FItemAmount(UFPMaterial_Mirror::StaticClass(),4), FItemAmount(UFPMaterial_BearingSteel::StaticClass(),8)},{UHWStudy11::StaticClass()},{UHWMakeSliceTest::StaticClass(), UHWMakeOptRef::StaticClass(), UHWMakeSectionStandard::StaticClass()},67);
 GetMutableDefault<UHWCertification>()->Setup(TEXT("Certified Alloys"),TEXT("Process a different steel lot with a certified sample, or trade a stack of spectrum records for calibrated components. Also requires Emission Spectroscopy."),0,TEXT("P_V3_Assay"),{FItemAmount(UFPMaterial_Assay::StaticClass(),6), FItemAmount(UFPMaterial_Standard::StaticClass(),1), FItemAmount(UFPMaterial_Log::StaticClass(),3)},{UHWSampling::StaticClass(), UHWEmission::StaticClass()},{UHWMakeCertifiedSteel::StaticClass(), UHWMakeGrade::StaticClass(), UHWMakeAcceptance::StaticClass(), UHWMakeSortedCharge::StaticClass()},68);
 GetMutableDefault<UHWDiamondTools>()->Setup(TEXT("Diamond Tooling"),TEXT("Dress an entire rack of worn dies with a single diamond. Divert the remaining concrete to construction."),0,TEXT("P_V3_Die"),{FItemAmount(UFPMaterial_WornDie::StaticClass(),8), FItemAmount(UFPProduct_Diamond::StaticClass(),2)},{BaseHub10, UHWCycle1::StaticClass(), UHWCycle2::StaticClass()},{UHWMakeDiamondDress::StaticClass()},69);
 GetMutableDefault<UHWPetrology>()->Setup(TEXT("Core Library"),TEXT("Log a polished section against a copper witness sample. Bring the log to the drawing office or use it to qualify an instrument."),0,TEXT("P_V3_Section"),{FItemAmount(UFPMaterial_Section::StaticClass(),3), FItemAmount(UFPMaterial_Chalcopyrite::StaticClass(),8)},{BaseHub1, BaseHub11},{UHWMakeReadCore::StaticClass()},70);
 GetMutableDefault<UHWArchive>()->Setup(TEXT("Recovered Drawings"),TEXT("Recover the drawing archive from one crash-site drive. Punch three pattern cards at a time with a log, a drill jig and a survey stamp."),0,TEXT("P_V3_Pattern"),{FItemAmount(BaseHardDrive,1), FItemAmount(UFPMaterial_Log::StaticClass(),2), FItemAmount(UFPMaterial_Jig::StaticClass(),1)},{UHWPetrology::StaticClass(), UHWStudy10::StaticClass()},{UHWMakeTracePattern::StaticClass()},71);
 GetMutableDefault<UHWGasWorks>()->Setup(TEXT("Smelter Gas Recovery"),TEXT("Collect sulphur dioxide from matte conversion. Scrub it with chalk for gypsum or recover the sulphur as process acid."),0,TEXT("P_V3_SmelterGas"),{FItemAmount(UFPMaterial_CopperMatte::StaticClass(),12), FItemAmount(UFPMaterial_Quicklime::StaticClass(),8), FItemAmount(UFPMaterial_CuTube::StaticClass(),12)},{UHWStudy05::StaticClass()},{UHWMakeBlowMatte::StaticClass(), UHWMakeBreakTap::StaticClass(), UHWMakeSlagGrit::StaticClass(), UHWMakeSlagConcrete::StaticClass(), UHWMakeScrubOffgas::StaticClass(), UHWMakeOffgasAcid::StaticClass()},72);
 GetMutableDefault<UHWTankhouse>()->Setup(TEXT("Copper Electrorefining"),TEXT("Cast anodes, run the refining bath and strip the cathodes. The residue carries traces of precious metals. Also requires Foil Rolling."),0,TEXT("P_V3_CuCathode"),{FItemAmount(UFPMaterial_Copper::StaticClass(),20), FItemAmount(UFPMaterial_CuMesh::StaticClass(),6), FItemAmount(UFPProduct_SulfuricAcid::StaticClass(),4000)},{UHWGasWorks::StaticClass(), BaseHub8, UHWThinStrip::StaticClass()},{UHWMakeAnodeCast::StaticClass(), UHWMakeCathodePlate::StaticClass(), UHWMakeStripRack::StaticClass(), UHWMakeAnodeRecovery::StaticClass(), UHWMakeCathodeRod::StaticClass(), UHWMakeCathodeFoil::StaticClass(), UHWMakeVeinSlime::StaticClass()},73);
 GetMutableDefault<UHWHub11>()->Setup(TEXT("Outpost 4 / Sample laboratory"),TEXT("Bring a cut core. The MAM can compare polished sections with samples from a copper seam."),1,TEXT("P_V3_Core"),{FItemAmount(UFPMaterial_Core::StaticClass(),3), FItemAmount(UFPMaterial_Spindle::StaticClass(),10), FItemAmount(UFPMaterial_CuRod::StaticClass(),12), FItemAmount(UFPMaterial_Rivets::StaticClass(),24)},{},{UHWMakeQuartzBreak::StaticClass(), UHWMakeSulfurBreak::StaticClass(), UHWMakeGoldBreak::StaticClass(), UHWMakeVioletBreak::StaticClass(), UHWMakeMountSection::StaticClass()},74);
 GetMutableDefault<UHWHub12>()->Setup(TEXT("Outpost 5 / Steam plant"),TEXT("Prime the coal supply with graded bituminous coal. Keep water flowing while the first fuel arrives."),3,TEXT("P_V3_Sumppack"),{FItemAmount(UFPProduct_Rotor::StaticClass(),20), FItemAmount(UFPMaterial_Sumppack::StaticClass(),4), FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),30), FItemAmount(UFPProduct_Cable::StaticClass(),60)},{},{UHWMakeScreenCoal::StaticClass(), UHWMakeCoalSteam::StaticClass(), UHWMakeCokeSteam::StaticClass(), UHWMakeExpandSteam::StaticClass(), UHWMakeRecoverWater::StaticClass(), UHWMakeAshCement::StaticClass(), UHWMakeCureAsh::StaticClass(), UHWMakeCastPanel::StaticClass(), UHWMakeBlendedBinder::StaticClass(), UHWPlaceBoiler::StaticClass(), UHWPlaceSteamTurbine::StaticClass()},75);
 GetMutableDefault<UHWHub13>()->Setup(TEXT("Outpost 6 / Freight handling"),TEXT("Send heavy parts to an outlying mine. Bring back graded mineral loads."),3,TEXT("P_V3_Cablehoist"),{FItemAmount(UFPProduct_ModularFrame::StaticClass(),15), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),4), FItemAmount(UFPProduct_Rotor::StaticClass(),25)},{},{UHWMakeRimTurn::StaticClass(), UHWMakeStrand::StaticClass(), UHWMakeLiftIronLoad::StaticClass(), UHWMakeLiftIronReturn::StaticClass(), UHWMakeLiftCopperLoad::StaticClass(), UHWMakeLiftCopperReturn::StaticClass(), UHWMakeLiftCoalLoad::StaticClass(), UHWMakeLiftCoalReturn::StaticClass(), UHWMakeLiftStoneLoad::StaticClass(), UHWMakeLiftStoneReturn::StaticClass(), UHWMakeLiftAshLoad::StaticClass(), UHWMakeLiftAshReturn::StaticClass(), UHWMakeLiftPanelsLoad::StaticClass(), UHWMakeLiftPanelsReturn::StaticClass(), UHWMakeLiftSteelLoad::StaticClass(), UHWMakeLiftSteelReturn::StaticClass(), UHWPlaceRopeway::StaticClass()},76);
 GetMutableDefault<UHWHub14>()->Setup(TEXT("Outpost 4 / Powered conveyors"),TEXT("Build drives and frames for the next belt speed. Unlocks Mine Head blueprints. Build with steel and bearings after Basic Steel Production. Supply water from Coal Power and keep both outputs clear."),3,TEXT("P_V3_Drum"),{FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),20), FItemAmount(UFPMaterial_Drum::StaticClass(),6), FItemAmount(UFPMaterial_Channel::StaticClass(),30)},{},{UHWMakeMineIron::StaticClass(), UHWMakeMineCopper::StaticClass(), UHWMakeMineStone::StaticClass(), UHWMakeMineCoal::StaticClass(), UHWPlaceMineHead::StaticClass()},77);
}
static void HWSetupCatalogue1520(UClass* BaseHub1, UClass* BaseHub3, UClass* BaseHub4, UClass* BaseHub5, UClass* BaseHub6, UClass* BaseHub11, UClass* BaseHub15)
{
 GetMutableDefault<UHWHub15>()->Setup(TEXT("Outpost 7 / Fluid handling"),TEXT("Fill and empty drums at opposite ends of a freight line. Allow space for the return belt."),5,TEXT("P_V3_Casing"),{FItemAmount(UFPProduct_Plastic::StaticClass(),160), FItemAmount(UFPProduct_SteelPipe::StaticClass(),40), FItemAmount(UFPMaterial_Valvechest::StaticClass(),10)},{},{UHWPlaceFiller::StaticClass()},78);
 GetMutableDefault<UHWHub16>()->Setup(TEXT("Outpost 10 / Power conversion"),TEXT("Separate uraninite with water. Keep the ore line shielded and provide a route for the residue."),8,TEXT("P_V3_Veinstone"),{FItemAmount(UFPProduct_ComputerSuper::StaticClass(),24), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),50), FItemAmount(UFPMaterial_Compressor::StaticClass(),24), FItemAmount(UFPMaterial_Triprelay::StaticClass(),60)},{},{UHWMakeGreenWash::StaticClass()},79);
 GetMutableDefault<UHWHub17>()->Setup(TEXT("Outpost 12 / Control core"),TEXT("Mount the servo drives alongside the timing lattice."),9,TEXT("P_V3_Servodrive"),{FItemAmount(UFPProduct_TimeCrystal::StaticClass(),24), FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),100), FItemAmount(UFPMaterial_Servodrive::StaticClass(),12), FItemAmount(UFPProduct_ComputerSuper::StaticClass(),40), FItemAmount(UFPMaterial_Rack::StaticClass(),8)},{},{UHWMakePrintedServo::StaticClass(), UHWMakePrecisionDrive::StaticClass(), UHWMakePhotoServo::StaticClass()},80);
 GetMutableDefault<UHWDPMField>()->Setup(TEXT("Field metallurgy"),TEXT("Unlocks iron offcut remelting, coarse copper smelting, copper wire rod casting."),0,TEXT("P_V3_Iron"),{FItemAmount(UFPMaterial_Siderite::StaticClass(),10), FItemAmount(UFPMaterial_Chalcopyrite::StaticClass(),5), FItemAmount(UFPMaterial_Marl::StaticClass(),5)},{BaseHub1, UHWDPCField::StaticClass(), UHWWorksTimber::StaticClass(), UHWWorksStone::StaticClass()},{UHWMakeDPMI05::StaticClass(), UHWMakeDPMC01::StaticClass(), UHWMakeDPMC02::StaticClass(), UHWMakeDPMC06::StaticClass(), UHWMakeDPML18::StaticClass(), UHWMakeFineMix::StaticClass(), UHWMakeMatteCampaign::StaticClass(), UHWMakeCopperRecovery::StaticClass(), UHWMakeRecoveredBar::StaticClass()},81);
 GetMutableDefault<UHWDPMWorkshop>()->Setup(TEXT("General metalworking"),TEXT("Unlocks channel rolling, iron pipe forming, rebar rolling."),0,TEXT("P_V3_Channel"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),20), FItemAmount(UFPProduct_IronRod::StaticClass(),20), FItemAmount(UFPProduct_Wire::StaticClass(),30)},{BaseHub3, UHWDPMField::StaticClass(), UHWWorksRolling::StaticClass()},{UHWMakeDPMI06::StaticClass(), UHWMakeDPMI11::StaticClass(), UHWMakeDPMI12::StaticClass(), UHWMakeDPMC04::StaticClass(), UHWMakeDPMC05a::StaticClass(), UHWMakeDPMQ03::StaticClass()},82);
 GetMutableDefault<UHWDPMSort>()->Setup(TEXT("Dry mineral recovery"),TEXT("Unlocks mine backfill blending."),0,TEXT("P_V3_Crush"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),30), FItemAmount(UFPMaterial_Rivets::StaticClass(),20), FItemAmount(UFPProduct_Wire::StaticClass(),20)},{BaseHub3, UHWDPMWorkshop::StaticClass(), UHWWorksSort::StaticClass()},{UHWMakeDPML16::StaticClass()},83);
 GetMutableDefault<UHWDPMTin>()->Setup(TEXT("Tin and bearing bronze"),TEXT("Unlocks heavy-sand separation, tin reduction, bearing bronze alloy."),0,TEXT("P_V3_Tinfines"),{FItemAmount(UFPMaterial_BlackSand::StaticClass(),10), FItemAmount(UFPMaterial_Copper::StaticClass(),10), FItemAmount(UFPProduct_IronRod::StaticClass(),10)},{BaseHub4, UHWDPMSort::StaticClass(), UHWDPCGrow::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksTimber::StaticClass(), UHWWorksCasting::StaticClass(), UHWWorksAssembly::StaticClass()},{UHWMakeDPMT01::StaticClass(), UHWMakeDPMT03::StaticClass(), UHWMakeDPMT04::StaticClass(), UHWMakeDPMT05::StaticClass(), UHWMakeDPMT06::StaticClass(), UHWMakeDPMT07::StaticClass(), UHWMakeDPMT08::StaticClass()},84);
 GetMutableDefault<UHWDPMSteel>()->Setup(TEXT("Workshop steel"),TEXT("Unlocks workshop steel, steel sections, steel plate."),0,TEXT("P_V3_Steel"),{FItemAmount(UFPMaterial_Iron::StaticClass(),30), FItemAmount(UFPMaterial_DPCharcoal::StaticClass(),10), FItemAmount(UFPMaterial_Rivets::StaticClass(),10)},{BaseHub4, UHWDPMWorkshop::StaticClass(), UHWWorksCasting::StaticClass(), UHWWorksRolling::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksTimber::StaticClass()},{UHWMakeDPMI14::StaticClass(), UHWMakeDPMI15::StaticClass(), UHWMakeDPMI16::StaticClass(), UHWMakeDPMI17::StaticClass(), UHWMakeDPMI18::StaticClass()},85);
 GetMutableDefault<UHWDPMFurnace>()->Setup(TEXT("Integrated ironworks"),TEXT("Unlocks small hearth pig-iron refining, steel offcut recovery, cassiterite ore concentration."),0,TEXT("P_V3_DPPigIron"),{FItemAmount(UFPMaterial_Girder::StaticClass(),30), FItemAmount(UFPMaterial_Gear::StaticClass(),10), FItemAmount(UFPMaterial_Flux::StaticClass(),20)},{BaseHub4, UHWDPMSteel::StaticClass(), UHWDPMSort::StaticClass(), UHWDPUWater::StaticClass(), UHWDPCCarbon::StaticClass(), UHWWorksCasting::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksRolling::StaticClass()},{UHWMakeDPMI20::StaticClass(), UHWMakeDPMI26::StaticClass(), UHWMakeDPMT02::StaticClass(), UHWMakeDPMP01::StaticClass(), UHWMakeDPMI29::StaticClass(), UHWMakeGiltContact::StaticClass()},86);
 GetMutableDefault<UHWDPMHeavy>()->Setup(TEXT("Rail and heavy forgings"),TEXT("Unlocks axle forging, railway wheel profiling, workshop pressure shells."),0,TEXT("P_V3_DPRail"),{FItemAmount(UFPMaterial_Girder::StaticClass(),50), FItemAmount(UFPMaterial_Bearingset::StaticClass(),10), FItemAmount(UFPMaterial_Spindle::StaticClass(),10), FItemAmount(UFPMaterial_DPPreciousConcentrate::StaticClass(),4)},{BaseHub5, UHWDPMFurnace::StaticClass(), UHWDPMTin::StaticClass(), UHWWorksWheels::StaticClass(), UHWWorksGlass::StaticClass()},{UHWMakeDPMI23::StaticClass(), UHWMakeDPMI25::StaticClass(), UHWMakeDPMI30::StaticClass()},87);
 GetMutableDefault<UHWDPMOxygen>()->Setup(TEXT("Oxygen steelmaking"),TEXT("Unlocks oxygen steel refining."),0,TEXT("P_V3_Steel"),{FItemAmount(UFPMaterial_Steel::StaticClass(),50), FItemAmount(UFPMaterial_CuTube::StaticClass(),20), FItemAmount(UFPMaterial_Seal::StaticClass(),10), FItemAmount(UFPMaterial_Pattern::StaticClass(),2)},{BaseHub6, UHWDPMHeavy::StaticClass(), UHWDPUSwing::StaticClass(), UHWArchive::StaticClass(), UHWWorksConverter::StaticClass()},{UHWMakeDPMI21::StaticClass()},88);
 GetMutableDefault<UHWDPMLime>()->Setup(TEXT("Lime and fired clay"),TEXT("Unlocks foundation lime mix, flux blending, hydrated lime."),0,TEXT("P_V3_Flux"),{FItemAmount(UFPMaterial_Quicklime::StaticClass(),20), FItemAmount(UFPMaterial_Sheet::StaticClass(),10), FItemAmount(UFPMaterial_DPWood::StaticClass(),10)},{BaseHub4, UHWDPMField::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksWash::StaticClass(), UHWWorksStone::StaticClass(), UHWWorksTimber::StaticClass()},{UHWMakeDPML03::StaticClass(), UHWMakeDPML04::StaticClass(), UHWMakeDPML05::StaticClass(), UHWMakeDPML06::StaticClass(), UHWMakeDPMK02::StaticClass(), UHWMakeDPMK03::StaticClass(), UHWMakeDPMQ01::StaticClass(), UHWMakeDPMQ04::StaticClass()},89);
 GetMutableDefault<UHWDPMCement>()->Setup(TEXT("Cement works"),TEXT("Unlocks clinker burning, portland cement grinding, blended slag cement."),0,TEXT("P_V3_DPRawMeal"),{FItemAmount(UFPMaterial_Refractory::StaticClass(),30), FItemAmount(UFPMaterial_Girder::StaticClass(),20), FItemAmount(UFPMaterial_Gear::StaticClass(),5)},{BaseHub4, UHWDPMLime::StaticClass(), UHWDPMSteel::StaticClass(), UHWDPMSort::StaticClass(), UHWWorksKilns::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksStone::StaticClass()},{UHWMakeDPML08::StaticClass(), UHWMakeDPML10::StaticClass(), UHWMakeDPML11::StaticClass(), UHWMakeDPML12::StaticClass(), UHWMakeDPML15::StaticClass(), UHWMakeDPML17::StaticClass(), UHWMakeDPMK06::StaticClass(), UHWMakeDPBBackfillroad::StaticClass()},90);
 GetMutableDefault<UHWDPMGlass>()->Setup(TEXT("District glassworks"),TEXT("Unlocks porcelain body, electrical insulators, glass tube drawing."),0,TEXT("P_V3_DPPorcelainBody"),{FItemAmount(UFPMaterial_DPGlass::StaticClass(),20), FItemAmount(UFPMaterial_Refractory::StaticClass(),20), FItemAmount(UFPMaterial_Girder::StaticClass(),10)},{BaseHub4, UHWDPMSteel::StaticClass(), UHWDPCWater::StaticClass(), UHWDPMLime::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksKilns::StaticClass(), UHWWorksGlass::StaticClass()},{UHWMakeDPMK04::StaticClass(), UHWMakeDPMK05::StaticClass(), UHWMakeDPMQ08::StaticClass(), UHWMakeDPMQ09::StaticClass()},91);
 GetMutableDefault<UHWDPMFibre>()->Setup(TEXT("Glass fibre and conductor finishes"),TEXT("Unlocks enamelled winding wire, glass fibre drawing, enamelled industrial winding."),0,TEXT("P_V3_DPEnamelledWire"),{FItemAmount(UFPMaterial_DPGlass::StaticClass(),40), FItemAmount(UFPProduct_Wire::StaticClass(),50), FItemAmount(UFPMaterial_Resin::StaticClass(),10), FItemAmount(UFPMaterial_DPGlassTube::StaticClass(),8)},{BaseHub6, UHWDPMGlass::StaticClass(), UHWDPMCopper::StaticClass(), UHWDPCResin::StaticClass(), UHWDPMCement::StaticClass(), UHWWorksFibre::StaticClass(), UHWWorksCoils::StaticClass()},{UHWMakeDPMC11::StaticClass(), UHWMakeDPMQ10::StaticClass(), UHWMakeDPLEnamelledwindings::StaticClass()},92);
 GetMutableDefault<UHWDPCField>()->Setup(TEXT("Field fuel and fibre"),TEXT("Unlocks strip a fibre cutting."),0,TEXT("P_V3_DPWood"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),8)},{BaseHub1, BaseHub11, UHWWorksTimber::StaticClass()},{UHWMakeDPCFieldFibre::StaticClass(), UHWMakeFibreMealEarly::StaticClass()},93);
 GetMutableDefault<UHWDPCGrow>()->Setup(TEXT("Cultivated fibre and timber"),TEXT("Unlocks break native sulfur, compost bark and fibre, timber and fibre compost."),0,TEXT("P_V3_DPCoal"),{FItemAmount(UFPMaterial_DPWood::StaticClass(),20), FItemAmount(UFPMaterial_DPFibre::StaticClass(),10)},{BaseHub4, UHWDPCField::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksPulp::StaticClass(), UHWWorksWash::StaticClass(), UHWWorksAssembly::StaticClass()},{UHWMakeDPCSulfur::StaticClass(), UHWMakeDPCCompost::StaticClass(), UHWMakeDPCStartCompost::StaticClass(), UHWMakeDPCTrees::StaticClass(), UHWMakeDPCFibreCrop::StaticClass(), UHWMakeDPCOilCrop::StaticClass(), UHWMakeDPCSeedOil::StaticClass(), UHWMakeDPCSeedCompost::StaticClass(), UHWMakeDPCPlantLube::StaticClass(), UHWMakeDPCPacking::StaticClass(), UHWMakeDPCGreenCompost::StaticClass(), UHWMakeDPCScrapCompost::StaticClass(), UHWMakeDPBPropagateTree::StaticClass(), UHWMakeDPBPropagateFibre::StaticClass()},94);
 GetMutableDefault<UHWDPCPaper>()->Setup(TEXT("Pulp and paper"),TEXT("Unlocks plain paper web."),0,TEXT("P_V3_DPPulp"),{FItemAmount(UFPMaterial_DPFibre::StaticClass(),20), FItemAmount(UFPMaterial_Sheet::StaticClass(),10)},{BaseHub3, UHWDPCGrow::StaticClass(), UHWWorksPulp::StaticClass()},{UHWMakeDPCPaper::StaticClass()},95);
 GetMutableDefault<UHWDPCResin>()->Setup(TEXT("Forest resins and insulation"),TEXT("Unlocks formulate woodland solvent, pulp short fibre, treat electrical insulation paper."),0,TEXT("P_V3_Resin"),{FItemAmount(UFPMaterial_DPWood::StaticClass(),30), FItemAmount(UFPMaterial_Cardstock::StaticClass(),20), FItemAmount(UFPProduct_Wire::StaticClass(),10)},{BaseHub4, UHWDPCPaper::StaticClass(), UHWDPCWater::StaticClass(), UHWWorksChemistry::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksPulp::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksSteam::StaticClass()},{UHWMakeDPCTurpentine::StaticClass(), UHWMakeDPCShortPulp::StaticClass(), UHWMakeDPCInsulationPaper::StaticClass(), UHWMakeDPCCoatedPaper::StaticClass(), UHWMakeDPCLongFilter::StaticClass(), UHWMakeDPCRope::StaticClass(), UHWMakeDPBHeatTurpentine::StaticClass()},96);
 GetMutableDefault<UHWDPCPulping>()->Setup(TEXT("Chemical pulp recovery"),TEXT("Unlocks digest wood pulp, charge fresh pulping liquor, recover pulp chemicals and heat."),0,TEXT("P_V3_DPWoodChip"),{FItemAmount(UFPMaterial_Cardstock::StaticClass(),60), FItemAmount(UFPMaterial_Quicklime::StaticClass(),20), FItemAmount(UFPMaterial_Girder::StaticClass(),10), FItemAmount(UFPMaterial_Pattern::StaticClass(),1)},{BaseHub5, UHWDPCWater::StaticClass(), UHWDPCResin::StaticClass(), UHWArchive::StaticClass(), UHWWorksPaper::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksCarbon::StaticClass(), UHWWorksChemistry::StaticClass(), UHWWorksStone::StaticClass()},{UHWMakeDPCKraft::StaticClass(), UHWMakeDPCWhiteLiquorStart::StaticClass(), UHWMakeDPCLiquorRecovery::StaticClass(), UHWMakeDPCRecaustic::StaticClass(), UHWMakeDPCLimeMud::StaticClass()},97);
 GetMutableDefault<UHWDPCWater>()->Setup(TEXT("Process water and filter media"),TEXT("Unlocks wash used filter cloth, neutral process-water treatment, leach wood ash."),0,TEXT("P_V3_DPProcessWater"),{FItemAmount(UFPMaterial_DPFilterCloth::StaticClass(),6), FItemAmount(UFPMaterial_Sheet::StaticClass(),10)},{BaseHub3, UHWDPCGrow::StaticClass(), UHWWorksWash::StaticClass()},{UHWMakeDPCClothWash::StaticClass(), UHWMakeDPCWaterPurge::StaticClass(), UHWMakeDPCPotash::StaticClass(), UHWMakeDPReworkCloth::StaticClass()},98);
 GetMutableDefault<UHWDPCBoilerFeed>()->Setup(TEXT("Boiler feed preparation"),TEXT("Unlocks polish returned condensate, mineral scale milling."),0,TEXT("P_V3_DPDeminWater"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),20)},{BaseHub5, UHWDPCWater::StaticClass(), UHWWorksWash::StaticClass(), UHWWorksStone::StaticClass()},{UHWMakeDPCCondensate::StaticClass(), UHWMakeDPReworkScale::StaticClass()},99);
 GetMutableDefault<UHWDPCBrine>()->Setup(TEXT("Brine concentration"),TEXT("Unlocks concentrate raw brine, crystallise salt, finish mother liquor."),0,TEXT("P_V3_DPConcentratedBrine"),{FItemAmount(UFPMaterial_Quicklime::StaticClass(),10), FItemAmount(UFPMaterial_DPGypsumBoard::StaticClass(),10)},{BaseHub6, UHWDPCBoilerFeed::StaticClass(), UHWDPCAcid::StaticClass(), UHWWorksWash::StaticClass(), UHWWorksStone::StaticClass()},{UHWMakeDPCBrineConcentrate::StaticClass(), UHWMakeDPCSalt::StaticClass(), UHWMakeDPCBrinePurge::StaticClass()},100);
 GetMutableDefault<UHWDPCAlkali>()->Setup(TEXT("Brine electrochemistry"),TEXT("Unlocks brine electrolysis, convert surplus chlorine to treatment reagent, tertiary process-water recovery."),0,TEXT("P_V3_Caustic"),{FItemAmount(UFPMaterial_DPSalt::StaticClass(),40), FItemAmount(UFPMaterial_Ribbon::StaticClass(),20), FItemAmount(UFPMaterial_DPCeramic::StaticClass(),10)},{BaseHub6, UHWDPCBrine::StaticClass(), UHWDPMLime::StaticClass(), UHWDPCAcid::StaticClass(), UHWDPUFreight::StaticClass(), UHWWorksChemistry::StaticClass(), UHWWorksWash::StaticClass(), UHWWorksDrums::StaticClass(), UHWWorksGlass::StaticClass(), UHWWorksSort::StaticClass(), BaseHub15},{UHWMakeDPCAlkali::StaticClass(), UHWMakeDPCHypochlorite::StaticClass(), UHWMakeDPCTertiaryWater::StaticClass(), UHWMakeDPCChlorineCapture::StaticClass(), UHWMakeDPCSoda::StaticClass(), UHWMakeDPCDesiccant::StaticClass(), UHWMakeDPCSaltDust::StaticClass(), UHWMakeDPUAciddrum::StaticClass(), UHWMakeDPUAcidunload::StaticClass(), UHWMakeDPLSodaglass::StaticClass(), UHWMakeDPBAlkalineutralise::StaticClass(), UHWMakeDPBSodaneutralise::StaticClass(), UHWMakeDPCarbonation::StaticClass(), UHWMakeDPReworkWaste::StaticClass()},101);
 GetMutableDefault<UHWDPCCarbon>()->Setup(TEXT("Coke and tar recovery"),TEXT("Unlocks briquette coke fines, steam-activate porous carbon, distil coal tar."),0,TEXT("P_V3_Coke"),{FItemAmount(UFPMaterial_DPCoal::StaticClass(),60), FItemAmount(UFPMaterial_DPCharcoal::StaticClass(),30), FItemAmount(UFPMaterial_Refractory::StaticClass(),10)},{BaseHub4, UHWDPCField::StaticClass(), UHWDPMLime::StaticClass(), UHWDPCPaper::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksStone::StaticClass(), UHWWorksCarbon::StaticClass(), UHWWorksChemistry::StaticClass(), UHWWorksSteam::StaticClass()},{UHWMakeDPCCokeFinish::StaticClass(), UHWMakeDPCActivatedCarbon::StaticClass(), UHWMakeDPCTarDistill::StaticClass(), UHWMakeDPCTarHeat::StaticClass(), UHWMakeDPCCreosote::StaticClass(), UHWMakeDPCPitchCoat::StaticClass(), UHWMakeDPCLightFuel::StaticClass(), UHWMakeDPCHeavyHeat::StaticClass(), UHWMakeDPCPhenolResin::StaticClass(), UHWMakeDPBHeatCreosote::StaticClass(), UHWMakeDPBHeatPhenol::StaticClass(), UHWMakeDPBHeatPitch::StaticClass(), UHWMakeDPBHeatLiquidFuel::StaticClass()},102);
 GetMutableDefault<UHWDPMCopper>()->Setup(TEXT("District copper smelting"),TEXT("Unlocks copper tube drawing, copper mesh weaving."),0,TEXT("P_V3_CuTube"),{FItemAmount(UFPMaterial_Ribbon::StaticClass(),30), FItemAmount(UFPMaterial_Girder::StaticClass(),10), FItemAmount(UFPMaterial_Spindle::StaticClass(),4)},{BaseHub4, UHWDPMSteel::StaticClass(), UHWDPCCarbon::StaticClass(), UHWDPUWater::StaticClass(), UHWWorksRolling::StaticClass(), UHWWorksAssembly::StaticClass()},{UHWMakeDPMC05::StaticClass(), UHWMakeDPMC10::StaticClass()},103);
 GetMutableDefault<UHWDPCAcid>()->Setup(TEXT("Sulfur gas and mineral acids"),TEXT("Unlocks prepare sulfur burner gas, scrub sulfur-bearing gas with lime, press gypsum board."),0,TEXT("P_V3_SmelterGas"),{FItemAmount(UFPMaterial_DPSulfur::StaticClass(),20), FItemAmount(UFPMaterial_Quicklime::StaticClass(),10), FItemAmount(UFPMaterial_DPCeramic::StaticClass(),8)},{BaseHub4, UHWDPCWater::StaticClass(), UHWDPMCopper::StaticClass(), UHWDPMLime::StaticClass(), UHWWorksCarbon::StaticClass(), UHWWorksWash::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksStone::StaticClass()},{UHWMakeDPCSulfurGas::StaticClass(), UHWMakeDPCGasScrub::StaticClass(), UHWMakeDPCGypsum::StaticClass(), UHWMakeDPBDewater::StaticClass(), UHWMakeDPReworkFill::StaticClass()},104);
 GetMutableDefault<UHWDPCOil>()->Setup(TEXT("Petroleum fractions"),TEXT("Unlocks separate oily water, hydrotreat middle distillate, make lubricating oil."),0,TEXT("P_V3_DPDesaltedCrude"),{FItemAmount(UFPMaterial_Girder::StaticClass(),30), FItemAmount(UFPMaterial_CuTube::StaticClass(),20), FItemAmount(UFPMaterial_DPFilterCloth::StaticClass(),10)},{BaseHub6, UHWDPCBoilerFeed::StaticClass(), UHWDPCAcid::StaticClass(), UHWDPCAlkali::StaticClass(), UHWWorksWash::StaticClass(), UHWWorksChemistry::StaticClass(), UHWWorksCarbon::StaticClass(), UHWWorksCooling::StaticClass(), UHWWorksSort::StaticClass()},{UHWMakeDPCOilyWater::StaticClass(), UHWMakeDPCDiesel::StaticClass(), UHWMakeDPCLube::StaticClass(), UHWMakeDPCCrack::StaticClass(), UHWMakeDPCGasSteam::StaticClass(), UHWMakeDPCNaphthaFuel::StaticClass(), UHWMakeDPBHeatPropylene::StaticClass(), UHWMakeDPBHeatEthylene::StaticClass(), UHWMakeDPBHeatButadiene::StaticClass(), UHWMakeDPReworkSludge::StaticClass()},105);
 GetMutableDefault<UHWDPCPolymer>()->Setup(TEXT("Industrial polymers"),TEXT("Unlocks neutralise spent acid, polymerise ethylene, make epoxy system."),0,TEXT("P_V3_Gypsum"),{FItemAmount(UFPMaterial_Resin::StaticClass(),20), FItemAmount(UFPMaterial_DPSulfur::StaticClass(),20), FItemAmount(UFPMaterial_Girder::StaticClass(),10), FItemAmount(UFPMaterial_DPDustSuppressant::StaticClass(),4), FItemAmount(UFPMaterial_Pattern::StaticClass(),2)},{BaseHub6, UHWDPCOil::StaticClass(), UHWDPCAlkali::StaticClass(), UHWDPUFreight::StaticClass(), UHWDPMFibre::StaticClass(), UHWArchive::StaticClass(), UHWWorksChemistry::StaticClass(), UHWWorksOil::StaticClass(), UHWWorksStone::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksWash::StaticClass(), UHWWorksPrinted::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksGlass::StaticClass()},{UHWMakeDPCAcidNeutral::StaticClass(), UHWMakeDPCPlastic::StaticClass(), UHWMakeDPCEpoxy::StaticClass(), UHWMakeDPCRubber::StaticClass(), UHWMakeDPCCarbonBlack::StaticClass(), UHWMakeDPCSeals::StaticClass(), UHWMakeDPCRubberReclaim::StaticClass(), UHWMakeDPCSolvent::StaticClass(), UHWMakeDPCCoolant::StaticClass(), UHWMakeDPCSolventReclaim::StaticClass(), UHWMakeDPCOilReclaim::StaticClass(), UHWMakeDPComposite::StaticClass()},106);
 GetMutableDefault<UHWDPAField>()->Setup(TEXT("Field instruments"),TEXT("Unlocks mechanical survey compass."),0,TEXT("P_V3_DPSurveyCompass"),{FItemAmount(UFPMaterial_Iron::StaticClass(),10), FItemAmount(UFPProduct_Wire::StaticClass(),20)},{BaseHub1, UHWDPMField::StaticClass(), UHWWorksTools::StaticClass()},{UHWMakeDPACompass::StaticClass()},107);
 GetMutableDefault<UHWDPAControls>()->Setup(TEXT("Coils and contacts"),TEXT("Unlocks workshop repair kit, workshop motor."),0,TEXT("P_V3_ServiceKit"),{FItemAmount(UFPProduct_Wire::StaticClass(),40), FItemAmount(UFPMaterial_Sheet::StaticClass(),20), FItemAmount(UFPMaterial_DPFibre::StaticClass(),20)},{BaseHub3, UHWDPAField::StaticClass(), UHWDPMLime::StaticClass()},{UHWMakeDPARepairKit::StaticClass(), UHWMakeDPAMotor::StaticClass()},108);
 GetMutableDefault<UHWDPAInstruments>()->Setup(TEXT("Process instruments"),TEXT("Unlocks relay panel, bimetal thermostat, paper insulated winding."),0,TEXT("P_V3_DPRelayPanel"),{FItemAmount(UFPMaterial_DPGlass::StaticClass(),20), FItemAmount(UFPMaterial_CuTube::StaticClass(),10), FItemAmount(UFPMaterial_Bronze::StaticClass(),10)},{BaseHub4, UHWDPAControls::StaticClass(), UHWDPCResin::StaticClass(), UHWDPMGlass::StaticClass(), UHWDPMTin::StaticClass(), UHWWorksControl::StaticClass(), UHWWorksCoils::StaticClass()},{UHWMakeDPARelayPanel::StaticClass(), UHWMakeDPAThermostat::StaticClass(), UHWMakeDPAInsulatedCoil::StaticClass(), UHWMakeDPAInstrument::StaticClass()},109);
 GetMutableDefault<UHWDPASwitchgear>()->Setup(TEXT("Industrial distribution"),TEXT("Unlocks mechanical circuit breaker, industrial switch panel, wound alternator."),0,TEXT("P_V3_DPCircuitBreaker"),{FItemAmount(UFPMaterial_Triprelay::StaticClass(),20), FItemAmount(UFPMaterial_Insulator::StaticClass(),20), FItemAmount(UFPMaterial_Girder::StaticClass(),20), FItemAmount(UFPMaterial_DPCoatedPaper::StaticClass(),12)},{BaseHub5, UHWDPAInstruments::StaticClass(), UHWWorksControl::StaticClass()},{UHWMakeDPABreaker::StaticClass(), UHWMakeDPASwitchPanel::StaticClass(), UHWMakeDPAAlternator::StaticClass(), UHWMakeDPATripUnit::StaticClass(), UHWMakeDPAFreightRelay::StaticClass()},110);
 GetMutableDefault<UHWDPALaminate>()->Setup(TEXT("Laminated circuits"),TEXT("Unlocks copper etchant recovery, etchant rinse conditioning, etch sludge stabilisation."),0,TEXT("P_V3_DPCladPanel"),{FItemAmount(UFPMaterial_DPInsulationPaper::StaticClass(),40), FItemAmount(UFPMaterial_Resin::StaticClass(),20), FItemAmount(UFPMaterial_SolderWire::StaticClass(),10), FItemAmount(UFPMaterial_Ribbon::StaticClass(),20)},{BaseHub6, UHWDPASwitchgear::StaticClass(), UHWDPMCement::StaticClass(), UHWDPCAcid::StaticClass(), UHWWorksPrinted::StaticClass(), UHWWorksCoils::StaticClass(), UHWWorksControl::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksGlass::StaticClass()},{UHWMakeDPAEtchantRecovery::StaticClass(), UHWMakeDPAEtchantRinse::StaticClass(), UHWMakeDPAEtchSludge::StaticClass(), UHWMakeDPAResistor::StaticClass(), UHWMakeDPAPaperCapacitor::StaticClass(), UHWMakeDPAControlBoard::StaticClass(), UHWMakeDPReworkSlab::StaticClass()},111);
 GetMutableDefault<UHWDPUField>()->Setup(TEXT("Field utilities"),TEXT("Unlocks mineral-filler roadbed, keep tree seed stock, unpack tree seed."),0,TEXT("P_V3_DPRoadbedFill"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),8)},{BaseHub4, UHWDPMField::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksSort::StaticClass(), UHWWorksTools::StaticClass()},{UHWMakeDPUMineralfill::StaticClass(), UHWMakeDPUSeedstore::StaticClass(), UHWMakeDPUSeedunpack::StaticClass(), UHWMakeDPUFibreseedstore::StaticClass(), UHWMakeDPUFibreseedunpack::StaticClass(), UHWMakeDPBAggregateroad::StaticClass(), UHWMakeDPBChalkroad::StaticClass()},112);
 GetMutableDefault<UHWDPUWater>()->Setup(TEXT("Pumped utilities"),TEXT("Unlocks centrifugal pump, process valve, ropeway carrier."),0,TEXT("P_V3_DPCompressedAir"),{FItemAmount(UFPProduct_IronRod::StaticClass(),20), FItemAmount(UFPProduct_Wire::StaticClass(),40)},{BaseHub4, UHWDPUField::StaticClass(), UHWDPCWater::StaticClass(), UHWDPMLime::StaticClass(), UHWDPAField::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksAir::StaticClass(), UHWWorksTools::StaticClass()},{UHWMakeDPUPump::StaticClass(), UHWMakeDPUValve::StaticClass(), UHWMakeDPUCablecarrier::StaticClass(), UHWMakeDPURope::StaticClass(), UHWMakeDPUCablesupport::StaticClass(), UHWMakeDPUStructure::StaticClass(), UHWMakeDPUSurveytools::StaticClass(), UHWMakeDPUPpe::StaticClass(), UHWMakeDPBRivetedpump::StaticClass(), UHWMakeDPFilter::StaticClass()},113);
 GetMutableDefault<UHWDPUSteam>()->Setup(TEXT("Steam plant"),TEXT("Unlocks spent refractory crushing, recycled refractory brick, steel wire rope."),0,TEXT("P_V3_DPGrog"),{FItemAmount(UFPMaterial_Girder::StaticClass(),20), FItemAmount(UFPMaterial_CuTube::StaticClass(),20), FItemAmount(UFPMaterial_DPProtectiveClothing::StaticClass(),2), FItemAmount(UFPMaterial_DPSurveyTool::StaticClass(),1)},{BaseHub4, UHWDPUWater::StaticClass(), UHWDPCResin::StaticClass(), UHWDPMFurnace::StaticClass(), UHWWorksStone::StaticClass(), UHWWorksKilns::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksRoad::StaticClass(), UHWWorksSteam::StaticClass(), UHWWorksTools::StaticClass()},{UHWMakeDPMK07::StaticClass(), UHWMakeDPMK08::StaticClass(), UHWMakeDPUWirerope::StaticClass(), UHWMakeDPULiningreturn::StaticClass(), UHWMakeDPUTrackbelt::StaticClass(), UHWMakeDPUPipesection::StaticClass(), UHWMakeDPUTractor::StaticClass(), UHWMakeDPUTrailer::StaticClass(), UHWMakeDPUDeck::StaticClass(), UHWMakeDPURoadwheel::StaticClass(), UHWMakeDPBSteamdump::StaticClass()},114);
 GetMutableDefault<UHWDPUFreight>()->Setup(TEXT("District freight"),TEXT("Unlocks bearing relining, bearing endurance test, reusable cargo frame."),0,TEXT("P_V3_Bearingset"),{FItemAmount(UFPMaterial_DPRail::StaticClass(),40), FItemAmount(UFPMaterial_DPRailwayWheel::StaticClass(),8), FItemAmount(UFPMaterial_Bearingset::StaticClass(),8), FItemAmount(UFPMaterial_DPHaulTractor::StaticClass(),1), FItemAmount(UFPMaterial_DPCargoTrailer::StaticClass(),1), FItemAmount(UFPMaterial_DPRopewayCarrier::StaticClass(),2)},{BaseHub5, UHWDPUSteam::StaticClass(), UHWDPMHeavy::StaticClass(), UHWWorksCasting::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksRail::StaticClass(), UHWWorksPrecast::StaticClass(), UHWWorksTools::StaticClass()},{UHWMakeDPMT09::StaticClass(), UHWMakeDPUBearingtest::StaticClass(), UHWMakeDPUFrame::StaticClass(), UHWMakeDPUAxleassembly::StaticClass(), UHWMakeDPUSteamloco::StaticClass(), UHWMakeDPUWagon::StaticClass(), UHWMakeDPUUtilitykit::StaticClass(), UHWMakeDPUSitehoist::StaticClass(), UHWMakeDPFoundations::StaticClass(), UHWMakeDPTrack::StaticClass(), UHWMakeDPDrain::StaticClass(), UHWMakeOilPolish::StaticClass(), UHWMakeBearingInspect::StaticClass(), UHWMakeAxleMatched::StaticClass()},115);
 GetMutableDefault<UHWDPAAssembly1>()->Setup(TEXT("Load qualification"),TEXT("Unlocks tension member, qualified hoist assembly, load-handling qualification module."),0,TEXT("P_V3_DPTensionMember"),{FItemAmount(UFPMaterial_Girder::StaticClass(),50), FItemAmount(UFPMaterial_DPRelayPanel::StaticClass(),5), FItemAmount(UFPMaterial_HaulRope::StaticClass(),20)},{BaseHub5, UHWDPASwitchgear::StaticClass(), UHWDPUFreight::StaticClass(), UHWWorksGlass::StaticClass(), UHWWorksHandling::StaticClass(), UHWWorksControl::StaticClass(), UHWWorksPrecast::StaticClass()},{UHWMakeDPATensionMember::StaticClass(), UHWMakeDPAHoistAssembly::StaticClass(), UHWMakeDPALoadModule::StaticClass(), UHWMakeDPPanel::StaticClass()},116);
 GetMutableDefault<UHWDPAAssembly2>()->Setup(TEXT("Thermal and drive qualification"),TEXT("Unlocks process thermal skid, automated load-handling module."),0,TEXT("P_V3_DPThermalSkid"),{FItemAmount(UFPMaterial_Motor::StaticClass(),10), FItemAmount(UFPMaterial_Gauge::StaticClass(),10), FItemAmount(UFPMaterial_Seal::StaticClass(),20)},{BaseHub6, UHWDPAAssembly1::StaticClass(), UHWDPALaminate::StaticClass(), UHWWorksHandling::StaticClass(), UHWWorksPrecast::StaticClass()},{UHWMakeDPAThermalSkid::StaticClass(), UHWMakeDPAAutomatedLoad::StaticClass()},117);
}
static void HWSetupCatalogue1560(UClass* BaseHub0, UClass* BaseHub1, UClass* BaseHub2, UClass* BaseHub3, UClass* BaseHub4, UClass* BaseHub5, UClass* BaseHub6, UClass* BaseHub10, UClass* BaseHub11, UClass* BaseHub12, UClass* BaseHub13)
{
 GetMutableDefault<UHWDPUCooling>()->Setup(TEXT("Condensing power"),TEXT("Unlocks startup exhaust condensation, coke boiler, gas boiler."),0,TEXT("P_V3_Steam"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),60), FItemAmount(UFPMaterial_Girder::StaticClass(),40), FItemAmount(UFPMaterial_Seal::StaticClass(),20)},{BaseHub5, UHWDPUSteam::StaticClass(), UHWWorksSteam::StaticClass(), UHWWorksCooling::StaticClass(), UHWWorksWash::StaticClass()},{UHWMakeDPUExhaustvent::StaticClass(), UHWMakeDPUBoilercoke::StaticClass(), UHWMakeDPUBoilergas::StaticClass(), UHWMakeDPUCondensate::StaticClass(), UHWMakeDPUTower::StaticClass(), UHWMakeDPUBlowdown::StaticClass(), UHWMakeDPUDrycooling::StaticClass(), UHWMakeDPUBoilercoal::StaticClass(), UHWMakeDPHx::StaticClass()},118);
 GetMutableDefault<UHWDPUHeat>()->Setup(TEXT("Regional heat supply"),TEXT("Unlocks regenerate wet desiccant, instrument air drying, flexible hose."),0,TEXT("P_V3_DPDesiccantCartridge"),{FItemAmount(UFPMaterial_DPPressureShell::StaticClass(),10), FItemAmount(UFPMaterial_Seal::StaticClass(),20), FItemAmount(UFPMaterial_Liftpump::StaticClass(),4)},{BaseHub6, UHWDPUCooling::StaticClass(), UHWDPUFreight::StaticClass(), UHWDPCAlkali::StaticClass(), UHWDPAInstruments::StaticClass(), UHWWorksCooling::StaticClass(), UHWWorksAir::StaticClass(), UHWWorksRoad::StaticClass(), UHWWorksAssembly::StaticClass(), UHWWorksRail::StaticClass(), UHWWorksCoils::StaticClass(), UHWWorksGlass::StaticClass(), UHWWorksTools::StaticClass()},{UHWMakeDPCDesiccantRegen::StaticClass(), UHWMakeDPUDesiccantuse::StaticClass(), UHWMakeDPUHose::StaticClass(), UHWMakeDPUTire::StaticClass(), UHWMakeDPUSteelbelt::StaticClass(), UHWMakeDPUTruck::StaticClass(), UHWMakeDPUDieselengine::StaticClass(), UHWMakeDPUTankwagon::StaticClass(), UHWMakeDPUAirfilter::StaticClass(), UHWMakeDPPneumatic::StaticClass()},119);
 GetMutableDefault<UHWDPUSwing>()->Setup(TEXT("Small industrial gas supply"),TEXT("Unlocks bright annealed wire."),0,TEXT("P_V3_DPOxygen"),{FItemAmount(UFPMaterial_Liftpump::StaticClass(),4), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPMaterial_DPFilterCloth::StaticClass(),12), FItemAmount(UFPMaterial_DPAirFilter::StaticClass(),4)},{BaseHub6, UHWDPUHeat::StaticClass(), UHWWorksCoils::StaticClass()},{UHWMakeDPBlanket::StaticClass()},120);
 GetMutableDefault<UHWWorksTimber>()->Setup(TEXT("Timber and Charcoal"),TEXT("The Timber Splitter supplies sawn timber. The Smelting Furnace can turn it into charcoal or use charcoal to recover more iron from crushed siderite."),1,TEXT("P_V3_DPCharcoal"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),6), FItemAmount(UFPMaterial_Rivets::StaticClass(),8), FItemAmount(UFPMaterial_CuRod::StaticClass(),3)},{BaseHub0},{UHWMakeDPCFieldWood::StaticClass(), UHWMakeDPCCharcoal::StaticClass(), UHWMakeDPMI02::StaticClass(), UHWMakeSeedMealEarly::StaticClass(), UHWMakeAshFill::StaticClass(), UHWMakeSlagBase::StaticClass(), UHWMakeBaseMix::StaticClass(), UHWPlaceDPTimberSplitter::StaticClass()},121);
 GetMutableDefault<UHWWorksRolling>()->Setup(TEXT("Continuous Rolling"),TEXT("The Rolling Mill gains high-yield sheet, round bar and wire recipes. Offcuts leave on the second belt."),1,TEXT("P_V3_Sheet"),{FItemAmount(UFPMaterial_DPCharcoal::StaticClass(),5), FItemAmount(UFPMaterial_Iron::StaticClass(),12), FItemAmount(UFPMaterial_Gear::StaticClass(),4)},{UHWWorksTimber::StaticClass(), BaseHub1},{UHWMakeDPMI03::StaticClass(), UHWMakeDPMI04::StaticClass(), UHWMakeDPMC03::StaticClass(), UHWMakeReturnBar::StaticClass(), UHWMakeWireEnds::StaticClass()},122);
 GetMutableDefault<UHWWorksStone>()->Setup(TEXT("Stone and Lime"),TEXT("The Ore Crusher separates chalk into aggregate and ground chalk. The Rotary Kiln burns chalk into quicklime."),1,TEXT("P_V3_LimeMeal"),{FItemAmount(UFPMaterial_LimeMeal::StaticClass(),12), FItemAmount(UFPMaterial_Channel::StaticClass(),6), FItemAmount(UFPMaterial_Spindle::StaticClass(),4)},{BaseHub2, UHWWorksTimber::StaticClass()},{UHWMakeDPML01::StaticClass(), UHWMakeDPML02::StaticClass(), UHWMakeDPML14::StaticClass(), UHWPlaceKiln::StaticClass()},123);
 GetMutableDefault<UHWWorksTools>()->Setup(TEXT("Field Tools"),TEXT("The Workshop Bench handles field repairs and small batches of round bar and wire."),1,TEXT("P_V3_DPSurveyCompass"),{FItemAmount(UFPMaterial_Core::StaticClass(),2), FItemAmount(UFPProduct_Wire::StaticClass(),12), FItemAmount(UFPMaterial_Rivets::StaticClass(),12)},{BaseHub11},{UHWMakeDPBHandrod::StaticClass(), UHWMakeDPBHandwire::StaticClass(), UHWPlaceDPWorkshopBench::StaticClass()},124);
 GetMutableDefault<UHWWorksCasting>()->Setup(TEXT("Pattern Casting"),TEXT("Unlocks Alloy Furnace, Fastener cutting, Small shaft turning, Gear cutting, Cast machine housings, Foundry sand grading."),2,TEXT("P_V3_Casing"),{FItemAmount(UFPMaterial_Casing::StaticClass(),3), FItemAmount(UFPMaterial_Flywheel::StaticClass(),4), FItemAmount(UFPMaterial_Sheet::StaticClass(),16)},{BaseHub3, UHWWorksRolling::StaticClass()},{UHWMakeDPMI07::StaticClass(), UHWMakeDPMI08::StaticClass(), UHWMakeDPMI09::StaticClass(), UHWMakeDPMI10::StaticClass(), UHWMakeDPMQ02::StaticClass(), UHWPlaceAlloypot::StaticClass()},125);
 GetMutableDefault<UHWWorksSort>()->Setup(TEXT("Bulk Screening"),TEXT("The Ore Separator sorts siderite into crushed ore, heavy sand and aggregate. The Industrial Mixer blends mineral batches."),2,TEXT("P_V3_Crush"),{FItemAmount(UFPMaterial_DPAggregate::StaticClass(),10), FItemAmount(UFPMaterial_LimeMeal::StaticClass(),5), FItemAmount(UFPMaterial_Gauze::StaticClass(),3)},{UHWWorksStone::StaticClass(), UHWWorksRolling::StaticClass(), BaseHub3},{UHWMakeDPMI13::StaticClass(), UHWPlaceMixer::StaticClass()},126);
 GetMutableDefault<UHWWorksAssembly>()->Setup(TEXT("Production Tooling"),TEXT("Unlocks Assembly Line, Cargo pallet, Weave filter cloth."),2,TEXT("P_V3_Jig"),{FItemAmount(UFPMaterial_Casing::StaticClass(),4), FItemAmount(UFPMaterial_Spindle::StaticClass(),8), FItemAmount(UFPMaterial_Gear::StaticClass(),6)},{BaseHub3, UHWWorksTools::StaticClass()},{UHWMakeDPUPallet::StaticClass(), UHWMakeDPCCloth::StaticClass(), UHWMakeShortFilter::StaticClass(), UHWPlaceDPMechanicalAssembler::StaticClass()},127);
 GetMutableDefault<UHWWorksPulp>()->Setup(TEXT("Pulp and Paper"),TEXT("Unlocks Propagation Nursery, Sheet Former, Fibre Grader, Mechanical fibre pulp, Grade plant fibre."),3,TEXT("P_V3_DPPulp"),{FItemAmount(UFPMaterial_DPWood::StaticClass(),20), FItemAmount(UFPMaterial_DPFibre::StaticClass(),20), FItemAmount(UFPMaterial_Gear::StaticClass(),5)},{UHWWorksAssembly::StaticClass(), BaseHub4},{UHWMakeDPCPulpSimple::StaticClass(), UHWMakeDPCFibreGrade::StaticClass(), UHWPlaceDPPropagationNursery::StaticClass(), UHWPlaceDPPaperMill::StaticClass(), UHWPlaceDPFibreGrader::StaticClass()},128);
 GetMutableDefault<UHWWorksWash>()->Setup(TEXT("Water Treatment"),TEXT("Unlocks Filter Press, Clarifier, Lime Slaker, Clarify process water, Press waterworks sludge."),3,TEXT("P_V3_DPProcessWater"),{FItemAmount(UFPMaterial_DPFilterCloth::StaticClass(),6), FItemAmount(UFPMaterial_Quicklime::StaticClass(),10), FItemAmount(UFPMaterial_Tube::StaticClass(),12)},{UHWWorksSort::StaticClass(), UHWWorksAssembly::StaticClass(), BaseHub12},{UHWMakeDPCWaterFilter::StaticClass(), UHWMakeDPCSludgePress::StaticClass(), UHWPlaceDPFilterPress::StaticClass(), UHWPlaceDPSettlingTank::StaticClass(), UHWPlaceDPLimeSlaker::StaticClass()},129);
 GetMutableDefault<UHWWorksAir>()->Setup(TEXT("Compressed Air"),TEXT("Unlocks Air Compressor, Air compression with fibre intake filters."),3,TEXT("P_V3_DPCompressedAir"),{FItemAmount(UFPMaterial_Tube::StaticClass(),12), FItemAmount(UFPMaterial_Casing::StaticClass(),4), FItemAmount(UFPMaterial_DPFibre::StaticClass(),10)},{UHWWorksAssembly::StaticClass(), BaseHub4},{UHWMakeDPUAir::StaticClass(), UHWPlaceDPAirCompressor::StaticClass()},130);
 GetMutableDefault<UHWWorksKilns>()->Setup(TEXT("Cement and Ceramics"),TEXT("Unlocks Clinker Cooler, Cement Mill, Slag Granulator, Tunnel Kiln, Raw cement meal, Clinker cooling."),3,TEXT("P_V3_DPCeramic"),{FItemAmount(UFPMaterial_DPAggregate::StaticClass(),24), FItemAmount(UFPMaterial_Quicklime::StaticClass(),12), FItemAmount(UFPMaterial_Gear::StaticClass(),6)},{UHWWorksSort::StaticClass(), BaseHub4},{UHWMakeDPML07::StaticClass(), UHWMakeDPML09::StaticClass(), UHWMakeDPMK01::StaticClass(), UHWPlaceDPClinkerCooler::StaticClass(), UHWPlaceDPCementMill::StaticClass(), UHWPlaceDPSlagGranulator::StaticClass(), UHWPlaceDPTunnelKiln::StaticClass()},131);
 GetMutableDefault<UHWWorksGlass>()->Setup(TEXT("Float Glass"),TEXT("Unlocks Glass Furnace, Float Bath, Annealing Lehr, Hydraulic Press, Molten glass batch, Glass ribbon forming."),3,TEXT("P_V3_DPGlass"),{FItemAmount(UFPMaterial_Quicklime::StaticClass(),24), FItemAmount(UFPMaterial_Sheet::StaticClass(),24), FItemAmount(UFPMaterial_Tube::StaticClass(),10)},{UHWWorksKilns::StaticClass(), UHWWorksWash::StaticClass()},{UHWMakeDPMQ05::StaticClass(), UHWMakeDPMQ06::StaticClass(), UHWMakeDPMQ07::StaticClass(), UHWPlaceDPGlassFurnace::StaticClass(), UHWPlaceDPFloatBath::StaticClass(), UHWPlaceDPAnnealingLehr::StaticClass(), UHWPlaceWetassembly::StaticClass()},132);
 GetMutableDefault<UHWWorksCarbon>()->Setup(TEXT("Coke and Coal Gas"),TEXT("Unlocks Coke Oven Battery, Gas Scrubber, Tar Still, Recovery Boiler, Dry coal preparation, Recover coke-oven products."),3,TEXT("P_V3_DPCoal"),{FItemAmount(UFPMaterial_DPCharcoal::StaticClass(),20), FItemAmount(UFPMaterial_Tube::StaticClass(),16), FItemAmount(UFPMaterial_Casing::StaticClass(),4)},{BaseHub4, UHWWorksCasting::StaticClass()},{UHWMakeDPCCoal::StaticClass(), UHWMakeDPCCoke::StaticClass(), UHWMakeDPCGasClean::StaticClass(), UHWPlaceDPCokeOvenBattery::StaticClass(), UHWPlaceDPGasScrubber::StaticClass(), UHWPlaceDPTarStill::StaticClass(), UHWPlaceDPRecoveryBoiler::StaticClass()},133);
 GetMutableDefault<UHWWorksIron>()->Setup(TEXT("Blast Smelting"),TEXT("Unlocks Blast Furnace, Blast furnace iron."),3,TEXT("P_V3_DPPigIron"),{FItemAmount(UFPMaterial_Coke::StaticClass(),12), FItemAmount(UFPMaterial_Flux::StaticClass(),8), FItemAmount(UFPMaterial_Gear::StaticClass(),8)},{UHWWorksCarbon::StaticClass()},{UHWMakeDPMI19::StaticClass(), UHWPlaceDPBlastFurnace::StaticClass()},134);
 GetMutableDefault<UHWWorksCopper>()->Setup(TEXT("Copper Converting"),TEXT("Unlocks Matte Smelter, Copper Converter, Billet Caster, Copper matte smelting, Matte converting, Fire refining and casting."),3,TEXT("P_V3_CopperMatte"),{FItemAmount(UFPMaterial_Copper::StaticClass(),24), FItemAmount(UFPMaterial_Flux::StaticClass(),10), FItemAmount(UFPMaterial_Spindle::StaticClass(),6)},{UHWWorksCasting::StaticClass(), BaseHub4},{UHWMakeDPMC07::StaticClass(), UHWMakeDPMC08::StaticClass(), UHWMakeDPMC09::StaticClass(), UHWPlaceDPMatteSmelter::StaticClass(), UHWPlaceDPCopperConverter::StaticClass(), UHWPlaceDPContinuousCaster::StaticClass()},135);
 GetMutableDefault<UHWWorksChemistry>()->Setup(TEXT("Industrial Chemistry"),TEXT("Unlocks Reaction Train, Acid Plant, Extraction Still, Recover acid from sulfur-bearing gas, Recover woodland resin."),3,TEXT("P_V3_Resin"),{FItemAmount(UFPMaterial_Tube::StaticClass(),20), FItemAmount(UFPMaterial_Gauze::StaticClass(),8), FItemAmount(UFPMaterial_Quicklime::StaticClass(),16)},{UHWWorksCarbon::StaticClass(), UHWWorksWash::StaticClass()},{UHWMakeDPCGasAcid::StaticClass(), UHWMakeDPCWoodResin::StaticClass(), UHWPlaceDPProcessReactor::StaticClass(), UHWPlaceDPAcidPlant::StaticClass(), UHWPlaceDPSolventStill::StaticClass()},136);
 GetMutableDefault<UHWWorksCoils>()->Setup(TEXT("Coil Winding"),TEXT("Unlocks Coil Winder, Cloth wound coil, Fine contact blanking."),2,TEXT("P_V3_Coil"),{FItemAmount(UFPProduct_Wire::StaticClass(),48), FItemAmount(UFPMaterial_CuRod::StaticClass(),12), FItemAmount(UFPMaterial_Spindle::StaticClass(),6)},{UHWWorksAssembly::StaticClass(), UHWWorksRolling::StaticClass()},{UHWMakeDPAWoundCoil::StaticClass(), UHWMakeDPAContact::StaticClass(), UHWPlaceDPCoilWinder::StaticClass()},137);
 GetMutableDefault<UHWWorksControl>()->Setup(TEXT("Control Systems"),TEXT("Unlocks Electronics Line, Calibration Bench, Workshop relay, Bourdon pressure gauge."),3,TEXT("P_V3_Gauge"),{FItemAmount(UFPMaterial_Coil::StaticClass(),6), FItemAmount(UFPMaterial_Spring::StaticClass(),8), FItemAmount(UFPMaterial_Casing::StaticClass(),4)},{UHWWorksCoils::StaticClass(), BaseHub4},{UHWMakeDPARelay::StaticClass(), UHWMakeDPAPressureGauge::StaticClass(), UHWPlaceDPPrecisionAssembler::StaticClass(), UHWPlaceDPCalibrationBench::StaticClass()},138);
 GetMutableDefault<UHWWorksSteam>()->Setup(TEXT("Plant Steam"),TEXT("Unlocks Air Condenser, Workshop steam, Workshop condensate recovery."),3,TEXT("P_V3_Steam"),{FItemAmount(UFPMaterial_Tube::StaticClass(),24), FItemAmount(UFPMaterial_DPFilterCloth::StaticClass(),6), FItemAmount(UFPMaterial_Spindle::StaticClass(),8)},{BaseHub12, UHWWorksWash::StaticClass(), UHWWorksCarbon::StaticClass()},{UHWMakeDPUHeatstart::StaticClass(), UHWMakeDPUCondensateearly::StaticClass(), UHWPlaceDPAirCondenser::StaticClass()},139);
 GetMutableDefault<UHWWorksRoad>()->Setup(TEXT("Road Haulage"),TEXT("Unlocks Transport Workshop, Workshop engine, Gearbox assembly."),3,TEXT("P_V3_Gear"),{FItemAmount(UFPMaterial_Gear::StaticClass(),12), FItemAmount(UFPMaterial_Casing::StaticClass(),6), FItemAmount(UFPMaterial_Spindle::StaticClass(),10)},{BaseHub13, UHWWorksAir::StaticClass(), UHWWorksCasting::StaticClass()},{UHWMakeDPUSmallengine::StaticClass(), UHWMakeDPUGearbox::StaticClass(), UHWPlaceDPTransportWorkshop::StaticClass()},140);
 GetMutableDefault<UHWWorksWheels>()->Setup(TEXT("Rail and Wheel Forging"),TEXT("Unlocks Forging Hammer, Wheel Lathe, Rail rolling, Railway wheel forging."),4,TEXT("P_V3_DPRail"),{FItemAmount(UFPMaterial_Steel::StaticClass(),32), FItemAmount(UFPMaterial_Gear::StaticClass(),12), FItemAmount(UFPMaterial_Spindle::StaticClass(),8)},{BaseHub5, UHWWorksIron::StaticClass()},{UHWMakeDPMI22::StaticClass(), UHWMakeDPMI24::StaticClass(), UHWPlaceDPForgingHammer::StaticClass(), UHWPlaceDPWheelLathe::StaticClass()},141);
 GetMutableDefault<UHWWorksPrecast>()->Setup(TEXT("Precast Construction"),TEXT("Unlocks Precast Bed, Assembly Gantry, Reinforced precast sections, Precast structural kit."),4,TEXT("P_V3_DPAggregate"),{FItemAmount(UFPMaterial_DPAggregate::StaticClass(),40), FItemAmount(UFPMaterial_Steel::StaticClass(),24), FItemAmount(UFPMaterial_Rivets::StaticClass(),48)},{BaseHub5, UHWWorksKilns::StaticClass()},{UHWMakeDPML13::StaticClass(), UHWMakeDPUPrefab::StaticClass(), UHWPlaceDPPrecastBed::StaticClass(), UHWPlaceGantry::StaticClass()},142);
 GetMutableDefault<UHWWorksPaper>()->Setup(TEXT("Chemical Pulping"),TEXT("Unlocks Pulp Digester, Chip pulpwood."),4,TEXT("P_V3_DPWood"),{FItemAmount(UFPMaterial_DPWood::StaticClass(),40), FItemAmount(UFPMaterial_Quicklime::StaticClass(),24), FItemAmount(UFPMaterial_Tube::StaticClass(),16)},{BaseHub5, UHWWorksPulp::StaticClass(), UHWWorksChemistry::StaticClass()},{UHWMakeDPCWoodChip::StaticClass(), UHWPlaceDPPulpDigester::StaticClass()},143);
 GetMutableDefault<UHWWorksCooling>()->Setup(TEXT("Condensing Steam"),TEXT("Unlocks Feedwater Evaporator, Surface Condenser, Cooling Tower, Distil boiler feed, Surface condensation."),4,TEXT("P_V3_Tube"),{FItemAmount(UFPMaterial_Tube::StaticClass(),40), FItemAmount(UFPMaterial_Steel::StaticClass(),24), FItemAmount(UFPMaterial_Gauze::StaticClass(),12)},{BaseHub5, UHWWorksSteam::StaticClass()},{UHWMakeDPCBoilerDistill::StaticClass(), UHWMakeDPUCondenser::StaticClass(), UHWPlaceDPFeedHeater::StaticClass(), UHWPlaceDPSurfaceCondenser::StaticClass(), UHWPlaceDPCoolingTower::StaticClass()},144);
 GetMutableDefault<UHWWorksDrums>()->Setup(TEXT("Drum Handling"),TEXT("The Mechanical Assembler makes reusable drums. Fluid Packaging unlocks the Filling Station for loading and draining them."),4,TEXT("P_V3_DPEmptyDrum"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),24), FItemAmount(UFPMaterial_Tube::StaticClass(),10), FItemAmount(UFPMaterial_Rivets::StaticClass(),36)},{BaseHub5, UHWWorksChemistry::StaticClass()},{UHWMakeDPUDrum::StaticClass()},145);
 GetMutableDefault<UHWWorksHandling>()->Setup(TEXT("Heavy Handling"),TEXT("The Assembly Gantry builds load handling frames from tension members, gears and bearings."),4,TEXT("P_V3_DPTensionMember"),{FItemAmount(UFPMaterial_Steel::StaticClass(),30), FItemAmount(UFPMaterial_Casing::StaticClass(),8), FItemAmount(UFPMaterial_Coil::StaticClass(),12)},{BaseHub5, UHWWorksControl::StaticClass(), UHWWorksPrecast::StaticClass()},{UHWMakeDPAHandlingFrame::StaticClass()},146);
 GetMutableDefault<UHWWorksRail>()->Setup(TEXT("Rail Freight"),TEXT("Unlocks Rail Service Depot, Rail panel."),4,TEXT("P_V3_DPRailwayWheel"),{FItemAmount(UFPMaterial_DPRail::StaticClass(),15), FItemAmount(UFPMaterial_Steel::StaticClass(),24), FItemAmount(UFPMaterial_Gear::StaticClass(),8)},{UHWWorksWheels::StaticClass(), UHWWorksRoad::StaticClass()},{UHWMakeDPURailassembly::StaticClass(), UHWPlaceDPRailServiceDepot::StaticClass()},147);
 GetMutableDefault<UHWWorksGases>()->Setup(TEXT("Air Separation"),TEXT("Unlocks Pressure Swing Separator, Pressure-swing gas separation."),5,TEXT("P_V3_DPOxygen"),{FItemAmount(UFPMaterial_Tube::StaticClass(),32), FItemAmount(UFPMaterial_DPFilterCloth::StaticClass(),12), FItemAmount(UFPMaterial_Steel::StaticClass(),24)},{BaseHub6, UHWWorksAir::StaticClass()},{UHWMakeDPUSwing::StaticClass(), UHWPlaceDPPressureSwingSeparator::StaticClass()},148);
 GetMutableDefault<UHWWorksConverter>()->Setup(TEXT("Oxygen Steelmaking"),TEXT("Unlocks Steel Converter."),5,TEXT("P_V3_Steel"),{FItemAmount(UFPMaterial_DPPigIron::StaticClass(),24), FItemAmount(UFPMaterial_Steel::StaticClass(),32), FItemAmount(UFPMaterial_Casing::StaticClass(),8)},{UHWWorksGases::StaticClass(), UHWWorksIron::StaticClass()},{UHWPlaceDPSteelConverter::StaticClass()},149);
 GetMutableDefault<UHWWorksFibre>()->Setup(TEXT("Glass Fibre"),TEXT("Unlocks Fibre Bushing."),5,TEXT("P_V3_DPGlassTube"),{FItemAmount(UFPMaterial_DPGlass::StaticClass(),30), FItemAmount(UFPMaterial_Tube::StaticClass(),16), FItemAmount(UFPProduct_Wire::StaticClass(),60)},{BaseHub6, UHWWorksGlass::StaticClass()},{UHWPlaceDPFibreBushing::StaticClass()},150);
 GetMutableDefault<UHWWorksOil>()->Setup(TEXT("Vacuum Distillation"),TEXT("Unlocks Vacuum Column, Rubber Calender, Wash atmospheric residue, Vacuum distillation of washed residue."),5,TEXT("P_V3_DPDiesel"),{FItemAmount(UFPMaterial_Tube::StaticClass(),40), FItemAmount(UFPMaterial_Steel::StaticClass(),30), FItemAmount(UFPMaterial_Casing::StaticClass(),10)},{BaseHub6, UHWWorksDrums::StaticClass()},{UHWMakeDPCDesalt::StaticClass(), UHWMakeDPCDistill::StaticClass(), UHWPlaceDPFractionatingColumn::StaticClass(), UHWPlaceDPRubberCalender::StaticClass()},151);
 GetMutableDefault<UHWWorksPrinted>()->Setup(TEXT("Printed Electronics"),TEXT("Unlocks Etching Line, Electrolytic Recovery Cell, Copper clad relay substrate, Etched relay substrate."),5,TEXT("P_V3_DPCladPanel"),{FItemAmount(UFPMaterial_Coil::StaticClass(),12), FItemAmount(UFPProduct_Wire::StaticClass(),80), FItemAmount(UFPMaterial_Sheet::StaticClass(),36)},{BaseHub6, UHWWorksControl::StaticClass(), UHWWorksPaper::StaticClass()},{UHWMakeDPACladPanel::StaticClass(), UHWMakeDPAEtchPanel::StaticClass(), UHWPlaceDPEtchingLine::StaticClass(), UHWPlaceDPElectrolyticRecoveryCell::StaticClass()},152);
 GetMutableDefault<UHWVeinMetals>()->Setup(TEXT("Sulphide Metallurgy"),TEXT("Separate silver-bearing galena and sphalerite from heavy sand or quartz veins. Cast counterweights, draw brass stock and coat electrical contacts."),5,TEXT("P_V3_MixedSulphides"),{FItemAmount(UFPMaterial_BlackSand::StaticClass(),12), FItemAmount(UFPMaterial_Core::StaticClass(),4), FItemAmount(UFPMaterial_Gauze::StaticClass(),8)},{BaseHub6},{UHWMakeMineVein::StaticClass(), UHWMakeVeinSand::StaticClass(), UHWMakeVeinSplit::StaticClass(), UHWMakeVeinLead::StaticClass(), UHWMakeVeinZinc::StaticClass(), UHWMakeVeinBrass::StaticClass(), UHWMakeVeinValve::StaticClass(), UHWMakeVeinShell::StaticClass(), UHWMakeVeinContact::StaticClass(), UHWMakeVeinBallast::StaticClass(), UHWMakeVeinHoist::StaticClass(), UHWMakeVeinPanel::StaticClass(), UHWMakeVeinLiner::StaticClass(), UHWMakeVeinScreen::StaticClass()},153);
 GetMutableDefault<UHWWorkshopDrives>()->Setup(TEXT("Field Tooling 1"),TEXT("Advanced field tooling unlocks additional portable workshop recipes. The shared pool supports eight stands."),9,TEXT("P_V3_Servoboard"),{FItemAmount(UFPMaterial_Servoboard::StaticClass(),1), FItemAmount(UFPMaterial_Bearingset::StaticClass(),2), FItemAmount(UFPProduct_SAMFluctuator::StaticClass(),1)},{BaseHub10},{UHWMakeFieldDPARepairKit::StaticClass(), UHWMakeFieldDPUSurveytools::StaticClass(), UHWMakeFieldGritBond::StaticClass()},154);
 GetMutableDefault<UHWHub18>()->Setup(TEXT("First heat"),TEXT("Set the Sample Crusher to Crushed Siderite. Run two batches to unlock the Crucible Furnace."),1,TEXT("P_V3_Iron"),{FItemAmount(UFPMaterial_Crush::StaticClass(),6)},{},{UHWMakeFieldIron::StaticClass(), UHWPlaceFieldFurnace::StaticClass()},155);
 GetMutableDefault<UHWHub19>()->Setup(TEXT("Press tooling"),TEXT("Smelt six Crushed Siderite in the Crucible Furnace to make the billets for the Workshop Press."),1,TEXT("P_V3_Spindle"),{FItemAmount(UFPMaterial_Iron::StaticClass(),4)},{},{UHWMakeFieldSheet::StaticClass(), UHWMakeFieldChannel::StaticClass(), UHWMakeFieldSpindle::StaticClass(), UHWMakeFieldGear::StaticClass(), UHWMakeFieldFlywheel::StaticClass(), UHWMakeFieldRivets::StaticClass(), UHWMakeFieldBar::StaticClass(), UHWMakeFieldPlate::StaticClass(), UHWMakeFieldBlankPlate::StaticClass(), UHWMakeFieldOrder::StaticClass(), UHWMakeFieldTools::StaticClass(), UHWPlaceFieldPress::StaticClass()},156);
 GetMutableDefault<UHWHub20>()->Setup(TEXT("Sample preparation"),TEXT("Place a Field Drill beside a siderite deposit. Collect the ore for the sample crusher upgrade."),1,TEXT("P_V3_Crush"),{FItemAmount(UFPMaterial_Siderite::StaticClass(),4)},{},{UHWMakeFieldCrush::StaticClass(), UHWMakeFieldCutCore::StaticClass(), UHWPlaceFieldCrusher::StaticClass()},157);
}
static void HWSetupCatalogue1600()
{
 GetMutableDefault<UHWHub21>()->Setup(TEXT("Copper service"),TEXT("Use the Workshop Press. Roll six iron billets into sheet and press two more into rivets."),1,TEXT("P_V3_Sheet"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPMaterial_Rivets::StaticClass(),8)},{},{UHWMakeFieldCopperBreak::StaticClass(), UHWMakeFieldCopper::StaticClass(), UHWMakeFieldWireRod::StaticClass(), UHWMakeFieldWire::StaticClass(), UHWMakeFieldCable::StaticClass()},158);
 GetMutableDefault<UHWHub22>()->Setup(TEXT("Mineral preparation"),TEXT("Press iron billets into spindles. Crush and smelt chalcopyrite, then press the copper into rod and draw wire."),1,TEXT("P_V3_Gear"),{FItemAmount(UFPMaterial_Spindle::StaticClass(),4), FItemAmount(UFPProduct_Wire::StaticClass(),12)},{},{UHWMakeFieldMeal::StaticClass(), UHWMakeFieldMix::StaticClass()},159);
 GetMutableDefault<UHWHub23>()->Setup(TEXT("Factory floor"),TEXT("Crush chalk and press the meal into concrete. Press iron billets into gears and wire into cable."),1,TEXT("P_V3_Channel"),{FItemAmount(UFPMaterial_Gear::StaticClass(),4), FItemAmount(UFPProduct_Cement::StaticClass(),10), FItemAmount(UFPProduct_Cable::StaticClass(),8)},{},{UHWMakeCrush::StaticClass(), UHWMakeSheet::StaticClass(), UHWMakeChannel::StaticClass(), UHWMakeSpindle::StaticClass(), UHWMakeGear::StaticClass(), UHWMakeFlywheel::StaticClass(), UHWMakeRivets::StaticClass(), UHWMakeMeal::StaticClass(), UHWMakeWireRod::StaticClass(), UHWMakeCopperBreak::StaticClass(), UHWMakeCutCore::StaticClass(), UHWPlaceBreaker::StaticClass(), UHWPlaceHearth::StaticClass(), UHWPlaceRollstand::StaticClass(), UHWPlaceToolbench::StaticClass(), UHWPlaceFittingtable::StaticClass()},160);
}
#include "Foundations.inl"
#include "Dispatch.inl"
static void HWStockBatch0(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Schematic_StartingRecipes.Schematic_StartingRecipes_C"), UHWHub0::StaticClass());
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-1.Schematic_1-1_C"), UHWHub2::StaticClass(), {FItemAmount(UFPMaterial_Sheet::StaticClass(),30), FItemAmount(UFPMaterial_Channel::StaticClass(),20), FItemAmount(UFPProduct_Cement::StaticClass(),60)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-2.Schematic_1-2_C"), UHWHub1::StaticClass(), {FItemAmount(UFPMaterial_Sheet::StaticClass(),40), FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPMaterial_CuRod::StaticClass(),20)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-3.Schematic_1-3_C"), UHWHub11::StaticClass(), {FItemAmount(UFPMaterial_Core::StaticClass(),3), FItemAmount(UFPMaterial_Spindle::StaticClass(),10), FItemAmount(UFPMaterial_CuRod::StaticClass(),12), FItemAmount(UFPMaterial_Rivets::StaticClass(),24)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-1.Schematic_2-1_C"), UHWHub3::StaticClass(), {FItemAmount(UFPMaterial_Trestle::StaticClass(),6), FItemAmount(UFPMaterial_Casing::StaticClass(),6), FItemAmount(UFPMaterial_Flywheel::StaticClass(),8), FItemAmount(UFPMaterial_Loom::StaticClass(),4)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-2.Schematic_2-2_C"), nullptr, {FItemAmount(UFPProduct_IronScrew::StaticClass(),40), FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPProduct_Cable::StaticClass(),20)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-5.Schematic_2-5_C"), nullptr, {FItemAmount(UFPProduct_Cement::StaticClass(),80), FItemAmount(UFPMaterial_Channel::StaticClass(),12), FItemAmount(UFPProduct_Wire::StaticClass(),120), FItemAmount(UFPProduct_IronPlate::StaticClass(),40)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-2.Schematic_3-2_C"), UHWHub14::StaticClass(), {FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),20), FItemAmount(UFPMaterial_Drum::StaticClass(),6), FItemAmount(UFPMaterial_Channel::StaticClass(),30)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-1.Schematic_3-1_C"), UHWHub12::StaticClass(), {FItemAmount(UFPProduct_Rotor::StaticClass(),20), FItemAmount(UFPMaterial_Sumppack::StaticClass(),4), FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),30), FItemAmount(UFPProduct_Cable::StaticClass(),60)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-4.Schematic_3-4_C"), UHWHub4::StaticClass(), {FItemAmount(UFPProduct_ModularFrame::StaticClass(),20), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),80), FItemAmount(UFPProduct_Rotor::StaticClass(),20), FItemAmount(UFPMaterial_Jig::StaticClass(),3)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-3.Schematic_3-3_C"), UHWHub13::StaticClass(), {FItemAmount(UFPProduct_ModularFrame::StaticClass(),15), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),4), FItemAmount(UFPProduct_Rotor::StaticClass(),25)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-1.Schematic_4-1_C"), UHWHub5::StaticClass(), {FItemAmount(UFPProduct_SteelPipe::StaticClass(),60), FItemAmount(UFPMaterial_Bearingset::StaticClass(),12), FItemAmount(UFPProduct_ModularFrame::StaticClass(),30), FItemAmount(UFPMaterial_Contact::StaticClass(),24), FItemAmount(UFPMaterial_Loom::StaticClass(),4)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-3.Schematic_4-3_C"), nullptr, {FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),20), FItemAmount(UFPMaterial_Coil::StaticClass(),40), FItemAmount(UFPMaterial_Switchblock::StaticClass(),12), FItemAmount(UFPMaterial_Rack::StaticClass(),2)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-4.Schematic_4-4_C"), nullptr, {FItemAmount(UFPProduct_SteelPipe::StaticClass(),70), FItemAmount(UFPMaterial_Tube::StaticClass(),80), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),20)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-5.Schematic_4-5_C"), nullptr, {FItemAmount(UFPProduct_ModularFrame::StaticClass(),32), FItemAmount(UFPProduct_SteelPlate::StaticClass(),40), FItemAmount(UFPMaterial_Escapement::StaticClass(),8), FItemAmount(UFPProduct_Cable::StaticClass(),120), FItemAmount(UFPMaterial_Jig::StaticClass(),4)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-3.Schematic_5-3_C"), nullptr, {FItemAmount(UFPProduct_SteelPlate::StaticClass(),100), FItemAmount(UFPMaterial_Bearingset::StaticClass(),16), FItemAmount(UFPProduct_SteelPipe::StaticClass(),50)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-1.Schematic_5-1_C"), UHWHub6::StaticClass(), {FItemAmount(UFPProduct_Motor::StaticClass(),30), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),50), FItemAmount(UFPMaterial_Sumppack::StaticClass(),8), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),10), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),32), FItemAmount(UFPMaterial_LeafChain::StaticClass(),16), FItemAmount(UFPMaterial_Liner::StaticClass(),6)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-4.Schematic_5-4_C"), UHWHub15::StaticClass(), {FItemAmount(UFPProduct_Plastic::StaticClass(),160), FItemAmount(UFPProduct_SteelPipe::StaticClass(),40), FItemAmount(UFPMaterial_Valvechest::StaticClass(),10)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-2.Schematic_5-2_C"), UHWHub7::StaticClass(), {FItemAmount(UFPProduct_ModularFrame::StaticClass(),60), FItemAmount(UFPProduct_Motor::StaticClass(),30), FItemAmount(UFPProduct_CircuitBoard::StaticClass(),24), FItemAmount(UFPMaterial_Manifold::StaticClass(),10), FItemAmount(UFPMaterial_Rack::StaticClass(),4)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-5.Schematic_5-5_C"), nullptr, {FItemAmount(UFPProduct_Motor::StaticClass(),40), FItemAmount(UFPProduct_Rubber::StaticClass(),80), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),12), FItemAmount(UFPMaterial_Valvechest::StaticClass(),12)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-1.Schematic_6-1_C"), nullptr, {FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),50), FItemAmount(UFPProduct_Rubber::StaticClass(),120), FItemAmount(UFPMaterial_Governor::StaticClass(),8)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-3.Schematic_6-3_C"), nullptr, {FItemAmount(UFPProduct_Motor::StaticClass(),60), FItemAmount(UFPProduct_SteelPlate::StaticClass(),240), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),12), FItemAmount(UFPMaterial_Bearingset::StaticClass(),48), FItemAmount(UFPMaterial_Sheave::StaticClass(),24), FItemAmount(UFPMaterial_HaulRope::StaticClass(),60)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-5.Schematic_6-5_C"), nullptr, {FItemAmount(UFPProduct_Plastic::StaticClass(),120), FItemAmount(UFPProduct_Rubber::StaticClass(),120), FItemAmount(UFPMaterial_Manifold::StaticClass(),24)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-7.Schematic_6-7_C"), nullptr, {FItemAmount(UFPProduct_Computer::StaticClass(),20), FItemAmount(UFPProduct_SteelPipe::StaticClass(),80), FItemAmount(UFPMaterial_Triprelay::StaticClass(),20), FItemAmount(UFPMaterial_Rack::StaticClass(),3)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-6.Schematic_6-6_C"), nullptr, {FItemAmount(UFPProduct_Computer::StaticClass(),24), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),30), FItemAmount(UFPMaterial_Surveyroll::StaticClass(),40)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-1.Schematic_7-1_C"), UHWHub8::StaticClass(), {FItemAmount(UFPProduct_Computer::StaticClass(),30), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),40), FItemAmount(UFPMaterial_Tractionunit::StaticClass(),10), FItemAmount(UFPMaterial_Pressurebed::StaticClass(),40), FItemAmount(UFPMaterial_DrivePack::StaticClass(),8)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-2.Schematic_7-2_C"), nullptr, {FItemAmount(UFPProduct_AluminumPlate::StaticClass(),150), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),100), FItemAmount(UFPMaterial_Bearingset::StaticClass(),60)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-5.Schematic_7-5_C"), nullptr, {FItemAmount(UFPProduct_AluminumCasing::StaticClass(),100), FItemAmount(UFPProduct_Computer::StaticClass(),60), FItemAmount(UFPMaterial_Sightpack::StaticClass(),20), FItemAmount(UFPMaterial_Triprelay::StaticClass(),48), FItemAmount(UFPMaterial_Rack::StaticClass(),6)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-4.Schematic_7-4_C"), nullptr, {FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),24), FItemAmount(UFPProduct_AluminumPlate::StaticClass(),80), FItemAmount(UFPProduct_Motor::StaticClass(),50), FItemAmount(UFPMaterial_Sightpack::StaticClass(),12)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-2.Schematic_8-2_C"), UHWHub9::StaticClass(), {FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),32), FItemAmount(UFPProduct_AluminumCasing::StaticClass(),150), FItemAmount(UFPMaterial_Jacket::StaticClass(),12), FItemAmount(UFPMaterial_Heatstack::StaticClass(),12)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-1.Schematic_8-1_C"), UHWHub16::StaticClass(), {FItemAmount(UFPProduct_ComputerSuper::StaticClass(),24), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),50), FItemAmount(UFPMaterial_Compressor::StaticClass(),24), FItemAmount(UFPMaterial_Triprelay::StaticClass(),60)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-4.Schematic_8-4_C"), nullptr, {FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),20), FItemAmount(UFPProduct_ComputerSuper::StaticClass(),24), FItemAmount(UFPMaterial_Coldhead::StaticClass(),10)});
}
static void HWStockBatch32(HWFoundations::FBatch& StockChanges, UClass* BaseWater, UClass* BaseDesc_NitrogenGas_C)
{
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-5.Schematic_8-5_C"), nullptr, {FItemAmount(UFPProduct_MotorLightweight::StaticClass(),20), FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),20), FItemAmount(UFPMaterial_Linecondenser::StaticClass(),6)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-1.Schematic_9-1_C"), UHWHub10::StaticClass(), {FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),32), FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),75), FItemAmount(UFPMaterial_Linecondenser::StaticClass(),12), FItemAmount(UFPMaterial_Mirror::StaticClass(),12)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-2.Schematic_9-2_C"), UHWHub17::StaticClass(), {FItemAmount(UFPProduct_TimeCrystal::StaticClass(),24), FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),100), FItemAmount(UFPMaterial_Servodrive::StaticClass(),12), FItemAmount(UFPProduct_ComputerSuper::StaticClass(),40), FItemAmount(UFPMaterial_Rack::StaticClass(),8)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-3.Schematic_9-3_C"), nullptr, {FItemAmount(UFPProduct_TemporalProcessor::StaticClass(),20), FItemAmount(UFPProduct_TimeCrystal::StaticClass(),20), FItemAmount(UFPMaterial_Servoboard::StaticClass(),24)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-4.Schematic_9-4_C"), nullptr, {FItemAmount(UFPProduct_QuantumOscillator::StaticClass(),24), FItemAmount(UFPProduct_MotorLightweight::StaticClass(),25), FItemAmount(UFPMaterial_Slewframe::StaticClass(),12)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-5.Schematic_9-5_C"), nullptr, {FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),250), FItemAmount(UFPProduct_AluminumPlate::StaticClass(),400), FItemAmount(UFPMaterial_Servodrive::StaticClass(),20)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotIron.Recipe_IngotIron_C"), {FItemAmount(UFPMaterial_Crush::StaticClass(),3)}, 3.0f, {FItemAmount(UFPMaterial_Iron::StaticClass(),2)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_IronPlate.Recipe_IronPlate_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2)}, 6.0f, {FItemAmount(UFPProduct_IronPlate::StaticClass(),3)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_IronPlateReinforced.Recipe_IronPlateReinforced_C"), {FItemAmount(UFPProduct_IronPlate::StaticClass(),4), FItemAmount(UFPMaterial_Rivets::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_Rotor.Recipe_Rotor_C"), {FItemAmount(UFPMaterial_Spindle::StaticClass(),2), FItemAmount(UFPMaterial_Gear::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_ModularFrame.Recipe_ModularFrame_C"), {FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotSteel.Recipe_IngotSteel_C"), {FItemAmount(UFPMaterial_Crush::StaticClass(),3), FItemAmount(UFPMaterial_Coke::StaticClass(),2)}, 4.0f, {FItemAmount(UFPProduct_SteelIngot::StaticClass(),3)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_Stator.Recipe_Stator_C"), {FItemAmount(UFPMaterial_Armoured::StaticClass(),1), FItemAmount(UFPProduct_SteelPipe::StaticClass(),2)}, 12.0f, {FItemAmount(UFPProduct_Stator::StaticClass(),1)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_Motor.Recipe_Motor_C"), {FItemAmount(UFPProduct_Rotor::StaticClass(),2), FItemAmount(UFPMaterial_Fieldcage::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_CircuitBoard.Recipe_CircuitBoard_C"), {FItemAmount(UFPMaterial_Switchblock::StaticClass(),1), FItemAmount(UFPMaterial_EtchedPanel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_ModularFrameHeavy.Recipe_ModularFrameHeavy_C"), {FItemAmount(UFPProduct_ModularFrame::StaticClass(),4), FItemAmount(UFPProduct_SteelPipe::StaticClass(),8), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),4), FItemAmount(UFPMaterial_Trestle::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_Computer.Recipe_Computer_C"), {FItemAmount(UFPProduct_CircuitBoard::StaticClass(),3), FItemAmount(UFPProduct_Cable::StaticClass(),6), FItemAmount(UFPMaterial_CleanWafer::StaticClass(),2), FItemAmount(UFPMaterial_Tripplate::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_HeatSink.Recipe_HeatSink_C"), {FItemAmount(UFPProduct_AluminumPlate::StaticClass(),4), FItemAmount(UFPMaterial_Ribbon::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_RadioControlUnit.Recipe_RadioControlUnit_C"), {FItemAmount(UFPProduct_AluminumCasing::StaticClass(),16), FItemAmount(UFPMaterial_Interferometer::StaticClass(),1), FItemAmount(UFPProduct_Computer::StaticClass(),2), FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Blender/Recipe_CoolingSystem.Recipe_CoolingSystem_C"), {FItemAmount(UFPProduct_AluminumPlateReinforced::StaticClass(),2), FItemAmount(UFPMaterial_Seal::StaticClass(),4), FItemAmount(BaseWater,5000), FItemAmount(BaseDesc_NitrogenGas_C,20000)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Blender/Recipe_FusedModularFrame.Recipe_FusedModularFrame_C"), {FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),1), FItemAmount(UFPMaterial_Jacket::StaticClass(),1), FItemAmount(UFPProduct_AluminumCasing::StaticClass(),14), FItemAmount(BaseDesc_NitrogenGas_C,25000)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_MotorTurbo.Recipe_MotorTurbo_C"), {FItemAmount(UFPProduct_CoolingSystem::StaticClass(),2), FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),1), FItemAmount(UFPProduct_Motor::StaticClass(),3), FItemAmount(UFPMaterial_Coldhead::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_ComputerSuper.Recipe_ComputerSuper_C"), {FItemAmount(UFPProduct_Computer::StaticClass(),3), FItemAmount(UFPProduct_CircuitBoardHighSpeed::StaticClass(),2), FItemAmount(UFPProduct_HighSpeedConnector::StaticClass(),2), FItemAmount(UFPMaterial_Triprelay::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_SAMFluctuator.Recipe_SAMFluctuator_C"), {FItemAmount(UFPProduct_SAMIngot::StaticClass(),6), FItemAmount(UFPMaterial_Coil::StaticClass(),1), FItemAmount(UFPProduct_SteelPipe::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/QuantumEncoder/Recipe_SuperpositionOscillator.Recipe_SuperpositionOscillator_C"), {FItemAmount(UFPProduct_DarkMatter::StaticClass(),6), FItemAmount(UFPMaterial_Servoboard::StaticClass(),1), FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),1), FItemAmount(UFPProduct_QuantumEnergy::StaticClass(),25000)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_1.Recipe_SpaceElevatorPart_1_C"), {FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),1), FItemAmount(UFPProduct_Rotor::StaticClass(),1)}, 20.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_2.Recipe_SpaceElevatorPart_2_C"), {FItemAmount(UFPProduct_ModularFrame::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_3.Recipe_SpaceElevatorPart_3_C"), {FItemAmount(UFPProduct_Stator::StaticClass(),1), FItemAmount(UFPMaterial_Switchblock::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_4.Recipe_SpaceElevatorPart_4_C"), {FItemAmount(UFPProduct_Motor::StaticClass(),2), FItemAmount(UFPProduct_SpaceElevatorPart_1::StaticClass(),2), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),1), FItemAmount(UFPProduct_Rubber::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_5.Recipe_SpaceElevatorPart_5_C"), {FItemAmount(UFPProduct_SpaceElevatorPart_3::StaticClass(),3), FItemAmount(UFPProduct_Computer::StaticClass(),1), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),1), FItemAmount(UFPMaterial_Triprelay::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_6.Recipe_SpaceElevatorPart_6_C"), {FItemAmount(UFPProduct_SpaceElevatorPart_2::StaticClass(),4), FItemAmount(UFPProduct_ElectromagneticControlRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_7.Recipe_SpaceElevatorPart_7_C"), {FItemAmount(UFPProduct_SpaceElevatorPart_5::StaticClass(),1), FItemAmount(UFPProduct_ComputerSuper::StaticClass(),1)}, 0.0f, {});
}
static void HWStockBatch64(HWFoundations::FBatch& StockChanges, UClass* BaseWater, UClass* BaseBP_ItemDescriptorPortableMiner_C)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_8.Recipe_SpaceElevatorPart_8_C"), {FItemAmount(UFPProduct_SpaceElevatorPart_4::StaticClass(),4), FItemAmount(UFPProduct_MotorLightweight::StaticClass(),1), FItemAmount(UFPMaterial_Tractionunit::StaticClass(),1), FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_9.Recipe_SpaceElevatorPart_9_C"), {FItemAmount(UFPProduct_CopperDust::StaticClass(),160), FItemAmount(UFPProduct_PressureConversionCube::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_10.Recipe_SpaceElevatorPart_10_C"), {FItemAmount(UFPProduct_SpaceElevatorPart_7::StaticClass(),1), FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),60), FItemAmount(BaseWater,20000)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_11.Recipe_SpaceElevatorPart_11_C"), {FItemAmount(UFPProduct_SpaceElevatorPart_8::StaticClass(),1), FItemAmount(UFPProduct_SingularityCell::StaticClass(),3), FItemAmount(UFPProduct_QuantumOscillator::StaticClass(),1), FItemAmount(UFPMaterial_Skyrudder::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_12.Recipe_SpaceElevatorPart_12_C"), {FItemAmount(UFPProduct_SpaceElevatorPart_6::StaticClass(),1), FItemAmount(UFPProduct_TemporalProcessor::StaticClass(),1), FItemAmount(UFPProduct_QuantumOscillator::StaticClass(),1), FItemAmount(UFPProduct_QuantumEnergy::StaticClass(),20000)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_MinerMk1.Recipe_MinerMk1_C"), {FItemAmount(BaseBP_ItemDescriptorPortableMiner_C,1), FItemAmount(UFPProduct_Cement::StaticClass(),8), FItemAmount(UFPMaterial_Spindle::StaticClass(),4), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StorageContainerMk1.Recipe_StorageContainerMk1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),6), FItemAmount(UFPMaterial_Channel::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorAttachmentSplitter.Recipe_ConveyorAttachmentSplitter_C"), {FItemAmount(UFPMaterial_Gear::StaticClass(),1), FItemAmount(UFPMaterial_TapBox::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorAttachmentMerger.Recipe_ConveyorAttachmentMerger_C"), {FItemAmount(UFPMaterial_Idler::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/TowTruck/Recipe_SpaceElevator.Recipe_SpaceElevator_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),320), FItemAmount(UFPMaterial_Trestle::StaticClass(),16), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),4), FItemAmount(UFPProduct_Wire::StaticClass(),600)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ResourceSink.Recipe_ResourceSink_C"), {FItemAmount(UFPMaterial_Gear::StaticClass(),6), FItemAmount(UFPProduct_Cement::StaticClass(),24), FItemAmount(UFPMaterial_Sheet::StaticClass(),12), FItemAmount(UFPProduct_Cable::StaticClass(),16)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_GeneratorCoal.Recipe_GeneratorCoal_C"), {FItemAmount(UFPMaterial_Turbine::StaticClass(),1), FItemAmount(UFPMaterial_Sumppack::StaticClass(),1), FItemAmount(UFPMaterial_Drum::StaticClass(),1), FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),10), FItemAmount(UFPMaterial_TapBox::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_WaterPump.Recipe_WaterPump_C"), {FItemAmount(UFPMaterial_Liftpump::StaticClass(),2), FItemAmount(UFPMaterial_Gauze::StaticClass(),6), FItemAmount(UFPMaterial_Trestle::StaticClass(),2), FItemAmount(UFPMaterial_TapBox::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipelinePump.Recipe_PipelinePump_C"), {FItemAmount(UFPMaterial_Liftpump::StaticClass(),1), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),1), FItemAmount(UFPMaterial_TapBox::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipeStorageTank.Recipe_PipeStorageTank_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),8), FItemAmount(UFPMaterial_Tube::StaticClass(),2), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_MinerMk2.Recipe_MinerMk2_C"), {FItemAmount(BaseBP_ItemDescriptorPortableMiner_C,2), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),8), FItemAmount(UFPMaterial_Girder::StaticClass(),4), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),2), FItemAmount(UFPMaterial_Axlebox::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Vehicle/Recipe_Tractor.Recipe_Tractor_C"), {FItemAmount(UFPMaterial_Drum::StaticClass(),2), FItemAmount(UFPProduct_ModularFrame::StaticClass(),3), FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),6), FItemAmount(UFPMaterial_Gear::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_TruckStation.Recipe_TruckStation_C"), {FItemAmount(UFPMaterial_Cablehoist::StaticClass(),2), FItemAmount(UFPProduct_ModularFrame::StaticClass(),10), FItemAmount(UFPMaterial_Idler::StaticClass(),4), FItemAmount(UFPMaterial_TapBox::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerStorageMk1.Recipe_PowerStorageMk1_C"), {FItemAmount(UFPMaterial_Coil::StaticClass(),12), FItemAmount(UFPMaterial_Magnet::StaticClass(),6), FItemAmount(UFPMaterial_TapBox::StaticClass(),6), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipe_PipeHyperStart.Recipe_PipeHyperStart_C"), {FItemAmount(UFPMaterial_Checkvalve::StaticClass(),2), FItemAmount(UFPMaterial_Bearingset::StaticClass(),2), FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPProduct_SteelPipe::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_BlueprintDesigner.Recipe_BlueprintDesigner_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),8), FItemAmount(UFPMaterial_Escapement::StaticClass(),2), FItemAmount(UFPProduct_ModularFrame::StaticClass(),6), FItemAmount(UFPProduct_Cement::StaticClass(),60)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_OilPump.Recipe_OilPump_C"), {FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),2), FItemAmount(UFPMaterial_Sumppack::StaticClass(),2), FItemAmount(UFPMaterial_Girder::StaticClass(),8), FItemAmount(UFPMaterial_PackingRing::StaticClass(),4), FItemAmount(UFPProduct_Cable::StaticClass(),20)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_GeneratorFuel.Recipe_GeneratorFuel_C"), {FItemAmount(UFPMaterial_Turbine::StaticClass(),3), FItemAmount(UFPMaterial_Governor::StaticClass(),1), FItemAmount(UFPMaterial_Manifold::StaticClass(),2), FItemAmount(UFPMaterial_Girder::StaticClass(),8), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),30), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_IndustrialTank.Recipe_IndustrialTank_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),4), FItemAmount(UFPMaterial_StripCoil::StaticClass(),6), FItemAmount(UFPMaterial_Valvechest::StaticClass(),2), FItemAmount(UFPProduct_Plastic::StaticClass(),12), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StorageContainerMk2.Recipe_StorageContainerMk2_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),4), FItemAmount(UFPMaterial_StripCoil::StaticClass(),8), FItemAmount(UFPMaterial_Idler::StaticClass(),4), FItemAmount(UFPMaterial_Trestle::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/Train/Station/Recipe_TrainStation.Recipe_TrainStation_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),10), FItemAmount(UFPMaterial_TapBox::StaticClass(),12), FItemAmount(UFPMaterial_Governor::StaticClass(),1), FItemAmount(UFPProduct_Plastic::StaticClass(),20), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),12)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/Train/Station/Recipe_TrainDockingStation.Recipe_TrainDockingStation_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),6), FItemAmount(UFPMaterial_TapBox::StaticClass(),4), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),2), FItemAmount(UFPMaterial_Idler::StaticClass(),4), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/Train/Station/Recipe_TrainDockingStationLiquid.Recipe_TrainDockingStationLiquid_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),6), FItemAmount(UFPMaterial_TapBox::StaticClass(),4), FItemAmount(UFPMaterial_Manifold::StaticClass(),1), FItemAmount(UFPMaterial_Valvechest::StaticClass(),2), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Vehicle/Train/Recipe_Locomotive.Recipe_Locomotive_C"), {FItemAmount(UFPMaterial_Wheelset::StaticClass(),4), FItemAmount(UFPMaterial_Girder::StaticClass(),4), FItemAmount(UFPMaterial_Motor::StaticClass(),4), FItemAmount(UFPProduct_Rubber::StaticClass(),8), FItemAmount(UFPMaterial_TapBox::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Vehicle/Train/Recipe_FreightWagon.Recipe_FreightWagon_C"), {FItemAmount(UFPMaterial_Wheelset::StaticClass(),4), FItemAmount(UFPMaterial_Girder::StaticClass(),4), FItemAmount(UFPMaterial_StripCoil::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Vehicle/Recipe_Truck.Recipe_Truck_C"), {FItemAmount(UFPMaterial_Axlebox::StaticClass(),6), FItemAmount(UFPMaterial_Motor::StaticClass(),3), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),8), FItemAmount(UFPMaterial_StripCoil::StaticClass(),8), FItemAmount(UFPProduct_Rubber::StaticClass(),20)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_BlueprintDesigner_Mk2.Recipe_BlueprintDesigner_Mk2_C"), {FItemAmount(UFPProduct_Computer::StaticClass(),6), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),6), FItemAmount(UFPMaterial_Surveyroll::StaticClass(),6), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),2), FItemAmount(UFPProduct_Cement::StaticClass(),50)}, 0.0f, {});
}
static void HWStockBatch96(HWFoundations::FBatch& StockChanges, UClass* BaseWater, UClass* BaseDesc_Battery_C, UClass* BaseBP_ItemDescriptorPortableMiner_C)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipelinePumpMK2.Recipe_PipelinePumpMK2_C"), {FItemAmount(UFPMaterial_Manifold::StaticClass(),1), FItemAmount(UFPProduct_Motor::StaticClass(),1), FItemAmount(UFPMaterial_PackingRing::StaticClass(),2), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_FrackingSmasher.Recipe_FrackingSmasher_C"), {FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),6), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),12), FItemAmount(UFPMaterial_Compressor::StaticClass(),6), FItemAmount(UFPMaterial_Pressurebed::StaticClass(),6), FItemAmount(UFPProduct_AluminumPlate::StaticClass(),32)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_DroneStation.Recipe_DroneStation_C"), {FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),12), FItemAmount(UFPProduct_AluminumPlate::StaticClass(),30), FItemAmount(UFPMaterial_Sightpack::StaticClass(),2), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),2), FItemAmount(UFPMaterial_Idler::StaticClass(),4), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_DroneTransport.Recipe_DroneTransport_C"), {FItemAmount(UFPMaterial_Motor::StaticClass(),4), FItemAmount(UFPMaterial_Sightpack::StaticClass(),2), FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),1), FItemAmount(UFPProduct_AluminumPlate::StaticClass(),8), FItemAmount(UFPMaterial_Jig::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_GeneratorNuclear.Recipe_GeneratorNuclear_C"), {FItemAmount(UFPMaterial_Turbine::StaticClass(),6), FItemAmount(UFPProduct_ComputerSuper::StaticClass(),8), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),16), FItemAmount(UFPMaterial_Pressurebed::StaticClass(),12), FItemAmount(UFPMaterial_Manifold::StaticClass(),6), FItemAmount(UFPMaterial_DeckPanel::StaticClass(),40)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_MinerMk3.Recipe_MinerMk3_C"), {FItemAmount(BaseBP_ItemDescriptorPortableMiner_C,3), FItemAmount(UFPProduct_ComputerSuper::StaticClass(),4), FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),8), FItemAmount(UFPMaterial_Tractionunit::StaticClass(),3), FItemAmount(UFPMaterial_Axlebox::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_BlueprintDesigner_Mk3.Recipe_BlueprintDesigner_Mk3_C"), {FItemAmount(UFPProduct_TemporalProcessor::StaticClass(),6), FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),12), FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),60), FItemAmount(UFPMaterial_Servoboard::StaticClass(),4), FItemAmount(UFPMaterial_Interferometer::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorLiftMk1.Recipe_ConveyorLiftMk1_C"), {FItemAmount(UFPProduct_IronPlate::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorLiftMk2.Recipe_ConveyorLiftMk2_C"), {FItemAmount(UFPMaterial_Strap::StaticClass(),2), FItemAmount(UFPMaterial_Idler::StaticClass(),1), FItemAmount(UFPMaterial_Gear::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorBeltMk3.Recipe_ConveyorBeltMk3_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),2), FItemAmount(UFPMaterial_Idler::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorLiftMk3.Recipe_ConveyorLiftMk3_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),2), FItemAmount(UFPMaterial_Idler::StaticClass(),1), FItemAmount(UFPMaterial_Bearingset::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorLiftMk4.Recipe_ConveyorLiftMk4_C"), {FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),1), FItemAmount(UFPMaterial_Idler::StaticClass(),1), FItemAmount(UFPMaterial_DriveShaft::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorLiftMk5.Recipe_ConveyorLiftMk5_C"), {FItemAmount(UFPProduct_AluminumPlate::StaticClass(),1), FItemAmount(UFPMaterial_Idler::StaticClass(),1), FItemAmount(UFPMaterial_PackingRing::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorLiftMk6.Recipe_ConveyorLiftMk6_C"), {FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),1), FItemAmount(UFPProduct_TimeCrystal::StaticClass(),1), FItemAmount(UFPMaterial_Idler::StaticClass(),1), FItemAmount(UFPMaterial_Magnet::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_SteelBeam.Recipe_SteelBeam_C"), {FItemAmount(UFPMaterial_Slab::StaticClass(),2)}, 4.0f, {FItemAmount(UFPProduct_SteelPlate::StaticClass(),1)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_SteelPipe.Recipe_SteelPipe_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),3)}, 4.0f, {FItemAmount(UFPProduct_SteelPipe::StaticClass(),2)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorBeltMk4.Recipe_ConveyorBeltMk4_C"), {FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),1), FItemAmount(UFPMaterial_Idler::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Equipment/Recipe_FilterGasMask.Recipe_FilterGasMask_C"), {FItemAmount(UFPProduct_Fabric::StaticClass(),2), FItemAmount(UFPMaterial_ActivatedCarbon::StaticClass(),2), FItemAmount(UFPProduct_IronPlate::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_Battery.Recipe_Battery_C"), {FItemAmount(UFPProduct_SulfuricAcid::StaticClass(),5000), FItemAmount(UFPProduct_AluminaSolution::StaticClass(),4000), FItemAmount(UFPProduct_AluminumCasing::StaticClass(),2), FItemAmount(UFPMaterial_GraphiteRod::StaticClass(),1)}, 6.0f, {FItemAmount(BaseDesc_Battery_C,2), FItemAmount(BaseWater,3000)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_AluminaSolution.Recipe_AluminaSolution_C"), {FItemAmount(UFPProduct_OreBauxite::StaticClass(),12), FItemAmount(UFPMaterial_DigestLiquor::StaticClass(),12000)}, 6.0f, {FItemAmount(UFPProduct_AluminaSolution::StaticClass(),12000), FItemAmount(UFPProduct_Silica::StaticClass(),5)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_AluminumScrap.Recipe_AluminumScrap_C"), {FItemAmount(UFPMaterial_Shale::StaticClass(),2), FItemAmount(UFPProduct_AluminaSolution::StaticClass(),4000)}, 1.0f, {FItemAmount(UFPProduct_AluminumScrap::StaticClass(),6), FItemAmount(UFPMaterial_SpentLiquor::StaticClass(),2000)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_IngotIron.Recipe_Alternate_IngotIron_C"), {FItemAmount(UFPMaterial_Richiron::StaticClass(),6), FItemAmount(UFPMaterial_Copper::StaticClass(),1)}, 8.0f, {FItemAmount(UFPMaterial_Iron::StaticClass(),7)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_IronIngot_Basic.Recipe_Alternate_IronIngot_Basic_C"), {FItemAmount(UFPMaterial_Scrap::StaticClass(),6), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 12.0f, {FItemAmount(UFPMaterial_Iron::StaticClass(),4)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PureIronIngot.Recipe_Alternate_PureIronIngot_C"), {FItemAmount(UFPMaterial_MillScale::StaticClass(),6), FItemAmount(BaseWater,12000)}, 12.0f, {FItemAmount(UFPMaterial_Iron::StaticClass(),4)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_IronIngot_Leached.Recipe_Alternate_IronIngot_Leached_C"), {FItemAmount(UFPMaterial_Grindings::StaticClass(),6), FItemAmount(UFPProduct_SulfuricAcid::StaticClass(),2000)}, 12.0f, {FItemAmount(UFPMaterial_Iron::StaticClass(),6)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_IngotSteel_1.Recipe_Alternate_IngotSteel_1_C"), {FItemAmount(UFPMaterial_Iron::StaticClass(),3), FItemAmount(UFPMaterial_Coke::StaticClass(),2)}, 6.0f, {FItemAmount(UFPProduct_SteelIngot::StaticClass(),4)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_IngotSteel_2.Recipe_Alternate_IngotSteel_2_C"), {FItemAmount(UFPMaterial_Richiron::StaticClass(),4), FItemAmount(UFPProduct_CompactedCoal::StaticClass(),2)}, 8.0f, {FItemAmount(UFPProduct_SteelIngot::StaticClass(),4)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CokeSteelIngot.Recipe_Alternate_CokeSteelIngot_C"), {FItemAmount(UFPMaterial_Crush::StaticClass(),6), FItemAmount(UFPProduct_PetroleumCoke::StaticClass(),4)}, 8.0f, {FItemAmount(UFPProduct_SteelIngot::StaticClass(),6)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelBeam_Molded.Recipe_Alternate_SteelBeam_Molded_C"), {FItemAmount(UFPMaterial_Slab::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),6)}, 12.0f, {FItemAmount(UFPProduct_SteelPlate::StaticClass(),5)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelPipe_Molded.Recipe_Alternate_SteelPipe_Molded_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),6), FItemAmount(UFPProduct_Cement::StaticClass(),3)}, 8.0f, {FItemAmount(UFPProduct_SteelPipe::StaticClass(),5)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelPipe_Iron.Recipe_Alternate_SteelPipe_Iron_C"), {FItemAmount(UFPMaterial_Tube::StaticClass(),8)}, 12.0f, {FItemAmount(UFPProduct_SteelPipe::StaticClass(),3)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CopperAlloyIngot.Recipe_Alternate_CopperAlloyIngot_C"), {FItemAmount(UFPProduct_OreCopper::StaticClass(),6), FItemAmount(UFPMaterial_Scrap::StaticClass(),3)}, 8.0f, {FItemAmount(UFPMaterial_Copper::StaticClass(),8)});
}
static void HWStockBatch128(HWFoundations::FBatch& StockChanges, UClass* BaseWater, UClass* BaseDesc_Battery_C)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PureCopperIngot.Recipe_Alternate_PureCopperIngot_C"), {FItemAmount(UFPMaterial_CopperFlake::StaticClass(),4), FItemAmount(BaseWater,8000)}, 8.0f, {FItemAmount(UFPMaterial_Copper::StaticClass(),3)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_CopperIngot_Tempered.Recipe_Alternate_CopperIngot_Tempered_C"), {FItemAmount(UFPProduct_OreCopper::StaticClass(),6), FItemAmount(UFPMaterial_CarbonBlack::StaticClass(),2)}, 10.0f, {FItemAmount(UFPMaterial_Copper::StaticClass(),8)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_CopperIngot_Leached.Recipe_Alternate_CopperIngot_Leached_C"), {FItemAmount(UFPProduct_OreCopper::StaticClass(),8), FItemAmount(UFPProduct_SulfuricAcid::StaticClass(),4000)}, 12.0f, {FItemAmount(UFPMaterial_Copper::StaticClass(),11)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelCastedPlate.Recipe_Alternate_SteelCastedPlate_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPProduct_SteelIngot::StaticClass(),1)}, 6.0f, {FItemAmount(UFPProduct_IronPlate::StaticClass(),5)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CoatedIronPlate.Recipe_Alternate_CoatedIronPlate_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPProduct_Plastic::StaticClass(),1)}, 8.0f, {FItemAmount(UFPProduct_IronPlate::StaticClass(),8)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_ReinforcedIronPlate_1.Recipe_Alternate_ReinforcedIronPlate_1_C"), {FItemAmount(UFPProduct_IronPlate::StaticClass(),12), FItemAmount(UFPProduct_IronScrew::StaticClass(),36)}, 18.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_BoltedFrame.Recipe_Alternate_BoltedFrame_C"), {FItemAmount(UFPMaterial_Trestle::StaticClass(),2), FItemAmount(UFPProduct_IronScrew::StaticClass(),16)}, 24.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_ModularFrame.Recipe_Alternate_ModularFrame_C"), {FItemAmount(UFPMaterial_Trestle::StaticClass(),2), FItemAmount(UFPProduct_SteelPipe::StaticClass(),8)}, 48.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_ModularFrameHeavy.Recipe_Alternate_ModularFrameHeavy_C"), {FItemAmount(UFPProduct_ModularFrame::StaticClass(),9), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),10), FItemAmount(UFPProduct_SteelPipe::StaticClass(),30), FItemAmount(UFPMaterial_Pressurebed::StaticClass(),2)}, 64.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_HeavyFlexibleFrame.Recipe_Alternate_HeavyFlexibleFrame_C"), {FItemAmount(UFPProduct_ModularFrame::StaticClass(),4), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),3), FItemAmount(UFPProduct_Rubber::StaticClass(),12), FItemAmount(UFPMaterial_Trestle::StaticClass(),2)}, 20.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_FlexibleFramework.Recipe_Alternate_FlexibleFramework_C"), {FItemAmount(UFPProduct_ModularFrame::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),1), FItemAmount(UFPProduct_Rubber::StaticClass(),8)}, 16.0f, {FItemAmount(UFPProduct_SpaceElevatorPart_2::StaticClass(),3)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_AutomatedMiner.Recipe_Alternate_AutomatedMiner_C"), {FItemAmount(UFPMaterial_Spindle::StaticClass(),2), FItemAmount(UFPProduct_SteelPipe::StaticClass(),2)}, 20.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CopperRotor.Recipe_Alternate_CopperRotor_C"), {FItemAmount(UFPMaterial_Spindle::StaticClass(),4), FItemAmount(UFPProduct_CopperSheet::StaticClass(),8)}, 24.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Rotor.Recipe_Alternate_Rotor_C"), {FItemAmount(UFPMaterial_Gear::StaticClass(),2), FItemAmount(UFPProduct_SteelPipe::StaticClass(),1)}, 12.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Stator.Recipe_Alternate_Stator_C"), {FItemAmount(UFPMaterial_Coil::StaticClass(),2), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),18)}, 15.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_HighSpeedWiring.Recipe_Alternate_HighSpeedWiring_C"), {FItemAmount(UFPProduct_Stator::StaticClass(),2), FItemAmount(UFPMaterial_Contact::StaticClass(),8), FItemAmount(UFPProduct_HighSpeedConnector::StaticClass(),1)}, 32.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Motor_1.Recipe_Alternate_Motor_1_C"), {FItemAmount(UFPProduct_Rotor::StaticClass(),5), FItemAmount(UFPMaterial_Fieldcage::StaticClass(),3), FItemAmount(UFPMaterial_Governor::StaticClass(),1), FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),1)}, 40.0f, {FItemAmount(UFPProduct_Motor::StaticClass(),4)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_ElectricMotor.Recipe_Alternate_ElectricMotor_C"), {FItemAmount(UFPMaterial_Fieldcage::StaticClass(),2), FItemAmount(UFPProduct_ElectromagneticControlRod::StaticClass(),1)}, 16.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_TurboMotor_1.Recipe_Alternate_TurboMotor_1_C"), {FItemAmount(UFPProduct_Motor::StaticClass(),7), FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),6), FItemAmount(UFPProduct_ElectromagneticControlRod::StaticClass(),3), FItemAmount(UFPMaterial_Coldhead::StaticClass(),2)}, 64.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_TurboPressureMotor.Recipe_Alternate_TurboPressureMotor_C"), {FItemAmount(UFPProduct_Motor::StaticClass(),4), FItemAmount(UFPProduct_PressureConversionCube::StaticClass(),1), FItemAmount(UFPProduct_PackagedNitrogenGas::StaticClass(),24), FItemAmount(UFPMaterial_Linecondenser::StaticClass(),1)}, 40.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_CircuitBoard_1.Recipe_Alternate_CircuitBoard_1_C"), {FItemAmount(UFPMaterial_EtchedPanel::StaticClass(),4), FItemAmount(UFPProduct_Silica::StaticClass(),12)}, 30.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_CircuitBoard_2.Recipe_Alternate_CircuitBoard_2_C"), {FItemAmount(UFPMaterial_EtchedPanel::StaticClass(),5), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),42)}, 42.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_ElectrodeCircuitBoard.Recipe_Alternate_ElectrodeCircuitBoard_C"), {FItemAmount(UFPMaterial_EtchedPanel::StaticClass(),1), FItemAmount(UFPMaterial_CarbonBlack::StaticClass(),2)}, 10.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Computer_1.Recipe_Alternate_Computer_1_C"), {FItemAmount(UFPProduct_CircuitBoard::StaticClass(),3), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),16), FItemAmount(UFPMaterial_CleanWafer::StaticClass(),1), FItemAmount(UFPMaterial_Tripplate::StaticClass(),1)}, 20.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Computer_2.Recipe_Alternate_Computer_2_C"), {FItemAmount(UFPProduct_CircuitBoard::StaticClass(),5), FItemAmount(UFPMaterial_CleanWafer::StaticClass(),4)}, 40.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_RadioControlUnit_1.Recipe_Alternate_RadioControlUnit_1_C"), {FItemAmount(UFPProduct_AluminumPlateReinforced::StaticClass(),3), FItemAmount(UFPProduct_HighSpeedConnector::StaticClass(),2), FItemAmount(UFPMaterial_Sightpack::StaticClass(),1), FItemAmount(UFPMaterial_CleanWafer::StaticClass(),2)}, 20.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_RadioControlSystem.Recipe_Alternate_RadioControlSystem_C"), {FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),1), FItemAmount(UFPProduct_CircuitBoard::StaticClass(),8), FItemAmount(UFPProduct_AluminumCasing::StaticClass(),36), FItemAmount(UFPMaterial_Sightpack::StaticClass(),1)}, 48.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_SuperStateComputer.Recipe_Alternate_SuperStateComputer_C"), {FItemAmount(UFPProduct_Computer::StaticClass(),3), FItemAmount(UFPProduct_ElectromagneticControlRod::StaticClass(),1), FItemAmount(BaseDesc_Battery_C,8), FItemAmount(UFPMaterial_Triprelay::StaticClass(),1)}, 28.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_OCSupercomputer.Recipe_Alternate_OCSupercomputer_C"), {FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),2), FItemAmount(UFPMaterial_Coldhead::StaticClass(),1)}, 28.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_SloppyAlumina.Recipe_Alternate_SloppyAlumina_C"), {FItemAmount(UFPProduct_OreBauxite::StaticClass(),10), FItemAmount(UFPMaterial_DigestLiquor::StaticClass(),12000)}, 4.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_ElectroAluminumScrap.Recipe_Alternate_ElectroAluminumScrap_C"), {FItemAmount(UFPProduct_AluminaSolution::StaticClass(),12000), FItemAmount(UFPMaterial_GraphiteRod::StaticClass(),2)}, 4.0f, {FItemAmount(UFPProduct_AluminumScrap::StaticClass(),20), FItemAmount(UFPMaterial_SpentLiquor::StaticClass(),6000)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_InstantScrap.Recipe_Alternate_InstantScrap_C"), {FItemAmount(UFPProduct_OreBauxite::StaticClass(),15), FItemAmount(UFPMaterial_Coke::StaticClass(),6), FItemAmount(UFPProduct_SulfuricAcid::StaticClass(),5000), FItemAmount(UFPMaterial_DigestLiquor::StaticClass(),12000)}, 8.0f, {FItemAmount(UFPProduct_AluminumScrap::StaticClass(),27), FItemAmount(UFPMaterial_SpentLiquor::StaticClass(),7000)});
}
static void HWStockBatch160(HWFoundations::FBatch& StockChanges, UClass* BaseDesc_NitrogenGas_C)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_HeatFusedFrame.Recipe_Alternate_HeatFusedFrame_C"), {FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),1), FItemAmount(UFPProduct_AluminumIngot::StaticClass(),40), FItemAmount(UFPProduct_NitricAcid::StaticClass(),6000), FItemAmount(UFPMaterial_Coolant::StaticClass(),4000)}, 20.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_HeatSink_1.Recipe_Alternate_HeatSink_1_C"), {FItemAmount(UFPProduct_AluminumCasing::StaticClass(),3), FItemAmount(UFPMaterial_Seal::StaticClass(),1)}, 6.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_CoolingDevice.Recipe_Alternate_CoolingDevice_C"), {FItemAmount(UFPProduct_AluminumPlateReinforced::StaticClass(),3), FItemAmount(UFPMaterial_Jacket::StaticClass(),1), FItemAmount(BaseDesc_NitrogenGas_C,24000)}, 20.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_ClassicBattery.Recipe_Alternate_ClassicBattery_C"), {FItemAmount(UFPProduct_Sulfur::StaticClass(),6), FItemAmount(UFPProduct_AluminumPlate::StaticClass(),7), FItemAmount(UFPProduct_Plastic::StaticClass(),6), FItemAmount(UFPMaterial_GraphiteRod::StaticClass(),2)}, 8.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorPole.Recipe_ConveyorPole_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPProduct_Cement::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorCeilingAttachment.Recipe_ConveyorCeilingAttachment_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorPoleWall.Recipe_ConveyorPoleWall_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleWall.Recipe_PowerPoleWall_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleMk1.Recipe_PowerPoleMk1_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPProduct_Cement::StaticClass(),1), FItemAmount(UFPProduct_Wire::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Fence/Recipe_Fence_01.Recipe_Fence_01_C"), {FItemAmount(UFPProduct_IronRod::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walkways/Recipe_Walkway_Cross.Recipe_Walkway_Cross_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walkways/Recipe_Walkway_Ramp.Recipe_Walkway_Ramp_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walkways/Recipe_Walkway_Straight.Recipe_Walkway_Straight_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walkways/Recipe_Walkway_T.Recipe_Walkway_T_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walkways/Recipe_Walkway_Turn.Recipe_Walkway_Turn_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_GeneratorBiomass_Automated.Recipe_GeneratorBiomass_Automated_C"), {FItemAmount(UFPMaterial_Flywheel::StaticClass(),2), FItemAmount(UFPMaterial_Spindle::StaticClass(),2), FItemAmount(UFPProduct_Wire::StaticClass(),20), FItemAmount(UFPMaterial_Sheet::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Workshop.Recipe_Workshop_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_8x4_04.Recipe_Wall_Window_8x4_04_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Doors/Recipe_BigGarageDoor_16x8.Recipe_BigGarageDoor_16x8_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Drum::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPProduct_Cable::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_8x4_01.Recipe_Wall_8x4_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Conveyor_8x4_01.Recipe_Wall_Conveyor_8x4_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Conveyor_8x4_02.Recipe_Wall_Conveyor_8x4_02_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Conveyor_8x4_03.Recipe_Wall_Conveyor_8x4_03_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Door_8x4_01.Recipe_Wall_Door_8x4_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Door_8x4_03.Recipe_Wall_Door_8x4_03_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Gate_8x4_01.Recipe_Wall_Gate_8x4_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_8x1.Recipe_Wall_Orange_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_8x4_Corner_01.Recipe_Wall_Orange_8x4_Corner_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_8x4_Corner_02.Recipe_Wall_Orange_8x4_Corner_02_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_8x8_Corner_01.Recipe_Wall_Orange_8x8_Corner_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_8x8_Corner_02.Recipe_Wall_Orange_8x8_Corner_02_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_Angular_8x4.Recipe_Wall_Orange_Angular_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
}
static void HWStockBatch192(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_Angular_8x8.Recipe_Wall_Orange_Angular_8x8_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_FlipTris_8x1.Recipe_Wall_Orange_FlipTris_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_FlipTris_8x2.Recipe_Wall_Orange_FlipTris_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_FlipTris_8x4.Recipe_Wall_Orange_FlipTris_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_FlipTris_8x8.Recipe_Wall_Orange_FlipTris_8x8_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_Tris_8x1.Recipe_Wall_Orange_Tris_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_Tris_8x2.Recipe_Wall_Orange_Tris_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_Tris_8x4.Recipe_Wall_Orange_Tris_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Orange_Tris_8x8.Recipe_Wall_Orange_Tris_8x8_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_8x4_01.Recipe_Wall_Window_8x4_01_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_8x4_02.Recipe_Wall_Window_8x4_02_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_8x4_03.Recipe_Wall_Window_8x4_03_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_Tris_8x8.Recipe_Wall_Concrete_Tris_8x8_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Doors/Recipe_BigGarageDoor_16x8_Concrete.Recipe_BigGarageDoor_16x8_Concrete_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Drum::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPProduct_Cable::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x1.Recipe_Wall_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4.Recipe_Wall_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_ConveyorHole_01.Recipe_Wall_Concrete_8x4_ConveyorHole_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_ConveyorHole_02.Recipe_Wall_Concrete_8x4_ConveyorHole_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_ConveyorHole_03.Recipe_Wall_Concrete_8x4_ConveyorHole_03_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_Corner_01.Recipe_Wall_Concrete_8x4_Corner_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_Corner_2.Recipe_Wall_Concrete_8x4_Corner_2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_Window_01.Recipe_Wall_Concrete_8x4_Window_01_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_Window_02.Recipe_Wall_Concrete_8x4_Window_02_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_Window_03.Recipe_Wall_Concrete_8x4_Window_03_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x4_Window_04.Recipe_Wall_Concrete_8x4_Window_04_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x8_Corner_01.Recipe_Wall_Concrete_8x8_Corner_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_8x8_Corner_2.Recipe_Wall_Concrete_8x8_Corner_2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_Angular_8x4.Recipe_Wall_Concrete_Angular_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_Angular_8x8.Recipe_Wall_Concrete_Angular_8x8_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_CDoor_8x4.Recipe_Wall_Concrete_CDoor_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_FlipTris_8x1.Recipe_Wall_Concrete_FlipTris_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_FlipTris_8x2.Recipe_Wall_Concrete_FlipTris_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
}
static void HWStockBatch224(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_FlipTris_8x4.Recipe_Wall_Concrete_FlipTris_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_FlipTris_8x8.Recipe_Wall_Concrete_FlipTris_8x8_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_Gate_8x4.Recipe_Wall_Concrete_Gate_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_SDoor_8x4.Recipe_Wall_Concrete_SDoor_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_Tris_8x1.Recipe_Wall_Concrete_Tris_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_Tris_8x2.Recipe_Wall_Concrete_Tris_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/ConcreteWallSet/Recipe_Wall_Concrete_Tris_8x4.Recipe_Wall_Concrete_Tris_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_WallSet_Steel_Angular_8x8.Recipe_WallSet_Steel_Angular_8x8_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Doors/Recipe_BigGarageDoor_16x8_Steel.Recipe_BigGarageDoor_16x8_Steel_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Drum::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPProduct_Cable::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_SteelWall_8x4_Gate_01.Recipe_SteelWall_8x4_Gate_01_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_SteelWall_8x4_Window_01.Recipe_SteelWall_8x4_Window_01_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_SteelWall_8x4_Window_02.Recipe_SteelWall_8x4_Window_02_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_SteelWall_8x4_Window_03.Recipe_SteelWall_8x4_Window_03_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_SteelWall_8x4_Window_04.Recipe_SteelWall_8x4_Window_04_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_Wall_Steel_8x4_Corner_01.Recipe_Wall_Steel_8x4_Corner_01_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_Wall_Steel_8x4_Corner_2.Recipe_Wall_Steel_8x4_Corner_2_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_Wall_Steel_8x8_Corner_01.Recipe_Wall_Steel_8x8_Corner_01_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Wall/SteelWallSet/Recipe_Wall_Steel_8x8_Corner_2.Recipe_Wall_Steel_8x8_Corner_2_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_8x1.Recipe_SteelWall_8x1_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_FlipTris_8x1.Recipe_SteelWall_FlipTris_8x1_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_FlipTris_8x2.Recipe_SteelWall_FlipTris_8x2_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_FlipTris_8x4.Recipe_SteelWall_FlipTris_8x4_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_FlipTris_8x8.Recipe_SteelWall_FlipTris_8x8_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_Tris_8x1.Recipe_SteelWall_Tris_8x1_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_Tris_8x2.Recipe_SteelWall_Tris_8x2_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_Tris_8x4.Recipe_SteelWall_Tris_8x4_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_SteelWall_Tris_8x8.Recipe_SteelWall_Tris_8x8_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_8x4_02.Recipe_Wall_8x4_02_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Conveyor_8x4_01_Steel.Recipe_Wall_Conveyor_8x4_01_Steel_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Conveyor_8x4_02_Steel.Recipe_Wall_Conveyor_8x4_02_Steel_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Conveyor_8x4_03_Steel.Recipe_Wall_Conveyor_8x4_03_Steel_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Door_8x4_01_Steel.Recipe_Wall_Door_8x4_01_Steel_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
}
static void HWStockBatch256(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Door_8x4_03_Steel.Recipe_Wall_Door_8x4_03_Steel_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_WallSet_Steel_Angular_8x4.Recipe_WallSet_Steel_Angular_8x4_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_LookoutTower.Recipe_LookoutTower_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),4), FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_Flat_Frame_01.Recipe_Flat_Frame_01_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_Foundation_Frame_01.Recipe_Foundation_Frame_01_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_FoundationGlass_01.Recipe_FoundationGlass_01_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPProduct_Silica::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_Frame_01.Recipe_Ramp_Frame_01_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_Frame_Inverted_01.Recipe_Ramp_Frame_Inverted_01_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Frame_01.Recipe_Wall_Frame_01_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Fence/Recipe_Railing_01.Recipe_Railing_01_C"), {FItemAmount(UFPProduct_IronRod::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Pillars/Recipe_Pillar_Small_Metal.Recipe_Pillar_Small_Metal_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Pillars/Recipe_PillarBase_Small.Recipe_PillarBase_Small_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_PillarBase.Recipe_PillarBase_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4), FItemAmount(UFPMaterial_Rivets::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_PillarMiddle.Recipe_PillarMiddle_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),4), FItemAmount(UFPMaterial_Rivets::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ladder/Recipe_Ladder.Recipe_Ladder_C"), {FItemAmount(UFPProduct_IronRod::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampInverted_8x4_Corner_02.Recipe_RampInverted_8x4_Corner_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddle_Ficsit_4x1.Recipe_QuarterPipeMiddle_Ficsit_4x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddle_Ficsit_4x2.Recipe_QuarterPipeMiddle_Ficsit_4x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddle_Ficsit_4x4.Recipe_QuarterPipeMiddle_Ficsit_4x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddleInCorner_Ficsit_8x1.Recipe_QuarterPipeMiddleInCorner_Ficsit_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddleInCorner_Ficsit_8x2.Recipe_QuarterPipeMiddleInCorner_Ficsit_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddleInCorner_Ficsit_8x4.Recipe_QuarterPipeMiddleInCorner_Ficsit_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddleOutCorner_Ficsit_4x1.Recipe_QuarterPipeMiddleOutCorner_Ficsit_4x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddleOutCorner_Ficsit_4x2.Recipe_QuarterPipeMiddleOutCorner_Ficsit_4x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_QuarterPipeMiddleOutCorner_Ficsit_4x4.Recipe_QuarterPipeMiddleOutCorner_Ficsit_4x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_Stair_FicsitSet_8x1_01.Recipe_Stair_FicsitSet_8x1_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_Stair_FicsitSet_8x2_01.Recipe_Stair_FicsitSet_8x2_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/FicsitSet/Recipe_Stair_FicsitSet_8x4_01.Recipe_Stair_FicsitSet_8x4_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_Foundation_8x1_01.Recipe_Foundation_8x1_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_Foundation_8x2_01.Recipe_Foundation_8x2_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_Foundation_8x4_01.Recipe_Foundation_8x4_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_QuarterPipe.Recipe_QuarterPipe_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
}
static void HWStockBatch288(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_QuarterPipe_02.Recipe_QuarterPipe_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_QuarterPipeCorner_01.Recipe_QuarterPipeCorner_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_QuarterPipeCorner_02.Recipe_QuarterPipeCorner_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_QuarterPipeCorner_03.Recipe_QuarterPipeCorner_03_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_QuarterPipeCorner_04.Recipe_QuarterPipeCorner_04_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_8x1_01.Recipe_Ramp_8x1_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_8x2_01.Recipe_Ramp_8x2_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_8x4_01.Recipe_Ramp_8x4_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_8x4_Inverted_01.Recipe_Ramp_8x4_Inverted_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_8x8x8.Recipe_Ramp_8x8x8_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_Diagonal_8x1_01.Recipe_Ramp_Diagonal_8x1_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_Diagonal_8x1_02.Recipe_Ramp_Diagonal_8x1_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_Diagonal_8x2_01.Recipe_Ramp_Diagonal_8x2_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_Diagonal_8x2_02.Recipe_Ramp_Diagonal_8x2_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_Diagonal_8x4_01.Recipe_Ramp_Diagonal_8x4_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_Ramp_Diagonal_8x4_02.Recipe_Ramp_Diagonal_8x4_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampDouble.Recipe_RampDouble_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),6), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampDouble_8x1.Recipe_RampDouble_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),6), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampInverted_8x1.Recipe_RampInverted_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampInverted_8x1_Corner_01.Recipe_RampInverted_8x1_Corner_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampInverted_8x1_Corner_02.Recipe_RampInverted_8x1_Corner_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampInverted_8x2_01.Recipe_RampInverted_8x2_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampInverted_8x2_Corner_01.Recipe_RampInverted_8x2_Corner_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampInverted_8x2_Corner_02.Recipe_RampInverted_8x2_Corner_02_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Ramps/Recipe_RampInverted_8x4_Corner_01.Recipe_RampInverted_8x4_Corner_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Stair_Asphalt_8x4.Recipe_Stair_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_DownQuarterPipe_Asphalt_8x4.Recipe_DownQuarterPipe_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_DownQuarterPipe_AsphaltInCorner_8x4.Recipe_DownQuarterPipe_AsphaltInCorner_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_DownQuarterPipe_AsphaltOutCorner_8x4.Recipe_DownQuarterPipe_AsphaltOutCorner_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Foundation_Asphalt_8x1.Recipe_Foundation_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Foundation_Asphalt_8x2.Recipe_Foundation_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Foundation_Asphalt_8x4.Recipe_Foundation_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
}
static void HWStockBatch320(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_Asphalt_8x1.Recipe_InvertedRamp_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_Asphalt_8x2.Recipe_InvertedRamp_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_Asphalt_8x4.Recipe_InvertedRamp_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_DCorner_Asphalt_8x1.Recipe_InvertedRamp_DCorner_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_DCorner_Asphalt_8x2.Recipe_InvertedRamp_DCorner_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_DCorner_Asphalt_8x4.Recipe_InvertedRamp_DCorner_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_UCorner_Asphalt_8x1.Recipe_InvertedRamp_UCorner_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_UCorner_Asphalt_8x2.Recipe_InvertedRamp_UCorner_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_InvertedRamp_UCorner_Asphalt_8x4.Recipe_InvertedRamp_UCorner_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipe_Asphalt_8x4.Recipe_QuarterPipe_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeInCorner_Asphalt_8x4.Recipe_QuarterPipeInCorner_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddle_Asphalt_8x1.Recipe_QuarterPipeMiddle_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddle_Asphalt_8x2.Recipe_QuarterPipeMiddle_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddle_Asphalt_8x4.Recipe_QuarterPipeMiddle_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddleInCorner_Asphalt_8x1.Recipe_QuarterPipeMiddleInCorner_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddleInCorner_Asphalt_8x2.Recipe_QuarterPipeMiddleInCorner_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddleInCorner_Asphalt_8x4.Recipe_QuarterPipeMiddleInCorner_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddleOutCorner_Asphalt_4x1.Recipe_QuarterPipeMiddleOutCorner_Asphalt_4x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddleOutCorner_Asphalt_4x2.Recipe_QuarterPipeMiddleOutCorner_Asphalt_4x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeMiddleOutCorner_Asphalt_4x4.Recipe_QuarterPipeMiddleOutCorner_Asphalt_4x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_QuarterPipeOutCorner_Asphalt_8x4.Recipe_QuarterPipeOutCorner_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_Asphalt_8x1.Recipe_Ramp_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_Asphalt_8x2.Recipe_Ramp_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_Asphalt_8x4.Recipe_Ramp_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_DownCorner_Asphalt_8x1.Recipe_Ramp_DownCorner_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_DownCorner_Asphalt_8x2.Recipe_Ramp_DownCorner_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_DownCorner_Asphalt_8x4.Recipe_Ramp_DownCorner_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_UpCorner_Asphalt_8x1.Recipe_Ramp_UpCorner_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_UpCorner_Asphalt_8x2.Recipe_Ramp_UpCorner_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Ramp_UpCorner_Asphalt_8x4.Recipe_Ramp_UpCorner_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_RampDouble_Asphalt_8x1.Recipe_RampDouble_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4), FItemAmount(UFPMaterial_Marl::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_RampDouble_Asphalt_8x2.Recipe_RampDouble_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4), FItemAmount(UFPMaterial_Marl::StaticClass(),6)}, 0.0f, {});
}
static void HWStockBatch352(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_RampDouble_Asphalt_8x4.Recipe_RampDouble_Asphalt_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4), FItemAmount(UFPMaterial_Marl::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Stair_Asphalt_8x1.Recipe_Stair_Asphalt_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/AsphaltSet/Recipe_Stair_Asphalt_8x2.Recipe_Stair_Asphalt_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Marl::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Stair_Concrete_8x4.Recipe_Stair_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_DownQuarterPipe_Concrete_8x4.Recipe_DownQuarterPipe_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_DownQuarterPipe_ConcreteInCorner_8x4.Recipe_DownQuarterPipe_ConcreteInCorner_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_DownQuarterPipe_ConcreteOutCorner_8x4.Recipe_DownQuarterPipe_ConcreteOutCorner_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Foundation_Concrete_8x1.Recipe_Foundation_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Foundation_Concrete_8x2.Recipe_Foundation_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Foundation_Concrete_8x4.Recipe_Foundation_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_Concrete_8x1.Recipe_InvertedRamp_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_Concrete_8x2.Recipe_InvertedRamp_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_Concrete_8x4.Recipe_InvertedRamp_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_DCorner_Concrete_8x1.Recipe_InvertedRamp_DCorner_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_DCorner_Concrete_8x2.Recipe_InvertedRamp_DCorner_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_DCorner_Concrete_8x4.Recipe_InvertedRamp_DCorner_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_UCorner_Concrete_8x1.Recipe_InvertedRamp_UCorner_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_UCorner_Concrete_8x2.Recipe_InvertedRamp_UCorner_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_InvertedRamp_UCorner_Concrete_8x4.Recipe_InvertedRamp_UCorner_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipe_Concrete_8x4.Recipe_QuarterPipe_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeInCorner_Concrete_8x4.Recipe_QuarterPipeInCorner_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddle_Concrete_8x1.Recipe_QuarterPipeMiddle_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddle_Concrete_8x2.Recipe_QuarterPipeMiddle_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddle_Concrete_8x4.Recipe_QuarterPipeMiddle_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddleInCorner_Concrete_8x1.Recipe_QuarterPipeMiddleInCorner_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddleInCorner_Concrete_8x2.Recipe_QuarterPipeMiddleInCorner_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddleInCorner_Concrete_8x4.Recipe_QuarterPipeMiddleInCorner_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddleOutCorner_Concrete_4x1.Recipe_QuarterPipeMiddleOutCorner_Concrete_4x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddleOutCorner_Concrete_4x2.Recipe_QuarterPipeMiddleOutCorner_Concrete_4x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeMiddleOutCorner_Concrete_4x4.Recipe_QuarterPipeMiddleOutCorner_Concrete_4x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_QuarterPipeOutCorner_Concrete_8x4.Recipe_QuarterPipeOutCorner_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_Concrete_8x1.Recipe_Ramp_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
}
static void HWStockBatch384(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_Concrete_8x2.Recipe_Ramp_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_Concrete_8x4.Recipe_Ramp_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_DownCorner_Concrete_8x1.Recipe_Ramp_DownCorner_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_DownCorner_Concrete_8x2.Recipe_Ramp_DownCorner_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_DownCorner_Concrete_8x4.Recipe_Ramp_DownCorner_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_UpCorner_Concrete_8x1.Recipe_Ramp_UpCorner_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_UpCorner_Concrete_8x2.Recipe_Ramp_UpCorner_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Ramp_UpCorner_Concrete_8x4.Recipe_Ramp_UpCorner_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_RampDouble_Concrete_8x1.Recipe_RampDouble_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_RampDouble_Concrete_8x2.Recipe_RampDouble_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_RampDouble_Concrete_8x4.Recipe_RampDouble_Concrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Stair_Concrete_8x1.Recipe_Stair_Concrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/ConcreteSet/Recipe_Stair_Concrete_8x2.Recipe_Stair_Concrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Stair_GripMetal_8x4.Recipe_Stair_GripMetal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_DownQuarterPipe_Grip_8x4.Recipe_DownQuarterPipe_Grip_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_DownQuarterPipe_GripInCorner_8x4.Recipe_DownQuarterPipe_GripInCorner_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_DownQuarterPipe_GripOutCorner_8x4.Recipe_DownQuarterPipe_GripOutCorner_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Foundation_Metal_8x1.Recipe_Foundation_Metal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Foundation_Metal_8x2.Recipe_Foundation_Metal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Foundation_Metal_8x4.Recipe_Foundation_Metal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_DCorner_Metal_8x1.Recipe_InvertedRamp_DCorner_Metal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_DCorner_Metal_8x2.Recipe_InvertedRamp_DCorner_Metal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_DCorner_Metal_8x4.Recipe_InvertedRamp_DCorner_Metal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_Metal_8x1.Recipe_InvertedRamp_Metal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_Metal_8x2.Recipe_InvertedRamp_Metal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_Metal_8x4.Recipe_InvertedRamp_Metal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_UCorner_Metal_8x1.Recipe_InvertedRamp_UCorner_Metal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_UCorner_Metal_8x2.Recipe_InvertedRamp_UCorner_Metal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_InvertedRamp_UCorner_Metal_8x4.Recipe_InvertedRamp_UCorner_Metal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipe_Grip_8x4.Recipe_QuarterPipe_Grip_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeInCorner_Grip_8x4.Recipe_QuarterPipeInCorner_Grip_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddle_Grip_8x1.Recipe_QuarterPipeMiddle_Grip_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
}
static void HWStockBatch416(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddle_Grip_8x2.Recipe_QuarterPipeMiddle_Grip_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddle_Grip_8x4.Recipe_QuarterPipeMiddle_Grip_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddleInCorner_Grip_8x1.Recipe_QuarterPipeMiddleInCorner_Grip_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddleInCorner_Grip_8x2.Recipe_QuarterPipeMiddleInCorner_Grip_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddleInCorner_Grip_8x4.Recipe_QuarterPipeMiddleInCorner_Grip_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddleOutCorner_Grip_4x1.Recipe_QuarterPipeMiddleOutCorner_Grip_4x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddleOutCorner_Grip_4x2.Recipe_QuarterPipeMiddleOutCorner_Grip_4x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeMiddleOutCorner_Grip_4x4.Recipe_QuarterPipeMiddleOutCorner_Grip_4x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_QuarterPipeOutCorner_Grip_8x4.Recipe_QuarterPipeOutCorner_Grip_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_DownCorner_Metal_8x1.Recipe_Ramp_DownCorner_Metal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_DownCorner_Metal_8x2.Recipe_Ramp_DownCorner_Metal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_DownCorner_Metal_8x4.Recipe_Ramp_DownCorner_Metal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_Metal_8x1.Recipe_Ramp_Metal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_Metal_8x2.Recipe_Ramp_Metal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_Metal_8x4.Recipe_Ramp_Metal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_UpCorner_Metal_8x1.Recipe_Ramp_UpCorner_Metal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_UpCorner_Metal_8x2.Recipe_Ramp_UpCorner_Metal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Ramp_UpCorner_Metal_8x4.Recipe_Ramp_UpCorner_Metal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_RampDouble_Metal_8x1.Recipe_RampDouble_Metal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_RampDouble_Metal_8x2.Recipe_RampDouble_Metal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_RampDouble_Metal_8x4.Recipe_RampDouble_Metal_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Stair_GripMetal_8x1.Recipe_Stair_GripMetal_8x1_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/GripMetal/Recipe_Stair_GripMetal_8x2.Recipe_Stair_GripMetal_8x2_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleWallDouble.Recipe_PowerPoleWallDouble_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Doors/Recipe_Gate_Automated_8x4.Recipe_Gate_Automated_8x4_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Drum::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPProduct_Cable::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Stair_PolishedConcrete_8x2.Recipe_Stair_PolishedConcrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_DownQuarterPipe_ConcretePolished_8x4.Recipe_DownQuarterPipe_ConcretePolished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_DownQuarterPipe_ConcretePolishedInCorner_8x4.Recipe_DownQuarterPipe_ConcretePolishedInCorner_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_DownQuarterPipe_ConcretePolishedOutCorner_8x4.Recipe_DownQuarterPipe_ConcretePolishedOutCorner_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Foundation_ConcretePolished_8x1.Recipe_Foundation_ConcretePolished_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Foundation_ConcretePolished_8x2.Recipe_Foundation_ConcretePolished_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Foundation_ConcretePolished_8x4.Recipe_Foundation_ConcretePolished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
}
static void HWStockBatch448(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_DCorner_Polished_8x1.Recipe_InvertedRamp_DCorner_Polished_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_DCorner_Polished_8x2.Recipe_InvertedRamp_DCorner_Polished_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_DCorner_Polished_8x4.Recipe_InvertedRamp_DCorner_Polished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_Polished_8x1.Recipe_InvertedRamp_Polished_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_Polished_8x2.Recipe_InvertedRamp_Polished_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_Polished_8x4.Recipe_InvertedRamp_Polished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_UCorner_Polished_8x1.Recipe_InvertedRamp_UCorner_Polished_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_UCorner_Polished_8x2.Recipe_InvertedRamp_UCorner_Polished_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_InvertedRamp_UCorner_Polished_8x4.Recipe_InvertedRamp_UCorner_Polished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipe_ConcretePolished_8x4.Recipe_QuarterPipe_ConcretePolished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeInCorner_ConcretePolished_8x4.Recipe_QuarterPipeInCorner_ConcretePolished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddle_PolishedConcrete_8x1.Recipe_QuarterPipeMiddle_PolishedConcrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddle_PolishedConcrete_8x2.Recipe_QuarterPipeMiddle_PolishedConcrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddle_PolishedConcrete_8x4.Recipe_QuarterPipeMiddle_PolishedConcrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddleInCorner_PolishedConcrete_8x1.Recipe_QuarterPipeMiddleInCorner_PolishedConcrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddleInCorner_PolishedConcrete_8x2.Recipe_QuarterPipeMiddleInCorner_PolishedConcrete_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddleInCorner_PolishedConcrete_8x4.Recipe_QuarterPipeMiddleInCorner_PolishedConcrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddleOutCorner_PolishedConcrete_4x1.Recipe_QuarterPipeMiddleOutCorner_PolishedConcrete_4x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddleOutCorner_PolishedConcrete_4x2.Recipe_QuarterPipeMiddleOutCorner_PolishedConcrete_4x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeMiddleOutCorner_PolishedConcrete_4x4.Recipe_QuarterPipeMiddleOutCorner_PolishedConcrete_4x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_QuarterPipeOutCorner_ConcretePolished_8x4.Recipe_QuarterPipeOutCorner_ConcretePolished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_DownCorner_Polished_8x1.Recipe_Ramp_DownCorner_Polished_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_DownCorner_Polished_8x2.Recipe_Ramp_DownCorner_Polished_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_DownCorner_Polished_8x4.Recipe_Ramp_DownCorner_Polished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_Polished_8x1.Recipe_Ramp_Polished_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_Polished_8x2.Recipe_Ramp_Polished_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_Polished_8x4.Recipe_Ramp_Polished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_UpCorner_Polished_8x1.Recipe_Ramp_UpCorner_Polished_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_UpCorner_Polished_8x2.Recipe_Ramp_UpCorner_Polished_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Ramp_UpCorner_Polished_8x4.Recipe_Ramp_UpCorner_Polished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_RampDouble_Polished_8x1.Recipe_RampDouble_Polished_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),6), FItemAmount(UFPMaterial_Gauze::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_RampDouble_Polished_8x2.Recipe_RampDouble_Polished_8x2_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),6), FItemAmount(UFPMaterial_Gauze::StaticClass(),2)}, 0.0f, {});
}
static void HWStockBatch480(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_RampDouble_Polished_8x4.Recipe_RampDouble_Polished_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),6), FItemAmount(UFPMaterial_Gauze::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Stair_PolishedConcrete_8x1.Recipe_Stair_PolishedConcrete_8x1_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Foundation/PolishedConcreteSet/Recipe_Stair_PolishedConcrete_8x4.Recipe_Stair_PolishedConcrete_8x4_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleWallDoubleMk2.Recipe_PowerPoleWallDoubleMk2_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),2), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleWallMk2.Recipe_PowerPoleWallMk2_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleWallDoubleMk3.Recipe_PowerPoleWallDoubleMk3_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),2), FItemAmount(UFPProduct_HighSpeedConnector::StaticClass(),4), FItemAmount(UFPProduct_SteelPipe::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleWallMk3.Recipe_PowerPoleWallMk3_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPProduct_HighSpeedConnector::StaticClass(),2), FItemAmount(UFPProduct_SteelPipe::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Valve.Recipe_Valve_C"), {FItemAmount(UFPMaterial_Checkvalve::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_PackingRing::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_HyperTubeWallHole.Recipe_HyperTubeWallHole_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_HyperPoleStackable.Recipe_HyperPoleStackable_C"), {FItemAmount(UFPMaterial_Trestle::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipeHyperSupport.Recipe_PipeHyperSupport_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipeSupportWall.Recipe_PipeSupportWall_C"), {FItemAmount(UFPMaterial_Strap::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipeSupportWallHole.Recipe_PipeSupportWallHole_C"), {FItemAmount(UFPMaterial_Strap::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipeSupport.Recipe_PipeSupport_C"), {FItemAmount(UFPMaterial_Strap::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/FoundationPassthrough/Recipe_FoundationPassthrough_Pipe.Recipe_FoundationPassthrough_Pipe_C"), {FItemAmount(UFPMaterial_Strap::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_HyperTubeWallSupport.Recipe_HyperTubeWallSupport_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_HyperTubeJunction.Recipe_HyperTubeJunction_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_Tube::StaticClass(),4), FItemAmount(UFPMaterial_TapBox::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_HyperTubeTJunction.Recipe_HyperTubeTJunction_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_Tube::StaticClass(),3), FItemAmount(UFPMaterial_TapBox::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipeHyper.Recipe_PipeHyper_C"), {FItemAmount(UFPMaterial_Tube::StaticClass(),1), FItemAmount(UFPProduct_SteelPipe::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipelineJunction_Cross.Recipe_PipelineJunction_Cross_C"), {FItemAmount(UFPMaterial_Tube::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipelineJunction_T.Recipe_PipelineJunction_T_C"), {FItemAmount(UFPMaterial_Tube::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleMk2.Recipe_PowerPoleMk2_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),4), FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPProduct_Cement::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerPoleMk3.Recipe_PowerPoleMk3_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPProduct_HighSpeedConnector::StaticClass(),2), FItemAmount(UFPProduct_SteelPipe::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPProduct_Cement::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ResourceSinkShop.Recipe_ResourceSinkShop_C"), {FItemAmount(UFPMaterial_Spindle::StaticClass(),2), FItemAmount(UFPMaterial_Sheet::StaticClass(),6), FItemAmount(UFPProduct_Cable::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Pipeline.Recipe_Pipeline_C"), {FItemAmount(UFPMaterial_Tube::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Vehicle/Recipe_CyberWagon.Recipe_CyberWagon_C"), {FItemAmount(UFPMaterial_Spindle::StaticClass(),4), FItemAmount(UFPMaterial_Flywheel::StaticClass(),1), FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Vent/Recipe_LargeFan.Recipe_LargeFan_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Spindle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Vent/Recipe_LargeVent.Recipe_LargeVent_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Gauze::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StreetLight.Recipe_StreetLight_C"), {FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),10), FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_CeilingLight.Recipe_CeilingLight_C"), {FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),50), FItemAmount(UFPMaterial_TapBox::StaticClass(),2), FItemAmount(UFPMaterial_Girder::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_FloodlightPole.Recipe_FloodlightPole_C"), {FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),25), FItemAmount(UFPMaterial_TapBox::StaticClass(),2), FItemAmount(UFPMaterial_Girder::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_FloodlightWall.Recipe_FloodlightWall_C"), {FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),25), FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),2)}, 0.0f, {});
}
static void HWStockBatch512(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/StackableShelf/Recipe_StackableShelf.Recipe_StackableShelf_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Sheet::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_OutCorner_03.Recipe_Roof_Tar_OutCorner_03_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_01.Recipe_Roof_Tar_01_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_02.Recipe_Roof_Tar_02_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_03.Recipe_Roof_Tar_03_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_04.Recipe_Roof_Tar_04_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_InCorner_01.Recipe_Roof_Tar_InCorner_01_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_InCorner_02.Recipe_Roof_Tar_InCorner_02_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_InCorner_03.Recipe_Roof_Tar_InCorner_03_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_OutCorner_01.Recipe_Roof_Tar_OutCorner_01_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Tar_OutCorner_02.Recipe_Roof_Tar_OutCorner_02_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_OutCorner_03.Recipe_Roof_Orange_OutCorner_03_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_01.Recipe_Roof_Orange_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_02.Recipe_Roof_Orange_02_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_03.Recipe_Roof_Orange_03_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_04.Recipe_Roof_Orange_04_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_InCorner_01.Recipe_Roof_Orange_InCorner_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_InCorner_02.Recipe_Roof_Orange_InCorner_02_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_InCorner_03.Recipe_Roof_Orange_InCorner_03_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_OutCorner_01.Recipe_Roof_Orange_OutCorner_01_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Orange_OutCorner_02.Recipe_Roof_Orange_OutCorner_02_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_OutCorner_03.Recipe_Roof_Window_OutCorner_03_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_01.Recipe_Roof_Window_01_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_02.Recipe_Roof_Window_02_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_03.Recipe_Roof_Window_03_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_04.Recipe_Roof_Window_04_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_InCorner_01.Recipe_Roof_Window_InCorner_01_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_InCorner_02.Recipe_Roof_Window_InCorner_02_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_InCorner_03.Recipe_Roof_Window_InCorner_03_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_OutCorner_01.Recipe_Roof_Window_OutCorner_01_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Window_OutCorner_02.Recipe_Roof_Window_OutCorner_02_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Metal_OutCorner_03.Recipe_Roof_Metal_OutCorner_03_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
}
static void HWStockBatch544(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_A_01.Recipe_Roof_A_01_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_A_02.Recipe_Roof_A_02_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_A_03.Recipe_Roof_A_03_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_A_04.Recipe_Roof_A_04_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Metal_InCorner_01.Recipe_Roof_Metal_InCorner_01_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Metal_InCorner_02.Recipe_Roof_Metal_InCorner_02_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Metal_InCorner_03.Recipe_Roof_Metal_InCorner_03_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Metal_OutCorner_01.Recipe_Roof_Metal_OutCorner_01_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Roof/Recipe_Roof_Metal_OutCorner_02.Recipe_Roof_Metal_OutCorner_02_C"), {FItemAmount(UFPMaterial_StripCoil::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Elevator/Recipe_ElevatorFloorStop.Recipe_ElevatorFloorStop_C"), {FItemAmount(UFPMaterial_Cablehoist::StaticClass(),1), FItemAmount(UFPMaterial_Bearingset::StaticClass(),2), FItemAmount(UFPProduct_ModularFrame::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Elevator/Recipe_Elevator.Recipe_Elevator_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPProduct_Silica::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipelineMK2_NoIndicator.Recipe_PipelineMK2_NoIndicator_C"), {FItemAmount(UFPMaterial_Tube::StaticClass(),1), FItemAmount(UFPProduct_Plastic::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipelineMK2.Recipe_PipelineMK2_C"), {FItemAmount(UFPMaterial_Tube::StaticClass(),1), FItemAmount(UFPProduct_Plastic::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Pipeline_NoIndicator.Recipe_Pipeline_NoIndicator_C"), {FItemAmount(UFPMaterial_Tube::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StorageMedkit.Recipe_StorageMedkit_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),3), FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPMaterial_Spring::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_LightsControlPanel.Recipe_LightsControlPanel_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),2), FItemAmount(UFPProduct_CircuitBoardHighSpeed::StaticClass(),2), FItemAmount(UFPMaterial_Sheet::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_Small.Recipe_StandaloneWidgetSign_Small_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_SmallVeryWide.Recipe_StandaloneWidgetSign_SmallVeryWide_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_SmallWide.Recipe_StandaloneWidgetSign_SmallWide_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),3), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_Square_Tiny.Recipe_StandaloneWidgetSign_Square_Tiny_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/FoundationPassthrough/Recipe_FoundationPassthrough_Hypertube.Recipe_FoundationPassthrough_Hypertube_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),2), FItemAmount(UFPMaterial_Strap::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StorageHazard.Recipe_StorageHazard_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),6), FItemAmount(UFPMaterial_Rivets::StaticClass(),4), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_Thin_8x4_01.Recipe_Wall_Window_Thin_8x4_01_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_Thin_8x4_02.Recipe_Wall_Window_Thin_8x4_02_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_8x4_05.Recipe_Wall_Window_8x4_05_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_8x4_06.Recipe_Wall_Window_8x4_06_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Walls/Recipe_Wall_Window_8x4_07.Recipe_Wall_Window_8x4_07_C"), {FItemAmount(UFPProduct_Silica::StaticClass(),2), FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Pillars/Recipe_Pillar_Small_Frame.Recipe_Pillar_Small_Frame_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_PillarMiddle_Frame.Recipe_PillarMiddle_Frame_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),2), FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Fence/Recipe_ChainLinkFence.Recipe_ChainLinkFence_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Fence/Recipe_TarpFence.Recipe_TarpFence_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Fence/Recipe_Barrier_Low_01.Recipe_Barrier_Low_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Sheet::StaticClass(),1)}, 0.0f, {});
}
static void HWStockBatch576(HWFoundations::FBatch& StockChanges)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Fence/Recipe_Barrier_Tall_01.Recipe_Barrier_Tall_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),3), FItemAmount(UFPMaterial_Sheet::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Fence/Recipe_Barrier_Corner.Recipe_Barrier_Corner_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Sheet::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Fence/Recipe_Concrete_Barrier_01.Recipe_Concrete_Barrier_01_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPMaterial_Sheet::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_Medium.Recipe_StandaloneWidgetSign_Medium_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),5)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_Square.Recipe_StandaloneWidgetSign_Square_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),3), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),10)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_Square_Small.Recipe_StandaloneWidgetSign_Square_Small_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),5)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_Portrait.Recipe_StandaloneWidgetSign_Portrait_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),10)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/ConveyorHole/Recipe_ConveyorWallHole.Recipe_ConveyorWallHole_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorMonitor.Recipe_ConveyorMonitor_C"), {FItemAmount(UFPMaterial_Idler::StaticClass(),1), FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPProduct_QuartzCrystal::StaticClass(),6), FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/FoundationPassthrough/Recipe_FoundationPassthrough_Lift.Recipe_FoundationPassthrough_Lift_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Building/Pillars/Recipe_Pillar_Small_Concrete.Recipe_Pillar_Small_Concrete_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),2), FItemAmount(UFPProduct_IronRod::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Foundations/Recipe_PillarMiddle_Concrete.Recipe_PillarMiddle_Concrete_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),4), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Catwalks/Recipe_Catwalk_Turn.Recipe_Catwalk_Turn_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Catwalks/Recipe_Catwalk_Cross.Recipe_Catwalk_Cross_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Catwalks/Recipe_Catwalk_Ramp.Recipe_Catwalk_Ramp_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Catwalks/Recipe_Catwalk_Stairs.Recipe_Catwalk_Stairs_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Catwalks/Recipe_Catwalk_Straight.Recipe_Catwalk_Straight_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Catwalks/Recipe_Catwalk_T.Recipe_Catwalk_T_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_Huge.Recipe_StandaloneWidgetSign_Huge_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),4), FItemAmount(UFPMaterial_TapBox::StaticClass(),6), FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),5)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StandaloneWidgetSign_Large.Recipe_StandaloneWidgetSign_Large_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1), FItemAmount(UFPMaterial_TapBox::StaticClass(),2), FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Connector.Recipe_Beam_Connector_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Connector_Double.Recipe_Beam_Connector_Double_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),2), FItemAmount(UFPMaterial_Rivets::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Cable.Recipe_Beam_Cable_C"), {FItemAmount(UFPProduct_Cable::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Cable_Cluster.Recipe_Beam_Cable_Cluster_C"), {FItemAmount(UFPProduct_Cable::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Support.Recipe_Beam_Support_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Concrete.Recipe_Beam_Concrete_C"), {FItemAmount(UFPProduct_Cement::StaticClass(),1), FItemAmount(UFPProduct_IronRod::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Cross.Recipe_Beam_Cross_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_H.Recipe_Beam_H_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Shelf.Recipe_Beam_Shelf_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam.Recipe_Beam_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Prototype/Buildable/Beams/Recipe_Beam_Painted.Recipe_Beam_Painted_C"), {FItemAmount(UFPMaterial_Channel::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorBeltMk5.Recipe_ConveyorBeltMk5_C"), {FItemAmount(UFPProduct_AluminumPlate::StaticClass(),1), FItemAmount(UFPMaterial_Idler::StaticClass(),1)}, 0.0f, {});
}
static void HWStockBatch608(HWFoundations::FBatch& StockChanges, UClass* BaseDesc_GenericBiomass_C, UClass* BaseDesc_XmasWreath_C, UClass* BaseDesc_XmasBow_C, UClass* BaseDesc_CandyCane_C, UClass* BaseDesc_Snow_C, UClass* BaseDesc_XmasBall4_C, UClass* BaseDesc_XmasBall3_C, UClass* BaseDesc_Gift_C, UClass* BaseDesc_XmasBranch_C, UClass* BaseDesc_XmasBall1_C, UClass* BaseDesc_XmasBall2_C, UClass* BaseDesc_WAT1_C, UClass* BaseDesc_WAT2_C)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_FrackingExtractor.Recipe_FrackingExtractor_C"), {FItemAmount(UFPMaterial_Manifold::StaticClass(),1), FItemAmount(UFPMaterial_PackingRing::StaticClass(),2), FItemAmount(UFPProduct_AluminumCasing::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Events/Christmas/Buildings/WreathDecor/Recipe_WreathDecor.Recipe_WreathDecor_C"), {FItemAmount(BaseDesc_XmasWreath_C,1), FItemAmount(BaseDesc_XmasBow_C,1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Events/Christmas/Buildings/SnowDispenser/Recipe_SnowDispenser.Recipe_SnowDispenser_C"), {FItemAmount(BaseDesc_CandyCane_C,10), FItemAmount(BaseDesc_Snow_C,100), FItemAmount(BaseDesc_XmasBall4_C,20), FItemAmount(UFPMaterial_Sheet::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Events/Christmas/Buildings/SnowCannon/Recipe_SnowCannon.Recipe_SnowCannon_C"), {FItemAmount(BaseDesc_XmasBow_C,10), FItemAmount(BaseDesc_Snow_C,100), FItemAmount(BaseDesc_XmasBall3_C,20), FItemAmount(UFPMaterial_Sheet::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Holiday/Recipe_TreeGiftProducer.Recipe_TreeGiftProducer_C"), {FItemAmount(BaseDesc_Gift_C,50), FItemAmount(BaseDesc_XmasBranch_C,100), FItemAmount(BaseDesc_XmasBall1_C,30), FItemAmount(BaseDesc_XmasBall2_C,30), FItemAmount(UFPMaterial_Idler::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Events/Christmas/Buildings/SnowmanDecor/Recipe_Snowman.Recipe_Snowman_C"), {FItemAmount(BaseDesc_Snow_C,50), FItemAmount(BaseDesc_CandyCane_C,3), FItemAmount(BaseDesc_XmasBow_C,1), FItemAmount(BaseDesc_XmasBall1_C,3), FItemAmount(BaseDesc_XmasBall2_C,2), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Events/Christmas/Buildings/TreeDecor/Recipe_XMassTree.Recipe_XMassTree_C"), {FItemAmount(BaseDesc_XmasBranch_C,100), FItemAmount(UFPMaterial_Channel::StaticClass(),20), FItemAmount(UFPProduct_Cement::StaticClass(),240)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Events/Christmas/Buildings/CandyCaneDecor/Recipe_CandyCaneDecor.Recipe_CandyCaneDecor_C"), {FItemAmount(BaseDesc_CandyCane_C,10), FItemAmount(BaseDesc_XmasBow_C,1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorAttachmentMergerPriority.Recipe_ConveyorAttachmentMergerPriority_C"), {FItemAmount(UFPMaterial_Idler::StaticClass(),1), FItemAmount(UFPProduct_ModularFrame::StaticClass(),1), FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_RadarTower.Recipe_RadarTower_C"), {FItemAmount(UFPProduct_Computer::StaticClass(),6), FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),12), FItemAmount(UFPMaterial_Girder::StaticClass(),6), FItemAmount(UFPMaterial_TapBox::StaticClass(),8), FItemAmount(UFPMaterial_Governor::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Vehicle/Recipe_Explorer.Recipe_Explorer_C"), {FItemAmount(UFPProduct_CrystalOscillator::StaticClass(),4), FItemAmount(UFPProduct_Motor::StaticClass(),3), FItemAmount(UFPMaterial_DriveShaft::StaticClass(),2), FItemAmount(UFPMaterial_Bearingset::StaticClass(),4), FItemAmount(UFPProduct_ModularFrame::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_GeneratorGeoThermal.Recipe_GeneratorGeoThermal_C"), {FItemAmount(UFPMaterial_Governor::StaticClass(),1), FItemAmount(UFPMaterial_Sumppack::StaticClass(),2), FItemAmount(UFPProduct_HighSpeedConnector::StaticClass(),16), FItemAmount(UFPMaterial_Girder::StaticClass(),8), FItemAmount(UFPMaterial_TapBox::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorAttachmentSplitterProgrammable.Recipe_ConveyorAttachmentSplitterProgrammable_C"), {FItemAmount(UFPMaterial_Gear::StaticClass(),3), FItemAmount(UFPProduct_Computer::StaticClass(),2), FItemAmount(UFPProduct_CircuitBoardHighSpeed::StaticClass(),3)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PriorityPowerSwitch.Recipe_PriorityPowerSwitch_C"), {FItemAmount(UFPMaterial_Switchblock::StaticClass(),2), FItemAmount(UFPMaterial_TapBox::StaticClass(),2), FItemAmount(UFPProduct_HighSpeedConnector::StaticClass(),2), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),32)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerSwitch.Recipe_PowerSwitch_C"), {FItemAmount(UFPMaterial_TapBox::StaticClass(),2), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPProduct_CircuitBoardHighSpeed::StaticClass(),1), FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),10)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorAttachmentSplitterSmart.Recipe_ConveyorAttachmentSplitterSmart_C"), {FItemAmount(UFPMaterial_Gear::StaticClass(),1), FItemAmount(UFPProduct_Rotor::StaticClass(),2), FItemAmount(UFPProduct_CircuitBoardHighSpeed::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_AlienPowerBuilding.Recipe_AlienPowerBuilding_C"), {FItemAmount(BaseDesc_WAT1_C,10), FItemAmount(UFPProduct_SAMFluctuator::StaticClass(),50), FItemAmount(UFPMaterial_Fieldcage::StaticClass(),6), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),30), FItemAmount(UFPProduct_Computer::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/PortalPotty/Recipe_PortalPotty.Recipe_PortalPotty_C"), {FItemAmount(BaseDesc_GenericBiomass_C,100), FItemAmount(UFPProduct_SAMIngot::StaticClass(),20), FItemAmount(UFPMaterial_Casing::StaticClass(),4), FItemAmount(UFPProduct_SteelPipe::StaticClass(),12)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_CentralStorage.Recipe_CentralStorage_C"), {FItemAmount(BaseDesc_WAT2_C,1), FItemAmount(UFPProduct_SAMFluctuator::StaticClass(),10), FItemAmount(UFPProduct_ModularFrame::StaticClass(),10), FItemAmount(UFPMaterial_TapBox::StaticClass(),4), FItemAmount(UFPMaterial_Idler::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorBeltMk6.Recipe_ConveyorBeltMk6_C"), {FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),1), FItemAmount(UFPProduct_TimeCrystal::StaticClass(),1), FItemAmount(UFPMaterial_Idler::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Portal.Recipe_Portal_C"), {FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),8), FItemAmount(UFPProduct_QuantumOscillator::StaticClass(),12), FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),40), FItemAmount(UFPMaterial_Slewring::StaticClass(),2), FItemAmount(UFPMaterial_Servodrive::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PortalSatellite.Recipe_PortalSatellite_C"), {FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),4), FItemAmount(UFPProduct_QuantumOscillator::StaticClass(),8), FItemAmount(UFPProduct_FicsiteMesh::StaticClass(),20), FItemAmount(UFPMaterial_Slewring::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/Train/Signal/Recipe_RailroadPathSignal.Recipe_RailroadPathSignal_C"), {FItemAmount(UFPProduct_Computer::StaticClass(),1), FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPMaterial_Switchblock::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/Train/Signal/Recipe_RailroadBlockSignal.Recipe_RailroadBlockSignal_C"), {FItemAmount(UFPProduct_Computer::StaticClass(),1), FItemAmount(UFPMaterial_TapBox::StaticClass(),1), FItemAmount(UFPMaterial_Contact::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_RailroadTrack.Recipe_RailroadTrack_C"), {FItemAmount(UFPProduct_SteelPlate::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/Train/EndStop/Recipe_RailroadEndStop.Recipe_RailroadEndStop_C"), {FItemAmount(UFPMaterial_Spring::StaticClass(),6), FItemAmount(UFPMaterial_Girder::StaticClass(),2), FItemAmount(UFPProduct_Cement::StaticClass(),12)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/Train/Station/Recipe_TrainPlatformEmpty.Recipe_TrainPlatformEmpty_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),6), FItemAmount(UFPProduct_Cement::StaticClass(),36)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Buildable/Factory/Train/Station/Recipe_TrainPlatformEmpty_02.Recipe_TrainPlatformEmpty_02_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),6), FItemAmount(UFPProduct_Cement::StaticClass(),36), FItemAmount(UFPMaterial_Gauze::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Vehicle/Recipe_FluidTruck.Recipe_FluidTruck_C"), {FItemAmount(UFPMaterial_Axlebox::StaticClass(),6), FItemAmount(UFPMaterial_Motor::StaticClass(),3), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),8), FItemAmount(UFPMaterial_Valvechest::StaticClass(),2), FItemAmount(UFPProduct_Plastic::StaticClass(),20)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_FluidTruckStation.Recipe_FluidTruckStation_C"), {FItemAmount(UFPMaterial_Manifold::StaticClass(),1), FItemAmount(UFPMaterial_Valvechest::StaticClass(),2), FItemAmount(UFPProduct_ModularFrame::StaticClass(),8), FItemAmount(UFPMaterial_TapBox::StaticClass(),4), FItemAmount(UFPProduct_Plastic::StaticClass(),12)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PipeSupportStackable.Recipe_PipeSupportStackable_C"), {FItemAmount(UFPMaterial_Trestle::StaticClass(),1), FItemAmount(UFPMaterial_Strap::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerTower.Recipe_PowerTower_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),4), FItemAmount(UFPMaterial_TapBox::StaticClass(),4), FItemAmount(UFPProduct_Cement::StaticClass(),8)}, 0.0f, {});
}
static void HWStockBatch640(HWFoundations::FBatch& StockChanges, UClass* BaseDesc_GenericBiomass_C)
{
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_PowerTowerPlatform.Recipe_PowerTowerPlatform_C"), {FItemAmount(UFPMaterial_Girder::StaticClass(),4), FItemAmount(UFPMaterial_TapBox::StaticClass(),4), FItemAmount(UFPProduct_Cement::StaticClass(),8), FItemAmount(UFPMaterial_Trestle::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorBeltMk2.Recipe_ConveyorBeltMk2_C"), {FItemAmount(UFPMaterial_Strap::StaticClass(),2), FItemAmount(UFPMaterial_Idler::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConveyorPoleStackable.Recipe_ConveyorPoleStackable_C"), {FItemAmount(UFPMaterial_Trestle::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_JumpPadAdjustable.Recipe_JumpPadAdjustable_C"), {FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPProduct_Rotor::StaticClass(),2), FItemAmount(UFPMaterial_Sheet::StaticClass(),8), FItemAmount(UFPMaterial_TapBox::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_UJellyLandingPad.Recipe_UJellyLandingPad_C"), {FItemAmount(UFPMaterial_Gauze::StaticClass(),6), FItemAmount(UFPMaterial_Channel::StaticClass(),4), FItemAmount(BaseDesc_GenericBiomass_C,160), FItemAmount(UFPMaterial_TapBox::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_StoragePlayer.Recipe_StoragePlayer_C"), {FItemAmount(UFPMaterial_Sheet::StaticClass(),3), FItemAmount(UFPMaterial_Spindle::StaticClass(),1), FItemAmount(UFPMaterial_Rivets::StaticClass(),2)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Mam.Recipe_Mam_C"), {FItemAmount(UFPMaterial_Spindle::StaticClass(),2), FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),3), FItemAmount(UFPProduct_Cable::StaticClass(),8)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Concrete.Recipe_Concrete_C"), {FItemAmount(UFPMaterial_LimeMeal::StaticClass(),3)}, 6.0f, {FItemAmount(UFPProduct_Cement::StaticClass(),2)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Wire.Recipe_Wire_C"), {FItemAmount(UFPMaterial_CuRod::StaticClass(),1)}, 4.0f, {FItemAmount(UFPProduct_Wire::StaticClass(),2)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_Plastic.Recipe_Plastic_C"), {FItemAmount(UFPMaterial_Pellet::StaticClass(),3)}, 6.0f, {FItemAmount(UFPProduct_Plastic::StaticClass(),2)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_Rubber.Recipe_Rubber_C"), {FItemAmount(UFPMaterial_Gum::StaticClass(),3)}, 6.0f, {FItemAmount(UFPProduct_Rubber::StaticClass(),2)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_LiquidFuel.Recipe_LiquidFuel_C"), {FItemAmount(UFPMaterial_Naphtha::StaticClass(),6000)}, 6.0f, {FItemAmount(UFPProduct_LiquidFuel::StaticClass(),4000), FItemAmount(UFPProduct_PolymerResin::StaticClass(),3)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PolymerResin.Recipe_Alternate_PolymerResin_C"), {FItemAmount(UFPMaterial_Naphtha::StaticClass(),6000)}, 6.0f, {FItemAmount(UFPProduct_PolymerResin::StaticClass(),13), FItemAmount(UFPProduct_HeavyOilResidue::StaticClass(),2000)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_HeavyOilResidue.Recipe_Alternate_HeavyOilResidue_C"), {FItemAmount(UFPMaterial_Naphtha::StaticClass(),3000)}, 6.0f, {FItemAmount(UFPProduct_HeavyOilResidue::StaticClass(),4000), FItemAmount(UFPProduct_PolymerResin::StaticClass(),2)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_Diamond_OilBased.Recipe_Alternate_Diamond_OilBased_C"), {FItemAmount(UFPMaterial_Naphtha::StaticClass(),10000)}, 3.0f, {FItemAmount(UFPProduct_Diamond::StaticClass(),2)});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_CrystalOscillator.Recipe_CrystalOscillator_C"), {FItemAmount(UFPMaterial_OpticalFlat::StaticClass(),2), FItemAmount(UFPMaterial_Contact::StaticClass(),4), FItemAmount(UFPProduct_Cable::StaticClass(),20), FItemAmount(UFPProduct_IronPlateReinforced::StaticClass(),5)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_HighSpeedConnector.Recipe_HighSpeedConnector_C"), {FItemAmount(UFPProduct_HighSpeedWire::StaticClass(),40), FItemAmount(UFPMaterial_Contact::StaticClass(),4), FItemAmount(UFPMaterial_EtchedPanel::StaticClass(),1), FItemAmount(UFPProduct_Cable::StaticClass(),4)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_PressureConversionCube.Recipe_PressureConversionCube_C"), {FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),1), FItemAmount(UFPProduct_ModularFrameLightweight::StaticClass(),2), FItemAmount(UFPMaterial_Manifold::StaticClass(),2), FItemAmount(UFPMaterial_Heatstack::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/HadronCollider/Recipe_Diamond.Recipe_Diamond_C"), {FItemAmount(UFPMaterial_GraphiteRod::StaticClass(),3), FItemAmount(UFPMaterial_Shale::StaticClass(),6)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Converter/Recipe_TimeCrystal.Recipe_TimeCrystal_C"), {FItemAmount(UFPProduct_Diamond::StaticClass(),2), FItemAmount(UFPMaterial_Prism::StaticClass(),1)}, 0.0f, {});
  StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_TradingPost.Recipe_TradingPost_C"), {FItemAmount(UHWOutpostKit::StaticClass(),1)}, 0.0f, {});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-3.Schematic_2-3_C"), nullptr, {FItemAmount(UFPMaterial_Spring::StaticClass(),24), FItemAmount(UFPMaterial_Sheet::StaticClass(),16), FItemAmount(UFPProduct_Cable::StaticClass(),25)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-2.Schematic_4-2_C"), nullptr, {FItemAmount(UFPMaterial_Jig::StaticClass(),8), FItemAmount(UFPMaterial_Spindle::StaticClass(),20), FItemAmount(UFPProduct_Wire::StaticClass(),80)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-2.Schematic_6-2_C"), nullptr, {FItemAmount(UFPMaterial_Manifold::StaticClass(),4), FItemAmount(UFPMaterial_Loom::StaticClass(),8), FItemAmount(UFPProduct_Motor::StaticClass(),16)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-3.Schematic_7-3_C"), nullptr, {FItemAmount(UFPMaterial_Liner::StaticClass(),6), FItemAmount(UFPMaterial_Gauze::StaticClass(),60), FItemAmount(UFPProduct_AluminumCasing::StaticClass(),32)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-3.Schematic_8-3_C"), nullptr, {FItemAmount(UFPMaterial_Rack::StaticClass(),12), FItemAmount(UFPProduct_AluminumPlate::StaticClass(),60), FItemAmount(UFPProduct_Computer::StaticClass(),20)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial1.Schematic_Tutorial1_C"), UHWHub20::StaticClass(), {FItemAmount(UFPMaterial_Siderite::StaticClass(),4)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial1_5.Schematic_Tutorial1_5_C"), UHWHub18::StaticClass(), {FItemAmount(UFPMaterial_Crush::StaticClass(),6)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial2.Schematic_Tutorial2_C"), UHWHub19::StaticClass(), {FItemAmount(UFPMaterial_Iron::StaticClass(),4)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial3.Schematic_Tutorial3_C"), UHWHub21::StaticClass(), {FItemAmount(UFPMaterial_Sheet::StaticClass(),4), FItemAmount(UFPMaterial_Rivets::StaticClass(),8)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial4.Schematic_Tutorial4_C"), UHWHub22::StaticClass(), {FItemAmount(UFPMaterial_Spindle::StaticClass(),4), FItemAmount(UFPProduct_Wire::StaticClass(),12)});
  StockChanges.Schematic(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial5.Schematic_Tutorial5_C"), UHWHub23::StaticClass(), {FItemAmount(UFPMaterial_Gear::StaticClass(),4), FItemAmount(UFPProduct_Cement::StaticClass(),10), FItemAmount(UFPProduct_Cable::StaticClass(),8)});
}
bool HWPrepareDrillRecipes();
bool HWPrepareUtilityRecipes();
bool HWPrepareOutpostRecipe();

static void HWPreparePlacementRecipes(UClass* BaseBuildGun,UClass* BaseDesc_Battery_C)
{
 if(!BaseBuildGun||!BaseDesc_Battery_C)return;
 GetMutableDefault<UHWPlaceBreaker>()->Setup(TEXT("Ore Crusher"),{FItemAmount(UFPProduct_IronRod::StaticClass(),4), FItemAmount(UFPProduct_IronPlate::StaticClass(),4)},{FItemAmount(UHWBuildBreaker::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceHearth>()->Setup(TEXT("Smelting Furnace"),{FItemAmount(UFPProduct_IronPlate::StaticClass(),6), FItemAmount(UFPMaterial_Channel::StaticClass(),2)},{FItemAmount(UHWBuildHearth::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceRollstand>()->Setup(TEXT("Rolling Mill"),{FItemAmount(UFPProduct_IronRod::StaticClass(),6), FItemAmount(UFPProduct_IronPlate::StaticClass(),4)},{FItemAmount(UHWBuildRollstand::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceToolbench>()->Setup(TEXT("Machining Center"),{FItemAmount(UFPProduct_IronPlate::StaticClass(),6), FItemAmount(UFPMaterial_Spindle::StaticClass(),2)},{FItemAmount(UHWBuildToolbench::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceFittingtable>()->Setup(TEXT("Mechanical Assembler"),{FItemAmount(UFPMaterial_Channel::StaticClass(),8), FItemAmount(UFPMaterial_Gear::StaticClass(),4), FItemAmount(UFPMaterial_Rivets::StaticClass(),12)},{FItemAmount(UHWBuildFittingtable::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceShaker>()->Setup(TEXT("Ore Separator"),{FItemAmount(UFPMaterial_Channel::StaticClass(),4), FItemAmount(UFPMaterial_Drum::StaticClass(),1), FItemAmount(UFPMaterial_Gear::StaticClass(),4)},{FItemAmount(UHWBuildShaker::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceAlloypot>()->Setup(TEXT("Alloy Furnace"),{FItemAmount(UFPMaterial_Casing::StaticClass(),2), FItemAmount(UFPMaterial_Tube::StaticClass(),4), FItemAmount(UFPMaterial_Liftpump::StaticClass(),1)},{FItemAmount(UHWBuildAlloypot::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceKiln>()->Setup(TEXT("Rotary Kiln"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),16), FItemAmount(UFPProduct_IronRod::StaticClass(),7), FItemAmount(UFPMaterial_Marl::StaticClass(),20), FItemAmount(UFPProduct_Wire::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),10)},{FItemAmount(UHWBuildKiln::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceGantry>()->Setup(TEXT("Assembly Gantry"),{FItemAmount(UFPMaterial_Girder::StaticClass(),96), FItemAmount(UFPMaterial_Gear::StaticClass(),20), FItemAmount(UFPMaterial_Bearingset::StaticClass(),15), FItemAmount(UFPProduct_Cement::StaticClass(),108), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildGantry::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceMelttower>()->Setup(TEXT("Induction Furnace"),{FItemAmount(UFPMaterial_Compressor::StaticClass(),3), FItemAmount(UFPMaterial_Insulator::StaticClass(),12)},{FItemAmount(UHWBuildMelttower::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceCastingwheel>()->Setup(TEXT("Continuous Caster"),{FItemAmount(UFPMaterial_Pressurebed::StaticClass(),6), FItemAmount(UFPMaterial_Motor::StaticClass(),4)},{FItemAmount(UHWBuildCastingwheel::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceStill>()->Setup(TEXT("Solvent Still"),{FItemAmount(UFPProduct_SteelPipe::StaticClass(),18), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),1), FItemAmount(UFPMaterial_Valvechest::StaticClass(),2), FItemAmount(UFPProduct_SteelPlateReinforced::StaticClass(),4)},{FItemAmount(UHWBuildStill::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceMixer>()->Setup(TEXT("Industrial Mixer"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),10), FItemAmount(UFPProduct_IronRod::StaticClass(),5), FItemAmount(UFPProduct_Cement::StaticClass(),7), FItemAmount(UFPMaterial_Spindle::StaticClass(),2)},{FItemAmount(UHWBuildMixer::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceCleanbench>()->Setup(TEXT("Precision Assembler"),{FItemAmount(UFPProduct_SteelPipe::StaticClass(),6), FItemAmount(UFPMaterial_Governor::StaticClass(),1), FItemAmount(UFPMaterial_Insulator::StaticClass(),4), FItemAmount(UFPMaterial_Switchblock::StaticClass(),6)},{FItemAmount(UHWBuildCleanbench::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceWetassembly>()->Setup(TEXT("Hydraulic Press"),{FItemAmount(UFPMaterial_Spindle::StaticClass(),4), FItemAmount(UFPMaterial_Gear::StaticClass(),5), FItemAmount(UFPMaterial_CuTube::StaticClass(),8), FItemAmount(UFPMaterial_Rivets::StaticClass(),22)},{FItemAmount(UHWBuildWetassembly::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceWashdeck>()->Setup(TEXT("Ore Washer"),{FItemAmount(UFPProduct_SteelPlate::StaticClass(),8), FItemAmount(UFPProduct_SteelPipe::StaticClass(),12), FItemAmount(UFPMaterial_Liftpump::StaticClass(),2), FItemAmount(UFPProduct_ModularFrame::StaticClass(),4)},{FItemAmount(UHWBuildWashdeck::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceCylindermill>()->Setup(TEXT("Paper Mill"),{FItemAmount(UFPMaterial_Motor::StaticClass(),3), FItemAmount(UFPMaterial_Manifold::StaticClass(),2), FItemAmount(UFPMaterial_Gauze::StaticClass(),6)},{FItemAmount(UHWBuildCylindermill::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceRidgeRotor>()->Setup(TEXT("Wind Turbine Mk.1"),{FItemAmount(UFPProduct_Motor::StaticClass(),6), FItemAmount(UFPMaterial_Governor::StaticClass(),2), FItemAmount(UFPProduct_SteelPlate::StaticClass(),20), FItemAmount(UFPProduct_Cable::StaticClass(),24)},{FItemAmount(UHWBuildRidgeRotor::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceHighMast>()->Setup(TEXT("Wind Turbine Mk.2"),{FItemAmount(UFPProduct_Computer::StaticClass(),6), FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),10), FItemAmount(BaseDesc_Battery_C,16), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),6), FItemAmount(UFPMaterial_Cubicle::StaticClass(),2), FItemAmount(UFPMaterial_Loom::StaticClass(),8)},{FItemAmount(UHWBuildHighMast::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceSettler>()->Setup(TEXT("Settling Tank"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),24), FItemAmount(UFPMaterial_Tube::StaticClass(),8), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),4)},{FItemAmount(UHWBuildSettler::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlacePreheater>()->Setup(TEXT("Feed Heater"),{FItemAmount(UFPProduct_SteelPipe::StaticClass(),16), FItemAmount(UFPMaterial_Sheet::StaticClass(),12), FItemAmount(UFPProduct_CopperSheet::StaticClass(),8), FItemAmount(UFPMaterial_Fireclay::StaticClass(),8)},{FItemAmount(UHWBuildPreheater::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceFractionator>()->Setup(TEXT("Fractionating Column"),{FItemAmount(UFPProduct_SteelPipe::StaticClass(),24), FItemAmount(UFPProduct_ModularFrame::StaticClass(),8), FItemAmount(UFPMaterial_Liftpump::StaticClass(),2), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),6), FItemAmount(UFPMaterial_Liner::StaticClass(),6)},{FItemAmount(UHWBuildFractionator::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceReactor>()->Setup(TEXT("Process Reactor"),{FItemAmount(UFPMaterial_Casing::StaticClass(),6), FItemAmount(UFPProduct_SteelPipe::StaticClass(),12), FItemAmount(UFPProduct_Rotor::StaticClass(),4), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),4), FItemAmount(UFPMaterial_Liner::StaticClass(),4)},{FItemAmount(UHWBuildReactor::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceFiller>()->Setup(TEXT("Filling Station"),{FItemAmount(UFPProduct_SteelPlate::StaticClass(),6), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),2), FItemAmount(UFPMaterial_Spindle::StaticClass(),4)},{FItemAmount(UHWBuildFiller::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceOilMill>()->Setup(TEXT("Wet Machining Center"),{FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPMaterial_Trestle::StaticClass(),4), FItemAmount(UFPProduct_SteelPipe::StaticClass(),8), FItemAmount(UFPMaterial_Liftpump::StaticClass(),2)},{FItemAmount(UHWBuildOilMill::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceAccelerator>()->Setup(TEXT("Induction Ring"),{FItemAmount(UFPProduct_ModularFrameHeavy::StaticClass(),8), FItemAmount(UFPProduct_Computer::StaticClass(),12), FItemAmount(UFPProduct_Motor::StaticClass(),16), FItemAmount(UFPMaterial_Coil::StaticClass(),20), FItemAmount(UFPMaterial_DrivePack::StaticClass(),4), FItemAmount(UFPMaterial_Rack::StaticClass(),3)},{FItemAmount(UHWBuildAccelerator::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceTransmuter>()->Setup(TEXT("Matter Separator"),{FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),5), FItemAmount(UFPProduct_ComputerSuper::StaticClass(),6), FItemAmount(UFPMaterial_Coil::StaticClass(),20), FItemAmount(UFPMaterial_Coldhead::StaticClass(),4), FItemAmount(UFPMaterial_VacuumBench::StaticClass(),1), FItemAmount(UFPMaterial_Rack::StaticClass(),4)},{FItemAmount(UHWBuildTransmuter::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceImprinter>()->Setup(TEXT("Quantum Imprinter"),{FItemAmount(UFPProduct_ModularFrameFused::StaticClass(),8), FItemAmount(UFPProduct_ComputerSuper::StaticClass(),10), FItemAmount(UFPMaterial_Coldhead::StaticClass(),8), FItemAmount(UFPMaterial_Servoboard::StaticClass(),4), FItemAmount(UFPMaterial_Mirror::StaticClass(),4), FItemAmount(UFPMaterial_Rack::StaticClass(),6)},{FItemAmount(UHWBuildImprinter::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceMineHead>()->Setup(TEXT("Mine Head"),{FItemAmount(UFPProduct_SteelPipe::StaticClass(),12), FItemAmount(UFPProduct_SteelPlate::StaticClass(),6), FItemAmount(UFPMaterial_Bearingset::StaticClass(),4), FItemAmount(UFPMaterial_Liftpump::StaticClass(),2), FItemAmount(UFPMaterial_Jig::StaticClass(),2)},{FItemAmount(UHWBuildMineHead::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceBoiler>()->Setup(TEXT("Water-Tube Boiler"),{FItemAmount(UFPProduct_SteelPipe::StaticClass(),12), FItemAmount(UFPProduct_SteelPlate::StaticClass(),6), FItemAmount(UFPMaterial_Casing::StaticClass(),4), FItemAmount(UFPMaterial_Liftpump::StaticClass(),2), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),2)},{FItemAmount(UHWBuildBoiler::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceSteamTurbine>()->Setup(TEXT("Steam Turbine"),{FItemAmount(UFPMaterial_Turbine::StaticClass(),2), FItemAmount(UFPMaterial_Tube::StaticClass(),8), FItemAmount(UFPMaterial_Bearingset::StaticClass(),4), FItemAmount(UFPMaterial_Coil::StaticClass(),8), FItemAmount(UFPMaterial_TapBox::StaticClass(),4), FItemAmount(UFPMaterial_Loom::StaticClass(),2)},{FItemAmount(UHWBuildSteamTurbine::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceRopeway>()->Setup(TEXT("Ropeway Terminal"),{FItemAmount(UFPMaterial_Sheave::StaticClass(),4), FItemAmount(UFPMaterial_HaulRope::StaticClass(),8), FItemAmount(UFPMaterial_HaulSkip::StaticClass(),1), FItemAmount(UFPMaterial_Girder::StaticClass(),6), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),2)},{FItemAmount(UHWBuildRopeway::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPMechanicalAssembler>()->Setup(TEXT("Assembly Line"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),18), FItemAmount(UFPMaterial_Channel::StaticClass(),12), FItemAmount(UFPMaterial_Spindle::StaticClass(),4), FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPMaterial_Rivets::StaticClass(),18), FItemAmount(UFPProduct_Wire::StaticClass(),18)},{FItemAmount(UHWBuildDPMechanicalAssembler::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPBlastFurnace>()->Setup(TEXT("Blast Furnace"),{FItemAmount(UFPMaterial_Casing::StaticClass(),8), FItemAmount(UFPMaterial_Gear::StaticClass(),15), FItemAmount(UFPMaterial_CuTube::StaticClass(),24), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),10), FItemAmount(UFPProduct_Cement::StaticClass(),108), FItemAmount(UFPMaterial_Marl::StaticClass(),24)},{FItemAmount(UHWBuildDPBlastFurnace::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPSteelConverter>()->Setup(TEXT("Steel Converter"),{FItemAmount(UFPMaterial_DPSteelPlate::StaticClass(),72), FItemAmount(UFPMaterial_Girder::StaticClass(),60), FItemAmount(UFPMaterial_Refractory::StaticClass(),108), FItemAmount(UFPMaterial_DPPressureShell::StaticClass(),5), FItemAmount(UFPMaterial_Gear::StaticClass(),20), FItemAmount(UFPMaterial_Bearingset::StaticClass(),15), FItemAmount(UFPMaterial_Motor::StaticClass(),4), FItemAmount(UFPProduct_Cement::StaticClass(),108), FItemAmount(UFPMaterial_Steel::StaticClass(),15)},{FItemAmount(UHWBuildDPSteelConverter::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPForgingHammer>()->Setup(TEXT("Forging Hammer"),{FItemAmount(UFPMaterial_Girder::StaticClass(),60), FItemAmount(UFPMaterial_Casing::StaticClass(),8), FItemAmount(UFPMaterial_Spindle::StaticClass(),8), FItemAmount(UFPMaterial_Gear::StaticClass(),15), FItemAmount(UFPMaterial_Bearingset::StaticClass(),15), FItemAmount(UFPProduct_Cement::StaticClass(),96), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildDPForgingHammer::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPWheelLathe>()->Setup(TEXT("Wheel Lathe"),{FItemAmount(UFPMaterial_Girder::StaticClass(),36), FItemAmount(UFPMaterial_Casing::StaticClass(),5), FItemAmount(UFPMaterial_Gear::StaticClass(),12), FItemAmount(UFPMaterial_Bearingset::StaticClass(),12), FItemAmount(UFPMaterial_Motor::StaticClass(),3), FItemAmount(UFPProduct_Cement::StaticClass(),48), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildDPWheelLathe::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPMatteSmelter>()->Setup(TEXT("Matte Smelter"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),18), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),72), FItemAmount(UFPMaterial_Marl::StaticClass(),24)},{FItemAmount(UHWBuildDPMatteSmelter::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPCopperConverter>()->Setup(TEXT("Copper Converter"),{FItemAmount(UFPMaterial_Spindle::StaticClass(),5), FItemAmount(UFPMaterial_Gear::StaticClass(),10), FItemAmount(UFPMaterial_CuTube::StaticClass(),20), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),60), FItemAmount(UFPMaterial_Marl::StaticClass(),24)},{FItemAmount(UHWBuildDPCopperConverter::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPContinuousCaster>()->Setup(TEXT("Billet Caster"),{FItemAmount(UFPMaterial_Casing::StaticClass(),5), FItemAmount(UFPMaterial_Spindle::StaticClass(),8), FItemAmount(UFPMaterial_CuTube::StaticClass(),24), FItemAmount(UFPProduct_Cement::StaticClass(),36)},{FItemAmount(UHWBuildDPContinuousCaster::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPLimeSlaker>()->Setup(TEXT("Lime Slaker"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),18), FItemAmount(UFPMaterial_Liftpump::StaticClass(),2), FItemAmount(UFPMaterial_Spindle::StaticClass(),3), FItemAmount(UFPProduct_Cement::StaticClass(),18)},{FItemAmount(UHWBuildDPLimeSlaker::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPClinkerCooler>()->Setup(TEXT("Clinker Cooler"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),36), FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),36)},{FItemAmount(UHWBuildDPClinkerCooler::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPCementMill>()->Setup(TEXT("Cement Mill"),{FItemAmount(UFPMaterial_Casing::StaticClass(),6), FItemAmount(UFPMaterial_Gear::StaticClass(),15), FItemAmount(UFPProduct_Cement::StaticClass(),48)},{FItemAmount(UHWBuildDPCementMill::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPPrecastBed>()->Setup(TEXT("Precast Bed"),{FItemAmount(UFPMaterial_Girder::StaticClass(),30), FItemAmount(UFPMaterial_DPRebar::StaticClass(),60), FItemAmount(UFPProduct_Cement::StaticClass(),72), FItemAmount(UFPMaterial_Rivets::StaticClass(),36), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildDPPrecastBed::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPSlagGranulator>()->Setup(TEXT("Slag Granulator"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),15), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPMaterial_Tube::StaticClass(),12), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),5), FItemAmount(UFPProduct_Cement::StaticClass(),36)},{FItemAmount(UHWBuildDPSlagGranulator::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPTunnelKiln>()->Setup(TEXT("Tunnel Kiln"),{FItemAmount(UFPMaterial_Channel::StaticClass(),24), FItemAmount(UFPMaterial_Spindle::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),60), FItemAmount(UFPMaterial_Marl::StaticClass(),24)},{FItemAmount(UHWBuildDPTunnelKiln::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPGlassFurnace>()->Setup(TEXT("Glass Furnace"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),18), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPProduct_Cement::StaticClass(),60), FItemAmount(UFPMaterial_Marl::StaticClass(),24)},{FItemAmount(UHWBuildDPGlassFurnace::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPFloatBath>()->Setup(TEXT("Float Bath"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),15), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPMaterial_Spindle::StaticClass(),5), FItemAmount(UFPProduct_Cement::StaticClass(),48)},{FItemAmount(UHWBuildDPFloatBath::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPAnnealingLehr>()->Setup(TEXT("Annealing Lehr"),{FItemAmount(UFPMaterial_Spindle::StaticClass(),10), FItemAmount(UFPProduct_Wire::StaticClass(),36), FItemAmount(UFPProduct_Cement::StaticClass(),48)},{FItemAmount(UHWBuildDPAnnealingLehr::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPFibreBushing>()->Setup(TEXT("Fibre Bushing"),{FItemAmount(UFPMaterial_Girder::StaticClass(),36), FItemAmount(UFPMaterial_Refractory::StaticClass(),48), FItemAmount(UFPMaterial_DPCeramic::StaticClass(),24), FItemAmount(UFPMaterial_CuTube::StaticClass(),24), FItemAmount(UFPMaterial_Motor::StaticClass(),3), FItemAmount(UFPProduct_Cement::StaticClass(),48), FItemAmount(UFPMaterial_Steel::StaticClass(),15)},{FItemAmount(UHWBuildDPFibreBushing::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPTimberSplitter>()->Setup(TEXT("Timber Splitter"),{FItemAmount(UFPMaterial_Iron::StaticClass(),2), FItemAmount(UFPProduct_IronRod::StaticClass(),2), FItemAmount(UFPProduct_Wire::StaticClass(),4)},{FItemAmount(UHWBuildDPTimberSplitter::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPPropagationNursery>()->Setup(TEXT("Propagation Nursery"),{FItemAmount(UFPProduct_IronRod::StaticClass(),8), FItemAmount(UFPProduct_Wire::StaticClass(),10), FItemAmount(UFPProduct_Cement::StaticClass(),12)},{FItemAmount(UHWBuildDPPropagationNursery::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPPaperMill>()->Setup(TEXT("Sheet Former"),{FItemAmount(UFPMaterial_Spindle::StaticClass(),8), FItemAmount(UFPMaterial_Gear::StaticClass(),10), FItemAmount(UFPMaterial_Rivets::StaticClass(),29)},{FItemAmount(UHWBuildDPPaperMill::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPFilterPress>()->Setup(TEXT("Filter Press"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),18), FItemAmount(UFPMaterial_Channel::StaticClass(),12), FItemAmount(UFPMaterial_Spindle::StaticClass(),3), FItemAmount(UFPMaterial_Gear::StaticClass(),5), FItemAmount(UFPMaterial_Rivets::StaticClass(),22)},{FItemAmount(UHWBuildDPFilterPress::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPSettlingTank>()->Setup(TEXT("Clarifier"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),24), FItemAmount(UFPProduct_Cement::StaticClass(),36), FItemAmount(UFPMaterial_Tube::StaticClass(),10), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),3), FItemAmount(UFPMaterial_Rivets::StaticClass(),15)},{FItemAmount(UHWBuildDPSettlingTank::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPCokeOvenBattery>()->Setup(TEXT("Coke Oven Battery"),{FItemAmount(UFPMaterial_Tube::StaticClass(),24), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),12), FItemAmount(UFPProduct_Cement::StaticClass(),96)},{FItemAmount(UHWBuildDPCokeOvenBattery::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPGasScrubber>()->Setup(TEXT("Gas Scrubber"),{FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPMaterial_CuTube::StaticClass(),20), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),48), FItemAmount(UFPMaterial_Tube::StaticClass(),12)},{FItemAmount(UHWBuildDPGasScrubber::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPTarStill>()->Setup(TEXT("Tar Still"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),36), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),10), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPProduct_Cement::StaticClass(),48), FItemAmount(UFPMaterial_Tube::StaticClass(),12)},{FItemAmount(UHWBuildDPTarStill::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPRecoveryBoiler>()->Setup(TEXT("Recovery Boiler"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),36), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),12), FItemAmount(UFPMaterial_Liftpump::StaticClass(),4), FItemAmount(UFPProduct_Cement::StaticClass(),72), FItemAmount(UFPMaterial_Marl::StaticClass(),24)},{FItemAmount(UHWBuildDPRecoveryBoiler::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPProcessReactor>()->Setup(TEXT("Reaction Train"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),18), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPProduct_Cement::StaticClass(),36), FItemAmount(UFPMaterial_Tube::StaticClass(),12)},{FItemAmount(UHWBuildDPProcessReactor::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPAcidPlant>()->Setup(TEXT("Acid Plant"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),36), FItemAmount(UFPMaterial_Liftpump::StaticClass(),5), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),15), FItemAmount(UFPProduct_Cement::StaticClass(),84)},{FItemAmount(UHWBuildDPAcidPlant::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPSolventStill>()->Setup(TEXT("Extraction Still"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),30), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPProduct_Cement::StaticClass(),36), FItemAmount(UFPMaterial_Tube::StaticClass(),12)},{FItemAmount(UHWBuildDPSolventStill::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPFibreGrader>()->Setup(TEXT("Fibre Grader"),{FItemAmount(UFPMaterial_Spindle::StaticClass(),5), FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPMaterial_CuTube::StaticClass(),12), FItemAmount(UFPProduct_Cement::StaticClass(),24)},{FItemAmount(UHWBuildDPFibreGrader::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPPulpDigester>()->Setup(TEXT("Pulp Digester"),{FItemAmount(UFPMaterial_Girder::StaticClass(),42), FItemAmount(UFPMaterial_Liftpump::StaticClass(),4), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),12), FItemAmount(UFPMaterial_Seal::StaticClass(),15), FItemAmount(UFPMaterial_DPProcessInstrument::StaticClass(),5), FItemAmount(UFPProduct_Cement::StaticClass(),60), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildDPPulpDigester::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPFeedHeater>()->Setup(TEXT("Feedwater Evaporator"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),36), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPMaterial_DPProcessInstrument::StaticClass(),3), FItemAmount(UFPMaterial_Seal::StaticClass(),10), FItemAmount(UFPProduct_Cement::StaticClass(),36), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildDPFeedHeater::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPFractionatingColumn>()->Setup(TEXT("Vacuum Column"),{FItemAmount(UFPMaterial_DPPressureShell::StaticClass(),11), FItemAmount(UFPMaterial_Girder::StaticClass(),84), FItemAmount(UFPMaterial_CuTube::StaticClass(),60), FItemAmount(UFPMaterial_Liftpump::StaticClass(),6), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),20), FItemAmount(UFPMaterial_Seal::StaticClass(),24), FItemAmount(UFPProduct_Cement::StaticClass(),108), FItemAmount(UFPMaterial_Tube::StaticClass(),20), FItemAmount(UFPMaterial_Steel::StaticClass(),15)},{FItemAmount(UHWBuildDPFractionatingColumn::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPRubberCalender>()->Setup(TEXT("Rubber Calender"),{FItemAmount(UFPMaterial_Girder::StaticClass(),36), FItemAmount(UFPMaterial_Casing::StaticClass(),5), FItemAmount(UFPMaterial_Spindle::StaticClass(),8), FItemAmount(UFPMaterial_Bearingset::StaticClass(),12), FItemAmount(UFPMaterial_Motor::StaticClass(),3), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPProduct_Cement::StaticClass(),48), FItemAmount(UFPMaterial_Steel::StaticClass(),15)},{FItemAmount(UHWBuildDPRubberCalender::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPCoilWinder>()->Setup(TEXT("Coil Winder"),{FItemAmount(UFPMaterial_Channel::StaticClass(),10), FItemAmount(UFPMaterial_Spindle::StaticClass(),3), FItemAmount(UFPMaterial_Gear::StaticClass(),5), FItemAmount(UFPMaterial_Rivets::StaticClass(),15), FItemAmount(UFPProduct_Wire::StaticClass(),24)},{FItemAmount(UHWBuildDPCoilWinder::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPPrecisionAssembler>()->Setup(TEXT("Electronics Line"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),18), FItemAmount(UFPMaterial_Spindle::StaticClass(),5), FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPMaterial_Spring::StaticClass(),5), FItemAmount(UFPMaterial_Rivets::StaticClass(),22)},{FItemAmount(UHWBuildDPPrecisionAssembler::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPCalibrationBench>()->Setup(TEXT("Calibration Bench"),{FItemAmount(UFPMaterial_Sheet::StaticClass(),15), FItemAmount(UFPProduct_Wire::StaticClass(),30), FItemAmount(UFPMaterial_Gear::StaticClass(),5), FItemAmount(UFPMaterial_Spindle::StaticClass(),3)},{FItemAmount(UHWBuildDPCalibrationBench::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPEtchingLine>()->Setup(TEXT("Etching Line"),{FItemAmount(UFPMaterial_Girder::StaticClass(),36), FItemAmount(UFPMaterial_Liftpump::StaticClass(),5), FItemAmount(UFPMaterial_CuTube::StaticClass(),18), FItemAmount(UFPMaterial_Seal::StaticClass(),18), FItemAmount(UFPProduct_Cement::StaticClass(),48), FItemAmount(UFPMaterial_Steel::StaticClass(),15)},{FItemAmount(UHWBuildDPEtchingLine::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPElectrolyticRecoveryCell>()->Setup(TEXT("Electrolytic Recovery Cell"),{FItemAmount(UFPMaterial_Girder::StaticClass(),36), FItemAmount(UFPMaterial_Ribbon::StaticClass(),36), FItemAmount(UFPMaterial_DPCeramic::StaticClass(),24), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),48), FItemAmount(UFPMaterial_Steel::StaticClass(),15)},{FItemAmount(UHWBuildDPElectrolyticRecoveryCell::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPAirCompressor>()->Setup(TEXT("Air Compressor"),{FItemAmount(UFPMaterial_Casing::StaticClass(),3), FItemAmount(UFPMaterial_Spindle::StaticClass(),3), FItemAmount(UFPMaterial_Gear::StaticClass(),5), FItemAmount(UFPMaterial_Rivets::StaticClass(),20)},{FItemAmount(UHWBuildDPAirCompressor::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPAirCondenser>()->Setup(TEXT("Air Condenser"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),36), FItemAmount(UFPMaterial_Liftpump::StaticClass(),2), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),5), FItemAmount(UFPProduct_Cement::StaticClass(),24), FItemAmount(UFPMaterial_Tube::StaticClass(),12)},{FItemAmount(UHWBuildDPAirCondenser::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPSurfaceCondenser>()->Setup(TEXT("Surface Condenser"),{FItemAmount(UFPMaterial_CuTube::StaticClass(),72), FItemAmount(UFPMaterial_Girder::StaticClass(),36), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),10), FItemAmount(UFPMaterial_Seal::StaticClass(),15), FItemAmount(UFPProduct_Cement::StaticClass(),60), FItemAmount(UFPMaterial_Tube::StaticClass(),16), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildDPSurfaceCondenser::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPCoolingTower>()->Setup(TEXT("Cooling Tower"),{FItemAmount(UFPMaterial_Girder::StaticClass(),48), FItemAmount(UFPMaterial_Liftpump::StaticClass(),3), FItemAmount(UFPMaterial_Motor::StaticClass(),3), FItemAmount(UFPMaterial_DPFilterCloth::StaticClass(),12), FItemAmount(UFPProduct_Cement::StaticClass(),72), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildDPCoolingTower::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPPressureSwingSeparator>()->Setup(TEXT("Pressure Swing Separator"),{FItemAmount(UFPMaterial_DPPressureShell::StaticClass(),8), FItemAmount(UFPMaterial_Liftpump::StaticClass(),4), FItemAmount(UFPMaterial_Checkvalve::StaticClass(),15), FItemAmount(UFPMaterial_DPFilterCloth::StaticClass(),12), FItemAmount(UFPMaterial_CuTube::StaticClass(),24), FItemAmount(UFPProduct_Cement::StaticClass(),60), FItemAmount(UFPMaterial_Steel::StaticClass(),15)},{FItemAmount(UHWBuildDPPressureSwingSeparator::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPWorkshopBench>()->Setup(TEXT("Workshop Bench"),{FItemAmount(UFPMaterial_Iron::StaticClass(),3), FItemAmount(UFPProduct_IronRod::StaticClass(),8), FItemAmount(UFPMaterial_Sheet::StaticClass(),12)},{FItemAmount(UHWBuildDPWorkshopBench::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPTransportWorkshop>()->Setup(TEXT("Transport Workshop"),{FItemAmount(UFPMaterial_Channel::StaticClass(),15), FItemAmount(UFPMaterial_Gear::StaticClass(),8), FItemAmount(UFPProduct_Cement::StaticClass(),48)},{FItemAmount(UHWBuildDPTransportWorkshop::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceDPRailServiceDepot>()->Setup(TEXT("Rail Service Depot"),{FItemAmount(UFPMaterial_Girder::StaticClass(),72), FItemAmount(UFPMaterial_Motor::StaticClass(),4), FItemAmount(UFPMaterial_Gear::StaticClass(),15), FItemAmount(UFPProduct_Cement::StaticClass(),96), FItemAmount(UFPMaterial_Steel::StaticClass(),12)},{FItemAmount(UHWBuildDPRailServiceDepot::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceFieldCrusher>()->Setup(TEXT("Sample Crusher"),{},{FItemAmount(UHWBuildFieldCrusher::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceFieldFurnace>()->Setup(TEXT("Crucible Furnace"),{},{FItemAmount(UHWBuildFieldFurnace::StaticClass(),1)},1,BaseBuildGun);
 GetMutableDefault<UHWPlaceFieldPress>()->Setup(TEXT("Workshop Press"),{},{FItemAmount(UHWBuildFieldPress::StaticClass(),1)},1,BaseBuildGun);
}

static TArray<HWFoundations::FRouteDefinition> HWProductionRoutes()
{
  TArray<HWFoundations::FRouteDefinition> RoutingPlans={
   {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_IronPlate.Recipe_IronPlate_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_IronRod.Recipe_IronRod_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotIron.Recipe_IngotIron_C"),TEXT("Build_SmelterMk1_C"),AHWPlantHearth::StaticClass(),true,nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Biomass_Leaves.Recipe_Biomass_Leaves_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Biomass_Wood.Recipe_Biomass_Wood_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Cable.Recipe_Cable_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Wire.Recipe_Wire_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotCopper.Recipe_IngotCopper_C"),TEXT("Build_SmelterMk1_C"),AHWPlantHearth::StaticClass(),true,nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Concrete.Recipe_Concrete_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantFittingtable::StaticClass(),true,nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_IronPlateReinforced.Recipe_IronPlateReinforced_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Screw.Recipe_Screw_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_SteelBeam.Recipe_SteelBeam_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_SteelPipe.Recipe_SteelPipe_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotSteel.Recipe_IngotSteel_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass(),true,AHWPlantFieldFurnace::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_2.Recipe_SpaceElevatorPart_2_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Silica.Recipe_Silica_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_ResidualFuel.Recipe_ResidualFuel_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_Plastic.Recipe_Plastic_C"),TEXT("Build_OilRefinery_C"),AHWPlantRollstand::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_CircuitBoard.Recipe_CircuitBoard_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_Rubber.Recipe_Rubber_C"),TEXT("Build_OilRefinery_C"),AHWPlantKiln::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_ResidualRubber.Recipe_ResidualRubber_C"),TEXT("Build_OilRefinery_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_LiquidFuel.Recipe_LiquidFuel_C"),TEXT("Build_OilRefinery_C"),AHWPlantStill::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_ResidualPlastic.Recipe_ResidualPlastic_C"),TEXT("Build_OilRefinery_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_PetroleumCoke.Recipe_PetroleumCoke_C"),TEXT("Build_OilRefinery_C"),AHWPlantKiln::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_EncasedIndustrialBeam.Recipe_EncasedIndustrialBeam_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_Motor.Recipe_Motor_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_Stator.Recipe_Stator_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_3.Recipe_SpaceElevatorPart_3_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Quickwire.Recipe_Quickwire_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_QuartzCrystal.Recipe_QuartzCrystal_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_CrystalOscillator.Recipe_CrystalOscillator_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Equipment/Recipe_SpikedRebar.Recipe_SpikedRebar_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Blender/Recipe_NitricAcid.Recipe_NitricAcid_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Equipment/Recipe_Nobelisk.Recipe_Nobelisk_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_PlutoniumFuelRod.Recipe_PlutoniumFuelRod_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_PlutoniumCell.Recipe_PlutoniumCell_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_PressureConversionCube.Recipe_PressureConversionCube_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantGantry::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/HadronCollider/Recipe_Plutonium.Recipe_Plutonium_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Blender/Recipe_NonFissileUranium.Recipe_NonFissileUranium_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_CopperDust.Recipe_CopperDust_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_9.Recipe_SpaceElevatorPart_9_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_PackagedNitricAcid.Recipe_PackagedNitricAcid_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_UnpackageNitricAcid.Recipe_UnpackageNitricAcid_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/Recipe_TimeCrystal.Recipe_TimeCrystal_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/HadronCollider/Recipe_Diamond.Recipe_Diamond_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_SAMFluctuator.Recipe_SAMFluctuator_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotSAM.Recipe_IngotSAM_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Coal_Iron.Recipe_Coal_Iron_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Coal_Limestone.Recipe_Coal_Limestone_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Copper_Quartz.Recipe_Copper_Quartz_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Iron_Limestone.Recipe_Iron_Limestone_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Quartz_Coal.Recipe_Quartz_Coal_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_FicsiteMesh.Recipe_FicsiteMesh_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/Recipe_FicsiteIngot_Iron.Recipe_FicsiteIngot_Iron_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/Recipe_FicsiteIngot_AL.Recipe_FicsiteIngot_AL_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/Recipe_FicsiteIngot_CAT.Recipe_FicsiteIngot_CAT_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_10.Recipe_SpaceElevatorPart_10_C"),TEXT("Build_Blender_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Bauxite_Copper.Recipe_Bauxite_Copper_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Nitrogen_Bauxite.Recipe_Nitrogen_Bauxite_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Quartz_Bauxite.Recipe_Quartz_Bauxite_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Caterium_Copper.Recipe_Caterium_Copper_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Caterium_Quartz.Recipe_Caterium_Quartz_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Nitrogen_Caterium.Recipe_Nitrogen_Caterium_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Bauxite_Caterium.Recipe_Bauxite_Caterium_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Copper_Sulfur.Recipe_Copper_Sulfur_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Limestone_Sulfur.Recipe_Limestone_Sulfur_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Sulfur_Coal.Recipe_Sulfur_Coal_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Sulfur_Iron.Recipe_Sulfur_Iron_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/ResourceConversion/Recipe_Uranium_Bauxite.Recipe_Uranium_Bauxite_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/QuantumEncoder/Recipe_SyntheticPowerShard.Recipe_SyntheticPowerShard_C"),TEXT("Build_QuantumEncoder_C"),AHWPlantImprinter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/Recipe_DarkEnergy.Recipe_DarkEnergy_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/Recipe_QuantumEnergy.Recipe_QuantumEnergy_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/HadronCollider/Recipe_DarkMatter.Recipe_DarkMatter_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/QuantumEncoder/Recipe_SuperpositionOscillator.Recipe_SuperpositionOscillator_C"),TEXT("Build_QuantumEncoder_C"),AHWPlantImprinter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/QuantumEncoder/Recipe_TemporalProcessor.Recipe_TemporalProcessor_C"),TEXT("Build_QuantumEncoder_C"),AHWPlantImprinter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_12.Recipe_SpaceElevatorPart_12_C"),TEXT("Build_QuantumEncoder_C"),AHWPlantImprinter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_PackagedRocketFuel.Recipe_PackagedRocketFuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_UnpackageRocketFuel.Recipe_UnpackageRocketFuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Blender/Recipe_RocketFuel.Recipe_RocketFuel_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_IonizedFuel.Recipe_IonizedFuel_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_PackagedIonizedFuel.Recipe_PackagedIonizedFuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_UnpackageIonizedFuel.Recipe_UnpackageIonizedFuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_HeatSink.Recipe_HeatSink_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantWetassembly::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Blender/Recipe_CoolingSystem.Recipe_CoolingSystem_C"),TEXT("Build_Blender_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Blender/Recipe_FusedModularFrame.Recipe_FusedModularFrame_C"),TEXT("Build_Blender_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_GasTank.Recipe_GasTank_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_PackagedNitrogen.Recipe_PackagedNitrogen_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_UnpackageNitrogen.Recipe_UnpackageNitrogen_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_ElectromagneticControlRod.Recipe_ElectromagneticControlRod_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_6.Recipe_SpaceElevatorPart_6_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_UraniumCell.Recipe_UraniumCell_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_NuclearFuelRod.Recipe_NuclearFuelRod_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_MotorTurbo.Recipe_MotorTurbo_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_8.Recipe_SpaceElevatorPart_8_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_ComputerSuper.Recipe_ComputerSuper_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_AluminumCasing.Recipe_AluminumCasing_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_AluminumSheet.Recipe_AluminumSheet_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantWetassembly::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotAluminum.Recipe_IngotAluminum_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass(),true,AHWPlantFieldFurnace::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_AluminaSolution.Recipe_AluminaSolution_C"),TEXT("Build_OilRefinery_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_AluminumScrap.Recipe_AluminumScrap_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_PackagedAlumina.Recipe_PackagedAlumina_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_UnpackageAlumina.Recipe_UnpackageAlumina_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_RadioControlUnit.Recipe_RadioControlUnit_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_FluidCanister.Recipe_FluidCanister_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_Fuel.Recipe_Fuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Turbofuel.Recipe_Alternate_Turbofuel_C"),TEXT("Build_OilRefinery_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_PackagedTurboFuel.Recipe_PackagedTurboFuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_UnpackageFuel.Recipe_UnpackageFuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_UnpackageTurboFuel.Recipe_UnpackageTurboFuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_LiquidBiofuel.Recipe_LiquidBiofuel_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_PackagedBiofuel.Recipe_PackagedBiofuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_UnpackageBioFuel.Recipe_UnpackageBioFuel_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_PackagedCrudeOil.Recipe_PackagedCrudeOil_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_UnpackageOil.Recipe_UnpackageOil_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_PackagedOilResidue.Recipe_PackagedOilResidue_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_UnpackageOilResidue.Recipe_UnpackageOilResidue_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_PackagedWater.Recipe_PackagedWater_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_UnpackageWater.Recipe_UnpackageWater_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Coal_1.Recipe_Alternate_Coal_1_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantHearth::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Coal_2.Recipe_Alternate_Coal_2_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantHearth::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_EnrichedCoal.Recipe_Alternate_EnrichedCoal_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_Computer.Recipe_Computer_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_ModularFrameHeavy.Recipe_ModularFrameHeavy_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_4.Recipe_SpaceElevatorPart_4_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_5.Recipe_SpaceElevatorPart_5_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Equipment/Recipe_GunpowderMK2.Recipe_GunpowderMK2_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_HighSpeedConnector.Recipe_HighSpeedConnector_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Equipment/Recipe_Gunpowder.Recipe_Gunpowder_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_ModularFrame.Recipe_ModularFrame_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_Rotor.Recipe_Rotor_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_CopperSheet.Recipe_CopperSheet_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_1.Recipe_SpaceElevatorPart_1_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Fabric.Recipe_Fabric_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Biofuel.Recipe_Biofuel_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Assembler/Recipe_AILimiter.Recipe_AILimiter_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/Rifle/Ammo/Recipe_CartridgeChaos.Recipe_CartridgeChaos_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/Rifle/Ammo/Recipe_CartridgeChaos_Packaged.Recipe_CartridgeChaos_Packaged_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/Rifle/Ammo/Recipe_CartridgeSmart.Recipe_CartridgeSmart_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/RebarGun/Ammo/Recipe_Rebar_Stunshot.Recipe_Rebar_Stunshot_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/RebarGun/Ammo/Recipe_Rebar_Spreadshot.Recipe_Rebar_Spreadshot_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/RebarGun/Ammo/Recipe_Rebar_Explosive.Recipe_Rebar_Explosive_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Equipment/Recipe_FilterHazmat.Recipe_FilterHazmat_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/NobeliskDetonator/Ammo/Recipe_NobeliskShockwave.Recipe_NobeliskShockwave_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/NobeliskDetonator/Ammo/Recipe_NobeliskGas.Recipe_NobeliskGas_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/NobeliskDetonator/Ammo/Recipe_NobeliskCluster.Recipe_NobeliskCluster_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Equipment/Recipe_FilterGasMask.Recipe_FilterGasMask_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Equipment/Recipe_Cartridge.Recipe_Cartridge_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasWreath.Recipe_XmasWreath_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Holiday/Recipe_Snowball.Recipe_Snowball_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasStar.Recipe_XmasStar_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasBall3.Recipe_XmasBall3_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasBall4.Recipe_XmasBall4_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasBallCluster.Recipe_XmasBallCluster_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasBall1.Recipe_XmasBall1_C"),TEXT("Build_SmelterMk1_C"),AHWPlantHearth::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasBall2.Recipe_XmasBall2_C"),TEXT("Build_SmelterMk1_C"),AHWPlantHearth::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_Snow.Recipe_Snow_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasBranch.Recipe_XmasBranch_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_XmasBow.Recipe_XmasBow_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Parts/Recipe_CandyCane.Recipe_CandyCane_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Equipment/NobeliskDetonator/Ammo/Recipe_NobeliskNuke.Recipe_NobeliskNuke_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_PowerCrystalShard_3.Recipe_PowerCrystalShard_3_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_PowerCrystalShard_2.Recipe_PowerCrystalShard_2_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_PowerCrystalShard_1.Recipe_PowerCrystalShard_1_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PolyesterFabric.Recipe_Alternate_PolyesterFabric_C"),TEXT("Build_OilRefinery_C"),AHWPlantWashdeck::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Biomass_Mycelia.Recipe_Biomass_Mycelia_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Smelter/Recipe_IngotCaterium.Recipe_IngotCaterium_C"),TEXT("Build_SmelterMk1_C"),AHWPlantHearth::StaticClass(),true,AHWPlantFieldFurnace::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/QuantumEncoder/Recipe_AlienPowerFuel.Recipe_AlienPowerFuel_C"),TEXT("Build_QuantumEncoder_C"),AHWPlantImprinter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Protein_Stinger.Recipe_Protein_Stinger_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Protein_Crab.Recipe_Protein_Crab_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_AlienDNACapsule.Recipe_AlienDNACapsule_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass(),true,AHWPlantFieldPress::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Biomass_AlienProtein.Recipe_Biomass_AlienProtein_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Protein_Spitter.Recipe_Protein_Spitter_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_Protein_Hog.Recipe_Protein_Hog_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantBreaker::StaticClass(),true,AHWPlantFieldCrusher::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Converter/Recipe_Ficsonium.Recipe_Ficsonium_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/HadronCollider/Recipe_FicsoniumFuelRod.Recipe_FicsoniumFuelRod_C"),TEXT("Build_QuantumEncoder_C"),AHWPlantImprinter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/HadronCollider/Recipe_SingularityCell.Recipe_SingularityCell_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_11.Recipe_SpaceElevatorPart_11_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Manufacturer/Recipe_Battery.Recipe_Battery_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/OilRefinery/Recipe_SulfuricAcid.Recipe_SulfuricAcid_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/SpaceElevatorParts/Recipe_SpaceElevatorPart_7.Recipe_SpaceElevatorPart_7_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_PackagedSulfuricAcid.Recipe_PackagedSulfuricAcid_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Packager/Recipe_UnpackageSulfuricAcid.Recipe_UnpackageSulfuricAcid_C"),TEXT("Build_Packager_C"),AHWPlantFiller::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Wire_2.Recipe_Alternate_Wire_2_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Wire_1.Recipe_Alternate_Wire_1_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_UraniumCell_1.Recipe_Alternate_UraniumCell_1_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_TurboMotor_1.Recipe_Alternate_TurboMotor_1_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Stator.Recipe_Alternate_Stator_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Silica.Recipe_Alternate_Silica_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Screw_2.Recipe_Alternate_Screw_2_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Screw.Recipe_Alternate_Screw_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Rotor.Recipe_Alternate_Rotor_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_EncasedIndustrialBeam.Recipe_Alternate_EncasedIndustrialBeam_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_ReinforcedIronPlate_2.Recipe_Alternate_ReinforcedIronPlate_2_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_ReinforcedIronPlate_1.Recipe_Alternate_ReinforcedIronPlate_1_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_RadioControlUnit_1.Recipe_Alternate_RadioControlUnit_1_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Quickwire.Recipe_Alternate_Quickwire_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Plastic_1.Recipe_Alternate_Plastic_1_C"),TEXT("Build_OilRefinery_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_NuclearFuelRod_1.Recipe_Alternate_NuclearFuelRod_1_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Motor_1.Recipe_Alternate_Motor_1_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_ModularFrame.Recipe_Alternate_ModularFrame_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_IngotSteel_2.Recipe_Alternate_IngotSteel_2_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_IngotSteel_1.Recipe_Alternate_IngotSteel_1_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_IngotIron.Recipe_Alternate_IngotIron_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_HighSpeedConnector.Recipe_Alternate_HighSpeedConnector_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_ModularFrameHeavy.Recipe_Alternate_ModularFrameHeavy_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_HeatSink_1.Recipe_Alternate_HeatSink_1_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Gunpowder_1.Recipe_Alternate_Gunpowder_1_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_ElectromagneticControlRod_1.Recipe_Alternate_ElectromagneticControlRod_1_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_CrystalOscillator.Recipe_Alternate_CrystalOscillator_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Concrete.Recipe_Alternate_Concrete_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Computer_2.Recipe_Alternate_Computer_2_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Computer_1.Recipe_Alternate_Computer_1_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_CircuitBoard_2.Recipe_Alternate_CircuitBoard_2_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_CircuitBoard_1.Recipe_Alternate_CircuitBoard_1_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Cable_2.Recipe_Alternate_Cable_2_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Parts/Recipe_Alternate_Cable_1.Recipe_Alternate_Cable_1_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_Silica_Distilled.Recipe_Alternate_Silica_Distilled_C"),TEXT("Build_Blender_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_Quartz_Purified.Recipe_Alternate_Quartz_Purified_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_Quartz_Fused.Recipe_Alternate_Quartz_Fused_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_IronIngot_Leached.Recipe_Alternate_IronIngot_Leached_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_IronIngot_Basic.Recipe_Alternate_IronIngot_Basic_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_CopperIngot_Tempered.Recipe_Alternate_CopperIngot_Tempered_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_CopperIngot_Leached.Recipe_Alternate_CopperIngot_Leached_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_CateriumIngot_Tempered.Recipe_Alternate_CateriumIngot_Tempered_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9_Ingots/Recipe_Alternate_CateriumIngot_Leached.Recipe_Alternate_CateriumIngot_Leached_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelPipe_Molded.Recipe_Alternate_SteelPipe_Molded_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelPipe_Iron.Recipe_Alternate_SteelPipe_Iron_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelCastedPlate.Recipe_Alternate_SteelCastedPlate_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelBeam_Molded.Recipe_Alternate_SteelBeam_Molded_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_SteelBeam_Aluminum.Recipe_Alternate_SteelBeam_Aluminum_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_AluminumRod.Recipe_Alternate_AluminumRod_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update9/Recipe_Alternate_AILimiter_Plastic.Recipe_Alternate_AILimiter_Plastic_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_TurboPressureMotor.Recipe_Alternate_TurboPressureMotor_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_TurboBlendFuel.Recipe_Alternate_TurboBlendFuel_C"),TEXT("Build_Blender_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_SuperStateComputer.Recipe_Alternate_SuperStateComputer_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_SloppyAlumina.Recipe_Alternate_SloppyAlumina_C"),TEXT("Build_OilRefinery_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_RadioControlSystem.Recipe_Alternate_RadioControlSystem_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_PlutoniumFuelUnit.Recipe_Alternate_PlutoniumFuelUnit_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_OCSupercomputer.Recipe_Alternate_OCSupercomputer_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_InstantScrap.Recipe_Alternate_InstantScrap_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_InstantPlutoniumCell.Recipe_Alternate_InstantPlutoniumCell_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_HeatFusedFrame.Recipe_Alternate_HeatFusedFrame_C"),TEXT("Build_Blender_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_FertileUranium.Recipe_Alternate_FertileUranium_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_ElectricMotor.Recipe_Alternate_ElectricMotor_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_DilutedFuel.Recipe_Alternate_DilutedFuel_C"),TEXT("Build_Blender_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_CoolingDevice.Recipe_Alternate_CoolingDevice_C"),TEXT("Build_Blender_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_ClassicBattery.Recipe_Alternate_ClassicBattery_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_AutomatedMiner.Recipe_Alternate_AutomatedMiner_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update4/Recipe_Alternate_AlcladCasing.Recipe_Alternate_AlcladCasing_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_WetConcrete.Recipe_Alternate_WetConcrete_C"),TEXT("Build_OilRefinery_C"),AHWPlantWashdeck::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_TurboHeavyFuel.Recipe_Alternate_TurboHeavyFuel_C"),TEXT("Build_OilRefinery_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_SteelRod.Recipe_Alternate_SteelRod_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantToolbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_SteelCanister.Recipe_Alternate_SteelCanister_C"),TEXT("Build_ConstructorMk1_C"),AHWPlantRollstand::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_SteamedCopperSheet.Recipe_Alternate_SteamedCopperSheet_C"),TEXT("Build_OilRefinery_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_RubberConcrete.Recipe_Alternate_RubberConcrete_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_RecycledRubber.Recipe_Alternate_RecycledRubber_C"),TEXT("Build_OilRefinery_C"),AHWPlantMixer::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PureQuartzCrystal.Recipe_Alternate_PureQuartzCrystal_C"),TEXT("Build_OilRefinery_C"),AHWPlantWashdeck::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PureIronIngot.Recipe_Alternate_PureIronIngot_C"),TEXT("Build_OilRefinery_C"),AHWPlantWashdeck::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PureCopperIngot.Recipe_Alternate_PureCopperIngot_C"),TEXT("Build_OilRefinery_C"),AHWPlantWashdeck::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PureCateriumIngot.Recipe_Alternate_PureCateriumIngot_C"),TEXT("Build_OilRefinery_C"),AHWPlantWashdeck::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_PureAluminumIngot.Recipe_PureAluminumIngot_C"),TEXT("Build_SmelterMk1_C"),AHWPlantHearth::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PolymerResin.Recipe_Alternate_PolymerResin_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_PlasticSmartPlating.Recipe_Alternate_PlasticSmartPlating_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_HighSpeedWiring.Recipe_Alternate_HighSpeedWiring_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_HeavyOilResidue.Recipe_Alternate_HeavyOilResidue_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_HeavyFlexibleFrame.Recipe_Alternate_HeavyFlexibleFrame_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantGantry::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_FusedWire.Recipe_Alternate_FusedWire_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_FlexibleFramework.Recipe_Alternate_FlexibleFramework_C"),TEXT("Build_ManufacturerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_ElectrodeCircuitBoard.Recipe_Alternate_ElectrodeCircuitBoard_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantCleanbench::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_ElectroAluminumScrap.Recipe_Alternate_ElectroAluminumScrap_C"),TEXT("Build_OilRefinery_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_DilutedPackagedFuel.Recipe_Alternate_DilutedPackagedFuel_C"),TEXT("Build_OilRefinery_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CopperRotor.Recipe_Alternate_CopperRotor_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CopperAlloyIngot.Recipe_Alternate_CopperAlloyIngot_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CokeSteelIngot.Recipe_Alternate_CokeSteelIngot_C"),TEXT("Build_FoundryMk1_C"),AHWPlantAlloypot::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CoatedIronPlate.Recipe_Alternate_CoatedIronPlate_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CoatedIronCanister.Recipe_Alternate_CoatedIronCanister_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_CoatedCable.Recipe_Alternate_CoatedCable_C"),TEXT("Build_OilRefinery_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_BoltedFrame.Recipe_Alternate_BoltedFrame_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/New_Update3/Recipe_Alternate_AdheredIronPlate.Recipe_Alternate_AdheredIronPlate_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantWetassembly::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_RocketFuel_Nitro.Recipe_Alternate_RocketFuel_Nitro_C"),TEXT("Build_Blender_C"),AHWPlantReactor::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_IonizedFuel_Dark.Recipe_Alternate_IonizedFuel_Dark_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_Diamond_Turbo.Recipe_Alternate_Diamond_Turbo_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_Diamond_Pink.Recipe_Alternate_Diamond_Pink_C"),TEXT("Build_Converter_C"),AHWPlantTransmuter::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_Diamond_Petroleum.Recipe_Alternate_Diamond_Petroleum_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_Diamond_OilBased.Recipe_Alternate_Diamond_OilBased_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_Diamond_Cloudy.Recipe_Alternate_Diamond_Cloudy_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_DarkMatter_Trap.Recipe_Alternate_DarkMatter_Trap_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/AlternateRecipes/Alt_Tier9/Recipe_Alternate_DarkMatter_Crystallization.Recipe_Alternate_DarkMatter_Crystallization_C"),TEXT("Build_HadronCollider_C"),AHWPlantAccelerator::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Fireworks/Recipe_Fireworks_01.Recipe_Fireworks_01_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Fireworks/Recipe_Fireworks_02.Recipe_Fireworks_02_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Events/Christmas/Fireworks/Recipe_Fireworks_03.Recipe_Fireworks_03_C"),TEXT("Build_AssemblerMk1_C"),AHWPlantFittingtable::StaticClass()},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConstructorMk1.Recipe_ConstructorMk1_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_SmelterBasicMk1.Recipe_SmelterBasicMk1_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_SmelterMk1.Recipe_SmelterMk1_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_AssemblerMk1.Recipe_AssemblerMk1_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ManufacturerMk1.Recipe_ManufacturerMk1_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_OilRefinery.Recipe_OilRefinery_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Blender.Recipe_Blender_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Packager.Recipe_Packager_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_HadronCollider.Recipe_HadronCollider_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_Converter.Recipe_Converter_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_QuantumEncoder.Recipe_QuantumEncoder_C"),TEXT("BP_BuildGun_C"),nullptr},
  {TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_WorkBench.Recipe_WorkBench_C"),TEXT("BP_BuildGun_C"),nullptr}
  };
 return RoutingPlans;
}

// Satisfactory validates a saved producer before campaign activation. Limit the
// compatibility entry to that manufacturer's synchronous restore call.
namespace
{
class FScopedSavedProducer
{
 using FProducers = HWFoundations::FRecipeRoute::FProducers;
 FProducers* Producers = nullptr;
 TSoftClassPtr<UObject> Added;
public:
 FScopedSavedProducer(const FScopedSavedProducer&) = delete;
 FScopedSavedProducer& operator=(const FScopedSavedProducer&) = delete;
 explicit FScopedSavedProducer(AFGBuildableManufacturer& Machine)
 {
  if (!IsInGameThread() || !Machine.GetWorld() || !Machine.GetWorld()->IsGameWorld() || !HWCampaignEnabled()) return;
  UClass* Recipe = Machine.GetCurrentRecipe().Get();
  if (!Recipe) return;
  static const auto Routes = HWProductionRoutes();
  const FString Path = Recipe->GetPathName();
  const auto* Rule = Routes.FindByPredicate([&Path](const auto& Candidate){ return Path == Candidate.Path; });
  if (!Rule || (Rule->Destination != Machine.GetClass() && Rule->Workshop != Machine.GetClass())) return;
  const auto* Array = FindFProperty<FArrayProperty>(Recipe, TEXT("mProducedIn"));
  const auto* Entry = Array ? CastField<FSoftClassProperty>(Array->Inner) : nullptr;
  if (!Entry || Entry->MetaClass != UObject::StaticClass()){
   UE_LOG(LogHighwater, Error, TEXT("Cannot restore producer for %s: unexpected producer list type"), *Path);
   return;
  }
  auto* List = Array->ContainerPtrToValuePtr<FProducers>(Recipe->GetDefaultObject());
  Added = TSoftClassPtr<UObject>(Machine.GetClass());
  if (List->Contains(Added)) return;
  List->Add(Added);
  Producers = List;
 }
 ~FScopedSavedProducer()
 {
  if (Producers) Producers->RemoveSingle(Added);
 }
};
}

void AHWMachine::PostLoadGame_Implementation(int32 SaveVersion, int32 GameVersion)
{
 FScopedSavedProducer Restore(*this);
 Super::PostLoadGame_Implementation(SaveVersion, GameVersion);
}

void AHWFieldStand::PostLoadGame_Implementation(int32 SaveVersion, int32 GameVersion)
{
 FScopedSavedProducer Restore(*this);
 Super::PostLoadGame_Implementation(SaveVersion, GameVersion);
}

namespace HWProduction
{
#include "CampaignRecipes.inl"
 static const TArray<FIndustryRecipeDefinition>& Definitions()
 {
  static const auto Data=BuildRecipeDefinitions();
  return Data;
 }
}

bool UHighwaterWorld::PrepareProductionRecipes()
{
 if (bRecipesPrepared) return true;
 UClass* BaseCrudeoil=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/CrudeOil/Desc_LiquidOil.Desc_LiquidOil_C"));
 UClass* BaseDesc_Battery_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Battery/Desc_Battery.Desc_Battery_C"));
 UClass* BaseDesc_Filter_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Filter/Desc_Filter.Desc_Filter_C"));
 UClass* BaseDesc_GenericBiomass_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_GenericBiomass.Desc_GenericBiomass_C"));
 UClass* BaseDesc_Leaves_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Leaves.Desc_Leaves_C"));
 UClass* BaseDesc_NitrogenGas_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/NitrogenGas/Desc_NitrogenGas.Desc_NitrogenGas_C"));
 UClass* BaseDesc_Wood_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Wood.Desc_Wood_C"));
 UClass* BaseHardDrive=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Environment/CrashSites/Desc_HardDrive.Desc_HardDrive_C"));
 UClass* BaseWater=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/Water/Desc_Water.Desc_Water_C"));
 UClass* BaseBuildGun=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"));
 if (!BaseBuildGun || !BaseDesc_Battery_C || !HWPrepareDrillRecipes()){
  UE_LOG(LogHighwater, Error, TEXT("Missing prerequisite for placement or drill recipes"));
  return false;
 }
 HWSetupCatalogue400();
 HWSetupCatalogue440();
 HWSetupCatalogue480();
 HWSetupCatalogue520();
 HWSetupCatalogue560();
 HWSetupCatalogue600();
 HWPreparePlacementRecipes(BaseBuildGun,BaseDesc_Battery_C);
 if (!HWPrepareOutpostRecipe() || !HWPrepareUtilityRecipes()){
  UE_LOG(LogHighwater, Error, TEXT("Cannot initialize Outpost or utility recipes"));
  return false;
 }
 FIndustryClassBindings IndustryBindings;
#include "CampaignRecipeBindings.inl"
 TMap<FName,UIndustryProductionRecipe*> Targets;
#include "CampaignRecipeTargets.inl"
 // Resolve the complete catalogue before mutating any production recipe.
 TArray<FIndustryResolvedRecipe> Plans;
 Plans.Reserve(Targets.Num());
 TSet<FName> Seen;
 for (const auto& Definition : HWProduction::Definitions()){
  if (!Targets.FindRef(Definition.Id) || Seen.Contains(Definition.Id)){
   UE_LOG(LogHighwater, Error, TEXT("Missing target or duplicate production definition %s"), *Definition.Id.ToString());
   return false;
  }
  Seen.Add(Definition.Id);
  FString Error;
  for(const auto* Bill:{&Definition.Inputs,&Definition.Outputs}){
   for(const auto& Row:*Bill){
    if(IndustryBindings.Contains(Row.Item))continue;
    FFactoryItemInfo Item;
    if(!UFactoryItemLibrary::FindItem(Row.Item,Item,Error,{})||!Item.Descriptor){
     UE_LOG(LogHighwater,Error,TEXT("Missing Parts item %s: %s"),*Row.Item.ToString(),*Error);
     return false;
    }
    IndustryBindings.Add(Row.Item,Item.Descriptor.Get());
   }
  }
  if (!ResolveIndustryRecipe(Definition, IndustryBindings, Plans.AddDefaulted_GetRef(), Error)){
   UE_LOG(LogHighwater, Error, TEXT("Cannot resolve %s: %s"), *Definition.Id.ToString(), *Error);
   return false;
  }
 }
 if (Seen.Num() != Targets.Num()){
  for (const auto& Target : Targets)
   if (!Seen.Contains(Target.Key))
    UE_LOG(LogHighwater, Error, TEXT("Missing production definition %s"), *Target.Key.ToString());
  return false;
 }
 for (const auto& Plan : Plans){
  auto* Target = Targets.FindRef(Plan.Id);
  if (!Target || !Target->BindResolved(Plan, .5f)){
   UE_LOG(LogHighwater, Error, TEXT("Invalid production definition %s"), *Plan.Id.ToString());
   return false;
  }
 }
 bRecipesPrepared = true;
 return true;
}

void UHighwaterWorld::Initialize(FSubsystemCollectionBase& Collection)
{
 Super::Initialize(Collection);
 Collection.InitializeDependency<UModContentRegistry>();
 // AFGRecipeManager and manufacturers validate saved recipes before the world
 // plan activates. Populate only our native production CDOs here. Unlocks,
 // vanilla overrides and grants still belong to the validated campaign.
 auto* World=GetWorld();
 if(!HWCampaignEnabled()||!World||!World->IsGameWorld()||World->GetMapName().Contains(TEXT("Menu")))return;
 PrepareProductionRecipes();
}

bool HWRegisterIndustry(UGameWorldModule* Owner,FString& Error)
{
 auto* Registry=Owner->GetWorld()->GetSubsystem<UIndustryProviderRegistry>();
 if(!Registry){Error=TEXT("Missing Industry registry");return false;}
 // The registry requires an owning plugin package even for explicit requests.
 auto* Profile=NewObject<UIndustryProfileAsset>(CreatePackage(TEXT("/Highwater/Runtime/Production")),NAME_None,RF_Transient);
 Profile->Plugin=TEXT("Highwater");
 Profile->ProviderId=TEXT("Highwater.Industry");
 Profile->ProfileId=TEXT("Highwater.Production");
 Profile->Campaign=TEXT("Highwater");
 Profile->MinApiMinor=1;
 Profile->EnabledSets.Add(TEXT("Highwater.Factory"));
 TMap<FName,UClass*> Builds;
#include "CampaignPlacements.inl"
 FPlans Grants;
 for(const auto& Item:Registry->ListEquipment()){
  auto* Placement=Builds.FindRef(Item.Id);
  const bool Native=!Item.NativeDescriptor.IsNone();
  const bool Keep=HWKeepConstructor()&&Item.NativeDescriptor==TEXT("Desc_ConstructorMk1_C");
  if(Native&&(!Placement||Keep)){
   Profile->Placements.AddDefaulted_GetRef().NativeDescriptor=Item.NativeDescriptor;
  }
  if(!Placement)continue;
  auto& Row=(Native&&!Keep?Profile->Placements:Profile->AdditionalBuildings).AddDefaulted_GetRef();
  if(Native&&!Keep)Row.NativeDescriptor=Item.NativeDescriptor;
  Row.EquipmentId=Item.Id;
  Row.Disposition=EIndustryDisposition::Replace;
  Row.BuildRecipe=Placement;
  Row.Gate=UHWIndustryCatalogue::StaticClass();
  Grants.Add(Placement);
  Builds.Remove(Item.Id);
 }
 if(!Builds.IsEmpty()){Error=TEXT("Unknown Industry equipment in campaign placement list");return false;}
 TMap<FName,UIndustryProductionRecipe*> Targets;
#include "CampaignRecipeTargets.inl"
 for(const auto& Def:HWProduction::Definitions()){
  auto* Recipe=Targets.FindChecked(Def.Id)->GetClass();
  auto& Job=Profile->Jobs.AddDefaulted_GetRef();
  Job.Id=FName(*Def.Id.ToString().Replace(TEXT("FactoryIndustry."),TEXT("Highwater.")));
  Job.Set=Profile->EnabledSets[0];
  Job.Equipment=Def.Producers;
  Job.Recipe=Recipe;
  Job.Gate=UHWIndustryCatalogue::StaticClass();
  Grants.Add(Recipe);
 }
 GetMutableDefault<UHWIndustryCatalogue>()->Bind(Grants);
 return Registry->RegisterProfile(Owner,Profile,Error);
}

FDelegateHandle HWInstallTargets(UWorld* World);

bool UHighwaterWorld::ActivateCampaign(FString& Failure)
{
 auto* World=GetWorld();
 if(!World||!World->GetSubsystem<UIndustryProviderRegistry>()){
  Failure=TEXT("Highwater cannot find its registered world providers");
  return false;
 }
 InstallCampaign();
 if(!bReady){Failure=TEXT("Highwater definitions failed to activate. See its log and restart with the matching package set.");return false;}
 CampaignSpawnHandle=HWInstallTargets(World);
 return true;
}

void UHighwaterWorld::UndoCampaignActivation()
{
 auto* World=GetWorld();
 if(!World)return;
 if(CampaignSpawnHandle.IsValid())World->RemoveOnActorSpawnedHandler(CampaignSpawnHandle);
 CampaignSpawnHandle.Reset();
 if(ConstructorCompatibility)ConstructorCompatibility->Stop();
 ConstructorCompatibility=nullptr;
 HWFoundations::FSession::Cleanup(World,false,false);
}

void UHighwaterWorld::InstallCampaign()
{
 if(!HWCampaignEnabled())return;
 auto* World=GetWorld();
 if(!World||!World->IsGameWorld()||World->GetMapName().Contains(TEXT("Menu"))||World->GetMapName().StartsWith(TEXT("Untitled")))return;
 auto* Registry=UModContentRegistry::Get(World);
 if(Registry)BuildCampaignDefinitions(Registry);
}

void UHighwaterWorld::BuildCampaignDefinitions(UModContentRegistry* Registry)
{
 auto* World=GetWorld();
 if(!Registry||!World)return;
 static TArray<TStrongObjectPtr<UClass>> Pins;
 static TStrongObjectPtr<UObject> SpanMesh(LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Span.SM_Span")));
 if(!SpanMesh.IsValid())return;
 UClass* BaseBandedore=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreIron/Desc_OreIron.Desc_OreIron_C"));
 if(!BaseBandedore){UE_LOG(LogHighwater,Error,TEXT("Missing BaseBandedore")); return;}
 if(Pins.Num()==0) Pins.Emplace(BaseBandedore);
 UClass* BaseCopperore=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreCopper/Desc_OreCopper.Desc_OreCopper_C"));
 if(!BaseCopperore){UE_LOG(LogHighwater,Error,TEXT("Missing BaseCopperore")); return;}
 if(Pins.Num()==1) Pins.Emplace(BaseCopperore);
 UClass* BaseWater=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/Water/Desc_Water.Desc_Water_C"));
 if(!BaseWater){UE_LOG(LogHighwater,Error,TEXT("Missing BaseWater")); return;}
 if(Pins.Num()==2) Pins.Emplace(BaseWater);
 UClass* BaseCoal=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/Coal/Desc_Coal.Desc_Coal_C"));
 if(!BaseCoal){UE_LOG(LogHighwater,Error,TEXT("Missing BaseCoal")); return;}
 if(Pins.Num()==3) Pins.Emplace(BaseCoal);
 UClass* BaseCrudeoil=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/CrudeOil/Desc_LiquidOil.Desc_LiquidOil_C"));
 if(!BaseCrudeoil){UE_LOG(LogHighwater,Error,TEXT("Missing BaseCrudeoil")); return;}
 if(Pins.Num()==4) Pins.Emplace(BaseCrudeoil);
 UClass* BaseQuartz=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/RawQuartz/Desc_RawQuartz.Desc_RawQuartz_C"));
 if(!BaseQuartz){UE_LOG(LogHighwater,Error,TEXT("Missing BaseQuartz")); return;}
 if(Pins.Num()==5) Pins.Emplace(BaseQuartz);
 UClass* BaseBauxite=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreBauxite/Desc_OreBauxite.Desc_OreBauxite_C"));
 if(!BaseBauxite){UE_LOG(LogHighwater,Error,TEXT("Missing BaseBauxite")); return;}
 if(Pins.Num()==6) Pins.Emplace(BaseBauxite);
 UClass* BaseLimestone=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/Stone/Desc_Stone.Desc_Stone_C"));
 if(!BaseLimestone){UE_LOG(LogHighwater,Error,TEXT("Missing BaseLimestone")); return;}
 if(Pins.Num()==7) Pins.Emplace(BaseLimestone);
 UClass* BaseHardDrive=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Environment/CrashSites/Desc_HardDrive.Desc_HardDrive_C"));
 if(!BaseHardDrive){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHardDrive")); return;}
 if(Pins.Num()==8) Pins.Emplace(BaseHardDrive);
 UClass* BaseIronPlate=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronPlate/Desc_IronPlate.Desc_IronPlate_C"));
 if(!BaseIronPlate){UE_LOG(LogHighwater,Error,TEXT("Missing BaseIronPlate")); return;}
 if(Pins.Num()==9) Pins.Emplace(BaseIronPlate);
 UClass* BaseIronRod=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronRod/Desc_IronRod.Desc_IronRod_C"));
 if(!BaseIronRod){UE_LOG(LogHighwater,Error,TEXT("Missing BaseIronRod")); return;}
 if(Pins.Num()==10) Pins.Emplace(BaseIronRod);
 UClass* BaseWire=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Wire/Desc_Wire.Desc_Wire_C"));
 if(!BaseWire){UE_LOG(LogHighwater,Error,TEXT("Missing BaseWire")); return;}
 if(Pins.Num()==11) Pins.Emplace(BaseWire);
 UClass* BaseCable=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Cable/Desc_Cable.Desc_Cable_C"));
 if(!BaseCable){UE_LOG(LogHighwater,Error,TEXT("Missing BaseCable")); return;}
 if(Pins.Num()==12) Pins.Emplace(BaseCable);
 UClass* BaseDesc_IronIngot_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronIngot/Desc_IronIngot.Desc_IronIngot_C"));
 if(!BaseDesc_IronIngot_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_IronIngot_C")); return;}
 if(Pins.Num()==13) Pins.Emplace(BaseDesc_IronIngot_C);
 UClass* BaseDesc_Rotor_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Rotor/Desc_Rotor.Desc_Rotor_C"));
 if(!BaseDesc_Rotor_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Rotor_C")); return;}
 if(Pins.Num()==14) Pins.Emplace(BaseDesc_Rotor_C);
 UClass* BaseDesc_CopperIngot_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CopperIngot/Desc_CopperIngot.Desc_CopperIngot_C"));
 if(!BaseDesc_CopperIngot_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CopperIngot_C")); return;}
 if(Pins.Num()==15) Pins.Emplace(BaseDesc_CopperIngot_C);
 UClass* BaseDesc_Stator_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Stator/Desc_Stator.Desc_Stator_C"));
 if(!BaseDesc_Stator_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Stator_C")); return;}
 if(Pins.Num()==16) Pins.Emplace(BaseDesc_Stator_C);
 UClass* BaseDesc_Motor_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Motor/Desc_Motor.Desc_Motor_C"));
 if(!BaseDesc_Motor_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Motor_C")); return;}
 if(Pins.Num()==17) Pins.Emplace(BaseDesc_Motor_C);
 UClass* BaseDesc_SteelPipe_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SteelPipe/Desc_SteelPipe.Desc_SteelPipe_C"));
 if(!BaseDesc_SteelPipe_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SteelPipe_C")); return;}
 if(Pins.Num()==18) Pins.Emplace(BaseDesc_SteelPipe_C);
 UClass* BaseDesc_AluminumIngot_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumIngot/Desc_AluminumIngot.Desc_AluminumIngot_C"));
 if(!BaseDesc_AluminumIngot_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_AluminumIngot_C")); return;}
 if(Pins.Num()==19) Pins.Emplace(BaseDesc_AluminumIngot_C);
 UClass* BaseDesc_SteelIngot_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SteelIngot/Desc_SteelIngot.Desc_SteelIngot_C"));
 if(!BaseDesc_SteelIngot_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SteelIngot_C")); return;}
 if(Pins.Num()==20) Pins.Emplace(BaseDesc_SteelIngot_C);
 UClass* BaseDesc_PetroleumCoke_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PetroleumCoke/Desc_PetroleumCoke.Desc_PetroleumCoke_C"));
 if(!BaseDesc_PetroleumCoke_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_PetroleumCoke_C")); return;}
 if(Pins.Num()==21) Pins.Emplace(BaseDesc_PetroleumCoke_C);
 UClass* BaseDesc_CircuitBoard_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CircuitBoard/Desc_CircuitBoard.Desc_CircuitBoard_C"));
 if(!BaseDesc_CircuitBoard_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CircuitBoard_C")); return;}
 if(Pins.Num()==22) Pins.Emplace(BaseDesc_CircuitBoard_C);
 UClass* BaseDesc_QuartzCrystal_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/QuartzCrystal/Desc_QuartzCrystal.Desc_QuartzCrystal_C"));
 if(!BaseDesc_QuartzCrystal_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_QuartzCrystal_C")); return;}
 if(Pins.Num()==23) Pins.Emplace(BaseDesc_QuartzCrystal_C);
 UClass* BaseDesc_ModularFrameLightweight_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ModularFrameLightweight/Desc_ModularFrameLightweight.Desc_ModularFrameLightweight_C"));
 if(!BaseDesc_ModularFrameLightweight_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_ModularFrameLightweight_C")); return;}
 if(Pins.Num()==24) Pins.Emplace(BaseDesc_ModularFrameLightweight_C);
 UClass* BaseDesc_PressureConversionCube_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PressureConversionCube/Desc_PressureConversionCube.Desc_PressureConversionCube_C"));
 if(!BaseDesc_PressureConversionCube_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_PressureConversionCube_C")); return;}
 if(Pins.Num()==25) Pins.Emplace(BaseDesc_PressureConversionCube_C);
 UClass* BaseDesc_Cement_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Cement/Desc_Cement.Desc_Cement_C"));
 if(!BaseDesc_Cement_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Cement_C")); return;}
 if(Pins.Num()==26) Pins.Emplace(BaseDesc_Cement_C);
 UClass* BaseDesc_CopperSheet_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CopperSheet/Desc_CopperSheet.Desc_CopperSheet_C"));
 if(!BaseDesc_CopperSheet_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CopperSheet_C")); return;}
 if(Pins.Num()==27) Pins.Emplace(BaseDesc_CopperSheet_C);
 UClass* BaseDesc_Plastic_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Plastic/Desc_Plastic.Desc_Plastic_C"));
 if(!BaseDesc_Plastic_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Plastic_C")); return;}
 if(Pins.Num()==28) Pins.Emplace(BaseDesc_Plastic_C);
 UClass* BaseDesc_HeavyOilResidue_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/HeavyOilResidue/Desc_HeavyOilResidue.Desc_HeavyOilResidue_C"));
 if(!BaseDesc_HeavyOilResidue_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_HeavyOilResidue_C")); return;}
 if(Pins.Num()==29) Pins.Emplace(BaseDesc_HeavyOilResidue_C);
 UClass* BaseDesc_Fabric_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Fabric.Desc_Fabric_C"));
 if(!BaseDesc_Fabric_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Fabric_C")); return;}
 if(Pins.Num()==30) Pins.Emplace(BaseDesc_Fabric_C);
 UClass* BaseDesc_Filter_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Filter/Desc_Filter.Desc_Filter_C"));
 if(!BaseDesc_Filter_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Filter_C")); return;}
 if(Pins.Num()==31) Pins.Emplace(BaseDesc_Filter_C);
 UClass* BaseDesc_ModularFrame_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ModularFrame/Desc_ModularFrame.Desc_ModularFrame_C"));
 if(!BaseDesc_ModularFrame_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_ModularFrame_C")); return;}
 if(Pins.Num()==32) Pins.Emplace(BaseDesc_ModularFrame_C);
 UClass* BaseDesc_SteelPlateReinforced_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SteelPlateReinforced/Desc_SteelPlateReinforced.Desc_SteelPlateReinforced_C"));
 if(!BaseDesc_SteelPlateReinforced_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SteelPlateReinforced_C")); return;}
 if(Pins.Num()==33) Pins.Emplace(BaseDesc_SteelPlateReinforced_C);
 UClass* BaseDesc_ModularFrameHeavy_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ModularFrameHeavy/Desc_ModularFrameHeavy.Desc_ModularFrameHeavy_C"));
 if(!BaseDesc_ModularFrameHeavy_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_ModularFrameHeavy_C")); return;}
 if(Pins.Num()==34) Pins.Emplace(BaseDesc_ModularFrameHeavy_C);
 UClass* BaseDesc_FluidCanister_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/FluidCanister/Desc_FluidCanister.Desc_FluidCanister_C"));
 if(!BaseDesc_FluidCanister_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_FluidCanister_C")); return;}
 if(Pins.Num()==35) Pins.Emplace(BaseDesc_FluidCanister_C);
 UClass* BaseDesc_LiquidFuel_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Fuel/Desc_LiquidFuel.Desc_LiquidFuel_C"));
 if(!BaseDesc_LiquidFuel_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_LiquidFuel_C")); return;}
 if(Pins.Num()==36) Pins.Emplace(BaseDesc_LiquidFuel_C);
 UClass* BaseDesc_PolymerResin_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PolymerResin/Desc_PolymerResin.Desc_PolymerResin_C"));
 if(!BaseDesc_PolymerResin_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_PolymerResin_C")); return;}
 if(Pins.Num()==37) Pins.Emplace(BaseDesc_PolymerResin_C);
 UClass* BaseDesc_Rubber_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Rubber/Desc_Rubber.Desc_Rubber_C"));
 if(!BaseDesc_Rubber_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Rubber_C")); return;}
 if(Pins.Num()==38) Pins.Emplace(BaseDesc_Rubber_C);
 UClass* BaseDesc_HighSpeedWire_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/HighSpeedWire/Desc_HighSpeedWire.Desc_HighSpeedWire_C"));
 if(!BaseDesc_HighSpeedWire_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_HighSpeedWire_C")); return;}
 if(Pins.Num()==39) Pins.Emplace(BaseDesc_HighSpeedWire_C);
 UClass* BaseDesc_CircuitBoardHighSpeed_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CircuitBoardHighSpeed/Desc_CircuitBoardHighSpeed.Desc_CircuitBoardHighSpeed_C"));
 if(!BaseDesc_CircuitBoardHighSpeed_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CircuitBoardHighSpeed_C")); return;}
 if(Pins.Num()==40) Pins.Emplace(BaseDesc_CircuitBoardHighSpeed_C);
 UClass* BaseDesc_HighSpeedConnector_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/HighSpeedConnector/Desc_HighSpeedConnector.Desc_HighSpeedConnector_C"));
 if(!BaseDesc_HighSpeedConnector_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_HighSpeedConnector_C")); return;}
 if(Pins.Num()==41) Pins.Emplace(BaseDesc_HighSpeedConnector_C);
 UClass* BaseDesc_CrystalOscillator_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CrystalOscillator/Desc_CrystalOscillator.Desc_CrystalOscillator_C"));
 if(!BaseDesc_CrystalOscillator_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CrystalOscillator_C")); return;}
 if(Pins.Num()==42) Pins.Emplace(BaseDesc_CrystalOscillator_C);
 UClass* BaseDesc_Computer_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Computer/Desc_Computer.Desc_Computer_C"));
 if(!BaseDesc_Computer_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Computer_C")); return;}
 if(Pins.Num()==43) Pins.Emplace(BaseDesc_Computer_C);
 UClass* BaseDesc_AluminumCasing_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumCasing/Desc_AluminumCasing.Desc_AluminumCasing_C"));
 if(!BaseDesc_AluminumCasing_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_AluminumCasing_C")); return;}
 if(Pins.Num()==44) Pins.Emplace(BaseDesc_AluminumCasing_C);
 UClass* BaseDesc_ComputerSuper_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ComputerSuper/Desc_ComputerSuper.Desc_ComputerSuper_C"));
 if(!BaseDesc_ComputerSuper_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_ComputerSuper_C")); return;}
 if(Pins.Num()==45) Pins.Emplace(BaseDesc_ComputerSuper_C);
 UClass* BaseDesc_AluminumPlate_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumPlate/Desc_AluminumPlate.Desc_AluminumPlate_C"));
 if(!BaseDesc_AluminumPlate_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_AluminumPlate_C")); return;}
 if(Pins.Num()==46) Pins.Emplace(BaseDesc_AluminumPlate_C);
 UClass* BaseDesc_Silica_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Silica/Desc_Silica.Desc_Silica_C"));
 if(!BaseDesc_Silica_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Silica_C")); return;}
 if(Pins.Num()==47) Pins.Emplace(BaseDesc_Silica_C);
 UClass* BaseDesc_AluminumPlateReinforced_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumPlateReinforced/Desc_AluminumPlateReinforced.Desc_AluminumPlateReinforced_C"));
 if(!BaseDesc_AluminumPlateReinforced_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_AluminumPlateReinforced_C")); return;}
 if(Pins.Num()==48) Pins.Emplace(BaseDesc_AluminumPlateReinforced_C);
 UClass* BaseDesc_NitrogenGas_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/NitrogenGas/Desc_NitrogenGas.Desc_NitrogenGas_C"));
 if(!BaseDesc_NitrogenGas_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_NitrogenGas_C")); return;}
 if(Pins.Num()==49) Pins.Emplace(BaseDesc_NitrogenGas_C);
 UClass* BaseDesc_CoolingSystem_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CoolingSystem/Desc_CoolingSystem.Desc_CoolingSystem_C"));
 if(!BaseDesc_CoolingSystem_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CoolingSystem_C")); return;}
 if(Pins.Num()==50) Pins.Emplace(BaseDesc_CoolingSystem_C);
 UClass* BaseDesc_SulfuricAcid_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SulfuricAcid/Desc_SulfuricAcid.Desc_SulfuricAcid_C"));
 if(!BaseDesc_SulfuricAcid_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SulfuricAcid_C")); return;}
 if(Pins.Num()==51) Pins.Emplace(BaseDesc_SulfuricAcid_C);
 UClass* BaseDesc_AluminumScrap_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumScrap/Desc_AluminumScrap.Desc_AluminumScrap_C"));
 if(!BaseDesc_AluminumScrap_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_AluminumScrap_C")); return;}
 if(Pins.Num()==52) Pins.Emplace(BaseDesc_AluminumScrap_C);
 UClass* BaseDesc_Battery_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Battery/Desc_Battery.Desc_Battery_C"));
 if(!BaseDesc_Battery_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Battery_C")); return;}
 if(Pins.Num()==53) Pins.Emplace(BaseDesc_Battery_C);
 UClass* BaseDesc_ModularFrameFused_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ModularFrameFused/Desc_ModularFrameFused.Desc_ModularFrameFused_C"));
 if(!BaseDesc_ModularFrameFused_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_ModularFrameFused_C")); return;}
 if(Pins.Num()==54) Pins.Emplace(BaseDesc_ModularFrameFused_C);
 UClass* BaseDesc_MotorLightweight_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/MotorLightweight/Desc_MotorLightweight.Desc_MotorLightweight_C"));
 if(!BaseDesc_MotorLightweight_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_MotorLightweight_C")); return;}
 if(Pins.Num()==55) Pins.Emplace(BaseDesc_MotorLightweight_C);
 UClass* BaseDesc_SteelPlate_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SteelPlate/Desc_SteelPlate.Desc_SteelPlate_C"));
 if(!BaseDesc_SteelPlate_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SteelPlate_C")); return;}
 if(Pins.Num()==56) Pins.Emplace(BaseDesc_SteelPlate_C);
 UClass* BaseDesc_Diamond_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Diamond/Desc_Diamond.Desc_Diamond_C"));
 if(!BaseDesc_Diamond_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Diamond_C")); return;}
 if(Pins.Num()==57) Pins.Emplace(BaseDesc_Diamond_C);
 UClass* BaseDesc_Sulfur_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/Sulfur/Desc_Sulfur.Desc_Sulfur_C"));
 if(!BaseDesc_Sulfur_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Sulfur_C")); return;}
 if(Pins.Num()==58) Pins.Emplace(BaseDesc_Sulfur_C);
 UClass* BaseDesc_GenericBiomass_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_GenericBiomass.Desc_GenericBiomass_C"));
 if(!BaseDesc_GenericBiomass_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_GenericBiomass_C")); return;}
 if(Pins.Num()==59) Pins.Emplace(BaseDesc_GenericBiomass_C);
 UClass* BaseDesc_AluminaSolution_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Alumina/Desc_AluminaSolution.Desc_AluminaSolution_C"));
 if(!BaseDesc_AluminaSolution_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_AluminaSolution_C")); return;}
 if(Pins.Num()==60) Pins.Emplace(BaseDesc_AluminaSolution_C);
 UClass* BaseDesc_ElectromagneticControlRod_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ElectromagneticControlRod/Desc_ElectromagneticControlRod.Desc_ElectromagneticControlRod_C"));
 if(!BaseDesc_ElectromagneticControlRod_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_ElectromagneticControlRod_C")); return;}
 if(Pins.Num()==61) Pins.Emplace(BaseDesc_ElectromagneticControlRod_C);
 UClass* BaseDesc_IronScrew_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronScrew/Desc_IronScrew.Desc_IronScrew_C"));
 if(!BaseDesc_IronScrew_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_IronScrew_C")); return;}
 if(Pins.Num()==62) Pins.Emplace(BaseDesc_IronScrew_C);
 UClass* BaseDesc_IronPlateReinforced_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronPlateReinforced/Desc_IronPlateReinforced.Desc_IronPlateReinforced_C"));
 if(!BaseDesc_IronPlateReinforced_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_IronPlateReinforced_C")); return;}
 if(Pins.Num()==63) Pins.Emplace(BaseDesc_IronPlateReinforced_C);
 UClass* BaseDesc_TimeCrystal_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/TimeCrystal/Desc_TimeCrystal.Desc_TimeCrystal_C"));
 if(!BaseDesc_TimeCrystal_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_TimeCrystal_C")); return;}
 if(Pins.Num()==64) Pins.Emplace(BaseDesc_TimeCrystal_C);
 UClass* BaseDesc_FicsiteMesh_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/FicsiteMesh/Desc_FicsiteMesh.Desc_FicsiteMesh_C"));
 if(!BaseDesc_FicsiteMesh_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_FicsiteMesh_C")); return;}
 if(Pins.Num()==65) Pins.Emplace(BaseDesc_FicsiteMesh_C);
 UClass* BaseDesc_TemporalProcessor_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/TemporalProcessor/Desc_TemporalProcessor.Desc_TemporalProcessor_C"));
 if(!BaseDesc_TemporalProcessor_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_TemporalProcessor_C")); return;}
 if(Pins.Num()==66) Pins.Emplace(BaseDesc_TemporalProcessor_C);
 UClass* BaseDesc_QuantumOscillator_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/QuantumOscillator/Desc_QuantumOscillator.Desc_QuantumOscillator_C"));
 if(!BaseDesc_QuantumOscillator_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_QuantumOscillator_C")); return;}
 if(Pins.Num()==67) Pins.Emplace(BaseDesc_QuantumOscillator_C);
 UClass* BaseDesc_IronPlate_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronPlate/Desc_IronPlate.Desc_IronPlate_C"));
 if(!BaseDesc_IronPlate_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_IronPlate_C")); return;}
 if(Pins.Num()==68) Pins.Emplace(BaseDesc_IronPlate_C);
 UClass* BaseDesc_SAMIngot_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SAMIngot/Desc_SAMIngot.Desc_SAMIngot_C"));
 if(!BaseDesc_SAMIngot_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SAMIngot_C")); return;}
 if(Pins.Num()==69) Pins.Emplace(BaseDesc_SAMIngot_C);
 UClass* BaseDesc_DarkMatter_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/DarkMatter/Desc_DarkMatter.Desc_DarkMatter_C"));
 if(!BaseDesc_DarkMatter_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_DarkMatter_C")); return;}
 if(Pins.Num()==70) Pins.Emplace(BaseDesc_DarkMatter_C);
 UClass* BaseDesc_QuantumEnergy_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/QuantumEnergy/Desc_QuantumEnergy.Desc_QuantumEnergy_C"));
 if(!BaseDesc_QuantumEnergy_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_QuantumEnergy_C")); return;}
 if(Pins.Num()==71) Pins.Emplace(BaseDesc_QuantumEnergy_C);
 UClass* BaseDesc_SpaceElevatorPart_1_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_1.Desc_SpaceElevatorPart_1_C"));
 if(!BaseDesc_SpaceElevatorPart_1_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_1_C")); return;}
 if(Pins.Num()==72) Pins.Emplace(BaseDesc_SpaceElevatorPart_1_C);
 UClass* BaseDesc_SpaceElevatorPart_3_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_3.Desc_SpaceElevatorPart_3_C"));
 if(!BaseDesc_SpaceElevatorPart_3_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_3_C")); return;}
 if(Pins.Num()==73) Pins.Emplace(BaseDesc_SpaceElevatorPart_3_C);
 UClass* BaseDesc_SpaceElevatorPart_2_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_2.Desc_SpaceElevatorPart_2_C"));
 if(!BaseDesc_SpaceElevatorPart_2_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_2_C")); return;}
 if(Pins.Num()==74) Pins.Emplace(BaseDesc_SpaceElevatorPart_2_C);
 UClass* BaseDesc_SpaceElevatorPart_5_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_5.Desc_SpaceElevatorPart_5_C"));
 if(!BaseDesc_SpaceElevatorPart_5_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_5_C")); return;}
 if(Pins.Num()==75) Pins.Emplace(BaseDesc_SpaceElevatorPart_5_C);
 UClass* BaseDesc_SpaceElevatorPart_4_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_4.Desc_SpaceElevatorPart_4_C"));
 if(!BaseDesc_SpaceElevatorPart_4_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_4_C")); return;}
 if(Pins.Num()==76) Pins.Emplace(BaseDesc_SpaceElevatorPart_4_C);
 UClass* BaseDesc_CopperDust_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CopperDust/Desc_CopperDust.Desc_CopperDust_C"));
 if(!BaseDesc_CopperDust_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CopperDust_C")); return;}
 if(Pins.Num()==77) Pins.Emplace(BaseDesc_CopperDust_C);
 UClass* BaseDesc_SpaceElevatorPart_7_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_7.Desc_SpaceElevatorPart_7_C"));
 if(!BaseDesc_SpaceElevatorPart_7_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_7_C")); return;}
 if(Pins.Num()==78) Pins.Emplace(BaseDesc_SpaceElevatorPart_7_C);
 UClass* BaseDesc_SpaceElevatorPart_8_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_8.Desc_SpaceElevatorPart_8_C"));
 if(!BaseDesc_SpaceElevatorPart_8_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_8_C")); return;}
 if(Pins.Num()==79) Pins.Emplace(BaseDesc_SpaceElevatorPart_8_C);
 UClass* BaseDesc_SingularityCell_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SingularityCell/Desc_SingularityCell.Desc_SingularityCell_C"));
 if(!BaseDesc_SingularityCell_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SingularityCell_C")); return;}
 if(Pins.Num()==80) Pins.Emplace(BaseDesc_SingularityCell_C);
 UClass* BaseDesc_SpaceElevatorPart_6_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_6.Desc_SpaceElevatorPart_6_C"));
 if(!BaseDesc_SpaceElevatorPart_6_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_6_C")); return;}
 if(Pins.Num()==81) Pins.Emplace(BaseDesc_SpaceElevatorPart_6_C);
 UClass* BaseBP_ItemDescriptorPortableMiner_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Equipment/PortableMiner/BP_ItemDescriptorPortableMiner.BP_ItemDescriptorPortableMiner_C"));
 if(!BaseBP_ItemDescriptorPortableMiner_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseBP_ItemDescriptorPortableMiner_C")); return;}
 if(Pins.Num()==82) Pins.Emplace(BaseBP_ItemDescriptorPortableMiner_C);
 UClass* BaseDesc_CompactedCoal_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CompactedCoal/Desc_CompactedCoal.Desc_CompactedCoal_C"));
 if(!BaseDesc_CompactedCoal_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CompactedCoal_C")); return;}
 if(Pins.Num()==83) Pins.Emplace(BaseDesc_CompactedCoal_C);
 UClass* BaseDesc_PackagedNitrogenGas_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PackagedNitrogen/Desc_PackagedNitrogenGas.Desc_PackagedNitrogenGas_C"));
 if(!BaseDesc_PackagedNitrogenGas_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_PackagedNitrogenGas_C")); return;}
 if(Pins.Num()==84) Pins.Emplace(BaseDesc_PackagedNitrogenGas_C);
 UClass* BaseDesc_NitricAcid_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/NitricAcid/Desc_NitricAcid.Desc_NitricAcid_C"));
 if(!BaseDesc_NitricAcid_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_NitricAcid_C")); return;}
 if(Pins.Num()==85) Pins.Emplace(BaseDesc_NitricAcid_C);
 UClass* BaseDesc_IronRod_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronRod/Desc_IronRod.Desc_IronRod_C"));
 if(!BaseDesc_IronRod_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_IronRod_C")); return;}
 if(Pins.Num()==86) Pins.Emplace(BaseDesc_IronRod_C);
 UClass* BaseDesc_XmasWreath_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_XmasWreath.Desc_XmasWreath_C"));
 if(!BaseDesc_XmasWreath_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_XmasWreath_C")); return;}
 if(Pins.Num()==87) Pins.Emplace(BaseDesc_XmasWreath_C);
 UClass* BaseDesc_XmasBow_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_XmasBow.Desc_XmasBow_C"));
 if(!BaseDesc_XmasBow_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_XmasBow_C")); return;}
 if(Pins.Num()==88) Pins.Emplace(BaseDesc_XmasBow_C);
 UClass* BaseDesc_CandyCane_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_CandyCane.Desc_CandyCane_C"));
 if(!BaseDesc_CandyCane_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_CandyCane_C")); return;}
 if(Pins.Num()==89) Pins.Emplace(BaseDesc_CandyCane_C);
 UClass* BaseDesc_Snow_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_Snow.Desc_Snow_C"));
 if(!BaseDesc_Snow_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Snow_C")); return;}
 if(Pins.Num()==90) Pins.Emplace(BaseDesc_Snow_C);
 UClass* BaseDesc_XmasBall4_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_XmasBall4.Desc_XmasBall4_C"));
 if(!BaseDesc_XmasBall4_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_XmasBall4_C")); return;}
 if(Pins.Num()==91) Pins.Emplace(BaseDesc_XmasBall4_C);
 UClass* BaseDesc_XmasBall3_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_XmasBall3.Desc_XmasBall3_C"));
 if(!BaseDesc_XmasBall3_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_XmasBall3_C")); return;}
 if(Pins.Num()==92) Pins.Emplace(BaseDesc_XmasBall3_C);
 UClass* BaseDesc_Gift_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_Gift.Desc_Gift_C"));
 if(!BaseDesc_Gift_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Gift_C")); return;}
 if(Pins.Num()==93) Pins.Emplace(BaseDesc_Gift_C);
 UClass* BaseDesc_XmasBranch_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_XmasBranch.Desc_XmasBranch_C"));
 if(!BaseDesc_XmasBranch_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_XmasBranch_C")); return;}
 if(Pins.Num()==94) Pins.Emplace(BaseDesc_XmasBranch_C);
 UClass* BaseDesc_XmasBall1_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_XmasBall1.Desc_XmasBall1_C"));
 if(!BaseDesc_XmasBall1_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_XmasBall1_C")); return;}
 if(Pins.Num()==95) Pins.Emplace(BaseDesc_XmasBall1_C);
 UClass* BaseDesc_XmasBall2_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Events/Christmas/Parts/Desc_XmasBall2.Desc_XmasBall2_C"));
 if(!BaseDesc_XmasBall2_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_XmasBall2_C")); return;}
 if(Pins.Num()==96) Pins.Emplace(BaseDesc_XmasBall2_C);
 UClass* BaseDesc_WAT1_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Prototype/WAT/Desc_WAT1.Desc_WAT1_C"));
 if(!BaseDesc_WAT1_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_WAT1_C")); return;}
 if(Pins.Num()==97) Pins.Emplace(BaseDesc_WAT1_C);
 UClass* BaseDesc_SAMFluctuator_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SAMFluctuator/Desc_SAMFluctuator.Desc_SAMFluctuator_C"));
 if(!BaseDesc_SAMFluctuator_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SAMFluctuator_C")); return;}
 if(Pins.Num()==98) Pins.Emplace(BaseDesc_SAMFluctuator_C);
 UClass* BaseDesc_WAT2_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C"));
 if(!BaseDesc_WAT2_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_WAT2_C")); return;}
 if(Pins.Num()==99) Pins.Emplace(BaseDesc_WAT2_C);
 UClass* BaseDesc_Wire_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Wire/Desc_Wire.Desc_Wire_C"));
 if(!BaseDesc_Wire_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Wire_C")); return;}
 if(Pins.Num()==100) Pins.Emplace(BaseDesc_Wire_C);
 UClass* BaseDesc_Cable_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Cable/Desc_Cable.Desc_Cable_C"));
 if(!BaseDesc_Cable_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Cable_C")); return;}
 if(Pins.Num()==101) Pins.Emplace(BaseDesc_Cable_C);
 UClass* BaseDesc_SpaceElevatorPart_9_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_9.Desc_SpaceElevatorPart_9_C"));
 if(!BaseDesc_SpaceElevatorPart_9_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_9_C")); return;}
 if(Pins.Num()==102) Pins.Emplace(BaseDesc_SpaceElevatorPart_9_C);
 UClass* BaseDesc_SpaceElevatorPart_10_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_10.Desc_SpaceElevatorPart_10_C"));
 if(!BaseDesc_SpaceElevatorPart_10_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_10_C")); return;}
 if(Pins.Num()==103) Pins.Emplace(BaseDesc_SpaceElevatorPart_10_C);
 UClass* BaseDesc_SpaceElevatorPart_11_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_11.Desc_SpaceElevatorPart_11_C"));
 if(!BaseDesc_SpaceElevatorPart_11_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_11_C")); return;}
 if(Pins.Num()==104) Pins.Emplace(BaseDesc_SpaceElevatorPart_11_C);
 UClass* BaseDesc_SpaceElevatorPart_12_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_12.Desc_SpaceElevatorPart_12_C"));
 if(!BaseDesc_SpaceElevatorPart_12_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SpaceElevatorPart_12_C")); return;}
 if(Pins.Num()==105) Pins.Emplace(BaseDesc_SpaceElevatorPart_12_C);
 UClass* BaseDesc_OreGold_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreGold/Desc_OreGold.Desc_OreGold_C"));
 if(!BaseDesc_OreGold_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_OreGold_C")); return;}
 if(Pins.Num()==106) Pins.Emplace(BaseDesc_OreGold_C);
 UClass* BaseDesc_SAM_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/SAM/Desc_SAM.Desc_SAM_C"));
 if(!BaseDesc_SAM_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_SAM_C")); return;}
 if(Pins.Num()==107) Pins.Emplace(BaseDesc_SAM_C);
 UClass* BaseDesc_OreUranium_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreUranium/Desc_OreUranium.Desc_OreUranium_C"));
 if(!BaseDesc_OreUranium_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_OreUranium_C")); return;}
 if(Pins.Num()==108) Pins.Emplace(BaseDesc_OreUranium_C);
 UClass* BaseDesc_Wood_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Wood.Desc_Wood_C"));
 if(!BaseDesc_Wood_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Wood_C")); return;}
 if(Pins.Num()==109) Pins.Emplace(BaseDesc_Wood_C);
 UClass* BaseDesc_Leaves_C=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Leaves.Desc_Leaves_C"));
 if(!BaseDesc_Leaves_C){UE_LOG(LogHighwater,Error,TEXT("Missing BaseDesc_Leaves_C")); return;}
 if(Pins.Num()==110) Pins.Emplace(BaseDesc_Leaves_C);
 UClass* BaseConstructorMk1=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Buildable/Factory/ConstructorMk1/Build_ConstructorMk1.Build_ConstructorMk1_C"));
 if(!BaseConstructorMk1){UE_LOG(LogHighwater,Error,TEXT("Missing BaseConstructorMk1")); return;}
 if(Pins.Num()==111) Pins.Emplace(BaseConstructorMk1);
 UClass* BaseFoundryMk1=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Buildable/Factory/FoundryMk1/Build_FoundryMk1.Build_FoundryMk1_C"));
 if(!BaseFoundryMk1){UE_LOG(LogHighwater,Error,TEXT("Missing BaseFoundryMk1")); return;}
 if(Pins.Num()==112) Pins.Emplace(BaseFoundryMk1);
 UClass* BaseAssemblerMk1=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Buildable/Factory/AssemblerMk1/Build_AssemblerMk1.Build_AssemblerMk1_C"));
 if(!BaseAssemblerMk1){UE_LOG(LogHighwater,Error,TEXT("Missing BaseAssemblerMk1")); return;}
 if(Pins.Num()==113) Pins.Emplace(BaseAssemblerMk1);
 UClass* BaseManufacturerMk1=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Buildable/Factory/ManufacturerMk1/Build_ManufacturerMk1.Build_ManufacturerMk1_C"));
 if(!BaseManufacturerMk1){UE_LOG(LogHighwater,Error,TEXT("Missing BaseManufacturerMk1")); return;}
 if(Pins.Num()==114) Pins.Emplace(BaseManufacturerMk1);
 UClass* BaseOilRefinery=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Buildable/Factory/OilRefinery/Build_OilRefinery.Build_OilRefinery_C"));
 if(!BaseOilRefinery){UE_LOG(LogHighwater,Error,TEXT("Missing BaseOilRefinery")); return;}
 if(Pins.Num()==115) Pins.Emplace(BaseOilRefinery);
 UClass* BaseBlender=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Buildable/Factory/Blender/Build_Blender.Build_Blender_C"));
 if(!BaseBlender){UE_LOG(LogHighwater,Error,TEXT("Missing BaseBlender")); return;}
 if(Pins.Num()==116) Pins.Emplace(BaseBlender);
 UClass* BaseHub0=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Schematic_StartingRecipes.Schematic_StartingRecipes_C"));
 if(!BaseHub0){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub0")); return;}
 if(Pins.Num()==117) Pins.Emplace(BaseHub0);
 UClass* BaseHub1=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-2.Schematic_1-2_C"));
 if(!BaseHub1){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub1")); return;}
 if(Pins.Num()==118) Pins.Emplace(BaseHub1);
 UClass* BaseHub2=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-1.Schematic_1-1_C"));
 if(!BaseHub2){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub2")); return;}
 if(Pins.Num()==119) Pins.Emplace(BaseHub2);
 UClass* BaseHub3=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-1.Schematic_2-1_C"));
 if(!BaseHub3){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub3")); return;}
 if(Pins.Num()==120) Pins.Emplace(BaseHub3);
 UClass* BaseHub4=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-4.Schematic_3-4_C"));
 if(!BaseHub4){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub4")); return;}
 if(Pins.Num()==121) Pins.Emplace(BaseHub4);
 UClass* BaseHub5=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-1.Schematic_4-1_C"));
 if(!BaseHub5){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub5")); return;}
 if(Pins.Num()==122) Pins.Emplace(BaseHub5);
 UClass* BaseHub6=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-1.Schematic_5-1_C"));
 if(!BaseHub6){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub6")); return;}
 if(Pins.Num()==123) Pins.Emplace(BaseHub6);
 UClass* BaseHub7=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-2.Schematic_5-2_C"));
 if(!BaseHub7){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub7")); return;}
 if(Pins.Num()==124) Pins.Emplace(BaseHub7);
 UClass* BaseHub8=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-1.Schematic_7-1_C"));
 if(!BaseHub8){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub8")); return;}
 if(Pins.Num()==125) Pins.Emplace(BaseHub8);
 UClass* BaseHub9=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-2.Schematic_8-2_C"));
 if(!BaseHub9){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub9")); return;}
 if(Pins.Num()==126) Pins.Emplace(BaseHub9);
 UClass* BaseHub10=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-1.Schematic_9-1_C"));
 if(!BaseHub10){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub10")); return;}
 if(Pins.Num()==127) Pins.Emplace(BaseHub10);
 UClass* BaseHub11=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-3.Schematic_1-3_C"));
 if(!BaseHub11){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub11")); return;}
 if(Pins.Num()==128) Pins.Emplace(BaseHub11);
 UClass* BaseHub12=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-1.Schematic_3-1_C"));
 if(!BaseHub12){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub12")); return;}
 if(Pins.Num()==129) Pins.Emplace(BaseHub12);
 UClass* BaseHub13=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-3.Schematic_3-3_C"));
 if(!BaseHub13){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub13")); return;}
 if(Pins.Num()==130) Pins.Emplace(BaseHub13);
 UClass* BaseHub14=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-2.Schematic_3-2_C"));
 if(!BaseHub14){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub14")); return;}
 if(Pins.Num()==131) Pins.Emplace(BaseHub14);
 UClass* BaseHub15=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-4.Schematic_5-4_C"));
 if(!BaseHub15){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub15")); return;}
 if(Pins.Num()==132) Pins.Emplace(BaseHub15);
 UClass* BaseHub16=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-1.Schematic_8-1_C"));
 if(!BaseHub16){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub16")); return;}
 if(Pins.Num()==133) Pins.Emplace(BaseHub16);
 UClass* BaseHub17=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-2.Schematic_9-2_C"));
 if(!BaseHub17){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub17")); return;}
 if(Pins.Num()==134) Pins.Emplace(BaseHub17);
 UClass* BaseHub18=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial1_5.Schematic_Tutorial1_5_C"));
 if(!BaseHub18){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub18")); return;}
 if(Pins.Num()==135) Pins.Emplace(BaseHub18);
 UClass* BaseHub19=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial2.Schematic_Tutorial2_C"));
 if(!BaseHub19){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub19")); return;}
 if(Pins.Num()==136) Pins.Emplace(BaseHub19);
 UClass* BaseHub20=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial1.Schematic_Tutorial1_C"));
 if(!BaseHub20){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub20")); return;}
 if(Pins.Num()==137) Pins.Emplace(BaseHub20);
 UClass* BaseHub21=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial3.Schematic_Tutorial3_C"));
 if(!BaseHub21){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub21")); return;}
 if(Pins.Num()==138) Pins.Emplace(BaseHub21);
 UClass* BaseHub22=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial4.Schematic_Tutorial4_C"));
 if(!BaseHub22){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub22")); return;}
 if(Pins.Num()==139) Pins.Emplace(BaseHub22);
 UClass* BaseHub23=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial5.Schematic_Tutorial5_C"));
 if(!BaseHub23){UE_LOG(LogHighwater,Error,TEXT("Missing BaseHub23")); return;}
 if(Pins.Num()==140) Pins.Emplace(BaseHub23);
 UClass* BaseBuildGun=LoadClass<UObject>(nullptr,TEXT("/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"));
 if(!BaseBuildGun){UE_LOG(LogHighwater,Error,TEXT("Missing BaseBuildGun")); return;}
 if(Pins.Num()==141) Pins.Emplace(BaseBuildGun);
 GetMutableDefault<UHWBuildGroup>()->Icon(LoadObject<UTexture2D>(nullptr,TEXT("/FactoryIndustry/Works/I_Gantry.I_Gantry")));
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PetroleumCoke/Desc_PetroleumCoke.Desc_PetroleumCoke_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PetroleumCoke_C"));return;} Products.Add(Origin,UFPProduct_PetroleumCoke::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CompactedCoal/Desc_CompactedCoal.Desc_CompactedCoal_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_CompactedCoal_C"));return;} Products.Add(Origin,UFPProduct_CompactedCoal::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/HeavyOilResidue/Desc_HeavyOilResidue.Desc_HeavyOilResidue_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_HeavyOilResidue_C"));return;} Products.Add(Origin,UFPProduct_HeavyOilResidue::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SulfuricAcid/Desc_SulfuricAcid.Desc_SulfuricAcid_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SulfuricAcid_C"));return;} Products.Add(Origin,UFPProduct_SulfuricAcid::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/NitricAcid/Desc_NitricAcid.Desc_NitricAcid_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_NitricAcid_C"));return;} Products.Add(Origin,UFPProduct_NitricAcid::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Alumina/Desc_AluminaSolution.Desc_AluminaSolution_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_AluminaSolution_C"));return;} Products.Add(Origin,UFPProduct_AluminaSolution::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/QuantumEnergy/Desc_QuantumEnergy.Desc_QuantumEnergy_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_QuantumEnergy_C"));return;} Products.Add(Origin,UFPProduct_QuantumEnergy::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/DarkEnergy/Desc_DarkEnergy.Desc_DarkEnergy_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_DarkEnergy_C"));return;} Products.Add(Origin,UFPProduct_DarkEnergy::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/DissolvedSilica/Desc_DissolvedSilica.Desc_DissolvedSilica_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_DissolvedSilica_C"));return;} Products.Add(Origin,UFPProduct_DissolvedSilica::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Fuel/Desc_LiquidFuel.Desc_LiquidFuel_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_LiquidFuel_C"));return;} Products.Add(Origin,UFPProduct_LiquidFuel::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PackagedNitrogen/Desc_PackagedNitrogenGas.Desc_PackagedNitrogenGas_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PackagedNitrogenGas_C"));return;} Products.Add(Origin,UFPProduct_PackagedNitrogenGas::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Alumina/Desc_PackagedAlumina.Desc_PackagedAlumina_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PackagedAlumina_C"));return;} Products.Add(Origin,UFPProduct_PackagedAlumina::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/NitricAcid/Desc_PackagedNitricAcid.Desc_PackagedNitricAcid_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PackagedNitricAcid_C"));return;} Products.Add(Origin,UFPProduct_PackagedNitricAcid::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SulfuricAcid/Desc_PackagedSulfuricAcid.Desc_PackagedSulfuricAcid_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PackagedSulfuricAcid_C"));return;} Products.Add(Origin,UFPProduct_PackagedSulfuricAcid::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/HeavyOilResidue/Desc_PackagedOilResidue.Desc_PackagedOilResidue_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PackagedOilResidue_C"));return;} Products.Add(Origin,UFPProduct_PackagedOilResidue::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreCopper/Desc_OreCopper.Desc_OreCopper_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_OreCopper_C"));return;} Products.Add(Origin,UFPProduct_OreCopper::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/RawQuartz/Desc_RawQuartz.Desc_RawQuartz_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_RawQuartz_C"));return;} Products.Add(Origin,UFPProduct_RawQuartz::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreGold/Desc_OreGold.Desc_OreGold_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_OreGold_C"));return;} Products.Add(Origin,UFPProduct_OreGold::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/SAM/Desc_SAM.Desc_SAM_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SAM_C"));return;} Products.Add(Origin,UFPProduct_SAM::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreUranium/Desc_OreUranium.Desc_OreUranium_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_OreUranium_C"));return;} Products.Add(Origin,UFPProduct_OreUranium::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/Sulfur/Desc_Sulfur.Desc_Sulfur_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Sulfur_C"));return;} Products.Add(Origin,UFPProduct_Sulfur::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/RawResources/OreBauxite/Desc_OreBauxite.Desc_OreBauxite_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_OreBauxite_C"));return;} Products.Add(Origin,UFPProduct_OreBauxite::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronPlate/Desc_IronPlate.Desc_IronPlate_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_IronPlate_C"));return;} Products.Add(Origin,UFPProduct_IronPlate::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronRod/Desc_IronRod.Desc_IronRod_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_IronRod_C"));return;} Products.Add(Origin,UFPProduct_IronRod::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronPlateReinforced/Desc_IronPlateReinforced.Desc_IronPlateReinforced_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_IronPlateReinforced_C"));return;} Products.Add(Origin,UFPProduct_IronPlateReinforced::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Wire/Desc_Wire.Desc_Wire_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Wire_C"));return;} Products.Add(Origin,UFPProduct_Wire::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Cable/Desc_Cable.Desc_Cable_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Cable_C"));return;} Products.Add(Origin,UFPProduct_Cable::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Cement/Desc_Cement.Desc_Cement_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Cement_C"));return;} Products.Add(Origin,UFPProduct_Cement::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Rotor/Desc_Rotor.Desc_Rotor_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Rotor_C"));return;} Products.Add(Origin,UFPProduct_Rotor::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/IronScrew/Desc_IronScrew.Desc_IronScrew_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_IronScrew_C"));return;} Products.Add(Origin,UFPProduct_IronScrew::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SteelIngot/Desc_SteelIngot.Desc_SteelIngot_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SteelIngot_C"));return;} Products.Add(Origin,UFPProduct_SteelIngot::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SteelPlate/Desc_SteelPlate.Desc_SteelPlate_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SteelPlate_C"));return;} Products.Add(Origin,UFPProduct_SteelPlate::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SteelPipe/Desc_SteelPipe.Desc_SteelPipe_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SteelPipe_C"));return;} Products.Add(Origin,UFPProduct_SteelPipe::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ModularFrame/Desc_ModularFrame.Desc_ModularFrame_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_ModularFrame_C"));return;} Products.Add(Origin,UFPProduct_ModularFrame::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Silica/Desc_Silica.Desc_Silica_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Silica_C"));return;} Products.Add(Origin,UFPProduct_Silica::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Plastic/Desc_Plastic.Desc_Plastic_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Plastic_C"));return;} Products.Add(Origin,UFPProduct_Plastic::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CopperSheet/Desc_CopperSheet.Desc_CopperSheet_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_CopperSheet_C"));return;} Products.Add(Origin,UFPProduct_CopperSheet::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CircuitBoard/Desc_CircuitBoard.Desc_CircuitBoard_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_CircuitBoard_C"));return;} Products.Add(Origin,UFPProduct_CircuitBoard::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Motor/Desc_Motor.Desc_Motor_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Motor_C"));return;} Products.Add(Origin,UFPProduct_Motor::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SteelPlateReinforced/Desc_SteelPlateReinforced.Desc_SteelPlateReinforced_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SteelPlateReinforced_C"));return;} Products.Add(Origin,UFPProduct_SteelPlateReinforced::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Rubber/Desc_Rubber.Desc_Rubber_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Rubber_C"));return;} Products.Add(Origin,UFPProduct_Rubber::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PolymerResin/Desc_PolymerResin.Desc_PolymerResin_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PolymerResin_C"));return;} Products.Add(Origin,UFPProduct_PolymerResin::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/HighSpeedWire/Desc_HighSpeedWire.Desc_HighSpeedWire_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_HighSpeedWire_C"));return;} Products.Add(Origin,UFPProduct_HighSpeedWire::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/HighSpeedConnector/Desc_HighSpeedConnector.Desc_HighSpeedConnector_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_HighSpeedConnector_C"));return;} Products.Add(Origin,UFPProduct_HighSpeedConnector::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Stator/Desc_Stator.Desc_Stator_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Stator_C"));return;} Products.Add(Origin,UFPProduct_Stator::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GoldIngot/Desc_GoldIngot.Desc_GoldIngot_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_GoldIngot_C"));return;} Products.Add(Origin,UFPProduct_GoldIngot::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ModularFrameHeavy/Desc_ModularFrameHeavy.Desc_ModularFrameHeavy_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_ModularFrameHeavy_C"));return;} Products.Add(Origin,UFPProduct_ModularFrameHeavy::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CircuitBoardHighSpeed/Desc_CircuitBoardHighSpeed.Desc_CircuitBoardHighSpeed_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_CircuitBoardHighSpeed_C"));return;} Products.Add(Origin,UFPProduct_CircuitBoardHighSpeed::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/QuartzCrystal/Desc_QuartzCrystal.Desc_QuartzCrystal_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_QuartzCrystal_C"));return;} Products.Add(Origin,UFPProduct_QuartzCrystal::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CrystalOscillator/Desc_CrystalOscillator.Desc_CrystalOscillator_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_CrystalOscillator_C"));return;} Products.Add(Origin,UFPProduct_CrystalOscillator::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ElectromagneticControlRod/Desc_ElectromagneticControlRod.Desc_ElectromagneticControlRod_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_ElectromagneticControlRod_C"));return;} Products.Add(Origin,UFPProduct_ElectromagneticControlRod::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumPlateReinforced/Desc_AluminumPlateReinforced.Desc_AluminumPlateReinforced_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_AluminumPlateReinforced_C"));return;} Products.Add(Origin,UFPProduct_AluminumPlateReinforced::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ModularFrameFused/Desc_ModularFrameFused.Desc_ModularFrameFused_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_ModularFrameFused_C"));return;} Products.Add(Origin,UFPProduct_ModularFrameFused::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ModularFrameLightweight/Desc_ModularFrameLightweight.Desc_ModularFrameLightweight_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_ModularFrameLightweight_C"));return;} Products.Add(Origin,UFPProduct_ModularFrameLightweight::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PressureConversionCube/Desc_PressureConversionCube.Desc_PressureConversionCube_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PressureConversionCube_C"));return;} Products.Add(Origin,UFPProduct_PressureConversionCube::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CopperDust/Desc_CopperDust.Desc_CopperDust_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_CopperDust_C"));return;} Products.Add(Origin,UFPProduct_CopperDust::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GasTank/Desc_GasTank.Desc_GasTank_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_GasTank_C"));return;} Products.Add(Origin,UFPProduct_GasTank::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/MotorLightweight/Desc_MotorLightweight.Desc_MotorLightweight_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_MotorLightweight_C"));return;} Products.Add(Origin,UFPProduct_MotorLightweight::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/ComputerSuper/Desc_ComputerSuper.Desc_ComputerSuper_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_ComputerSuper_C"));return;} Products.Add(Origin,UFPProduct_ComputerSuper::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/CoolingSystem/Desc_CoolingSystem.Desc_CoolingSystem_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_CoolingSystem_C"));return;} Products.Add(Origin,UFPProduct_CoolingSystem::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Diamond/Desc_Diamond.Desc_Diamond_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Diamond_C"));return;} Products.Add(Origin,UFPProduct_Diamond::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/TimeCrystal/Desc_TimeCrystal.Desc_TimeCrystal_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_TimeCrystal_C"));return;} Products.Add(Origin,UFPProduct_TimeCrystal::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumPlate/Desc_AluminumPlate.Desc_AluminumPlate_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_AluminumPlate_C"));return;} Products.Add(Origin,UFPProduct_AluminumPlate::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SAMIngot/Desc_SAMIngot.Desc_SAMIngot_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SAMIngot_C"));return;} Products.Add(Origin,UFPProduct_SAMIngot::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SAMFluctuator/Desc_SAMFluctuator.Desc_SAMFluctuator_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SAMFluctuator_C"));return;} Products.Add(Origin,UFPProduct_SAMFluctuator::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/FicsiteIngot/Desc_FicsiteIngot.Desc_FicsiteIngot_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_FicsiteIngot_C"));return;} Products.Add(Origin,UFPProduct_FicsiteIngot::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/FicsiteMesh/Desc_FicsiteMesh.Desc_FicsiteMesh_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_FicsiteMesh_C"));return;} Products.Add(Origin,UFPProduct_FicsiteMesh::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumIngot/Desc_AluminumIngot.Desc_AluminumIngot_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_AluminumIngot_C"));return;} Products.Add(Origin,UFPProduct_AluminumIngot::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/DarkMatter/Desc_DarkMatter.Desc_DarkMatter_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_DarkMatter_C"));return;} Products.Add(Origin,UFPProduct_DarkMatter::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/QuantumOscillator/Desc_QuantumOscillator.Desc_QuantumOscillator_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_QuantumOscillator_C"));return;} Products.Add(Origin,UFPProduct_QuantumOscillator::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/TemporalProcessor/Desc_TemporalProcessor.Desc_TemporalProcessor_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_TemporalProcessor_C"));return;} Products.Add(Origin,UFPProduct_TemporalProcessor::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumCasing/Desc_AluminumCasing.Desc_AluminumCasing_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_AluminumCasing_C"));return;} Products.Add(Origin,UFPProduct_AluminumCasing::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/UraniumCell/Desc_UraniumCell.Desc_UraniumCell_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_UraniumCell_C"));return;} Products.Add(Origin,UFPProduct_UraniumCell::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Computer/Desc_Computer.Desc_Computer_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Computer_C"));return;} Products.Add(Origin,UFPProduct_Computer::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/AluminumScrap/Desc_AluminumScrap.Desc_AluminumScrap_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_AluminumScrap_C"));return;} Products.Add(Origin,UFPProduct_AluminumScrap::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/FluidCanister/Desc_FluidCanister.Desc_FluidCanister_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_FluidCanister_C"));return;} Products.Add(Origin,UFPProduct_FluidCanister::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Fabric.Desc_Fabric_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Fabric_C"));return;} Products.Add(Origin,UFPProduct_Fabric::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SingularityCell/Desc_SingularityCell.Desc_SingularityCell_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SingularityCell_C"));return;} Products.Add(Origin,UFPProduct_SingularityCell::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PlutoniumCell/Desc_PlutoniumCell.Desc_PlutoniumCell_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PlutoniumCell_C"));return;} Products.Add(Origin,UFPProduct_PlutoniumCell::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/PlutoniumPellet/Desc_PlutoniumPellet.Desc_PlutoniumPellet_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_PlutoniumPellet_C"));return;} Products.Add(Origin,UFPProduct_PlutoniumPellet::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Non-FissibleUranium/Desc_NonFissibleUranium.Desc_NonFissibleUranium_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_NonFissibleUranium_C"));return;} Products.Add(Origin,UFPProduct_NonFissibleUranium::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/Ficsonium/Desc_Ficsonium.Desc_Ficsonium_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_Ficsonium_C"));return;} Products.Add(Origin,UFPProduct_Ficsonium::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_1.Desc_SpaceElevatorPart_1_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_1_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_1::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_2.Desc_SpaceElevatorPart_2_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_2_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_2::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_3.Desc_SpaceElevatorPart_3_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_3_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_3::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_4.Desc_SpaceElevatorPart_4_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_4_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_4::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_5.Desc_SpaceElevatorPart_5_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_5_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_5::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_6.Desc_SpaceElevatorPart_6_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_6_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_6::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_7.Desc_SpaceElevatorPart_7_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_7_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_7::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_8.Desc_SpaceElevatorPart_8_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_8_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_8::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_9.Desc_SpaceElevatorPart_9_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_9_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_9::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_10.Desc_SpaceElevatorPart_10_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_10_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_10::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_11.Desc_SpaceElevatorPart_11_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_11_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_11::StaticClass()); }
 { UClass* Origin=LoadClass<UFGItemDescriptor>(nullptr,TEXT("/Game/FactoryGame/Resource/Parts/SpaceElevatorParts/Desc_SpaceElevatorPart_12.Desc_SpaceElevatorPart_12_C")); if(!Origin){ UE_LOG(LogHighwater,Error,TEXT("Missing Desc_SpaceElevatorPart_12_C"));return;} Products.Add(Origin,UFPProduct_SpaceElevatorPart_12::StaticClass()); }
 if (!PrepareProductionRecipes()) return;
 HWSetupCatalogue40(BaseBandedore,BaseWater,BaseHardDrive,BaseDesc_Rotor_C,BaseDesc_CopperIngot_C,BaseDesc_CircuitBoard_C,BaseDesc_QuartzCrystal_C,BaseDesc_Cement_C,BaseDesc_Plastic_C,BaseDesc_Fabric_C,BaseDesc_CrystalOscillator_C,BaseDesc_SpaceElevatorPart_1_C);
 HWSetupCatalogue200(BaseBandedore,BaseCopperore,BaseCoal,BaseQuartz,BaseBauxite,BaseLimestone,BaseHardDrive,BaseIronPlate,BaseWire,BaseDesc_Rotor_C,BaseDesc_PetroleumCoke_C,BaseDesc_CircuitBoard_C,BaseDesc_QuartzCrystal_C,BaseDesc_Cement_C,BaseDesc_CrystalOscillator_C,BaseDesc_Sulfur_C,BaseDesc_OreGold_C,BaseDesc_SAM_C,BaseDesc_OreUranium_C);
 HWSetupCatalogue1440(BaseHub3,BaseHub4,BaseHub5,BaseHub6,BaseHub7,BaseHub8,BaseHub9,BaseHub10);
 HWSetupCatalogue1480(BaseHardDrive,BaseHub1,BaseHub4,BaseHub6,BaseHub7,BaseHub8,BaseHub9,BaseHub10,BaseHub11);
 HWSetupCatalogue1520(BaseHub1,BaseHub3,BaseHub4,BaseHub5,BaseHub6,BaseHub11,BaseHub15);
 HWSetupCatalogue1560(BaseHub0,BaseHub1,BaseHub2,BaseHub3,BaseHub4,BaseHub5,BaseHub6,BaseHub10,BaseHub11,BaseHub12,BaseHub13);
 HWSetupCatalogue1600();
 SeamTypes.Add(BaseBandedore,UHWPartSiderite::StaticClass());
 SeamTypes.Add(BaseCopperore,UHWPartChalcopyrite::StaticClass());
 SeamTypes.Add(BaseLimestone,UHWPartMarl::StaticClass());
 SeamTypes.Add(BaseCoal,UHWPartShale::StaticClass());
 SeamTypes.Add(BaseQuartz,UHWPartQuartzite::StaticClass());
 SeamTypes.Add(BaseBauxite,UHWPartLaterite::StaticClass());
 SeamTypes.Add(BaseDesc_Sulfur_C,UHWPartBrimstone::StaticClass());
 SeamTypes.Add(BaseDesc_OreGold_C,UHWPartAuriferite::StaticClass());
 SeamTypes.Add(BaseDesc_SAM_C,UHWPartBreccia::StaticClass());
 SeamTypes.Add(BaseDesc_OreUranium_C,UHWPartVeinstone::StaticClass());
 Products.Add(BaseCoal,UFPMaterial_Shale::StaticClass());
 Products.Add(BaseBandedore,UFPMaterial_Siderite::StaticClass());
 Products.Add(BaseLimestone,UFPMaterial_Marl::StaticClass());
 Products.Add(BaseDesc_IronIngot_C,UFPMaterial_Iron::StaticClass());
 Products.Add(BaseDesc_CopperIngot_C,UFPMaterial_Copper::StaticClass());
 PatchProducts();
 GetMutableDefault<UHWOutpostKit>()->Prepare(BaseDesc_ModularFrame_C);
 {
   HWFoundations::FBatch StockChanges;
 HWStockBatch0(StockChanges);
 HWStockBatch32(StockChanges,BaseWater,BaseDesc_NitrogenGas_C);
 HWStockBatch64(StockChanges,BaseWater,BaseBP_ItemDescriptorPortableMiner_C);
 HWStockBatch96(StockChanges,BaseWater,BaseDesc_Battery_C,BaseBP_ItemDescriptorPortableMiner_C);
 HWStockBatch128(StockChanges,BaseWater,BaseDesc_Battery_C);
 HWStockBatch160(StockChanges,BaseDesc_NitrogenGas_C);
 HWStockBatch192(StockChanges);
 HWStockBatch224(StockChanges);
 HWStockBatch256(StockChanges);
 HWStockBatch288(StockChanges);
 HWStockBatch320(StockChanges);
 HWStockBatch352(StockChanges);
 HWStockBatch384(StockChanges);
 HWStockBatch416(StockChanges);
 HWStockBatch448(StockChanges);
 HWStockBatch480(StockChanges);
 HWStockBatch512(StockChanges);
 HWStockBatch544(StockChanges);
 HWStockBatch576(StockChanges);
 HWStockBatch608(StockChanges,BaseDesc_GenericBiomass_C,BaseDesc_XmasWreath_C,BaseDesc_XmasBow_C,BaseDesc_CandyCane_C,BaseDesc_Snow_C,BaseDesc_XmasBall4_C,BaseDesc_XmasBall3_C,BaseDesc_Gift_C,BaseDesc_XmasBranch_C,BaseDesc_XmasBall1_C,BaseDesc_XmasBall2_C,BaseDesc_WAT1_C,BaseDesc_WAT2_C);
 HWStockBatch640(StockChanges,BaseDesc_GenericBiomass_C);
   if (HWKeepConstructor())
       StockChanges.Recipe(TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConstructorMk1.Recipe_ConstructorMk1_C"),
           {FItemAmount(UFPMaterial_Sheet::StaticClass(),6), FItemAmount(UFPMaterial_Gear::StaticClass(),4),
            FItemAmount(UFPProduct_Cable::StaticClass(),4)}, 0.f, {});
   if (!StockChanges.Apply(World)) return;
  }
 PatchProducts();
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Schematic_StartingRecipes.Schematic_StartingRecipes_C"),TEXT("Landing kit"),TEXT("Place the Outpost on clear ground with the Build Gun under Production, Field Workshop."),TEXT("/FactoryIndustry/Works/I_P_V3_Siderite.I_P_V3_Siderite"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_StartingRecipes_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-1.Schematic_1-1_C"),TEXT("Outpost 4 / Structural deck"),TEXT("Roll channels and crush chalk for the concrete crew. Use Tubular stock and Wire cloth for pump components. Combine Wire cloth with Cable termination to unlock Harness loom."),TEXT("/FactoryIndustry/Works/I_P_V3_Channel.I_P_V3_Channel"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_1-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-2.Schematic_1-2_C"),TEXT("Outpost 3 / Mechanical handling"),TEXT("Build the Ore Separator and make a Cable Drum. Unlock Strip punching to make support frames. Heavy sand separation recovers grit and black sand."),TEXT("/FactoryIndustry/Works/I_P_V3_Gear.I_P_V3_Gear"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_1-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_1-3.Schematic_1-3_C"),TEXT("Outpost 4 / Sample laboratory"),TEXT("Bring a cut core. The MAM can compare polished sections with samples from a copper seam."),TEXT("/FactoryIndustry/Works/I_P_V3_Core.I_P_V3_Core"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_1-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-1.Schematic_2-1_C"),TEXT("Outpost 4 / Assembly line"),TEXT("Fit the first pump and commission the mechanical shop. Interchangeable fittings adds alternative production routes."),TEXT("/FactoryIndustry/Works/I_P_V3_Jig.I_P_V3_Jig"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_2-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-2.Schematic_2-2_C"),TEXT("Outpost / Clearing Detail"),TEXT("Prepare replacement cutters to open a path for longer belt runs."),TEXT("/FactoryIndustry/Works/I_P_V3_Gear.I_P_V3_Gear"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_2-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-5.Schematic_2-5_C"),TEXT("Outpost / Surplus Depot"),TEXT("Collect excess material from a second outlet before it backs up a separator."),TEXT("/FactoryIndustry/Works/I_P_V3_Sheet.I_P_V3_Sheet"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_2-5_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-2.Schematic_3-2_C"),TEXT("Outpost 4 / Powered conveyors"),TEXT("Build drives and frames for the next belt speed. Unlocks Mine Head blueprints. Build with steel and bearings after Basic Steel Production. Supply water from Coal Power and keep both outputs clear."),TEXT("/FactoryIndustry/Works/I_P_V3_Drum.I_P_V3_Drum"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_3-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-1.Schematic_3-1_C"),TEXT("Outpost 5 / Steam plant"),TEXT("Prime the coal supply with graded bituminous coal. Keep water flowing while the first fuel arrives."),TEXT("/FactoryIndustry/Works/I_P_V3_Sumppack.I_P_V3_Sumppack"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_3-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-4.Schematic_3-4_C"),TEXT("Outpost 5 / Ironworks"),TEXT("Use Gravity concentration and Bearing bronze for bearings. Switch contacts supplies the next rolling upgrade."),TEXT("/FactoryIndustry/Works/I_P_V3_Liner.I_P_V3_Liner"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_3-4_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-3.Schematic_3-3_C"),TEXT("Outpost 6 / Freight handling"),TEXT("Send heavy parts to an outlying mine. Bring back graded mineral loads."),TEXT("/FactoryIndustry/Works/I_P_V3_Cablehoist.I_P_V3_Cablehoist"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_3-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-1.Schematic_4-1_C"),TEXT("Outpost 6 / Heavy rolling"),TEXT("Smelt tin from sand and alloy it with copper. Machine the races before assembling the bearings."),TEXT("/FactoryIndustry/Works/I_P_V3_Bearingset.I_P_V3_Bearingset"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_4-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-3.Schematic_4-3_C"),TEXT("Outpost / Grid Protection"),TEXT("Fit the switchgear into relay racks before extending the grid."),TEXT("/FactoryIndustry/Works/I_P_V3_Rack.I_P_V3_Rack"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_4-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-4.Schematic_4-4_C"),TEXT("Outpost / Pneumatic Transit"),TEXT("Turn seamless tube into a fast connection between the yards."),TEXT("/FactoryIndustry/Works/I_P_V3_Tube.I_P_V3_Tube"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_4-4_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-5.Schematic_4-5_C"),TEXT("Outpost / Jig Shop"),TEXT("Set out a repeatable production bay and record its spacing."),TEXT("/FactoryIndustry/Works/I_P_V3_Jig.I_P_V3_Jig"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_4-5_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-3.Schematic_5-3_C"),TEXT("Outpost / Steel Beltways"),TEXT("Move a full mine load over a steel-framed trunk line."),TEXT("/FactoryIndustry/Works/I_P_V3_Ribbon.I_P_V3_Ribbon"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_5-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-1.Schematic_5-1_C"),TEXT("Outpost 7 / Chemical works"),TEXT("Settle the crude, recover heat and feed the column. Reserve space for both fractions."),TEXT("/FactoryIndustry/Works/I_P_V3_Manifold.I_P_V3_Manifold"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_5-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-4.Schematic_5-4_C"),TEXT("Outpost 7 / Fluid handling"),TEXT("Fill and empty drums at opposite ends of a freight line. Allow space for the return belt."),TEXT("/FactoryIndustry/Works/I_P_V3_Casing.I_P_V3_Casing"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_5-4_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-2.Schematic_5-2_C"),TEXT("Outpost 8 / Heavy industry"),TEXT("Interlock the gantry drives and plumb the manifold before lifting heavy frames."),TEXT("/FactoryIndustry/Works/I_P_V3_Rack.I_P_V3_Rack"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_5-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-5.Schematic_5-5_C"),TEXT("Outpost / Fuel Manifolds"),TEXT("Meter fuel to a bank of generators and split off a reserve."),TEXT("/FactoryIndustry/Works/I_P_V3_Valvechest.I_P_V3_Valvechest"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_5-5_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-1.Schematic_6-1_C"),TEXT("Outpost / Governor Drives"),TEXT("Synchronise high-speed belts with the downstream buffers."),TEXT("/FactoryIndustry/Works/I_P_V3_Governor.I_P_V3_Governor"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_6-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-3.Schematic_6-3_C"),TEXT("Outpost / Rope and Rail"),TEXT("Bring bulk freight down the hill by ropeway. Marshal the long haul by rail."),TEXT("/FactoryIndustry/Works/I_P_V3_HaulRope.I_P_V3_HaulRope"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_6-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-5.Schematic_6-5_C"),TEXT("Outpost / Pressure Mains"),TEXT("Complete the manifold and move more fluid through the main."),TEXT("/FactoryIndustry/Works/I_P_V3_Manifold.I_P_V3_Manifold"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_6-5_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-7.Schematic_6-7_C"),TEXT("Outpost / Block Signals"),TEXT("Protect junctions with relays and keep the control circuit independent of traction power."),TEXT("/FactoryIndustry/Works/I_P_V3_Triprelay.I_P_V3_Triprelay"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_6-7_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-6.Schematic_6-6_C"),TEXT("Outpost / Drawing Office"),TEXT("Record the interfaces of an entire process cell before duplicating it."),TEXT("/FactoryIndustry/Works/I_P_V3_Surveyroll.I_P_V3_Surveyroll"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_6-6_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-1.Schematic_7-1_C"),TEXT("Outpost 9 / Alloy casting"),TEXT("Screen laterite into bauxite and grit. Route the grit back to the kiln and wash the bauxite separately."),TEXT("/FactoryIndustry/Works/I_P_V3_Laterite.I_P_V3_Laterite"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_7-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-2.Schematic_7-2_C"),TEXT("Outpost / Lightweight Conveyors"),TEXT("Fit low-mass belt frames with high-speed bearings."),TEXT("/FactoryIndustry/Works/I_P_V3_Bearingset.I_P_V3_Bearingset"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_7-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-5.Schematic_7-5_C"),TEXT("Outpost / Optical Controls"),TEXT("Wire an inspection station with a separate safety circuit."),TEXT("/FactoryIndustry/Works/I_P_V3_Sightpack.I_P_V3_Sightpack"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_7-5_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-4.Schematic_7-4_C"),TEXT("Outpost / Flight Instruments"),TEXT("Test the optical assemblies before fitting airborne equipment."),TEXT("/FactoryIndustry/Works/I_P_V3_Sightglass.I_P_V3_Sightglass"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_7-4_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-2.Schematic_8-2_C"),TEXT("Outpost 9 / Precision works"),TEXT("Fit a cooling jacket around the hot end. Keep the return circuit clear."),TEXT("/FactoryIndustry/Works/I_P_V3_Jacket.I_P_V3_Jacket"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_8-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-1.Schematic_8-1_C"),TEXT("Outpost 10 / Power conversion"),TEXT("Separate uraninite with water. Keep the ore line shielded and provide a route for the residue."),TEXT("/FactoryIndustry/Works/I_P_V3_Veinstone.I_P_V3_Veinstone"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_8-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-4.Schematic_8-4_C"),TEXT("Outpost / Cryogenic Works"),TEXT("Couple the cold heads to the precision line. Leave room for the return manifold."),TEXT("/FactoryIndustry/Works/I_P_V3_Coldhead.I_P_V3_Coldhead"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_8-4_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-5.Schematic_8-5_C"),TEXT("Outpost / Beam Cooling"),TEXT("Fit condensers along the beam line before bringing the ring up to power."),TEXT("/FactoryIndustry/Works/I_P_V3_Linecondenser.I_P_V3_Linecondenser"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_8-5_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-1.Schematic_9-1_C"),TEXT("Outpost 11 / Matter processing"),TEXT("Align the optics and supply the final process cells with power and cooling."),TEXT("/FactoryIndustry/Works/I_P_V3_Mirror.I_P_V3_Mirror"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_9-1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-2.Schematic_9-2_C"),TEXT("Outpost 12 / Control core"),TEXT("Mount the servo drives alongside the timing lattice."),TEXT("/FactoryIndustry/Works/I_P_V3_Servodrive.I_P_V3_Servodrive"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_9-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-3.Schematic_9-3_C"),TEXT("Outpost / Master Patterns"),TEXT("Record an entire final assembly with its service connections."),TEXT("/FactoryIndustry/Works/I_P_V3_Servoboard.I_P_V3_Servoboard"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_9-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-4.Schematic_9-4_C"),TEXT("Outpost / Phase Alignment"),TEXT("Align the slew frame to the oscillator before loading the drive."),TEXT("/FactoryIndustry/Works/I_P_V3_Slewframe.I_P_V3_Slewframe"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_9-4_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-5.Schematic_9-5_C"),TEXT("Outpost / Final Calibration"),TEXT("Synchronise mesh production with the last servo assemblies."),TEXT("/FactoryIndustry/Works/I_P_V3_Servodrive.I_P_V3_Servodrive"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_9-5_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-3.Schematic_2-3_C"),TEXT("Outpost / Spring Launchers"),TEXT("Wind the springs and fit the stops before connecting the launch pads."),TEXT("/FactoryIndustry/Works/I_P_V3_Spring.I_P_V3_Spring"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_2-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_4-2.Schematic_4-2_C"),TEXT("Outpost / Secured Stores"),TEXT("Drill matching locks for remote inventory access."),TEXT("/FactoryIndustry/Works/I_P_V3_Jig.I_P_V3_Jig"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_4-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_6-2.Schematic_6-2_C"),TEXT("Outpost / Personal Thrusters"),TEXT("Fit a compact fuel manifold and test the harness."),TEXT("/FactoryIndustry/Works/I_P_V3_Manifold.I_P_V3_Manifold"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_6-2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-3.Schematic_7-3_C"),TEXT("Outpost / Sealed Workwear"),TEXT("Prepare insulation and fine filters before handling uraninite."),TEXT("/FactoryIndustry/Works/I_P_V3_Liner.I_P_V3_Liner"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_7-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-3.Schematic_8-3_C"),TEXT("Outpost / Lift Controls"),TEXT("Fit a local regulator to the aerial work platform."),TEXT("/FactoryIndustry/Works/I_P_V3_Rack.I_P_V3_Rack"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_8-3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial1.Schematic_Tutorial1_C"),TEXT("Sample preparation"),TEXT("Place a Field Drill beside a siderite deposit. Collect the ore for the sample crusher upgrade."),TEXT("/FactoryIndustry/Works/I_P_V3_Crush.I_P_V3_Crush"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_Tutorial1_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial1_5.Schematic_Tutorial1_5_C"),TEXT("First heat"),TEXT("Set the Sample Crusher to Crushed Siderite. Run two batches to unlock the Crucible Furnace."),TEXT("/FactoryIndustry/Works/I_P_V3_Iron.I_P_V3_Iron"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_Tutorial1_5_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial2.Schematic_Tutorial2_C"),TEXT("Press tooling"),TEXT("Smelt six Crushed Siderite in the Crucible Furnace to make the billets for the Workshop Press."),TEXT("/FactoryIndustry/Works/I_P_V3_Spindle.I_P_V3_Spindle"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_Tutorial2_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial3.Schematic_Tutorial3_C"),TEXT("Copper service"),TEXT("Use the Workshop Press. Roll six iron billets into sheet and press two more into rivets."),TEXT("/FactoryIndustry/Works/I_P_V3_Sheet.I_P_V3_Sheet"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_Tutorial3_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial4.Schematic_Tutorial4_C"),TEXT("Mineral preparation"),TEXT("Press iron billets into spindles. Crush and smelt chalcopyrite, then press the copper into rod and draw wire."),TEXT("/FactoryIndustry/Works/I_P_V3_Gear.I_P_V3_Gear"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_Tutorial4_C"));return;}
 if(!HWContract(TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial5.Schematic_Tutorial5_C"),TEXT("Factory floor"),TEXT("Crush chalk and press the meal into concrete. Press iron billets into gears and wire into cable."),TEXT("/FactoryIndustry/Works/I_P_V3_Channel.I_P_V3_Channel"))){UE_LOG(LogHighwater,Error,TEXT("Failed HUB order Schematic_Tutorial5_C"));return;}
 UE_LOG(LogHighwater,Display,TEXT("Highwater dispatch 49 contracts applied"));
 {
  auto RoutingPlans=HWProductionRoutes();
  const TArray<const TCHAR*> RoutingGrants={TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial2.Schematic_Tutorial2_C"),TEXT("/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial1_5.Schematic_Tutorial1_5_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_3-4.Schematic_3-4_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_2-1.Schematic_2-1_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-2.Schematic_5-2_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-1.Schematic_5-1_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_7-5.Schematic_7-5_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_5-4.Schematic_5-4_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_8-5.Schematic_8-5_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-1.Schematic_9-1_C"),TEXT("/Game/FactoryGame/Schematics/Progression/Schematic_9-2.Schematic_9-2_C"),TEXT("/Game/FactoryGame/Schematics/Schematic_StartingRecipes.Schematic_StartingRecipes_C")};
  if(HWKeepConstructor())RoutingPlans.RemoveAll([](const auto& Rule)
  {
   return FCString::Strcmp(Rule.Path,TEXT("/Game/FactoryGame/Recipes/Buildings/Recipe_ConstructorMk1.Recipe_ConstructorMk1_C"))==0;
  });
  if(!HWFoundations::ApplyRoutes(World, RoutingPlans, RoutingGrants)) return;
 }
 HWRegisterOutpostOrders(Registry);
 if(!HWKeepConstructor())
 {
  const auto Constructor=LoadClass<AFGBuildableManufacturer>(nullptr,
   TEXT("/Game/FactoryGame/Buildable/Factory/ConstructorMk1/Build_ConstructorMk1.Build_ConstructorMk1_C"));
  if(Constructor)
  {
   // Route external recipes to the campaign press already unlocked by training.
   FIndustryProducerRule Rule;
   Rule.Retired=Constructor;
   Rule.Substitute=AHWPlantFieldPress::StaticClass();
   FString OptOut;
   if(FParse::Value(FCommandLine::Get(),TEXT("HighwaterConstructorRecipeOptOut="),OptOut))
   {
    TArray<FString> Paths;
    OptOut.ParseIntoArray(Paths,TEXT(","));
    for(const FString& Path:Paths)
     if(auto* Recipe=LoadClass<UFGRecipe>(nullptr,*Path))Rule.OptOut.Add(Recipe);
   }
   ConstructorCompatibility=NewObject<UIndustryProducerCompatibility>(this);
   FText Failure;

   if(!ConstructorCompatibility->Start(Registry,TEXT("Highwater"),{Rule},Failure) && World->GetNetMode()!=NM_Client)
    UE_LOG(LogHighwater,Error,TEXT("Constructor compatibility unavailable: %s"),*Failure.ToString());
  }
 }
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksTimber::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksRolling::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksStone::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksTools::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksCasting::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksSort::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksAssembly::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksPulp::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksWash::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksAir::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksKilns::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksGlass::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksCarbon::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksIron::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksCopper::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksChemistry::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksCoils::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksControl::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksSteam::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksRoad::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksWheels::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksPrecast::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksPaper::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksCooling::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksDrums::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksHandling::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksRail::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksGases::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksConverter::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksFibre::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksOil::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorksPrinted::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWVeinMetals::StaticClass());
 Registry->RegisterSchematic(TEXT("Highwater"),UHWWorkshopDrives::StaticClass());
 if(FParse::Param(FCommandLine::Get(),TEXT("HighwaterCheck")))
 {
  bool Legacy=false,Drives=false;
  for(const auto& Entry:Registry->GetRegisteredSchematics())
  {
   Legacy |= Entry.RegisteredObject.Get()==UHWCompatibilityMilestone::StaticClass();
   Drives |= Entry.RegisteredObject.Get()==UHWWorkshopDrives::StaticClass();
  }
  UE_LOG(LogHighwater,Display,TEXT("HUB registry: compatibility=%d workshopDrives=%d"),int32(Legacy),int32(Drives));
 }
 if(!GetMutableDefault<UHWTree0>()->Layout(TEXT("Factory Diagnostics"),TEXT("Aim at a production machine and press F7 to inspect it."),TEXT("Toolbench"),{{UHWStudy01::StaticClass(), 3, 0, {}}, {UHWStudy02::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWStudy03::StaticClass(), 4, 2, {FIntPoint(3,1)}}, {UHWFailure::StaticClass(), 2, 2, {FIntPoint(3,1)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 0"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree0::StaticClass());
 if(!GetMutableDefault<UHWTree1>()->Layout(TEXT("Fluid Processing"),TEXT("Read elevation, capture surplus kiln gas and collect water on a ridge."),TEXT("Wetassembly"),{{UHWStudy04::StaticClass(), 3, 0, {}}, {UHWStudy05::StaticClass(), 4, 2, {FIntPoint(3,1)}}, {UHWStudy06::StaticClass(), 5, 4, {FIntPoint(4,2)}}, {UHWExchange::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWPolishWater::StaticClass(), 2, 2, {FIntPoint(3,1)}}, {UHWTailWater::StaticClass(), 3, 4, {FIntPoint(2,2), FIntPoint(4,2)}}, {UHWGasWorks::StaticClass(), 4, 3, {FIntPoint(4,2)}}, {UHWTankhouse::StaticClass(), 4, 4, {FIntPoint(4,3)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 1"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree1::StaticClass());
 if(!GetMutableDefault<UHWTree2>()->Layout(TEXT("Freight Logistics"),TEXT("Collapse a train load of parts into crates. Track the longest wait on a line."),TEXT("Gantry"),{{UHWStudy07::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWStudy08::StaticClass(), 4, 2, {FIntPoint(3,1)}}, {UHWStudy09::StaticClass(), 4, 3, {FIntPoint(4,2)}}, {UHWChain::StaticClass(), 3, 0, {}}, {UHWRigging::StaticClass(), 2, 2, {FIntPoint(3,1)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 2"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree2::StaticClass());
 if(!GetMutableDefault<UHWTree3>()->Layout(TEXT("Assay Office"),TEXT("Mount a section and record a bore log. Calibrate the gauges and prospect for tin."),TEXT("Cleanbench"),{{UHWStudy10::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWStudy11::StaticClass(), 4, 2, {FIntPoint(3,1)}}, {UHWStudy12::StaticClass(), 3, 4, {FIntPoint(4,2)}}, {UHWHoistTest::StaticClass(), 2, 2, {FIntPoint(3,1)}}, {UHWSampling::StaticClass(), 5, 4, {FIntPoint(4,2)}}, {UHWCertification::StaticClass(), 5, 5, {FIntPoint(5,4)}}, {UHWPetrology::StaticClass(), 3, 0, {}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 3"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree3::StaticClass());
 if(!GetMutableDefault<UHWTree4>()->Layout(TEXT("Drawing Archive"),TEXT("Recover drawings from one hard drive. Punch pattern cards to open individual production families."),TEXT("Rollstand"),{{UHWFamily1::StaticClass(), 1, 2, {FIntPoint(3,0)}}, {UHWFamily2::StaticClass(), 3, 2, {FIntPoint(3,0)}}, {UHWFamily3::StaticClass(), 2, 3, {FIntPoint(1,2), FIntPoint(3,2)}}, {UHWFamily4::StaticClass(), 5, 2, {FIntPoint(3,0)}}, {UHWFamily5::StaticClass(), 5, 3, {FIntPoint(5,2)}}, {UHWFamily6::StaticClass(), 5, 4, {FIntPoint(5,3)}}, {UHWFamily7::StaticClass(), 3, 3, {FIntPoint(3,2)}}, {UHWArchive::StaticClass(), 3, 0, {}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 4"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree4::StaticClass());
 if(!GetMutableDefault<UHWTree5>()->Layout(TEXT("Tooling and Recovery"),TEXT("Choose which components to recover after a production cycle."),TEXT("Toolbench"),{{UHWCycle1::StaticClass(), 0, 0, {}}, {UHWCycle2::StaticClass(), 2, 0, {}}, {UHWCycle3::StaticClass(), 4, 0, {}}, {UHWCycle4::StaticClass(), 6, 0, {}}, {UHWGetterReturn::StaticClass(), 6, 1, {FIntPoint(6,0)}}, {UHWDiamondTools::StaticClass(), 1, 2, {FIntPoint(0,0), FIntPoint(2,0)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 5"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree5::StaticClass());
 if(!GetMutableDefault<UHWTree6>()->Layout(TEXT("Ceramics"),TEXT("Follow clay from the settling bed to brick, pack hardening and glazed insulators."),TEXT("Kiln"),{{UHWBrick::StaticClass(), 3, 0, {}}, {UHWPackFire::StaticClass(), 2, 1, {FIntPoint(3,0)}}, {UHWMortar::StaticClass(), 4, 1, {FIntPoint(3,0)}}, {UHWReface::StaticClass(), 3, 3, {FIntPoint(2,1), FIntPoint(4,1)}}, {UHWGlazing::StaticClass(), 1, 3, {FIntPoint(2,1)}}, {UHWFeedthrough::StaticClass(), 1, 4, {FIntPoint(1,3)}}, {UHWPorous::StaticClass(), 2, 5, {FIntPoint(1,4)}}, {UHWEvaporation::StaticClass(), 0, 5, {FIntPoint(1,4)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 6"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree6::StaticClass());
 if(!GetMutableDefault<UHWTree7>()->Layout(TEXT("Electrical Engineering"),TEXT("Wind capacitors, test contactors and commission traction drives."),TEXT("Fittingtable"),{{UHWThinStrip::StaticClass(), 3, 0, {}}, {UHWLacquer::StaticClass(), 2, 1, {FIntPoint(3,0)}}, {UHWArcBreak::StaticClass(), 4, 1, {FIntPoint(3,0)}}, {UHWSequencing::StaticClass(), 4, 2, {FIntPoint(4,1)}}, {UHWWinding::StaticClass(), 2, 2, {FIntPoint(2,1)}}, {UHWSwitchgear::StaticClass(), 3, 4, {FIntPoint(2,2), FIntPoint(4,2)}}, {UHWTraction::StaticClass(), 2, 5, {FIntPoint(3,4)}}, {UHWOilFilm::StaticClass(), 1, 4, {FIntPoint(2,2)}}, {UHWBusbars::StaticClass(), 4, 5, {FIntPoint(3,4)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 7"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree7::StaticClass());
 if(!GetMutableDefault<UHWTree8>()->Layout(TEXT("Vacuum Systems"),TEXT("Hold a vacuum, coat precision optics and analyse the light from a sample."),TEXT("Cleanbench"),{{UHWFormSeal::StaticClass(), 3, 0, {}}, {UHWPump::StaticClass(), 2, 1, {FIntPoint(3,0)}}, {UHWWindow::StaticClass(), 4, 1, {FIntPoint(3,0)}}, {UHWTrap::StaticClass(), 2, 2, {FIntPoint(2,1)}}, {UHWOpticalTools::StaticClass(), 4, 2, {FIntPoint(4,1)}}, {UHWCoating::StaticClass(), 3, 4, {FIntPoint(2,2), FIntPoint(4,2)}}, {UHWEmission::StaticClass(), 6, 0, {}}, {UHWOpticalSort::StaticClass(), 6, 1, {FIntPoint(6,0)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 8"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree8::StaticClass());
 if(!GetMutableDefault<UHWTree9>()->Layout(TEXT("Mineral Dressing"),TEXT("Field metallurgy, General metalworking, Dry mineral recovery, Tin and bearing bronze."),TEXT("Shaker"),{{UHWDPMField::StaticClass(), 3, 0, {}}, {UHWDPMWorkshop::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWDPMSort::StaticClass(), 3, 2, {FIntPoint(3,1)}}, {UHWDPMTin::StaticClass(), 3, 3, {FIntPoint(3,2)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 9"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree9::StaticClass());
 if(!GetMutableDefault<UHWTree10>()->Layout(TEXT("Steelworks"),TEXT("Workshop steel, Integrated ironworks, Rail and heavy forgings, Oxygen steelmaking."),TEXT("Rollstand"),{{UHWDPMSteel::StaticClass(), 3, 0, {}}, {UHWDPMFurnace::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWDPMHeavy::StaticClass(), 3, 2, {FIntPoint(3,1)}}, {UHWDPMOxygen::StaticClass(), 3, 3, {FIntPoint(3,2)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 10"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree10::StaticClass());
 if(!GetMutableDefault<UHWTree11>()->Layout(TEXT("Building Materials"),TEXT("Lime and fired clay, Cement works, District glassworks, Glass fibre and conductor finishes."),TEXT("Kiln"),{{UHWDPMLime::StaticClass(), 3, 0, {}}, {UHWDPMCement::StaticClass(), 2, 1, {FIntPoint(3,0)}}, {UHWDPMGlass::StaticClass(), 4, 1, {FIntPoint(3,0)}}, {UHWDPMFibre::StaticClass(), 3, 3, {FIntPoint(4,1), FIntPoint(2,1)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 11"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree11::StaticClass());
 if(!GetMutableDefault<UHWTree12>()->Layout(TEXT("Forest Products"),TEXT("Field fuel and fibre, Cultivated fibre and timber, Pulp and paper, Forest resins and insulation, Chemical pulp recovery."),TEXT("Cylindermill"),{{UHWDPCField::StaticClass(), 3, 0, {}}, {UHWDPCGrow::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWDPCPaper::StaticClass(), 3, 2, {FIntPoint(3,1)}}, {UHWDPCResin::StaticClass(), 3, 3, {FIntPoint(3,2)}}, {UHWDPCPulping::StaticClass(), 3, 4, {FIntPoint(3,3)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 12"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree12::StaticClass());
 if(!GetMutableDefault<UHWTree13>()->Layout(TEXT("Water Treatment"),TEXT("Process water and filter media, Boiler feed preparation, Brine concentration, Brine electrochemistry."),TEXT("Settler"),{{UHWDPCWater::StaticClass(), 3, 0, {}}, {UHWDPCBoilerFeed::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWDPCBrine::StaticClass(), 3, 2, {FIntPoint(3,1)}}, {UHWDPCAlkali::StaticClass(), 3, 3, {FIntPoint(3,2)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 13"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree13::StaticClass());
 if(!GetMutableDefault<UHWTree14>()->Layout(TEXT("Smelting and Chemicals"),TEXT("Coke and tar recovery, District copper smelting, Sulfur gas and mineral acids, Petroleum fractions, Industrial polymers."),TEXT("Reactor"),{{UHWDPCCarbon::StaticClass(), 3, 0, {}}, {UHWDPMCopper::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWDPCAcid::StaticClass(), 3, 2, {FIntPoint(3,1)}}, {UHWDPCOil::StaticClass(), 3, 3, {FIntPoint(3,2)}}, {UHWDPCPolymer::StaticClass(), 3, 4, {FIntPoint(3,3)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 14"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree14::StaticClass());
 if(!GetMutableDefault<UHWTree15>()->Layout(TEXT("Instrumentation"),TEXT("Field instruments, Coils and contacts, Process instruments, Industrial distribution, Laminated circuits."),TEXT("Cleanbench"),{{UHWDPAField::StaticClass(), 3, 0, {}}, {UHWDPAControls::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWDPAInstruments::StaticClass(), 3, 2, {FIntPoint(3,1)}}, {UHWDPASwitchgear::StaticClass(), 3, 3, {FIntPoint(3,2)}}, {UHWDPALaminate::StaticClass(), 3, 4, {FIntPoint(3,3)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 15"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree15::StaticClass());
 if(!GetMutableDefault<UHWTree16>()->Layout(TEXT("Site Engineering"),TEXT("Field utilities, Pumped utilities, Steam plant, District freight, Load qualification, Thermal and drive qualification."),TEXT("Gantry"),{{UHWDPUField::StaticClass(), 3, 0, {}}, {UHWDPUWater::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWDPUSteam::StaticClass(), 3, 2, {FIntPoint(3,1)}}, {UHWDPUFreight::StaticClass(), 3, 3, {FIntPoint(3,2)}}, {UHWDPAAssembly1::StaticClass(), 3, 4, {FIntPoint(3,3)}}, {UHWDPAAssembly2::StaticClass(), 3, 5, {FIntPoint(3,4)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 16"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree16::StaticClass());
 if(!GetMutableDefault<UHWTree17>()->Layout(TEXT("Heat and Gas"),TEXT("Condensing power, Regional heat supply, Small industrial gas supply."),TEXT("Boiler"),{{UHWDPUCooling::StaticClass(), 3, 0, {}}, {UHWDPUHeat::StaticClass(), 3, 1, {FIntPoint(3,0)}}, {UHWDPUSwing::StaticClass(), 3, 2, {FIntPoint(3,1)}}})){UE_LOG(LogHighwater,Error,TEXT("Cannot populate tree 17"));return;}
 Registry->RegisterResearchTree(TEXT("Highwater"),UHWTree17::StaticClass());
 AdaptPhase(1,TEXT("Load handling"),{FItemAmount(UFPProduct_SpaceElevatorPart_1::StaticClass(),50), FItemAmount(UFPMaterial_Cablehoist::StaticClass(),20), FItemAmount(UFPMaterial_Sumppack::StaticClass(),10), FItemAmount(UFPMaterial_DPBackfill::StaticClass(),24), FItemAmount(UFPMaterial_DPRebar::StaticClass(),30)});
 AdaptPhase(2,TEXT("Grid connection"),{FItemAmount(UFPProduct_SpaceElevatorPart_2::StaticClass(),250), FItemAmount(UFPProduct_SpaceElevatorPart_3::StaticClass(),100), FItemAmount(UFPMaterial_Poweredwinch::StaticClass(),40), FItemAmount(UFPMaterial_Switchblock::StaticClass(),80), FItemAmount(UFPMaterial_LeafChain::StaticClass(),40), FItemAmount(UFPMaterial_DPLoadHandlingModule::StaticClass(),10), FItemAmount(UFPMaterial_DPUtilityKit::StaticClass(),10), FItemAmount(UFPMaterial_DPSiteHoist::StaticClass(),2)});
 AdaptPhase(3,TEXT("Freight terminals"),{FItemAmount(UFPProduct_SpaceElevatorPart_4::StaticClass(),100), FItemAmount(UFPProduct_SpaceElevatorPart_5::StaticClass(),50), FItemAmount(UFPMaterial_Tractionunit::StaticClass(),30), FItemAmount(UFPMaterial_Surveyroll::StaticClass(),120), FItemAmount(UFPMaterial_Cubicle::StaticClass(),20), FItemAmount(UFPMaterial_DPSteamLocomotive::StaticClass(),2), FItemAmount(UFPMaterial_DPHopperWagon::StaticClass(),6), FItemAmount(UFPMaterial_DPFreightTruck::StaticClass(),4), FItemAmount(UFPMaterial_DPAutomatedLoadModule::StaticClass(),20)});
 AdaptPhase(4,TEXT("Orbital assembly"),{FItemAmount(UFPProduct_SpaceElevatorPart_6::StaticClass(),200), FItemAmount(UFPProduct_SpaceElevatorPart_7::StaticClass(),80), FItemAmount(UFPProduct_SpaceElevatorPart_8::StaticClass(),50), FItemAmount(UFPProduct_SpaceElevatorPart_9::StaticClass(),40), FItemAmount(UFPMaterial_Linecondenser::StaticClass(),24), FItemAmount(UFPMaterial_BackingPump::StaticClass(),8), FItemAmount(UFPMaterial_Viewport::StaticClass(),24), FItemAmount(UFPMaterial_DPIndustrialBeltSection::StaticClass(),30), FItemAmount(UFPMaterial_DPTankWagon::StaticClass(),6)});
 AdaptPhase(5,TEXT("Project Assembly"),{FItemAmount(UFPProduct_SpaceElevatorPart_10::StaticClass(),120), FItemAmount(UFPProduct_SpaceElevatorPart_11::StaticClass(),60), FItemAmount(UFPProduct_SpaceElevatorPart_12::StaticClass(),100), FItemAmount(UFPMaterial_Cloudengine::StaticClass(),24), FItemAmount(UFPMaterial_Spectrometer::StaticClass(),12), FItemAmount(UFPMaterial_Assay::StaticClass(),60), FItemAmount(UFPMaterial_DPGlassFibre::StaticClass(),100), FItemAmount(UFPMaterial_DPHose::StaticClass(),40), FItemAmount(UFPMaterial_DPThermalSkid::StaticClass(),20)});
 bReady=Original.Num()==5;
 UE_LOG(LogHighwater,Display,TEXT("Loaded 838 processes, 83 plants, 161 schematics and %d orders"),Original.Num());
}
void UHighwaterWorld::SelfCheck()
{
 int32 Failures=CheckRadio();
 if(GetMutableDefault<UHWMakeCrush>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLeantin>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGravitysplit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRecoveredtin>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRichironsmelt>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiquidiron>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeContinuousiron>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSheet>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChannel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTube>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSpindle>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGear>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFlywheel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCasing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSpring>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGauze>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRivets>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTrestle>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDrum>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCheckvalve>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftpump>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCablehoist>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSumppack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBronze>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBearingset>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCoil>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRibbon>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeContact>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSwitchblock>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeEscapement>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldcage>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGovernor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePoweredwinch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeClinker>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGastopup>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeInsulator>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePressurebed>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMotor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeValvechest>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeManifold>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTripplate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTriprelay>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCompressor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTractionunit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMineralpulp>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCardstock>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFelt>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSurveyroll>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOilsplit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCoolant>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSeal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSightglass>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSightpack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeJacket>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeHeatstack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeColdhead>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLinecondenser>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAlumina>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAluminium>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSteel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSlewring>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWafer>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePotting>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeServoboard>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePrism>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeServodrive>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSlewframe>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTrimvane>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSkyrudder>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCloudlouvre>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCloudengine>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFoldedcasing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSeamedtube>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeContactspring>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePlatedcontacts>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCeramicbearing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGlazedswitch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChannelbed>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeInertiamotor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAircooledglass>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOilcoolant>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFramedprism>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSteelspar>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFeltwoundcage>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePrintedrelay>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldsurvey>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDecodesurvey>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePublishatlas>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCassiteritereduction>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFillerrecovery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFilledpressurebed>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMistcollection>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePackHoistcrate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOpenHoistcrate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePackCompressorskid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOpenCompressorskid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMakegauge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeInspectgauge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCertifysurvey>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeParallelinspection>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCarbonatedConcrete>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCokeClinker>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePaperCircuitBoard>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeImpregnatedFelt>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePleatedFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeInsulatedStator>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWeldedHeavyFrame>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCratedWinches>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSkidTraction>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFilledCanister>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLightOilCoking>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBlendedFuel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeResinExtraction>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRubberCompounding>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSwitchLimiter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRelayConnector>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRegulatedCrystal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSurveyRadio>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOpticalComputer>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBrazedHeatSink>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeJacketCooling>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeNitrogenColdHead>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTestedManifold>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSilicaRecovery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCalcinedAluminum>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCooledBattery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRingFrame>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePrintedServo>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePrecisionDrive>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDieCut>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChargeDie>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStampGears>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDressDie>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDiamondDress>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBendTray>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTurnRace>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAlloyRace>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLoadTray>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeImmerse>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSaltRoast>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePermeable>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSintered>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCopperSeal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOakum>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBraid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFibreBraid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMaintenance>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWetCopper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFilterPress>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePackFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStripFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSaltLeach>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSaltResin>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSaltAcid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAnodeStack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeNewCell>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChargeCell>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFitCore>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeElectroMotor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWetBattery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRelayRack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGasketTank>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePaperSpacer>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWindCore>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCableReel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBeltBush>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeClayForm>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGauzeSieve>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTinSolder>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSpunSpring>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStampedCase>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSinterRing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePorcelainLiner>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDepositGlass>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeShredRag>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBypassPulp>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeEncasedPressure>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCastPin>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePierce>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeUpset>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBlankRod>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeShim>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStackedPlate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeHotRoll>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSkelp>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRemelt>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOxideCement>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFerriteBake>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDirectFerrite>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMagnetise>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeScrapLath>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRoughShaft>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeHone>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePowderBearing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeToolGrind>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMountBroach>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDrawShaft>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWetGrind>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeReface>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBearingBlend>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAlloyBearing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCastRace>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeJournal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWheelForge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWindRotor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMagneticMotor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMachineOil>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCutBearing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCutGear>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCutAxle>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSettle>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBrakeFuel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDegrease>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeExtrude>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeInverterModule>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCompactInverter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLapPad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGlassCast>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGlassPreform>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCutLens>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLapLens>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeUsedPad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSplitPad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOpticalGauge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeScreenCoal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBakeCoke>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFiredConcrete>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTarRecovery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSoftPitch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePetroleumPitch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLampblack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePressFines>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWashFines>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePressCarbon>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGraphitise>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBrushPair>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiningBrick>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBauxiteBrick>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGraphiteLining>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSteamCarbon>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCarbonPolish>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCleanTar>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSteamStrip>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBreakCarbon>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePackCatalyst>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCrackResidue>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCrackTar>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWashCatalyst>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStripCatalyst>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTyreRubber>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCreosoteResin>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCarbonCanister>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeThermalFiller>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBrineLeach>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLimeBurn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChlorAlkali>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSetRetarder>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBleachScrub>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAlkaliConcrete>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLaminatePress>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFreshBath>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePanelEtching>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStripCopper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCopperPress>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCopperInk>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBathReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFilmCoat>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFilmEtching>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSolventCut>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFilterPaper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCarbonFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWaferPolish>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSolventReclaim>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSolventKiln>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSolventStill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOilSolvent>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBayerCharge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBayerReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBayerCement>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDesilicate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBauxiteScrub>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBleachedStock>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSulfurScrub>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSpentWash>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFlexConnector>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePhotoLimiter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePhotoServo>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMeal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWireRod>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFormCore>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCartridge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSkid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePackBeltLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeEmptyBeltLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePackGridLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeEmptyGridLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePackTrussLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeEmptyTrussLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFeedWater>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFeedHeat>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCutCrude>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBeads>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLatex>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeIdlerTrain>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTapCabinet>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTruss>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCoilHeat>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRaffinate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeQuartzSaw>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCopperLap>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFormJacket>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMineIron>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMineCopper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMineStone>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMineCoal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMineQuartz>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMineBauxite>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCoalSteam>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCokeSteam>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePetcokeSteam>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeExpandSteam>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRecoverWater>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAshCement>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeYardIdlers>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeYardTerminals>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeYardGirders>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCureAsh>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCastPanel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRimTurn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStrand>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeHangSkip>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftIronLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftIronReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftCopperLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftCopperReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftCoalLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftCoalReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftStoneLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftStoneReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftAshLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftAshReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftPanelsLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftPanelsReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftSteelLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftSteelReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftQuartzLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftQuartzReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftBauxiteLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftBauxiteReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftIdlersLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftIdlersReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftElectricalLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftElectricalReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftGirdersLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLiftGirdersReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeElutriate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePressBrick>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFireBrick>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBuildCase>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSealCase>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeShakeOut>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeReline>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAshBrick>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePatch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRefacePair>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGrog>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGlazeMill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePorcelainFire>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeInsert>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBedFire>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePorousFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePinLinks>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChainSkip>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChainWinch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePinTest>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePinGovernor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePinKit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGrowBed>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSoften>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRechargeBed>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCrystallise>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSaltReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAshless>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeClayReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGypsumReturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeInterlocked>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRollFoil>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCastFoil>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMakeVarnish>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCoatStock>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeArcSwitch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSpiralWind>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCloseCan>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBreakerPanel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSpeedDrive>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFilmWind>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWetCan>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBusTap>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBusSwitch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeHydroform>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVacPump>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSealGlass>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTrapVapour>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMountBlank>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChamber>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeChargeChamber>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeReleaseMirrors>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSpectrum>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMirrorDrive>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSpectralTest>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFireCup>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSource>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGetterStack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGetterCharge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeReturnGetter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCleanGetter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSliceTest>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOptRef>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMeasure>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCertifiedSteel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGrade>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAcceptance>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCopperBreak>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeQuartzBreak>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSulfurBreak>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGoldBreak>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVioletBreak>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBauxiteScreen>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGreenWash>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeScreenIron>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWindSand>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePanTin>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeQuartzSort>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRoastMatte>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCleanCopper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeKilnFlux>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFireLiner>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeLinerReclaim>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCableEnds>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTieLoom>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBackplaneFrame>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCutCore>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMountSection>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeReadCore>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeIndexJig>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTracePattern>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakePhotoPattern>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeJigGear>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRackRewire>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGoldWash>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRedox>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCoreRead>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCopperTubeDraw>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWeaveCopper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSolderCast>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStampContacts>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeReturnTrim>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeScrapSolder>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSolderLeads>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeShieldLoom>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCoiledJacket>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSolderBoard>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBlowMatte>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBreakTap>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSlagGrit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSlagConcrete>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeScrubOffgas>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOffgasAcid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAnodeCast>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCathodePlate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStripRack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAnodeRecovery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCathodeRod>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCathodeFoil>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI02>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI03>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI04>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI05>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI06>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI07>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI08>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI09>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI10>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI11>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI12>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI13>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI14>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI15>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI16>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI17>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI18>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI19>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI20>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI21>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI22>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI23>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI24>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI25>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI26>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC01>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC02>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC03>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC04>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC05>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC05a>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC06>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC07>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC08>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC09>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC10>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMC11>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT01>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT02>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT03>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT04>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT05>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT06>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT07>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT08>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMT09>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML01>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML02>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML03>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML04>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML05>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML06>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML07>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML08>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML09>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML10>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML11>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML12>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML13>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML14>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML15>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML16>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML17>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMK01>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMK02>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMK03>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMK04>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMK05>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMK06>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMK07>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMK08>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ01>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ02>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ03>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ04>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ05>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ06>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ07>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ08>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ09>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMQ10>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMP01>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPML18>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI29>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPMI30>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCFieldWood>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCFieldFibre>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCharcoal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCoal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSulfur>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCompost>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCStartCompost>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCTrees>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCFibreCrop>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCOilCrop>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSeedOil>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSeedCompost>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCPlantLube>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCPacking>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCGreenCompost>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCloth>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCScrapCompost>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCPulpSimple>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCPaper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCWaterFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCClothWash>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSludgePress>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCWaterPurge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCPotash>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCoke>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCokeFinish>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCActivatedCarbon>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCGasClean>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCTarDistill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCTarHeat>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCreosote>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCPitchCoat>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCLightFuel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCHeavyHeat>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCPhenolResin>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSulfurGas>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCGasAcid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCGasScrub>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCGypsum>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCAcidNeutral>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCWoodResin>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCTurpentine>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCFibreGrade>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCShortPulp>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCInsulationPaper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCoatedPaper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCLongFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCRope>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCBrineConcentrate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSalt>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCBrinePurge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCWoodChip>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCKraft>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCWhiteLiquorStart>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCLiquorRecovery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCRecaustic>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCLimeMud>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCBoilerDistill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCondensate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCDesalt>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCDistill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCOilyWater>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCDiesel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCLube>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCrack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCGasSteam>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCNaphthaFuel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCAlkali>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCHypochlorite>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCTertiaryWater>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCChlorineCapture>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSoda>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCDesiccant>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCDesiccantRegen>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSaltDust>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCPlastic>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCEpoxy>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCRubber>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCarbonBlack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSeals>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCRubberReclaim>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSolvent>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCCoolant>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCSolventReclaim>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCOilReclaim>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPACompass>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPARepairKit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAWoundCoil>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAContact>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPARelay>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAMotor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPARelayPanel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAPressureGauge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAThermostat>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAInsulatedCoil>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAInstrument>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPABreaker>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPASwitchPanel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAAlternator>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPATripUnit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAFreightRelay>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPACladPanel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAEtchPanel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAEtchantRecovery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAEtchantRinse>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAEtchSludge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAResistor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAPaperCapacitor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAControlBoard>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPATensionMember>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAHandlingFrame>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAHoistAssembly>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPALoadModule>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAThermalSkid>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPAAutomatedLoad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUAir>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUHeatstart>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUExhaustvent>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUBoilercoke>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUBoilergas>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUCondenser>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUCondensate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUTower>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUBlowdown>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUDrycooling>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUSwing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUWirerope>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUBearingtest>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPULiningreturn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUDesiccantuse>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUPump>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUValve>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUHose>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUPallet>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUFrame>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUDrum>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUAciddrum>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUAcidunload>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUCablecarrier>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPURope>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUTire>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUTrackbelt>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUSteelbelt>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUPipesection>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUCablesupport>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPURailassembly>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUAxleassembly>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUTruck>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUTractor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUTrailer>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUDeck>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUSmallengine>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUDieselengine>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUGearbox>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUSteamloco>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUWagon>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUTankwagon>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUStructure>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUPrefab>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUUtilitykit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUSitehoist>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUSurveytools>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUPpe>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUAirfilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUCondensateearly>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUMineralfill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUSeedstore>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUSeedunpack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUFibreseedstore>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUFibreseedunpack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPURoadwheel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPUBoilercoal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPLEnamelledwindings>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPLSodaglass>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBAggregateroad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBChalkroad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHandrod>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHandwire>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBPropagateTree>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBPropagateFibre>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBRivetedpump>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBAlkalineutralise>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBSodaneutralise>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBBackfillroad>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBSteamdump>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHeatPropylene>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHeatEthylene>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHeatButadiene>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHeatTurpentine>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHeatCreosote>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHeatPhenol>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHeatPitch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBHeatLiquidFuel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBDewater>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPHx>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPCarbonation>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPBlanket>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPPneumatic>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPComposite>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPFoundations>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPTrack>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPPanel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPDrain>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPReworkSludge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPReworkScale>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPReworkWaste>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPReworkFill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPReworkCloth>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDPReworkSlab>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeStarterScreen>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeDryMix>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFineMix>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSeedMealEarly>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFibreMealEarly>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAshFill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSlagBase>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBaseMix>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeReturnBar>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeWireEnds>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeShortFilter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeOilPolish>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGiltContact>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGritMix>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMatteCampaign>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeCopperRecovery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeRecoveredBar>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTinStarter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTinBatch>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeTinnedWire>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGradedSand>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSectionStandard>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeSortedCharge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeClothCartridge>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeGritBond>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBlendedBinder>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeMineVein>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinSand>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinSplit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinLead>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinZinc>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinBrass>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinValve>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinShell>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinContact>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinBallast>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinHoist>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinPanel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinLiner>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinScreen>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinMirror>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeVeinSlime>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeBearingInspect>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeAxleMatched>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldCrush>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldCopperBreak>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldMeal>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldCutCore>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldSheet>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldChannel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldSpindle>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldGear>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldFlywheel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldRivets>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldWireRod>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldIron>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldCopper>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldBar>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldPlate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldWire>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldCable>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldMix>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldBlankPlate>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldOrder>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldTools>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldDPARepairKit>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldDPUSurveytools>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldGritBond>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWMakeFieldGauze>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceBreaker>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceHearth>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceRollstand>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceToolbench>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceFittingtable>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceShaker>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceAlloypot>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceKiln>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceGantry>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceMelttower>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceCastingwheel>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceStill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceMixer>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceCleanbench>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceWetassembly>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceWashdeck>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceCylindermill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceRidgeRotor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceHighMast>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceSettler>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlacePreheater>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceFractionator>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceReactor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceFiller>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceOilMill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceAccelerator>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceTransmuter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceImprinter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceMineHead>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceBoiler>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceSteamTurbine>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceRopeway>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPMechanicalAssembler>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPBlastFurnace>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPSteelConverter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPForgingHammer>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPWheelLathe>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPMatteSmelter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPCopperConverter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPContinuousCaster>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPLimeSlaker>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPClinkerCooler>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPCementMill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPPrecastBed>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPSlagGranulator>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPTunnelKiln>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPGlassFurnace>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPFloatBath>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPAnnealingLehr>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPFibreBushing>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPTimberSplitter>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPPropagationNursery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPPaperMill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPFilterPress>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPSettlingTank>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPCokeOvenBattery>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPGasScrubber>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPTarStill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPRecoveryBoiler>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPProcessReactor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPAcidPlant>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPSolventStill>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPFibreGrader>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPPulpDigester>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPFeedHeater>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPFractionatingColumn>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPRubberCalender>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPCoilWinder>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPPrecisionAssembler>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPCalibrationBench>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPEtchingLine>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPElectrolyticRecoveryCell>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPAirCompressor>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPAirCondenser>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPSurfaceCondenser>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPCoolingTower>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPPressureSwingSeparator>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPWorkshopBench>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPTransportWorkshop>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceDPRailServiceDepot>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceFieldCrusher>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceFieldFurnace>()->GetProducts().IsEmpty())++Failures;
 if(GetMutableDefault<UHWPlaceFieldPress>()->GetProducts().IsEmpty())++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Crush.SM_P_V3_Crush")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Iron.SM_P_V3_Iron")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Tin.SM_P_V3_Tin")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Richiron.SM_P_V3_Richiron")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Tinfines.SM_P_V3_Tinfines")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Liquidiron.SM_P_V3_Liquidiron")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Sheet.SM_P_V3_Sheet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Channel.SM_P_V3_Channel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Tube.SM_P_V3_Tube")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Spindle.SM_P_V3_Spindle")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Gear.SM_P_V3_Gear")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Flywheel.SM_P_V3_Flywheel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Casing.SM_P_V3_Casing")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Spring.SM_P_V3_Spring")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Gauze.SM_P_V3_Gauze")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Rivets.SM_P_V3_Rivets")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Trestle.SM_P_V3_Trestle")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Drum.SM_P_V3_Drum")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Checkvalve.SM_P_V3_Checkvalve")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Liftpump.SM_P_V3_Liftpump")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Cablehoist.SM_P_V3_Cablehoist")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Sumppack.SM_P_V3_Sumppack")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Copper.SM_P_V3_Copper")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Bronze.SM_P_V3_Bronze")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Bearingset.SM_P_V3_Bearingset")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Coil.SM_P_V3_Coil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Ribbon.SM_P_V3_Ribbon")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Contact.SM_P_V3_Contact")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Switchblock.SM_P_V3_Switchblock")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Escapement.SM_P_V3_Escapement")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Fieldcage.SM_P_V3_Fieldcage")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Governor.SM_P_V3_Governor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Poweredwinch.SM_P_V3_Poweredwinch")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Clinker.SM_P_V3_Clinker")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Kilngas.SM_P_V3_Kilngas")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Insulator.SM_P_V3_Insulator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Pressurebed.SM_P_V3_Pressurebed")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Motor.SM_P_V3_Motor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Valvechest.SM_P_V3_Valvechest")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Manifold.SM_P_V3_Manifold")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Tripplate.SM_P_V3_Tripplate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Triprelay.SM_P_V3_Triprelay")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Compressor.SM_P_V3_Compressor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Tractionunit.SM_P_V3_Tractionunit")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Mineralpulp.SM_P_V3_Mineralpulp")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Cardstock.SM_P_V3_Cardstock")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Felt.SM_P_V3_Felt")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Surveyroll.SM_P_V3_Surveyroll")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Resin.SM_P_V3_Resin")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Lightoil.SM_P_V3_Lightoil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Coolant.SM_P_V3_Coolant")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Seal.SM_P_V3_Seal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Sightglass.SM_P_V3_Sightglass")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Sightpack.SM_P_V3_Sightpack")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Jacket.SM_P_V3_Jacket")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Heatstack.SM_P_V3_Heatstack")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Coldhead.SM_P_V3_Coldhead")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Linecondenser.SM_P_V3_Linecondenser")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Alumina.SM_P_V3_Alumina")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Redsand.SM_P_V3_Redsand")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Aluminium.SM_P_V3_Aluminium")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Steel.SM_P_V3_Steel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Slewring.SM_P_V3_Slewring")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Wafer.SM_P_V3_Wafer")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Potting.SM_P_V3_Potting")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Servoboard.SM_P_V3_Servoboard")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Prism.SM_P_V3_Prism")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Servodrive.SM_P_V3_Servodrive")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Slewframe.SM_P_V3_Slewframe")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Trimvane.SM_P_V3_Trimvane")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Skyrudder.SM_P_V3_Skyrudder")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Cloudlouvre.SM_P_V3_Cloudlouvre")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Cloudengine.SM_P_V3_Cloudengine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Surveystamp.SM_P_V3_Surveystamp")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Cassiterite.SM_P_V3_Cassiterite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Mineralfiller.SM_P_V3_Mineralfiller")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Hoistcrate.SM_P_V3_Hoistcrate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Compressorskid.SM_P_V3_Compressorskid")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Gauge.SM_P_V3_Gauge")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Testrecord.SM_P_V3_Testrecord")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Die.SM_P_V3_Die")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_WornDie.SM_P_V3_WornDie")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_PressKit.SM_P_V3_PressKit")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_BearingBlank.SM_P_V3_BearingBlank")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_BearingTray.SM_P_V3_BearingTray")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_EmptyTray.SM_P_V3_EmptyTray")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_FilterFrame.SM_P_V3_FilterFrame")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_LoadedFilter.SM_P_V3_LoadedFilter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_FilterCake.SM_P_V3_FilterCake")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CeramicBed.SM_P_V3_CeramicBed")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CopperSludge.SM_P_V3_CopperSludge")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_MineralSalt.SM_P_V3_MineralSalt")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_PackingRing.SM_P_V3_PackingRing")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_ServiceKit.SM_P_V3_ServiceKit")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CellStack.SM_P_V3_CellStack")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentCell.SM_P_V3_SpentCell")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_ChargedCell.SM_P_V3_ChargedCell")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_RotorCore.SM_P_V3_RotorCore")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Strap.SM_P_V3_Strap")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SlugBlank.SM_P_V3_SlugBlank")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Slab.SM_P_V3_Slab")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_MillScale.SM_P_V3_MillScale")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_StripCoil.SM_P_V3_StripCoil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Scrap.SM_P_V3_Scrap")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_GrindingWheel.SM_P_V3_GrindingWheel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Broach.SM_P_V3_Broach")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_LoadedBroach.SM_P_V3_LoadedBroach")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DullBroach.SM_P_V3_DullBroach")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Grindings.SM_P_V3_Grindings")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DriveShaft.SM_P_V3_DriveShaft")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Axlebox.SM_P_V3_Axlebox")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Wheelset.SM_P_V3_Wheelset")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Ferrite.SM_P_V3_Ferrite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Magnet.SM_P_V3_Magnet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_RotorStack.SM_P_V3_RotorStack")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_PolishingPad.SM_P_V3_PolishingPad")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentPad.SM_P_V3_SpentPad")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OpticalFlat.SM_P_V3_OpticalFlat")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_LensBlank.SM_P_V3_LensBlank")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Interferometer.SM_P_V3_Interferometer")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Inverter.SM_P_V3_Inverter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_BearingSteel.SM_P_V3_BearingSteel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Emulsion.SM_P_V3_Emulsion")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SumpOil.SM_P_V3_SumpOil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CokingCoal.SM_P_V3_CokingCoal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CoalFines.SM_P_V3_CoalFines")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Coke.SM_P_V3_Coke")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CoalTar.SM_P_V3_CoalTar")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Creosote.SM_P_V3_Creosote")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Pitch.SM_P_V3_Pitch")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CarbonBlack.SM_P_V3_CarbonBlack")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CarbonBlock.SM_P_V3_CarbonBlock")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_GraphiteRod.SM_P_V3_GraphiteRod")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CarbonBrush.SM_P_V3_CarbonBrush")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Refractory.SM_P_V3_Refractory")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_ActivatedCarbon.SM_P_V3_ActivatedCarbon")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Catalyst.SM_P_V3_Catalyst")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentCatalyst.SM_P_V3_SpentCatalyst")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentFilter.SM_P_V3_SpentFilter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Brine.SM_P_V3_Brine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Caustic.SM_P_V3_Caustic")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Solvent.SM_P_V3_Solvent")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentSolvent.SM_P_V3_SpentSolvent")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Etchant.SM_P_V3_Etchant")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentEtchant.SM_P_V3_SpentEtchant")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DigestLiquor.SM_P_V3_DigestLiquor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentLiquor.SM_P_V3_SpentLiquor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Quicklime.SM_P_V3_Quicklime")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Bleach.SM_P_V3_Bleach")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Gypsum.SM_P_V3_Gypsum")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CopperFlake.SM_P_V3_CopperFlake")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Laminate.SM_P_V3_Laminate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_EtchedPanel.SM_P_V3_EtchedPanel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_MaskFilm.SM_P_V3_MaskFilm")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CleanWafer.SM_P_V3_CleanWafer")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_FilterMedia.SM_P_V3_FilterMedia")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DryCrude.SM_P_V3_DryCrude")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_HotCrude.SM_P_V3_HotCrude")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Naphtha.SM_P_V3_Naphtha")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Pellet.SM_P_V3_Pellet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Gum.SM_P_V3_Gum")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Idler.SM_P_V3_Idler")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_TapBox.SM_P_V3_TapBox")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Girder.SM_P_V3_Girder")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Pallet.SM_P_V3_Pallet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_BeltLoad.SM_P_V3_BeltLoad")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_GridLoad.SM_P_V3_GridLoad")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_TrussLoad.SM_P_V3_TrussLoad")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_LimeMeal.SM_P_V3_LimeMeal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuRod.SM_P_V3_CuRod")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Armoured.SM_P_V3_Armoured")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Turbine.SM_P_V3_Turbine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Steam.SM_P_V3_Steam")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Condensate.SM_P_V3_Condensate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_FlyAsh.SM_P_V3_FlyAsh")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_AshBinder.SM_P_V3_AshBinder")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DeckPanel.SM_P_V3_DeckPanel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Sheave.SM_P_V3_Sheave")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_HaulRope.SM_P_V3_HaulRope")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_HaulSkip.SM_P_V3_HaulSkip")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Clay.SM_P_V3_Clay")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Greenware.SM_P_V3_Greenware")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Fireclay.SM_P_V3_Fireclay")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Saggar.SM_P_V3_Saggar")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_HotCase.SM_P_V3_HotCase")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentCase.SM_P_V3_SpentCase")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_HardenedPin.SM_P_V3_HardenedPin")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_LeafChain.SM_P_V3_LeafChain")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Zeolite.SM_P_V3_Zeolite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_WetZeolite.SM_P_V3_WetZeolite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SoftWater.SM_P_V3_SoftWater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_BitterWater.SM_P_V3_BitterWater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SaltBlock.SM_P_V3_SaltBlock")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Glaze.SM_P_V3_Glaze")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Porcelain.SM_P_V3_Porcelain")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Bushing.SM_P_V3_Bushing")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Foil.SM_P_V3_Foil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Varnish.SM_P_V3_Varnish")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Dielectric.SM_P_V3_Dielectric")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_WoundFoil.SM_P_V3_WoundFoil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Capacitor.SM_P_V3_Capacitor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Contactor.SM_P_V3_Contactor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Cubicle.SM_P_V3_Cubicle")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DrivePack.SM_P_V3_DrivePack")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Bellows.SM_P_V3_Bellows")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_BackingPump.SM_P_V3_BackingPump")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Viewport.SM_P_V3_Viewport")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_ColdTrap.SM_P_V3_ColdTrap")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_VacuumBench.SM_P_V3_VacuumBench")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_MirrorBlank.SM_P_V3_MirrorBlank")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Mirror.SM_P_V3_Mirror")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Spectrometer.SM_P_V3_Spectrometer")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_LoadedChamber.SM_P_V3_LoadedChamber")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Getter.SM_P_V3_Getter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SpentGetter.SM_P_V3_SpentGetter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Crucible.SM_P_V3_Crucible")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Charge.SM_P_V3_Charge")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Sample.SM_P_V3_Sample")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Assay.SM_P_V3_Assay")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Standard.SM_P_V3_Standard")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Siderite.SM_P_V3_Siderite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Chalcopyrite.SM_P_V3_Chalcopyrite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Marl.SM_P_V3_Marl")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Shale.SM_P_V3_Shale")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Quartzite.SM_P_V3_Quartzite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Laterite.SM_P_V3_Laterite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Brimstone.SM_P_V3_Brimstone")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Auriferite.SM_P_V3_Auriferite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Breccia.SM_P_V3_Breccia")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Veinstone.SM_P_V3_Veinstone")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Grit.SM_P_V3_Grit")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Gangue.SM_P_V3_Gangue")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Flux.SM_P_V3_Flux")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_BlackSand.SM_P_V3_BlackSand")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CopperMatte.SM_P_V3_CopperMatte")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Liner.SM_P_V3_Liner")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Lead.SM_P_V3_Lead")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Loom.SM_P_V3_Loom")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Rack.SM_P_V3_Rack")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Core.SM_P_V3_Core")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Section.SM_P_V3_Section")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Log.SM_P_V3_Log")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Pattern.SM_P_V3_Pattern")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Jig.SM_P_V3_Jig")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuTube.SM_P_V3_CuTube")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuMesh.SM_P_V3_CuMesh")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SolderWire.SM_P_V3_SolderWire")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuTrim.SM_P_V3_CuTrim")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_ConverterTap.SM_P_V3_ConverterTap")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuSlag.SM_P_V3_CuSlag")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SmelterGas.SM_P_V3_SmelterGas")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuAnode.SM_P_V3_CuAnode")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuCathode.SM_P_V3_CuCathode")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuResidue.SM_P_V3_CuResidue")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_CuHarvest.SM_P_V3_CuHarvest")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCharcoal.SM_P_V3_DPCharcoal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPFurnaceSlag.SM_P_V3_DPFurnaceSlag")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPIronScrap.SM_P_V3_DPIronScrap")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPFoundrySand.SM_P_V3_DPFoundrySand")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSpentFoundrySand.SM_P_V3_DPSpentFoundrySand")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRebar.SM_P_V3_DPRebar")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPAggregate.SM_P_V3_DPAggregate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSteelPlate.SM_P_V3_DPSteelPlate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPigIron.SM_P_V3_DPPigIron")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCoalGas.SM_P_V3_DPCoalGas")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCompressedAir.SM_P_V3_DPCompressedAir")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPOxygen.SM_P_V3_DPOxygen")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRail.SM_P_V3_DPRail")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPAxle.SM_P_V3_DPAxle")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWheelBlank.SM_P_V3_DPWheelBlank")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRailwayWheel.SM_P_V3_DPRailwayWheel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPLubricatingOil.SM_P_V3_DPLubricatingOil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPBlisterCopper.SM_P_V3_DPBlisterCopper")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPEnamelledWire.SM_P_V3_DPEnamelledWire")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPBearingShell.SM_P_V3_DPBearingShell")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPBronzeSwarf.SM_P_V3_DPBronzeSwarf")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWornBearing.SM_P_V3_DPWornBearing")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHydratedLime.SM_P_V3_DPHydratedLime")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRawMeal.SM_P_V3_DPRawMeal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHotClinker.SM_P_V3_DPHotClinker")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCement.SM_P_V3_DPCement")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGranulatedSlag.SM_P_V3_DPGranulatedSlag")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPrecastSection.SM_P_V3_DPPrecastSection")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWasteWater.SM_P_V3_DPWasteWater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPBackfill.SM_P_V3_DPBackfill")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSulfur.SM_P_V3_DPSulfur")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPreparedClay.SM_P_V3_DPPreparedClay")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCeramic.SM_P_V3_DPCeramic")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPorcelainBody.SM_P_V3_DPPorcelainBody")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCeramicPipe.SM_P_V3_DPCeramicPipe")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSpentRefractory.SM_P_V3_DPSpentRefractory")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGrog.SM_P_V3_DPGrog")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGlass.SM_P_V3_DPGlass")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPotash.SM_P_V3_DPPotash")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPMoltenGlass.SM_P_V3_DPMoltenGlass")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHotGlass.SM_P_V3_DPHotGlass")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGlassTube.SM_P_V3_DPGlassTube")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCullet.SM_P_V3_DPCullet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPProcessWater.SM_P_V3_DPProcessWater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGlassFibre.SM_P_V3_DPGlassFibre")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPreciousConcentrate.SM_P_V3_DPPreciousConcentrate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSteelWire.SM_P_V3_DPSteelWire")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPressureShell.SM_P_V3_DPPressureShell")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWood.SM_P_V3_DPWood")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPTreeSeed.SM_P_V3_DPTreeSeed")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPFibre.SM_P_V3_DPFibre")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPFibreSeed.SM_P_V3_DPFibreSeed")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPAsh.SM_P_V3_DPAsh")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCoal.SM_P_V3_DPCoal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPBark.SM_P_V3_DPBark")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCompost.SM_P_V3_DPCompost")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGreenWaste.SM_P_V3_DPGreenWaste")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPOilSeed.SM_P_V3_DPOilSeed")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPVegetableOil.SM_P_V3_DPVegetableOil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSeedMeal.SM_P_V3_DPSeedMeal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPFilterCloth.SM_P_V3_DPFilterCloth")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPClothScrap.SM_P_V3_DPClothScrap")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPulp.SM_P_V3_DPPulp")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWaterSludge.SM_P_V3_DPWaterSludge")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSpentFilterCloth.SM_P_V3_DPSpentFilterCloth")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPContaminatedCloth.SM_P_V3_DPContaminatedCloth")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPMineralSludge.SM_P_V3_DPMineralSludge")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRawCoalGas.SM_P_V3_DPRawCoalGas")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCokeFines.SM_P_V3_DPCokeFines")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPhenol.SM_P_V3_DPPhenol")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHeavyOil.SM_P_V3_DPHeavyOil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPTreatedTimber.SM_P_V3_DPTreatedTimber")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWaterproofSheet.SM_P_V3_DPWaterproofSheet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPLiquidFuel.SM_P_V3_DPLiquidFuel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGypsumBoard.SM_P_V3_DPGypsumBoard")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPMetalSludge.SM_P_V3_DPMetalSludge")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPTurpentine.SM_P_V3_DPTurpentine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPLongFibre.SM_P_V3_DPLongFibre")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPShortFibre.SM_P_V3_DPShortFibre")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPInsulationPaper.SM_P_V3_DPInsulationPaper")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCoatedPaper.SM_P_V3_DPCoatedPaper")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRope.SM_P_V3_DPRope")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPConcentratedBrine.SM_P_V3_DPConcentratedBrine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSalt.SM_P_V3_DPSalt")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPMotherLiquor.SM_P_V3_DPMotherLiquor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWoodChip.SM_P_V3_DPWoodChip")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWhiteLiquor.SM_P_V3_DPWhiteLiquor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPBlackLiquor.SM_P_V3_DPBlackLiquor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGreenLiquor.SM_P_V3_DPGreenLiquor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPLimeMud.SM_P_V3_DPLimeMud")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPDeminWater.SM_P_V3_DPDeminWater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPMineralScale.SM_P_V3_DPMineralScale")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPDesaltedCrude.SM_P_V3_DPDesaltedCrude")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPOilyWater.SM_P_V3_DPOilyWater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPNaphtha.SM_P_V3_DPNaphtha")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPMiddleOil.SM_P_V3_DPMiddleOil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRefineryGas.SM_P_V3_DPRefineryGas")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHydrogen.SM_P_V3_DPHydrogen")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPDiesel.SM_P_V3_DPDiesel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPEthylene.SM_P_V3_DPEthylene")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPropylene.SM_P_V3_DPPropylene")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPButadiene.SM_P_V3_DPButadiene")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPChlorine.SM_P_V3_DPChlorine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPTreatmentReagent.SM_P_V3_DPTreatmentReagent")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHazardousResidue.SM_P_V3_DPHazardousResidue")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSodaAsh.SM_P_V3_DPSodaAsh")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCalciumChloride.SM_P_V3_DPCalciumChloride")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPDesiccantCartridge.SM_P_V3_DPDesiccantCartridge")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWetDesiccant.SM_P_V3_DPWetDesiccant")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPDustSuppressant.SM_P_V3_DPDustSuppressant")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPEpoxy.SM_P_V3_DPEpoxy")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRubberScrap.SM_P_V3_DPRubberScrap")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPDirtyLubricatingOil.SM_P_V3_DPDirtyLubricatingOil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSurveyCompass.SM_P_V3_DPSurveyCompass")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRelayPanel.SM_P_V3_DPRelayPanel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPThermostat.SM_P_V3_DPThermostat")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPInsulatedCoil.SM_P_V3_DPInsulatedCoil")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPProcessInstrument.SM_P_V3_DPProcessInstrument")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCircuitBreaker.SM_P_V3_DPCircuitBreaker")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSwitchPanel.SM_P_V3_DPSwitchPanel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPAlternator.SM_P_V3_DPAlternator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPFreightInterlock.SM_P_V3_DPFreightInterlock")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCladPanel.SM_P_V3_DPCladPanel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPEtchantWaste.SM_P_V3_DPEtchantWaste")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSpentRinse.SM_P_V3_DPSpentRinse")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPEtchSludge.SM_P_V3_DPEtchSludge")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPStabilisedEtchResidue.SM_P_V3_DPStabilisedEtchResidue")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPResistor.SM_P_V3_DPResistor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPaperCapacitor.SM_P_V3_DPPaperCapacitor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPTensionMember.SM_P_V3_DPTensionMember")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHandlingFrame.SM_P_V3_DPHandlingFrame")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHoistAssembly.SM_P_V3_DPHoistAssembly")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPLoadHandlingModule.SM_P_V3_DPLoadHandlingModule")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPThermalSkid.SM_P_V3_DPThermalSkid")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPAutomatedLoadModule.SM_P_V3_DPAutomatedLoadModule")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPExhaustSteam.SM_P_V3_DPExhaustSteam")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPWarmCoolingWater.SM_P_V3_DPWarmCoolingWater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCoolingBlowdown.SM_P_V3_DPCoolingBlowdown")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPNitrogen.SM_P_V3_DPNitrogen")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPDryInstrumentAir.SM_P_V3_DPDryInstrumentAir")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHose.SM_P_V3_DPHose")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCargoFrame.SM_P_V3_DPCargoFrame")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPEmptyDrum.SM_P_V3_DPEmptyDrum")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPAcidDrum.SM_P_V3_DPAcidDrum")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRopewayCarrier.SM_P_V3_DPRopewayCarrier")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPTire.SM_P_V3_DPTire")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPBeltSection.SM_P_V3_DPBeltSection")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPIndustrialBeltSection.SM_P_V3_DPIndustrialBeltSection")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPipeSection.SM_P_V3_DPPipeSection")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRailPanel.SM_P_V3_DPRailPanel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPDieselEngine.SM_P_V3_DPDieselEngine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPGearbox.SM_P_V3_DPGearbox")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPFreightTruck.SM_P_V3_DPFreightTruck")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSmallEngine.SM_P_V3_DPSmallEngine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHaulTractor.SM_P_V3_DPHaulTractor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCargoDeck.SM_P_V3_DPCargoDeck")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRoadWheel.SM_P_V3_DPRoadWheel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCargoTrailer.SM_P_V3_DPCargoTrailer")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSteamLocomotive.SM_P_V3_DPSteamLocomotive")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPHopperWagon.SM_P_V3_DPHopperWagon")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPTankWagon.SM_P_V3_DPTankWagon")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPStructuralKit.SM_P_V3_DPStructuralKit")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPPrecastKit.SM_P_V3_DPPrecastKit")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPUtilityKit.SM_P_V3_DPUtilityKit")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSiteHoist.SM_P_V3_DPSiteHoist")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSurveyTool.SM_P_V3_DPSurveyTool")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPProtectiveClothing.SM_P_V3_DPProtectiveClothing")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPAirFilter.SM_P_V3_DPAirFilter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPRoadbedFill.SM_P_V3_DPRoadbedFill")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPSeedPacket.SM_P_V3_DPSeedPacket")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPFibreSeedPacket.SM_P_V3_DPFibreSeedPacket")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPCarbonDioxide.SM_P_V3_DPCarbonDioxide")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_DPInertResidue.SM_P_V3_DPInertResidue")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_MixedSulphides.SM_P_V3_MixedSulphides")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Galena.SM_P_V3_Galena")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_Sphalerite.SM_P_V3_Sphalerite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_LeadMetal.SM_P_V3_LeadMetal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_ZincMetal.SM_P_V3_ZincMetal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_SilverMetal.SM_P_V3_SilverMetal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_BrassStock.SM_P_V3_BrassStock")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_HoistBallast.SM_P_V3_HoistBallast")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_LeadApron.SM_P_V3_LeadApron")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_InspectedSet.SM_P_V3_InspectedSet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PetroleumCoke.SM_P_V3_OT_PetroleumCoke")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_CompactedCoal.SM_P_V3_OT_CompactedCoal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_HeavyOilResidue.SM_P_V3_OT_HeavyOilResidue")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SulfuricAcid.SM_P_V3_OT_SulfuricAcid")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_NitricAcid.SM_P_V3_OT_NitricAcid")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_AluminaSolution.SM_P_V3_OT_AluminaSolution")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_QuantumEnergy.SM_P_V3_OT_QuantumEnergy")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_DarkEnergy.SM_P_V3_OT_DarkEnergy")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_DissolvedSilica.SM_P_V3_OT_DissolvedSilica")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_LiquidFuel.SM_P_V3_OT_LiquidFuel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PackagedNitrogenGas.SM_P_V3_OT_PackagedNitrogenGas")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PackagedAlumina.SM_P_V3_OT_PackagedAlumina")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PackagedNitricAcid.SM_P_V3_OT_PackagedNitricAcid")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PackagedSulfuricAcid.SM_P_V3_OT_PackagedSulfuricAcid")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PackagedOilResidue.SM_P_V3_OT_PackagedOilResidue")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_OreCopper.SM_P_V3_OT_OreCopper")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_RawQuartz.SM_P_V3_OT_RawQuartz")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_OreGold.SM_P_V3_OT_OreGold")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SAM.SM_P_V3_OT_SAM")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_OreUranium.SM_P_V3_OT_OreUranium")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Sulfur.SM_P_V3_OT_Sulfur")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_OreBauxite.SM_P_V3_OT_OreBauxite")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_IronPlate.SM_P_V3_OT_IronPlate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_IronRod.SM_P_V3_OT_IronRod")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_IronPlateReinforced.SM_P_V3_OT_IronPlateReinforced")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Wire.SM_P_V3_OT_Wire")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Cable.SM_P_V3_OT_Cable")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Cement.SM_P_V3_OT_Cement")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Rotor.SM_P_V3_OT_Rotor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_IronScrew.SM_P_V3_OT_IronScrew")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SteelIngot.SM_P_V3_OT_SteelIngot")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SteelPlate.SM_P_V3_OT_SteelPlate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SteelPipe.SM_P_V3_OT_SteelPipe")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_ModularFrame.SM_P_V3_OT_ModularFrame")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Silica.SM_P_V3_OT_Silica")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Plastic.SM_P_V3_OT_Plastic")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_CopperSheet.SM_P_V3_OT_CopperSheet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_CircuitBoard.SM_P_V3_OT_CircuitBoard")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Motor.SM_P_V3_OT_Motor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SteelPlateReinforced.SM_P_V3_OT_SteelPlateReinforced")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Rubber.SM_P_V3_OT_Rubber")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PolymerResin.SM_P_V3_OT_PolymerResin")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_HighSpeedWire.SM_P_V3_OT_HighSpeedWire")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_HighSpeedConnector.SM_P_V3_OT_HighSpeedConnector")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Stator.SM_P_V3_OT_Stator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_GoldIngot.SM_P_V3_OT_GoldIngot")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_ModularFrameHeavy.SM_P_V3_OT_ModularFrameHeavy")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_CircuitBoardHighSpeed.SM_P_V3_OT_CircuitBoardHighSpeed")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_QuartzCrystal.SM_P_V3_OT_QuartzCrystal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_CrystalOscillator.SM_P_V3_OT_CrystalOscillator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_ElectromagneticControlRod.SM_P_V3_OT_ElectromagneticControlRod")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_AluminumPlateReinforced.SM_P_V3_OT_AluminumPlateReinforced")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_ModularFrameFused.SM_P_V3_OT_ModularFrameFused")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_ModularFrameLightweight.SM_P_V3_OT_ModularFrameLightweight")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PressureConversionCube.SM_P_V3_OT_PressureConversionCube")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_CopperDust.SM_P_V3_OT_CopperDust")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_GasTank.SM_P_V3_OT_GasTank")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_MotorLightweight.SM_P_V3_OT_MotorLightweight")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_ComputerSuper.SM_P_V3_OT_ComputerSuper")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_CoolingSystem.SM_P_V3_OT_CoolingSystem")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Diamond.SM_P_V3_OT_Diamond")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_TimeCrystal.SM_P_V3_OT_TimeCrystal")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_AluminumPlate.SM_P_V3_OT_AluminumPlate")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SAMIngot.SM_P_V3_OT_SAMIngot")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SAMFluctuator.SM_P_V3_OT_SAMFluctuator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_FicsiteIngot.SM_P_V3_OT_FicsiteIngot")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_FicsiteMesh.SM_P_V3_OT_FicsiteMesh")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_AluminumIngot.SM_P_V3_OT_AluminumIngot")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_DarkMatter.SM_P_V3_OT_DarkMatter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_QuantumOscillator.SM_P_V3_OT_QuantumOscillator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_TemporalProcessor.SM_P_V3_OT_TemporalProcessor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_AluminumCasing.SM_P_V3_OT_AluminumCasing")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_UraniumCell.SM_P_V3_OT_UraniumCell")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Computer.SM_P_V3_OT_Computer")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_AluminumScrap.SM_P_V3_OT_AluminumScrap")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_FluidCanister.SM_P_V3_OT_FluidCanister")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Fabric.SM_P_V3_OT_Fabric")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SingularityCell.SM_P_V3_OT_SingularityCell")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PlutoniumCell.SM_P_V3_OT_PlutoniumCell")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_PlutoniumPellet.SM_P_V3_OT_PlutoniumPellet")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_NonFissibleUranium.SM_P_V3_OT_NonFissibleUranium")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_Ficsonium.SM_P_V3_OT_Ficsonium")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_1.SM_P_V3_OT_SpaceElevatorPart_1")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_2.SM_P_V3_OT_SpaceElevatorPart_2")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_3.SM_P_V3_OT_SpaceElevatorPart_3")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_4.SM_P_V3_OT_SpaceElevatorPart_4")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_5.SM_P_V3_OT_SpaceElevatorPart_5")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_6.SM_P_V3_OT_SpaceElevatorPart_6")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_7.SM_P_V3_OT_SpaceElevatorPart_7")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_8.SM_P_V3_OT_SpaceElevatorPart_8")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_9.SM_P_V3_OT_SpaceElevatorPart_9")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_10.SM_P_V3_OT_SpaceElevatorPart_10")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_11.SM_P_V3_OT_SpaceElevatorPart_11")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_P_V3_OT_SpaceElevatorPart_12.SM_P_V3_OT_SpaceElevatorPart_12")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitBreaker.SM_DPRefitBreaker")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitHearth.SM_DPRefitHearth")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitRollstand.SM_DPRefitRollstand")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitToolbench.SM_DPRefitToolbench")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Fittingtable.SM_Grid9_Fittingtable")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitShaker.SM_DPRefitShaker")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitAlloypot.SM_DPRefitAlloypot")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitKiln.SM_DPRefitKiln")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Gantry.SM_Grid9_Gantry")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Melttower.SM_Grid9_Melttower")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Castingwheel.SM_Grid9_Castingwheel")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Still.SM_Grid9_Still")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitMixer.SM_DPRefitMixer")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Cleanbench.SM_Grid9_Cleanbench")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitWetassembly.SM_DPRefitWetassembly")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitWashdeck.SM_DPRefitWashdeck")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Cylindermill.SM_Grid9_Cylindermill")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_RidgeRotor.SM_Grid9_RidgeRotor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_HighMast.SM_Grid9_HighMast")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Settler.SM_Grid9_Settler")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Preheater.SM_Grid9_Preheater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Fractionator.SM_Grid9_Fractionator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Reactor.SM_Grid9_Reactor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Filler.SM_Grid9_Filler")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_OilMill.SM_Grid9_OilMill")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Accelerator.SM_Grid9_Accelerator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Transmuter.SM_Grid9_Transmuter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Imprinter.SM_Grid9_Imprinter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_MineHead.SM_Grid9_MineHead")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRefitBoiler.SM_DPRefitBoiler")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_SteamTurbine.SM_Grid9_SteamTurbine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Grid9_Ropeway.SM_Grid9_Ropeway")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPMechanicalAssembler.SM_DPMechanicalAssembler")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPBlastFurnace.SM_DPBlastFurnace")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPSteelConverter.SM_DPSteelConverter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPForgingHammer.SM_DPForgingHammer")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPWheelLathe.SM_DPWheelLathe")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPMatteSmelter.SM_DPMatteSmelter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPCopperConverter.SM_DPCopperConverter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPContinuousCaster.SM_DPContinuousCaster")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPLimeSlaker.SM_DPLimeSlaker")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPClinkerCooler.SM_DPClinkerCooler")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPCementMill.SM_DPCementMill")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPPrecastBed.SM_DPPrecastBed")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPSlagGranulator.SM_DPSlagGranulator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPTunnelKiln.SM_DPTunnelKiln")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPGlassFurnace.SM_DPGlassFurnace")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPFloatBath.SM_DPFloatBath")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPAnnealingLehr.SM_DPAnnealingLehr")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPFibreBushing.SM_DPFibreBushing")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPTimberSplitter.SM_DPTimberSplitter")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPPropagationNursery.SM_DPPropagationNursery")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPPaperMill.SM_DPPaperMill")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPFilterPress.SM_DPFilterPress")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPSettlingTank.SM_DPSettlingTank")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPCokeOvenBattery.SM_DPCokeOvenBattery")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPGasScrubber.SM_DPGasScrubber")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPTarStill.SM_DPTarStill")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRecoveryBoiler.SM_DPRecoveryBoiler")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPProcessReactor.SM_DPProcessReactor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPAcidPlant.SM_DPAcidPlant")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPSolventStill.SM_DPSolventStill")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPFibreGrader.SM_DPFibreGrader")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPPulpDigester.SM_DPPulpDigester")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPFeedHeater.SM_DPFeedHeater")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPFractionatingColumn.SM_DPFractionatingColumn")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRubberCalender.SM_DPRubberCalender")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPCoilWinder.SM_DPCoilWinder")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPPrecisionAssembler.SM_DPPrecisionAssembler")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPCalibrationBench.SM_DPCalibrationBench")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPEtchingLine.SM_DPEtchingLine")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPElectrolyticRecoveryCell.SM_DPElectrolyticRecoveryCell")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPAirCompressor.SM_DPAirCompressor")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPAirCondenser.SM_DPAirCondenser")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPSurfaceCondenser.SM_DPSurfaceCondenser")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPCoolingTower.SM_DPCoolingTower")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPPressureSwingSeparator.SM_DPPressureSwingSeparator")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPWorkshopBench.SM_DPWorkshopBench")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPTransportWorkshop.SM_DPTransportWorkshop")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_DPRailServiceDepot.SM_DPRailServiceDepot")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_FieldCrusher.SM_FieldCrusher")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_FieldFurnace.SM_FieldFurnace")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_FieldPress.SM_FieldPress")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/Highwater/Works/SM_Outcrop.SM_Outcrop")))++Failures;
 if(!LoadObject<UObject>(nullptr,TEXT("/FactoryIndustry/Works/SM_Span.SM_Span")))++Failures;
 UE_LOG(LogHighwater,Display,TEXT("HighwaterCheck orders=%d errors=%d"),Original.Num(), Failures);
}
