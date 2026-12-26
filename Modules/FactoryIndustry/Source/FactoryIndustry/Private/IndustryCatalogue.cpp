#include "IndustryCatalogue.h"
#include "IndustryRecipeDefinitions.h"
#include "IndustryDistrict.h"
#include "FactoryWorldPlan.h"
#include "FactorySettings.h"
#include "IndustryStockyard.h"
#include "Command/CommandSender.h"
#include "FGPlayerController.h"
#include "FGSchematicManager.h"
#include "Buildables/FGBuildable.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "FGCategory.h"
#include "IndustryWorkshop.h"
#include "Misc/ConfigCacheIni.h"
#include "Registry/ModContentRegistry.h"
#include "Unlocks/FGUnlockRecipe.h"

DEFINE_LOG_CATEGORY_STATIC(LogIndustryCatalogue, Log, All);

bool UIndustryProductionRecipe::BindResolved(const FIndustryResolvedRecipe& Definition, float ManualMultiplier)
{
    if (!FMath::IsFinite(ManualMultiplier) || ManualMultiplier <= 0 ||
        !Define(Definition.Id, FText::FromString(Definition.Title), Definition.Inputs, Definition.Outputs,
            Definition.Seconds, Definition.Producers)) return false;
    mManualManufacturingMultiplier = ManualMultiplier;
    return true;
}

bool UIndustryProductionRecipe::Define(FName StableId, const FText& Name, const TArray<FItemAmount>& Inputs,
    const TArray<FItemAmount>& Outputs, float Seconds, const TArray<TSubclassOf<UObject>>& Producers)
{
    const auto Invalid = [](const FItemAmount& Item) { return !Item.ItemClass || Item.Amount <= 0; };
    if (StableId.IsNone() || (!DefinitionId.IsNone() && DefinitionId != StableId) || Name.IsEmpty() ||
        !FMath::IsFinite(Seconds) || Seconds <= 0.f || Outputs.IsEmpty() || Producers.IsEmpty() ||
        Inputs.ContainsByPredicate(Invalid) || Outputs.ContainsByPredicate(Invalid) ||
        Producers.ContainsByPredicate([](const auto& Producer) { return !Producer; }))
        return false;
    DefinitionId = StableId;
    mDisplayNameOverride = true;
    mDisplayName = Name;
    mIngredients = Inputs;
    mProduct = Outputs;
    mManufactoringDuration = Seconds;
    mManualManufacturingMultiplier = 1.f;
    mProducedIn.Reset(Producers.Num());
    for (const auto Producer : Producers) mProducedIn.AddUnique(TSoftClassPtr<UObject>(Producer.Get()));
    return true;
}

void UIndustryWorkshopDescriptor::Bind(TSubclassOf<AFGBuildable> Building, UTexture2D* Icon)
{
    mBuildableClass = Building;
    mSmallIcon = mPersistentBigIcon = Icon;
    mCategory = LoadClass<UFGCategory>(nullptr,
        TEXT("/Game/FactoryGame/Interface/UI/InGame/BuildMenu/BuildCategories/BC_Production.BC_Production_C"));
    auto* Category = LoadClass<UFGCategory>(nullptr,
        TEXT("/Game/FactoryGame/Interface/UI/InGame/BuildMenu/BuildCategories/Sub_Production/SC_Manufacturers.SC_Manufacturers_C"));
    if (Category) mSubCategories.AddUnique(Category);
}

void UIndustryCrushedIron::Bind(TSubclassOf<UFGItemDescriptor> Ore, UTexture2D* Icon, UStaticMesh* Mesh)
{
    mUseDisplayNameAndDescription = true;
    mDisplayName = NSLOCTEXT("FactoryIndustry", "CrushedIron", "Crushed Iron");
    mDescription = NSLOCTEXT("FactoryIndustry", "CrushedIronDetails", "Crushed ore ready for the crucible furnace.");
    mForm = EResourceForm::RF_SOLID;
    mStackSize = EStackSize::SS_BIG;
    mCategory = UFGItemDescriptor::GetCategory(Ore);
    mCanBeDiscarded = true;
    mSmallIcon = mPersistentBigIcon = Icon;
    mConveyorMesh = Mesh;
    UpdateCachedStackSize();
}

FPrimaryAssetId UIndustryWorkshopMilestone::GetPrimaryAssetId() const
{
    return FPrimaryAssetId(UFGSchematic::StaticClass()->GetFName(), GetClass()->GetFName());
}

