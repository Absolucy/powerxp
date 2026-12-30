"""Verify ksecdd/rsa32k.c crypto primitives against standard FIPS/RFC test vectors."""

from __future__ import annotations

import ctypes
import hashlib
import hmac
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
XP_CRYPTO_INC = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT/public/internal/ds/inc/crypto")
RSA32K_C = ROOT / "ksecdd/rsa32k.c"


class TestRsa32k(unittest.TestCase):
	@classmethod
	def setUpClass(cls) -> None:
		cc = shutil.which("clang") or shutil.which("gcc") or "/opt/llvm-ppc-nt/bin/clang"
		cls._tmp = tempfile.TemporaryDirectory()
		so = Path(cls._tmp.name) / "librsa32k.so"
		harness = Path(cls._tmp.name) / "harness.c"
		# Thin wrappers hide struct layouts from ctypes and keep CBC callback in C.
		harness.write_text(
			"#include <stdint.h>\n"
			"#include <string.h>\n"
			"typedef uint8_t UCHAR;\n"
			"typedef uint32_t ULONG;\n"
			"#define UINT4 uint32_t\n"
			"#define RSA32API\n"
			"#include <des.h>\n"
			"#include <modes.h>\n"
			"#include <rc4.h>\n"
			"#include <sha.h>\n"
			"#include <md4.h>\n"
			"#include <md5.h>\n"
			"#include <hmac.h>\n"
			"void test_des(const UCHAR *key, const UCHAR *in, UCHAR *out, int op) {\n"
			"\tDESTable t; deskey(&t, (UCHAR *)key); des(out, (UCHAR *)in, &t, op);\n"
			"}\n"
			"void test_desx(const UCHAR *key, const UCHAR *in, UCHAR *out, int op) {\n"
			"\tDESXTable t; desxkey(&t, (UCHAR *)key); desx(out, (UCHAR *)in, &t, op);\n"
			"}\n"
			"void test_desx_cbc(const UCHAR *key, const UCHAR *iv, UCHAR *buf, ULONG len, int op) {\n"
			"\tDESXTable t; UCHAR fb[8]; ULONG i;\n"
			"\tdesxkey(&t, (UCHAR *)key); memcpy(fb, iv, 8);\n"
			"\tfor (i = 0; i < len; i += 8) CBC(desx, 8, buf + i, buf + i, &t, op, fb);\n"
			"}\n"
			"void test_rc4(const UCHAR *key, unsigned int klen, UCHAR *buf, unsigned int len) {\n"
			"\tstruct RC4_KEYSTRUCT ks; rc4_key(&ks, klen, (UCHAR *)key); rc4(&ks, len, buf);\n"
			"}\n"
			"void test_sha1(const UCHAR *msg, unsigned int len, unsigned int split, UCHAR *out, int ns) {\n"
			"\tA_SHA_CTX ctx; A_SHAInit(&ctx);\n"
			"\tif (ns) { A_SHAUpdateNS(&ctx, (UCHAR *)msg, split); A_SHAUpdateNS(&ctx, (UCHAR *)msg + split, len - split); A_SHAFinalNS(&ctx, out); }\n"
			"\telse { A_SHAUpdate(&ctx, (UCHAR *)msg, split); A_SHAUpdate(&ctx, (UCHAR *)msg + split, len - split); A_SHAFinal(&ctx, out); }\n"
			"}\n"
			"void test_md4(const UCHAR *msg, unsigned int len, UCHAR *out) {\n"
			"\tMD4_CTX ctx; MD4Init(&ctx); MD4Update(&ctx, (UCHAR *)msg, len); MD4Final(&ctx); memcpy(out, ctx.digest, 16);\n"
			"}\n"
			"void test_md5(const UCHAR *msg, unsigned int len, UCHAR *out) {\n"
			"\tMD5_CTX ctx; MD5Init(&ctx); MD5Update(&ctx, msg, len); MD5Final(&ctx); memcpy(out, ctx.digest, 16);\n"
			"}\n"
			"void test_hmac_md5(const UCHAR *key, unsigned int klen, const UCHAR *msg, unsigned int mlen, UCHAR *out) {\n"
			"\tHMACMD5_CTX ctx; HMACMD5Init(&ctx, (UCHAR *)key, klen); HMACMD5Update(&ctx, (UCHAR *)msg, mlen); HMACMD5Final(&ctx, out);\n"
			"}\n"
		)
		subprocess.run(
			[
				cc, "-shared", "-fPIC", "-O2", "-DRSA32K_HOST_TEST",
				f"-I{XP_CRYPTO_INC}", str(RSA32K_C), str(harness), "-o", str(so),
			],
			check=True,
		)
		cls.lib = ctypes.CDLL(str(so))

	@classmethod
	def tearDownClass(cls) -> None:
		cls._tmp.cleanup()

	def test_des_vectors(self) -> None:
		vectors = [
			(bytes.fromhex("133457799BBCDFF1"), bytes.fromhex("0123456789ABCDEF"), bytes.fromhex("85E813540F0AB405")),
			(bytes.fromhex("0123456789ABCDEF"), bytes.fromhex("4E6F772069732074"), bytes.fromhex("3FA40E8A984D4815")),
		]
		for key, pt, ct in vectors:
			out = ctypes.create_string_buffer(8)
			self.lib.test_des(key, pt, out, 1)
			self.assertEqual(out.raw, ct)
			back = ctypes.create_string_buffer(8)
			self.lib.test_des(key, ct, back, 0)
			self.assertEqual(back.raw, pt)

	def test_desx_and_cbc_inplace(self) -> None:
		key = bytes(range(1, 25))
		pt = b"01234567"
		out = ctypes.create_string_buffer(8)
		self.lib.test_desx(key, pt, out, 1)
		# Verify DES-X definition: DES(pt ^ inW) ^ outW.
		xored = bytes(a ^ b for a, b in zip(pt, key[8:16], strict=True))
		des_mid = ctypes.create_string_buffer(8)
		self.lib.test_des(key[:8], xored, des_mid, 1)
		expected = bytes(a ^ b for a, b in zip(des_mid.raw, key[16:24], strict=True))
		self.assertEqual(out.raw, expected)

		back = ctypes.create_string_buffer(8)
		self.lib.test_desx(key, out.raw, back, 0)
		self.assertEqual(back.raw, pt)

		# Multi-block in-place CBC round-trip (matches KsecEncryptMemory).
		iv = bytes.fromhex("0102030405060708")
		orig = b"PowerXP KSecDD memory encryption"  # 32 bytes (4 DESX blocks)
		buf = ctypes.create_string_buffer(orig, len(orig))
		self.lib.test_desx_cbc(key, iv, buf, len(orig), 1)
		self.assertNotEqual(buf.raw, orig)
		self.lib.test_desx_cbc(key, iv, buf, len(orig), 0)
		self.assertEqual(buf.raw, orig)

	def test_rc4_vector(self) -> None:
		buf = ctypes.create_string_buffer(b"Plaintext", 9)
		self.lib.test_rc4(b"Key", 3, buf, 9)
		self.assertEqual(buf.raw, bytes.fromhex("BBF316E8D940AF0AD3"))
		self.lib.test_rc4(b"Key", 3, buf, 9)
		self.assertEqual(buf.raw, b"Plaintext")

	def test_sha1_and_noswap(self) -> None:
		for msg in (b"", b"abc", b"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq", b"a" * 200):
			out = ctypes.create_string_buffer(20)
			self.lib.test_sha1(msg, len(msg), len(msg) // 3, out, 0)
			self.assertEqual(out.raw, hashlib.sha1(msg).digest())

		# NoSwap must be deterministic across arbitrary chunk splits.
		msg = b"PowerXP KSecDD RNG entropy input block 0123456789abcdef" * 3
		a = ctypes.create_string_buffer(20)
		b = ctypes.create_string_buffer(20)
		self.lib.test_sha1(msg, len(msg), 0, a, 1)
		self.lib.test_sha1(msg, len(msg), 37, b, 1)
		self.assertEqual(a.raw, b.raw)

	def test_md4_vectors(self) -> None:
		vectors = [
			(b"", "31d6cfe0d16ae931b73c59d7e0c089c0"),
			(b"a", "bde52cb31de33e46245e05fbdbd6fb24"),
			(b"abc", "a448017aaf21d8525fc10ae87aa6729d"),
			(b"message digest", "d9130a8164549fe818874806e1c7014b"),
		]
		for msg, want in vectors:
			out = ctypes.create_string_buffer(16)
			self.lib.test_md4(msg, len(msg), out)
			self.assertEqual(out.raw.hex(), want)

	def test_md5_and_hmac_md5(self) -> None:
		for msg in (b"", b"a", b"abc", b"message digest", b"x" * 130):
			out = ctypes.create_string_buffer(16)
			self.lib.test_md5(msg, len(msg), out)
			self.assertEqual(out.raw, hashlib.md5(msg).digest())

		# RFC 2202 cases 1, 2, and 6 (key longer than 64-byte block).
		for key, msg in (
			(b"\x0b" * 16, b"Hi There"),
			(b"Jefe", b"what do ya want for nothing?"),
			(b"\xaa" * 80, b"Test Using Larger Than Block-Size Key - Hash Key First"),
		):
			out = ctypes.create_string_buffer(16)
			self.lib.test_hmac_md5(key, len(key), msg, len(msg), out)
			self.assertEqual(out.raw, hmac.new(key, msg, hashlib.md5).digest())

	def test_unaligned_inputs(self) -> None:
		# Offset buffers by +1 byte to exercise the unaligned byte load/store fallback.
		raw_msg = b"X" + b"PowerXP unaligned 64-byte block test for SHA1/MD4/MD5/DES!!" * 2
		msg = raw_msg[1:]
		msg_buf = ctypes.create_string_buffer(raw_msg, len(raw_msg))
		p_msg = ctypes.c_void_p(ctypes.addressof(msg_buf) + 1)

		sha_out = ctypes.create_string_buffer(20)
		self.lib.test_sha1(p_msg, len(msg), 13, sha_out, 0)
		self.assertEqual(sha_out.raw, hashlib.sha1(msg).digest())

		md5_out = ctypes.create_string_buffer(16)
		self.lib.test_md5(p_msg, len(msg), md5_out)
		self.assertEqual(md5_out.raw, hashlib.md5(msg).digest())

		key_buf = ctypes.create_string_buffer(b"\x00" + bytes.fromhex("133457799BBCDFF1"), 9)
		pt_buf = ctypes.create_string_buffer(b"\x00" + bytes.fromhex("0123456789ABCDEF"), 9)
		ct_buf = ctypes.create_string_buffer(9)
		self.lib.test_des(
			ctypes.c_void_p(ctypes.addressof(key_buf) + 1),
			ctypes.c_void_p(ctypes.addressof(pt_buf) + 1),
			ctypes.c_void_p(ctypes.addressof(ct_buf) + 1),
			1,
		)
		self.assertEqual(ct_buf.raw[1:], bytes.fromhex("85E813540F0AB405"))


if __name__ == "__main__":
	unittest.main()
