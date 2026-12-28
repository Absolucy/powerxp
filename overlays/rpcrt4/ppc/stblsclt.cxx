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

long ObjectStublessClient(void *ParamAddress, long Method);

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

long ObjectStublessClient(void *ParamAddress, long Method)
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
