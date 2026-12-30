/* Delay-loaded Active Directory stubs for secur32.dll (netapi32/ntdsapi). */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>

DWORD WINAPI
DsGetDcNameW(LPCWSTR ComputerName, LPCWSTR DomainName, GUID *DomainGuid,
	LPCWSTR SiteName, ULONG Flags, PVOID *DomainControllerInfo)
{
	if (DomainControllerInfo)
		*DomainControllerInfo = NULL;
	return ERROR_NO_SUCH_DOMAIN;
}

DWORD WINAPI
DsGetDcNameWithAccountW(LPCWSTR ComputerName, LPCWSTR AccountName,
	ULONG AllowableAccountControlBits, LPCWSTR DomainName, GUID *DomainGuid,
	LPCWSTR SiteName, ULONG Flags, PVOID *DomainControllerInfo)
{
	if (DomainControllerInfo)
		*DomainControllerInfo = NULL;
	return ERROR_NO_SUCH_DOMAIN;
}

DWORD WINAPI
NetApiBufferFree(LPVOID Buffer)
{
	if (Buffer)
		LocalFree(Buffer);
	return ERROR_SUCCESS;
}

DWORD WINAPI
DsBindW(LPCWSTR DomainControllerName, LPCWSTR DnsDomainName, HANDLE *phDS)
{
	if (phDS)
		*phDS = NULL;
	return ERROR_NO_SUCH_DOMAIN;
}

DWORD WINAPI
DsUnBindW(HANDLE *phDS)
{
	if (phDS)
		*phDS = NULL;
	return ERROR_SUCCESS;
}

DWORD WINAPI
DsCrackNamesW(HANDLE hDS, DWORD flags, DWORD formatOffered, DWORD formatDesired,
	DWORD cNames, LPCWSTR *rpNames, PVOID *ppResult)
{
	if (ppResult)
		*ppResult = NULL;
	return ERROR_NO_SUCH_DOMAIN;
}

VOID WINAPI
DsFreeNameResultW(PVOID pResult)
{
	(void)pResult;
}
