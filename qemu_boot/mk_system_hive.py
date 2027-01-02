#!/usr/bin/env python3
"""Generate a clean, deterministic Windows XP SP1 (NT 5.1) SYSTEM registry hive (regf v1.3, lf leaves)."""

from __future__ import annotations

import csv
import os
import re
import struct
import sys
from pathlib import Path

XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")

REG_NONE = 0
REG_SZ = 1
REG_EXPAND_SZ = 2
REG_BINARY = 3
REG_DWORD = 4
REG_MULTI_SZ = 7
REG_RESOURCE_REQUIREMENTS_LIST = 10


def pack_req_list(descriptors: list[tuple[int, int, int, int, int, int, int, int]]) -> bytes:
	"""Pack an IO_RESOURCE_REQUIREMENTS_LIST (1 alternative list, 32-byte descriptors)."""
	count = len(descriptors)
	total = 0x28 + count * 0x20
	out = bytearray(struct.pack("<10I", total, 0, 0, 0, 0, 0, 0, 1, 0x00010001, count))
	for d in descriptors:
		out += struct.pack("<8I", *d)
	return bytes(out)


def pack_ws2_catalog_item(
	dll_path: str,
	service_flags1: int,
	provider_flags: int,
	provider_guid: bytes,
	catalog_entry_id: int,
	sock_type: int,
	protocol: int,
	protocol_max_offset: int,
	msg_size: int,
	proto_name: str,
) -> bytes:
	"""Pack ws2_32 PACKED_CAT_ITEM (char LibraryPath[260] + WSAPROTOCOL_INFOW = 888 bytes)."""
	lib_b = dll_path.encode("ascii")[:259]
	lib_b = lib_b + b"\x00" * (260 - len(lib_b))
	name_w = proto_name.encode("utf-16le")[:510]
	name_w = name_w + b"\x00" * (512 - len(name_w))
	info = (
		struct.pack("<5I", service_flags1, 0, 0, 0, provider_flags)
		+ provider_guid
		+ struct.pack(
			"<I8i11I",
			catalog_entry_id,
			1, 0, 0, 0, 0, 0, 0, 0,  # WSAPROTOCOLCHAIN: BASE_PROTOCOL (1), ChainEntries[7]
			2,                        # iVersion = WINSOCK_SPI_VERSION (2)
			2,                        # iAddressFamily = AF_INET
			16,                       # iMaxSockAddr = sizeof(SOCKADDR_IN)
			16,                       # iMinSockAddr = sizeof(SOCKADDR_IN)
			sock_type,
			protocol,
			protocol_max_offset,
			0,                        # iNetworkByteOrder = BIGENDIAN (0)
			0,                        # iSecurityScheme = SECURITY_PROTOCOL_NONE
			msg_size,
			0,                        # dwProviderReserved
		)
		+ name_w
	)
	assert len(lib_b) == 260 and len(info) == 628
	return lib_b + info


def pack_winsock_mapping(triples: list[tuple[int, int, int]]) -> bytes:
	"""Pack WINSOCK_MAPPING (Rows, Columns=3, then Rows * (AF, Type, Proto))."""
	out = bytearray(struct.pack("<2I", len(triples), 3))
	for af, st, pr in triples:
		out += struct.pack("<3I", af, st, pr)
	return bytes(out)


def utf16le_z(s: str) -> bytes:
	return (s + "\x00").encode("utf-16le")


def utf16le_multi(items: list[str]) -> bytes:
	if not items:
		return b"\x00\x00\x00\x00"
	return "".join(s + "\x00" for s in items).encode("utf-16le") + b"\x00\x00"


def make_self_relative_sd(system_only: bool = False) -> bytes:
	"""Build a self-relative key descriptor with SYSTEM as the owner and group."""
	# SIDs: S-1-5-18 (SYSTEM, 12 B), S-1-1-0 (Everyone, 12 B)
	sid_system = struct.pack("<BB6sI", 1, 1, b"\x00\x00\x00\x00\x00\x05", 18)
	sid_world = struct.pack("<BB6sI", 1, 1, b"\x00\x00\x00\x00\x00\x01", 0)
	trustee = sid_system if system_only else sid_world
	ace = struct.pack("<BBHI", 0, 0, 8 + len(trustee), 0x000F003F) + trustee
	# ACL header (8 B) + 1 ACE
	acl = struct.pack("<BBHHH", 2, 0, 8 + len(ace), 1, 0) + ace
	# SECURITY_DESCRIPTOR_RELATIVE (20 B)
	off_owner = 20
	off_group = off_owner + len(sid_system)
	off_dacl = off_group + len(sid_system)
	# Control = SE_DACL_PRESENT (0x0004) | SE_SELF_RELATIVE (0x8000)
	hdr = struct.pack("<BBHIIII", 1, 0, 0x8004, off_owner, off_group, 0, off_dacl)
	return hdr + sid_system + sid_system + acl


class HiveBuilder:
	def __init__(self) -> None:
		self.bins: list[bytearray] = []
		self.cur_bin: bytearray | None = None
		self.cur_off = 0
		self.bin_base = 0
		self._new_bin(4096)

	def _new_bin(self, size: int) -> None:
		if self.cur_bin is not None:
			rem = len(self.cur_bin) - self.cur_off
			if rem >= 4:
				struct.pack_into("<i", self.cur_bin, self.cur_off, rem)
			self.bin_base += len(self.cur_bin)
		size = (size + 4095) & ~4095
		buf = bytearray(size)
		struct.pack_into("<4sIIQQI", buf, 0, b"hbin", self.bin_base, size, 0, 0, 0)
		self.bins.append(buf)
		self.cur_bin = buf
		self.cur_off = 32

	def alloc(self, payload: bytes) -> int:
		need = (4 + len(payload) + 7) & ~7
		assert self.cur_bin is not None
		if self.cur_off + need > len(self.cur_bin):
			self._new_bin(max(4096, need + 32))
		cell_off = self.bin_base + self.cur_off
		struct.pack_into("<i", self.cur_bin, self.cur_off, -need)
		self.cur_bin[self.cur_off + 4 : self.cur_off + 4 + len(payload)] = payload
		self.cur_off += need
		return cell_off

	def finalize(self, root_cell: int, hive_name: str = "SYSTEM") -> bytes:
		assert self.cur_bin is not None
		rem = len(self.cur_bin) - self.cur_off
		if rem >= 4:
			struct.pack_into("<i", self.cur_bin, self.cur_off, rem)
		all_bins = b"".join(self.bins)

		hdr = bytearray(4096)
		struct.pack_into(
			"<4sIIQIIIIIII",
			hdr,
			0,
			b"regf",
			1,               # Sequence1
			1,               # Sequence2
			0x01C2000000000000,  # TimeStamp
			1,               # MajorVersion
			3,               # MinorVersion (NT 4 / XP compatible)
			0,               # Type (primary)
			1,               # Format (direct memory load)
			root_cell,       # RootCell
			len(all_bins),   # Length
			1,               # Cluster
		)
		name_u16 = (hive_name + "\x00").encode("utf-16le")[:64]
		hdr[48 : 48 + len(name_u16)] = name_u16
		# Checksum: XOR of first 127 dwords (bytes 0..507)
		csum = 0
		for i in range(0, 508, 4):
			csum ^= struct.unpack_from("<I", hdr, i)[0]
		if csum == 0:
			csum = 1
		elif csum == 0xFFFFFFFF:
			csum = 0xFFFFFFFE
		struct.pack_into("<I", hdr, 508, csum)
		return bytes(hdr) + all_bins


def build_tree(hb: HiveBuilder, tree: dict, name: str, parent_cell: int, sk_cell: int, is_root: bool = False) -> int:
	# Separate values (tuple(type, bytes)) from subkeys (dict)
	values: list[tuple[str, int, bytes]] = []
	subkeys: list[tuple[str, dict]] = []
	for k, v in tree.items():
		if isinstance(v, dict):
			subkeys.append((k, v))
		else:
			vtype, vdata = v
			values.append((k, vtype, vdata))

	# Values
	vk_cells: list[int] = []
	max_vname = 0
	max_vdata = 0
	for vname, vtype, vdata in values:
		if vname.isascii():
			vname_b = vname.encode("ascii")
			flags = 0x0001 if vname_b else 0x0000  # VALUE_COMP_NAME
			max_vname = max(max_vname, len(vname_b) * 2)
		else:
			vname_b = vname.encode("utf-16le")
			flags = 0x0000
			max_vname = max(max_vname, len(vname_b))
		max_vdata = max(max_vdata, len(vdata))
		if len(vdata) <= 4:
			raw_len = len(vdata) | 0x80000000
			padded = vdata.ljust(4, b"\x00")
			data_cell = struct.unpack("<I", padded)[0]
		else:
			raw_len = len(vdata)
			data_cell = hb.alloc(vdata)
		vk = struct.pack("<2sHIIIHH", b"vk", len(vname_b), raw_len, data_cell, vtype, flags, 0) + vname_b
		vk_cells.append(hb.alloc(vk))

	if vk_cells:
		vlist_cell = hb.alloc(struct.pack(f"<{len(vk_cells)}I", *vk_cells))
	else:
		vlist_cell = 0xFFFFFFFF

	# Reserve nk cell first? Better: build subkeys after we know our nk cell offset!
	# Pre-allocate our nk cell with placeholders, then patch SubKeyLists/MaxNameLen in place.
	if name.isascii():
		name_b = name.encode("ascii")
		nk_flags = 0x0020 | (0x0004 if is_root else 0x0000)  # KEY_COMP_NAME | KEY_HIVE_ENTRY
	else:
		name_b = name.encode("utf-16le")
		nk_flags = 0x0004 if is_root else 0x0000
	nk_placeholder = struct.pack(
		"<2sHQIIIIIIIIIIIIIIIHH",
		b"nk",
		nk_flags,
		0x01C2000000000000,  # LastWriteTime
		0,                   # Spare
		parent_cell,
		len(subkeys),        # SubKeyCounts[0]
		0,                   # SubKeyCounts[1]
		0xFFFFFFFF,          # SubKeyLists[0] (patched below)
		0xFFFFFFFF,          # SubKeyLists[1]
		len(values),         # ValueList.Count
		vlist_cell,          # ValueList.List
		sk_cell,             # Security
		0xFFFFFFFF,          # Class
		0,                   # MaxNameLen (patched below)
		0,                   # MaxClassLen
		max_vname,           # MaxValueNameLen
		max_vdata,           # MaxValueDataLen
		0,                   # WorkVar
		len(name_b),         # NameLength
		0,                   # ClassLength
	) + name_b
	nk_cell = hb.alloc(nk_placeholder)

	if subkeys:
		# NT requires subkeys sorted case-insensitively (uppercase ASCII/Unicode order).
		subkeys.sort(key=lambda kv: kv[0].upper())
		max_sub_name = max(len(sname) * 2 for sname, _ in subkeys)
		built = [
			(sname, build_tree(hb, sdict, sname, nk_cell, sk_cell, is_root=False))
			for sname, sdict in subkeys
		]
		if len(built) <= 400:
			lf_entries = bytearray()
			for sname, scell in built:
				hint = sname.encode("ascii", errors="replace")[:4].ljust(4, b"\x00")
				lf_entries += struct.pack("<I4s", scell, hint)
			sublist_cell = hb.alloc(struct.pack("<2sH", b"lf", len(built)) + bytes(lf_entries))
		else:
			# Split large subkey tables into 256-entry lf chunks under an ri index root.
			lf_cells = []
			for start in range(0, len(built), 256):
				chunk = built[start : start + 256]
				lf_entries = bytearray()
				for sname, scell in chunk:
					hint = sname.encode("ascii", errors="replace")[:4].ljust(4, b"\x00")
					lf_entries += struct.pack("<I4s", scell, hint)
				lf_cells.append(hb.alloc(struct.pack("<2sH", b"lf", len(chunk)) + bytes(lf_entries)))
			sublist_cell = hb.alloc(struct.pack(f"<2sH{len(lf_cells)}I", b"ri", len(lf_cells), *lf_cells))
		# Patch nk_cell inside its owning bin
		rem_off = nk_cell
		for b in hb.bins:
			if rem_off < len(b):
				# SubKeyLists[0] is at payload offset 28 -> cell offset + 4 + 28 = +32
				struct.pack_into("<I", b, rem_off + 4 + 28, sublist_cell)
				# MaxNameLen is at payload offset 52 -> cell offset + 4 + 52 = +56
				struct.pack_into("<I", b, rem_off + 4 + 52, max_sub_name)
				break
			rem_off -= len(b)

	return nk_cell


def write_hive_from_tree(out_path: Path, root: dict, hive_name: str = "SYSTEM") -> None:
	hb = HiveBuilder()
	sd = make_self_relative_sd(system_only=hive_name in ("SAM", "SECURITY"))
	sk_payload = struct.pack("<2sHIIII", b"sk", 0, 0, 0, 1, len(sd)) + sd
	sk_cell = hb.alloc(sk_payload)
	struct.pack_into("<II", hb.bins[0], sk_cell + 4 + 4, sk_cell, sk_cell)

	def count_keys(d: dict) -> int:
		return 1 + sum(count_keys(v) for v in d.values() if isinstance(v, dict))

	total_keys = count_keys(root)
	struct.pack_into("<I", hb.bins[0], sk_cell + 4 + 12, total_keys)

	root_cell = build_tree(hb, root, "$$$PROTO.HIV", 0xFFFFFFFF, sk_cell, is_root=True)
	out_path.parent.mkdir(parents=True, exist_ok=True)
	out_path.write_bytes(hb.finalize(root_cell, hive_name=hive_name))


def _ensure_key(root: dict, path_str: str) -> dict:
	cur = root
	for part in path_str.split("\\"):
		part = part.strip()
		if not part:
			continue
		found = None
		pl = part.lower()
		for k, v in cur.items():
			if isinstance(v, dict) and k.lower() == pl:
				found = v
				break
		if found is None:
			found = {}
			cur[part] = found
		cur = found
	return cur


def _set_val(key_dict: dict, vname: str, vtype: int, vdata: bytes) -> None:
	vl = vname.lower()
	for k in list(key_dict.keys()):
		if not isinstance(key_dict[k], dict) and k.lower() == vl:
			del key_dict[k]
			break
	key_dict[vname] = (vtype, vdata)


def _strip_inf_comment(line: str) -> str:
	in_q = False
	for i, ch in enumerate(line):
		if ch == '"':
			in_q = not in_q
		elif ch == ";" and not in_q:
			return line[:i]
	return line


