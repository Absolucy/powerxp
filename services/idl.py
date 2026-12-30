"""Generate XP's service control RPC interface for both services and advapi32."""
import fcntl
import os
import re
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "tools"))
from midl import generated_stub
from sources import publish

XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
SC = XP / "base/screg/sc"


def winpath(p: Path) -> str:
	return "Z:" + str(p).replace("/", "\\")


def generate() -> Path:
	gen = HERE / "gen"
	raw = gen / "midl"
	raw.mkdir(parents=True, exist_ok=True)
	with (gen / ".idl.lock").open("a") as lock:
		fcntl.flock(lock, fcntl.LOCK_EX)
		inputs = [SC / name for name in ("svcctl.idl", "svcctl.acf", "imports.idl", "inc/imports.h")]
		inputs.extend([XP / "public/sdk/inc" / name for name in ("windef.h", "winsvc.h")])
		stamp = max(p.stat().st_mtime_ns for p in inputs + [Path(__file__)])
		if not all(p.exists() and p.stat().st_mtime_ns >= stamp for p in
		           (raw / "svcctl.h", raw / "svcctl_s.c", raw / "svcctl_c.c")):
			env = dict(os.environ, DISPLAY="", WINEDEBUG="-all", WINEPATH=winpath(XP / "tools/x86"))
			subprocess.run([
				"wine", str(XP / "tools/x86/midl.exe"), "/env", "win32", "/Os", "/oldnames",
				"/ms_ext", "/c_ext", "/DNTENV", "/D_M_PPC", "/D_PPC_=1", "/DWIN32", "/D_WIN32",
				"/I", "inc", "/I", winpath(XP / "public/sdk/inc"), "/I", winpath(XP / "public/sdk/inc/crt"),
				"/out", winpath(raw), "svcctl.idl",
			], cwd=SC, env=env, check=True)
		publish(raw / "svcctl.h", gen / "svcctl.h")
		for name in ("svcctl_s.c", "svcctl_c.c"):
			text = generated_stub(raw / name)
			# Win32 service IDL uses LP typedefs for MIDL pointer arguments.
			text = re.sub(r"^(\s*)\( LP\w+ +\)(\w+) = 0;", r"\1\2 = 0;", text, flags=re.MULTILINE)
			path = gen / name
			if not path.exists() or path.read_text() != text:
				path.write_text(text)
	return gen


if __name__ == "__main__":
	generate()
