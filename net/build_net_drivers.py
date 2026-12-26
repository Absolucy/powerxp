#!/usr/bin/env python3
"""Build Windows XP SP1 PowerPC kernel networking stack: ndis.sys, tdi.sys, tcpip.sys, afd.sys, gmacdrv.sys."""

from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
import re
import subprocess
import sys
from pathlib import Path

NET_DIR = Path(__file__).resolve().parent
HARNESS_DIR = NET_DIR.parent
DRV_DIR = HARNESS_DIR / "drivers"
XP_ROOT = Path("/home/lucy/Code/sources/misc/nt5src/Source/XPSP1/NT")
MACINTOSH_DIR = Path("/home/lucy/Code/random-bs/maciNTosh")
LLVM_BIN = Path("/opt/llvm-ppc-nt/bin")

CLANG = LLVM_BIN / "clang"
LLVM_RC = LLVM_BIN / "llvm-rc"
LLD_LINK = LLVM_BIN / "lld-link"
LLVM_READOBJ = LLVM_BIN / "llvm-readobj"

OUT_DIR = HARNESS_DIR / "out"
SRC_DIR = OUT_DIR / "src"
GEN_DIR = OUT_DIR / "gen"
LIB_DIR = OUT_DIR / "lib"

DRV_INC = DRV_DIR / "inc"
NET_INC = NET_DIR / "inc"
NET_SRC = NET_DIR / "src"
NET_OBJ = NET_DIR / "obj"

COMMON_C_FLAGS = [
	"--target=powerpcle-pc-windows-msvc",
	"-mcpu=603",
	"-mhard-float",
	"-std=gnu89",
	"-fcommon",
	"-fno-builtin",
	"-fno-strict-aliasing",
	"-ftrivial-auto-var-init=zero",
	"-fasync-exceptions",
	"-O2",
	"-D_WIN32_WINNT=0x0501",
	"-DWINVER=0x0501",
	"-DNTDDI_VERSION=0x05010100",
	"-DWINNT=1",
	"-DPPC=1",
	"-D_PPC_=1",
	"-DDEVL=1",
	"-D_NTSDK",
	"-DFPO=1",
	"-DLANGUAGE_C",
	"-D__stdcall=",
	"-D__cdecl=",
	"-D__fastcall=",
	"-Werror=jump-seh-finally",
	"-Wno-pragma-pack",
	"-Wno-nonportable-include-path",
	"-Wno-microsoft-anon-tag",
	"-Wno-ignored-attributes",
	"-Wno-unknown-pragmas",
	"-Wno-incompatible-pointer-types",
	"-Wno-incompatible-function-pointer-types",
	"-Wno-int-conversion",
	"-Wno-implicit-function-declaration",
	"-Wno-implicit-int",
	"-Wno-return-type",
	"-Wno-microsoft-enum-forward-reference",
	"-Wno-visibility",
	"-Wno-gnu-folding-constant",
	"-Wno-comment",
	"-Wno-dangling-else",
	"-Wno-invalid-token-paste",
	"-Wno-multichar",
]

NDIS_SOURCES = [
	"ndis.c",
	"data.c",
	"cdata.c",
	"init.c",
	"initpnp.c",
	"common.c",
	"minint.c",
	"ndis_co.c",
	"requestm.c",
	"sendm.c",
	"minisub.c",
	"protocol.c",
	"mac.c",
	"miniport.c",
	"config.c",
	"timer.c",
	"configm.c",
	"bus.c",
	"timerm.c",
	"efilter.c",
	"ffilter.c",
	"tfilter.c",
	"nfilter.c",
	"afilter.c",
	"ndispnp.c",
	"ndispwr.c",
	"ndiswmi.c",
	"verify.c",
	"fsbpool.c",
	"dma.c",
	"debug.c",
	"ndissd.c",
]

TDI_SOURCES = [
	"cxport.c",
	"tdi.c",
	"tdipnp.c",
]

TCPIP_COMMON_SOURCES = [
	"dbgmsg.c",
	"fsbpool.c",
	"mdlpool.c",
	"pplasl.c",
]

TCPIP_IPV4_SOURCES = [
	"arp.c",
	"debug.c",
	"ftrie.c",
	"icmp.c",
	"igmp.c",
	"info.c",
	"init.c",
	"iploop.c",
	"iprcv.c",
	"iproute.c",
	"ipstatus.c",
	"ipxmit.c",
	"lookup.c",
	"mcastfwd.c",
	"mcastini.c",
	"mcastioc.c",
	"mcastmfe.c",
	"mcasttmr.c",
	"ntip.c",
	"ntirp.c",
	"ntreg.c",
	"strie.c",
	"trie.c",
]

TCPIP_TCP_SOURCES = [
	"addr.c",
	"dgram.c",
	"info.c",
	"init.c",
	"ntautodl.c",
	"ntdisp.c",
	"ntinit.c",
	"pnp.c",
	"raw.c",
	"secfltr.c",
	"tcb.c",
	"tcpconn.c",
	"tcpdeb.c",
	"tcpdeliv.c",
	"tcprcv.c",
	"tcpsend.c",
	"tlcommon.c",
	"udp.c",
]

AFD_SOURCES = [
	"accept.c",
	"afddata.c",
	"bind.c",
	"blkconn.c",
	"blkendp.c",
	"buffer.c",
	"close.c",
	"connect.c",
	"create.c",
	"disconn.c",
	"dispatch.c",
	"eventsel.c",
	"fastio.c",
	"group.c",
	"init.c",
	"listen.c",
	"misc.c",
	"pnp.c",
	"poll.c",
	"receive.c",
	"recvdg.c",
	"recvvc.c",
	"send.c",
	"tpackets.c",
	"san.c",
]

GMAC_SOURCES = [
	"gmac_ndis.c",
	"gmac_hw.c",
]

RC4_H = """#pragma once

typedef struct RC4_KEYSTRUCT {
	unsigned char S[256];
	unsigned char i;
	unsigned char j;
} RC4_KEYSTRUCT;

void rc4_key(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pbKey);
void rc4(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pBuf);
"""

RC4_C = """#include <crypto/rc4.h>

void rc4_key(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pbKey) {
	unsigned int i;
	unsigned char j = 0;
	for (i = 0; i < 256; i++) {
		pKS->S[i] = (unsigned char)i;
	}
	if (dwLen == 0) {
		pKS->i = 0;
		pKS->j = 0;
		return;
	}
	for (i = 0; i < 256; i++) {
		unsigned char tmp;
		j = (unsigned char)(j + pKS->S[i] + pbKey[i % dwLen]);
		tmp = pKS->S[i];
		pKS->S[i] = pKS->S[j];
		pKS->S[j] = tmp;
	}
	pKS->i = 0;
	pKS->j = 0;
}

void rc4(struct RC4_KEYSTRUCT *pKS, unsigned int dwLen, unsigned char *pBuf) {
	unsigned int k;
	unsigned char i = pKS->i;
	unsigned char j = pKS->j;
	for (k = 0; k < dwLen; k++) {
		unsigned char tmp;
		i = (unsigned char)(i + 1);
		j = (unsigned char)(j + pKS->S[i]);
		tmp = pKS->S[i];
		pKS->S[i] = pKS->S[j];
		pKS->S[j] = tmp;
		pBuf[k] ^= pKS->S[(unsigned char)(pKS->S[i] + pKS->S[j])];
	}
	pKS->i = i;
	pKS->j = j;
}
"""

