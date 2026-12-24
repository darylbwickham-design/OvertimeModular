"""Package the current private Highwater Steam build from fresh staging outputs."""

from pathlib import Path
import subprocess
import sys

tools = Path(__file__).resolve().parents[2] / "Tools"
subprocess.run([sys.executable, "-B", str(tools / "steam_build.py"), "Highwater", "package"], check=True)
