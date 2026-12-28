# Overtime Modular · 8.7.14-dev

Build an Outpost, commission the Rift and supply eight shipments.

![Outpost in the modular campaign](outpost.png)

This branch holds development source for Windows Steam build 588266 with SML 3.12.1. The combined test ZIP is a local build. No new public release is available here.

## Start a test world

1. Close the game. Use a fresh, separate Steam installation and a new save. Keep Classic, earlier Highwater builds, Factory Sounds and Factory Anomalies out of this profile.
2. Check the SHA-256 file supplied with `Overtime-8.7.14-dev-Steam.zip`. Extract that ZIP at the game root. The resulting directory `FactoryGame/Mods` should contain exactly SML, FactoryParts, FactoryIndustry, FactoryOutpost and Highwater. Check for `FactoryGame/Mods/Highwater/Highwater.uplugin`.
3. Use the supplied Industry and Parts binaries. This candidate has local compatibility patches against Industry 0.4.5 and Parts 0.4.1. Stock downloads with the same version numbers lack these patches.
4. Launch with `-FactoryCampaign=Highwater -d3d12`. Remove `-FactoryOutpostVanilla`, which overrides campaign selection. Check the active profile and launch options if ordinary Project Assembly appears.
5. Salvage the landing pod or skip onboarding to receive the Outpost Kit and workshop training. Place the Outpost with the Build Gun. Follow orders with F8, commission the Rift at the desk and complete all eight shipments. Reserve one Mercer Sphere for each shipment.

Campaign saves depend on the selected providers and structural plan. Keep this development profile separate from regular play. The [integration guide](DEVELOPERS.md) explains the pins, build and tests.
