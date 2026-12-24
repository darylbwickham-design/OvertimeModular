"""Walk the shipped progression using effective grants, bills, equipment and rated power."""

from collections import defaultdict
from math import ceil


SCRIPT = "/Script/Highwater."
BUILD_GUN = "/Game/FactoryGame/Equipment/BuildGun/BP_BuildGun.BP_BuildGun_C"
BENCH = "/Game/FactoryGame/Buildable/-Shared/WorkBench/BP_WorkshopComponent.BP_WorkshopComponent_C"
INTEGRATED = "/Game/FactoryGame/Buildable/Factory/GeneratorBiomass/Build_GeneratorIntegratedBiomass.Build_GeneratorIntegratedBiomass_C"
NATURAL = {
    "/Game/FactoryGame/Prototype/WAT/Desc_WAT2.Desc_WAT2_C",
    "/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Leaves.Desc_Leaves_C",
    "/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_Wood.Desc_Wood_C",
    "/Game/FactoryGame/Resource/Environment/Mycelia/Desc_Mycelia.Desc_Mycelia_C",
    SCRIPT + "HWOutpostKit",
}
EXTRACTION = {
    "/Game/FactoryGame/Resource/RawResources/Water/Desc_Water.Desc_Water_C": ("Build_WaterPump_C",),
    "/Game/FactoryGame/Resource/RawResources/CrudeOil/Desc_LiquidOil.Desc_LiquidOil_C": ("Build_OilPump_C",),
    "/Game/FactoryGame/Resource/RawResources/NitrogenGas/Desc_NitrogenGas.Desc_NitrogenGas_C":
        ("Build_FrackingSmasher_C", "Build_FrackingExtractor_C"),
}
STUDY_TYPES = {3, 6}


def last_name(path):
    return path.rsplit(".", 1)[-1]


