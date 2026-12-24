"""Index the verified private archives, profiles, example and owner checks."""

import argparse
from pathlib import Path

from steam_build import MODULAR, OUTPUT, load_json, sha256
from steam_profile import launcher, profile_identity


CHECKS = """# Owner playtest checklist

Use fresh saves in each profile. The launch directories are private and each has its own saves, logs and matching symbols.

1. **Factory Parts.** Start vanilla. Check ordinary onboarding, menus and recipes. Look for load errors.
2. **Factory Outpost.** Try normal and skipped onboarding. Rotate the preview, place the HUB replacement, upgrade it and respawn. Try centre-docked and freestanding Rift placements. Check the single cost and native phase credit, all six stock-looking openings, belt and lift fit, partial payment through reload, motion and refund. In `/outpost settings`, export a world profile and preview a disabled port or pad. Check that an in-use port refuses the change, then disconnect it and retry. Restore the original profile. Dismantle a freestanding Outpost beside an independent Rift.
3. **Factory Industry.** Run the iron chain and complete Factory Processing and Factory Wind Power. Try a powered machine, the hand-fed press and a generator. Check the original vanilla routes. In the workshop profile, place on a free pad and off-site, reload, detach and dismantle. Check that occupied pads refuse repeat placement. Open `/industry settings` to preview a next-start preference.
4. **Factory Anomalies.** Open `/anomalies settings` and compare stock and metallic finishes. Enable optional rewards, pick up a Sphere, reload and try another claim. Check vanilla scanner progression and MAM access.
5. **Factory Sounds.** Open `FactorySounds settings` in the console and enable machine audio. Try the Constructor start, run and stop sounds. Test volume, mute, captions and stock restore. Check ADA. With all four features installed, complete ordinary onboarding and verify native Project Assembly progression.
6. **Highwater.** Start with campaign off, then open a fresh campaign-on save. Test normal and skipped onboarding, the one-time kit, six lessons, commissioning, eight shipments, five native stages and the final launch. Check field drills, shared drives, pad occupancy, standalone equipment and linked storage. Save during partial payment, reload, and verify accepted quantities. Pack during motion, reload and redeploy. Check the refund, collision cleanup and that independent equipment survives.

## GitHub confirmation

- **MAM crash.** Open, scroll, close and reopen the MAM after reload in a disposable campaign world. If it crashes, note the research tab and preserve the first stack frames and the matching profile log.
- **Vulkan.** Compare a fixed viewpoint in DX12 and Vulkan. Include a moving Rift part, machine paint, a belt item and an illuminated port.
- **Constructor-only recipes.** Try an external recipe through its original unlock on the compatible Industry press. Then use the separate keep-Constructor profile to test an external recipe that requires the stock actor. Check quantity, duration, availability, and original producers.

Keep the three reports open until the packaged builds are observed in the game. The isolated launch directories identify the exact archives and symbols to use when reporting a failure.
"""


