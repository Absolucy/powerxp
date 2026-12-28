#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC kernel networking stack: ndis.sys, tdi.sys, tcpip.sys, afd.sys, gmacdrv.sys."""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from sources import publish, stage_component

NET_DIR = Path(__file__).resolve().parent
HARNESS_DIR = NET_DIR.parent
DRV_DIR = HARNESS_DIR / "drivers"
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
MACINTOSH_DIR = Path("/home/lucy/Code/random-bs/maciNTosh")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

DRV_INC = DRV_DIR / "inc"
NET_INC = NET_DIR / "gen/inc"
DDK = OUT_DIR / "components/driver-headers/public"
NET_OBJ = NET_DIR / "obj"

COMMON_C_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
	"-DLANGUAGE_C",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Werror=jump-seh-finally",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-microsoft-enum-forward-reference",
	"-Wno-visibility",
	"-Wno-gnu-folding-constant",
	"-Wno-comment",
	"-Wno-dangling-else",
	"-Wno-invalid-token-paste",
	"-Wno-multichar",
]

NDIS_SOURCES = [
	"ndis.c",
	"data.c",
	"cdata.c",
	"init.c",
	"initpnp.c",
	"common.c",
	"minint.c",
	"ndis_co.c",
	"requestm.c",
	"sendm.c",
	"minisub.c",
	"protocol.c",
	"mac.c",
	"miniport.c",
	"config.c",
	"timer.c",
	"configm.c",
	"bus.c",
	"timerm.c",
	"efilter.c",
	"ffilter.c",
	"tfilter.c",
	"nfilter.c",
	"afilter.c",
	"ndispnp.c",
	"ndispwr.c",
	"ndiswmi.c",
	"verify.c",
	"fsbpool.c",
	"dma.c",
	"debug.c",
	"ndissd.c",
]

TDI_SOURCES = [
	"cxport.c",
	"tdi.c",
	"tdipnp.c",
]

TCPIP_COMMON_SOURCES = [
	"dbgmsg.c",
	"fsbpool.c",
	"mdlpool.c",
	"pplasl.c",
]

TCPIP_IPV4_SOURCES = [
	"arp.c",
	"debug.c",
	"ftrie.c",
	"icmp.c",
	"igmp.c",
	"info.c",
	"init.c",
	"iploop.c",
	"iprcv.c",
	"iproute.c",
	"ipstatus.c",
	"ipxmit.c",
	"lookup.c",
	"mcastfwd.c",
	"mcastini.c",
	"mcastioc.c",
	"mcastmfe.c",
	"mcasttmr.c",
	"ntip.c",
	"ntirp.c",
	"ntreg.c",
	"strie.c",
	"trie.c",
]

TCPIP_TCP_SOURCES = [
	"addr.c",
	"dgram.c",
	"info.c",
	"init.c",
	"ntautodl.c",
	"ntdisp.c",
	"ntinit.c",
	"pnp.c",
	"raw.c",
	"secfltr.c",
	"tcb.c",
	"tcpconn.c",
	"tcpdeb.c",
	"tcpdeliv.c",
	"tcprcv.c",
	"tcpsend.c",
	"tlcommon.c",
	"udp.c",
]

AFD_SOURCES = [
	"accept.c",
	"afddata.c",
	"bind.c",
	"blkconn.c",
	"blkendp.c",
	"buffer.c",
	"close.c",
	"connect.c",
	"create.c",
	"disconn.c",
	"dispatch.c",
	"eventsel.c",
	"fastio.c",
	"group.c",
	"init.c",
	"listen.c",
	"misc.c",
	"pnp.c",
	"poll.c",
	"receive.c",
	"recvdg.c",
	"recvvc.c",
	"send.c",
	"tpackets.c",
	"san.c",
]

GMAC_SOURCES = [
	"gmac_ndis.c",
	"gmac_hw.c",
]

