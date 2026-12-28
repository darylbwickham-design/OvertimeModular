"""Compile, cook and package a private FactoryGameSteam plugin revision."""

import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import zipfile

MODULAR = Path(__file__).resolve().parents[2]
SDK = MODULAR / ".stage/sdk"
ENGINE = Path("D:/UECSS87/Engine")
PROJECT = SDK / "FactoryGame.uproject"
BIN = ENGINE / "Binaries/Win64"
PLATFORM = "Win64"
CONFIG = "Shipping"
TARGET = "FactoryGameSteam"
GAME_BUILD = "588266"
SML_VERSION = "3.12.1"
OUTPUT = MODULAR / "output/Sol-Steam"
SHADERS = {"PCD3D_SM5", "PCD3D_SM6", "VULKAN_SM5", "VULKAN_SM6"}
DEVELOPER_MODULES = {"OutpostExample", "FactoryExampleIndustry", "FactoryExampleDiscovery", "FactoryExampleSound"}
EDITOR_FLAGS = ["-Unattended", "-NullRHI", "-NoSplash", "-NoSound", "-NoCrashDialog", "-NoLiveCoding",
                "-NoAnalytics", "-stdout", "-NoP4", "-NoZenAutoLaunch", "-ddc=InstalledNoZenLocalFallback"]


def editor_flags(module):
    if module != "Highwater":
        return EDITOR_FLAGS
    return [flag for flag in EDITOR_FLAGS if flag != "-NoSound"] + ["-AllowCommandletAudio"]


def cook_plugins(module):
    graph = load_json(MODULAR / "Sol-Handoff/dependencies.json")
    enabled = {module}
    pending = list(graph[module])
    while pending:
        dependency = pending.pop()
        if dependency not in enabled:
            enabled.add(dependency)
            pending.extend(graph[dependency])
    disabled = sorted((set(graph) | DEVELOPER_MODULES) - enabled)
    return "-DisablePlugins=" + ",".join(disabled)


def load_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def json_file(path, payload):
    path.write_text(json.dumps(payload, indent=2, sort_keys=True) + "\n", encoding="utf-8")


def digest_stream(stream):
    digest = hashlib.sha256()
    for block in iter(lambda: stream.read(1024 * 1024), b""):
        digest.update(block)
    return digest.hexdigest()


def sha256(path):
    with path.open("rb") as stream:
        return digest_stream(stream)


def source_hashes(owner):
    return {
        path.relative_to(owner).as_posix(): sha256(path)
        for path in sorted((owner / "Source").rglob("*")) if path.is_file()
    }


def run(command, log, cwd=SDK):
    print(f"{Path(command[0]).name}: {log}", flush=True)
    with log.open("wb") as stream:
        subprocess.run([str(arg) for arg in command], cwd=cwd, stdout=stream,
                       stderr=subprocess.STDOUT, check=True)


def build(owner, stage, editor=False):
    dotnet, = ENGINE.glob("Binaries/ThirdParty/DotNet/*/win-x64/dotnet.exe")
    tool = ENGINE / "Binaries/DotNET/UnrealBuildTool/UnrealBuildTool.dll"
    target = "FactoryEditor" if editor else TARGET
    config = "Development" if editor else CONFIG
    module = owner.name
    sources = source_hashes(owner)
    optional = [f"-EnablePlugin={module}"] if module in DEVELOPER_MODULES else []
    # Regenerate reflection metadata for both targets when plugin headers change.
    run([dotnet, tool, target, PLATFORM, config, f"-Project={PROJECT}", f"-Module={module}",
         *optional, "-NoHotReload", "-NoUBTMakefiles", "-ForceHeaderGeneration", "-DisableAdaptiveUnity", "-NoUBA", "-MaxParallelActions=4",
         f"-Log={stage / (target + '-ubt.log')}"], stage / (target + ".log"), ENGINE / "Source")
    if editor:
        manifest = load_json(SDK / "Binaries/Win64/UnrealEditor.modules")
        binaries = owner / "Binaries/Win64"
        dll = f"UnrealEditor-{module}.dll"
        if not (binaries / dll).is_file():
            raise ValueError(f"Editor module not produced: {dll}")
        json_file(binaries / "UnrealEditor.modules",
                  {"BuildId": manifest["BuildId"], "Modules": {module: dll}})
        return
    if source_hashes(owner) != sources:
        raise ValueError("Staged sources changed during compilation")
    dll = owner / "Binaries/Win64" / f"{TARGET}-{module}-{PLATFORM}-{CONFIG}.dll"
    symbols = dll.with_suffix(".pdb")
    if not symbols.is_file():
        raise ValueError(f"Missing matching crash symbols for {dll}")
    shutil.copyfile(symbols, stage / symbols.name)
    json_file(stage / "build.json", {
        "gameBuild": GAME_BUILD, "sml": SML_VERSION, "target": TARGET, "sources": sources,
        "dll": {"name": dll.name, "sha256": sha256(dll)},
        "symbols": {"name": symbols.name, "sha256": sha256(symbols)},
    })


