# PowerXP

Out-of-tree Clang/LLVM + Ninja build harness for porting Windows XP SP1 (NT 5.1, build 2600) to little-endian 32-bit PowerPC on Apple NewWorld Mac99 hardware (Uni-North + KeyLargo/Pangea).

PowerXP boots directly from a hybrid APM+MBR USB stick image (`out/xp_usb.img`, no RAM disk) through ARC firmware (`arcloader_unin` / `arcunin`) to the native Win32 graphical desktop with the XP Luna visual style, Bliss wallpaper, Explorer shell, File Explorer icons, classic desktop applications, and Control Panel applets. It has been verified in `qemu-system-ppc-nt` (`-M mac99,via=pmu`) and on physical slot-loading iMac G3 hardware.

## Table of Contents

- [Current Status](#current-status)
- [Prerequisites](#prerequisites)
- [Repository Layout](#repository-layout)
- [Patches and Overlays](#patches-and-overlays)
- [Build Order](#build-order)
- [Booting and Testing](#booting-and-testing)
- [Known Limitations](#known-limitations)

## Current Status

### Working

- **[XP boot screen](#xp-boot-screen).** The original XP SP1 logo fades in and the blue blocks move until the display driver takes over. Boot diagnostics remain available on serial.
- **Boot and Kernel:** `osloader.exe`, `ntkrnlmp.exe` (with G4 AltiVec support: lazy user-mode activation and context switching, `KeSaveAltivecState` / `KeRestoreAltivecState` for kernel-mode code including nesting, preemption, and DPCs/ISRs, and `PF_PPC_ALTIVEC_INSTRUCTIONS_AVAILABLE`; plus the PowerXP user helper at `0xFFFFEC00` in `KIPCR2` and Table 3 extension syscall `0x3000` `NtPowerXpCompareExchange64` providing lock-free single-CPU Restartable Atomic Sequence 64-bit CAS at `0xFFFFEC40` with unaligned/page-crossing/SMP syscall fallback and `/NOPOWERXPRAS` boot switch), `hal.dll` (Mac99 Uni-North + MPIC), `bootvid.dll`, `kdcom.dll`, `libcntpr.lib`
- **Storage, Filesystem, Input, Security, and Video Drivers:** [`ntfs.sys` and `mountmgr.sys`](#ntfs-and-mount-manager), `fastfat.sys`, `ksecdd.sys` (XP kernel security provider with PowerPC `rsa32k` crypto, Time Base RNG entropy, `\Device\KsecDD` RNG and DES-X memory encryption IOCTLs, and 38 kernel exports), `npfs.sys` (named pipes), `null.sys`, `ramdisk.sys`, `wmilib.sys`, `kbdclass.sys`, `mouclass.sys`, `macusb.sys` (OHCI USB keyboard, mouse, hub, and mass storage), `macide.sys`, `macfb.sys` / `framebuf.dll`, `r128mp.sys` / `r128disp.dll`
- **Win32 Subsystem and Core DLLs:** `ntdll.dll` (including lock-free user-mode SLIST operations and Low Fragmentation Heap `RtlInterlockedCompareExchange64` backed by the PowerXP `0xFFFFEC40` helper with spinlock fallback, user-mode vectored exception handler dispatch via `RtlCallVectoredExceptionHandlers`, `RtlPcToFileHeader` native-module lookup for WOWPPC SEH unwinding during native heap calls, and word-aligned `libcntpr.lib` `memset`/`memcpy`/`memmove`), `smss.exe`, `csrsrv.dll`, `csrss.exe`, `basesrv.dll`, `kernel32.dll`, `win32k.sys`, `gdi32.dll`, `user32.dll`, `winsrv.dll`, `kbdus.dll`, `advapi32.dll`, `msvcrt.dll`, `rpcrt4.dll`, `ole32.dll`, `oleaut32.dll` (full Wine/ReactOS OLE Automation + `ITypeLib`/`ITypeInfo` + PowerPC `DispCallFunc` + `stdole2.tlb`), `sxs.dll`, `msimg32.dll`, `winmm.dll`, `macsnd.dll`, `usp10.dll` (Uniscribe), `riched20.dll` (RichEdit 3.0) + `riched32.dll`, `gdiplus.dll` (GDI+ 1.0 + WinSxS `Microsoft.Windows.GdiPlus` 1.0.10.0)
- **WOWPPC.** The optional maciNTosh runtime runs 32-bit x86 applications with retail XP SP1 DLLs in `C:\WINDOWS\SysWOW32`. It links precompiled PowerPC blocks from `wx86-aot --wowppc` sidecars to JIT code at runtime. Tested in QEMU with x86 Notepad, locale queries, threads, Winsock UDP loopback and BYOND 334 single-player movement. The [BYOND 506.1251 USB image](#byond-5061251-for-g3-and-g4) runs the x86 compiler, Dream Maker, Dream Daemon and Dream Seeker with AOT translations on QEMU 750 and 7400.
- **Services and local security.** Native PowerPC `services.exe` runs the XP Service Control Manager (SCM) and EventLog. The XP service host runs RpcSs, including the endpoint mapper, COM object resolver and local activation service. Winlogon starts `lsass.exe`, which hosts full XP `lsasrv.dll` (SRM command ports, `SECURITY` hive with `RtlInitializeRXact` and SysKey, `msprivs.dll`, `ncacn_np` `lsarpc`/`efsrpc` RPC server, `\LsaAuthenticationPort` LPC with built-in `Negotiate`, `\Device\KsecDD` `IOCTL_KSEC_CONNECT_LSA`, and `SamSs`) and full XP `samsrv.dll` (registry-backed `SAM` hive with `Builtin` and Account domains, built-in `Administrator`/`Guest`/`Administrators` accounts, and `ncacn_np` `samr` RPC server), alongside `samlib.dll`, `secur32.dll`, `msasn1.dll`, `cryptdll.dll`, and the real XP `lsaclient.dll` RPC client forwarded from `advapi32.dll`. The XP `sc.exe` utility can query, configure, start and stop local services. Two-boot tests passed on QEMU 750 with FAT16 and 7400 with NTFS.
- **Internet Explorer 6, Scripting, and XML:** `iexplore.exe`, `mshtml.dll`, `mshtmled.dll`, `msls31.dll`, `mlang.dll`, `wininet.dll`, `urlmon.dll`, `version.dll`, `schannel.dll` (TLS 1.2/1.3 via mbedTLS), `wintrust.dll`, `imgutil.dll`, `pngfilt.dll`, `inetcpl.cpl` + `inetcplc.dll`, `jscript.dll`, `vbscript.dll`, `msxml3.dll` (full DOM, XPath, XSLPattern, XSLT via static `libxml2` + `libxslt`, SAX2, MXWriter, XSD schema cache, and `XMLHTTP`)
- **Shell, Theming, and Common Controls:** `winlogon.exe` (with built-in theme service), `uxtheme.dll`, `luna.msstyles`, `Bliss.bmp`, `comctl32.dll` (v5.82 and WinSxS v6.0), `comdlg32.dll`, `shlwapi.dll`, `shell32.dll` (48x48 XP Luna drive and folder icons), `shdocvw.dll` / `shdoclc.dll`, `browseui.dll` / `browselc.dll`, `shimgvw.dll` (Windows Picture and Fax Viewer), `explorer.exe`
- **Networking Stack:** `ndis.sys`, `tdi.sys`, `tcpip.sys`, `afd.sys`, `gmacdrv.sys` (Apple GMAC / SunGEM Ethernet), `ws2help.dll`, `ws2_32.dll`, `wshtcpip.dll`, `msafd.dll`, `mswsock.dll`, `wsock32.dll`, `iphlpapi.dll`, `icmp.dll`, `dnsapi.dll`, plus `dhcpc.exe` (auto-launched by `winlogon.exe`), `reminput.exe` (TCP 5950 `SendInput` daemon, auto-launched by `winlogon.exe`), `ipconfig.exe`, `ping.exe`, `tracert.exe`, `netstat.exe`, and `nettest.exe`
- **Bundled third-party applications.** [7-Zip 26.06](#bundled-third-party-applications) runs natively on PowerPC, including File Manager, the console tool, Explorer integration and self-extracting archives.
- **Applications:** `cmd.exe`, `calc.exe`, `notepad.exe`, `wordpad.exe`, `mspaint.exe`, `regedit.exe`, `taskmgr.exe`, `winver.exe`, `charmap.exe` (with RichEdit 3.0 enabled), `sndvol32.exe`, `mplay32.exe`, `sol.exe`, `freecell.exe`, `winmine.exe` (plus `cards.dll`, `getuname.dll`), and 3D Pinball asset extraction (`apps/extract_pinball.py`)
- **Control Panel:** `control.exe`, `rundll32.exe`, `desk.cpl` + `themeui.dll` (all 5 Display Properties tabs), `sysdm.cpl`, `main.cpl` (Mouse and Keyboard), `mmsys.cpl`, `intl.cpl`, `access.cpl`, `timedate.cpl`, `powercfg.cpl` + `powrprof.dll` + `batmeter.dll`, `inetcpl.cpl` + `inetcplc.dll`

### Not Built / Out of Scope

- Remaining networking UI applets (`ncpa.cpl`, `telephon.cpl`)
- HTML/DirectUI-dependent Control Panel applets (`appwiz.cpl`, `nusrmgr.cpl`)
- Printing/spooler, WMI/COM+ services, and full text-mode/GUI Windows Setup

## Prerequisites

The build scripts currently reference local paths at the top of each script (`XP_ROOT`, `NT4_ROOT`, `LLVM_BIN`, `MACINTOSH_DIR`). Adjust those constants to match your environment before building.

| Dependency | Purpose |
| :--- | :--- |
| Custom LLVM/Clang/LLD for `powerpcle-pc-windows-msvc` | Compiles C, C++, and PowerPC NT assembly, archives native PowerPC long-form COFF import libraries, and links PE/COFF binaries (expected under `/opt/llvm-ppc-nt/bin`) |
| Windows XP SP1 (`nt5src`) source tree | NT 5.1 sources, fonts and NLS data under `XP_ROOT` |
| XP SP1 x86 CD (`en_windows_xp_sp1.iso`), `7z`, `cabextract` | Optional for WOWPPC. The image builders can also use a pre-extracted directory. |
| Windows `506.1251_byond.zip`, `wx86-aot`, Wine with 32-bit support and `wineserver` | Optional BYOND USB image. The builder runs the supplied `dm.exe` in a temporary Wine prefix. |
| Python 3.12+, host `7z`, HTTPS access to GitHub on first build | The default GUI image includes 7-Zip. Prepopulate `out/third_party/downloads/` for offline builds or pass `--no-third-party`. |
| Git | Apply source patches and prepare isolated copies for editing. The XP source tree can be a plain directory. |
| Windows NT 4.0 (`winnt4`) source tree | Reference PowerPC NT4 sources used for PowerPC-specific kernel/user-mode ports (`NT4_ROOT`) |
| ReactOS sources and Wine development tools | Selected user-mode DLLs and applications use ReactOS sources, headers and `widl`. Set the external source roots in `tools/sources.py` to match the builders. |
| mbedTLS 3.6.8 | The TLS builder expects its source tree under `ie/tls/third_party/mbedtls-3.6.8/`. |
| Mac99 ARC firmware ISO and driver sources (`maciNTosh`) | Provides `arcloader_unin`/`arcunin` boot ISO for USB image assembly and Mac99 driver sources (`macfb`, `r128`, `macusb`, `macide`, `macsnd`) |
| Python 3, Ninja, Wine, `mtools`, `xorriso`, `hfsutils` (`hformat`/`hmount`/`hcopy`/`humount`), `dosfstools` (`mkfs.fat`) | Build orchestration, resource/IDL compilation (XP `rc.exe`, `mc.exe` and `midl.exe` under Wine, plus `x86_64-w64-mingw32-windmc` for EventLog), and hybrid HFS+FAT16 image creation |
| `mkntfs` and `ntfscp` from ntfs-3g, `guestfish` from libguestfs | Optional NTFS image creation and persistence tests. The builder uses a private appliance without a host mount. |
| `qemu-system-ppc-nt` | Little-endian PowerPC Mac99 QEMU build for local testing |
| `i686-w64-mingw32-gcc` | Builds the optional original x86 client and server for cross-architecture COM tests. |

> [!NOTE]
> Invoke build scripts from the repository root with `python3 -P` (for example, `python3 -P build.py --link`). On Python 3.14+, running without `-P` puts the repository root on `sys.path[0]`, causing `subprocess.py` to import the local `msvcrt/` directory as a namespace package and fail looking for `_winapi`.

## Repository Layout

| Directory | Contents |
| :--- | :--- |
| `build.py`, `tools/` | Prepare the XP source tree, generate offsets and syscall stubs, and build the kernel, HAL, bootvid and kdcom |
| `overlays/<layer>/` | New sources, headers, resources and templates for the kernel and individual components |
| `patches/<layer>/` | Ordered Git diffs against the original source trees or prepared SDK headers |
| `hal_mac99/`, `bootvid/`, `kdcom/` | Mac99 HAL, linear framebuffer boot video driver, and serial kernel debugger transport |
| `crt/`, `osloader/`, `drivers/`, `ksecdd/`, `video/` | Kernel CRT (`libcntpr.lib`), ARC `osloader.exe`, boot/USB/IDE drivers, `ksecdd.sys` + `ksecdd.lib` (`rsa32k`, `randlibk`, `cryptk`, `kerbkrnl`, `ntlmkrnl`), and display drivers |
| `usermode/`, `win32/`, `win32k/`, `win32gui/` | `ntdll.dll`, `smss.exe`, `csrsrv`/`csrss`/`basesrv`, `kernel32.dll`, `win32k.sys`, `gdi32.dll`, `user32.dll`, `winsrv.dll`, `kbdus.dll` |
| `advapi32/`, `msvcrt/`, `rpcrt4/`, `ole32/`, `oleaut32/`, `sxs/` | Security/registry, user-mode CRT, RPC runtime, COM/OLE automation, and WinSxS |
| `services/`, `scclient/`, `svchost/` | Service controller, SCM RPC client and dispatcher, `sc.exe`, shared service host, and XP event message tables |
| `eventlog/`, `rpcss/` | Event Log service, Win32 and native event clients, RPC endpoint mapper and COM activation |
| `lsass/` | `lsasrv.dll`, `samsrv.dll`, `lsass.exe`, `lsaclient.dll`, `samlib.dll` and security dependencies (`secur32`, `msasn1`, `cryptdll`, `msprivs`) |
| `msimg32/`, `winmm/`, `uxtheme/`, `luna/` | Alpha blending, multimedia audio, visual styles engine, and Luna theme + Bliss wallpaper |
| `comctl32/`, `comctl32_v6/`, `comdlg32/`, `shlwapi/`, `shell32/`, `shdocvw/`, `browseui/`, `shimgvw/`, `explorer/` | Common controls, common dialogs, shell libraries, Picture and Fax Viewer (`shimgvw.dll`), and Explorer shell |
| `richedit/`, `gdiplus/` | RichEdit 3.0 (`riched20.dll`, `riched32.dll`) and GDI+ 1.0 (`gdiplus.dll` + `gdiplus.lib`) |
| `winlogon/`, `apps/` | Minimal `winlogon.exe` with embedded theme service and auto-DHCP launch, classic Win32 apps (including `wordpad.exe` and `mspaint.exe`), and Control Panel applets |
| `net/` | Kernel networking drivers (`ndis`, `tdi`, `tcpip`, `afd`, `gmacdrv`), user-mode WinSock2/IP Helper/DNS DLLs, DHCPv4 client, and CLI tools |
| `ie/` | Internet Explorer 6 (`iexplore`, `mshtml`, `mshtmled`, `wininet`, `urlmon`, `mlang`, `msls31`, `version`, `schannel`/`wintrust`, `imgutil`/`pngfilt`, `inetcpl`), `jscript.dll`, `vbscript.dll`, `msxml3.dll`, and `usp10.dll` |
| [`third_party/`](third_party/packages.py) | Native application packages, pinned downloads, build recipes and offline installation settings |
| `qemu_boot/` | Boot font, registry hive generator (`mk_system_hive.py`), disk/USB image builders, [BYOND installer and demo](qemu_boot/byond506/), and QEMU runner |

## Patches and Overlays

Run `python3 -P build.py` to prepare `out/src/` without compiling. The kernel build also runs this step automatically. The reference tree for the patches is `nt5src` at `edefc1a0082f675565585321c58da562387f760d`, under `Source/XPSP1/NT`.

The harness starts with links to the XP subtrees. It applies `overlays/common/`, then `patches/common/*.patch`, then `overlays/kernel/` and `patches/kernel/*.patch`. Patch filenames sort lexically within each layer. Git checks the context against private copies before the harness updates `out/src/`. If the entire input of a patch already matches its full Git result hashes, the helper reverses it in scratch before replay. This accommodates XP trees that already have the Theme UI type fixes. Unchanged patched files keep their timestamps on incremental runs. Adding or removing a path rebuilds the links and invalidates the kernel objects.

Each component builder stages the layers it uses. For example, `rpcrt4` and `ole32` share the SDK changes in `com-headers`. The `win32k` and `win32gui` builds share the `win32-gdi` changes without modifying the kernel's copy of `ntdef.h`. Build outputs under `out/components/` and component-local `overlay/`, `gen/`, `inc/` and `patched/` directories can include symlinks. Edit the source overlays or use the patch editor below.

| Path in a patch | Input |
| :--- | :--- |
| `base/...`, `public/...`, `shell/...` and other unprefixed paths | Original file under `XP_ROOT` |
| `@prepared/...` | File in `out/src/` after the common and kernel layers |
| `@reactos/...` | File in the ReactOS source checkout |
| `@macintosh/...` | Driver source in the maciNTosh checkout |

Run `python3 -P build.py --check-patches` to prepare the kernel inputs and replay every other layer in temporary directories. This checks Git patch context and overlay collisions without compiling or changing component outputs.

- For a new file, edit the corresponding path in `overlays/` directly. For example, [ctxswap.s](overlays/kernel/base/ntos/ke/ppc/ctxswap.s) appears at `out/src/base/ntos/ke/ppc/ctxswap.s`. Add new compilation units to the appropriate `sources` list or component builder. For component-specific files, use the paths that the builder passes to Clang, MIDL or the resource compiler.
- For a full replacement of an existing XP or earlier layer file, list its XP-relative path in `overlays/<layer>.replacements`, one path per line. The harness rejects unlisted collisions and unused entries.
- For changes to existing sources, edit a patch as shown below. Treat `out/src/` as read-only because many entries are links to the original tree.

### Edit a patch

Check out a patch into `out/edit/`. The helper copies the files as they were immediately before this patch, records that state in a local Git index and applies the patch for editing.

```bash
python3 -P build.py --edit-patch patches/kernel/08-clang-lvalues.patch
# Edit out/edit/kernel/08-clang-lvalues/base/ntos/config/cmwrapr.c
git -C out/edit/kernel/08-clang-lvalues diff
python3 -P build.py --refresh-patch patches/kernel/08-clang-lvalues.patch
python3 -P build.py --link
```

For a new patch, give `--edit-patch` a new filename and the XP-relative paths to include, for example `python3 -P build.py --edit-patch patches/kernel/11-scheduler.patch base/ntos/ke/thredsup.c`. Use the same filename with `--refresh-patch` after editing.

Use the same commands on component patches. The following example edits only the RichEdit layer.

```bash
python3 -P build.py --edit-patch patches/richedit/01-clang-cxx.patch
git -C out/edit/richedit/01-clang-cxx diff
python3 -P build.py --refresh-patch patches/richedit/01-clang-cxx.patch
python3 -P richedit/build_richedit.py
```

Refresh preserves the patch description and checks the selected series before replacing the diff. Continue editing in the same directory and refresh again as needed. Move the edit directory aside for a fresh checkout. The normal build reads the saved patches. `--clean` rebuilds `out/src/` and leaves `out/edit/` alone.

Keep sources generated from IDL, PDL, message tables and lists of ABI entry points in the build pipeline. For example, the RPC builder uses the assembly templates in [overlays/rpcrt4/ppc](overlays/rpcrt4/ppc) to emit the forwarding and stubless thunks. Generated MIDL C stubs and MSHTML PDL output still need compiler-specific processing after generation. [The MIDL helper](tools/midl.py) packs arguments for interpreted Win32 calls into an explicit four-byte-aligned frame. On PowerPC the first parameters normally arrive in registers.

Run `python3 -P -m unittest discover -s tests` to test source preparation and patch editing with temporary fixtures.

## Build Order

Run the component builders in dependency order from the repository root. Final binaries go into `out/` and import libraries into `out/lib/`. Component builds use generated headers and import libraries from the earlier steps.

### 1. Kernel, CRT, Bootloader, and Drivers

The kernel link step generates the HAL, bootvid and kdcom import libraries from their `.def` files with `llvm-lib`.

```bash
python3 -P build.py --clean --gen
python3 -P crt/build_crt.py
python3 -P build.py --link
python3 -P osloader/build_osloader.py
python3 -P drivers/build_drivers.py
python3 -P ksecdd/build_ksecdd.py
python3 -P video/build_video.py
```

### 2. Core User-Mode and Win32 Subsystem

```bash
python3 -P usermode/build_usermode.py
python3 -P win32/build_win32_base.py
python3 -P advapi32/build_advapi32.py
python3 -P win32k/build_win32k.py
python3 -P win32gui/build_win32_gui.py
python3 -P msvcrt/build_msvcrt.py
python3 -P msimg32/build_msimg32.py
python3 -P winmm/build_winmm.py
python3 -P rpcrt4/build_rpcrt4.py
python3 -P scclient/build_scclient.py
python3 -P services/build_services.py
python3 -P services/build_messages.py
python3 -P svchost/build_svchost.py --test
python3 -P lsass/build_lsass.py
python3 -P ole32/build_ole32.py
python3 -P oleaut32/build_oleaut32.py
python3 -P sxs/build_sxs.py
```

Advapi32 provides registry and crypto primitives and forwards the service, LSA and event APIs to `scclient.dll`, `lsaclient.dll` and `elfclient.dll`. [The SCM builder](services/idl.py) generates both ends of `svcctl`. The LSASS builder runs [its own IDL generator](lsass/idl.py) for `lsarpc`, `efsrpc`, `pacndr`, `samrpc` and `drs.h`. The Svchost builder's `--test` flag also produces the test DLL. Only `--service-test` images install it.

Build EventLog and RpcSs after Winsock in step 3. Keep the RPCRT4 and OLE32 object directories and generated IDL files until RpcSs has linked. Its builder reuses the common RPC and COM objects. Reassemble the GUI image with fresh hives so the service startup types, dependency order and Svchost group match the new binaries. Existing disks retain their old disabled services.

### 3. Common Controls, Shell and Browser Dependencies

Stage shared ATL headers before building their consumers. BrowseUI and SHDOCVW import Shell32, which in turn needs their private import libraries. Generate the libraries first and link the two DLLs after WinINet, URLMON and MSHTML are available.

```bash
python3 -P shell32/build_shell32.py --stage-only
python3 -P uxtheme/build_uxtheme.py
python3 -P luna/build_luna.py
python3 -P comctl32/build_comctl32.py
python3 -P comdlg32/build_comdlg32.py
python3 -P shlwapi/build_shlwapi.py
python3 -P comctl32_v6/build_comctl32_v6.py
python3 -P browseui/build_browseui.py --implibs-only
python3 -P shell32/build_shell32.py
python3 -P winlogon/build_winlogon.py
python3 -P net/build_net_drivers.py
python3 -P net/build_net_usermode.py
python3 -P eventlog/build_eventlog.py
python3 -P rpcss/build_rpcss.py
python3 -P net/build_net_tools.py
python3 -P net/build_w32time.py
python3 -P ie/build_ie_base.py
python3 -P ie/build_usp10.py
python3 -P ie/build_mlang.py
python3 -P ie/build_tls.py
python3 -P ie/build_wininet.py
python3 -P ie/build_urlmon.py
python3 -P ie/build_imgfilt.py
python3 -P ie/build_mshtml.py
python3 -P browseui/build_browseui.py
python3 -P shdocvw/build_shdocvw.py
python3 -P explorer/build_explorer.py
```

### 4. Applications and Control Panel Applets

```bash
python3 -P ie/build_mshtmled.py
python3 -P ie/build_jscript.py
python3 -P ie/build_vbscript.py
python3 -P ie/build_msxml3.py
python3 -P ie/build_inetcpl.py
python3 -P ie/build_iexplore.py
python3 -P richedit/build_richedit.py
python3 -P gdiplus/build_gdiplus.py
python3 -P shimgvw/build_shimgvw.py
python3 -P apps/build_apps.py
python3 -P apps/build_regedit.py
python3 -P apps/build_taskmgr.py
python3 -P apps/build_classic_pack.py
python3 -P apps/build_cpls.py
python3 -P apps/build_wordpad.py
python3 -P apps/build_mspaint.py
```

### 5. Disk and USB Image Assembly

The `win32-base` and `gui` profiles include WOWPPC when the builder finds `wowppc.dll`. For native-only builds, pass `--no-wowppc`. The builders read native fonts and NLS tables from the SP1 source tree in either mode.

For an existing SP3-based build, run the following commands from this repository. Set `MACINTOSH_DIR` to the maciNTosh checkout. The new PowerPC `ntdll.dll` leaves `0x77F50000` free for the x86 loader. The two GUI builds must use the same unpadded SP1 window and system metric structures.

```bash
python3 -P build.py --link
python3 -P usermode/build_usermode.py
python3 -P win32k/build_win32k.py
python3 -P win32gui/build_win32_gui.py
make -C "$MACINTOSH_DIR/wx86cpu" wowppc.dll
```

Native `user32.dll` links at `0x7C700000`. Win32k shares its PowerPC callback descriptors with WOWPPC. The old image at `0x77CC0000` placed one descriptor at `0x77D6072C`, also a valid branch target in the XP SP1 x86 button procedure. WOWPPC mistook a `WM_SETTEXT` branch for a callback and Dream Seeker stayed at "Connecting". The GUI image builders now reject overlaps between native USER32 and the selected x86 DLLs.

For an existing SP1 install, run `python3 -P win32gui/build_win32_gui.py` and replace `C:\WINDOWS\system32\user32.dll` offline with `out/user32.dll`, or rebuild the boot image. Keep the retail x86 `C:\WINDOWS\SysWOW32\user32.dll`. This address change needs no new `wowppc.dll`.

Both builders accept `--xp-x86-iso PATH`, `--syswow32-dir DIR` and `--wowppc-dll PATH` for newly assembled Windows trees. The default CD is `~/Documents/References/other-crap/en_windows_xp_sp1.iso`. The first run replaces the old `out/syswow32` cache, including the copied Winsock provider, with 45 files from the CD. The builders check the SP1 core DLL versions and the `msafd.dll` forwarder. USB `--ramdisk` packages an existing `out/xp.img`, so rebuild that image first if you use this mode.

```bash
# Build the hybrid HFS + FAT16 direct-boot USB stick image (out/xp_usb.img)
python3 -P qemu_boot/build_usb.py

# Or build the IDE disk image for QEMU (out/xp_disk.img)
python3 -P qemu_boot/build_disk.py --profile gui out/xp_disk.img
```

#### NTFS and Mount Manager

Both image builders include the native XP SP1 PowerPC `ntfs.sys` and `mountmgr.sys` boot drivers when built. FAT16 remains the default Windows partition. Use `--ntfs` for a persistent NTFS 3.1 Windows volume. To update an existing PowerXP build, rebuild the kernel, loader and storage drivers together, then assemble a fresh image.

```bash
python3 -P build.py --link
python3 -P osloader/build_osloader.py
python3 -P drivers/build_drivers.py ntfs mountmgr fastfat macide macusb
python3 -P qemu_boot/build_disk.py --profile gui --ntfs out/xp_disk_ntfs.img
python3 -P qemu_boot/build_usb.py --ntfs out/xp_usb_ntfs.img
```

On IDE, ARC loads `osloader.exe` from FAT16 partition 3 and XP boots from NTFS partition 2. On USB, the hybrid image keeps the Open Firmware HFS volume and adds an 8 MiB FAT16 loader partition. The marker `\xp\ntfs.p2` on partition 1 tells the loader to boot partition 2 on the same device directly. USB `--fat-mb` sets the Windows partition size in either format. The split USB image skips the RAM disk prompt and cannot be combined with `--ramdisk` or `--zstd`. [NetFlash v3](netflash/README.md#switch-windows-to-ntfs) accepts this same image with `--ntfs`.

The kernel reports the named Mac99 partitions present at boot to Mount Manager. It requests the Windows volume's drive letter first. Mount Manager stores the letter and volume GUID against the MBR disk signature and 64-bit partition byte offset in `HKLM\SYSTEM\MountedDevices`. On a fresh single-disk image Windows gets `C:` and the FAT loader volume gets `D:`. IDE and USB serialize cache flushes with disk writes, including write-through requests. Devices without flush support cannot guarantee persistence across power loss.

#### Bundled third-party applications

Both image builders build and install these packages by default when assembling a new GUI Windows tree. Use `--no-third-party` to omit them. The smaller disk profiles skip them automatically. USB `--ramdisk` carries the packages already present in `out/xp.img`. The separate `--byond506` option works with either selection.

After building the Windows components, you can also build just the packages or create a native-only image.

```bash
python3 -P third_party/packages.py -j 8
python3 -P qemu_boot/build_usb.py --no-wowppc out/xp_usb_native.img
python3 -P qemu_boot/build_disk.py --profile gui --no-wowppc out/xp_disk_native.img
```

The [7-Zip builder](third_party/sevenzip/build.py) checks SHA-256 hashes for two files in `out/third_party/downloads/`. It compiles [the pinned upstream source](https://github.com/ip7z/7zip/tree/d3296e39e1f1f92c7b41c0c3848e65640428d42d) from `7zip-26.06.tar.gz` using the XP SDK, native MSVCRT and portable C codecs. It extracts only documentation, descriptions and translations from [the matching release](https://github.com/ip7z/7zip/releases/tag/26.06) in `7z2606.exe`. It checks imports against the PowerXP DLLs before staging `out/third_party/7zip-26.06/7-Zip/`.

The image installs that directory under `C:\Program Files`, adds it to `PATH`, and creates a desktop shortcut and **Start > All Programs > 7-Zip**. Explorer opens common archives including `.7z`, `.zip`, `.rar`, and `.tar` in File Manager. Right-click a file or folder for the 7-Zip submenu. F1 opens the local HTML help in Internet Explorer.

To add a package, register its module in `PACKAGES` in [packages.py](third_party/packages.py). Its `build(jobs)` returns the directory to copy into Program Files. Define `SHORTCUTS` and `PATHS` as tuples and return the SOFTWARE hive entries from `software_keys()`. See the [7-Zip installation settings](third_party/sevenzip/__init__.py).

#### BYOND 506.1251 for G3 and G4

Use the original Windows ZIP (SHA-256 `30a4bb8eed887547d32ae8ff33c6098214959dda05a6f801e10acb012c0c12f7`). The builder checks the archive before running its compiler. From this repository with the GUI and drivers built, run the following commands.

```bash
MACINTOSH_DIR="$HOME/Code/random-bs/maciNTosh"
make -C "$MACINTOSH_DIR/wx86cpu" wowppc.dll
cargo build --manifest-path "$MACINTOSH_DIR/wx86cpu/Cargo.toml" --release --bin wx86-aot
python3 -P qemu_boot/build_usb.py --byond506 "$HOME/Documents/References/other-crap/506.1251_byond.zip"
```

This builds a 196 MiB `out/xp_usb.img` with a 192 MiB FAT16 volume. Omit `--byond506` for the standard 148 MiB image. The option requires WOWPPC and a new Windows tree. It cannot be combined with `--no-wowppc` or `--ramdisk`. Both boot menu choices remain available.

The builder runs `wx86-aot --wowppc --mcpu 750` on the six EXEs and four DLLs in `bin`, including the command-line compiler and FMOD. Each original x86 file and its PowerPC translation stay together in `C:\Program Files\BYOND\bin`. The same translations work on G3 and G4. The builder copies 21 additional XP SP1 x86 DLLs to SysWOW32 for the C++ runtime, multimedia and embedded browser. A custom `--syswow32-dir` must include the [base libraries and these additions](qemu_boot/build_disk.py).

The installer registers the BYOND install path and associates `.dm` and `.dme` with Dream Maker and `.dmb` with Dream Seeker. The desktop and Start menu contain **BYOND**, **Dream Maker**, **Dream Daemon**, **Dream Seeker** and **BYOND 506 Demo**. The demo includes editable [Floppy Meadow sources](qemu_boot/byond506/demo.dm) and a compiled world under `C:\Program Files\BYOND\demo`.

#### Optional WOWPPC translations

Use the maciNTosh compiler to translate selected x86 files ahead of time. This example starts with the XP SP1 files extracted by an earlier image build. The explicit `--syswow32-dir` option stages sidecars alongside the original files. The default CD cache only supplies the 45 stock files.

```bash
make -C "$MACINTOSH_DIR/wx86cpu" wowppc.dll
cargo build --manifest-path "$MACINTOSH_DIR/wx86cpu/Cargo.toml" --release --bin wx86-aot
guest=$(mktemp -d)
cp -a out/syswow32/. "$guest/"
"$MACINTOSH_DIR/wx86cpu/target/release/wx86-aot" --wowppc --mcpu 750 "$guest/notepad.exe"
python3 -P qemu_boot/build_disk.py --profile gui --syswow32-dir "$guest" --wowppc-dll "$MACINTOSH_DIR/wx86cpu/wowppc.dll" out/xp-aot.img
```

The USB builder accepts the same two WOWPPC options. For an existing installation, update native `system32\wowppc.dll` and place each trusted `<filename>.aot.dll` next to the matching x86 EXE or DLL. PowerXP uses the JIT and interpreter if the translation is missing or does not match. The compiler defaults to NT 4.0, so include `--wowppc` for every XP translation. Rebuild older XP block sidecars to v4 for compiled `CMPXCHG8B` support and the shared code cache. The new runtime still accepts the earlier LLVM function format.

## Booting and Testing

### XP boot screen

After ARC and `osloader.exe` finish, the kernel displays its XP Professional bitmap and animated progress bar. `bootvid.dll` centers the 640x480 image on the Mac framebuffer. It keeps the VGA palette indices in 300 KiB of nonpaged memory until `macfb.sys` or `r128mp.sys` sets the desktop mode. The kernel sends routine Session Manager and Rage 128 traces to serial. Native console output such as a disk check still switches to text.

Run `python3 -P build.py --link` and rebuild the [disk or USB image](#5-disk-and-usb-image-assembly). To update an existing installation offline, back up the three files in `C:\WINDOWS\system32` and replace them together.

| Built file | Installed name |
| --- | --- |
| `out/ntkrnlmp.exe` | `ntoskrnl.exe` |
| `out/hal.dll` | `hal.dll` |
| `out/bootvid.dll` | `bootvid.dll` |

Use the ARC load option `/SOS` for the XP text boot screen or `/NOGUIBOOT` to skip the splash. For example, `python3 -P qemu_boot/build_disk.py --profile gui --options /SOS out/xp-sos.img` builds a diagnostic IDE image.

### QEMU (Mac99)

#### Live sessions

Use [live.py](qemu_boot/live.py) for tests where the next action depends on what XP displays. It starts a detached, headless Mac99 with the same firmware and device options as the timed runner. Each command reconnects over a private QMP socket. Disk writes go to temporary overlays and disappear when QEMU exits. Keep the backing images unchanged while running. Networking is off unless you pass `--net`.

```bash
vm=qemu_boot/live.py
$vm start out/xp_disk_ntfs.img --cpu 7400 --ati
$vm status
$vm shot                         # prints the PNG path to open
$vm log 10                       # last ten serial lines
$vm wait '[winlogon] shell started pid=' --timeout 90
$vm shot                         # check that the taskbar is visible
$vm key meta_l-r
$vm shot                         # check for Run
$vm type notepad
$vm key ret
$vm shot /tmp/notepad.png
$vm quit
```

Run these individually. Repeat `shot` whenever the screen is still loading. The shell process can start before Explorer accepts shortcuts. A serial wait searches from the beginning of the current run and leaves the VM alive on timeout. Use QEMU qcodes for chords (`alt-f4`, `ctrl-alt-delete`) and space-separated arguments for successive keys. `type` expects US keyboard ASCII and leaves Return to you. `move 30 -10` sends relative motion subject to XP mouse acceleration. Check the pointer with `shot` before `click`, `click right` or `click --double`.

For short-lived prompts, start paused or use `pause`. Each `step` resumes the VM, sends any listed keys, runs for the specified additional host seconds, pauses again and prints the screenshot path. Inspect each PNG before choosing the next action.

```bash
$vm start --paused --usb-disk out/xp_usb_ntfs.img --cpu 750 --ati
$vm step 1                       # repeat until the ARC menu appears
$vm step 0.3 down down           # from Run a program, check Start Windows NT Setup
$vm step 1 ret
$vm resume                       # run continuously once past the prompt
```

Use `quit` to end the session. Add `-s NAME` before each subcommand to keep multiple VMs separate. The session directory printed by `start` contains `serial.log`, `qemu.log` and the latest `screen.png`. Save anything you need before reusing the name.

#### Timed runs

For a Win32 smoke test, build the `win32-base` disk and check the serial log for the probe's memory, thread and timer results. The runner uses `out/arc_boot.img` by default.

```bash
python3 -P qemu_boot/build_disk.py --profile win32-base out/win32-test.img
python3 -P qemu_boot/boot_qemu.py out/win32-test.img --no-net --seconds 45 --case-dir /tmp/powerxp-win32
grep win32probe /tmp/powerxp-win32/serial.log
```

Rebuild the USB image after linking the kernel. With `out/arc_boot.img` available and no saved ARC boot entries, the headless runner can select `Start Windows NT Setup` at the six-second mark. ARC finds `\xp\osloader.exe` on the USB volume. The loader defaults to a RAM disk when there is enough memory. Allow time to copy the volume before checking the screenshots in `/tmp/nt5_qemu/`.

```bash
python3 -P qemu_boot/boot_qemu.py --usb-disk out/xp_usb.img --arc-setup 6 --no-net --seconds 85 --shots 9,40,48,52,58,65,72,78
```

For a persistent USB boot, start QEMU interactively, select `Start Windows NT Setup` in ARC and press `2` at the XP boot mode prompt.

```bash
qemu-system-ppc-nt \
  -M mac99,via=pmu -m 512 \
  -drive file=out/arc_boot.img,format=raw,media=cdrom,if=ide,index=2,readonly=on \
  -boot d \
  -drive if=none,id=usbstick,file=out/xp_usb.img,format=raw \
  -device usb-storage,drive=usbstick
```

### 7-Zip smoke test

Run these commands from Command Prompt on a fresh GUI image. Check that the banner says `(ppc)` and each operation ends with `Everything is Ok`.

```bat
echo PowerXP > C:\sample.txt
7z a C:\sample.7z C:\sample.txt
7z t C:\sample.7z
7z x C:\sample.7z -oC:\unpacked
type C:\unpacked\sample.txt
```

Open the archive from Explorer and try **7-Zip > Extract Here** in a new folder. QEMU G4 passed the console round trip. QEMU G3 passed ZIP creation, File Manager launch, opening a desktop archive by association, context menu extraction, F1 help and console self-extraction. Both tests ran with WOWPPC disabled.

### WOWPPC smoke test

Boot a GUI image, press Windows+R and run `C:\WINDOWS\SysWOW32\notepad.exe`. Type a line of text to exercise the x86 syscall path, window creation and keyboard callbacks. The desktop shortcut opens the native PowerPC Notepad.

For a callback regression check on a 750, start Dream Seeker 334 with the late-2003 `cellautomata.dmb` on the command line. Cancel key creation and log in as Guest. Wait for the map and "Running world in single-user mode", then use the arrow keys to check movement. The file connection exercises the button handler when updating the Host controls. A standalone server launch skips that UI path.

### WOWPPC hardware profiling

The Mac99 HAL samples ProfileTime at most once per system tick (normally 10 ms) with the PowerPC decrementer. It skips interrupted IRQLs at or above PROFILE_LEVEL and leaves the timer unchanged. Run `python3 -P build.py --link` for the HAL and the kernel's corrected profile bucket walker. Build the separate diagnostic DLL in maciNTosh with `make -C wx86cpu wowppc-profile` and pass `--wowppc-dll "$MACINTOSH_DIR/wx86cpu/build/wowppc.dll"` to either image builder.

Boot a persistent image, exercise the x86 program and close it. Copy `C:\WP*.WPF` to the host and run `python3 "$MACINTOSH_DIR/wx86cpu/tools/wpf.py" --timeline captures/*.WPF`. Keep the matching `wx86cpu/build/wowppc.map`. The maciNTosh wx86cpu README explains the counters and sampling limits. The standard runtime creates no profiles.

#### G4 PMU polling

To add the diagnostic driver to a freshly assembled USB Windows tree, use the profiling runtime above and run these commands.

```sh
python3 -P drivers/build_drivers.py g4pmu
python3 -P qemu_boot/build_usb.py --ntfs --g4-pmu --wowppc-dll "$MACINTOSH_DIR/wx86cpu/build/wowppc.dll" out/xp-pmu.img
cc -O2 -Wall -Wextra -Werror tests/g4pmu.c -o out/test-g4pmu && out/test-g4pmu
```

Only `--g4-pmu` installs the driver. The diagnostic desktop runs as SYSTEM. The read-only `\Device\G4Pmu` endpoint checks SeTcbPrivilege on open. The first reader claims idle counters on a single physical MPC7400 or MPC7410. The final cleanup cancels the timer and restores the original counter values and idle control state if ownership is intact. Other readers share CPU-wide user-mode counts. Direct hardware counter aliases may also expose CPU activity while profiling. Reserve this image for local testing.

A kernel timer DPC polls every 10 ms and rotates four fixed groups. The driver also drains the current group at snapshot boundaries. It rejects windows longer than 250 ms and high-bit counter values. No PMU exceptions are enabled, in accordance with [MPC7400 erratum 19](https://www.nxp.com/docs/en/errata/MPC7400CE.pdf#page=31) and [MPC7410 erratum 10](https://www.nxp.com/docs/en/errata/MPC7410CE.pdf#page=17). The HAL clock and QPC stay independent. On emulators and unsupported processors only the status and PVR are reported. The maciNTosh wx86cpu README documents event order and capture format.

### BYOND 506.1251 smoke test

Open **BYOND 506 Demo** on the desktop. Wait for Floppy Meadow and the starting coordinates `(6, 6)`. Tap Right three times and Down twice. The client should reach `(9, 4)` and print `Disk found!`. The world runs locally without a BYOND account. This passed on QEMU 750 and 7400 with 512 MiB, Rage 128 Pro, Direct USB and no network adapter.

To repeat the compiler and loopback tests, close the demo and run these commands from Command Prompt. Open **Dream Seeker** and enter `127.0.0.1:5150` when Dream Daemon is ready.

```bat
cd /d "C:\Program Files\BYOND\demo"
..\bin\dm.exe demo.dme
..\bin\dreamdaemon.exe demo.dmb 5150 -invisible -safe
```

A separate WOWPPC build with the `profile` feature logs `[wowppc] AOT guest/native/entries` when a module registers and `[wowppc] AOT blocks/eip` when a translated block is used. On QEMU 7400, the guest compiler produced a byte-identical DMB and the client completed the same walk over loopback. Both CPU models also displayed a local HTML page from `browse()`. The registry builder now marks `%SystemRoot%` paths in COM `InProcServer32` default values as expandable so the WebBrowser control loads.

### NTFS persistence test

The optional [native BootExecute test](tests/stortest.c) queries the mounted device ID, checks that both the letter and GUID match in Mount Manager, and asks NTFS for the volume geometry. It writes more than 8 KiB through `C:`, flushes and renames the file, then reads it through the GUID path. After the service test powers off XP, the second boot verifies the payload, device ID, letter and GUID and deletes the file. Use fresh test images. The runner stops QEMU after collecting the second log.

```bash
python3 -P tests/build_stortest.py
python3 -P qemu_boot/build_disk.py --ntfs --profile gui --storage-test --service-test out/ntfs-test.img
python3 -P qemu_boot/boot_qemu.py out/ntfs-test.img --cpu 7400 --no-net --seconds 50 --case-dir /tmp/xp-ide --check-persistence
python3 -P tests/check_storage.py /tmp/xp-ide/boot{1,2}/serial.log

python3 -P qemu_boot/build_usb.py --ntfs --storage-test --service-test --no-wowppc --no-third-party out/ntfs-test-usb.img
python3 -P qemu_boot/boot_qemu.py --usb-disk out/ntfs-test-usb.img --arc-setup 6 --cpu 750 --no-net --seconds 95 --case-dir /tmp/xp-usb --check-persistence
python3 -P tests/check_storage.py /tmp/xp-usb/boot{1,2}/serial.log
```

### Service controller, Svchost, RpcSs and EventLog

Winlogon starts `services.exe` and `lsass.exe` after creating the desktops. The SCM starts EventLog in `services.exe`, runs RpcSs in `svchost -k rpcss` and starts SamSs in `lsass.exe` after RpcSs is ready. RpcSs signals COM readiness. Winlogon waits up to 15 seconds for autostart and checks the three service states and process IDs before accepting the boot configuration. Use `sc queryex EventLog`, `sc queryex RpcSs`, `sc qc RpcSs` and `sc queryex SamSs` in the guest to inspect the result.

The setup hives supply the native XP Svchost group, service DLL, logs and registered sources. EventLog stores Application, System and Security in `%SystemRoot%\system32\config`. The SCM [derives event IDs and insertion strings](services/events.py) from the XP event provider and sends events directly to the System log without WMI. LSASS writes Security audits according to local policy. `netevent.dll`, `msaudite.dll`, `msobjs.dll` and the resource-only `els.dll` supply message tables and display names.

The Winlogon builder also produces [svctest.exe](tests/svctest.c). Run `--service-test` on a disposable image. The test changes the audit policy temporarily, creates test accounts, registers temporary services and a COM class, and clears and fills dedicated test logs. The QEMU checker compares the PIDs reported by Winlogon, SCM and the clients and requires all guest checks and shell startup.

- [SCM and local security](tests/svctest.c) check KSecDD, encrypted LSA secrets, SID and account lookup, Negotiate, SAM user and alias operations, PowerPC unaligned LE alignment traps and `SEM_NOALIGNMENTFAULTEXCEPT` fixups, user-mode vectored exception handlers, and an independently controlled worker process.
- [Svchost](tests/svchost_test.c) loads two services into one host, checks arguments, alternate entry points, shared globals and independent stops, and resolves messages from the XP catalogs.
- [RPC and COM](tests/rpcss_test.c) register, resolve and remove a dynamic local RPC endpoint, invoke a class factory across processes and ask RpcSs to start a registered `LocalServer32` executable on demand.
- [EventLog](tests/eventlog_test.c) checks boot, shutdown and SCM events, fallback to Application with the caller-supplied SID, ANSI and Unicode records, binary data, change notification, backup, clear, a new source registered at runtime and rollover past 512 KiB. [The audit test](tests/audit_test.c) checks that a non-LSASS writer cannot register Security, reads event 612 after changing audit policy and verifies restoration of the original policy.

```bash
python3 -P qemu_boot/build_disk.py --profile gui --no-wowppc --service-test out/services-test.img
python3 -P qemu_boot/boot_qemu.py out/services-test.img --cpu 7400 --no-net --seconds 60 --case-dir /tmp/powerxp-services --check-services
```

### COM interoperability tests

The `--service-test` guest also runs the native COM tests in [com_protocol_test.c](tests/com_protocol_test.c) and [com_apartment_test.c](tests/com_apartment_test.c). They exercise the Global Interface Table, marshal-data release, Running Object Table registration and revocation, changed apartment mode errors, STA and MTA calls through a marshalled `IStream`, 64-bit seek arguments, message pumping, and a synchronous callback.

Build [wowcom_x86.exe](tests/wowcom_x86.c) and [wowcom.tlb](tests/wowcom_tlb.idl) before assembling a WOWPPC-enabled service-test image. The image builder copies them to `SysWOW32` and `system32`, and the native test controller runs [both cross-architecture directions](tests/wowcom_native.c). Each direction checks `CoCreateInstance`, `CoGetClassObject`, a remote class factory, `IStream` data exchange, Automation (`IDispatch`, `IEnumVARIANT`, `VARIANT`, `SAFEARRAY`, `BSTR`, `VT_BYREF` mutation, named `DISPID_PROPERTYPUT` / `PROPERTYGET`, NULL out-pointer flags, and deferred `EXCEPINFO` fill-in), and typelib-driven dual-interface (`PSOAInterface`) + `VT_RECORD` / `SAFEARRAY(VT_RECORD)` UDT marshaling alongside native PowerPC `DispCallFunc`. `--check-wow-com` requires both directions to report success with distinct guest process IDs.

```bash
python3 -P rpcrt4/build_rpcrt4.py
python3 -P oleaut32/build_oleaut32.py
python3 -P tests/build_wowcom_x86.py
python3 -P winlogon/build_winlogon.py
python3 -P qemu_boot/build_disk.py --profile gui --service-test --no-third-party /tmp/powerxp-com.img
python3 -P qemu_boot/boot_qemu.py /tmp/powerxp-com.img --cpu 7400 --no-net --seconds 90 --case-dir /tmp/powerxp-com --check-wow-com
```

For a two-boot test, use `--check-persistence` with a fresh image. The first boot stores a secret, user and alias, then requests power off through Winlogon. The SCM sends shutdown controls so EventLog records event 6006 and closes its files. The second boot checks the persisted System, Security and SAM hives, the account domain SID, secret and alias membership, the previous shutdown record, and the contents of both test logs. The runner stops QEMU after collecting the second log.

```bash
python3 -P qemu_boot/build_disk.py --profile gui --no-wowppc --service-test /tmp/powerxp-persist.img
python3 -P qemu_boot/boot_qemu.py /tmp/powerxp-persist.img --cpu 7400 --no-net --seconds 60 --case-dir /tmp/powerxp-persist --check-persistence
```

### Real Mac99 Hardware (USB Boot)

Write `out/xp_usb.img` to a USB flash drive (`dd if=out/xp_usb.img of=/dev/sdX bs=4M status=progress && sync`) and boot the ARC firmware from Open Firmware (`boot usb0/disk@1:,\\:tbxi` or whichever USB port the stick enumerates on).

The `macusb.sys` driver retries failed USB enumeration on root and external hub ports. A wireless keyboard and mouse receiver can stay plugged in during boot. To update an existing installation, run `python3 -P drivers/build_drivers.py --force macusb`, back up `C:\WINDOWS\system32\drivers\macusb.sys`, replace it with `out/macusb.sys`, and restart XP.

### Remote Input on Physical Hardware

GUI images include `C:\WINDOWS\system32\reminput.exe`, which `winlogon.exe` launches silently on `WinSta0\Default` listening on TCP port 5950. It accepts plain-text keyboard, mouse, file transfer, and process control commands (`PING`, `MOVE`, `REL`, `BTN`, `WHEEL`, `KEY`, `UNI`, `PUT`, `REPLACE`, `GET`, `PS`, `START`, `EXEC`, `KILL`, `QUIT`), releases any held keys or buttons on disconnect, and is intended for trusted LAN testing only (no authentication).

Use [g4.py](qemu_boot/g4.py) from the host to drive a booted Mac, transfer or replace files (including locked running EXEs/DLLs with `--replace`), list/launch/run/end processes, and grab frames from a V4L2 capture card (defaults: `G4_HOST=10.0.0.241`, `G4_PORT=5950`, `G4_VIDEO=/dev/v4l/by-id/usb-MACROSILICON_2109-video-index0`). Pass `--hostfwd tcp:127.0.0.1:15950-:5950` to `live.py start` or `boot_qemu.py` to test the same path against QEMU.

```bash
g4=qemu_boot/g4.py
$g4 ping
$g4 shot /tmp/g4.png
$g4 key meta_l-r
$g4 type notepad --enter
$g4 click left --at 40 752
$g4 click left --at 960 540 --from 1920x1080
$g4 push --replace out/winlogon.exe 'C:\WINDOWS\system32\winlogon.exe'
$g4 pull 'C:\WINDOWS\system32\winlogon.exe' /tmp/winlogon.exe
$g4 ps
$g4 run notepad.exe
$g4 exec 'ver & ipconfig'
$g4 kill notepad.exe
```

### Flash the iMac G3 SSD over Ethernet

[NetFlash v3](netflash/README.md) reserves 16 MiB for recovery and a 2 GiB slot for a FAT16 or split NTFS image. Recovery ignores removable ATA devices such as Zip drives when checking for a single writable installation disk. To update recovery, run `python3 netflash/serve.py 10.0.0.5 --update-recovery` and choose **2** on the SSD menu. This leaves the partition map and XP files intact.

**Switching to NTFS replaces the XP installation.** Back up your files, then run `python3 netflash/serve.py 10.0.0.5 --ntfs --switch-layout` and select Ethernet Recovery. For later NTFS builds use `--ntfs` alone. The [installation instructions](netflash/README.md#fresh-installation) cover new disks, where `--install-recovery` replaces the whole map.

## Known Limitations

- **NTFS and Mount Manager.** QEMU Mac99 passed the two-boot test on IDE (7400) and direct USB (750). A physical iMac G3 booted XP from the SSD after the NetFlash layout switch and reported NTFS on `C:`. Crash recovery remains unverified. EFS is omitted. USB devices attached after boot retain the existing driver-managed letters. The build disables forced conversion of NTFS 1.x volumes unless they carry the upgrade flag. Legacy volumes remain writable and untested, so keep original NT4 disks disconnected during testing.
- **7-Zip.** The native network provider (MPR) is unavailable, so File Manager cannot browse network shares. The package is installed offline and has no guest uninstaller. Physical Mac testing is pending.
- **WOWPPC.** Use matching XP SP1 x86 core DLLs (5.1.2600.1106). SP2 and SP3 expect an indirect syscall entry point and different shared USER structures.
- **BYOND 506.1251.** Physical G3/G4 runs and online services are unverified. The pager can stay at "Loading game information..." offline. Start the local demo or Dream Seeker directly to play without the pager.
- **PowerPC Import Library Pairing:** PowerPC long-form COFF import libraries emit per-library `.idata$5` NULL terminators. Never pass both a private import library (`*p.lib`, such as `shell32p.lib`) and its public counterpart (`shell32.lib`) in the same link invocation; every `*p.lib` is a superset of its public `.lib`.
- **String Helper Link Order:** Always link `shlwapip.lib` (or `shlwapi.lib`) before `shell32p.lib` / `comdlg32.lib` so `StrCpyNW` resolves to `shlwapi.dll` instead of legacy `shell32` exports.
- **`lib_shfusion.lib` Targets:** Targets linking `shell32/obj/lib_shfusion.lib` must compile with `-D_COMCTL32_ -D_COMDLG32_` to avoid `LNK4217` dead local import chunks under `lld-link`.
- **Single-user logon.** Winlogon still opens `WinSta0\Default` as SYSTEM, hosts the theme server and launches DHCP directly. It logs SCM or LSASS failures and continues to the desktop for diagnosis. There is no interactive authentication, session isolation or automatic restart of failed system processes.
- **LSA/SAM peer subsystems.** Full XP `lsasrv.dll`, `samsrv.dll`, `samlib.dll`, `lsass.exe`, `lsaclient.dll`, and `secur32.dll` run on PowerXP for local policy, encrypted private secrets, local SAM user/group/alias databases, SID/name lookup, and `\LsaAuthenticationPort` (`Negotiate`), with `SYSTEM`, `SECURITY`, and `SAM` (including SysKey and local accounts) persisted to disk across reboots. Unported peer and DC subsystems (`msv1_0`, `dpapisvc`, `dsrolsrv`, `kdcsvc`, and delay-loaded `ntdsa`/`crypt32`/`wldap32`/`userenv`/`netapi32`/`setupapi`) remain stubbed, so NTLM password logon and domain/AD features are unavailable.
- **Local services.** The SCM runs services as LocalSystem. Remote SCM, password-based service accounts, `sc sdshow`, `sc sdset`, user-mode PnP notifications and WMI remain unavailable. Hardware LastKnownGood recovery is untested.
- **RPC and COM.** The image sets `EnableDCOM=N` because user authentication is incomplete. The XP endpoint mapper still listens on TCP port 135 on all IPv4 interfaces. Use an isolated or trusted network. The tested activation paths use local RPC and SYSTEM. RpcSs uses its session-zero shell lookup in place of the SENS token service. Password-backed RunAs, merged per-user classes and full software restriction policies are unavailable.
- **EventLog and Svchost.** There is no MMC Event Viewer snap-in or network file server for remote Event Log access. Optional LAN Manager alerts and Svchost NetBIOS resets require native Netapi32. The message tables cover the core services. Unported applications and drivers may reference message DLLs absent from the image.
- **GDI+ TIFF Codec Omitted:** `nt5src` omits the proprietary Office `libtiff` tree under `gdiplus/engine/imaging/off_tiff/libtiff`, so `gdiplus.dll` builds with native XP BMP, JPEG, GIF, PNG, ICO, EMF, and WMF codecs without TIFF support.
- **Hardcoded Host Paths:** Most `build_*.py` scripts hardcode `XP_ROOT`, `NT4_ROOT`, `LLVM_BIN`, and `MACINTOSH_DIR` rather than reading environment variables.
