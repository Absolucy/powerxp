/* Installed only by build_disk.py --service-test. SCM starts the controller
 * at boot. The controller starts a separate worker and sends it a stop. */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <ntlsa.h>
#include <ntsam.h>
#include <ntddksec.h>
#include <stdio.h>

typedef NTSTATUS (NTAPI *PFN_LSA_CONNECT_UNTRUSTED)(PHANDLE);
typedef NTSTATUS (NTAPI *PFN_LSA_LOOKUP_AUTH_PKG)(HANDLE, PLSA_STRING, PULONG);
typedef NTSTATUS (NTAPI *PFN_LSA_DEREGISTER_LOGON)(HANDLE);

BOOL WINAPI SystemFunction036(PVOID RandomBuffer, ULONG RandomBufferLength);
NTSTATUS WINAPI SystemFunction040(PVOID Memory, ULONG MemoryLength, ULONG OptionFlags);
NTSTATUS WINAPI SystemFunction041(PVOID Memory, ULONG MemoryLength, ULONG OptionFlags);

#define RTL_ENCRYPT_OPTION_CROSS_PROCESS 0x01
#define RTL_ENCRYPT_OPTION_SAME_LOGON    0x02

static HANDLE stopEvent;
static BOOL powerOffAfterTest;

BOOL TestSvchost(SC_HANDLE manager);
BOOL TestEventLog(BOOL secondBoot);
BOOL TestRpcSs(void);
BOOL TestAudit(void);
BOOL TestComProtocol(void);
BOOL TestComProtocolClient(void);
BOOL TestComApartments(void);
BOOL TestWowCom(void);
BOOL TestComClient(void);
BOOL TestComServer(void);

static BOOL secondBoot;

void Log(LPCWSTR message, DWORD value)
{
	WCHAR buf[192];
	UNICODE_STRING line;
	_snwprintf(buf, 191, L"[svctest] %s %lu\n", message, value);
	buf[191] = 0;
	RtlInitUnicodeString(&line, buf);
	NtDisplayString(&line);
}

static BOOL AllZero(const BYTE *buf, ULONG len)
{
	ULONG i;
	for (i = 0; i < len; i++) {
		if (buf[i] != 0)
			return FALSE;
	}
	return TRUE;
}

static BOOL TestKsecDD(void)
{
	UNICODE_STRING name;
	OBJECT_ATTRIBUTES oa;
	IO_STATUS_BLOCK iosb;
	HANDLE hKsec = NULL;
	BYTE r1[32], r2[32], r3[32];
	static const BYTE plain[32] = "PowerXP-KSecDD-Memory-Encrypt-OK";
	BYTE ct[3][32];
	BYTE bad[7] = { 1, 2, 3, 4, 5, 6, 7 };
	const ULONG opts[3] = { 0, RTL_ENCRYPT_OPTION_CROSS_PROCESS, RTL_ENCRYPT_OPTION_SAME_LOGON };
	ULONG i;
	NTSTATUS st;

	RtlInitUnicodeString(&name, DD_KSEC_DEVICE_NAME_U);
	InitializeObjectAttributes(&oa, &name, 0, NULL, NULL);
	st = NtOpenFile(&hKsec, SYNCHRONIZE | FILE_READ_DATA, &oa, &iosb,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, FILE_SYNCHRONOUS_IO_ALERT);
	if (!NT_SUCCESS(st)) {
		Log(L"KSecDD open failed", st);
		return FALSE;
	}

	RtlZeroMemory(r1, sizeof(r1));
	RtlZeroMemory(r2, sizeof(r2));
	RtlZeroMemory(r3, sizeof(r3));
	st = NtDeviceIoControlFile(hKsec, NULL, NULL, NULL, &iosb, IOCTL_KSEC_RNG, NULL, 0, r1, sizeof(r1));
	if (!NT_SUCCESS(st) || iosb.Information != sizeof(r1) || AllZero(r1, sizeof(r1))) {
		Log(L"KSecDD IOCTL_KSEC_RNG 1 failed", st);
		NtClose(hKsec);
		return FALSE;
	}
	st = NtDeviceIoControlFile(hKsec, NULL, NULL, NULL, &iosb, IOCTL_KSEC_RNG, NULL, 0, r2, sizeof(r2));
	if (!NT_SUCCESS(st) || iosb.Information != sizeof(r2) || RtlEqualMemory(r1, r2, sizeof(r1))) {
		Log(L"KSecDD IOCTL_KSEC_RNG 2 failed", st);
		NtClose(hKsec);
		return FALSE;
	}
	st = NtDeviceIoControlFile(hKsec, NULL, NULL, NULL, &iosb, IOCTL_KSEC_RNG_REKEY, NULL, 0, r3, sizeof(r3));
	NtClose(hKsec);
	if (!NT_SUCCESS(st) || iosb.Information != sizeof(r3) || AllZero(r3, sizeof(r3))) {
		Log(L"KSecDD IOCTL_KSEC_RNG_REKEY failed", st);
		return FALSE;
	}

	RtlZeroMemory(r1, sizeof(r1));
	RtlZeroMemory(r2, sizeof(r2));
	if (!SystemFunction036(r1, sizeof(r1)) || !SystemFunction036(r2, sizeof(r2)) ||
		AllZero(r1, sizeof(r1)) || RtlEqualMemory(r1, r2, sizeof(r1))) {
		Log(L"SystemFunction036 failed", GetLastError());
		return FALSE;
	}
	RtlZeroMemory(r3, sizeof(r3));
	if (!CryptGenRandom(0, sizeof(r3), r3) || AllZero(r3, sizeof(r3))) {
		Log(L"CryptGenRandom failed", GetLastError());
		return FALSE;
	}

	for (i = 0; i < 3; i++) {
		BYTE buf[32];
		RtlCopyMemory(buf, plain, sizeof(plain));
		st = SystemFunction040(buf, sizeof(buf), opts[i]);
		if (!NT_SUCCESS(st) || RtlEqualMemory(buf, plain, sizeof(plain))) {
			Log(L"SystemFunction040 failed", st);
			return FALSE;
		}
		RtlCopyMemory(ct[i], buf, sizeof(buf));
		st = SystemFunction041(buf, sizeof(buf), opts[i]);
		if (!NT_SUCCESS(st) || !RtlEqualMemory(buf, plain, sizeof(plain))) {
			Log(L"SystemFunction041 failed", st);
			return FALSE;
		}
	}
	if (RtlEqualMemory(ct[0], ct[1], sizeof(plain)) ||
		RtlEqualMemory(ct[0], ct[2], sizeof(plain)) ||
		RtlEqualMemory(ct[1], ct[2], sizeof(plain))) {
		Log(L"KSecDD EncMem IVs collided", 0);
		return FALSE;
	}

	st = SystemFunction040(bad, sizeof(bad), 0);
	if (st != STATUS_INVALID_PARAMETER) {
		Log(L"KSecDD unaligned length result", st);
		return FALSE;
	}
	st = SystemFunction040(ct[0], sizeof(ct[0]), 0xFF);
	if (st != STATUS_INVALID_PARAMETER) {
		Log(L"KSecDD bad option result", st);
		return FALSE;
	}

	Log(L"KSecDD RNG+EncMem OK", 0);
	return TRUE;
}

