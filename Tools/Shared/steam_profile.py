"""Freeze isolated playtest profiles from an explicit private runtime and Steam release set."""

import argparse
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import stat
import zipfile

from steam_build import GAME_BUILD, MODULAR, OUTPUT, SML_VERSION, json_file, load_json, sha256

REFERENCE = OUTPUT / "profiles/FactoryParts-vanilla-0.1.0-dev/game"
BASE = OUTPUT / "_read-only-base-content"
EXCLUDED = {"saved", "logs", "mods", "crashes", "deriveddatacache", "user", "savegames", "intermediate"}
BINARIES = Path("Engine/Binaries/Win64")
TARGET = "FactoryGameSteam-Win64-Shipping"


def immutable_runtime_root(profiles_root):
    return profiles_root.parent / f"_read-only-runtime-{GAME_BUILD}-SML-{SML_VERSION}"


def preflight_runtime(reference, base_cache=BASE, runtime_cache=None):
    reference = reference.resolve(strict=True)
    if not reference.is_relative_to(MODULAR.parent) or reference == MODULAR.parent:
        raise ValueError("Select an isolated runtime directory inside the workspace")
    manifest = load_json(reference / BINARIES / f"{TARGET}.modules")
    if (manifest["BuildId"] != GAME_BUILD or not manifest["Modules"]
            or not (reference / BINARIES / f"{TARGET}.exe").is_file()
            or (reference / "steam_appid.txt").read_text().strip() != "526870"):
        raise ValueError("Runtime does not match the private Steam build")
    sml = reference / "FactoryGame/Mods/SML"
    descriptor = load_json(sml / "SML.uplugin")
    sml_modules = load_json(sml / "Binaries/Win64" / f"{TARGET}.modules")
    if descriptor["SemVersion"] != SML_VERSION or sml_modules["BuildId"] != "SML":
        raise ValueError("Runtime does not have the required SML build")
    if not (sml / "Binaries/Win64" / sml_modules["Modules"]["SML"]).is_file():
        raise ValueError("Runtime is missing the SML Shipping DLL")
    files = []
    snapshot_names = set()
    for root in (reference / "Engine", reference / "FactoryGame"):
        for folder, dirs, names in os.walk(root):
            dirs[:] = sorted(name for name in dirs if name.casefold() not in EXCLUDED)
            for name in sorted(names):
                source = Path(folder) / name
                relative = source.relative_to(reference)
                if not source.resolve(strict=True).is_relative_to(reference):
                    raise ValueError(f"Runtime path escapes the private source: {source}")
                frozen = None
                if (relative.is_relative_to("FactoryGame/Content/Paks")
                        and source.suffix.lower() in {".pak", ".ucas", ".utoc", ".sig"}):
                    frozen = base_cache / relative.name
                    if relative.name.casefold() in snapshot_names:
                        raise ValueError(f"Ambiguous base snapshot name: {relative}")
                    snapshot_names.add(relative.name.casefold())
                elif runtime_cache is not None:
                    frozen = runtime_cache / relative
                if frozen and frozen.exists() and (frozen.stat().st_mode & stat.S_IWRITE
                        or frozen.stat().st_size != source.stat().st_size
                        or (not frozen.samefile(source) and sha256(frozen) != sha256(source))):
                    raise ValueError(f"Runtime file differs from the private read-only snapshot: {relative}")
                files.append((source, relative, frozen))
    if not {"factorygame-windows.pak", "global.utoc", "global.ucas"} <= snapshot_names:
        raise ValueError("Runtime is missing required Steam containers")
    files.append((reference / "steam_appid.txt", Path("steam_appid.txt"), None))
    if runtime_cache is not None:
        for source in sorted(sml.rglob("*")):
            if source.is_file() and not any(part.casefold() in EXCLUDED for part in source.relative_to(sml).parts):
                if not source.resolve(strict=True).is_relative_to(sml):
                    raise ValueError(f"SML path escapes the private source: {source}")
                relative = source.relative_to(reference)
                frozen = runtime_cache / relative
                if frozen.exists() and (frozen.stat().st_mode & stat.S_IWRITE or sha256(frozen) != sha256(source)):
                    raise ValueError(f"SML file differs from the private read-only snapshot: {relative}")
                files.append((source, relative, frozen))
        sml = None
    return files, sml


