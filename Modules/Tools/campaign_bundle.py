"""Assemble a local Steam test distribution and verify its extracted payload."""
from pathlib import Path
import argparse
import os
import shutil
import subprocess
import zipfile
from campaign_build import build, names, output, patch, parts_patch, pins, root, stage

archive = output / "Overtime-8.7.14-dev-Steam.zip"
receipt = archive.with_suffix(".json")
base = "FactoryGame/Mods/"


def assemble(sml):
    loader = build.load_json(sml / "SML.uplugin")
    manifest = build.load_json(sml / "Binaries/Win64/FactoryGameSteam-Win64-Shipping.modules")
    if loader["SemVersion"] != build.SML_VERSION or manifest["BuildId"] != "SML":
        raise ValueError("Incompatible SML")
    ref = "refs/heads/development-8.7.14"
    commit = subprocess.check_output(["git", "rev-parse", ref], cwd=root, text=True).strip()
    env = dict(os.environ, GIT_INDEX_FILE=str(stage / "distribution.index"))
    subprocess.run(["git", "read-tree", commit], cwd=root, env=env, check=True)
    subprocess.run(["git", "diff", "--exit-code", "--quiet", commit, "--", "Modules/Overtime",
                    "MODULE-REPOS.json", "Modules/Tools/Integration"], cwd=root, env=env, check=True)
    extra = subprocess.check_output(["git", "ls-files", "-o", "--exclude-standard", "--",
                                     "Modules/Overtime/Source","Modules/Overtime/Content",
                                     "Modules/Overtime/Resources"], cwd=root, env=env)
    if extra:
        raise ValueError(extra)
    info = {"branch": ref, "campaign": commit, "providers": pins, "sml": build.SML_VERSION,
            "gameBuild": build.GAME_BUILD, "platform": "Win64 Steam", "startup": "-FactoryCampaign=Highwater",
            "industryPatch": build.sha256(patch), "partsPatch": build.sha256(parts_patch),
            "modules": {}, "payload": {}}
    hashes = info["payload"]
    temp = archive.with_suffix(".partial")
    if archive.exists() or receipt.exists():
        raise FileExistsError(archive)
    with zipfile.ZipFile(temp, "x", zipfile.ZIP_STORED) as dest:
        for plugin in names:
            folder = output / plugin
            verified = build.load_json(folder / "verification.json")
            path = folder / verified["archive"]
            if verified["sha256"] != build.sha256(path):
                raise ValueError(path)
            with zipfile.ZipFile(path) as source:
                for member, digest in verified.pop("payload").items():
                    if not member.startswith(plugin + "/") or ".." in member.split("/"):
                        raise ValueError(member)
                    with source.open(member) as src, dest.open(base + member, "w") as out:
                        shutil.copyfileobj(src, out, 1024*1024)
                    hashes[base + member] = digest
            info["modules"][plugin] = verified
        for f in sorted(sml.rglob("*")):
            if not f.is_file():
                continue
            key = f.relative_to(sml).as_posix()
            if not (key in ("SML.uplugin","Resources/Icon128.png") or
                    key.startswith("Binaries/Win64/FactoryGameSteam-") and f.suffix in (".dll",".modules") or
                    key.startswith("Config/") and f.suffix == ".ini" or
                    key.startswith("Content/Paks/Windows/") and f.suffix in (".pak",".utoc",".ucas")):
                continue
            member = base + "SML/" + key
            hashes[member] = build.sha256(f)
            dest.write(f, member)
    with zipfile.ZipFile(temp) as bundle:
        if sorted(bundle.namelist()) != sorted(hashes):
            raise ValueError("Unexpected or duplicate files in distribution")
        for f, digest in hashes.items():
            with bundle.open(f) as stream:
                if build.digest_stream(stream) != digest:
                    raise ValueError(f)
    temp.rename(archive)
    info.update(sha256=build.sha256(archive), bytes=archive.stat().st_size, filename=archive.name)
    build.json_file(receipt, info)
    archive.with_suffix(".sha256").write_text(info["sha256"] + "  " + archive.name + "\n", encoding="ascii")
    print(archive, info["sha256"])


def deploy():
    game = stage / "game"
    destination = game / base
    if destination.exists() or destination.resolve() != root / ".stage/game/FactoryGame/Mods":
        raise ValueError("Requires a clean isolated game copy")
    info = build.load_json(receipt)
    if build.sha256(archive) != info["sha256"]:
        raise ValueError(archive)
    with zipfile.ZipFile(archive) as bundle:
        for key in bundle.namelist():
            if not (game / key).resolve().is_relative_to(destination):
                raise ValueError(key)
        bundle.extractall(game)
    inventory = {f.relative_to(game).as_posix():build.sha256(f) for f in destination.rglob("*") if f.is_file()}
    if inventory != info["payload"]:
        raise ValueError("Installed file inventory mismatch")
    print("Verified", len(inventory), "files from ZIP in", destination)


if __name__ == "__main__":
    args = argparse.ArgumentParser()
    mode = args.add_mutually_exclusive_group(required=True)
    mode.add_argument("--sml", type=Path, help="Clean SML 3.12.1 package directory")
    mode.add_argument("--deploy", action="store_true")
    opts = args.parse_args()
    deploy() if opts.deploy else assemble(opts.sml)