static BOOL TestPolicy(void)
{
	LSA_OBJECT_ATTRIBUTES attrs = { sizeof(attrs) };
	LSA_HANDLE policy = NULL;
	PPOLICY_ACCOUNT_DOMAIN_INFO info = NULL;
	PPOLICY_PRIMARY_DOMAIN_INFO primary = NULL;
	PPOLICY_AUDIT_EVENTS_INFO audit = NULL;
	LSA_UNICODE_STRING secretKey, secretVal;
	PLSA_UNICODE_STRING retrieved = NULL;
	WCHAR name[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD count = MAX_COMPUTERNAME_LENGTH + 1;
	UNICODE_STRING expected;
	SID_IDENTIFIER_AUTHORITY nt = SECURITY_NT_AUTHORITY;
	SID_IDENTIFIER_AUTHORITY world = SECURITY_WORLD_SID_AUTHORITY;
	PSID sids[2] = { NULL, NULL };
	PLSA_REFERENCED_DOMAIN_LIST refDomains = NULL;
	PLSA_TRANSLATED_NAME names = NULL;
	HMODULE hSecur32 = NULL;
	HANDLE lsaPort = NULL;
	BOOL ok = FALSE;
	NTSTATUS status;

	if (!GetComputerNameW(name, &count))
		return FALSE;
	RtlInitUnicodeString(&expected, name);

	status = LsaOpenPolicy(NULL, &attrs,
		POLICY_VIEW_LOCAL_INFORMATION | POLICY_VIEW_AUDIT_INFORMATION |
		POLICY_GET_PRIVATE_INFORMATION | POLICY_CREATE_SECRET | POLICY_LOOKUP_NAMES,
		&policy);
	if (!NT_SUCCESS(status)) {
		Log(L"LsaOpenPolicy failed", status);
		return FALSE;
	}

	/* 1. Account domain info (from real SECURITY\Policy\PolAcDmN/PolAcDmS). */
	status = LsaQueryInformationPolicy(policy, PolicyAccountDomainInformation, (PVOID *)&info);
	if (!NT_SUCCESS(status) || !info) {
		Log(L"LsaQueryInformationPolicy(AccountDomain) failed", status);
		goto done;
	}
	{
		PSID sid = info->DomainSid;
		BOOL domOk = RtlEqualUnicodeString(&info->DomainName, &expected, TRUE) &&
			sid && IsValidSid(sid) && *GetSidSubAuthorityCount(sid) == 4 &&
			RtlEqualMemory(&((SID *)sid)->IdentifierAuthority, &nt, sizeof(nt)) &&
			*GetSidSubAuthority(sid, 0) == SECURITY_NT_NON_UNIQUE;
		if (!domOk) {
			Log(L"AccountDomain mismatch", 0);
			LsaFreeMemory(info);
			goto done;
		}
		Log(L"local policy SID last component", *GetSidSubAuthority(sid, 3));
		LsaFreeMemory(info);
	}

	/* 2. Primary domain + Audit events info (real lsasrv policy classes). */
	status = LsaQueryInformationPolicy(policy, PolicyPrimaryDomainInformation, (PVOID *)&primary);
	if (!NT_SUCCESS(status) || !primary) {
		Log(L"LsaQueryInformationPolicy(PrimaryDomain) failed", status);
		goto done;
	}
	LsaFreeMemory(primary);

	status = LsaQueryInformationPolicy(policy, PolicyAuditEventsInformation, (PVOID *)&audit);
	if (!NT_SUCCESS(status) || !audit) {
		Log(L"LsaQueryInformationPolicy(AuditEvents) failed", status);
		goto done;
	}
	LsaFreeMemory(audit);

	/* 3. Encrypted LSA private secret roundtrip (SysKey + RXact + lsarpc session key). */
	RtlInitUnicodeString(&secretKey, L"L$PowerXpSecretTest");
	RtlInitUnicodeString(&secretVal, L"PowerPC-XP-LSASRV-Secret-OK");
	status = LsaStorePrivateData(policy, &secretKey, &secretVal);
	if (!NT_SUCCESS(status)) {
		Log(L"LsaStorePrivateData failed", status);
		goto done;
	}
	status = LsaRetrievePrivateData(policy, &secretKey, &retrieved);
	if (!NT_SUCCESS(status) || !retrieved ||
		!RtlEqualUnicodeString(retrieved, &secretVal, FALSE)) {
		Log(L"LsaRetrievePrivateData mismatch", status);
		if (retrieved)
			LsaFreeMemory(retrieved);
		goto done;
	}
	LsaFreeMemory(retrieved);
	LsaStorePrivateData(policy, &secretKey, NULL);
	Log(L"LSA private secret roundtrip OK", 0);

	/* 4. LsaLookupSids for well-known SIDs (SYSTEM, Everyone). */
	if (!AllocateAndInitializeSid(&nt, 1, SECURITY_LOCAL_SYSTEM_RID, 0,0,0,0,0,0,0, &sids[0]) ||
		!AllocateAndInitializeSid(&world, 1, SECURITY_WORLD_RID, 0,0,0,0,0,0,0, &sids[1])) {
		Log(L"AllocateAndInitializeSid failed", GetLastError());
		goto done;
	}
	status = LsaLookupSids(policy, 2, sids, &refDomains, &names);
	if (!NT_SUCCESS(status) || !names ||
		names[0].Use != SidTypeWellKnownGroup || names[1].Use != SidTypeWellKnownGroup) {
		Log(L"LsaLookupSids failed", status);
		goto done;
	}
	Log(L"LsaLookupSids OK", 2);

	/* 5. Live secur32.dll -> lsasrv.dll \LsaAuthenticationPort LPC check. */
	hSecur32 = LoadLibraryW(L"secur32.dll");
	if (!hSecur32) {
		Log(L"LoadLibrary(secur32) failed", GetLastError());
		goto done;
	}
	{
		PFN_LSA_CONNECT_UNTRUSTED pConnect = (PFN_LSA_CONNECT_UNTRUSTED)GetProcAddress(hSecur32, "LsaConnectUntrusted");
		PFN_LSA_LOOKUP_AUTH_PKG pLookup = (PFN_LSA_LOOKUP_AUTH_PKG)GetProcAddress(hSecur32, "LsaLookupAuthenticationPackage");
		PFN_LSA_DEREGISTER_LOGON pDereg = (PFN_LSA_DEREGISTER_LOGON)GetProcAddress(hSecur32, "LsaDeregisterLogonProcess");
		LSA_STRING pkgName;
		ULONG pkgId = 0xFFFFFFFF;
		if (!pConnect || !pLookup || !pDereg) {
			Log(L"secur32 exports missing", 0);
			goto done;
		}
		status = pConnect(&lsaPort);
		if (!NT_SUCCESS(status)) {
			Log(L"LsaConnectUntrusted failed", status);
			goto done;
		}
		RtlInitString(&pkgName, "Negotiate");
		status = pLookup(lsaPort, &pkgName, &pkgId);
		pDereg(lsaPort);
		if (!NT_SUCCESS(status)) {
			Log(L"LsaLookupAuthenticationPackage(Negotiate) failed", status);
			goto done;
		}
		Log(L"secur32 Negotiate package id", pkgId);
	}

	ok = TRUE;
done:
	if (hSecur32)
		FreeLibrary(hSecur32);
	if (names)
		LsaFreeMemory(names);
	if (refDomains)
		LsaFreeMemory(refDomains);
	if (sids[0])
		FreeSid(sids[0]);
	if (sids[1])
		FreeSid(sids[1]);
	if (policy)
		LsaClose(policy);
	return ok;
}

static BOOL TestSam(void)
{
	WCHAR compName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD compLen = RTL_NUMBER_OF(compName);
	UNICODE_STRING builtinName, acctName, adminName, testUserName, testAliasName;
	OBJECT_ATTRIBUTES attrs = { sizeof(attrs) };
	SAM_HANDLE server = NULL, builtinDom = NULL, acctDom = NULL;
	SAM_HANDLE adminsAlias = NULL, adminUser = NULL, newUser = NULL, newAlias = NULL;
	PSID builtinSid = NULL, acctSid = NULL, newUserSid = NULL;
	PSID *members = NULL;
	PSAM_RID_ENUMERATION domains = NULL;
	SAM_ENUMERATE_HANDLE enumCtx = 0;
	ULONG domainCount = 0, grantedAccess = 0, newUserRid = 0, newAliasRid = 0, memberCount = 0;
	PULONG lookedRids = NULL;
	PSID_NAME_USE lookedUses = NULL;
	LSA_HANDLE policy = NULL;
	PLSA_REFERENCED_DOMAIN_LIST lsaDomains = NULL;
	PLSA_TRANSLATED_SID lsaSids = NULL;
	NTSTATUS status;
	BOOL ok = FALSE;

	if (!GetComputerNameW(compName, &compLen))
		return FALSE;

	status = SamConnect(NULL, &server, SAM_SERVER_CONNECT | SAM_SERVER_ENUMERATE_DOMAINS | SAM_SERVER_LOOKUP_DOMAIN, &attrs);
	if (!NT_SUCCESS(status)) {
		Log(L"SamConnect failed", status);
		return FALSE;
	}

	/* 1. Enumerate Builtin + Account domains. */
	status = SamEnumerateDomainsInSamServer(server, &enumCtx, (PVOID *)&domains, 0xFFFF, &domainCount);
	if ((!NT_SUCCESS(status) && status != STATUS_MORE_ENTRIES) || domainCount < 2) {
		Log(L"SamEnumerateDomains failed", status);
		goto done;
	}
	SamFreeMemory(domains);
	domains = NULL;
	Log(L"SAM domains", domainCount);

	/* 2. Open Builtin domain and verify Administrators alias (RID 544). */
	RtlInitUnicodeString(&builtinName, L"Builtin");
	status = SamLookupDomainInSamServer(server, &builtinName, &builtinSid);
	if (!NT_SUCCESS(status) || !builtinSid) {
		Log(L"SamLookupDomain(Builtin) failed", status);
		goto done;
	}
	status = SamOpenDomain(server, DOMAIN_LOOKUP | DOMAIN_READ_OTHER_PARAMETERS, builtinSid, &builtinDom);
	if (!NT_SUCCESS(status)) {
		Log(L"SamOpenDomain(Builtin) failed", status);
		goto done;
	}
	status = SamOpenAlias(builtinDom, ALIAS_READ_INFORMATION, DOMAIN_ALIAS_RID_ADMINS, &adminsAlias);
	if (!NT_SUCCESS(status)) {
		Log(L"SamOpenAlias(Admins) failed", status);
		goto done;
	}

	/* 3. Open Account domain and verify built-in Administrator user (RID 500). */
	RtlInitUnicodeString(&acctName, compName);
	status = SamLookupDomainInSamServer(server, &acctName, &acctSid);
	if (!NT_SUCCESS(status) || !acctSid) {
		Log(L"SamLookupDomain(Account) failed", status);
		goto done;
	}
	status = SamOpenDomain(server,
		DOMAIN_LOOKUP | DOMAIN_CREATE_USER | DOMAIN_CREATE_ALIAS | DOMAIN_READ_OTHER_PARAMETERS,
		acctSid, &acctDom);
	if (!NT_SUCCESS(status)) {
		Log(L"SamOpenDomain(Account) failed", status);
		goto done;
	}
	status = SamOpenUser(acctDom, USER_READ_GENERAL, DOMAIN_USER_RID_ADMIN, &adminUser);
	if (!NT_SUCCESS(status)) {
		Log(L"SamOpenUser(Admin) failed", status);
		goto done;
	}

	/* 4. Verify lsasrv -> samsrv integration via LsaLookupNames("Administrator"). */
	status = LsaOpenPolicy(NULL, &attrs, POLICY_LOOKUP_NAMES, &policy);
	if (!NT_SUCCESS(status)) {
		Log(L"LsaOpenPolicy(LookupNames) failed", status);
		goto done;
	}
	RtlInitUnicodeString(&adminName, L"Administrator");
	status = LsaLookupNames(policy, 1, &adminName, &lsaDomains, &lsaSids);
	if (!NT_SUCCESS(status) || !lsaSids || lsaSids[0].Use != SidTypeUser || lsaSids[0].RelativeId != DOMAIN_USER_RID_ADMIN) {
		Log(L"LsaLookupNames(Administrator) failed", status);
		goto done;
	}
	Log(L"LsaLookupNames Administrator rid", lsaSids[0].RelativeId);

	/* 5. Create local user + alias, add/verify/remove membership, lookup by name, delete both. */
	RtlInitUnicodeString(&testUserName, L"PowerXpUser");
	status = SamCreateUser2InDomain(acctDom, &testUserName, USER_NORMAL_ACCOUNT,
		USER_ALL_ACCESS | DELETE, &newUser, &grantedAccess, &newUserRid);
	if (!NT_SUCCESS(status) || newUserRid < 1000) {
		Log(L"SamCreateUser2InDomain failed", status);
		goto done;
	}
	status = SamRidToSid(newUser, newUserRid, &newUserSid);
	if (!NT_SUCCESS(status) || !newUserSid) {
		Log(L"SamRidToSid failed", status);
		goto done;
	}
	RtlInitUnicodeString(&testAliasName, L"PowerXpAlias");
	status = SamCreateAliasInDomain(acctDom, &testAliasName, ALIAS_ALL_ACCESS | DELETE, &newAlias, &newAliasRid);
	if (!NT_SUCCESS(status) || newAliasRid < 1000) {
		Log(L"SamCreateAliasInDomain failed", status);
		goto done;
	}
	status = SamAddMemberToAlias(newAlias, newUserSid);
	if (!NT_SUCCESS(status)) {
		Log(L"SamAddMemberToAlias failed", status);
		goto done;
	}
	status = SamGetMembersInAlias(newAlias, &members, &memberCount);
	if (!NT_SUCCESS(status) || memberCount != 1 || !members || !RtlEqualSid(members[0], newUserSid)) {
		Log(L"SamGetMembersInAlias mismatch", status);
		goto done;
	}
	status = SamLookupNamesInDomain(acctDom, 1, &testUserName, &lookedRids, &lookedUses);
	if (!NT_SUCCESS(status) || !lookedRids || !lookedUses ||
		lookedRids[0] != newUserRid || lookedUses[0] != SidTypeUser) {
		Log(L"SamLookupNamesInDomain failed", status);
		goto done;
	}
	status = SamRemoveMemberFromAlias(newAlias, newUserSid);
	if (!NT_SUCCESS(status)) {
		Log(L"SamRemoveMemberFromAlias failed", status);
		goto done;
	}
	status = SamDeleteAlias(newAlias);
	if (!NT_SUCCESS(status)) {
		Log(L"SamDeleteAlias failed", status);
		goto done;
	}
	newAlias = NULL;
	status = SamDeleteUser(newUser);
	if (!NT_SUCCESS(status)) {
		Log(L"SamDeleteUser failed", status);
		goto done;
	}
	newUser = NULL;
	Log(L"SAM user+alias lifecycle OK", newUserRid);
	ok = TRUE;

done:
	if (lookedRids) SamFreeMemory(lookedRids);
	if (lookedUses) SamFreeMemory(lookedUses);
	if (members) SamFreeMemory(members);
	if (newUserSid) SamFreeMemory(newUserSid);
	if (newAlias) SamCloseHandle(newAlias);
	if (newUser) SamCloseHandle(newUser);
	if (lsaSids) LsaFreeMemory(lsaSids);
	if (lsaDomains) LsaFreeMemory(lsaDomains);
	if (policy) LsaClose(policy);
	if (adminUser) SamCloseHandle(adminUser);
	if (adminsAlias) SamCloseHandle(adminsAlias);
	if (acctDom) SamCloseHandle(acctDom);
	if (builtinDom) SamCloseHandle(builtinDom);
	if (acctSid) SamFreeMemory(acctSid);
	if (builtinSid) SamFreeMemory(builtinSid);
	if (domains) SamFreeMemory(domains);
	if (server) SamCloseHandle(server);
	return ok;
}

static BOOL TestSamPersistence(void)
{
	WCHAR compName[MAX_COMPUTERNAME_LENGTH + 1];
	DWORD compLen = RTL_NUMBER_OF(compName);
	UNICODE_STRING acctName, secretKey, secretVal, userName, aliasName;
	OBJECT_ATTRIBUTES attrs = { sizeof(attrs) };
	LSA_HANDLE policy = NULL;
	PLSA_UNICODE_STRING retrieved = NULL;
	SAM_HANDLE server = NULL, acctDom = NULL, user = NULL, alias = NULL;
	PSID acctSid = NULL, userSid = NULL;
	PSID *members = NULL;
	PULONG userRids = NULL, aliasRids = NULL;
	PSID_NAME_USE userUses = NULL, aliasUses = NULL;
	PLSA_REFERENCED_DOMAIN_LIST lsaDomains = NULL;
	PLSA_TRANSLATED_SID lsaSids = NULL;
	ULONG grantedAccess = 0, userRid = 0, aliasRid = 0, memberCount = 0;
	NTSTATUS status;
	BOOL ok = FALSE;

	if (!GetComputerNameW(compName, &compLen))
		return FALSE;

	status = LsaOpenPolicy(NULL, &attrs,
		POLICY_GET_PRIVATE_INFORMATION | POLICY_CREATE_SECRET | POLICY_LOOKUP_NAMES,
		&policy);
	if (!NT_SUCCESS(status)) {
		Log(L"persist LsaOpenPolicy failed", status);
		return FALSE;
	}
	status = SamConnect(NULL, &server, SAM_SERVER_CONNECT | SAM_SERVER_LOOKUP_DOMAIN, &attrs);
	if (!NT_SUCCESS(status)) {
		Log(L"persist SamConnect failed", status);
		goto done;
	}
	RtlInitUnicodeString(&acctName, compName);
	status = SamLookupDomainInSamServer(server, &acctName, &acctSid);
	if (!NT_SUCCESS(status) || !acctSid) {
		Log(L"persist SamLookupDomain failed", status);
		goto done;
	}
	status = SamOpenDomain(server,
		DOMAIN_LOOKUP | DOMAIN_CREATE_USER | DOMAIN_CREATE_ALIAS | DOMAIN_READ_OTHER_PARAMETERS,
		acctSid, &acctDom);
	if (!NT_SUCCESS(status)) {
		Log(L"persist SamOpenDomain failed", status);
		goto done;
	}

	RtlInitUnicodeString(&secretKey, L"L$PowerXpPersistSecret");
	RtlInitUnicodeString(&secretVal, L"PowerPC-XP-Persist-Secret-OK");
	RtlInitUnicodeString(&userName, L"PowerXpPersistUser");
	RtlInitUnicodeString(&aliasName, L"PowerXpPersistAlias");

	status = LsaRetrievePrivateData(policy, &secretKey, &retrieved);
	if (status == STATUS_OBJECT_NAME_NOT_FOUND) {
		/* First boot: seed encrypted LSA secret + SAM user and alias membership. */
		status = LsaStorePrivateData(policy, &secretKey, &secretVal);
		if (!NT_SUCCESS(status)) {
			Log(L"persist LsaStorePrivateData failed", status);
			goto done;
		}
		status = SamCreateUser2InDomain(acctDom, &userName, USER_NORMAL_ACCOUNT,
			USER_ALL_ACCESS | DELETE, &user, &grantedAccess, &userRid);
		if (!NT_SUCCESS(status) || userRid < 1000) {
			Log(L"persist SamCreateUser2 failed", status);
			goto done;
		}
		status = SamRidToSid(user, userRid, &userSid);
		if (!NT_SUCCESS(status) || !userSid) {
			Log(L"persist SamRidToSid failed", status);
			goto done;
		}
		status = SamCreateAliasInDomain(acctDom, &aliasName, ALIAS_ALL_ACCESS | DELETE, &alias, &aliasRid);
		if (!NT_SUCCESS(status) || aliasRid < 1000) {
			Log(L"persist SamCreateAlias failed", status);
			goto done;
		}
		status = SamAddMemberToAlias(alias, userSid);
		if (!NT_SUCCESS(status)) {
			Log(L"persist SamAddMemberToAlias failed", status);
			goto done;
		}
		Log(L"persist seeded user rid", userRid);
		ok = TRUE;
		goto done;
	}

	if (!NT_SUCCESS(status) || !retrieved || !RtlEqualUnicodeString(retrieved, &secretVal, FALSE)) {
		Log(L"persist secret mismatch", status);
		goto done;
	}

	/* Second boot: verify SAM user, alias membership, and LSA->SAM lookup survived reboot. */
	status = SamLookupNamesInDomain(acctDom, 1, &userName, &userRids, &userUses);
	if (!NT_SUCCESS(status) || !userRids || !userUses ||
		userUses[0] != SidTypeUser || userRids[0] < 1000) {
		Log(L"persist user lookup failed", status);
		goto done;
	}
	userRid = userRids[0];
	status = SamOpenUser(acctDom, USER_READ_GENERAL | DELETE, userRid, &user);
	if (!NT_SUCCESS(status)) {
		Log(L"persist SamOpenUser failed", status);
		goto done;
	}
	status = SamRidToSid(user, userRid, &userSid);
	if (!NT_SUCCESS(status) || !userSid) {
		Log(L"persist verify SamRidToSid failed", status);
		goto done;
	}
	status = LsaLookupNames(policy, 1, &userName, &lsaDomains, &lsaSids);
	if (!NT_SUCCESS(status) || !lsaSids ||
		lsaSids[0].Use != SidTypeUser || lsaSids[0].RelativeId != userRid) {
		Log(L"persist LsaLookupNames failed", status);
		goto done;
	}
	status = SamLookupNamesInDomain(acctDom, 1, &aliasName, &aliasRids, &aliasUses);
	if (!NT_SUCCESS(status) || !aliasRids || !aliasUses ||
		aliasUses[0] != SidTypeAlias || aliasRids[0] < 1000) {
		Log(L"persist alias lookup failed", status);
		goto done;
	}
	status = SamOpenAlias(acctDom,
		ALIAS_READ_INFORMATION | ALIAS_LIST_MEMBERS | ALIAS_REMOVE_MEMBER | DELETE,
		aliasRids[0], &alias);
	if (!NT_SUCCESS(status)) {
		Log(L"persist SamOpenAlias failed", status);
		goto done;
	}
	status = SamGetMembersInAlias(alias, &members, &memberCount);
	if (!NT_SUCCESS(status) || memberCount != 1 || !members || !RtlEqualSid(members[0], userSid)) {
		Log(L"persist alias membership mismatch", status);
		goto done;
	}
	secondBoot = TRUE;
	Log(L"persist verified user rid", userRid);

	SamRemoveMemberFromAlias(alias, userSid);
	if (NT_SUCCESS(SamDeleteAlias(alias)))
		alias = NULL;
	if (NT_SUCCESS(SamDeleteUser(user)))
		user = NULL;
	LsaStorePrivateData(policy, &secretKey, NULL);
	ok = TRUE;

done:
	if (members) SamFreeMemory(members);
	if (lsaSids) LsaFreeMemory(lsaSids);
	if (lsaDomains) LsaFreeMemory(lsaDomains);
	if (aliasRids) SamFreeMemory(aliasRids);
	if (aliasUses) SamFreeMemory(aliasUses);
	if (userRids) SamFreeMemory(userRids);
	if (userUses) SamFreeMemory(userUses);
	if (userSid) SamFreeMemory(userSid);
	if (alias) SamCloseHandle(alias);
	if (user) SamCloseHandle(user);
	if (acctSid) SamFreeMemory(acctSid);
	if (acctDom) SamCloseHandle(acctDom);
	if (server) SamCloseHandle(server);
	if (retrieved) LsaFreeMemory(retrieved);
	if (policy) LsaClose(policy);
	return ok;
}

static BOOL WaitForState(SC_HANDLE service, DWORD desired)
{
	SERVICE_STATUS status;
	DWORD start = GetTickCount();
	do {
		if (!QueryServiceStatus(service, &status))
			return FALSE;
		if (status.dwCurrentState == desired)
			return TRUE;
		Sleep(100);
	} while (GetTickCount() - start < 15000);
	Log(L"unexpected state", status.dwCurrentState);
	SetLastError(ERROR_TIMEOUT);
	return FALSE;
}

static BOOL CheckSharedService(SC_HANDLE manager, LPCWSTR name, LPCWSTR marker)
{
	SERVICE_STATUS_PROCESS status;
	SC_HANDLE service = OpenServiceW(manager, name, SERVICE_QUERY_STATUS);
	DWORD needed;
	BOOL ok = service && QueryServiceStatusEx(service, SC_STATUS_PROCESS_INFO, (BYTE *)&status,
	                                         sizeof(status), &needed);
	if (!ok)
		Log(name, GetLastError());
	else if (status.dwCurrentState != SERVICE_RUNNING || !status.dwProcessId ||
	         status.dwServiceType != SERVICE_WIN32_SHARE_PROCESS) {
		Log(name, status.dwCurrentState);
		ok = FALSE;
	} else
		Log(marker, status.dwProcessId);
	if (service)
		CloseServiceHandle(service);
	return ok;
}

static BOOL CheckSentinelBytes(const BYTE *buf, ULONG len, ULONG skip_start, ULONG skip_len)
{
	ULONG i;
	for (i = 0; i < len; i++) {
		if (i >= skip_start && i < skip_start + skip_len)
			continue;
		if (buf[i] != (BYTE)(0xA5 ^ i))
			return FALSE;
	}
	return TRUE;
}

static BOOL TestUnalignedAccesses(void)
{
	union {
		double align;
		BYTE b[48];
	} buf;
	double dval = 46.75, dread = 0.0;
	float fval = 1.25f, fread = 0.0f;
	ULONG wval = 0x12345678UL, wread = 0;
	USHORT hval = 0xBEEF, hread = 0;
	BYTE *base;
	ULONG caught = 0;
	ULONG i;

	/* Without SEM_NOALIGNMENTFAULTEXCEPT, unaligned stfd must trap instead of corrupting neighbors. */
	for (i = 0; i < sizeof(buf.b); i++)
		buf.b[i] = (BYTE)(0xA5 ^ i);
	__try {
		__asm__ __volatile__("stfd %0, 0(%1)" : : "f"(dval), "b"(buf.b + 20) : "memory");
	} __except (GetExceptionCode() == STATUS_DATATYPE_MISALIGNMENT ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
		caught = GetExceptionCode();
	}
	if (caught != STATUS_DATATYPE_MISALIGNMENT || !CheckSentinelBytes(buf.b, sizeof(buf.b), 0, 0)) {
		Log(L"PowerPC unaligned trap check failed", caught);
		return FALSE;
	}

	SetErrorMode(SetErrorMode(0) | SEM_NOALIGNMENTFAULTEXCEPT);

	for (i = 0; i < sizeof(buf.b); i++)
		buf.b[i] = (BYTE)(0xA5 ^ i);
	__asm__ __volatile__("stfd %0, 0(%1)" : : "f"(dval), "b"(buf.b + 20) : "memory");
	__asm__ __volatile__("lfd %0, 0(%1)" : "=f"(dread) : "b"(buf.b + 20) : "memory");
	if (dread != dval || !CheckSentinelBytes(buf.b, sizeof(buf.b), 20, 8) ||
	    buf.b[20] != 0x00 || buf.b[21] != 0x00 || buf.b[22] != 0x00 || buf.b[23] != 0x00 ||
	    buf.b[24] != 0x00 || buf.b[25] != 0x60 || buf.b[26] != 0x47 || buf.b[27] != 0x40) {
		Log(L"PowerPC unaligned stfd/lfd failed", *(ULONG *)(buf.b + 8));
		return FALSE;
	}

	for (i = 0; i < sizeof(buf.b); i++)
		buf.b[i] = (BYTE)(0xA5 ^ i);
	base = buf.b + 16;
	dread = 0.0;
	__asm__ __volatile__("stfdu %1, 4(%0)" : "+b"(base) : "f"(dval) : "memory");
	__asm__ __volatile__("lfd %0, 0(%1)" : "=f"(dread) : "b"(buf.b + 20) : "memory");
	if (base != buf.b + 20 || dread != dval || !CheckSentinelBytes(buf.b, sizeof(buf.b), 20, 8)) {
		Log(L"PowerPC unaligned stfdu failed", (DWORD)(ULONG_PTR)(base - buf.b));
		return FALSE;
	}

	for (i = 0; i < sizeof(buf.b); i++)
		buf.b[i] = (BYTE)(0xA5 ^ i);
	__asm__ __volatile__("stfs %0, 0(%1)" : : "f"(fval), "b"(buf.b + 21) : "memory");
	__asm__ __volatile__("lfs %0, 0(%1)" : "=f"(fread) : "b"(buf.b + 21) : "memory");
	if (fread != fval || !CheckSentinelBytes(buf.b, sizeof(buf.b), 21, 4) ||
	    buf.b[21] != 0x00 || buf.b[22] != 0x00 || buf.b[23] != 0xA0 || buf.b[24] != 0x3F) {
		Log(L"PowerPC unaligned stfs/lfs failed", buf.b[24]);
		return FALSE;
	}

	for (i = 0; i < sizeof(buf.b); i++)
		buf.b[i] = (BYTE)(0xA5 ^ i);
	__asm__ __volatile__("stw %0, 0(%1)" : : "r"(wval), "b"(buf.b + 22) : "memory");
	__asm__ __volatile__("lwz %0, 0(%1)" : "=r"(wread) : "b"(buf.b + 22) : "memory");
	if (wread != wval || !CheckSentinelBytes(buf.b, sizeof(buf.b), 22, 4) ||
	    buf.b[22] != 0x78 || buf.b[23] != 0x56 || buf.b[24] != 0x34 || buf.b[25] != 0x12) {
		Log(L"PowerPC unaligned stw/lwz failed", wread);
		return FALSE;
	}

	for (i = 0; i < sizeof(buf.b); i++)
		buf.b[i] = (BYTE)(0xA5 ^ i);
	__asm__ __volatile__("sth %0, 0(%1)" : : "r"(hval), "b"(buf.b + 23) : "memory");
	__asm__ __volatile__("lhz %0, 0(%1)" : "=r"(hread) : "b"(buf.b + 23) : "memory");
	if (hread != hval || !CheckSentinelBytes(buf.b, sizeof(buf.b), 23, 2) ||
	    buf.b[23] != 0xEF || buf.b[24] != 0xBE) {
		Log(L"PowerPC unaligned sth/lhz failed", hread);
		return FALSE;
	}

	Log(L"PowerPC unaligned LE fixups OK", 1);
	return TRUE;
}

#define TEST_VEH_EXC_CODE 0xE0005645UL

static ULONG veh_order;
static ULONG veh_av_hits;
static volatile ULONG veh_fallback_word = 0xCAFEBABEUL;

static LONG CALLBACK VehFirstHandler(PEXCEPTION_POINTERS ep)
{
	if (ep->ExceptionRecord->ExceptionCode == TEST_VEH_EXC_CODE) {
		veh_order = (veh_order << 4) | 1;
		return EXCEPTION_CONTINUE_SEARCH;
	}
	if (ep->ExceptionRecord->ExceptionCode == STATUS_ACCESS_VIOLATION &&
	    ep->ExceptionRecord->NumberParameters >= 2 &&
	    ep->ExceptionRecord->ExceptionInformation[1] < 0x1000 &&
	    ep->ContextRecord->Gpr9 == 0) {
		veh_av_hits++;
		ep->ContextRecord->Gpr9 = (DWORD)(ULONG_PTR)&veh_fallback_word;
		return EXCEPTION_CONTINUE_EXECUTION;
	}
	return EXCEPTION_CONTINUE_SEARCH;
}

static LONG CALLBACK VehLastHandler(PEXCEPTION_POINTERS ep)
{
	if (ep->ExceptionRecord->ExceptionCode == TEST_VEH_EXC_CODE ||
	    ep->ExceptionRecord->ExceptionCode == STATUS_ACCESS_VIOLATION) {
		veh_order = (veh_order << 4) | 2;
	}
	return EXCEPTION_CONTINUE_SEARCH;
}

static BOOL TestVectoredExceptions(void)
{
	PVOID h_last, h_first;
	ULONG caught = 0, val = 0;

	veh_order = 0;
	veh_av_hits = 0;
	h_last = AddVectoredExceptionHandler(0, VehLastHandler);
	h_first = AddVectoredExceptionHandler(1, VehFirstHandler);
	if (!h_last || !h_first) {
		Log(L"AddVectoredExceptionHandler failed", 0);
		if (h_first) RemoveVectoredExceptionHandler(h_first);
		if (h_last) RemoveVectoredExceptionHandler(h_last);
		return FALSE;
	}

	__try {
		RaiseException(TEST_VEH_EXC_CODE, 0, 0, NULL);
	} __except (GetExceptionCode() == TEST_VEH_EXC_CODE ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
		caught = GetExceptionCode();
	}
	if (caught != TEST_VEH_EXC_CODE || veh_order != 0x12) {
		Log(L"PowerPC VEH search order failed", veh_order);
		RemoveVectoredExceptionHandler(h_first);
		RemoveVectoredExceptionHandler(h_last);
		return FALSE;
	}

	veh_order = 0;
	__asm__ __volatile__("li 9, 0\n\tlwz %0, 0(9)" : "=r"(val) : : "9", "memory");
	if (val != 0xCAFEBABEUL || veh_av_hits != 1 || veh_order != 0) {
		Log(L"PowerPC VEH continue execution failed", val);
		RemoveVectoredExceptionHandler(h_first);
		RemoveVectoredExceptionHandler(h_last);
		return FALSE;
	}

	if (!RemoveVectoredExceptionHandler(h_first) || !RemoveVectoredExceptionHandler(h_last)) {
		Log(L"RemoveVectoredExceptionHandler failed", 0);
		return FALSE;
	}

	veh_order = 0;
	caught = 0;
	__try {
		RaiseException(TEST_VEH_EXC_CODE, 0, 0, NULL);
	} __except (GetExceptionCode() == TEST_VEH_EXC_CODE ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
		caught = GetExceptionCode();
	}
	if (caught != TEST_VEH_EXC_CODE || veh_order != 0) {
		Log(L"PowerPC VEH still fired after remove", veh_order);
		return FALSE;
	}

	Log(L"PowerPC VEH dispatch OK", 1);
	return TRUE;
}

static BOOL TestServices(void)
{
	SC_HANDLE manager, sam, worker, missing;
	SERVICE_STATUS_PROCESS status;
	SERVICE_STATUS reply;
	DWORD size;
	BOOL ok = FALSE;
	HANDLE ready = OpenEventW(SYNCHRONIZE, FALSE, L"SC_AutoStartComplete");

	/* StartServiceW needs the controller to release its startup lock first. */
	if (!ready || WaitForSingleObject(ready, 30000) != WAIT_OBJECT_0) {
		Log(L"autostart did not complete", GetLastError());
		return FALSE;
	}
	CloseHandle(ready);
	manager = OpenSCManagerW(NULL, NULL, SC_MANAGER_CONNECT | SC_MANAGER_CREATE_SERVICE);
	if (!manager) {
		Log(L"OpenSCManagerW failed", GetLastError());
		return FALSE;
	}
	sam = OpenServiceW(manager, L"SamSs", SERVICE_QUERY_STATUS);
	if (!sam || !WaitForState(sam, SERVICE_RUNNING) ||
		!QueryServiceStatusEx(sam, SC_STATUS_PROCESS_INFO, (BYTE *)&status, sizeof(status), &size)) {
		Log(L"SamSs query failed", GetLastError());
		goto done;
	}
	Log(L"SamSs running pid", status.dwProcessId);
	if (!TestUnalignedAccesses())
		goto done;
	if (!TestVectoredExceptions())
		goto done;
	if (!TestKsecDD())
		goto done;
	if (!TestPolicy())
		goto done;
	if (!TestSam())
		goto done;
	if (!TestSamPersistence())
		goto done;
	if (!CheckSharedService(manager, L"EventLog", L"EventLog running pid") ||
	    !CheckSharedService(manager, L"RpcSs", L"RpcSs running pid") ||
	    !TestSvchost(manager) || !TestAudit() || !TestEventLog(secondBoot))
		goto done;
	{
		BOOL com_ok = TRUE;
		if (!TestRpcSs())
			com_ok = FALSE;
		if (!TestComProtocol())
			com_ok = FALSE;
		if (!TestComApartments())
			com_ok = FALSE;
		if (GetFileAttributesW(L"C:\\WINDOWS\\SysWOW32\\wowcom_x86.exe") != INVALID_FILE_ATTRIBUTES &&
		    !TestWowCom())
			com_ok = FALSE;
		if (!com_ok)
			goto done;
	}
	missing = OpenServiceW(manager, L"PowerXpMissing", SERVICE_QUERY_STATUS);
	if (missing || GetLastError() != ERROR_SERVICE_DOES_NOT_EXIST) {
		Log(L"wrong missing-service result", GetLastError());
		if (missing)
			CloseServiceHandle(missing);
		goto done;
	}
	worker = OpenServiceW(manager, L"PowerXpWorker", SERVICE_START | SERVICE_STOP | SERVICE_QUERY_STATUS);
	if (!worker) {
		Log(L"worker open failed", GetLastError());
		goto done;
	}
	if (!StartServiceW(worker, 0, NULL) || !WaitForState(worker, SERVICE_RUNNING))
		Log(L"worker start failed", GetLastError());
	else if (!ControlService(worker, SERVICE_CONTROL_STOP, &reply) || !WaitForState(worker, SERVICE_STOPPED))
		Log(L"worker stop failed", GetLastError());
	else
		ok = TRUE;
	CloseServiceHandle(worker);
done:
	if (sam)
		CloseServiceHandle(sam);
	CloseServiceHandle(manager);
	return ok;
}

static VOID WINAPI Control(DWORD code)
{
	if (code == SERVICE_CONTROL_STOP) {
		Log(L"received stop in pid", GetCurrentProcessId());
		SetEvent(stopEvent);
	}
}

static VOID WINAPI ServiceMain(DWORD argc, LPWSTR *argv)
{
	SERVICE_STATUS_HANDLE handle;
	SERVICE_STATUS status = { SERVICE_WIN32_OWN_PROCESS, SERVICE_RUNNING };
	BOOL worker = argc && !lstrcmpiW(argv[0], L"PowerXpWorker");
	BOOL ok;
	Log(worker ? L"worker pid" : L"controller pid", GetCurrentProcessId());
	stopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
	handle = RegisterServiceCtrlHandlerW(argv[0], Control);
	if (!handle || !stopEvent) {
		Log(L"register failed", GetLastError());
		return;
	}
	if (worker)
		status.dwControlsAccepted = SERVICE_ACCEPT_STOP;
	if (!SetServiceStatus(handle, &status)) {
		Log(L"set running failed", GetLastError());
		return;
	}
	ok = worker ? WaitForSingleObject(stopEvent, 30000) == WAIT_OBJECT_0 : TestServices();
	status.dwCurrentState = SERVICE_STOPPED;
	status.dwControlsAccepted = 0;
	status.dwWin32ExitCode = ok ? NO_ERROR : ERROR_GEN_FAILURE;
	/* The dispatcher can return and exit the process as soon as we report STOPPED. */
	if (!worker) {
		if (ok && GetFileAttributesW(L"C:\\WINDOWS\\TEMP\\poweroff.flg") != INVALID_FILE_ATTRIBUTES) {
			DeleteFileW(L"C:\\WINDOWS\\TEMP\\poweroff.flg");
			powerOffAfterTest = TRUE;
		}
		Log(ok ? L"PASS" : L"FAIL", status.dwWin32ExitCode);
	}
	CloseHandle(stopEvent);
	SetServiceStatus(handle, &status);
}

VOID WINAPI WinMainCRTStartup(void)
{
	SERVICE_TABLE_ENTRYW table[] = { { L"", ServiceMain }, { NULL, NULL } };
	if (wcsstr(GetCommandLineW(), L" --com-server"))
		ExitProcess(TestComServer() ? 0 : 1);
	if (!lstrcmpW(GetCommandLineW(), L"svctest.exe --com-client"))
		ExitProcess(TestComClient() ? 0 : 1);
	if (wcsstr(GetCommandLineW(), L" --com-protocol-client"))
		ExitProcess(TestComProtocolClient() ? 0 : 1);
	if (!StartServiceCtrlDispatcherW(table)) {
		Log(L"dispatcher failed", GetLastError());
		ExitProcess(1);
	}
	if (powerOffAfterTest) {
		BOOLEAN wasEnabled = FALSE;
		Sleep(300);
		Log(L"clean shutdown", 0);
		/* SE_SHUTDOWN_PRIVILEGE = 19 */
		RtlAdjustPrivilege(19, TRUE, FALSE, &wasEnabled);
		/* Let Winlogon notify the SCM before shutdown so EventLog closes
		 * its files and records a clean stop. */
		if (!ExitWindowsEx(EWX_POWEROFF | EWX_FORCE, 0))
			Log(L"ExitWindowsEx failed", GetLastError());
	}
	ExitProcess(0);
}
