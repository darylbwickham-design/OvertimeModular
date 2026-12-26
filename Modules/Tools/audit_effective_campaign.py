"""Capture and compare effective campaign class defaults in the private editor commandlet."""

import csv
import json
from pathlib import Path
import re
import sys

try:
    import unreal
except ModuleNotFoundError:
    unreal = None


MODULAR = Path(__file__).resolve().parents[2]
HANDOFF = MODULAR / "Sol-Handoff"
VERSION = json.loads((MODULAR / "Modules/Overtime/Highwater.uplugin").read_text(encoding="utf-8"))["VersionName"]
OUTPUT = MODULAR / f"output/Sol-Steam/Highwater-{VERSION}"
SCRIPT = "/Script/Highwater."
LESSON_SIX = "/Game/FactoryGame/Schematics/Tutorial/Schematic_Tutorial5.Schematic_Tutorial5_C"
BUILD_GUN = "/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"
REFLECTOR = "/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C"
INTEGRATED_BURNER = ("/Game/FactoryGame/Buildable/Factory/GeneratorBiomass/"
                     "Build_GeneratorIntegratedBiomass.Build_GeneratorIntegratedBiomass_C")
BIOMASS = "/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_GenericBiomass.Desc_GenericBiomass_C"


def read_rows(name):
    with (HANDOFF / f"{name}.csv").open(newline="", encoding="utf-8-sig") as stream:
        return list(csv.DictReader(stream))


def bill(text):
    return {name.strip().casefold(): int(amount) for name, amount in
            (piece.rsplit(" x ", 1) for piece in text.split(" | ") if piece)}


def captured_bill(entries, key=lambda value: value.casefold()):
    result = {}
    for entry in entries:
        name = key(entry["item"])
        result[name] = result.get(name, 0) + entry["amount"]
    return result


def short_name(path):
    return path.rsplit(".", 1)[-1].casefold()


def design_item(path):
    name = re.sub(r"^(hw(?:part|product)?|desc_)", "", short_name(path)).removesuffix("_c")
    return re.sub(r"[^a-z0-9]", "", name)


DESIGN_ALIASES = {"quartz": "rawquartz", "copperore": "orecopper", "bauxite": "orebauxite", "crudeoil": "liquidoil"}


def design_bill_matches(authored, effective):
    expected = bill(authored)
    canonical = {DESIGN_ALIASES.get(design_item(item), design_item(item)): quantity
                 for item, quantity in expected.items()}
    return len(canonical) == len(effective) and all(
        entry["amount"] == canonical.get(design_item(entry["item"]), -1) * entry["unitsPerDesignQuantity"]
        for entry in effective)


def plant(path):
    return re.sub(r"^(hwplant|industryplant)", "", short_name(path))


