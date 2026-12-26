#include "IndustryWorkshop.h"
#include "IndustryMachinery.h"
#include "Engine/StaticMesh.h"
#include "FactoryCapabilities.h"
#include "FGFactoryConnectionComponent.h"
#include "FGPowerConnectionComponent.h"
#include "FGPowerInfoComponent.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    UObject* MountHost(AActor* Site)
    {
        if (!IsValid(Site)) return nullptr;
        if (Site->GetClass()->ImplementsInterface(UFactoryMountHost::StaticClass())) return Site;
        for (auto* Component : Site->GetComponents())
            if (IsValid(Component) && Component->GetClass()->ImplementsInterface(UFactoryMountHost::StaticClass()))
                return Component;
        return nullptr;
    }
}

FBox AIndustryWorkshop::MountEnvelope()
{
    // The two roller stands extend to X +/-108.515 and Y +/-117 cm.
    return FBox(FVector(-110., -120., 0.), FVector(110., 120., 190.));
}

void AIndustryWorkshop::InitializeWorkshop(const TCHAR* Body, const FText& Name, const FText& Description, float Megawatts)
{
    mDisplayName = Name;
    mDescription = Description;
    mHologramClass = AIndustryWorkshopHologram::StaticClass();
    mManufacturingSpeed = 1.f;
    mPowerConsumptionExponent = 1.321928f;
    mAllowColoring = mShouldApplyCustomizationData = true;
    if (const auto* Power = FindFProperty<FFloatProperty>(AFGBuildableFactory::StaticClass(), TEXT("mPowerConsumption")))
        Power->SetPropertyValue_InContainer(this, Megawatts);
    auto& Clearance = mClearanceData.AddDefaulted_GetRef();
    Clearance.ClearanceBox = MountEnvelope();

    auto* Model = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WorkshopBody"));
    if (GetRootComponent()) Model->SetupAttachment(GetRootComponent());
    else SetRootComponent(Model);
    const FString BodyPath = FString::Printf(TEXT("/FactoryIndustry/Works/%s.%s"), Body, Body);
    ConstructorHelpers::FObjectFinderOptional<UStaticMesh> Mesh(*BodyPath);
    Model->SetStaticMesh(Mesh.Get());
    Model->SetCollisionProfileName(TEXT("BlockAll"));

    if (!mPowerInfo) mPowerInfo = CreateDefaultSubobject<UFGPowerInfoComponent>(TEXT("WorkshopPowerInfo"));
    WorkshopPower = CreateDefaultSubobject<UFGPowerConnectionComponent>(TEXT("WorkshopPower"));
    WorkshopPower->SetupAttachment(Model);
    WorkshopPower->SetRelativeLocation(FVector(0., 60., 120.));
    if (auto* Links = FindFProperty<FIntProperty>(WorkshopPower->GetClass(), TEXT("mMaxNumConnectionLinks")))
        Links->SetPropertyValue_InContainer(WorkshopPower, 1);
    if (auto* Usable = FindFProperty<FBoolProperty>(AFGBuildable::StaticClass(), TEXT("mIsUseable")))
        Usable->SetPropertyValue_InContainer(this, true);
    if (const auto* Widget = FindFProperty<FSoftClassProperty>(AFGBuildable::StaticClass(), TEXT("mInteractWidgetSoftClass")))
        *Widget->ContainerPtrToValuePtr<FSoftObjectPtr>(this) = FSoftObjectPath(
            TEXT("/Game/FactoryGame/Buildable/-Shared/Widgets/Widget_Manufacturing.Widget_Manufacturing_C"));
    // Keep the hand-fed bench mesh intact. These two bevelled steel plate
    // profiles form an open carriage, leaving the work surface visible.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Plate(*IndustryArtPath(TEXT("SM_Drive_Preheater_14")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sill(*IndustryArtPath(TEXT("SM_Drive_Preheater_3")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Roller(*IndustryArtPath(TEXT("SM_FieldRoll")));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Guide(*IndustryArtPath(TEXT("SM_FieldGuide")));
    const auto Fit = [this](USceneComponent* Parent, FName PartName, UStaticMesh* Shape,
                            FVector Location, FRotator Rotation = FRotator::ZeroRotator)
    {
        auto* Part = CreateDefaultSubobject<UStaticMeshComponent>(PartName);
        Part->SetupAttachment(Parent);
        Part->SetStaticMesh(Shape);
        Part->SetRelativeLocationAndRotation(Location, Rotation);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetGenerateOverlapEvents(false);
        Part->SetCanEverAffectNavigation(false);
    };
    // Turn two 146 cm uprights lengthwise under the sills.
    Fit(Model, TEXT("BenchRailLeft"), Plate.Object, FVector(73., -34., 56.), FRotator(0., 90., 90.));
    Fit(Model, TEXT("BenchRailRight"), Plate.Object, FVector(73., 34., 56.), FRotator(0., 90., 90.));
    const auto Port = [this, Model, &Fit](FName PortName, bool Output)
    {
        auto* Connection = CreateDefaultSubobject<UFGFactoryConnectionComponent>(PortName);
        Connection->SetupAttachment(Model);
        Connection->SetDirection(Output ? EFactoryConnectionDirection::FCD_OUTPUT : EFactoryConnectionDirection::FCD_INPUT);
        Connection->SetConnectorClearance(15);
        Connection->SetRelativeLocationAndRotation(FVector(Output ? 100. : -100., 0., 100.),
                                                   FRotator(0., Output ? 0. : 180., 0.));
        // All fittings use the port's outward frame. The 15.515 cm roller
        // radius brings the crown exactly level with the belt.
        const FRotator Across(0., 90., 0.);
        Fit(Connection, Output ? TEXT("OutletPostL") : TEXT("InletPostL"), Plate.Object,
            FVector(-5.5, -100., -100.), Across);
        Fit(Connection, Output ? TEXT("OutletPostR") : TEXT("InletPostR"), Plate.Object,
            FVector(-5.5, 100., -100.), Across);
        Fit(Connection, Output ? TEXT("OutletSillL") : TEXT("InletSillL"), Sill.Object,
            FVector(-16., -58.5, -34.), Across);
        Fit(Connection, Output ? TEXT("OutletSillR") : TEXT("InletSillR"), Sill.Object,
            FVector(-16., 58.5, -34.), Across);
        Fit(Connection, Output ? TEXT("OutletRoller") : TEXT("InletRoller"), Roller.Object,
            FVector(-7., 0., -15.515));

        // Register the guide face (X 64.5) on the posts and the arrow
        // centre (Z 72.384) on the belt. The full factory lining has a
        // closed 198 cm end cap which would hide these small machines.
        const FVector TrimOrigin(-65., 0., -72.384);
        Fit(Connection, Output ? TEXT("OutletGuide") : TEXT("InletGuide"), Guide.Object, TrimOrigin);
        const TCHAR* Arrow = Output ? TEXT("SM_Port5BeltOut") : TEXT("SM_Port5BeltIn");
        ConstructorHelpers::FObjectFinder<UStaticMesh> Fitting(*IndustryArtPath(Arrow));
        Fit(Connection, Output ? TEXT("BeltOutletTrim") : TEXT("BeltInletTrim"), Fitting.Object, TrimOrigin);
    };
    Port(TEXT("FactoryConnectionInput1"), false);
    Port(TEXT("FactoryConnectionOutput1"), true);
}