def _merge_tree(dst: dict, overlay: dict) -> None:
	"""Recursively merge an override dict into a hive tree (case-insensitively)."""
	for k, v in overlay.items():
		if isinstance(v, dict):
			sub = _ensure_key(dst, k)
			_merge_tree(sub, v)
		else:
			vtype, vdata = v
			_set_val(dst, k, vtype, vdata)


def _del_key(root: dict, path_str: str) -> None:
	parts = [p.strip() for p in path_str.split("\\") if p.strip()]
	if not parts:
		return
	cur = root
	for part in parts[:-1]:
		pl = part.lower()
		nxt = None
		for k, v in cur.items():
			if isinstance(v, dict) and k.lower() == pl:
				nxt = v
				break
		if nxt is None:
			return
		cur = nxt
	last_l = parts[-1].lower()
	for k in list(cur.keys()):
		if isinstance(cur[k], dict) and k.lower() == last_l:
			del cur[k]
			break


def _match_prodfilt_tag(expr: str) -> bool:
	"""Match an XP prodfilt @<expr>: tag for 32-bit Windows XP Professional (Workstation)."""
	# Active single-char flags: '@' (all), 'w' (Workstation/Pro), 'i'/'3' (32-bit).
	# Excluded: 's' (Server), 'p' (Personal/Home), 'e' (Enterprise), 'd' (Datacenter),
	# 'b' (Blade), 'l' (Small Business), 'm'/'6'/'a' (64-bit IA64/AMD64).
	if expr == "*":
		return False
	active = {"@", "w", "i", "3"}
	i = 0
	pos_tokens: list[str] = []
	neg_tokens: list[str] = []
	while i < len(expr):
		if expr[i] == "!" and i + 1 < len(expr):
			neg_tokens.append(expr[i + 1])
			i += 2
		else:
			pos_tokens.append(expr[i])
			i += 1
	if pos_tokens and not any(t in active for t in pos_tokens):
		return False
	if any(t in active for t in neg_tokens):
		return False
	return True


def _eval_lang_expr(expr: str, lang_id: int = 0x409) -> bool:
	"""Evaluate simple #if/#elif LANGUAGE_ID expressions from setupinfs/usa/*.txt."""
	py_expr = expr.replace("LANGUAGE_ID", str(lang_id))
	py_expr = py_expr.replace("&&", " and ").replace("||", " or ")
	try:
		return bool(eval(py_expr, {"__builtins__": {}}, {}))
	except Exception:
		return False


def _preprocess_setup_inx(path: Path, lang_id: int = 0x409) -> list[str]:
	"""Preprocess an XP setupinfs .inx or usa/*.txt file into logical INF lines."""
	if not path.exists():
		return []
	raw_lines = path.read_text(encoding="cp1252", errors="replace").splitlines()
	# 1. Strip /*: ... :*/ block comments and evaluate #if/#elif/#else/#endif
	in_block_comment = False
	if_stack: list[tuple[bool, bool]] = []  # (branch_active, any_branch_taken)
	filtered: list[str] = []
	for raw in raw_lines:
		s = raw.strip()
		if in_block_comment:
			if ":*/" in s or "*/" in s:
				in_block_comment = False
			continue
		if s.startswith("/*:"):
			if ":*/" not in s[3:]:
				in_block_comment = True
			continue
		if s.startswith("#if "):
			parent_on = all(a for a, _ in if_stack)
			cond = _eval_lang_expr(s[4:].strip(), lang_id) if parent_on else False
			if_stack.append((cond, cond))
			continue
		if s.startswith("#elif "):
			if if_stack:
				_, taken = if_stack.pop()
				parent_on = all(a for a, _ in if_stack)
				cond = (not taken) and parent_on and _eval_lang_expr(s[6:].strip(), lang_id)
				if_stack.append((cond, taken or cond))
			continue
		if s.startswith("#else"):
			if if_stack:
				_, taken = if_stack.pop()
				parent_on = all(a for a, _ in if_stack)
				cond = (not taken) and parent_on
				if_stack.append((cond, True))
			continue
		if s.startswith("#endif"):
			if if_stack:
				if_stack.pop()
			continue
		if not all(a for a, _ in if_stack):
			continue

		# 2. Evaluate chained @<tag>: prodfilt prefixes
		line = raw
		keep = True
		while True:
			m = re.match(r"^@([^:]+):(.*)$", line)
			if not m:
				break
			if not _match_prodfilt_tag(m.group(1)):
				keep = False
				break
			line = m.group(2)
		if not keep:
			continue

		line = _strip_inf_comment(line).strip()
		if line:
			filtered.append(line)

	# 3. Join backslash line continuations
	joined: list[str] = []
	buf = ""
	for line in filtered:
		# hivesys.inx ends the CryptSvc security row with a dangling
		# continuation. Discard that incomplete row, not the next service.
		if buf and line.upper().startswith(("HKLM,", "HKU,", "HKCU,", "HKCR,")):
			buf = ""
		if buf:
			buf += line
		else:
			buf = line
		if buf.endswith("\\"):
			buf = buf[:-1]
		else:
			joined.append(buf)
			buf = ""
	if buf:
		joined.append(buf)
	return joined


def _apply_setup_inx(
	root: dict,
	target_hive: str,
	inx_path: Path,
	txt_path: Path | None = None,
) -> tuple[int, set[str]]:
	"""Parse an XP setupinfs hive*.inx (+ usa/hive*.txt) and merge [AddReg] into root."""
	lines = _preprocess_setup_inx(inx_path)
	if txt_path is not None:
		lines.extend(_preprocess_setup_inx(txt_path))

	sections: dict[str, list[str]] = {}
	cur_sec: str | None = None
	for line in lines:
		if line.startswith("[") and line.endswith("]"):
			cur_sec = line[1:-1].strip().lower()
			sections.setdefault(cur_sec, [])
		elif cur_sec is not None:
			sections[cur_sec].append(line)

	strings: dict[str, str] = {
		"10": "%SystemRoot%",
		"11": "%SystemRoot%\\system32",
		"12": "%SystemRoot%\\system32\\drivers",
		"17": "%SystemRoot%\\inf",
		"18": "%SystemRoot%\\help",
		"20": "%SystemRoot%\\fonts",
		"24": "C:",
		"25": "%SystemRoot%",
		"53": "%USERPROFILE%",
		"54": "C:",
	}
	for sline in sections.get("strings", []):
		if "=" not in sline:
			continue
		k, v = sline.split("=", 1)
		k = k.strip().lower()
		v = v.strip()
		if len(v) >= 2 and v[0] == '"' and v[-1] == '"':
			v = v[1:-1].replace('""', '"')
		strings[k] = v

	tok_re = re.compile(r"%%|%([^%]+)%")
	known_env = {
		"systemroot", "windir", "allusersprofile", "userprofile", "programfiles",
		"commonprogramfiles", "temp", "tmp", "homedrive", "homepath", "comspec",
		"systemdrive", "appdata", "username", "computername", "path",
		"1", "2", "3", "4", "5", "*", "l", "s", "d", "h", "i", "w", "v",
	}
	unresolved: set[str] = set()

	def expand(s: str) -> str:
		for _ in range(4):
			def repl(m: re.Match[str]) -> str:
				raw_k = m.group(1)
				if raw_k is None:
					return "\x01"
				key = raw_k.lower()
				if key in strings:
					return strings[key]
				return m.group(0)
			ns = tok_re.sub(repl, s)
			if ns == s:
				break
			s = ns
		s = s.replace("\x01", "%")
		for m in re.finditer(r"%([^%]+)%", s):
			kl = m.group(1).lower()
			if kl not in known_env and not kl.startswith("0"):
				unresolved.add(m.group(1))
		return s

	applied = 0
	for line in sections.get("addreg", []):
		try:
			fields = next(csv.reader([line], skipinitialspace=True))
		except Exception:
			continue
		if len(fields) < 2:
			continue
		hive_tag = fields[0].strip().upper()
		subkey = expand(fields[1].strip())
		if target_hive == "SOFTWARE":
			if hive_tag == "HKCR":
				base_key = _ensure_key(root, "Classes\\" + subkey)
			elif hive_tag == "HKLM":
				if subkey.upper().startswith("SOFTWARE\\"):
					base_key = _ensure_key(root, subkey[9:])
				elif subkey.upper() == "SOFTWARE":
					base_key = root
				else:
					continue
			else:
				continue
		elif target_hive == "DEFAULT":
			if hive_tag == "HKCU":
				base_key = _ensure_key(root, subkey) if subkey else root
			elif hive_tag == "HKU":
				if subkey.upper().startswith(".DEFAULT\\"):
					base_key = _ensure_key(root, subkey[9:])
				elif subkey.upper() == ".DEFAULT":
					base_key = root
				else:
					continue
			else:
				continue
		elif target_hive == "SYSTEM":
			if hive_tag != "HKLM":
				continue
			su = subkey.upper()
			if su.startswith("SYSTEM\\CURRENTCONTROLSET\\"):
				base_key = _ensure_key(root, "ControlSet001\\" + subkey[25:])
			elif su == "SYSTEM\\CURRENTCONTROLSET":
				base_key = _ensure_key(root, "ControlSet001")
			elif su.startswith("SYSTEM\\"):
				base_key = _ensure_key(root, subkey[7:])
			elif su == "SYSTEM":
				base_key = root
			else:
				continue
		else:
			continue

		if len(fields) == 2:
			applied += 1
			continue

		vname = expand(fields[2].strip())
		flags_s = expand(fields[3].strip()) if len(fields) >= 4 else ""
		flags = 0
		if flags_s:
			try:
				flags = int(flags_s, 0)
			except ValueError:
				flags = 0

		if flags & 0x00000004:  # FLG_ADDREG_DELVAL
			continue
		if flags & 0x00000010:  # FLG_ADDREG_KEYONLY
			applied += 1
			continue

		raw_vals = [expand(f.strip()) for f in fields[4:]] if len(fields) >= 5 else [""]
		reg_type_bits = flags & 0xFFFF0001
		if reg_type_bits == 0x00010001:  # REG_DWORD
			vstr = raw_vals[0] if raw_vals else "0"
			if len(raw_vals) == 4 and all(len(x) <= 2 for x in raw_vals):
				try:
					b4 = bytes(int(x, 16) for x in raw_vals)
					_set_val(base_key, vname, REG_DWORD, b4)
					applied += 1
					continue
				except ValueError:
					pass
			try:
				dw = int(vstr, 0) & 0xFFFFFFFF
			except ValueError:
				dw = 0
			_set_val(base_key, vname, REG_DWORD, struct.pack("<I", dw))
		elif reg_type_bits == 0x00020000:  # REG_EXPAND_SZ
			_set_val(base_key, vname, REG_EXPAND_SZ, utf16le_z(raw_vals[0] if raw_vals else ""))
		elif reg_type_bits == 0x00010000:  # REG_MULTI_SZ
			items = [x for x in raw_vals if x]
			if flags & 0x00000008:  # FLG_ADDREG_APPEND
				existing = None
				vl = vname.lower()
				for ek, ev in base_key.items():
					if not isinstance(ev, dict) and ek.lower() == vl and ev[0] == REG_MULTI_SZ:
						existing = [s for s in ev[1].decode("utf-16le", errors="ignore").split("\x00") if s]
						break
				if existing:
					for it in items:
						if it not in existing:
							existing.append(it)
					items = existing
			_set_val(base_key, vname, REG_MULTI_SZ, utf16le_multi(items))
		elif reg_type_bits in (0x00000001, 0x00030001):  # REG_BINARY
			b_out = bytearray()
			for tok in raw_vals:
				tok = tok.strip()
				if not tok:
					continue
				try:
					b_out.append(int(tok, 16) & 0xFF)
				except ValueError:
					pass
			_set_val(base_key, vname, REG_BINARY, bytes(b_out))
		else:  # REG_SZ
			_set_val(base_key, vname, REG_SZ, utf16le_z(raw_vals[0] if raw_vals else ""))
		applied += 1
	return applied, unresolved