def author(owner, stage):
    jobs = {
        "FactoryParts": ("author_catalogue.py", "Factory Parts catalogue authored with", ("part-sources.json",)),
        "FactoryOutpost": ("author_recovered.py", "Factory Outpost recovered artwork authored", ()),
        "FactoryAnomalies": ("author_discovery.py", "Factory Anomalies discovery preview authored", ()),
        "FactorySounds": ("author_machine_cues.py", "Factory Sounds machine cues authored", ()),
    }
    if owner.name in jobs:
        filename, success, extra_reports = jobs[owner.name]
        script = MODULAR / "Modules" / owner.name / "Tools" / filename
    else:
        (SDK / "Saved").mkdir(exist_ok=True)
        (SDK / "Saved/FactoryArtOwner.txt").write_text(owner.name, encoding="utf-8")
        success = f"{owner.name} recovered artwork authored"
        extra_reports = ("art-import.json",)
        script = MODULAR / "Modules/Tools/author_feature_assets.py"
    log = stage / "author-editor.log"
    run([BIN / "UnrealEditor-Cmd.exe", PROJECT, "-run=pythonscript", f"-script={script}",
         *editor_flags(owner.name), f"-abslog={log}"], stage / "author.log")
    if not log.exists() or success not in log.read_text(encoding="utf-8", errors="replace"):
        raise ValueError(f"Asset authoring failed. See {log}")
    for report in ("editor-references.json", *extra_reports):
        shutil.copyfile(owner / "Developer" / report, stage / report)


def intake_revision():
    tools = MODULAR / "Modules/FactoryIndustry/Tools"
    return {name: sha256(tools / name) for name in ("grid_layout.cjs", "grid_layout.json",
                                                    "grid_models.cjs", "author_grid.py", "build_grid.py")}


def prepare_industry_intakes(owner, stage):
    if owner.name != "FactoryIndustry":
        return
    tools = MODULAR / "Modules/FactoryIndustry/Tools"
    if source_hashes(owner) != source_hashes(tools.parent):
        raise ValueError("Stage the matching Industry source before cooking")
    if owner.resolve() != SDK.resolve() / "Mods/FactoryIndustry":
        raise ValueError("Expected a private Factory Industry SDK workspace")
    import sys
    sys.path.insert(0, str(tools))
    import build_grid
    receipts = build_grid.apply(build_grid.bodies())
    json_file(stage / "grid-models.json", receipts)
    shutil.copyfile(tools / "grid_layout.json", stage / "grid-layout.json")
    json_file(stage / "input-geometry.json", intake_revision())


def cook(owner, stage):
    module = owner.name
    sandbox = owner / "Saved/Cooked/Windows"
    log = stage / "cook-editor.log"
    if sandbox.exists():
        raise ValueError(f"Use a new cook sandbox or clear the failed private cook: {sandbox}")
    # The pinned provider includes its authored grid. Never regenerate during packaging.
    run([BIN / "UnrealEditor-Cmd.exe", PROJECT, "-run=cook", "-targetplatform=Windows",
         f"-DLCName={module}", "-BasedOnReleaseVersion=SMLNonExistentBasedOnReleaseVersion",
         "-AllowUncookedAssetReferences", "-errorOnEngineContentUse", f"-CookDir={owner / 'Content'}",
         *editor_flags(module), cook_plugins(module), "-NoAssetRegistryCache", f"-abslog={log}"], stage / "cook.log")
    return sandbox


