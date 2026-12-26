#include "HighwaterWorldModule.h"
#include "Works.h"

#if WITH_EDITOR
#include "AnomalyDiscovery.h"
#include "AvailabilityDependencies/FGGamePhaseReachedDependency.h"
#include "AvailabilityDependencies/FGItemPickedUpDependency.h"
#include "Buildables/FGBuildableFactory.h"
#include "Buildables/FGBuildableGeneratorFuel.h"
#include "Dom/JsonObject.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "FGInventoryComponent.h"
#include "FGSchematic.h"
#include "GameFramework/PlayerState.h"
#include "OutpostWorldState.h"
#include "Registry/ModContentRegistry.h"
#include "Resources/FGBuildDescriptor.h"
#include "Serialization/JsonSerializer.h"
#include "Unlocks/FGUnlockRecipe.h"
#include "UObject/StrongObjectPtr.h"
#include "UObject/UObjectIterator.h"
#include "WorksCatalog.h"

void HWDescribeGuideRow(int32 Index, FFactoryDefinition& Row);
int32 HWGuideLength();
int32 HWIntegratedBurners(int32 Lessons);
void HWAuditFieldResources(FJsonObject& Data);
void HWAuditUtilityGrants(FJsonObject& Data);
bool HWAuditResearchParents(const UFGResearchTree* Tree,TMap<UClass*,TSet<UClass*>>& Prerequisites);
FBill HWShipmentBill(const FFactoryDefinition& Definition,const UFGGamePhase* Native,TSubclassOf<UFGItemDescriptor> Reflector);

