"""Run the production feature fixtures in one private Unreal editor commandlet."""

import json
from pathlib import Path

import unreal


def main():
    tests = {
        "Ordered resolver, ninth order and rollback": unreal.FactoryExampleAudit.verify_resolver,
        "Settings transactions and stream identity": unreal.FactoryExampleAudit.verify_settings_and_bindings,
        "Outpost settings import, native state and rollback": unreal.FactoryExampleAudit.verify_outpost_settings,
        "Industry, drives and external recipes": unreal.FactoryExampleIndustry.verify_industry_transactions,
        "Anomalies provider": unreal.FactoryExampleDiscovery.verify_discovery_registration,
        "Sounds provider": unreal.FactoryExampleSound.verify_cue_registration,
    }
    modular = Path(__file__).resolve().parents[2]
    descriptor = modular / "Modules/OutpostExample/OutpostExample.uplugin"
    version = json.loads(descriptor.read_text(encoding="utf-8"))["VersionName"]
    output = modular / f"output/Sol-Steam/OutpostExample-{version}/feature-audit.json"
    results = {}
    for name, run in tests.items():
        result = run()
        results[name] = result
        output.write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
        if result.endswith("passed"):
            unreal.log(f"{name} — {result}")
        else:
            unreal.log_error(f"{name} — {result}")


if __name__ == "__main__":
    main()