def inspect_cook(owner, stage, sandbox):
    log = (stage / "cook-editor.log").read_text(encoding="utf-8", errors="replace")
    if "Success - 0 error(s)" not in log or re.search(r"Failed to compile Material|CDO Constructor .*Failed to find", log, re.IGNORECASE):
        raise ValueError("The cook did not complete or reported a missing CDO asset or shader compilation failure")
    cooked, = sandbox.glob(f"**/{owner.name}/Content")
    metadata, = (path.parent for path in sandbox.rglob("packagestore.manifest"))
    expected = {path.relative_to(owner / "Content").as_posix() for path in (owner / "Content").rglob("*.uasset")}
    actual = {path.relative_to(cooked).as_posix() for path in cooked.rglob("*.uasset")}
    if expected != actual:
        raise ValueError(f"Cooked package mismatch: missing {expected - actual}, extra {actual - expected}")
    if not actual:
        raise ValueError("Use the uncooked packaging path for content-free plugins")
    materials = {}
    if any(cooked.rglob("M_*.uasset")):
        for package in cooked.rglob("M_*.uasset"):
            formats = set()
            for payload in package.parent.glob(f"{package.stem}.*"):
                data = payload.read_bytes()
                formats.update(shader for shader in SHADERS if shader.encode() in data)
            materials[package.stem] = sorted(formats)
        if any(not SHADERS.issubset(formats) for formats in materials.values()):
            json_file(stage / "shader-format-scan.json", materials)
            raise ValueError("Base material payloads do not report all four expected shader formats")
    json_file(stage / "cook.json", {"packages": sorted(actual), "embeddedMaterialFormats": materials})
    return sandbox, cooked, metadata


def containers(owner, stage, paths):
    module = owner.name
    sandbox, cooked, metadata = paths
    storable_extensions = {".uasset", ".ubulk", ".uptnl"}
    files = sorted(path for path in cooked.rglob("*") if path.suffix in storable_extensions)
    root = f"../../../FactoryGame/Mods/{module}/Content"
    base = f"{module}FactoryGame-Windows"
    response = stage / "io.rsp"
    response.write_text("".join(f'"{path}" "{root}/{path.relative_to(cooked).as_posix()}" -compress\n'
                                for path in files), encoding="utf-8")
    toc = stage / f"{base}.utoc"
    commands = stage / "io.commands"
    commands.write_text(f'-Output="{toc}" -ContainerName={base} -ResponseFile="{response}"\n',
                        encoding="utf-8")
    compression = ["-compressionformats=Oodle", "-compressmethod=Kraken", "-compresslevel=4"]
    run([BIN / "UnrealPak.exe", PROJECT, f"-CreateDLCContainer={owner / (module + '.uplugin')}",
         f"-PackageStoreManifest={metadata / 'packagestore.manifest'}", f"-CookedDirectory={sandbox}",
         f"-ScriptObjects={metadata / 'scriptobjects.bin'}", f"-Commands={commands}", *compression,
         "-WriteBackMetadataToAssetRegistry=Disabled"], stage / "iostore.log")
    # The companion pak mounts the plugin with the same stem as its IoStore container.
    loose = stage / "pak.rsp"
    loose.write_text("".join(f'"{p}" "{root}/{p.relative_to(owner / "Content").as_posix()}"\n'
                             for p in sorted((owner / "Content").rglob("*.bin"))), encoding="utf-8")
    pak = stage / f"{base}.pak"
    run([BIN / "UnrealPak.exe", pak, f"-create={loose}", "-compress", *compression], stage / "pak.log")
    outputs = [pak, toc, toc.with_suffix(".ucas")]
    if any(path.stat().st_size <= 0 for path in outputs):
        raise ValueError("Container set is incomplete")
    inventory = stage / "container-list.csv"
    run([BIN / "UnrealPak.exe", PROJECT, f"-ListContainer={toc}", f"-CSV={inventory}"],
        stage / "container-list.log")
    with inventory.open(encoding="utf-8-sig", newline="") as stream:
        rows = list(csv.DictReader(stream, skipinitialspace=True))
    exported = [row["Filename"] for row in rows if row["ChunkType"] == "ExportBundleData"]
    expected = {f"{root}/{name}" for name in load_json(stage / "cook.json")["packages"]}
    if len(exported) != len(expected) or set(exported) != expected:
        raise ValueError(f"IoStore exports differ from cook allowlist: {set(exported) ^ expected}")
    return outputs