namespace
{
const TCHAR* const AuditPlate=TEXT("/Game/FactoryGame/Resource/Parts/IronPlate/Desc_IronPlate.Desc_IronPlate_C");
const TCHAR* const AuditRecipe=TEXT("/Game/FactoryGame/Recipes/Constructor/Recipe_IronPlate.Recipe_IronPlate_C");

const FFactoryResolvedPlan* ResolveAuditGuide(UWorld* World,bool bAddOrder,FString& Error)
{
    auto* Coordinator=NewObject<UFactoryWorldPlan>(World);
    const TPair<FName,FName> Features[]={{TEXT("FactoryOutpost"),TEXT("FactoryOutpost.Sites")},
        {TEXT("FactoryIndustry"),TEXT("FactoryIndustry.Production")},
        {TEXT("FactoryAnomalies"),TEXT("FactoryAnomalies.Discoveries")},{TEXT("FactorySounds"),TEXT("FactorySounds.Cues")}};
    for(const auto& Feature:Features)
        if(!Coordinator->RegisterProvider(UFactoryWorldPlan::NativeProvider(Feature.Key,Feature.Value),Error))return nullptr;
    if(!Coordinator->RegisterProvider(HWMakeCampaignProvider(TEXT("Highwater")),Error))return nullptr;
    FFactoryHandler Handler;
    Handler.Id=TEXT("Highwater.Activate");
    Handler.Owner=TEXT("Highwater");
    if(!Coordinator->RegisterHandler(MoveTemp(Handler),Error))return nullptr;
    if(bAddOrder){
        auto Provider=UFactoryWorldPlan::NativeProvider(TEXT("GuideAudit"),TEXT("GuideAudit.Shipment"));
        Provider.ExtendsCampaign=TEXT("Highwater");
        Provider.Pack.Requirements.AddDefaulted_GetRef().Id=TEXT("Highwater.Campaign");
        auto& Row=Provider.Definitions.AddDefaulted_GetRef();
        Row.Id=TEXT("GuideAudit.BeforeAlignment");
        Row.Title=FText::FromString(TEXT("Before alignment"));
        Row.Track=FHighwaterGuide::Track;
        Row.After.Add(AHWLogbook::GuideId(26));
        Row.Requires=Row.After;
        Row.Before.Add(AHWLogbook::GuideId(27));
        Row.Shipment=EFactoryShipmentAction::Order;
        Row.Order=TEXT("GuideAudit.Shipment.Plate");
        Row.Movement=TEXT("FactoryOutpost.Rift.Motion.7");
        auto& Cost=Row.ShipmentCost.AddDefaulted_GetRef();
        Cost.Item=TSoftClassPtr<UFGItemDescriptor>(FSoftObjectPath(AuditPlate));
        Cost.Amount=5;
        if(!Coordinator->RegisterProvider(Provider,Error))return nullptr;
    }
    return Coordinator->Freeze(TEXT("Highwater"),Error);
}

TSubclassOf<UFGSchematic> ReadResearchNode(const UFGResearchTreeNode* Node)
{
    if (!IsValid(Node)) return {};
    const auto* Data = FindFProperty<FStructProperty>(Node->GetClass(), TEXT("mNodeDataStruct"));
    if (!Data) return {};
    const auto* Row = Data->ContainerPtrToValuePtr<void>(Node);
    for (TFieldIterator<FClassProperty> It(Data->Struct); It; ++It)
        if (It->GetName() == TEXT("Schematic") || It->GetName().StartsWith(TEXT("Schematic_")))
            return Cast<UClass>(It->GetObjectPropertyValue_InContainer(Row));
    return {};
}

TSharedRef<FJsonObject> CaptureResearchArt()
{
    TMap<FString, TWeakObjectPtr<UObject>> Artwork;
    TSet<TSubclassOf<UFGSchematic>> Steps;
    int32 Trees = 0;
    bool Complete = true;
    for (TObjectIterator<UHWTree> It(RF_NoFlags); It; ++It)
    {
        const auto* Tree = *It;
        if (!Tree->HasAnyFlags(RF_ClassDefaultObject) || Tree->GetClass() == UHWTree::StaticClass()) continue;
        const auto Nodes = UFGResearchTree::GetNodes(Tree->GetClass());
        if (Nodes.IsEmpty()) continue;
        ++Trees;
        auto* Icon = UFGResearchTree::GetResearchTreeIcon(Tree->GetClass()).GetResourceObject();
        Complete &= IsValid(Cast<UTexture2D>(Icon));
        Artwork.Add(Tree->GetClass()->GetName(), Icon);
        for (const auto* Node : Nodes)
        {
            const auto Step = ReadResearchNode(Node);
            if (!Step) { Complete = false; continue; }
            Steps.Add(Step);
        }
    }
    for (const auto Step : Steps)
    {
        auto* Icon = UFGSchematic::GetItemIcon(Step).GetResourceObject();
        const auto* Small = FindFProperty<FObjectPropertyBase>(Step.Get(), TEXT("mSmallSchematicIcon"));
        Complete &= IsValid(Cast<UTexture2D>(Icon)) && Small &&
            Icon == Small->GetObjectPropertyValue_InContainer(Step->GetDefaultObject());
        Artwork.Add(Step->GetName(), Icon);
    }
    CollectGarbage(RF_NoFlags);
    auto Report = MakeShared<FJsonObject>();
    auto Icons = MakeShared<FJsonObject>();
    for (const auto& Pair : Artwork)
    {
        Complete &= Pair.Value.IsValid();
        Icons->SetStringField(Pair.Key, GetPathNameSafe(Pair.Value.Get()));
    }
    Report->SetBoolField(TEXT("retained"), Complete);
    Report->SetNumberField(TEXT("trees"), Trees);
    Report->SetNumberField(TEXT("steps"), Steps.Num());
    Report->SetObjectField(TEXT("icons"), Icons);
    return Report;
}

TArray<TSharedPtr<FJsonValue>> ReadBill(const FBill& Bill)
{
    TArray<TSharedPtr<FJsonValue>> Entries;
    for (const auto& Part : Bill)
    {
        auto Item = MakeShared<FJsonObject>();
        Item->SetStringField(TEXT("item"), GetPathNameSafe(Part.ItemClass.Get()));
        Item->SetNumberField(TEXT("amount"), Part.Amount);
        const auto Form = UFGItemDescriptor::GetForm(Part.ItemClass);
        Item->SetNumberField(TEXT("unitsPerDesignQuantity"),
            Form == EResourceForm::RF_LIQUID || Form == EResourceForm::RF_GAS ? 1000 : 1);
        Item->SetNumberField(TEXT("form"),static_cast<int32>(Form));
        Entries.Add(MakeShared<FJsonValueObject>(Item));
    }
    return Entries;
}

TArray<TSharedPtr<FJsonValue>> ReadAvailability(const TArray<UFGAvailabilityDependency*>& Rules)
{
    TArray<TSharedPtr<FJsonValue>> Out;
    for(const auto* Rule:Rules){
        if(!Rule)continue;
        auto Entry=MakeShared<FJsonObject>();
        if(const auto* Pickup=Cast<UFGItemPickedUpDependency>(Rule)){
            const auto* Items=FindFProperty<FMapProperty>(Pickup->GetClass(),TEXT("mItems"));
            const auto* All=FindFProperty<FBoolProperty>(Pickup->GetClass(),TEXT("mRequireAllItemsToBePickedUp"));
            if(!Items||!All)continue;
            FBill Required;
            for(const auto& [Item,Amount]:*Items->ContainerPtrToValuePtr<TMap<TSubclassOf<UFGItemDescriptor>,int32>>(Pickup))
                Required.Emplace(Item,Amount);
            Entry->SetStringField(TEXT("kind"),TEXT("pickup"));
            Entry->SetBoolField(TEXT("all"),All->GetPropertyValue_InContainer(Pickup));
            Entry->SetArrayField(TEXT("items"),ReadBill(Required));
        }else if(const auto* Purchase=Cast<UFGSchematicPurchasedDependency>(Rule)){
            const auto* All=FindFProperty<FBoolProperty>(Purchase->GetClass(),TEXT("mRequireAllSchematicsToBePurchased"));
            TArray<TSubclassOf<UFGSchematic>> Schematics;
            Purchase->GetSchematics(Schematics);
            TArray<TSharedPtr<FJsonValue>> Required;
            for(const auto Schema:Schematics)Required.Add(MakeShared<FJsonValueString>(GetPathNameSafe(Schema.Get())));
            Entry->SetStringField(TEXT("kind"),Purchase->IsA<UFGSchematicNotPurchasedDependency>()?TEXT("notPurchased"):TEXT("purchase"));
            Entry->SetBoolField(TEXT("all"),!All||All->GetPropertyValue_InContainer(Purchase));
            Entry->SetArrayField(TEXT("schematics"),MoveTemp(Required));
        }else if(const auto* Phase=Cast<UFGGamePhaseReachedDependency>(Rule)){
            const auto* Exact=FindFProperty<FBoolProperty>(Phase->GetClass(),TEXT("mOnlyAllowInSelectedPhase"));
            Entry->SetStringField(TEXT("kind"),TEXT("nativePhase"));
            Entry->SetNumberField(TEXT("phase"),Phase->GetGamePhase());
            Entry->SetBoolField(TEXT("exact"),Exact&&Exact->GetPropertyValue_InContainer(Phase));
        }else if(const auto* Rift=Cast<UHWRiftDeliveryGate>(Rule)){
            Entry->SetStringField(TEXT("kind"),TEXT("riftPhase"));
            Entry->SetNumberField(TEXT("phase"),Rift->Required);
        }else{
            Entry->SetStringField(TEXT("kind"),TEXT("other"));
            Entry->SetStringField(TEXT("dependency"),Rule->GetClass()->GetPathName());
        }
        Out.Add(MakeShared<FJsonValueObject>(Entry));
    }
    return Out;
}

TMap<FString,FString> NativeResearchRequirements()
{
    TMap<FString,FString> Values;
    for(const TCHAR* Tree:{TEXT("Quartz"),TEXT("Caterium"),TEXT("Sulfur")}){
        const FString Name=FString(TEXT("BPD_ResearchTree_"))+Tree;
        auto* Class=LoadClass<UFGResearchTree>(nullptr,*FString::Printf(
            TEXT("/Game/FactoryGame/Schematics/Research/%s.%s_C"),*Name,*Name));
        if(!Class)continue;
        const auto Rules=ReadAvailability(UFGResearchTree::GetUnlockDependencies(Class));
        FString Serialized;
        FJsonSerializer::Serialize(Rules,TJsonWriterFactory<>::Create(&Serialized));
        Values.Add(Tree,MoveTemp(Serialized));
    }
    return Values;
}

void CaptureEquipment(FJsonObject& Equipment,UClass* Type)
{
    if(!Type||Equipment.HasField(Type->GetPathName()))return;
    const auto* Actor=Cast<AActor>(Type->GetDefaultObject());
    if(!Actor)return;
    auto Data=MakeShared<FJsonObject>();
    if(const auto* Factory=Cast<AFGBuildableFactory>(Actor)){
        const auto* Power=FindFProperty<FFloatProperty>(Type,TEXT("mPowerConsumption"));
        Data->SetNumberField(TEXT("drawMW"),Power&&Factory->RunsOnPower()?Power->GetPropertyValue_InContainer(Factory):0.);
    }
    if(const auto* Generator=Cast<AFGBuildableGenerator>(Actor))
        if(const auto* Power=FindFProperty<FFloatProperty>(Type,TEXT("mPowerProduction")))
            Data->SetNumberField(TEXT("generationMW"),Power->GetPropertyValue_InContainer(Generator));
    if(const auto* Burner=Cast<AFGBuildableGeneratorFuel>(Actor)){
        TArray<TSharedPtr<FJsonValue>> Fuel;
        for(const auto& Class:Burner->GetDefaultFuelClasses())
            Fuel.Add(MakeShared<FJsonValueString>(Class.ToString()));
        Data->SetArrayField(TEXT("fuel"),MoveTemp(Fuel));
        if(Burner->GetRequiresSupplementalResource())
            Data->SetStringField(TEXT("supplemental"),GetPathNameSafe(Burner->GetSupplementalResourceClass().Get()));
    }
    Equipment.SetObjectField(Type->GetPathName(),Data);
}

void Capture(TSharedRef<FJsonObject> Row, UClass* Type,FJsonObject& Equipment)
{
    if (const auto* Recipe = Cast<UFGRecipe>(Type->GetDefaultObject()))
    {
        Row->SetStringField(TEXT("kind"), TEXT("recipe"));
        Row->SetArrayField(TEXT("ingredients"), ReadBill(Recipe->GetIngredients()));
        Row->SetArrayField(TEXT("products"), ReadBill(Recipe->GetProducts()));
        Row->SetNumberField(TEXT("seconds"), Recipe->GetManufacturingDuration());
        Row->SetNumberField(TEXT("manualSeconds"), Recipe->GetManualManufacturingDuration());
        TArray<TSharedPtr<FJsonValue>> Producers;
        for (const auto Producer : UFGRecipe::GetProducedIn(Type)){
            Producers.Add(MakeShared<FJsonValueString>(GetPathNameSafe(Producer.Get())));
            CaptureEquipment(Equipment,Producer.Get());
        }
        Row->SetArrayField(TEXT("producers"), MoveTemp(Producers));
        TArray<TSharedPtr<FJsonValue>> Builds;
        for(const auto& Product:Recipe->GetProducts())
            if(Product.ItemClass&&Product.ItemClass->IsChildOf(UFGBuildDescriptor::StaticClass())){
                const auto* Binding=FindFProperty<FObjectPropertyBase>(Product.ItemClass.Get(),TEXT("mBuildableClass"));
                auto* Built=Binding?Cast<UClass>(Binding->GetObjectPropertyValue_InContainer(Product.ItemClass->GetDefaultObject())):nullptr;
                if(!Built)continue;
                Builds.Add(MakeShared<FJsonValueString>(Built->GetPathName()));
                CaptureEquipment(Equipment,Built);
            }
        Row->SetArrayField(TEXT("builds"),MoveTemp(Builds));
    }
    else if (Type->IsChildOf(UFGSchematic::StaticClass()))
    {
        Row->SetStringField(TEXT("kind"), TEXT("schematic"));
        Row->SetNumberField(TEXT("tier"), UFGSchematic::GetTechTier(Type));
        Row->SetNumberField(TEXT("schematicType"),static_cast<int32>(UFGSchematic::GetType(Type)));
        Row->SetArrayField(TEXT("cost"), ReadBill(UFGSchematic::GetCost(Type)));
        TArray<TSharedPtr<FJsonValue>> Grants, Dependencies;
        TArray<UFGAvailabilityDependency*> AvailabilityRules;
        for (const auto* Unlock : UFGSchematic::GetUnlocks(Type))
            if (const auto* Recipes = Cast<UFGUnlockRecipe>(Unlock))
                for (const auto Granted : Recipes->GetRecipesToUnlock())
                    Grants.Add(MakeShared<FJsonValueString>(GetPathNameSafe(Granted.Get())));
        const auto* Field = FindFProperty<FArrayProperty>(Type, TEXT("mSchematicDependencies"));
        int32 PhaseGate=0;
        if (Field)
        {
            const auto* Entry = CastField<FObjectPropertyBase>(Field->Inner);
            FScriptArrayHelper Availability(Field, Field->ContainerPtrToValuePtr<void>(Type->GetDefaultObject()));
            for (int32 Index = 0; Entry && Index < Availability.Num(); ++Index)
            {
                auto* Dependency=Entry->GetObjectPropertyValue(Availability.GetRawPtr(Index));
                if(auto* Rule=Cast<UFGAvailabilityDependency>(Dependency))AvailabilityRules.Add(Rule);
                if(const auto* Phase=Cast<UHWRiftDeliveryGate>(Dependency))PhaseGate=FMath::Max(PhaseGate,Phase->Required);
                const auto* Purchased = Cast<UFGSchematicPurchasedDependency>(Dependency);
                if (!Purchased) continue;
                TArray<TSubclassOf<UFGSchematic>> Schematics;
                Purchased->GetSchematics(Schematics);
                for (const auto Schematic : Schematics)
                    Dependencies.Add(MakeShared<FJsonValueString>(GetPathNameSafe(Schematic.Get())));
            }
        }
        Row->SetArrayField(TEXT("grants"), MoveTemp(Grants));
        Row->SetArrayField(TEXT("prerequisites"), MoveTemp(Dependencies));
        Row->SetNumberField(TEXT("phaseGate"),PhaseGate);
        Row->SetArrayField(TEXT("availability"),ReadAvailability(AvailabilityRules));
    }
    else
    {
        Row->SetStringField(TEXT("kind"), TEXT("class"));
        Row->SetStringField(TEXT("base"), GetPathNameSafe(Type->GetSuperClass()));
    }
}
}
#endif