def check_native_bills(edits, definitions, check):
    source = (MODULAR / "mods/OvertimeDev/Source/Highwater/Private/WorksCatalog.cpp").read_text(encoding="utf-8-sig")
    lines = source.splitlines()
    stock_classes = dict(re.findall(r'UClass\*\s+(Base\w+)\s*=\s*LoadClass<\w+>\(nullptr,\s*TEXT\("([^"]+)"\)\)', source))
    mapped_classes = {path: SCRIPT + cpp_name[1:] for path, cpp_name in re.findall(
        r'UClass\* Origin=LoadClass<\w+>\(nullptr,TEXT\("([^"]+)"\)\);[^\n]*?Products.Add\(Origin,(\w+)::StaticClass\(\)\)',
        source)}
    call_pattern = re.compile(r'StockChanges\.(Recipe|Schematic)\(TEXT\("([^"]+)"\), (.*)\);')

    def effective_class(name):
        if name.startswith("Base"):
            stock = stock_classes[name]
            return mapped_classes.get(stock, stock)
        return SCRIPT + name[1:]

    def compare_amounts(path, field, expected, effective):
        amounts = [(effective_class(name), int(amount)) for name, amount in
                   re.findall(r'FItemAmount\((\w+)(?:::StaticClass\(\))?,\s*(\d+)\)', expected)]
        check(f"native edited {field}", path, amounts == [(entry["item"], entry["amount"]) for entry in effective])

    for entry in edits:
        if not entry["stock_batch"]:
            continue
        number = int(entry["stock_batch"].rsplit(":", 1)[1])
        call = call_pattern.search(lines[number - 1])
        path = entry["stock_class"]
        if not call or call.group(2) != path:
            check("frozen native source index", path, False)
            continue
        kind, _, parameters = call.groups()
        lists = re.findall(r"\{([^}]*)\}", parameters)
        effective = definitions.get(path, {})
        if kind == "Schematic":
            if lists:
                compare_amounts(path, "cost", lists[0], effective.get("cost", ()))
            continue
        compare_amounts(path, "ingredients", lists[0], effective.get("ingredients", ()))
        if lists[1]:
            compare_amounts(path, "products", lists[1], effective.get("products", ()))
        duration = float(re.search(r"\},\s*([\d.]+)f,", parameters).group(1))
        if duration:
            check("native edited timing", path, abs(effective.get("seconds", 0) - duration) < 1e-4)


def production_flow(definitions, machines, shipments, scoped_recipes):
    raw_seams = {
        "Siderite", "Chalcopyrite", "Marl", "Shale", "Quartzite", "Brimstone",
        "Auriferite", "Breccia", "Laterite", "Veinstone",
    }
    seeds = {(SCRIPT + "HWPart" + name).casefold() for name in raw_seams}
    machine_placement = {row["original_actor"].casefold(): row["original_placement"] for row in machines}
    recipes = {path: value for path, value in definitions.items()
               if value.get("kind") == "recipe" and value.get("producers") and value.get("products")}
    for recipe in recipes.values():
        for row in recipe["ingredients"]:
            path = row["item"].casefold()
            if path.startswith(("/game/factorygame/resource/rawresources/", "/game/factorygame/resource/environment/",
                                "/game/factorygame/world/benefit/", "/game/factorygame/prototype/wat/")):
                seeds.add(path)
    seeds.add("/game/factorygame/prototype/wat/desc_wat2.desc_wat2_c")
    seeds.add("/game/factorygame/resource/parts/genericbiomass/desc_leaves.desc_leaves_c")
    seeds.add("/game/factorygame/resource/parts/genericbiomass/desc_wood.desc_wood_c")
    seeds.add((SCRIPT + "HWOutpostKit").casefold())
    items, installed, executed = set(seeds), set(), set()
    changed = True
    while changed:
        changed = False
        for path, recipe in recipes.items():
            if path in executed or not all(row["item"].casefold() in items for row in recipe["ingredients"]):
                continue
            if not any(producer.casefold() in installed or producer.casefold() not in machine_placement
                       for producer in recipe["producers"]):
                continue
            executed.add(path)
            changed = True
            items.update(row["item"].casefold() for row in recipe["products"])
            installed.update(machine for machine, placement in machine_placement.items() if placement == path)
    unproducible = {row["item"] for shipment in shipments for row in shipment["bill"]
                    if row["item"].casefold() not in items}
    return {"recipesWithMaterialPaths": len(executed), "recipesWithProducers": len(recipes),
            "scopedRecipesWithMaterialPaths": len(executed.intersection(scoped_recipes)),
            "unreachedScopedRecipes": sorted(set(scoped_recipes) - executed),
            "reachableMachinePlacements": len(installed), "machinePlacements": len(machine_placement),
            "unproducibleShipmentItems": sorted(unproducible),
            "assumptions": "The landing kit, natural loot and campaign ore leases are available. This closure assumes "
                           "unlocked recipes, available stock producers and powered equipment. It checks the material and placement graph."}


