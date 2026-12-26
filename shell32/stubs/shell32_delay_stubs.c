/*
 * Clean fallback stubs for shell32.dll delay-loaded optional DLLs.
 * Compiled standalone (no windows.h) so stub signatures never collide with SDK headers.
 * PowerPC calling convention is caller-cleanup so zero-arg fallback stubs are ABI-safe.
 */

typedef int BOOL;
typedef unsigned long DWORD;
typedef long HRESULT;
typedef unsigned long ULONG_PTR;

#define TRUE 1
#define FALSE 0
#define ERROR_CALL_NOT_IMPLEMENTED 120UL
#define E_NOTIMPL     ((HRESULT)0x80004001L)
#define E_NOINTERFACE ((HRESULT)0x80004002L)

extern void SetLastError(DWORD dwErrCode);

#define DEFINE_IMP(name) void * const __imp_##name = (void *)&name

/* shfusion/delaycc.c now provides DelayLoadCC and HIMAGELIST_QueryInterface */

#define STUB_HRESULT(name) HRESULT name(void) { return E_NOTIMPL; }
#define STUB_BOOL(name)    BOOL name(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE; }
#define STUB_DWORD(name)   DWORD name(void) { return ERROR_CALL_NOT_IMPLEMENTED; }
#define STUB_ZERO(name)    ULONG_PTR name(void) { return 0; }
#define STUB_VOID(name)    void name(void) {}

/* oleacc */
STUB_HRESULT(AccessibleObjectFromWindow)
STUB_HRESULT(CreateStdAccessibleObject)
STUB_ZERO(LresultFromObject)

/* msimg32 and uxtheme are now linked from real msimg32.lib and uxtheme.lib */

/* version */
STUB_ZERO(GetFileVersionInfoSizeW)
STUB_BOOL(GetFileVersionInfoW)
STUB_BOOL(VerQueryValueW)
STUB_BOOL(VerQueryValueIndexW)

/* winmm (lazy-loaded so shell32 uses real winmm.dll when present) */
extern void *LoadLibraryW(const unsigned short *lpLibFileName);
extern void *GetProcAddress(void *hModule, const char *lpProcName);

static void *Shell32WinmmProc(const char *name)
{
	static void *s_hWinmm = (void *)0;
	static int s_tried = 0;
	if (!s_tried) {
		s_hWinmm = LoadLibraryW(L"winmm.dll");
		s_tried = 1;
	}
	return s_hWinmm ? GetProcAddress(s_hWinmm, name) : (void *)0;
}

BOOL PlaySoundW(const unsigned short *pszSound, void *hmod, DWORD fdwSound)
{
	typedef BOOL (*PFN_PLAYSOUNDW)(const unsigned short *, void *, DWORD);
	PFN_PLAYSOUNDW fn = (PFN_PLAYSOUNDW)Shell32WinmmProc("PlaySoundW");
	return fn ? fn(pszSound, hmod, fdwSound) : FALSE;
}

DWORD mciSendStringW(const unsigned short *cmd, unsigned short *ret, unsigned int cch, void *hwnd)
{
	typedef DWORD (*PFN_MCISENDW)(const unsigned short *, unsigned short *, unsigned int, void *);
	PFN_MCISENDW fn = (PFN_MCISENDW)Shell32WinmmProc("mciSendStringW");
	return fn ? fn(cmd, ret, cch, hwnd) : ERROR_CALL_NOT_IMPLEMENTED;
}

/* imm32 */
STUB_ZERO(ImmGetDefaultIMEWnd)

/* powrprof */
STUB_BOOL(IsPwrHibernateAllowed)
STUB_BOOL(IsPwrShutdownAllowed)
STUB_BOOL(IsPwrSuspendAllowed)
STUB_BOOL(SetSuspendState)

/* rasapi32 */
STUB_DWORD(RasEnumConnectionsW)

/* userenv */
STUB_BOOL(CreateEnvironmentBlock)
STUB_BOOL(DestroyEnvironmentBlock)
STUB_BOOL(ExpandEnvironmentStringsForUserW)
STUB_BOOL(GetAllUsersProfileDirectoryW)
STUB_BOOL(GetDefaultUserProfileDirectoryW)
STUB_BOOL(GetProfilesDirectoryW)
STUB_BOOL(GetUserProfileDirectoryW)

/* secur32 */
STUB_BOOL(GetUserNameExW)

/* netapi32 */
STUB_DWORD(NetApiBufferFree)
STUB_DWORD(NetServerGetInfo)
STUB_DWORD(NetUserGetInfo)

