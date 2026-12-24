"""Move the staged artwork to its shipping mounts and check the resolved package links."""

import json
from pathlib import Path
import unreal as ue

project = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_dir())).resolve()
if not project.name.startswith("SolCampaignArt") or not (project / "asset-owners.json").is_file():
    raise RuntimeError(f"Wrong authoring project: {project}")
plan = json.loads((project / "asset-owners.json").read_text(encoding="utf-8"))
registry = ue.AssetRegistryHelpers.get_asset_registry()
library = ue.EditorAssetLibrary
tools = ue.AssetToolsHelpers.get_asset_tools()
has_prior_owners = any("previousOwner" in row for row in plan.values())
def prior_owner(entry):
    return entry.get("previousOwner", entry["owner"] if has_prior_owners else "FactoryParts")

registry.scan_paths_synchronous(sorted({f"/{prior_owner(row)}/Works" for row in plan.values()}), True)

# Verify dependencies before edits. Relocate materials first so dependent sources are
# resolved and resaved by AssetTools before their own packages move.
pending = {name for name, row in plan.items() if row["owner"] != prior_owner(row)}
complete = set(plan) - pending
while pending:
    wave = sorted(name for name in pending if all(dep in complete for dep in plan[name]["requires"]))
    if not wave:
        raise RuntimeError(f"Cycle or unresolved imports in {sorted(pending)[:12]}")
    for start in range(0, len(wave), 80):
        moves = []
        for name in wave[start:start + 80]:
            entry = plan[name]
            destination = f"/{entry['owner']}/Works"
            if library.does_asset_exist(f"{destination}/{name}"):
                continue
            asset = library.load_asset(f"/{prior_owner(entry)}/Works/{name}")
            if asset is None:
                raise RuntimeError(f"Missing recovered package: {name}")
            moves.append(ue.AssetRenameData(asset, destination, name))
        if moves and not tools.rename_assets(moves):
            raise RuntimeError(f"Unreal refused artwork moves starting at {wave[start]}")
        ue.EditorLoadingAndSavingUtils.save_dirty_packages(False, True)
        del moves
        ue.SystemLibrary.collect_garbage()
    pending.difference_update(wave)
    complete.update(wave)
    ue.log(f"Campaign art moved or accounted for {len(complete)} of {len(plan)} packages")

mounts = sorted({f"/{entry['owner']}/Works" for entry in plan.values()})
registry.scan_paths_synchronous(mounts, True)
opts = ue.AssetRegistryDependencyOptions(include_soft_package_references=True, include_hard_package_references=True)
references = {owner: {} for owner in {entry["owner"] for entry in plan.values()}}
for name, entry in plan.items():
    owner = entry["owner"]
    if owner not in {"Highwater", "FactoryIndustry"}:
        continue
    package = f"/{owner}/Works/{name}"
    expected = {f"/{plan[dep]['owner']}/Works/{dep}" for dep in entry["requires"]}
    actual = {str(dep) for dep in registry.get_dependencies(package, opts) or []}
    if not library.does_asset_exist(package) or {dep for dep in actual if not dep.startswith(("/Engine/", "/Script/"))} != expected:
        raise RuntimeError(f"Recovered package linkage differs for {package}: {sorted(actual)}")
    references[owner][package] = sorted(actual)
for owner, entries in references.items():
    if entries:
        (project / f"{owner}-editor-references.json").write_text(json.dumps(entries, sort_keys=True, indent=2), encoding="utf-8")
ue.log("Highwater recovered artwork authored and validated")