def _apply_selfreg_inx(
	software_root: dict,
	inx_path: Path,
	mod_path: str,
	add_sections: list[str],
	target_hive: str = "SOFTWARE",
) -> int:
	"""Parse an XP selfreg.inx and merge its AddReg entries into SOFTWARE or DEFAULT (HKCU)."""
	if not inx_path.exists():
		return 0
	raw_lines = inx_path.read_text(encoding="latin1", errors="replace").splitlines()
	sections: dict[str, list[str]] = {}
	cur_sec: str | None = None
	for raw in raw_lines:
		line = _strip_inf_comment(raw).strip()
		if not line:
			continue
		if line.startswith("[") and line.endswith("]"):
			cur_sec = line[1:-1].strip().lower()
			sections.setdefault(cur_sec, [])
		elif cur_sec is not None:
			sections[cur_sec].append(line)

	strings: dict[str, str] = {
		"11": "%SystemRoot%\\system32",
		"25": "%SystemRoot%",
		"_sys_mod_path": mod_path,
		"_mod_path": mod_path,
		"sys_mod_path": mod_path,
		"systemroot": "%SystemRoot%",
		"resourcedir": "%SystemRoot%\\Resources",
		"programfiles": "C:\\Program Files",
		"iexplore": "C:\\Program Files\\Internet Explorer\\iexplore.exe",
		"msiexplore": "C:\\Program Files\\Internet Explorer\\iexplore.exe",
	}
	for sline in sections.get("strings", []):
		if "=" not in sline:
			continue
		k, v = sline.split("=", 1)
		k = k.strip().lower()
		v = v.strip()
		if len(v) >= 2 and v[0] == '"' and v[-1] == '"':
			v = v[1:-1].replace('""', '"')
		strings[k] = v

	tok_re = re.compile(r"%%|%([^%]+)%")

	def expand(s: str) -> str:
		for _ in range(4):
			def repl(m: re.Match[str]) -> str:
				raw_k = m.group(1)
				if raw_k is None:
					return "\x01"
				key = raw_k.lower()
				if key in strings:
					return strings[key]
				return m.group(0)
			ns = tok_re.sub(repl, s)
			if ns == s:
				break
			s = ns
		return s.replace("\x01", "%")

	applied = 0
	for sec_name in add_sections:
		for line in sections.get(sec_name.lower(), []):
			try:
				fields = next(csv.reader([line], skipinitialspace=True))
			except Exception:
				continue
			if len(fields) < 2:
				continue
			hive_tag = fields[0].strip().upper()
			subkey = expand(fields[1].strip())
			if target_hive == "DEFAULT":
				if hive_tag == "HKCU":
					base_key = _ensure_key(software_root, subkey)
				else:
					continue
			elif hive_tag == "HKCR":
				base_key = _ensure_key(software_root, "Classes\\" + subkey)
			elif hive_tag == "HKLM":
				# Only SOFTWARE\... lives in the SOFTWARE hive
				if subkey.upper().startswith("SOFTWARE\\"):
					base_key = _ensure_key(software_root, subkey[9:])
				else:
					continue
			else:
				continue

			# Key-only entry (only 2 fields)
			if len(fields) == 2:
				applied += 1
				continue

			vname = expand(fields[2].strip())
			flags_s = expand(fields[3].strip()) if len(fields) >= 4 else ""
			flags = 0
			if flags_s:
				try:
					flags = int(flags_s, 0)
				except ValueError:
					flags = 0

			if flags & 0x00000004:  # FLG_ADDREG_DELVAL
				continue
			if flags & 0x00000010:  # FLG_ADDREG_KEYONLY
				applied += 1
				continue

			raw_vals = [expand(f.strip()) for f in fields[4:]] if len(fields) >= 5 else [""]
			# Determine registry value type from INF AddReg flags
			reg_type_bits = flags & 0xFFFF0001
			if reg_type_bits == 0x00010001:  # REG_DWORD
				vstr = raw_vals[0] if raw_vals else "0"
				if len(raw_vals) == 4 and all(len(x) <= 2 for x in raw_vals):
					try:
						b4 = bytes(int(x, 16) for x in raw_vals)
						_set_val(base_key, vname, REG_DWORD, b4)
						applied += 1
						continue
					except ValueError:
						pass
				try:
					dw = int(vstr, 0) & 0xFFFFFFFF
				except ValueError:
					dw = 0
				_set_val(base_key, vname, REG_DWORD, struct.pack("<I", dw))
			elif reg_type_bits == 0x00020000:  # REG_EXPAND_SZ
				_set_val(base_key, vname, REG_EXPAND_SZ, utf16le_z(raw_vals[0] if raw_vals else ""))
			elif reg_type_bits == 0x00010000:  # REG_MULTI_SZ
				_set_val(base_key, vname, REG_MULTI_SZ, utf16le_multi([x for x in raw_vals if x]))
			elif reg_type_bits == 0x00000001:  # REG_BINARY
				b_out = bytearray()
				for tok in raw_vals:
					tok = tok.strip()
					if not tok:
						continue
					try:
						b_out.append(int(tok, 16) & 0xFF)
					except ValueError:
						pass
				_set_val(base_key, vname, REG_BINARY, bytes(b_out))
			else:  # REG_SZ
				value = raw_vals[0] if raw_vals else ""
				kind = REG_SZ
				# Our offline %_MOD_PATH% contains %SystemRoot%. COM loads it literally
				# from REG_SZ, so WebBrowser activation fails with ERROR_MOD_NOT_FOUND.
				if not vname and subkey.lower().endswith(r"\inprocserver32") and value.lower().startswith("%systemroot%\\"):
					kind = REG_EXPAND_SZ
				_set_val(base_key, vname, kind, utf16le_z(value))
			applied += 1
	return applied


