/* Token and class registry entry points used by XP's activation service. */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <winbasep.h>

BOOL WINAPI DuplicateTokenEx(HANDLE source, DWORD access, LPSECURITY_ATTRIBUTES attributes,
                            SECURITY_IMPERSONATION_LEVEL level, TOKEN_TYPE type, PHANDLE token)
{
	OBJECT_ATTRIBUTES oa;
	SECURITY_QUALITY_OF_SERVICE qos;
	NTSTATUS status;

	qos.Length = sizeof(qos);
	qos.ImpersonationLevel = level;
	qos.ContextTrackingMode = SECURITY_STATIC_TRACKING;
	qos.EffectiveOnly = FALSE;
	InitializeObjectAttributes(&oa, NULL, attributes && attributes->bInheritHandle ? OBJ_INHERIT : 0,
	                           NULL, attributes ? attributes->lpSecurityDescriptor : NULL);
	oa.SecurityQualityOfService = &qos;
	status = NtDuplicateToken(source, access, &oa, FALSE, type, token);
	if (!NT_SUCCESS(status)) {
		SetLastError(RtlNtStatusToDosError(status));
		return FALSE;
	}
	return TRUE;
}

LONG WINAPI RegOpenUserClassesRoot(HANDLE token, DWORD options, REGSAM access, PHKEY key)
{
	struct {
		TOKEN_USER user;
		BYTE sid[SECURITY_MAX_SID_SIZE];
	} info;
	DWORD length;
	WCHAR name[256];
	UNICODE_STRING sid;
	NTSTATUS status;

	if (!token || options || !key)
		return ERROR_INVALID_PARAMETER;
	*key = NULL;
	if (!GetTokenInformation(token, TokenUser, &info, sizeof(info), &length))
		return GetLastError();

	/* No merged HKCR view yet. RpcSs falls back to HKCR when this hive is absent. */
	sid.Buffer = name;
	sid.MaximumLength = sizeof(name) - sizeof(L"_Classes");
	status = RtlConvertSidToUnicodeString(&sid, info.user.User.Sid, FALSE);
	if (!NT_SUCCESS(status))
		return RtlNtStatusToDosError(status);
	RtlCopyMemory(name + sid.Length / sizeof(WCHAR), L"_Classes", sizeof(L"_Classes"));
	return RegOpenKeyExW(HKEY_USERS, name, 0, access, key);
}

BOOL WINAPI SaferiCompareTokenLevels(HANDLE client, HANDLE server, PDWORD result)
{
	BOOLEAN equal;
	NTSTATUS status;

	if (!result) {
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	/* PowerXP has no policy table for ordering dissimilar tokens. */
	status = NtCompareTokens(client, server, &equal);
	if (!NT_SUCCESS(status) || !equal) {
		SetLastError(NT_SUCCESS(status) ? ERROR_ACCESS_DENIED : RtlNtStatusToDosError(status));
		return FALSE;
	}
	*result = 0;
	return TRUE;
}

BOOL WINAPI LogonUserW(LPWSTR user, LPWSTR domain, LPWSTR password, DWORD type,
                       DWORD provider, PHANDLE token)
{
	/* LsaLogonUser cannot authenticate a password until MSV1_0 is available. */
	if (token)
		*token = NULL;
	SetLastError(ERROR_NO_SUCH_PACKAGE);
	return FALSE;
}

static NTSTATUS AssignPrimaryToken(HANDLE process, PROCESS_ACCESS_TOKEN *access)
{
	HANDLE saved = NULL;
	BOOLEAN enabled;
	NTSTATUS status, restore;

	status = NtSetInformationProcess(process, ProcessAccessToken, access, sizeof(*access));
	if (status != STATUS_PRIVILEGE_NOT_HELD)
		return status;

	/* Enable SeAssignPrimaryToken only on a temporary thread token. The
	 * service may be impersonating a client for the executable file opens. */
	status = NtOpenThreadToken(NtCurrentThread(), TOKEN_IMPERSONATE, TRUE, &saved);
	if (status != STATUS_NO_TOKEN && !NT_SUCCESS(status))
		return status;
	status = RtlImpersonateSelf(SecurityImpersonation);
	if (NT_SUCCESS(status)) {
		status = RtlAdjustPrivilege(SE_ASSIGNPRIMARYTOKEN_PRIVILEGE, TRUE, TRUE, &enabled);
		if (NT_SUCCESS(status))
			status = NtSetInformationProcess(process, ProcessAccessToken, access, sizeof(*access));
		restore = NtSetInformationThread(NtCurrentThread(), ThreadImpersonationToken,
		                                 &saved, sizeof(saved));
		if (!NT_SUCCESS(restore)) {
			RevertToSelf();
			status = restore;
		}
	}
	if (saved)
		NtClose(saved);
	return status;
}

BOOL WINAPI CreateProcessAsUserW(HANDLE token, LPCWSTR application, LPWSTR command,
                                LPSECURITY_ATTRIBUTES processAttributes,
                                LPSECURITY_ATTRIBUTES threadAttributes, BOOL inherit,
                                DWORD flags, LPVOID environment, LPCWSTR directory,
                                LPSTARTUPINFOW startup, LPPROCESS_INFORMATION process)
{
	TOKEN_TYPE type;
	PROCESS_ACCESS_TOKEN access;
	HANDLE restricted = NULL;
	DWORD size, error;
	NTSTATUS status;

	if (!GetTokenInformation(token, TokenType, &type, sizeof(type), &size))
		return FALSE;
	if (type != TokenPrimary) {
		SetLastError(ERROR_BAD_TOKEN_TYPE);
		return FALSE;
	}

	/* Kernel32 evaluates image policy and creates the initial thread. Keep that
	 * thread suspended until the kernel has accepted the requested identity. */
	if (!CreateProcessInternalW(token, application, command, processAttributes,
	                            threadAttributes, inherit, flags | CREATE_SUSPENDED,
	                            environment, directory, startup, process, &restricted))
		return FALSE;

	/* The source may already be another process's primary token. */
	if (!DuplicateTokenEx(restricted ? restricted : token, TOKEN_ASSIGN_PRIMARY | TOKEN_QUERY,
	                      NULL, SecurityImpersonation, TokenPrimary, &access.Token)) {
		error = GetLastError();
		goto fail;
	}
	access.Thread = process->hThread;
	status = AssignPrimaryToken(process->hProcess, &access);
	NtClose(access.Token);
	if (!NT_SUCCESS(status)) {
		error = RtlNtStatusToDosError(status);
		goto fail;
	}
	if (!(flags & CREATE_SUSPENDED) && ResumeThread(process->hThread) == (DWORD)-1) {
		error = GetLastError();
		goto fail;
	}
	if (restricted)
		NtClose(restricted);
	return TRUE;

fail:
	if (restricted)
		NtClose(restricted);
	NtTerminateProcess(process->hProcess, STATUS_ACCESS_DENIED);
	NtClose(process->hThread);
	NtClose(process->hProcess);
	RtlZeroMemory(process, sizeof(*process));
	SetLastError(error);
	return FALSE;
}
