# Factory Industry

**Standalone** — Add useful machines and conversion recipes for vanilla resources. Retain the vanilla path by default. Start with the crusher, kiln, press, hand-emptied drill and a powered belt miner. Keep geology, machinery motion, power and logistics together in this release.

**Public interface to design** — Register material and deposit mappings, machine families, multiple named recipe sets, cycle times, power curves, port layouts, placement rules, tooling and workpiece presets. Accept external item classes and optional sound events. Provide workshop mounting against a supplied transform without requiring Factory Outpost.

**Overtime** — Use the current ore chains, alternate trade-offs, unlocks and shared drive rules. Field Drills identify the local ore and allow choice only for multiple types. Powered extraction enables belted output. Keep the Equipment Workshop. Route early production through workshop machines. Preserve existing port alignment, item collision, colour assignments and distance-based animation budgets.

[Source](../../mods/OvertimeDev/Source/Highwater/Private) includes FieldStand.cpp, MineHead.cpp, Strata.cpp, Drive.cpp, Logbook.cpp, Civil.cpp, SteamBase.cpp, RopeBase.cpp, Works.cpp and generated Works tables. Inspect WorksCatalog.cpp for shared registration and Fieldwork.cpp for world and scanning hooks. [Art sources](../../mods/OvertimeDev/Tools/Art) include the rig and socket generators.

**Proof** — Run a vanilla ore conversion, a third-party custom ore conversion and the original Overtime recipe through the same machine. Verify output rates, UI, belt snap, power, drive refunds, recipe persistence and offscreen animation cost.
