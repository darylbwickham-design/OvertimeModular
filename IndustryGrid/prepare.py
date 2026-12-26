"""Copy the 8.7.11 test environment and install verified Highwater and Industry archives."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import stat
import tempfile
import zipfile

ROOT = Path(__file__).resolve().parent
BASE = ROOT.parent / "HWPlayQA/Extended/SwapQA"
ORIGINAL = BASE / "Overtime-Modular-8.7.11-dev-Steam.verification.json"
MODS = Path("FactoryGame/Mods")
INDUSTRY = "FactoryIndustry"
CAMPAIGN = "Highwater"
CAMPAIGN_VERSION = "8.7.13-dev"
VERSIONS = {"early": "0.4.4-dev", "full": "0.4.5-dev"}


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def read(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def record(path, data):
    with path.open("x", encoding="utf-8") as out:
        json.dump(data, out, indent=2, sort_keys=True)
        out.write("\n")


def snapshot(profile, base, resume=False, qa=False):
    # A new snapshot starts from SwapQA for either test, never from a live test profile.
    source = BASE / "game"
    game = profile / "game"
    game.mkdir(parents=True, exist_ok=resume)
    skipped = {MODS / INDUSTRY, MODS / CAMPAIGN}
    if qa:
        skipped.add(MODS / "LivestreamIntegration")
    for folder, dirs, files in os.walk(source):
        rel = Path(folder).relative_to(source)
        dirs[:] = [d for d in dirs if d != "Saved" and rel / d not in skipped]
        for name in files:
            src, dst = source / rel / name, game / rel / name
            dst.parent.mkdir(parents=True, exist_ok=True)
            if resume and dst.exists():
                if not src.samefile(dst) and digest(src) != digest(dst):
                    raise ValueError(f"Interrupted copy differs from original: {dst}")
                continue
            if rel == Path("FactoryGame/Content/Paks") and not src.stat().st_mode & stat.S_IWRITE:
                os.link(src, dst)
            else:
                shutil.copyfile(src, dst)
    for name, expected in base["payload"].items():
        if not name.startswith((INDUSTRY + "/", CAMPAIGN + "/")) and digest(game / MODS / name) != expected:
            raise ValueError(f"Copied campaign file differs from 8.7.11: {name}")

    saved = BASE / "play/Saved"
    copies = {}
    for folder in (() if qa else ("SaveGames", "Config/Windows")):
        for src in (saved / folder).rglob("*"):
            if not src.is_file():
                continue
            rel = src.relative_to(saved)
            dst = profile / "play/Saved" / rel
            dst.parent.mkdir(parents=True, exist_ok=True)
            if not (resume and dst.exists()):
                shutil.copy2(src, dst)
            copies[rel.as_posix()] = digest(dst)
            if copies[rel.as_posix()] != digest(src) or dst.samefile(src):
                raise ValueError(f"Player file changed during copy: {rel}")
    record(profile / "snapshot.json", {"campaignReceipt": digest(ORIGINAL), "copies": copies})
    print(f"Created isolated {'QA' if qa else 'play'} profile in {profile}.", flush=True)


def extract_verified(staging, base, plugin, version):
    stage = ROOT.parent / "output/Sol-Steam" / f"{plugin}-{version}"
    release = read(stage / "verification.json")
    archive = stage / f"{plugin}-{version}-Steam.zip"
    if (release["plugin"] != plugin or release["version"] != version
            or release["gameBuild"] != base["gameBuild"] or release["sml"] != base["sml"]
            or release["archive"] != archive.name or release["sha256"] != digest(archive)):
        raise ValueError(f"Wrong or unverified archive for {plugin}")
    expected = {name for name in base["payload"] if name.startswith(plugin + "/")}
    with zipfile.ZipFile(archive) as bundle:
        if (set(release["payload"]) != expected or set(bundle.namelist()) != expected
                or len(bundle.infolist()) != len(expected)):
            raise ValueError(f"Unexpected package layout for {plugin}")
        for name in sorted(expected):
            extracted = Path(bundle.extract(name, staging))
            if digest(extracted) != release["payload"][name]:
                raise ValueError(f"File failed verification: {name}")
    print(f"Verified {archive.name}", flush=True)
    return release


def install(profile, base, version):
    if read(profile / "snapshot.json")["campaignReceipt"] != digest(ORIGINAL):
        raise ValueError("Campaign receipt has changed since this profile was created.")
    mods = profile / "game" / MODS
    if (mods / INDUSTRY).exists() or (profile / "installed.json").exists():
        raise FileExistsError(f"Refusing to replace installed playtest: {profile}")
    with tempfile.TemporaryDirectory(dir=profile) as staging:
        highwater = extract_verified(staging, base, CAMPAIGN, CAMPAIGN_VERSION)
        industry = extract_verified(staging, base, INDUSTRY, version)
        if (mods / CAMPAIGN).exists():
            # Initial snapshots included a private copy of 8.7.11. Keep it outside Mods.
            old = (mods / CAMPAIGN).resolve()
            if old != mods / CAMPAIGN or not old.is_relative_to(ROOT):
                raise ValueError("Unexpected campaign location")
            old.rename(profile / "Highwater-8.7.11-backup")
        for plugin in (CAMPAIGN, INDUSTRY):
            (Path(staging) / plugin).rename(mods / plugin)
    record(profile / "installed.json", {
        "campaign": highwater["archive"], "campaignSHA256": highwater["sha256"],
        "industry": industry["archive"], "industrySHA256": industry["sha256"],
        "payload": {**base["payload"], **highwater["payload"], **industry["payload"]},
    })
    print(f"Installed both plugins in {profile}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("profile", choices=VERSIONS)
    parser.add_argument("--resume", action="store_true", help="Complete a partial snapshot")
    parser.add_argument("--install", action="store_true", help="Install the matching verified package")
    args = parser.parse_args()
    target = ROOT / ("tiers" if args.profile == "early" else args.profile)
    original = read(ORIGINAL)
    if not target.exists() or (args.resume and not (target / "snapshot.json").exists()):
        snapshot(target, original, args.resume)
    if args.install:
        install(target, original, VERSIONS[args.profile])
    elif not (target / "snapshot.json").is_file():
        raise ValueError(f"Incomplete playtest snapshot: {target}")