FString UHighwaterDefinitionAudit::CaptureEffectiveDefinitions(const TArray<FString>& Paths)
{
    return UHighwaterWorld::CaptureEffectiveDefinitions(Paths);
}

FString UHighwaterWorld::CaptureEffectiveDefinitions(const TArray<FString>& Paths)
{
#if WITH_EDITOR
    if (!IsRunningCommandlet() || Paths.Num() > 5000) return TEXT("Commandlet-only definition capture");
    TStrongObjectPtr<UWorld> World(NewObject<UWorld>());
    World->WorldType = EWorldType::EditorPreview;
    TStrongObjectPtr<UHighwaterWorld> Campaign(NewObject<UHighwaterWorld>(World.Get()));
    TStrongObjectPtr<UModContentRegistry> Registry(NewObject<UModContentRegistry>(World.Get()));
    TMap<FString,TStrongObjectPtr<UClass>> Requested;
    for(const auto& Path:Paths)Requested.Emplace(Path,TStrongObjectPtr<UClass>(FSoftClassPath(Path).TryLoadClass<UObject>()));
    const auto NativeResearchBefore=NativeResearchRequirements();
    Campaign->BuildCampaignDefinitions(Registry.Get());
    if(Campaign->bReady)Campaign->PatchProducts();
    const auto NativeResearchApplied=NativeResearchRequirements();
    auto Data = MakeShared<FJsonObject>();
    Data->SetBoolField(TEXT("ready"), Campaign->bReady);
    HWAuditFieldResources(*Data);
    HWAuditUtilityGrants(*Data);
    TArray<TSharedPtr<FJsonValue>> Burners;
    for(int32 I=0;I<=6;++I)Burners.Add(MakeShared<FJsonValueNumber>(HWIntegratedBurners(I)));
    Data->SetArrayField(TEXT("burnersByLesson"),MoveTemp(Burners));
    TSet<UClass*> Registered;
    for(const auto& Entry:Registry->GetRegisteredSchematics())
        if(!Entry.HasAnyFlags(EGameObjectRegistrationFlags::Removed|EGameObjectRegistrationFlags::Unregistered))
            if(auto* Class=Cast<UClass>(Entry.RegisteredObject.Get()))Registered.Add(Class);
    TMap<UClass*,TSet<UClass*>> Research;
    TMap<UClass*,TArray<TSharedPtr<FJsonValue>>> TreeAvailability;
    bool bResearchComplete=true;
    for(TObjectIterator<UFGResearchTree> It(RF_NoFlags);It;++It){
        if(!It->HasAnyFlags(RF_ClassDefaultObject))continue;
        const auto Nodes=UFGResearchTree::GetNodes(It->GetClass());
        const bool Authored=It->IsA<UHWTree>();
        if(Nodes.IsEmpty()||(!Authored&&!It->GetClass()->GetPathName().StartsWith(TEXT("/Game/FactoryGame/Schematics/Research/"))))continue;
        if(!HWAuditResearchParents(*It,Research)){
            if(Authored)bResearchComplete=false;
            continue;
        }
        const auto Rules=ReadAvailability(UFGResearchTree::GetUnlockDependencies(It->GetClass()));
        for(const auto* Node:Nodes)if(const auto Step=ReadResearchNode(Node))TreeAvailability.Add(Step.Get(),Rules);
    }
    Data->SetBoolField(TEXT("researchDependenciesComplete"),bResearchComplete);
    for(TObjectIterator<UClass> It;It;++It){
        auto* Type=*It;
        if(Type->HasAnyClassFlags(CLASS_Abstract|CLASS_Deprecated)||
           (!Type->IsChildOf(UFGRecipe::StaticClass())&&!Type->IsChildOf(UFGSchematic::StaticClass())))continue;
        const FString Path=Type->GetPathName();
        if(Path.StartsWith(TEXT("/Script/Highwater."))||Path.StartsWith(TEXT("/Game/FactoryGame/")))
            if(!Requested.Contains(Path))Requested.Emplace(Path,TStrongObjectPtr<UClass>(Type));
    }
    // A loaded schematic may be the only place that references an otherwise
    // unloaded native build recipe. Include its actual granted classes.
    TArray<UClass*> Granted;
    for(const auto& [Path,Type]:Requested)
        if(Type.IsValid()&&Type->IsChildOf(UFGSchematic::StaticClass()))
            for(const auto* Unlock:UFGSchematic::GetUnlocks(Type.Get()))
                if(const auto* Recipes=Cast<UFGUnlockRecipe>(Unlock))
                    for(const auto Recipe:Recipes->GetRecipesToUnlock())if(Recipe)Granted.Add(Recipe.Get());
    for(auto* Type:Granted)if(!Requested.Contains(Type->GetPathName()))
        Requested.Emplace(Type->GetPathName(),TStrongObjectPtr<UClass>(Type));
    auto Definitions = MakeShared<FJsonObject>();
    auto Equipment=MakeShared<FJsonObject>();
    auto* Integrated=LoadClass<AFGBuildableGeneratorFuel>(nullptr,TEXT("/Game/FactoryGame/Buildable/Factory/GeneratorBiomass/Build_GeneratorIntegratedBiomass.Build_GeneratorIntegratedBiomass_C"));
    CaptureEquipment(*Equipment,Integrated);
    for (const auto& [Path,Type] : Requested)
    {
        auto Row = MakeShared<FJsonObject>();
        if (Type.IsValid()) Capture(Row, Type.Get(),*Equipment);
        else Row->SetStringField(TEXT("kind"), TEXT("missing"));
        if (Type.IsValid()&&Type->IsChildOf(UFGSchematic::StaticClass())){
            const auto* Parents=Research.Find(Type.Get());
            Row->SetBoolField(TEXT("registered"),Registered.Contains(Type.Get())||Path.StartsWith(TEXT("/Game/FactoryGame/"))||Parents);
            TArray<TSharedPtr<FJsonValue>> Links;
            if(Parents)
                for(const auto* Parent:*Parents)Links.Add(MakeShared<FJsonValueString>(GetPathNameSafe(Parent)));
            Row->SetArrayField(TEXT("researchParents"),MoveTemp(Links));
            if(const auto* Rules=TreeAvailability.Find(Type.Get()))Row->SetArrayField(TEXT("researchAvailability"),*Rules);
        }
        Definitions->SetObjectField(Path, Row);
    }
    Data->SetObjectField(TEXT("definitions"), Definitions);
    Data->SetObjectField(TEXT("equipment"),Equipment);
    auto Phases = MakeShared<FJsonObject>();
    for (const auto& Entry : Campaign->Original)
        if (const auto* Phase = Entry.Key.Get()) Phases->SetArrayField(Phase->GetName(), ReadBill(Phase->mCosts));
    Data->SetObjectField(TEXT("phaseBills"), Phases);
    TArray<TSharedPtr<FJsonValue>> Shipments;
    auto* Reflector = LoadClass<UFGItemDescriptor>(nullptr,
        TEXT("/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C"));
    for (int32 Index = 0; Index < HWGuideLength(); ++Index)
    {
        FFactoryDefinition Definition;
        Definition.Id = AHWLogbook::GuideId(Index);
        HWDescribeGuideRow(Index, Definition);
        if (Definition.Shipment == EFactoryShipmentAction::None) continue;
        const UFGGamePhase* Native = nullptr;
        if (Definition.NativePhase > 0)
            for (const auto& Entry : Campaign->Original)
                if (const auto* Phase = Entry.Key.Get(); Phase && Phase->GetName().EndsWith(FString::FromInt(Definition.NativePhase)))
                    Native = Phase;
        auto Row = MakeShared<FJsonObject>();
        Row->SetStringField(TEXT("id"), Definition.Id.ToString());
        Row->SetStringField(TEXT("movement"), Definition.Movement.ToString());
        Row->SetNumberField(TEXT("guideRow"), Index);
        Row->SetNumberField(TEXT("nativePhase"), Definition.NativePhase);
        if(Native)Row->SetNumberField(TEXT("nativePhaseState"),Native->mGamePhase);
        Row->SetBoolField(TEXT("ending"), Definition.bEndsTrack);
        Row->SetArrayField(TEXT("bill"), ReadBill(HWShipmentBill(Definition, Native, Reflector)));
        Shipments.Add(MakeShared<FJsonValueObject>(Row));
    }
    Data->SetArrayField(TEXT("shipments"), MoveTemp(Shipments));
    Campaign->UndoCampaignActivation();
    const auto NativeResearchAfter=NativeResearchRequirements();
    Data->SetBoolField(TEXT("pickupGateRestored"),NativeResearchBefore.Num()==3 &&
        NativeResearchAfter.OrderIndependentCompareEqual(NativeResearchBefore) &&
        !NativeResearchApplied.OrderIndependentCompareEqual(NativeResearchBefore));
    if (Campaign->bReady) Data->SetObjectField(TEXT("researchArt"), CaptureResearchArt());
    FString Result;
    FJsonSerializer::Serialize(Data, TJsonWriterFactory<>::Create(&Result));
    return Result;
#else
    return {};
#endif
}

