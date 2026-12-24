"""Bundle a compiled developer example and public headers from a selected Steam set."""

import argparse
import json
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile

from steam_build import GAME_BUILD, MODULAR, OUTPUT, SDK, load_json, sha256, source_hashes


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--report", type=Path, required=True)
    args = parser.parse_args()
    example = MODULAR / "Modules/OutpostExample"
    version = load_json(example / "OutpostExample.uplugin")["VersionName"]
    stage = OUTPUT / f"OutpostExample-{version}"
    optional = sorted(root for root in (example / "Optional").iterdir() if root.is_dir())
    builds = {}
    sources = [example, *optional]
    for root in sources:
        module_version = load_json(root / (root.name + ".uplugin"))["VersionName"]
        receipt = load_json(OUTPUT / f"{root.name}-{module_version}" / "build.json")
        if receipt["sources"] != source_hashes(root):
            raise ValueError(f"{root.name} sources differ from the compiled revision")
        builds[root.name] = receipt

    report = load_json(args.report)
    if not report.get("artworkPackagesMatchedToOwner"):
        raise ValueError("Use the release report that verifies recovered artwork ownership")
    releases = {row["plugin"]: row for row in report["packages"]}
    archive = stage / f"FactoryMods-DeveloperExample-{version}.zip"
    with ZipFile(archive, "x", ZIP_DEFLATED, compresslevel=4) as bundle:
        for file in sorted(example.rglob("*")):
            if file.is_file() and file.relative_to(example).parts[0] not in {"Evidence", "Tools"}:
                bundle.write(file, f"OutpostExample/{file.relative_to(example).as_posix()}")
        for root in sources:
            build = builds[root.name]
            payload = SDK / "Mods" / root.name / "Binaries/Win64" / build["dll"]["name"]
            version_name = load_json(root / f"{root.name}.uplugin")["VersionName"]
            symbols = OUTPUT / f"{root.name}-{version_name}" / build["symbols"]["name"]
            if sha256(payload) != build["dll"]["sha256"] or sha256(symbols) != build["symbols"]["sha256"]:
                raise ValueError(f"Developer example build artifacts differ from the compiled revision: {root.name}")
            deployed = f"Compiled/{root.name}"
            bundle.write(root / f"{root.name}.uplugin", f"{deployed}/{root.name}.uplugin")
            bundle.write(payload, f"{deployed}/Binaries/Win64/{payload.name}")
            descriptor = {"BuildId": GAME_BUILD, "Modules": {root.name: payload.name}}
            bundle.writestr(f"{deployed}/Binaries/Win64/FactoryGameSteam-Win64-Shipping.modules",
                            json.dumps(descriptor, indent=2) + "\n")
            bundle.write(symbols, f"Symbols/{root.name}/{symbols.name}")
        for module, row in sorted(releases.items()):
            if module == "Highwater":
                continue
            root = MODULAR / "Modules" / module
            package = Path(row["archive"])
            compiled = load_json(package.parent / "build.json")
            if sha256(package) != row["sha256"] or compiled["sources"] != source_hashes(root):
                raise ValueError(f"The current headers do not match {module} {row['version']}")
            for header in sorted((root / "Source" / module / "Public").rglob("*.h")):
                bundle.write(header, f"Headers/{module}/{header.name}")
        for name in ("dependencies.json", "legacy-ids.json"):
            bundle.write(MODULAR / "Sol-Handoff" / name, f"Reference/{name}")
        bundle.write(args.report, "Reference/steam-set.json")
        bundle.write(MODULAR / "Modules/FactoryParts/README.md", "Reference/FactoryParts.md")
        bundle.write(MODULAR / "Modules/FactoryParts/Developer/settings-profile.schema.json", "Reference/settings-profile.schema.json")
        bundle.write(Path(releases["FactoryParts"]["archive"]).parent / "part-sources.json", "Reference/part-sources.json")
        bundle.write(Path(releases["Highwater"]["archive"]).parent / "asset-owners.json", "Reference/asset-owners.json")
        bundle.writestr("Reference/example-builds.json", json.dumps(builds, indent=2) + "\n")
    with ZipFile(archive) as bundle:
        if bundle.testzip():
            raise ValueError(f"Invalid developer archive: {archive}")
    print(archive)


if __name__ == "__main__":
    main()
