/* Minimal types from ds/security/protocols/kerberos/idl/pacndr.idl needed by kerbcomm.h. */
#pragma once

typedef struct _PAC_SID_AND_ATTRIBUTES {
	PISID Sid;
	ULONG Attributes;
} PAC_SID_AND_ATTRIBUTES, *PPAC_SID_AND_ATTRIBUTES;

typedef struct _PAC_LUID_AND_ATTRIBUTES {
	LUID Luid;
	ULONG Attributes;
} PAC_LUID_AND_ATTRIBUTES, *PPAC_LUID_AND_ATTRIBUTES;

typedef struct _PAC_TOKEN_GROUPS {
	ULONG GroupCount;
	PAC_SID_AND_ATTRIBUTES Groups[1];
} PAC_TOKEN_GROUPS, *PPAC_TOKEN_GROUPS;

typedef struct _PAC_TOKEN_PRIVILEGES {
	ULONG PrivilegeCount;
	PAC_LUID_AND_ATTRIBUTES Privileges[1];
} PAC_TOKEN_PRIVILEGES, *PPAC_TOKEN_PRIVILEGES;

typedef struct _KERB_TOKEN_RESTRICTIONS {
	ULONG Flags;
	PPAC_TOKEN_GROUPS GroupsToDisable;
	PPAC_TOKEN_GROUPS RestrictedSids;
	PPAC_TOKEN_PRIVILEGES PrivilegesToDelete;
} KERB_TOKEN_RESTRICTIONS, *PKERB_TOKEN_RESTRICTIONS;