def editor_default(path):
    return unreal.get_default_object(unreal.load_class(None, path))


def editor_property(obj, name):
    for field in (name, f"m_{name}"):
        try:
            return obj.get_editor_property(field)
        except Exception as error:
            last_error = error
    raise ValueError(f"Cannot read {name} from {obj.get_path_name()}") from last_error


def starter_power_defaults():
    burner = editor_default(INTEGRATED_BURNER)
    fuels = editor_property(burner, "default_fuel_classes")
    return {
        "burnerMW": editor_property(burner, "power_production"),
        "acceptedFuels": [fuel.get_path_name() if hasattr(fuel, "get_path_name") else str(fuel) for fuel in fuels],
        "breakerMW": editor_property(editor_default(SCRIPT + "HWPlantBreaker"), "power_consumption"),
    }


def spent_fuel_defaults(equipment):
    waste = {}
    for path, generator in equipment.items():
        if not path.endswith(".Build_GeneratorNuclear_C"):
            continue
        for fuel in generator["fuel"]:
            descriptor = editor_default(fuel)
            if not isinstance(descriptor, unreal.FGItemDescriptorNuclearFuel):
                continue
            spent = editor_property(descriptor, "spent_fuel_class")
            amount = editor_property(descriptor, "amount_of_waste")
            if spent and amount > 0:
                waste[fuel] = {"item": spent.get_path_name(), "amountPerFuel": amount}
    return waste


def starter_bootstrap(definitions, machines, power, check):
    placements = {row["original_placement"]: row["original_actor"] for row in machines}
    manual_plants = {SCRIPT + "HWPlant" + name for name in ("FieldCrusher", "FieldFurnace", "FieldPress")}
    items = {
        SCRIPT + "HWPartSiderite",
        "/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Leaves.Desc_Leaves_C",
        "/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Wood.Desc_Wood_C",
    }
    available, built, executed = set(), {BUILD_GUN}, set()
    generator_fuel = BIOMASS
    sequence = []

    def can_supply(entries):
        return all(row["item"] in items for row in entries)

    def close_hand_production():
        changed = True
        while changed:
            changed = False
            for path in sorted(available - executed):
                recipe = definitions.get(path, {})
                if not set(recipe.get("producers", ())) & (built & manual_plants | {BUILD_GUN}):
                    continue
                if not can_supply(recipe["ingredients"]):
                    continue
                executed.add(path)
                items.update(row["item"] for row in recipe["products"])
                if path in placements:
                    built.add(placements[path])
                changed = True

    lesson_paths = [LESSON_SIX.replace("Tutorial5", f"Tutorial{suffix}") for suffix in ("1", "1_5", "2", "3", "4", "5")]
    targets = lesson_paths + [SCRIPT + "HWRiftCommission"]
    for index, target in enumerate(targets, 1):
        # MineHead offers copper and chalk after lessons four and five.
        if index == 5:
            items.add(SCRIPT + "HWPartChalcopyrite")
        if index == 6:
            items.add(SCRIPT + "HWPartMarl")
        if index == 7:
            items.add(REFLECTOR)
        close_hand_production()
        schematic = definitions[target]
        missing = [row["item"] for row in schematic["cost"] if row["item"] not in items]
        check("handwork bootstrap", target, bool(schematic["cost"]) and not missing)
        sequence.append({"target": target, "unreachableBillItems": missing})
        available.update(schematic["grants"])

    wire = SCRIPT + "HWProductCable"
    pole = next((recipe for path, recipe in definitions.items() if path.endswith(".Recipe_PowerPoleMk1_C")), {})
    check("starter power path", "Field-produced cable and pole ingredients",
          wire in items and bool(pole.get("ingredients")) and can_supply(pole["ingredients"]))
    check("starter power path", "First grid machine has a reachable build bill",
          SCRIPT + "HWPlantBreaker" in built)
    check("starter power path", "Field-produced biomass",
          generator_fuel in items)
    if power:
        fuel = short_name(generator_fuel).removesuffix("_c")
        check("starter power path", "Integrated burner accepts produced biomass",
              any(fuel in entry.casefold() for entry in power["acceptedFuels"]))
        check("starter power path", "One integrated burner can power the Ore Crusher",
              0 < power["breakerMW"] <= power["burnerMW"])
    return {"sequence": sequence, "usedGridEquipmentForLessons": False, "powerDefaults": power,
            "assumptions": "The site is deployed, handwork and construction are available, and the indexed Field Drill "
                           "seams and one Mercer Sphere are accessible. The power check covers the "
                           "first grid machine and compares nominal ratings. It does not simulate a grid or infer late-tier power."}