class Reachability:
    def __init__(self, capture, checkpoints):
        definitions = capture["definitions"]
        self.recipes = {p: r for p, r in definitions.items() if r["kind"] == "recipe" and r["producers"] and r["products"]}
        self.schematics = {p: r for p, r in definitions.items() if r["kind"] == "schematic"}
        self.equipment = capture["equipment"]
        self.field_ores = capture["fieldOres"]
        self.utilities = capture["utilityGrants"]
        self.burners = capture["burnersByLesson"]
        self.reserved = {row.get("originalTarget") for row in checkpoints}
        self.shipments = {row["guideRow"]: row for row in capture["shipments"]}
        self.gates = []
        self.purchased = set()
        self.available = set()
        self.built = {BUILD_GUN, BENCH}
        self.items = set(NATURAL)
        self.path = {}
        self.completed = set()
        self.power_sources = {}
        self.spent_fuel = capture.get("spentFuel", {})
        self.spent_fuel_handling = {}
        self.repeatable_sources = set()
        self.build_recipes = {}
        self.byproducts = {}
        self.resource_gates = {}
        self.grants_by_recipe = defaultdict(list)
        self.index = 0
        self.lesson = 0
        self.tier = 1
        self.phase = 0
        self.native_phase = 0
        self.flow_checkpoints = []
        for path, schematic in self.schematics.items():
            for recipe in schematic["grants"]:
                self.grants_by_recipe[recipe].append(path)
        self.substitutions = {row["native"]: row["replacement"] for row in self.utilities}
        self.utility_recipes = set(self.substitutions.values())

    def know(self, item, source):
        if item in self.items:
            return False
        self.items.add(item)
        self.path[item] = source
        return True

    def missing(self, bill):
        return {row["item"] for row in bill if row["item"] not in self.items}

    def buy(self, path):
        if path in self.purchased:
            return False
        self.purchased.add(path)
        self.available.update(self.schematics.get(path, {}).get("grants", ()))
        return True

    def prerequisites(self, schematic):
        unmet = set(schematic.get("researchParents", ())) - self.purchased
        for rule in (*schematic.get("availability", ()), *schematic.get("researchAvailability", ())):
            kind = rule["kind"]
            if kind == "pickup":
                names = {item["item"] for item in rule["items"]}
                known = names & self.items
                if names and (not known or (rule["all"] and known != names)):
                    unmet.update(names - known)
            elif kind in {"purchase", "notPurchased"}:
                names = set(rule["schematics"])
                matches = names & self.purchased if kind == "purchase" else names - self.purchased
                if names and (not matches or (rule["all"] and matches != names)):
                    unmet.update(names - matches)
            elif kind == "nativePhase":
                if self.lesson < 6 or self.native_phase < rule["phase"] or rule["exact"] and self.native_phase != rule["phase"]:
                    unmet.add(f"Native phase state {rule['phase']}")
            elif kind == "riftPhase":
                if self.phase < rule["phase"]:
                    unmet.add(f"Rift shipment {rule['phase']}")
            else:
                unmet.add(rule["dependency"])
        return unmet

    def active_recipes(self):
        result = self.available - self.substitutions.keys() - self.utility_recipes
        for grant in self.utilities:
            active = self.lesson >= grant["lesson"] if grant["lesson"] else self.index >= grant["guide"]
            entitled = grant["native"] in self.available or grant["replacement"] in self.available
            if active and (not grant["requiresGrant"] or entitled):
                result.add(grant["replacement"])
        if self.index >= 1:
            result.add(SCRIPT + "HWPlaceFieldDrill")
        if self.index >= 1 and self.lesson >= 4:
            result.add(SCRIPT + "HWPlaceGridDrill")
        return result

    def update_power(self):
        grid_started = self.lesson >= 4 and SCRIPT + "HWUtilityPowerLine" in self.completed
        if not grid_started:
            return False
        generation = set(self.built)
        if self.burners[self.lesson]:
            generation.add(INTEGRATED)
        changed = False
        for actor in sorted(generation):
            control = self.equipment.get(actor, {})
            watts = control.get("generationMW", 0)
            if watts <= 0:
                continue
            fuels = control.get("fuel")
            offered = sorted(set(fuels or ()) & self.items)
            supplemental = control.get("supplemental")
            stores = sorted(path for path in self.built if last_name(path).startswith("Build_StorageContainer"))
            offered = [fuel for fuel in offered if fuel not in self.spent_fuel or stores]
            if (fuels is not None and not offered) or (supplemental and supplemental not in self.items):
                continue
            for fuel in offered:
                if fuel in self.spent_fuel and fuel not in self.spent_fuel_handling:
                    waste = self.spent_fuel[fuel]
                    self.spent_fuel_handling[fuel] = {
                        **waste, "generator": actor, "firstGuideRow": self.index, "storage": stores[0],
                        "storageRecipe": self.build_recipes[stores[0]],
                    }
                    changed |= self.know(waste["item"], actor)
            if actor in self.power_sources:
                self.power_sources[actor]["fuel"] = offered
                continue
            count = self.burners[self.lesson] if actor == INTEGRATED else 1
            self.power_sources[actor] = {"mw": watts, "initialUnits": count, "firstGuideRow": self.index,
                                         "firstLesson": self.lesson, "fuel": offered, "supplemental": supplemental}
            if actor != INTEGRATED and actor in self.build_recipes:
                self.repeatable_sources.add(actor)
            changed = True
        if INTEGRATED in self.power_sources:
            self.power_sources[INTEGRATED]["initialUnits"] = self.burners[self.lesson]
        return changed

    def powered(self, actor):
        draw = self.equipment.get(actor, {}).get("drawMW", 0)
        if draw <= 0:
            return True
        existing = sum(row["mw"] * row["initialUnits"] for row in self.power_sources.values())
        if existing >= draw:
            return True
        if not self.repeatable_sources:
            return False
        supply = max(self.repeatable_sources, key=lambda path: self.power_sources[path]["mw"])
        count = 1 + ceil((draw - existing) / self.power_sources[supply]["mw"])
        row = self.power_sources[supply]
        row["peakUnitsRequired"] = max(row.get("peakUnitsRequired", 1), count)
        return True

    def world_supply(self):
        changed = False
        working = {last_name(actor) for actor in self.built if self.powered(actor)}
        if "HWFieldDrill" in working or "HWGridDrill" in working:
            for gate in self.field_ores:
                if self.index >= gate["guide"] and self.lesson >= gate["lesson"]:
                    if self.know(gate["item"], gate["recipe"]):
                        self.resource_gates[gate["item"]] = self.index
                        changed = True
        for material, extractor in EXTRACTION.items():
            if self.has_pipes() and set(extractor) <= working and self.know(material, "+".join(extractor)):
                self.resource_gates[material] = self.index
                changed = True
        return changed

    def has_pipes(self):
        return any(last_name(actor).startswith("Build_Pipeline")
                   and not any(word in last_name(actor) for word in ("Pump", "Support", "Junction"))
                   for actor in self.built)

    def disposal(self, recipe):
        if len(recipe["products"]) < 2:
            return {}
        discharge = {}
        infrastructure = {last_name(actor) for actor in self.built}
        can_pipe = self.has_pipes()
        can_buffer = any(name.startswith(("Build_PipeStorageTank", "Build_FluidBuffer")) for name in infrastructure)
        for product in recipe["products"]:
            if product["unitsPerDesignQuantity"] == 1:
                discharge[product["item"]] = "item inventory and storage"
            elif can_pipe and can_buffer:
                discharge[product["item"]] = "pipe and fluid buffer"
            elif can_pipe:
                discharge[product["item"]] = "separate pipe output with manual flush"
            else:
                return None
        return discharge

    def settle(self):
        changed = True
        while changed:
            changed = self.update_power()
            changed |= self.world_supply()
            for path, rule in self.schematics.items():
                if (path not in self.reserved and path not in self.purchased and rule.get("registered")
                        and rule["schematicType"] in STUDY_TYPES
                        and rule["tier"] <= self.tier and rule["phaseGate"] <= self.phase
                        and not self.prerequisites(rule)
                        and (rule["schematicType"] != 6 or any("MAM" in last_name(actor).upper() for actor in self.built))
                        and not self.missing(rule["cost"])):
                    changed |= self.buy(path)
            for path in sorted(self.active_recipes() - self.completed):
                recipe = self.recipes.get(path)
                if not recipe or self.missing(recipe["ingredients"]):
                    continue
                producer = next((p for p in recipe["producers"] if p in self.built and self.powered(p)), None)
                if not producer:
                    continue
                disposal = self.disposal(recipe)
                if disposal is None:
                    continue
                if disposal:
                    self.byproducts[path] = disposal
                for actor in recipe["builds"]:
                    self.built.add(actor)
                    self.build_recipes.setdefault(actor, path)
                for product in recipe["products"]:
                    self.know(product["item"], path)
                self.completed.add(path)
                changed = True

    def checkpoint(self, path, bill, schematic=None):
        self.settle()
        missing = sorted(self.missing(bill))
        blocked = {}
        for item in missing:
            routes = []
            for recipe, value in self.recipes.items():
                if not any(product["item"] == item for product in value["products"]):
                    continue
                routes.append({"recipe": recipe, "grants": self.grants_by_recipe[recipe],
                               "active": recipe in self.active_recipes(),
                               "missingIngredients": sorted(self.missing(value["ingredients"])),
                               "unbuiltOrUnpowered": [p for p in value["producers"] if p not in self.built or not self.powered(p)],
                               "disposalAvailable": self.disposal(value) is not None})
            blocked[item] = routes
        unbought = sorted(self.prerequisites(schematic)) if schematic else []
        self.flow_checkpoints.append({"guideRow": self.index, "lesson": self.lesson, "target": path,
                                      "tier": self.tier, "phase": self.phase, "missing": missing,
                                      "unbought": unbought, "blockedRoutes": blocked,
                                      "generation": sorted(self.power_sources), "recipes": len(self.completed)})
        return not missing and not unbought

    def run(self, checkpoints, lessons):
        # Reserve the original guide and lessons so the optional research search
        # cannot purchase a future required checkpoint early.
        self.reserved.update(lessons)
        for step in checkpoints:
            self.index = step["row"]
            path = step.get("originalTarget")
            if step["kind"] == "landing":
                if not self.checkpoint(path, ()) or not self.buy(path):
                    break
            elif step["kind"] == "training":
                for lesson in lessons:
                    schematic = self.schematics[lesson]
                    if not self.checkpoint(lesson, schematic["cost"], schematic):
                        break
                    self.buy(lesson)
                    self.lesson += 1
                if self.lesson != len(lessons):
                    break
            elif step["kind"] == "shipment":
                shipment = self.shipments[self.index]
                if not self.checkpoint(path, shipment["bill"]):
                    break
                self.phase += 1
                self.tier += 1
                self.native_phase = shipment.get("nativePhaseState", self.native_phase)
            else:
                schematic = self.schematics[path]
                if not self.checkpoint(path, schematic["cost"], schematic):
                    break
                self.buy(path)
        self.settle()
        return {
            "checkpoints": self.flow_checkpoints,
            "powerSources": self.power_sources,
            "resourceGates": self.resource_gates,
            "byproductDisposal": self.byproducts,
            "spentFuelHandling": self.spent_fuel_handling,
            "assumptions": [
                "Terrain permits access to the surveyed ore seams and native fluid nodes once their extractors are attainable.",
                "The indexed world pickups are accessible, including enough distinct Mercer Spheres for the original bills.",
                "Rated generation is available with its reachable fuel and supplemental inputs. Repeatable plants can be built in sufficient parallel units.",
                "Reachability models sequential batches, stocked or flushed outputs and finite shipment bills. It does not certify terrain, throughput or sustained grid stability.",
            ],
        }
