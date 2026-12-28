#include "CampaignOutpostCommandlet.h"
#include "Misc/AutomationTest.h"
int32 UCampaignOutpostCommandlet::Main(const FString& Params)
{
#if WITH_DEV_AUTOMATION_TESTS
 auto& Framework=FAutomationTestFramework::Get();
 int32 Failures=0;
 for(const auto* Name : {TEXT("FOutpostProfileTest"),TEXT("FOutpostShellTest"),TEXT("FOutpostPortTest"),TEXT("FOutpostRegistryTest")}){
  if(!Framework.ContainsTest(Name)){UE_LOG(LogTemp,Error,TEXT("Unregistered: %s"),Name); ++Failures; continue;}
  Framework.StartTestByName(Name,0);
  if(!Framework.GetCurrentTest()){UE_LOG(LogTemp,Error,TEXT("Unable to run: %s"),Name); ++Failures; continue;}
  FAutomationTestExecutionInfo Info;
  const bool Ok=Framework.StopTest(Info);
  UE_LOG(LogTemp,Display,TEXT("Test Completed. %s: %s"),Name,Ok?TEXT("passed"):TEXT("failed"));
  if(!Ok)++Failures;
 }
 return Failures;
#else
 return 2;
#endif
}