/* mpr */
STUB_DWORD(WNetAddConnection3W)
STUB_DWORD(WNetCancelConnection2W)
STUB_DWORD(WNetCloseEnum)
STUB_DWORD(WNetConnectionDialog1W)
STUB_DWORD(WNetDisconnectDialog)
STUB_DWORD(WNetDisconnectDialog1W)
STUB_DWORD(WNetEnumResourceW)
STUB_DWORD(WNetFormatNetworkNameW)
STUB_DWORD(WNetGetConnection3W)
STUB_DWORD(WNetGetConnectionW)
STUB_DWORD(WNetGetLastErrorW)
STUB_DWORD(WNetGetProviderNameW)
STUB_DWORD(WNetGetProviderTypeW)
STUB_DWORD(WNetGetResourceInformationW)
STUB_DWORD(WNetGetResourceParentW)
STUB_DWORD(WNetGetUserW)
STUB_DWORD(WNetOpenEnumW)
STUB_DWORD(WNetRestoreConnection2W)
STUB_DWORD(WNetRestoreConnectionW)
STUB_DWORD(WNetUseConnectionW)
STUB_DWORD(MultinetGetConnectionPerformanceW)
STUB_DWORD(MultinetGetErrorTextW)

/* winspool & printui */
STUB_BOOL(OpenPrinterW)
STUB_BOOL(ClosePrinter)
STUB_BOOL(EnumPrintersW)
STUB_BOOL(GetDefaultPrinterW)
STUB_DWORD(GetPrinterDataW)
STUB_BOOL(GetPrinterDriverW)
STUB_BOOL(GetPrinterW)
STUB_BOOL(SetPrinterW)
STUB_BOOL(bFolderEnumPrinters)
STUB_BOOL(bFolderGetPrinter)
STUB_BOOL(bFolderRefresh)
STUB_BOOL(bPrinterSetup)
STUB_BOOL(RegisterPrintNotify)
STUB_BOOL(UnregisterPrintNotify)
STUB_VOID(vDocumentDefaults)
STUB_VOID(vPrinterPropPages)
STUB_VOID(vQueueCreate)
STUB_VOID(vServerPropPages)

/* setupapi & devmgr */
STUB_DWORD(CM_Get_Device_Interface_List_ExW)
STUB_DWORD(CM_Get_Device_Interface_List_Size_ExW)
STUB_BOOL(SetupDiDestroyDeviceInfoList)
STUB_BOOL(SetupDiEnumDeviceInterfaces)
STUB_ZERO(SetupDiGetClassDevsW)
STUB_BOOL(SetupDiGetDeviceInterfaceDetailW)
STUB_BOOL(SetupDiGetDeviceRegistryPropertyW)
STUB_ZERO(DeviceCreateHardwarePageEx)

/* cscdll */
STUB_BOOL(CSCIsCSCEnabled)
STUB_BOOL(CSCQueryFileStatusW)

/* linkinfo */
STUB_BOOL(CreateLinkInfoW)
STUB_VOID(DestroyLinkInfo)
STUB_BOOL(GetLinkInfoData)
STUB_BOOL(IsValidLinkInfo)
STUB_BOOL(ResolveLinkInfoW)

/* msi */
STUB_DWORD(CommandLineFromMsiDescriptor)
STUB_DWORD(MsiDecomposeDescriptorW)
STUB_DWORD(MsiGetComponentPathW)
STUB_DWORD(MsiGetProductInfoW)
STUB_DWORD(MsiQueryFeatureStateFromDescriptorW)
STUB_DWORD(MsiQueryFeatureStateW)

/* credui, msgina, efsadu, htmlhelp, query */
STUB_BOOL(CredUIInitControls)
STUB_DWORD(CredUIParseUserNameW)
STUB_HRESULT(ShellDimScreen)
STUB_DWORD(ShellSwitchUser)
STUB_DWORD(ShellTurnOffDialog)
STUB_VOID(EfsDetail)
STUB_ZERO(HtmlHelpW)
STUB_HRESULT(CIMakeICommand)
STUB_HRESULT(CIState)
STUB_HRESULT(CITextToFullTreeEx)
STUB_HRESULT(LoadIFilter)
STUB_HRESULT(LocateCatalogsW)

/* urlmon, wininet, cdfview (shdocvw and browseui are now linked from real libs) */
STUB_HRESULT(CoInternetParseUrl)
STUB_HRESULT(CreateURLMoniker)
STUB_HRESULT(HlinkNavigateString)
STUB_HRESULT(RegisterBindStatusCallback)
STUB_HRESULT(RevokeBindStatusCallback)
STUB_BOOL(CommitUrlCacheEntryW)
STUB_BOOL(CreateUrlCacheEntryW)
STUB_BOOL(InternetCrackUrlW)
DEFINE_IMP(InternetCrackUrlW);
STUB_BOOL(InternetCreateUrlW)
DEFINE_IMP(InternetCreateUrlW);
STUB_HRESULT(SubscribeToCDF)
STUB_BOOL(ParseDesktopComponent)
STUB_HRESULT(ShowErrorMessageHR)
STUB_HRESULT(ShowErrorMessageSC)

/* duser & icap */
STUB_BOOL(SetGadgetFillI)
DEFINE_IMP(SetGadgetFillI);
STUB_BOOL(SetGadgetStyle)
DEFINE_IMP(SetGadgetStyle);
STUB_HRESULT(BuildDropTarget)
DEFINE_IMP(BuildDropTarget);
STUB_VOID(StartCAP)
STUB_VOID(StopCAP)
