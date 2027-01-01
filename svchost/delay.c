/*
 * XP delay-loads COM and NetBIOS. PPC lld has no delay import thunks.
 * The host invokes COM once before dispatch and serializes adapter resets.
 * Keep modules loaded so COM state and NetBIOS sessions live until exit.
 */
#include <windows.h>
#include <objbase.h>
#include <nb30.h>

static HMODULE ole32, netapi32;

static FARPROC resolve(HMODULE *module, LPCWSTR filename, LPCSTR name)
{
	WCHAR path[MAX_PATH];
	UINT length;

	if (!*module) {
		length = GetSystemDirectoryW(path, MAX_PATH);
		if (!length || length + 1 + lstrlenW(filename) >= MAX_PATH)
			return NULL;
		path[length++] = L'\\';
		lstrcpyW(path + length, filename);
		*module = LoadLibraryW(path);
		if (!*module)
			return NULL;
	}
	return GetProcAddress(*module, name);
}

HRESULT WINAPI CoInitializeEx(LPVOID reserved, DWORD flags)
{
	__typeof__(&CoInitializeEx) init = (__typeof__(init))resolve(&ole32, L"ole32.dll", "CoInitializeEx");
	return init ? init(reserved, flags) : CO_E_DLLNOTFOUND;
}

HRESULT WINAPI CoInitializeSecurity(PSECURITY_DESCRIPTOR descriptor, LONG count,
	SOLE_AUTHENTICATION_SERVICE *services, void *reserved1, DWORD authentication,
	DWORD impersonation, void *authList, DWORD capabilities, void *reserved3)
{
	__typeof__(&CoInitializeSecurity) init = (__typeof__(init))resolve(&ole32, L"ole32.dll", "CoInitializeSecurity");
	return init ? init(descriptor, count, services, reserved1, authentication, impersonation,
	                  authList, capabilities, reserved3) : CO_E_DLLNOTFOUND;
}

UCHAR WINAPI Netbios(PNCB ncb)
{
	__typeof__(&Netbios) call = (__typeof__(call))resolve(&netapi32, L"netapi32.dll", "Netbios");
	return call ? call(ncb) : NRC_OPENERR;
}
