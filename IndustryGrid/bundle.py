"""Assemble the six Steam campaign mods from verified packages. Never read a game profile."""
import argparse
from contextlib import ExitStack
import hashlib
import json
from pathlib import Path
import sys
import tempfile
import zipfile

sys.dont_write_bytecode = True
from prepare import ROOT, CAMPAIGN, CAMPAIGN_VERSION, INDUSTRY, VERSIONS, digest, read, record

STEAM = ROOT.parent / "output/Sol-Steam"
BASE = STEAM / "FactoryOutpost-0.11.4-dev-Highwater-8.7.11-dev/Overtime-Modular-8.7.11-dev-Steam.verification.json"
BASE_HASH = "cffe3e4041d3b43620a1afe7dea7e643a49240aefdfefa2c804af98e1c8d6af3"
OUTPUT = ROOT / "bundles"


def require(ok, message):
    if not ok:
        raise ValueError(message)


def select_inputs(stack, versions):
    # The original inventory fixes every permitted path, including the voice assets.
    require(digest(BASE) == BASE_HASH, "The baseline inventory changed")
    base = read(BASE)
    report = {key: base[key] for key in ("gameBuild", "sml", "modules", "dependencies", "payload")}
    report["inputs"] = {}
    members = {}
    for plugin in (None, CAMPAIGN, INDUSTRY):
        if plugin:
            version = versions[plugin]
            folder = STEAM / f"{plugin}-{version}"
            release = read(folder / "verification.json")
            path = folder / f"{folder.name}-Steam.zip"
            require((release["plugin"], release["version"]) == (plugin, version), f"Wrong build for {plugin}")
            required = {name for name in members if name.startswith(plugin + "/")}
            require(required == release["payload"].keys(), f"Changed package layout for {plugin}")
            built = read(folder / "build.json")["dll"]
            require(release["payload"][f"{plugin}/Binaries/Win64/{built['name']}"] == built["sha256"],
                    f"Wrong DLL for {plugin}")
            report["modules"][plugin] = version
            report["dependencies"][plugin] = release["dependencies"]
            report["payload"].update(release["payload"])
        else:
            release = base
            path = BASE.parent / base["archive"]
        require(release["gameBuild"] == "588266" and release["sml"] == "3.12.1", "Wrong game or SML version")
        require(path.name == release["archive"] and digest(path) == release["sha256"], f"Wrong archive {path}")
        source = stack.enter_context(zipfile.ZipFile(path))
        require(sorted(source.namelist()) == sorted(release["payload"]), f"Unexpected entries in {path}")
        report["inputs"][path.name] = release["sha256"]
        members.update(dict.fromkeys(source.namelist(), source))
    require(len(members) == 123 and len(report["modules"]) == 6, "Incomplete campaign")
    return report, members


def check_descriptors(report, members):
    for plugin, version in report["modules"].items():
        name = f"{plugin}/{plugin}.uplugin"
        descriptor = json.loads(members[name].read(name))
        require(descriptor["VersionName"] == version and descriptor["SemVersion"] == version.removesuffix("-dev")
                and descriptor["GameVersion"] == ">=588266 <588267", f"Unexpected descriptor for {plugin}")
        dependencies = {item["Name"]: item.get("SemVersion") for item in descriptor["Plugins"] if item["Enabled"]}
        require(dependencies == report["dependencies"][plugin], f"Dependency mismatch for {plugin}")
        for dep, minimum in dependencies.items():
            if not minimum:
                continue
            installed = report["sml"] if dep == "SML" else report["modules"][dep].removesuffix("-dev")
            # These six plugins use caret ranges with a nonzero major or minor version.
            wanted = tuple(map(int, minimum.removeprefix("^").split(".")))
            actual = tuple(map(int, installed.split(".")))
            prefix = 1 if wanted[0] else 2
            require(minimum.startswith("^") and actual >= wanted and actual[:prefix] == wanted[:prefix],
                    f"{plugin} needs {dep} {minimum}, got {installed}")
        manifest = f"{plugin}/Binaries/Win64/FactoryGameSteam-Win64-Shipping.modules"
        dll = f"FactoryGameSteam-{plugin}-Win64-Shipping.dll"
        require(json.loads(members[manifest].read(manifest)) ==
                {"BuildId": report["gameBuild"], "Modules": {plugin: dll}}, f"Wrong DLL manifest for {plugin}")


