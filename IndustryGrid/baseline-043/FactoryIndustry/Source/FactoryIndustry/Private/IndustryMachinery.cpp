
#include "IndustryMachinery.h"
#include "Components/BoxComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture2D.h"
#include "FGAttachmentPoint.h"
#include "FGAttachmentPointComponent.h"
#include "FGClearanceData.h"
#include "FGFactoryConnectionComponent.h"
#include "FGFactorySettings.h"
#include "FGInventoryComponent.h"
#include "FGLadderComponent.h"
#include "FGPipeConnectionComponent.h"
#include "FGPipeConnectionFactory.h"
#include "FGPowerConnectionComponent.h"
#include "FGPowerInfoComponent.h"
#include "Hologram/FGGenericBuildableHologram.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/Material.h"
#include "Misc/ScopeLock.h"
#include "UObject/ConstructorHelpers.h"
#include "UObject/UnrealType.h"

DEFINE_LOG_CATEGORY_STATIC(LogIndustryEquipment, Log, All);

namespace IndustryHardware
{
 void Envelopes(TArray<FFGClearanceData>& Out,const TCHAR* Key,int32 L,int32 W,int32 H)
 {
  auto Add=[&Out](double X,double Y,double Z,double U,double V,double T){
   FFGClearanceData Bounds;
   Bounds.ClearanceBox=FBox(FVector(X,Y,Z),FVector(U,V,T));
   Out.Add(Bounds);
  };
  if(FCString::Strcmp(Key,TEXT("Field"))==0){Add(-99,-99,1,99,99,H);return;}
  #include "WorksVolumes.inl"
  Add(-L*.5+4,-W*.5+4,1,L*.5-4,W*.5-4,H);
 }
 void Ladder(AActor* Owner,USceneComponent* Frame,int32 Index,double X,double Y,double Start,double Top)
 {
  auto* Rungs=Owner->CreateDefaultSubobject<UFGLadderComponent>(FName(*FString::Printf(TEXT("HWLadder%d"),Index)));
  Rungs->SetupAttachment(Frame);
  Rungs->SetRelativeLocationAndRotation(FVector(X,Y-42.,(Start+Top+10.)*.5),FRotator(0.,90.,0.));
  Rungs->SetBoxExtent(FVector(43,39,(Top-Start+10.)*.5),false);
  Rungs->SetCanEverAffectNavigation(false);
  Rungs->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
  Rungs->SetCollisionResponseToAllChannels(ECR_Ignore);
  Rungs->SetCollisionResponseToChannel(ECC_Pawn,ECR_Overlap);
  Rungs->SetGenerateOverlapEvents(true);
  Rungs->mClimbableLookAngle=55.f;
  Rungs->mEndClimbingLookAngle=78.f;
 }
 void Dock(AActor* Owner,USceneComponent* Frame,FVector Position)
 {
  auto* Port=Owner->CreateDefaultSubobject<UFGAttachmentPointComponent>(TEXT("Walkway"));
  Port->SetupAttachment(Frame);
  Port->SetRelativeLocationAndRotation(Position,FRotator(0.,-90.,0.));
  static ConstructorHelpers::FClassFinder<UFGAttachmentPointType> Walkway(TEXT("/Game/FactoryGame/Buildable/-Shared/AttachmentPointTypes/APT_Walkway"));
  // These two editor defaults are private in the 1.1 SDK.
  auto* Type=FindFProperty<FClassProperty>(Port->GetClass(),TEXT("mType"));
  auto* Usage=FindFProperty<FEnumProperty>(Port->GetClass(),TEXT("mUsage"));
  if(Walkway.Succeeded()&&Type&&Usage){
   Type->SetObjectPropertyValue_InContainer(Port,Walkway.Class.Get());
   *Usage->ContainerPtrToValuePtr<EAttachmentPointUsage>(Port)=EAttachmentPointUsage::EAPU_BuildableOnly;
  }else{UE_LOG(LogIndustryEquipment,Error,TEXT("Missing walkway connector type"));}
 }
 // Blueprint attachments are collected from decoration templates. Native
 // machines own the socket directly. Register its local pose on each instance,
 // including those reconstructed during a save load.
 void RegisterDeck(AFGBuildable* Owner,TArray<FFGAttachmentPoint>& Points)
 {
  auto* Port=Owner->FindComponentByClass<UFGAttachmentPointComponent>();
  if(!Port)return;
  FFGAttachmentPoint Point=Port->CreateAttachmentPoint(Owner);
  Point.RelativeTransform=Port->GetRelativeTransform();
  Point.Owner=Owner;
  for(auto& P:Points)if(P.Type==Point.Type&&P.RelativeTransform.Equals(Point.RelativeTransform))return;
  Points.Add(Point);
 }
 void Access(AActor* Owner,USceneComponent* Frame,const TCHAR* Key)
 {
  #include "WorksAccess.inl"
 }
 const TCHAR* BodyAsset(const TCHAR* Key)
 {
  #include "WorksRefits.inl"
  if(!FCString::Strcmp(Key,TEXT("FieldPress")))return TEXT("BenchPress");
  if(!FCString::Strcmp(Key,TEXT("FieldFurnace")))return TEXT("BenchFurnace");
  if(!FCString::Strcmp(Key,TEXT("FieldCrusher")))return TEXT("BenchCrusher");
  return Key;
 }
 UStaticMeshComponent* Body(AActor* Owner,const TCHAR* Key,EIndustryFrame Kind)
 {
  auto* Model=Owner->CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HighwaterBody"));
  if(Owner->GetRootComponent()) Model->SetupAttachment(Owner->GetRootComponent());
  else Owner->SetRootComponent(Model);
  Model->SetMobility(EComponentMobility::Static);
  Model->SetCollisionProfileName(TEXT("BlockAll"));
  ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(*IndustryArtPath(FString(TEXT("SM_"))+BodyAsset(Key)));
  Model->SetStaticMesh(Shape.Object);
  if(Kind==EIndustryFrame::FieldDrill||Kind==EIndustryFrame::GridDrill)return Model;
  if(Owner->IsA<AFGBuildable>()){UIndustryMachineMotion::Fit(Owner,Model,Key);if(Kind!=EIndustryFrame::Workshop)Access(Owner,Model,Key);}
  return Model;
 }
 UFGPowerConnectionComponent* Terminal(AFGBuildable* Owner,USceneComponent* Frame,int32 W,int32 H,bool Generator,EIndustryFrame Kind)
 {
  UFGPowerConnectionComponent* Socket=nullptr;
  if(Kind!=EIndustryFrame::Workshop&&Kind!=EIndustryFrame::FieldDrill){
  Socket=Owner->CreateDefaultSubobject<UFGPowerConnectionComponent>(TEXT("PowerConnection"));
  Socket->SetupAttachment(Frame);
  // Powered miner's side socket is relative to the bore at X=-102.
  Socket->SetRelativeLocation(Kind==EIndustryFrame::GridDrill
   ? FVector(-94,146,280) : FVector(0,W*.5-70,FMath::Min(H-64,355)+35));
  if(auto* Max=FindFProperty<FIntProperty>(Socket->GetClass(),TEXT("mMaxNumConnectionLinks"))) Max->SetPropertyValue_InContainer(Socket,1);}
  auto* Use=FindFProperty<FBoolProperty>(AFGBuildable::StaticClass(),TEXT("mIsUseable"));
  auto* Widget=FindFProperty<FSoftClassProperty>(AFGBuildable::StaticClass(),TEXT("mInteractWidgetSoftClass"));
  if(Use&&Widget)
  {
   Use->SetPropertyValue_InContainer(Owner,true);
   *Widget->ContainerPtrToValuePtr<FSoftObjectPtr>(Owner)=FSoftObjectPath(Generator?
    TEXT("/Game/FactoryGame/Buildable/-Shared/Widgets/Widget_Generator.Widget_Generator_C"):
    TEXT("/Game/FactoryGame/Buildable/-Shared/Widgets/Widget_Manufacturing.Widget_Manufacturing_C"));
  }
  return Socket;
 }
}
void AIndustryMachinePreview::BeginPlay()
{
 Super::BeginPlay();
 if(!mBuildClass||!GetRootComponent())return;
 TArray<UObject*> Templates;
 mBuildClass->GetDefaultObject()->GetDefaultSubobjects(Templates);
 for(UObject* Object:Templates)
 {
  auto* Port=Cast<USceneComponent>(Object);
  if(!Port||(!Port->IsA<UFGFactoryConnectionComponent>()&&!Port->IsA<UFGPipeConnectionComponent>()))continue;
  // The machine body is identity relative to the building origin. Copy its
  // connector transform through the same path used for a Blueprint port.
  auto* Copy=FindObjectFast<USceneComponent>(this,Port->GetFName());
  if(!Copy)Copy=SetupComponent(GetRootComponent(),Port,Port->GetFName(),NAME_None);
  if(!Copy)continue;
  if(!Copy->IsRegistered())Copy->RegisterComponent();
  if(auto* Belt=Cast<UFGFactoryConnectionComponent>(Copy))mCachedFactoryConnectionComponents.AddUnique(Belt);
  if(auto* Pipe=Cast<UFGPipeConnectionComponent>(Copy))mCachedPipeConnectionComponents.AddUnique(Pipe);
 }
}
void AIndustryMachine::InitWorks(const TCHAR* Key,const TCHAR* Title,const TCHAR* Details,int32 Length,int32 Width,int32 Height,int32 MW,int32 In,int32 Out,int32 PipeIn,int32 PipeOut)
{
 mDisplayName=FText::FromString(Title);mDescription=FText::FromString(Details);
 // Use the factory preview to show the game's directional frames and arrows
 // on the same connectors used by belts, pipes and alignment guidelines.
 EquipmentId=FName(Key);
 const EIndustryFrame Kind=MachineFrame();
 mHologramClass=PreviewClass();
 IndustryHardware::Envelopes(mClearanceData,Kind==EIndustryFrame::Workshop?TEXT("Field"):(Kind==EIndustryFrame::FieldDrill?TEXT("FieldDrill"):Key),Length,Width,Height);mAllowColoring=mShouldApplyCustomizationData=true;
 mPowerConsumptionExponent=1.321928f;mCanChangePotential=true;mManufacturingSpeed=1;
 if(auto* Power=FindFProperty<FFloatProperty>(AFGBuildableFactory::StaticClass(),TEXT("mPowerConsumption")))Power->SetPropertyValue_InContainer(this,float(MW));
 auto* Frame=IndustryHardware::Body(this,Key,Kind);
 if(Kind==EIndustryFrame::Workshop){
  FitHandTools(Frame,Key);
  mCanChangePotential=false;
  OverridePowerConsumption(false);
 }
 if(!mPowerInfo)mPowerInfo=CreateDefaultSubobject<UFGPowerInfoComponent>(TEXT("WorksPower"));
 WorksPlug=IndustryHardware::Terminal(this,Frame,Width,Height,false,Kind);
 for(int32 End=0;End<=1;++End)
 {
  const int32 Belts=End?Out:In,Total=Belts+(End?PipeOut:PipeIn);
  const double Pitch=FMath::Min(275.,(Width-230.)/FMath::Max(1,Total-1));
  for(int32 Idx=0;Idx<Total;++Idx)
  {
   const bool Pipe=Idx>=Belts;
   const FName Label(*FString::Printf(TEXT("%s%s%d"),Pipe?TEXT("Pipe"):TEXT("FactoryConnection"),End?TEXT("Output"):TEXT("Input"),Idx+1));
   USceneComponent* Port;
   if(Pipe)
   {
    auto* Hose=CreateDefaultSubobject<UFGPipeConnectionFactory>(Label);
    Hose->SetPipeConnectionType(End?EPipeConnectionType::PCT_PRODUCER:EPipeConnectionType::PCT_CONSUMER);
    Hose->SetConnectorClearance(54);Port=Hose;
   }
   else
   {
    auto* Belt=CreateDefaultSubobject<UFGFactoryConnectionComponent>(Label);
    Belt->SetDirection(End?EFactoryConnectionDirection::FCD_OUTPUT:EFactoryConnectionDirection::FCD_INPUT);
    // The pin is already recessed. A long lead-in eats the straight run
    // available when a machine and a merger share a footprint edge.
    Belt->SetConnectorClearance(15);Port=Belt;
   }
   // Authored belt sockets sit 35 cm behind the folded lip.
   const double Face=(End?1.:-1.)*(Length*.5-(Pipe?14.:35.));
   FVector Position(Face,(Idx-(Total-1)*.5)*Pitch,Pipe?180:100);
   double Yaw=End?0.:180.;
   if(Kind==EIndustryFrame::GridDrill){
    Port->SetupAttachment(GetRootComponent());
    Port->SetRelativeLocation(FVector(200,0,100));
    BeltTrimOffsets.Add(Label,FVector(-10,0,0));
    continue;
   }
   bool UseAuthoredInput = false;
   bool PreserveInputSpacing = false;
   #include "WorksSockets.inl"
   if(!Pipe){
    const FVector Normal=FRotator(0,Yaw,0).Vector();
    // Keep the decorative frame anchored independently of the connection.
    const FVector TrimOrigin = Position - Normal * 27.;
    if (!UseAuthoredInput){
     Position.X = FMath::GridSnap(Position.X + Normal.X * 35., 100.) - Normal.X * 200.;
     // The full-width intake rows use 275 cm centres. Rounding each
     // connector independently would pull the belts off their frames.
     if (!PreserveInputSpacing) Position.Y = FMath::GridSnap(Position.Y, 100.);
    }
    FVector TrimOffset = FRotator(0,Yaw,0).UnrotateVector(TrimOrigin - Position);
    TrimOffset.Y=0.;
    BeltTrimOffsets.Add(Label,TrimOffset);
   }
   Port->SetupAttachment(Frame);Port->SetRelativeLocation(Position);
   Port->SetRelativeRotation(FRotator(0,Yaw,0));
  }
 }
 if(Kind!=EIndustryFrame::Workshop&&Kind!=EIndustryFrame::FieldDrill && !mClearanceData.IsEmpty()){
  // Round the enclosing footprint outward symmetrically in 4 m increments.
  FBox Bounds(ForceInit);
  for(const auto& Volume:mClearanceData)Bounds+=Volume.ClearanceBox;
  auto HalfSize=[](double Low,double High){
   return FMath::CeilToDouble(FMath::Max(-Low,High)/200.)*200.;
  };
  const double X=HalfSize(Bounds.Min.X,Bounds.Max.X);
  const double Y=HalfSize(Bounds.Min.Y,Bounds.Max.Y);
  auto& Base=mClearanceData[0].ClearanceBox;
  Base.Min.X=-X; Base.Max.X=X;
  Base.Min.Y=-Y; Base.Max.Y=Y;
 }
}
void AIndustryGenerator::InitWorks(const TCHAR* Key,const TCHAR* Title,const TCHAR* Details,int32 Length,int32 Width,int32 Height,int32 MW)
{
 constexpr auto Kind=EIndustryFrame::Powered;
 mDisplayName=FText::FromString(Title);mDescription=FText::FromString(Details);mHologramClass=AFGGenericBuildableHologram::StaticClass();
 IndustryHardware::Envelopes(mClearanceData,Kind==EIndustryFrame::Workshop?TEXT("Field"):(Kind==EIndustryFrame::FieldDrill?TEXT("FieldDrill"):Key),Length,Width,Height);mAllowColoring=mShouldApplyCustomizationData=true;
 mPowerProduction=float(MW);mCanChangePotential=false;
 if(!mClearanceData.IsEmpty()){
  auto& Base=mClearanceData[0].ClearanceBox;
  Base.Min.X=-(Base.Max.X=FMath::CeilToDouble(Length/400.)*200.);
  Base.Min.Y=-(Base.Max.Y=FMath::CeilToDouble(Width/400.)*200.);
 }
 if(!mPowerInfo)mPowerInfo=CreateDefaultSubobject<UFGPowerInfoComponent>(TEXT("WorksPower"));
 WorksPlug=IndustryHardware::Terminal(this,IndustryHardware::Body(this,Key,Kind),Width,Height,true,Kind);
}
void AIndustryMachine::PostInitializeComponents()
{
 Super::PostInitializeComponents();
 IndustryHardware::RegisterDeck(this,mAttachmentPoints);
 if(mAttachmentPoints.Num())mShouldShowAttachmentPointVisuals=true;
 if(WorksPlug&&mPowerInfo&&!WorksPlug->GetPowerInfo())WorksPlug->SetPowerInfo(mPowerInfo);
}
void AIndustryGenerator::PostInitializeComponents()
{
 Super::PostInitializeComponents();
 IndustryHardware::RegisterDeck(this,mAttachmentPoints);
 if(mAttachmentPoints.Num())mShouldShowAttachmentPointVisuals=true;
 if(WorksPlug&&mPowerInfo&&!WorksPlug->GetPowerInfo())WorksPlug->SetPowerInfo(mPowerInfo);
}
void AIndustryGenerator::Factory_StartPowerProduction_Implementation()
{
 if(mPowerInfo){mPowerInfo->SetFullBlast(true);mPowerInfo->SetDynamicProductionCapacity(mPowerProduction);}
}
void AIndustryGenerator::Factory_StopPowerProduction_Implementation()
{
 if(mPowerInfo)mPowerInfo->SetDynamicProductionCapacity(0);
}
void AIndustryGenerator::Factory_TickPowerProduction_Implementation(float dt)
{
 if(mPowerInfo)mPowerInfo->SetDynamicProductionCapacity(mPowerProduction);
}

