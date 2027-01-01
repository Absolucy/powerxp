/* Run on the disposable --service-test image only. Exercise the LSASS
 * writer through the policy API and restore the initial audit settings. */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <ntlsa.h>
#include <msaudite.h>

void Log(LPCWSTR message, DWORD value);

static BOOL LookupSystem(void)
{
	SID_IDENTIFIER_AUTHORITY authority = SECURITY_NT_AUTHORITY;
	SID system;
	DWORD sid[SECURITY_MAX_SID_SIZE / sizeof(DWORD)];
	DWORD n = 0, d = 0, size = sizeof(sid);
	WCHAR name[64], domain[64];
	SID_NAME_USE use;
	RtlInitializeSid(&system, &authority, 1);
	system.SubAuthority[0] = SECURITY_LOCAL_SYSTEM_RID;
	if (LookupAccountSidW(L"", &system, NULL, &n, NULL, &d, &use) ||
	    GetLastError() != ERROR_INSUFFICIENT_BUFFER || !n || !d ||
	    n > RTL_NUMBER_OF(name) || d > RTL_NUMBER_OF(domain) ||
	    !LookupAccountSidW(L"", &system, name, &n, domain, &d, &use))
		return FALSE;
	d = RTL_NUMBER_OF(domain);
	return LookupAccountNameW(NULL, name, sid, &size, domain, &d, &use) &&
	       RtlEqualSid(&system, sid);
}

static BOOL WaitForPolicyEvent(HANDLE log, DWORD next)
{
	DWORD start = GetTickCount(), oldest, count, bytes, needed, buffer[2048];
	EVENTLOGRECORD *r = (EVENTLOGRECORD *)buffer;
	do {
		if (!GetOldestEventLogRecord(log, &oldest) || !GetNumberOfEventLogRecords(log, &count))
			return FALSE;
		while (next < oldest + count) {
			if (!ReadEventLogW(log, EVENTLOG_SEEK_READ | EVENTLOG_FORWARDS_READ, next++,
			                   buffer, sizeof(buffer), &bytes, &needed))
				return FALSE;
			if (bytes >= sizeof(*r) && r->EventID == SE_AUDITID_POLICY_CHANGE &&
			    r->EventType == EVENTLOG_AUDIT_SUCCESS && r->EventCategory == AuditCategoryPolicyChange + 1)
				return TRUE;
		}
		Sleep(100);
	} while (GetTickCount() - start < 5000);
	SetLastError(ERROR_TIMEOUT);
	return FALSE;
}

BOOL TestAudit(void)
{
	LSA_OBJECT_ATTRIBUTES attrs = { sizeof(attrs) };
	LSA_HANDLE policy = NULL;
	PPOLICY_AUDIT_EVENTS_INFO original = NULL, restored = NULL;
	POLICY_AUDIT_EVENT_OPTIONS changes[AuditCategoryPolicyChange + 1] = {0};
	POLICY_AUDIT_EVENTS_INFO update = { TRUE, changes, RTL_NUMBER_OF(changes) };
	NTSTATUS status;
	HANDLE log, writer;
	DWORD count, oldest;
	BOOL ok = FALSE;

	if (!LookupSystem()) {
		Log(L"SYSTEM lookup failed", GetLastError());
		return FALSE;
	}
	writer = RegisterEventSourceW(NULL, L"Security");
	if (writer || GetLastError() != ERROR_ACCESS_DENIED) {
		Log(L"Security writer restriction failed", GetLastError());
		if (writer) DeregisterEventSource(writer);
		return FALSE;
	}
	log = OpenEventLogW(NULL, L"Security");
	if (!log || !GetNumberOfEventLogRecords(log, &count) || !GetOldestEventLogRecord(log, &oldest)) {
		Log(L"Security log query failed", GetLastError());
		if (log) CloseEventLog(log);
		return FALSE;
	}
	status = LsaOpenPolicy(NULL, &attrs, POLICY_VIEW_AUDIT_INFORMATION | POLICY_SET_AUDIT_REQUIREMENTS, &policy);
	if (!NT_SUCCESS(status))
		goto done;
	status = LsaQueryInformationPolicy(policy, PolicyAuditEventsInformation, (PVOID *)&original);
	if (!NT_SUCCESS(status) || !original || original->MaximumAuditEventCount < RTL_NUMBER_OF(changes))
		goto done;

	/* XP merges flags. NONE clears previous flags before the new bits
	 * are applied. Zero leaves every other category unchanged. */
	changes[AuditCategoryPolicyChange] = POLICY_AUDIT_EVENT_NONE | POLICY_AUDIT_EVENT_SUCCESS;
	status = LsaSetInformationPolicy(policy, PolicyAuditEventsInformation, &update);
	if (!NT_SUCCESS(status))
		goto done;
	update.AuditingMode = original->AuditingMode;
	changes[AuditCategoryPolicyChange] = POLICY_AUDIT_EVENT_NONE | original->EventAuditingOptions[AuditCategoryPolicyChange];
	status = LsaSetInformationPolicy(policy, PolicyAuditEventsInformation, &update);
	if (!NT_SUCCESS(status))
		goto done;
	status = LsaQueryInformationPolicy(policy, PolicyAuditEventsInformation, (PVOID *)&restored);
	if (!NT_SUCCESS(status) || !restored || restored->AuditingMode != original->AuditingMode ||
	    restored->MaximumAuditEventCount != original->MaximumAuditEventCount ||
	    !RtlEqualMemory(restored->EventAuditingOptions, original->EventAuditingOptions, original->MaximumAuditEventCount * sizeof(*changes)))
		goto done;
	ok = WaitForPolicyEvent(log, count ? oldest + count : 1);
	if (!ok)
		Log(L"Security policy event missing", GetLastError());
done:
	if (restored) LsaFreeMemory(restored);
	if (original) LsaFreeMemory(original);
	if (policy) LsaClose(policy);
	CloseEventLog(log);
	if (ok)
		Log(L"LSASS Security audit OK", SE_AUDITID_POLICY_CHANGE);
	else
		Log(L"Audit policy failed", status);
	return ok;
}