def package(owner, stage, cooked_paths):
    module = owner.name
    descriptor = owner / f"{module}.uplugin"
    version = load_json(descriptor)["VersionName"]
    expected_dependencies = load_json(MODULAR / "Sol-Handoff/dependencies.json")[module]
    desc = load_json(descriptor)
    if desc["SemVersion"] != version.removesuffix("-dev"):
        raise ValueError(f"The descriptor display and coinstallation versions disagree: {module}")
    family = load_json(MODULAR / "Sol-Handoff/dependencies.json")
    dependencies = {item["Name"]: item.get("SemVersion") for item in desc["Plugins"]}
    if set(dependencies).intersection(family) != set(expected_dependencies):
        raise ValueError(f"Unexpected plugin dependencies: {module}")
    if dependencies.get("SML") != "^" + SML_VERSION or desc["GameVersion"] != f">={GAME_BUILD} <588267":
        raise ValueError("Wrong game build or SML compatibility range")
    built = load_json(stage / "build.json")
    dll = owner / "Binaries/Win64" / built["dll"]["name"]
    source = MODULAR / "Modules/Overtime" if module == "Highwater" else MODULAR / ".stage/inputs" / module
    if (built["sources"] != source_hashes(owner) or built["sources"] != source_hashes(source)
            or built["dll"]["sha256"] != sha256(dll)
            or (source / descriptor.name).read_bytes() != descriptor.read_bytes()):
        raise ValueError("Staged DLL does not match the compiled source revision")
    payload = {descriptor.name: descriptor, f"Binaries/Win64/{dll.name}": dll}
    payload.update({f"Content/Paks/Windows/{item.name}": item for item in cooked_paths})
    resources = owner / "Resources"
    if resources.exists():
        for path in sorted(resources.rglob("*")):
            if path.is_file() and path.suffix.lower() in {".png", ".wav"}:
                payload[path.relative_to(owner).as_posix()] = path
    manifest_name = f"Binaries/Win64/{TARGET}-{PLATFORM}-{CONFIG}.modules"
    manifest = json.dumps({"BuildId": GAME_BUILD, "Modules": {module: dll.name}}, indent=2).encode()
    archive = stage / f"{module}-{version}-Steam.zip"
    if archive.exists():
        raise FileExistsError(archive)
    partial = archive.with_suffix(".partial")
    hashes = {f"{module}/{relative}": sha256(path) for relative, path in payload.items()}
    hashes[f"{module}/{manifest_name}"] = hashlib.sha256(manifest).hexdigest()
    with zipfile.ZipFile(partial, "x", zipfile.ZIP_DEFLATED, compresslevel=3) as bundle:
        for relative, path in payload.items():
            bundle.write(path, f"{module}/{relative}")
        bundle.writestr(f"{module}/{manifest_name}", manifest)
    with zipfile.ZipFile(partial) as bundle:
        if len(bundle.infolist()) != len(hashes) or set(bundle.namelist()) != set(hashes):
            raise ValueError("Archive differs from the owner allowlist")
        for name, expected in hashes.items():
            # Reading to EOF also checks the ZIP member's CRC.
            with bundle.open(name) as stream:
                if digest_stream(stream) != expected:
                    raise ValueError(f"Archive fingerprint mismatch: {name}")
    partial.rename(archive)
    json_file(stage / "verification.json", {
        "plugin": module, "version": version, "archive": archive.name, "bytes": archive.stat().st_size,
        "sha256": sha256(archive), "payload": hashes, "gameBuild": GAME_BUILD, "sml": SML_VERSION,
        "dependencies": dependencies,
    })
    print(archive, flush=True)