def make_xp_software_hive(
	out_path: Path, shell: str = "C:\\WINDOWS\\explorer.exe", *, extra_software: dict | None = None,
) -> None:
	inf_dir = XP_ROOT / "mergedcomponents/setupinfs"
	root: dict = {}

	# 1. Base Windows XP SP1 SOFTWARE + Classes from real setupinfs sources
	_apply_setup_inx(root, "SOFTWARE", inf_dir / "hivecls.inx", inf_dir / "usa/hivecls.txt")
	_apply_setup_inx(root, "SOFTWARE", inf_dir / "hivesft.inx", inf_dir / "usa/hivesft.txt")

	# 2. Shell COM CLSIDs, namespace, and file associations from XP selfreg.inx files
	_apply_selfreg_inx(
		root,
		XP_ROOT / "shell/shell32/selfreg.inx",
		"%SystemRoot%\\system32\\shell32.dll",
		[
			"RegShellNamespace", "RegShellObjects", "RegShellViews", "RegShellOther",
			"RegAdvancedOptions", "RegOpenWithStuff", "RegFileTypes", "RegExternal",
			"RegSafeStuff", "RegShellNT", "RegShellNTPro",
		],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "shell/browseui/selfreg.inx",
		"%SystemRoot%\\system32\\browseui.dll",
		["RegBrowser", "RegExternal"],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "shell/shdocvw/selfreg.inx",
		"%SystemRoot%\\system32\\shdocvw.dll",
		["RegControls", "RegBrowser", "RegShell", "AddRegXP"],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "shell/themes/themeui/selfreg.inx",
		"%SystemRoot%\\system32\\themeui.dll",
		["AddRegSection"],
	)
	# Internet Explorer 6 COM, protocol, MIME, image filter, charset, and zone registrations
	_apply_selfreg_inx(
		root,
		XP_ROOT / "shell/ext/mlang/selfreg.inx",
		"%SystemRoot%\\system32\\mlang.dll",
		["MLang.Reg", "MIME.Database.Codepage", "MIME.Database.Charset", "Rfc1766.Reg"],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "inetcore/wininet/dll/selfreg.inx",
		"%SystemRoot%\\system32\\wininet.dll",
		["SSO.Reg"],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "inetcore/urlmon/dll/selfreg.inx",
		"%SystemRoot%\\system32\\urlmon.dll",
		["Zones.RegLM", "TemplatePolicies.RegLM", "ZoneMap.RegLM", "UATokens.RegLM"],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "inetcore/mshtml/imgfilt/imgutil/selfreg.inf",
		"%SystemRoot%\\system32\\imgutil.dll",
		["ImgUtil.Reg"],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "inetcore/mshtml/imgfilt/pngfilt/selfreg.inf",
		"%SystemRoot%\\system32\\pngfilt.dll",
		["PNGFilt.Reg"],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "inetcore/mshtml/src/f3/rsrc/selfreg.inx",
		"%SystemRoot%\\system32\\mshtml.dll",
		[
			"Classes.Reg", "Protocols.Reg", "InetPrint.Reg", "Misc.Reg",
			"FileAssoc.Inst", "MIME.Inst", "Misc.Inst",
			"JPEG.Inst", "JPG.Inst", "JPE.Inst", "PNG.Inst", "PJPG.Inst", "XBM.Inst", "GIF.Inst",
		],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "shell/cpls/inetcpl/selfreg.inx",
		"%SystemRoot%\\system32\\inetcpl.cpl",
		["ao2_reg_hklm", "so_reg_hklm", "so_reg_hklm_adm", "add_NT5", "add_Whistler"],
	)
	_apply_selfreg_inx(
		root,
		XP_ROOT / "shell/ext/shimgvw/selfreg.inx",
		"%SystemRoot%\\system32\\shimgvw.dll",
		["RegAll"],
	)
	_del_key(root, "Microsoft\\Internet Explorer\\AdvancedOptions\\BROWSE\\IEONDESKTOP")
	# themeui is already registered in SOFTWARE above and regsvr32.exe is not staged.
	_del_key(root, "Microsoft\\Active Setup\\Installed Components\\{2C7339CF-2B09-4501-B3F3-F3508C9228ED}")

	# 3. Replace Drivers32 / MCI32 / Fonts with only the drivers & fonts actually staged on Mac99 PPC
	_del_key(root, "Microsoft\\Windows NT\\CurrentVersion\\Drivers32")
	_del_key(root, "Microsoft\\Windows NT\\CurrentVersion\\MCI32")
	_del_key(root, "Microsoft\\Windows NT\\CurrentVersion\\Fonts")
	# Drop unbuilt Control Panel namespace extensions (netshell / mstask) so no nameless folders appear
	_del_key(root, "Microsoft\\Windows\\CurrentVersion\\Explorer\\ControlPanel\\NameSpace\\{7007ACC7-3202-11D1-AAD2-00805FC1270E}")
	_del_key(root, "Microsoft\\Windows\\CurrentVersion\\Explorer\\ControlPanel\\NameSpace\\{D6277990-4C6A-11CF-8D87-00AA0060F5BF}")

	# 4. Mac99 PowerPC override layer (including urlmon.dll C++ self-reg CLSIDs/protocols)
	def _shimgvw_clsid(desc: str) -> dict:
		return {
			"": (REG_SZ, utf16le_z(desc)),
			"InprocServer32": {
				"": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\system32\\shimgvw.dll")),
				"ThreadingModel": (REG_SZ, utf16le_z("Apartment")),
			},
		}

	def _img_assoc(desc: str, icon_idx: int) -> dict:
		return {
			"": (REG_SZ, utf16le_z(desc)),
			"DefaultIcon": {"": (REG_EXPAND_SZ, utf16le_z(f"%SystemRoot%\\system32\\shimgvw.dll,{icon_idx}"))},
			"shell": {
				"open": {
					"command": {"": (REG_EXPAND_SZ, utf16le_z("rundll32.exe %SystemRoot%\\system32\\shimgvw.dll,ImageView_Fullscreen %1"))},
				},
				"edit": {
					"command": {"": (REG_EXPAND_SZ, utf16le_z('"%SystemRoot%\\system32\\mspaint.exe" "%1"'))},
				},
			},
		}

	def _urlmon_clsid(desc: str, threading: str = "Apartment") -> dict:
		return {
			"": (REG_SZ, utf16le_z(desc)),
			"InprocServer32": {
				"": (REG_SZ, utf16le_z("urlmon.dll")),
				"ThreadingModel": (REG_SZ, utf16le_z(threading)),
			},
		}

	def _msxml3_clsid(desc: str, progid: str = "", viprogid: str = "", threading: str = "Both") -> dict:
		d: dict = {
			"": (REG_SZ, utf16le_z(desc)),
			"InprocServer32": {
				"": (REG_SZ, utf16le_z("msxml3.dll")),
				"ThreadingModel": (REG_SZ, utf16le_z(threading)),
			},
			"TypeLib": {"": (REG_SZ, utf16le_z("{F5078F18-C551-11D3-89B9-0000F81FE221}"))},
			"Version": {"": (REG_SZ, utf16le_z("3.0"))},
		}
		if progid:
			d["ProgID"] = {"": (REG_SZ, utf16le_z(progid))}
		if viprogid:
			d["VersionIndependentProgID"] = {"": (REG_SZ, utf16le_z(viprogid))}
		return d

	def _progid(desc: str, clsid: str, olescript: bool = False) -> dict:
		d: dict = {
			"": (REG_SZ, utf16le_z(desc)),
			"CLSID": {"": (REG_SZ, utf16le_z(clsid))},
		}
		if olescript:
			d["OLEScript"] = {}
		return d

	_merge_tree(root, {
		"Classes": {
			".wav": {"": (REG_SZ, utf16le_z("soundrec"))},
			"soundrec": {
				"": (REG_SZ, utf16le_z("Wave Sound")),
				"shell": {"open": {"command": {"": (REG_EXPAND_SZ, utf16le_z('%SystemRoot%\\system32\\mplay32.exe "%1"'))}}},
			},
			"CLSID": {
				# Registered by regsvr32 on XP setup; bare names resolve per architecture (system32 vs SysWOW32).
				"{0000002F-0000-0000-C000-000000000046}": {
					"": (REG_SZ, utf16le_z("CLSID_RecordInfo")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("oleaut32.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Both")),
					},
				},
				"{B5866878-BD99-11D0-B04B-00C04FD91550}": {
					"": (REG_SZ, utf16le_z("TypeFactory")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("rpcrt4.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Both")),
					},
				},
				# shimgvw.dll ATL objects (Preview control + GDI+ thumbnail extractors)
				"{50F16B26-467E-11D1-8271-00C04FC3183B}": {
					"": (REG_SZ, utf16le_z("Preview Class")),
					"ProgID": {"": (REG_SZ, utf16le_z("Preview.Preview.1"))},
					"VersionIndependentProgID": {"": (REG_SZ, utf16le_z("Preview.Preview"))},
					"InprocServer32": {
						"": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\system32\\shimgvw.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Apartment")),
					},
					"TypeLib": {"": (REG_SZ, utf16le_z("{50F16B18-467E-11D1-8271-00C04FC3183B}"))},
					"Version": {"": (REG_SZ, utf16le_z("1.0"))},
				},
				"{3F30C968-480A-4C6C-862D-EFC0897BB84B}": _shimgvw_clsid("GDI+ file thumbnail extractor"),
				"{9DBD2C50-62AD-11d0-B806-00C04FD706EC}": _shimgvw_clsid("Summary Info Thumbnail handler (DOCFILES)"),
				"{EAB841A0-9550-11cf-8C16-00805F1408F3}": _shimgvw_clsid("HTML Thumbnail Extractor"),
				"{B15B8DC0-C7E1-11d0-8680-00AA00BDCB71}": _urlmon_clsid("SoftDist"),
				"{79eac9e0-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("URL Moniker"),
				"{79eac9f1-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("URLMoniker ProxyStub Factory"),
				"{79eac9f2-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("Async BindCtx"),
				"{79eac9e2-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("http: Asynchronous Pluggable Protocol Handler"),
				"{79eac9e3-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("ftp: Asynchronous Pluggable Protocol Handler"),
				"{79eac9e4-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("gopher: Asynchronous Pluggable Protocol Handler"),
				"{79eac9e5-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("https: Asynchronous Pluggable Protocol Handler"),
				"{79eac9e6-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("mk: Asynchronous Pluggable Protocol Handler"),
				"{79eac9e7-baf9-11ce-8c82-00aa004ba90b}": _urlmon_clsid("file:, local: Asynchronous Pluggable Protocol Handler"),
				"{3dd53d40-7b8b-11D0-b013-00aa0059ce02}": _urlmon_clsid("CDL: Asynchronous Pluggable Protocol Handler"),
				"{7b8a2d94-0ac9-11d1-896c-00c04Fb6bfc4}": _urlmon_clsid("Security Manager", "Both"),
				"{7b8a2d95-0ac9-11d1-896c-00c04Fb6bfc4}": _urlmon_clsid("URL Zone Manager", "Both"),
				"{32B533BB-EDAE-11d0-BD5A-00AA00B92AF1}": _urlmon_clsid("AP Class Install Handler filter"),
				"{8f6b0360-b80d-11d0-a9b3-006097942311}": _urlmon_clsid("AP lzdhtml encoding/decoding Filter"),
				"{54c37cd0-d944-11d0-a9f4-006097942311}": _urlmon_clsid("Standard Encoding Filter Factory"),
				"{F414C260-6AC0-11CF-B6D1-00AA00BBBB58}": {
					"": (REG_SZ, utf16le_z("JScript Language")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("jscript.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Both")),
					},
					"ProgID": {"": (REG_SZ, utf16le_z("JScript"))},
					"OLEScript": {},
					"Implemented Categories": {
						"{F0B7A1A1-9847-11CF-8F20-00805F2CD064}": {},
						"{F0B7A1A2-9847-11CF-8F20-00805F2CD064}": {},
					},
				},
				"{F414C261-6AC0-11CF-B6D1-00AA00BBBB58}": {
					"": (REG_SZ, utf16le_z("JScript Language Authoring")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("jscript.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Both")),
					},
					"ProgID": {"": (REG_SZ, utf16le_z("JScript Author"))},
					"OLEScript": {},
					"Implemented Categories": {
						"{0AEE2A92-BCBB-11D0-8C72-00C04FC2B085}": {},
					},
				},
				"{F414C262-6AC0-11CF-B6D1-00AA00BBBB58}": {
					"": (REG_SZ, utf16le_z("JScript Language Encoding")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("jscript.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Both")),
					},
					"ProgID": {"": (REG_SZ, utf16le_z("JScript.Encode"))},
					"OLEScript": {},
					"Implemented Categories": {
						"{F0B7A1A1-9847-11CF-8F20-00805F2CD064}": {},
						"{F0B7A1A2-9847-11CF-8F20-00805F2CD064}": {},
						"{F0B7A1A3-9847-11CF-8F20-00805F2CD064}": {},
					},
				},
				# VBScript Active Scripting engine + VBScript.RegExp
				"{B54F3741-5B07-11CF-A4B0-00AA004A55E8}": {
					"": (REG_SZ, utf16le_z("VB Script Language")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("vbscript.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Both")),
					},
					"ProgID": {"": (REG_SZ, utf16le_z("VBScript"))},
					"OLEScript": {},
					"Implemented Categories": {
						"{F0B7A1A1-9847-11CF-8F20-00805F2CD064}": {},
						"{F0B7A1A2-9847-11CF-8F20-00805F2CD064}": {},
					},
				},
				"{B54F3742-5B07-11CF-A4B0-00AA004A55E8}": {
					"": (REG_SZ, utf16le_z("VB Script Language Authoring")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("vbscript.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Both")),
					},
					"ProgID": {"": (REG_SZ, utf16le_z("VBScript Author"))},
					"OLEScript": {},
					"Implemented Categories": {
						"{0AEE2A92-BCBB-11D0-8C72-00C04FC2B085}": {},
					},
				},
				"{B54F3743-5B07-11CF-A4B0-00AA004A55E8}": {
					"": (REG_SZ, utf16le_z("VB Script Language Encoding")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("vbscript.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Both")),
					},
					"ProgID": {"": (REG_SZ, utf16le_z("VBScript.Encode"))},
					"OLEScript": {},
					"Implemented Categories": {
						"{F0B7A1A1-9847-11CF-8F20-00805F2CD064}": {},
						"{F0B7A1A2-9847-11CF-8F20-00805F2CD064}": {},
						"{F0B7A1A3-9847-11CF-8F20-00805F2CD064}": {},
					},
				},
				"{3F4DACA4-160D-11D2-A8E9-00104B365C9F}": {
					"": (REG_SZ, utf16le_z("VBScript Regular Expression")),
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("vbscript.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Apartment")),
					},
					"ProgID": {"": (REG_SZ, utf16le_z("VBScript.RegExp"))},
					"TypeLib": {"": (REG_SZ, utf16le_z("{3F4DACA7-160D-11D2-A8E9-00104B365C9F}"))},
					"Version": {"": (REG_SZ, utf16le_z("5.5"))},
				},
				# MSXML 3.0 (DOM, XPath, XSLT, SAX2, MXWriter, XMLSchemaCache, XMLHTTP, ServerXMLHTTP)
				"{2933BF90-7B36-11D2-B20E-00C04F983E60}": _msxml3_clsid("XML DOM Document", "Microsoft.XMLDOM.1.0", "Microsoft.XMLDOM"),
				"{F6D90F11-9C73-11D3-B32E-00C04F990BB4}": _msxml3_clsid("XML DOM Document", "Msxml2.DOMDocument", "Msxml2.DOMDocument"),
				"{F5078F1B-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML DOM Document 2.6", "Msxml2.DOMDocument.2.6", "Msxml2.DOMDocument"),
				"{F5078F32-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML DOM Document 3.0", "Msxml2.DOMDocument.3.0", "Msxml2.DOMDocument"),
				"{2933BF91-7B36-11D2-B20E-00C04F983E60}": _msxml3_clsid("Free threaded XML DOM Document", "Microsoft.FreeThreadedXMLDOM.1.0", "Microsoft.FreeThreadedXMLDOM"),
				"{F6D90F12-9C73-11D3-B32E-00C04F990BB4}": _msxml3_clsid("Free threaded XML DOM Document", "Msxml2.FreeThreadedDOMDocument", "Msxml2.FreeThreadedDOMDocument"),
				"{F5078F1C-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("Free threaded XML DOM Document 2.6", "Msxml2.FreeThreadedDOMDocument.2.6", "Msxml2.FreeThreadedDOMDocument"),
				"{F5078F33-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("Free threaded XML DOM Document 3.0", "Msxml2.FreeThreadedDOMDocument.3.0", "Msxml2.FreeThreadedDOMDocument"),
				"{ED8C108E-4349-11D2-91A4-00C04F7969E8}": _msxml3_clsid("XML HTTP Request", "Microsoft.XMLHTTP.1.0", "Microsoft.XMLHTTP", "Apartment"),
				"{F6D90F16-9C73-11D3-B32E-00C04F990BB4}": _msxml3_clsid("XML HTTP", "Msxml2.XMLHTTP", "Msxml2.XMLHTTP", "Apartment"),
				"{F5078F1E-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML HTTP 2.6", "Msxml2.XMLHTTP.2.6", "Msxml2.XMLHTTP", "Apartment"),
				"{F5078F35-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML HTTP 3.0", "Msxml2.XMLHTTP.3.0", "Msxml2.XMLHTTP", "Apartment"),
				"{AFBA6B42-5692-48EA-8141-DC517DCF0EF1}": _msxml3_clsid("Server XML HTTP", "Msxml2.ServerXMLHTTP", "Msxml2.ServerXMLHTTP", "Apartment"),
				"{AFB40FFD-B609-40A3-9828-F88BBE11E4E3}": _msxml3_clsid("Server XML HTTP 3.0", "Msxml2.ServerXMLHTTP.3.0", "Msxml2.ServerXMLHTTP", "Apartment"),
				"{373984C9-B845-449B-91E7-45AC83036ADE}": _msxml3_clsid("XML Schema Cache", "Msxml2.XMLSchemaCache", "Msxml2.XMLSchemaCache"),
				"{F5078F1D-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML Schema Cache 2.6", "Msxml2.XMLSchemaCache.2.6", "Msxml2.XMLSchemaCache"),
				"{F5078F34-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML Schema Cache 3.0", "Msxml2.XMLSchemaCache.3.0", "Msxml2.XMLSchemaCache"),
				"{2933BF94-7B36-11D2-B20E-00C04F983E60}": _msxml3_clsid("XSL Template", "Msxml2.XSLTemplate", "Msxml2.XSLTemplate"),
				"{F5078F21-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XSL Template 2.6", "Msxml2.XSLTemplate.2.6", "Msxml2.XSLTemplate"),
				"{F5078F36-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XSL Template 3.0", "Msxml2.XSLTemplate.3.0", "Msxml2.XSLTemplate"),
				"{079AA557-4A18-424A-8EEE-E39F0A8D41B9}": _msxml3_clsid("SAX XML Reader", "Msxml2.SAXXMLReader", "Msxml2.SAXXMLReader"),
				"{3124C396-FB13-4836-A6AD-1317F1713688}": _msxml3_clsid("SAX XML Reader 3.0", "Msxml2.SAXXMLReader.3.0", "Msxml2.SAXXMLReader"),
				"{FC220AD8-A72A-4EE8-926E-0B7AD152A020}": _msxml3_clsid("MXXMLWriter", "Msxml2.MXXMLWriter", "Msxml2.MXXMLWriter"),
				"{3D813DFE-6C91-4A4E-8F41-04346A841D9C}": _msxml3_clsid("MXXMLWriter 3.0", "Msxml2.MXXMLWriter.3.0", "Msxml2.MXXMLWriter"),
				"{A4C23EC3-6B70-4466-9127-550077239978}": _msxml3_clsid("MXHTMLWriter", "Msxml2.MXHTMLWriter", "Msxml2.MXHTMLWriter"),
				"{853D1540-C1A7-4AA9-A226-4D3BD301146D}": _msxml3_clsid("MXHTMLWriter 3.0", "Msxml2.MXHTMLWriter.3.0", "Msxml2.MXHTMLWriter"),
				"{4DD441AD-526D-4A77-9F1B-9841ED802FB0}": _msxml3_clsid("SAXAttributes", "Msxml2.SAXAttributes", "Msxml2.SAXAttributes"),
				"{3E784A01-F3AE-4DC0-9354-9526B9370EBA}": _msxml3_clsid("SAXAttributes 3.0", "Msxml2.SAXAttributes.3.0", "Msxml2.SAXAttributes"),
				"{88D969D5-F192-11D4-A65F-0040963251E5}": _msxml3_clsid("MXNamespaceManager", "Msxml2.MXNamespaceManager", "Msxml2.MXNamespaceManager"),
				"{F5078F19-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML Parser", "Msxml2.XMLParser", "Msxml2.XMLParser"),
				"{F5078F20-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML Parser 2.6", "Msxml2.XMLParser.2.6", "Msxml2.XMLParser"),
				"{F5078F31-C551-11D3-89B9-0000F81FE221}": _msxml3_clsid("XML Parser 3.0", "Msxml2.XMLParser.3.0", "Msxml2.XMLParser"),
				"{CFC399AF-D876-11D0-9C10-00C04FC99C8E}": _msxml3_clsid("XML Document", "msxml", "msxml", "Apartment"),
				"{48123BC4-99D9-11D1-A6B3-00C04FD91555}": _msxml3_clsid("XML Document", "xmlfile", "xmlfile", "Apartment"),
				"{3050F4F5-98B5-11CF-BB82-00AA00BDCE0B}": {
					"": (REG_SZ, utf16le_z("Trident HTMLEditor")),
					"ProgID": {"": (REG_SZ, utf16le_z("Trident.HTMLEditor.1"))},
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("mshtmled.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Apartment")),
					},
				},
				"{3050F494-98B5-11CF-BB82-00AA00BDCE0B}": {
					"": (REG_SZ, utf16le_z("Trident Editing Command Target")),
					"ProgID": {"": (REG_SZ, utf16le_z("Trident.Mshtmled.1"))},
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("mshtmled.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Apartment")),
					},
				},
				"{3050F4E1-98B5-11CF-BB82-00AA00BDCE0B}": {
					"": (REG_SZ, utf16le_z("HtmlDlgHelper Class")),
					"ProgID": {"": (REG_SZ, utf16le_z("HtmlDlgHelper.HtmlDlgHelper.1"))},
					"VersionIndependentProgID": {"": (REG_SZ, utf16le_z("HtmlDlgHelper.HtmlDlgHelper"))},
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("mshtmled.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Apartment")),
					},
				},
				"{3050F819-98B5-11CF-BB82-00AA00BDCE0B}": {
					"": (REG_SZ, utf16le_z("HtmlDlgSafeHelper Class")),
					"ProgID": {"": (REG_SZ, utf16le_z("HtmlDlgSafeHelper.HtmlDlgSafeHelper.1"))},
					"VersionIndependentProgID": {"": (REG_SZ, utf16le_z("HtmlDlgSafeHelper.HtmlDlgSafeHelper"))},
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("mshtmled.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Apartment")),
					},
				},
				"{3050F4EC-98B5-11CF-BB82-00AA00BDCE0B}": {
					"": (REG_SZ, utf16le_z("CFontsOption Class")),
					"ProgID": {"": (REG_SZ, utf16le_z("FontsOption.FontsOption.1"))},
					"VersionIndependentProgID": {"": (REG_SZ, utf16le_z("FontsOption.FontsOption"))},
					"InprocServer32": {
						"": (REG_SZ, utf16le_z("mshtmled.dll")),
						"ThreadingModel": (REG_SZ, utf16le_z("Apartment")),
					},
				},
			},
			"Trident.HTMLEditor.1": {
				"": (REG_SZ, utf16le_z("Trident HTMLEditor")),
				"CLSID": {"": (REG_SZ, utf16le_z("{3050F4F5-98B5-11CF-BB82-00AA00BDCE0B}"))},
			},
			"Trident.Mshtmled.1": {
				"": (REG_SZ, utf16le_z("Trident Editing Command Target")),
				"CLSID": {"": (REG_SZ, utf16le_z("{3050F494-98B5-11CF-BB82-00AA00BDCE0B}"))},
			},
			"Component Categories": {
				"{F0B7A1A1-9847-11CF-8F20-00805F2CD064}": {"409": (REG_SZ, utf16le_z("Active Scripting Engine"))},
				"{F0B7A1A2-9847-11CF-8F20-00805F2CD064}": {"409": (REG_SZ, utf16le_z("Active Scripting Engine with Parsing"))},
				"{F0B7A1A3-9847-11CF-8F20-00805F2CD064}": {"409": (REG_SZ, utf16le_z("Active Scripting Engine with Encoding"))},
				"{0AEE2A92-BCBB-11D0-8C72-00C04FC2B085}": {"409": (REG_SZ, utf16le_z("Active Scripting Engine with Authoring"))},
			},
			"JScript": {
				"": (REG_SZ, utf16le_z("JScript Language")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C260-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			"JavaScript": {
				"": (REG_SZ, utf16le_z("JScript Language")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C260-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			"JavaScript1.1": {
				"": (REG_SZ, utf16le_z("JScript Language")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C260-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			"JavaScript1.2": {
				"": (REG_SZ, utf16le_z("JScript Language")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C260-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			"JavaScript1.3": {
				"": (REG_SZ, utf16le_z("JScript Language")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C260-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			"ECMAScript": {
				"": (REG_SZ, utf16le_z("JScript Language")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C260-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			"LiveScript": {
				"": (REG_SZ, utf16le_z("JScript Language")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C260-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			"JScript.Encode": {
				"": (REG_SZ, utf16le_z("JScript Language Encoding")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C262-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			"JScript Author": {
				"": (REG_SZ, utf16le_z("JScript Language Authoring")),
				"CLSID": {"": (REG_SZ, utf16le_z("{F414C261-6AC0-11CF-B6D1-00AA00BBBB58}"))},
				"OLEScript": {},
			},
			# VBScript ProgIDs
			"VBScript": _progid("VB Script Language", "{B54F3741-5B07-11CF-A4B0-00AA004A55E8}", olescript=True),
			"VBS": _progid("VB Script Language", "{B54F3741-5B07-11CF-A4B0-00AA004A55E8}", olescript=True),
			"VBScript Author": _progid("VB Script Language Authoring", "{B54F3742-5B07-11CF-A4B0-00AA004A55E8}", olescript=True),
			"VBS Author": _progid("VB Script Language Authoring", "{B54F3742-5B07-11CF-A4B0-00AA004A55E8}", olescript=True),
			"VBScript.Encode": _progid("VB Script Language Encoding", "{B54F3743-5B07-11CF-A4B0-00AA004A55E8}", olescript=True),
			"VBScript.RegExp": _progid("VBScript Regular Expression", "{3F4DACA4-160D-11D2-A8E9-00104B365C9F}", olescript=True),
			# MSXML 3.0 ProgIDs
			"Microsoft.XMLDOM": _progid("XML DOM Document", "{2933BF90-7B36-11D2-B20E-00C04F983E60}"),
			"Microsoft.XMLDOM.1.0": _progid("XML DOM Document", "{2933BF90-7B36-11D2-B20E-00C04F983E60}"),
			"MSXML.DOMDocument": _progid("XML DOM Document", "{2933BF90-7B36-11D2-B20E-00C04F983E60}"),
			"Microsoft.FreeThreadedXMLDOM": _progid("Free threaded XML DOM Document", "{2933BF91-7B36-11D2-B20E-00C04F983E60}"),
			"Microsoft.FreeThreadedXMLDOM.1.0": _progid("Free threaded XML DOM Document", "{2933BF91-7B36-11D2-B20E-00C04F983E60}"),
			"Microsoft.XMLHTTP": _progid("XML HTTP Request", "{ED8C108E-4349-11D2-91A4-00C04F7969E8}"),
			"Microsoft.XMLHTTP.1.0": _progid("XML HTTP Request", "{ED8C108E-4349-11D2-91A4-00C04F7969E8}"),
			"Msxml2.DOMDocument": _progid("XML DOM Document", "{F6D90F11-9C73-11D3-B32E-00C04F990BB4}"),
			"Msxml2.DOMDocument.2.6": _progid("XML DOM Document 2.6", "{F5078F1B-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.DOMDocument.3.0": _progid("XML DOM Document 3.0", "{F5078F32-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.FreeThreadedDOMDocument": _progid("Free threaded XML DOM Document", "{F6D90F12-9C73-11D3-B32E-00C04F990BB4}"),
			"Msxml2.FreeThreadedDOMDocument.2.6": _progid("Free threaded XML DOM Document 2.6", "{F5078F1C-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.FreeThreadedDOMDocument.3.0": _progid("Free threaded XML DOM Document 3.0", "{F5078F33-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.XMLHTTP": _progid("XML HTTP", "{F6D90F16-9C73-11D3-B32E-00C04F990BB4}"),
			"Msxml2.XMLHTTP.2.6": _progid("XML HTTP 2.6", "{F5078F1E-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.XMLHTTP.3.0": _progid("XML HTTP 3.0", "{F5078F35-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.ServerXMLHTTP": _progid("Server XML HTTP", "{AFBA6B42-5692-48EA-8141-DC517DCF0EF1}"),
			"Msxml2.ServerXMLHTTP.3.0": _progid("Server XML HTTP 3.0", "{AFB40FFD-B609-40A3-9828-F88BBE11E4E3}"),
			"Msxml2.XMLSchemaCache": _progid("XML Schema Cache", "{373984C9-B845-449B-91E7-45AC83036ADE}"),
			"Msxml2.XMLSchemaCache.2.6": _progid("XML Schema Cache 2.6", "{F5078F1D-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.XMLSchemaCache.3.0": _progid("XML Schema Cache 3.0", "{F5078F34-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.XSLTemplate": _progid("XSL Template", "{2933BF94-7B36-11D2-B20E-00C04F983E60}"),
			"Msxml2.XSLTemplate.2.6": _progid("XSL Template 2.6", "{F5078F21-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.XSLTemplate.3.0": _progid("XSL Template 3.0", "{F5078F36-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.SAXXMLReader": _progid("SAX XML Reader", "{079AA557-4A18-424A-8EEE-E39F0A8D41B9}"),
			"Msxml2.SAXXMLReader.3.0": _progid("SAX XML Reader 3.0", "{3124C396-FB13-4836-A6AD-1317F1713688}"),
			"Msxml2.MXXMLWriter": _progid("MXXMLWriter", "{FC220AD8-A72A-4EE8-926E-0B7AD152A020}"),
			"Msxml2.MXXMLWriter.3.0": _progid("MXXMLWriter 3.0", "{3D813DFE-6C91-4A4E-8F41-04346A841D9C}"),
			"Msxml2.MXHTMLWriter": _progid("MXHTMLWriter", "{A4C23EC3-6B70-4466-9127-550077239978}"),
			"Msxml2.MXHTMLWriter.3.0": _progid("MXHTMLWriter 3.0", "{853D1540-C1A7-4AA9-A226-4D3BD301146D}"),
			"Msxml2.SAXAttributes": _progid("SAXAttributes", "{4DD441AD-526D-4A77-9F1B-9841ED802FB0}"),
			"Msxml2.SAXAttributes.3.0": _progid("SAXAttributes 3.0", "{3E784A01-F3AE-4DC0-9354-9526B9370EBA}"),
			"Msxml2.MXNamespaceManager": _progid("MXNamespaceManager", "{88D969D5-F192-11D4-A65F-0040963251E5}"),
			"Msxml2.XMLParser": _progid("XML Parser", "{F5078F19-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.XMLParser.2.6": _progid("XML Parser 2.6", "{F5078F20-C551-11D3-89B9-0000F81FE221}"),
			"Msxml2.XMLParser.3.0": _progid("XML Parser 3.0", "{F5078F31-C551-11D3-89B9-0000F81FE221}"),
			"Preview.Preview": _progid("Preview Class", "{50F16B26-467E-11D1-8271-00C04FC3183B}"),
			"Preview.Preview.1": _progid("Preview Class", "{50F16B26-467E-11D1-8271-00C04FC3183B}"),
			".rtf": {"": (REG_SZ, utf16le_z("rtffile"))},
			"rtffile": {
				"": (REG_SZ, utf16le_z("Rich Text Format")),
				"DefaultIcon": {"": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\system32\\wordpad.exe,1"))},
				"shell": {
					"open": {
						"command": {"": (REG_EXPAND_SZ, utf16le_z('"%SystemRoot%\\system32\\wordpad.exe" "%1"'))},
					},
				},
			},
			".bmp": {"": (REG_SZ, utf16le_z("Paint.Picture")), "PerceivedType": (REG_SZ, utf16le_z("image"))},
			".png": {"": (REG_SZ, utf16le_z("pngfile")), "PerceivedType": (REG_SZ, utf16le_z("image"))},
			".jpg": {"": (REG_SZ, utf16le_z("jpegfile")), "PerceivedType": (REG_SZ, utf16le_z("image"))},
			".jpeg": {"": (REG_SZ, utf16le_z("jpegfile")), "PerceivedType": (REG_SZ, utf16le_z("image"))},
			".gif": {"": (REG_SZ, utf16le_z("giffile")), "PerceivedType": (REG_SZ, utf16le_z("image"))},
			"Paint.Picture": _img_assoc("Bitmap Image", 1),
			"giffile": _img_assoc("GIF Image", 2),
			"jpegfile": _img_assoc("JPEG Image", 3),
			"pngfile": _img_assoc("PNG Image", 3),
			"PROTOCOLS": {
				"Handler": {
					"http": {
						"": (REG_SZ, utf16le_z("http: Asynchronous Pluggable Protocol Handler")),
						"CLSID": (REG_SZ, utf16le_z("{79eac9e2-baf9-11ce-8c82-00aa004ba90b}")),
					},
					"ftp": {
						"": (REG_SZ, utf16le_z("ftp: Asynchronous Pluggable Protocol Handler")),
						"CLSID": (REG_SZ, utf16le_z("{79eac9e3-baf9-11ce-8c82-00aa004ba90b}")),
					},
					"gopher": {
						"": (REG_SZ, utf16le_z("gopher: Asynchronous Pluggable Protocol Handler")),
						"CLSID": (REG_SZ, utf16le_z("{79eac9e4-baf9-11ce-8c82-00aa004ba90b}")),
					},
					"https": {
						"": (REG_SZ, utf16le_z("https: Asynchronous Pluggable Protocol Handler")),
						"CLSID": (REG_SZ, utf16le_z("{79eac9e5-baf9-11ce-8c82-00aa004ba90b}")),
					},
					"mk": {
						"": (REG_SZ, utf16le_z("mk: Asynchronous Pluggable Protocol Handler")),
						"CLSID": (REG_SZ, utf16le_z("{79eac9e6-baf9-11ce-8c82-00aa004ba90b}")),
					},
					"file": {
						"": (REG_SZ, utf16le_z("file:, local: Asynchronous Pluggable Protocol Handler")),
						"CLSID": (REG_SZ, utf16le_z("{79eac9e7-baf9-11ce-8c82-00aa004ba90b}")),
					},
					"local": {
						"": (REG_SZ, utf16le_z("file:, local: Asynchronous Pluggable Protocol Handler")),
						"CLSID": (REG_SZ, utf16le_z("{79eac9e7-baf9-11ce-8c82-00aa004ba90b}")),
					},
					"cdl": {
						"": (REG_SZ, utf16le_z("CDL: Asynchronous Pluggable Protocol Handler")),
						"CLSID": (REG_SZ, utf16le_z("{3dd53d40-7b8b-11D0-b013-00aa0059ce02}")),
					},
				},
				"Filter": {
					"Class Install Handler": {
						"": (REG_SZ, utf16le_z("AP Class Install Handler filter")),
						"CLSID": (REG_SZ, utf16le_z("{32B533BB-EDAE-11d0-BD5A-00AA00B92AF1}")),
					},
					"lzdhtml": {
						"": (REG_SZ, utf16le_z("AP lzdhtml encoding/decoding Filter")),
						"CLSID": (REG_SZ, utf16le_z("{8f6b0360-b80d-11d0-a9b3-006097942311}")),
					},
					"deflate": {
						"": (REG_SZ, utf16le_z("AP Deflate Encoding/Decoding Filter")),
						"CLSID": (REG_SZ, utf16le_z("{8f6b0360-b80d-11d0-a9b3-006097942311}")),
					},
					"gzip": {
						"": (REG_SZ, utf16le_z("AP GZIP Encoding/Decoding Filter")),
						"CLSID": (REG_SZ, utf16le_z("{8f6b0360-b80d-11d0-a9b3-006097942311}")),
					},
				},
			},
			"TypeLib": {
				"{00020430-0000-0000-C000-000000000046}": {
					"2.0": {
						"": (REG_SZ, utf16le_z("OLE Automation")),
						"0": {"win32": {"": (REG_SZ, utf16le_z("C:\\WINDOWS\\system32\\stdole2.tlb"))}},
					},
				},
				"{3050F1C5-98B5-11CF-BB82-00AA00BDCE0B}": {
					"4.0": {
						"": (REG_SZ, utf16le_z("Microsoft HTML Object Library")),
						"0": {"win32": {"": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\system32\\mshtml.tlb"))}},
					},
				},
				"{50F16B18-467E-11D1-8271-00C04FC3183B}": {
					"1.0": {
						"": (REG_SZ, utf16le_z("Preview 1.0 Type Library")),
						"0": {"win32": {"": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\system32\\shimgvw.dll"))}},
					},
				},
				"{F5078F18-C551-11D3-89B9-0000F81FE221}": {
					"3.0": {
						"": (REG_SZ, utf16le_z("Microsoft XML, v3.0")),
						"0": {"win32": {"": (REG_SZ, utf16le_z("C:\\WINDOWS\\system32\\msxml3.dll"))}},
					},
				},
				"{3F4DACA7-160D-11D2-A8E9-00104B365C9F}": {
					"1.0": {
						"": (REG_SZ, utf16le_z("Microsoft VBScript Regular Expressions 1.0")),
						"0": {"win32": {"": (REG_SZ, utf16le_z("C:\\WINDOWS\\system32\\vbscript.dll\\2"))}},
					},
					"5.5": {
						"": (REG_SZ, utf16le_z("Microsoft VBScript Regular Expressions 5.5")),
						"0": {"win32": {"": (REG_SZ, utf16le_z("C:\\WINDOWS\\system32\\vbscript.dll\\3"))}},
					},
				},
				"{3EEF9758-35FC-11D1-8CE4-00C04FC2B185}": {
					"1.0": {
						"": (REG_SZ, utf16le_z("Microsoft VBScript Globals")),
						"0": {"win32": {"": (REG_SZ, utf16le_z("C:\\WINDOWS\\system32\\vbscript.dll"))}},
					},
				},
			},
			".htm": {
				"": (REG_SZ, utf16le_z("htmlfile")),
				"Content Type": (REG_SZ, utf16le_z("text/html")),
			},
			".html": {
				"": (REG_SZ, utf16le_z("htmlfile")),
				"Content Type": (REG_SZ, utf16le_z("text/html")),
			},
			"htmlfile": {
				"": (REG_SZ, utf16le_z("HTML Document")),
				"DefaultIcon": {"": (REG_SZ, utf16le_z("C:\\Program Files\\Internet Explorer\\iexplore.exe,1"))},
				"shell": {
					"open": {
						"command": {"": (REG_SZ, utf16le_z('"C:\\Program Files\\Internet Explorer\\iexplore.exe" "%1"'))},
					},
				},
			},
			".url": {
				"": (REG_SZ, utf16le_z("InternetShortcut")),
			},
			"InternetShortcut": {
				"": (REG_SZ, utf16le_z("Internet Shortcut")),
				"IsShortcut": (REG_SZ, utf16le_z("")),
				"shell": {
					"open": {
						"command": {"": (REG_SZ, utf16le_z("rundll32.exe shdocvw.dll,OpenURL %l"))},
					},
				},
			},
			"http": {
				"": (REG_SZ, utf16le_z("URL:HyperText Transfer Protocol")),
				"URL Protocol": (REG_SZ, utf16le_z("")),
				"shell": {
					"open": {
						"command": {"": (REG_SZ, utf16le_z('"C:\\Program Files\\Internet Explorer\\iexplore.exe" "%1"'))},
					},
				},
			},
			"https": {
				"": (REG_SZ, utf16le_z("URL:HyperText Transfer Protocol with Privacy")),
				"URL Protocol": (REG_SZ, utf16le_z("")),
				"shell": {
					"open": {
						"command": {"": (REG_SZ, utf16le_z('"C:\\Program Files\\Internet Explorer\\iexplore.exe" "%1"'))},
					},
				},
			},
		},
		"Microsoft": {
			"Internet Explorer": {
				"Version": (REG_SZ, utf16le_z("6.0.2800.1106")),
				"Build": (REG_SZ, utf16le_z("62800.1106")),
			},
			"Windows": {
				"CurrentVersion": {
					"App Paths": {
						"IEXPLORE.EXE": {
							"": (REG_SZ, utf16le_z("C:\\Program Files\\Internet Explorer\\iexplore.exe")),
							"Path": (REG_SZ, utf16le_z("C:\\Program Files\\Internet Explorer;")),
						},
						"pinball.exe": {
							"": (REG_SZ, utf16le_z("C:\\Program Files\\Windows NT\\Pinball\\PINBALL.EXE")),
							"Path": (REG_SZ, utf16le_z("C:\\Program Files\\Windows NT\\Pinball")),
						},
					},
					"DateTime": {
						"Servers": {
							"": (REG_SZ, utf16le_z("1")),
							"1": (REG_SZ, utf16le_z("time.windows.com")),
							"2": (REG_SZ, utf16le_z("time.nist.gov")),
							"3": (REG_SZ, utf16le_z("pool.ntp.org")),
						},
					},
					"Explorer": {
						"Desktop": {
							"NameSpace": {
								"{450D8FBA-AD25-11D0-98A8-0800361B1103}": {"": (REG_SZ, utf16le_z("My Documents"))},
								"{645FF040-5081-101B-9F08-00AA002F954E}": {"": (REG_SZ, utf16le_z("Recycle Bin"))},
							},
						},
						"HideDesktopIcons": {
							"ClassicStartMenu": {
								"{20D04FE0-3AEA-1069-A2D8-08002B30309D}": (REG_DWORD, struct.pack("<I", 0)),
								"{450D8FBA-AD25-11D0-98A8-0800361B1103}": (REG_DWORD, struct.pack("<I", 0)),
								"{645FF040-5081-101B-9F08-00AA002F954E}": (REG_DWORD, struct.pack("<I", 0)),
							},
							"NewStartPanel": {
								"{20D04FE0-3AEA-1069-A2D8-08002B30309D}": (REG_DWORD, struct.pack("<I", 0)),
								"{450D8FBA-AD25-11D0-98A8-0800361B1103}": (REG_DWORD, struct.pack("<I", 0)),
								"{645FF040-5081-101B-9F08-00AA002F954E}": (REG_DWORD, struct.pack("<I", 0)),
							},
						},
						"Shell Folders": {
							"Common Desktop": (REG_SZ, utf16le_z("C:\\Documents and Settings\\All Users\\Desktop")),
							"Common Start Menu": (REG_SZ, utf16le_z("C:\\Documents and Settings\\All Users\\Start Menu")),
							"Common Programs": (REG_SZ, utf16le_z("C:\\Documents and Settings\\All Users\\Start Menu\\Programs")),
							"Common Startup": (REG_SZ, utf16le_z("C:\\Documents and Settings\\All Users\\Start Menu\\Programs\\Startup")),
							"Common Documents": (REG_SZ, utf16le_z("C:\\Documents and Settings\\All Users\\Documents")),
							"Common AppData": (REG_SZ, utf16le_z("C:\\Documents and Settings\\All Users\\Application Data")),
						},
						"User Shell Folders": {
							"Common Desktop": (REG_EXPAND_SZ, utf16le_z("%ALLUSERSPROFILE%\\Desktop")),
							"Common Start Menu": (REG_EXPAND_SZ, utf16le_z("%ALLUSERSPROFILE%\\Start Menu")),
							"Common Programs": (REG_EXPAND_SZ, utf16le_z("%ALLUSERSPROFILE%\\Start Menu\\Programs")),
							"Common Startup": (REG_EXPAND_SZ, utf16le_z("%ALLUSERSPROFILE%\\Start Menu\\Programs\\Startup")),
							"Common Documents": (REG_EXPAND_SZ, utf16le_z("%ALLUSERSPROFILE%\\Documents")),
							"Common AppData": (REG_EXPAND_SZ, utf16le_z("%ALLUSERSPROFILE%\\Application Data")),
						},
					},
				},
			},
			"Windows NT": {
				"CurrentVersion": {
					"CurrentVersion": (REG_SZ, utf16le_z("5.1")),
					"CurrentBuildNumber": (REG_SZ, utf16le_z("2600")),
					"ProductName": (REG_SZ, utf16le_z("Microsoft Windows XP")),
					"SystemRoot": (REG_SZ, utf16le_z("C:\\WINDOWS")),
					"Drivers32": {
						"wave": (REG_SZ, utf16le_z("macsnd.dll")),
						"mixer": (REG_SZ, utf16le_z("macsnd.dll")),
					},
					"MCI32": {
						"WaveAudio": (REG_SZ, utf16le_z("mciwave.dll")),
					},
					"MCI Extensions": {
						"wav": (REG_SZ, utf16le_z("WaveAudio")),
					},
					"IniFileMapping": {
						"system.ini": {
							"mci": (REG_SZ, utf16le_z("SYS:Microsoft\\Windows NT\\CurrentVersion\\MCI32")),
							"mci32": (REG_SZ, utf16le_z("SYS:Microsoft\\Windows NT\\CurrentVersion\\MCI32")),
						},
					},
					"Fonts": {
						"Tahoma (TrueType)": (REG_SZ, utf16le_z("tahoma.ttf")),
						"Tahoma Bold (TrueType)": (REG_SZ, utf16le_z("tahomabd.ttf")),
						"Marlett (TrueType)": (REG_SZ, utf16le_z("marlett.ttf")),
						"Microsoft Sans Serif (TrueType)": (REG_SZ, utf16le_z("micross.ttf")),
						"Courier New (TrueType)": (REG_SZ, utf16le_z("cour.ttf")),
						"Lucida Console (TrueType)": (REG_SZ, utf16le_z("lucon.ttf")),
						"MS Sans Serif 8,10,12,14,18,24 (VGA res)": (REG_SZ, utf16le_z("sserife.fon")),
						"Fixedsys (VGA res)": (REG_SZ, utf16le_z("vgafix.fon")),
						"OEM Font (VGA res)": (REG_SZ, utf16le_z("vgaoem.fon")),
						"System (VGA res)": (REG_SZ, utf16le_z("vgasys.fon")),
					},
					"FontSubstitutes": {
						"Arial": (REG_SZ, utf16le_z("Tahoma")),
						"Times New Roman": (REG_SZ, utf16le_z("Tahoma")),
						"Courier": (REG_SZ, utf16le_z("Courier New")),
						"Helvetica": (REG_SZ, utf16le_z("Tahoma")),
						"Times": (REG_SZ, utf16le_z("Tahoma")),
					},
					"GRE_Initialize": {
						"GUIFont.Facename": (REG_SZ, utf16le_z("Tahoma")),
						"GUIFont.Height": (REG_DWORD, struct.pack("<I", 8)),
						"GUIFont.CharSet": (REG_DWORD, struct.pack("<I", 0)),
						"FIXEDFON.FON": (REG_SZ, utf16le_z("vgafix.fon")),
						"FONTS.FON": (REG_SZ, utf16le_z("vgasys.fon")),
						"OEMFONT.FON": (REG_SZ, utf16le_z("vgaoem.fon")),
					},
					"Time Zones": {
						"Eastern Standard Time": {
							# Post-2007 US DST rules: 2nd Sunday in March, 1st Sunday in November at 02:00.
							"TZI": (
								REG_BINARY,
								struct.pack(
									"<3i8H8H",
									300, 0, -60,
									0, 11, 0, 1, 2, 0, 0, 0,
									0, 3, 0, 2, 2, 0, 0, 0,
								),
							),
						},
					},
					"Winlogon": {
						"Shell": (REG_SZ, utf16le_z(shell)),
						"Userinit": (REG_SZ, utf16le_z("C:\\WINDOWS\\system32\\userinit.exe,")),
						"System": (REG_SZ, utf16le_z("")),
					},
				},
			},
		},
	})

	# The XP setup hives supply the rpcss Svchost group. PowerXP has no
	# remote logon provider, so keep COM activation local.
	_set_val(_ensure_key(root, r"Microsoft\Ole"), "EnableDCOM", REG_SZ, utf16le_z("N"))
	if extra_software:
		_merge_tree(root, extra_software)
	write_hive_from_tree(out_path, root, hive_name="SOFTWARE")


def make_xp_sam_hive(out_path: Path) -> None:
	"""Create an empty SAM hive so samsrv.dll populates Builtin and Account domains on first boot."""
	write_hive_from_tree(out_path, {}, hive_name="SAM")


def make_xp_empty_hive(out_path: Path, hive_name: str) -> None:
	root: dict = {}
	if hive_name == "DEFAULT":
		inf_dir = XP_ROOT / "mergedcomponents/setupinfs"
		_apply_setup_inx(root, "DEFAULT", inf_dir / "hivedef.inx", inf_dir / "usa/hivedef.txt")
		_apply_selfreg_inx(
			root,
			XP_ROOT / "inetcore/urlmon/dll/selfreg.inx",
			"%SystemRoot%\\system32\\urlmon.dll",
			["Zones.RegCU", "ZoneMap.RegCU"],
			target_hive="DEFAULT",
		)
		_merge_tree(root, {
			"Control Panel": {
				"Desktop": {
					"ScreenSaveActive": (REG_SZ, utf16le_z("0")),
					"Wallpaper": (REG_SZ, utf16le_z("")),
				},
			},
			"Keyboard Layout": {
				"Preload": {
					"1": (REG_SZ, utf16le_z("00000409")),
				},
			},
			"Software": {
				"Microsoft": {
					"Internet Explorer": {
						"Main": {
							"Start Page": (REG_SZ, utf16le_z("file:///C:/WINDOWS/Web/welcome.htm")),
							"Local Page": (REG_SZ, utf16le_z("C:\\WINDOWS\\Web\\welcome.htm")),
							"Check_Associations": (REG_SZ, utf16le_z("no")),
							"Disable Script Debugger": (REG_SZ, utf16le_z("yes")),
							"Display Inline Images": (REG_SZ, utf16le_z("yes")),
							"Show_FullURL": (REG_SZ, utf16le_z("yes")),
							"Show_StatusBar": (REG_SZ, utf16le_z("yes")),
							"Show_ToolBar": (REG_SZ, utf16le_z("yes")),
							"Show_URLToolBar": (REG_SZ, utf16le_z("yes")),
							"Use_DlgBox_Colors": (REG_SZ, utf16le_z("yes")),
						},
					},
					"Media Player": {
						"Options": {
							"Ignore Registry Check": (REG_DWORD, struct.pack("<I", 1)),
						},
					},
					"Windows": {
						"CurrentVersion": {
							"Internet Settings": {
								"ProxyEnable": (REG_DWORD, struct.pack("<I", 0)),
								"EnableHttp1_1": (REG_DWORD, struct.pack("<I", 1)),
								"GlobalUserOffline": (REG_DWORD, struct.pack("<I", 0)),
								"MigrateProxy": (REG_DWORD, struct.pack("<I", 1)),
							},
							"Explorer": {
								"BrowseNewProcess": {
									"BrowseNewProcess": (REG_SZ, utf16le_z("yes")),
								},
								"Advanced": {
									"Hidden": (REG_DWORD, struct.pack("<I", 1)),
									"HideFileExt": (REG_DWORD, struct.pack("<I", 0)),
									"Start_ShowMyComputer": (REG_DWORD, struct.pack("<I", 1)),
									"Start_ShowMyDocs": (REG_DWORD, struct.pack("<I", 1)),
									"Start_ShowRun": (REG_DWORD, struct.pack("<I", 1)),
									"Start_ShowControlPanel": (REG_DWORD, struct.pack("<I", 1)),
									"Start_LargeMFUIcons": (REG_DWORD, struct.pack("<I", 1)),
									"TaskbarGlomming": (REG_DWORD, struct.pack("<I", 0)),
									"TaskbarSizeMove": (REG_DWORD, struct.pack("<I", 1)),
									"ListviewShadow": (REG_DWORD, struct.pack("<I", 1)),
									"StartButtonBalloonTip": (REG_DWORD, struct.pack("<I", 2)),
								},
								"HideDesktopIcons": {
									"ClassicStartMenu": {
										"{20D04FE0-3AEA-1069-A2D8-08002B30309D}": (REG_DWORD, struct.pack("<I", 0)),
										"{450D8FBA-AD25-11D0-98A8-0800361B1103}": (REG_DWORD, struct.pack("<I", 0)),
										"{645FF040-5081-101B-9F08-00AA002F954E}": (REG_DWORD, struct.pack("<I", 0)),
									},
									"NewStartPanel": {
										"{20D04FE0-3AEA-1069-A2D8-08002B30309D}": (REG_DWORD, struct.pack("<I", 0)),
										"{450D8FBA-AD25-11D0-98A8-0800361B1103}": (REG_DWORD, struct.pack("<I", 0)),
										"{645FF040-5081-101B-9F08-00AA002F954E}": (REG_DWORD, struct.pack("<I", 0)),
									},
								},
								"Shell Folders": {
									"Desktop": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Desktop")),
									"Start Menu": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Start Menu")),
									"Programs": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Start Menu\\Programs")),
									"Startup": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Start Menu\\Programs\\Startup")),
									"Personal": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\My Documents")),
									"Favorites": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Favorites")),
									"Recent": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Recent")),
									"SendTo": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\SendTo")),
									"AppData": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Application Data")),
									"Local AppData": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Local Settings\\Application Data")),
									"Cache": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Local Settings\\Temporary Internet Files")),
									"Cookies": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Cookies")),
									"History": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User\\Local Settings\\History")),
								},
								"User Shell Folders": {
									"Desktop": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\Desktop")),
									"Start Menu": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\Start Menu")),
									"Programs": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\Start Menu\\Programs")),
									"Startup": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\Start Menu\\Programs\\Startup")),
									"Personal": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\My Documents")),
									"Favorites": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\Favorites")),
									"Recent": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\Recent")),
									"SendTo": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\SendTo")),
									"AppData": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\Application Data")),
									"Local AppData": (REG_EXPAND_SZ, utf16le_z("%USERPROFILE%\\Local Settings\\Application Data")),
								},
							},
						},
					},
				},
			},
		})
	write_hive_from_tree(out_path, root, hive_name=hive_name)


def make_xp_system_hive(
	out_path: Path,
	boot_drivers: list[tuple[str, str, str, int]] | None = None,
	initial_process: str | None = None,
	boot_execute: list[str] | None = None,
	subsystems: dict | None = None,
	service_test: bool = False,
	extra_paths: tuple[str, ...] = (),
) -> None:
	"""Build minimal Windows XP SP1 SYSTEM hive.

	boot_drivers: list of (ServiceName, Group, ImagePath, Type) with Start=0.
	"""
	if boot_drivers is None:
		boot_drivers = [
			("Ramdisk", "Boot Bus Extender", "system32\\drivers\\ramdisk.sys", 1),
			("Fastfat", "Boot File System", "system32\\drivers\\fastfat.sys", 2),
		]

	services: dict = {}
	for svc_name, group, img_path, svc_type in boot_drivers:
		entry: dict = {
			"Type": (REG_DWORD, struct.pack("<I", svc_type)),
			"Start": (REG_DWORD, struct.pack("<I", 0)),         # SERVICE_BOOT_START
			"ErrorControl": (REG_DWORD, struct.pack("<I", 1)),  # Normal
			"Group": (REG_SZ, utf16le_z(group)),
			"ImagePath": (REG_EXPAND_SZ, utf16le_z(img_path)),
		}
		if svc_name.lower() == "ramdisk":
			# Required for RAM-disk boot so DriverEntry calls IoReportDetectedDevice + RamdiskAddDevice early.
			entry["Parameters"] = {
				"ReportDetectedDevice": (REG_DWORD, struct.pack("<I", 1)),
			}
		elif svc_name.lower() == "r128mp":
			entry["ErrorControl"] = (REG_DWORD, struct.pack("<I", 0))  # Ignore on non-Rage128 machines
			entry["Device0"] = {
				"InstalledDisplayDrivers": (REG_MULTI_SZ, utf16le_multi(["r128disp"])),
				"Device Description": (REG_SZ, utf16le_z("ATI Rage 128 / Rage 128 Pro")),
				"VgaCompatible": (REG_DWORD, struct.pack("<I", 0)),
				"Attach.ToDesktop": (REG_DWORD, struct.pack("<I", 1)),
				"Attach.PrimaryDevice": (REG_DWORD, struct.pack("<I", 1)),
				"DefaultSettings.BitsPerPel": (REG_DWORD, struct.pack("<I", 32)),
				"DefaultSettings.XResolution": (REG_DWORD, struct.pack("<I", 1024)),
				"DefaultSettings.YResolution": (REG_DWORD, struct.pack("<I", 768)),
				"DefaultSettings.VRefresh": (REG_DWORD, struct.pack("<I", 60)),
			}
		elif svc_name.lower() == "macfb":
			entry["ErrorControl"] = (REG_DWORD, struct.pack("<I", 0))  # Ignore when r128mp claims Video0
			entry["Device0"] = {
				"InstalledDisplayDrivers": (REG_MULTI_SZ, utf16le_multi(["framebuf"])),
				"Device Description": (REG_SZ, utf16le_z("Mac99 Linear Framebuffer")),
				"VgaCompatible": (REG_DWORD, struct.pack("<I", 0)),
				"Attach.ToDesktop": (REG_DWORD, struct.pack("<I", 1)),
				"Attach.PrimaryDevice": (REG_DWORD, struct.pack("<I", 1)),
				"DefaultSettings.BitsPerPel": (REG_DWORD, struct.pack("<I", 32)),
				"DefaultSettings.XResolution": (REG_DWORD, struct.pack("<I", 800)),
				"DefaultSettings.YResolution": (REG_DWORD, struct.pack("<I", 600)),
				"DefaultSettings.VRefresh": (REG_DWORD, struct.pack("<I", 60)),
			}
		elif svc_name.lower() == "macsnd":
			entry["ErrorControl"] = (REG_DWORD, struct.pack("<I", 0))  # Ignore on machines without AWACS/Screamer
		elif svc_name.lower() == "ksecdd":
			entry["Start"] = (REG_DWORD, struct.pack("<I", 0))  # SERVICE_BOOT_START
			entry["Tag"] = (REG_DWORD, struct.pack("<I", 1))
		elif svc_name.lower() == "null":
			entry["Start"] = (REG_DWORD, struct.pack("<I", 1))  # SERVICE_SYSTEM_START
			entry["Tag"] = (REG_DWORD, struct.pack("<I", 1))
		elif svc_name.lower() == "npfs":
			entry["Start"] = (REG_DWORD, struct.pack("<I", 1))  # SERVICE_SYSTEM_START
		elif svc_name.lower() == "ndis":
			entry["Start"] = (REG_DWORD, struct.pack("<I", 0))  # SERVICE_BOOT_START (must init before system-start miniports)
		elif svc_name.lower() == "gmacdrv":
			entry["Start"] = (REG_DWORD, struct.pack("<I", 1))  # SERVICE_SYSTEM_START
			entry["ErrorControl"] = (REG_DWORD, struct.pack("<I", 0))  # Ignore on machines without Apple GMAC
			entry["Linkage"] = {
				"Export": (REG_MULTI_SZ, utf16le_multi(["\\Device\\{5B3A9001-4D2C-4E8B-9F1A-000000000001}"])),
				"RootDevice": (REG_MULTI_SZ, utf16le_multi(["{5B3A9001-4D2C-4E8B-9F1A-000000000001}"])),
			}
		elif svc_name.lower() == "tcpip":
			gmac_guid = "{5B3A9001-4D2C-4E8B-9F1A-000000000001}"
			tcpip_mapping = pack_winsock_mapping([
				(2, 1, 6), (2, 1, 0), (2, 0, 6), (0, 0, 6), (0, 1, 6),     # TCP
				(2, 2, 17), (2, 2, 0), (2, 0, 17), (0, 0, 17), (0, 2, 17), # UDP
				(2, 3, 0),                                                  # RAW
			])
			entry["Start"] = (REG_DWORD, struct.pack("<I", 1))  # SERVICE_SYSTEM_START
			entry["Linkage"] = {
				"Bind": (REG_MULTI_SZ, utf16le_multi([f"\\Device\\{gmac_guid}"])),
				"Export": (REG_MULTI_SZ, utf16le_multi([f"\\Device\\Tcpip_{gmac_guid}"])),
				"Route": (REG_MULTI_SZ, utf16le_multi([f'"{gmac_guid}"'])),
			}
			entry["Parameters"] = {
				"DataBasePath": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\System32\\drivers\\etc")),
				"Hostname": (REG_SZ, utf16le_z("mac99-xp-ppc")),
				"Domain": (REG_SZ, utf16le_z("")),
				"NameServer": (REG_SZ, utf16le_z("")),
				"SearchList": (REG_SZ, utf16le_z("")),
				"IPEnableRouter": (REG_DWORD, struct.pack("<I", 0)),
				"EnablePMTUDiscovery": (REG_DWORD, struct.pack("<I", 1)),
				"EnablePMTUBHDetect": (REG_DWORD, struct.pack("<I", 0)),
				"UseDomainNameDevolution": (REG_DWORD, struct.pack("<I", 1)),
				"Winsock": {
					"HelperDllName": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\System32\\wshtcpip.dll")),
					"MinSockaddrLength": (REG_DWORD, struct.pack("<I", 16)),
					"MaxSockaddrLength": (REG_DWORD, struct.pack("<I", 16)),
					"UseDelayedAcceptance": (REG_DWORD, struct.pack("<I", 0)),
					"Mapping": (REG_BINARY, tcpip_mapping),
				},
				"Adapters": {
					gmac_guid: {
						"IpConfig": (REG_MULTI_SZ, utf16le_multi([f"Tcpip\\Parameters\\Interfaces\\{gmac_guid}"])),
						"LLInterface": (REG_SZ, utf16le_z("")),
					},
				},
				"Interfaces": {
					gmac_guid: {
						"UseZeroBroadcast": (REG_DWORD, struct.pack("<I", 0)),
						"EnableDeadGWDetect": (REG_DWORD, struct.pack("<I", 1)),
						"EnableDHCP": (REG_DWORD, struct.pack("<I", 1)),
						"IPAddress": (REG_MULTI_SZ, utf16le_multi(["0.0.0.0"])),
						"SubnetMask": (REG_MULTI_SZ, utf16le_multi(["0.0.0.0"])),
						"DefaultGateway": (REG_MULTI_SZ, utf16le_multi([])),
						"DefaultGatewayMetric": (REG_MULTI_SZ, utf16le_multi([])),
						"NameServer": (REG_SZ, utf16le_z("")),
						"DontAddDefaultGateway": (REG_DWORD, struct.pack("<I", 0)),
					},
				},
			}
		elif svc_name.lower() == "afd":
			entry["Start"] = (REG_DWORD, struct.pack("<I", 1))  # SERVICE_SYSTEM_START
			entry["Parameters"] = {}
		elif svc_name.lower() in ("kbdclass", "mouclass"):
			# Legacy non-PnP port binding: both class drivers and win32k open
			# \Device\KeyboardClass0 / \Device\PointerClass0 when this is 1.
			entry["Parameters"] = {
				"ConnectMultiplePorts": (REG_DWORD, struct.pack("<I", 1)),
			}
		services[svc_name] = entry

	# WinSock 1.1 transport list (read by msafd.dll) + WinSock2 protocol/namespace catalogs (read by ws2_32.dll)
	tcpip_provider_guid = struct.pack("<IHH8B", 0xE70F1AA0, 0xAB8B, 0x11CF, 0x8C, 0xA3, 0x00, 0x80, 0x5F, 0x48, 0xA1, 0x92)
	dns_ns_provider_guid = struct.pack("<IHH8B", 0x22059D40, 0x7E9E, 0x11CF, 0xAE, 0x5A, 0x00, 0xAA, 0x00, 0xA7, 0x11, 0x2B)
	services["Winsock"] = {
		"Parameters": {
			"Transports": (REG_MULTI_SZ, utf16le_multi(["Tcpip"])),
		},
	}
	services["WinSock2"] = {
		"Parameters": {
			"WinSock_Registry_Version": (REG_SZ, utf16le_z("2.0")),
			"Current_Protocol_Catalog": (REG_SZ, utf16le_z("Protocol_Catalog9")),
			"Current_NameSpace_Catalog": (REG_SZ, utf16le_z("NameSpace_Catalog5")),
			"Protocol_Catalog9": {
				"Num_Catalog_Entries": (REG_DWORD, struct.pack("<I", 3)),
				"Next_Catalog_Entry_ID": (REG_DWORD, struct.pack("<I", 1004)),
				"Serial_Access_Num": (REG_DWORD, struct.pack("<I", 1)),
				"Catalog_Entries": {
					"000000000001": {
						"PackedCatalogItem": (
							REG_BINARY,
							pack_ws2_catalog_item(
								"%SystemRoot%\\system32\\msafd.dll",
								0x00020066,  # XP1_GUARANTEED_DELIVERY|ORDER|GRACEFUL_CLOSE|EXPEDITED_DATA|IFS_HANDLES
								0x00000008,  # PFL_MATCHES_PROTOCOL_ZERO
								tcpip_provider_guid,
								1001,
								1,           # SOCK_STREAM
								6,           # IPPROTO_TCP
								0,
								0,
								"MSAFD Tcpip [TCP/IP]",
							),
						),
					},
					"000000000002": {
						"PackedCatalogItem": (
							REG_BINARY,
							pack_ws2_catalog_item(
								"%SystemRoot%\\system32\\msafd.dll",
								0x00020609,  # XP1_CONNECTIONLESS|MESSAGE_ORIENTED|BROADCAST|MULTIPOINT|IFS_HANDLES
								0x00000008,  # PFL_MATCHES_PROTOCOL_ZERO
								tcpip_provider_guid,
								1002,
								2,           # SOCK_DGRAM
								17,          # IPPROTO_UDP
								0,
								65535 - 68,
								"MSAFD Tcpip [UDP/IP]",
							),
						),
					},
					"000000000003": {
						"PackedCatalogItem": (
							REG_BINARY,
							pack_ws2_catalog_item(
								"%SystemRoot%\\system32\\msafd.dll",
								0x00020609,
								0x0000000C,  # PFL_MATCHES_PROTOCOL_ZERO | PFL_HIDDEN
								tcpip_provider_guid,
								1003,
								3,           # SOCK_RAW
								0,
								255,
								65535 - 68,
								"MSAFD Tcpip [RAW/IP]",
							),
						),
					},
				},
			},
			"NameSpace_Catalog5": {
				"Num_Catalog_Entries": (REG_DWORD, struct.pack("<I", 1)),
				"Serial_Access_Num": (REG_DWORD, struct.pack("<I", 1)),
				"Catalog_Entries": {
					"000000000001": {
						"LibraryPath": (REG_SZ, utf16le_z("%SystemRoot%\\System32\\mswsock.dll")),
						"DisplayString": (REG_SZ, utf16le_z("Tcpip")),
						"ProviderId": (REG_BINARY, dns_ns_provider_guid),
						"SupportedNameSpace": (REG_DWORD, struct.pack("<I", 12)),  # NS_DNS
						"Enabled": (REG_DWORD, struct.pack("<I", 1)),
						"Version": (REG_DWORD, struct.pack("<I", 0)),
						"StoresServiceClassInfo": (REG_DWORD, struct.pack("<I", 0)),
					},
				},
			},
		},
	}

	session_mgr: dict = {
		"BootExecute": (REG_MULTI_SZ, utf16le_multi(boot_execute or [])),
		"ObjectDirectories": (REG_MULTI_SZ, utf16le_multi(["\\Windows", "\\RPC Control"])),
		"Memory Management": {
			"PagingFiles": (REG_MULTI_SZ, utf16le_multi([])),
		},
		"DOS Devices": {
			"NUL": (REG_SZ, utf16le_z("\\Device\\Null")),
			"UNC": (REG_SZ, utf16le_z("\\Device\\Mup")),
			"PIPE": (REG_SZ, utf16le_z("\\Device\\NamedPipe")),
			"MAILSLOT": (REG_SZ, utf16le_z("\\Device\\MailSlot")),
		},
		"Environment": {
			"ComSpec": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\system32\\cmd.exe")),
			"Path": (REG_EXPAND_SZ, utf16le_z(";".join((r"%SystemRoot%\system32", "%SystemRoot%", *extra_paths)))),
			"SystemRoot": (REG_EXPAND_SZ, utf16le_z("C:\\WINDOWS")),
			"SystemDrive": (REG_SZ, utf16le_z("C:")),
			"windir": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%")),
			"ProgramFiles": (REG_SZ, utf16le_z("C:\\Program Files")),
			"CommonProgramFiles": (REG_SZ, utf16le_z("C:\\Program Files\\Common Files")),
			"TEMP": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\Temp")),
			"TMP": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\Temp")),
			"USERPROFILE": (REG_SZ, utf16le_z("C:\\Documents and Settings\\Default User")),
			"ALLUSERSPROFILE": (REG_SZ, utf16le_z("C:\\Documents and Settings\\All Users")),
			"HOMEDRIVE": (REG_SZ, utf16le_z("C:")),
			"HOMEPATH": (REG_SZ, utf16le_z("\\Documents and Settings\\Default User")),
			"OS": (REG_SZ, utf16le_z("Windows_NT")),
		},
		"KnownDLLs": {
			"DllDirectory": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\system32")),
		},
		"SubSystems": subsystems if subsystems is not None else {
			"Required": (REG_MULTI_SZ, utf16le_multi([])),
		},
	}
	if initial_process:
		session_mgr["Initial Process"] = (REG_SZ, utf16le_z(initial_process))

	# Root/PCI arbiter resource ordering lists required by ArbInitializeArbiterInstance in PnP phase 0.
	root_alloc_order = pack_req_list([
		(0x0100, 0, 0, 0, 0x0500, 0, 0xFFFF, 0),            # Port
		(0x0200, 0, 0x01, 0x3F, 0, 0, 0, 0),                # Interrupt
		(0x0300, 0, 0, 0, 0x00100000, 0, 0xFFFFFFFF, 0),    # Memory
		(0x0400, 0, 0x00, 0x0F, 0, 0, 0, 0),                # DMA
	])
	pci_alloc_order = pack_req_list([
		(0x0100, 0, 0, 0, 0x00010000, 0, 0xFFFFFFFF, 0),    # Port
		(0x0300, 0, 0, 0, 0x00100000, 0, 0xFFFFFFFF, 0),    # Memory
	])
	pc_reserved = pack_req_list([
		(0x0300, 0, 0, 0, 0xFFF00000, 0, 0xFFFFFFFF, 0),    # Top ROM window
	])

	cs001 = {
		"Control": {
			"Arbiters": {
				"AllocationOrder": {
					"Root": (REG_RESOURCE_REQUIREMENTS_LIST, root_alloc_order),
					"Pci": (REG_RESOURCE_REQUIREMENTS_LIST, pci_alloc_order),
				},
				"ReservedResources": {
					"PCStandard": (REG_RESOURCE_REQUIREMENTS_LIST, pc_reserved),
					"Root": (REG_SZ, utf16le_z("PCStandard")),
					"Pci": (REG_SZ, utf16le_z("PCStandard")),
				},
			},
			"COM Name Arbiter": {},
			"DeviceClasses": {},
			"PnP": {},
			"NLS": {
				"CodePage": {
					"ACP": (REG_SZ, utf16le_z("1252")),
					"OEMCP": (REG_SZ, utf16le_z("437")),
					"MACCP": (REG_SZ, utf16le_z("10000")),
					"OEMHAL": (REG_SZ, utf16le_z("vgaoem.fon")),
					"1252": (REG_SZ, utf16le_z("c_1252.nls")),
					"437": (REG_SZ, utf16le_z("c_437.nls")),
				},
				"Language": {
					"Default": (REG_SZ, utf16le_z("0409")),
					"InstallLanguage": (REG_SZ, utf16le_z("0409")),
					"0409": (REG_SZ, utf16le_z("l_intl.nls")),
				},
				"Language Groups": {
					"1": (REG_SZ, utf16le_z("1")),
				},
			},
			"ProductOptions": {
				"ProductType": (REG_SZ, utf16le_z("WinNT")),
				"ProductSuite": (REG_MULTI_SZ, utf16le_multi([])),
			},
			"ServiceGroupOrder": {
				"List": (
					REG_MULTI_SZ,
					utf16le_multi([
						"System Reserved",
						"EMS",
						"WdfLoadGroup",
						"Boot Bus Extender",
						"System Bus Extender",
						"SCSI miniport",
						"Port",
						"Primary Disk",
						"SCSI Class",
						"SCSI CDROM Class",
						"FSFilter Infrastructure",
						"FSFilter System",
						"Boot File System",
						"Base",
						"Pointer Port",
						"Keyboard Port",
						"Pointer Class",
						"Keyboard Class",
						"Video Init",
						"Video",
						"Video Save",
						"File System",
						"NDIS Wrapper",
						"NDIS",
						"PNP_TDI",
						"TDI",
						"NetBIOSGroup",
						"Event Log",
						"COM Infrastructure",
						"LocalValidation",
					]),
				),
			},
			"GroupOrderList": {},
			"Class": {
				"{4D36E972-E325-11CE-BFC1-08002BE10318}": {
					"Class": (REG_SZ, utf16le_z("Net")),
					"0000": {
						"NetCfgInstanceId": (REG_SZ, utf16le_z("{5B3A9001-4D2C-4E8B-9F1A-000000000001}")),
						"DriverDesc": (REG_SZ, utf16le_z("Apple GMAC (SunGEM) Ethernet Adapter")),
						"ProviderName": (REG_SZ, utf16le_z("Apple Computer")),
						"ComponentId": (REG_SZ, utf16le_z("*gmacdrv")),
						"BusType": (REG_SZ, utf16le_z("0")),
						"Characteristics": (REG_DWORD, struct.pack("<I", 0x84)),
						"MatchingDeviceId": (REG_SZ, utf16le_z("*gmacdrv")),
						"Linkage": {
							"Export": (REG_MULTI_SZ, utf16le_multi(["\\Device\\{5B3A9001-4D2C-4E8B-9F1A-000000000001}"])),
							"RootDevice": (REG_MULTI_SZ, utf16le_multi(["{5B3A9001-4D2C-4E8B-9F1A-000000000001}"])),
							"UpperBind": (REG_MULTI_SZ, utf16le_multi(["Tcpip"])),
						},
					},
				},
			},
			"Network": {
				"{4D36E972-E325-11CE-BFC1-08002BE10318}": {
					"{5B3A9001-4D2C-4E8B-9F1A-000000000001}": {
						"Connection": {
							"Name": (REG_SZ, utf16le_z("Local Area Connection")),
							"PnpInstanceID": (REG_SZ, utf16le_z("Root\\NET\\0000")),
							"MediaSubType": (REG_DWORD, struct.pack("<I", 1)),
						},
					},
				},
			},
			"CriticalDeviceDatabase": {},
			"NetworkProvider": {
				"Order": {"ProviderOrder": (REG_SZ, utf16le_z(""))},
			},
			"Session Manager": session_mgr,
			"TimeZoneInformation": {
				"Bias": (REG_DWORD, struct.pack("<i", 300)),
				"ActiveTimeBias": (REG_DWORD, struct.pack("<i", 300)),
				"StandardBias": (REG_DWORD, struct.pack("<i", 0)),
				"DaylightBias": (REG_DWORD, struct.pack("<i", -60)),
				"StandardName": (REG_SZ, utf16le_z("Eastern Standard Time")),
				"DaylightName": (REG_SZ, utf16le_z("Eastern Daylight Time")),
				# TIME_FIELDS (Year, Month, Day, Hour, Minute, Second, Milliseconds, Weekday).
				"StandardStart": (REG_BINARY, struct.pack("<8h", 0, 11, 1, 2, 0, 0, 0, 0)),
				"DaylightStart": (REG_BINARY, struct.pack("<8h", 0, 3, 2, 2, 0, 0, 0, 0)),
				"RealTimeIsUniversal": (REG_DWORD, struct.pack("<I", 1)),
			},
			"ComputerName": {
				"ComputerName": {
					"ComputerName": (REG_SZ, utf16le_z("MAC99-XP-PPC")),
				},
			},
			"GraphicsDrivers": {
				"DCI": {
					"Timeout": (REG_DWORD, struct.pack("<I", 7)),
				},
			},
			"Keyboard Layouts": {
				"00000409": {
					"Layout File": (REG_SZ, utf16le_z("KBDUS.DLL")),
					"Layout Text": (REG_SZ, utf16le_z("US")),
				},
			},
			"Windows": {
				"CSDVersion": (REG_DWORD, struct.pack("<I", 0x00000100)),
				"Directory": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%")),
				"ErrorMode": (REG_DWORD, struct.pack("<I", 0)),
				"NoInteractiveServices": (REG_DWORD, struct.pack("<I", 0)),
				"ShellErrorMode": (REG_DWORD, struct.pack("<I", 1)),
				"SystemDirectory": (REG_EXPAND_SZ, utf16le_z("%SystemRoot%\\system32")),
			},
			"SystemStartOptions": (REG_SZ, utf16le_z("")),
		},
		"Enum": {
			"Root": {
				"NET": {
					"0000": {
						"Service": (REG_SZ, utf16le_z("gmacdrv")),
						"ClassGUID": (REG_SZ, utf16le_z("{4D36E972-E325-11CE-BFC1-08002BE10318}")),
						"Class": (REG_SZ, utf16le_z("Net")),
						"Driver": (REG_SZ, utf16le_z("{4D36E972-E325-11CE-BFC1-08002BE10318}\\0000")),
						"DeviceDesc": (REG_SZ, utf16le_z("Apple GMAC (SunGEM) Ethernet Adapter")),
						"Mfg": (REG_SZ, utf16le_z("Apple Computer")),
						"HardwareID": (REG_MULTI_SZ, utf16le_multi(["*gmacdrv"])),
						"ConfigFlags": (REG_DWORD, struct.pack("<I", 0)),
						"Capabilities": (REG_DWORD, struct.pack("<I", 0)),
					},
				},
			},
		},
		"Hardware Profiles": {
			"0001": {},
		},
		"Services": services,
	}

	services.setdefault("W32Time", {
		# Winlogon still calls the time provider directly.
		"Start": (REG_DWORD, struct.pack("<I", 4)),
		"Type": (REG_DWORD, struct.pack("<I", 0x20)),
		"Parameters": {
			"Type": (REG_SZ, utf16le_z("NTP")),
			"NtpServer": (REG_SZ, utf16le_z("time.windows.com,0x1 pool.ntp.org,0x1")),
		},
		"TimeProviders": {
			"NtpClient": {
				"Enabled": (REG_DWORD, struct.pack("<I", 1)),
				"SpecialPollInterval": (REG_DWORD, struct.pack("<I", 604800)),
			},
		},
	})

	root: dict = {}
	inf_dir = XP_ROOT / "mergedcomponents/setupinfs"
	_apply_setup_inx(root, "SYSTEM", inf_dir / "hivesys.inx", inf_dir / "usa/hivesys.txt")

	base_cs = _ensure_key(root, "ControlSet001")
	base_svcs = _ensure_key(base_cs, "Services")
	if subsystems and "Kmode" in subsystems:
		# Keep the XP shared-process configuration, event sources, access
		# descriptors and SamSs dependency on RpcSs from hivesys.inx.
		for name in ("EventLog", "RpcSs", "SamSs"):
			services[name] = {"Start": (REG_DWORD, struct.pack("<I", 2))}
		if service_test:
			# Keep destructive Event Log tests separate from the system logs.
			for name, filename in (("PowerXpLog", "PxTest.Evt"), ("PowerXpRollover", "PxRoll.Evt")):
				services["EventLog"][name] = {
					"File": (REG_EXPAND_SZ, utf16le_z(rf"%SystemRoot%\system32\config\{filename}")),
					"MaxSize": (REG_DWORD, struct.pack("<I", 0x80000)),
					"Retention": (REG_DWORD, struct.pack("<I", 0)),
					"PrimaryModule": (REG_SZ, utf16le_z(name)),
				}
			services["EventLog"]["PowerXpLog"]["PowerXpSource"] = {
				"TypesSupported": (REG_DWORD, struct.pack("<I", 7)),
			}
			for name, start in (("PowerXpTest", 2), ("PowerXpWorker", 3)):
				services[name] = {
					"Start": (REG_DWORD, struct.pack("<I", start)),
					"Type": (REG_DWORD, struct.pack("<I", 0x10)),
					"ErrorControl": (REG_DWORD, struct.pack("<I", 1)),
					"ImagePath": (REG_EXPAND_SZ, utf16le_z(r"%SystemRoot%\system32\svctest.exe")),
					"ObjectName": (REG_SZ, utf16le_z("LocalSystem")),
				}

	# Keep the XP configuration subkeys, but never try to launch drivers or
	# Win32 services whose binaries are absent from the PowerPC image.
	active_svcs = {name.lower() for name in services}
	for svc_name, svc_val in list(base_svcs.items()):
		if not isinstance(svc_val, dict) or svc_name.lower() in active_svcs:
			continue
		for k_start, v_start in list(svc_val.items()):
			if k_start.lower() == "start" and isinstance(v_start, tuple) and v_start[0] == REG_DWORD and len(v_start[1]) == 4:
				start_val = struct.unpack("<I", v_start[1])[0]
				if start_val in (0, 1, 2, 3):
					svc_val[k_start] = (REG_DWORD, struct.pack("<I", 4))

	# Replace hardware/boot-specific subtrees so x86 PnP/video/KnownDLLs/Posix entries don't interfere.
	base_ctrl = _ensure_key(base_cs, "Control")
	for drop_k in ("Video", "CriticalDeviceDatabase"):
		for existing in [k for k in base_ctrl if k.lower() == drop_k.lower()]:
			del base_ctrl[existing]
	base_sm = _ensure_key(base_ctrl, "Session Manager")
	for drop_k in ("KnownDLLs", "SubSystems"):
		for existing in [k for k in base_sm if k.lower() == drop_k.lower()]:
			del base_sm[existing]
	for existing in [k for k in base_cs if k.lower() == "enum"]:
		del base_cs[existing]

	_merge_tree(root, {
		"ControlSet001": cs001,
		"Select": {
			"Current": (REG_DWORD, struct.pack("<I", 1)),
			"Default": (REG_DWORD, struct.pack("<I", 1)),
			"Failed": (REG_DWORD, struct.pack("<I", 0)),
			"LastKnownGood": (REG_DWORD, struct.pack("<I", 1)),
		},
		"Setup": {
			"SystemSetupInProgress": (REG_DWORD, struct.pack("<I", 0)),
		},
	})

	write_hive_from_tree(out_path, root, hive_name="SYSTEM")


if __name__ == "__main__":
	dst = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("/tmp/test_system_hive")
	make_xp_system_hive(dst)
	print(f"Wrote XP SYSTEM hive: {dst} ({dst.stat().st_size} bytes)")
