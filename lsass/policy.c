/* Local workstation subset for the XP LSASS host. Only the SAM account
 * domain, not credentials or a directory service, is available at boot. */
#include "lsapch2.h"
#include <stdio.h>

static LOCAL_ACCOUNT_DOMAIN AccountDomain;

VOID
LsaLog(PCSTR message, ULONG status)
{
	WCHAR line[128];
	UNICODE_STRING text;
	int count = _snwprintf(line, RTL_NUMBER_OF(line), L"[lsass] %hs 0x%08lx\n", message, status);
	if (count > 0 && (ULONG)count < RTL_NUMBER_OF(line)) {
		RtlInitUnicodeString(&text, line);
		NtDisplayString(&text);
	}
}

NTSTATUS
LsapUnsupportedCommand(PLSA_COMMAND_MESSAGE command, PLSA_REPLY_MESSAGE reply)
{
	/* There are no authentication packages or audit-log service yet. */
	UNREFERENCED_PARAMETER(reply);
	LsaLog("unsupported SRM command", command->CommandNumber);
	return STATUS_NOT_SUPPORTED;
}

NTSTATUS
PowerXpConnectReferenceMonitor(VOID)
{
	NT_PRODUCT_TYPE product;
	if (!RtlGetNtProductType(&product) || product != NtProductWinNt)
		return STATUS_NOT_SUPPORTED;
	if (!LsapRmInitializeServer())
		return STATUS_PORT_DISCONNECTED;
	LsaLog("SRM command ports connected", 0);
	return STATUS_SUCCESS;
}

static DWORD WINAPI
PolicyThread(PVOID port)
{
	for (;;) {
		POLICY_MESSAGE message;
		PPORT_MESSAGE header = &message.Header;
		HANDLE peer = NULL;
		NTSTATUS status;

		status = NtReplyWaitReceivePort(port, &peer, NULL, header);
		if (!NT_SUCCESS(status)) {
			if (status == STATUS_INVALID_CID || status == STATUS_UNSUCCESSFUL)
				continue;
			LsaLog("policy receive failed", status);
			ExitProcess(status);
		}

		switch (header->u2.s2.Type) {
		case LPC_CONNECTION_REQUEST:
			/* Null context gives us the server communication handle as
			 * the context for every message on this connection. */
			status = NtAcceptConnectPort(&peer, NULL, header, TRUE, NULL, NULL);
			if (NT_SUCCESS(status) && !NT_SUCCESS(NtCompleteConnectPort(peer)))
				NtClose(peer);
			break;

		case LPC_REQUEST:
			if (!peer)
				break;
			if (header->u1.s1.TotalLength != sizeof(message) ||
				header->u1.s1.DataLength != sizeof(message) - sizeof(*header)) {
				RtlZeroMemory(&message.Class, sizeof(message) - sizeof(*header));
				message.Status = STATUS_INVALID_PARAMETER;
			} else if (message.Class == PolicyAccountDomainInformation) {
				message.Domain = AccountDomain;
				message.Status = STATUS_SUCCESS;
			} else {
				message.Status = STATUS_NOT_SUPPORTED;
			}
			header->u1.s1.TotalLength = sizeof(message);
			header->u1.s1.DataLength = sizeof(message) - sizeof(*header);
			header->u2.ZeroInit = 0;
			NtReplyPort(peer, header);
			break;

		case LPC_PORT_CLOSED:
			if (peer)
				NtClose(peer);
			break;
		}
	}
}

static NTSTATUS
ReadAccountDomain(VOID)
{
	HKEY key;
	DWORD type, bytes = sizeof(AccountDomain.Sid);
	DWORD chars = RTL_NUMBER_OF(AccountDomain.Name);
	LONG error;
	SID_IDENTIFIER_AUTHORITY nt = SECURITY_NT_AUTHORITY;
	PSID sid = AccountDomain.Sid;

	if (!GetComputerNameW(AccountDomain.Name, &chars) || !chars)
		return STATUS_INVALID_COMPUTER_NAME;
	error = RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SAM\\SAM\\Domains\\Account",
		0, KEY_QUERY_VALUE, &key);
	if (error != ERROR_SUCCESS) {
		LsaLog("opening account domain failed", error);
		return STATUS_CANT_ACCESS_DOMAIN_INFO;
	}
	error = RegQueryValueExW(key, L"PowerXpDomainSid", NULL, &type, (LPBYTE)sid, &bytes);
	RegCloseKey(key);
	if (error != ERROR_SUCCESS || type != REG_BINARY || bytes != sizeof(AccountDomain.Sid) ||
		*RtlSubAuthorityCountSid(sid) != 4 || !RtlValidSid(sid) ||
		memcmp(RtlIdentifierAuthoritySid(sid), &nt, sizeof(nt)) ||
		*RtlSubAuthoritySid(sid, 0) != SECURITY_NT_NON_UNIQUE)
		return STATUS_INVALID_SID;
	return STATUS_SUCCESS;
}

NTSTATUS
PowerXpStartAccountDomain(VOID)
{
	UNICODE_STRING name;
	OBJECT_ATTRIBUTES attributes;
	HANDLE port, thread, ready;
	NTSTATUS status;

	status = ReadAccountDomain();
	if (!NT_SUCCESS(status))
		return status;

	RtlInitUnicodeString(&name, POLICY_PORT);
	InitializeObjectAttributes(&attributes, &name, 0, NULL, NULL);
	status = NtCreatePort(&port, &attributes, 0, sizeof(POLICY_MESSAGE), 0);
	if (!NT_SUCCESS(status))
		return status;
	thread = CreateThread(NULL, 0, PolicyThread, port, 0, NULL);
	if (!thread)
		return STATUS_NO_MEMORY;
	NtClose(thread);

	/* Keep this event alive for later clients. The XP host signals
	 * \SAM_SERVICE_STARTED only after this function has succeeded. */
	ready = CreateEventW(NULL, TRUE, FALSE, POLICY_READY);
	if (!ready || !SetEvent(ready))
		return STATUS_UNSUCCESSFUL;
	LsaLog("local account-domain policy ready", 0);
	return STATUS_SUCCESS;
}
