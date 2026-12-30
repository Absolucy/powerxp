/* C++ linkage stub for DPAPINotifyPasswordChange (declared without extern "C" in credmgr.cxx). */
#include <nt.h>
#include <ntrtl.h>
#include <nturtl.h>
#include <windows.h>

ULONG
DPAPINotifyPasswordChange(
	PUNICODE_STRING NetbiosDomainName,
	PUNICODE_STRING AccountName,
	PUNICODE_STRING OldPassword,
	PUNICODE_STRING NewPassword
	)
{
	(void)NetbiosDomainName;
	(void)AccountName;
	(void)OldPassword;
	(void)NewPassword;
	return ERROR_SUCCESS;
}
