"""Freeze a named private profile from the exact supplied Steam archives."""

from pathlib import Path
import subprocess
import sys

tool = Path(__file__).resolve().parents[2] / "Tools/steam_profile.py"
subprocess.run([sys.executable, "-B", str(tool), *sys.argv[1:]], check=True)