AIndustrySampleCrusher::AIndustrySampleCrusher()
{
    InitializeWorkshop(TEXT("SM_BenchCrusher"), NSLOCTEXT("FactoryIndustry", "Crusher", "Sample Crusher"),
        NSLOCTEXT("FactoryIndustry", "CrusherDetails", "Crushes iron ore into furnace feed."), 2.f);
}

AIndustryCrucible::AIndustryCrucible()
{
    InitializeWorkshop(TEXT("SM_BenchFurnace"), NSLOCTEXT("FactoryIndustry", "Crucible", "Crucible Furnace"),
        NSLOCTEXT("FactoryIndustry", "CrucibleDetails", "Smelts prepared iron into ingots."), 4.f);
}

AIndustryPress::AIndustryPress()
{
    InitializeWorkshop(TEXT("SM_BenchPress"), NSLOCTEXT("FactoryIndustry", "Press", "Workshop Press"),
        NSLOCTEXT("FactoryIndustry", "PressDetails", "Presses iron ingots into plates."), 4.f);
}

void AIndustryWorkshop::PostInitializeComponents()
{
    Super::PostInitializeComponents();
    if (WorkshopPower && mPowerInfo && !WorkshopPower->GetPowerInfo()) WorkshopPower->SetPowerInfo(mPowerInfo);
}

