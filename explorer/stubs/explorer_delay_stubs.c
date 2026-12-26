/* Clean fallback stubs for explorer.exe DELAYLOAD DLLs (setupapi, winsta, winmm, oleacc, userenv). */

typedef int BOOL;
typedef unsigned long DWORD;
typedef unsigned int UINT;
typedef long HRESULT;
typedef unsigned long ULONG_PTR;

#define TRUE 1
#define FALSE 0
#define ERROR_CALL_NOT_IMPLEMENTED 120UL
#define E_NOTIMPL ((HRESULT)0x80004001L)
#define MMSYSERR_NODRIVER 6U

extern void SetLastError(DWORD dwErrCode);

#define DEFINE_IMP(name) void * const __imp_##name = (void *)&name
#define STUB_HRESULT(name) HRESULT name(void) { return E_NOTIMPL; }
#define STUB_BOOL(name)    BOOL name(void) { SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE; }
#define STUB_DWORD(name)   DWORD name(void) { return ERROR_CALL_NOT_IMPLEMENTED; }
#define STUB_ZERO(name)    ULONG_PTR name(void) { return 0; }
#define STUB_MM(name)      UINT name(void) { return MMSYSERR_NODRIVER; }

BOOL DelayLoadCC(void) { return TRUE; }

/* setupapi / cfgmgr32 */
DWORD CM_Is_Dock_Station_Present(BOOL *pb) { if (pb) *pb = FALSE; return 0; }
STUB_DWORD(CM_Request_Eject_PC)

/* oleacc */
STUB_HRESULT(CreateStdAccessibleObject)
STUB_ZERO(GetRoleTextW)
STUB_ZERO(LresultFromObject)

/* userenv */
BOOL GetProfileType(DWORD *pdwFlags) { if (pdwFlags) *pdwFlags = 0; return TRUE; }
DEFINE_IMP(GetProfileType);

/* winmm */
STUB_MM(mixerClose)
STUB_MM(mixerGetControlDetailsW)
STUB_MM(mixerGetID)
STUB_MM(mixerGetLineControlsW)
STUB_MM(mixerGetLineInfoW)
STUB_MM(mixerMessage)
STUB_MM(mixerOpen)
STUB_MM(mixerSetControlDetails)
STUB_BOOL(PlaySoundW)
STUB_ZERO(waveOutGetNumDevs)
STUB_MM(waveOutMessage)

/* winsta */
STUB_BOOL(WinStationRegisterConsoleNotification)
STUB_BOOL(WinStationSetInformationW)
STUB_BOOL(WinStationUnRegisterConsoleNotification)
