"""Stage campaign artwork from the prepared recovery catalogue, preserving owner mounts."""

import argparse
import csv
import json
from pathlib import Path
import shutil

MODULE = Path(__file__).resolve().parents[1]
MODULAR = MODULE.parents[1]
READY = MODULAR / "Recovered-821/Ready"


def package_names(report):
    record = json.loads(report.read_text(encoding="utf-8"))
    return {Path(name).stem for name in record["packages"] if name.startswith("Works/")}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--report", type=Path, required=True)
    parser.add_argument("--project", type=Path, required=True)
    parser.add_argument("--industry-assets", type=Path)
    args = parser.parse_args()
    target = args.project.resolve()
    if not target.is_relative_to(MODULAR.parent / "tmp") or target.exists():
        raise ValueError("Select a fresh private art project under the workspace tmp directory")
    releases = {row["plugin"]: Path(row["archive"]).parent for row in
                json.loads(args.report.read_text(encoding="utf-8-sig"))["packages"]}
    target.mkdir()
    shutil.copytree(READY / "Config", target / "Config")
    project = json.loads((READY / "FactoryGame.uproject").read_text(encoding="utf-8-sig"))
    plugin_sources = {
        **{plugin: package_names(releases[plugin] / "cook.json")
           for plugin in ("FactoryParts", "FactoryOutpost", "FactoryIndustry")},
        "Highwater": set(),
    }
    if args.industry_assets:
        plugin_sources["FactoryIndustry"].update(json.loads(args.industry_assets.read_text(encoding="utf-8-sig")))
    owners = {}
    for plugin, assets in plugin_sources.items():
        definition = {"FileVersion": 3, "Version": 1, "FriendlyName": plugin, "CanContainContent": True}
        root = target / "Mods" / plugin
        root.mkdir(parents=True)
        (root / f"{plugin}.uplugin").write_text(json.dumps(definition, indent=2), encoding="utf-8")
        if plugin != "FactoryParts":
            project["Plugins"].append({"Name": plugin, "Enabled": True})
        for asset in assets:
            if asset in owners:
                raise ValueError(f"Already released with multiple owners: {asset}")
            owners[asset] = plugin
    (target / "FactoryGame.uproject").write_text(json.dumps(project, indent=2), encoding="utf-8")
    with (READY / "catalogue.csv").open(newline="", encoding="utf-8-sig") as stream:
        rows = {row["name"]: row for row in csv.DictReader(stream)}
    active = {name for name, row in rows.items() if not name.startswith("SM_R10_")
              and row["staging_note"] != "inactive_motion"} | owners.keys()
    active &= rows.keys()
    pending = list(active)
    dependencies = {}
    while pending:
        name = pending.pop()
        if name in dependencies:
            continue
        dependencies[name] = [dep.rsplit("/", 1)[1] for dep in rows[name]["dependencies"].split(" | ") if dep]
        pending.extend(dependencies[name])
    source = READY / "Mods/FactoryParts/Content/Works"
    staged = target / "Mods/FactoryParts/Content/Works"
    staged.mkdir(parents=True)
    plan = {}
    for name, requires in sorted(dependencies.items()):
        filename = name + ".uasset"
        shutil.copyfile(source / filename, staged / filename)
        plan[name] = {"owner": owners.get(name, "Highwater"), "requires": requires,
                      "sourceSHA256": rows[name]["sha256"]}
    (target / "asset-owners.json").write_text(json.dumps(plan, indent=2, sort_keys=True), encoding="utf-8")
    print(f"{len(plan)} selected source packages in {target}")


if __name__ == "__main__":
    main()
