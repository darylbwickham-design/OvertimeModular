"""Isolated development staging. Run from the modular repository, never from a live installation."""
import argparse
import json
from pathlib import Path
import shutil
import subprocess
import sys
import zipfile
import steam_build as build

root, sdk = build.MODULAR, build.SDK
stage = sdk.parent
mods = sdk / "Mods"
pins = build.load_json(root / "MODULE-REPOS.json")
names = [pin["name"] for pin in pins] + ["Highwater"]
inputs = stage / "inputs"
patch = Path(__file__).parent / "Integration/Industry-1.1.patch"
output = root / "output" / "Campaign-8.7.14"
rig = "fa4fb468eabf1bacdf69ba072d50e7241382ab8fbaf0316360123deac07a210c"


def prepare():
    for pin in pins:
        name = pin["name"]
        archive = stage / (name + "-input.zip")
        args = ["git", "archive", "--format=zip", "--output", str(archive), "--prefix=" + name + "/",
                pin["sha"], "Source", name + ".uplugin", "Content"]
        if name == "FactoryOutpost":
            args.append("BuildAssets")
        subprocess.run(args, check=True, cwd=root)
        if (inputs / name).exists():
            raise FileExistsError(inputs / name)
        with zipfile.ZipFile(archive) as bundle:
            bundle.extractall(inputs)
        if name == "FactoryIndustry":
            subprocess.run(["git", "apply", "--ignore-space-change", "--directory=.stage/inputs/FactoryIndustry",
                            str(patch)], check=True, cwd=root)
            # Git archive preserves these CRLF blobs. Patch additions use LF.
            for rel in ("Public/IndustryResourceMachines.h", "Private/IndustryMineMachine.cpp"):
                path = inputs / name / "Source/FactoryIndustry" / rel
                path.write_bytes(path.read_bytes().replace(b"\r\n", b"\n").replace(b"\n", b"\r\n"))
        if name == "FactoryOutpost":
            subprocess.run([sys.executable, str(inputs / name / "BuildAssets/restore_lance.py")], check=True)
            if build.sha256(inputs / name / "Content/Lance.bin") != rig:
                raise ValueError("Rift rig hash mismatch")
        if not (mods / name).exists():
            shutil.copytree(inputs / name, mods / name)


def verify():
    for name in names:
        base = root / "Modules/Overtime" if name == "Highwater" else inputs / name
        for area in ["Source", "Content", "Resources", name + ".uplugin"]:
            def inventory(path):
                path = path / area
                files = [path] if path.is_file() else path.rglob("*")
                return {p.relative_to(path.parent).as_posix(): build.sha256(p) for p in files if p.is_file()}
            expected, actual = inventory(base), inventory(mods / name)
            if expected != actual:
                bad = [k for k in set(expected) | set(actual) if expected.get(k) != actual.get(k)]
                raise ValueError((name, area, bad[:10]))
        print(name, "staged inputs verified", flush=True)


def editor_manifests():
    manifest = build.load_json(sdk / "Binaries/Win64/UnrealEditor.modules")
    for name in names:
        binary = mods / name / "Binaries/Win64"
        dll = "UnrealEditor-" + name + ".dll"
        if not (binary / dll).is_file():
            raise FileNotFoundError(binary / dll)
        build.json_file(binary / "UnrealEditor.modules", {"BuildId": manifest["BuildId"], "Modules": {name: dll}})


def capture():
    editor_manifests()
    log = stage / "audit.log"
    build.run([build.BIN / "UnrealEditor-Cmd.exe", build.PROJECT, "-run=pythonscript",
               "-script=" + str(Path(__file__).parent / "campaign_capture.py"),
               "-EnablePlugins=PythonScriptPlugin", "-abslog=" + str(log), *build.EDITOR_FLAGS], stage / "audit-console.log")
    if "Overtime effective campaign route passed" not in log.read_text(encoding="utf-8", errors="replace"):
        raise RuntimeError("Missing route pass marker")


def cook(name):
    folder = output / name
    folder.mkdir(exist_ok=True, parents=True)
    owner = mods / name
    sandbox = build.cook(owner, folder)
    paths = build.inspect_cook(owner, folder, sandbox)
    build.containers(owner, folder, paths)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("command", choices=["prepare", "verify", "capture", "cook", "manifests"])
    parser.add_argument("modules", nargs="*")
    args = parser.parse_args()
    if args.command == "cook":
        editor_manifests()
        for module in args.modules or names:
            if module not in names:
                raise ValueError(module)
            cook(module)
    else:
        {"prepare": prepare, "verify": verify, "capture": capture, "manifests": editor_manifests}[args.command]()
