#include "HighwaterWorldModule.h"

#include "CampaignStartup.h"
#include "Discovery/AnomalyDiscovery.h"
#include "IndustryProviderRegistry.h"
#include "OutpostProviderRegistry.h"
#include "OutpostProfile.h"
#include "Registry/ModContentRegistry.h"
#include "WorksCatalog.h"
#include "FactorySettings.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "Misc/PackageName.h"
#include "OutpostCampaignSite.h"
#include "UObject/SoftObjectPath.h"
#include "Works.h"

void HWDescribeGuideRow(int32 Index, FFactoryDefinition& Row);

namespace
{
#include "CampaignLegacyIds.inl"
const FName Activation(TEXT("Highwater.Activate"));
const FName ImportVersion(TEXT("Highwater.Import.8_2_1-to-1"));
}

FName AHWLogbook::GuideId(int32 Index)
{
    if (Index==UE_ARRAY_COUNT(GuideRows)) return FHighwaterGuide::Complete;
    return Index>=0&&Index<UE_ARRAY_COUNT(GuideRows)?GuideRows[Index]:NAME_None;
}

FName AHWLogbook::OrderId(const UClass* Schematic)
{
    if (!Schematic) return NAME_None;
    const FString Path=Schematic->GetPathName();
    for (const auto& Pair:OldOrders) if (Path.Equals(Pair.Key,ESearchCase::IgnoreCase)) return Pair.Value;
    return FName(*Path);
}

FString AHWLogbook::CreditKey(FName Target,const UClass* Item)
{
    return !Target.IsNone()&&Item?Target.ToString()+TEXT("|")+Item->GetPathName():FString();
}

bool AHWLogbook::PrepareLegacyCredits(TMap<FString,int32>& Prepared,FString& Error) const
{
    const FName Guide=GuideId(Expedition);
    if (Guide.IsNone()||!AcceptedByTarget.IsEmpty()||!MigrationId.IsNone())
    {
        Error=TEXT("Legacy ledger has an invalid guide position or contains an unfinished migration");
        return false;
    }
    TMap<FString,int32> Copy;
    int64 Before=0;
    for (const auto& [Legacy,Amount]:Delivered)
    {
        FString TargetPath,ItemPath;
        FName Target=Guide;
        if (Legacy.Split(TEXT("|"),&TargetPath,&ItemPath))
            Target=OrderId(FSoftClassPath(TargetPath).TryLoadClass<UFGSchematic>());
        else ItemPath=Legacy;
        auto* Item=FSoftClassPath(ItemPath).TryLoadClass<UFGItemDescriptor>();
        const FString Key=CreditKey(Target,Item);
        if (Amount<=0||Key.IsEmpty()||Target==FHighwaterGuide::Complete||Copy.Contains(Key))
        {
            Error=FString::Printf(TEXT("Cannot migrate paid balance %s. Keep the old release or supply a verified alias."),*Legacy);
            return false;
        }
        Copy.Add(Key,Amount);
        Before+=Amount;
    }
    int64 After=0;
    for (const auto& Entry:Copy) After+=Entry.Value;
    if (Before!=After) return false;
    Prepared=MoveTemp(Copy);
    return true;
}

bool AHWLogbook::ValidateBoundProgress(const FFactoryPlanStamp& Plan,const FHighwaterGuide& Guide,FString& Error) const
{
    if(!BoundPlan.Matches(Plan)){
        Error=TEXT("Highwater save requires the matching structural revision or a declared migration.");
        return false;
    }
    TSet<FName> Prefix;
    if(!Guide.Prefix(GuideTarget,Prefix)||Guide.LegacyPosition(GuideTarget)!=Expedition||
       CompletedGuide.Num()!=Prefix.Num()||
       (!MigrationId.IsNone()&&MigrationId!=ImportVersion)){
        Error=TEXT("The saved Highwater guide cursor or migration receipt is unsupported.");
        return false;
    }
    for(FName Id:Prefix)
        if(!CompletedGuide.Contains(Id)){
            Error=TEXT("The saved guide contains a gap before its current target.");
            return false;
        }
    for(const auto& [Key,Quantity]:AcceptedByTarget){
        FString Target,Item;
        if(Quantity<=0||!Key.Split(TEXT("|"),&Target,&Item)||!FSoftClassPath(Item).TryLoadClass<UFGItemDescriptor>()||
           (Target!=GuideTarget.ToString()&&!Target.StartsWith(TEXT("Highwater.Order."))&&
            !FSoftClassPath(Target).TryLoadClass<UFGSchematic>())){
            Error=FString::Printf(TEXT("The saved paid balance %s is unavailable or malformed."),*Key);
            return false;
        }
        if(const auto* Row=Guide.Find(GuideTarget); Row && Row->Action==EFactoryShipmentAction::Order && Target==GuideTarget.ToString()){
            const auto* Limit=Row->Cost.FindByPredicate([&](const auto& Cost){return Cost.ItemClass->GetPathName()==Item;});
            if(!Limit||Quantity>Limit->Amount){
                Error=TEXT("The custom shipment contains a paid balance outside its declared bill.");
                return false;
            }
        }
    }
    return true;
}

