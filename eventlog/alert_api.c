/* XP delay-loads the LAN Manager alerter client. Let the log continue
 * recording events while the optional network provider is absent. */
#include <windows.h>
#include <lmcons.h>
#include <lmalert.h>

NET_API_STATUS NET_API_FUNCTION NetAlertRaiseEx(LPCWSTR event, LPVOID data, DWORD size, LPCWSTR service)
{
    static const WCHAR filename[] = L"\\netapi32.dll";
    WCHAR path[MAX_PATH];
    UINT length = GetSystemDirectoryW(path, MAX_PATH);
    NET_API_STATUS status;
    HMODULE module;
    __typeof__(&NetAlertRaiseEx) raise;

    if (!length || length > MAX_PATH - RTL_NUMBER_OF(filename))
        return ERROR_PATH_NOT_FOUND;
    lstrcpyW(path + length, filename);
    module = LoadLibraryW(path);
    if (!module)
        return GetLastError();
    raise = (__typeof__(raise))GetProcAddress(module, "NetAlertRaiseEx");
    status = raise ? raise(event, data, size, service) : GetLastError();
    FreeLibrary(module);
    return status;
}
