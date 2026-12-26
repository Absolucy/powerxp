/*
 * Minimal fallback stubs for optional Windows XP DLLs not built on PPC
 * (devmgr, setupapi, syssetup, userenv, imm32, version, mpr, htmlhelp, etc.).
 * Compiled standalone (no windows.h) so stub signatures never collide with SDK headers.
 * PowerPC calling convention is caller-cleanup so zero-arg fallback stubs are ABI-safe.
 */

typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef long LONG;
typedef long HRESULT;
typedef unsigned long ULONG_PTR;
typedef void *HANDLE;
typedef void *HWND;
typedef void *HKEY;
typedef const char *LPCSTR;
typedef const unsigned short *LPCWSTR;
typedef unsigned short *LPWSTR;

#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define INVALID_HANDLE_VALUE ((HANDLE)(ULONG_PTR)-1)
#define ERROR_CALL_NOT_IMPLEMENTED 120UL
#define ERROR_NOT_CONNECTED 2250UL
#define E_NOTIMPL ((HRESULT)0x80004001L)

extern void SetLastError(DWORD dwErrCode);
extern int MultiByteToWideChar(UINT cp, DWORD flags, LPCSTR src, int cb, LPWSTR dst, int cch);
extern LONG RegLoadKeyW(HKEY hKey, LPCWSTR lpSubKey, LPCWSTR lpFile);
extern LONG RegUnLoadKeyW(HKEY hKey, LPCWSTR lpSubKey);

#define DEFINE_IMP(name) void * const __imp_##name = (void *)&name
#define STUB_BOOL(name)   BOOL name(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE; } DEFINE_IMP(name)
#define STUB_DWORD(name)  DWORD name(void) { return ERROR_CALL_NOT_IMPLEMENTED; } DEFINE_IMP(name)
#define STUB_ZERO(name)   ULONG_PTR name(void) { return 0; } DEFINE_IMP(name)
#define STUB_NEG1(name)   LONG name(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return -1; } DEFINE_IMP(name)
#define STUB_INVH(name)   HANDLE name(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return INVALID_HANDLE_VALUE; } DEFINE_IMP(name)
#define STUB_VOID(name)   void name(void) {} DEFINE_IMP(name)
#define STUB_HRESULT(name) HRESULT name(void) { return E_NOTIMPL; } DEFINE_IMP(name)

/* htmlhelp */
STUB_ZERO(HtmlHelpW);
STUB_ZERO(HtmlHelpA);

/* devmgr */
STUB_ZERO(DeviceCreateHardwarePage);
STUB_ZERO(DeviceCreateHardwarePageEx);

/* imm32 */
BOOL ImmDisableIME(DWORD dwThreadId) { (void)dwThreadId; return TRUE; }
DEFINE_IMP(ImmDisableIME);
STUB_ZERO(ImmAssociateContext);
STUB_BOOL(ImmIsIME);
STUB_ZERO(ImmGetDescriptionW);

/* mpr */
DWORD WNetGetConnectionW(void) { return ERROR_NOT_CONNECTED; }
DEFINE_IMP(WNetGetConnectionW);

/* version */
STUB_ZERO(GetFileVersionInfoSizeW);
STUB_BOOL(GetFileVersionInfoW);
STUB_BOOL(VerQueryValueW);

/* userenv */
STUB_BOOL(GetDefaultUserProfileDirectoryW);
STUB_BOOL(CopyProfileDirectoryExW);
STUB_BOOL(DeleteProfileW);
STUB_BOOL(GetProfileType);

/* secur32 */
STUB_BOOL(GetUserNameExW);

/* msgina */
STUB_HRESULT(ShellGetUserList);
STUB_BOOL(ShellIsFriendlyUIActive);
STUB_BOOL(ShellIsMultipleUsersEnabled);

/* usp10 */
STUB_HRESULT(ScriptIsComplex);

/* advapi32 security */
STUB_DWORD(RegGetKeySecurity);

/* syssetup */
STUB_DWORD(SetupChangeLocaleEx);
STUB_DWORD(SetupChangeFontSize);

