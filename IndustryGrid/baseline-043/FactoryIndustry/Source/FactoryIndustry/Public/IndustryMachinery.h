#pragma once

#include "Buildables/FGBuildableGenerator.h"
#include "Buildables/FGBuildableManufacturer.h"
#include "Components/StaticMeshComponent.h"
#include "Hologram/FGFactoryHologram.h"
#include "IndustryMachinery.generated.h"

class UFGPowerConnectionComponent;
class UMaterialInstanceDynamic;
class AFGPlayerController;
class AFGCharacterPlayer;

enum class EIndustryFrame : uint8 { Powered, Workshop, FieldDrill, GridDrill };

struct FACTORYINDUSTRY_API FIndustryWorkOffer
{
    TSubclassOf<UFGRecipe> Recipe;
    bool WholeDemand = false;
    TSubclassOf<UFGItemDescriptor> SpareItem;
    int32 SpareCount = 0;
};

enum class EIndustryToolMode : uint8 { Press, Wind, Mix };

struct FACTORYINDUSTRY_API FIndustryToolStroke
{
    EIndustryToolMode Mode = EIndustryToolMode::Press;
    int32 Strokes = 1;
};

// Returns an empty path for content outside Industry and its declared dependencies.
FACTORYINDUSTRY_API FString IndustryArtPath(const FString& Object);

UCLASS()
class FACTORYINDUSTRY_API AIndustryMachinePreview : public AFGFactoryHologram
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
};

UCLASS(Abstract)
class FACTORYINDUSTRY_API AIndustryMachine : public AFGBuildableManufacturer
{
    GENERATED_BODY()

public:
    virtual void ApplyCustomizationData_Native(const FFactoryCustomizationData& Data) override;
    virtual void BeginPlay() override;
    virtual EIndustryFrame MachineFrame() const { return EIndustryFrame::Powered; }
    FName GetEquipmentId() const { return EquipmentId; }
    int32 ReadOutputCount(TSubclassOf<UFGItemDescriptor> Item);
    void InstallSignals();
    void RefreshSignals();

    struct FOutletLight
    {
        TWeakObjectPtr<USceneComponent> Port;
        TWeakObjectPtr<UMaterialInstanceDynamic> Ink;
        bool On;
    };
    TArray<FOutletLight> OutputLights;
    TMap<FName, FVector> BeltTrimOffsets;
    TMap<FName, float> BeltTrimScales;

protected:
    void InitWorks(const TCHAR* Key);
    void InitWorks(const TCHAR* Key, const TCHAR* Title, const TCHAR* Details, int32 Length, int32 Width,
        int32 Height, int32 MW, int32 In, int32 Out, int32 PipeIn, int32 PipeOut);
    virtual TSubclassOf<AFGFactoryHologram> PreviewClass() const;
    virtual void FitHandTools(USceneComponent*, const TCHAR*) {}
    virtual void PostInitializeComponents() override;
    UPROPERTY() TObjectPtr<UFGPowerConnectionComponent> WorksPlug;

private:
    UFUNCTION() void CountOutput(TSubclassOf<UFGItemDescriptor> Product, int32 Count, UFGInventoryComponent* Source);
    FName EquipmentId;
    FCriticalSection OutputCountLock;
    TMap<UClass*, int32> OutputCounts;
};

UCLASS(Abstract)
class FACTORYINDUSTRY_API AIndustryHandMachine : public AIndustryMachine
{
    GENERATED_BODY()

public:
    virtual EIndustryFrame MachineFrame() const override { return EIndustryFrame::Workshop; }
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    virtual bool AssignInputAccessIndices(TSubclassOf<UFGRecipe>) override { return true; }
    virtual bool AssignOutputAccessIndices(TSubclassOf<UFGRecipe>) override { return true; }
    virtual bool Factory_HasPower() const override { return Drive.Load(); }
    virtual bool CanProduce_Implementation() const override;
    virtual void Factory_ProductionCycleCompleted(float Rate) override;
    virtual void PreSaveGame_Implementation(int32 Version,int32 GameVersion) override;
    virtual void SetIsProductionPaused(bool Paused) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;

