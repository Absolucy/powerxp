/* PowerXP runs svcctl solely on the protected ncalrpc port made by
 * SvcctrlMain. Do not also start rpcutil's remote named-pipe listener. */
#include "precomp.hxx"
#include <ntrpcp.h>
#include <sccrypt.h>
#include <stdio.h>
#include <stdarg.h>

NTSTATUS RpcpStartRpcServer(LPWSTR, RPC_IF_HANDLE api)
{
    RPC_STATUS error = RpcServerRegisterIf(api, NULL, NULL);
    if (error != RPC_S_OK)
        return I_RpcMapWin32Status(error);
    error = RpcServerListen(1, RPC_C_LISTEN_MAX_CALLS_DEFAULT, TRUE);
    if (error == RPC_S_OK || error == RPC_S_ALREADY_LISTENING)
        return STATUS_SUCCESS;
    RpcServerUnregisterIf(api, NULL, FALSE);
    return I_RpcMapWin32Status(error);
}

NTSTATUS RpcpStopRpcServer(RPC_IF_HANDLE api)
{
    return I_RpcMapWin32Status(RpcServerUnregisterIf(api, NULL, TRUE));
}

/* The service database only supports LocalSystem. Refuse credentials. */
DWORD ScDecryptPassword(SC_RPC_HANDLE, LPBYTE, DWORD, LPWSTR *password)
{
    *password = NULL;
    return ERROR_NOT_SUPPORTED;
}

/* No WMI event sink is installed on PowerXP. */
BOOL WINAPI NCFireEvent(DWORD, ...)
{
    return FALSE;
}

/* DbgPrint is filtered on a free build. Use PowerXP's serial console. */
void ScTrace(const char *format, ...)
{
    char bytes[256];
    WCHAR buffer[256];
    UNICODE_STRING message;
    va_list args;
    va_start(args, format);
    int n = _vsnprintf(bytes, sizeof(bytes) - 1, format, args);
    va_end(args);
    if (n < 0 || n >= sizeof(bytes)) n = sizeof(bytes) - 1;
    for (int i = 0; i < n; ++i) buffer[i] = (UCHAR)bytes[i];
    buffer[n] = 0;
    RtlInitUnicodeString(&message, buffer);
    NtDisplayString(&message);
}
