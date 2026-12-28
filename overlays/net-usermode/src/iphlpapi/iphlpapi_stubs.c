#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
const GUID GUID_NULL = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
const GUID CLSID_ConnectionManager = {0xBA126AD1, 0x2166, 0x11D1, {0xB1, 0xD0, 0x00, 0x80, 0x5F, 0xC1, 0x27, 0x0E}};
const GUID IID_INetConnectionManager = {0xC08956A2, 0x1CD3, 0x11D1, {0xB1, 0xC5, 0x00, 0x80, 0x5F, 0xC1, 0x27, 0x0E}};
const struct in6_addr in6addr_any = {{{0}}};
BOOLEAN NlsMbOemCodePageTag = FALSE;
BOOL WINAPI MprAdminIsServiceRunning(LPWSTR a) { return FALSE; }
DWORD WINAPI MprAdminMIBServerConnect(LPWSTR a, LPVOID *b) { if (b) *b = NULL; return ERROR_NOT_SUPPORTED; }
VOID WINAPI MprAdminMIBServerDisconnect(LPVOID a) {}
DWORD WINAPI MprAdminMIBBufferFree(LPVOID a) { return NO_ERROR; }
DWORD WINAPI MprAdminMIBEntryGet(LPVOID a, DWORD b, DWORD c, LPVOID d, DWORD e, LPVOID *f, LPDWORD g) { return ERROR_NOT_SUPPORTED; }
DWORD WINAPI MprAdminMIBEntrySet(LPVOID a, DWORD b, DWORD c, LPVOID d, DWORD e) { return ERROR_NOT_SUPPORTED; }
DWORD WINAPI MprAdminMIBEntryCreate(LPVOID a, DWORD b, DWORD c, LPVOID d, DWORD e) { return ERROR_NOT_SUPPORTED; }
DWORD WINAPI MprAdminMIBEntryDelete(LPVOID a, DWORD b, DWORD c, LPVOID d, DWORD e) { return ERROR_NOT_SUPPORTED; }
DWORD WINAPI DhcpAcquireParameters(LPWSTR a) { return ERROR_CALL_NOT_IMPLEMENTED; }
DWORD WINAPI DhcpReleaseParameters(LPWSTR a) { return ERROR_CALL_NOT_IMPLEMENTED; }
DWORD WINAPI DhcpNotifyConfigChange(LPWSTR a, LPWSTR b, BOOL c, DWORD d, DWORD e, DWORD f, DWORD g) { return ERROR_CALL_NOT_IMPLEMENTED; }
DWORD WINAPI DwEnumEntryDetails(LPWSTR a, LPVOID b, LPDWORD c, LPDWORD d) { if (c) *c = 0; if (d) *d = 0; return ERROR_NO_MORE_ITEMS; }
HRESULT WINAPI HrLanConnectionNameFromGuidOrPath(const GUID *a, LPCWSTR b, LPWSTR c, LPDWORD d) { return E_NOTIMPL; }
SC_HANDLE WINAPI OpenSCManagerA(LPCSTR a, LPCSTR b, DWORD c) { SetLastError(ERROR_SERVICE_DOES_NOT_EXIST); return NULL; }
SC_HANDLE WINAPI OpenServiceA(SC_HANDLE a, LPCSTR b, DWORD c) { SetLastError(ERROR_SERVICE_DOES_NOT_EXIST); return NULL; }
BOOL WINAPI StartServiceA(SC_HANDLE a, DWORD b, LPCSTR *c) { SetLastError(ERROR_SERVICE_DOES_NOT_EXIST); return FALSE; }
