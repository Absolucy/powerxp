#!/usr/bin/env python3
"""Clang/LLVM + Ninja builder for modern TLS 1.2/1.3 schannel.dll + wintrust.dll on XP PPC."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ie_common import (
	BASE_DEFINES,
	CLANG,
	COMMON_WARNINGS,
	IE_DIR,
	LIB_DIR,
	LLD_LINK,
	LLVM_LIB,
	OUT_DIR,
	esc,
	qflags,
	standard_sdk_includes,
	verify_imports,
	write_if_changed,
)

TLS_DIR = IE_DIR / "tls"
MBEDTLS_DIR = TLS_DIR / "third_party/mbedtls-3.6.8"
MBEDTLS_LIB_DIR = MBEDTLS_DIR / "library"
COMPAT_INC = TLS_DIR / "compat_inc"
OBJ_DIR = TLS_DIR / "obj"

MBEDTLS_CRYPTO_SRCS = [
	"aes.c", "asn1parse.c", "asn1write.c", "base64.c",
	"bignum.c", "bignum_core.c", "bignum_mod.c", "bignum_mod_raw.c",
	"block_cipher.c", "chacha20.c", "chachapoly.c", "cipher.c", "cipher_wrap.c",
	"constant_time.c", "ctr_drbg.c", "ecdh.c", "ecdsa.c", "ecp.c", "ecp_curves.c",
	"entropy.c", "entropy_poll.c", "error.c", "gcm.c", "hkdf.c", "hmac_drbg.c",
	"md.c", "oid.c", "pem.c", "pk.c", "pk_ecc.c", "pk_wrap.c", "pkparse.c",
	"platform.c", "platform_util.c", "poly1305.c",
	"psa_crypto.c", "psa_crypto_aead.c", "psa_crypto_cipher.c", "psa_crypto_client.c",
	"psa_crypto_driver_wrappers_no_static.c", "psa_crypto_ecp.c", "psa_crypto_ffdh.c",
	"psa_crypto_hash.c", "psa_crypto_mac.c", "psa_crypto_pake.c", "psa_crypto_rsa.c",
	"psa_crypto_random.c", "psa_crypto_slot_management.c", "psa_util.c",
	"rsa.c", "rsa_alt_helpers.c", "sha1.c", "sha256.c", "sha512.c",
	"threading.c", "version.c",
]

MBEDTLS_X509_SRCS = [
	"x509.c", "x509_crt.c",
]

MBEDTLS_TLS_SRCS = [
	"mps_reader.c", "mps_trace.c", "ssl_ciphersuites.c", "ssl_client.c",
	"ssl_msg.c", "ssl_ticket.c", "ssl_tls.c", "ssl_tls12_client.c",
	"ssl_tls13_client.c", "ssl_tls13_generic.c", "ssl_tls13_keys.c",
]


def build(jobs: int) -> None:
	if not MBEDTLS_LIB_DIR.exists():
		raise SystemExit(f"Missing mbedTLS sources at {MBEDTLS_LIB_DIR}")

	OBJ_DIR.mkdir(parents=True, exist_ok=True)
	config_hdr = TLS_DIR / "mbedtls_xp_config.h"

	mbed_flags = [
		"--target=powerpcle-pc-windows-msvc",
		"-mcpu=603", "-mhard-float", "-O2", "-std=gnu99",
		"-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=13.00",
		"-fno-builtin", "-fno-strict-aliasing", "-ftrivial-auto-var-init=zero",
		"-ffunction-sections", "-fdata-sections",
		*BASE_DEFINES,
		"-DLANGUAGE_C",
		f'-DMBEDTLS_CONFIG_FILE="{config_hdr}"',
		*COMMON_WARNINGS,
		f"-I{COMPAT_INC}",
		f"-I{TLS_DIR}",
		f"-I{MBEDTLS_DIR / 'include'}",
		f"-I{MBEDTLS_LIB_DIR}",
		*standard_sdk_includes(),
	]

	ninja = [
		"ninja_required_version = 1.5",
		f"cc = {CLANG}",
		f"cflags = {qflags(mbed_flags)}",
		"",
		"rule cc",
		"  command = $cc $cflags -MMD -MF $out.d -c $in -o $out",
		"  depfile = $out.d",
		"  deps = gcc",
		"  description = CC $out",
		"",
	]

	mbed_objs: list[Path] = []
	for fn in MBEDTLS_CRYPTO_SRCS + MBEDTLS_X509_SRCS + MBEDTLS_TLS_SRCS:
		src = MBEDTLS_LIB_DIR / fn
		obj = OBJ_DIR / f"mbed_{src.stem}.obj"
		mbed_objs.append(obj)
		ninja.append(f"build {esc(str(obj))}: cc {esc(str(src))}")

	schannel_obj = OBJ_DIR / "schannel.obj"
	wintrust_obj = OBJ_DIR / "wintrust.obj"
	ninja.append(f"build {esc(str(schannel_obj))}: cc {esc(str(TLS_DIR / 'schannel.c'))}")
	ninja.append(f"build {esc(str(wintrust_obj))}: cc {esc(str(TLS_DIR / 'wintrust.c'))}")

	ninja_path = TLS_DIR / "build.ninja"
	write_if_changed(ninja_path, "\n".join(ninja) + "\n")
	subprocess.run(["ninja", "-f", str(ninja_path), "-k", "0", "-j", str(jobs)], check=True)

	mbed_lib = OBJ_DIR / "lib_mbedtls.lib"
	subprocess.run(
		[str(LLVM_LIB), "/nologo", "/machine:powerpc", f"/out:{mbed_lib}", *[str(o) for o in mbed_objs]],
		check=True,
	)

	schannel_dll = OUT_DIR / "schannel.dll"
	schannel_lib = LIB_DIR / "schannel.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x72E00000", "/entry:DllMain",
		f"/def:{TLS_DIR / 'schannel.def'}",
		f"/out:{schannel_dll}",
		f"/implib:{schannel_lib}",
		str(schannel_obj),
		str(mbed_lib),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(schannel_dll)
	print(f"[ok] schannel.dll ({schannel_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in schannel.dll: {missing}")

	wintrust_dll = OUT_DIR / "wintrust.dll"
	wintrust_lib = LIB_DIR / "wintrust.lib"
	subprocess.run([
		str(LLD_LINK), "/nologo", "/machine:powerpc", "/dll", "/nodefaultlib",
		"/subsystem:windows,5.01", "/version:5.01", "/opt:ref", "/errorlimit:0",
		"/base:0x73000000", "/entry:DllMain",
		f"/def:{TLS_DIR / 'wintrust.def'}",
		f"/out:{wintrust_dll}",
		f"/implib:{wintrust_lib}",
		str(wintrust_obj),
		str(LIB_DIR / "kernel32.lib"),
		str(LIB_DIR / "msvcrt.lib"),
		str(LIB_DIR / "ntdll.lib"),
	], check=True)

	total, missing = verify_imports(wintrust_dll)
	print(f"[ok] wintrust.dll ({wintrust_dll.stat().st_size:,} bytes) - {total - len(missing)}/{total} imports verified")
	if missing:
		raise SystemExit(f"Missing imports in wintrust.dll: {missing}")


def main() -> None:
	ap = argparse.ArgumentParser()
	ap.add_argument("-j", type=int, default=os.cpu_count() or 8)
	args = ap.parse_args()
	build(args.j)


if __name__ == "__main__":
	main()
