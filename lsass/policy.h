/* Read-only local policy transport for the PowerXP workstation.
 * LPC carries fixed sized data, never pointers from the other process. */
#pragma once
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>
#include <ntlsa.h>

#define POLICY_PORT L"\\PowerXpLsaPolicy"
#define POLICY_READY L"LSA_RPC_SERVER_ACTIVE"

typedef struct {
	ULONG Sid[6]; /* S-1-5-21-x-y-z */
	WCHAR Name[MAX_COMPUTERNAME_LENGTH + 1];
} LOCAL_ACCOUNT_DOMAIN;

typedef struct {
	PORT_MESSAGE Header;
	POLICY_INFORMATION_CLASS Class;
	NTSTATUS Status;
	LOCAL_ACCOUNT_DOMAIN Domain;
} POLICY_MESSAGE;

C_ASSERT(sizeof(POLICY_MESSAGE) <= PORT_MAXIMUM_MESSAGE_LENGTH);
