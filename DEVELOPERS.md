# Campaign integration

Highwater 8.7.14-dev runs on Steam CL 588266 and SML 3.12.1. The [pin file](MODULE-REPOS.json) records the three public commits and [dependencies](dependencies.json) records loader versions. Only the development distribution includes the local compatibility patch. Preserve the ZIP manifest alongside any test results.

## Public API 1.1

- [Factory Parts](https://github.com/darylbwickham-design/FactoryParts/wiki/Integration) 0.4.1 supplies the native descriptor classes. CampaignRecipeBindings.inl and the public item lookup map authored aliases to those identities. Legacy class redirects are registered only for the selected campaign. Distinguish the ten resource node descriptors from their inventory products.
- [Factory Industry](https://github.com/darylbwickham-design/FactoryIndustry/wiki) 0.4.5 receives an explicit replacement profile. WorksCatalog.cpp resolves authored recipes, declares equipment dispositions, enables the campaign job set and registers the profile with UIndustryProviderRegistry. The custom catalogue lets SML discover the recipes. Campaign milestones and research control access. Native dispositions left in place retain their functions.
- [Factory Outpost](https://github.com/darylbwickham-design/FactoryOutpost/wiki) 0.11.4 supplies the site and animated rig. HighwaterWorldModule.cpp registers one combined site profile for Highwater.Guide. Expedition.cpp supplies native and trial actions and motion IDs. Highwater owns the ordered guide and ledger. Registering the old site recipe path as well would introduce competing owners.
- Select the plan with `-FactoryCampaign=Highwater` before startup. The normal provider path is available with `-FactoryOutpostVanilla` in a separate profile. Audio and discovery live inside Highwater under Private/Audio and Private/Discovery. Keep independent legacy projects out of the test profile.

## Parts patch handoff

The [Parts patch](Modules/Tools/Integration/Parts-1.1.patch) applies to fe4418a. A cold packaged launch with the original binary intermittently asserted in Niagara during native class creation. The FactoryParts frames at RVAs 0x6A43A and 0x54D77 resolve within UFactoryItem::InitializeItem and UFPMaterial_Assay. The Assay peer is the native hard drive. The patch delays stock peer loading until engine initialization has completed. It preserves native identity, form, stack, icons and mesh setup. Test repeated cold launches, tier progression and peer category and fluid appearance before separate provider publication.

## Industry patch handoff

Apply [Industry-1.1.patch](Modules/Tools/Integration/Industry-1.1.patch) only to a staging copy of commit 6ce25f0. Rebuild Industry and Highwater together. Do not mix patched and unpatched DLLs.

1. An external build recipe can produce a specialized sibling of the catalogue actor. Before the patch the placement check demands a direct descendant even for the same manufacturer family. The added path requires matching equipment ID, family, machine frame and every local port transform, name, direction and form. An unrelated actor or changed port must fail.
2. The deposit descriptor used for placement and recovery can differ from the recipe's inventory product. The default mapping is identity. The campaign overrides DepositForProduct. Test chalk on the correct deposit, off/on, recovery and a second wrong deposit. Check that the output is the native Parts inventory class.
3. The EquipmentSpecs rename avoids MSVC unity shadowing. Run IndustryAudit without Highwater and check the original negative cases before publishing a provider change. No independent provider repository is changed by these steps.

## Isolated build

Use a clean working directory, Python 3.12, Node, Git, the CSS UE 5.6 SDK and the matching external SML development checkout. Set ENGINE in steam_build.py for the local SDK. Supply the base FactoryGame project at `.stage/sdk`, with SML in Mods and no other mod sources. Enable SML, FactoryParts, FactoryIndustry, FactoryOutpost and Highwater in its project descriptor. Copy Modules/Overtime to .stage/sdk/Mods/Highwater without generated folders. Fetch each pin from its own origin into the local Git object store, for example with `git fetch --no-tags <repo> <sha>`. Verify the branch and tree IDs in MODULE-REPOS.json.

Run from the repository root in a fresh stage. The prepare step reconstructs and verifies the original Rift rig in the staged copy. It leaves all authoring inputs alone.

```text
python -B Modules/Tools/campaign_build.py prepare
python -B Modules/Tools/campaign_build.py verify
python -B Modules/Tools/campaign_build.py editor
python -B Modules/Tools/campaign_build.py industry
python -B Modules/Tools/campaign_build.py capture
python -B Modules/Tools/campaign_build.py shipping
python -B Modules/Tools/campaign_build.py cook
python -B Modules/Tools/campaign_build.py package
python -B Modules/Tools/campaign_bundle.py --sml <clean-SML-3.12.1-directory>
node Modules/Tools/campaign-parity.cjs "../Overtime 8.2.6"
node Modules/Tools/campaign-evidence.cjs "../Overtime 8.2.6"
```

Use the local development-8.7.14 branch at the source revision being packaged. The comparison uses the signed Classic tag commit in a separate, read-only checkout. The output directory is output/Campaign-8.7.14. Keep loose PDBs and build logs private. QA/Campaign contains the data comparison and route assumptions. The older release-index and six-module example scripts are historical tools.

## Acceptance

For Outpost automation only, copy the two files in Modules/Tools/Integration/Tests into the private Highwater source folder of a separate editor test stage. Compile the editor and run UnrealEditor-Cmd against its project with `-run=CampaignOutpost -unattended -NullRHI -NoSound -NoSplash`. The commandlet returns the number of missing or failed tests. The shipping stage must exclude these files.

Unpack from the combined ZIP into a disposable copy only. The local test runner expects the clean game root at .stage/game. Run campaign_bundle.py --deploy once. Run campaign_smoke.ps1 with -Scenario Landing, Skip, Reload and Vanilla separately, with the game closed. For the Desk scenario use a second clean copy at .stage/HWPlay with the same mod set. The existing preview harness selects a temporary platform location and checks desk access at 45 degrees. Never point it at a live profile. The smoke test runs offscreen without sound. Check game logs for campaign activation, one ledger, saved balances, loaded art and provider errors.

For manual checks use a new test profile with audio enabled. Compare landing and skip, kit count, chatty milestones and stale HUD rows after purchases. Verify seating, workshop reservation and drive recovery, drill output after power cycling, port connections and rotation on sloped ground. Commission once and save before and after each of eight payments. Confirm the motion, guide and exactly one sphere charged per shipment. Approach both artefact types, leave, return, reload and pick up while speaking. Verify captions, mute, native dialogue priority and no doubled speech. Cue 09 requires a first photograph delivered to Survey Control and remains withheld until that receipt exists.
