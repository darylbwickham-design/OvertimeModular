"""Copy the previously relocated art project and derive the Industry ownership changes."""

import argparse
import csv
import json
from pathlib import Path
import re
import shutil


MODULAR = Path(__file__).resolve().parents[3]
TMP = MODULAR.parent / "tmp"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("previous", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    previous = args.previous.resolve(strict=True)
    destination = args.destination.resolve()
    if not previous.is_relative_to(TMP) or not destination.is_relative_to(TMP) or destination.exists():
        parser.error("Use two private art projects and a fresh destination under tmp")
    plan = json.loads((previous / "asset-owners.json").read_text(encoding="utf-8-sig"))
    for entry in plan.values():
        entry.pop("previousOwner", None)
    source = MODULAR / "Modules/FactoryIndustry/Source/FactoryIndustry/Private"
    with (MODULAR / "Sol-Handoff/machines.csv").open(newline="", encoding="utf-8-sig") as stream:
        machines = {row["id"] for row in csv.DictReader(stream)}
    refits = set(re.findall(r'return TEXT\("([^"]+)"\)', (source / "WorksRefits.inl").read_text()))
    motion = set(re.findall(r'^{TEXT\("[^"]+"\), TEXT\("([^"]+)"\)',
                            (source / "WorksMotion.inl").read_text(), re.M))
    roots = {name for name in plan if name.startswith(("I_P_V3_", "SM_P_V3_", "SM_Field", "I_Field"))}
    roots.update({f"SM_{name}" for name in machines | refits | motion} & plan.keys())
    roots.update({f"I_{name}" for name in machines | refits} & plan.keys())
    roots.update({"SM_Span", "SM_P_HaulSkip", "SM_GridDrill", "I_GridDrill", "T_DPfinish", "T_DPsurface"} & plan.keys())
    pending = sorted(roots)
    while pending:
        name = pending.pop()
        entry = plan[name]
        if entry["owner"] == "FactoryOutpost":
            raise ValueError(f"Industry artwork cannot import Outpost asset {name}")
        if entry["owner"] in {"FactoryParts", "FactoryIndustry"}:
            continue
        entry["previousOwner"] = entry["owner"]
        entry["owner"] = "FactoryIndustry"
        pending.extend(entry["requires"])
    destination.mkdir()
    shutil.copytree(previous / "Config", destination / "Config")
    project = destination / "FactoryGame.uproject"
    shutil.copyfile(previous / project.name, project)
    for plugin in sorted({entry.get("previousOwner", entry["owner"]) for entry in plan.values()}):
        here = destination / "Mods" / plugin
        here.mkdir(parents=True)
        shutil.copyfile(previous / "Mods" / plugin / f"{plugin}.uplugin", here / f"{plugin}.uplugin")
    for name, entry in plan.items():
        old_plugin = entry.get("previousOwner", entry["owner"])
        relative = Path("Mods") / old_plugin / "Content/Works" / f"{name}.uasset"
        path = destination / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(previous / relative, path)
    (destination / "asset-owners.json").write_text(json.dumps(plan, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print(f"Prepared {sum('previousOwner' in row for row in plan.values())} Industry ownership moves")


if __name__ == "__main__":
    main()