void AHWLogbook::BindPlan(const FFactoryPlanStamp& Plan,const FHighwaterGuide& Guide,TMap<FString,int32>* Migrated)
{
    if (!HasAuthority()||BoundPlan.IsBound()) return;
    const auto Target=GuideId(Expedition);
    TSet<FName> Prefix;
    if(!Guide.Prefix(Target,Prefix)||Prefix.Num()!=Expedition) return;
    if (Migrated)
    {
        AcceptedByTarget=MoveTemp(*Migrated);
        MigrationId=ImportVersion;
        // The old key/value map remains available for diagnosis. Runtime credit reads use AcceptedByTarget.
    }
    GuideTarget=Target;
    CompletedGuide=MoveTemp(Prefix);
    BoundPlan=Plan;
    ForceNetUpdate();
}

void AHWLogbook::SetGuideIndex(int32 Index)
{
    if (Index==Expedition&&!GuideTarget.IsNone()) return;
    const auto* Campaign=GetWorld()?GetWorld()->GetSubsystem<UHighwaterWorld>():nullptr;
    const FName Target=GuideId(Index);
    if (Target.IsNone()) return;
    if(Campaign){
        if(!Campaign->Guide.Prefix(Target,CompletedGuide)) return;
    }else{
        CompletedGuide.Reset();
        for (int32 I=0;I<Index;++I) CompletedGuide.Add(GuideRows[I]);
    }
    Expedition=Index;
    GuideTarget=Target;
}

bool AHWLogbook::AdvanceGuide(const FHighwaterGuide& Guide,FName Expected)
{
    if(!HasAuthority()||GuideTarget!=Expected||CompletedGuide.Contains(Expected)) return false;
    const FName Next=Guide.Next(Expected);
    if(Next.IsNone()) return false;
    ClearGuideCredits(Expected);
    CompletedGuide.Add(Expected);
    GuideTarget=Next;
    Expedition=Guide.LegacyPosition(Next);
    ForceNetUpdate();
    return true;
}

void AHWLogbook::ClearGuideCredits(FName Target)
{
    const FString Prefix=Target.ToString()+TEXT("|");
    for (auto It=AcceptedByTarget.CreateIterator();It;++It)
        if (It.Key().StartsWith(Prefix,ESearchCase::IgnoreCase)) It.RemoveCurrent();
}

bool UHighwaterWorld::PrepareActivation(const FFactoryResolvedPlan& Plan,FString& Failure)
{
    if(!ActivePlan.Matches(Plan.Stamp)&&!Guide.Resolve(Plan,Failure))return false;
    ActivePlan=Plan.Stamp;
    bMigrateLedger=false;
    MigrationCredits.Reset();
    TWeakObjectPtr<AHWLogbook> Found;
    for (TActorIterator<AHWLogbook> It(GetWorld());It;++It)
    {
        if (Found.IsValid())
        {
            Failure=TEXT("More than one campaign ledger was loaded. Use a compatible copy of the original save.");
            return false;
        }
        Found=*It;
    }
    Book=Found;
    if (!Book.IsValid() || GetWorld()->GetNetMode()==NM_Client) return true;
    if (Book->BoundPlan.IsBound())
        return Book->ValidateBoundProgress(ActivePlan,Guide,Failure);
    if (!FParse::Param(FCommandLine::Get(),TEXT("HighwaterMigrateLegacy")))
    {
        Failure=TEXT("The pre-plan Highwater save requires explicit migration in a disposable copy. Use the release that created it or select a fresh save.");
        return false;
    }
    TSet<FName> Prefix;
    if(!Guide.Prefix(AHWLogbook::GuideId(Book->Expedition),Prefix)||Prefix.Num()!=Book->Expedition){
        Failure=TEXT("The selected course adds a prerequisite before the saved position. Use the matching course or a fresh save.");
        return false;
    }
    bMigrateLedger=Book->PrepareLegacyCredits(MigrationCredits,Failure);
    return bMigrateLedger;
}