XSUM_C = """#include <ntddk.h>

ULONG tcpxsum(ULONG Checksum, PUCHAR Source, ULONG Length) {
	ULONG sum = 0;
	ULONG i = 0;
	while (i + 1u < Length) {
		sum += (ULONG)Source[i] | ((ULONG)Source[i + 1u] << 8);
		i += 2u;
	}
	if (i < Length) {
		sum += (ULONG)Source[i];
	}
	sum = (sum & 0xFFFFu) + (sum >> 16);
	sum = (sum & 0xFFFFu) + (sum >> 16);
	Checksum += sum;
	Checksum = (Checksum & 0xFFFFu) + (Checksum >> 16);
	Checksum = (Checksum & 0xFFFFu) + (Checksum >> 16);
	return Checksum & 0xFFFFu;
}
"""

NTOSP_WRAPPER_H = """#pragma once
#define InterlockedPopEntrySList ExpInterlockedPopEntrySList
#define InterlockedPushEntrySList ExpInterlockedPushEntrySList
#define InterlockedFlushSList ExpInterlockedFlushSList
#define ExInterlockedFlushSList ExpInterlockedFlushSList
#include_next <ntosp.h>

#if defined(_PPC_)
#ifndef KIPCR
#define KIPCR 0xffffd000
#endif

#ifndef KeGetCurrentProcessorNumber
#define KeGetCurrentProcessorNumber() ((ULONG)(*(volatile CCHAR * const)(KIPCR + 0x506)))
#endif

#ifndef MmGetProcedureAddress
#define MmGetProcedureAddress(Address) (*((PVOID *)(Address)))
#endif

#ifndef MmLockPagableCodeSection
#define MmLockPagableCodeSection(Address) MmLockPagableDataSection(*((PVOID *)(Address)))
#endif

#ifndef InterlockedExchangePointer
#define InterlockedExchangePointer(Target, Value) \\
	((PVOID)InterlockedExchange((LONG volatile *)(Target), (LONG)(Value)))
#endif

#ifndef InterlockedCompareExchangePointer
#define InterlockedCompareExchangePointer(Destination, Exchange, Comperand) \\
	((PVOID)InterlockedCompareExchange((LONG volatile *)(Destination), (LONG)(Exchange), (LONG)(Comperand)))
#endif

#ifndef READ_REGISTER_UCHAR
#define READ_REGISTER_UCHAR(x)  (*(volatile UCHAR * const)(x))
#define READ_REGISTER_USHORT(x) (*(volatile USHORT * const)(x))
#define READ_REGISTER_ULONG(x)  (*(volatile ULONG * const)(x))
#define WRITE_REGISTER_UCHAR(x, y)  do { *(volatile UCHAR * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_REGISTER_USHORT(x, y) do { *(volatile USHORT * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_REGISTER_ULONG(x, y)  do { *(volatile ULONG * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#endif

#ifndef READ_PORT_UCHAR
#define READ_PORT_UCHAR(x)  (*(volatile UCHAR * const)(x))
#define READ_PORT_USHORT(x) (*(volatile USHORT * const)(x))
#define READ_PORT_ULONG(x)  (*(volatile ULONG * const)(x))
#define WRITE_PORT_UCHAR(x, y)  do { *(volatile UCHAR * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_PORT_USHORT(x, y) do { *(volatile USHORT * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#define WRITE_PORT_ULONG(x, y)  do { *(volatile ULONG * const)(x) = (y); KeFlushWriteBuffer(); } while (0)
#endif

#ifndef READ_REGISTER_BUFFER_UCHAR
static __inline VOID READ_REGISTER_BUFFER_UCHAR(PUCHAR Register, PUCHAR Buffer, ULONG Count) {
	while (Count--) {
		*Buffer++ = *(volatile UCHAR *)Register++;
	}
}
static __inline VOID WRITE_REGISTER_BUFFER_UCHAR(PUCHAR Register, PUCHAR Buffer, ULONG Count) {
	while (Count--) {
		*(volatile UCHAR *)Register++ = *Buffer++;
	}
	KeFlushWriteBuffer();
}
#endif
#endif
"""

NDIS_PPC_EXTRA_C = """#include <ntosp.h>

const GUID KSMEDIUMSETID_Standard = {
	0x4747B320u, 0x62CEu, 0x11CFu, { 0xA5, 0xD6, 0x28, 0xDB, 0x04, 0xC1, 0x00, 0x00 }
};

VOID ConvertSecondsToTicks(IN ULONG Seconds, OUT PLARGE_INTEGER Ticks) {
	Ticks->HighPart = 0;
	Ticks->LowPart = (Seconds * 10u * 1000u * 1000u) / KeQueryTimeIncrement();
}
"""


def replace_once(text: str, old: str, new: str, label: str) -> str:
	count = text.count(old)
	if count != 1:
		raise RuntimeError(f"{label}: expected 1 match, got {count}")
	return text.replace(old, new, 1)


def is_stale(out_path: Path, inputs: list[Path]) -> bool:
	if not out_path.exists() or out_path.stat().st_size == 0:
		return True
	out_mtime = out_path.stat().st_mtime
	return any(p.exists() and p.stat().st_mtime > out_mtime for p in inputs)


def write_if_changed(path: Path, content: str) -> None:
	path.parent.mkdir(parents=True, exist_ok=True)
	if path.exists() and path.read_text(errors="replace") == content:
		return
	path.write_text(content)


def cleanse_published_hdr(src: Path, dst: Path) -> None:
	if not is_stale(dst, [src, Path(__file__)]):
		return
	dst.parent.mkdir(parents=True, exist_ok=True)
	lines = []
	for line in src.read_text(errors="replace").splitlines(True):
		s = line.lstrip()
		if s.startswith(";begin_") or s.startswith(";end_"):
			continue
		lines.append(line)
	dst.write_text("".join(lines))


