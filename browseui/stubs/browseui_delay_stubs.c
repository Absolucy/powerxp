/* Clean fallback stubs for browseui.dll delay-loaded optional DLLs (imm32, mpr). */

typedef int BOOL;
typedef unsigned long DWORD;
typedef unsigned long ULONG_PTR;

#define TRUE 1
#define ERROR_CALL_NOT_IMPLEMENTED 120UL

#define STUB_DWORD(name) DWORD name(void) { return ERROR_CALL_NOT_IMPLEMENTED; }
#define STUB_ZERO(name)  ULONG_PTR name(void) { return 0; }

/* imm32 */
STUB_ZERO(ImmGetDefaultIMEWnd)
STUB_DWORD(ImmGetVirtualKey)

/* mpr */
STUB_DWORD(WNetCloseEnum)
STUB_DWORD(WNetDisconnectDialog)
STUB_DWORD(WNetEnumResourceW)
STUB_DWORD(WNetGetLastErrorW)
STUB_DWORD(WNetOpenEnumW)
