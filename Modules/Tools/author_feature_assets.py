"""Move staged authoring inputs to one plugin and audit its package graph."""

import json
from pathlib import Path
import unreal as ue

library = ue.EditorAssetLibrary
registry = ue.AssetRegistryHelpers.get_asset_registry()
tools = ue.AssetToolsHelpers.get_asset_tools()
project = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_dir())).resolve()
plugin = (project / "Saved/FactoryArtOwner.txt").read_text(encoding="utf-8").strip()
if plugin not in {"FactoryIndustry", "FactoryAnomalies", "Highwater"}:
    raise ValueError(f"Unexpected artwork owner: {plugin}")
owner = project / "Mods" / plugin
records = json.loads((owner / "Developer/art-import.json").read_text(encoding="utf-8"))

registry.scan_paths_synchronous(["/FactoryParts/Works", f"/{plugin}"], True)
moves = []
for name, entry in records.items():
    if entry["shared"] or library.does_asset_exist(f"/{plugin}/Works/{name}"):
        continue
    asset = library.load_asset(f"/FactoryParts/Works/{name}")
    if asset is None:
        raise RuntimeError(f"Cannot read the recovered source: {name}")
    moves.append(ue.AssetRenameData(asset, f"/{plugin}/Works", name))
if moves and not tools.rename_assets(moves):
    raise RuntimeError(f"Could not move recovered art to {plugin}")
ue.EditorLoadingAndSavingUtils.save_dirty_packages(False, True)
for name, entry in records.items():
    if entry["shared"]:
        continue
    redirect = project / f"Mods/FactoryParts/Content/Works/{name}.uasset"
    if redirect.exists():
        data = library.find_asset_data(f"/FactoryParts/Works/{name}")
        if str(data.asset_class_path.asset_name) != "ObjectRedirector":
            raise RuntimeError(f"Unmoved temporary package: {name}")
        redirect.unlink()

registry.scan_paths_synchronous([f"/{plugin}/Works"], True)
options = ue.AssetRegistryDependencyOptions(include_soft_package_references=True,
                                            include_hard_package_references=True)
references = {}
for name, entry in records.items():
    if entry["shared"]:
        continue
    package = f"/{plugin}/Works/{name}"
    required = {f"/{'FactoryParts' if records[key]['shared'] else plugin}/Works/{key}"
                for key in entry["requires"]}
    dependencies = {str(dep) for dep in registry.get_dependencies(package, options) or []}
    unmanaged = {dep for dep in dependencies if not dep.startswith(("/Script/", "/Game/", "/Engine/"))}
    if unmanaged != required or any(not library.does_asset_exist(dep) for dep in required):
        raise RuntimeError(f"Mismatched package links for {package}: {unmanaged} vs {required}")
    references[package] = sorted(dependencies)
(owner / "Developer/editor-references.json").write_text(json.dumps(references, indent=2), encoding="utf-8")
ue.log(f"{plugin} recovered artwork authored")
