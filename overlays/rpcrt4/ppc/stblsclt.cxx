#define USE_STUBLESS_PROXY
#define CINTERFACE

#include <stdarg.h>
#include "ndrp.h"
#include "hndl.h"
#include "interp2.h"
#include "ndrtypes.h"
#include "ndrole.h"
#include "mulsyntx.h"
#include "rpcproxy.h"

typedef unsigned short ushort;

extern "C" {

long ObjectStublessClient(void *ParamAddress, long Method, const double *FloatRegs);

#include "stubdecls.inc"

extern void * const g_StublessClientVtbl[128] = {
    (void *)IUnknown_QueryInterface_Proxy,
    (void *)IUnknown_AddRef_Proxy,
    (void *)IUnknown_Release_Proxy,
#include "stubtable.inc"
};

}

void ** StublessClientVtbl = (void **)g_StublessClientVtbl;

HRESULT CreateStublessProcBuffer(ULONG numMethods, void *** lpTempVtbl)
{
    (void)numMethods;
    (void)lpTempVtbl;
    return E_OUTOFMEMORY;
}

HRESULT CreateForwardProcBuffer(ULONG numMethods, void *** lpTempVtbl)
{
    (void)numMethods;
    (void)lpTempVtbl;
    return E_OUTOFMEMORY;
}

static void SpillPpcFloatArgs(PFORMAT_STRING ProcFormat, void *ParamAddress, const double *FloatRegs)
{
    const unsigned char *p = ProcFormat;
    INTERPRETER_FLAGS old_flags;
    INTERPRETER_OPT_FLAGS oi2_flags;
    unsigned char nparams, i;
    int fidx = 0;

    if (!FloatRegs)
        return;

    old_flags = *(const INTERPRETER_FLAGS *)(p + 1);
    p += 2;
    if (old_flags.HasRpcFlags)
        p += 4;
    p += 8; /* ProcNum (2), StackSize (2), ClientBufferSize (2), ServerBufferSize (2) */
    oi2_flags = *(const INTERPRETER_OPT_FLAGS *)p;
    nparams = p[1];
    p += 2;
    if (oi2_flags.HasExtensions)
        p += p[0];

    const PARAM_DESCRIPTION *params = (const PARAM_DESCRIPTION *)p;
    for (i = 0; i < nparams && fidx < 13; i++) {
        if (!params[i].ParamAttr.IsBasetype ||
            params[i].ParamAttr.IsSimpleRef ||
            params[i].ParamAttr.IsReturn)
            continue;
        if (params[i].SimpleType.Type == FC_FLOAT) {
            *(float *)((char *)ParamAddress + params[i].StackOffset) = (float)FloatRegs[fidx++];
        } else if (params[i].SimpleType.Type == FC_DOUBLE) {
            *(double *)((char *)ParamAddress + params[i].StackOffset) = FloatRegs[fidx++];
        }
    }
}

long ObjectStublessClient(void *ParamAddress, long Method, const double *FloatRegs)
{
    PMIDL_STUBLESS_PROXY_INFO   ProxyInfo;
    CInterfaceProxyHeader *     ProxyHeader;
    PFORMAT_STRING              ProcFormat;
    unsigned short              ProcFormatOffset;
    CLIENT_CALL_RETURN          Return;
    void *                      This;

    This = *((void **)ParamAddress);

    ProxyHeader = (CInterfaceProxyHeader *)
                  (*((char **)This) - sizeof(CInterfaceProxyHeader));
    ProxyInfo = (PMIDL_STUBLESS_PROXY_INFO) ProxyHeader->pStublessProxyInfo;

    ProcFormatOffset = ProxyInfo->FormatStringOffset[Method];
    ProcFormat = &ProxyInfo->ProcFormatString[ProcFormatOffset];

    if (MIDL_VERSION_3_0_39 <= ProxyInfo->pStubDesc->MIDLVersion) {
        if (ProcFormat[1] & Oi_OBJ_USE_V2_INTERPRETER) {
            SpillPpcFloatArgs(ProcFormat, ParamAddress, FloatRegs);
            if (MIDL_VERSION_5_0_136 <= ProxyInfo->pStubDesc->MIDLVersion
                && ((PNDR_DCOM_OI2_PROC_HEADER)ProcFormat)->Oi2Flags.HasAsyncUuid) {
                Return = NdrDcomAsyncClientCall(ProxyInfo->pStubDesc,
                                                ProcFormat,
                                                ParamAddress);
            } else {
                Return = NdrClientCall2(ProxyInfo->pStubDesc,
                                        ProcFormat,
                                        ParamAddress);
            }
        } else {
            Return = NdrClientCall(ProxyInfo->pStubDesc,
                                   ProcFormat,
                                   ParamAddress);
        }
    } else {
        Return = NdrClientCall(ProxyInfo->pStubDesc,
                               ProcFormat,
                               ParamAddress);
    }

    return (long)Return.Simple;
}
