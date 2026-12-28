"""Lower MSVC-specific expressions emitted by XP MIDL /Os for Clang."""

import re
from pathlib import Path

STORE = re.compile(r"\*\(\(\s*([^)]+)\s*\)_StubMsg\.Buffer\)\+\+\s*=\s*([^;]+);")
LOAD = re.compile(r"([A-Za-z0-9_*\[\].\-> ]+?)\s*=\s*\*\(\(\s*([^)]+)\s*\)_StubMsg\.Buffer\)\+\+;")
CAST_ZERO = re.compile(r"^(\s*)\(\s*[^()]+\*\s*\)([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0;", re.MULTILINE)
FORMAT = r"MIDL_(?:PROC|TYPE)_FORMAT_STRING __MIDL_(?:Proc|Type)FormatString;|MIDL_STUB_DESC [A-Za-z0-9_]+_StubDesc;"
OLE_TABLES = r"USER_MARSHAL_ROUTINE_QUADRUPLE UserMarshalRoutines|EXPR_EVAL ExprEvalRoutines"


def generated_stub(src: Path, *, ole: bool = False) -> str:
	"""Process fresh output from MIDL, whose stub names and bodies depend on the IDL."""
	text = src.read_text()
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
