#include "Works.h"
#include "RopeBase.h"
#include "Audio.h"
#include "AkComponent.h"
#include "FGItemPickup.h"
#include "AkAudioEvent.h"
#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "FGGameUserSettings.h"
#include "FGLocalSettings.h"
#include "FGOptionInterface.h"
#include "FGPlayerController.h"
#include "Audio/FactorySoundPlayback.h"
#include "FGGamePhase.h"
#include "FGGamePhaseManager.h"
#include "Interfaces/IPluginManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Sound/SoundWaveProcedural.h"
#include "UI/FGGameUI.h"

namespace HWSpeech
{
 struct FLine{const TCHAR* Name;const TCHAR* Caption;float Duration;float Start=0;float End=0;};
 const FLine Table[]={
 #include "WorksVoice.inl"
 #include "ExpeditionVoice.inl"
 #include "ArtefactVoice.inl"
 };
 const FLine* Find(const FString& Key)
 {
  for(auto& Line:Table)if(Key==Line.Name)return &Line;
  return nullptr;
 }
 // Player comparison with the vanilla dialogue mix, +3 dB over RC2.
 constexpr float VoiceTrim=1.70f*1.41253754f;
 // Only round off the highest peaks. Leave room for both sliders at 100%.
 static int16 LimitVoicePeak(int16 Sample)
 {
  const int32 Magnitude=Sample<0?-int32(Sample):int32(Sample);
  constexpr int32 Knee=11500,Room=1800;
  static_assert((Knee+Room)*VoiceTrim<32767.f);
  if(Magnitude<=Knee)return Sample;
  const int32 Excess=Magnitude-Knee;
  const int32 Limited=Knee+Room*Excess/(Room+Excess);
  return int16(Sample<0?-Limited:Limited);
 }
 float Volume()
 {
  auto Settings=UFGGameUserSettings::GetOptionInterface();
  if(!Settings)return VoiceTrim;
  auto Value=[&Settings](const TCHAR* Key){return FMath::Clamp(Settings->GetOptionValueTyped<float>(Key,1.f),0.f,1.f);};
  return VoiceTrim*Value(TEXT("RTPC.Menu_Volume_Master"))*Value(TEXT("RTPC.Menu_Volume_Dialogue"));
 }
 USoundWaveProcedural* Read(const FLine& Line)
 {
  auto Mod=IPluginManager::Get().FindPlugin(TEXT("Highwater"));
  if(!Mod)return nullptr;
  TArray<uint8> Bytes;
  const auto Path=Mod->GetBaseDir()/TEXT("Resources/Voice")/(FString(Line.Name)+TEXT(".wav"));
  const int64 Size=IFileManager::Get().FileSize(*Path);
  if(Size<44||Size>1024*1024||!FFileHelper::LoadFileToArray(Bytes,*Path))return nullptr;
  FWaveModInfo Info;
  if(!Info.ReadWaveInfo(Bytes.GetData(),Bytes.Num())||*Info.pFormatTag!=FWaveModInfo::WAVE_INFO_FORMAT_PCM||
    *Info.pChannels!=1||*Info.pSamplesPerSec!=24000||*Info.pBitsPerSample!=16||
    Info.SampleDataStart<Bytes.GetData()||Info.SampleDataEnd>Bytes.GetData()+Bytes.Num()||
    Info.SampleDataSize%2)return nullptr;
  // Steam intercom masters include a one-second reverb tail. Dry masters
  // remain valid for editor builds.
  const float Seconds=Info.SampleDataSize/48000.f;
  const float Tail=Seconds-Line.Duration;
  if(FMath::Abs(Tail)>.005f&&FMath::Abs(Tail-1.f)>.005f)return nullptr;
  TArray<int16> Samples;
  Samples.SetNumUninitialized(Info.SampleDataSize/sizeof(int16));
  FMemory::Memcpy(Samples.GetData(),Info.SampleDataStart,Info.SampleDataSize);
  if(!Line.End)for(auto& Sample:Samples)Sample=LimitVoicePeak(Sample);
  auto* Wave=NewObject<USoundWaveProcedural>(GetTransientPackage(),NAME_None,RF_Transient);
  Wave->SetSampleRate(24000);Wave->NumChannels=1;Wave->Duration=Seconds;
  Wave->QueueAudio(reinterpret_cast<const uint8*>(Samples.GetData()),Info.SampleDataSize);
  return Wave;
 }
}
int32 UHighwaterWorld::CheckRadio()
{
 int32 Good=0;
 for(const auto& Line:HWSpeech::Table)if(HWSpeech::Read(Line))++Good;
 UE_LOG(LogHighwater,Display,TEXT("Highwater radio decoded %d/%d"),Good,int32(UE_ARRAY_COUNT(HWSpeech::Table)));
 return int32(UE_ARRAY_COUNT(HWSpeech::Table))-Good;
}
void UHighwaterWorld::UnlockChime()
{
 auto* W=GetWorld();
 if(!W||W->GetNetMode()==NM_DedicatedServer||FParse::Param(FCommandLine::Get(),TEXT("nosound"))||FParse::Param(FCommandLine::Get(),TEXT("HighwaterCheck")))return;
 // Let the game's own upgrade event handle routing and volume.
 auto* Lead=LoadObject<UAkAudioEvent>(nullptr,TEXT("/Game/WwiseAudio/Events/Interface/UpgradeVisuals/Play_UI_UnlockUpgradeJuice_Lead.Play_UI_UnlockUpgradeJuice_Lead"));
 if(Lead&&Lead->PostAmbient(nullptr,nullptr,nullptr,AkCallbackType{},nullptr)!=AK_INVALID_PLAYING_ID){
  UE_LOG(LogHighwater,Display,TEXT("Outpost milestone: native upgrade lead"));
 }else UE_LOG(LogHighwater,Warning,TEXT("Could not play native upgrade lead"));
}
void UHighwaterWorld::Queue(const FString& Key)
{
 if(Key.StartsWith(TEXT("Trial"))||Key.StartsWith(TEXT("Order"))||Key.StartsWith(TEXT("Hub")))return;
 if(GetWorld()->GetNetMode()==NM_DedicatedServer||UFGLocalSettings::Get()->mNoNarrativeMessages)return;
 if(HWSpeech::Find(Key))Inbox.AddUnique(Key);
}
void UHighwaterWorld::Advanced(UFGGamePhase* Phase,bool Suppressed)
{
 if(!Phase||Suppressed||!Original.Contains(Phase))return;
 const auto Id=Phase->GetName().Right(1);
 if(Id!=TEXT("5"))Queue(TEXT("Order")+Id);
}
void UHighwaterWorld::Completed(bool Suppressed)
{
 if(!Suppressed)Queue(TEXT("Order5"));
}
void UHighwaterWorld::Silence()
{
 LureSource.Reset();LureId.Reset();
 if(IsValid(Radio))Radio->Stop();
 Radio=nullptr;bInterrupted=false;Notice.Reset();NoticeEnds=0;
}
void UHighwaterWorld::Dispatch()
{
 if(!LureId.IsEmpty()&&!Inbox.IsEmpty())Silence();
 if(!LureId.IsEmpty()||(Notice.IsEmpty()&&Inbox.IsEmpty()))return;
 if(UFGLocalSettings::Get()->mNoNarrativeMessages){Silence();Inbox.Reset();return;}
 auto* W=GetWorld();
 auto* Controller=Cast<AFGPlayerController>(W->GetFirstPlayerController());
 auto* UI=Controller?Controller->GetGameUI():nullptr;
 double Clock=W->GetTimeSeconds();
 if(UI&&(UI->GetActiveAudioMessage()||UI->mPendingInterruptMessage||!UI->mMessageQueue.IsEmpty()))
 {
  if(!bInterrupted&&!Notice.IsEmpty())
  {
   if(IsValid(Radio))Radio->SetPaused(true);
   InterruptedAt=Clock;bInterrupted=true;
  }
  return;
 }
 if(bInterrupted){
  NoticeEnds+=Clock-InterruptedAt;bInterrupted=false;
  if(IsValid(Radio))Radio->SetPaused(false);
 }
 if(IsValid(Radio))Radio->SetVolumeMultiplier(HWSpeech::Volume());
 if(NoticeEnds>Clock)return;
 Silence();
 if(Inbox.IsEmpty()||!IsValid(Controller))return;
 if(Controller->bShowMouseCursor&&(Inbox[0]!=TEXT("Exp34")||UGameplayStatics::IsGamePaused(W)))return;
 if((Inbox[0]==TEXT("Exp33")||Inbox[0]==TEXT("Exp34"))&&(!UI||Controller->IsPlayingIntroSequence()))return;
 const FString Cue=Inbox[0];Inbox.RemoveAt(0);
 auto* Script=HWSpeech::Find(Cue);if(!Script)return;
 if(Book.IsValid()){
  Book->LastMessage=Cue;
  if(Cue==TEXT("Exp33"))Book->bLandingAnnounced=true;
  if(Cue==TEXT("Exp34"))Book->bKitAnnounced=true;
 }
 Notice=TEXT("ADA   /   HIGHWATER\n")+FString(Script->Caption);
 NoticeDuration=Script->Duration+.55;
 NoticeEnds=Clock+NoticeDuration;
 if(FParse::Param(FCommandLine::Get(),TEXT("nosound"))||FParse::Param(FCommandLine::Get(),TEXT("HighwaterCheck")))return;
 if(auto* Wave=HWSpeech::Read(*Script))
 {
  NoticeDuration=Wave->Duration+.55;NoticeEnds=Clock+NoticeDuration;
  if(auto* Playback=W->GetSubsystem<UFactorySoundPlayback>())
   Radio=Playback->CreateLocalVoice(Controller,Wave,HWSpeech::Volume());
  if(Radio){Radio->SetVolumeMultiplier(HWSpeech::Volume());Radio->Play();
   UE_LOG(LogHighwater,Display,TEXT("ADA playback %s gain=%.2f"),*Cue,HWSpeech::Volume());}
 }else UE_LOG(LogHighwater,Warning,TEXT("Missing or invalid ADA recording %s"),*Cue);
}
void UHighwaterWorld::PollLures()
{
 auto* W=GetWorld();
 auto* PC=Cast<AFGPlayerController>(W->GetFirstPlayerController());
 if(!PC||!PC->IsLocalController()||!PC->GetPawn()||W->bIsTearingDown)return;
 const double Now=W->GetTimeSeconds();
 auto* UI=PC->GetGameUI();
 auto* Playback=W->GetSubsystem<UFactorySoundPlayback>();
 const bool bVoiceBusy=!IsValid(UI)||UI->GetActiveAudioMessage()||UI->mPendingInterruptMessage||
    !UI->mMessageQueue.IsEmpty()||!Inbox.IsEmpty()||PC->IsPlayingIntroSequence()||
    UFGLocalSettings::Get()->mNoNarrativeMessages||!Playback||Playback->VoiceMuted();
 const auto Position=PC->GetPawn()->GetActorLocation();
 const auto Near=[&](AFGItemPickup* Item){
  return IsValid(Item)&&Item->GetWorld()==W&&!Item->IsActorBeingDestroyed()&&!Item->IsPickedUp()&&
      FVector::DistSquared(Item->GetActorLocation(),Position)<=FMath::Square(5000.);
 };
 // WAT owns the trigger and repeat cadence. No history or progression writes.
 if(!LureId.IsEmpty()){
  const auto* Script=HWSpeech::Find(LureId);
  const double LureElapsed=Now-LureStarted;
  if(bVoiceBusy||!Near(Cast<AFGItemPickup>(LureSource.Get()))||!Script||LureElapsed>=Script->Duration||!IsValid(Radio)){
   Silence();
  }else{
   Radio->SetVolumeMultiplier(HWSpeech::Volume()/1.41253754f);
   if(Playback->ShowCaptions()&&LureElapsed>=Script->Start&&LureElapsed<Script->End){
    Notice=TEXT("ADA\n")+FString(Script->Caption);
    NoticeEnds=LureStarted+Script->End;
    NoticeDuration=Script->End-Script->Start;
   }else Notice.Reset();
  }
 }
 if(Now<LureScan)return;
 LureScan=Now+.1;
 for(auto It=ProximitySpeakers.CreateIterator();It;++It){
  auto* Item=Cast<AFGItemPickup>((*It).Get());
  if(!Item||Item->GetWorld()!=W){It.RemoveCurrent();continue;}
  if(!Near(Item))continue;
  auto* Field=FindFProperty<FObjectPropertyBase>(Item->GetClass(),TEXT("m_MercerSphereVO"));
  auto* Voice=Field?Cast<UAkComponent>(Field->GetObjectPropertyValue_InContainer(Item)):nullptr;
  if(!IsValid(Voice)||Voice->GetWorld()!=W||!Voice->IsRegistered()||!Voice->HasActiveEvents())continue;
  auto* Loop=FindFProperty<FObjectPropertyBase>(Item->GetClass(),TEXT("m_WeirdAlienLoop"));
  if(!Loop||Loop->GetObjectPropertyValue_InContainer(Item)==Voice)continue;
  if(bVoiceBusy||Now<LureRetry||!LureId.IsEmpty()||!Notice.IsEmpty()||IsValid(Radio)){Voice->Stop();continue;}
  // No saved Survey Control photograph receipt exists, so 09 stays reserved.
  constexpr int32 Choices[]={1,2,3,4,5,6,7,8,10};
  int32 Pick;
  do{Pick=Choices[FMath::RandHelper(UE_ARRAY_COUNT(Choices))];}while(Pick==LastLure);
  const FString Key=FString::Printf(TEXT("Artefact%02d"),Pick);
  const auto* Script=HWSpeech::Find(Key);
  auto* Wave=Script?HWSpeech::Read(*Script):nullptr;
  if(!Wave)continue;
  Radio=Playback->CreateLocalVoice(PC,Wave,HWSpeech::Volume()/1.41253754f);
  if(!Radio)continue;
  Voice->Stop();
  LureId=Key;LureSource=Item;LureStarted=Now;LastLure=Pick;
  LureRetry=Now+Wave->Duration+1.;
  Radio->Play();
 }
}
void UHighwaterWorld::PollKeys()
{
 auto* PC=GetWorld()->GetFirstPlayerController();if(!PC||!PC->IsLocalController())return;
 PollLures();
 HWRope::Poll(PC);
 PollSite(PC);
 PollWorkshop(PC);
 const bool Press=PC->IsInputKeyDown(EKeys::F7),Show=PC->IsInputKeyDown(EKeys::F8);
 if(!PC->bShowMouseCursor)
 {
  if(Press&&!bHeld){RefreshStudies();if(Known&1){bMeter=!bMeter;bBoard=false;}}
  if(Show&&!bBoardHeld)
  {
   if(PC->IsInputKeyDown(EKeys::LeftShift)||PC->IsInputKeyDown(EKeys::RightShift)){
    if(ActiveDesk==1){DeskOpen=true;bBoard=false;bMeter=false;BrowseSite=true;SiteRefresh=0;}
    else {bBoard=true;bMeter=false;SiteRefresh=0;}
   }
   else if(PC->IsInputKeyDown(EKeys::LeftAlt)||PC->IsInputKeyDown(EKeys::RightAlt)){Silence();Inbox.Reset();}
   else if(PC->IsInputKeyDown(EKeys::LeftControl)||PC->IsInputKeyDown(EKeys::RightControl)){
    if(Book.IsValid()&&Notice.IsEmpty())Queue(Book->LastMessage);
   }
   else if(ActiveDesk){DeskOpen=!DeskOpen;bBoard=false;bMeter=false;SideOrder=nullptr;SiteRefresh=0;}
   else {bBoard=!bBoard;bMeter=false;SideOrder=nullptr;SiteRefresh=0;}
  }
 }
 bHeld=Press;bBoardHeld=Show;
}
