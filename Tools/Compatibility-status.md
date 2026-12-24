# Steam 588266 modular playtest status

These are private playtest revisions for SML 3.12.1. The six-package report records exact ZIP versions, hashes, sizes, exports and native family imports. The profile manifests identify the ZIPs copied into each isolated launch directory.

| Plugin | Implemented in the private builds | Player checks |
|---|---|---|
| Factory Parts | Passive module, shared fittings and finishes, soft catalogue and public mount and event types | Load and vanilla isolation |
| Factory Outpost | Native HUB and Space Elevator replacements, shared deck preview, typed dismantle dispatch, settings and mounts for both site types | Both starts, first placement, refunds, intake fit, phase credit and dismantle |
| Factory Industry | Three powered workshop machines, a vanilla iron chain, optional mounts and a producer compatibility API | Workshop unlock, production, mounting, save and reload |
| Factory Anomalies | Optional Mercer Sphere finish and a one-time discovery reward tied to its pickup ID | Scanner timing, visual restore, collection and repeat claim |
| Factory Sounds | Optional vanilla Constructor cues, local controls and committed-event playback | Start, run, stop, volume, mute, stock restore, captions and ADA |
| Highwater | Explicit activation, private campaign fork, relocated recovered artwork, research brush lifetime changes, producer mapping and retained Constructor option | Campaign-off and campaign-on paths, MAM after reload, external recipes, commissioning, shipments and ending |

The handoff remains incomplete. The wider industrial machinery, drive services and other shared behaviors still need extraction from Highwater. The full pack resolver, saved structural revision enforcement and legacy save migration also remain open. The legacy ID map is the reference for that work. The developer example compiles with its declared dependencies and exercises the catalogue, mount occupancy and optional order through the Parts and Outpost APIs. Its extension notes cover the three other features.

The campaign data check resolves the relocated research artwork and exercises a ninth delivery in an offline fixture. The result covers reference data and package links.

| GitHub report | Change in the private builds | Pending player check |
|---|---|---|
| [MAM crash](https://github.com/darylbwickham-design/Overtime/issues/2) | Retained typed research textures, complete brush values and validation before publishing the research tree | Browse, close and reopen the MAM after reload |
| [Vulkan missing surfaces](https://github.com/darylbwickham-design/Overtime/issues/3) | Recooked editable artwork for D3D and Vulkan SM5 and SM6 | Compare the same scene on DX12 and Vulkan, including moving parts, belt items and port lights |
| [Constructor-only recipes](https://github.com/darylbwickham-design/Overtime/issues/1) | Public producer mapping through Industry, with the original producer list and unlocks preserved. An optional campaign flag keeps the stock Constructor available. | Try an external recipe with its original unlock in both campaign configurations |

Runtime progression and rendering results remain pending until observed in the owner profiles. Keep all three GitHub reports open during these checks.
