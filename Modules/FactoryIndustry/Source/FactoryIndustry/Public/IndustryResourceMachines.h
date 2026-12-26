#pragma once

#include "IndustryMachinery.h"
#include "Resources/FGResourceNode.h"
#include "Subsystems/WorldSubsystem.h"
#include "IndustryResourceMachines.generated.h"

UCLASS(Abstract)
class FACTORYINDUSTRY_API AIndustrySteamMachine : public AIndustryMachine
{
 GENERATED_BODY()
public:
 AIndustrySteamMachine();
 virtual void BeginPlay() override;
 virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
 virtual void Factory_Tick(float DeltaSeconds) override;
 virtual float GetIdlePowerConsumption() const override { return 0.f; }
 virtual void SetIsProductionPaused(bool bPaused) override;
public:
 void SetSteamExpansionRecipe(TSubclassOf<UFGRecipe> Recipe) { ExpansionRecipe=Recipe; }
protected:
 virtual TSubclassOf<UFGRecipe> SteamExpansionRecipe() const { return ExpansionRecipe; }
 virtual bool Factory_HasPower() const override;
 virtual bool CanProduce_Implementation() const override;
 virtual void Factory_ConsumeIngredients() override;
private:
 UPROPERTY(Transient) TSubclassOf<UFGRecipe> ExpansionRecipe;
 // Work remaining from metered steam is saved, just like rotor progress.
 // Supply to the circuit is always recalculated after a load.
 UPROPERTY(SaveGame)
 double RemainingWorkMJ = 0.;
 void Supply(float MW);
};

UCLASS(Abstract)
class FACTORYINDUSTRY_API AIndustryMineMachine : public AIndustryMachine
{
 GENERATED_BODY()
public:
 using FOreRecipes=TMap<TSubclassOf<UFGItemDescriptor>,TSubclassOf<UFGRecipe>>;
 static bool InCompactReach(FVector Here,FVector Node,bool bPortable);
 static TArray<TSubclassOf<UFGRecipe>> LocalOreRecipes(UWorld* World,FVector Here,bool bPortable,
  const AFGResourceNode* Own,const FOreRecipes& Available);
 static AFGResourceNode* FindPoweredNode(UWorld* World,FVector Here,AFGResourceNode* Direct,const FOreRecipes& Available);
 virtual void BeginPlay() override;
 virtual void EndPlay(const EEndPlayReason::Type Reason) override;
 virtual void Dismantle_Implementation() override;
 virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
 FString MineStatus() const;
 AFGResourceNode* BoundOreNode() const {return OreNode.Get();}
 int32 ReservedOre() const;
 float NodeFactor() const {return HeadGrade==0?1.f:float(HeadGrade)*.5f;}
protected:
 virtual void DiscoverLocalOre() {}
 void InitCompactDrill(bool bPowered,const TCHAR* Description);
 void ShowCartridge(bool Visible);
 void SelectLocalRecipe(const TArray<TSubclassOf<UFGRecipe>>& Choices);
 bool IsCompact() const {return MachineFrame()==EIndustryFrame::FieldDrill||MachineFrame()==EIndustryFrame::GridDrill;}
 virtual bool CanProduce_Implementation() const override;
 virtual void Factory_TickProducing(float DeltaSeconds) override;
 virtual void Factory_ProductionCycleCompleted(float Rate) override;
private:
 UFUNCTION() void JobChanged(TSubclassOf<UFGRecipe> Job);
 UFUNCTION() void ApplyGrade();
 void ServiceDrill();
 void ReleaseDrill(bool Forget);
 void StopDrill();
 void SpinDrill();
 AFGResourceNode* SelectSeam(UClass* Kind,int32 Charge) const;
 bool HasCharge() const;
 FTimerHandle ServiceHandle;
 FTimerHandle DrillTimer;
 UPROPERTY() TObjectPtr<UStaticMeshComponent> Auger;
 UPROPERTY() TObjectPtr<UStaticMeshComponent> Cartridge;
 TWeakObjectPtr<AFGResourceNode> OreNode;
 void RestoreCompactNode(ULevel* Level, UWorld* World);
 bool AttachNode(AFGResourceNode* Node);
 bool bSingleItemCycle = false;
 double ScanAfter=0.;
 // The game does not save mIsOccupied on nodes. Remember the chosen seam
 // independently of the streamed actor and reacquire it after BeginPlay.
 UPROPERTY(SaveGame) FVector SeamLocation=FVector::ZeroVector;
 UPROPERTY(SaveGame, Replicated) bool HasSeam=false;
 UPROPERTY(SaveGame) TSubclassOf<UFGRecipe> BoreJob;
 UPROPERTY(SaveGame) int32 ChargeInDrill=0;
 UPROPERTY(ReplicatedUsing=ApplyGrade) uint8 HeadGrade=0;
};

UCLASS(Abstract)
class FACTORYINDUSTRY_API AIndustryRopeMachine : public AIndustryMachine
{
 GENERATED_BODY()
public:
 virtual void BeginPlay() override;
 virtual void EndPlay(const EEndPlayReason::Type Reason) override;
 virtual void Dismantle_Implementation() override;
 virtual float GetProductionProgress() const override {return Travel.Load();}
 bool Link(AIndustryRopeMachine* Remote,FString& Message);
 void DisconnectSpan();
 bool Connected() const;
 FString RopeStatus() const;
 int32 Held() const {return Manifest;}
 bool Homebound() const {return Returning;}
protected:
 virtual bool RecipesMatch(UClass* First,UClass* Second) const;
 virtual bool CanProduce_Implementation() const override {return Running.Load();}
 // The selected recipes define inventory filters only. Never let a factory
 // tick consume or generate cargo. Only the owning terminal can deliver.
 virtual void Factory_ConsumeIngredients() override {}
 virtual void Factory_TickProducing(float) override {}
private:
 UPROPERTY(SaveGame) TObjectPtr<AIndustryRopeMachine> Peer;
 UPROPERTY(SaveGame) bool Master=false;
 UPROPERTY(SaveGame) bool Returning=false;
 UPROPERTY(SaveGame) bool InTransit=false;
 UPROPERTY(SaveGame) float LegSeconds=0;
 UPROPERTY(SaveGame) int32 Manifest=0;
 UPROPERTY(SaveGame) TSubclassOf<UFGRecipe> Booked;
 TAtomic<bool> Running{false};
 TAtomic<float> Travel{0.f};
 FTimerHandle DispatchTimer;
 double NextCheck=0.;
 bool Blocked=false;
 FString State;
 UPROPERTY(Transient) TArray<TObjectPtr<UStaticMeshComponent>> LineParts;
 UPROPERTY(Transient) TObjectPtr<UStaticMeshComponent> Skip;
 void DispatchSkip();
 void ClearLine();
 void ShowLine();
 FVector Point(double Fraction) const;
 bool ClearPath() const;
 double Duration(bool Back) const;
 void StopBoth(const TCHAR* Why);
 void ResetLeg();
};

UCLASS()
class FACTORYINDUSTRY_API UIndustryRopeRoutes : public UWorldSubsystem
{
 GENERATED_BODY()
public:
 bool RegisterPair(TSubclassOf<UFGRecipe> Send, TSubclassOf<UFGRecipe> Receive);
 bool ArePaired(UClass* First, UClass* Second) const;
private:
 UPROPERTY(Transient) TMap<TSubclassOf<UFGRecipe>, TSubclassOf<UFGRecipe>> Partners;
};