    FString PlanList(AFGPlayerController* PC,AFGCharacterPlayer* Player);
    FString DescribeWork() const;
    int32 CycleBatches();
    void AdvanceQueuedWork();
    bool RestoreJobPins(bool bAllowLegacy,FString& Error);
    bool CheckSavedJobs(bool bAllowLegacy,FString& Error) const;
    static bool IsJobSetCompatible(const TArray<TSubclassOf<UFGRecipe>>& Recipes,const TArray<int32>& Amounts,
        const TArray<FString>& Pins,bool bAllowLegacy,TArray<FString>& Validated,FString& Error);
    int32 GetDriveSlot() const { return Slot; }
    bool HasDrivePolicy() const { return RequiresSharedDrive(); }
    FString SlotName() const { return DriveIdentity.IsValid()?DriveIdentity.ToString(EGuidFormats::Digits):GetName(); }
    FString BindDriveIdentity(TArray<FString>& Owners);
    void SetDriveSlot(int32 SessionSlot);
    void SuspendDrive();
    void ReconcileDrive(TArray<FString>& Owners,int32 Capacity);

    UPROPERTY(SaveGame) TArray<TSubclassOf<UFGRecipe>> PendingJobs;
    UPROPERTY(SaveGame) TArray<int32> PendingAmounts;

protected:
    virtual bool RequiresSharedDrive() const { return false; }
    virtual void RequestSharedDrive() {}
    virtual void ReturnSharedDrive() {}
    virtual void DescribeJobs(TArray<FIndustryWorkOffer>& Offers) const;
    virtual FIndustryToolStroke ToolStroke(TSubclassOf<UFGRecipe> Recipe) const;
    virtual bool PermitLegacyJobPins() const { return false; }
    void FitHandTools(USceneComponent* Frame,const TCHAR* Key) override;

private:
    bool PrepareJobPins(bool bAllowLegacy,TArray<FString>& Prepared,FString& Active,FString& Error) const;
    void StartNextOrder();
    void EnsureTrays();
    void ToolMotion();
    void InstallDrive(bool Enabled);
    UFUNCTION() void DisplayDrive();
    UFUNCTION() void RecipeChanged(TSubclassOf<UFGRecipe> Recipe);
    UPROPERTY(ReplicatedUsing=DisplayDrive) bool bDriveInstalled=false;
    UPROPERTY(SaveGame) int32 SavedBatches=-1;
    UPROPERTY(SaveGame) int32 Slot=-1;
    UPROPERTY(SaveGame) FGuid DriveIdentity;
    UPROPERTY(SaveGame) TArray<FString> PendingJobRevisions;
    UPROPERTY(SaveGame) FString ActiveJobRevision;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> Tools;
    UPROPERTY() TObjectPtr<UStaticMeshComponent> Pack;
    FTimerHandle ToolTimer;
    FTimerHandle WorkTimer;
    bool ChangingOrder=false;
    TAtomic<int32> Batches{-1};
    TAtomic<bool> Drive{false};
    TAtomic<bool> bValidJobs{true};
};

UCLASS(Abstract)
class FACTORYINDUSTRY_API AIndustryGenerator : public AFGBuildableGenerator
{
    GENERATED_BODY()

public:
    virtual void ApplyCustomizationData_Native(const FFactoryCustomizationData& Data) override;

protected:
    virtual void BeginPlay() override;
    void InitWorks(const TCHAR* Key);
    void InitWorks(const TCHAR* Key, const TCHAR* Title, const TCHAR* Details, int32 Length,
        int32 Width, int32 Height, int32 MW);
    virtual void PostInitializeComponents() override;
    virtual bool CanStartPowerProduction_Implementation() const override { return true; }
    virtual void Factory_StartPowerProduction_Implementation() override;
    virtual void Factory_StopPowerProduction_Implementation() override;
    virtual void Factory_TickPowerProduction_Implementation(float DeltaSeconds) override;
    UPROPERTY() TObjectPtr<UFGPowerConnectionComponent> WorksPlug;
};

UCLASS()
class UIndustryMachineMotion : public UStaticMeshComponent
{
    GENERATED_BODY()

public:
    UIndustryMachineMotion();
    static void Fit(AActor* Plant, USceneComponent* Frame, const TCHAR* Key);
    virtual void TickComponent(float dt, ELevelTick TickType, FActorComponentTickFunction* TickFunction) override;
    UPROPERTY() FVector Origin = FVector::ZeroVector;
    UPROPERTY() int32 Track = 0;
    UPROPERTY() int32 Kind = 0;
    UPROPERTY(Transient) TArray<TObjectPtr<UIndustryMachineMotion>> Followers;
    void Pose(double Clock, double Load, double Lamp, double Pressure);
    double Phase=0,Speed=0,Acceleration=0,Signal=0,Needle=0,Gap=0,Lead=0,Rest=-1,Brake=0;
    FName DisplayRecipe;
    double Batch=0.,LampCheck=0.;
    int32 IndexStep=0;
    bool Selected=true,WasDormant=false;
    FVector StockOffset=FVector::ZeroVector;
    double StockFit=1.;
    int32 Band=-1;
};