def is_stale(out_path: Path, inputs: list[Path]) -> bool:
	if not out_path.exists() or out_path.stat().st_size == 0:
		return True
	out_mtime = out_path.stat().st_mtime
	return any(p.exists() and p.stat().st_mtime > out_mtime for p in inputs)


def net_input(layer: Path, original: Path) -> Path:
	if original.is_relative_to(MACINTOSH_DIR):
		candidate = layer / "@macintosh" / original.relative_to(MACINTOSH_DIR)
	else:
		candidate = layer / original.relative_to(XP_ROOT)
	return candidate if candidate.is_file() else original


def prepare_overlays() -> Path:
	layer = stage_component(HARNESS_DIR, XP_ROOT, "net-drivers")
	for name in ("ndismain", "ndisprot", "ndismac", "ndismini", "ndisco"):
		rel = f"net/published/inc/{name}.w"
		publish(net_input(layer, XP_ROOT / rel), NET_INC / f"{name}.h")
	for name in ("ntosp.h", "crypto/rc4.h"):
		publish(layer / "inc" / name, NET_INC / name)
	for name in ("cprotos.h", "precomp.h"):
		publish(layer / "net/ndis/sys" / name, NET_INC / "ndis" / name)
	for name in ("tlcommon.h", "dgram.h"):
		publish(layer / "net/tcpip/driver/tcp" / name, NET_INC / "tcpip_tcp" / name)
	publish(layer / "net/tcpip/driver/ipv4/arp.h", NET_INC / "arp.h")
	return layer


def net_include_flags(extra: list[Path]) -> list[str]:
	dirs = [
		NET_INC,
		DDK / "ddk/inc",
		DDK / "ifskit/inc",
		DRV_INC,
		GEN_DIR / "inc",
		GEN_DIR / "bugcodes",
		GEN_DIR / "ntiologc",
		*extra,
		SRC_DIR / "base/inc",
		SRC_DIR / "public/internal/base/inc",
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "net/inc",
		XP_ROOT / "public/internal/drivers/inc",
		XP_ROOT / "public/internal/ds/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc/wdm",
	]
	return [f"-I{d}" for d in dirs]


def compile_c(src: Path, obj: Path, extra_flags: list[str], force: bool = False) -> tuple[Path, int, str]:
	obj.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(obj, [src, DRV_INC / "ntdef.h", OUT_DIR / "components/net-drivers.layers", *DDK.rglob("*.h"), *NET_INC.rglob("*.h")]):
		return obj, 0, ""
	cmd = [str(CLANG), *COMMON_C_FLAGS, *extra_flags, "-c", str(src), "-o", str(obj)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	return obj, res.returncode, res.stderr


def compile_rc(rc_in: Path, res_out: Path, extra_inc: list[Path], force: bool = False) -> None:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(res_out, [rc_in]):
		return
	inc_dirs = [
		*extra_inc,
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "net/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
	]
	cmd = [
		str(LLVM_RC),
		"/C",
		"1252",
		*[f"/I{d}" for d in inc_dirs],
		"/D_PPC_=1",
		"/DPPC=1",
		"/DWINNT=1",
		"/U_WIN64",
		f"/FO{res_out}",
		str(rc_in),
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.returncode != 0:
		raise RuntimeError(f"llvm-rc failed for {rc_in}:\n{res.stdout}\n{res.stderr}")


def preprocess_def(src_def: Path, dst_def: Path, defines: list[str]) -> None:
	dst_def.parent.mkdir(parents=True, exist_ok=True)
	if not is_stale(dst_def, [src_def, Path(__file__)]):
		return
	cmd = [str(CLANG), "-E", "-P", "-x", "c", *defines, str(src_def)]
	res = subprocess.run(cmd, text=True, capture_output=True, check=True)
	dst_def.write_text(res.stdout)


def link_driver(
	out_sys: Path,
	objs: list[Path],
	libs: list[Path],
	extra_link: list[str] | None = None,
) -> None:
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/base:0x10000",
		"/section:INIT,erd",
		*(extra_link or []),
		f"/out:{out_sys}",
		*[str(o) for o in objs],
		*[str(l) for l in libs],
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout, end="")
	if res.stderr:
		print(res.stderr, end="", file=sys.stderr)
	if res.returncode != 0:
		raise RuntimeError(f"lld-link failed for {out_sys.name} (rc={res.returncode})")
	print(f"[link] OK {out_sys} ({out_sys.stat().st_size:,} bytes)")


def read_exports(pe_path: Path) -> set[str]:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(pe_path)], text=True, capture_output=True, check=True)
	exports: set[str] = set()
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name: "):
			exports.add(s[6:].strip())
	return exports


