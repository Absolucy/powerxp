"""Win32 MIDL stack layouts consumed by the PowerPC NDR interpreter."""

from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from midl import pack_ndr_arguments


class MidlTests(unittest.TestCase):
	proxy = """HRESULT STDMETHODCALLTYPE Seek_Proxy(
		IStream *This, /* [in] */ LARGE_INTEGER move, DWORD origin, ULARGE_INTEGER *position)
	{
		CLIENT_CALL_RETURN _RetVal;
		_RetVal = NdrClientCall2(
			( PMIDL_STUB_DESC )&descriptor,
			(PFORMAT_STRING) &format[310],
			( unsigned char * )&This);
		return (HRESULT)_RetVal.Simple;
	}
	"""

	def test_typed_arguments_and_packing(self):
		code = pack_ndr_arguments(self.proxy)
		self.assertIn("#pragma pack(push, 4)", code)
		self.assertIn("IStream *This; LARGE_INTEGER move; DWORD origin; ULARGE_INTEGER *position;", code)
		self.assertIn("_PpcArgs = { This, move, origin, position, 0 };", code)
		self.assertIn("#pragma pack(pop)", code)
		self.assertIn("( unsigned char * )&_PpcArgs);", code)
		self.assertNotIn("&This);", code)

	def test_raw_rpc_and_ole_proxies(self):
		raw = self.proxy.replace("IStream *This", "handle_t rpc").replace("&This", "&rpc")
		code = pack_ndr_arguments(raw + self.proxy)
		self.assertIn("_PpcArgs = { rpc, move, origin, position, 0 };", code)
		self.assertEqual(code.count("&_PpcArgs);"), 2)

	def test_reject_inconsistent_frames(self):
		for call in ("&move", "&args[0]"):
			with self.subTest(call=call), self.assertRaises(ValueError):
				pack_ndr_arguments(self.proxy.replace("&This", call))