static void ApplyEnamel(UMaterialInstanceDynamic* Paint,const FFactoryCustomizationData& S)
{
 if(!Paint)return;
 bool Original=S.Data.Num()<6;
 if(!Original&&S.ColorSlot==0){
  if(auto* Defaults=UFGFactorySettings::Get()){
   const auto& A=Defaults->mDefaultFactoryColor_Primary;
   const auto& B=Defaults->mDefaultFactoryColor_Secondary;
   const FLinearColor First(S.Data[0],S.Data[1],S.Data[2],A.A);
   const FLinearColor Second(S.Data[3],S.Data[4],S.Data[5],B.A);
   Original=First.Equals(A,.002f)&&Second.Equals(B,.002f);
  }
 }
 for(int32 I=0;I<6;++I)
  Paint->SetScalarParameterValue(FName(*FString::Printf(TEXT("Swatch%d"),I)),Original?-1.f:S.Data[I]);
}
static void ApplyPaint(AFGBuildable* Building,const FFactoryCustomizationData& Swatch,EIndustryFrame Kind,FName Id)
{
 if(!Building->HasActorBegunPlay() && !Building->IsActorBeginningPlay())return;
 if(Building->GetNetMode()==NM_DedicatedServer||Swatch.Data.Num()<6)return;
 TInlineComponentArray<UStaticMeshComponent*> Pieces(Building);
 TSet<UMaterialInstanceDynamic*> Seen;
 for(auto* Piece:Pieces){
  if(!Piece->GetStaticMesh())continue;
  auto* Mat=Cast<UMaterialInstanceDynamic>(Piece->GetMaterial(0));
  if(!Mat||Seen.Contains(Mat)||!Mat->GetMaterial()||(Mat->GetMaterial()->GetName()!=TEXT("M_Field6")&&Mat->GetMaterial()->GetName()!=TEXT("M_BenchPaint")))continue;
  Seen.Add(Mat);
  const bool Bench=Mat->GetMaterial()->GetName()==TEXT("M_BenchPaint");
  if(Bench&&Kind!=EIndustryFrame::Workshop){ApplyEnamel(Mat,Swatch);continue;}
  // Use the actual factory pair even on untouched workshop stands. The
  // furnace paints its cheeks and drive primary, its retaining rings secondary.
  const bool Reverse=Bench&&Id==TEXT("FieldFurnace");
  for(int32 I=0;I<6;++I)
   Mat->SetScalarParameterValue(FName(*FString::Printf(TEXT("Swatch%d"),I)),Swatch.Data[Reverse?(I+3)%6:I]);
 }
 UE_LOG(LogIndustryEquipment,Log,TEXT("Swatch %s slot=%d materials=%d RGB=%.3f %.3f %.3f"),*Building->GetName(),Swatch.ColorSlot,Seen.Num(),Swatch.Data[0],Swatch.Data[1],Swatch.Data[2]);
}
void AIndustryMachine::ApplyCustomizationData_Native(const FFactoryCustomizationData& Data)
{
 Super::ApplyCustomizationData_Native(Data);
 ApplyPaint(this,Data,MachineFrame(),GetEquipmentId());
}
void AIndustryGenerator::ApplyCustomizationData_Native(const FFactoryCustomizationData& Data)
{
 Super::ApplyCustomizationData_Native(Data);
 ApplyPaint(this,Data,EIndustryFrame::Powered,NAME_None);
}
static void InstallPaint(AFGBuildable* Building,EIndustryFrame Kind,FName Id)
{
 if(Building->GetNetMode()==NM_DedicatedServer)return;
 auto* Paint=LoadObject<UMaterialInterface>(nullptr,*IndustryArtPath(TEXT("M_Field6")));
 if(!Paint)return;
 // The drive and interchangeable tools share the workshop palette. The older
 // field finish fixes the white enamel and tints the frame instead.
 auto* Enamel=(Kind==EIndustryFrame::Workshop||Kind==EIndustryFrame::FieldDrill)
  ?LoadObject<UMaterialInterface>(nullptr,*IndustryArtPath(TEXT("M_BenchPaint"))):nullptr;
 TInlineComponentArray<UStaticMeshComponent*> Pieces(Building);
 TMap<UMaterialInterface*,UMaterialInstanceDynamic*> Finishes;
 for(auto* Piece:Pieces){
  if(!Piece->GetStaticMesh())continue;
  auto* Source=Piece->GetMaterial(0);
  if(!Source||!Source->GetMaterial())continue;
  if(Enamel&&Source->GetMaterial()==Paint->GetMaterial()&&Piece->GetStaticMesh()->GetName().StartsWith(TEXT("SM_Field")))
   Source=Enamel;
  if(Source->GetMaterial()->GetName()==TEXT("M_BenchPaint")){
   auto*& Body=Finishes.FindOrAdd(Source);
   if(!Body)Body=UMaterialInstanceDynamic::Create(Source,Building);
   Piece->SetMaterial(0,Body);
   continue;
  }
  float CoatingMode=0.f;
  Source->GetScalarParameterValue(FMaterialParameterInfo(TEXT("Industrial")),CoatingMode);
  if(CoatingMode>2.5f){
   auto*& Early=Finishes.FindOrAdd(Source);
   if(!Early)Early=UMaterialInstanceDynamic::Create(Source,Building);
   Piece->SetMaterial(0,Early);
   continue;
  }
  if(Source->GetMaterial()==Paint->GetMaterial()){
   auto*& Field=Finishes.FindOrAdd(Source);
   if(!Field)Field=UMaterialInstanceDynamic::Create(Paint,Building);
   Piece->SetMaterial(0,Field);
   continue;
  }
  if(Source->GetMaterial()->GetName()==TEXT("M_DPStock")){
   auto*& Body=Finishes.FindOrAdd(Source);
   if(!Body){
    auto* Base=LoadObject<UTexture2D>(nullptr,*IndustryArtPath(TEXT("T_DPfinish")));
    auto* Surface=LoadObject<UTexture2D>(nullptr,*IndustryArtPath(TEXT("T_DPsurface")));
    if(!Base||!Surface)continue;
    Body=UMaterialInstanceDynamic::Create(Paint,Building);
    Body->SetScalarParameterValue(TEXT("Industrial"),2.f);
    Body->SetTextureParameterValue(TEXT("Finish"),Base);
    Body->SetTextureParameterValue(TEXT("Surface"),Surface);
   }
   Piece->SetMaterial(0,Body);
   continue;
  }
  if(Source->GetMaterial()->GetName()!=TEXT("M_Highwater"))continue;
  auto*& Finish=Finishes.FindOrAdd(Source);
  if(!Finish){
   UTexture *Base=nullptr,*Normal=nullptr,*Surface=nullptr;
   if(!Source->GetTextureParameterValue(FMaterialParameterInfo(TEXT("Finish")),Base)||
      !Source->GetTextureParameterValue(FMaterialParameterInfo(TEXT("Normal")),Normal)||
      !Source->GetTextureParameterValue(FMaterialParameterInfo(TEXT("Surface")),Surface))continue;
   Finish=UMaterialInstanceDynamic::Create(Paint,Building);
   Finish->SetScalarParameterValue(TEXT("Industrial"),1.f);
   Finish->SetTextureParameterValue(TEXT("Finish"),Base);
   Finish->SetTextureParameterValue(TEXT("Normal"),Normal);
   Finish->SetTextureParameterValue(TEXT("Surface"),Surface);
  }
  Piece->SetMaterial(0,Finish);
 }
 ApplyPaint(Building,Building->GetCustomizationData_Native(),Kind,Id);
}
void AIndustryGenerator::BeginPlay()
{
 Super::BeginPlay();
 InstallPaint(this,EIndustryFrame::Powered,NAME_None);
}
void AIndustryMachine::BeginPlay()
{
 Super::BeginPlay();
 InstallPaint(this,MachineFrame(),GetEquipmentId());
 if(MachineFrame()!=EIndustryFrame::FieldDrill)InstallSignals();
 if(HasAuthority()&&mOutputInventory)mOutputInventory->OnItemAddedDelegate.AddUniqueDynamic(this,&AIndustryMachine::CountOutput);
}
namespace IndustryPortLight
{
 static UStaticMesh* Shape(const TCHAR* Name)
 {
  if(FCString::Strcmp(Name,TEXT("FieldSeal"))==0||FCString::Strcmp(Name,TEXT("FieldGuide"))==0)
   return LoadObject<UStaticMesh>(nullptr,*IndustryArtPath(FString(TEXT("SM_"))+Name));
  return LoadObject<UStaticMesh>(nullptr,*IndustryArtPath(FString(TEXT("SM_Port5"))+Name));
 }
 static UStaticMeshComponent* Mount(AIndustryMachine* Owner,USceneComponent* Port,const TCHAR* Key)
 {
  auto* Model=Shape(Key);if(!Model)return nullptr;
  auto* Part=NewObject<UStaticMeshComponent>(Owner,NAME_None,RF_Transient);
  Part->SetMobility(EComponentMobility::Movable);
  Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  Part->SetGenerateOverlapEvents(false);Part->SetCanEverAffectNavigation(false);
  Part->SetCastShadow(false);Part->SetStaticMesh(Model);
  Part->SetupAttachment(Port);
  if(const FVector* Offset=Owner->BeltTrimOffsets.Find(Port->GetFName()))
   Part->SetRelativeLocation(*Offset);
  if(const float* Width=Owner->BeltTrimScales.Find(Port->GetFName()))
   Part->SetRelativeScale3D(FVector(1.,*Width,1.));
  Part->RegisterComponent();
  return Part;
 }
}
void AIndustryMachine::InstallSignals()
{
 if(GetNetMode()==NM_DedicatedServer)return;
 auto Add=[this](USceneComponent* Port,bool Pipe,bool Out){
  IndustryPortLight::Mount(this,Port,Pipe?TEXT("Collar"):TEXT("Lining"));
  IndustryPortLight::Mount(this,Port,Pipe?TEXT("FieldSeal"):TEXT("FieldGuide"));
  auto* Arrows=IndustryPortLight::Mount(this,Port,Pipe?(Out?TEXT("PipeOut"):TEXT("PipeIn")):(Out?TEXT("BeltOut"):TEXT("BeltIn")));
  if(!Arrows)return;
  auto* Ink=Arrows->CreateDynamicMaterialInstance(0);
  if(!Ink)return;
  Ink->SetVectorParameterValue(TEXT("Signal"),Out?FLinearColor(0,0,0):FLinearColor(2.7f,.83f,.12f));
  if(Out)OutputLights.Add({Port,Ink,false});
 };
 TInlineComponentArray<UFGFactoryConnectionComponent*> Belts(this);
 for(auto* P:Belts)Add(P,false,P->GetDirection()==EFactoryConnectionDirection::FCD_OUTPUT);
 TInlineComponentArray<UFGPipeConnectionComponent*> Pipes(this);
 for(auto* P:Pipes)Add(P,true,P->GetPipeConnectionType()==EPipeConnectionType::PCT_PRODUCER);
 RefreshSignals();
}
void AIndustryMachine::RefreshSignals()
{
 const auto Job=GetCurrentRecipe();
 for(auto& Light:OutputLights)
 {
  auto* Port=Light.Port.Get();auto* Ink=Light.Ink.Get();
  if(!Port||!Ink)continue;
  auto* Pipe=Cast<UFGPipeConnectionComponent>(Port);
  const int32 I=Pipe?Pipe->GetInventoryAccessIndex():CastChecked<UFGFactoryConnectionComponent>(Port)->GetInventoryAccessIndex();
  bool On=false;
  if(Job){
   const auto& Goods=Job.GetDefaultObject()->GetProducts();
   if(Goods.IsValidIndex(I)&&Goods[I].ItemClass){
    const auto Item=Goods[I].ItemClass;
    On=(Pipe!=nullptr)==(UFGItemDescriptor::GetForm(Item)!=EResourceForm::RF_SOLID);
    if(On&&mOutputInventory&&I<mOutputInventory->GetSizeLinear()){
     const auto Filter=mOutputInventory->GetAllowedItemOnIndex(I);
     if(Filter&&Filter!=Item)On=false;
    }
   }
  }
  if(On==Light.On)continue;
  Light.On=On;
  Ink->SetVectorParameterValue(TEXT("Signal"),On?FLinearColor(.47f,3.2f,1.08f):FLinearColor(0,0,0));
 }
}


