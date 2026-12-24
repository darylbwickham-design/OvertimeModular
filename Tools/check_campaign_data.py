"""Check the relocated research art and an expandable campaign data fixture."""

import argparse
from copy import deepcopy
import csv
import hashlib
import json
from pathlib import Path

MODULAR = Path(__file__).resolve().parents[3]
BRIEF = MODULAR / "Sol-Handoff"
SPHERE = "/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C"


def read(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def resolve(entries):
    remaining = {}
    for item in entries:
        key = item["id"].casefold()
        if key in remaining or not item.get("handler"):
            raise ValueError(f"Conflicting ID or missing handler: {key}")
        remaining[key] = item
    result = []
    ready = set()
    while remaining:
        next_ids = sorted(key for key, item in remaining.items()
                          if {dep.casefold() for dep in item["requires"]} <= ready)
        if not next_ids:
            raise ValueError("Unresolved prerequisites or a cycle")
        result.extend(remaining.pop(key) for key in next_ids)
        ready.update(next_ids)
    return result


def structural_order(entries):
    fields = [{key: value for key, value in item.items() if key != "title"} for item in entries]
    return hashlib.sha256(json.dumps(fields, sort_keys=True).encode()).hexdigest()


def validate_resume(saved, entries):
    if saved["structuralRevision"] != structural_order(entries):
        raise ValueError("The save needs an explicit structural migration")
    if not any(item["id"] == saved["target"] for item in entries):
        raise ValueError("The paid target is missing")
    return deepcopy(saved["paid"])


def must_fail(call):
    try:
        call()
    except ValueError:
        return
    raise ValueError("An invalid fixture was accepted")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("art", type=Path, help="The validated private art project for the release")
    args = parser.parse_args()
    art = args.art.resolve(strict=True)
    plan = read(art / "asset-owners.json")
    references = {key: value for owner in ("Highwater", "FactoryIndustry")
                  for key, value in read(art / f"{owner}-editor-references.json").items()}
    with (MODULAR / "Recovered-821/research-icons.csv").open(encoding="utf-8-sig", newline="") as stream:
        icon_rows = list(csv.DictReader(stream))
    icons = {row[key].rsplit("/", 1)[1].split(".")[0] for row in icon_rows for key in ("tree_icon", "step_icon")}
    for name in icons:
        owner = plan[name]["owner"]
        if not (art / f"Mods/{owner}/Content/Works/{name}.uasset").is_file():
            raise FileNotFoundError(name)
        if owner in ("Highwater", "FactoryIndustry") and f"/{owner}/Works/{name}" not in references:
            raise ValueError(f"Research art was not read back: {name}")

    ids = read(BRIEF / "legacy-ids.json")
    steps = read(BRIEF / "campaign-reference.json")["steps"]
    original = []
    for step in (entry for entry in steps if entry["kind"] == "shipment"):
        assert step["bill"].get(SPHERE) == 1
        original.append({
            "id": ids["guideByLegacyRow"][step["row"]], "requires": [original[-1]["id"]] if original else [],
            "phase": step["nativePhase"], "motion": step["motion"], "title": step["title"],
            "ending": step["nativePhase"] == 5, "handler": "shipment",
        })
    assert len(original) == 8 and sum(entry["ending"] for entry in original) == 1
    assert next(step for step in steps if step["kind"] == "commission")["bill"][SPHERE] == 1
    assert len(ids["checkpointOrder"]) == len(set(ids["checkpointOrder"])) == 33
    original = resolve(original)
    assert original == resolve(reversed(original))
    folded = deepcopy(original)
    extension = {
        "id": "Sample.Guide.NinthShipment", "requires": folded[-1]["requires"], "phase": None,
        "motion": folded[-2]["motion"], "title": "Optional test cargo", "ending": False, "handler": "shipment",
    }
    folded[-1]["requires"] = [extension["id"]]
    updated = resolve([*folded, extension])
    assert len(updated) == 9 and len({item["motion"] for item in updated}) == 8
    assert sum(entry["ending"] for entry in updated) == 1
    assert [entry["phase"] for entry in updated if entry["phase"]] == [1, 2, 3, 4, 5]
    old = {"structuralRevision": structural_order(original), "target": original[-1]["id"], "paid": {SPHERE: 1}}
    must_fail(lambda: validate_resume(old, updated))
    cosmetic = deepcopy(original)
    cosmetic[-1]["title"] = "Changed display text"
    assert validate_resume(old, cosmetic) == old["paid"]
    must_fail(lambda: resolve([*updated, dict(extension, id=extension["id"].upper())]))
    must_fail(lambda: resolve([dict(extension, handler=None)]))
    print(json.dumps({
        "researchTrees": len({row["tree"] for row in icon_rows}),
        "researchArtObjects": len(icons),
        "originalShipments": len(original), "fixtureShipments": len(updated),
        "fixtureNativePhases": [entry["phase"] for entry in updated if entry["phase"]],
        "fixtureEndingCount": sum(entry["ending"] for entry in updated),
        "structuralChangeWithPaidBalance": "rejected",
        "cosmeticRevisionWithPaidBalance": "retained",
        "scope": "Authored asset paths and reference data only",
    }, indent=2))


if __name__ == "__main__":
    main()