bool UIndustryWorkshopMilestone::Bind(const TArray<FItemAmount>& Cost, const TArray<TSubclassOf<UFGRecipe>>& Recipes,
                                     UTexture2D* Icon)
{
    if (!mUnlocks.IsEmpty()) return true;
    auto* UnlockClass = LoadClass<UFGUnlockRecipe>(nullptr, TEXT("/Game/FactoryGame/Unlocks/BP_UnlockRecipe.BP_UnlockRecipe_C"));
    const auto* Array = UnlockClass ? FindFProperty<FArrayProperty>(UnlockClass, TEXT("mRecipes")) : nullptr;
    const auto* Recipe = Array ? CastField<FClassProperty>(Array->Inner) : nullptr;
    if (!Recipe) return false;
    auto* Unlock = NewObject<UFGUnlockRecipe>(this, UnlockClass);
    FScriptArrayHelper Entries(Array, Array->ContainerPtrToValuePtr<void>(Unlock));
    for (const auto& Granted : Recipes) Recipe->SetObjectPropertyValue(Entries.GetRawPtr(Entries.AddValue()), Granted.Get());
    mType = ESchematicType::EST_Milestone;
    mTechTier = 1;
    mDisplayName = NSLOCTEXT("FactoryIndustry", "WorkshopMilestone", "Factory Workshops");
    mDescription = NSLOCTEXT("FactoryIndustry", "WorkshopMilestoneDetails", "Set up a small iron processing line with a sample crusher, crucible furnace and workshop press.");
    mTimeToComplete = 30.f;
    mCost = Cost;
    mSmallSchematicIcon = Icon;
    if (Icon)
    {
        mSchematicIcon.SetResourceObject(Icon);
        mSchematicIcon.ImageSize = FVector2D(128, 128);
    }
    mUnlocks.Add(Unlock);
    return true;
}

void UIndustryWorkshopMilestone::Describe(const FText& Name,const FText& Description,int32 Tier)
{
    mTechTier=Tier;
    mDisplayName=Name;
    mDescription=Description;
}

UIndustryWorldModule::UIndustryWorldModule()
{
    bRootModule = true;
    mChatCommands.Add(AIndustrySettingsCommand::StaticClass());
}

void UIndustryGameInstanceModule::DispatchLifecycleEvent(ELifecyclePhase Phase)
{
    Super::DispatchLifecycleEvent(Phase);
    if (Phase == ELifecyclePhase::CONSTRUCTION) UFactorySettings::RegisterTransport(GetGameInstance());
}

AIndustrySettingsCommand::AIndustrySettingsCommand()
{
    CommandName = TEXT("industry");
    Usage = NSLOCTEXT("FactoryIndustry", "SettingsCommand", "/industry settings");
    bOnlyUsableByPlayer = true;
}

EExecutionStatus AIndustrySettingsCommand::ExecuteCommand_Implementation(UCommandSender* Sender,
    const TArray<FString>& Arguments, const FString& Label)
{
    if (!Sender || !Sender->GetPlayer() || (Arguments.Num() && Arguments != TArray<FString>{TEXT("settings")}))
        return EExecutionStatus::UNCOMPLETED;
    UFactorySettings::Open(Sender->GetPlayer(), TEXT("Industry"));
    return EExecutionStatus::COMPLETED;
}