def reuse_verified_cook(owner, stage, prior):
    prior = prior.resolve(strict=True)
    if prior.parent != OUTPUT.resolve() or stage.resolve() == prior:
        raise ValueError("Select a different, previously packaged private build directory")
    if owner.name == "FactoryIndustry":
        evidence = prior / "input-geometry.json"
        if not evidence.is_file() or load_json(evidence) != intake_revision():
            raise ValueError("The prior cook does not include the current intake geometry")
        shutil.copyfile(evidence, stage / evidence.name)
    receipt = load_json(prior / "verification.json")
    previous = load_json(prior / "build.json")
    current = load_json(stage / "build.json")
    module = owner.name
    if (receipt["plugin"] != module or receipt["gameBuild"] != GAME_BUILD or receipt["sml"] != SML_VERSION
            or current["sources"] != previous["sources"] or current["dll"] != previous["dll"]):
        raise ValueError("A prior cook can be reused only for an identical build with a manifest correction")
    archive = prior / receipt["archive"]
    if sha256(archive) != receipt["sha256"]:
        raise ValueError(f"Incorrect archive fingerprint for the reusable cook: {archive}")

    def without_versions(descriptor):
        for key in ("Version", "VersionName", "SemVersion"):
            descriptor.pop(key)
        for dependency in descriptor["Plugins"]:
            if dependency["Name"] in load_json(MODULAR / "Sol-Handoff/dependencies.json"):
                dependency.pop("SemVersion", None)
        return descriptor

    with zipfile.ZipFile(archive) as bundle:
        before = json.loads(bundle.read(f"{module}/{module}.uplugin"))
    if without_versions(before) != without_versions(load_json(owner / f"{module}.uplugin")):
        raise ValueError("The new descriptor changes content or loading behavior outside version fields")
    cooked = sorted(prior.glob(f"{module}FactoryGame-Windows.*"))
    if {path.suffix for path in cooked} != {".pak", ".utoc", ".ucas"}:
        raise ValueError(f"The reusable container set is incomplete: {prior}")
    for path in cooked:
        member = f"{module}/Content/Paks/Windows/{path.name}"
        if sha256(path) != receipt["payload"].get(member):
            raise ValueError(f"Container differs from the verified archived payload: {path}")
    for name in ("cook-editor.log", "cook.json", "container-list.csv", "editor-references.json",
                 "asset-owners.json", "part-sources.json"):
        if (prior / name).is_file():
            shutil.copyfile(prior / name, stage / name)
    json_file(stage / "cook-reuse.json", {
        "sourceVersion": receipt["version"], "sourceArchive": archive.name, "sourceArchiveSHA256": receipt["sha256"],
        "shippingDLLSHA256": current["dll"]["sha256"], "reason": "Plugin version metadata only",
    })
    return cooked


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("module", choices=[*load_json(MODULAR / "Sol-Handoff/dependencies.json"), *sorted(DEVELOPER_MODULES)])
    parser.add_argument("action", choices=("editor", "author", "steam", "cook", "containers", "package"))
    parser.add_argument("--reuse-verified-cook", type=Path)
    args = parser.parse_args()
    if args.reuse_verified_cook and args.action != "package":
        parser.error("--reuse-verified-cook applies only to packaging")
    if args.module in DEVELOPER_MODULES and args.action not in {"steam", "editor"}:
        parser.error("Developer examples are compilation targets only")
    owner = SDK / "Mods" / args.module
    version = load_json(owner / f"{args.module}.uplugin")["VersionName"]
    if not re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+(?:-[A-Za-z0-9.-]+)?", version):
        raise ValueError(f"Invalid build version: {version}")
    stage = OUTPUT / f"{args.module}-{version}"
    stage.mkdir(parents=True, exist_ok=True)
    if (stage / "verification.json").exists():
        raise FileExistsError(f"Already delivered: {stage}")
    if args.action in {"editor", "steam"}:
        build(owner, stage, editor=args.action == "editor")
    elif args.action == "author":
        author(owner, stage)
    elif args.action == "cook":
        containers(owner, stage, inspect_cook(owner, stage, cook(owner, stage)))
    elif args.action == "containers":
        containers(owner, stage, inspect_cook(owner, stage, owner / "Saved/Cooked/Windows"))
    else:
        cooked_paths = (reuse_verified_cook(owner, stage, args.reuse_verified_cook) if args.reuse_verified_cook else
                        sorted(path for path in stage.glob(f"{args.module}FactoryGame-Windows.*")
                               if path.suffix in {".pak", ".utoc", ".ucas"}))
        has_assets = any((owner / "Content").rglob("*.uasset"))
        if has_assets and {path.suffix for path in cooked_paths} != {".pak", ".utoc", ".ucas"}:
            raise ValueError("Complete the current revision's cook before packaging")
        package(owner, stage, cooked_paths)


if __name__ == "__main__":
    main()
