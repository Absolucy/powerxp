/* Narrow include surface for the XP dsexe, service dispatcher and SRM
 * sources. The workstation port doesn't link the directory server or SSPI. */
#pragma once
#include "policy.h"
#include <ntrmlsa.h>

typedef struct {
	HANDLE LsaCommandPortHandle;
	HANDLE RmCommandPortHandle;
} LSAP_STATE;

typedef NTSTATUS (*PLSA_COMMAND_WORKER)(PLSA_COMMAND_MESSAGE, PLSA_REPLY_MESSAGE);
NTSTATUS LsapComponentTestWrkr(PLSA_COMMAND_MESSAGE, PLSA_REPLY_MESSAGE);
NTSTATUS LsapUnsupportedCommand(PLSA_COMMAND_MESSAGE, PLSA_REPLY_MESSAGE);
NTSTATUS LsapCallRm(RM_COMMAND_NUMBER, PVOID, ULONG, PVOID, ULONG);
BOOLEAN LsapRmInitializeServer(VOID);
NTSTATUS PowerXpConnectReferenceMonitor(VOID);
NTSTATUS PowerXpStartAccountDomain(VOID);
NTSTATUS ServiceInit(VOID);

#define DebugLog(args) ((void)0)

VOID LsaLog(PCSTR message, ULONG status);