def preflight_archives(paths, report=None):
    archives = {}
    for source in paths:
        source = source.resolve(strict=True)
        receipt = load_json(source.parent / "verification.json")
        plugin = receipt["plugin"]
        if (plugin in archives or source.name != receipt["archive"]
                or receipt["gameBuild"] != GAME_BUILD or receipt["sml"] != SML_VERSION
                or source.stat().st_size != receipt["bytes"] or sha256(source) != receipt["sha256"]):
            raise ValueError(f"Wrong or repeated Steam archive: {source}")
        with zipfile.ZipFile(source) as bundle:
            entries = bundle.namelist()
            if len(entries) != len(receipt["payload"]) or set(entries) != set(receipt["payload"]):
                raise ValueError(f"Archive contents differ from receipt: {source}")
            for member_name in entries:
                entry = PurePosixPath(member_name)
                if (entry.is_absolute() or ".." in entry.parts or entry.parts[0] != plugin
                        or "\\" in member_name or ":" in member_name):
                    raise ValueError(f"Unexpected archive entry: {member_name}")
        build = load_json(source.parent / "build.json")
        symbol = source.parent / build["symbols"]["name"]
        if sha256(symbol) != build["symbols"]["sha256"]:
            raise ValueError(f"Crash symbol fingerprint mismatch: {symbol}")
        archives[plugin] = (source, receipt, symbol, build["symbols"]["sha256"])
    if report:
        expected = {row["plugin"]: (row["version"], row["sha256"]) for row in report["packages"]}
        actual = {plugin: (receipt["version"], receipt["sha256"])
                  for plugin, (_, receipt, _, _) in archives.items()}
        if (report["gameBuild"] != GAME_BUILD or report["sml"] != SML_VERSION or actual != expected
                or not report.get("artworkPackagesMatchedToOwner")):
            raise ValueError("The profile archives differ from the selected compatibility report")
    return archives


def copy_runtime(game, files, sml):
    for source, relative, frozen in files:
        target = game / relative
        target.parent.mkdir(parents=True, exist_ok=True)
        if frozen is None:
            shutil.copyfile(source, target)
            continue
        if not frozen.exists():
            frozen.parent.mkdir(parents=True, exist_ok=True)
            temporary = frozen.with_suffix(frozen.suffix + ".partial")
            with source.open("rb") as src, temporary.open("xb") as dst:
                shutil.copyfileobj(src, dst, 1024 * 1024)
            if sha256(temporary) != sha256(source):
                raise ValueError(f"Immutable game container copy failed verification: {temporary}")
            temporary.chmod(stat.S_IREAD)
            temporary.rename(frozen)
        os.link(frozen, target)
    if sml is not None:
        shutil.copytree(sml, game / "FactoryGame/Mods/SML",
                        ignore=shutil.ignore_patterns(*EXCLUDED, *(name.title() for name in EXCLUDED)))


def immutable_plugin_payload(profile, receipt):
    return profile.parent.parent / "_read-only-mod-payloads" / f"{receipt['plugin']}-{receipt['version']}"