def stream_payload(report, members, target=None):
    check_descriptors(report, members)
    for name, expected in sorted(report["payload"].items()):
        with ExitStack() as stack:
            source = stack.enter_context(members[name].open(name))
            destination = stack.enter_context(target.open(name, "w")) if target else None
            sha = hashlib.sha256()
            for block in iter(lambda: source.read(1024 * 1024), b""):
                sha.update(block)
                if destination:
                    destination.write(block)
            require(sha.hexdigest() == expected, f"Member checksum failed for {name}")


def instructions(report, phase):
    coverage = "Tier 0 and 1" if phase == "early" else "All tiers"
    rows = "\n".join(f"| {mod} | {version} |" for mod, version in sorted(report["modules"].items()))
    return f"""# Overtime Modular · {coverage} · Steam playtest

This private Windows package contains six mods for Steam game build {report['gameBuild']}.
Use Satisfactory Mod Loader {report['sml']} separately. The game, loader, Livestream Integration,
debug tools and saves are excluded.

1. Close Satisfactory. Use a separate test installation and a copy of your Overtime save or a new world.
2. Extract the six folders into `FactoryGame/Mods`. Keep one copy of each mod.
3. Add `-FactoryCampaign=Highwater` to the launch options and start Satisfactory.
4. Place new machines on foundations and connect straight belts in both directions.
   The four inputs on the Mechanical Assembler should match the Manufacturer at
   4 m intervals. Allow 24 m of width for the Assembly Line and Industrial Mixer.
5. Conveyor hardware grants the Idler and Junction Box. Commission Rift I and
   complete Mechanical handling for the basic Conveyor Splitter and Merger. Reconnect belts
   or pipes that still end at a previous port location.

| Mod folder | Version |
| --- | --- |
{rows}

**Archive** `{report['archive']}`  
**SHA-256** `{report['sha256']}`
"""


def assemble(phase, dry_run=False):
    versions = {CAMPAIGN: CAMPAIGN_VERSION, INDUSTRY: VERSIONS[phase]}
    stem = f"Overtime-Modular-{CAMPAIGN_VERSION}-Industry-{VERSIONS[phase]}-Steam"
    files = [stem + suffix for suffix in (".zip", ".verification.json", ".md")]
    with ExitStack() as stack:
        report, members = select_inputs(stack, versions)
        if dry_run:
            stream_payload(report, members)
            print(f"Verified {len(members)} input members for {stem}. No files written.")
            return
        OUTPUT.mkdir(exist_ok=True)
        for name in files:
            if (OUTPUT / name).exists():
                raise FileExistsError(OUTPUT / name)
        staging = Path(stack.enter_context(tempfile.TemporaryDirectory(dir=OUTPUT)))
        archive = staging / files[0]
        with zipfile.ZipFile(archive, "x", zipfile.ZIP_DEFLATED, compresslevel=1) as target:
            stream_payload(report, members, target)
        with zipfile.ZipFile(archive) as result:
            require(sorted(result.namelist()) == sorted(members), "Final member list mismatch")
            stream_payload(report, dict.fromkeys(members, result))
        report.update(archive=archive.name, bytes=archive.stat().st_size, sha256=digest(archive))
        record(staging / files[1], report)
        (staging / files[2]).write_text(instructions(report, phase), encoding="utf-8")
        for name in reversed(files):
            (staging / name).rename(OUTPUT / name)
        print(f"Verified {len(members)} files in {OUTPUT / archive.name}\nSHA-256 {report['sha256']}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=VERSIONS)
    parser.add_argument("--dry-run", action="store_true", help="Check every selected input without writing")
    args = parser.parse_args()
    assemble(args.phase, args.dry_run)
