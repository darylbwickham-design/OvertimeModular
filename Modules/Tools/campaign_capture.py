"""Run via the CSS editor PythonScript commandlet on the isolated SDK."""
import json
import sys
from pathlib import Path

import unreal

sys.path.insert(0, str(Path(__file__).resolve().parent))
import audit_effective_campaign as audit
from check_campaign import check

root = Path(__file__).resolve().parents[2]
out = root / ".stage" / "capture"
out.mkdir(exist_ok=True)
fixture = json.loads((Path(__file__).parent / "Integration/route.json").read_text(encoding="utf-8"))
steps = fixture["steps"]
paths = set(fixture["targets"])
paths.update(row["originalTarget"] for row in steps if row.get("originalTarget"))
# Phase bills come from game phase assets. Only pass classes to the class loader.
paths = {p for p in paths if not p.startswith("/Game/FactoryGame/GamePhases/")}
content = Path(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_content_dir()))
for area in ("Research", "Progression"):
    for asset in (content / "FactoryGame/Schematics" / area).rglob("*.uasset"):
        if asset.stem.startswith(("Schematic_", "Research_", "BPD_ResearchTree_")):
            package = "/Game/" + asset.relative_to(content).with_suffix("").as_posix()
            paths.add(f"{package}.{asset.stem}_C")
native = unreal.HighwaterDefinitionAudit
capture = json.loads(native.capture_effective_definitions(sorted(paths)))
(out / "effective.json").write_text(json.dumps(capture, indent=2), encoding="utf-8")
capture["migration"] = native.verify_legacy_replay()
capture["resolvedShipment"] = native.verify_resolved_shipment()
capture["starterPowerDefaults"] = audit.starter_power_defaults()
capture["spentFuel"] = audit.spent_fuel_defaults(capture["equipment"])
(out / "effective.json").write_text(json.dumps(capture, indent=2), encoding="utf-8")
progression = check(capture, steps)
(out / "route.json").write_text(json.dumps(progression, indent=2), encoding="utf-8")
rows = progression["checkpoints"]
assert capture["ready"] and capture["researchDependenciesComplete"] and capture["pickupGateRestored"]
assert len(rows) == 33 and all(not row["missing"] and not row["unbought"] for row in rows), rows[-1]
assert capture["resolvedShipment"].endswith("passed"), capture["resolvedShipment"]
unreal.log("Overtime effective campaign route passed")
