# Overtime Modular integration

## Runtime dependencies

SML `^3.12.1`, FactoryOutpost `^0.11.4`, FactoryParts `^0.4.1`, FactoryIndustry `^0.4.1`, FactoryAnomalies `^0.4.1`, FactorySounds `^0.4.1`. See [the dependency manifest](dependencies.json). Engine plugins in the descriptor are supplied by the game environment.

Highwater is the campaign plugin. The five linked modules provide the reusable interfaces. For a different overhaul, depend on the modules you use and register your own provider with Factory Parts. Keep your recipes, rewards and shipment requirements in your own plugin. Avoid registering competing owners for the same replacement.

Select one campaign at startup using `-FactoryCampaign=Highwater` or the following Game.ini section in the isolated profile.

```ini
[FactoryParts.Startup]
Campaign=Highwater
```

The command line takes priority. An empty selection or Vanilla uses stock progression. A nonempty unknown ID can fail validation. Keep selection consistent for the life of a save. To check integration, start a new world, credit part of a bill, restart, and verify the remaining cost and site IDs before sending anything else.

| Component | What it provides | Steam build |
|---|---|---|
| [Factory Parts](https://github.com/darylbwickham-design/FactoryParts) | Shared artwork and integration contracts | [0.4.1](https://github.com/darylbwickham-design/FactoryParts/releases/tag/v0.4.1-dev) |
| [Factory Industry](https://github.com/darylbwickham-design/FactoryIndustry) | An optional processing line alongside vanilla production | [0.4.1](https://github.com/darylbwickham-design/FactoryIndustry/releases/tag/v0.4.1-dev) |
| [Factory Anomalies](https://github.com/darylbwickham-design/FactoryAnomalies) | Collectible appearances and optional discovery rewards | [0.4.1](https://github.com/darylbwickham-design/FactoryAnomalies/releases/tag/v0.4.1-dev) |
| [Factory Sounds](https://github.com/darylbwickham-design/FactorySounds) | Optional machine audio and event captions | [0.4.1](https://github.com/darylbwickham-design/FactorySounds/releases/tag/v0.4.1-dev) |
| [Factory Outpost](https://github.com/darylbwickham-design/FactoryOutpost) | A new home for the HUB and Space Elevator | [0.11.4](https://github.com/darylbwickham-design/FactoryOutpost/releases/tag/v0.11.4-dev) |
