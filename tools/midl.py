"""Lower MSVC-specific expressions emitted by XP MIDL /Os and /Oicf for PowerPC Clang."""

import re
from pathlib import Path

STORE = re.compile(r"\*\(\(\s*([^)]+)\s*\)_StubMsg\.Buffer\)\+\+\s*=\s*([^;]+);")
LOAD = re.compile(r"([A-Za-z0-9_*\[\].\-> ]+?)\s*=\s*\*\(\(\s*([^)]+)\s*\)_StubMsg\.Buffer\)\+\+;")
CAST_ZERO = re.compile(r"^(\s*)\(\s*[^()]+\*\s*\)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0;", re.MULTILINE)
FORMAT = r"MIDL_(?:PROC|TYPE)_FORMAT_STRING __MIDL_(?:Proc|Type)FormatString;|MIDL_STUB_DESC [A-Za-z0-9_]+_StubDesc;"
OLE_TABLES = r"USER_MARSHAL_ROUTINE_QUADRUPLE UserMarshalRoutines|EXPR_EVAL ExprEvalRoutines"


def pack_ndr_arguments(text: str) -> str:
	"""Give Win32 /Oicf clients a contiguous NDR32 frame, including by-value 64-bit arguments."""
	if "NdrClientCall2(" not in text:
		return text

	# MIDL assumes the arguments reside on the x86 stack starting at &This
	# (or &the_binding_handle). Clang spills only the address-taken parameter.
	# Match MIDL's pack(4) server thunk layout, independent of the PPC ABI.
	pattern = re.compile(
		r"(?P<head>\b\w+\((?P<args>[^(){};]*)\)\s*\{\s*CLIENT_CALL_RETURN\s+_RetVal;)"
		r"(?P<call>\s*_RetVal\s*=\s*NdrClientCall2\([^;{}]+?\(\s*unsigned char\s*\*\s*\)\s*&)"
		r"(?P<first>\w+)\);"
	)

	def frame(match: re.Match[str]) -> str:
		declarations = re.sub(r"/\*.*?\*/", "", match["args"], flags=re.DOTALL)
		fields, values = [], []
		for declaration in declarations.split(","):
			param = re.fullmatch(r"\s*([\w\s*]+?)(\b\w+)\s*", declaration)
			if not param:
				raise ValueError(f"Unsupported MIDL parameter: {declaration}")
			fields.append(declaration.strip() + ";")
			values.append(param[2])
		if values[0] != match["first"]:
			raise ValueError(f"Wrong first MIDL parameter: {values}")
		return (
			match["head"] + "\n#pragma pack(push, 4)\n    struct { " + " ".join(fields)
			+ " ULONG _result; } _PpcArgs = { " + ", ".join(values) + ", 0 };\n#pragma pack(pop)\n"
			+ match["call"] + "_PpcArgs);"
		)

	result, count = pattern.subn(frame, text)
	if count != text.count("NdrClientCall2("):
		raise ValueError("Unrecognized MIDL NdrClientCall2 argument layout")
	return result


def generated_stub(src: Path, *, ole: bool = False) -> str:
	"""Process fresh output from MIDL, whose stub names and bodies depend on the IDL."""
	text = pack_ndr_arguments(src.read_text())
	if ole and src.name.endswith("_i.c"):
		# Several IDLs may declare the same interface ID.
		return re.sub(r"const type name = \{l,w1,w2,", r"__declspec(selectany) \g<0>", text)

	# MIDL casts the buffer and post-increments that cast as an lvalue.
	# Split the access from the byte-pointer increment.
	text = STORE.sub(r"{ *( \1 )_StubMsg.Buffer = \2; _StubMsg.Buffer += sizeof(*( \1 )0); }", text)
	text = LOAD.sub(r"{ \1 = *( \2 )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( \2 )0); }", text)
	text = CAST_ZERO.sub(r"\1\2 = 0;", text)
	if src.name == "dlldata.c":
		return text

	# Forward declarations and definitions must have the same linkage.
	tables = FORMAT + "|" + OLE_TABLES if ole else FORMAT
	text = re.sub(r"^extern const (" + tables + r")", r"static const \1", text, flags=re.MULTILINE)
	if ole:
		text = re.sub(r"^const (" + OLE_TABLES + r")", r"static const \1", text, flags=re.MULTILINE)
		text = re.sub(r"^handle_t any_handle;$", "__declspec(selectany) handle_t any_handle = 0;", text, flags=re.MULTILINE)
	return text