def verify_driver(sys_path: Path, export_tables: dict[str, set[str]]) -> None:
	res = subprocess.run(
		[str(LLVM_READOBJ), "--file-headers", "--sections", "--coff-imports", str(sys_path)],
		text=True,
		capture_output=True,
		check=True,
	)
	text = res.stdout
	for needle in (
		"Machine: IMAGE_FILE_MACHINE_POWERPC (0x1F0)",
		"SectionAlignment: 4096",
		"Subsystem: IMAGE_SUBSYSTEM_NATIVE",
	):
		if needle not in text:
			raise RuntimeError(f"{sys_path.name}: missing expected header '{needle}'")

	cur_dll: str | None = None
	missing: list[str] = []
	total = 0
	for line in text.splitlines():
		s = line.strip()
		if s.startswith("Name: ") and "." in s:
			cur_dll = s[6:].strip().lower()
		elif s.startswith("Symbol: "):
			sym = s[8:].split("(", 1)[0].strip()
			total += 1
			if cur_dll in export_tables and sym not in export_tables[cur_dll]:
				missing.append(f"{cur_dll}!{sym}")
	if missing:
		raise RuntimeError(f"{sys_path.name}: unresolved imports: {missing}")
	print(f"[verify] {sys_path.name}: {total}/{total} imports verified, PPC PE, SectionAlignment=4096")


def build_one(
	name: str,
	sources: list[tuple[Path, list[str]]],
	rc_in: Path | None,
	rc_inc: list[Path],
	intrin_obj: Path,
	force: bool,
	extra_libs: list[Path] | None = None,
	extra_link: list[str] | None = None,
) -> Path:
	obj_dir = NET_OBJ / name
	obj_dir.mkdir(parents=True, exist_ok=True)
	tasks = []
	for idx, (src, flags) in enumerate(sources):
		# Avoid filename collisions across subdirs (e.g. ipv4/init.c vs tcp/init.c).
		tag = f"{src.parent.name}_{src.stem}" if len(sources) > 10 else src.stem
		obj = obj_dir / f"{tag}.obj"
		tasks.append((src, obj, flags))

	objs: list[Path] = []
	failures: list[tuple[Path, str]] = []
	with ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as pool:
		futs = [pool.submit(compile_c, s, o, fl, force) for s, o, fl in tasks]
		for (s, o, _), fut in zip(tasks, futs):
			_, rc, err = fut.result()
			if rc != 0:
				failures.append((s, err))
			else:
				objs.append(o)
	if failures:
		print(f"[{name}] {len(failures)} compile failure(s):", file=sys.stderr)
		for s, err in failures:
			errs = [ln for ln in err.splitlines() if ": error:" in ln or ": fatal error:" in ln]
			print(f"--- {s.name} ({len(errs)} err) ---", file=sys.stderr)
			for ln in errs[:8]:
				print(ln, file=sys.stderr)
		raise RuntimeError(f"{name}: compilation failed")
	print(f"[{name}] compiled {len(objs)}/{len(tasks)} objects")

	if rc_in is not None:
		res_out = obj_dir / f"{name}.res"
		compile_rc(rc_in, res_out, rc_inc, force=force)
		objs.append(res_out)

	objs.append(intrin_obj)
	libs = [
		*(extra_libs or []),
		LIB_DIR / "ntoskrnl.lib",
		LIB_DIR / "hal.lib",
		LIB_DIR / "libcntpr.lib",
	]
	out_sys = OUT_DIR / f"{name}.sys"
	link_driver(out_sys, objs, libs, extra_link=extra_link)
	return out_sys