bool AIndustryWorkshop::SetMount(UObject* Host, FName Seat)
{
    if (!HasAuthority() || !IsValid(Host) || Seat.IsNone()) return false;
    auto* Component = Cast<UActorComponent>(Host);
    auto* Site = Component ? Component->GetOwner() : Cast<AActor>(Host);
    if (!IsValid(Site) || Site->GetWorld() != GetWorld()) return false;
    MountedSite = Site;
    MountedSeat = Seat;
    return true;
}

void AIndustryWorkshop::EndPlay(EEndPlayReason::Type Reason)
{
    if (Reason == EEndPlayReason::Destroyed && HasAuthority())
        if (auto* Host = MountHost(MountedSite))
            IFactoryMountHost::Execute_ReleaseFactorySeat(Host, MountedSeat, this);
    Super::EndPlay(Reason);
}

void AIndustryWorkshopHologram::BeginPlay()
{
    Super::BeginPlay();
    if (!mBuildClass || !GetRootComponent()) return;
    TArray<UObject*> Components;
    mBuildClass->GetDefaultObject()->GetDefaultSubobjects(Components);
    for (auto* Component : Components)
        if (auto* Port = Cast<UFGFactoryConnectionComponent>(Component))
        {
            auto* Copy = FindObjectFast<USceneComponent>(this, Port->GetFName());
            if (!Copy) Copy = SetupComponent(GetRootComponent(), Port, Port->GetFName(), NAME_None);
            if (auto* Belt = Cast<UFGFactoryConnectionComponent>(Copy))
            {
                if (!Belt->IsRegistered()) Belt->RegisterComponent();
                mCachedFactoryConnectionComponents.AddUnique(Belt);
            }
        }
}

bool AIndustryWorkshopHologram::TrySnapToActor(const FHitResult& Hit)
{
    if (auto* Host = MountHost(Hit.GetActor()))
        for (const auto& Seat : IFactoryMountHost::Execute_QueryFactorySeats(Host))
        {
            if (FVector::DistSquared(Hit.ImpactPoint, Seat.WorldFrame.GetLocation()) > FMath::Square(135.)) continue;
            if (Seat.bReserved || IsValid(Seat.Occupant)) return false;
            SetActorLocationAndRotation(Seat.WorldFrame.GetLocation(), Seat.WorldFrame.GetRotation());
            return true;
        }
    return Super::TrySnapToActor(Hit);
}

AActor* AIndustryWorkshopHologram::Construct(TArray<AActor*>& BuiltChildren, FNetConstructionID ConstructionId)
{
    if (!HasAuthority()) return Super::Construct(BuiltChildren, ConstructionId);
    // Resolve from the authority's physical hit. A preview never acquires a hold.
    FHitResult Hit;
    const FVector Position = GetActorLocation();
    if (GetWorld()->LineTraceSingleByChannel(Hit, Position + FVector(0, 0, 8.), Position - FVector(0, 0, 18.),
        ECC_Visibility, FCollisionQueryParams(SCENE_QUERY_STAT(IndustryMount), false, this)))
        if (auto* Host = MountHost(Hit.GetActor()))
            for (const auto& Seat : IFactoryMountHost::Execute_QueryFactorySeats(Host))
            {
                if (!Position.Equals(Seat.WorldFrame.GetLocation(), 5.)) continue;
                FFactoryMountRequest Request;
                Request.Seat = Seat.Id;
                Request.EquipmentClass = mBuildClass.Get();
                Request.RequiredClearance = AIndustryWorkshop::MountEnvelope();
                Request.Requester = GetConstructionInstigator();
                FGuid Hold;
                FText Failure;
                if (!IFactoryMountHost::Execute_TryHoldFactorySeat(Host, Request, Hold, Failure)) return nullptr;
                auto* Built = Cast<AIndustryWorkshop>(Super::Construct(BuiltChildren, ConstructionId));
                if (Built && Built->SetMount(Host, Seat.Id) &&
                    IFactoryMountHost::Execute_CommitFactorySeat(Host, Hold, Built)) return Built;
                IFactoryMountHost::Execute_CancelFactoryHold(Host, Hold);
                if (IsValid(Built)) Built->Destroy();
                return nullptr;
            }
    return Super::Construct(BuiltChildren, ConstructionId);
}