FFactoryProvider HWMakeCampaignProvider(FName Plugin)
{
    auto Provider=UFactoryWorldPlan::NativeProvider(Plugin,TEXT("Highwater.Campaign"));
    Provider.Campaign=TEXT("Highwater");
    Provider.Pack.ContentRevision=2;
    for(FName Capability:{FName(TEXT("FactoryOutpost.Sites")),FName(TEXT("FactoryIndustry.Production"))})
        Provider.Pack.Requirements.AddDefaulted_GetRef().Id=Capability;
    FName Previous;
    const auto Add=[&](FName Id) -> FFactoryDefinition&
    {
        auto& Row=Provider.Definitions.AddDefaulted_GetRef();
        Row.Id=Id;
        Row.bEntry=Previous.IsNone();
        if(!Previous.IsNone())Row.Requires.Add(Previous);
        Previous=Id;
        return Row;
    };
    for(int32 I=0;I<UE_ARRAY_COUNT(GuideRows);++I){
        if(I==1)for(FName Lesson:LessonRows)Add(Lesson);
        HWDescribeGuideRow(I,Add(GuideRows[I]));
    }
    auto& Rule=Add(TEXT("Highwater.Campaign.Rules"));
    Rule.Handler=Activation;
    Rule.StructuralRevision=HWKeepConstructor()?4:3;
    Rule.Target=TEXT("FactoryOutpost.Sites");
    Rule.Field=TEXT("CampaignRecipeProvider");
    return Provider;
}

UHighwaterWorldModule::UHighwaterWorldModule()
{
    bRootModule=true;
    if (!HWCampaignEnabled()) return;
    ModSubsystems.Add(AAnomalyDiscoveryState::StaticClass());
    mChatCommands.Add(AAnomalySettingsCommand::StaticClass());
}

UOutpostProfile* HWCampaignHardware(UObject* Outer);
bool HWRegisterIndustry(UGameWorldModule* Owner,FString& Error);
void HWRegisterDrillRecipes(UModContentRegistry* Registry);

