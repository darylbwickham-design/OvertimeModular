# Overtime Modular · 8.7.5-dev

Build an Outpost, commission the Rift and supply eight shipments.

[Download the Steam ZIP](https://github.com/darylbwickham-design/OvertimeModular/releases/download/v8.7.5-dev/Overtime-Modular-8.7.5-dev-Steam.zip) · [Release notes](https://github.com/darylbwickham-design/OvertimeModular/releases/tag/v8.7.5-dev) · [Developer guide](DEVELOPERS.md)

![Outpost in the modular campaign](outpost.png)

**Development build · Windows Steam build 588266 · tested with SML 3.12.1**

## The combined experience

Start a **new world**. Salvage the landing pod or skip onboarding to get the Outpost Kit and workshop training. Place the Outpost with the Build Gun. Use the workshops to process local resources, then follow the orders in **F8**. The platform is your HUB. The Rift is the delivery system at its centre.

Commission the Rift at the desk, then supply eight shipments. Each step requires one Mercer Sphere. Keep spheres available as you build your production lines. Overtime supplies the campaign rules that connect the machines, discoveries, Outpost, visuals and sound cues.

## Choose your installation

This is a separate development track from [Overtime 8.2.5](https://github.com/darylbwickham-design/Overtime/releases/tag/v8.2.5). Both use the Highwater plugin ID. **Never combine them or load your 8.2.5 save here.**

1. Use an isolated Windows Steam installation with SML 3.12.1 and a fresh mod profile. Close the game.
2. Extract the complete Steam ZIP into `FactoryGame/Mods`. It contains Highwater and the five modules below. Leave SML installed separately. Check for `Mods/Highwater/Highwater.uplugin` with no extra wrapper folder.
3. Launch that installation with `-FactoryCampaign=Highwater -d3d12`. Remove any `-FactoryOutpostVanilla` flag because it overrides campaign selection.
4. Check that Overtime 8.7.5 and all five modules appear in the mod list. Start a new save and check F8. If ordinary Project Assembly is active, check the launch flags and profile before continuing.

For vanilla progression choose individual modules below with their dependencies. Use separate saves for each setup.

| Component | What it provides | Steam build |
|---|---|---|
| [Factory Parts](https://github.com/darylbwickham-design/FactoryParts) | Shared artwork and integration contracts | [0.4.1](https://github.com/darylbwickham-design/FactoryParts/releases/tag/v0.4.1-dev) |
| [Factory Industry](https://github.com/darylbwickham-design/FactoryIndustry) | An optional processing line alongside vanilla production | [0.4.1](https://github.com/darylbwickham-design/FactoryIndustry/releases/tag/v0.4.1-dev) |
| [Factory Anomalies](https://github.com/darylbwickham-design/FactoryAnomalies) | Collectible appearances and optional discovery rewards | [0.4.1](https://github.com/darylbwickham-design/FactoryAnomalies/releases/tag/v0.4.1-dev) |
| [Factory Sounds](https://github.com/darylbwickham-design/FactorySounds) | Optional machine audio and event captions | [0.4.1](https://github.com/darylbwickham-design/FactorySounds/releases/tag/v0.4.1-dev) |
| [Factory Outpost](https://github.com/darylbwickham-design/FactoryOutpost) | A new home for the HUB and Space Elevator | [0.11.4](https://github.com/darylbwickham-design/FactoryOutpost/releases/tag/v0.11.4-dev) |

## What changed in 8.7.5

Tier 1 no longer offers the **Constructor compatibility** milestone or a duplicate Workshop Press. Eligible third-party Constructor recipes now use the Workshop Press unlocked during training. The five dependency modules are unchanged from 8.7.4.

[Changelog and known issues](CHANGELOG.md)

### Earlier changes

The deck now adjusts to uneven terrain. Sand and rock placements cleared the walkway and HUB in the tested locations. Extreme slopes can still be rejected. Resource seams now use the Nanite material on DX12 and Vulkan.

**Use DX12.** Vulkan can crash or hang when quitting, including in the SML-only control. Full paid Overtime progression, multiplayer, refunds and audible playback are still under test. Report the world location, steps, module versions and renderer with any defect.

## Development history

[Build timeline and source checksums](HISTORY.md)

## Source and artwork

The [plugin directory](Plugin/Highwater) contains the release source, descriptor and editable Unreal packages. [Tools](Tools) contains authoring or build helpers. The original scripts assume the development workspace layout and local SDK paths. Supply your own matching Satisfactory SDK, SML and dependencies. Do not install this checkout as a Steam build. Use the release ZIP for play.

[Original art and audio inputs](ArtSource) for this module are stored separately from the editable plugin.

## Support

[Report an issue](https://github.com/darylbwickham-design/OvertimeModular/issues/new) with the game build, plugin versions, renderer, reproduction steps and relevant log lines. Remove personal paths and account details.