def prepare_overlays() -> None:
	NET_INC.mkdir(parents=True, exist_ok=True)
	(NET_INC / "crypto").mkdir(parents=True, exist_ok=True)
	(NET_SRC / "ndis").mkdir(parents=True, exist_ok=True)
	(NET_SRC / "tcpip").mkdir(parents=True, exist_ok=True)
	(NET_SRC / "tcpip_ipv4").mkdir(parents=True, exist_ok=True)
	(NET_SRC / "tcpip_tcp").mkdir(parents=True, exist_ok=True)
	(NET_SRC / "afd").mkdir(parents=True, exist_ok=True)
	(NET_INC / "tcpip_tcp").mkdir(parents=True, exist_ok=True)

	pub_inc = XP_ROOT / "net/published/inc"
	for name in ("ndismain", "ndisprot", "ndismac", "ndismini", "ndisco"):
		cleanse_published_hdr(pub_inc / f"{name}.w", NET_INC / f"{name}.h")
	ndismain_h = NET_INC / "ndismain.h"
	t_nm = ndismain_h.read_text(errors="replace")
	if "#elif defined(_M_IA64)\n" in t_nm:
		ndismain_h.write_text(t_nm.replace("#elif defined(_M_IA64)\n", "#elif defined(_M_IA64) || defined(_M_PPC)\n", 1))

	write_if_changed(NET_INC / "ntosp.h", NTOSP_WRAPPER_H)
	write_if_changed(NET_SRC / "ndis/ndis_ppc_extra.c", NDIS_PPC_EXTRA_C)
	write_if_changed(NET_INC / "crypto/rc4.h", RC4_H)
	write_if_changed(NET_SRC / "tcpip/rc4.c", RC4_C)
	write_if_changed(NET_SRC / "tcpip/xsum.c", XSUM_C)

	# Overlay ndis/cprotos.h and precomp.h (scoped under NET_INC/ndis/) to match definitions.
	(NET_INC / "ndis").mkdir(parents=True, exist_ok=True)
	cprotos_src = XP_ROOT / "net/ndis/sys/cprotos.h"
	cprotos_dst = NET_INC / "ndis/cprotos.h"
	if is_stale(cprotos_dst, [cprotos_src, Path(__file__)]):
		t = cprotos_src.read_text(errors="replace")
		t = replace_once(
			t,
			"ndisMTimerDpcX(\n    IN  PVOID                           SystemSpecific1,",
			"ndisMTimerDpcX(\n    IN  PKDPC                           SystemSpecific1,",
			"ndis cprotos.h ndisMTimerDpcX",
		)
		for fn in (
			"ethFilterDprIndicateReceivePacket",
			"fddiFilterDprIndicateReceivePacket",
			"trFilterDprIndicateReceivePacket",
		):
			t = replace_once(
				t,
				f"{fn}(\n    IN  NDIS_HANDLE                     MiniportHandle,",
				f"{fn}(\n    IN  PNDIS_MINIPORT_BLOCK            MiniportHandle,",
				f"ndis cprotos.h {fn}",
			)
		t = replace_once(
			t,
			"ndisMRejectSendPackets(\n    IN  NDIS_HANDLE                     NdisBindingHandle,",
			"ndisMRejectSendPackets(\n    IN  PNDIS_OPEN_BLOCK                NdisBindingHandle,",
			"ndis cprotos.h ndisMRejectSendPackets",
		)
		cprotos_dst.write_text(t)
	precomp_src = XP_ROOT / "net/ndis/sys/precomp.h"
	precomp_dst = NET_INC / "ndis/precomp.h"
	if is_stale(precomp_dst, [precomp_src, Path(__file__)]):
		t = precomp_src.read_text(errors="replace")
		t = replace_once(t, '#include "cprotos.h"', '#include <cprotos.h>', "ndis precomp.h cprotos")
		precomp_dst.write_text(t)

	def overlay_ndis(fname: str, subs: list[tuple[str, str, str]]) -> None:
		src = XP_ROOT / "net/ndis/sys" / fname
		dst = NET_SRC / "ndis" / fname
		if not is_stale(dst, [src, Path(__file__)]):
			return
		t = src.read_text(errors="replace")
		for old, new, lbl in subs:
			t = replace_once(t, old, new, lbl)
		dst.write_text(t)

	overlay_ndis("ndis.c", [
		(
			"(PUCHAR)(DerivedBaseName.Buffer) += ndisDeviceStr.Length;",
			"DerivedBaseName.Buffer = (PWSTR)((PUCHAR)(DerivedBaseName.Buffer) + ndisDeviceStr.Length);",
			"ndis.c DerivedBaseName lvalue cast",
		),
	])
	overlay_ndis("initpnp.c", [
		(
			"(PVOID)PQueryTable[3].QueryRoutine = (PVOID)Miniport;",
			"PQueryTable[3].QueryRoutine = (PRTL_QUERY_REGISTRY_ROUTINE)(PVOID)Miniport;",
			"initpnp.c QueryRoutine lvalue cast",
		),
		(
			"(PUCHAR)pPath += (us.Length + sizeof(WCHAR));",
			"pPath = (PWSTR)((PUCHAR)pPath + (us.Length + sizeof(WCHAR)));",
			"initpnp.c pPath lvalue cast 1",
		),
		(
			"(PUCHAR)pPath += (Str.Length + sizeof(WCHAR));",
			"pPath = (PWSTR)((PUCHAR)pPath + (Str.Length + sizeof(WCHAR)));",
			"initpnp.c pPath lvalue cast 2",
		),
		(
			"(PUCHAR)p += Bp->MaximumLength;",
			"p = (PWSTR)((PUCHAR)p + Bp->MaximumLength);",
			"initpnp.c p lvalue cast",
		),
	])
	overlay_ndis("common.c", [
		(
			"UINT\nNdisPacketPoolUsage(\n    IN  PNDIS_HANDLE            PoolHandle\n    )",
			"UINT\nNdisPacketPoolUsage(\n    IN  NDIS_HANDLE             PoolHandle\n    )",
			"common.c NdisPacketPoolUsage",
		),
	])
	overlay_ndis("configm.c", [
		(
			"(PDMA_ADAPTER)DmaBlock->SystemAdapterObject = AdapterObject;",
			"DmaBlock->SystemAdapterObject = (PVOID)AdapterObject;",
			"configm.c SystemAdapterObject lvalue cast",
		),
	])
	overlay_ndis("ndiswmi.c", [
		(
			"(ULONG_PTR)pwrg->InstanceInfo = (ULONG_PTR)(Miniport->PhysicalDeviceObject);",
			"pwrg->InstanceInfo = (ULONG_PTR)(Miniport->PhysicalDeviceObject);",
			"ndiswmi.c InstanceInfo lvalue cast",
		),
	])
	co_src = XP_ROOT / "net/ndis/sys/ndis_co.c"
	co_dst = NET_SRC / "ndis/ndis_co.c"
	if is_stale(co_dst, [co_src, Path(__file__)]):
		t = co_src.read_text(errors="replace")
		for fn in (
			"NdisCoDeleteVc",
			"NdisMCmDeleteVc",
			"NdisCmActivateVc",
			"NdisMCmActivateVc",
			"NdisCmDeactivateVc",
			"NdisMCmDeactivateVc",
		):
			t = replace_once(
				t,
				f"{fn}(\n    IN  PNDIS_HANDLE            NdisVcHandle",
				f"{fn}(\n    IN  NDIS_HANDLE             NdisVcHandle",
				f"ndis_co.c {fn}",
			)
		for fn in ("NdisMCoActivateVcComplete", "NdisMCoDeactivateVcComplete"):
			t = replace_once(
				t,
				f"{fn}(\n    IN  NDIS_STATUS             Status,\n    IN  PNDIS_HANDLE            NdisVcHandle",
				f"{fn}(\n    IN  NDIS_STATUS             Status,\n    IN  NDIS_HANDLE             NdisVcHandle",
				f"ndis_co.c {fn}",
			)
		co_dst.write_text(t)

	# Overlay ndis/timerm.c: HalGetInterruptVector fallback + lvalue cast fix.
	timerm_src = XP_ROOT / "net/ndis/sys/timerm.c"
	timerm_dst = NET_SRC / "ndis/timerm.c"
	if is_stale(timerm_dst, [timerm_src, Path(__file__)]):
		t = timerm_src.read_text(errors="replace")
		t = replace_once(
			t,
			"(ULONG)MiniportInterrupt->DpcCountLock = 1;",
			"MiniportInterrupt->DpcCountLock = 1;",
			"ndis timerm.c DpcCountLock lvalue cast",
		)
		t = replace_once(
			t,
			"""        NonTranslatedInterrupt.QuadPart = InterruptLevel;
        Status = ndisTranslateResources(Miniport,
                                        CmResourceTypeInterrupt,
                                        NonTranslatedInterrupt,
                                        &TranslatedIrql,
                                        &pResourceDescriptor);
        if (NDIS_STATUS_SUCCESS != Status)
        {
            DBGPRINT_RAW(DBG_COMP_INIT, DBG_LEVEL_INFO,
                    (("    NdisMRegisterInterrupt: trying to register interrupt %p which is not allocated to device\\n"),
                    InterruptLevel));
                    
            Status = NDIS_STATUS_FAILURE;
            break;
        }

        Irql = (KIRQL)pResourceDescriptor->u.Interrupt.Level;
        Vector = pResourceDescriptor->u.Interrupt.Vector;
        InterruptAffinity = pResourceDescriptor->u.Interrupt.Affinity;


        if (pResourceDescriptor->Flags == CM_RESOURCE_INTERRUPT_LEVEL_SENSITIVE)
        {
            InterruptMode = LevelSensitive;
        }
        else 
        {
            InterruptMode = Latched;
        }""",
			"""        NonTranslatedInterrupt.QuadPart = InterruptLevel;
        Status = ndisTranslateResources(Miniport,
                                        CmResourceTypeInterrupt,
                                        NonTranslatedInterrupt,
                                        &TranslatedIrql,
                                        &pResourceDescriptor);
        if (NDIS_STATUS_SUCCESS != Status)
        {
            if (Miniport->AllocatedResources == NULL)
            {
                Vector = HalGetInterruptVector(
                            PCIBus,
                            Miniport->BusNumber,
                            InterruptLevel,
                            InterruptVector,
                            &Irql,
                            &InterruptAffinity);
                if (Vector == 0)
                {
                    Status = NDIS_STATUS_FAILURE;
                    break;
                }
                InterruptMode = (InterruptMode == NdisInterruptLevelSensitive) ? LevelSensitive : Latched;
                Status = NDIS_STATUS_SUCCESS;
            }
            else
            {
                DBGPRINT_RAW(DBG_COMP_INIT, DBG_LEVEL_INFO,
                        (("    NdisMRegisterInterrupt: trying to register interrupt %p which is not allocated to device\\n"),
                        InterruptLevel));
                Status = NDIS_STATUS_FAILURE;
                break;
            }
        }
        else
        {
            Irql = (KIRQL)pResourceDescriptor->u.Interrupt.Level;
            Vector = pResourceDescriptor->u.Interrupt.Vector;
            InterruptAffinity = pResourceDescriptor->u.Interrupt.Affinity;

            if (pResourceDescriptor->Flags == CM_RESOURCE_INTERRUPT_LEVEL_SENSITIVE)
            {
                InterruptMode = LevelSensitive;
            }
            else
            {
                InterruptMode = Latched;
            }
        }""",
			"ndis timerm.c HalGetInterruptVector fallback",
		)
		timerm_dst.write_text(t)

	def overlay_file(src: Path, dst: Path, subs: list[tuple[str, str, str]]) -> None:
		if not is_stale(dst, [src, Path(__file__)]):
			return
		dst.parent.mkdir(parents=True, exist_ok=True)
		t = src.read_text(errors="replace")
		for old, new, lbl in subs:
			t = replace_once(t, old, new, lbl)
		dst.write_text(t)

	# tcpip overlays (MSVC lvalue casts, prototype mismatches, offsetof(Address->Address)).
	t_ipv4 = XP_ROOT / "net/tcpip/driver/ipv4"
	t_tcp = XP_ROOT / "net/tcpip/driver/tcp"
	overlay_file(t_tcp / "tlcommon.h", NET_INC / "tcpip_tcp/tlcommon.h", [
		(
			"#define TCP_TA_SIZE     (offsetof(TRANSPORT_ADDRESS, Address->Address)+ \\",
			"#define TCP_TA_SIZE     (FIELD_OFFSET(TRANSPORT_ADDRESS, Address[0].Address)+ \\",
			"tlcommon.h TCP_TA_SIZE",
		),
	])
	overlay_file(t_ipv4 / "arp.c", NET_SRC / "tcpip_ipv4/arp.c", [
		(
			'#include "arp.h"',
			'#include <arp.h>',
			"arp.c arp.h",
		),
		(
			"(ULONG_PTR) TmpMdl->MappedSystemVa -= entry->ate_addrlength;",
			"TmpMdl->MappedSystemVa = (PVOID)((ULONG_PTR)TmpMdl->MappedSystemVa - entry->ate_addrlength);",
			"arp.c lvalue 1",
		),
		(
			"                        (ULONG_PTR) TmpMdl->MappedSystemVa += HdrSize;",
			"                        TmpMdl->MappedSystemVa = (PVOID)((ULONG_PTR)TmpMdl->MappedSystemVa + HdrSize);",
			"arp.c lvalue 2",
		),
		(
			"            (ULONG_PTR) TmpMdl->MappedSystemVa += HdrSize;",
			"            TmpMdl->MappedSystemVa = (PVOID)((ULONG_PTR)TmpMdl->MappedSystemVa + HdrSize);",
			"arp.c lvalue 3",
		),
		(
			"int\nARPRegister(PNDIS_STRING Adapter, uint *Flags, struct ARPInterface **Interface)",
			"int\nARPRegister(PNDIS_STRING Adapter, uint *Flags, ARPInterface **Interface)",
			"arp.c ARPRegister sig",
		),
	])
	overlay_file(t_ipv4 / "arp.h", NET_INC / "arp.h", [
		(
			"int ARPRegister(PNDIS_STRING Adapter, uint *Flags,\n                struct ARPInterface **Interface);",
			"struct ARPInterface;\nint ARPRegister(PNDIS_STRING Adapter, uint *Flags,\n                struct ARPInterface **Interface);",
			"arp.h forward decl",
		),
	])
	overlay_file(t_ipv4 / "iprcv.c", NET_SRC / "tcpip_ipv4/iprcv.c", [
		(
			"            uint MacHeaderSize, PNDIS_BUFFER pNdisBuffer, uint *pClientCnt,\n            LinkEntry *LinkCtxt)\n{",
			"            uint MacHeaderSize, PNDIS_BUFFER pNdisBuffer, uint *pClientCnt,\n            void *LinkCtxtArg)\n{\n    LinkEntry *LinkCtxt = (LinkEntry *)LinkCtxtArg;",
			"iprcv.c IPRcvPacket sig",
		),
		(
			"IPRcv(void *MyContext, void *Data, uint DataSize, uint TotalSize,\n      NDIS_HANDLE LContext1, uint LContext2, uint BCast, LinkEntry * LinkCtxt)",
			"IPRcv(void *MyContext, void *Data, uint DataSize, uint TotalSize,\n      NDIS_HANDLE LContext1, uint LContext2, uint BCast, void *LinkCtxt)",
			"iprcv.c IPRcv sig",
		),
	])
	overlay_file(t_ipv4 / "iproute.c", NET_SRC / "tcpip_ipv4/iproute.c", [
		(
			"             uint MacHeaderSize, PNDIS_BUFFER pNdisBuffer, uint *pClientCnt,\n             LinkEntry *LinkCtxt)\n{",
			"             uint MacHeaderSize, PNDIS_BUFFER pNdisBuffer, uint *pClientCnt,\n             void *LinkCtxtArg)\n{\n    LinkEntry *LinkCtxt = (LinkEntry *)LinkCtxtArg;",
			"iproute.c IPForwardPkt sig",
		),
	])
	overlay_file(t_ipv4 / "ipstatus.c", NET_SRC / "tcpip_ipv4/ipstatus.c", [
		(
			"(char *)pAddr += (sizeof(TA_ADDRESS) + sizeof(TDI_ADDRESS_IP));",
			"pAddr = (PTA_ADDRESS)((char *)pAddr + (sizeof(TA_ADDRESS) + sizeof(TDI_ADDRESS_IP)));",
			"ipstatus.c lvalue",
		),
	])
	overlay_file(t_ipv4 / "ipxmit.c", NET_SRC / "tcpip_ipv4/ipxmit.c", [
		(
			"                (!(*IPSecQueryStatusPtr)(OptInfo->ioi_GPCHandle)) &&",
			"                (!IPSecQueryStatusPtr || !(*IPSecQueryStatusPtr)(OptInfo->ioi_GPCHandle)) &&",
			"ipxmit.c guard IPSecQueryStatusPtr",
		),
	])
	overlay_file(t_ipv4 / "ntirp.c", NET_SRC / "tcpip_ipv4/ntirp.c", [
		(
			"void CompleteEchoRequest(void *Context, IP_STATUS Status, void *Data,\n                         uint DataSize, IPOptInfo *OptionInfo);",
			"void CompleteEchoRequest(EchoControl *controlBlock, IP_STATUS Status, void *Data,\n                         uint DataSize, IPOptInfo *OptionInfo);",
			"ntirp.c CompleteEchoRequest decl",
		),
		(
			"                    struct IPOptInfo *OptionInfo OPTIONAL",
			"                    IPOptInfo *OptionInfo OPTIONAL",
			"ntirp.c CompleteEchoRequest def",
		),
	])
	for fn in ("info.c", "raw.c", "tlcommon.c", "udp.c"):
		overlay_file(t_tcp / fn, NET_SRC / "tcpip_tcp" / fn, [
			('#include "tlcommon.h"', '#include <tlcommon.h>', f"{fn} tlcommon.h"),
		])

	overlay_file(t_tcp / "dgram.c", NET_SRC / "tcpip_tcp/dgram.c", [
		(
			'#include "dgram.h"',
			'#include <dgram.h>',
			"dgram.c dgram.h",
		),
		(
			"(ULONG_PTR)(*Header) += MAX_BACKFILL_HDR_SIZE;",
			"*Header = (UDPHeader *)((ULONG_PTR)(*Header) + MAX_BACKFILL_HDR_SIZE);",
			"dgram.c lvalue 1",
		),
		(
			"(ULONG_PTR)Buffer->MappedSystemVa += MAX_BACKFILL_HDR_SIZE;",
			"Buffer->MappedSystemVa = (PVOID)((ULONG_PTR)Buffer->MappedSystemVa + MAX_BACKFILL_HDR_SIZE);",
			"dgram.c lvalue 2",
		),
		(
			"(ULONG_PTR)FreedBuffer->MappedSystemVa -= MAX_BACKFILL_HDR_SIZE;",
			"FreedBuffer->MappedSystemVa = (PVOID)((ULONG_PTR)FreedBuffer->MappedSystemVa - MAX_BACKFILL_HDR_SIZE);",
			"dgram.c lvalue 3",
		),
	])
	overlay_file(t_tcp / "dgram.h", NET_INC / "tcpip_tcp/dgram.h", [
		(
			"extern PNDIS_BUFFER GetDGHeader(struct UDPHeader **Header);",
			"struct UDPHeader;\nextern PNDIS_BUFFER GetDGHeader(struct UDPHeader **Header);",
			"dgram.h GetDGHeader",
		),
	])
	overlay_file(t_tcp / "ntinit.c", NET_SRC / "tcpip_tcp/ntinit.c", [
		(
			"    if (!NT_SUCCESS(status)) {\n        IPSECFileObject = NULL;\n\n        return (status);\n    }",
			"    if (!NT_SUCCESS(status)) {\n        IPSECFileObject = NULL;\n        IPSECDeviceObject = NULL;\n        return (STATUS_SUCCESS);\n    }",
			"ntinit.c optional ipsec",
		),
		(
			"        status = CreateDeviceDriverSecurityDescriptor(IPSECDeviceObject);\n        if (!NT_SUCCESS(status)) {\n            goto init_failed;\n        }",
			"        if (IPSECDeviceObject != NULL) {\n            status = CreateDeviceDriverSecurityDescriptor(IPSECDeviceObject);\n            if (!NT_SUCCESS(status)) {\n                goto init_failed;\n            }\n        }",
			"ntinit.c guard IPSECDeviceObject SD",
		),
		(
			'        DEBUGMSG(DBG_TRACE && DBG_INIT, (DTEXT("-DriverEntry [SUCCESS]\\n")));\n        return (STATUS_SUCCESS);',
			'        HalDisplayString((PUCHAR)"[tcpip] ready\\n");\n        DEBUGMSG(DBG_TRACE && DBG_INIT, (DTEXT("-DriverEntry [SUCCESS]\\n")));\n        return (STATUS_SUCCESS);',
			"ntinit.c boot banner on success",
		),
		(
			"  init_failed:",
			'  init_failed:\n    HalDisplayString((PUCHAR)"[tcpip] DriverEntry FAILED\\n");',
			"ntinit.c boot banner on failure",
		),
		(
			"(ULONG_PTR) TimerWheel = ((ULONG_PTR) TimerWheel + CACHE_LINE_SIZE) & CACHE_ALIGN_MASK;",
			"TimerWheel = (PTIMER_WHEEL)(((ULONG_PTR) TimerWheel + CACHE_LINE_SIZE) & CACHE_ALIGN_MASK);",
			"ntinit.c TimerWheel lvalue",
		),
		(
			"    localTcpAdminSecurityDescriptor = ExAllocatePool(\n                                                     PagedPool,\n                                                     tcpSecurityDescriptorLength,\n                                                     );",
			"    localTcpAdminSecurityDescriptor = ExAllocatePool(\n                                                     PagedPool,\n                                                     tcpSecurityDescriptorLength\n                                                     );",
			"ntinit.c ExAllocatePool trailing comma",
		),
	])
	overlay_file(t_tcp / "tcpconn.c", NET_SRC / "tcpip_tcp/tcpconn.c", [
		(
			"    if (!NT_SUCCESS(NtStatus)) {\n        return FALSE;\n    }",
			"    if (!NT_SUCCESS(NtStatus)) {\n        LARGE_INTEGER pc = KeQueryPerformanceCounter(NULL);\n        ULONG seed = pc.LowPart ^ pc.HighPart ^ CTESystemUpTime();\n        for (i = 0; i < ISN_KEY_SIZE; i++) {\n            pBuf[i] = (unsigned char)(RtlRandom(&seed) & 0xFF);\n        }\n    }",
			"tcpconn.c KSecDD fallback",
		),
	])
	overlay_file(t_tcp / "tcb.c", NET_SRC / "tcpip_tcp/tcb.c", [
		(
			"(TWTCB *) FoundTCB = FindTCBTW(Src, Dest, DestPort, SrcPort, Index);",
			"FoundTCB = (TCB *)FindTCBTW(Src, Dest, DestPort, SrcPort, Index);",
			"tcb.c FoundTCB lvalue",
		),
	])
	overlay_file(t_tcp / "tcprcv.c", NET_SRC / "tcpip_tcp/tcprcv.c", [
		(
			'#include "tlcommon.h"',
			'#include <tlcommon.h>',
			"tcprcv.c tlcommon.h",
		),
		(
			"(uchar *) SackPtr = OptPtr + 2;",
			"SackPtr = (SackSeg *)(OptPtr + 2);",
			"tcprcv.c SackPtr lvalue",
		),
	])
	overlay_file(t_tcp / "tcpsend.c", NET_SRC / "tcpip_tcp/tcpsend.c", [
		(
			"(ULONG_PTR)(*Header) += MAX_BACKFILL_HDR_SIZE;",
			"*Header = (TCPHeader *)((ULONG_PTR)(*Header) + MAX_BACKFILL_HDR_SIZE);",
			"tcpsend.c lvalue 1",
		),
		(
			"(ULONG_PTR)Buffer->MappedSystemVa += MAX_BACKFILL_HDR_SIZE;",
			"Buffer->MappedSystemVa = (PVOID)((ULONG_PTR)Buffer->MappedSystemVa + MAX_BACKFILL_HDR_SIZE);",
			"tcpsend.c lvalue 2",
		),
		(
			"(ULONG_PTR)Buffer->MappedSystemVa -= MAX_BACKFILL_HDR_SIZE;",
			"Buffer->MappedSystemVa = (PVOID)((ULONG_PTR)Buffer->MappedSystemVa - MAX_BACKFILL_HDR_SIZE);",
			"tcpsend.c lvalue 3",
		),
		(
			"(uchar *) ts_opt = (uchar *) ACKHeader + 20;",
			"ts_opt = (ulong *)((uchar *) ACKHeader + 20);",
			"tcpsend.c lvalue 4",
		),
		(
			"(uchar *) ts_opt += 2;",
			"ts_opt = (ulong *)((uchar *) ts_opt + 2);",
			"tcpsend.c lvalue 5",
		),
		(
			"                *(uchar *) ts_opt = (uchar) 0x05;\n                (uchar *) ts_opt += 1;\n                *(uchar *) ts_opt = (uchar) SackLength *8 + 2;\n                (uchar *) ts_opt += 1;",
			"                *(uchar *) ts_opt = (uchar) 0x05;\n                ts_opt = (ulong *)((uchar *) ts_opt + 1);\n                *(uchar *) ts_opt = (uchar) SackLength *8 + 2;\n                ts_opt = (ulong *)((uchar *) ts_opt + 1);",
			"tcpsend.c lvalue 6-7",
		),
		(
			"(uchar *) ts_opt = (uchar *) Header + 20;",
			"ts_opt = (ulong *)((uchar *) Header + 20);",
			"tcpsend.c lvalue 8",
		),
		(
			"                        (uchar *) SCC += ALIGNED_TS_OPT_SIZE;",
			"                        SCC = (SendCmpltContext *)((uchar *) SCC + ALIGNED_TS_OPT_SIZE);",
			"tcpsend.c lvalue 9",
		),
		(
			"                (uchar *) SCC += ALIGNED_TS_OPT_SIZE;",
			"                SCC = (SendCmpltContext *)((uchar *) SCC + ALIGNED_TS_OPT_SIZE);",
			"tcpsend.c lvalue 10",
		),
	])

	# afd overlays (2 trailing commas in macros + 1 lvalue cast).
	afd_dir = XP_ROOT / "net/sockets/winsock2/wsp/afdsys"
	overlay_file(afd_dir / "blkconn.c", NET_SRC / "afd/blkconn.c", [
		(
			"        AFD_RETURN_REMOTE_ADDRESS (\n            connection->RemoteAddress,\n            connection->RemoteAddressLength,\n            );",
			"        AFD_RETURN_REMOTE_ADDRESS (\n            connection->RemoteAddress,\n            connection->RemoteAddressLength\n            );",
			"afd blkconn.c trailing comma",
		),
	])
	overlay_file(afd_dir / "recvdg.c", NET_SRC / "afd/recvdg.c", [
		(
			"DEREFERENCE_ENDPOINT (endpoint,);",
			"DEREFERENCE_ENDPOINT (endpoint);",
			"afd recvdg.c trailing comma",
		),
	])
	overlay_file(afd_dir / "tpackets.c", NET_SRC / "afd/tpackets.c", [
		(
			"((PUCHAR)pel->Buffer) += length;",
			"pel->Buffer = (PVOID)((PUCHAR)pel->Buffer + length);",
			"afd tpackets.c lvalue",
		),
	])
	overlay_file(afd_dir / "init.c", NET_SRC / "afd/init.c", [
		(
			"    PAGED_CODE( );\n\n    //\n    // Create the device object.",
			"    PAGED_CODE( );\n    HalDisplayString((PUCHAR)\"[afd] ready\\n\");\n\n    //\n    // Create the device object.",
			"afd init.c boot banner",
		),
	])
	overlay_file(MACINTOSH_DIR / "gmacdrv/source/gmac_ndis.c", NET_SRC / "gmacdrv/gmac_ndis.c", [
		(
			'#include "gmac.h"',
			'#include "gmac.h"\n#include <stdio.h>\nNTSYSAPI VOID NTAPI HalDisplayString(PUCHAR String);',
			"gmac_ndis.c HalDisplayString decl",
		),
		(
			"    DbgPrint(\"[gmac] initialized successfully (irq=%u)\\n\", adapter->InterruptLine);",
			"    { CHAR _m[96]; _snprintf(_m, sizeof(_m), \"[gmac] ready %02x:%02x:%02x:%02x:%02x:%02x irq=%u %uMbps link=%u\\n\", adapter->CurrentAddress[0], adapter->CurrentAddress[1], adapter->CurrentAddress[2], adapter->CurrentAddress[3], adapter->CurrentAddress[4], adapter->CurrentAddress[5], adapter->InterruptLine, adapter->LinkSpeedMbps, adapter->LinkUp); HalDisplayString((PUCHAR)_m); }",
			"gmac_ndis.c boot banner",
		),
		(
			"    if (!GmacFindPciAdapter(adapter)) {\n        DbgPrint(\"[gmac] no Apple GMAC / SunGEM controller found on PCI\\n\");",
			"    if (!GmacFindPciAdapter(adapter)) {\n        HalDisplayString((PUCHAR)\"[gmac] no Apple GMAC / SunGEM controller found\\n\");",
			"gmac_ndis.c not-found banner",
		),
		(
			"    if (status != NDIS_STATUS_SUCCESS) {\n        DbgPrint(\"[gmac] NdisMRegisterInterrupt(irq=%u) failed: %08x\\n\",",
			"    if (status != NDIS_STATUS_SUCCESS) {\n        HalDisplayString((PUCHAR)\"[gmac] NdisMRegisterInterrupt failed\\n\");\n        DbgPrint(\"[gmac] NdisMRegisterInterrupt(irq=%u) failed: %08x\\n\",",
			"gmac_ndis.c irq-fail banner",
		),
	])


