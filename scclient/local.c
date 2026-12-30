/* Bind directly to the local SCM, without requiring the network redirector. */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <ntrpcp.h>
#include <svcsp.h>
#include <svcctl.h>
#include <sccrypt.h>

NTSTATUS RpcpBindRpc(LPWSTR server, LPWSTR service, LPWSTR options, RPC_BINDING_HANDLE *binding)
{
	RPC_STATUS status;
	LPWSTR name;
	WCHAR local[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD length = MAX_COMPUTERNAME_LENGTH + 1;

	*binding = NULL;
	if (server && *server) {
		if (server[0] == L'\\' && server[1] == L'\\')
			server += 2;
		if (wcscmp(server, L".") && (!GetComputerNameW(local, &length) || _wcsicmp(server, local)))
			return STATUS_INVALID_COMPUTER_NAME;
	}
	status = RpcStringBindingComposeW(NULL, SVCS_LRPC_PROTOCOL, NULL, SVCS_LRPC_PORT, options, &name);
	if (status != RPC_S_OK)
		return STATUS_INVALID_PARAMETER;
	status = RpcBindingFromStringBindingW(name, binding);
	RpcStringFreeW(&name);
	return status == RPC_S_OK ? STATUS_SUCCESS : STATUS_INVALID_PARAMETER;
}

NTSTATUS RpcpUnbindRpc(RPC_BINDING_HANDLE binding)
{
	if (binding)
		RpcBindingFree(&binding);
	return STATUS_SUCCESS;
}

/* This image only supports services running as LocalSystem. */
DWORD ScEncryptPassword(SC_RPC_HANDLE context, LPWSTR password, LPBYTE *blob, LPDWORD size)
{
	*blob = NULL;
	*size = 0;
	return ERROR_NOT_SUPPORTED;
}
