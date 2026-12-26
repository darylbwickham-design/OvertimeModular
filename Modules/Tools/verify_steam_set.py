"""Check the exact six Steam packages and their family dependencies together."""

import argparse
import csv
import json
from pathlib import Path
import re
import shutil
import subprocess
import zipfile

from steam_build import GAME_BUILD, MODULAR, OUTPUT, SML_VERSION, json_file, load_json, sha256


def version_tuple(version):
    core = version.removesuffix("-dev")
    if not re.fullmatch(r"\d+\.\d+\.\d+", core):
        raise ValueError(f"Unsupported version in verification: {version}")
    return tuple(map(int, core.split(".")))


def compatible(range_text, version):
    if not range_text or not range_text.startswith("^"):
        raise ValueError(f"Expected an explicit caret version range, got {range_text}")
    low = version_tuple(range_text[1:])
    major, minor, patch = low
    high = (major + 1, 0, 0) if major else (0, minor + 1, 0) if minor else (0, 0, patch + 1)
    return low <= version_tuple(version) < high


def verify(archives):
    graph = load_json(MODULAR / "Sol-Handoff/dependencies.json")
    receipts = {}
    sources = {}
    asset_paths = {}
    descriptor_by_plugin = {}
    for path in archives:
        receipt = load_json(path.parent / "verification.json")
        owner = receipt["plugin"]
        if owner not in graph or owner in receipts:
            raise ValueError(f"Unexpected or repeated plugin: {owner}")
        if (receipt["archive"] != path.name or receipt["sha256"] != sha256(path)
                or receipt["gameBuild"] != GAME_BUILD or receipt["sml"] != SML_VERSION):
            raise ValueError(f"Incorrect archive or build receipt: {path}")
        cook_log = (path.parent / "cook-editor.log").read_text(encoding="utf-8", errors="replace")
        if ("Success - 0 error(s)" not in cook_log or
                re.search(r"Failed to compile Material|CDO Constructor .*Failed to find", cook_log, re.IGNORECASE)):
            raise ValueError(f"The cook recorded a failed shader or missing constructor asset for {owner}")
        receipts[owner] = receipt
        sources[owner] = path
        with zipfile.ZipFile(path) as archive:
            descriptor_by_plugin[owner] = json.loads(archive.read(f"{owner}/{owner}.uplugin"))
        with (path.parent / "container-list.csv").open(newline="", encoding="utf-8-sig") as stream:
            prefix = f"../../../FactoryGame/Mods/{owner}/Content/"
            for entry in csv.DictReader(stream, skipinitialspace=True):
                if entry["ChunkType"] != "ExportBundleData":
                    continue
                name = entry["Filename"]
                if not name.startswith(prefix):
                    raise ValueError(f"Unexpected package mount in {owner}: {name}")
                package = f"/{owner}/" + name[len(prefix):].removesuffix(".uasset")
                if package.casefold() in asset_paths:
                    raise ValueError(f"Repeated cooked package: {package}")
                asset_paths[package.casefold()] = owner
    if set(receipts) != set(graph):
        raise ValueError(f"Missing family packages: {set(graph) - set(receipts)}")
    exports = {}
    checked_links = 0
    for owner, path in sources.items():
        descriptor = descriptor_by_plugin[owner]
        if (descriptor["VersionName"] != receipts[owner]["version"]
                or descriptor["SemVersion"] != descriptor["VersionName"].removesuffix("-dev")):
            raise ValueError(f"Coinstallation version differs from the packaged build of {owner}")
        dependencies = {item["Name"]: item.get("SemVersion") for item in descriptor["Plugins"]
                        if item.get("Enabled", True) and item["Name"] in graph}
        if set(dependencies) != set(graph[owner]):
            raise ValueError(f"Manifest graph mismatch for {owner}")
        for dependency, range_text in dependencies.items():
            if not compatible(range_text, descriptor_by_plugin[dependency]["SemVersion"]):
                raise ValueError(f"Incompatible {owner} requirement for {dependency}: {range_text}")
        exports[owner] = sum(plugin == owner for plugin in asset_paths.values())
        references = path.parent / "editor-references.json"
        for package, used in load_json(references).items():
            if asset_paths.get(package.casefold()) != owner:
                raise ValueError(f"Editor package missing from the cooked owner: {package}")
            for dependency in used:
                mount = dependency.split("/")[1]
                if mount in graph:
                    if mount not in {owner, *dependencies} or dependency.casefold() not in asset_paths:
                        raise ValueError(f"Undeclared or unresolved family import: {package} -> {dependency}")
                    checked_links += 1
    artwork = load_json(sources["Highwater"].parent / "asset-owners.json")
    claimed = {name.casefold(): entry["owner"] for name, entry in artwork.items()}
    actual = {}
    for package, owner in asset_paths.items():
        path = package.split("/")
        if len(path) != 4 or path[2] != "works" or path[3] not in claimed:
            continue
        name = path[3]
        if claimed[name] != owner or name in actual:
            raise ValueError(f"Cooked asset does not match its declared owner: {package} belongs to {claimed[name]}")
        actual[name] = owner
    if actual != claimed:
        raise ValueError(f"Declared assets missing from the cooked set: {sorted(claimed.keys() - actual.keys())[:20]}")
    return receipts, sources, exports, checked_links, len(actual)


def imports(receipts, sources, report):
    vs = Path("C:/Program Files/Microsoft Visual Studio/2022")
    candidates = sorted(vs.glob("*/VC/Tools/MSVC/*/bin/Hostx64/x64/dumpbin.exe"))
    if not candidates:
        raise FileNotFoundError("The Visual Studio x64 dumpbin tool is required")
    plugin_names = {name.casefold(): name for name in receipts}
    result = {}
    for plugin, path in sources.items():
        module, = (name for name in receipts[plugin]["payload"] if name.endswith(".dll"))
        dll = report / Path(module).name
        with zipfile.ZipFile(path) as archive, archive.open(module) as stream, dll.open("xb") as destination:
            shutil.copyfileobj(stream, destination)
        output = subprocess.check_output([str(candidates[-1]), "/NOLOGO", "/DEPENDENTS", str(dll)], text=True)
        (report / f"{plugin}-imports.txt").write_text(output, encoding="utf-8")
        names = set(re.findall(r"^[ \t]+FactoryGameSteam-(\w+)-Win64-Shipping\.dll[ \t]*$",
                               output, re.IGNORECASE | re.MULTILINE))
        family = {plugin_names[name.casefold()] for name in names if name.casefold() in plugin_names}
        if not family.issubset(receipts[plugin]["dependencies"]):
            raise ValueError(f"Undeclared direct native imports from {plugin}: {family}")
        result[plugin] = sorted(family)
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archives", nargs=6, type=Path)
    parser.add_argument("--report", type=Path, required=True)
    args = parser.parse_args()
    args.report.mkdir(parents=True, exist_ok=False)
    receipts, sources, exports, links, artwork = verify(args.archives)
    native = imports(receipts, sources, args.report)
    json_file(args.report / "steam-set.json", {
        "gameBuild": GAME_BUILD, "sml": SML_VERSION,
        "packages": [
            {"plugin": name, "version": receipt["version"], "bytes": receipt["bytes"],
             "sha256": receipt["sha256"], "archive": str(sources[name].resolve()),
             "exports": exports[name], "directFamilyImports": native[name]}
            for name, receipt in receipts.items()
        ],
        "editorFamilyLinksResolvedAgainstCookedInventory": links,
        "artworkPackagesMatchedToOwner": artwork,
        "playerVerification": "pending",
    })
