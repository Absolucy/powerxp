/* Advapi32 policy calls for the local, read-only PowerXP account domain.
 * The returned handle is an LPC client port owned by the caller. */
#include "policy.h"

NTSTATUS NTAPI
LsaOpenPolicy(PLSA_UNICODE_STRING system, PLSA_OBJECT_ATTRIBUTES attributes,
	ACCESS_MASK access, PLSA_HANDLE handle)
{
	UNICODE_STRING name;
	SECURITY_QUALITY_OF_SERVICE qos = {
		sizeof(qos), SecurityIdentification, SECURITY_STATIC_TRACKING, TRUE
	};
	SID_IDENTIFIER_AUTHORITY nt = SECURITY_NT_AUTHORITY;
	SID server;
	HANDLE ready;
	NTSTATUS status;

	if (!handle)
		return STATUS_INVALID_PARAMETER;
	*handle = NULL;
	if (system && system->Length)
		return STATUS_NOT_SUPPORTED;
	if (!attributes || attributes->RootDirectory || attributes->ObjectName)
		return STATUS_INVALID_PARAMETER;
	if (!(access & (POLICY_VIEW_LOCAL_INFORMATION | MAXIMUM_ALLOWED)) ||
		(access & ~(POLICY_EXECUTE | MAXIMUM_ALLOWED)))
		return STATUS_ACCESS_DENIED;

	/* SCM and the LSA are launched concurrently by winlogon. */
	ready = CreateEventW(NULL, TRUE, FALSE, POLICY_READY);
	if (!ready)
		return STATUS_UNSUCCESSFUL;
	status = WaitForSingleObject(ready, 15000) == WAIT_OBJECT_0 ?
		STATUS_SUCCESS : STATUS_PORT_DISCONNECTED;
	NtClose(ready);
	if (!NT_SUCCESS(status))
		return status;

	RtlInitializeSid(&server, &nt, 1);
	server.SubAuthority[0] = SECURITY_LOCAL_SYSTEM_RID;
	RtlInitUnicodeString(&name, POLICY_PORT);
	return NtSecureConnectPort(handle, &name, &qos, NULL, &server, NULL, NULL, NULL, NULL);
}

NTSTATUS NTAPI
LsaQueryInformationPolicy(LSA_HANDLE handle, POLICY_INFORMATION_CLASS infoClass, PVOID *buffer)
{
	POLICY_MESSAGE request = {0};
	union {
		POLICY_MESSAGE Message;
		UCHAR Bytes[PORT_MAXIMUM_MESSAGE_LENGTH];
	} reply;
	typedef struct {
		POLICY_ACCOUNT_DOMAIN_INFO Info;
		LOCAL_ACCOUNT_DOMAIN Domain;
	} ACCOUNT_RESULT;
	ACCOUNT_RESULT *result;
	NTSTATUS status;

	if (!buffer)
		return STATUS_INVALID_PARAMETER;
	*buffer = NULL;
	request.Header.u1.s1.TotalLength = sizeof(request);
	request.Header.u1.s1.DataLength = sizeof(request) - sizeof(PORT_MESSAGE);
	request.Class = infoClass;
	status = NtRequestWaitReplyPort(handle, &request.Header, &reply.Message.Header);
	if (!NT_SUCCESS(status))
		return status;
	if (reply.Message.Header.u1.s1.TotalLength != sizeof(POLICY_MESSAGE) ||
		reply.Message.Class != infoClass)
		return STATUS_INVALID_PARAMETER;
	if (!NT_SUCCESS(reply.Message.Status))
		return reply.Message.Status;
	if (infoClass != PolicyAccountDomainInformation)
		return STATUS_NOT_SUPPORTED;

	result = HeapAlloc(GetProcessHeap(), 0, sizeof(*result));
	if (!result)
		return STATUS_NO_MEMORY;
	result->Domain = reply.Message.Domain;
	result->Domain.Name[MAX_COMPUTERNAME_LENGTH] = 0;
	RtlInitUnicodeString(&result->Info.DomainName, result->Domain.Name);
	result->Info.DomainSid = result->Domain.Sid;
	*buffer = &result->Info;
	return STATUS_SUCCESS;
}

NTSTATUS NTAPI
LsaFreeMemory(PVOID buffer)
{
	if (buffer && !HeapFree(GetProcessHeap(), 0, buffer))
		return STATUS_INVALID_PARAMETER;
	return STATUS_SUCCESS;
}

NTSTATUS NTAPI
LsaClose(LSA_HANDLE handle)
{
	return NtClose(handle);
}
