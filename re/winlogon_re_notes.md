# Windows XP winlogon.exe Reverse Engineering Notes

Clean-room specification for reimplementing `winlogon.exe` for Windows XP PowerPC under `/home/lucy/Code/compiler-stuff/nt5-kernel-build/`.

## 1. Provenance and Scope

- Binary analyzed: `I386/WINLOGON.EX_` extracted from `en_windows_xp_professional_with_service_pack_3_x86_cd_vl_x14-73974.iso` (`winlogon.exe`, 507,904 bytes, PE32 GUI 4.00, 1,435 functions, analyzed in IDA Pro 9.3 with public PDB symbols resolved).
- Cross-checked against `nt5src/Source/XPSP1/NT/`:
  - `ds/security/gina/sunlogon/sunlogon.c` (Microsoft's 202-line Sundown minimal bring-up logon shell)
  - `ds/security/gina/msgina/` (`msgina.c`, `shell.c`, `msgina.def`)
  - `ds/security/gina/testgina/` (`testgina.h`, `wlx.c`)
  - `public/sdk/inc/winwlx.h` (full GINA v1.4 contract)
  - `public/internal/windows/inc/winuserp.h` (private User32/Win32k logon prototypes and constants)
  - `base/subsys/sm/server/` (`smss.c`, `sminit.c`)
  - `windows/core/ntuser/` (`kernel/logon.c`, `kernel/winsta.c`, `kernel/desktop.c`, `kernel/hotkeys.c`, `kernel/exitwin.c`, `kernel/init.c`, `kernel/ntstubs.c`, `client/csrstubs.c`, `client/client.c`, `server/server.c`, `server/exitwin.c`)
  - `base/screg/sc/server/svcctrl.cxx` (`RegisterServicesProcess` caller check)
- Out of scope and omitted from reimplementation: XP retail WPA/activation and Starter/PowerLine SKU logic (`ediskeer.dll`, `NtLockProductActivationKeys`, obfuscated jump trampolines in `MainLoop`/`LogonAttempt`).

## 2. What nt5src Already Provides

`nt5src/Source/XPSP1/NT/ds/security/gina/` does **not** include `winlogon/` itself, but it already contains almost the entire external contract:

- `sunlogon/sunlogon.c`: Minimal bring-up `winlogon.exe` that calls `RegisterLogonProcess`, creates `WinSta0` and `Default`, calls `SwitchDesktop`, `SetThreadDesktop`, `SetWindowStationUser`, `UpdatePerUserSystemParameters`, and loops launching `cmd.exe` on `Winsta0\Default`.
- `public/sdk/inc/winwlx.h`: Complete `WLX_VERSION_1_4` (`0x00010004`) ABI, all 21 GINA export prototypes, `WLX_DISPATCH_VERSION_1_4` (27 callbacks, 108 bytes on 32-bit), `WLX_WM_SAS` (`WM_USER + 601` = `0x0659`), `WLX_SAS_TYPE_*`, `WLX_SAS_ACTION_*`, `WLX_DLG_*`, `WLX_PROFILE_V1_0`/`V2_0`, `WLX_MPR_NOTIFY_INFO`, `WLX_OPTION_*`.
- `public/internal/windows/inc/winuserp.h`: Exact XP prototypes for `RegisterLogonProcess`, `LockWindowStation`, `UnlockWindowStation`, `SetWindowStationUser`, `SetLogonNotifyWindow`, `UpdatePerUserSystemParameters`, `UPUSP_*`, `WM_LOGONNOTIFY` (`0x004C`), `LOGON_*` notification codes, and `MOD_SAS` (`0x8000`).
- `msgina/`: Full XP SP1 `msgina.dll` source and `msgina.def` (21 named `Wlx*` exports plus 28 `Shell*` ordinal exports `@1..@28` used by XP Welcome Screen / Fast User Switching).
- `testgina/`: Reference GINA test host (`WinstaState` enum and `Wlx*` dispatch harness).
- `userinit/`, `userenv/`, `inc/ginacomn.h`: Post-logon shell launcher (`userinit.exe`) and profile/environment APIs.

## 3. Imports and Private APIs (Verified from XP SP3 IAT and nt5src)

### 3.1 DLL Import Split

XP SP3 `winlogon.exe` has 677 total imports across 20 static DLLs and 6 delay-loaded DLLs:

- Static imports: `ntdll.dll`, `KERNEL32.dll`, `USER32.dll`, `GDI32.dll`, `ADVAPI32.dll`, `msvcrt.dll`, `USERENV.dll`, `Secur32.dll`, `RPCRT4.dll`, `WINSTA.dll`, `AUTHZ.dll`, `CRYPT32.dll`, `WINTRUST.dll`, `SETUPAPI.dll`, `PROFMAP.dll`, `PSAPI.DLL`, `REGAPI.dll`, `NDdeApi.dll`, `VERSION.dll`, `WS2_32.dll`.
- Delay-loaded imports: `MSGINA.dll` (ordinals `@1..@28` `Shell*` Welcome/FUS helpers only; `Wlx*` exports are resolved via `LoadLibraryW` + `GetProcAddress`), `NETAPI32.dll`, `WINMM.dll`, `ole32.dll`, `RASAPI32.dll`, `MPR.dll`.

A minimal bring-up `winlogon.exe` only needs `ntdll.dll`, `kernel32.dll`, `user32.dll`, and `advapi32.dll`.

### 3.2 Exact Private API Signatures and NT4-to-XP Differences

Watch out for two breaking parameter-count changes between NT 4.0 and Windows XP:

1. `SetLogonNotifyWindow` takes **1 parameter** on XP (NT 4.0 took 2: `(hwinsta, hwnd)`).
2. `UpdatePerUserSystemParameters` takes **2 parameters** on XP (NT 4.0 took 1: `(bUserLoggedOn)`).

Verified signatures and XP SP3 call sites:

```c
/* user32.dll (PRIVATE exports in user32.def) */

BOOL WINAPI RegisterLogonProcess(
    DWORD dwProcessId,
    BOOL  fSecure);
/* @8. Called once in InitializeGlobals (0x1030962) with (GetCurrentProcessId(), TRUE).
 * Calls NtUserCallTwoParam(pid, fSecure, SFI__REGISTERLOGONPROCESS) -> sets win32k!gpidLogon,
 * then calls CSRSS UserpRegisterLogonProcess -> sets winsrv!gIdLogon.
 * Requires SE_TCB_PRIVILEGE. Fails if called a second time in the same session. */

BOOL WINAPI SetLogonNotifyWindow(
    HWND hWndNotify);
/* @4 (1 arg on XP!). Called once in SASInit (0x10261BD) with pTerm->hwndSAS.
 * Calls NtUserSetLogonNotifyWindow -> locks win32k!gspwndLogonNotify.
 * Requires GetCurrentProcessId() == gpidLogon. */

BOOL WINAPI SetWindowStationUser(
    HWINSTA hWindowStation,
    PLUID   pLuidUser,
    PSID    pSidUser,   /* optional (NULL when no user is logged on) */
    DWORD   cbSidUser); /* 0 when pSidUser == NULL */
/* @16. Called in SecurityChangeUser (0x1027F67, {0,0}/NULL/0), LogonAttempt (0x1035B16,
 * user AuthId LUID + LogonSid), and Logoff (0x101FF60, {0,0}/NULL/0).
 * Requires GetCurrentProcessId() == gpidLogon. */

BOOL WINAPI UpdatePerUserSystemParameters(
    HANDLE hToken,   /* ignored by NtUserUpdatePerUserSystemParameters; thread impersonation is used */
    DWORD  dwFlags); /* UPUSP_USERLOGGEDON=1, UPUSP_POLICYCHANGE=2, UPUSP_REMOTESETTINGS=4 */
/* @8 (2 args on XP!). Called in InitSystemParametersInfo (0x101E4F1) while impersonating user
 * with OpenProfileUserMapping() active. Requires GetCurrentProcessId() == gpidLogon. */

UINT WINAPI LockWindowStation(HWINSTA hWindowStation);
BOOL WINAPI UnlockWindowStation(HWINSTA hWindowStation);
/* @4. Sets/clears WSF_SWITCHLOCK (and WSF_OPENLOCK on shutdown). Requires gpidLogon.
 * LockWindowStation returns WSS_IDLE / WSS_BUSY / WSS_ERROR. */

VOID WINAPI LoadLocalFonts(VOID);
/* @0. Called on a worker thread in FontLoaderThread (0x1028...). Calls
 * NtUserCallOneParam(FALSE, SFI_XXXLW_LOADFONTS) -> win32k!xxxLW_LoadFonts(FALSE)
 * to load permanent system fonts into GDI. */

/* ntdll.dll */
NTSTATUS NTAPI RtlSetProcessIsCritical(
    BOOLEAN  NewValue,
    PBOOLEAN OldValue,
    BOOLEAN  CheckFlag);
NTSTATUS NTAPI RtlSetThreadIsCritical(
    BOOLEAN  NewValue,
    PBOOLEAN OldValue,
    BOOLEAN  CheckFlag);
/* Called in WinMain with (TRUE, NULL, TRUE) when SessionId == 0. */

NTSTATUS NTAPI RtlAdjustPrivilege(
    ULONG    Privilege,
    BOOLEAN  Enable,
    BOOLEAN  CurrentThread,
    PBOOLEAN Enabled);
/* SE_ASSIGNPRIMARYTOKEN_PRIVILEGE = 3 (SetProcessToken), SE_SHUTDOWN_PRIVILEGE = 19 (0x13). */

NTSTATUS NTAPI NtShutdownSystem(SHUTDOWN_ACTION Action);
/* ShutdownNoReboot = 0, ShutdownReboot = 1, ShutdownPowerOff = 2. */

/* kernel32.dll (used during per-user INI/registry sync) */
BOOL WINAPI OpenProfileUserMapping(VOID);
BOOL WINAPI CloseProfileUserMapping(VOID);
```

### 3.3 Important Negative Findings (Not Called by winlogon.exe)

- `RegisterServicesProcess` is **not** imported or called by `winlogon.exe`. `services.exe` calls `RegisterServicesProcess(GetCurrentProcessId())` itself (`base/screg/sc/server/svcctrl.cxx:628`).
- `NtCreateToken` is **not** imported or called by `winlogon.exe`. Real logon tokens are produced by `LsaLogonUser` inside `msgina.dll` (talking to `lsass.exe`). For minimal bring-up without `lsass.exe`/`msgina.dll`, `winlogon.exe` reuses its own `SYSTEM` token via `NtOpenProcessToken(NtCurrentProcess(), MAXIMUM_ALLOWED, &hToken)` (as in `sunlogon.c`).

## 4. Exact XP SP3 WinMain Startup Sequence

Verified directly from `_WinMain@16` (`0x1031673`) and its callees:

1. **Debugger check**: `NtQuerySystemInformation(SystemKernelDebuggerInformation, ...)` and `PEB->BeingDebugged`. If attached, installs `WinlogonUnhandledExceptionFilter`.
2. **`SetProcessPriority()`** (`0x1029...`):
   - `SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS /* 0x80 */)`
   - `SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST /* 2 */)`
   - On failure: `TerminateProcess(GetCurrentProcess(), 0x400)`.
3. **Early registry/network touch**: Opens/closes `HKCR\CLSID`, calls `UpdateTcpIpParameters()`.
4. **`InitializeGlobals(hInstance)`** (`0x1030876`):
   - Reads `SharedUserData->SuiteMask` (`0x7FFE02D0` bit 4) for `g_IsTerminalServer`; queries `ProcessSessionInformation` -> `g_SessionId` (`g_Console = (g_SessionId == 0)`).
   - **Calls `RegisterLogonProcess(GetCurrentProcessId(), TRUE)`** (`0x1030962`). Must succeed or Winlogon exits `0x400`.
   - Builds `g_WinlogonSid` = `S-1-5-18` (`SECURITY_LOCAL_SYSTEM_RID`).
   - Calls `CheckSetupType()` (`0x102838A`): reads `HKLM\SYSTEM\Setup\SetupType` (0 = normal, 1 = initial GUI setup, 2 = post-setup, 4 = upgrade). Sets `g_fExecuteSetup = (type == 1 || type == 4)`.
   - Sets `COMPUTERNAME`, `USERPROFILE` (from `GetUserProfileDirectoryW` on SYSTEM token), and `ALLUSERSPROFILE` in environment.
   - Queries `ProcessLUIDDeviceMapsEnabled`, creates TS AutoReconnect named pipe (Session 0), initializes INI profile-mapping critical section.
5. **Mark critical (Session 0 only)**:
   - `RtlSetProcessIsCritical(TRUE, NULL, TRUE)`
   - `RtlSetThreadIsCritical(TRUE, NULL, TRUE)`
6. **Temporary pagefile** (if `!g_fExecuteSetup`): `CreateTemporaryPageFile()`.
7. **`InitializeSecurity()`** (`0x1027...`):
   - `InitializeSecurityGlobals()`: builds well-known SIDs `gLocalSid` (`S-1-2-0`), `gAdminSid` (`S-1-5-32-544`), `gRestrictedSid` (`S-1-5-12`), `gWorldSid` (`S-1-1-0`), `gSystemSid` (`S-1-5-18`), `gCreatorSid` (`S-1-3-0`).
   - `RmvInitializeRemovableMediaSrvcs()`.
   - Does **not** start `services.exe` or `lsass.exe` yet.
8. **`CreatePrimaryTerminal()`** (`0x103100F`):
   - Allocates `TERMINAL` (magic `*pTerm = 0x7465726D` `'term'`, ~5.3 KB) and `WINDOWSTATION` struct (`pTerm->pWinStaWinlogon` at `+0x08`).
   - `hwinsta = CreateWindowStationW(L"WinSta0", 0, MAXIMUM_ALLOWED /* 0x2000000 */, NULL)` (`0x1031139`).
   - `SetProcessWindowStation(hwinsta)`.
   - `InitializeWinstaSecurity(pWS)` (`0x10276DC`): sets `WinSta0` DACL with ACEs for `g_WinlogonSid` (`0x000F037F` / `GENERIC_ALL` inherit), `gAdminSid`, and `gRestrictedSid`.
   - `hdeskWinlogon = CreateDesktopW(L"Winlogon", NULL, NULL, 0, MAXIMUM_ALLOWED, NULL)` (`0x1031166`, stored at `pWS + 0x14`).
   - `hdeskApplication = CreateDesktopW(L"Default", NULL, NULL, 0, MAXIMUM_ALLOWED, NULL)` (`0x1031183`, stored at `pWS + 0x10`).
   - `SetWinlogonDesktopSecurity(hdeskWinlogon, g_WinlogonSid)`: DACL grants `g_WinlogonSid` `0x000F01FF` (`DESKTOP_ALL`) and `gAdminSid` `0x000F0040` (`STANDARD_RIGHTS_ALL | DESKTOP_WRITEOBJECTS`, inherit-only).
   - `SetUserDesktopSecurity(hdeskApplication, NULL, g_WinlogonSid)`: DACL grants `g_WinlogonSid`, `gAdminSid`, `gRestrictedSid` (and later user/logon SID).
   - `SetActiveDesktop(pTerm, Desktop_Winlogon /* 0 */)` -> calls `SwitchDesktop(hdeskWinlogon)`.
   - Note: `Screen-saver` desktop is **not** created here; `RunScreenSaver` (`0x1026B14`) creates `L"Screen-saver"` on demand and closes it afterward.
9. **SafeBoot check & initial desktop/user state**:
   - Checks `HKLM\System\CurrentControlSet\Control\SafeBoot\Option\OptionValue == 1` (`pTerm->SafeMode` at `+0x30`).
   - `SetThreadDesktop(hdeskWinlogon)`.
   - `SecurityChangeUser(pTerm, NULL, NULL, g_WinlogonSid, FALSE)` (`0x1027...`): resets `Default` desktop DACL, calls `SetWindowStationUser(hwinsta, &luidZero, NULL, 0)`.
10. **Subsystem/RPC/Profile prep**:
    - `InitializeWinsock()`, `CreateNetworkProviderEvent()`, `WlpInitializeNotifyList()`, `InitializeJobControl()`, `LogoffLockInit()`.
    - `SetThreadDesktop(hdeskWinlogon)`.
    - `SbBootPrompt()` (SYSKEY), `ScInit()` (smart card), `InitializeUserProfile()` (`userenv.dll` ordinal 117), `SclogonInit()`, `BaseInitAppcompatCacheSupport()`.
11. **`ExecSystemProcesses()`** (`0x1029C44`, Session 0 only):
    - Initializes RPC server (`InitShutdown` endpoint).
    - Reads `HKLM\...\Winlogon\DontWatchSysProcs`.
    - Builds basic system environment (`CreateUserEnvironment` -> `RtlCreateEnvironment(TRUE)` + `SetupBasicEnvironment` for `COMPUTERNAME`, `ProgramFiles`, `CommonProgramFiles`).
    - Starts **`services.exe`** (from `WINLOGON\ServiceControllerStart`, default `%SystemRoot%\system32\services.exe`) via `StartSystemProcess(..., lpDesktop = L"", dwCreationFlags = CREATE_UNICODE_ENVIRONMENT /* 0x400 */, dwStartupFlags = STARTF_FORCEOFFFEEDBACK /* 0x80 */)` and registers `RtlRegisterWait` -> `SystemProcessDeath` (on exit, initiates 60 s reboot unless `DontWatchSysProcs` or `g_fExecuteSetup`).
    - If `g_fExecuteSetup && g_uSetupType != 4`, creates `\INSTALLATION_SECURITY_HOLD` event (`CreateLsaStallEvent`) so LSA holds security init until setup finishes.
    - Optionally starts `savedump.exe` if crash dump pending.
    - Starts **`lsass.exe`** (from `WINLOGON\LsaStart`, default `%SystemRoot%\system32\lsass.exe`) with the same `StartSystemProcess` flags and death watcher.
    - Starts any extra comma-separated processes in `WINLOGON\System` (skipping `lsass.exe`).
12. **Error mode and NetDDE thread**:
    - `SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX /* 0x8001 */)`.
    - `StartAppDesktopThread(pTerm)` (optional NetDDE agent thread on `Default` desktop).
13. **`SASInit(pTerm)`** (`0x1026133`):
    - Registers window class `L"SAS window class"` (`style = CS_SAVEBITS /* 0x800 */`, `lpfnWndProc = SASWndProc`).
    - Creates hidden window: `CreateWindowExW(0, L"SAS window class", L"SAS window", WS_OVERLAPPEDWINDOW /* 0xCF0000 */, 0, 0, 0, 0, NULL, NULL, g_hInstance, NULL)` on `Winlogon` desktop.
    - Inside `WM_CREATE` -> `SASCreate(hWnd)` (`0x102337B`):
      - `RegisterHotKey(hWnd, 0, MOD_SAS | MOD_CONTROL | MOD_ALT /* 0x8003 */, VK_DELETE /* 0x2E */)` (skipped only if `AutoAdminLogon == 2`)
      - `RegisterHotKey(hWnd, 4, MOD_CONTROL | MOD_SHIFT /* 0x06 */, VK_ESCAPE /* 0x1B */)` (Task Manager)
      - `RegisterHotKey(hWnd, 5, MOD_WIN /* 0x08 */, 'L' /* 0x4C */)` (Lock Workstation)
      - `RegisterHotKey(hWnd, 6, MOD_WIN /* 0x08 */, 'U' /* 0x55 */)` (Utility Manager)
    - `SetWindowLongW(hwndSAS, GWL_USERDATA /* -21 */, (LONG)pTerm)`.
    - **Calls `SetLogonNotifyWindow(hwndSAS)`** (`0x10261BD`).
14. **`MiscInitialization(pTerm)`** (`0x1028...`):
    - If `g_fExecuteSetup` (`SetupType == 1` or `4`): calls `ExecuteSetup(pTerm)` (`0x1028B80`), which reads `HKLM\SYSTEM\Setup\Cmdline`, marks `WinSta0` and `Default` inheritable (`UOI_FLAGS`), switches to `Default` desktop, launches setup command on `winsta0\Default`, pumps messages until it exits, then reboots (`PostSetupShutdown`).
    - Spawns `FontLoaderThread` (`StartLoadingFonts()`) which calls `LoadLocalFonts()`.
15. **SFC watcher thread** (Session 0, optional): `InitializeSfc`.
16. **Side-by-Side + `LoadGinaDll(pTerm, szGinaDll, &fBadGina)`** (`0x101E78F`):
    - Reads `WINLOGON\GinaDll` (default `msgina.dll`; forced to `%SystemRoot%\system32\msgina.dll` in Safe Mode).
    - If loading `msgina.dll` or in Safe Mode, deletes `HKLM\...\Winlogon\Key`; for custom GINAs writes `&WlxDispatchTable` there.
    - `LoadLibraryW` + `GetProcAddress` for 12 required v1.0 exports (`WlxNegotiate`, `WlxInitialize`, `WlxDisplaySASNotice`, `WlxLoggedOutSAS`, `WlxActivateUserShell`, `WlxLoggedOnSAS`, `WlxDisplayLockedNotice`, `WlxWkstaLockedSAS`, `WlxIsLockOk`, `WlxIsLogoffOk`, `WlxLogoff`, `WlxShutdown`) and 9 optional v1.1-v1.4 exports (`WlxStartApplication`, `WlxScreenSaverNotify`, `WlxNetworkProviderLoad`, `WlxDisplayStatusMessage`, `WlxGetStatusMessage`, `WlxRemoveStatusMessage`, `WlxGetConsoleSwitchCredentials`, `WlxReconnectNotify`, `WlxDisconnectNotify` - filled with dummy stubs if missing).
    - Calls `pWlxNegotiate(WLX_CURRENT_VERSION /* 0x10004 */, &dwDllVersion)`; requires `TRUE` and `dwDllVersion <= 0x10004`.
17. **GPO / Terminal Server / `MainLoop(pTerm)`** (`0x1038034`):
    - Calls `InitializeGinaDll(pTerm)` (`0x1032702`): invokes `pWlxInitialize(L"WinSta0", (HANDLE)pTerm, NULL, &WlxDispatchTable, &pTerm->Gina.pGinaContext)`.
      - **Critical `msgina.dll` detail** (`msgina.c:423`): during `WlxInitialize`, XP `msgina.dll` probes `pWlxFuncs->WlxGetOption(hWlx, WLX_OPTION_DISPATCH_TABLE_SIZE /* 0x10003 */, &size)` and checks `size == sizeof(WLX_DISPATCH_VERSION_1_4)` (`108` bytes on 32-bit). Returning `108` cleanly avoids `GetFixedUpTable()`.
      - `msgina.dll` also calls `pWlxFuncs->WlxUseCtrlAltDel(hWlx)` (`WlxSetOption(hWlx, WLX_OPTION_USE_CTRL_ALT_DEL, 1, NULL)`).
    - On Session 0 console, calls `WaitForServices(pTerm)` (`0x103CE23`), polling SCM (`OpenSCManagerW` / `QueryServiceStatus`) for `SamSs` (15 s timeout) and `RpcSs` (120 s timeout) if their start type is `SERVICE_AUTO_START` (2).
    - Enters the logged-out -> logged-on -> logoff state machine:
      1. **Logged-out state**: `EnableSasMessages(hwndSAS, pTerm)`, calls `pWlxDisplaySASNotice(pGinaContext)` (blocks in a modal dialog on `Winlogon` desktop until `WLX_WM_SAS` arrives).
      2. **Authentication (`LogonAttempt`, `0x10348F0`)**:
         - Allocates a fresh Logon SID `S-1-5-5-X-Y` via `CreateLogonSid` (`NtAllocateLocallyUniqueId`).
         - Calls `pWlxLoggedOutSAS(pGinaContext, SasType, &AuthId, pLogonSid, &dwOptions, &hToken, &MprInfo, &pProfile)`.
         - When it returns `WLX_SAS_ACTION_LOGON` (`1`):
           - `SecurityChangeUser(pTerm, hToken, &Quotas, pLogonSid, TRUE)` -> adds LogonSid + user SID to `WinSta0` DACL, grants LogonSid full access on `Default` desktop, adds user to `\BaseNamedObjects` (`AddUserToBNO`), saves token/SID.
           - `SetupUserEnvironment(pTerm)` -> creates environment block, loads profile (`LoadUserProfileW` unless `WLX_LOGON_OPT_NO_PROFILE`), sets `USERPROFILE`, calls `InitSystemParametersInfo(pTerm, TRUE)` -> impersonates user, calls `OpenProfileUserMapping()`, `UpdatePerUserSystemParameters(hToken, UPUSP_USERLOGGEDON)`, `CloseProfileUserMapping()`.
           - Impersonates user, calls `OpenIniFileUserMapping(pTerm)`, **`SetWindowStationUser(hwinsta, &AuthId, pLogonSid, RtlLengthSid(pLogonSid))`**, stops impersonating, `UnlockWindowStation` + `LockWindowStation`.
      3. **Shell startup**:
         - Copies user environment, switches desktop (`SetActiveDesktop(pTerm, Desktop_Application /* 2 */)` -> `SwitchDesktop(hdeskApplication)` + `UnlockWindowStation(hwinsta)`), calls `pWlxActivateUserShell(pGinaContext, L"WinSta0\\Default", pszMprScripts, pEnvCopy)`.
         - Inside `msgina.dll`, `WlxActivateUserShell` reads `WINLOGON\Userinit` (default `%SystemRoot%\system32\userinit.exe`) and runs it via `CreateProcessAsUserW(..., CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT, ...)` -> `ResumeThread`. (`userinit.exe` then launches `WINLOGON\Shell`, default `explorer.exe`.)
      4. **Logged-on wait (`BlockWaitForUserAction`, `0x1037338`)**:
         - Runs hidden modal dialog (`LoggedonDlgProc`) wrapped by `WlxDialogBoxParam` / `RootDlgProc` so Winlogon pumps messages on `hwndSAS` and routes `WLX_WM_SAS` (`0x0659`) to `LoggedonDlgProc`:
           - `WLX_SAS_TYPE_CTRL_ALT_DEL` (`1`): calls `HandleLoggedOn` -> switches to `Winlogon` desktop (`LockWindowStation` + `SwitchDesktop(hdeskWinlogon)`), calls `pWlxLoggedOnSAS(pGinaContext, SasType, NULL)`.
             - `WLX_SAS_ACTION_NONE` (`2`): switches back to `Default` desktop (`UnlockWindowStation`).
             - `WLX_SAS_ACTION_LOCK_WKSTA` (`3`): calls `DoLockWksta` (`WlxDisplayLockedNotice` -> `WlxWkstaLockedSAS` loop until `WLX_SAS_ACTION_UNLOCK_WKSTA` = `8` or forced logoff).
             - `WLX_SAS_ACTION_TASKLIST` (`7`): launches `taskmgr.exe` on `WinSta0\Default` and returns to `Default`.
             - `WLX_SAS_ACTION_LOGOFF` (`4`) / `SHUTDOWN*` (`5`, `10`, `11`): triggers `InitiateLogoff` -> `ExitWindowsEx` -> returns from `BlockWaitForUserAction`.
           - `WLX_SAS_TYPE_USER_LOGOFF` (`4`) (posted by `WM_LOGONNOTIFY`/`LOGON_LOGOFF` from `win32k` when an app calls `ExitWindowsEx`): ends `LoggedonDlgProc` with logoff/shutdown action.
      5. **Logoff (`Logoff`, `0x101FD...`)**:
         - Switches back to `Winlogon` desktop, resets `ShellReadyEvent`, calls `SetWindowStationUser(hwinsta, &luidZero, NULL, 0)`, unloads profile (`UnloadUserProfile`), calls `SecurityChangeUser(pTerm, NULL, NULL, g_WinlogonSid, FALSE)`, calls `pWlxLogoff(pGinaContext)`.
         - If action was `WLX_SAS_ACTION_SHUTDOWN` (`5`), `SHUTDOWN_POWER_OFF` (`10`), or `SHUTDOWN_REBOOT` (`11`), calls `ShutdownMachine(pTerm, Action)`.
         - Otherwise loops back to step 1 (`WlxDisplaySASNotice`).
      6. **Shutdown (`ShutdownMachine`, `0x101F811`)**:
         - Calls `pWlxShutdown(pGinaContext, Action)`.
         - Calls `InitiateLogoff(pTerm, EWX_LOGOFF | EWX_FORCE | EWX_SHUTDOWN/REBOOT/POWEROFF)` -> `ExitWindowsEx` (terminates user/service processes via `winsrv.dll`).
         - Waits for tracked system processes (`WaitForSystemProcesses`).
         - Enables `SE_SHUTDOWN_PRIVILEGE` (`0x13`) via `RtlAdjustPrivilege(19, TRUE, FALSE, &wasEnabled)`.
         - Calls `NtShutdownSystem(ShutdownPowerOff | ShutdownReboot | ShutdownNoReboot)`.
         - Never returns normally; stays alive (`SleepEx(INFINITE, FALSE)`) so `smss.exe` does not raise `STATUS_SYSTEM_PROCESS_TERMINATED`.

## 5. Required vs Optional Components: Minimal Bring-Up vs Full GINA

| Component | Stage A (Minimal Graphical Desktop) | Stage B (Full `msgina.dll` Logon) |
|---|---|---|
| `RegisterLogonProcess(pid, TRUE)` | **Required** (first before `CreateWindowStationW`) | **Required** |
| `WinSta0` + `Winlogon` + `Default` | **Required** (create `Winlogon` first so `grpdeskLogon` is valid, then `Default`) | **Required** |
| `SetProcessWindowStation` / `SetThreadDesktop` / `SwitchDesktop` | **Required** | **Required** |
| `SetWindowStationUser` | **Required** (`luidZero`, `NULL`, `0`) | **Required** (user LUID + LogonSid) |
| `UpdatePerUserSystemParameters` | **Recommended** (`hToken`, `UPUSP_USERLOGGEDON`) so metrics/colors/cursors load | **Required** |
| `LoadLocalFonts()` | **Recommended** (otherwise only tiny boot stock fonts exist) | **Required** |
| `SAS window` + `SetLogonNotifyWindow` | **Recommended** (handles `ExitWindowsEx` `WM_LOGONNOTIFY` and `Ctrl+Alt+Del`) | **Required** |
| `RtlSetProcessIsCritical` | **Optional** (skip during early bring-up so a crash does not mask debugging; `smss.exe` already monitors exit) | **Recommended** (Session 0) |
| `services.exe` | **Optional** (not needed to display `Default` desktop and run `cmd.exe` / GUI apps) | **Required** (`SamSs`/`RpcSs` SCM startup) |
| `lsass.exe` | **Optional** (only needed for `LsaLogonUser` / SAM auth) | **Required** (`msgina.dll` authenticates via LSA) |
| `msgina.dll` (`Wlx*` + 27-entry dispatch table) | **Not needed** (auto-logon as SYSTEM directly to `WinSta0\Default`) | **Required** |
| `MSGINA` ordinal `Shell*` calls (`@1..@28`) | Not needed | **Not needed** for Classic Logon UI (`LogonType == 0`); only used by XP Welcome Screen / FUS |
| `userenv.dll` / GPO / `sfc` / `termsrv` / NetDDE / SmartCard / RAS | Not needed | Optional (`LoadUserProfileW` optional if `WLX_LOGON_OPT_NO_PROFILE` or simple local profile) |

### Stage A Minimal Bring-Up Path (Auto-Logon to `Default` Desktop)

Follows `sunlogon.c` plus the XP `win32k` invariants discovered above:

1. `SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS)` and `SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST)`.
2. `RegisterLogonProcess(GetCurrentProcessId(), TRUE)`.
3. `hwinsta = CreateWindowStationW(L"WinSta0", 0, MAXIMUM_ALLOWED, NULL)` -> `SetProcessWindowStation(hwinsta)`.
4. `hdeskWinlogon = CreateDesktopW(L"Winlogon", NULL, NULL, 0, MAXIMUM_ALLOWED, NULL)` (must be first desktop so `win32k` sets `grpdeskLogon`).
5. `hdeskDefault = CreateDesktopW(L"Default", NULL, NULL, 0, MAXIMUM_ALLOWED, NULL)`.
6. Create hidden `"SAS window class"` window on `hdeskWinlogon`, call `SetLogonNotifyWindow(hwndSAS)`, register `Ctrl+Alt+Del` (`MOD_SAS | MOD_CONTROL | MOD_ALT`, `VK_DELETE`) and `Ctrl+Shift+Esc`.
7. Call `LoadLocalFonts()` (inline or on a worker thread).
8. `SwitchDesktop(hdeskDefault)` and `SetThreadDesktop(hdeskDefault)`.
9. `LUID luidNone = {0, 0}; SetWindowStationUser(hwinsta, &luidNone, NULL, 0);`
10. Open SYSTEM token via `NtOpenProcessToken(NtCurrentProcess(), MAXIMUM_ALLOWED, &hToken)` and call `UpdatePerUserSystemParameters(hToken, UPUSP_USERLOGGEDON)`.
11. Set `COMPUTERNAME` (and basic env vars), then launch shell (`cmd.exe` or registry `Shell`) with `si.lpDesktop = L"WinSta0\\Default"`.
12. Pump messages with `MsgWaitForMultipleObjects` on `pi.hProcess` (so `hwndSAS` receives `WM_LOGONNOTIFY` shutdown/logoff and hotkeys!). If the shell exits and shutdown is not in progress, restart it; if `WM_LOGONNOTIFY` (`LOGON_LOGOFF` with `EWX_SHUTDOWN`/`EWX_REBOOT`/`EWX_POWEROFF`) arrives, call `ExitWindowsEx` + `RtlAdjustPrivilege(19, TRUE, FALSE, ...)` + `NtShutdownSystem(...)` and `SleepEx(INFINITE, FALSE)`.

## 6. Subsystem Contracts

### 6.1 What `smss.exe` Expects from `winlogon.exe`

Verified from `base/subsys/sm/server/smss.c` and `sminit.c`:

- **Launch**: `smss.exe` reads the initial command from `HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\SubSystems` (or falls back to `L"winlogon.exe"` in `sminit.c:1410`), executes it in Session 0 via `SmpExecuteInitialCommand` (`SmpExecuteImage` + `SmExecPgm`), detaches itself from Session 0 space, and keeps a `PROCESS_ALL_ACCESS` handle to `winlogon.exe` (`ProcessHandles[1]`) alongside `csrss.exe` (`ProcessHandles[0]`).
- **Lifetime**: `smss.exe` permanently waits in `NtWaitForMultipleObjects(2, ProcessHandles, WaitAny, FALSE, NULL)`.
- **Exit behavior**: `winlogon.exe` must **never** exit. Any exit of `winlogon.exe` (including exit code 0) causes `smss.exe` to call `SmpTerminate` -> `NtRaiseHardError(STATUS_SYSTEM_PROCESS_TERMINATED, L"Windows Logon Process", ExitStatus, OptionShutdownSystem)` -> bugcheck `0xC000021A`. If `RtlSetProcessIsCritical(TRUE, ...)` was called, exiting triggers `CRITICAL_PROCESS_DIED` (`0xEF`) even sooner.
- **Shutdown**: Shutdown/reboot must invoke `NtShutdownSystem` from inside `winlogon.exe` and block forever if it returns.

### 6.2 What `win32k.sys`, `user32.dll`, and `winsrv.dll` Expect

Verified from `windows/core/ntuser/`:

- **First `RegisterLogonProcess` call**: Sets `win32k!gpidLogon` (`kernel/logon.c:43`, requires `SE_TCB_PRIVILEGE`) and `winsrv!gIdLogon` (`server/server.c:1195`). Every privileged logon syscall (`SetLogonNotifyWindow`, `SetWindowStationUser`, `LockWindowStation`, `UnlockWindowStation`, `UpdatePerUserSystemParameters`, `MOD_SAS` hotkeys) checks `PsGetCurrentProcessId() == gpidLogon`.
- **First `CreateWindowStationW` call**: `kernel/winsta.c:285` binds the very first window station (`grpWinStaList == NULL`) to `gTermIO` (interactive display, video mode, Raw Input Thread) and asserts `PsGetCurrentProcessId() == gpidLogon`. Every later `CreateWindowStationW` gets `gTermNOIO` (`WSF_NOIO`, non-interactive). Therefore `winlogon.exe` must create `WinSta0` **before** launching `services.exe`, `lsass.exe`, or any Win32 child process.
- **First `CreateDesktopW` call on `WinSta0`**: `kernel/desktop.c:1885` locks the first desktop on `WinSta0` into `grpdeskLogon` and binds the desktop owner window to it. Creating `Winlogon` first and `Default` second keeps `grpdeskLogon` distinct from user apps and keeps `LockWindowStation`'s busy-desktop check accurate.
- **`SetLogonNotifyWindow` and `WM_LOGONNOTIFY` (`0x004C`)**: `win32k` posts `WM_LOGONNOTIFY` to `gspwndLogonNotify` for:
  - `wParam = 0` (`LOGON_LOGOFF`), `lParam = EWX_*` flags: posted by `NotifyLogon` (`kernel/exitwin.c:89`) when a process calls `ExitWindowsEx` (only if `EWX_SHUTDOWN` or caller LUID matches `pwinsta->luidUser` or `luidSystem`).
  - `wParam = 1` (`LOGON_INPUT_TIMEOUT`): screensaver timeout.
  - `wParam = 2` (`LOGON_RESTARTSHELL`): shell window exited unexpectedly.
  - `wParam = 3` (`LOGON_ACCESSNOTIFY`): accessibility hotkeys (StickyKeys, Utility Manager, etc.).
  - `wParam = 4` (`LOGON_POWERSTATE`), `10` (`LOGON_POWEREVENT`), `12`/`13` (`LOGON_SHOW/REMOVE_POWER_MESSAGE`): power events.
  - `wParam = 5` (`LOGON_LOCKWORKSTATION`): `LockWorkStation()` API or `Win+L`.
  - `wParam = 11` (`LOGON_LOGOFFCANCELED`): logoff aborted.
- **`MOD_SAS` (`0x8000`) hotkeys**: `kernel/hotkeys.c:163` only allows `gpidLogon` to register `MOD_SAS`, bypasses raw-input hotkey suppression, and continues delivering `gpidLogon`-owned hotkeys even while `WSF_SWITCHLOCK` is set.
- **`winsrv.dll` protection**: `server/exitwin.c:63,1938` checks `gIdLogon` so `ExitWindowsEx` never terminates `winlogon.exe` itself and permits Winlogon-private `EWX_*` flags (`EWX_WINLOGON_INITIATED`, `EWX_WINLOGON_CALLER`).

### 6.3 Key XP `TERMINAL` / `WINDOWSTATION` Offsets (Reference for Debugging with Real `msgina.dll`)

`msgina.dll` treats `hWlx` as an opaque handle passed back into `WlxDispatchTable` (validated by magic `pTerm->CheckMark == 0x7465726D` `'term'`). Verified offsets in XP SP3 `winlogon.exe`:

- `TERMINAL`:
  - `+0x000`: `DWORD CheckMark` (`0x7465726D`)
  - `+0x008`: `PWINDOWSTATION pWinStaWinlogon`
  - `+0x014`: `HWND hwndSAS`
  - `+0x01C`: `BOOL UserLoggedOn`
  - `+0x020`: `DWORD LogoffFlags`
  - `+0x028`: `BOOL UseCtrlAltDel` (`WLX_OPTION_USE_CTRL_ALT_DEL`)
  - `+0x030`: `BOOL SafeMode`
  - `+0x034`: `DWORD SasType`
  - `+0x038`: `DWORD LastGinaRet`
  - `+0x07C`: `WinstaState WinlogonState`
  - `+0x3A0`: `GINASESSION Gina` (`+0x3A4` `hInstance`, `+0x3A8` `pGinaContext`, `+0x3AC` `cTimeout`, `+0x3B0..+0x400` 21 `pWlx*` pointers)
- `WINDOWSTATION`:
  - `+0x004`: `HWINSTA hwinsta`
  - `+0x008`: `LPWSTR lpWinstaName` (`L"WinSta0"`)
  - `+0x00C`: `HDESK hdeskPrevious`
  - `+0x010`: `HDESK hdeskApplication` (`Default`)
  - `+0x014`: `HDESK hdeskWinlogon` (`Winlogon`)
  - `+0x018`: `HDESK hdeskScreenSaver` (`Screen-saver`)
  - `+0x01C`: `ActiveDesktops ActiveDesktop` (`0=Winlogon`, `1=ScreenSaver`, `2=Application`)
  - `+0x024`: `HANDLE hToken`
  - `+0x028`: `USER_PROCESS_DATA` (`+0x28` `UserToken`, `+0x2C` `UserSid`, `+0x64` `pEnvironment`, `+0x68` `hCurrentUser`)
  - `+0x0BC`: `LUID LogonId`

## 7. Recommended Clean C File Structure

Place under `/home/lucy/Code/compiler-stuff/nt5-kernel-build/usermode/winlogon/` (matching `build_usermode.py` `-std=gnu89` Clang PPC conventions; link as `/SUBSYSTEM:WINDOWS` with `ntdll.lib`, `kernel32.lib`, `user32.lib`, `advapi32.lib`):

```text
usermode/winlogon/
  winlogon.h   - WL_TERMINAL, WL_WINSTATION, WL_STATE, XP private user32/ntdll prototypes
  main.c       - WinMain, priority/critical setup, RegisterLogonProcess, setup-mode check,
                 Stage A autologon shell loop vs Stage B MainLoop switch
  desktop.c    - CreatePrimaryTerminal (WinSta0, Winlogon, Default), DACLs, SetActiveDesktop,
                 LockWindowStation / UnlockWindowStation, SetWindowStationUser helpers
  sas.c        - SASInit, SASWndProc, SetLogonNotifyWindow, RegisterHotKey (CAD/Taskmgr/Lock),
                 WM_LOGONNOTIFY and WLX_WM_SAS message routing
  sysproc.c    - ExecSystemProcesses (services.exe, lsass.exe), WaitForServiceToStart,
                 FontLoaderThread (LoadLocalFonts), basic environment setup
  gina.c       - Stage B: LoadGinaDll, InitializeGinaDll, WLX_DISPATCH_VERSION_1_4 (27 entries,
                 WlxGetOption returning 108 for WLX_OPTION_DISPATCH_TABLE_SIZE),
                 WlxDialogBoxParam/RootDlgProc, WlxAssignShellProtection, LogonAttempt,
                 HandleLoggedOn, DoLockWksta
  shutdown.c   - InitiateLogoff, Logoff, ShutdownMachine (ExitWindowsEx +
                 RtlAdjustPrivilege(SE_SHUTDOWN_PRIVILEGE) + NtShutdownSystem + infinite wait)
  winlogon.rc  - Minimal hidden dialog template for BlockWaitForUserAction (Stage B)
```

Suggested implementation order:
1. Build and boot **Stage A** (`main.c`, `desktop.c`, `sas.c`, `shutdown.c`, plus `LoadLocalFonts` from `sysproc.c`) to verify `WinSta0` + `Winlogon` + `Default` + `cmd.exe` / GUI apps + clean `ExitWindowsEx`/`NtShutdownSystem` without needing `services.exe`, `lsass.exe`, or `msgina.dll`.
2. Enable `ExecSystemProcesses` (`services.exe`, `lsass.exe`) in `sysproc.c` once SCM and LSA are built and booting on PowerPC.
3. Plug in `gina.c` + `winlogon.rc` to load real PowerPC-built `msgina.dll` (Classic Logon UI, `LogonType = 0`, zero dependency on Welcome Screen `Shell*` ordinals).
