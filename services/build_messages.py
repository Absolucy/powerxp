#!/usr/bin/env python3
"""Build XP message-table DLLs used by the default Event Log sources."""
import argparse
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "ie"))
from ie_common import LLVM_BIN, OUT_DIR, XP_ROOT, compile_mc

SDK = XP_ROOT / "public/sdk/inc"
# els.dll supplies log display names here. MMC and the Event Viewer COM
# server are separate components and this build only links the resources.
TABLES = (
	("netevent", "net/netevent", "netevent.mc", "event.rc"),
	("msaudite", "base/seaudit/msaudite", "msaudite.mc", "audit.rc"),
	("msobjs", "base/seaudit/msobjs", "msobjs.mc", "audit.rc"),
	("els", "admin/snapin/eventlog/src", "lognames.mc", "resource.rc"),
)


def build(clean: bool) -> None:
	OUT_DIR.mkdir(exist_ok=True)
	for name, directory, messages, resources in TABLES:
		src = XP_ROOT / directory
		out = OUT_DIR / f"{name}.dll"
		# mc.exe generates MSG00001.bin for each English catalog.
		work = HERE / "gen/messages" / name
		inputs = [
			Path(__file__), src / messages, SDK / "common.ver", SDK / "ntverp.h",
			*(p for p in src.iterdir() if p.suffix in (".rc", ".bmp", ".ico", ".h")),
		]
		if not clean and out.is_file() and out.stat().st_mtime_ns >= max(p.stat().st_mtime_ns for p in inputs):
			continue
		# XP mc.exe accepts the shared 'None' severity/facility identifiers
		# and all the original event message bodies without source edits.
		compile_mc(src / messages, work, ["-U"])
		print(f"[messages] {out.name}")
		subprocess.run([
			LLVM_BIN / "llvm-rc", "/c", "1252", "/I.", f"/I{src}", f"/I{SDK}",
			"/fo", f"{name}.res", src / resources,
		], cwd=work, check=True)
		subprocess.run([
			LLVM_BIN / "lld-link", "/machine:ppc", "/subsystem:windows,5.01", "/version:5.01",
			"/dll", "/noentry", "/nodefaultlib", "/noimplib", f"/out:{out}", f"{name}.res",
		], cwd=work, check=True)


if __name__ == "__main__":
	parser = argparse.ArgumentParser(description=__doc__)
	parser.add_argument("--clean", action="store_true", help="Regenerate all message tables")
	build(parser.parse_args().clean)
