#!/usr/bin/env python3
"""Generate XP's lsarpc, efsrpc, pacndr MIDL stubs and lsapmsgs message header."""

from __future__ import annotations

import fcntl
import os
from pathlib import Path
import re
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "tools"))
from midl import generated_stub
from sources import publish

XP = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
LSA_IDL = XP / "ds/security/base/lsa/idl"
PUB_LSA = XP / "ds/published/lsa"
KRB_IDL = XP / "ds/security/protocols/kerberos/idl"
SAM_IDL = XP / "ds/ds/src/sam/idl"
PUB_SAM = XP / "ds/published/ds/sam/idl"
SAM_SRV = XP / "ds/ds/src/sam/server"
DRS_IDL = XP / "ds/ds/src/idl"


def winpath(p: Path) -> str:
	return "Z:" + str(p).replace("/", "\\")


def run_midl(cwd: Path, args: list[str], midl_pass: bool = True) -> None:
	env = dict(os.environ, DISPLAY="", WINEDEBUG="-all", WINEPATH=winpath(XP / "tools/x86"))
	cmd = [
		"wine", str(XP / "tools/x86/midl.exe"),
		"/env", "win32", "/oldnames", "/ms_ext", "/c_ext",
		"/DNTENV", *(["/DMIDL_PASS"] if midl_pass else []), "/D_X86_=1", "/Di386=1", "/DWIN32", "/D_WIN32",
		"/I", winpath(XP / "public/sdk/inc"),
		"/I", winpath(XP / "public/sdk/inc/crt"),
		"/I", winpath(XP / "public/internal/ds/inc"),
		"/I", winpath(XP / "public/internal/base/inc"),
		"/I", winpath(PUB_LSA),
		"/I", winpath(LSA_IDL),
		*args,
	]
	res = subprocess.run(cmd, cwd=cwd, env=env, text=True, capture_output=True)
	if res.returncode != 0:
		print(f"[lsass/idl] MIDL failed in {cwd}:\n{res.stdout}\n{res.stderr}", file=sys.stderr)
		raise subprocess.CalledProcessError(res.returncode, cmd)


def patch_empty_mc_bodies(src: Path, dst: Path) -> None:
	lines = src.read_text(encoding="latin-1").splitlines()
	out: list[str] = []
	for i, line in enumerate(lines):
		if line.strip() == "." and i > 0 and lines[i - 1].strip().startswith("Language="):
			out.append(" ")
		out.append(line)
	dst.write_text("\n".join(out) + "\n", encoding="latin-1")


def _pack_ppc_ndr_client_call2(text: str) -> str:
	"""Pack register-passed params into a contiguous stack array for NdrClientCall2 on PowerPC."""
	pat = re.compile(
		r"(\n[A-Za-z_][A-Za-z0-9_*\s]*?\b[A-Za-z_][A-Za-z0-9_]*\(\s*\n"
		r"(?:[^)]*?\n)?[^)]*\)\s*\n\{\s*\n\s*CLIENT_CALL_RETURN _RetVal;\s*\n\s*"
		r"_RetVal = NdrClientCall2\(\s*\n"
		r"\s*\(\s*PMIDL_STUB_DESC\s*\)\s*&[A-Za-z0-9_]+,\s*\n"
		r"\s*\(PFORMAT_STRING\)\s*&__MIDL_ProcFormatString\.Format\[\d+\],\s*\n"
		r"\s*)\(\s*unsigned char \*\s*\)&([A-Za-z_][A-Za-z0-9_]*)(\);)",
		re.MULTILINE,
	)

	def repl(m: re.Match[str]) -> str:
		head, first_arg, tail = m.group(1), m.group(2), m.group(3)
		sig = head[head.index("(") + 1 : head.index(")")]
		names: list[str] = []
		for part in sig.split(","):
			cleaned = re.sub(r"/\*.*?\*/", "", part).strip()
			if not cleaned or cleaned == "void":
				continue
			tok = re.findall(r"[A-Za-z_][A-Za-z0-9_]*", cleaned)[-1]
			names.append(tok)
		if not names or names[0] != first_arg:
			raise RuntimeError(f"Unexpected NdrClientCall2 parameter list starting with {first_arg}: {names}")
		pack = "ULONG_PTR _PpcArgs[] = { " + ", ".join(f"(ULONG_PTR){n}" for n in names) + " };\n    "
		head = head.replace("CLIENT_CALL_RETURN _RetVal;", f"CLIENT_CALL_RETURN _RetVal;\n    {pack}", 1)
		return f"{head}( unsigned char * )_PpcArgs{tail}"

	return pat.sub(repl, text)


def clean_stub(src: Path) -> str:
	text = generated_stub(src)
	# MIDL /Os emits `( PTYPE )var = 0;` casts on pointer typedefs, and non-static RundownRoutines.
	text = re.sub(r"^(\s*)\(\s*[A-Za-z_][A-Za-z0-9_]*\s+\)([A-Za-z_][A-Za-z0-9_]*) = 0;", r"\1\2 = 0;", text, flags=re.MULTILINE)
	text = re.sub(r"^(?:extern )?const NDR_RUNDOWN RundownRoutines\[", "static const NDR_RUNDOWN RundownRoutines[", text, flags=re.MULTILINE)
	if src.name.endswith("_c.c"):
		text = _pack_ppc_ndr_client_call2(text)
	return text