def link_mod_payload(profile, mods, archive, receipt):
    payload = immutable_plugin_payload(profile, receipt)
    if not payload.exists():
        pending = payload.with_name(payload.name + ".pending")
        pending.mkdir(parents=True, exist_ok=False)
        reuse = archive.parent / "cook-reuse.json"
        previous = None
        if reuse.is_file():
            old_version = load_json(reuse)["sourceVersion"]
            if re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+(?:-[A-Za-z0-9.-]+)?", old_version):
                previous = immutable_plugin_payload(profile, {**receipt, "version": old_version})
        with zipfile.ZipFile(archive) as bundle:
            for name, digest in receipt["payload"].items():
                cached = pending / name
                earlier = previous / name if previous else None
                if (earlier is not None and earlier.is_file() and earlier.resolve(strict=True) == earlier.absolute()
                        and not earlier.stat().st_mode & stat.S_IWRITE and sha256(earlier) == digest):
                    cached.parent.mkdir(parents=True, exist_ok=True)
                    os.link(earlier, cached)
                    continue
                bundle.extract(name, pending)
                if sha256(cached) != digest:
                    raise ValueError(f"Immutable mod payload differs from its release: {cached}")
                cached.chmod(cached.stat().st_mode & ~stat.S_IWRITE)
        pending.rename(payload)
    for name, digest in receipt["payload"].items():
        cached = payload / name
        if (cached.resolve(strict=True) != cached.absolute() or cached.stat().st_mode & stat.S_IWRITE
                or sha256(cached) != digest):
            raise ValueError(f"Mod payload is missing or writable: {cached}")
        target = mods / name
        target.parent.mkdir(parents=True, exist_ok=True)
        os.link(cached, target)


def profile_identity(spec, keep_constructor):
    return spec["id"] + ("-keep-constructor" if keep_constructor else "")


def launch_flags(campaign, keep_constructor):
    flags = [f"-FactoryCampaign={campaign}" if campaign else "-FactoryOutpostVanilla"]
    if keep_constructor:
        flags.append("-HighwaterKeepConstructor")
    return " ".join(flags)


def launcher(campaign, keep_constructor):
    selection = launch_flags(campaign, keep_constructor)
    return (
        '@echo off\nsetlocal\nset "profile=%~dp0"\npushd "%profile%game" || exit /b 1\n'
        f'start "Sol private playtest" "{BINARIES.as_posix().replace("/", chr(92))}\\{TARGET}.exe" '
        f'FactoryGame {selection} -NoSteam -Offline -NoEOS -NoMCP -SavesUseProjectSavedDir '
        '-userdir="%profile%user" -abslog="%profile%logs\\FactoryGame.log" -nosplash -NoAnalytics\n'
        'popd\n'
    )


def artifact_record(profile, source, receipt, symbol, symbol_hash, references):
    archive_path = Path(os.path.relpath(source, profile)).as_posix() if references else f"archives/{source.name}"
    symbol_path = Path(os.path.relpath(symbol, profile)).as_posix() if references else f"symbols/{symbol.name}"
    return {"version": receipt["version"], "archive": archive_path, "sha256": receipt["sha256"],
            "symbols": symbol_path, "symbolsSHA256": symbol_hash}


def protect_artifacts(archives, destination):
    release_root = OUTPUT.resolve(strict=True)
    for source, _, symbol, _ in archives.values():
        for artifact in (source, symbol):
            artifact = artifact.resolve(strict=True)
            if not artifact.is_relative_to(release_root) or artifact.drive.casefold() != destination.drive.casefold():
                raise ValueError(f"A shared archive or symbol needs the same private release volume: {artifact}")
            if artifact.stat().st_mode & stat.S_IWRITE:
                artifact.chmod(artifact.stat().st_mode & ~stat.S_IWRITE)