def main():
    recipes = read_rows("recipe-routes")
    machines = read_rows("machines")
    workshop = read_rows("workshop-routes")
    orders = read_rows("industrial-orders")
    edits = read_rows("native-targets")
    checkpoints = json.loads((HANDOFF / "campaign-reference.json").read_text(encoding="utf-8-sig"))["steps"]
    paths = {
        *(row["original_class"] for row in recipes),
        *(row["original_actor"] for row in machines),
        *(row["original_placement"] for row in machines),
        *(row["source_original"] for row in workshop),
        *(row["field_original"] for row in workshop),
        *(row["original_class"] for row in orders),
        *(row["stock_class"] for row in edits),
        *(row["after_Industry_inl"] for row in recipes if row["after_Industry_inl"].startswith("/")),
        *(row["originalTarget"] for row in checkpoints if row["kind"] != "shipment" and row.get("originalTarget")),
    } - {""}
    OUTPUT.mkdir(parents=True, exist_ok=True)
    definitions_file = OUTPUT / "effective-definitions.json"
    parity_file = OUTPUT / "effective-parity.json"
    if unreal:
        content = Path(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_content_dir()))
        for area in ("Research", "Progression"):
            for asset in (content / "FactoryGame/Schematics" / area).rglob("*.uasset"):
                if asset.stem.startswith(("Schematic_", "Research_", "BPD_ResearchTree_")):
                    package = "/Game/" + asset.relative_to(content).with_suffix("").as_posix()
                    paths.add(f"{package}.{asset.stem}_C")
        native_audit = unreal.HighwaterDefinitionAudit
        migration = native_audit.verify_legacy_replay()
        capture = json.loads(native_audit.capture_effective_definitions(sorted(paths)))
        capture["migration"] = migration
        capture["resolvedShipment"] = native_audit.verify_resolved_shipment()
        capture["starterPowerDefaults"] = starter_power_defaults()
        capture["spentFuel"] = spent_fuel_defaults(capture["equipment"])
        definitions_file.write_text(json.dumps(capture, indent=2) + "\n", encoding="utf-8")
    else:
        capture = json.loads(definitions_file.read_text(encoding="utf-8"))
        migration = capture.get("migration") or json.loads(parity_file.read_text(encoding="utf-8"))["migration"]
    definitions = capture["definitions"]
    failures = []
    checks = {}

    def check(group, subject, condition):
        summary = checks.setdefault(group, {"checked": 0, "failed": 0})
        summary["checked"] += 1
        if not condition:
            summary["failed"] += 1
            failures.append({"group": group, "subject": subject})

    check("campaign", "Production definitions installed", capture["ready"])
    check("migration", migration, migration.endswith("passed"))
    check("resolved production shipment", capture["resolvedShipment"], capture["resolvedShipment"].endswith("passed"))
    for row in recipes:
        path = row["original_class"]
        value = definitions.get(path, {})
        check("recipes", path, value.get("kind") == "recipe" and value.get("products"))
        expected_time = row["generated_duration"]
        if expected_time and value.get("seconds") is not None:
            check("recipe timing", path, abs(value["seconds"] - float(expected_time)) < 1e-4)
        if row["primary_machine"] and value.get("producers"):
            check("primary machine", path, row["primary_machine"].casefold() in
                  {plant(producer) for producer in value["producers"]})
        for key, label in (("ingredients", "design_inputs"), ("products", "design_outputs")):
            check(f"recipe {key}", path, key in value and design_bill_matches(row[label], value[key]))
        grant = row["after_Industry_inl"]
        if grant in definitions:
            check("effective recipe grants", path, path in definitions[grant].get("grants", ()))
    for row in machines:
        placement = definitions.get(row["original_placement"], {})
        actor = definitions.get(row["original_actor"], {})
        check("machine placement", row["id"], actor.get("kind") == "class" and
              placement.get("kind") == "recipe" and placement.get("products"))
    for row in workshop:
        field = definitions.get(row["field_original"], {})
        source = definitions.get(row["source_original"], {})
        check("workshop routes", row["id"],
              row["field_machine"].casefold() in {plant(producer) for producer in field.get("producers", ())} and
              row["primary_machine"].casefold() in {plant(producer) for producer in source.get("producers", ())})
    for row in orders:
        path = row["original_class"]
        effective = definitions.get(path, {})
        check("industrial orders", path, effective.get("kind") == "schematic" and
              captured_bill(effective.get("cost", ())) == bill(row["setup_cost"]))
        check("industrial tier", path, effective.get("tier") ==
              int(row["tier_from_rift_table"] or row["setup_tier"]))
        prerequisites = {LESSON_SIX if name == "HWLesson(6)" else name
                         for name in row["prerequisites"].replace("\n", " ").split(" | ") if name}
        check("industrial prerequisites", path, prerequisites <= set(effective.get("prerequisites", ())))
        for recipe in row["recipe_ids"].split(" | "):
            if recipe:
                check("industrial transfers", f"{path} / {recipe}",
                      SCRIPT + "HWMake" + recipe in effective.get("grants", ()))
    for row in edits:
        path = row["stock_class"]
        effective = definitions.get(path, {})
        check("native targets", path, effective.get("kind") == row["kind"])
        producers = effective.get("producers", ())
        if row["routing"] == "retire":
            check("native retirements", path, not producers)
        elif row["routing"] == "redirect":
            check("native producer redirects", path, row["to_machine"].casefold() in
                  {plant(producer) for producer in producers} and row["from_producer"].casefold() not in
                  {short_name(producer) for producer in producers})
            if row["bench_action"] in {"remove", "replace"}:
                check("native bench redirects", path, "bp_workbenchcomponent_c" not in
                      {short_name(producer) for producer in producers})
    check_native_bills(edits, definitions, check)
    check("native bills", "Five phase bills", len(capture["phaseBills"]) == 5 and
          all(entries and all(item["amount"] > 0 for item in entries)
              for entries in capture["phaseBills"].values()))
    shipments = capture["shipments"]
    shipment_steps = [row for row in checkpoints if row["kind"] == "shipment"]
    check("shipments", "Indexed guide order", [row["guideRow"] for row in shipments] ==
          [row["row"] for row in shipment_steps])
    check("shipments", "Native phase order", [row["nativePhase"] for row in shipments if row["nativePhase"]] ==
          list(range(1, 6)))
    check("shipments", "Separate motion set and explicit ending", len({row["movement"] for row in shipments}) == 8 and
          [row["guideRow"] for row in shipments if row["ending"]] == [27])
    for row in shipments:
        expected = next((step["bill"] for step in shipment_steps if step["row"] == row["guideRow"]), {})
        check("shipment bills", row["id"], captured_bill(row["bill"]) ==
              {path.casefold(): quantity for path, quantity in expected.items()})
    for row in checkpoints:
        if row["kind"] == "commission":
            effective = definitions.get(row["originalTarget"], {}).get("cost", ())
            check("commissioning bill", row["originalTarget"], captured_bill(effective) ==
                  {path.casefold(): quantity for path, quantity in row["bill"].items()})
    guide = {row["row"]: row for row in checkpoints}
    for row in read_rows("checkpoint-route"):
        step = guide[int(row["guide_row"])]
        lesson = int(row["lesson"])
        if step["kind"] in {"shipment", "landing"}:
            continue
        target = step["originalTarget"]
        if lesson:
            schematic = "Schematic_Tutorial" + ("1", "1_5", "2", "3", "4", "5")[lesson - 1]
            target = f"/Game/FactoryGame/Schematics/Tutorial/{schematic}.{schematic}_C"
        effective = definitions.get(target, {}).get("cost", ())
        check("guide and lesson bills", row["name"], {design_item(item["item"]) for item in effective} ==
              {design_item(name) for name in row["required_keys"].split(" | ") if name})
    with (MODULAR / "Recovered-821/research-icons.csv").open(newline="", encoding="utf-8-sig") as stream:
        research = list(csv.DictReader(stream))
    art = capture.get("researchArt", {})
    check("research artwork", "Strong resource references after world cleanup and GC", art.get("retained"))
    expected_icons = {row["tree"][1:]: row["tree_icon"] for row in research}
    expected_icons.update({row["step"][1:]: row["step_icon"] for row in research})
    for owner, path in expected_icons.items():
        check("research artwork", owner, short_name(art.get("icons", {}).get(owner, "")) == short_name(path))
    flow = production_flow(definitions, machines, shipments, [row["original_class"] for row in recipes])
    check("scoped material flow", "All reference production routes", not flow["unreachedScopedRecipes"])
    for item in flow["unproducibleShipmentItems"]:
        check("shipments without a material path", item, False)
    bootstrap = starter_bootstrap(definitions, machines, capture.get("starterPowerDefaults"), check)
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from audit_campaign_routes import Reachability

    lessons = [LESSON_SIX.replace("Tutorial5", f"Tutorial{suffix}") for suffix in ("1", "1_5", "2", "3", "4", "5")]
    progression = Reachability(capture, checkpoints).run(checkpoints, lessons)
    for row in progression["checkpoints"]:
        check("gated campaign route", row["target"], not row["missing"] and not row["unbought"])
    check("gated campaign route", "All 33 indexed checkpoints attempted", len(progression["checkpoints"]) == 33)
    check("gated campaign route", "Authored research dependencies decoded", capture["researchDependenciesComplete"])
    check("gated campaign route", "Native research pickup aliases reverted with the campaign", capture["pickupGateRestored"])
    for producer in ("Build_GeneratorCoal_C", "Build_GeneratorFuel_C", "Build_GeneratorNuclear_C"):
        check("gated power sources", producer,
              any(path.endswith("." + producer) and source["fuel"] and source["mw"] > 0
                  for path, source in progression["powerSources"].items()))
    check("gated byproduct disposal", "Verified multiple-output routes use staged output handling",
          len(progression["byproductDisposal"]) > 0)
    if "spentFuel" in capture:
        check("gated byproduct disposal", "Operating nuclear generator has an unlocked spent-fuel storage route",
              bool(progression["spentFuelHandling"]))
    (OUTPUT / "gated-route.json").write_text(json.dumps(progression, indent=2) + "\n", encoding="utf-8")
    parity_file.write_text(json.dumps({
        "checks": checks, "failures": failures, "migration": migration, "materialFlow": flow,
        "starterBootstrap": bootstrap, "resolvedShipment": capture["resolvedShipment"],
    }, indent=2) + "\n", encoding="utf-8")
    log = unreal.log if unreal else print
    log(f"Highwater effective capture checked {sum(item['checked'] for item in checks.values())} "
        f"assertions with {len(failures)} mismatches. See effective-parity.json.")


if __name__ == "__main__":
    main()