TSubclassOf<AFGFactoryHologram> AIndustryMachine::PreviewClass() const
{
    return AIndustryMachinePreview::StaticClass();
}

void AIndustryMachine::CountOutput(TSubclassOf<UFGItemDescriptor> Product,int32 Count,UFGInventoryComponent* Source)
{
    if (Source || Count <= 0 || !Product || !mCurrentRecipe) return;
    FScopeLock Lock(&OutputCountLock);
    auto& Total = OutputCounts.FindOrAdd(Product.Get());
    Total = Count <= MAX_int32 - Total ? Total + Count : MAX_int32;
}

int32 AIndustryMachine::ReadOutputCount(TSubclassOf<UFGItemDescriptor> Item)
{
    FScopeLock Lock(&OutputCountLock);
    int32 Count = 0;
    OutputCounts.RemoveAndCopyValue(Item.Get(), Count);
    return Count;
}

namespace
{
struct FEquipmentSpec
{
    const TCHAR* Key;
    const TCHAR* Title;
    const TCHAR* Description;
    int32 Length, Width, Height, MW, In, Out, PipeIn, PipeOut;
    bool bAmplify;
    float Speed;
};

const FEquipmentSpec Specs[] = {
#include "IndustryEquipmentValues.inl"
};

const FEquipmentSpec* FindSpec(const TCHAR* Key)
{
    for (const auto& Spec : Specs) if (FCString::Strcmp(Key, Spec.Key) == 0) return &Spec;
    return nullptr;
}
}

void AIndustryMachine::InitWorks(const TCHAR* Key)
{
    const auto* Spec = FindSpec(Key);
    if (!ensure(Spec)) return;
    InitWorks(Key, Spec->Title, Spec->Description, Spec->Length, Spec->Width, Spec->Height, Spec->MW,
        Spec->In, Spec->Out, Spec->PipeIn, Spec->PipeOut);
    mCanChangeProductionBoost = Spec->bAmplify;
    mManufacturingSpeed = Spec->Speed;
}

void AIndustryGenerator::InitWorks(const TCHAR* Key)
{
    const auto* Spec = FindSpec(Key);
    if (!ensure(Spec)) return;
    InitWorks(Key, Spec->Title, Spec->Description, Spec->Length, Spec->Width, Spec->Height, Spec->MW);
}
