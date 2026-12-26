"""Rebuild the generated housing assets; isolate worker logs and verify each import."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import json
import os
import shutil
import subprocess
import sys

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS.parents[1] / "Tools"))
import steam_build as steam

WORK = steam.MODULAR / "IndustryGrid/ModelQA"
OWNER = steam.SDK / "Mods/FactoryIndustry"
BACKUP = steam.MODULAR / "IndustryGrid/baseline-043/Works"


def bodies():
    return [p["name"] for p in steam.load_json(TOOLS / "grid_layout.json")["plans"] if p["slots"]]


def validate(names, verify=False):
    pending = []
    receipts = {}
    for name in names:
        mesh = OWNER / "Content/Works" / (name + ".uasset")
        raw = WORK / "Raw" / (name + ".json")
        record = WORK / (name + ".saved.json")
        if mesh.resolve() != mesh or mesh.stat().st_nlink != 1:
            raise ValueError("Expected an independent SDK mesh " + name)
        info = steam.load_json(record) if record.exists() else {}
        if info.get("model") == steam.sha256(raw) and info.get("asset") == steam.sha256(mesh):
            receipts[name] = info
        else:
            if verify:
                raise ValueError("Unverified model " + name)
            BACKUP.mkdir(parents=True, exist_ok=True)
            if not (BACKUP / mesh.name).exists():
                shutil.copyfile(mesh, BACKUP / mesh.name)
            pending.append(name)
    return receipts, pending


def worker(batch):
    if not batch:
        return
    log = WORK / (batch[0] + ".log")
    command = [steam.BIN/"UnrealEditor-Cmd.exe",steam.PROJECT,"-run=pythonscript",
               "-script=" + str(TOOLS/"author_grid.py"), *steam.EDITOR_FLAGS, "-NoAssetRegistryCache",
               "-NoWriteLocalCache","-NoSaveConfig","-NoLogTimes","-AbsLog="+str(log),
               "-unattended","-NoSplash","-NumUnusedShaderCompilingThreads=10",
               "-ini:Engine:[DevOptions.Shaders]:NumUnusedShaderCompilingThreads=10"]
    print("Importing",batch,flush=True)
    with log.with_suffix(".stdout").open("wb") as stream:
        result = subprocess.run(command, cwd=steam.SDK,stdout=stream,stderr=subprocess.STDOUT,
                                env={**os.environ,"FI_GRID_BODIES":",".join(batch)})
    if result.returncode or "Industry grid batch complete" not in log.read_text(errors="replace"):
        raise RuntimeError(f"Unreal import failed: {log}")


def apply(names, workers=1):
    receipts,pending = validate(names)
    if pending:
        pending.sort(key=lambda n:(WORK/"Raw"/(n+".json")).stat().st_size,reverse=True)
        with ThreadPoolExecutor(max_workers=workers) as pool:
            list(pool.map(worker, [pending[i::workers] for i in range(workers)]))
        receipts,_ = validate(names, True)
    print(f"Verified {len(receipts)} bodies, updated {len(pending)}",flush=True)
    return receipts


if __name__=="__main__":
    apply(sys.argv[1:] or bodies())
