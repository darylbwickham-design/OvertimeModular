using UnrealBuildTool;
public class Highwater : ModuleRules
{
 public Highwater(ReadOnlyTargetRules target) : base(target)
 {
   PCHUsage=PCHUsageMode.UseExplicitOrSharedPCHs;
   PrivateDependencyModuleNames.AddRange(new[] { "FactoryParts", "FactoryOutpost", "FactoryIndustry", "FactoryAnomalies", "FactorySounds" });
   PrivateDependencyModuleNames.Add("ProceduralMeshComponent");
   PrivateDependencyModuleNames.Add("Json");
   PrivateDependencyModuleNames.AddRange(new[] { "Core","CoreUObject","Engine","FactoryGame","SML","AbstractInstance","Slate","SlateCore","UMG","Projects","InputCore","EnhancedInput","GameplayTags","PhysicsCore","AkAudio" });
 }
}
