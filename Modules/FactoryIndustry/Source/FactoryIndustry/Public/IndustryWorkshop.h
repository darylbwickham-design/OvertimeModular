#pragma once

#include "Buildables/FGBuildableManufacturer.h"
#include "Hologram/FGFactoryHologram.h"
#include "IndustryWorkshop.generated.h"

UCLASS(Abstract, Blueprintable)
class FACTORYINDUSTRY_API AIndustryWorkshop : public AFGBuildableManufacturer
{
    GENERATED_BODY()

public:
    virtual void PostInitializeComponents() override;
    virtual void EndPlay(EEndPlayReason::Type Reason) override;
    bool SetMount(UObject* Host, FName Seat);
    static FBox MountEnvelope();

protected:
    void InitializeWorkshop(const TCHAR* Body, const FText& Name, const FText& Description, float Megawatts);

private:
    UPROPERTY()
    TObjectPtr<class UFGPowerConnectionComponent> WorkshopPower;
    UPROPERTY(SaveGame)
    TObjectPtr<AActor> MountedSite;
    UPROPERTY(SaveGame)
    FName MountedSeat;
};

UCLASS()
class FACTORYINDUSTRY_API AIndustrySampleCrusher : public AIndustryWorkshop
{
    GENERATED_BODY()
public:
    AIndustrySampleCrusher();
};

UCLASS()
class FACTORYINDUSTRY_API AIndustryCrucible : public AIndustryWorkshop
{
    GENERATED_BODY()
public:
    AIndustryCrucible();
};

UCLASS()
class FACTORYINDUSTRY_API AIndustryPress : public AIndustryWorkshop
{
    GENERATED_BODY()
public:
    AIndustryPress();
};

UCLASS()
class AIndustryWorkshopHologram : public AFGFactoryHologram
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual bool TrySnapToActor(const FHitResult& Hit) override;
    virtual AActor* Construct(TArray<AActor*>& BuiltChildren, FNetConstructionID ConstructionId) override;
};