def link(label, path):
    return f"[{label}](<{path.resolve().as_posix()}>)"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report", type=Path)
    parser.add_argument("example", type=Path)
    parser.add_argument("--revision", required=True)
    parser.add_argument("--feature-audit", type=Path, required=True)
    parser.add_argument("--campaign-parity", type=Path, required=True)
    parser.add_argument("--extra-profiles-root", type=Path, action="append", default=[])
    args = parser.parse_args()
    report = load_json(args.report)
    folder = args.report.parent
    checklist = folder / "Owner-checklist.md"
    audit = load_json(args.feature_audit)
    parity = load_json(args.campaign_parity)
    lines = ["# Overtime modular Steam playtest", "", "Steam 588266 · SML 3.12.1 · private Win64 Shipping", "",
             "## Packages", "", "| Steam archive | Crash symbols | Bytes | SHA-256 |", "|---|---|---:|---|"]
    for row in report["packages"]:
        archive = Path(row["archive"])
        if archive.stat().st_size != row["bytes"] or sha256(archive) != row["sha256"]:
            raise ValueError(f"The release archive changed: {archive}")
        build = load_json(archive.parent / "build.json")
        symbols = archive.parent / build["symbols"]["name"]
        lines.append(f"| {link(archive.name, archive)} | {link('PDB', symbols)} | {row['bytes']:,} | `{row['sha256']}` |")
    highwater = next(Path(row["archive"]).parent for row in report["packages"] if row["plugin"] == "Highwater")
    if (highwater / "cook-reuse.json").is_file():
        lines.extend(["", "This revision corrects the coinstallation metadata. The Shipping binaries and cooked files match the audited builds.",
                      link("Highwater cook provenance", highwater / "cook-reuse.json")])
    lines.extend(["", f"{link('Developer example ZIP', args.example)} · `{sha256(args.example)}`", "",
                  "## Owner launch choices", "",
                  "Each launcher uses its own save and log directories. Its manifest records the archive and symbol hashes and how the packaged files are stored.",
                  "",
                  "| Profile | Campaign | Saves | Logs and symbols |", "|---|---|---|---|"])
    stages = load_json(MODULAR / "Sol-Handoff/stages.json")
    specs = [profile for stage in stages for profile in stage["profiles"]]
    for spec, keep in [(spec, False) for spec in specs] + [(specs[-1], True)]:
        profile_id = profile_identity(spec, keep)
        name = f"{profile_id}-{args.revision}"
        choices = [root / name for root in [OUTPUT / "profiles", *args.extra_profiles_root] if (root / name).is_dir()]
        if len(choices) != 1:
            raise ValueError(f"Expected one location for {name}, found {len(choices)}")
        directory, = choices
        manifest = load_json(directory / "profile.json")
        if (manifest["id"] != profile_id or set(manifest["plugins"]) != set(spec["plugins"])
                or (directory / "Play.cmd").read_text() != launcher(spec["campaign"], keep)):
            raise ValueError(f"Unexpected profile identity, contents or launcher: {directory}")
        mode = "Highwater, keep Constructor" if keep else spec["campaign"] or "Vanilla"
        paths = [link("log folder", directory / "logs"), link("manifest", directory / "profile.json")]
        if manifest.get("artifactStorage", "copies") == "copies":
            paths.append(link("profile symbols", directory / "symbols"))
        evidence = " · ".join(paths)
        lines.append(f"| {link(profile_id, directory / 'Play.cmd')} | {mode} | {link('saves', directory / manifest['saves'])} | {evidence} |")
    lines.extend([
        "", link("Owner checklist", checklist), "", "## Offline verification", "",
        "| Check | Result |", "|---|---|",
        *[f"| {name} | {result.replace('|', '/').replace(chr(10), ' ')} |" for name, result in audit.items()],
        f"| Effective campaign data | {sum(group['checked'] for group in parity['checks'].values())} assertions, {len(parity['failures'])} reported mismatches |",
        "| Steam package compatibility | DLL imports, descriptors, asset references, matching symbols and cooked D3D and Vulkan SM5/SM6 |",
        "", " · ".join([link("Package compatibility", args.report), link("Effective campaign comparison", args.campaign_parity),
                        link("Feature commandlet results", args.feature_audit), link("Legacy IDs", MODULAR / "Sol-Handoff/legacy-ids.json")]),
        "", "## Development evidence", "",
        link("Completion checklist", MODULAR / "Modules/Completion-work.md"),
        "", "## Gameplay verification", "",
        "Pending owner playtests in the isolated profiles above.", "",
    ])
    route = args.campaign_parity.parent / "gated-route.json"
    if route.is_file():
        verification = folder / "profile-verification.txt"
        lines.extend(["", "## Additional verification", "",
                      " · ".join([link("Progression and power audit", route), link("All profile checks", verification)])])
    checklist.write_text(CHECKS, encoding="utf-8")
    (folder / "Release.md").write_text("\n".join(lines), encoding="utf-8")
    print(folder / "Release.md")


if __name__ == "__main__":
    main()