def generate() -> Path:
	gen = HERE / "gen"
	raw = gen / "midl"
	raw.mkdir(parents=True, exist_ok=True)
	with (gen / ".idl.lock").open("a") as lock:
		fcntl.flock(lock, fcntl.LOCK_EX)

		# 1. lsarpc server & client (/Os for PowerPC calling convention safety)
		lsa_inputs = [
			PUB_LSA / "lsarpc.idl", PUB_LSA / "lsaimp.idl",
			PUB_LSA / "lsasrv.acf", LSA_IDL / "lsacli.acf",
		]
		stamp = max(p.stat().st_mtime_ns for p in lsa_inputs)
		lsa_raw = [raw / n for n in ("lsarpc.h", "lsarpc_s.c", "lsarpc_c.h", "lsarpc_c.c")]
		if not all(p.exists() and p.stat().st_mtime_ns >= stamp for p in lsa_raw):
			print("[lsass/idl] generating lsarpc server stubs...")
			run_midl(LSA_IDL, [
				"/Os", "/acf", winpath(PUB_LSA / "lsasrv.acf"),
				"/client", "none", "/header", "lsarpc.h",
				"/out", winpath(raw), winpath(PUB_LSA / "lsarpc.idl"),
			])
			print("[lsass/idl] generating lsarpc client stubs...")
			run_midl(LSA_IDL, [
				"/Os", "/acf", winpath(LSA_IDL / "lsacli.acf"),
				"/server", "none", "/header", "lsarpc_c.h",
				"/out", winpath(raw), winpath(PUB_LSA / "lsarpc.idl"),
			])

		# 2. efsrpc server
		efs_inputs = [LSA_IDL / n for n in ("efsrpc.idl", "efsrpc.acf", "efsimp.idl", "efsimp.h")]
		efs_stamp = max(p.stat().st_mtime_ns for p in efs_inputs)
		efs_raw = [raw / n for n in ("efsrpc.h", "efsrpc_s.c")]
		if not all(p.exists() and p.stat().st_mtime_ns >= efs_stamp for p in efs_raw):
			print("[lsass/idl] generating efsrpc server stubs...")
			run_midl(LSA_IDL, [
				"/Os", "/char", "unsigned", "/DSECURITY_WIN32",
				"/acf", winpath(LSA_IDL / "efsrpc.acf"),
				"/client", "none", "/header", "efsrpc.h",
				"/out", winpath(raw), "efsrpc.idl",
			])

		# 3. pacndr pickling stubs (for secmisc)
		pac_inputs = [KRB_IDL / n for n in ("pacndr.idl", "pacndr.acf", "pacimp.idl", "pacimp.h", "secimp.idl", "secimp.h")]
		pac_stamp = max(p.stat().st_mtime_ns for p in pac_inputs)
		pac_raw = [raw / n for n in ("pacndr.h", "pacndr_c.c")]
		if not all(p.exists() and p.stat().st_mtime_ns >= pac_stamp for p in pac_raw):
			print("[lsass/idl] generating pacndr pickling stubs...")
			run_midl(KRB_IDL, [
				"/Os", "/DSECURITY_WIN32", "/I", winpath(KRB_IDL), "/I", winpath(XP / "ds/security/inc"),
				"/I", winpath(XP / "ds/security/protocols/kerberos/inc"),
				"/acf", winpath(KRB_IDL / "pacndr.acf"),
				"/header", "pacndr.h",
				"/out", winpath(raw), "pacndr.idl",
			])

		# 4. lsapmsgs.mc -> lsapmsgs.h + lsapmsgs.rc
		mc_src = LSA_IDL / "lsapmsgs.mc"
		mc_dir = gen / "mc"
		mc_dir.mkdir(parents=True, exist_ok=True)
		if not (mc_dir / "lsapmsgs.h").exists() or (mc_dir / "lsapmsgs.h").stat().st_mtime_ns < mc_src.stat().st_mtime_ns:
			print("[lsass/idl] generating lsapmsgs.h...")
			patched_mc = mc_dir / "lsapmsgs.mc"
			patch_empty_mc_bodies(mc_src, patched_mc)
			subprocess.run(
				["x86_64-w64-mingw32-windmc", "-h", str(mc_dir), "-r", str(mc_dir), str(patched_mc)],
				check=True,
			)

		# 5. samrpc server & client (/Os for PowerPC calling convention safety)
		sam_inputs = [
			PUB_SAM / "samrpc.idl", PUB_SAM / "samimp.idl",
			PUB_SAM / "samsrv.acf", SAM_IDL / "samcli.acf",
		]
		sam_stamp = max(p.stat().st_mtime_ns for p in sam_inputs)
		sam_raw = [raw / n for n in ("samrpc.h", "samrpc_s.c", "samrpc_c.h", "samrpc_c.c")]
		if not all(p.exists() and p.stat().st_mtime_ns >= sam_stamp for p in sam_raw):
			print("[lsass/idl] generating samrpc server stubs...")
			run_midl(SAM_IDL, [
				"/Os", "/I", winpath(PUB_SAM),
				"/acf", winpath(PUB_SAM / "samsrv.acf"),
				"/client", "none", "/header", "samrpc.h",
				"/out", winpath(raw), winpath(PUB_SAM / "samrpc.idl"),
			], midl_pass=False)
			print("[lsass/idl] generating samrpc client stubs...")
			run_midl(SAM_IDL, [
				"/Os", "/I", winpath(PUB_SAM),
				"/acf", winpath(SAM_IDL / "samcli.acf"),
				"/server", "none", "/header", "samrpc_c.h",
				"/out", winpath(raw), winpath(PUB_SAM / "samrpc.idl"),
			], midl_pass=False)

		# 6. sampmsgs.mc -> sam_mc/sampmsgs.h + sam_mc/sampmsgs.rc (separate dir for MSG00001.bin)
		sam_mc_src = SAM_SRV / "sampmsgs.mc"
		sam_mc_dir = gen / "sam_mc"
		sam_mc_dir.mkdir(parents=True, exist_ok=True)
		if not (sam_mc_dir / "sampmsgs.h").exists() or (sam_mc_dir / "sampmsgs.h").stat().st_mtime_ns < sam_mc_src.stat().st_mtime_ns:
			print("[lsass/idl] generating sampmsgs.h...")
			patched_sam_mc = sam_mc_dir / "sampmsgs.mc"
			patch_empty_mc_bodies(sam_mc_src, patched_sam_mc)
			subprocess.run(
				["x86_64-w64-mingw32-windmc", "-h", str(sam_mc_dir), "-r", str(sam_mc_dir), str(patched_sam_mc)],
				check=True,
			)
		# Placeholder MOF binary referenced by sam_rev.rc (WMI MOF data unused on PowerXP)
		bmf = sam_mc_dir / "samsrv.bmf"
		if not bmf.exists():
			bmf.write_bytes(b"\x00\x00\x00\x00")

		# 7. mdcodes.mc -> md_mc/mdcodes.h (included by samsrv dslayer.c / gclookup.c)
		md_mc_src = DRS_IDL / "mdcodes.mc"
		md_mc_dir = gen / "md_mc"
		md_mc_dir.mkdir(parents=True, exist_ok=True)
		if not (md_mc_dir / "mdcodes.h").exists() or (md_mc_dir / "mdcodes.h").stat().st_mtime_ns < md_mc_src.stat().st_mtime_ns:
			print("[lsass/idl] generating mdcodes.h...")
			env = dict(os.environ, DISPLAY="", WINEDEBUG="-all")
			subprocess.run(
				["wine", str(XP / "tools/x86/mc.exe"), "-h", winpath(md_mc_dir), "-r", winpath(md_mc_dir), winpath(md_mc_src)],
				env=env,
				check=True,
			)

		# 8. drs.h (needed by ntdsa/include/mappings.h included by samsrv)
		drs_inputs = [DRS_IDL / "drs.idl", DRS_IDL / "drs.acf", DRS_IDL / "ntdsimp.idl"]
		drs_stamp = max(p.stat().st_mtime_ns for p in drs_inputs)
		if not (raw / "drs.h").exists() or (raw / "drs.h").stat().st_mtime_ns < drs_stamp:
			print("[lsass/idl] generating drs.h...")
			run_midl(DRS_IDL, [
				"/Os", "/DINCL_32=", "/DNT", "/DRPC_NO_WINDOWS_H",
				"/I", winpath(XP / "ds/ds/src/inc"),
				"/I", winpath(XP / "ds/ds/src/ntdsa/include"),
				"/client", "none", "/server", "none", "/header", "drs.h",
				"/out", winpath(raw), "drs.idl",
			])

		# Publish cleaned headers & C stubs to gen/
		for hdr in ("lsarpc.h", "lsarpc_c.h", "efsrpc.h", "pacndr.h", "samrpc.h", "samrpc_c.h", "drs.h"):
			publish(raw / hdr, gen / hdr)
		publish(mc_dir / "lsapmsgs.h", gen / "lsapmsgs.h")
		publish(sam_mc_dir / "sampmsgs.h", gen / "sampmsgs.h")
		publish(md_mc_dir / "mdcodes.h", gen / "mdcodes.h")
		for stub in ("lsarpc_s.c", "lsarpc_c.c", "efsrpc_s.c", "pacndr_c.c", "pacndr_s.c", "samrpc_s.c", "samrpc_c.c"):
			src = raw / stub
			if src.exists():
				text = clean_stub(src)
				dst = gen / stub
				if not dst.exists() or dst.read_text() != text:
					dst.write_text(text)

	return gen


if __name__ == "__main__":
	out = generate()
	print(f"[lsass/idl] OK -> {out}")