void UIndustryWorldModule::DispatchLifecycleEvent(ELifecyclePhase Phase)
{
    Super::DispatchLifecycleEvent(Phase);
    auto* Coordinator=GetWorld()->GetSubsystem<UFactoryWorldPlan>();
    if (!Coordinator) return;
    FString Error;
    if (Phase==ELifecyclePhase::CONSTRUCTION)
    {
        if (auto* Settings = GetWorld()->GetSubsystem<UFactorySettings>())
        {
            Settings->AddStartupSelection();
            auto Grants = UFactorySettings::StartupToggle(TEXT("FactoryIndustry.Startup.VanillaGrants"), TEXT("Industry"),
                TEXT("Vanilla workshop milestones"), TEXT("Register the separate Factory Industry milestones in a fresh vanilla profile."),
                TEXT("FactoryIndustry.Startup"), TEXT("VanillaGrants"), true);
            Grants.Validate = [World = GetWorld()](const FString& Value, FString& Reason)
            {
                if (Value == TEXT("true")) return true;
                const auto* Manager = AFGSchematicManager::Get(World);
                if (Manager && !Manager->IsSchematicPurchased(UIndustryWorkshopMilestone::StaticClass()) &&
                    !Manager->IsSchematicPurchased(UIndustryDistrictMilestone::StaticClass()) &&
                    !Manager->IsSchematicPurchased(UIndustryWindMilestone::StaticClass())) return true;
                Reason = TEXT("Existing Factory Industry purchases need the matching milestone profile. Use a separate fresh profile for this change.");
                return false;
            };
            Settings->Add(MoveTemp(Grants));
            auto Stockyard = UFactorySettings::StartupToggle(TEXT("FactoryIndustry.Startup.Stockyard"), TEXT("Industry"),
                TEXT("Personal stockyard"), TEXT("Enable local stockyard marking and materials withdrawal on the next standalone vanilla start."),
                TEXT("FactoryIndustry.Startup"), TEXT("Stockyard"), false);
            Stockyard.Validate = [World = GetWorld()](const FString& Value, FString& Reason)
            {
                if (Value == TEXT("false") || World->GetNetMode() == NM_Standalone) return true;
                Reason = TEXT("The personal stockyard requires a standalone world.");
                return false;
            };
            Settings->Add(MoveTemp(Stockyard));
        }
        auto Provider=UFactoryWorldPlan::NativeProvider(GetOwnerModReference(),TEXT("FactoryIndustry.Production"));
        const FName IDs[]={TEXT("FactoryIndustry.Source.StockIron"),TEXT("FactoryIndustry.Process.CrushIron"),
                           TEXT("FactoryIndustry.Process.FireIron"),TEXT("FactoryIndustry.Process.PressIron")};
        for (int32 Index=0; Index<UE_ARRAY_COUNT(IDs); ++Index)
        {
            auto& Definition=Provider.Definitions.AddDefaulted_GetRef();
            Definition.Id=IDs[Index];
            Definition.bEntry=Index==0;
            if (Index>0) Definition.Requires.Add(IDs[Index-1]);
        }
        Coordinator->RegisterProvider(Provider,Error);
        if (!Error.IsEmpty()) UE_LOG(LogIndustryCatalogue,Error,TEXT("%s"),*Error);
    }
    if (Phase != ELifecyclePhase::INITIALIZATION) return;
    const auto* Plan=Coordinator->Freeze(UFactoryWorldPlan::StartupSelection(),Error);
    if (!Plan || !Coordinator->Apply(nullptr,Error))
    {
        UE_LOG(LogIndustryCatalogue,Error,TEXT("%s"),*Error);
        return;
    }
    auto* Registry = GetWorld()->GetSubsystem<UModContentRegistry>();
    bool VanillaGrants=true;
    if (GConfig) GConfig->GetBool(TEXT("FactoryIndustry.Startup"),TEXT("VanillaGrants"),VanillaGrants,GGameIni);
    const bool Grant=Plan->Stamp.Campaign.IsNone()&&VanillaGrants;
    bool Stockyard=false;
    if (GConfig) GConfig->GetBool(TEXT("FactoryIndustry.Startup"), TEXT("Stockyard"), Stockyard, GGameIni);
    if (Stockyard && Plan->Stamp.Campaign.IsNone()) AIndustryStockyard::Start(GetWorld(), AIndustryStockyard::StaticClass());
    const auto Ore = LoadClass<UFGItemDescriptor>(nullptr,
        TEXT("/Game/FactoryGame/Resource/RawResources/OreIron/Desc_OreIron.Desc_OreIron_C"));
    const auto Ingot = LoadClass<UFGItemDescriptor>(nullptr,
        TEXT("/Game/FactoryGame/Resource/Parts/IronIngot/Desc_IronIngot.Desc_IronIngot_C"));
    const auto Plate = LoadClass<UFGItemDescriptor>(nullptr,
        TEXT("/Game/FactoryGame/Resource/Parts/IronPlate/Desc_IronPlate.Desc_IronPlate_C"));
    const auto Rod = LoadClass<UFGItemDescriptor>(nullptr,
        TEXT("/Game/FactoryGame/Resource/Parts/IronRod/Desc_IronRod.Desc_IronRod_C"));
    const auto Wire = LoadClass<UFGItemDescriptor>(nullptr,
        TEXT("/Game/FactoryGame/Resource/Parts/Wire/Desc_Wire.Desc_Wire_C"));
    const auto Gun = LoadClass<UObject>(nullptr, TEXT("/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"));
    if (!Registry || !Ore || !Ingot || !Plate || !Rod || !Wire || !Gun)
    {
        UE_LOG(LogIndustryCatalogue, Error, TEXT("Factory Workshops requires the stock iron and build gun definitions."));
        return;
    }
    const auto Icon = [](const TCHAR* Name)
    {
        if (IsRunningDedicatedServer()) return static_cast<UTexture2D*>(nullptr);
        return LoadObject<UTexture2D>(nullptr, *FString::Printf(TEXT("/FactoryIndustry/Works/%s.%s"), Name, Name));
    };
    auto* PressIcon = Icon(TEXT("I_BenchPress"));
    GetMutableDefault<UIndustryCrusherDescriptor>()->Bind(AIndustrySampleCrusher::StaticClass(), Icon(TEXT("I_BenchCrusher")));
    GetMutableDefault<UIndustryCrucibleDescriptor>()->Bind(AIndustryCrucible::StaticClass(), Icon(TEXT("I_BenchFurnace")));
    GetMutableDefault<UIndustryPressDescriptor>()->Bind(AIndustryPress::StaticClass(), PressIcon);
    GetMutableDefault<UIndustryCrushedIron>()->Bind(Ore, Icon(TEXT("I_P_V3_Crush")), LoadObject<UStaticMesh>(nullptr,
        TEXT("/FactoryIndustry/Works/SM_P_V3_Crush.SM_P_V3_Crush")));
    const auto Crushed = UIndustryCrushedIron::StaticClass();
    const bool Ready =
        GetMutableDefault<UIndustryBuildCrusher>()->Define(TEXT("FactoryIndustry.Build.SampleCrusher"),
            NSLOCTEXT("FactoryIndustry", "BuildCrusher", "Sample Crusher"),
            {{Plate, 6}, {Rod, 6}, {Wire, 8}}, {{UIndustryCrusherDescriptor::StaticClass(), 1}}, 1.f, {Gun}) &&
        GetMutableDefault<UIndustryBuildCrucible>()->Define(TEXT("FactoryIndustry.Build.CrucibleFurnace"),
            NSLOCTEXT("FactoryIndustry", "BuildCrucible", "Crucible Furnace"),
            {{Plate, 8}, {Rod, 4}, {Wire, 8}}, {{UIndustryCrucibleDescriptor::StaticClass(), 1}}, 1.f, {Gun}) &&
        GetMutableDefault<UIndustryBuildPress>()->Define(TEXT("FactoryIndustry.Build.WorkshopPress"),
            NSLOCTEXT("FactoryIndustry", "BuildPress", "Workshop Press"),
            {{Plate, 8}, {Rod, 8}, {Wire, 8}}, {{UIndustryPressDescriptor::StaticClass(), 1}}, 1.f, {Gun}) &&
        GetMutableDefault<UIndustryCrushIron>()->Define(TEXT("FactoryIndustry.Process.CrushIron"),
            NSLOCTEXT("FactoryIndustry", "CrushIron", "Crush Iron"), {{Ore, 2}}, {{Crushed, 2}}, 6.f,
            {AIndustrySampleCrusher::StaticClass()}) &&
        GetMutableDefault<UIndustryFireIron>()->Define(TEXT("FactoryIndustry.Process.FireIron"),
            NSLOCTEXT("FactoryIndustry", "FireIron", "Fire Prepared Iron"), {{Crushed, 2}}, {{Ingot, 3}}, 6.f,
            {AIndustryCrucible::StaticClass()}) &&
        GetMutableDefault<UIndustryPressIron>()->Define(TEXT("FactoryIndustry.Process.PressIron"),
            NSLOCTEXT("FactoryIndustry", "PressIron", "Press Iron Plate"), {{Ingot, 3}}, {{Plate, 2}}, 6.f,
            {AIndustryPress::StaticClass()});
    if (Ready && GetMutableDefault<UIndustryWorkshopMilestone>()->Bind({{Plate, 20}, {Rod, 20}},
        {UIndustryBuildCrusher::StaticClass(), UIndustryBuildCrucible::StaticClass(), UIndustryBuildPress::StaticClass(),
         UIndustryCrushIron::StaticClass(), UIndustryFireIron::StaticClass(), UIndustryPressIron::StaticClass()}, PressIcon))
    {
        if (Grant) Registry->RegisterSchematic(GetOwnerModReference(), UIndustryWorkshopMilestone::StaticClass());
        if (Plan->Stamp.Campaign.IsNone() && !RegisterIndustryDistrict(Registry,GetOwnerModReference(),Grant))
            UE_LOG(LogIndustryCatalogue, Error, TEXT("Factory Processing could not resolve the stock material routes."));
        return;
    }
    UE_LOG(LogIndustryCatalogue, Error, TEXT("Factory Workshops could not validate its startup catalogue."));
}
