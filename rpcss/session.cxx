/* XP links this helper from irnotif.lib. PowerXP has no SENS user-token
 * server. Use RpcSs's own shell lookup for its single interactive session. */
#include <windows.h>

extern CRITICAL_SECTION ShellQueryCS;
HANDLE GetShellProcessToken(ULONG session);

extern "C" HANDLE GetCurrentUserTokenW(WCHAR *station, DWORD access)
{
    if (!station || lstrcmpiW(station, L"WinSta0")) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return NULL;
    }

    // Session zero returns a borrowed handle. Protect it from replacement
    // during shell restart and return the caller a separately owned handle.
    HANDLE token = NULL;
    EnterCriticalSection(&ShellQueryCS);
    HANDLE cached = GetShellProcessToken(0);
    if (cached)
        DuplicateHandle(GetCurrentProcess(), cached, GetCurrentProcess(), &token, access, FALSE, 0);
    DWORD error = cached ? GetLastError() : ERROR_NO_SUCH_LOGON_SESSION;
    LeaveCriticalSection(&ShellQueryCS);
    if (!token)
        SetLastError(error);
    return token;
}
