"""Verify the complete private Steam set passed on the command line."""

from pathlib import Path
import subprocess
import sys

tool = Path(__file__).resolve().parents[2] / "Tools/verify_steam_set.py"
subprocess.run([sys.executable, "-B", str(tool), *sys.argv[1:]], check=True)