void UHighwaterWorldModule::DispatchLifecycleEvent(ELifecyclePhase Phase)
{
    auto* World=GetWorld();
    auto* Coordinator=World->GetSubsystem<UFactoryWorldPlan>();
    FString Error;
    if (Coordinator && Phase==ELifecyclePhase::CONSTRUCTION)
    {
        if (auto* Settings = World->GetSubsystem<UFactorySettings>())
            Settings->Add(UFactorySettings::StartupToggle(TEXT("Highwater.Startup.KeepConstructor"), TEXT("Highwater"),
                TEXT("Keep the stock Constructor"),
                TEXT("Use the native Constructor with the Highwater production routes in a matching startup profile."),
                TEXT("Highwater.Startup"), TEXT("KeepConstructor"), false));
        auto Provider=HWMakeCampaignProvider(GetOwnerModReference());
        if(HWCampaignEnabled()){
            auto* Campaign=World->GetSubsystem<UHighwaterWorld>();
            auto* Outpost=World->GetSubsystem<UOutpostProviderRegistry>();
            auto* Content=UModContentRegistry::Get(World);
            if(!Campaign||!Content||!Outpost||!Campaign->PrepareProductionRecipes()){
                Error=TEXT("Missing Overtime campaign registry or production definitions");
            }else{
                auto* Site=NewObject<UOutpostProfileAsset>(this,NAME_None,RF_Transient);
                Site->Plugin=GetOwnerModReference();
                Site->ProviderId=TEXT("Highwater.Outpost");
                Site->ProfileId=TEXT("Highwater.Hardware.821");
                Site->Campaign=TEXT("Highwater");
                Site->Track=TEXT("Highwater.Guide");
                Site->CombinedSite=true;
                Site->HubControl=Site->RiftControl=EOutpostControl::Provider;
                Site->Building=HWCampaignHardware(Site);
                Site->ContentRevision=Site->Building->DefinitionVersion;
                if(Outpost->RegisterProfile(this,Site,Error)&&HWRegisterIndustry(this,Error)){
                    auto& Rules=Provider.Definitions.Last();
                    Rules.Requires.Add(TEXT("FactoryIndustry.Resolve"));
                    Rules.Requires.Add(TEXT("Highwater.Hardware.821.OutpostBinding"));
                    Content->RegisterRecipe(TEXT("Highwater"),UHWPlaceOutpost::StaticClass());
                    HWRegisterDrillRecipes(Content);
                }else if(Error.IsEmpty())Error=TEXT("Campaign hardware profile registration failed");
            }
        }
        if(Error.IsEmpty())Coordinator->RegisterProvider(Provider,Error);
        if (Error.IsEmpty())
        {
            const TWeakObjectPtr<UWorld> Weak(World);
            FFactoryHandler Handler;
            Handler.Id=Activation;
            Handler.Owner=Provider.Pack.Id;
            Handler.Prepare=[Coordinator,Weak](const auto&,FString& Reason)
            {
                auto* Campaign=Weak.IsValid()?Weak->GetSubsystem<UHighwaterWorld>():nullptr;
                if(!Campaign){Reason=TEXT("The selected Highwater world is unavailable.");return false;}
                return Campaign->PrepareActivation(*Coordinator->GetPlan(),Reason);
            };
            Handler.Apply=[Weak](const auto&,FString& Reason) {
                auto* Campaign=Weak.IsValid()?Weak->GetSubsystem<UHighwaterWorld>():nullptr;
                return Campaign&&Campaign->ActivateCampaign(Reason);
            };
            Handler.Undo=[Weak](const auto&) {
                if(auto* Campaign=Weak.IsValid()?Weak->GetSubsystem<UHighwaterWorld>():nullptr)Campaign->UndoCampaignActivation();
            };
            Coordinator->RegisterHandler(MoveTemp(Handler),Error);
        }
    }
    if (Coordinator && Phase==ELifecyclePhase::INITIALIZATION &&
        Coordinator->Freeze(UFactoryWorldPlan::StartupSelection(),Error)) Coordinator->Apply(nullptr,Error);
    if (Phase==ELifecyclePhase::POST_INITIALIZATION && !HWCampaignEnabled() &&
        FParse::Param(FCommandLine::Get(),TEXT("HighwaterSmoke")) &&
        FParse::Param(FCommandLine::Get(),TEXT("SavesUseProjectSavedDir")) &&
        FParse::Param(FCommandLine::Get(),TEXT("nosound")) &&
        FParse::Param(FCommandLine::Get(),TEXT("unattended")) &&
        FPaths::ConvertRelativePathToFull(FPaths::ProjectDir()).Contains(TEXT("/.stage/game/")) &&
        World->GetMapName().Contains(TEXT("Persistent_Level"))){
        FTimerHandle Probe;
        World->GetTimerManager().SetTimer(Probe,FTimerDelegate::CreateWeakLambda(World,[World](){
            auto* Factory=World->GetSubsystem<UIndustryProviderRegistry>();
            auto* Site=World->GetSubsystem<UOutpostProviderRegistry>();
            auto* Plan=World->GetSubsystem<UFactoryWorldPlan>();
            UE_LOG(LogHighwater,Display,TEXT("HW smoke applied=%d ready=%d vanilla=%d outpostVanilla=%d discovery=%d"),
                Plan&&Plan->HasApplied(),World->GetSubsystem<UHighwaterWorld>()!=nullptr,
                Factory&&Factory->UsesVanilla(),Site&&Site->GetEffectiveProfile().Vanilla,
                AAnomalyDiscoveryState::Get(World)!=nullptr);
            FPlatformMisc::RequestExit(false);
        }),15.f,false);
    }
    if (!Error.IsEmpty()) UE_LOG(LogHighwater,Error,TEXT("%s"),*Error);
    Super::DispatchLifecycleEvent(Phase);
}
