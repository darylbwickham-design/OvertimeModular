"""Reconcile the final private source with the handoff's frozen ownership and route indexes."""

import argparse
import csv
import json
from pathlib import Path
import re

from steam_build import MODULAR, json_file


def read_rows(filename):
    with (MODULAR / "Sol-Handoff" / filename).open(newline="", encoding="utf-8-sig") as stream:
        return list(csv.DictReader(stream))


def validate(expected, actual, label):
    expected = set(expected)
    return {"reference": len(expected), "matched": len(expected & actual),
            "unmatched": sorted(expected - actual), "comparison": label}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    modules = MODULAR / "Modules"
    industry = modules / "FactoryIndustry/Source/FactoryIndustry"
    campaign = modules / "Overtime/Source/Highwater/Private"
    files = [path for root in (industry, campaign) for path in root.rglob("*")
             if path.suffix in {".h", ".cpp", ".inl"} and path.name != "WorksTracks.inl"]
    source = "\n".join(path.read_text(encoding="utf-8-sig") for path in files)
    equipment = (industry / "Private/IndustryEquipmentValues.inl").read_text()
    recipes = (industry / "Private/IndustryRecipeValues.inl").read_text()
    steps = (campaign / "ExpeditionSteps.inl").read_text()
    classes = set(re.findall(r"\bclass (?:\w+_API )?([AUF]\w+)(?:\s+final)?\s*(?=[{:\n])", source))
    if "UIndustryMachineMotion" in classes:
        classes.add("UHWDrive")  # Transient equipment motion now belongs to Industry.
    literals = set(re.findall(r'TEXT\("(/Game/[^"\n]+)"\)', source))
    saved = set(re.findall(r"UPROPERTY\([^\n)]*SaveGame[^\n)]*\)\s*[^;{}]+?\b(\w+)\s*(?:=[^;]+)?;", source))
    routes = read_rows("workshop-routes.csv")
    orders = read_rows("industrial-orders.csv")
    recipe_ids = {"UHWMake" + name for name in re.findall(r'TEXT\("FactoryIndustry\.Recipe\.(\w+)"\)', recipes)}
    shipment_rows = [line for line in steps.splitlines() if 'TEXT("Rift ' in line and 'TEXT(""),0' in line]
    result = {
        "classes": validate((row["cpp_name"] for row in read_rows("class-ownership.csv")), classes,
                            "Retained C++ identities, aliases and the renamed transient motion component"),
        "machineDefinitions": validate((row["id"] for row in read_rows("machines.csv")),
            set(re.findall(r'^\s*\{TEXT\("(\w+)"\)', equipment, re.M)), "Generated Industry equipment data"),
        "recipeDefinitions": validate(("U" + row["original_class"].split(".")[-1] for row in read_rows("recipe-routes.csv")),
            recipe_ids, "Scoped Industry recipe rows with campaign bindings"),
        "workshopRoutes": {"reference": len(routes), "bindingsMentioned": sum(
            row["field_original"].split(".")[-1] in source for row in routes), "comparison": "Route binding source anchors"},
        "industrialOrders": {"reference": len(orders), "classesPresent": sum(
            "U" + row["original_class"].split(".")[-1] in classes for row in orders),
            "referenceTransfers": sum(len(row["recipe_ids"].split(" | ")) for row in orders if row["recipe_ids"])},
        "nativeTargets": validate((row["stock_class"] for row in read_rows("native-targets.csv")), literals,
                                  "Literal CDO targets in the final sources"),
        "savedFieldNames": validate((row["field"] for row in read_rows("save-fields.csv")), saved,
                                    "Explicit SaveGame property names retained in source"),
        "insertedShipments": len(shipment_rows),
        "terminalRows": len(re.findall(r"ETrial::None,0,0\.f,true", steps)),
        "boundary": "Source index reconciliation. In-world progression and loaded-save parity require player verification.",
    }
    json_file(args.output, result)
    for key in ("machineDefinitions", "recipeDefinitions"):
        if result[key]["unmatched"]:
            raise ValueError(f"Missing {key}: {result[key]['unmatched'][:8]}")
    print(json.dumps({key: len(value["unmatched"]) for key, value in result.items()
                      if isinstance(value, dict) and "unmatched" in value}))


if __name__ == "__main__":
    main()