def net_include_flags(extra: list[Path]) -> list[str]:
	dirs = [
		NET_INC,
		DRV_INC,
		GEN_DIR / "inc",
		GEN_DIR / "bugcodes",
		GEN_DIR / "ntiologc",
		*extra,
		SRC_DIR / "base/inc",
		SRC_DIR / "public/internal/base/inc",
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "net/inc",
		XP_ROOT / "public/internal/drivers/inc",
		XP_ROOT / "public/internal/ds/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
		SRC_DIR / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc",
		XP_ROOT / "public/ddk/inc/wdm",
	]
	return [f"-I{d}" for d in dirs]


def compile_c(src: Path, obj: Path, extra_flags: list[str], force: bool = False) -> tuple[Path, int, str]:
	obj.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(obj, [src, DRV_INC / "ntdef.h", DRV_INC / "ntifs.h", NET_INC / "ntosp.h"]):
		return obj, 0, ""
	cmd = [str(CLANG), *COMMON_C_FLAGS, *extra_flags, "-c", str(src), "-o", str(obj)]
	res = subprocess.run(cmd, text=True, capture_output=True)
	return obj, res.returncode, res.stderr


def compile_rc(rc_in: Path, res_out: Path, extra_inc: list[Path], force: bool = False) -> None:
	res_out.parent.mkdir(parents=True, exist_ok=True)
	if not force and not is_stale(res_out, [rc_in]):
		return
	inc_dirs = [
		*extra_inc,
		XP_ROOT / "public/internal/net/inc",
		XP_ROOT / "net/inc",
		SRC_DIR / "public/sdk/inc",
		SRC_DIR / "public/sdk/inc/crt",
		SRC_DIR / "public/oak/inc",
	]
	cmd = [
		str(LLVM_RC),
		"/C",
		"1252",
		*[f"/I{d}" for d in inc_dirs],
		"/D_PPC_=1",
		"/DPPC=1",
		"/DWINNT=1",
		"/U_WIN64",
		f"/FO{res_out}",
		str(rc_in),
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.returncode != 0:
		raise RuntimeError(f"llvm-rc failed for {rc_in}:\n{res.stdout}\n{res.stderr}")


def preprocess_def(src_def: Path, dst_def: Path, defines: list[str]) -> None:
	dst_def.parent.mkdir(parents=True, exist_ok=True)
	if not is_stale(dst_def, [src_def, Path(__file__)]):
		return
	cmd = [str(CLANG), "-E", "-P", "-x", "c", *defines, str(src_def)]
	res = subprocess.run(cmd, text=True, capture_output=True, check=True)
	dst_def.write_text(res.stdout)


def link_driver(
	out_sys: Path,
	objs: list[Path],
	libs: list[Path],
	extra_link: list[str] | None = None,
) -> None:
	cmd = [
		str(LLD_LINK),
		"/machine:ppc",
		"/nodefaultlib",
		"/driver",
		"/subsystem:native,5.01",
		"/version:5.01",
		"/entry:DriverEntry",
		"/dynamicbase:no",
		"/nxcompat:no",
		"/tsaware:no",
		"/base:0x10000",
		"/section:INIT,erd",
		*(extra_link or []),
		f"/out:{out_sys}",
		*[str(o) for o in objs],
		*[str(l) for l in libs],
	]
	res = subprocess.run(cmd, text=True, capture_output=True)
	if res.stdout:
		print(res.stdout, end="")
	if res.stderr:
		print(res.stderr, end="", file=sys.stderr)
	if res.returncode != 0:
		raise RuntimeError(f"lld-link failed for {out_sys.name} (rc={res.returncode})")
	print(f"[link] OK {out_sys} ({out_sys.stat().st_size:,} bytes)")


def read_exports(pe_path: Path) -> set[str]:
	res = subprocess.run([str(LLVM_READOBJ), "--coff-exports", str(pe_path)], text=True, capture_output=True, check=True)
	exports: set[str] = set()
	for line in res.stdout.splitlines():
		s = line.strip()
		if s.startswith("Name: "):
			exports.add(s[6:].strip())
	return exports


def verify_driver(sys_path: Path, export_tables: dict[str, set[str]]) -> None:
	res = subprocess.run(
		[str(LLVM_READOBJ), "--file-headers", "--sections", "--coff-imports", str(sys_path)],
		text=True,
		capture_output=True,
		check=True,
	)
	text = res.stdout
	for needle in (
		"Machine: IMAGE_FILE_MACHINE_POWERPC (0x1F0)",
		"SectionAlignment: 4096",
		"Subsystem: IMAGE_SUBSYSTEM_NATIVE",
	):
		if needle not in text:
			raise RuntimeError(f"{sys_path.name}: missing expected header '{needle}'")

	cur_dll: str | None = None
	missing: list[str] = []
	total = 0
	for line in text.splitlines():
		s = line.strip()
		if s.startswith("Name: ") and "." in s:
			cur_dll = s[6:].strip().lower()
		elif s.startswith("Symbol: "):
			sym = s[8:].split("(", 1)[0].strip()
			total += 1
			if cur_dll in export_tables and sym not in export_tables[cur_dll]:
				missing.append(f"{cur_dll}!{sym}")
	if missing:
		raise RuntimeError(f"{sys_path.name}: unresolved imports: {missing}")
	print(f"[verify] {sys_path.name}: {total}/{total} imports verified, PPC PE, SectionAlignment=4096")


def build_one(
	name: str,
	sources: list[tuple[Path, list[str]]],
	rc_in: Path | None,
	rc_inc: list[Path],
	intrin_obj: Path,
	force: bool,
	extra_libs: list[Path] | None = None,
	extra_link: list[str] | None = None,
) -> Path:
	obj_dir = NET_OBJ / name
	obj_dir.mkdir(parents=True, exist_ok=True)
	tasks = []
	for idx, (src, flags) in enumerate(sources):
		# Avoid filename collisions across subdirs (e.g. ipv4/init.c vs tcp/init.c).
		tag = f"{src.parent.name}_{src.stem}" if len(sources) > 10 else src.stem
		obj = obj_dir / f"{tag}.obj"
		tasks.append((src, obj, flags))

	objs: list[Path] = []
	failures: list[tuple[Path, str]] = []
	with ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as pool:
		futs = [pool.submit(compile_c, s, o, fl, force) for s, o, fl in tasks]
		for (s, o, _), fut in zip(tasks, futs):
			_, rc, err = fut.result()
			if rc != 0:
				failures.append((s, err))
			else:
				objs.append(o)
	if failures:
		print(f"[{name}] {len(failures)} compile failure(s):", file=sys.stderr)
		for s, err in failures:
			errs = [ln for ln in err.splitlines() if ": error:" in ln or ": fatal error:" in ln]
			print(f"--- {s.name} ({len(errs)} err) ---", file=sys.stderr)
			for ln in errs[:8]:
				print(ln, file=sys.stderr)
		raise RuntimeError(f"{name}: compilation failed")
	print(f"[{name}] compiled {len(objs)}/{len(tasks)} objects")

	if rc_in is not None:
		res_out = obj_dir / f"{name}.res"
		compile_rc(rc_in, res_out, rc_inc, force=force)
		objs.append(res_out)

	objs.append(intrin_obj)
	libs = [
		*(extra_libs or []),
		LIB_DIR / "ntoskrnl.lib",
		LIB_DIR / "hal.lib",
		LIB_DIR / "libcntpr.lib",
	]
	out_sys = OUT_DIR / f"{name}.sys"
	link_driver(out_sys, objs, libs, extra_link=extra_link)
	return out_sys


def main() -> int:
	ap = argparse.ArgumentParser(description="Build XP SP1 PPC kernel networking drivers")
	ap.add_argument("targets", nargs="*", help="Subset: ndis tdi tcpip afd gmacdrv")
	ap.add_argument("--force", action="store_true")
	args = ap.parse_args()

	all_targets = ["ndis", "tdi", "tcpip", "afd", "gmacdrv"]
	targets = args.targets or all_targets

	prepare_overlays()

	intrin_obj = NET_OBJ / "ppc_intrinsics.obj"
	_, rc, err = compile_c(DRV_DIR / "ppc_intrinsics.c", intrin_obj, net_include_flags([]), force=args.force)
	if rc != 0:
		print(err, file=sys.stderr)
		return 1

	built: list[Path] = []

	if "ndis" in targets:
		ndis_dir = XP_ROOT / "net/ndis/sys"
		ndis_def = NET_OBJ / "ndis/ndis.def"
		preprocess_def(ndis_dir / "ndis.src", ndis_def, ["-DARCNET=1", "-D_PPC_=1"])
		ndis_flags = [
			"-DNDIS_WRAPPER=1",
			"-D_NTDRIVER_=1",
			"-D_NTIFS_=1",
			"-DNDIS51_MINIPORT=1",
			"-DNDIS51=1",
			"-DCHECK_TIMER=1",
			"-DARCNET=1",
			"-DBUILT_BY=lucy",
		] + net_include_flags([NET_INC / "ndis", ndis_dir])
		ndis_overlays = {"ndis.c", "initpnp.c", "common.c", "ndis_co.c", "configm.c", "timerm.c", "ndiswmi.c"}
		ndis_srcs = [
			((NET_SRC / "ndis" / f) if f in ndis_overlays else (ndis_dir / f), ndis_flags)
			for f in NDIS_SOURCES
		] + [(NET_SRC / "ndis/ndis_ppc_extra.c", ndis_flags)]
		# Include ksguid / wdmguid / ndisguid INITGUID object if needed (will verify on link).
		built.append(
			build_one(
				"ndis",
				ndis_srcs,
				ndis_dir / "ndis.rc",
				[ndis_dir],
				intrin_obj,
				args.force,
				extra_link=["/dll", f"/def:{ndis_def}", f"/implib:{LIB_DIR / 'ndis.lib'}"],
			)
		)

	if "tdi" in targets:
		tdi_dir = XP_ROOT / "net/tdi/sys"
		tdi_flags = ["-DNT=1", "-D_PNP_POWER_=1", "-D_NTDRIVER_=1"] + net_include_flags([tdi_dir])
		tdi_srcs = [(tdi_dir / f, tdi_flags) for f in TDI_SOURCES]
		built.append(
			build_one(
				"tdi",
				tdi_srcs,
				tdi_dir / "tdi.rc",
				[tdi_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "ndis.lib"],
				extra_link=["/dll", f"/def:{tdi_dir / 'tdi.def'}", f"/implib:{LIB_DIR / 'tdi.lib'}"],
			)
		)

	if "tcpip" in targets:
		tcpip_root = XP_ROOT / "net/tcpip/driver"
		common_dir = tcpip_root / "common"
		ipv4_dir = tcpip_root / "ipv4"
		tcp_dir = tcpip_root / "tcp"
		inc_dir = tcpip_root / "inc"
		sys_nt_dir = tcpip_root / "sys/nt"
		gpc_dir = XP_ROOT / "net/qos/pclass/proxy"

		base_tcpip_flags = ["-DNT=1", "-D_NTDRIVER_=1", "-DNDIS51=1", "-DMCAST_BUG_TRACKING=0", "-DBACK_FILL=1", "-DIPMCAST=1", "-DGPC=1"]
		common_flags = base_tcpip_flags + net_include_flags([common_dir, inc_dir])
		ipv4_flags = base_tcpip_flags + ["-DFFP_SUPPORT=1"] + net_include_flags([ipv4_dir, inc_dir])
		tcp_flags = base_tcpip_flags + ["-DACC=1", "-DTRACE_EVENT=1", "-DPENDING_FREE_DBG=1", "-DDROP_PKT=0", "-DDBG_VALIDITY_CHECK=1"] + net_include_flags([NET_INC / "tcpip_tcp", tcp_dir, inc_dir])
		gpc_flags = ["-DNT=1", "-D_NTDRIVER_=1"] + net_include_flags([XP_ROOT / "net/qos/inc"])

		ipv4_overlays = {"arp.c", "iprcv.c", "iproute.c", "ipstatus.c", "ipxmit.c", "ntirp.c"}
		tcp_overlays = {"dgram.c", "info.c", "ntinit.c", "raw.c", "tcb.c", "tcpconn.c", "tcprcv.c", "tcpsend.c", "tlcommon.c", "udp.c"}

		tcpip_srcs: list[tuple[Path, list[str]]] = []
		for f in TCPIP_COMMON_SOURCES:
			p = (common_dir / "nt" / f) if f == "mdlpool.c" else (common_dir / f)
			tcpip_srcs.append((p, common_flags))
		tcpip_srcs += [
			((NET_SRC / "tcpip_ipv4" / f) if f in ipv4_overlays else (ipv4_dir / f), ipv4_flags)
			for f in TCPIP_IPV4_SOURCES
		]
		tcpip_srcs += [
			((NET_SRC / "tcpip_tcp" / f) if f in tcp_overlays else (tcp_dir / f), tcp_flags)
			for f in TCPIP_TCP_SOURCES
		]
		tcpip_srcs += [(gpc_dir / "gpcprx.c", gpc_flags)]
		tcpip_srcs += [(NET_SRC / "tcpip/rc4.c", tcp_flags), (NET_SRC / "tcpip/xsum.c", tcp_flags)]

		built.append(
			build_one(
				"tcpip",
				tcpip_srcs,
				tcpip_root / "sys/tcpip.rc",
				[tcpip_root / "sys", sys_nt_dir, inc_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "ndis.lib", LIB_DIR / "tdi.lib"],
				extra_link=["/dll", f"/def:{sys_nt_dir / 'tcpip.def'}", f"/implib:{LIB_DIR / 'tcpip.lib'}"],
			)
		)

	if "afd" in targets:
		afd_dir = XP_ROOT / "net/sockets/winsock2/wsp/afdsys"
		afd_flags = ["-DNT=1", "-D_NTDRIVER_=1"] + net_include_flags([afd_dir])
		afd_overlays = {"blkconn.c", "init.c", "recvdg.c", "tpackets.c"}
		afd_srcs = [
			((NET_SRC / "afd" / f) if f in afd_overlays else (afd_dir / f), afd_flags)
			for f in AFD_SOURCES
		]
		built.append(
			build_one(
				"afd",
				afd_srcs,
				afd_dir / "afd.rc",
				[afd_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "tdi.lib"],
			)
		)

	if "gmacdrv" in targets:
		gmac_dir = MACINTOSH_DIR / "gmacdrv/source"
		gmac_flags = [
			"-D_NTDRIVER_=1",
			"-DNDIS_MINIPORT_DRIVER=1",
			"-DNDIS40_MINIPORT=1",
			"-DBINARY_COMPATIBLE=0",
		] + net_include_flags([gmac_dir, MACINTOSH_DIR / "inc"])
		gmac_srcs = [
			((NET_SRC / "gmacdrv/gmac_ndis.c") if f == "gmac_ndis.c" else (gmac_dir / f), gmac_flags)
			for f in GMAC_SOURCES
		]
		built.append(
			build_one(
				"gmacdrv",
				gmac_srcs,
				gmac_dir / "gmacdrv.rc",
				[gmac_dir],
				intrin_obj,
				args.force,
				extra_libs=[LIB_DIR / "ndis.lib"],
			)
		)

	export_tables = {
		"ntoskrnl.exe": read_exports(OUT_DIR / "ntkrnlmp.exe"),
		"hal.dll": read_exports(OUT_DIR / "hal.dll"),
	}
	for mod in ("ndis.sys", "tdi.sys", "tcpip.sys"):
		if (OUT_DIR / mod).exists():
			export_tables[mod] = read_exports(OUT_DIR / mod)
	for sys_path in built:
		verify_driver(sys_path, export_tables)
	return 0


if __name__ == "__main__":
	sys.exit(main())
