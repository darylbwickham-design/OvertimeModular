"""Copy a feature's selected editor assets to its private import workspace."""

import argparse
import csv
import json
import shutil

from steam_build import MODULAR, SDK, json_file, sha256

READY = MODULAR / "Recovered-821/Ready"
LIBRARY = SDK / "Mods/FactoryParts/Content/Works"


def stage(plugin, roots):
    with (READY / "catalogue.csv").open(newline="", encoding="utf-8-sig") as stream:
        rows = {row["name"]: row for row in csv.DictReader(stream)}
    owner = SDK / "Mods" / plugin
    instructions = owner / "Developer/art-import.json"
    if instructions.exists() or not (owner / f"{plugin}.uplugin").is_file():
        raise ValueError(f"Expected a new staged plugin: {owner}")
    selected = {}
    pending = list(roots)
    while pending:
        name = pending.pop()
        if name in selected:
            continue
        record = rows[name]
        dependencies = [dep.rsplit("/", 1)[1] for dep in record["dependencies"].split(" | ") if dep]
        source = READY / "Mods/FactoryParts/Content/Works" / f"{name}.uasset"
        if sha256(source) != record["sha256"]:
            raise ValueError(f"Unexpected hash for source asset: {source}")
        target = LIBRARY / source.name
        shared = target.is_file()
        if shared and sha256(target) != record["sha256"]:
            raise ValueError(f"Part mount already has different art for {name}")
        selected[name] = {"name": name, "shared": shared, "requires": dependencies, "sourceSHA256": record["sha256"]}
        pending.extend(dependencies)
    for entry in selected.values():
        if not entry["shared"]:
            name = entry["name"] + ".uasset"
            shutil.copyfile(READY / "Mods/FactoryParts/Content/Works" / name, LIBRARY / name)
    instructions.parent.mkdir(exist_ok=True)
    json_file(instructions, selected)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("plugin", choices=("FactoryIndustry", "FactoryAnomalies", "Highwater"))
    parser.add_argument("roots", nargs="+")
    args = parser.parse_args()
    stage(args.plugin, args.roots)