/* setupapi */
STUB_INVH(SetupOpenInfFileW);
STUB_BOOL(SetupOpenAppendInfFileW);
STUB_VOID(SetupCloseInfFile);
STUB_BOOL(SetupFindFirstLineW);
STUB_BOOL(SetupFindNextLine);
STUB_NEG1(SetupGetLineCountW);
STUB_BOOL(SetupGetLineByIndexW);
STUB_DWORD(SetupGetFieldCount);
STUB_BOOL(SetupGetIntField);
STUB_BOOL(SetupGetStringFieldW);
STUB_INVH(SetupOpenFileQueue);
STUB_BOOL(SetupCloseFileQueue);
STUB_BOOL(SetupInstallFilesFromInfSectionW);
STUB_BOOL(SetupInstallFromInfSectionW);
STUB_BOOL(SetupScanFileQueueW);
STUB_BOOL(SetupCommitFileQueueW);
STUB_ZERO(SetupInitDefaultQueueCallbackEx);
STUB_VOID(SetupTermDefaultQueueCallback);
STUB_ZERO(SetupDefaultQueueCallbackW);
STUB_BOOL(SetupCopyOEMInfW);
STUB_INVH(SetupDiCreateDeviceInfoList);
STUB_BOOL(SetupDiCreateDeviceInfoW);
STUB_BOOL(SetupDiRegisterDeviceInfo);
STUB_BOOL(SetupDiDeleteDeviceInfo);
STUB_BOOL(SetupDiOpenDeviceInfoA);
STUB_BOOL(SetupDiDestroyDeviceInfoList);
STUB_BOOL(SetupDiBuildDriverInfoList);
STUB_BOOL(SetupDiDestroyDriverInfoList);
STUB_BOOL(SetupDiEnumDriverInfoW);
STUB_BOOL(SetupDiGetDriverInfoDetailW);
STUB_BOOL(SetupDiGetDriverInstallParamsW);
STUB_BOOL(SetupDiSetDriverInstallParamsW);
STUB_BOOL(SetupDiGetSelectedDriverW);
STUB_BOOL(SetupDiSetSelectedDriverW);
STUB_BOOL(SetupDiGetDeviceInstallParamsW);
STUB_BOOL(SetupDiSetDeviceInstallParamsW);
STUB_BOOL(SetupDiGetDeviceRegistryPropertyW);
STUB_BOOL(SetupDiSetDeviceRegistryPropertyW);
STUB_BOOL(SetupDiGetActualSectionToInstallW);
STUB_BOOL(SetupDiInstallDevice);
STUB_INVH(SetupDiOpenDevRegKey);
STUB_BOOL(SetupDiDeleteDevRegKey);
STUB_INVH(SetupDiOpenClassRegKey);
STUB_BOOL(SetupDiOpenDeviceInterfaceW);
STUB_BOOL(SetupDiGetDeviceInterfaceDetailW);
STUB_INVH(SetupDiOpenDeviceInterfaceRegKey);
STUB_BOOL(SetupDiCallClassInstaller);
STUB_BOOL(SetupDiCreateDeviceInterfaceW);
STUB_INVH(SetupDiCreateDeviceInterfaceRegKeyW);
STUB_INVH(SetupDiCreateDevRegKeyW);
STUB_BOOL(SetupDiEnumDeviceInfo);
STUB_BOOL(SetupDiEnumDeviceInterfaces);
STUB_INVH(SetupDiGetClassDevsW);
STUB_INVH(SetupDiGetClassDevsExW);
STUB_BOOL(SetupDiChangeState);
STUB_BOOL(SetupDiSetClassInstallParamsW);
STUB_BOOL(SetupInstallServicesFromInfSectionW);
STUB_BOOL(SetupOpenLog);
STUB_VOID(SetupCloseLog);
STUB_BOOL(SetupLogErrorW);
STUB_DWORD(CM_Get_DevNode_Registry_PropertyW);
STUB_DWORD(CM_Get_Device_IDW);
STUB_DWORD(CM_Get_Device_ID_ExW);
STUB_DWORD(CM_Get_DevNode_Status);
STUB_DWORD(CM_Get_Child);
STUB_DWORD(CM_Get_Device_ID_Size);
STUB_DWORD(CM_Get_Sibling);
STUB_DWORD(CM_Locate_DevNodeW);
STUB_DWORD(CM_Get_Hardware_Profile_Info_ExW);
STUB_DWORD(CM_Get_HW_Prof_Flags_ExW);

/* powercfg optional UPS tab */
STUB_BOOL(IsUpsPresent);
STUB_BOOL(UPSMainPageProc);

/* mstask GUIDs for powercfg alarm.c */
typedef struct {
	unsigned long Data1;
	unsigned short Data2;
	unsigned short Data3;
	unsigned char Data4[8];
} CPL_GUID;

const CPL_GUID CLSID_CTask          = { 0x148BD520UL, 0xA2AB, 0x11CE, { 0xB1, 0x1F, 0x00, 0xAA, 0x00, 0x53, 0x05, 0x03 } };
const CPL_GUID CLSID_CTaskScheduler = { 0x148BD52AUL, 0xA2AB, 0x11CE, { 0xB1, 0x1F, 0x00, 0xAA, 0x00, 0x53, 0x05, 0x03 } };
const CPL_GUID IID_ITask            = { 0x148BD524UL, 0xA2AB, 0x11CE, { 0xB1, 0x1F, 0x00, 0xAA, 0x00, 0x53, 0x05, 0x03 } };
const CPL_GUID IID_ITaskScheduler   = { 0x148BD527UL, 0xA2AB, 0x11CE, { 0xB1, 0x1F, 0x00, 0xAA, 0x00, 0x53, 0x05, 0x03 } };

/* version */
STUB_DWORD(VerInstallFileW);

/* advapi32 SCM calls not exported by minimal advapi32.dll */
STUB_ZERO(CreateServiceW);
STUB_BOOL(DeleteService);
STUB_ZERO(LockServiceDatabase);
STUB_BOOL(UnlockServiceDatabase);
STUB_BOOL(QueryServiceConfigW);

/* advapi32 ANSI wrappers missing from advapi32.dll (W variants exist) */
LONG RegLoadKeyA(HKEY hKey, LPCSTR lpSubKey, LPCSTR lpFile)
{
	unsigned short sub[260], file[260];
	LPCWSTR wsub = NULL, wfile = NULL;
	if (lpSubKey) {
		MultiByteToWideChar(0, 0, lpSubKey, -1, sub, 260);
		wsub = sub;
	}
	if (lpFile) {
		MultiByteToWideChar(0, 0, lpFile, -1, file, 260);
		wfile = file;
	}
	return RegLoadKeyW(hKey, wsub, wfile);
}

LONG RegUnLoadKeyA(HKEY hKey, LPCSTR lpSubKey)
{
	unsigned short sub[260];
	LPCWSTR wsub = NULL;
	if (lpSubKey) {
		MultiByteToWideChar(0, 0, lpSubKey, -1, sub, 260);
		wsub = sub;
	}
	return RegUnLoadKeyW(hKey, wsub);
}