FString UHighwaterDefinitionAudit::VerifyLegacyReplay()
{
#if WITH_EDITOR
    if (!IsRunningCommandlet()) return TEXT("Commandlet-only migration fixture");
    auto* World = UWorld::CreateWorld(EWorldType::EditorPreview, false, FName(TEXT("HighwaterOfflineMigration")));
    if (!World) return TEXT("Unable to create the migration fixture");
    const FString Result = [&]() -> FString
    {
        auto* Book = World->SpawnActor<AHWLogbook>();
        auto* Stand=World->SpawnActor<AHWPlantFieldCrusher>();
        auto* Sites=World->SpawnActor<AOutpostWorldState>();
        auto* Discoveries=World->SpawnActor<AAnomalyDiscoveryState>();
        auto* Player=World->SpawnActor<APlayerState>();
        auto* Other=World->SpawnActor<AActor>();
        TStrongObjectPtr<UHighwaterWorld> Campaign(NewObject<UHighwaterWorld>(World));
        const FString Item=AuditPlate;
        auto* Class=FSoftClassPath(Item).TryLoadClass<UFGItemDescriptor>();
        auto* Recipe=FSoftClassPath(AuditRecipe).TryLoadClass<UFGRecipe>();
        FString Error;
        const auto* Plan=ResolveAuditGuide(World,false,Error);
        if(!Plan||!Campaign->Guide.Resolve(*Plan,Error))return TEXT("Fixture guide: ")+Error;
        if(!Book||!Stand||!Sites||!Discoveries||!Player||!Other||!Class||!Recipe)
            return TEXT("Missing a legacy save actor, recipe or item");
        Campaign->Book=Book;
        Campaign->ActivePlan=Plan->Stamp;
        Book->Expedition = 8;
        Book->Delivered.Add(Item, 7);
        Book->DriveOwners.Add(Stand->GetName());
        const auto* Current=FindFProperty<FClassProperty>(Stand->GetClass(),TEXT("mCurrentRecipe"));
        const auto* ActiveBatches=FindFProperty<FIntProperty>(Stand->GetClass(),TEXT("SavedBatches"));
        const auto* SavedSites=FindFProperty<FArrayProperty>(Sites->GetClass(),TEXT("Sites"));
        const auto* SavedClaims=FindFProperty<FMapProperty>(Discoveries->GetClass(),TEXT("Claims"));
        const auto* SavedPins=FindFProperty<FArrayProperty>(Stand->GetClass(),TEXT("PendingJobRevisions"));
        const auto* ActivePin=FindFProperty<FStrProperty>(Stand->GetClass(),TEXT("ActiveJobRevision"));
        if(!Current||!ActiveBatches||!SavedSites||!SavedClaims||!SavedPins||!ActivePin)
            return TEXT("A saved job, site or discovery property is missing");
        Current->SetObjectPropertyValue_InContainer(Stand,Recipe);
        ActiveBatches->SetPropertyValue_InContainer(Stand,2);
        Stand->PendingJobs.Add(Recipe);
        Stand->PendingAmounts.Add(3);
        auto& Pins=*SavedPins->ContainerPtrToValuePtr<TArray<FString>>(Stand);
        auto& Occupied=SavedSites->ContainerPtrToValuePtr<TArray<FOutpostSiteState>>(Sites)->AddDefaulted_GetRef();
        Occupied.Id=FGuid::NewGuid();
        auto& Socket=Occupied.Sockets.AddDefaulted_GetRef();
        Socket.SocketId=UOutpostLayoutLibrary::GetEquipmentAnchors()[0].Id;
        Socket.ProviderId=TEXT("Highwater");
        if(!Socket.Identity.Bind(Stand,World))return TEXT("Unable to bind the saved pad");
        Socket.Occupant=Other;
        auto& Claims=*SavedClaims->ContainerPtrToValuePtr<TMap<FGuid,FAnomalyClaim>>(Discoveries);
        const FGuid ClaimId=FGuid::NewGuid();
        auto& Claim=Claims.Add(ClaimId);
        Claim.Discovery=TEXT("FactoryAnomalies.Discovery.MercerSphere");
        Claim.Player=Player;
        Claim.Reward=Class;
        Claim.Outstanding=2;
        TMap<FString,int32> Prepared;
        Book->Delivered.Add(TEXT("/Game/Missing.Missing_C"),2);
        if(Book->PrepareLegacyCredits(Prepared,Error)||Prepared.Num()||Book->AcceptedByTarget.Num()||Book->BoundPlan.IsBound())
            return TEXT("An invalid legacy item changed the saved ledger");
        Book->Delivered.Remove(TEXT("/Game/Missing.Missing_C"));
        if(!Book->PrepareLegacyCredits(Prepared,Error)||
           Campaign->ValidateLoadedCampaignState(Sites,Discoveries,true,Error)||Book->BoundPlan.IsBound()||
           !Pins.IsEmpty()||Claim.Outstanding!=2||Socket.Occupant!=Other||Book->AcceptedByTarget.Num())
            return TEXT("A mismatched occupied pad failed to reject the migration without writes");
        Socket.Occupant=Stand;
        const FName StandName=Stand->GetFName();
        if(!Stand->Rename(TEXT("OfflineWorkshopCellUnloaded"),nullptr,REN_DoNotDirty|REN_NonTransactional))
            return TEXT("Unable to detach the synthetic workshop cell");
        Socket.Occupant=nullptr;
        if(Socket.Identity.Resolve(World)||!Campaign->ValidateLoadedCampaignState(Sites,Discoveries,true,Error))
            return TEXT("The unloaded occupied pad did not retain its reservation: ")+Error;
        if(!Stand->Rename(*StandName.ToString(),nullptr,REN_DoNotDirty|REN_NonTransactional)||
           Socket.Identity.Resolve(World)!=Stand)return TEXT("The exact occupied pad failed to rebind");
        Socket.Occupant=Stand;
        Claim.Outstanding=-1;
        if(Campaign->ValidateLoadedCampaignState(Sites,Discoveries,true,Error)||Book->AcceptedByTarget.Num()||!Pins.IsEmpty())
            return TEXT("Invalid reward claim was allowed or changed other migration state");
        Claim.Outstanding=2;
        Stand->PendingAmounts[0]=0;
        if(!Campaign->ValidateLoadedCampaignState(Sites,Discoveries,true,Error)||Stand->CheckSavedJobs(true,Error)||
           Stand->RestoreJobPins(true,Error)||Book->AcceptedByTarget.Num()||!Pins.IsEmpty()||Stand->PendingAmounts[0]!=0)
            return TEXT("Invalid workshop blocked campaign, passed local validation or changed saved state");
        Stand->PendingAmounts[0]=3;
        if(!Campaign->ValidateLoadedCampaignState(Sites,Discoveries,true,Error))
            return TEXT("Combined migration preparation failed: ")+Error;
        const FString Target = AHWLogbook::CreditKey(AHWLogbook::GuideId(8), Class);
        Book->BindPlan(Plan->Stamp,Campaign->Guide,&Prepared);
        if(!Stand->RestoreJobPins(true,Error)||Pins.Num()!=1||
           !Book->ValidateBoundProgress(Plan->Stamp,Campaign->Guide,Error)||
           Book->AcceptedByTarget.FindRef(Target)!=7||Book->Delivered.FindRef(Item)!=7||Book->MigrationId.IsNone())
            return TEXT("A valid combined migration failed or changed paid amounts: ")+Error;
        const auto Pinned=Pins;
        const FString Active=ActivePin->GetPropertyValue_InContainer(Stand);
        TMap<FString,int32> Replay{{Target, 99}};
        Book->BindPlan(Plan->Stamp,Campaign->Guide,&Replay);
        if(!Campaign->ValidateLoadedCampaignState(Sites,Discoveries,false,Error)||
           !Stand->RestoreJobPins(false,Error)||Pins!=Pinned||Active.IsEmpty()||
           ActivePin->GetPropertyValue_InContainer(Stand)!=Active||ActiveBatches->GetPropertyValue_InContainer(Stand)!=2||
           Stand->PendingAmounts[0]!=3||Book->AcceptedByTarget.FindRef(Target)!=7||Replay.FindRef(Target)!=99||
           Claims.Num()!=1||Claim.Outstanding!=2||Socket.Identity.Resolve(World,Socket.Occupant)!=Stand)
            return TEXT("Replaying the migration changed the job, claim, credit or occupied seat: ")+Error;
        return TEXT("Active and queued jobs, pending claim, partial credits, occupied socket, rejection and migration replay passed");
    }();
    World->DestroyWorld(false);
    return Result;
#else
    return {};
#endif
}

