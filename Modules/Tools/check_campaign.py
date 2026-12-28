"""Read effective Unreal CDO data. Never infer ore inventory identities from node types."""
import json
from pathlib import Path
from audit_campaign_routes import Reachability
import audit_effective_campaign as audit


def check(capture, steps):
    definitions = capture["definitions"]
    for ore in capture["fieldOres"]:
        output, = definitions[ore["recipe"]]["products"]
        if "node" in ore:
            assert ore["item"] == output["item"], ore
        else:
            ore["node"], ore["item"] = ore["item"], output["item"]
        assert output["amount"] == 1 and output["item"].startswith("/Script/FactoryParts.FPMaterial_")
    lessons = [audit.LESSON_SIX.replace("Tutorial5", "Tutorial" + suffix) for suffix in ("1", "1_5", "2", "3", "4", "5")]
    progression = Reachability(capture, steps).run(steps, lessons)
    for i, shipment in enumerate(capture["shipments"], 1):
        assert shipment["movement"] == f"FactoryOutpost.Rift.Motion.{i}"
        assert shipment["ending"] == (i == 8)
        assert sum(r["amount"] for r in shipment["bill"] if r["item"] == audit.REFLECTOR) == 1
    assert len(capture["shipments"]) == 8
    return progression


if __name__ == "__main__":
    out = audit.MODULAR / ".stage/capture"
    data = json.loads((out / "effective.json").read_text(encoding="utf-8"))
    steps = json.loads((Path(__file__).parent / "Integration/route.json").read_text(encoding="utf-8"))["steps"]
    result = check(data, steps)
    (out / "checked-route.json").write_text(json.dumps(result, indent=2), encoding="utf-8")
    rows = result["checkpoints"]
    print(len(rows), rows[-1]["target"], rows[-1]["missing"], rows[-1]["unbought"])
    assert len(rows) == 33 and all(not row["missing"] and not row["unbought"] for row in rows)