def require_profile_space(destination, jobs, archives, runtime, references, thin):
    files, sml = runtime
    runtime_bytes = sum(source.stat().st_size for source, _, frozen in files if frozen is None)
    if sml is not None:
        runtime_bytes += sum(item.stat().st_size for item in sml.rglob("*") if item.is_file()
                             and not any(part.casefold() in EXCLUDED for part in item.relative_to(sml).parts))
    base_bytes = sum(source.stat().st_size for source, _, frozen in files if frozen and not frozen.exists())
    plugins = {plugin for spec, _ in jobs for plugin in spec["plugins"]}
    costs = {}
    for plugin in plugins:
        source, receipt, symbols, _ = archives[plugin]
        with zipfile.ZipFile(source) as bundle:
            payload = sum(member.file_size + 4096 for member in bundle.infolist())
        if thin:
            costs[plugin] = 0 if immutable_plugin_payload(destination / "profile", receipt).exists() else payload
        else:
            costs[plugin] = payload if references else payload + source.stat().st_size + symbols.stat().st_size
    plugin_bytes = sum(costs.values()) if thin else sum(sum(costs[p] for p in spec["plugins"]) for spec, _ in jobs)
    needed = base_bytes + len(jobs) * runtime_bytes + plugin_bytes
    volume = next(path for path in (destination, *destination.parents) if path.exists())
    free = shutil.disk_usage(volume).free
    print(f"Profile storage: up to {needed / 2**30:.2f} GiB of copied files, {free / 2**30:.2f} GiB free", flush=True)
    if needed > free:
        raise OSError(f"Insufficient space on {volume}: need {needed:,} bytes, have {free:,} bytes")


def verify_profile(profile, spec, revision, archives, keep_constructor):
    manifest = load_json(profile / "profile.json")
    storage = manifest.get("artifactStorage", "copies")
    if storage not in {"copies", "immutable-release-references"}:
        raise ValueError(f"Unknown artifact storage policy in {profile}")
    references = storage == "immutable-release-references"
    payload_storage = manifest.get("payloadStorage", "copies")
    if payload_storage not in {"copies", "read-only-private-cache"}:
        raise ValueError(f"Unknown payload storage policy in {profile}")
    if (manifest["id"] != profile_identity(spec, keep_constructor) or manifest["revision"] != revision
            or manifest["campaign"] != spec["campaign"] or manifest["keepConstructor"] != keep_constructor
            or manifest["gameBuild"] != GAME_BUILD or manifest["sml"] != SML_VERSION
            or manifest["user"] != "user" or manifest["saves"] != "user/Saved/SaveGames"
            or manifest["log"] != "logs/FactoryGame.log"
            or (profile / "Play.cmd").read_text(encoding="ascii") != launcher(spec["campaign"], keep_constructor)):
        raise ValueError(f"Wrong manifest or launch flags in {profile}")
    mods = profile / "game/FactoryGame/Mods"
    expected = set(spec["plugins"])
    if set(manifest["plugins"]) != expected or {path.name for path in mods.iterdir()} != expected | {"SML"}:
        raise ValueError(f"Wrong plugin set in {profile}")
    directories = ["user", "user/Saved/SaveGames", "logs"]
    if not references:
        directories += ["archives", "symbols"]
    for relative in directories:
        directory = profile / relative
        if not directory.is_dir() or directory.resolve() != directory.absolute():
            raise ValueError(f"Missing isolated path {directory}")
    if payload_storage == "read-only-private-cache":
        runtime_cache = immutable_runtime_root(profile.parent)
        for cached in runtime_cache.rglob("*"):
            if not cached.is_file():
                continue
            installed = profile / "game" / cached.relative_to(runtime_cache)
            if installed.stat().st_mode & stat.S_IWRITE or not installed.samefile(cached):
                raise ValueError(f"Runtime file does not use the immutable private cache: {installed}")
        base = profile.parent.parent / "_read-only-base-content"
        for cached in base.iterdir():
            if not cached.is_file() or cached.suffix.lower() not in {".pak", ".ucas", ".utoc", ".sig"}:
                continue
            installed = profile / "game/FactoryGame/Content/Paks" / cached.name
            if installed.stat().st_mode & stat.S_IWRITE or not installed.samefile(cached):
                raise ValueError(f"Base game container does not use the immutable private cache: {installed}")
    for plugin in sorted(expected):
        source, receipt, symbol, symbol_hash = archives[plugin]
        record = manifest["plugins"][plugin]
        if record != artifact_record(profile, source, receipt, symbol, symbol_hash, references):
            raise ValueError(f"Unexpected archive or symbol reference for {plugin} in {profile}")
        frozen = profile / record["archive"]
        private_symbol = profile / record["symbols"]
        if references and (
                frozen.resolve(strict=True) != source.resolve(strict=True)
                or private_symbol.resolve(strict=True) != symbol.resolve(strict=True)
                or (frozen.stat().st_mode | private_symbol.stat().st_mode) & stat.S_IWRITE):
            raise ValueError(f"Shared artifacts for {plugin} must refer directly to the read-only release files")
        if (sha256(frozen) != receipt["sha256"] or sha256(private_symbol) != symbol_hash
                or (not references and (frozen.samefile(source) or private_symbol.samefile(symbol)))):
            raise ValueError(f"Wrong version, archive or symbols for {plugin} in {profile}")
        actual = {p.relative_to(mods).as_posix(): sha256(p) for p in (mods / plugin).rglob("*") if p.is_file()}
        if actual != receipt["payload"]:
            raise ValueError(f"Extracted payload does not match {plugin} receipt in {profile}")
        if payload_storage == "read-only-private-cache":
            cached = immutable_plugin_payload(profile, receipt)
            for name in actual:
                installed = mods / name
                if installed.stat().st_mode & stat.S_IWRITE or not installed.samefile(cached / name):
                    raise ValueError(f"Mod payload does not use the immutable private cache: {installed}")