FString UHighwaterDefinitionAudit::VerifyResolvedShipment()
{
#if WITH_EDITOR
    if(!IsRunningCommandlet())return TEXT("Commandlet-only shipment fixture");
    auto* World=UWorld::CreateWorld(EWorldType::EditorPreview,false,FName(TEXT("HighwaterOfflineShipment")));
    if(!World)return TEXT("Unable to create the shipment fixture");
    const FString Result=[&]() -> FString{
        FString Error;
        const auto* Plan=ResolveAuditGuide(World,true,Error);
        TStrongObjectPtr<UHighwaterWorld> Campaign(NewObject<UHighwaterWorld>(World));
        if(!Plan||!Campaign->Guide.Resolve(*Plan,Error))return TEXT("Unable to resolve production guide: ")+Error;
        Campaign->ActivePlan=Plan->Stamp;
        auto* Book=World->SpawnActor<AHWLogbook>();
        Campaign->Book=Book;
        if(!Book)return TEXT("Unable to spawn the shipment ledger");
        Book->BindPlan(Plan->Stamp,Campaign->Guide);
        const auto* Order=Campaign->Guide.Find(TEXT("GuideAudit.BeforeAlignment"));
        if(!Order||Order->PhaseSlot!=INDEX_NONE||Order->Motion!=7)return TEXT("Custom order changed phase or motion identity");
        TArray<int32> Native;
        TSet<int32> Motions;
        int32 Shipments=0, NativeSlots=0, Endings=0;
        for(const auto& Row:Campaign->Guide.Rows){
            if(Row.Action==EFactoryShipmentAction::None)continue;
            ++Shipments;
            Motions.Add(Row.Motion);
            Endings+=Row.bEndsTrack;
            NativeSlots+=Row.PhaseSlot!=INDEX_NONE;
            if(Row.NativePhase)Native.Add(Row.NativePhase);
        }
        if(Shipments!=9||NativeSlots!=8||Motions.Num()!=8||Endings!=1||Native!=TArray<int32>{1,2,3,4,5})
            return TEXT("The ninth shipment changed native phases, movement choices or ending");
        for(int32 Index=0;Index<27;++Index)
            if(!Book->AdvanceGuide(Campaign->Guide,AHWLogbook::GuideId(Index)))
                return TEXT("A required campaign checkpoint did not advance");
        if(Book->GuideTarget!=Order->Id||Book->Expedition!=27)
            return TEXT("The resolved cursor skipped the custom order");
        const auto Item=Order->Cost[0].ItemClass;
        const FString Key=AHWLogbook::CreditKey(Order->Id,Item.Get());
        Campaign->SiteRift=7;
        // The editor SDK stubs the inventory transport. Feed accepted units into
        // the same authoritative settlement path used by the shipping terminal.
        int32 Items=2;
        const auto Accept=[&](TSubclassOf<UFGItemDescriptor> Asked,int32 Due)
        {
            const int32 Accepted=Asked==Item?FMath::Min(Items,Due):0;
            Items-=Accepted;
            return Accepted;
        };
        if(Campaign->SettleCustomShipment(*Order,Accept)||Book->AcceptedByTarget.FindRef(Key)!=2||
           Items!=0||Book->GuideTarget!=Order->Id)
            return FString::Printf(TEXT("Partial custom payment failed: balance=%d inventory=%d target=%s"),
                Book->AcceptedByTarget.FindRef(Key),Items,*Book->GuideTarget.ToString());
        Items=4;
        if(!Book->ValidateBoundProgress(Plan->Stamp,Campaign->Guide,Error)||
           !Campaign->SettleCustomShipment(*Order,Accept)||Items!=1||Book->AcceptedByTarget.Contains(Key)||
           !Book->CompletedGuide.Contains(Order->Id)||Book->GuideTarget!=AHWLogbook::GuideId(27)||Book->CustomMotionClip!=7||
           Campaign->SettleCustomShipment(*Order,Accept)||Items!=1)
            return TEXT("Production shipment settlement, replay or alignment target failed: ")+Error;
        if(!Book->AdvanceGuide(Campaign->Guide,AHWLogbook::GuideId(27))||
           Book->GuideTarget!=FHighwaterGuide::Complete||!Book->ValidateBoundProgress(Plan->Stamp,Campaign->Guide,Error))
            return TEXT("Final native phase did not complete the guide exactly once");
        return TEXT("Ninth shipment, partial payment, replay, eight motions, eight phase slots, five native phases and one ending passed");
    }();
    World->DestroyWorld(false);
    return Result;
#else
    return {};
#endif
}
