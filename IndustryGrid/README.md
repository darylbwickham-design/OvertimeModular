# Factory Industry grid playtests

Both Windows launchers check the installed mod versions and file hashes. Save and
quit Satisfactory before switching. Both use Overtime 8.7.13 and keep the original
campaign progression.

| Launcher | Industry | First launch |
| --- | --- | --- |
| [Tiers 0–1](Play-Tiers-0-1.cmd) | 0.4.4-dev | Copies the newest SwapQA world to `Industry-0.4.4-start` |
| [All tiers](Play-All.cmd) | 0.4.5-dev | Copies the newest SwapQA or corrected tier test world to `Industry-0.4.5-start` |

Each launcher uses an independent save folder. Later launches keep that profile's
own progress. The original SwapQA installation stays on Industry 0.4.3. The
superseded 8.7.12 experiment under `early` granted junctions early. Neither
launcher reads saves from that folder.

## What to check

1. Place a new Rolling Mill on foundations. Feed both orange belt inputs in
   straight lines from poles on the same lanes. Rotate the mill 90 degrees and
   repeat. For a sideways shift of one lane, start with a full foundation of
   space in front of the housing. Very tight curves can still be invalid.
2. Compare the Mechanical Assembler with the Manufacturer. Its four belt inputs
   sit at ±2 m and ±6 m. The separate Assembly Line has five belt inputs and
   one pipe input. The Assembly Line and Industrial Mixer are now 24 m wide.
3. Aim the Powered Miner at an exposed, unoccupied ore node next to a foundation.
   Scroll around the node. The miner should pivot on the node and check actual
   building clearance. The same test should work on uneven ore away from floors.
4. Conveyor hardware unlocks the Conveyor Idler and Cable Junction Box. Commission
   Rift I and complete **Outpost 3 / Mechanical handling** for the Conveyor
   Splitter and Conveyor Merger.

Existing conveyor and pipe splines can still end at the previous locations.
Reconnect affected runs on the test copy. The launcher does not rewrite a save
or move neighboring buildings.

## Model previews

The [tier 0–1 guide](Tiers-0-1.md) and [all-tier guide](Machines.md) list the
width, length, lane offsets and pipe counts for each machine with ports.

[Rolling Mill](ModelQA/Rollstand-assembled.png) ·
[Mechanical Assembler](ModelQA/Fittingtable-assembled.png) ·
[Assembly Line](ModelQA/DPMechanicalAssembler-assembled.png) ·
[Industrial Mixer](ModelQA/Mixer-assembled.png) ·
[Blast Furnace](ModelQA/DPBlastFurnace-assembled.png) ·
[Process Reactor](ModelQA/DPProcessReactor-assembled.png)

These are renders of the local models at rest. Materials and lighting in the game
can differ.

## Verification

From the workspace root, use the Python interpreter bundled with the local Unreal installation.

```powershell
& 'D:/UECSS87/Engine/Binaries/ThirdParty/Python3/Win64/python.exe' -B FitBuild/IndustryGrid/probe/static_check.py early --industry FitBuild/IndustryGrid/early/source/FactoryIndustry
& 'D:/UECSS87/Engine/Binaries/ThirdParty/Python3/Win64/python.exe' -B FitBuild/IndustryGrid/probe/static_check.py full
& 'D:/UECSS87/Engine/Binaries/ThirdParty/Python3/Win64/python.exe' -B FitBuild/IndustryGrid/probe/check_routes.py
& 'D:/UECSS87/Engine/Binaries/ThirdParty/Python3/Win64/python.exe' -B FitBuild/IndustryGrid/probe/check_junctions.py
& ./FitBuild/IndustryGrid/Launch.ps1 -CheckOnly
& ./FitBuild/IndustryGrid/Launch.ps1 -Full -CheckOnly
node FitBuild/IndustryGrid/probe/review.cjs early
node FitBuild/IndustryGrid/probe/review.cjs full
```

The route test checks straight and offset geometry at all four foundation rotations.
The game makes the final decision about collision, belt curves and node placement.
The junction test reads two private Overtime save copies and accepts additional
save paths for checking progression. No saves are part of the Steam bundles.