def freeze(profile, spec, revision, archives, runtime, keep_constructor=False, references=False, thin=False):
    destination = profile
    profile = profile.with_name(profile.name + ".pending")
    profile.mkdir(parents=True, exist_ok=False)
    game = profile / "game"
    copy_runtime(game, *runtime)
    mods = game / "FactoryGame/Mods"
    if not references:
        (profile / "archives").mkdir()
        (profile / "symbols").mkdir()
    releases = {}
    for plugin in spec["plugins"]:
        source, receipt, symbol, symbol_hash = archives[plugin]
        record = artifact_record(profile, source, receipt, symbol, symbol_hash, references)
        frozen = profile / record["archive"]
        if not references:
            shutil.copyfile(source, frozen)
            shutil.copyfile(symbol, profile / record["symbols"])
        if thin:
            link_mod_payload(profile, mods, frozen, receipt)
        else:
            with zipfile.ZipFile(frozen) as bundle:
                bundle.extractall(mods)
        releases[plugin] = record
    (profile / "user/Saved/SaveGames").mkdir(parents=True)
    (profile / "logs").mkdir()
    campaign = spec["campaign"]
    json_file(profile / "profile.json", {
        "id": profile_identity(spec, keep_constructor), "revision": revision, "campaign": campaign,
        "plugins": releases, "gameBuild": GAME_BUILD, "sml": SML_VERSION,
        "user": "user", "saves": "user/Saved/SaveGames", "log": "logs/FactoryGame.log",
        "playerVerification": "pending", "keepConstructor": keep_constructor,
        "artifactStorage": "immutable-release-references" if references else "copies",
        "payloadStorage": "read-only-private-cache" if thin else "copies",
    })
    (profile / "Play.cmd").write_text(launcher(campaign, keep_constructor), encoding="ascii")
    verify_profile(profile, spec, revision, archives, keep_constructor)
    profile.rename(destination)
    print(destination, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("id")
    parser.add_argument("revision")
    parser.add_argument("archives", type=Path, nargs="*")
    parser.add_argument("--report", type=Path)
    parser.add_argument("--base", type=Path, default=REFERENCE)
    parser.add_argument("--keep-constructor", action="store_true")
    parser.add_argument("--verify-only", action="store_true", help="Check existing private profiles against the selected archives")
    parser.add_argument("--reuse-verified", action="store_true",
                        help="Verify already staged profiles and create only the missing profiles")
    parser.add_argument("--reference-artifacts", action="store_true",
                        help="Reference the hashed read-only release ZIPs and symbols rather than copying them")
    parser.add_argument("--thin", action="store_true",
                        help="Share verified read-only game, SML and mod files. Keep each profile's mutable files private.")
    parser.add_argument("--profiles-root", type=Path, default=OUTPUT / "profiles")
    parser.add_argument("--extra-profiles-root", type=Path, action="append", default=[],
                        help="Additional locations to search when verifying existing profiles")
    args = parser.parse_args()
    if args.thin and not args.reference_artifacts:
        parser.error("--thin requires --reference-artifacts")
    if not re.fullmatch(r"[A-Za-z0-9.-]+", args.revision) or args.revision in {".", ".."}:
        parser.error("Invalid profile revision")
    stages = load_json(MODULAR / "Sol-Handoff/stages.json")
    specs = {spec["id"]: spec for stage in stages for spec in stage["profiles"]}
    report = load_json(args.report) if args.report else None
    if args.id == "all":
        if not report or args.archives or args.keep_constructor:
            parser.error("Use all with a compatibility report")
        jobs = [(spec, False) for spec in specs.values()] + [(specs["overtime-on"], True)]
    else:
        if args.id not in specs:
            parser.error("Unknown stage profile ID")
        spec = specs[args.id]
        if args.keep_constructor and spec["campaign"] != "Highwater":
            parser.error("The Constructor option requires the Highwater campaign")
        jobs = [(spec, args.keep_constructor)]
    paths = args.archives or [Path(row["archive"]) for row in (report or {}).get("packages", [])]
    archives = preflight_archives(paths, report)
    if not report and set(archives) != set(jobs[0][0]["plugins"]):
        parser.error("Archive plugin set differs from the stage profile")
    profiles_root = args.profiles_root.resolve()
    destinations = [profiles_root / f"{profile_identity(spec, keep)}-{args.revision}"
                    for spec, keep in jobs]
    if args.verify_only:
        saved_roots = set()
        for path, (spec, keep) in zip(destinations, jobs):
            candidates = [candidate for candidate in
                          [path, *(root.resolve() / path.name for root in args.extra_profiles_root)] if candidate.is_dir()]
            if len(candidates) != 1:
                raise ValueError(f"Expected one verified location for {path.name}. Found {len(candidates)}")
            path, = candidates
            verify_profile(path, spec, args.revision, archives, keep)
            saves = (path / "user/Saved/SaveGames").resolve(strict=True)
            if saves in saved_roots:
                raise ValueError(f"Duplicate save directory: {saves}")
            saved_roots.add(saves)
            print(f"Verified {path}", flush=True)
        return
    base_cache = profiles_root.parent / "_read-only-base-content"
    runtime = preflight_runtime(args.base, base_cache, immutable_runtime_root(profiles_root) if args.thin else None)
    pending = []
    for path, (spec, keep) in zip(destinations, jobs):
        if args.reuse_verified and path.is_dir():
            verify_profile(path, spec, args.revision, archives, keep)
            print(f"Reused {path}", flush=True)
            continue
        if path.exists() or path.with_name(path.name + ".pending").exists():
            raise FileExistsError(f"A requested profile or its staging directory already exists: {path}")
        pending.append((path, spec, keep))
    require_profile_space(profiles_root, [(spec, keep) for _, spec, keep in pending], archives, runtime,
                          args.reference_artifacts, args.thin)
    if args.reference_artifacts:
        protect_artifacts(archives, profiles_root)
    profiles_root.mkdir(parents=True, exist_ok=True)
    for path, spec, keep in pending:
        freeze(path, spec, args.revision, archives, runtime, keep, args.reference_artifacts, args.thin)


if __name__ == "__main__":
    main()
