"""Summarise the latest disposable QA runs. Do not distribute raw player or engine logs."""
import json
import subprocess
import re
from pathlib import Path
from campaign_bundle import build, archive, base, receipt, stage, output, root, names

result = build.load_json(receipt)
assert build.sha256(archive) == result["sha256"]
for name, digest in result["payload"].items():
    assert build.sha256(stage / "game" / name) == digest, name
assert sorted(result["payload"]) == sorted(p.relative_to(stage / "game").as_posix()
                                          for p in (stage / "game" / base).rglob("*") if p.is_file())
report = build.load_json(root / "QA/Campaign/parity.json")
assert report["revision"] == result["campaign"] or not subprocess.run(
    ["git", "diff", "--quiet", report["revision"], result["campaign"], "--", "Modules/Overtime"]).returncode
checks = {"sha256":result["sha256"], "campaign":result["campaign"], "files":len(result["payload"]),
          "cookedPackages":{n:len(build.load_json(output / n / "cook.json")["packages"]) for n in names}}
for key in ["FactoryEditor", "FactoryGameSteam"]:
    assert "Result: Succeeded" in (stage / (key+".log")).read_text(errors="replace")
    checks[key] = "compiled"
audit=(stage / "sdk/Saved/IndustryAudit.txt").read_bytes()
lines=audit.decode("utf-16" if audit.startswith(b"\xff\xfe") else "utf-8-sig").splitlines()
assert len(lines)>=730 and all(s.startswith("PASS ") for s in lines)
checks["industryAssertions"]=len(lines)
for test in ("Landing", "Skip", "Reload", "Vanilla"):
    folder=max(stage.glob("smoke-"+test+"-*"), key=lambda f:f.stat().st_ctime)
    log=(folder/"game.log").read_text(encoding="utf-8", errors="replace")
    state=re.findall(r"LogHighwater: Display: HW smoke applied=1 (.+)",log)
    assert len(state)==1 and "Log file closed" in log and "LogHighwater: Error" not in log, test
    assert "Fatal error:" not in log and "Assertion failed:" not in log
    flags=dict(re.findall(r"(\w+)=(\d+)\b",state[0]))
    if test=="Vanilla":
        assert "ready=0 vanilla=1 outpostVanilla=1 discovery=0" in state[0]
    else:
        assert "ready=1 vanilla=0" in state[0] and "pawn=Char_Player" in state[0]
        assert "books=1 discoveries=1 sites=1" in state[0] and "guide=0 bound=1" in state[0]
        assert "HighwaterCheck orders=5 errors=0" in log and "Highwater radio decoded 65/65" in log
        assert "HighwaterCheck records=2796 stale=0" in log
        assert "Loaded 838 processes, 83 plants, 161 schematics and 5 orders" in log
        if test=="Landing":
            assert flags["skip"]=="0" and flags["kit"]=="0"
        if test=="Skip":
            assert flags["skip"]=="1" and flags["kit"]=="1" and "HW smoke saved=1" in log
        if test=="Reload":
            assert "NO LOAD ERRORS FOUND" in log and flags["kit"]=="1"
    checks[test]={"applied":True,**flags,"logSha256":build.sha256(folder/"game.log"),
                  "worldPartitionReferenceErrors":len(re.findall(r"LogSave: Error: .*World Partition Cell", log)),
                  "milestoneCostWarnings":len(re.findall(r"Warning: .*Widget_ActiveSchematicCost",log)),
                  "highwaterWarnings":len(re.findall(r"LogHighwater: Warning:",log))}
outpost=stage/"outpost-contract.log"
if outpost.exists():
    text=outpost.read_text(encoding="utf-8",errors="replace")
    assert "Commandlet CampaignOutpostCommandlet_0 finished execution (result 0)" in text
    checks["outpostAutomation"]={"returnCode":0,"tests":["FOutpostProfileTest","FOutpostShellTest",
                                                        "FOutpostPortTest","FOutpostRegistryTest"]}
desk = max(stage.glob("smoke-Desk-*"),key=lambda f:f.stat().st_ctime) / "game.log"
text = desk.read_text(encoding="utf-8",errors="replace")
assert "Log file closed" in text and "Fatal error" not in text and "sight mismatch" not in text
assert "RiftDeskCheck 1 stack 1 BPW_Hub_C" in text and "RiftDeskCheck 3 stack 1 BPW_SpaceElevator_C" in text
assert "Outpost registered 8 Rift phases" in text and "RiftDeskCheck Rift offered=1 selectable=1" in text
checks["desk"]={"logSha256":build.sha256(desk),"rows":re.findall(r"LogHighwater: Display: (RiftDeskCheck .*)",text)}
checks["limitations"]=[
 "No audio device or gameplay input during offscreen startup runs. Decode does not verify playback.",
 "No manual landing salvage, multiplayer, placement, operation, HUD purchase, shipment or ending playthrough.",
 "See the per-test counts for unresolved world partition references to unloaded spawners.",
 "Offline startup reports missing online services and menu bindings. ResourceSink_GasFilters and ResourceSink_SuperComputer registry errors were also present with vanilla selected. The HUD needs a purchase test.",
 "Parts and Industry include local source patches. Use the supplied binaries together."
]
report["runtime"]=checks
build.json_file(root/"QA/Campaign/parity.json",report)
build.json_file(output/"test-results.json",checks)
print(json.dumps(checks,indent=2))