def main() -> int:
	ap = argparse.ArgumentParser(description="Build XP SP1 PPC kernel networking drivers")
	ap.add_argument("targets", nargs="*", help="Subset: ndis tdi tcpip afd gmacdrv")
	ap.add_argument("--force", action="store_true")
	args = ap.parse_args()

	all_targets = ["ndis", "tdi", "tcpip", "afd", "gmacdrv"]
	targets = args.targets or all_targets

	stage_component(HARNESS_DIR, XP_ROOT, "driver-headers")
	layer = prepare_overlays()

	intrin_obj = NET_OBJ / "ppc_intrinsics.obj"
	_, rc, err = compile_c(DRV_DIR / "ppc_intrinsics.c", intrin_obj, net_include_flags([]), force=args.force)
	if rc != 0:
		print(err, file=sys.stderr)
		return 1

	built: list[Path] = []

	if "ndis" in targets:
		ndis_dir = XP_ROOT / "net/ndis/sys"
		ndis_def = NET_OBJ / "ndis/ndis.def"
		preprocess_def(ndis_dir / "ndis.src", ndis_def, ["-DARCNET=1", "-D_PPC_=1"])
		ndis_flags = [
			"-DNDIS_WRAPPER=1",
			"-D_NTDRIVER_=1",
			"-D_NTIFS_=1",
			"-DNDIS51_MINIPORT=1",
			"-DNDIS51=1",
			"-DCHECK_TIMER=1",
			"-DARCNET=1",
			"-DBUILT_BY=lucy",
		] + net_include_flags([NET_INC / "ndis", ndis_dir])
		ndis_srcs = [
			(net_input(layer, ndis_dir / f), ndis_flags)
			for f in NDIS_SOURCES
		] + [(layer / "src/ndis/ndis_ppc_extra.c", ndis_flags)]
		# Include ksguid / wdmguid / ndisguid INITGUID object if needed (will verify on link).
		built.append(
			build_one(
				"ndis",
				ndis_srcs,
				ndis_dir / "ndis.rc",
				[ndis_dir],
				intrin_obj,
				args.force,
				extra_link=["/dll", f"/def:{ndis_def}", f"/implib:{LIB_DIR / 'ndis.lib'}"],
			)
		)

	if "tdi" in targets:
		tdi_dir = XP_ROOT / "net/tdi/sys"
		tdi_flags = ["-DNT=1", "-D_PNP_POWER_=1", "-D_NTDRIVER_=1"] + net_include_flags([tdi_dir])
		tdi_srcs = [(net_input(layer, tdi_dir / f), tdi_flags) for f in TDI_SOURCES]
		built.append(
			build_one(
				"tdi",
				tdi_srcs,
				tdi_dir / "tdi.rc",
				[tdi_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "ndis.lib"],
				extra_link=["/dll", f"/def:{tdi_dir / 'tdi.def'}", f"/implib:{LIB_DIR / 'tdi.lib'}"],
			)
		)

	if "tcpip" in targets:
		tcpip_root = XP_ROOT / "net/tcpip/driver"
		common_dir = tcpip_root / "common"
		ipv4_dir = tcpip_root / "ipv4"
		tcp_dir = tcpip_root / "tcp"
		inc_dir = tcpip_root / "inc"
		sys_nt_dir = tcpip_root / "sys/nt"
		gpc_dir = XP_ROOT / "net/qos/pclass/proxy"

		base_tcpip_flags = ["-DNT=1", "-D_NTDRIVER_=1", "-DNDIS51=1", "-DMCAST_BUG_TRACKING=0", "-DBACK_FILL=1", "-DIPMCAST=1", "-DGPC=1"]
		common_flags = base_tcpip_flags + net_include_flags([common_dir, inc_dir])
		ipv4_flags = base_tcpip_flags + ["-DFFP_SUPPORT=1"] + net_include_flags([ipv4_dir, inc_dir])
		tcp_flags = base_tcpip_flags + ["-DACC=1", "-DTRACE_EVENT=1", "-DPENDING_FREE_DBG=1", "-DDROP_PKT=0", "-DDBG_VALIDITY_CHECK=1"] + net_include_flags([NET_INC / "tcpip_tcp", tcp_dir, inc_dir])
		gpc_flags = ["-DNT=1", "-D_NTDRIVER_=1"] + net_include_flags([XP_ROOT / "net/qos/inc"])

		tcpip_srcs: list[tuple[Path, list[str]]] = []
		for f in TCPIP_COMMON_SOURCES:
			p = (common_dir / "nt" / f) if f == "mdlpool.c" else (common_dir / f)
			tcpip_srcs.append((net_input(layer, p), common_flags))
		tcpip_srcs += [
			(net_input(layer, ipv4_dir / f), ipv4_flags)
			for f in TCPIP_IPV4_SOURCES
		]
		tcpip_srcs += [
			(net_input(layer, tcp_dir / f), tcp_flags)
			for f in TCPIP_TCP_SOURCES
		]
		tcpip_srcs += [(net_input(layer, gpc_dir / "gpcprx.c"), gpc_flags)]
		tcpip_srcs += [(layer / "src/tcpip/rc4.c", tcp_flags), (layer / "src/tcpip/xsum.c", tcp_flags)]

		built.append(
			build_one(
				"tcpip",
				tcpip_srcs,
				tcpip_root / "sys/tcpip.rc",
				[tcpip_root / "sys", sys_nt_dir, inc_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "ndis.lib", LIB_DIR / "tdi.lib"],
				extra_link=["/dll", f"/def:{sys_nt_dir / 'tcpip.def'}", f"/implib:{LIB_DIR / 'tcpip.lib'}"],
			)
		)

	if "afd" in targets:
		afd_dir = XP_ROOT / "net/sockets/winsock2/wsp/afdsys"
		afd_flags = ["-DNT=1", "-D_NTDRIVER_=1"] + net_include_flags([afd_dir])
		afd_srcs = [
			(net_input(layer, afd_dir / f), afd_flags)
			for f in AFD_SOURCES
		]
		built.append(
			build_one(
				"afd",
				afd_srcs,
				afd_dir / "afd.rc",
				[afd_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "tdi.lib"],
			)
		)

	if "gmacdrv" in targets:
		gmac_dir = MACINTOSH_DIR / "gmacdrv/source"
		gmac_flags = [
			"-D_NTDRIVER_=1",
			"-DNDIS_MINIPORT_DRIVER=1",
			"-DNDIS40_MINIPORT=1",
			"-DBINARY_COMPATIBLE=0",
		] + net_include_flags([gmac_dir, MACINTOSH_DIR / "inc"])
		gmac_srcs = [
			(net_input(layer, gmac_dir / f), gmac_flags)
			for f in GMAC_SOURCES
		]
		built.append(
			build_one(
				"gmacdrv",
				gmac_srcs,
				gmac_dir / "gmacdrv.rc",
				[gmac_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "ndis.lib"],
			)
		)

	export_tables = {
		"ntoskrnl.exe": read_exports(OUT_DIR / "ntkrnlmp.exe"),
		"hal.dll": read_exports(OUT_DIR / "hal.dll"),
	}
	for mod in ("ndis.sys", "tdi.sys", "tcpip.sys"):
		if (OUT_DIR / mod).exists():
			export_tables[mod] = read_exports(OUT_DIR / mod)
	for sys_path in built:
		verify_driver(sys_path, export_tables)
	return 0


if __name__ == "__main__":
	sys.exit(main())
