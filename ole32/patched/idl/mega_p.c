
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the proxy stub code */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:06:38 2026
 */
/* Compiler settings for mega.idl:
    Oicf, W1, Zp8, env=Win32 (32b run)
    protocol : dce , ms_ext, c_ext, oldnames
    error checks: allocation ref bounds_check enum stub_data , no_format_optimization
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
//@@MIDL_FILE_HEADING(  )

#if !defined(_M_IA64) && !defined(_M_AMD64)
#define USE_STUBLESS_PROXY


/* verify that the <rpcproxy.h> version is high enough to compile this file*/
#ifndef __REDQ_RPCPROXY_H_VERSION__
#define __REQUIRED_RPCPROXY_H_VERSION__ 475
#endif


#include "rpcproxy.h"
#ifndef __RPCPROXY_H_VERSION__
#error this stub requires an updated version of <rpcproxy.h>
#endif // __RPCPROXY_H_VERSION__


#include "mega.h"

#define TYPE_FORMAT_STRING_SIZE   5789                              
#define PROC_FORMAT_STRING_SIZE   10811                             
#define TRANSMIT_AS_TABLE_SIZE    0            
#define WIRE_MARSHAL_TABLE_SIZE   12           

typedef struct _MIDL_TYPE_FORMAT_STRING
    {
    short          Pad;
    unsigned char  Format[ TYPE_FORMAT_STRING_SIZE ];
    } MIDL_TYPE_FORMAT_STRING;

typedef struct _MIDL_PROC_FORMAT_STRING
    {
    short          Pad;
    unsigned char  Format[ PROC_FORMAT_STRING_SIZE ];
    } MIDL_PROC_FORMAT_STRING;


static RPC_SYNTAX_IDENTIFIER  _RpcTransferSyntax = 
{{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}};


static const MIDL_TYPE_FORMAT_STRING __MIDL_TypeFormatString;
static const MIDL_PROC_FORMAT_STRING __MIDL_ProcFormatString;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IClassFactory_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IClassFactory_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IClassFactory_RemoteCreateInstance_Proxy( 
    IClassFactory * This,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ IUnknown **ppvObject)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IClassFactory_RemoteCreateInstance_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IClassFactory *This;
        REFIID riid;
        IUnknown **ppvObject;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IClassFactory_CreateInstance_Stub(
                                            (IClassFactory *) pParamStruct->This,
                                            pParamStruct->riid,
                                            pParamStruct->ppvObject);
    
}

/* [call_as] */ HRESULT __stdcall IClassFactory_RemoteLockServer_Proxy( 
    IClassFactory * This,
    /* [in] */ BOOL fLock)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[34],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IClassFactory_RemoteLockServer_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IClassFactory *This;
        BOOL fLock;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IClassFactory_LockServer_Stub((IClassFactory *) pParamStruct->This,pParamStruct->fLock);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumUnknown_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumUnknown_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumUnknown_RemoteNext_Proxy( 
    IEnumUnknown * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ IUnknown **rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[62],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumUnknown_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumUnknown *This;
        ULONG celt;
        IUnknown **rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumUnknown_Next_Stub(
                                 (IEnumUnknown *) pParamStruct->This,
                                 pParamStruct->celt,
                                 pParamStruct->rgelt,
                                 pParamStruct->pceltFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IBindCtx_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IBindCtx_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IBindCtx_RemoteSetBindOptions_Proxy( 
    IBindCtx * This,
    /* [in] */ BIND_OPTS2 *pbindopts)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[258],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IBindCtx_RemoteSetBindOptions_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IBindCtx *This;
        BIND_OPTS2 *pbindopts;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IBindCtx_SetBindOptions_Stub((IBindCtx *) pParamStruct->This,pParamStruct->pbindopts);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IBindCtx_RemoteGetBindOptions_Proxy( 
    IBindCtx * This,
    /* [out][in] */ BIND_OPTS2 *pbindopts)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[286],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IBindCtx_RemoteGetBindOptions_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IBindCtx *This;
        BIND_OPTS2 *pbindopts;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IBindCtx_GetBindOptions_Stub((IBindCtx *) pParamStruct->This,pParamStruct->pbindopts);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumMoniker_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumMoniker_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumMoniker_RemoteNext_Proxy( 
    IEnumMoniker * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ IMoniker **rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[466],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumMoniker_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumMoniker *This;
        ULONG celt;
        IMoniker **rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumMoniker_Next_Stub(
                                 (IEnumMoniker *) pParamStruct->This,
                                 pParamStruct->celt,
                                 pParamStruct->rgelt,
                                 pParamStruct->pceltFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IRunnableObject_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IRunnableObject_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IRunnableObject_RemoteIsRunning_Proxy( 
    IRunnableObject * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[640],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IRunnableObject_RemoteIsRunning_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IRunnableObject *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IRunnableObject_IsRunning_Stub((IRunnableObject *) pParamStruct->This);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IRunningObjectTable_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IRunningObjectTable_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPersist_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPersist_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPersistStream_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPersistStream_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IMoniker_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IMoniker_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IMoniker_RemoteBindToObject_Proxy( 
    IMoniker * This,
    /* [unique][in] */ IBindCtx *pbc,
    /* [unique][in] */ IMoniker *pmkToLeft,
    /* [in] */ REFIID riidResult,
    /* [iid_is][out] */ IUnknown **ppvResult)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[1096],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IMoniker_RemoteBindToObject_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IMoniker *This;
        IBindCtx *pbc;
        IMoniker *pmkToLeft;
        REFIID riidResult;
        IUnknown **ppvResult;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IMoniker_BindToObject_Stub(
                                     (IMoniker *) pParamStruct->This,
                                     pParamStruct->pbc,
                                     pParamStruct->pmkToLeft,
                                     pParamStruct->riidResult,
                                     pParamStruct->ppvResult);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IMoniker_RemoteBindToStorage_Proxy( 
    IMoniker * This,
    /* [unique][in] */ IBindCtx *pbc,
    /* [unique][in] */ IMoniker *pmkToLeft,
    /* [in] */ REFIID riid,
    /* [iid_is][out] */ IUnknown **ppvObj)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[1142],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IMoniker_RemoteBindToStorage_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IMoniker *This;
        IBindCtx *pbc;
        IMoniker *pmkToLeft;
        REFIID riid;
        IUnknown **ppvObj;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IMoniker_BindToStorage_Stub(
                                      (IMoniker *) pParamStruct->This,
                                      pParamStruct->pbc,
                                      pParamStruct->pmkToLeft,
                                      pParamStruct->riid,
                                      pParamStruct->ppvObj);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IROTData_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IROTData_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumString_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumString_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumString_RemoteNext_Proxy( 
    IEnumString * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ LPOLESTR *rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[1700],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumString_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumString *This;
        ULONG celt;
        LPOLESTR *rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumString_Next_Stub(
                                (IEnumString *) pParamStruct->This,
                                pParamStruct->celt,
                                pParamStruct->rgelt,
                                pParamStruct->pceltFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO ISequentialStream_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO ISequentialStream_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE ISequentialStream_RemoteRead_Proxy( 
    ISequentialStream * This,
    /* [length_is][size_is][out] */ byte *pv,
    /* [in] */ ULONG cb,
    /* [out] */ ULONG *pcbRead)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[1818],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
ISequentialStream_RemoteRead_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        ISequentialStream *This;
        byte *pv;
        ULONG cb;
        ULONG *pcbRead;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = ISequentialStream_Read_Stub(
                                      (ISequentialStream *) pParamStruct->This,
                                      pParamStruct->pv,
                                      pParamStruct->cb,
                                      pParamStruct->pcbRead);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE ISequentialStream_RemoteWrite_Proxy( 
    ISequentialStream * This,
    /* [size_is][in] */ const byte *pv,
    /* [in] */ ULONG cb,
    /* [out] */ ULONG *pcbWritten)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[1858],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
ISequentialStream_RemoteWrite_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        ISequentialStream *This;
        const byte *pv;
        ULONG cb;
        ULONG *pcbWritten;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = ISequentialStream_Write_Stub(
                                       (ISequentialStream *) pParamStruct->This,
                                       pParamStruct->pv,
                                       pParamStruct->cb,
                                       pParamStruct->pcbWritten);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IStream_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IStream_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IStream_RemoteSeek_Proxy( 
    IStream * This,
    /* [in] */ LARGE_INTEGER dlibMove,
    /* [in] */ DWORD dwOrigin,
    /* [out] */ ULARGE_INTEGER *plibNewPosition)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[1898],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IStream_RemoteSeek_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IStream *This;
        LARGE_INTEGER dlibMove;
        DWORD dwOrigin;
        ULARGE_INTEGER *plibNewPosition;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IStream_Seek_Stub(
                            (IStream *) pParamStruct->This,
                            pParamStruct->dlibMove,
                            pParamStruct->dwOrigin,
                            pParamStruct->plibNewPosition);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IStream_RemoteCopyTo_Proxy( 
    IStream * This,
    /* [unique][in] */ IStream *pstm,
    /* [in] */ ULARGE_INTEGER cb,
    /* [out] */ ULARGE_INTEGER *pcbRead,
    /* [out] */ ULARGE_INTEGER *pcbWritten)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[1966],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IStream_RemoteCopyTo_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IStream *This;
        IStream *pstm;
        ULARGE_INTEGER cb;
        ULARGE_INTEGER *pcbRead;
        ULARGE_INTEGER *pcbWritten;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IStream_CopyTo_Stub(
                              (IStream *) pParamStruct->This,
                              pParamStruct->pstm,
                              pParamStruct->cb,
                              pParamStruct->pcbRead,
                              pParamStruct->pcbWritten);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumSTATSTG_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumSTATSTG_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumSTATSTG_RemoteNext_Proxy( 
    IEnumSTATSTG * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ STATSTG *rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[2204],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumSTATSTG_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumSTATSTG *This;
        ULONG celt;
        STATSTG *rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumSTATSTG_Next_Stub(
                                 (IEnumSTATSTG *) pParamStruct->This,
                                 pParamStruct->celt,
                                 pParamStruct->rgelt,
                                 pParamStruct->pceltFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IStorage_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IStorage_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IStorage_RemoteOpenStream_Proxy( 
    IStorage * This,
    /* [string][in] */ const OLECHAR *pwcsName,
    /* [in] */ unsigned long cbReserved1,
    /* [size_is][unique][in] */ byte *reserved1,
    /* [in] */ DWORD grfMode,
    /* [in] */ DWORD reserved2,
    /* [out] */ IStream **ppstm)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[2374],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IStorage_RemoteOpenStream_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IStorage *This;
        const OLECHAR *pwcsName;
        unsigned long cbReserved1;
        byte *reserved1;
        DWORD grfMode;
        DWORD reserved2;
        IStream **ppstm;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IStorage_OpenStream_Stub(
                                   (IStorage *) pParamStruct->This,
                                   pParamStruct->pwcsName,
                                   pParamStruct->cbReserved1,
                                   pParamStruct->reserved1,
                                   pParamStruct->grfMode,
                                   pParamStruct->reserved2,
                                   pParamStruct->ppstm);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IStorage_RemoteEnumElements_Proxy( 
    IStorage * This,
    /* [in] */ DWORD reserved1,
    /* [in] */ unsigned long cbReserved2,
    /* [size_is][unique][in] */ byte *reserved2,
    /* [in] */ DWORD reserved3,
    /* [out] */ IEnumSTATSTG **ppenum)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[2684],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IStorage_RemoteEnumElements_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IStorage *This;
        DWORD reserved1;
        unsigned long cbReserved2;
        byte *reserved2;
        DWORD reserved3;
        IEnumSTATSTG **ppenum;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IStorage_EnumElements_Stub(
                                     (IStorage *) pParamStruct->This,
                                     pParamStruct->reserved1,
                                     pParamStruct->cbReserved2,
                                     pParamStruct->reserved2,
                                     pParamStruct->reserved3,
                                     pParamStruct->ppenum);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPersistFile_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPersistFile_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPersistStorage_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPersistStorage_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO ILockBytes_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO ILockBytes_ProxyInfo;

/* [call_as] */ HRESULT __stdcall ILockBytes_RemoteReadAt_Proxy( 
    ILockBytes * This,
    /* [in] */ ULARGE_INTEGER ulOffset,
    /* [length_is][size_is][out] */ byte *pv,
    /* [in] */ ULONG cb,
    /* [out] */ ULONG *pcbRead)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3248],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
ILockBytes_RemoteReadAt_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        ILockBytes *This;
        ULARGE_INTEGER ulOffset;
        byte *pv;
        ULONG cb;
        ULONG *pcbRead;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = ILockBytes_ReadAt_Stub(
                                 (ILockBytes *) pParamStruct->This,
                                 pParamStruct->ulOffset,
                                 pParamStruct->pv,
                                 pParamStruct->cb,
                                 pParamStruct->pcbRead);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE ILockBytes_RemoteWriteAt_Proxy( 
    ILockBytes * This,
    /* [in] */ ULARGE_INTEGER ulOffset,
    /* [size_is][in] */ const byte *pv,
    /* [in] */ ULONG cb,
    /* [out] */ ULONG *pcbWritten)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3294],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
ILockBytes_RemoteWriteAt_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        ILockBytes *This;
        ULARGE_INTEGER ulOffset;
        const byte *pv;
        ULONG cb;
        ULONG *pcbWritten;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = ILockBytes_WriteAt_Stub(
                                  (ILockBytes *) pParamStruct->This,
                                  pParamStruct->ulOffset,
                                  pParamStruct->pv,
                                  pParamStruct->cb,
                                  pParamStruct->pcbWritten);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumFORMATETC_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumFORMATETC_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumFORMATETC_RemoteNext_Proxy( 
    IEnumFORMATETC * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ FORMATETC *rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3504],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumFORMATETC_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumFORMATETC *This;
        ULONG celt;
        FORMATETC *rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumFORMATETC_Next_Stub(
                                   (IEnumFORMATETC *) pParamStruct->This,
                                   pParamStruct->celt,
                                   pParamStruct->rgelt,
                                   pParamStruct->pceltFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumSTATDATA_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumSTATDATA_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumSTATDATA_RemoteNext_Proxy( 
    IEnumSTATDATA * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ STATDATA *rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3622],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumSTATDATA_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumSTATDATA *This;
        ULONG celt;
        STATDATA *rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumSTATDATA_Next_Stub(
                                  (IEnumSTATDATA *) pParamStruct->This,
                                  pParamStruct->celt,
                                  pParamStruct->rgelt,
                                  pParamStruct->pceltFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IRootStorage_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IRootStorage_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IAdviseSink_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IAdviseSink_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IAdviseSink_RemoteOnDataChange_Proxy( 
    IAdviseSink * This,
    /* [unique][in] */ FORMATETC *pFormatetc,
    /* [unique][in] */ ASYNC_STGMEDIUM *pStgmed)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3768],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IAdviseSink_RemoteOnDataChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IAdviseSink *This;
        FORMATETC *pFormatetc;
        ASYNC_STGMEDIUM *pStgmed;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IAdviseSink_OnDataChange_Stub(
                                        (IAdviseSink *) pParamStruct->This,
                                        pParamStruct->pFormatetc,
                                        pParamStruct->pStgmed);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IAdviseSink_RemoteOnViewChange_Proxy( 
    IAdviseSink * This,
    /* [in] */ DWORD dwAspect,
    /* [in] */ LONG lindex)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3802],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IAdviseSink_RemoteOnViewChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IAdviseSink *This;
        DWORD dwAspect;
        LONG lindex;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IAdviseSink_OnViewChange_Stub(
                                        (IAdviseSink *) pParamStruct->This,
                                        pParamStruct->dwAspect,
                                        pParamStruct->lindex);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IAdviseSink_RemoteOnRename_Proxy( 
    IAdviseSink * This,
    /* [in] */ IMoniker *pmk)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3836],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IAdviseSink_RemoteOnRename_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IAdviseSink *This;
        IMoniker *pmk;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IAdviseSink_OnRename_Stub((IAdviseSink *) pParamStruct->This,pParamStruct->pmk);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IAdviseSink_RemoteOnSave_Proxy( 
    IAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3864],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IAdviseSink_RemoteOnSave_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IAdviseSink_OnSave_Stub((IAdviseSink *) pParamStruct->This);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IAdviseSink_RemoteOnClose_Proxy( 
    IAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3886],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IAdviseSink_RemoteOnClose_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IAdviseSink_OnClose_Stub((IAdviseSink *) pParamStruct->This);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO AsyncIAdviseSink_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO AsyncIAdviseSink_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Begin_RemoteOnDataChange_Proxy( 
    AsyncIAdviseSink * This,
    /* [unique][in] */ FORMATETC *pFormatetc,
    /* [unique][in] */ ASYNC_STGMEDIUM *pStgmed)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3908],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Begin_RemoteOnDataChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        FORMATETC *pFormatetc;
        ASYNC_STGMEDIUM *pStgmed;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Begin_OnDataChange_Stub(
                                                   (AsyncIAdviseSink *) pParamStruct->This,
                                                   pParamStruct->pFormatetc,
                                                   pParamStruct->pStgmed);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Finish_RemoteOnDataChange_Proxy( 
    AsyncIAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3942],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Finish_RemoteOnDataChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Finish_OnDataChange_Stub((AsyncIAdviseSink *) pParamStruct->This);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Begin_RemoteOnViewChange_Proxy( 
    AsyncIAdviseSink * This,
    /* [in] */ DWORD dwAspect,
    /* [in] */ LONG lindex)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3964],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Begin_RemoteOnViewChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        DWORD dwAspect;
        LONG lindex;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Begin_OnViewChange_Stub(
                                                   (AsyncIAdviseSink *) pParamStruct->This,
                                                   pParamStruct->dwAspect,
                                                   pParamStruct->lindex);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Finish_RemoteOnViewChange_Proxy( 
    AsyncIAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[3998],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Finish_RemoteOnViewChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Finish_OnViewChange_Stub((AsyncIAdviseSink *) pParamStruct->This);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Begin_RemoteOnRename_Proxy( 
    AsyncIAdviseSink * This,
    /* [in] */ IMoniker *pmk)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4020],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Begin_RemoteOnRename_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        IMoniker *pmk;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Begin_OnRename_Stub((AsyncIAdviseSink *) pParamStruct->This,pParamStruct->pmk);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Finish_RemoteOnRename_Proxy( 
    AsyncIAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4048],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Finish_RemoteOnRename_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Finish_OnRename_Stub((AsyncIAdviseSink *) pParamStruct->This);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Begin_RemoteOnSave_Proxy( 
    AsyncIAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4070],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Begin_RemoteOnSave_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Begin_OnSave_Stub((AsyncIAdviseSink *) pParamStruct->This);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Finish_RemoteOnSave_Proxy( 
    AsyncIAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4092],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Finish_RemoteOnSave_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Finish_OnSave_Stub((AsyncIAdviseSink *) pParamStruct->This);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Begin_RemoteOnClose_Proxy( 
    AsyncIAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4114],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Begin_RemoteOnClose_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Begin_OnClose_Stub((AsyncIAdviseSink *) pParamStruct->This);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink_Finish_RemoteOnClose_Proxy( 
    AsyncIAdviseSink * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4136],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink_Finish_RemoteOnClose_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink_Finish_OnClose_Stub((AsyncIAdviseSink *) pParamStruct->This);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IAdviseSink2_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IAdviseSink2_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IAdviseSink2_RemoteOnLinkSrcChange_Proxy( 
    IAdviseSink2 * This,
    /* [unique][in] */ IMoniker *pmk)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4158],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IAdviseSink2_RemoteOnLinkSrcChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IAdviseSink2 *This;
        IMoniker *pmk;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IAdviseSink2_OnLinkSrcChange_Stub((IAdviseSink2 *) pParamStruct->This,pParamStruct->pmk);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO AsyncIAdviseSink2_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO AsyncIAdviseSink2_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink2_Begin_RemoteOnLinkSrcChange_Proxy( 
    AsyncIAdviseSink2 * This,
    /* [unique][in] */ IMoniker *pmk)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4186],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink2_Begin_RemoteOnLinkSrcChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink2 *This;
        IMoniker *pmk;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink2_Begin_OnLinkSrcChange_Stub((AsyncIAdviseSink2 *) pParamStruct->This,pParamStruct->pmk);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE AsyncIAdviseSink2_Finish_RemoteOnLinkSrcChange_Proxy( 
    AsyncIAdviseSink2 * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrDcomAsyncClientCall(
                          ( PMIDL_STUB_DESC  )&Object_StubDesc,
                          (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4214],
                          ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
AsyncIAdviseSink2_Finish_RemoteOnLinkSrcChange_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        AsyncIAdviseSink2 *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = AsyncIAdviseSink2_Finish_OnLinkSrcChange_Stub((AsyncIAdviseSink2 *) pParamStruct->This);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IDataObject_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IDataObject_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IDataObject_RemoteGetData_Proxy( 
    IDataObject * This,
    /* [unique][in] */ FORMATETC *pformatetcIn,
    /* [out] */ STGMEDIUM *pRemoteMedium)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4236],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IDataObject_RemoteGetData_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IDataObject *This;
        FORMATETC *pformatetcIn;
        STGMEDIUM *pRemoteMedium;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IDataObject_GetData_Stub(
                                   (IDataObject *) pParamStruct->This,
                                   pParamStruct->pformatetcIn,
                                   pParamStruct->pRemoteMedium);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IDataObject_RemoteGetDataHere_Proxy( 
    IDataObject * This,
    /* [unique][in] */ FORMATETC *pformatetc,
    /* [out][in] */ STGMEDIUM *pRemoteMedium)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4270],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IDataObject_RemoteGetDataHere_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IDataObject *This;
        FORMATETC *pformatetc;
        STGMEDIUM *pRemoteMedium;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IDataObject_GetDataHere_Stub(
                                       (IDataObject *) pParamStruct->This,
                                       pParamStruct->pformatetc,
                                       pParamStruct->pRemoteMedium);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IDataObject_RemoteSetData_Proxy( 
    IDataObject * This,
    /* [unique][in] */ FORMATETC *pformatetc,
    /* [unique][in] */ FLAG_STGMEDIUM *pmedium,
    /* [in] */ BOOL fRelease)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4366],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IDataObject_RemoteSetData_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IDataObject *This;
        FORMATETC *pformatetc;
        FLAG_STGMEDIUM *pmedium;
        BOOL fRelease;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IDataObject_SetData_Stub(
                                   (IDataObject *) pParamStruct->This,
                                   pParamStruct->pformatetc,
                                   pParamStruct->pmedium,
                                   pParamStruct->fRelease);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IConnectionPoint_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IConnectionPoint_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IConnectionPointContainer_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IConnectionPointContainer_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumConnections_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumConnections_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumConnections_RemoteNext_Proxy( 
    IEnumConnections * This,
    /* [in] */ ULONG cConnections,
    /* [length_is][size_is][out] */ CONNECTDATA *rgcd,
    /* [out] */ ULONG *lpcFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4750],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumConnections_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumConnections *This;
        ULONG cConnections;
        CONNECTDATA *rgcd;
        ULONG *lpcFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumConnections_Next_Stub(
                                     (IEnumConnections *) pParamStruct->This,
                                     pParamStruct->cConnections,
                                     pParamStruct->rgcd,
                                     pParamStruct->lpcFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumConnectionPoints_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumConnectionPoints_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumConnectionPoints_RemoteNext_Proxy( 
    IEnumConnectionPoints * This,
    /* [in] */ ULONG cConnections,
    /* [length_is][size_is][out] */ IConnectionPoint **rgpcn,
    /* [out] */ ULONG *lpcFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[4868],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumConnectionPoints_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumConnectionPoints *This;
        ULONG cConnections;
        IConnectionPoint **rgpcn;
        ULONG *lpcFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumConnectionPoints_Next_Stub(
                                          (IEnumConnectionPoints *) pParamStruct->This,
                                          pParamStruct->cConnections,
                                          pParamStruct->rgpcn,
                                          pParamStruct->lpcFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IClassActivator_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IClassActivator_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IFillLockBytes_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IFillLockBytes_ProxyInfo;

/* [call_as] */ HRESULT __stdcall IFillLockBytes_RemoteFillAppend_Proxy( 
    IFillLockBytes * This,
    /* [size_is][in] */ const byte *pv,
    /* [in] */ ULONG cb,
    /* [out] */ ULONG *pcbWritten)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[5038],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IFillLockBytes_RemoteFillAppend_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IFillLockBytes *This;
        const byte *pv;
        ULONG cb;
        ULONG *pcbWritten;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IFillLockBytes_FillAppend_Stub(
                                         (IFillLockBytes *) pParamStruct->This,
                                         pParamStruct->pv,
                                         pParamStruct->cb,
                                         pParamStruct->pcbWritten);
    
}

/* [call_as] */ HRESULT __stdcall IFillLockBytes_RemoteFillAt_Proxy( 
    IFillLockBytes * This,
    /* [in] */ ULARGE_INTEGER ulOffset,
    /* [size_is][in] */ const byte *pv,
    /* [in] */ ULONG cb,
    /* [out] */ ULONG *pcbWritten)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[5078],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IFillLockBytes_RemoteFillAt_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IFillLockBytes *This;
        ULARGE_INTEGER ulOffset;
        const byte *pv;
        ULONG cb;
        ULONG *pcbWritten;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IFillLockBytes_FillAt_Stub(
                                     (IFillLockBytes *) pParamStruct->This,
                                     pParamStruct->ulOffset,
                                     pParamStruct->pv,
                                     pParamStruct->cb,
                                     pParamStruct->pcbWritten);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IProgressNotify_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IProgressNotify_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IBlockingLock_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IBlockingLock_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO ITimeAndNoticeControl_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO ITimeAndNoticeControl_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOplockStorage_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOplockStorage_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO ISurrogate_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO ISurrogate_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IDirectWriterLock_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IDirectWriterLock_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO ISynchronize_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO ISynchronize_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IUrlMon_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IUrlMon_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPipeByte_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPipeByte_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO AsyncIPipeByte_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO AsyncIPipeByte_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPipeLong_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPipeLong_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO AsyncIPipeLong_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO AsyncIPipeLong_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPipeDouble_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPipeDouble_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO AsyncIPipeDouble_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO AsyncIPipeDouble_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IThumbnailExtractor_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IThumbnailExtractor_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IDummyHICONIncluder_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IDummyHICONIncluder_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IProcessInitControl_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IProcessInitControl_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleCache_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleCache_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleCache2_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleCache2_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IOleCache2_RemoteUpdateCache_Proxy( 
    IOleCache2 * This,
    /* [in] */ LPDATAOBJECT pDataObject,
    /* [in] */ DWORD grfUpdf,
    /* [in] */ LONG_PTR pReserved)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[6596],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IOleCache2_RemoteUpdateCache_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IOleCache2 *This;
        LPDATAOBJECT pDataObject;
        DWORD grfUpdf;
        LONG_PTR pReserved;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IOleCache2_UpdateCache_Stub(
                                      (IOleCache2 *) pParamStruct->This,
                                      pParamStruct->pDataObject,
                                      pParamStruct->grfUpdf,
                                      pParamStruct->pReserved);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleCacheControl_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleCacheControl_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IParseDisplayName_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IParseDisplayName_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleContainer_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleContainer_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleClientSite_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleClientSite_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleObject_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleObject_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleWindow_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleWindow_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleLink_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleLink_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleItemContainer_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleItemContainer_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleInPlaceUIWindow_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleInPlaceUIWindow_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleInPlaceActiveObject_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleInPlaceActiveObject_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IOleInPlaceActiveObject_RemoteTranslateAccelerator_Proxy( 
    IOleInPlaceActiveObject * This)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[8270],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IOleInPlaceActiveObject_RemoteTranslateAccelerator_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IOleInPlaceActiveObject *This;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IOleInPlaceActiveObject_TranslateAccelerator_Stub((IOleInPlaceActiveObject *) pParamStruct->This);
    
}

/* [input_sync][call_as] */ HRESULT STDMETHODCALLTYPE IOleInPlaceActiveObject_RemoteResizeBorder_Proxy( 
    IOleInPlaceActiveObject * This,
    /* [in] */ LPCRECT prcBorder,
    /* [in] */ REFIID riid,
    /* [iid_is][unique][in] */ IOleInPlaceUIWindow *pUIWindow,
    /* [in] */ BOOL fFrameWindow)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[8348],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IOleInPlaceActiveObject_RemoteResizeBorder_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IOleInPlaceActiveObject *This;
        LPCRECT prcBorder;
        REFIID riid;
        IOleInPlaceUIWindow *pUIWindow;
        BOOL fFrameWindow;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IOleInPlaceActiveObject_ResizeBorder_Stub(
                                                    (IOleInPlaceActiveObject *) pParamStruct->This,
                                                    pParamStruct->prcBorder,
                                                    pParamStruct->riid,
                                                    pParamStruct->pUIWindow,
                                                    pParamStruct->fFrameWindow);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleInPlaceFrame_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleInPlaceFrame_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleInPlaceObject_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleInPlaceObject_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IOleInPlaceSite_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IOleInPlaceSite_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IContinue_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IContinue_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IViewObject_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IViewObject_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IViewObject_RemoteDraw_Proxy( 
    IViewObject * This,
    /* [in] */ DWORD dwDrawAspect,
    /* [in] */ LONG lindex,
    /* [in] */ ULONG_PTR pvAspect,
    /* [unique][in] */ DVTARGETDEVICE *ptd,
    /* [in] */ ULONG_PTR hdcTargetDev,
    /* [in] */ ULONG_PTR hdcDraw,
    /* [in] */ LPCRECTL lprcBounds,
    /* [unique][in] */ LPCRECTL lprcWBounds,
    /* [in] */ IContinue *pContinue)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[9004],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IViewObject_RemoteDraw_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IViewObject *This;
        DWORD dwDrawAspect;
        LONG lindex;
        ULONG_PTR pvAspect;
        DVTARGETDEVICE *ptd;
        ULONG_PTR hdcTargetDev;
        ULONG_PTR hdcDraw;
        LPCRECTL lprcBounds;
        LPCRECTL lprcWBounds;
        IContinue *pContinue;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IViewObject_Draw_Stub(
                                (IViewObject *) pParamStruct->This,
                                pParamStruct->dwDrawAspect,
                                pParamStruct->lindex,
                                pParamStruct->pvAspect,
                                pParamStruct->ptd,
                                pParamStruct->hdcTargetDev,
                                pParamStruct->hdcDraw,
                                pParamStruct->lprcBounds,
                                pParamStruct->lprcWBounds,
                                pParamStruct->pContinue);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IViewObject_RemoteGetColorSet_Proxy( 
    IViewObject * This,
    /* [in] */ DWORD dwDrawAspect,
    /* [in] */ LONG lindex,
    /* [in] */ ULONG_PTR pvAspect,
    /* [unique][in] */ DVTARGETDEVICE *ptd,
    /* [in] */ ULONG_PTR hicTargetDev,
    /* [out] */ LOGPALETTE **ppColorSet)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[9080],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IViewObject_RemoteGetColorSet_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IViewObject *This;
        DWORD dwDrawAspect;
        LONG lindex;
        ULONG_PTR pvAspect;
        DVTARGETDEVICE *ptd;
        ULONG_PTR hicTargetDev;
        LOGPALETTE **ppColorSet;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IViewObject_GetColorSet_Stub(
                                       (IViewObject *) pParamStruct->This,
                                       pParamStruct->dwDrawAspect,
                                       pParamStruct->lindex,
                                       pParamStruct->pvAspect,
                                       pParamStruct->ptd,
                                       pParamStruct->hicTargetDev,
                                       pParamStruct->ppColorSet);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IViewObject_RemoteFreeze_Proxy( 
    IViewObject * This,
    /* [in] */ DWORD dwDrawAspect,
    /* [in] */ LONG lindex,
    /* [in] */ ULONG_PTR pvAspect,
    /* [out] */ DWORD *pdwFreeze)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[9138],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IViewObject_RemoteFreeze_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IViewObject *This;
        DWORD dwDrawAspect;
        LONG lindex;
        ULONG_PTR pvAspect;
        DWORD *pdwFreeze;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IViewObject_Freeze_Stub(
                                  (IViewObject *) pParamStruct->This,
                                  pParamStruct->dwDrawAspect,
                                  pParamStruct->lindex,
                                  pParamStruct->pvAspect,
                                  pParamStruct->pdwFreeze);
    
}

/* [call_as] */ HRESULT STDMETHODCALLTYPE IViewObject_RemoteGetAdvise_Proxy( 
    IViewObject * This,
    /* [out] */ DWORD *pAspects,
    /* [out] */ DWORD *pAdvf,
    /* [out] */ IAdviseSink **ppAdvSink)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[9252],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IViewObject_RemoteGetAdvise_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IViewObject *This;
        DWORD *pAspects;
        DWORD *pAdvf;
        IAdviseSink **ppAdvSink;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IViewObject_GetAdvise_Stub(
                                     (IViewObject *) pParamStruct->This,
                                     pParamStruct->pAspects,
                                     pParamStruct->pAdvf,
                                     pParamStruct->ppAdvSink);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IViewObject2_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IViewObject2_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IDropTarget_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IDropTarget_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumOLEVERB_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumOLEVERB_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumOLEVERB_RemoteNext_Proxy( 
    IEnumOLEVERB * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ LPOLEVERB rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[9492],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumOLEVERB_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumOLEVERB *This;
        ULONG celt;
        LPOLEVERB rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumOLEVERB_Next_Stub(
                                 (IEnumOLEVERB *) pParamStruct->This,
                                 pParamStruct->celt,
                                 pParamStruct->rgelt,
                                 pParamStruct->pceltFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumContextProps_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumContextProps_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IRemUnknown_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IRemUnknown_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IRemUnknown2_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IRemUnknown2_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IRemoteQI_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IRemoteQI_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO ISystemActivator_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO ISystemActivator_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IActivationStageInfo_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IActivationStageInfo_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IActivationAgentInfo_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IActivationAgentInfo_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO ILocalSystemActivator_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO ILocalSystemActivator_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO ISCMLocalActivator_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO ISCMLocalActivator_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IInterfaceFromWindowProp_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IInterfaceFromWindowProp_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IRemUnknownN_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IRemUnknownN_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IRundown_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IRundown_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IDLLHost_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IDLLHost_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IDocfileAsyncConnectionPoint_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IDocfileAsyncConnectionPoint_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IFillInfo_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IFillInfo_ProxyInfo;


static const EXPR_EVAL ExprEvalRoutines[];
static const USER_MARSHAL_ROUTINE_QUADRUPLE UserMarshalRoutines[ WIRE_MARSHAL_TABLE_SIZE ];

#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
#endif

#if !(TARGET_IS_NT50_OR_LATER)
#error You need a Windows 2000 or later to run this stub because it uses these features:
#error   [async_uuid] attribute.
#error However, your C/C++ compilation flags indicate you intend to run this app on earlier systems.
#error This app will die there with the RPC_X_WRONG_STUB_VERSION error.
#endif


static const MIDL_PROC_FORMAT_STRING __MIDL_ProcFormatString =
    {
        0,
        {

	/* Procedure RemoteCreateInstance */

			0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/*  2 */	NdrFcLong( 0x0 ),	/* 0 */
/*  6 */	NdrFcShort( 0x3 ),	/* 3 */
/*  8 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10 */	NdrFcShort( 0x44 ),	/* 68 */
/* 12 */	NdrFcShort( 0x8 ),	/* 8 */
/* 14 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter riid */

/* 16 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 18 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 20 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppvObject */

/* 22 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 24 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 26 */	NdrFcShort( 0x18 ),	/* Type Offset=24 */

	/* Return value */

/* 28 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 30 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 32 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteLockServer */

/* 34 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 36 */	NdrFcLong( 0x0 ),	/* 0 */
/* 40 */	NdrFcShort( 0x4 ),	/* 4 */
/* 42 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 44 */	NdrFcShort( 0x8 ),	/* 8 */
/* 46 */	NdrFcShort( 0x8 ),	/* 8 */
/* 48 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fLock */

/* 50 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 52 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 54 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 56 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 58 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 60 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 62 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 64 */	NdrFcLong( 0x0 ),	/* 0 */
/* 68 */	NdrFcShort( 0x3 ),	/* 3 */
/* 70 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 72 */	NdrFcShort( 0x8 ),	/* 8 */
/* 74 */	NdrFcShort( 0x24 ),	/* 36 */
/* 76 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 78 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 80 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 82 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 84 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 86 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 88 */	NdrFcShort( 0x38 ),	/* Type Offset=56 */

	/* Parameter pceltFetched */

/* 90 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 92 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 94 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 96 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 98 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 100 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 102 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 104 */	NdrFcLong( 0x0 ),	/* 0 */
/* 108 */	NdrFcShort( 0x4 ),	/* 4 */
/* 110 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 112 */	NdrFcShort( 0x8 ),	/* 8 */
/* 114 */	NdrFcShort( 0x8 ),	/* 8 */
/* 116 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 118 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 120 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 122 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 124 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 126 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 128 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 130 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 132 */	NdrFcLong( 0x0 ),	/* 0 */
/* 136 */	NdrFcShort( 0x5 ),	/* 5 */
/* 138 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 140 */	NdrFcShort( 0x0 ),	/* 0 */
/* 142 */	NdrFcShort( 0x8 ),	/* 8 */
/* 144 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 146 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 148 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 150 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 152 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 154 */	NdrFcLong( 0x0 ),	/* 0 */
/* 158 */	NdrFcShort( 0x6 ),	/* 6 */
/* 160 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 162 */	NdrFcShort( 0x0 ),	/* 0 */
/* 164 */	NdrFcShort( 0x8 ),	/* 8 */
/* 166 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 168 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 170 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 172 */	NdrFcShort( 0x4e ),	/* Type Offset=78 */

	/* Return value */

/* 174 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 176 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 178 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RegisterObjectBound */

/* 180 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 182 */	NdrFcLong( 0x0 ),	/* 0 */
/* 186 */	NdrFcShort( 0x3 ),	/* 3 */
/* 188 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 190 */	NdrFcShort( 0x0 ),	/* 0 */
/* 192 */	NdrFcShort( 0x8 ),	/* 8 */
/* 194 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter punk */

/* 196 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 198 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 200 */	NdrFcShort( 0x64 ),	/* Type Offset=100 */

	/* Return value */

/* 202 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 204 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 206 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RevokeObjectBound */

/* 208 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 210 */	NdrFcLong( 0x0 ),	/* 0 */
/* 214 */	NdrFcShort( 0x4 ),	/* 4 */
/* 216 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 218 */	NdrFcShort( 0x0 ),	/* 0 */
/* 220 */	NdrFcShort( 0x8 ),	/* 8 */
/* 222 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter punk */

/* 224 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 226 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 228 */	NdrFcShort( 0x76 ),	/* Type Offset=118 */

	/* Return value */

/* 230 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 232 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 234 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ReleaseBoundObjects */

/* 236 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 238 */	NdrFcLong( 0x0 ),	/* 0 */
/* 242 */	NdrFcShort( 0x5 ),	/* 5 */
/* 244 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 246 */	NdrFcShort( 0x0 ),	/* 0 */
/* 248 */	NdrFcShort( 0x8 ),	/* 8 */
/* 250 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 252 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 254 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 256 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteSetBindOptions */

/* 258 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 260 */	NdrFcLong( 0x0 ),	/* 0 */
/* 264 */	NdrFcShort( 0x6 ),	/* 6 */
/* 266 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 268 */	NdrFcShort( 0x0 ),	/* 0 */
/* 270 */	NdrFcShort( 0x8 ),	/* 8 */
/* 272 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pbindopts */

/* 274 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 276 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 278 */	NdrFcShort( 0x11c ),	/* Type Offset=284 */

	/* Return value */

/* 280 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 282 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 284 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteGetBindOptions */

/* 286 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 288 */	NdrFcLong( 0x0 ),	/* 0 */
/* 292 */	NdrFcShort( 0x7 ),	/* 7 */
/* 294 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 296 */	NdrFcShort( 0x0 ),	/* 0 */
/* 298 */	NdrFcShort( 0x8 ),	/* 8 */
/* 300 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pbindopts */

/* 302 */	NdrFcShort( 0x11b ),	/* Flags:  must size, must free, in, out, simple ref, */
/* 304 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 306 */	NdrFcShort( 0x11c ),	/* Type Offset=284 */

	/* Return value */

/* 308 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 310 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 312 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetRunningObjectTable */

/* 314 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 316 */	NdrFcLong( 0x0 ),	/* 0 */
/* 320 */	NdrFcShort( 0x8 ),	/* 8 */
/* 322 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 324 */	NdrFcShort( 0x0 ),	/* 0 */
/* 326 */	NdrFcShort( 0x8 ),	/* 8 */
/* 328 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter pprot */

/* 330 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 332 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 334 */	NdrFcShort( 0x13a ),	/* Type Offset=314 */

	/* Return value */

/* 336 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 338 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 340 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RegisterObjectParam */

/* 342 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 344 */	NdrFcLong( 0x0 ),	/* 0 */
/* 348 */	NdrFcShort( 0x9 ),	/* 9 */
/* 350 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 352 */	NdrFcShort( 0x0 ),	/* 0 */
/* 354 */	NdrFcShort( 0x8 ),	/* 8 */
/* 356 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pszKey */

/* 358 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 360 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 362 */	NdrFcShort( 0x152 ),	/* Type Offset=338 */

	/* Parameter punk */

/* 364 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 366 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 368 */	NdrFcShort( 0x154 ),	/* Type Offset=340 */

	/* Return value */

/* 370 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 372 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 374 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetObjectParam */

/* 376 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 378 */	NdrFcLong( 0x0 ),	/* 0 */
/* 382 */	NdrFcShort( 0xa ),	/* 10 */
/* 384 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 386 */	NdrFcShort( 0x0 ),	/* 0 */
/* 388 */	NdrFcShort( 0x8 ),	/* 8 */
/* 390 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pszKey */

/* 392 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 394 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 396 */	NdrFcShort( 0x168 ),	/* Type Offset=360 */

	/* Parameter ppunk */

/* 398 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 400 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 402 */	NdrFcShort( 0x16a ),	/* Type Offset=362 */

	/* Return value */

/* 404 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 406 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 408 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumObjectParam */

/* 410 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 412 */	NdrFcLong( 0x0 ),	/* 0 */
/* 416 */	NdrFcShort( 0xb ),	/* 11 */
/* 418 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 420 */	NdrFcShort( 0x0 ),	/* 0 */
/* 422 */	NdrFcShort( 0x8 ),	/* 8 */
/* 424 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 426 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 428 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 430 */	NdrFcShort( 0x180 ),	/* Type Offset=384 */

	/* Return value */

/* 432 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 434 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 436 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RevokeObjectParam */

/* 438 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 440 */	NdrFcLong( 0x0 ),	/* 0 */
/* 444 */	NdrFcShort( 0xc ),	/* 12 */
/* 446 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 448 */	NdrFcShort( 0x0 ),	/* 0 */
/* 450 */	NdrFcShort( 0x8 ),	/* 8 */
/* 452 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pszKey */

/* 454 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 456 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 458 */	NdrFcShort( 0x198 ),	/* Type Offset=408 */

	/* Return value */

/* 460 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 462 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 464 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 466 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 468 */	NdrFcLong( 0x0 ),	/* 0 */
/* 472 */	NdrFcShort( 0x3 ),	/* 3 */
/* 474 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 476 */	NdrFcShort( 0x8 ),	/* 8 */
/* 478 */	NdrFcShort( 0x24 ),	/* 36 */
/* 480 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 482 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 484 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 486 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 488 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 490 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 492 */	NdrFcShort( 0x1b0 ),	/* Type Offset=432 */

	/* Parameter pceltFetched */

/* 494 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 496 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 498 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 500 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 502 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 504 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 506 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 508 */	NdrFcLong( 0x0 ),	/* 0 */
/* 512 */	NdrFcShort( 0x4 ),	/* 4 */
/* 514 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 516 */	NdrFcShort( 0x8 ),	/* 8 */
/* 518 */	NdrFcShort( 0x8 ),	/* 8 */
/* 520 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 522 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 524 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 526 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 528 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 530 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 532 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 534 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 536 */	NdrFcLong( 0x0 ),	/* 0 */
/* 540 */	NdrFcShort( 0x5 ),	/* 5 */
/* 542 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 544 */	NdrFcShort( 0x0 ),	/* 0 */
/* 546 */	NdrFcShort( 0x8 ),	/* 8 */
/* 548 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 550 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 552 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 554 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 556 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 558 */	NdrFcLong( 0x0 ),	/* 0 */
/* 562 */	NdrFcShort( 0x6 ),	/* 6 */
/* 564 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 566 */	NdrFcShort( 0x0 ),	/* 0 */
/* 568 */	NdrFcShort( 0x8 ),	/* 8 */
/* 570 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 572 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 574 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 576 */	NdrFcShort( 0x1c6 ),	/* Type Offset=454 */

	/* Return value */

/* 578 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 580 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 582 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetRunningClass */

/* 584 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 586 */	NdrFcLong( 0x0 ),	/* 0 */
/* 590 */	NdrFcShort( 0x3 ),	/* 3 */
/* 592 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 594 */	NdrFcShort( 0x0 ),	/* 0 */
/* 596 */	NdrFcShort( 0x4c ),	/* 76 */
/* 598 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter lpClsid */

/* 600 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 602 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 604 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Return value */

/* 606 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 608 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 610 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Run */

/* 612 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 614 */	NdrFcLong( 0x0 ),	/* 0 */
/* 618 */	NdrFcShort( 0x4 ),	/* 4 */
/* 620 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 622 */	NdrFcShort( 0x0 ),	/* 0 */
/* 624 */	NdrFcShort( 0x8 ),	/* 8 */
/* 626 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pbc */

/* 628 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 630 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 632 */	NdrFcShort( 0x1e0 ),	/* Type Offset=480 */

	/* Return value */

/* 634 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 636 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 638 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteIsRunning */

/* 640 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 642 */	NdrFcLong( 0x0 ),	/* 0 */
/* 646 */	NdrFcShort( 0x5 ),	/* 5 */
/* 648 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 650 */	NdrFcShort( 0x0 ),	/* 0 */
/* 652 */	NdrFcShort( 0x8 ),	/* 8 */
/* 654 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 656 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 658 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 660 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure LockRunning */

/* 662 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 664 */	NdrFcLong( 0x0 ),	/* 0 */
/* 668 */	NdrFcShort( 0x6 ),	/* 6 */
/* 670 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 672 */	NdrFcShort( 0x10 ),	/* 16 */
/* 674 */	NdrFcShort( 0x8 ),	/* 8 */
/* 676 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter fLock */

/* 678 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 680 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 682 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter fLastUnlockCloses */

/* 684 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 686 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 688 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 690 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 692 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 694 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetContainedObject */

/* 696 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 698 */	NdrFcLong( 0x0 ),	/* 0 */
/* 702 */	NdrFcShort( 0x7 ),	/* 7 */
/* 704 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 706 */	NdrFcShort( 0x8 ),	/* 8 */
/* 708 */	NdrFcShort( 0x8 ),	/* 8 */
/* 710 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fContained */

/* 712 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 714 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 716 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 718 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 720 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 722 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Register */

/* 724 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 726 */	NdrFcLong( 0x0 ),	/* 0 */
/* 730 */	NdrFcShort( 0x3 ),	/* 3 */
/* 732 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 734 */	NdrFcShort( 0x8 ),	/* 8 */
/* 736 */	NdrFcShort( 0x24 ),	/* 36 */
/* 738 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter grfFlags */

/* 740 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 742 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 744 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter punkObject */

/* 746 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 748 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 750 */	NdrFcShort( 0x1f2 ),	/* Type Offset=498 */

	/* Parameter pmkObjectName */

/* 752 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 754 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 756 */	NdrFcShort( 0x204 ),	/* Type Offset=516 */

	/* Parameter pdwRegister */

/* 758 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 760 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 762 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 764 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 766 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 768 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Revoke */

/* 770 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 772 */	NdrFcLong( 0x0 ),	/* 0 */
/* 776 */	NdrFcShort( 0x4 ),	/* 4 */
/* 778 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 780 */	NdrFcShort( 0x8 ),	/* 8 */
/* 782 */	NdrFcShort( 0x8 ),	/* 8 */
/* 784 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwRegister */

/* 786 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 788 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 790 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 792 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 794 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 796 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsRunning */

/* 798 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 800 */	NdrFcLong( 0x0 ),	/* 0 */
/* 804 */	NdrFcShort( 0x5 ),	/* 5 */
/* 806 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 808 */	NdrFcShort( 0x0 ),	/* 0 */
/* 810 */	NdrFcShort( 0x8 ),	/* 8 */
/* 812 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pmkObjectName */

/* 814 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 816 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 818 */	NdrFcShort( 0x21a ),	/* Type Offset=538 */

	/* Return value */

/* 820 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 822 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 824 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetObject */

/* 826 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 828 */	NdrFcLong( 0x0 ),	/* 0 */
/* 832 */	NdrFcShort( 0x6 ),	/* 6 */
/* 834 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 836 */	NdrFcShort( 0x0 ),	/* 0 */
/* 838 */	NdrFcShort( 0x8 ),	/* 8 */
/* 840 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pmkObjectName */

/* 842 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 844 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 846 */	NdrFcShort( 0x22c ),	/* Type Offset=556 */

	/* Parameter ppunkObject */

/* 848 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 850 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 852 */	NdrFcShort( 0x23e ),	/* Type Offset=574 */

	/* Return value */

/* 854 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 856 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 858 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure NoteChangeTime */

/* 860 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 862 */	NdrFcLong( 0x0 ),	/* 0 */
/* 866 */	NdrFcShort( 0x7 ),	/* 7 */
/* 868 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 870 */	NdrFcShort( 0x34 ),	/* 52 */
/* 872 */	NdrFcShort( 0x8 ),	/* 8 */
/* 874 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter dwRegister */

/* 876 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 878 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 880 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pfiletime */

/* 882 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 884 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 886 */	NdrFcShort( 0x258 ),	/* Type Offset=600 */

	/* Return value */

/* 888 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 890 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 892 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetTimeOfLastChange */

/* 894 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 896 */	NdrFcLong( 0x0 ),	/* 0 */
/* 900 */	NdrFcShort( 0x8 ),	/* 8 */
/* 902 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 904 */	NdrFcShort( 0x0 ),	/* 0 */
/* 906 */	NdrFcShort( 0x34 ),	/* 52 */
/* 908 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pmkObjectName */

/* 910 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 912 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 914 */	NdrFcShort( 0x260 ),	/* Type Offset=608 */

	/* Parameter pfiletime */

/* 916 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 918 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 920 */	NdrFcShort( 0x258 ),	/* Type Offset=600 */

	/* Return value */

/* 922 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 924 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 926 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumRunning */

/* 928 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 930 */	NdrFcLong( 0x0 ),	/* 0 */
/* 934 */	NdrFcShort( 0x9 ),	/* 9 */
/* 936 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 938 */	NdrFcShort( 0x0 ),	/* 0 */
/* 940 */	NdrFcShort( 0x8 ),	/* 8 */
/* 942 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenumMoniker */

/* 944 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 946 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 948 */	NdrFcShort( 0x276 ),	/* Type Offset=630 */

	/* Return value */

/* 950 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 952 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 954 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetClassID */

/* 956 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 958 */	NdrFcLong( 0x0 ),	/* 0 */
/* 962 */	NdrFcShort( 0x3 ),	/* 3 */
/* 964 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 966 */	NdrFcShort( 0x0 ),	/* 0 */
/* 968 */	NdrFcShort( 0x4c ),	/* 76 */
/* 970 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pClassID */

/* 972 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 974 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 976 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Return value */

/* 978 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 980 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 982 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsDirty */

/* 984 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 986 */	NdrFcLong( 0x0 ),	/* 0 */
/* 990 */	NdrFcShort( 0x4 ),	/* 4 */
/* 992 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 994 */	NdrFcShort( 0x0 ),	/* 0 */
/* 996 */	NdrFcShort( 0x8 ),	/* 8 */
/* 998 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 1000 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1002 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1004 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Load */

/* 1006 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1008 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1012 */	NdrFcShort( 0x5 ),	/* 5 */
/* 1014 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1016 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1018 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1020 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pStm */

/* 1022 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1024 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1026 */	NdrFcShort( 0x290 ),	/* Type Offset=656 */

	/* Return value */

/* 1028 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1030 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1032 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Save */

/* 1034 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1036 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1040 */	NdrFcShort( 0x6 ),	/* 6 */
/* 1042 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1044 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1046 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1048 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pStm */

/* 1050 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1052 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1054 */	NdrFcShort( 0x2a2 ),	/* Type Offset=674 */

	/* Parameter fClearDirty */

/* 1056 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1058 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1060 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 1062 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1064 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1066 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetSizeMax */

/* 1068 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1070 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1074 */	NdrFcShort( 0x7 ),	/* 7 */
/* 1076 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1078 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1080 */	NdrFcShort( 0x34 ),	/* 52 */
/* 1082 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pcbSize */

/* 1084 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 1086 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1088 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Return value */

/* 1090 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1092 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1094 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteBindToObject */

/* 1096 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1098 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1102 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1104 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 1106 */	NdrFcShort( 0x44 ),	/* 68 */
/* 1108 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1110 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pbc */

/* 1112 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1114 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1116 */	NdrFcShort( 0x2be ),	/* Type Offset=702 */

	/* Parameter pmkToLeft */

/* 1118 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1120 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1122 */	NdrFcShort( 0x2d0 ),	/* Type Offset=720 */

	/* Parameter riidResult */

/* 1124 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 1126 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1128 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppvResult */

/* 1130 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1132 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1134 */	NdrFcShort( 0x2e6 ),	/* Type Offset=742 */

	/* Return value */

/* 1136 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1138 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1140 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteBindToStorage */

/* 1142 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1144 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1148 */	NdrFcShort( 0x9 ),	/* 9 */
/* 1150 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 1152 */	NdrFcShort( 0x44 ),	/* 68 */
/* 1154 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1156 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pbc */

/* 1158 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1160 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1162 */	NdrFcShort( 0x2f0 ),	/* Type Offset=752 */

	/* Parameter pmkToLeft */

/* 1164 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1166 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1168 */	NdrFcShort( 0x302 ),	/* Type Offset=770 */

	/* Parameter riid */

/* 1170 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 1172 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1174 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppvObj */

/* 1176 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1178 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1180 */	NdrFcShort( 0x318 ),	/* Type Offset=792 */

	/* Return value */

/* 1182 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1184 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1186 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reduce */

/* 1188 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1190 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1194 */	NdrFcShort( 0xa ),	/* 10 */
/* 1196 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 1198 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1200 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1202 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pbc */

/* 1204 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1206 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1208 */	NdrFcShort( 0x322 ),	/* Type Offset=802 */

	/* Parameter dwReduceHowFar */

/* 1210 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1212 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1214 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppmkToLeft */

/* 1216 */	NdrFcShort( 0x201b ),	/* Flags:  must size, must free, in, out, srv alloc size=8 */
/* 1218 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1220 */	NdrFcShort( 0x334 ),	/* Type Offset=820 */

	/* Parameter ppmkReduced */

/* 1222 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1224 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1226 */	NdrFcShort( 0x34a ),	/* Type Offset=842 */

	/* Return value */

/* 1228 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1230 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1232 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ComposeWith */

/* 1234 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1236 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1240 */	NdrFcShort( 0xb ),	/* 11 */
/* 1242 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1244 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1246 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1248 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pmkRight */

/* 1250 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1252 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1254 */	NdrFcShort( 0x360 ),	/* Type Offset=864 */

	/* Parameter fOnlyIfNotGeneric */

/* 1256 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1258 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1260 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppmkComposite */

/* 1262 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1264 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1266 */	NdrFcShort( 0x372 ),	/* Type Offset=882 */

	/* Return value */

/* 1268 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1270 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1272 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Enum */

/* 1274 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1276 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1280 */	NdrFcShort( 0xc ),	/* 12 */
/* 1282 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1284 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1286 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1288 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter fForward */

/* 1290 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1292 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1294 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppenumMoniker */

/* 1296 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1298 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1300 */	NdrFcShort( 0x388 ),	/* Type Offset=904 */

	/* Return value */

/* 1302 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1304 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1306 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsEqual */

/* 1308 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1310 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1314 */	NdrFcShort( 0xd ),	/* 13 */
/* 1316 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1318 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1320 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1322 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pmkOtherMoniker */

/* 1324 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1326 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1328 */	NdrFcShort( 0x39e ),	/* Type Offset=926 */

	/* Return value */

/* 1330 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1332 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1334 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Hash */

/* 1336 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1338 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1342 */	NdrFcShort( 0xe ),	/* 14 */
/* 1344 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1346 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1348 */	NdrFcShort( 0x24 ),	/* 36 */
/* 1350 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pdwHash */

/* 1352 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 1354 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1356 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 1358 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1360 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1362 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsRunning */

/* 1364 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1366 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1370 */	NdrFcShort( 0xf ),	/* 15 */
/* 1372 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1374 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1376 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1378 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pbc */

/* 1380 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1382 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1384 */	NdrFcShort( 0x3b4 ),	/* Type Offset=948 */

	/* Parameter pmkToLeft */

/* 1386 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1388 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1390 */	NdrFcShort( 0x3c6 ),	/* Type Offset=966 */

	/* Parameter pmkNewlyRunning */

/* 1392 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1394 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1396 */	NdrFcShort( 0x3d8 ),	/* Type Offset=984 */

	/* Return value */

/* 1398 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1400 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1402 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetTimeOfLastChange */

/* 1404 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1406 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1410 */	NdrFcShort( 0x10 ),	/* 16 */
/* 1412 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1414 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1416 */	NdrFcShort( 0x34 ),	/* 52 */
/* 1418 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pbc */

/* 1420 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1422 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1424 */	NdrFcShort( 0x3ea ),	/* Type Offset=1002 */

	/* Parameter pmkToLeft */

/* 1426 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1428 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1430 */	NdrFcShort( 0x3fc ),	/* Type Offset=1020 */

	/* Parameter pFileTime */

/* 1432 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 1434 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1436 */	NdrFcShort( 0x258 ),	/* Type Offset=600 */

	/* Return value */

/* 1438 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1440 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1442 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Inverse */

/* 1444 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1446 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1450 */	NdrFcShort( 0x11 ),	/* 17 */
/* 1452 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1454 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1456 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1458 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppmk */

/* 1460 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1462 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1464 */	NdrFcShort( 0x412 ),	/* Type Offset=1042 */

	/* Return value */

/* 1466 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1468 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1470 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure CommonPrefixWith */

/* 1472 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1474 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1478 */	NdrFcShort( 0x12 ),	/* 18 */
/* 1480 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1482 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1484 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1486 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pmkOther */

/* 1488 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1490 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1492 */	NdrFcShort( 0x428 ),	/* Type Offset=1064 */

	/* Parameter ppmkPrefix */

/* 1494 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1496 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1498 */	NdrFcShort( 0x43a ),	/* Type Offset=1082 */

	/* Return value */

/* 1500 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1502 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1504 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RelativePathTo */

/* 1506 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1508 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1512 */	NdrFcShort( 0x13 ),	/* 19 */
/* 1514 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1516 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1518 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1520 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pmkOther */

/* 1522 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1524 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1526 */	NdrFcShort( 0x450 ),	/* Type Offset=1104 */

	/* Parameter ppmkRelPath */

/* 1528 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1530 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1532 */	NdrFcShort( 0x462 ),	/* Type Offset=1122 */

	/* Return value */

/* 1534 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1536 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1538 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetDisplayName */

/* 1540 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1542 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1546 */	NdrFcShort( 0x14 ),	/* 20 */
/* 1548 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1550 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1552 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1554 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pbc */

/* 1556 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1558 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1560 */	NdrFcShort( 0x478 ),	/* Type Offset=1144 */

	/* Parameter pmkToLeft */

/* 1562 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1564 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1566 */	NdrFcShort( 0x48a ),	/* Type Offset=1162 */

	/* Parameter ppszDisplayName */

/* 1568 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 1570 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1572 */	NdrFcShort( 0x49c ),	/* Type Offset=1180 */

	/* Return value */

/* 1574 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1576 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1578 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ParseDisplayName */

/* 1580 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1582 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1586 */	NdrFcShort( 0x15 ),	/* 21 */
/* 1588 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 1590 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1592 */	NdrFcShort( 0x24 ),	/* 36 */
/* 1594 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x6,		/* 6 */

	/* Parameter pbc */

/* 1596 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1598 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1600 */	NdrFcShort( 0x4a4 ),	/* Type Offset=1188 */

	/* Parameter pmkToLeft */

/* 1602 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1604 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1606 */	NdrFcShort( 0x4b6 ),	/* Type Offset=1206 */

	/* Parameter pszDisplayName */

/* 1608 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 1610 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1612 */	NdrFcShort( 0x4ca ),	/* Type Offset=1226 */

	/* Parameter pchEaten */

/* 1614 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 1616 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1618 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppmkOut */

/* 1620 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1622 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1624 */	NdrFcShort( 0x4d0 ),	/* Type Offset=1232 */

	/* Return value */

/* 1626 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1628 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 1630 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsSystemMoniker */

/* 1632 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1634 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1638 */	NdrFcShort( 0x16 ),	/* 22 */
/* 1640 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1642 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1644 */	NdrFcShort( 0x24 ),	/* 36 */
/* 1646 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pdwMksys */

/* 1648 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 1650 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1652 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 1654 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1656 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1658 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetComparisonData */

/* 1660 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1662 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1666 */	NdrFcShort( 0x3 ),	/* 3 */
/* 1668 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1670 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1672 */	NdrFcShort( 0x24 ),	/* 36 */
/* 1674 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter pbData */

/* 1676 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 1678 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1680 */	NdrFcShort( 0x4ee ),	/* Type Offset=1262 */

	/* Parameter cbMax */

/* 1682 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1684 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1686 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcbData */

/* 1688 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 1690 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1692 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 1694 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1696 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1698 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 1700 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1702 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1706 */	NdrFcShort( 0x3 ),	/* 3 */
/* 1708 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1710 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1712 */	NdrFcShort( 0x24 ),	/* 36 */
/* 1714 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 1716 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1718 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1720 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 1722 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 1724 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1726 */	NdrFcShort( 0x500 ),	/* Type Offset=1280 */

	/* Parameter pceltFetched */

/* 1728 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 1730 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1732 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 1734 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1736 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1738 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 1740 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1742 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1746 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1748 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1750 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1752 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1754 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 1756 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1758 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1760 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 1762 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1764 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1766 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 1768 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1770 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1774 */	NdrFcShort( 0x5 ),	/* 5 */
/* 1776 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1778 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1780 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1782 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 1784 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1786 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1788 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 1790 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1792 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1796 */	NdrFcShort( 0x6 ),	/* 6 */
/* 1798 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1800 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1802 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1804 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 1806 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 1808 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1810 */	NdrFcShort( 0x526 ),	/* Type Offset=1318 */

	/* Return value */

/* 1812 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1814 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1816 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteRead */

/* 1818 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1820 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1824 */	NdrFcShort( 0x3 ),	/* 3 */
/* 1826 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1828 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1830 */	NdrFcShort( 0x24 ),	/* 36 */
/* 1832 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter pv */

/* 1834 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 1836 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1838 */	NdrFcShort( 0x540 ),	/* Type Offset=1344 */

	/* Parameter cb */

/* 1840 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1842 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1844 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcbRead */

/* 1846 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 1848 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1850 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 1852 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1854 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1856 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteWrite */

/* 1858 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1860 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1864 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1866 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1868 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1870 */	NdrFcShort( 0x24 ),	/* 36 */
/* 1872 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pv */

/* 1874 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 1876 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1878 */	NdrFcShort( 0x556 ),	/* Type Offset=1366 */

	/* Parameter cb */

/* 1880 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1882 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1884 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcbWritten */

/* 1886 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 1888 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1890 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 1892 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1894 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1896 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteSeek */

/* 1898 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1900 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1904 */	NdrFcShort( 0x5 ),	/* 5 */
/* 1906 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 1908 */	NdrFcShort( 0x20 ),	/* 32 */
/* 1910 */	NdrFcShort( 0x34 ),	/* 52 */
/* 1912 */	0x4,		/* Oi2 Flags:  has return, */
			0x4,		/* 4 */

	/* Parameter dlibMove */

/* 1914 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 1916 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1918 */	NdrFcShort( 0x564 ),	/* Type Offset=1380 */

	/* Parameter dwOrigin */

/* 1920 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 1922 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1924 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter plibNewPosition */

/* 1926 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 1928 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1930 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Return value */

/* 1932 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1934 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1936 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetSize */

/* 1938 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1940 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1944 */	NdrFcShort( 0x6 ),	/* 6 */
/* 1946 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1948 */	NdrFcShort( 0x18 ),	/* 24 */
/* 1950 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1952 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter libNewSize */

/* 1954 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 1956 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1958 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Return value */

/* 1960 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 1962 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1964 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteCopyTo */

/* 1966 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 1968 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1972 */	NdrFcShort( 0x7 ),	/* 7 */
/* 1974 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 1976 */	NdrFcShort( 0x18 ),	/* 24 */
/* 1978 */	NdrFcShort( 0x60 ),	/* 96 */
/* 1980 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pstm */

/* 1982 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 1984 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1986 */	NdrFcShort( 0x56e ),	/* Type Offset=1390 */

	/* Parameter cb */

/* 1988 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 1990 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1992 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter pcbRead */

/* 1994 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 1996 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1998 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter pcbWritten */

/* 2000 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 2002 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2004 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Return value */

/* 2006 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2008 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2010 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Commit */

/* 2012 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2014 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2018 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2020 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2022 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2024 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2026 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter grfCommitFlags */

/* 2028 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2030 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2032 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2034 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2036 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2038 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Revert */

/* 2040 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2042 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2046 */	NdrFcShort( 0x9 ),	/* 9 */
/* 2048 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2050 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2052 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2054 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 2056 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2058 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2060 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure LockRegion */

/* 2062 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2064 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2068 */	NdrFcShort( 0xa ),	/* 10 */
/* 2070 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 2072 */	NdrFcShort( 0x38 ),	/* 56 */
/* 2074 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2076 */	0x4,		/* Oi2 Flags:  has return, */
			0x4,		/* 4 */

	/* Parameter libOffset */

/* 2078 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 2080 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2082 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter cb */

/* 2084 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 2086 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2088 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter dwLockType */

/* 2090 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2092 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2094 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2096 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2098 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2100 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure UnlockRegion */

/* 2102 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2104 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2108 */	NdrFcShort( 0xb ),	/* 11 */
/* 2110 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 2112 */	NdrFcShort( 0x38 ),	/* 56 */
/* 2114 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2116 */	0x4,		/* Oi2 Flags:  has return, */
			0x4,		/* 4 */

	/* Parameter libOffset */

/* 2118 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 2120 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2122 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter cb */

/* 2124 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 2126 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2128 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter dwLockType */

/* 2130 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2132 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2134 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2136 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2138 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2140 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Stat */

/* 2142 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2144 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2148 */	NdrFcShort( 0xc ),	/* 12 */
/* 2150 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2152 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2154 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2156 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter pstatstg */

/* 2158 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 2160 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2162 */	NdrFcShort( 0x58c ),	/* Type Offset=1420 */

	/* Parameter grfStatFlag */

/* 2164 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2166 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2168 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2170 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2172 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2174 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 2176 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2178 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2182 */	NdrFcShort( 0xd ),	/* 13 */
/* 2184 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2186 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2188 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2190 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppstm */

/* 2192 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 2194 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2196 */	NdrFcShort( 0x5b8 ),	/* Type Offset=1464 */

	/* Return value */

/* 2198 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2200 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2202 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 2204 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2206 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2210 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2212 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2214 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2216 */	NdrFcShort( 0x24 ),	/* 36 */
/* 2218 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 2220 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2222 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2224 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 2226 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 2228 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2230 */	NdrFcShort( 0x5d2 ),	/* Type Offset=1490 */

	/* Parameter pceltFetched */

/* 2232 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 2234 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2236 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2238 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2240 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2242 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 2244 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2246 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2250 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2252 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2254 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2256 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2258 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 2260 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2262 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2264 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2266 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2268 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2270 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 2272 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2274 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2278 */	NdrFcShort( 0x5 ),	/* 5 */
/* 2280 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2282 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2284 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2286 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 2288 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2290 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2292 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 2294 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2296 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2300 */	NdrFcShort( 0x6 ),	/* 6 */
/* 2302 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2304 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2306 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2308 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 2310 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 2312 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2314 */	NdrFcShort( 0x5fa ),	/* Type Offset=1530 */

	/* Return value */

/* 2316 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2318 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2320 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure CreateStream */

/* 2322 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2324 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2328 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2330 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 2332 */	NdrFcShort( 0x18 ),	/* 24 */
/* 2334 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2336 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x6,		/* 6 */

	/* Parameter pwcsName */

/* 2338 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2340 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2342 */	NdrFcShort( 0x612 ),	/* Type Offset=1554 */

	/* Parameter grfMode */

/* 2344 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2346 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2348 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter reserved1 */

/* 2350 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2352 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2354 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter reserved2 */

/* 2356 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2358 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2360 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppstm */

/* 2362 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 2364 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2366 */	NdrFcShort( 0x614 ),	/* Type Offset=1556 */

	/* Return value */

/* 2368 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2370 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2372 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteOpenStream */

/* 2374 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2376 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2380 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2382 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 2384 */	NdrFcShort( 0x18 ),	/* 24 */
/* 2386 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2388 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x7,		/* 7 */

	/* Parameter pwcsName */

/* 2390 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2392 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2394 */	NdrFcShort( 0x62c ),	/* Type Offset=1580 */

	/* Parameter cbReserved1 */

/* 2396 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2398 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2400 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter reserved1 */

/* 2402 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 2404 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2406 */	NdrFcShort( 0x62e ),	/* Type Offset=1582 */

	/* Parameter grfMode */

/* 2408 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2410 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2412 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter reserved2 */

/* 2414 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2416 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2418 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppstm */

/* 2420 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 2422 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2424 */	NdrFcShort( 0x63c ),	/* Type Offset=1596 */

	/* Return value */

/* 2426 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2428 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 2430 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure CreateStorage */

/* 2432 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2434 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2438 */	NdrFcShort( 0x5 ),	/* 5 */
/* 2440 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 2442 */	NdrFcShort( 0x18 ),	/* 24 */
/* 2444 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2446 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x6,		/* 6 */

	/* Parameter pwcsName */

/* 2448 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2450 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2452 */	NdrFcShort( 0x654 ),	/* Type Offset=1620 */

	/* Parameter grfMode */

/* 2454 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2456 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2458 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter reserved1 */

/* 2460 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2462 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2464 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter reserved2 */

/* 2466 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2468 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2470 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppstg */

/* 2472 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 2474 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2476 */	NdrFcShort( 0x656 ),	/* Type Offset=1622 */

	/* Return value */

/* 2478 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2480 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2482 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OpenStorage */

/* 2484 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2486 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2490 */	NdrFcShort( 0x6 ),	/* 6 */
/* 2492 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 2494 */	NdrFcShort( 0x10 ),	/* 16 */
/* 2496 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2498 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x7,		/* 7 */

	/* Parameter pwcsName */

/* 2500 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 2502 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2504 */	NdrFcShort( 0x66c ),	/* Type Offset=1644 */

	/* Parameter pstgPriority */

/* 2506 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 2508 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2510 */	NdrFcShort( 0x670 ),	/* Type Offset=1648 */

	/* Parameter grfMode */

/* 2512 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2514 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2516 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter snbExclude */

/* 2518 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 2520 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2522 */	NdrFcShort( 0x69a ),	/* Type Offset=1690 */

	/* Parameter reserved */

/* 2524 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2526 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2528 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppstg */

/* 2530 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 2532 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2534 */	NdrFcShort( 0x6a4 ),	/* Type Offset=1700 */

	/* Return value */

/* 2536 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2538 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 2540 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure CopyTo */

/* 2542 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2544 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2548 */	NdrFcShort( 0x7 ),	/* 7 */
/* 2550 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2552 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2554 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2556 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter ciidExclude */

/* 2558 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2560 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2562 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgiidExclude */

/* 2564 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 2566 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2568 */	NdrFcShort( 0x6ba ),	/* Type Offset=1722 */

	/* Parameter snbExclude */

/* 2570 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 2572 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2574 */	NdrFcShort( 0x6d0 ),	/* Type Offset=1744 */

	/* Parameter pstgDest */

/* 2576 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 2578 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2580 */	NdrFcShort( 0x6da ),	/* Type Offset=1754 */

	/* Return value */

/* 2582 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2584 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2586 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure MoveElementTo */

/* 2588 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2590 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2594 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2596 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2598 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2600 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2602 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pwcsName */

/* 2604 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2606 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2608 */	NdrFcShort( 0x6ee ),	/* Type Offset=1774 */

	/* Parameter pstgDest */

/* 2610 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 2612 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2614 */	NdrFcShort( 0x6f0 ),	/* Type Offset=1776 */

	/* Parameter pwcsNewName */

/* 2616 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2618 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2620 */	NdrFcShort( 0x704 ),	/* Type Offset=1796 */

	/* Parameter grfFlags */

/* 2622 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2624 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2626 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2628 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2630 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2632 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Commit */

/* 2634 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2636 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2640 */	NdrFcShort( 0x9 ),	/* 9 */
/* 2642 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2644 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2646 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2648 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter grfCommitFlags */

/* 2650 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2652 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2654 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2656 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2658 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2660 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Revert */

/* 2662 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2664 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2668 */	NdrFcShort( 0xa ),	/* 10 */
/* 2670 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2672 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2674 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2676 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 2678 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2680 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2682 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteEnumElements */

/* 2684 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2686 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2690 */	NdrFcShort( 0xb ),	/* 11 */
/* 2692 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 2694 */	NdrFcShort( 0x18 ),	/* 24 */
/* 2696 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2698 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x6,		/* 6 */

	/* Parameter reserved1 */

/* 2700 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2702 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2704 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter cbReserved2 */

/* 2706 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2708 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2710 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter reserved2 */

/* 2712 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 2714 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2716 */	NdrFcShort( 0x706 ),	/* Type Offset=1798 */

	/* Parameter reserved3 */

/* 2718 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2720 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2722 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppenum */

/* 2724 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 2726 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2728 */	NdrFcShort( 0x714 ),	/* Type Offset=1812 */

	/* Return value */

/* 2730 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2732 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2734 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DestroyElement */

/* 2736 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2738 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2742 */	NdrFcShort( 0xc ),	/* 12 */
/* 2744 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2746 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2748 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2750 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pwcsName */

/* 2752 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2754 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2756 */	NdrFcShort( 0x72c ),	/* Type Offset=1836 */

	/* Return value */

/* 2758 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2760 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2762 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RenameElement */

/* 2764 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2766 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2770 */	NdrFcShort( 0xd ),	/* 13 */
/* 2772 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2774 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2776 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2778 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pwcsOldName */

/* 2780 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2782 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2784 */	NdrFcShort( 0x730 ),	/* Type Offset=1840 */

	/* Parameter pwcsNewName */

/* 2786 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2788 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2790 */	NdrFcShort( 0x734 ),	/* Type Offset=1844 */

	/* Return value */

/* 2792 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2794 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2796 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetElementTimes */

/* 2798 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2800 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2804 */	NdrFcShort( 0xe ),	/* 14 */
/* 2806 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 2808 */	NdrFcShort( 0x84 ),	/* 132 */
/* 2810 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2812 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pwcsName */

/* 2814 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 2816 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2818 */	NdrFcShort( 0x736 ),	/* Type Offset=1846 */

	/* Parameter pctime */

/* 2820 */	NdrFcShort( 0xa ),	/* Flags:  must free, in, */
/* 2822 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2824 */	NdrFcShort( 0x73a ),	/* Type Offset=1850 */

	/* Parameter patime */

/* 2826 */	NdrFcShort( 0xa ),	/* Flags:  must free, in, */
/* 2828 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2830 */	NdrFcShort( 0x73e ),	/* Type Offset=1854 */

	/* Parameter pmtime */

/* 2832 */	NdrFcShort( 0xa ),	/* Flags:  must free, in, */
/* 2834 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2836 */	NdrFcShort( 0x742 ),	/* Type Offset=1858 */

	/* Return value */

/* 2838 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2840 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 2842 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetClass */

/* 2844 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2846 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2850 */	NdrFcShort( 0xf ),	/* 15 */
/* 2852 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2854 */	NdrFcShort( 0x44 ),	/* 68 */
/* 2856 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2858 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter clsid */

/* 2860 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 2862 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2864 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Return value */

/* 2866 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2868 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2870 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetStateBits */

/* 2872 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2874 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2878 */	NdrFcShort( 0x10 ),	/* 16 */
/* 2880 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2882 */	NdrFcShort( 0x10 ),	/* 16 */
/* 2884 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2886 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter grfStateBits */

/* 2888 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2890 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2892 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter grfMask */

/* 2894 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2896 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2898 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2900 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2902 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2904 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Stat */

/* 2906 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2908 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2912 */	NdrFcShort( 0x11 ),	/* 17 */
/* 2914 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2916 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2918 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2920 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter pstatstg */

/* 2922 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 2924 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2926 */	NdrFcShort( 0x58c ),	/* Type Offset=1420 */

	/* Parameter grfStatFlag */

/* 2928 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2930 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2932 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2934 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2936 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2938 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsDirty */

/* 2940 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2942 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2946 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2948 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2950 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2952 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2954 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 2956 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2958 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2960 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Load */

/* 2962 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2964 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2968 */	NdrFcShort( 0x5 ),	/* 5 */
/* 2970 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 2972 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2974 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2976 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pszFileName */

/* 2978 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 2980 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2982 */	NdrFcShort( 0x750 ),	/* Type Offset=1872 */

	/* Parameter dwMode */

/* 2984 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 2986 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 2988 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 2990 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 2992 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2994 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Save */

/* 2996 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 2998 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3002 */	NdrFcShort( 0x6 ),	/* 6 */
/* 3004 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3006 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3008 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3010 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pszFileName */

/* 3012 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3014 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3016 */	NdrFcShort( 0x752 ),	/* Type Offset=1874 */

	/* Parameter fRemember */

/* 3018 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3020 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3022 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3024 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3026 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3028 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SaveCompleted */

/* 3030 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3032 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3036 */	NdrFcShort( 0x7 ),	/* 7 */
/* 3038 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3040 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3042 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3044 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pszFileName */

/* 3046 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3048 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3050 */	NdrFcShort( 0x756 ),	/* Type Offset=1878 */

	/* Return value */

/* 3052 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3054 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3056 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetCurFile */

/* 3058 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3060 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3064 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3066 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3068 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3070 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3072 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppszFileName */

/* 3074 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 3076 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3078 */	NdrFcShort( 0x75a ),	/* Type Offset=1882 */

	/* Return value */

/* 3080 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3082 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3084 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsDirty */

/* 3086 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3088 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3092 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3094 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3096 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3098 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3100 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 3102 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3104 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3106 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure InitNew */

/* 3108 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3110 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3114 */	NdrFcShort( 0x5 ),	/* 5 */
/* 3116 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3118 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3120 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3122 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pStg */

/* 3124 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3126 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3128 */	NdrFcShort( 0x762 ),	/* Type Offset=1890 */

	/* Return value */

/* 3130 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3132 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3134 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Load */

/* 3136 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3138 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3142 */	NdrFcShort( 0x6 ),	/* 6 */
/* 3144 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3146 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3148 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3150 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pStg */

/* 3152 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3154 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3156 */	NdrFcShort( 0x774 ),	/* Type Offset=1908 */

	/* Return value */

/* 3158 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3160 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3162 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Save */

/* 3164 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3166 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3170 */	NdrFcShort( 0x7 ),	/* 7 */
/* 3172 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3174 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3176 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3178 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pStgSave */

/* 3180 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3182 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3184 */	NdrFcShort( 0x786 ),	/* Type Offset=1926 */

	/* Parameter fSameAsLoad */

/* 3186 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3188 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3190 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3192 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3194 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3196 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SaveCompleted */

/* 3198 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3200 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3204 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3206 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3208 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3210 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3212 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pStgNew */

/* 3214 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3216 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3218 */	NdrFcShort( 0x798 ),	/* Type Offset=1944 */

	/* Return value */

/* 3220 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3222 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3224 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure HandsOffStorage */

/* 3226 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3228 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3232 */	NdrFcShort( 0x9 ),	/* 9 */
/* 3234 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3236 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3238 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3240 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 3242 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3244 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3246 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteReadAt */

/* 3248 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3250 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3254 */	NdrFcShort( 0x3 ),	/* 3 */
/* 3256 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 3258 */	NdrFcShort( 0x20 ),	/* 32 */
/* 3260 */	NdrFcShort( 0x24 ),	/* 36 */
/* 3262 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x5,		/* 5 */

	/* Parameter ulOffset */

/* 3264 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 3266 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3268 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter pv */

/* 3270 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 3272 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3274 */	NdrFcShort( 0x7ae ),	/* Type Offset=1966 */

	/* Parameter cb */

/* 3276 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3278 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3280 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcbRead */

/* 3282 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 3284 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 3286 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3288 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3290 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 3292 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteWriteAt */

/* 3294 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3296 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3300 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3302 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 3304 */	NdrFcShort( 0x20 ),	/* 32 */
/* 3306 */	NdrFcShort( 0x24 ),	/* 36 */
/* 3308 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter ulOffset */

/* 3310 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 3312 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3314 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter pv */

/* 3316 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 3318 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3320 */	NdrFcShort( 0x7c4 ),	/* Type Offset=1988 */

	/* Parameter cb */

/* 3322 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3324 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3326 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcbWritten */

/* 3328 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 3330 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 3332 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3334 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3336 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 3338 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Flush */

/* 3340 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3342 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3346 */	NdrFcShort( 0x5 ),	/* 5 */
/* 3348 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3350 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3352 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3354 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 3356 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3358 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3360 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetSize */

/* 3362 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3364 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3368 */	NdrFcShort( 0x6 ),	/* 6 */
/* 3370 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3372 */	NdrFcShort( 0x18 ),	/* 24 */
/* 3374 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3376 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter cb */

/* 3378 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 3380 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3382 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Return value */

/* 3384 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3386 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3388 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure LockRegion */

/* 3390 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3392 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3396 */	NdrFcShort( 0x7 ),	/* 7 */
/* 3398 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 3400 */	NdrFcShort( 0x38 ),	/* 56 */
/* 3402 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3404 */	0x4,		/* Oi2 Flags:  has return, */
			0x4,		/* 4 */

	/* Parameter libOffset */

/* 3406 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 3408 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3410 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter cb */

/* 3412 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 3414 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3416 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter dwLockType */

/* 3418 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3420 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 3422 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3424 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3426 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 3428 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure UnlockRegion */

/* 3430 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3432 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3436 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3438 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 3440 */	NdrFcShort( 0x38 ),	/* 56 */
/* 3442 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3444 */	0x4,		/* Oi2 Flags:  has return, */
			0x4,		/* 4 */

	/* Parameter libOffset */

/* 3446 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 3448 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3450 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter cb */

/* 3452 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 3454 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3456 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter dwLockType */

/* 3458 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3460 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 3462 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3464 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3466 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 3468 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Stat */

/* 3470 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3472 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3476 */	NdrFcShort( 0x9 ),	/* 9 */
/* 3478 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3480 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3482 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3484 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter pstatstg */

/* 3486 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 3488 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3490 */	NdrFcShort( 0x58c ),	/* Type Offset=1420 */

	/* Parameter grfStatFlag */

/* 3492 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3494 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3496 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3498 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3500 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3502 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 3504 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3506 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3510 */	NdrFcShort( 0x3 ),	/* 3 */
/* 3512 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 3514 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3516 */	NdrFcShort( 0x24 ),	/* 36 */
/* 3518 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 3520 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3522 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3524 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 3526 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 3528 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3530 */	NdrFcShort( 0x82c ),	/* Type Offset=2092 */

	/* Parameter pceltFetched */

/* 3532 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 3534 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3536 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3538 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3540 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3542 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 3544 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3546 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3550 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3552 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3554 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3556 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3558 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 3560 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3562 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3564 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3566 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3568 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3570 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 3572 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3574 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3578 */	NdrFcShort( 0x5 ),	/* 5 */
/* 3580 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3582 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3584 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3586 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 3588 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3590 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3592 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 3594 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3596 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3600 */	NdrFcShort( 0x6 ),	/* 6 */
/* 3602 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3604 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3606 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3608 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 3610 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 3612 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3614 */	NdrFcShort( 0x842 ),	/* Type Offset=2114 */

	/* Return value */

/* 3616 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3618 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3620 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 3622 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3624 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3628 */	NdrFcShort( 0x3 ),	/* 3 */
/* 3630 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 3632 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3634 */	NdrFcShort( 0x24 ),	/* 36 */
/* 3636 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 3638 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3640 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3642 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 3644 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 3646 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3648 */	NdrFcShort( 0x882 ),	/* Type Offset=2178 */

	/* Parameter pceltFetched */

/* 3650 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 3652 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3654 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3656 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3658 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3660 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 3662 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3664 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3668 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3670 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3672 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3674 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3676 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 3678 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3680 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3682 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3684 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3686 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3688 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 3690 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3692 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3696 */	NdrFcShort( 0x5 ),	/* 5 */
/* 3698 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3700 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3702 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3704 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 3706 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3708 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3710 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 3712 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3714 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3718 */	NdrFcShort( 0x6 ),	/* 6 */
/* 3720 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3722 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3724 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3726 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 3728 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 3730 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3732 */	NdrFcShort( 0x898 ),	/* Type Offset=2200 */

	/* Return value */

/* 3734 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3736 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3738 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SwitchToFile */

/* 3740 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3742 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3746 */	NdrFcShort( 0x3 ),	/* 3 */
/* 3748 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3750 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3752 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3754 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pszFile */

/* 3756 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 3758 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3760 */	NdrFcShort( 0x8b0 ),	/* Type Offset=2224 */

	/* Return value */

/* 3762 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3764 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3766 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteOnDataChange */

/* 3768 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3770 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3774 */	NdrFcShort( 0x3 ),	/* 3 */
/* 3776 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3778 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3780 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3782 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pFormatetc */

/* 3784 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3786 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3788 */	NdrFcShort( 0x8b2 ),	/* Type Offset=2226 */

	/* Parameter pStgmed */

/* 3790 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3792 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3794 */	NdrFcShort( 0x8b6 ),	/* Type Offset=2230 */

	/* Return value */

/* 3796 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3798 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3800 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteOnViewChange */

/* 3802 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3804 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3808 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3810 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3812 */	NdrFcShort( 0x10 ),	/* 16 */
/* 3814 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3816 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter dwAspect */

/* 3818 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3820 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3822 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lindex */

/* 3824 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3826 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3828 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3830 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3832 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3834 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteOnRename */

/* 3836 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3838 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3842 */	NdrFcShort( 0x5 ),	/* 5 */
/* 3844 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3846 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3848 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3850 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pmk */

/* 3852 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3854 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3856 */	NdrFcShort( 0xa8a ),	/* Type Offset=2698 */

	/* Return value */

/* 3858 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3860 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3862 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteOnSave */

/* 3864 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3866 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3870 */	NdrFcShort( 0x6 ),	/* 6 */
/* 3872 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3874 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3876 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3878 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 3880 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3882 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3884 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteOnClose */

/* 3886 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3888 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3892 */	NdrFcShort( 0x7 ),	/* 7 */
/* 3894 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3896 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3898 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3900 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 3902 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3904 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3906 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_RemoteOnDataChange */

/* 3908 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3910 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3914 */	NdrFcShort( 0x3 ),	/* 3 */
/* 3916 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3918 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3920 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3922 */	0x26,		/* Oi2 Flags:  clt must size, has return, has async uuid, */
			0x3,		/* 3 */

	/* Parameter pFormatetc */

/* 3924 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3926 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3928 */	NdrFcShort( 0xa9c ),	/* Type Offset=2716 */

	/* Parameter pStgmed */

/* 3930 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 3932 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3934 */	NdrFcShort( 0xaa0 ),	/* Type Offset=2720 */

	/* Return value */

/* 3936 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3938 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3940 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_RemoteOnDataChange */

/* 3942 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3944 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3948 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3950 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3952 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3954 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3956 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 3958 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3960 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3962 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_RemoteOnViewChange */

/* 3964 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 3966 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3970 */	NdrFcShort( 0x5 ),	/* 5 */
/* 3972 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3974 */	NdrFcShort( 0x10 ),	/* 16 */
/* 3976 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3978 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x3,		/* 3 */

	/* Parameter dwAspect */

/* 3980 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3982 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3984 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lindex */

/* 3986 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 3988 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3990 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 3992 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 3994 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3996 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_RemoteOnViewChange */

/* 3998 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4000 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4004 */	NdrFcShort( 0x6 ),	/* 6 */
/* 4006 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4008 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4010 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4012 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 4014 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4016 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4018 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_RemoteOnRename */

/* 4020 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4022 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4026 */	NdrFcShort( 0x7 ),	/* 7 */
/* 4028 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4030 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4032 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4034 */	0x26,		/* Oi2 Flags:  clt must size, has return, has async uuid, */
			0x2,		/* 2 */

	/* Parameter pmk */

/* 4036 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4038 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4040 */	NdrFcShort( 0xab2 ),	/* Type Offset=2738 */

	/* Return value */

/* 4042 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4044 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4046 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_RemoteOnRename */

/* 4048 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4050 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4054 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4056 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4058 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4060 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4062 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 4064 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4066 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4068 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_RemoteOnSave */

/* 4070 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4072 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4076 */	NdrFcShort( 0x9 ),	/* 9 */
/* 4078 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4080 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4082 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4084 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 4086 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4088 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4090 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_RemoteOnSave */

/* 4092 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4094 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4098 */	NdrFcShort( 0xa ),	/* 10 */
/* 4100 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4102 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4104 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4106 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 4108 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4110 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4112 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_RemoteOnClose */

/* 4114 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4116 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4120 */	NdrFcShort( 0xb ),	/* 11 */
/* 4122 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4124 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4126 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4128 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 4130 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4132 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4134 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_RemoteOnClose */

/* 4136 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4138 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4142 */	NdrFcShort( 0xc ),	/* 12 */
/* 4144 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4146 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4148 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4150 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 4152 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4154 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4156 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteOnLinkSrcChange */

/* 4158 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4160 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4164 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4166 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4168 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4170 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4172 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pmk */

/* 4174 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4176 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4178 */	NdrFcShort( 0xac4 ),	/* Type Offset=2756 */

	/* Return value */

/* 4180 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4182 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4184 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_RemoteOnLinkSrcChange */

/* 4186 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4188 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4192 */	NdrFcShort( 0xd ),	/* 13 */
/* 4194 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4196 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4198 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4200 */	0x26,		/* Oi2 Flags:  clt must size, has return, has async uuid, */
			0x2,		/* 2 */

	/* Parameter pmk */

/* 4202 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4204 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4206 */	NdrFcShort( 0xad6 ),	/* Type Offset=2774 */

	/* Return value */

/* 4208 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4210 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4212 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_RemoteOnLinkSrcChange */

/* 4214 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4216 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4220 */	NdrFcShort( 0xe ),	/* 14 */
/* 4222 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4224 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4226 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4228 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 4230 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4232 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4234 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteGetData */

/* 4236 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4238 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4242 */	NdrFcShort( 0x3 ),	/* 3 */
/* 4244 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4246 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4248 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4250 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pformatetcIn */

/* 4252 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4254 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4256 */	NdrFcShort( 0xae8 ),	/* Type Offset=2792 */

	/* Parameter pRemoteMedium */

/* 4258 */	NdrFcShort( 0x4113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=16 */
/* 4260 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4262 */	NdrFcShort( 0xaf4 ),	/* Type Offset=2804 */

	/* Return value */

/* 4264 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4266 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4268 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteGetDataHere */

/* 4270 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4272 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4276 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4278 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4280 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4282 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4284 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pformatetc */

/* 4286 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4288 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4290 */	NdrFcShort( 0xafe ),	/* Type Offset=2814 */

	/* Parameter pRemoteMedium */

/* 4292 */	NdrFcShort( 0x11b ),	/* Flags:  must size, must free, in, out, simple ref, */
/* 4294 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4296 */	NdrFcShort( 0xb0a ),	/* Type Offset=2826 */

	/* Return value */

/* 4298 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4300 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4302 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure QueryGetData */

/* 4304 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4306 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4310 */	NdrFcShort( 0x5 ),	/* 5 */
/* 4312 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4314 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4316 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4318 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pformatetc */

/* 4320 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4322 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4324 */	NdrFcShort( 0xb14 ),	/* Type Offset=2836 */

	/* Return value */

/* 4326 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4328 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4330 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetCanonicalFormatEtc */

/* 4332 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4334 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4338 */	NdrFcShort( 0x6 ),	/* 6 */
/* 4340 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4342 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4344 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4346 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pformatectIn */

/* 4348 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4350 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4352 */	NdrFcShort( 0xb18 ),	/* Type Offset=2840 */

	/* Parameter pformatetcOut */

/* 4354 */	NdrFcShort( 0x6113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=24 */
/* 4356 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4358 */	NdrFcShort( 0x816 ),	/* Type Offset=2070 */

	/* Return value */

/* 4360 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4362 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4364 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteSetData */

/* 4366 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4368 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4372 */	NdrFcShort( 0x7 ),	/* 7 */
/* 4374 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 4376 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4378 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4380 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pformatetc */

/* 4382 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4384 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4386 */	NdrFcShort( 0xb20 ),	/* Type Offset=2848 */

	/* Parameter pmedium */

/* 4388 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4390 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4392 */	NdrFcShort( 0xb24 ),	/* Type Offset=2852 */

	/* Parameter fRelease */

/* 4394 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4396 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4398 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4400 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4402 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4404 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumFormatEtc */

/* 4406 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4408 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4412 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4414 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4416 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4418 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4420 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter dwDirection */

/* 4422 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4424 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4426 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppenumFormatEtc */

/* 4428 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 4430 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4432 */	NdrFcShort( 0xb46 ),	/* Type Offset=2886 */

	/* Return value */

/* 4434 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4436 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4438 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DAdvise */

/* 4440 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4442 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4446 */	NdrFcShort( 0x9 ),	/* 9 */
/* 4448 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 4450 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4452 */	NdrFcShort( 0x24 ),	/* 36 */
/* 4454 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pformatetc */

/* 4456 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 4458 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4460 */	NdrFcShort( 0x816 ),	/* Type Offset=2070 */

	/* Parameter advf */

/* 4462 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4464 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4466 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pAdvSink */

/* 4468 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4470 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4472 */	NdrFcShort( 0xb60 ),	/* Type Offset=2912 */

	/* Parameter pdwConnection */

/* 4474 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 4476 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4478 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4480 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4482 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 4484 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DUnadvise */

/* 4486 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4488 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4492 */	NdrFcShort( 0xa ),	/* 10 */
/* 4494 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4496 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4498 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4500 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwConnection */

/* 4502 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4504 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4506 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4508 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4510 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4512 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumDAdvise */

/* 4514 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4516 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4520 */	NdrFcShort( 0xb ),	/* 11 */
/* 4522 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4524 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4526 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4528 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenumAdvise */

/* 4530 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 4532 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4534 */	NdrFcShort( 0xb76 ),	/* Type Offset=2934 */

	/* Return value */

/* 4536 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4538 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4540 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetConnectionInterface */

/* 4542 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4544 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4548 */	NdrFcShort( 0x3 ),	/* 3 */
/* 4550 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4552 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4554 */	NdrFcShort( 0x4c ),	/* 76 */
/* 4556 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter piid */

/* 4558 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 4560 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4562 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Return value */

/* 4564 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4566 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4568 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetConnectionPointContainer */

/* 4570 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4572 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4576 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4578 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4580 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4582 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4584 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppCPC */

/* 4586 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 4588 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4590 */	NdrFcShort( 0xb90 ),	/* Type Offset=2960 */

	/* Return value */

/* 4592 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4594 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4596 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Advise */

/* 4598 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4600 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4604 */	NdrFcShort( 0x5 ),	/* 5 */
/* 4606 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4608 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4610 */	NdrFcShort( 0x24 ),	/* 36 */
/* 4612 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pUnkSink */

/* 4614 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 4616 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4618 */	NdrFcShort( 0xba6 ),	/* Type Offset=2982 */

	/* Parameter pdwCookie */

/* 4620 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 4622 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4624 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4626 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4628 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4630 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Unadvise */

/* 4632 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4634 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4638 */	NdrFcShort( 0x6 ),	/* 6 */
/* 4640 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4642 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4644 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4646 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwCookie */

/* 4648 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4650 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4652 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4654 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4656 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4658 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumConnections */

/* 4660 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4662 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4666 */	NdrFcShort( 0x7 ),	/* 7 */
/* 4668 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4670 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4672 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4674 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppEnum */

/* 4676 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 4678 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4680 */	NdrFcShort( 0xbbc ),	/* Type Offset=3004 */

	/* Return value */

/* 4682 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4684 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4686 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumConnectionPoints */

/* 4688 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4690 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4694 */	NdrFcShort( 0x3 ),	/* 3 */
/* 4696 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4698 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4700 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4702 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppEnum */

/* 4704 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 4706 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4708 */	NdrFcShort( 0xbd2 ),	/* Type Offset=3026 */

	/* Return value */

/* 4710 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4712 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4714 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure FindConnectionPoint */

/* 4716 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4718 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4722 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4724 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4726 */	NdrFcShort( 0x44 ),	/* 68 */
/* 4728 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4730 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter riid */

/* 4732 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 4734 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4736 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppCP */

/* 4738 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 4740 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4742 */	NdrFcShort( 0xbec ),	/* Type Offset=3052 */

	/* Return value */

/* 4744 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4746 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4748 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 4750 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4752 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4756 */	NdrFcShort( 0x3 ),	/* 3 */
/* 4758 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 4760 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4762 */	NdrFcShort( 0x24 ),	/* 36 */
/* 4764 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter cConnections */

/* 4766 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4768 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4770 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgcd */

/* 4772 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 4774 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4776 */	NdrFcShort( 0xc26 ),	/* Type Offset=3110 */

	/* Parameter lpcFetched */

/* 4778 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 4780 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4782 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4784 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4786 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4788 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 4790 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4792 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4796 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4798 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4800 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4802 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4804 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter cConnections */

/* 4806 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4808 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4810 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4812 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4814 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4816 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 4818 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4820 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4824 */	NdrFcShort( 0x5 ),	/* 5 */
/* 4826 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4828 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4830 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4832 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 4834 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4836 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4838 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 4840 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4842 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4846 */	NdrFcShort( 0x6 ),	/* 6 */
/* 4848 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4850 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4852 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4854 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppEnum */

/* 4856 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 4858 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4860 */	NdrFcShort( 0xc3c ),	/* Type Offset=3132 */

	/* Return value */

/* 4862 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4864 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4866 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 4868 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4870 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4874 */	NdrFcShort( 0x3 ),	/* 3 */
/* 4876 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 4878 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4880 */	NdrFcShort( 0x24 ),	/* 36 */
/* 4882 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter cConnections */

/* 4884 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4886 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4888 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgpcn */

/* 4890 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 4892 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4894 */	NdrFcShort( 0xc68 ),	/* Type Offset=3176 */

	/* Parameter lpcFetched */

/* 4896 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 4898 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4900 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4902 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4904 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4906 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 4908 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4910 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4914 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4916 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4918 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4920 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4922 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter cConnections */

/* 4924 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 4926 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4928 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 4930 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4932 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4934 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 4936 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4938 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4942 */	NdrFcShort( 0x5 ),	/* 5 */
/* 4944 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4946 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4948 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4950 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 4952 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4954 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4956 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 4958 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4960 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4964 */	NdrFcShort( 0x6 ),	/* 6 */
/* 4966 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4968 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4970 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4972 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppEnum */

/* 4974 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 4976 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4978 */	NdrFcShort( 0xc7e ),	/* Type Offset=3198 */

	/* Return value */

/* 4980 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 4982 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4984 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetClassObject */

/* 4986 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 4988 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4992 */	NdrFcShort( 0x3 ),	/* 3 */
/* 4994 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 4996 */	NdrFcShort( 0x98 ),	/* 152 */
/* 4998 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5000 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x6,		/* 6 */

	/* Parameter rclsid */

/* 5002 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 5004 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5006 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter dwClassContext */

/* 5008 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5010 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5012 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter locale */

/* 5014 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5016 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5018 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter riid */

/* 5020 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 5022 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5024 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppv */

/* 5026 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 5028 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5030 */	NdrFcShort( 0xc9c ),	/* Type Offset=3228 */

	/* Return value */

/* 5032 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5034 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 5036 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteFillAppend */

/* 5038 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5040 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5044 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5046 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5048 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5050 */	NdrFcShort( 0x24 ),	/* 36 */
/* 5052 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pv */

/* 5054 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 5056 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5058 */	NdrFcShort( 0xcaa ),	/* Type Offset=3242 */

	/* Parameter cb */

/* 5060 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5062 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5064 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcbWritten */

/* 5066 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 5068 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5070 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5072 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5074 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5076 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteFillAt */

/* 5078 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5080 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5084 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5086 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 5088 */	NdrFcShort( 0x20 ),	/* 32 */
/* 5090 */	NdrFcShort( 0x24 ),	/* 36 */
/* 5092 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter ulOffset */

/* 5094 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 5096 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5098 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter pv */

/* 5100 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 5102 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5104 */	NdrFcShort( 0xcbc ),	/* Type Offset=3260 */

	/* Parameter cb */

/* 5106 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5108 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5110 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcbWritten */

/* 5112 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 5114 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5116 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5118 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5120 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 5122 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetFillSize */

/* 5124 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5126 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5130 */	NdrFcShort( 0x5 ),	/* 5 */
/* 5132 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5134 */	NdrFcShort( 0x18 ),	/* 24 */
/* 5136 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5138 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter ulSize */

/* 5140 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 5142 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5144 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Return value */

/* 5146 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5148 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5150 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Terminate */

/* 5152 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5154 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5158 */	NdrFcShort( 0x6 ),	/* 6 */
/* 5160 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5162 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5164 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5166 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter bCanceled */

/* 5168 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5170 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5172 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5174 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5176 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5178 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnProgress */

/* 5180 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5182 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5186 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5188 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 5190 */	NdrFcShort( 0x20 ),	/* 32 */
/* 5192 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5194 */	0x4,		/* Oi2 Flags:  has return, */
			0x5,		/* 5 */

	/* Parameter dwProgressCurrent */

/* 5196 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5198 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5200 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dwProgressMaximum */

/* 5202 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5204 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5206 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter fAccurate */

/* 5208 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5210 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5212 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter fOwner */

/* 5214 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5216 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5218 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5220 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5222 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5224 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Lock */

/* 5226 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5228 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5232 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5234 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5236 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5238 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5240 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwTimeout */

/* 5242 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5244 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5246 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5248 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5250 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5252 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Unlock */

/* 5254 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5256 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5260 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5262 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5264 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5266 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5268 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 5270 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5272 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5274 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SuppressChanges */

/* 5276 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5278 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5282 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5284 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5286 */	NdrFcShort( 0x10 ),	/* 16 */
/* 5288 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5290 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter res1 */

/* 5292 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5294 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5296 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter res2 */

/* 5298 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5300 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5302 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5304 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5306 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5308 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure CreateStorageEx */

/* 5310 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5312 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5316 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5318 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 5320 */	NdrFcShort( 0x5c ),	/* 92 */
/* 5322 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5324 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x7,		/* 7 */

	/* Parameter pwcsName */

/* 5326 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 5328 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5330 */	NdrFcShort( 0xccc ),	/* Type Offset=3276 */

	/* Parameter grfMode */

/* 5332 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5334 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5336 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter stgfmt */

/* 5338 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5340 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5342 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter grfAttrs */

/* 5344 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5346 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5348 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter riid */

/* 5350 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 5352 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5354 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppstgOpen */

/* 5356 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 5358 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 5360 */	NdrFcShort( 0xcd2 ),	/* Type Offset=3282 */

	/* Return value */

/* 5362 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5364 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 5366 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OpenStorageEx */

/* 5368 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5370 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5374 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5376 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 5378 */	NdrFcShort( 0x5c ),	/* 92 */
/* 5380 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5382 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x7,		/* 7 */

	/* Parameter pwcsName */

/* 5384 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 5386 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5388 */	NdrFcShort( 0xcde ),	/* Type Offset=3294 */

	/* Parameter grfMode */

/* 5390 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5392 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5394 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter stgfmt */

/* 5396 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5398 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5400 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter grfAttrs */

/* 5402 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5404 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5406 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter riid */

/* 5408 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 5410 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5412 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppstgOpen */

/* 5414 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 5416 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 5418 */	NdrFcShort( 0xce4 ),	/* Type Offset=3300 */

	/* Return value */

/* 5420 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5422 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 5424 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure LoadDllServer */

/* 5426 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5428 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5432 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5434 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5436 */	NdrFcShort( 0x44 ),	/* 68 */
/* 5438 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5440 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter Clsid */

/* 5442 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 5444 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5446 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Return value */

/* 5448 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5450 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5452 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure FreeSurrogate */

/* 5454 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5456 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5460 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5462 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5464 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5466 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5468 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 5470 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5472 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5474 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure WaitForWriteAccess */

/* 5476 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5478 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5482 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5484 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5486 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5488 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5490 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwTimeout */

/* 5492 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5494 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5496 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5498 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5500 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5502 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ReleaseWriteAccess */

/* 5504 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5506 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5510 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5512 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5514 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5516 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5518 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 5520 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5522 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5524 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure HaveWriteAccess */

/* 5526 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5528 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5532 */	NdrFcShort( 0x5 ),	/* 5 */
/* 5534 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5536 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5538 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5540 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 5542 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5544 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5546 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Wait */

/* 5548 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5550 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5554 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5556 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5558 */	NdrFcShort( 0x10 ),	/* 16 */
/* 5560 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5562 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter dwFlags */

/* 5564 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5566 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5568 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dwMilliseconds */

/* 5570 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5572 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5574 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5576 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5578 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5580 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Signal */

/* 5582 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5584 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5588 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5590 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5592 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5594 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5596 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 5598 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5600 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5602 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 5604 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5606 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5610 */	NdrFcShort( 0x5 ),	/* 5 */
/* 5612 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5614 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5616 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5618 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 5620 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5622 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5624 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure AsyncGetClassBits */

/* 5626 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5628 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5632 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5634 */	NdrFcShort( 0x30 ),	/* x86 Stack size/offset = 48 */
/* 5636 */	NdrFcShort( 0xa8 ),	/* 168 */
/* 5638 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5640 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0xb,		/* 11 */

	/* Parameter rclsid */

/* 5642 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 5644 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5646 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter pszTYPE */

/* 5648 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 5650 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5652 */	NdrFcShort( 0xcf6 ),	/* Type Offset=3318 */

	/* Parameter pszExt */

/* 5654 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 5656 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5658 */	NdrFcShort( 0xcfa ),	/* Type Offset=3322 */

	/* Parameter dwFileVersionMS */

/* 5660 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5662 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5664 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dwFileVersionLS */

/* 5666 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5668 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5670 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pszCodeBase */

/* 5672 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 5674 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 5676 */	NdrFcShort( 0xcfe ),	/* Type Offset=3326 */

	/* Parameter pbc */

/* 5678 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 5680 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 5682 */	NdrFcShort( 0xd02 ),	/* Type Offset=3330 */

	/* Parameter dwClassContext */

/* 5684 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5686 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 5688 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter riid */

/* 5690 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 5692 */	NdrFcShort( 0x24 ),	/* x86 Stack size/offset = 36 */
/* 5694 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter flags */

/* 5696 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5698 */	NdrFcShort( 0x28 ),	/* x86 Stack size/offset = 40 */
/* 5700 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5702 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5704 */	NdrFcShort( 0x2c ),	/* x86 Stack size/offset = 44 */
/* 5706 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Pull */

/* 5708 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5710 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5714 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5716 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5718 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5720 */	NdrFcShort( 0x24 ),	/* 36 */
/* 5722 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter buf */

/* 5724 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 5726 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5728 */	NdrFcShort( 0xd1c ),	/* Type Offset=3356 */

	/* Parameter cRequest */

/* 5730 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5732 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5734 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcReturned */

/* 5736 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 5738 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5740 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5742 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5744 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5746 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Push */

/* 5748 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5750 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5754 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5756 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5758 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5760 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5762 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 5764 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 5766 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5768 */	NdrFcShort( 0xd32 ),	/* Type Offset=3378 */

	/* Parameter cSent */

/* 5770 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5772 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5774 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5776 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5778 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5780 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_Pull */

/* 5782 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5784 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5788 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5790 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5792 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5794 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5796 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x2,		/* 2 */

	/* Parameter cRequest */

/* 5798 */	NdrFcShort( 0x448 ),	/* Flags:  in, base type, split async, */
/* 5800 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5802 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5804 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5806 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5808 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_Pull */

/* 5810 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5812 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5816 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5818 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5820 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5822 */	NdrFcShort( 0x24 ),	/* 36 */
/* 5824 */	0x25,		/* Oi2 Flags:  srv must size, has return, has async uuid, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 5826 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 5828 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5830 */	NdrFcShort( 0xd40 ),	/* Type Offset=3392 */

	/* Parameter pcReturned */

/* 5832 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 5834 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5836 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5838 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5840 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5842 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_Push */

/* 5844 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5846 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5850 */	NdrFcShort( 0x5 ),	/* 5 */
/* 5852 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5854 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5856 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5858 */	0x26,		/* Oi2 Flags:  clt must size, has return, has async uuid, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 5860 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 5862 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5864 */	NdrFcShort( 0xd56 ),	/* Type Offset=3414 */

	/* Parameter cSent */

/* 5866 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5868 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5870 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5872 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5874 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5876 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_Push */

/* 5878 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5880 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5884 */	NdrFcShort( 0x6 ),	/* 6 */
/* 5886 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5888 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5890 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5892 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 5894 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5896 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5898 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Pull */

/* 5900 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5902 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5906 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5908 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 5910 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5912 */	NdrFcShort( 0x24 ),	/* 36 */
/* 5914 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter buf */

/* 5916 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 5918 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5920 */	NdrFcShort( 0xd64 ),	/* Type Offset=3428 */

	/* Parameter cRequest */

/* 5922 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5924 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5926 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcReturned */

/* 5928 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 5930 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5932 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5934 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5936 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5938 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Push */

/* 5940 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5942 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5946 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5948 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5950 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5952 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5954 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 5956 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 5958 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5960 */	NdrFcShort( 0xd7a ),	/* Type Offset=3450 */

	/* Parameter cSent */

/* 5962 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 5964 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5966 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5968 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5970 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5972 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_Pull */

/* 5974 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 5976 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5980 */	NdrFcShort( 0x3 ),	/* 3 */
/* 5982 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5984 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5986 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5988 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x2,		/* 2 */

	/* Parameter cRequest */

/* 5990 */	NdrFcShort( 0x448 ),	/* Flags:  in, base type, split async, */
/* 5992 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5994 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 5996 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 5998 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6000 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_Pull */

/* 6002 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6004 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6008 */	NdrFcShort( 0x4 ),	/* 4 */
/* 6010 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6012 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6014 */	NdrFcShort( 0x24 ),	/* 36 */
/* 6016 */	0x25,		/* Oi2 Flags:  srv must size, has return, has async uuid, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 6018 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 6020 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6022 */	NdrFcShort( 0xd88 ),	/* Type Offset=3464 */

	/* Parameter pcReturned */

/* 6024 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 6026 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6028 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6030 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6032 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6034 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_Push */

/* 6036 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6038 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6042 */	NdrFcShort( 0x5 ),	/* 5 */
/* 6044 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6046 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6048 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6050 */	0x26,		/* Oi2 Flags:  clt must size, has return, has async uuid, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 6052 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 6054 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6056 */	NdrFcShort( 0xd9e ),	/* Type Offset=3486 */

	/* Parameter cSent */

/* 6058 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6060 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6062 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6064 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6066 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6068 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_Push */

/* 6070 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6072 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6076 */	NdrFcShort( 0x6 ),	/* 6 */
/* 6078 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6080 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6082 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6084 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 6086 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6088 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6090 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Pull */

/* 6092 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6094 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6098 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6100 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 6102 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6104 */	NdrFcShort( 0x24 ),	/* 36 */
/* 6106 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter buf */

/* 6108 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 6110 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6112 */	NdrFcShort( 0xdac ),	/* Type Offset=3500 */

	/* Parameter cRequest */

/* 6114 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6116 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6118 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pcReturned */

/* 6120 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 6122 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6124 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6126 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6128 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6130 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Push */

/* 6132 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6134 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6138 */	NdrFcShort( 0x4 ),	/* 4 */
/* 6140 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6142 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6144 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6146 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 6148 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 6150 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6152 */	NdrFcShort( 0xdc2 ),	/* Type Offset=3522 */

	/* Parameter cSent */

/* 6154 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6156 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6158 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6160 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6162 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6164 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_Pull */

/* 6166 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6168 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6172 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6174 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6176 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6178 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6180 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x2,		/* 2 */

	/* Parameter cRequest */

/* 6182 */	NdrFcShort( 0x448 ),	/* Flags:  in, base type, split async, */
/* 6184 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6186 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6188 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6190 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6192 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_Pull */

/* 6194 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6196 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6200 */	NdrFcShort( 0x4 ),	/* 4 */
/* 6202 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6204 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6206 */	NdrFcShort( 0x24 ),	/* 36 */
/* 6208 */	0x25,		/* Oi2 Flags:  srv must size, has return, has async uuid, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 6210 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 6212 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6214 */	NdrFcShort( 0xdd0 ),	/* Type Offset=3536 */

	/* Parameter pcReturned */

/* 6216 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 6218 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6220 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6222 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6224 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6226 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Begin_Push */

/* 6228 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6230 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6234 */	NdrFcShort( 0x5 ),	/* 5 */
/* 6236 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6238 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6240 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6242 */	0x26,		/* Oi2 Flags:  clt must size, has return, has async uuid, */
			0x3,		/* 3 */

	/* Parameter buf */

/* 6244 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 6246 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6248 */	NdrFcShort( 0xde6 ),	/* Type Offset=3558 */

	/* Parameter cSent */

/* 6250 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6252 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6254 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6256 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6258 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6260 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Finish_Push */

/* 6262 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6264 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6268 */	NdrFcShort( 0x6 ),	/* 6 */
/* 6270 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6272 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6274 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6276 */	0x24,		/* Oi2 Flags:  has return, has async uuid, */
			0x1,		/* 1 */

	/* Return value */

/* 6278 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6280 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6282 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ExtractThumbnail */

/* 6284 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6286 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6290 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6292 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 6294 */	NdrFcShort( 0x10 ),	/* 16 */
/* 6296 */	NdrFcShort( 0x40 ),	/* 64 */
/* 6298 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x7,		/* 7 */

	/* Parameter pStg */

/* 6300 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6302 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6304 */	NdrFcShort( 0xdf0 ),	/* Type Offset=3568 */

	/* Parameter ulLength */

/* 6306 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6308 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6310 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ulHeight */

/* 6312 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6314 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6316 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pulOutputLength */

/* 6318 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 6320 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6322 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pulOutputHeight */

/* 6324 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 6326 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 6328 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter phOutputBitmap */

/* 6330 */	NdrFcShort( 0x2113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=8 */
/* 6332 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 6334 */	NdrFcShort( 0xe12 ),	/* Type Offset=3602 */

	/* Return value */

/* 6336 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6338 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 6340 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnFileUpdated */

/* 6342 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6344 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6348 */	NdrFcShort( 0x4 ),	/* 4 */
/* 6350 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6352 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6354 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6356 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pStg */

/* 6358 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6360 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6362 */	NdrFcShort( 0xe1c ),	/* Type Offset=3612 */

	/* Return value */

/* 6364 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6366 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6368 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Dummy */

/* 6370 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6372 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6376 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6378 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6380 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6382 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6384 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter h1 */

/* 6386 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 6388 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6390 */	NdrFcShort( 0xe46 ),	/* Type Offset=3654 */

	/* Parameter h2 */

/* 6392 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 6394 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6396 */	NdrFcShort( 0xe54 ),	/* Type Offset=3668 */

	/* Return value */

/* 6398 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6400 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6402 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ResetInitializerTimeout */

/* 6404 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6406 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6410 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6412 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6414 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6416 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6418 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwSecondsRemaining */

/* 6420 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6422 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6424 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6426 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6428 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6430 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Cache */

/* 6432 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6434 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6438 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6440 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 6442 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6444 */	NdrFcShort( 0x24 ),	/* 36 */
/* 6446 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pformatetc */

/* 6448 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6450 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6452 */	NdrFcShort( 0xe5e ),	/* Type Offset=3678 */

	/* Parameter advf */

/* 6454 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6456 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6458 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pdwConnection */

/* 6460 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 6462 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6464 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6466 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6468 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6470 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Uncache */

/* 6472 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6474 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6478 */	NdrFcShort( 0x4 ),	/* 4 */
/* 6480 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6482 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6484 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6486 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwConnection */

/* 6488 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6490 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6492 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6494 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6496 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6498 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumCache */

/* 6500 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6502 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6506 */	NdrFcShort( 0x5 ),	/* 5 */
/* 6508 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6510 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6512 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6514 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenumSTATDATA */

/* 6516 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 6518 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6520 */	NdrFcShort( 0xe66 ),	/* Type Offset=3686 */

	/* Return value */

/* 6522 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6524 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6526 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure InitCache */

/* 6528 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6530 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6534 */	NdrFcShort( 0x6 ),	/* 6 */
/* 6536 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6538 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6540 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6542 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pDataObject */

/* 6544 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6546 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6548 */	NdrFcShort( 0xe7c ),	/* Type Offset=3708 */

	/* Return value */

/* 6550 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6552 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6554 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetData */

/* 6556 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6558 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6562 */	NdrFcShort( 0x7 ),	/* 7 */
/* 6564 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 6566 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6568 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6570 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pformatetc */

/* 6572 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6574 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6576 */	NdrFcShort( 0xe8e ),	/* Type Offset=3726 */

	/* Parameter pmedium */

/* 6578 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6580 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6582 */	NdrFcShort( 0xe92 ),	/* Type Offset=3730 */

	/* Parameter fRelease */

/* 6584 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6586 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6588 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6590 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6592 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6594 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteUpdateCache */

/* 6596 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6598 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6602 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6604 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 6606 */	NdrFcShort( 0x10 ),	/* 16 */
/* 6608 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6610 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pDataObject */

/* 6612 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6614 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6616 */	NdrFcShort( 0xea4 ),	/* Type Offset=3748 */

	/* Parameter grfUpdf */

/* 6618 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6620 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6622 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pReserved */

/* 6624 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6626 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6628 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6630 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6632 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6634 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DiscardCache */

/* 6636 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6638 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6642 */	NdrFcShort( 0x9 ),	/* 9 */
/* 6644 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6646 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6648 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6650 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwDiscardOptions */

/* 6652 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6654 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6656 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6658 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6660 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6662 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnRun */

/* 6664 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6666 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6670 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6672 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6674 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6676 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6678 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pDataObject */

/* 6680 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6682 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6684 */	NdrFcShort( 0xeb6 ),	/* Type Offset=3766 */

	/* Return value */

/* 6686 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6688 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6690 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnStop */

/* 6692 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6694 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6698 */	NdrFcShort( 0x4 ),	/* 4 */
/* 6700 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6702 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6704 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6706 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 6708 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6710 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6712 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ParseDisplayName */

/* 6714 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6716 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6720 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6722 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 6724 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6726 */	NdrFcShort( 0x24 ),	/* 36 */
/* 6728 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pbc */

/* 6730 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 6732 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6734 */	NdrFcShort( 0xec8 ),	/* Type Offset=3784 */

	/* Parameter pszDisplayName */

/* 6736 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 6738 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6740 */	NdrFcShort( 0xedc ),	/* Type Offset=3804 */

	/* Parameter pchEaten */

/* 6742 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 6744 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6746 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppmkOut */

/* 6748 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 6750 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6752 */	NdrFcShort( 0xee2 ),	/* Type Offset=3810 */

	/* Return value */

/* 6754 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6756 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 6758 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumObjects */

/* 6760 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6762 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6766 */	NdrFcShort( 0x4 ),	/* 4 */
/* 6768 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6770 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6772 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6774 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter grfFlags */

/* 6776 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6778 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6780 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppenum */

/* 6782 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 6784 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6786 */	NdrFcShort( 0xef8 ),	/* Type Offset=3832 */

	/* Return value */

/* 6788 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6790 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6792 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure LockContainer */

/* 6794 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6796 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6800 */	NdrFcShort( 0x5 ),	/* 5 */
/* 6802 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6804 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6806 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6808 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fLock */

/* 6810 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6812 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6814 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6816 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6818 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6820 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SaveObject */

/* 6822 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6824 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6828 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6830 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6832 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6834 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6836 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 6838 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6840 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6842 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetMoniker */

/* 6844 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6846 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6850 */	NdrFcShort( 0x4 ),	/* 4 */
/* 6852 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 6854 */	NdrFcShort( 0x10 ),	/* 16 */
/* 6856 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6858 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter dwAssign */

/* 6860 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6862 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6864 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dwWhichMoniker */

/* 6866 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6868 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6870 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppmk */

/* 6872 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 6874 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6876 */	NdrFcShort( 0xf0e ),	/* Type Offset=3854 */

	/* Return value */

/* 6878 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6880 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 6882 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetContainer */

/* 6884 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6886 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6890 */	NdrFcShort( 0x5 ),	/* 5 */
/* 6892 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6894 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6896 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6898 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppContainer */

/* 6900 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 6902 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6904 */	NdrFcShort( 0xf24 ),	/* Type Offset=3876 */

	/* Return value */

/* 6906 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6908 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6910 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ShowObject */

/* 6912 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6914 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6918 */	NdrFcShort( 0x6 ),	/* 6 */
/* 6920 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6922 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6924 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6926 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 6928 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6930 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6932 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnShowWindow */

/* 6934 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6936 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6940 */	NdrFcShort( 0x7 ),	/* 7 */
/* 6942 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6944 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6946 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6948 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fShow */

/* 6950 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 6952 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6954 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 6956 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6958 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6960 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RequestNewObjectLayout */

/* 6962 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6964 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6968 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6970 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 6972 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6974 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6976 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 6978 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 6980 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 6982 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetClientSite */

/* 6984 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 6986 */	NdrFcLong( 0x0 ),	/* 0 */
/* 6990 */	NdrFcShort( 0x3 ),	/* 3 */
/* 6992 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 6994 */	NdrFcShort( 0x0 ),	/* 0 */
/* 6996 */	NdrFcShort( 0x8 ),	/* 8 */
/* 6998 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pClientSite */

/* 7000 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7002 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7004 */	NdrFcShort( 0xf3a ),	/* Type Offset=3898 */

	/* Return value */

/* 7006 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7008 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7010 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetClientSite */

/* 7012 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7014 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7018 */	NdrFcShort( 0x4 ),	/* 4 */
/* 7020 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7022 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7024 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7026 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppClientSite */

/* 7028 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 7030 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7032 */	NdrFcShort( 0xf4c ),	/* Type Offset=3916 */

	/* Return value */

/* 7034 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7036 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7038 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetHostNames */

/* 7040 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7042 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7046 */	NdrFcShort( 0x5 ),	/* 5 */
/* 7048 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7050 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7052 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7054 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter szContainerApp */

/* 7056 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 7058 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7060 */	NdrFcShort( 0xf64 ),	/* Type Offset=3940 */

	/* Parameter szContainerObj */

/* 7062 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7064 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7066 */	NdrFcShort( 0xf66 ),	/* Type Offset=3942 */

	/* Return value */

/* 7068 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7070 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7072 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Close */

/* 7074 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7076 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7080 */	NdrFcShort( 0x6 ),	/* 6 */
/* 7082 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7084 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7086 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7088 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwSaveOption */

/* 7090 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7092 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7094 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 7096 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7098 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7100 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetMoniker */

/* 7102 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7104 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7108 */	NdrFcShort( 0x7 ),	/* 7 */
/* 7110 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7112 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7114 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7116 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter dwWhichMoniker */

/* 7118 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7120 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7122 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pmk */

/* 7124 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7126 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7128 */	NdrFcShort( 0xf6a ),	/* Type Offset=3946 */

	/* Return value */

/* 7130 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7132 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7134 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetMoniker */

/* 7136 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7138 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7142 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7144 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 7146 */	NdrFcShort( 0x10 ),	/* 16 */
/* 7148 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7150 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter dwAssign */

/* 7152 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7154 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7156 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dwWhichMoniker */

/* 7158 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7160 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7162 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppmk */

/* 7164 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 7166 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7168 */	NdrFcShort( 0xf7c ),	/* Type Offset=3964 */

	/* Return value */

/* 7170 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7172 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7174 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure InitFromData */

/* 7176 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7178 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7182 */	NdrFcShort( 0x9 ),	/* 9 */
/* 7184 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 7186 */	NdrFcShort( 0x10 ),	/* 16 */
/* 7188 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7190 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pDataObject */

/* 7192 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7194 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7196 */	NdrFcShort( 0xf92 ),	/* Type Offset=3986 */

	/* Parameter fCreation */

/* 7198 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7200 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7202 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dwReserved */

/* 7204 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7206 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7208 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 7210 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7212 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7214 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetClipboardData */

/* 7216 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7218 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7222 */	NdrFcShort( 0xa ),	/* 10 */
/* 7224 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7226 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7228 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7230 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter dwReserved */

/* 7232 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7234 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7236 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppDataObject */

/* 7238 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 7240 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7242 */	NdrFcShort( 0xfa4 ),	/* Type Offset=4004 */

	/* Return value */

/* 7244 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7246 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7248 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DoVerb */

/* 7250 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7252 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7256 */	NdrFcShort( 0xb ),	/* 11 */
/* 7258 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 7260 */	NdrFcShort( 0x44 ),	/* 68 */
/* 7262 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7264 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x7,		/* 7 */

	/* Parameter iVerb */

/* 7266 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7268 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7270 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lpmsg */

/* 7272 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7274 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7276 */	NdrFcShort( 0xfba ),	/* Type Offset=4026 */

	/* Parameter pActiveSite */

/* 7278 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7280 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7282 */	NdrFcShort( 0xfea ),	/* Type Offset=4074 */

	/* Parameter lindex */

/* 7284 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7286 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7288 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter hwndParent */

/* 7290 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 7292 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 7294 */	NdrFcShort( 0x1000 ),	/* Type Offset=4096 */

	/* Parameter lprcPosRect */

/* 7296 */	NdrFcShort( 0xa ),	/* Flags:  must free, in, */
/* 7298 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 7300 */	NdrFcShort( 0x100a ),	/* Type Offset=4106 */

	/* Return value */

/* 7302 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7304 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 7306 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumVerbs */

/* 7308 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7310 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7314 */	NdrFcShort( 0xc ),	/* 12 */
/* 7316 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7318 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7320 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7322 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppEnumOleVerb */

/* 7324 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 7326 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7328 */	NdrFcShort( 0x1018 ),	/* Type Offset=4120 */

	/* Return value */

/* 7330 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7332 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7334 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Update */

/* 7336 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7338 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7342 */	NdrFcShort( 0xd ),	/* 13 */
/* 7344 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7346 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7348 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7350 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 7352 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7354 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7356 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsUpToDate */

/* 7358 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7360 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7364 */	NdrFcShort( 0xe ),	/* 14 */
/* 7366 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7368 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7370 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7372 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 7374 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7376 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7378 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetUserClassID */

/* 7380 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7382 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7386 */	NdrFcShort( 0xf ),	/* 15 */
/* 7388 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7390 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7392 */	NdrFcShort( 0x4c ),	/* 76 */
/* 7394 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pClsid */

/* 7396 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 7398 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7400 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Return value */

/* 7402 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7404 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7406 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetUserType */

/* 7408 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7410 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7414 */	NdrFcShort( 0x10 ),	/* 16 */
/* 7416 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7418 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7420 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7422 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x3,		/* 3 */

	/* Parameter dwFormOfType */

/* 7424 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7426 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7428 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pszUserType */

/* 7430 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 7432 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7434 */	NdrFcShort( 0x1032 ),	/* Type Offset=4146 */

	/* Return value */

/* 7436 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7438 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7440 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetExtent */

/* 7442 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7444 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7448 */	NdrFcShort( 0x11 ),	/* 17 */
/* 7450 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7452 */	NdrFcShort( 0x34 ),	/* 52 */
/* 7454 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7456 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter dwDrawAspect */

/* 7458 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7460 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7462 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter psizel */

/* 7464 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 7466 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7468 */	NdrFcShort( 0x103e ),	/* Type Offset=4158 */

	/* Return value */

/* 7470 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7472 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7474 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetExtent */

/* 7476 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7478 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7482 */	NdrFcShort( 0x12 ),	/* 18 */
/* 7484 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7486 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7488 */	NdrFcShort( 0x34 ),	/* 52 */
/* 7490 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter dwDrawAspect */

/* 7492 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7494 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7496 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter psizel */

/* 7498 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 7500 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7502 */	NdrFcShort( 0x103e ),	/* Type Offset=4158 */

	/* Return value */

/* 7504 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7506 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7508 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Advise */

/* 7510 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7512 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7516 */	NdrFcShort( 0x13 ),	/* 19 */
/* 7518 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7520 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7522 */	NdrFcShort( 0x24 ),	/* 36 */
/* 7524 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pAdvSink */

/* 7526 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7528 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7530 */	NdrFcShort( 0x104a ),	/* Type Offset=4170 */

	/* Parameter pdwConnection */

/* 7532 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 7534 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7536 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 7538 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7540 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7542 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Unadvise */

/* 7544 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7546 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7550 */	NdrFcShort( 0x14 ),	/* 20 */
/* 7552 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7554 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7556 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7558 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwConnection */

/* 7560 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7562 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7564 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 7566 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7568 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7570 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnumAdvise */

/* 7572 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7574 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7578 */	NdrFcShort( 0x15 ),	/* 21 */
/* 7580 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7582 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7584 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7586 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenumAdvise */

/* 7588 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 7590 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7592 */	NdrFcShort( 0x1060 ),	/* Type Offset=4192 */

	/* Return value */

/* 7594 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7596 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7598 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetMiscStatus */

/* 7600 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7602 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7606 */	NdrFcShort( 0x16 ),	/* 22 */
/* 7608 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7610 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7612 */	NdrFcShort( 0x24 ),	/* 36 */
/* 7614 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter dwAspect */

/* 7616 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7618 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7620 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pdwStatus */

/* 7622 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 7624 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7626 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 7628 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7630 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7632 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetColorScheme */

/* 7634 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7636 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7640 */	NdrFcShort( 0x17 ),	/* 23 */
/* 7642 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7644 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7646 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7648 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pLogpal */

/* 7650 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 7652 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7654 */	NdrFcShort( 0xa0c ),	/* Type Offset=2572 */

	/* Return value */

/* 7656 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7658 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7660 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetWindow */

/* 7662 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7664 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 7668 */	NdrFcShort( 0x3 ),	/* 3 */
/* 7670 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7672 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7674 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7676 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter phwnd */

/* 7678 */	NdrFcShort( 0x2113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=8 */
/* 7680 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7682 */	NdrFcShort( 0x1086 ),	/* Type Offset=4230 */

	/* Return value */

/* 7684 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7686 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7688 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ContextSensitiveHelp */

/* 7690 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7692 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7696 */	NdrFcShort( 0x4 ),	/* 4 */
/* 7698 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7700 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7702 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7704 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fEnterMode */

/* 7706 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7708 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7710 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 7712 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7714 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7716 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetUpdateOptions */

/* 7718 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7720 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7724 */	NdrFcShort( 0x3 ),	/* 3 */
/* 7726 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7728 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7730 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7732 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwUpdateOpt */

/* 7734 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7736 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7738 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 7740 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7742 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7744 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetUpdateOptions */

/* 7746 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7748 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7752 */	NdrFcShort( 0x4 ),	/* 4 */
/* 7754 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7756 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7758 */	NdrFcShort( 0x24 ),	/* 36 */
/* 7760 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pdwUpdateOpt */

/* 7762 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 7764 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7766 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 7768 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7770 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7772 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetSourceMoniker */

/* 7774 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7776 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7780 */	NdrFcShort( 0x5 ),	/* 5 */
/* 7782 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7784 */	NdrFcShort( 0x44 ),	/* 68 */
/* 7786 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7788 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pmk */

/* 7790 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7792 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7794 */	NdrFcShort( 0x1094 ),	/* Type Offset=4244 */

	/* Parameter rclsid */

/* 7796 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 7798 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7800 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Return value */

/* 7802 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7804 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7806 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetSourceMoniker */

/* 7808 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7810 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7814 */	NdrFcShort( 0x6 ),	/* 6 */
/* 7816 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7818 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7820 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7822 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppmk */

/* 7824 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 7826 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7828 */	NdrFcShort( 0x10aa ),	/* Type Offset=4266 */

	/* Return value */

/* 7830 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7832 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7834 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetSourceDisplayName */

/* 7836 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7838 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7842 */	NdrFcShort( 0x7 ),	/* 7 */
/* 7844 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7846 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7848 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7850 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pszStatusText */

/* 7852 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 7854 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7856 */	NdrFcShort( 0x10c2 ),	/* Type Offset=4290 */

	/* Return value */

/* 7858 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7860 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7862 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetSourceDisplayName */

/* 7864 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7866 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7870 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7872 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7874 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7876 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7878 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppszDisplayName */

/* 7880 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 7882 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7884 */	NdrFcShort( 0x10c4 ),	/* Type Offset=4292 */

	/* Return value */

/* 7886 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7888 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7890 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure BindToSource */

/* 7892 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7894 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7898 */	NdrFcShort( 0x9 ),	/* 9 */
/* 7900 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 7902 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7904 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7906 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter bindflags */

/* 7908 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 7910 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7912 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pbc */

/* 7914 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 7916 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7918 */	NdrFcShort( 0x10cc ),	/* Type Offset=4300 */

	/* Return value */

/* 7920 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7922 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7924 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure BindIfRunning */

/* 7926 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7928 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7932 */	NdrFcShort( 0xa ),	/* 10 */
/* 7934 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7936 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7938 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7940 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 7942 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7944 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7946 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetBoundSource */

/* 7948 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7950 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7954 */	NdrFcShort( 0xb ),	/* 11 */
/* 7956 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 7958 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7960 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7962 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppunk */

/* 7964 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 7966 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7968 */	NdrFcShort( 0x10de ),	/* Type Offset=4318 */

	/* Return value */

/* 7970 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7972 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7974 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure UnbindSource */

/* 7976 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 7978 */	NdrFcLong( 0x0 ),	/* 0 */
/* 7982 */	NdrFcShort( 0xc ),	/* 12 */
/* 7984 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 7986 */	NdrFcShort( 0x0 ),	/* 0 */
/* 7988 */	NdrFcShort( 0x8 ),	/* 8 */
/* 7990 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 7992 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 7994 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 7996 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Update */

/* 7998 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8000 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8004 */	NdrFcShort( 0xd ),	/* 13 */
/* 8006 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8008 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8010 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8012 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pbc */

/* 8014 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 8016 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8018 */	NdrFcShort( 0x10f4 ),	/* Type Offset=4340 */

	/* Return value */

/* 8020 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8022 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8024 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetObject */

/* 8026 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8028 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8032 */	NdrFcShort( 0x6 ),	/* 6 */
/* 8034 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 8036 */	NdrFcShort( 0x4c ),	/* 76 */
/* 8038 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8040 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x6,		/* 6 */

	/* Parameter pszItem */

/* 8042 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 8044 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8046 */	NdrFcShort( 0x1108 ),	/* Type Offset=4360 */

	/* Parameter dwSpeedNeeded */

/* 8048 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 8050 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8052 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pbc */

/* 8054 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 8056 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8058 */	NdrFcShort( 0x110a ),	/* Type Offset=4362 */

	/* Parameter riid */

/* 8060 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 8062 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8064 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppvObject */

/* 8066 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 8068 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 8070 */	NdrFcShort( 0x1120 ),	/* Type Offset=4384 */

	/* Return value */

/* 8072 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8074 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 8076 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetObjectStorage */

/* 8078 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8080 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8084 */	NdrFcShort( 0x7 ),	/* 7 */
/* 8086 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 8088 */	NdrFcShort( 0x44 ),	/* 68 */
/* 8090 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8092 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pszItem */

/* 8094 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 8096 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8098 */	NdrFcShort( 0x112c ),	/* Type Offset=4396 */

	/* Parameter pbc */

/* 8100 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 8102 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8104 */	NdrFcShort( 0x112e ),	/* Type Offset=4398 */

	/* Parameter riid */

/* 8106 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 8108 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8110 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppvStorage */

/* 8112 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 8114 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8116 */	NdrFcShort( 0x1144 ),	/* Type Offset=4420 */

	/* Return value */

/* 8118 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8120 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 8122 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure IsRunning */

/* 8124 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8126 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8130 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8132 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8134 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8136 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8138 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pszItem */

/* 8140 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 8142 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8144 */	NdrFcShort( 0x1150 ),	/* Type Offset=4432 */

	/* Return value */

/* 8146 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8148 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8150 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetBorder */

/* 8152 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8154 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8158 */	NdrFcShort( 0x5 ),	/* 5 */
/* 8160 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8162 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8164 */	NdrFcShort( 0x3c ),	/* 60 */
/* 8166 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter lprectBorder */

/* 8168 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 8170 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8172 */	NdrFcShort( 0x100e ),	/* Type Offset=4110 */

	/* Return value */

/* 8174 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8176 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8178 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RequestBorderSpace */

/* 8180 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8182 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8186 */	NdrFcShort( 0x6 ),	/* 6 */
/* 8188 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8190 */	NdrFcShort( 0x34 ),	/* 52 */
/* 8192 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8194 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pborderwidths */

/* 8196 */	NdrFcShort( 0xa ),	/* Flags:  must free, in, */
/* 8198 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8200 */	NdrFcShort( 0x1156 ),	/* Type Offset=4438 */

	/* Return value */

/* 8202 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8204 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8206 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetBorderSpace */

/* 8208 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8210 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8214 */	NdrFcShort( 0x7 ),	/* 7 */
/* 8216 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8218 */	NdrFcShort( 0x34 ),	/* 52 */
/* 8220 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8222 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pborderwidths */

/* 8224 */	NdrFcShort( 0xa ),	/* Flags:  must free, in, */
/* 8226 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8228 */	NdrFcShort( 0x115a ),	/* Type Offset=4442 */

	/* Return value */

/* 8230 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8232 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8234 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetActiveObject */

/* 8236 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8238 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8242 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8244 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8246 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8248 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8250 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pActiveObject */

/* 8252 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 8254 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8256 */	NdrFcShort( 0x115e ),	/* Type Offset=4446 */

	/* Parameter pszObjName */

/* 8258 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 8260 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8262 */	NdrFcShort( 0x1170 ),	/* Type Offset=4464 */

	/* Return value */

/* 8264 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8266 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8268 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteTranslateAccelerator */

/* 8270 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8272 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8276 */	NdrFcShort( 0x5 ),	/* 5 */
/* 8278 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8280 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8282 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8284 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8286 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8288 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8290 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnFrameWindowActivate */

/* 8292 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8294 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8298 */	NdrFcShort( 0x6 ),	/* 6 */
/* 8300 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8302 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8304 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8306 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fActivate */

/* 8308 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 8310 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8312 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 8314 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8316 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8318 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnDocWindowActivate */

/* 8320 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8322 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8326 */	NdrFcShort( 0x7 ),	/* 7 */
/* 8328 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8330 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8332 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8334 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fActivate */

/* 8336 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 8338 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8340 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 8342 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8344 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8346 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteResizeBorder */

/* 8348 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8350 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8354 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8356 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 8358 */	NdrFcShort( 0x80 ),	/* 128 */
/* 8360 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8362 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter prcBorder */

/* 8364 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 8366 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8368 */	NdrFcShort( 0x100e ),	/* Type Offset=4110 */

	/* Parameter riid */

/* 8370 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 8372 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8374 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter pUIWindow */

/* 8376 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 8378 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8380 */	NdrFcShort( 0x117c ),	/* Type Offset=4476 */

	/* Parameter fFrameWindow */

/* 8382 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 8384 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8386 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 8388 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8390 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 8392 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnableModeless */

/* 8394 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8396 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8400 */	NdrFcShort( 0x9 ),	/* 9 */
/* 8402 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8404 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8406 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8408 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fEnable */

/* 8410 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 8412 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8414 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 8416 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8418 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8420 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure InsertMenus */

/* 8422 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8424 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8428 */	NdrFcShort( 0x9 ),	/* 9 */
/* 8430 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8432 */	NdrFcShort( 0x4c ),	/* 76 */
/* 8434 */	NdrFcShort( 0x54 ),	/* 84 */
/* 8436 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter hmenuShared */

/* 8438 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 8440 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8442 */	NdrFcShort( 0x1186 ),	/* Type Offset=4486 */

	/* Parameter lpMenuWidths */

/* 8444 */	NdrFcShort( 0x11a ),	/* Flags:  must free, in, out, simple ref, */
/* 8446 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8448 */	NdrFcShort( 0x119a ),	/* Type Offset=4506 */

	/* Return value */

/* 8450 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8452 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8454 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetMenu */

/* 8456 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8458 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8462 */	NdrFcShort( 0xa ),	/* 10 */
/* 8464 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 8466 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8468 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8470 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter hmenuShared */

/* 8472 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 8474 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8476 */	NdrFcShort( 0x11a8 ),	/* Type Offset=4520 */

	/* Parameter holemenu */

/* 8478 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 8480 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8482 */	NdrFcShort( 0x11b6 ),	/* Type Offset=4534 */

	/* Parameter hwndActiveObject */

/* 8484 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 8486 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8488 */	NdrFcShort( 0x11c4 ),	/* Type Offset=4548 */

	/* Return value */

/* 8490 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8492 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8494 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoveMenus */

/* 8496 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8498 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8502 */	NdrFcShort( 0xb ),	/* 11 */
/* 8504 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8506 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8508 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8510 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter hmenuShared */

/* 8512 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 8514 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8516 */	NdrFcShort( 0x11d2 ),	/* Type Offset=4562 */

	/* Return value */

/* 8518 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8520 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8522 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetStatusText */

/* 8524 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8526 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8530 */	NdrFcShort( 0xc ),	/* 12 */
/* 8532 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8534 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8536 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8538 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pszStatusText */

/* 8540 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 8542 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8544 */	NdrFcShort( 0x11dc ),	/* Type Offset=4572 */

	/* Return value */

/* 8546 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8548 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8550 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure EnableModeless */

/* 8552 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8554 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8558 */	NdrFcShort( 0xd ),	/* 13 */
/* 8560 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8562 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8564 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8566 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fEnable */

/* 8568 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 8570 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8572 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 8574 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8576 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8578 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure TranslateAccelerator */

/* 8580 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8582 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8586 */	NdrFcShort( 0xe ),	/* 14 */
/* 8588 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8590 */	NdrFcShort( 0x6 ),	/* 6 */
/* 8592 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8594 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter lpmsg */

/* 8596 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 8598 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8600 */	NdrFcShort( 0xfd4 ),	/* Type Offset=4052 */

	/* Parameter wID */

/* 8602 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 8604 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8606 */	0x6,		/* FC_SHORT */
			0x0,		/* 0 */

	/* Return value */

/* 8608 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8610 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8612 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure InPlaceDeactivate */

/* 8614 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8616 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8620 */	NdrFcShort( 0x5 ),	/* 5 */
/* 8622 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8624 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8626 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8628 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8630 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8632 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8634 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure UIDeactivate */

/* 8636 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8638 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8642 */	NdrFcShort( 0x6 ),	/* 6 */
/* 8644 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8646 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8648 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8650 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8652 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8654 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8656 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetObjectRects */

/* 8658 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8660 */	NdrFcLong( 0x20000000 ),	/* 536870912 */
/* 8664 */	NdrFcShort( 0x7 ),	/* 7 */
/* 8666 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8668 */	NdrFcShort( 0x68 ),	/* 104 */
/* 8670 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8672 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter lprcPosRect */

/* 8674 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 8676 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8678 */	NdrFcShort( 0x100e ),	/* Type Offset=4110 */

	/* Parameter lprcClipRect */

/* 8680 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 8682 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8684 */	NdrFcShort( 0x100e ),	/* Type Offset=4110 */

	/* Return value */

/* 8686 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8688 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8690 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ReactivateAndUndo */

/* 8692 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8694 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8698 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8700 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8702 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8704 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8706 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8708 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8710 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8712 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure CanInPlaceActivate */

/* 8714 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8716 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8720 */	NdrFcShort( 0x5 ),	/* 5 */
/* 8722 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8724 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8726 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8728 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8730 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8732 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8734 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnInPlaceActivate */

/* 8736 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8738 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8742 */	NdrFcShort( 0x6 ),	/* 6 */
/* 8744 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8746 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8748 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8750 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8752 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8754 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8756 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnUIActivate */

/* 8758 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8760 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8764 */	NdrFcShort( 0x7 ),	/* 7 */
/* 8766 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8768 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8770 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8772 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8774 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8776 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8778 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetWindowContext */

/* 8780 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8782 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8786 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8788 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 8790 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8792 */	NdrFcShort( 0x70 ),	/* 112 */
/* 8794 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x6,		/* 6 */

	/* Parameter ppFrame */

/* 8796 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 8798 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8800 */	NdrFcShort( 0x11ec ),	/* Type Offset=4588 */

	/* Parameter ppDoc */

/* 8802 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 8804 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8806 */	NdrFcShort( 0x1202 ),	/* Type Offset=4610 */

	/* Parameter lprcPosRect */

/* 8808 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 8810 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8812 */	NdrFcShort( 0x100e ),	/* Type Offset=4110 */

	/* Parameter lprcClipRect */

/* 8814 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 8816 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8818 */	NdrFcShort( 0x100e ),	/* Type Offset=4110 */

	/* Parameter lpFrameInfo */

/* 8820 */	NdrFcShort( 0x11b ),	/* Flags:  must size, must free, in, out, simple ref, */
/* 8822 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 8824 */	NdrFcShort( 0x1240 ),	/* Type Offset=4672 */

	/* Return value */

/* 8826 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8828 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 8830 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Scroll */

/* 8832 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8834 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8838 */	NdrFcShort( 0x9 ),	/* 9 */
/* 8840 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 8842 */	NdrFcShort( 0x18 ),	/* 24 */
/* 8844 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8846 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter scrollExtant */

/* 8848 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 8850 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8852 */	NdrFcShort( 0x1254 ),	/* Type Offset=4692 */

	/* Return value */

/* 8854 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8856 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8858 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnUIDeactivate */

/* 8860 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8862 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8866 */	NdrFcShort( 0xa ),	/* 10 */
/* 8868 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8870 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8872 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8874 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter fUndoable */

/* 8876 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 8878 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8880 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 8882 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8884 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8886 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnInPlaceDeactivate */

/* 8888 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8890 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8894 */	NdrFcShort( 0xb ),	/* 11 */
/* 8896 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8898 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8900 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8902 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8904 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8906 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8908 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DiscardUndoState */

/* 8910 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8912 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8916 */	NdrFcShort( 0xc ),	/* 12 */
/* 8918 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8920 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8922 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8924 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8926 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8928 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8930 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DeactivateAndUndo */

/* 8932 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8934 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8938 */	NdrFcShort( 0xd ),	/* 13 */
/* 8940 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8942 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8944 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8946 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8948 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8950 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8952 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure OnPosRectChange */

/* 8954 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8956 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8960 */	NdrFcShort( 0xe ),	/* 14 */
/* 8962 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 8964 */	NdrFcShort( 0x34 ),	/* 52 */
/* 8966 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8968 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter lprcPosRect */

/* 8970 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 8972 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 8974 */	NdrFcShort( 0x100e ),	/* Type Offset=4110 */

	/* Return value */

/* 8976 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 8978 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8980 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure FContinue */

/* 8982 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 8984 */	NdrFcLong( 0x0 ),	/* 0 */
/* 8988 */	NdrFcShort( 0x3 ),	/* 3 */
/* 8990 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 8992 */	NdrFcShort( 0x0 ),	/* 0 */
/* 8994 */	NdrFcShort( 0x8 ),	/* 8 */
/* 8996 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 8998 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9000 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9002 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteDraw */

/* 9004 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9006 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9010 */	NdrFcShort( 0x3 ),	/* 3 */
/* 9012 */	NdrFcShort( 0x2c ),	/* x86 Stack size/offset = 44 */
/* 9014 */	NdrFcShort( 0x90 ),	/* 144 */
/* 9016 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9018 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0xa,		/* 10 */

	/* Parameter dwDrawAspect */

/* 9020 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9022 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9024 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lindex */

/* 9026 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9028 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9030 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pvAspect */

/* 9032 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9034 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9036 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ptd */

/* 9038 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9040 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9042 */	NdrFcShort( 0x1260 ),	/* Type Offset=4704 */

	/* Parameter hdcTargetDev */

/* 9044 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9046 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9048 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter hdcDraw */

/* 9050 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9052 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9054 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lprcBounds */

/* 9056 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 9058 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 9060 */	NdrFcShort( 0x1268 ),	/* Type Offset=4712 */

	/* Parameter lprcWBounds */

/* 9062 */	NdrFcShort( 0xa ),	/* Flags:  must free, in, */
/* 9064 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 9066 */	NdrFcShort( 0x1272 ),	/* Type Offset=4722 */

	/* Parameter pContinue */

/* 9068 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9070 */	NdrFcShort( 0x24 ),	/* x86 Stack size/offset = 36 */
/* 9072 */	NdrFcShort( 0x1276 ),	/* Type Offset=4726 */

	/* Return value */

/* 9074 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9076 */	NdrFcShort( 0x28 ),	/* x86 Stack size/offset = 40 */
/* 9078 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteGetColorSet */

/* 9080 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9082 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9086 */	NdrFcShort( 0x4 ),	/* 4 */
/* 9088 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 9090 */	NdrFcShort( 0x20 ),	/* 32 */
/* 9092 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9094 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x7,		/* 7 */

	/* Parameter dwDrawAspect */

/* 9096 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9098 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9100 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lindex */

/* 9102 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9104 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9106 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pvAspect */

/* 9108 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9110 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9112 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ptd */

/* 9114 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9116 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9118 */	NdrFcShort( 0x1288 ),	/* Type Offset=4744 */

	/* Parameter hicTargetDev */

/* 9120 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9122 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9124 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppColorSet */

/* 9126 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 9128 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9130 */	NdrFcShort( 0x128c ),	/* Type Offset=4748 */

	/* Return value */

/* 9132 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9134 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 9136 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteFreeze */

/* 9138 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9140 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9144 */	NdrFcShort( 0x5 ),	/* 5 */
/* 9146 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9148 */	NdrFcShort( 0x18 ),	/* 24 */
/* 9150 */	NdrFcShort( 0x24 ),	/* 36 */
/* 9152 */	0x4,		/* Oi2 Flags:  has return, */
			0x5,		/* 5 */

	/* Parameter dwDrawAspect */

/* 9154 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9156 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9158 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lindex */

/* 9160 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9162 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9164 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pvAspect */

/* 9166 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9168 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9170 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pdwFreeze */

/* 9172 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 9174 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9176 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9178 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9180 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9182 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Unfreeze */

/* 9184 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9186 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9190 */	NdrFcShort( 0x6 ),	/* 6 */
/* 9192 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9194 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9196 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9198 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwFreeze */

/* 9200 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9202 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9204 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9206 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9208 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9210 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetAdvise */

/* 9212 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9214 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9218 */	NdrFcShort( 0x7 ),	/* 7 */
/* 9220 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9222 */	NdrFcShort( 0x10 ),	/* 16 */
/* 9224 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9226 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter aspects */

/* 9228 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9230 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9232 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter advf */

/* 9234 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9236 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9238 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pAdvSink */

/* 9240 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9242 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9244 */	NdrFcShort( 0x1298 ),	/* Type Offset=4760 */

	/* Return value */

/* 9246 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9248 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9250 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteGetAdvise */

/* 9252 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9254 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9258 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9260 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9262 */	NdrFcShort( 0x0 ),	/* 0 */
/* 9264 */	NdrFcShort( 0x40 ),	/* 64 */
/* 9266 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter pAspects */

/* 9268 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 9270 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9272 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pAdvf */

/* 9274 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 9276 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9278 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppAdvSink */

/* 9280 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 9282 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9284 */	NdrFcShort( 0x12b2 ),	/* Type Offset=4786 */

	/* Return value */

/* 9286 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9288 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9290 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetExtent */

/* 9292 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9294 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9298 */	NdrFcShort( 0x9 ),	/* 9 */
/* 9300 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9302 */	NdrFcShort( 0x10 ),	/* 16 */
/* 9304 */	NdrFcShort( 0x34 ),	/* 52 */
/* 9306 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter dwDrawAspect */

/* 9308 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9310 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9312 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter lindex */

/* 9314 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9316 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9318 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ptd */

/* 9320 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9322 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9324 */	NdrFcShort( 0x12c8 ),	/* Type Offset=4808 */

	/* Parameter lpsizel */

/* 9326 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 9328 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9330 */	NdrFcShort( 0x103e ),	/* Type Offset=4158 */

	/* Return value */

/* 9332 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9334 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9336 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DragEnter */

/* 9338 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9340 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9344 */	NdrFcShort( 0x3 ),	/* 3 */
/* 9346 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 9348 */	NdrFcShort( 0x3c ),	/* 60 */
/* 9350 */	NdrFcShort( 0x24 ),	/* 36 */
/* 9352 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pDataObj */

/* 9354 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9356 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9358 */	NdrFcShort( 0x12d0 ),	/* Type Offset=4816 */

	/* Parameter grfKeyState */

/* 9360 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9362 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9364 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pt */

/* 9366 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 9368 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9370 */	NdrFcShort( 0x12e2 ),	/* Type Offset=4834 */

	/* Parameter pdwEffect */

/* 9372 */	NdrFcShort( 0x158 ),	/* Flags:  in, out, base type, simple ref, */
/* 9374 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9376 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9378 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9380 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9382 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DragOver */

/* 9384 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9386 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9390 */	NdrFcShort( 0x4 ),	/* 4 */
/* 9392 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9394 */	NdrFcShort( 0x3c ),	/* 60 */
/* 9396 */	NdrFcShort( 0x24 ),	/* 36 */
/* 9398 */	0x4,		/* Oi2 Flags:  has return, */
			0x4,		/* 4 */

	/* Parameter grfKeyState */

/* 9400 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9402 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9404 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pt */

/* 9406 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 9408 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9410 */	NdrFcShort( 0x12e2 ),	/* Type Offset=4834 */

	/* Parameter pdwEffect */

/* 9412 */	NdrFcShort( 0x158 ),	/* Flags:  in, out, base type, simple ref, */
/* 9414 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9416 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9418 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9420 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9422 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DragLeave */

/* 9424 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9426 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9430 */	NdrFcShort( 0x5 ),	/* 5 */
/* 9432 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9434 */	NdrFcShort( 0x0 ),	/* 0 */
/* 9436 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9438 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 9440 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9442 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9444 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Drop */

/* 9446 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9448 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9452 */	NdrFcShort( 0x6 ),	/* 6 */
/* 9454 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 9456 */	NdrFcShort( 0x3c ),	/* 60 */
/* 9458 */	NdrFcShort( 0x24 ),	/* 36 */
/* 9460 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter pDataObj */

/* 9462 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9464 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9466 */	NdrFcShort( 0x12f2 ),	/* Type Offset=4850 */

	/* Parameter grfKeyState */

/* 9468 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9470 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9472 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pt */

/* 9474 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 9476 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9478 */	NdrFcShort( 0x12e2 ),	/* Type Offset=4834 */

	/* Parameter pdwEffect */

/* 9480 */	NdrFcShort( 0x158 ),	/* Flags:  in, out, base type, simple ref, */
/* 9482 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9484 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9486 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9488 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9490 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 9492 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9494 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9498 */	NdrFcShort( 0x3 ),	/* 3 */
/* 9500 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9502 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9504 */	NdrFcShort( 0x24 ),	/* 36 */
/* 9506 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 9508 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9510 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9512 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 9514 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 9516 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9518 */	NdrFcShort( 0x1322 ),	/* Type Offset=4898 */

	/* Parameter pceltFetched */

/* 9520 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 9522 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9524 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9526 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9528 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9530 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 9532 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9534 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9538 */	NdrFcShort( 0x4 ),	/* 4 */
/* 9540 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9542 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9544 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9546 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 9548 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9550 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9552 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9554 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9556 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9558 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 9560 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9562 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9566 */	NdrFcShort( 0x5 ),	/* 5 */
/* 9568 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9570 */	NdrFcShort( 0x0 ),	/* 0 */
/* 9572 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9574 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 9576 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9578 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9580 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 9582 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9584 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9588 */	NdrFcShort( 0x6 ),	/* 6 */
/* 9590 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9592 */	NdrFcShort( 0x0 ),	/* 0 */
/* 9594 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9596 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 9598 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 9600 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9602 */	NdrFcShort( 0x134a ),	/* Type Offset=4938 */

	/* Return value */

/* 9604 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9606 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9608 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Next */

/* 9610 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9612 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9616 */	NdrFcShort( 0x3 ),	/* 3 */
/* 9618 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9620 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9622 */	NdrFcShort( 0x24 ),	/* 36 */
/* 9624 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 9626 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9628 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9630 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pContextProperties */

/* 9632 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 9634 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9636 */	NdrFcShort( 0x1388 ),	/* Type Offset=5000 */

	/* Parameter pceltFetched */

/* 9638 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 9640 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9642 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9644 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9646 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9648 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 9650 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9652 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9656 */	NdrFcShort( 0x4 ),	/* 4 */
/* 9658 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9660 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9662 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9664 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 9666 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9668 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9670 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9672 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9674 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9676 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 9678 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9680 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9684 */	NdrFcShort( 0x5 ),	/* 5 */
/* 9686 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9688 */	NdrFcShort( 0x0 ),	/* 0 */
/* 9690 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9692 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 9694 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9696 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9698 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 9700 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9702 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9706 */	NdrFcShort( 0x6 ),	/* 6 */
/* 9708 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9710 */	NdrFcShort( 0x0 ),	/* 0 */
/* 9712 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9714 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppEnumContextProps */

/* 9716 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 9718 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9720 */	NdrFcShort( 0x139e ),	/* Type Offset=5022 */

	/* Return value */

/* 9722 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9724 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9726 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Count */

/* 9728 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9730 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9734 */	NdrFcShort( 0x7 ),	/* 7 */
/* 9736 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9738 */	NdrFcShort( 0x0 ),	/* 0 */
/* 9740 */	NdrFcShort( 0x24 ),	/* 36 */
/* 9742 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pcelt */

/* 9744 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 9746 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9748 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 9750 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9752 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9754 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemQueryInterface */

/* 9756 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9758 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9762 */	NdrFcShort( 0x3 ),	/* 3 */
/* 9764 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 9766 */	NdrFcShort( 0x52 ),	/* 82 */
/* 9768 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9770 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x6,		/* 6 */

	/* Parameter ripid */

/* 9772 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 9774 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9776 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter cRefs */

/* 9778 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9780 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9782 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter cIids */

/* 9784 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9786 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9788 */	0x6,		/* FC_SHORT */
			0x0,		/* 0 */

	/* Parameter iids */

/* 9790 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 9792 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9794 */	NdrFcShort( 0x13c0 ),	/* Type Offset=5056 */

	/* Parameter ppQIResults */

/* 9796 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 9798 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9800 */	NdrFcShort( 0x13ce ),	/* Type Offset=5070 */

	/* Return value */

/* 9802 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9804 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9806 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemAddRef */

/* 9808 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9810 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9814 */	NdrFcShort( 0x4 ),	/* 4 */
/* 9816 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9818 */	NdrFcShort( 0x6 ),	/* 6 */
/* 9820 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9822 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter cInterfaceRefs */

/* 9824 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9826 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9828 */	0x6,		/* FC_SHORT */
			0x0,		/* 0 */

	/* Parameter InterfaceRefs */

/* 9830 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9832 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9834 */	NdrFcShort( 0x140a ),	/* Type Offset=5130 */

	/* Parameter pResults */

/* 9836 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 9838 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9840 */	NdrFcShort( 0x141c ),	/* Type Offset=5148 */

	/* Return value */

/* 9842 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9844 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9846 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemRelease */

/* 9848 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9850 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9854 */	NdrFcShort( 0x5 ),	/* 5 */
/* 9856 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9858 */	NdrFcShort( 0x6 ),	/* 6 */
/* 9860 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9862 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter cInterfaceRefs */

/* 9864 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9866 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9868 */	0x6,		/* FC_SHORT */
			0x0,		/* 0 */

	/* Parameter InterfaceRefs */

/* 9870 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9872 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9874 */	NdrFcShort( 0x1426 ),	/* Type Offset=5158 */

	/* Return value */

/* 9876 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9878 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9880 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemQueryInterface2 */

/* 9882 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9884 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9888 */	NdrFcShort( 0x6 ),	/* 6 */
/* 9890 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 9892 */	NdrFcShort( 0x4a ),	/* 74 */
/* 9894 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9896 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x6,		/* 6 */

	/* Parameter ripid */

/* 9898 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 9900 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9902 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter cIids */

/* 9904 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9906 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9908 */	0x6,		/* FC_SHORT */
			0x0,		/* 0 */

	/* Parameter iids */

/* 9910 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 9912 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9914 */	NdrFcShort( 0x143c ),	/* Type Offset=5180 */

	/* Parameter phr */

/* 9916 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 9918 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9920 */	NdrFcShort( 0x144e ),	/* Type Offset=5198 */

	/* Parameter ppMIF */

/* 9922 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 9924 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9926 */	NdrFcShort( 0x146e ),	/* Type Offset=5230 */

	/* Return value */

/* 9928 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9930 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 9932 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteQI */

/* 9934 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9936 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9940 */	NdrFcShort( 0x3 ),	/* 3 */
/* 9942 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 9944 */	NdrFcShort( 0x6 ),	/* 6 */
/* 9946 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9948 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter cIids */

/* 9950 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 9952 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9954 */	0x6,		/* FC_SHORT */
			0x0,		/* 0 */

	/* Parameter iids */

/* 9956 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 9958 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 9960 */	NdrFcShort( 0x1490 ),	/* Type Offset=5264 */

	/* Parameter ppQIResults */

/* 9962 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 9964 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 9966 */	NdrFcShort( 0x149e ),	/* Type Offset=5278 */

	/* Return value */

/* 9968 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 9970 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9972 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetClassObject */

/* 9974 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 9976 */	NdrFcLong( 0x0 ),	/* 0 */
/* 9980 */	NdrFcShort( 0x3 ),	/* 3 */
/* 9982 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 9984 */	NdrFcShort( 0x0 ),	/* 0 */
/* 9986 */	NdrFcShort( 0x8 ),	/* 8 */
/* 9988 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pActProperties */

/* 9990 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 9992 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 9994 */	NdrFcShort( 0x14be ),	/* Type Offset=5310 */

	/* Parameter ppActProperties */

/* 9996 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 9998 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10000 */	NdrFcShort( 0x14d0 ),	/* Type Offset=5328 */

	/* Return value */

/* 10002 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10004 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10006 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure CreateInstance */

/* 10008 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10010 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10014 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10016 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10018 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10020 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10022 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pUnkOuter */

/* 10024 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10026 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10028 */	NdrFcShort( 0x14e6 ),	/* Type Offset=5350 */

	/* Parameter pActProperties */

/* 10030 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10032 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10034 */	NdrFcShort( 0x14f8 ),	/* Type Offset=5368 */

	/* Parameter ppActProperties */

/* 10036 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 10038 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10040 */	NdrFcShort( 0x150a ),	/* Type Offset=5386 */

	/* Return value */

/* 10042 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10044 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10046 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetStageAndIndex */

/* 10048 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10050 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10054 */	NdrFcShort( 0x3 ),	/* 3 */
/* 10056 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10058 */	NdrFcShort( 0xe ),	/* 14 */
/* 10060 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10062 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter stage */

/* 10064 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10066 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10068 */	0xd,		/* FC_ENUM16 */
			0x0,		/* 0 */

	/* Parameter index */

/* 10070 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10072 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10074 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10076 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10078 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10080 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetStage */

/* 10082 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10084 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10088 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10090 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10092 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10094 */	NdrFcShort( 0x22 ),	/* 34 */
/* 10096 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pstage */

/* 10098 */	NdrFcShort( 0x2010 ),	/* Flags:  out, srv alloc size=8 */
/* 10100 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10102 */	NdrFcShort( 0x1520 ),	/* Type Offset=5408 */

	/* Return value */

/* 10104 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10106 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10108 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetIndex */

/* 10110 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10112 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10116 */	NdrFcShort( 0x5 ),	/* 5 */
/* 10118 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10120 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10122 */	NdrFcShort( 0x24 ),	/* 36 */
/* 10124 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pindex */

/* 10126 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 10128 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10130 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10132 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10134 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10136 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure AddActivationAgent */

/* 10138 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10140 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10144 */	NdrFcShort( 0x3 ),	/* 3 */
/* 10146 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10148 */	NdrFcShort( 0x1c ),	/* 28 */
/* 10150 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10152 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pSidList */

/* 10154 */	NdrFcShort( 0x148 ),	/* Flags:  in, base type, simple ref, */
/* 10156 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10158 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10160 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10162 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10164 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetActivationAgentCount */

/* 10166 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10168 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10172 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10174 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10176 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10178 */	NdrFcShort( 0x24 ),	/* 36 */
/* 10180 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pulCount */

/* 10182 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 10184 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10186 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10188 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10190 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10192 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetActivationAgents */

/* 10194 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10196 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10200 */	NdrFcShort( 0x5 ),	/* 5 */
/* 10202 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10204 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10206 */	NdrFcShort( 0x4c ),	/* 76 */
/* 10208 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter prgSidList */

/* 10210 */	NdrFcShort( 0x2012 ),	/* Flags:  must free, out, srv alloc size=8 */
/* 10212 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10214 */	NdrFcShort( 0x1530 ),	/* Type Offset=5424 */

	/* Return value */

/* 10216 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10218 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10220 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ObjectServerLoadDll */

/* 10222 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10224 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10228 */	NdrFcShort( 0x5 ),	/* 5 */
/* 10230 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10232 */	NdrFcShort( 0x44 ),	/* 68 */
/* 10234 */	NdrFcShort( 0x24 ),	/* 36 */
/* 10236 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter pclsid */

/* 10238 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 10240 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10242 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter pStatus */

/* 10244 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 10246 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10248 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10250 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10252 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10254 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetClassObject */

/* 10256 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10258 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10262 */	NdrFcShort( 0x3 ),	/* 3 */
/* 10264 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10266 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10268 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10270 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pActProperties */

/* 10272 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10274 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10276 */	NdrFcShort( 0x1544 ),	/* Type Offset=5444 */

	/* Parameter ppActProperties */

/* 10278 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 10280 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10282 */	NdrFcShort( 0x1556 ),	/* Type Offset=5462 */

	/* Return value */

/* 10284 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10286 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10288 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure CreateInstance */

/* 10290 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10292 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10296 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10298 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10300 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10302 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10304 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter pUnkOuter */

/* 10306 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10308 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10310 */	NdrFcShort( 0x156c ),	/* Type Offset=5484 */

	/* Parameter pActProperties */

/* 10312 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10314 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10316 */	NdrFcShort( 0x157e ),	/* Type Offset=5502 */

	/* Parameter ppActProperties */

/* 10318 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 10320 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10322 */	NdrFcShort( 0x1590 ),	/* Type Offset=5520 */

	/* Return value */

/* 10324 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10326 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10328 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetInterfaceFromWindowProp */

/* 10330 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10332 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10336 */	NdrFcShort( 0x3 ),	/* 3 */
/* 10338 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 10340 */	NdrFcShort( 0x44 ),	/* 68 */
/* 10342 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10344 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter hWnd */

/* 10346 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 10348 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10350 */	NdrFcShort( 0x15aa ),	/* Type Offset=5546 */

	/* Parameter riid */

/* 10352 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 10354 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10356 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppunk */

/* 10358 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 10360 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10362 */	NdrFcShort( 0x15b8 ),	/* Type Offset=5560 */

	/* Parameter pwszPropertyName */

/* 10364 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 10366 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10368 */	NdrFcShort( 0x15c4 ),	/* Type Offset=5572 */

	/* Return value */

/* 10370 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10372 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10374 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure PrivDragDrop */

/* 10376 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10378 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10382 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10384 */	NdrFcShort( 0x30 ),	/* x86 Stack size/offset = 48 */
/* 10386 */	NdrFcShort( 0x4c ),	/* 76 */
/* 10388 */	NdrFcShort( 0x24 ),	/* 36 */
/* 10390 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0xa,		/* 10 */

	/* Parameter hWnd */

/* 10392 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 10394 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10396 */	NdrFcShort( 0x15ca ),	/* Type Offset=5578 */

	/* Parameter pIFDDataObject */

/* 10398 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10400 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10402 */	NdrFcShort( 0x15d4 ),	/* Type Offset=5588 */

	/* Parameter dop */

/* 10404 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10406 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10408 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter grfKeyState */

/* 10410 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10412 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10414 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pt */

/* 10416 */	NdrFcShort( 0x8a ),	/* Flags:  must free, in, by val, */
/* 10418 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10420 */	NdrFcShort( 0x12e2 ),	/* Type Offset=4834 */

	/* Parameter pdwEffect */

/* 10422 */	NdrFcShort( 0x1a ),	/* Flags:  must free, in, out, */
/* 10424 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 10426 */	NdrFcShort( 0x15f4 ),	/* Type Offset=5620 */

	/* Parameter dwSmId */

/* 10428 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10430 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 10432 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pRealDataObject */

/* 10434 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10436 */	NdrFcShort( 0x24 ),	/* x86 Stack size/offset = 36 */
/* 10438 */	NdrFcShort( 0x15f8 ),	/* Type Offset=5624 */

	/* Parameter hwndSource */

/* 10440 */	NdrFcShort( 0x8b ),	/* Flags:  must size, must free, in, by val, */
/* 10442 */	NdrFcShort( 0x28 ),	/* x86 Stack size/offset = 40 */
/* 10444 */	NdrFcShort( 0x160e ),	/* Type Offset=5646 */

	/* Return value */

/* 10446 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10448 */	NdrFcShort( 0x2c ),	/* x86 Stack size/offset = 44 */
/* 10450 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemChangeRef */

/* 10452 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10454 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10458 */	NdrFcShort( 0x7 ),	/* 7 */
/* 10460 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10462 */	NdrFcShort( 0xe ),	/* 14 */
/* 10464 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10466 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter flags */

/* 10468 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10470 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10472 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter cInterfaceRefs */

/* 10474 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10476 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10478 */	0x6,		/* FC_SHORT */
			0x0,		/* 0 */

	/* Parameter InterfaceRefs */

/* 10480 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10482 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10484 */	NdrFcShort( 0x1618 ),	/* Type Offset=5656 */

	/* Return value */

/* 10486 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10488 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10490 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DoCallback */

/* 10492 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10494 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10498 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10500 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10502 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10504 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10506 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x2,		/* 2 */

	/* Parameter pCallbackData */

/* 10508 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 10510 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10512 */	NdrFcShort( 0x162a ),	/* Type Offset=5674 */

	/* Return value */

/* 10514 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10516 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10518 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RundownOid */

/* 10520 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10522 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10526 */	NdrFcShort( 0x9 ),	/* 9 */
/* 10528 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10530 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10532 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10534 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter cOid */

/* 10536 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10538 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10540 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter aOid */

/* 10542 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10544 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10546 */	NdrFcShort( 0x163e ),	/* Type Offset=5694 */

	/* Parameter aRundownStatus */

/* 10548 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 10550 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10552 */	NdrFcShort( 0x1648 ),	/* Type Offset=5704 */

	/* Return value */

/* 10554 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10556 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10558 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DllGetClassObject */

/* 10560 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10562 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10566 */	NdrFcShort( 0x3 ),	/* 3 */
/* 10568 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 10570 */	NdrFcShort( 0xa0 ),	/* 160 */
/* 10572 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10574 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x6,		/* 6 */

	/* Parameter hDPE */

/* 10576 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10578 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10580 */	0xb,		/* FC_HYPER */
			0x0,		/* 0 */

	/* Parameter rclsid */

/* 10582 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 10584 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10586 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter riid */

/* 10588 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 10590 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10592 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter ppunk */

/* 10594 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 10596 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10598 */	NdrFcShort( 0x165a ),	/* Type Offset=5722 */

	/* Parameter dwFlags */

/* 10600 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10602 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 10604 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10606 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10608 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 10610 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure AddConnection */

/* 10612 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10614 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10618 */	NdrFcShort( 0x3 ),	/* 3 */
/* 10620 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10622 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10624 */	NdrFcShort( 0x24 ),	/* 36 */
/* 10626 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter pSink */

/* 10628 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 10630 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10632 */	NdrFcShort( 0x1664 ),	/* Type Offset=5732 */

	/* Parameter pdwCookie */

/* 10634 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 10636 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10638 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10640 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10642 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10644 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoveConnection */

/* 10646 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10648 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10652 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10654 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10656 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10658 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10660 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter dwCookie */

/* 10662 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10664 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10666 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10668 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10670 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10672 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure NotifySinks */

/* 10674 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10676 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10680 */	NdrFcShort( 0x5 ),	/* 5 */
/* 10682 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 10684 */	NdrFcShort( 0x20 ),	/* 32 */
/* 10686 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10688 */	0x4,		/* Oi2 Flags:  has return, */
			0x5,		/* 5 */

	/* Parameter ulProgressCurrent */

/* 10690 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10692 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10694 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ulProgressMaximum */

/* 10696 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10698 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10700 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter fAccurate */

/* 10702 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10704 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10706 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter sc */

/* 10708 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 10710 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10712 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10714 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10716 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10718 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetParent */

/* 10720 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10722 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10726 */	NdrFcShort( 0x6 ),	/* 6 */
/* 10728 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10730 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10732 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10734 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppParent */

/* 10736 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 10738 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10740 */	NdrFcShort( 0x167a ),	/* Type Offset=5754 */

	/* Return value */

/* 10742 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10744 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10746 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetFailureInfo */

/* 10748 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10750 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10754 */	NdrFcShort( 0x3 ),	/* 3 */
/* 10756 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 10758 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10760 */	NdrFcShort( 0x40 ),	/* 64 */
/* 10762 */	0x4,		/* Oi2 Flags:  has return, */
			0x3,		/* 3 */

	/* Parameter pulWaterMark */

/* 10764 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 10766 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10768 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pulFailurePoint */

/* 10770 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 10772 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10774 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10776 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10778 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10780 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure GetTerminationStatus */

/* 10782 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 10784 */	NdrFcLong( 0x0 ),	/* 0 */
/* 10788 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10790 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 10792 */	NdrFcShort( 0x0 ),	/* 0 */
/* 10794 */	NdrFcShort( 0x24 ),	/* 36 */
/* 10796 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pdwFlags */

/* 10798 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 10800 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 10802 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 10804 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 10806 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 10808 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

			0x0
        }
    };

static const MIDL_TYPE_FORMAT_STRING __MIDL_TypeFormatString =
    {
        0,
        {
			NdrFcShort( 0x0 ),	/* 0 */
/*  2 */	
			0x11, 0x0,	/* FC_RP */
/*  4 */	NdrFcShort( 0x8 ),	/* Offset= 8 (12) */
/*  6 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/*  8 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 12 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 14 */	NdrFcShort( 0x10 ),	/* 16 */
/* 16 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 18 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 20 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (6) */
			0x5b,		/* FC_END */
/* 24 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 26 */	NdrFcShort( 0x2 ),	/* Offset= 2 (28) */
/* 28 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 30 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 32 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 34 */	
			0x11, 0x0,	/* FC_RP */
/* 36 */	NdrFcShort( 0x14 ),	/* Offset= 20 (56) */
/* 38 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 40 */	NdrFcLong( 0x0 ),	/* 0 */
/* 44 */	NdrFcShort( 0x0 ),	/* 0 */
/* 46 */	NdrFcShort( 0x0 ),	/* 0 */
/* 48 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 50 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 52 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 54 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 56 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 58 */	NdrFcShort( 0x0 ),	/* 0 */
/* 60 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 62 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 64 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 66 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 68 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 70 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (38) */
/* 72 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 74 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 76 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 78 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 80 */	NdrFcShort( 0x2 ),	/* Offset= 2 (82) */
/* 82 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 84 */	NdrFcLong( 0x100 ),	/* 256 */
/* 88 */	NdrFcShort( 0x0 ),	/* 0 */
/* 90 */	NdrFcShort( 0x0 ),	/* 0 */
/* 92 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 94 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 96 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 98 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 100 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 102 */	NdrFcLong( 0x0 ),	/* 0 */
/* 106 */	NdrFcShort( 0x0 ),	/* 0 */
/* 108 */	NdrFcShort( 0x0 ),	/* 0 */
/* 110 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 112 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 114 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 116 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 118 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 120 */	NdrFcLong( 0x0 ),	/* 0 */
/* 124 */	NdrFcShort( 0x0 ),	/* 0 */
/* 126 */	NdrFcShort( 0x0 ),	/* 0 */
/* 128 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 130 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 132 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 134 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 136 */	
			0x11, 0x0,	/* FC_RP */
/* 138 */	NdrFcShort( 0x92 ),	/* Offset= 146 (284) */
/* 140 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 142 */	NdrFcShort( 0x2 ),	/* 2 */
/* 144 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 146 */	NdrFcShort( 0x4 ),	/* 4 */
/* 148 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 150 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 152 */	NdrFcShort( 0x2 ),	/* 2 */
/* 154 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 156 */	NdrFcShort( 0xc ),	/* 12 */
/* 158 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 160 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 162 */	NdrFcShort( 0x2 ),	/* 2 */
/* 164 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 166 */	NdrFcShort( 0x14 ),	/* 20 */
/* 168 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 170 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 172 */	NdrFcShort( 0x1c ),	/* 28 */
/* 174 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 176 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 178 */	NdrFcShort( 0x0 ),	/* 0 */
/* 180 */	NdrFcShort( 0x0 ),	/* 0 */
/* 182 */	0x12, 0x0,	/* FC_UP */
/* 184 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (140) */
/* 186 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 188 */	NdrFcShort( 0x8 ),	/* 8 */
/* 190 */	NdrFcShort( 0x8 ),	/* 8 */
/* 192 */	0x12, 0x0,	/* FC_UP */
/* 194 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (150) */
/* 196 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 198 */	NdrFcShort( 0x10 ),	/* 16 */
/* 200 */	NdrFcShort( 0x10 ),	/* 16 */
/* 202 */	0x12, 0x0,	/* FC_UP */
/* 204 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (160) */
/* 206 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 208 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 210 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 212 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 214 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 216 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 218 */	NdrFcShort( 0x1c ),	/* 28 */
/* 220 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 222 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 224 */	NdrFcShort( 0x8 ),	/* 8 */
/* 226 */	NdrFcShort( 0x8 ),	/* 8 */
/* 228 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 230 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 232 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 234 */	NdrFcShort( 0x14 ),	/* 20 */
/* 236 */	NdrFcShort( 0x14 ),	/* 20 */
/* 238 */	0x12, 0x0,	/* FC_UP */
/* 240 */	NdrFcShort( 0xffffffba ),	/* Offset= -70 (170) */
/* 242 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 244 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 246 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 248 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 250 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 252 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 254 */	NdrFcShort( 0x10 ),	/* 16 */
/* 256 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 258 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 260 */	NdrFcShort( 0x4 ),	/* 4 */
/* 262 */	NdrFcShort( 0x4 ),	/* 4 */
/* 264 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 266 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 268 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 270 */	NdrFcShort( 0x8 ),	/* 8 */
/* 272 */	NdrFcShort( 0x8 ),	/* 8 */
/* 274 */	0x12, 0x0,	/* FC_UP */
/* 276 */	NdrFcShort( 0xffffffc4 ),	/* Offset= -60 (216) */
/* 278 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 280 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 282 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 284 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 286 */	NdrFcShort( 0x20 ),	/* 32 */
/* 288 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 290 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 292 */	NdrFcShort( 0x1c ),	/* 28 */
/* 294 */	NdrFcShort( 0x1c ),	/* 28 */
/* 296 */	0x12, 0x0,	/* FC_UP */
/* 298 */	NdrFcShort( 0xffffffd2 ),	/* Offset= -46 (252) */
/* 300 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 302 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 304 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 306 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 308 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 310 */	
			0x11, 0x0,	/* FC_RP */
/* 312 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (284) */
/* 314 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 316 */	NdrFcShort( 0x2 ),	/* Offset= 2 (318) */
/* 318 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 320 */	NdrFcLong( 0x10 ),	/* 16 */
/* 324 */	NdrFcShort( 0x0 ),	/* 0 */
/* 326 */	NdrFcShort( 0x0 ),	/* 0 */
/* 328 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 330 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 332 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 334 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 336 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 338 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 340 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 342 */	NdrFcLong( 0x0 ),	/* 0 */
/* 346 */	NdrFcShort( 0x0 ),	/* 0 */
/* 348 */	NdrFcShort( 0x0 ),	/* 0 */
/* 350 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 352 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 354 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 356 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 358 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 360 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 362 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 364 */	NdrFcShort( 0x2 ),	/* Offset= 2 (366) */
/* 366 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 368 */	NdrFcLong( 0x0 ),	/* 0 */
/* 372 */	NdrFcShort( 0x0 ),	/* 0 */
/* 374 */	NdrFcShort( 0x0 ),	/* 0 */
/* 376 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 378 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 380 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 382 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 384 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 386 */	NdrFcShort( 0x2 ),	/* Offset= 2 (388) */
/* 388 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 390 */	NdrFcLong( 0x101 ),	/* 257 */
/* 394 */	NdrFcShort( 0x0 ),	/* 0 */
/* 396 */	NdrFcShort( 0x0 ),	/* 0 */
/* 398 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 400 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 402 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 404 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 406 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 408 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 410 */	
			0x11, 0x0,	/* FC_RP */
/* 412 */	NdrFcShort( 0x14 ),	/* Offset= 20 (432) */
/* 414 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 416 */	NdrFcLong( 0xf ),	/* 15 */
/* 420 */	NdrFcShort( 0x0 ),	/* 0 */
/* 422 */	NdrFcShort( 0x0 ),	/* 0 */
/* 424 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 426 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 428 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 430 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 432 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 434 */	NdrFcShort( 0x0 ),	/* 0 */
/* 436 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 438 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 440 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 442 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 444 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 446 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (414) */
/* 448 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 450 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 452 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 454 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 456 */	NdrFcShort( 0x2 ),	/* Offset= 2 (458) */
/* 458 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 460 */	NdrFcLong( 0x102 ),	/* 258 */
/* 464 */	NdrFcShort( 0x0 ),	/* 0 */
/* 466 */	NdrFcShort( 0x0 ),	/* 0 */
/* 468 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 470 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 472 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 474 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 476 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 478 */	NdrFcShort( 0xfffffe2e ),	/* Offset= -466 (12) */
/* 480 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 482 */	NdrFcLong( 0xe ),	/* 14 */
/* 486 */	NdrFcShort( 0x0 ),	/* 0 */
/* 488 */	NdrFcShort( 0x0 ),	/* 0 */
/* 490 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 492 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 494 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 496 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 498 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 500 */	NdrFcLong( 0x0 ),	/* 0 */
/* 504 */	NdrFcShort( 0x0 ),	/* 0 */
/* 506 */	NdrFcShort( 0x0 ),	/* 0 */
/* 508 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 510 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 512 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 514 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 516 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 518 */	NdrFcLong( 0xf ),	/* 15 */
/* 522 */	NdrFcShort( 0x0 ),	/* 0 */
/* 524 */	NdrFcShort( 0x0 ),	/* 0 */
/* 526 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 528 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 530 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 532 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 534 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 536 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 538 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 540 */	NdrFcLong( 0xf ),	/* 15 */
/* 544 */	NdrFcShort( 0x0 ),	/* 0 */
/* 546 */	NdrFcShort( 0x0 ),	/* 0 */
/* 548 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 550 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 552 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 554 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 556 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 558 */	NdrFcLong( 0xf ),	/* 15 */
/* 562 */	NdrFcShort( 0x0 ),	/* 0 */
/* 564 */	NdrFcShort( 0x0 ),	/* 0 */
/* 566 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 568 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 570 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 572 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 574 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 576 */	NdrFcShort( 0x2 ),	/* Offset= 2 (578) */
/* 578 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 580 */	NdrFcLong( 0x0 ),	/* 0 */
/* 584 */	NdrFcShort( 0x0 ),	/* 0 */
/* 586 */	NdrFcShort( 0x0 ),	/* 0 */
/* 588 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 590 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 592 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 594 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 596 */	
			0x11, 0x0,	/* FC_RP */
/* 598 */	NdrFcShort( 0x2 ),	/* Offset= 2 (600) */
/* 600 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 602 */	NdrFcShort( 0x8 ),	/* 8 */
/* 604 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 606 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 608 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 610 */	NdrFcLong( 0xf ),	/* 15 */
/* 614 */	NdrFcShort( 0x0 ),	/* 0 */
/* 616 */	NdrFcShort( 0x0 ),	/* 0 */
/* 618 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 620 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 622 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 624 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 626 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 628 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (600) */
/* 630 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 632 */	NdrFcShort( 0x2 ),	/* Offset= 2 (634) */
/* 634 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 636 */	NdrFcLong( 0x102 ),	/* 258 */
/* 640 */	NdrFcShort( 0x0 ),	/* 0 */
/* 642 */	NdrFcShort( 0x0 ),	/* 0 */
/* 644 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 646 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 648 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 650 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 652 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 654 */	NdrFcShort( 0xfffffd7e ),	/* Offset= -642 (12) */
/* 656 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 658 */	NdrFcLong( 0xc ),	/* 12 */
/* 662 */	NdrFcShort( 0x0 ),	/* 0 */
/* 664 */	NdrFcShort( 0x0 ),	/* 0 */
/* 666 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 668 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 670 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 672 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 674 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 676 */	NdrFcLong( 0xc ),	/* 12 */
/* 680 */	NdrFcShort( 0x0 ),	/* 0 */
/* 682 */	NdrFcShort( 0x0 ),	/* 0 */
/* 684 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 686 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 688 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 690 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 692 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 694 */	NdrFcShort( 0x2 ),	/* Offset= 2 (696) */
/* 696 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 698 */	NdrFcShort( 0x8 ),	/* 8 */
/* 700 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 702 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 704 */	NdrFcLong( 0xe ),	/* 14 */
/* 708 */	NdrFcShort( 0x0 ),	/* 0 */
/* 710 */	NdrFcShort( 0x0 ),	/* 0 */
/* 712 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 714 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 716 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 718 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 720 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 722 */	NdrFcLong( 0xf ),	/* 15 */
/* 726 */	NdrFcShort( 0x0 ),	/* 0 */
/* 728 */	NdrFcShort( 0x0 ),	/* 0 */
/* 730 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 732 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 734 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 736 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 738 */	
			0x11, 0x0,	/* FC_RP */
/* 740 */	NdrFcShort( 0xfffffd28 ),	/* Offset= -728 (12) */
/* 742 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 744 */	NdrFcShort( 0x2 ),	/* Offset= 2 (746) */
/* 746 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 748 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 750 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 752 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 754 */	NdrFcLong( 0xe ),	/* 14 */
/* 758 */	NdrFcShort( 0x0 ),	/* 0 */
/* 760 */	NdrFcShort( 0x0 ),	/* 0 */
/* 762 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 764 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 766 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 768 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 770 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 772 */	NdrFcLong( 0xf ),	/* 15 */
/* 776 */	NdrFcShort( 0x0 ),	/* 0 */
/* 778 */	NdrFcShort( 0x0 ),	/* 0 */
/* 780 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 782 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 784 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 786 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 788 */	
			0x11, 0x0,	/* FC_RP */
/* 790 */	NdrFcShort( 0xfffffcf6 ),	/* Offset= -778 (12) */
/* 792 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 794 */	NdrFcShort( 0x2 ),	/* Offset= 2 (796) */
/* 796 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 798 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 800 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 802 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 804 */	NdrFcLong( 0xe ),	/* 14 */
/* 808 */	NdrFcShort( 0x0 ),	/* 0 */
/* 810 */	NdrFcShort( 0x0 ),	/* 0 */
/* 812 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 814 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 816 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 818 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 820 */	
			0x12, 0x14,	/* FC_UP [alloced_on_stack] [pointer_deref] */
/* 822 */	NdrFcShort( 0x2 ),	/* Offset= 2 (824) */
/* 824 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 826 */	NdrFcLong( 0xf ),	/* 15 */
/* 830 */	NdrFcShort( 0x0 ),	/* 0 */
/* 832 */	NdrFcShort( 0x0 ),	/* 0 */
/* 834 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 836 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 838 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 840 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 842 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 844 */	NdrFcShort( 0x2 ),	/* Offset= 2 (846) */
/* 846 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 848 */	NdrFcLong( 0xf ),	/* 15 */
/* 852 */	NdrFcShort( 0x0 ),	/* 0 */
/* 854 */	NdrFcShort( 0x0 ),	/* 0 */
/* 856 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 858 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 860 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 862 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 864 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 866 */	NdrFcLong( 0xf ),	/* 15 */
/* 870 */	NdrFcShort( 0x0 ),	/* 0 */
/* 872 */	NdrFcShort( 0x0 ),	/* 0 */
/* 874 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 876 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 878 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 880 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 882 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 884 */	NdrFcShort( 0x2 ),	/* Offset= 2 (886) */
/* 886 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 888 */	NdrFcLong( 0xf ),	/* 15 */
/* 892 */	NdrFcShort( 0x0 ),	/* 0 */
/* 894 */	NdrFcShort( 0x0 ),	/* 0 */
/* 896 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 898 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 900 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 902 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 904 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 906 */	NdrFcShort( 0x2 ),	/* Offset= 2 (908) */
/* 908 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 910 */	NdrFcLong( 0x102 ),	/* 258 */
/* 914 */	NdrFcShort( 0x0 ),	/* 0 */
/* 916 */	NdrFcShort( 0x0 ),	/* 0 */
/* 918 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 920 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 922 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 924 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 926 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 928 */	NdrFcLong( 0xf ),	/* 15 */
/* 932 */	NdrFcShort( 0x0 ),	/* 0 */
/* 934 */	NdrFcShort( 0x0 ),	/* 0 */
/* 936 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 938 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 940 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 942 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 944 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 946 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 948 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 950 */	NdrFcLong( 0xe ),	/* 14 */
/* 954 */	NdrFcShort( 0x0 ),	/* 0 */
/* 956 */	NdrFcShort( 0x0 ),	/* 0 */
/* 958 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 960 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 962 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 964 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 966 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 968 */	NdrFcLong( 0xf ),	/* 15 */
/* 972 */	NdrFcShort( 0x0 ),	/* 0 */
/* 974 */	NdrFcShort( 0x0 ),	/* 0 */
/* 976 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 978 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 980 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 982 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 984 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 986 */	NdrFcLong( 0xf ),	/* 15 */
/* 990 */	NdrFcShort( 0x0 ),	/* 0 */
/* 992 */	NdrFcShort( 0x0 ),	/* 0 */
/* 994 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 996 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 998 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1000 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1002 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1004 */	NdrFcLong( 0xe ),	/* 14 */
/* 1008 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1010 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1012 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1014 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1016 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1018 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1020 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1022 */	NdrFcLong( 0xf ),	/* 15 */
/* 1026 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1028 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1030 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1032 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1034 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1036 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1038 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 1040 */	NdrFcShort( 0xfffffe48 ),	/* Offset= -440 (600) */
/* 1042 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1044 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1046) */
/* 1046 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1048 */	NdrFcLong( 0xf ),	/* 15 */
/* 1052 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1054 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1056 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1058 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1060 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1062 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1064 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1066 */	NdrFcLong( 0xf ),	/* 15 */
/* 1070 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1072 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1074 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1076 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1078 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1080 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1082 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1084 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1086) */
/* 1086 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1088 */	NdrFcLong( 0xf ),	/* 15 */
/* 1092 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1094 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1096 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1098 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1100 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1102 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1104 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1106 */	NdrFcLong( 0xf ),	/* 15 */
/* 1110 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1112 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1114 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1116 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1118 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1120 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1122 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1124 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1126) */
/* 1126 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1128 */	NdrFcLong( 0xf ),	/* 15 */
/* 1132 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1134 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1136 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1138 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1140 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1142 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1144 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1146 */	NdrFcLong( 0xe ),	/* 14 */
/* 1150 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1152 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1154 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1156 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1158 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1160 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1162 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1164 */	NdrFcLong( 0xf ),	/* 15 */
/* 1168 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1170 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1172 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1174 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1176 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1178 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1180 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 1182 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1184) */
/* 1184 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1186 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1188 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1190 */	NdrFcLong( 0xe ),	/* 14 */
/* 1194 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1196 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1198 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1200 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1202 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1204 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1206 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1208 */	NdrFcLong( 0xf ),	/* 15 */
/* 1212 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1214 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1216 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1218 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1220 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1222 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1224 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1226 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1228 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 1230 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1232 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1234 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1236) */
/* 1236 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1238 */	NdrFcLong( 0xf ),	/* 15 */
/* 1242 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1244 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1246 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1248 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1250 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1252 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1254 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 1256 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1258 */	
			0x11, 0x0,	/* FC_RP */
/* 1260 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1262) */
/* 1262 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 1264 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1266 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1268 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1270 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1272 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 1274 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1276 */	
			0x11, 0x0,	/* FC_RP */
/* 1278 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1280) */
/* 1280 */	
			0x1c,		/* FC_CVARRAY */
			0x3,		/* 3 */
/* 1282 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1284 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1286 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1288 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 1290 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1292 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1294 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x4a,		/* FC_VARIABLE_OFFSET */
/* 1296 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1298 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1300 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1302 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1304 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1306 */	0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1308 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1310 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1312 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1314 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 1316 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1318 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1320 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1322) */
/* 1322 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1324 */	NdrFcLong( 0x101 ),	/* 257 */
/* 1328 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1330 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1332 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1334 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1336 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1338 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1340 */	
			0x11, 0x0,	/* FC_RP */
/* 1342 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1344) */
/* 1344 */	
			0x1c,		/* FC_CVARRAY */
			0x0,		/* 0 */
/* 1346 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1348 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1350 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1352 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 1354 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1356 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1358 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 1360 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1362 */	
			0x11, 0x0,	/* FC_RP */
/* 1364 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1366) */
/* 1366 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 1368 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1370 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1372 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1374 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1376 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 1378 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1380 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 1382 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1384 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 1386 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 1388 */	NdrFcShort( 0xfffffd4c ),	/* Offset= -692 (696) */
/* 1390 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1392 */	NdrFcLong( 0xc ),	/* 12 */
/* 1396 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1398 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1400 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1402 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1404 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1406 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1408 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 1410 */	NdrFcShort( 0xfffffd36 ),	/* Offset= -714 (696) */
/* 1412 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 1414 */	NdrFcShort( 0xfffffd32 ),	/* Offset= -718 (696) */
/* 1416 */	
			0x11, 0x0,	/* FC_RP */
/* 1418 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1420) */
/* 1420 */	
			0x16,		/* FC_PSTRUCT */
			0x7,		/* 7 */
/* 1422 */	NdrFcShort( 0x48 ),	/* 72 */
/* 1424 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1426 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 1428 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1430 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1432 */	0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1434 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1436 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1438 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 1440 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffd17 ),	/* Offset= -745 (696) */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 1444 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffcb3 ),	/* Offset= -845 (600) */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 1448 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffcaf ),	/* Offset= -849 (600) */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 1452 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffcab ),	/* Offset= -853 (600) */
			0x8,		/* FC_LONG */
/* 1456 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 1458 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffa59 ),	/* Offset= -1447 (12) */
			0x8,		/* FC_LONG */
/* 1462 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 1464 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1466 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1468) */
/* 1468 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1470 */	NdrFcLong( 0xc ),	/* 12 */
/* 1474 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1476 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1478 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1480 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1482 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1484 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1486 */	
			0x11, 0x0,	/* FC_RP */
/* 1488 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1490) */
/* 1490 */	
			0x1c,		/* FC_CVARRAY */
			0x7,		/* 7 */
/* 1492 */	NdrFcShort( 0x48 ),	/* 72 */
/* 1494 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1496 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1498 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 1500 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 1502 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1504 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x4a,		/* FC_VARIABLE_OFFSET */
/* 1506 */	NdrFcShort( 0x48 ),	/* 72 */
/* 1508 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1510 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1512 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1514 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1516 */	0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1518 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1520 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 1522 */	0x0,		/* 0 */
			NdrFcShort( 0xffffff99 ),	/* Offset= -103 (1420) */
			0x5b,		/* FC_END */
/* 1526 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 1528 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1530 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1532 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1534) */
/* 1534 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1536 */	NdrFcLong( 0xd ),	/* 13 */
/* 1540 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1542 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1544 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1546 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1548 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1550 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1552 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1554 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1556 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1558 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1560) */
/* 1560 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1562 */	NdrFcLong( 0xc ),	/* 12 */
/* 1566 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1568 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1570 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1572 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1574 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1576 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1578 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1580 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1582 */	
			0x12, 0x0,	/* FC_UP */
/* 1584 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1586) */
/* 1586 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 1588 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1590 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1592 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1594 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1596 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1598 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1600) */
/* 1600 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1602 */	NdrFcLong( 0xc ),	/* 12 */
/* 1606 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1608 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1610 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1612 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1614 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1616 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1618 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1620 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1622 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1624 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1626) */
/* 1626 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1628 */	NdrFcLong( 0xb ),	/* 11 */
/* 1632 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1634 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1636 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1638 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1640 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1642 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1644 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 1646 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1648 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1650 */	NdrFcLong( 0xb ),	/* 11 */
/* 1654 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1656 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1658 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1660 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1662 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1664 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1666 */	
			0x12, 0x0,	/* FC_UP */
/* 1668 */	NdrFcShort( 0xc ),	/* Offset= 12 (1680) */
/* 1670 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 1672 */	NdrFcShort( 0x2 ),	/* 2 */
/* 1674 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 1676 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 1678 */	0x5,		/* FC_WCHAR */
			0x5b,		/* FC_END */
/* 1680 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 1682 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1684 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (1670) */
/* 1686 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 1688 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1690 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 1692 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1694 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1696 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1698 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (1666) */
/* 1700 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1702 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1704) */
/* 1704 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1706 */	NdrFcLong( 0xb ),	/* 11 */
/* 1710 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1712 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1714 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1716 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1718 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1720 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1722 */	
			0x12, 0x0,	/* FC_UP */
/* 1724 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1726) */
/* 1726 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 1728 */	NdrFcShort( 0x10 ),	/* 16 */
/* 1730 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1732 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 1734 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 1736 */	NdrFcShort( 0xfffff944 ),	/* Offset= -1724 (12) */
/* 1738 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1740 */	
			0x12, 0x0,	/* FC_UP */
/* 1742 */	NdrFcShort( 0xffffffc2 ),	/* Offset= -62 (1680) */
/* 1744 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 1746 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1748 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1750 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1752 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (1740) */
/* 1754 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1756 */	NdrFcLong( 0xb ),	/* 11 */
/* 1760 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1762 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1764 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1766 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1768 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1770 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1772 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1774 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1776 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1778 */	NdrFcLong( 0xb ),	/* 11 */
/* 1782 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1784 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1786 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1788 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1790 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1792 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1794 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1796 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1798 */	
			0x12, 0x0,	/* FC_UP */
/* 1800 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1802) */
/* 1802 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 1804 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1806 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1808 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 1810 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1812 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 1814 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1816) */
/* 1816 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1818 */	NdrFcLong( 0xd ),	/* 13 */
/* 1822 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1824 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1826 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1828 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1830 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1832 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1834 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1836 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1838 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1840 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1842 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1844 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1846 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 1848 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1850 */	
			0x12, 0x0,	/* FC_UP */
/* 1852 */	NdrFcShort( 0xfffffb1c ),	/* Offset= -1252 (600) */
/* 1854 */	
			0x12, 0x0,	/* FC_UP */
/* 1856 */	NdrFcShort( 0xfffffb18 ),	/* Offset= -1256 (600) */
/* 1858 */	
			0x12, 0x0,	/* FC_UP */
/* 1860 */	NdrFcShort( 0xfffffb14 ),	/* Offset= -1260 (600) */
/* 1862 */	
			0x11, 0x0,	/* FC_RP */
/* 1864 */	NdrFcShort( 0xfffff8c4 ),	/* Offset= -1852 (12) */
/* 1866 */	
			0x11, 0x0,	/* FC_RP */
/* 1868 */	NdrFcShort( 0xfffffe40 ),	/* Offset= -448 (1420) */
/* 1870 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 1872 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1874 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 1876 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1878 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 1880 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1882 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 1884 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1886) */
/* 1886 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1888 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 1890 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1892 */	NdrFcLong( 0xb ),	/* 11 */
/* 1896 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1898 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1900 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1902 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1904 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1906 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1908 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1910 */	NdrFcLong( 0xb ),	/* 11 */
/* 1914 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1916 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1918 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1920 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1922 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1924 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1926 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1928 */	NdrFcLong( 0xb ),	/* 11 */
/* 1932 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1934 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1936 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1938 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1940 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1942 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1944 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1946 */	NdrFcLong( 0xb ),	/* 11 */
/* 1950 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1952 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1954 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1956 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1958 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1960 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1962 */	
			0x11, 0x0,	/* FC_RP */
/* 1964 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1966) */
/* 1966 */	
			0x1c,		/* FC_CVARRAY */
			0x0,		/* 0 */
/* 1968 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1970 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1972 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1974 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 1976 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 1978 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1980 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 1982 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1984 */	
			0x11, 0x0,	/* FC_RP */
/* 1986 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1988) */
/* 1988 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 1990 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1992 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 1994 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 1996 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1998 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 2000 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2002 */	
			0x11, 0x0,	/* FC_RP */
/* 2004 */	NdrFcShort( 0xfffffdb8 ),	/* Offset= -584 (1420) */
/* 2006 */	
			0x11, 0x0,	/* FC_RP */
/* 2008 */	NdrFcShort( 0x54 ),	/* Offset= 84 (2092) */
/* 2010 */	
			0x13, 0x0,	/* FC_OP */
/* 2012 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2014) */
/* 2014 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x48,		/* 72 */
/* 2016 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2018 */	NdrFcShort( 0x2 ),	/* 2 */
/* 2020 */	NdrFcLong( 0x48746457 ),	/* 1215587415 */
/* 2024 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 2026 */	NdrFcLong( 0x52746457 ),	/* 1383359575 */
/* 2030 */	NdrFcShort( 0x4 ),	/* Offset= 4 (2034) */
/* 2032 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (2031) */
/* 2034 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2036 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 2038 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2040 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2042 */	NdrFcShort( 0x2 ),	/* 2 */
/* 2044 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2046 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (2010) */
/* 2048 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 2050 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2052 */	0x0,		/* Corr desc:  */
			0x59,		/* FC_CALLBACK */
/* 2054 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2056 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 2058 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 2060 */	NdrFcShort( 0xc ),	/* 12 */
/* 2062 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (2048) */
/* 2064 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 2066 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 2068 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 2070 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 2072 */	NdrFcShort( 0x14 ),	/* 20 */
/* 2074 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2076 */	NdrFcShort( 0xc ),	/* Offset= 12 (2088) */
/* 2078 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2080 */	NdrFcShort( 0xffffffd6 ),	/* Offset= -42 (2038) */
/* 2082 */	0x3e,		/* FC_STRUCTPAD2 */
			0x36,		/* FC_POINTER */
/* 2084 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 2086 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2088 */	
			0x13, 0x0,	/* FC_OP */
/* 2090 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (2058) */
/* 2092 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 2094 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2096 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 2098 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2100 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 2102 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2104 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2106 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (2070) */
/* 2108 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2110 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 2112 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2114 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 2116 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2118) */
/* 2118 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2120 */	NdrFcLong( 0x103 ),	/* 259 */
/* 2124 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2126 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2128 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2130 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2132 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2134 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2136 */	
			0x11, 0x0,	/* FC_RP */
/* 2138 */	NdrFcShort( 0x28 ),	/* Offset= 40 (2178) */
/* 2140 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2142 */	NdrFcLong( 0x10f ),	/* 271 */
/* 2146 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2148 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2150 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2152 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2154 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2156 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2158 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 2160 */	NdrFcShort( 0x20 ),	/* 32 */
/* 2162 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2164 */	NdrFcShort( 0xe ),	/* Offset= 14 (2178) */
/* 2166 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2168 */	NdrFcShort( 0xffffff9e ),	/* Offset= -98 (2070) */
/* 2170 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 2172 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffdf ),	/* Offset= -33 (2140) */
			0x8,		/* FC_LONG */
/* 2176 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2178 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 2180 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2182 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 2184 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 2186 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 2188 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 2190 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2192 */	NdrFcShort( 0xffffffde ),	/* Offset= -34 (2158) */
/* 2194 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2196 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 2198 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2200 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 2202 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2204) */
/* 2204 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2206 */	NdrFcLong( 0x105 ),	/* 261 */
/* 2210 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2212 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2214 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2216 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2218 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2220 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2222 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 2224 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 2226 */	
			0x12, 0x0,	/* FC_UP */
/* 2228 */	NdrFcShort( 0xffffff62 ),	/* Offset= -158 (2070) */
/* 2230 */	
			0x12, 0x0,	/* FC_UP */
/* 2232 */	NdrFcShort( 0x1c8 ),	/* Offset= 456 (2688) */
/* 2234 */	
			0x12, 0x0,	/* FC_UP */
/* 2236 */	NdrFcShort( 0x1b2 ),	/* Offset= 434 (2670) */
/* 2238 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x49,		/* 73 */
/* 2240 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2242 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2244 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2248 */	NdrFcShort( 0x0 ),	/* Offset= 0 (2248) */
/* 2250 */	NdrFcLong( 0x20 ),	/* 32 */
/* 2254 */	NdrFcShort( 0x28 ),	/* Offset= 40 (2294) */
/* 2256 */	NdrFcLong( 0x40 ),	/* 64 */
/* 2260 */	NdrFcShort( 0x8a ),	/* Offset= 138 (2398) */
/* 2262 */	NdrFcLong( 0x10 ),	/* 16 */
/* 2266 */	NdrFcShort( 0xa6 ),	/* Offset= 166 (2432) */
/* 2268 */	NdrFcLong( 0x1 ),	/* 1 */
/* 2272 */	NdrFcShort( 0x16c ),	/* Offset= 364 (2636) */
/* 2274 */	NdrFcLong( 0x2 ),	/* 2 */
/* 2278 */	NdrFcShort( 0x16a ),	/* Offset= 362 (2640) */
/* 2280 */	NdrFcLong( 0x4 ),	/* 4 */
/* 2284 */	NdrFcShort( 0x168 ),	/* Offset= 360 (2644) */
/* 2286 */	NdrFcLong( 0x8 ),	/* 8 */
/* 2290 */	NdrFcShort( 0x166 ),	/* Offset= 358 (2648) */
/* 2292 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (2291) */
/* 2294 */	
			0x12, 0x0,	/* FC_UP */
/* 2296 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2298) */
/* 2298 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x88,		/* 136 */
/* 2300 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2302 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2304 */	NdrFcLong( 0x48746457 ),	/* 1215587415 */
/* 2308 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 2310 */	NdrFcLong( 0x52746457 ),	/* 1383359575 */
/* 2314 */	NdrFcShort( 0xa ),	/* Offset= 10 (2324) */
/* 2316 */	NdrFcLong( 0x50746457 ),	/* 1349805143 */
/* 2320 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 2322 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (2321) */
/* 2324 */	
			0x12, 0x0,	/* FC_UP */
/* 2326 */	NdrFcShort( 0x32 ),	/* Offset= 50 (2376) */
/* 2328 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x88,		/* 136 */
/* 2330 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2332 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2334 */	NdrFcLong( 0x48746457 ),	/* 1215587415 */
/* 2338 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 2340 */	NdrFcLong( 0x52746457 ),	/* 1383359575 */
/* 2344 */	NdrFcShort( 0xa ),	/* Offset= 10 (2354) */
/* 2346 */	NdrFcLong( 0x50746457 ),	/* 1349805143 */
/* 2350 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 2352 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (2351) */
/* 2354 */	
			0x12, 0x0,	/* FC_UP */
/* 2356 */	NdrFcShort( 0xc ),	/* Offset= 12 (2368) */
/* 2358 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 2360 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2362 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 2364 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 2366 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 2368 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 2370 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2372 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (2358) */
/* 2374 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2376 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2378 */	NdrFcShort( 0x10 ),	/* 16 */
/* 2380 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2382 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2384 */	NdrFcShort( 0xc ),	/* 12 */
/* 2386 */	NdrFcShort( 0xc ),	/* 12 */
/* 2388 */	0x12, 0x0,	/* FC_UP */
/* 2390 */	NdrFcShort( 0xffffffc2 ),	/* Offset= -62 (2328) */
/* 2392 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2394 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 2396 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2398 */	
			0x12, 0x0,	/* FC_UP */
/* 2400 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2402) */
/* 2402 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x88,		/* 136 */
/* 2404 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2406 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2408 */	NdrFcLong( 0x48746457 ),	/* 1215587415 */
/* 2412 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 2414 */	NdrFcLong( 0x52746457 ),	/* 1383359575 */
/* 2418 */	NdrFcShort( 0xa ),	/* Offset= 10 (2428) */
/* 2420 */	NdrFcLong( 0x50746457 ),	/* 1349805143 */
/* 2424 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 2426 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (2425) */
/* 2428 */	
			0x12, 0x0,	/* FC_UP */
/* 2430 */	NdrFcShort( 0xffffffc2 ),	/* Offset= -62 (2368) */
/* 2432 */	
			0x12, 0x0,	/* FC_UP */
/* 2434 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2436) */
/* 2436 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x49,		/* 73 */
/* 2438 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2440 */	NdrFcShort( 0x2 ),	/* 2 */
/* 2442 */	NdrFcLong( 0x7 ),	/* 7 */
/* 2446 */	NdrFcShort( 0xa ),	/* Offset= 10 (2456) */
/* 2448 */	NdrFcLong( 0x5 ),	/* 5 */
/* 2452 */	NdrFcShort( 0x3e ),	/* Offset= 62 (2514) */
/* 2454 */	NdrFcShort( 0x80 ),	/* Offset= 128 (2582) */
/* 2456 */	
			0x12, 0x0,	/* FC_UP */
/* 2458 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2460) */
/* 2460 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x88,		/* 136 */
/* 2462 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2464 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2466 */	NdrFcLong( 0x48746457 ),	/* 1215587415 */
/* 2470 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 2472 */	NdrFcLong( 0x52746457 ),	/* 1383359575 */
/* 2476 */	NdrFcShort( 0xa ),	/* Offset= 10 (2486) */
/* 2478 */	NdrFcLong( 0x50746457 ),	/* 1349805143 */
/* 2482 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 2484 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (2483) */
/* 2486 */	
			0x12, 0x0,	/* FC_UP */
/* 2488 */	NdrFcShort( 0xc ),	/* Offset= 12 (2500) */
/* 2490 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 2492 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2494 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 2496 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 2498 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 2500 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 2502 */	NdrFcShort( 0x18 ),	/* 24 */
/* 2504 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (2490) */
/* 2506 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 2508 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 2510 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 2512 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2514 */	
			0x12, 0x0,	/* FC_UP */
/* 2516 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2518) */
/* 2518 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x88,		/* 136 */
/* 2520 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2522 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2524 */	NdrFcLong( 0x48746457 ),	/* 1215587415 */
/* 2528 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 2530 */	NdrFcLong( 0x52746457 ),	/* 1383359575 */
/* 2534 */	NdrFcShort( 0xa ),	/* Offset= 10 (2544) */
/* 2536 */	NdrFcLong( 0x50746457 ),	/* 1349805143 */
/* 2540 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 2542 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (2541) */
/* 2544 */	
			0x12, 0x0,	/* FC_UP */
/* 2546 */	NdrFcShort( 0x1a ),	/* Offset= 26 (2572) */
/* 2548 */	
			0x15,		/* FC_STRUCT */
			0x0,		/* 0 */
/* 2550 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2552 */	0x1,		/* FC_BYTE */
			0x1,		/* FC_BYTE */
/* 2554 */	0x1,		/* FC_BYTE */
			0x1,		/* FC_BYTE */
/* 2556 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2558 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 2560 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2562 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 2564 */	NdrFcShort( 0xfffe ),	/* -2 */
/* 2566 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2568 */	NdrFcShort( 0xffffffec ),	/* Offset= -20 (2548) */
/* 2570 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2572 */	
			0x17,		/* FC_CSTRUCT */
			0x1,		/* 1 */
/* 2574 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2576 */	NdrFcShort( 0xffffffee ),	/* Offset= -18 (2558) */
/* 2578 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 2580 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2582 */	
			0x12, 0x0,	/* FC_UP */
/* 2584 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2586) */
/* 2586 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x88,		/* 136 */
/* 2588 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2590 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2592 */	NdrFcLong( 0x48746457 ),	/* 1215587415 */
/* 2596 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 2598 */	NdrFcLong( 0x52746457 ),	/* 1383359575 */
/* 2602 */	NdrFcShort( 0xa ),	/* Offset= 10 (2612) */
/* 2604 */	NdrFcLong( 0x50746457 ),	/* 1349805143 */
/* 2608 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 2610 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (2609) */
/* 2612 */	
			0x12, 0x0,	/* FC_UP */
/* 2614 */	NdrFcShort( 0xc ),	/* Offset= 12 (2626) */
/* 2616 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 2618 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2620 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 2622 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 2624 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 2626 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 2628 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2630 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (2616) */
/* 2632 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 2634 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2636 */	
			0x12, 0x0,	/* FC_UP */
/* 2638 */	NdrFcShort( 0xffffffcc ),	/* Offset= -52 (2586) */
/* 2640 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 2642 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 2644 */	
			0x12, 0x0,	/* FC_UP */
/* 2646 */	NdrFcShort( 0xfffffeea ),	/* Offset= -278 (2368) */
/* 2648 */	
			0x12, 0x0,	/* FC_UP */
/* 2650 */	NdrFcShort( 0xfffffee6 ),	/* Offset= -282 (2368) */
/* 2652 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2654 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2658 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2660 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2662 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2664 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2666 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2668 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2670 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 2672 */	NdrFcShort( 0xc ),	/* 12 */
/* 2674 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2676 */	NdrFcShort( 0xc ),	/* Offset= 12 (2688) */
/* 2678 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2680 */	NdrFcShort( 0xfffffe46 ),	/* Offset= -442 (2238) */
/* 2682 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2684 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (2652) */
/* 2686 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2688 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2690 */	NdrFcShort( 0x2 ),	/* 2 */
/* 2692 */	NdrFcShort( 0xc ),	/* 12 */
/* 2694 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2696 */	NdrFcShort( 0xfffffe32 ),	/* Offset= -462 (2234) */
/* 2698 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2700 */	NdrFcLong( 0xf ),	/* 15 */
/* 2704 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2706 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2708 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2710 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2712 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2714 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2716 */	
			0x12, 0x0,	/* FC_UP */
/* 2718 */	NdrFcShort( 0xfffffd78 ),	/* Offset= -648 (2070) */
/* 2720 */	
			0x12, 0x0,	/* FC_UP */
/* 2722 */	NdrFcShort( 0x6 ),	/* Offset= 6 (2728) */
/* 2724 */	
			0x12, 0x0,	/* FC_UP */
/* 2726 */	NdrFcShort( 0xffffffc8 ),	/* Offset= -56 (2670) */
/* 2728 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2730 */	NdrFcShort( 0x2 ),	/* 2 */
/* 2732 */	NdrFcShort( 0xc ),	/* 12 */
/* 2734 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2736 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (2724) */
/* 2738 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2740 */	NdrFcLong( 0xf ),	/* 15 */
/* 2744 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2746 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2748 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2750 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2752 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2754 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2756 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2758 */	NdrFcLong( 0xf ),	/* 15 */
/* 2762 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2764 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2766 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2768 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2770 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2772 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2774 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2776 */	NdrFcLong( 0xf ),	/* 15 */
/* 2780 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2782 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2784 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2786 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2788 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2790 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2792 */	
			0x12, 0x0,	/* FC_UP */
/* 2794 */	NdrFcShort( 0xfffffd2c ),	/* Offset= -724 (2070) */
/* 2796 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 2798 */	NdrFcShort( 0x6 ),	/* Offset= 6 (2804) */
/* 2800 */	
			0x13, 0x0,	/* FC_OP */
/* 2802 */	NdrFcShort( 0xffffff7c ),	/* Offset= -132 (2670) */
/* 2804 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2806 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2808 */	NdrFcShort( 0xc ),	/* 12 */
/* 2810 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2812 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (2800) */
/* 2814 */	
			0x12, 0x0,	/* FC_UP */
/* 2816 */	NdrFcShort( 0xfffffd16 ),	/* Offset= -746 (2070) */
/* 2818 */	
			0x11, 0x0,	/* FC_RP */
/* 2820 */	NdrFcShort( 0x6 ),	/* Offset= 6 (2826) */
/* 2822 */	
			0x13, 0x0,	/* FC_OP */
/* 2824 */	NdrFcShort( 0xffffff66 ),	/* Offset= -154 (2670) */
/* 2826 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2828 */	NdrFcShort( 0x3 ),	/* 3 */
/* 2830 */	NdrFcShort( 0xc ),	/* 12 */
/* 2832 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2834 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (2822) */
/* 2836 */	
			0x12, 0x0,	/* FC_UP */
/* 2838 */	NdrFcShort( 0xfffffd00 ),	/* Offset= -768 (2070) */
/* 2840 */	
			0x12, 0x0,	/* FC_UP */
/* 2842 */	NdrFcShort( 0xfffffcfc ),	/* Offset= -772 (2070) */
/* 2844 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 2846 */	NdrFcShort( 0xfffffcf8 ),	/* Offset= -776 (2070) */
/* 2848 */	
			0x12, 0x0,	/* FC_UP */
/* 2850 */	NdrFcShort( 0xfffffcf4 ),	/* Offset= -780 (2070) */
/* 2852 */	
			0x12, 0x0,	/* FC_UP */
/* 2854 */	NdrFcShort( 0x16 ),	/* Offset= 22 (2876) */
/* 2856 */	
			0x12, 0x0,	/* FC_UP */
/* 2858 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2860) */
/* 2860 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 2862 */	NdrFcShort( 0x14 ),	/* 20 */
/* 2864 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2866 */	NdrFcShort( 0x0 ),	/* Offset= 0 (2866) */
/* 2868 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 2870 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2872 */	NdrFcShort( 0xffffff36 ),	/* Offset= -202 (2670) */
/* 2874 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2876 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2878 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2880 */	NdrFcShort( 0x14 ),	/* 20 */
/* 2882 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2884 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (2856) */
/* 2886 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 2888 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2890) */
/* 2890 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2892 */	NdrFcLong( 0x103 ),	/* 259 */
/* 2896 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2898 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2900 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2902 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2904 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2906 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2908 */	
			0x11, 0x0,	/* FC_RP */
/* 2910 */	NdrFcShort( 0xfffffcb8 ),	/* Offset= -840 (2070) */
/* 2912 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2914 */	NdrFcLong( 0x10f ),	/* 271 */
/* 2918 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2920 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2922 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2924 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2926 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2928 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2930 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 2932 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2934 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 2936 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2938) */
/* 2938 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2940 */	NdrFcLong( 0x105 ),	/* 261 */
/* 2944 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2946 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2948 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2950 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2952 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2954 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2956 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 2958 */	NdrFcShort( 0xfffff47e ),	/* Offset= -2946 (12) */
/* 2960 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 2962 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2964) */
/* 2964 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2966 */	NdrFcLong( 0xb196b284 ),	/* -1315523964 */
/* 2970 */	NdrFcShort( 0xbab4 ),	/* -17740 */
/* 2972 */	NdrFcShort( 0x101a ),	/* 4122 */
/* 2974 */	0xb6,		/* 182 */
			0x9c,		/* 156 */
/* 2976 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 2978 */	0x0,		/* 0 */
			0x34,		/* 52 */
/* 2980 */	0x1d,		/* 29 */
			0x7,		/* 7 */
/* 2982 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2984 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2988 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2990 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2992 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2994 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2996 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2998 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3000 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3002 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3004 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3006 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3008) */
/* 3008 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3010 */	NdrFcLong( 0xb196b287 ),	/* -1315523961 */
/* 3014 */	NdrFcShort( 0xbab4 ),	/* -17740 */
/* 3016 */	NdrFcShort( 0x101a ),	/* 4122 */
/* 3018 */	0xb6,		/* 182 */
			0x9c,		/* 156 */
/* 3020 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 3022 */	0x0,		/* 0 */
			0x34,		/* 52 */
/* 3024 */	0x1d,		/* 29 */
			0x7,		/* 7 */
/* 3026 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3028 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3030) */
/* 3030 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3032 */	NdrFcLong( 0xb196b285 ),	/* -1315523963 */
/* 3036 */	NdrFcShort( 0xbab4 ),	/* -17740 */
/* 3038 */	NdrFcShort( 0x101a ),	/* 4122 */
/* 3040 */	0xb6,		/* 182 */
			0x9c,		/* 156 */
/* 3042 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 3044 */	0x0,		/* 0 */
			0x34,		/* 52 */
/* 3046 */	0x1d,		/* 29 */
			0x7,		/* 7 */
/* 3048 */	
			0x11, 0x0,	/* FC_RP */
/* 3050 */	NdrFcShort( 0xfffff422 ),	/* Offset= -3038 (12) */
/* 3052 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3054 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3056) */
/* 3056 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3058 */	NdrFcLong( 0xb196b286 ),	/* -1315523962 */
/* 3062 */	NdrFcShort( 0xbab4 ),	/* -17740 */
/* 3064 */	NdrFcShort( 0x101a ),	/* 4122 */
/* 3066 */	0xb6,		/* 182 */
			0x9c,		/* 156 */
/* 3068 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 3070 */	0x0,		/* 0 */
			0x34,		/* 52 */
/* 3072 */	0x1d,		/* 29 */
			0x7,		/* 7 */
/* 3074 */	
			0x11, 0x0,	/* FC_RP */
/* 3076 */	NdrFcShort( 0x22 ),	/* Offset= 34 (3110) */
/* 3078 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3080 */	NdrFcLong( 0x0 ),	/* 0 */
/* 3084 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3086 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3088 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3090 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3092 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3094 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3096 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 3098 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3100 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3102 */	NdrFcShort( 0x8 ),	/* Offset= 8 (3110) */
/* 3104 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3106 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (3078) */
/* 3108 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 3110 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 3112 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3114 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3116 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3118 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3120 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3122 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3124 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (3096) */
/* 3126 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3128 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3130 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3132 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3134 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3136) */
/* 3136 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3138 */	NdrFcLong( 0xb196b287 ),	/* -1315523961 */
/* 3142 */	NdrFcShort( 0xbab4 ),	/* -17740 */
/* 3144 */	NdrFcShort( 0x101a ),	/* 4122 */
/* 3146 */	0xb6,		/* 182 */
			0x9c,		/* 156 */
/* 3148 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 3150 */	0x0,		/* 0 */
			0x34,		/* 52 */
/* 3152 */	0x1d,		/* 29 */
			0x7,		/* 7 */
/* 3154 */	
			0x11, 0x0,	/* FC_RP */
/* 3156 */	NdrFcShort( 0x14 ),	/* Offset= 20 (3176) */
/* 3158 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3160 */	NdrFcLong( 0xb196b286 ),	/* -1315523962 */
/* 3164 */	NdrFcShort( 0xbab4 ),	/* -17740 */
/* 3166 */	NdrFcShort( 0x101a ),	/* 4122 */
/* 3168 */	0xb6,		/* 182 */
			0x9c,		/* 156 */
/* 3170 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 3172 */	0x0,		/* 0 */
			0x34,		/* 52 */
/* 3174 */	0x1d,		/* 29 */
			0x7,		/* 7 */
/* 3176 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 3178 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3180 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3182 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3184 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3186 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3188 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3190 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (3158) */
/* 3192 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3194 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3196 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3198 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3200 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3202) */
/* 3202 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3204 */	NdrFcLong( 0xb196b285 ),	/* -1315523963 */
/* 3208 */	NdrFcShort( 0xbab4 ),	/* -17740 */
/* 3210 */	NdrFcShort( 0x101a ),	/* 4122 */
/* 3212 */	0xb6,		/* 182 */
			0x9c,		/* 156 */
/* 3214 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 3216 */	0x0,		/* 0 */
			0x34,		/* 52 */
/* 3218 */	0x1d,		/* 29 */
			0x7,		/* 7 */
/* 3220 */	
			0x11, 0x0,	/* FC_RP */
/* 3222 */	NdrFcShort( 0xfffff376 ),	/* Offset= -3210 (12) */
/* 3224 */	
			0x11, 0x0,	/* FC_RP */
/* 3226 */	NdrFcShort( 0xfffff372 ),	/* Offset= -3214 (12) */
/* 3228 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3230 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3232) */
/* 3232 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 3234 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 3236 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3238 */	
			0x11, 0x0,	/* FC_RP */
/* 3240 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3242) */
/* 3242 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 3244 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3246 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3248 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3250 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 3252 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3254 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3256 */	
			0x11, 0x0,	/* FC_RP */
/* 3258 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3260) */
/* 3260 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 3262 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3264 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3266 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 3268 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 3270 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3272 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3274 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 3276 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3278 */	
			0x11, 0x0,	/* FC_RP */
/* 3280 */	NdrFcShort( 0xfffff33c ),	/* Offset= -3268 (12) */
/* 3282 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3284 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3286) */
/* 3286 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 3288 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 3290 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 3292 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 3294 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3296 */	
			0x11, 0x0,	/* FC_RP */
/* 3298 */	NdrFcShort( 0xfffff32a ),	/* Offset= -3286 (12) */
/* 3300 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3302 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3304) */
/* 3304 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 3306 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 3308 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 3310 */	
			0x11, 0x0,	/* FC_RP */
/* 3312 */	NdrFcShort( 0xfffff31c ),	/* Offset= -3300 (12) */
/* 3314 */	
			0x11, 0x0,	/* FC_RP */
/* 3316 */	NdrFcShort( 0xfffff318 ),	/* Offset= -3304 (12) */
/* 3318 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 3320 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3322 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 3324 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3326 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 3328 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3330 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3332 */	NdrFcLong( 0xe ),	/* 14 */
/* 3336 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3338 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3340 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3342 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3344 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3346 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3348 */	
			0x11, 0x0,	/* FC_RP */
/* 3350 */	NdrFcShort( 0xfffff2f6 ),	/* Offset= -3338 (12) */
/* 3352 */	
			0x11, 0x0,	/* FC_RP */
/* 3354 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3356) */
/* 3356 */	
			0x1c,		/* FC_CVARRAY */
			0x0,		/* 0 */
/* 3358 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3360 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3362 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3364 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3366 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3368 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 3370 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3372 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3374 */	
			0x11, 0x0,	/* FC_RP */
/* 3376 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3378) */
/* 3378 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 3380 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3382 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3384 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3386 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 3388 */	
			0x11, 0x0,	/* FC_RP */
/* 3390 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3392) */
/* 3392 */	
			0x1c,		/* FC_CVARRAY */
			0x0,		/* 0 */
/* 3394 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3396 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			
			0x20,		/* FC_LGVARRAY or FC_SPLIT */
/* 3398 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3400 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3402 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3404 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 3406 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3408 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3410 */	
			0x11, 0x0,	/* FC_RP */
/* 3412 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3414) */
/* 3414 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 3416 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3418 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3420 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3422 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 3424 */	
			0x11, 0x0,	/* FC_RP */
/* 3426 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3428) */
/* 3428 */	
			0x1c,		/* FC_CVARRAY */
			0x3,		/* 3 */
/* 3430 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3432 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3434 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3436 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3438 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3440 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 3442 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3444 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3446 */	
			0x11, 0x0,	/* FC_RP */
/* 3448 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3450) */
/* 3450 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 3452 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3454 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3456 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3458 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 3460 */	
			0x11, 0x0,	/* FC_RP */
/* 3462 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3464) */
/* 3464 */	
			0x1c,		/* FC_CVARRAY */
			0x3,		/* 3 */
/* 3466 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3468 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			
			0x20,		/* FC_LGVARRAY or FC_SPLIT */
/* 3470 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3472 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3474 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3476 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 3478 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3480 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3482 */	
			0x11, 0x0,	/* FC_RP */
/* 3484 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3486) */
/* 3486 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 3488 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3490 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3492 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3494 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 3496 */	
			0x11, 0x0,	/* FC_RP */
/* 3498 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3500) */
/* 3500 */	
			0x1c,		/* FC_CVARRAY */
			0x7,		/* 7 */
/* 3502 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3504 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3506 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3508 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3510 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3512 */	0xc,		/* FC_DOUBLE */
			0x5b,		/* FC_END */
/* 3514 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3516 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3518 */	
			0x11, 0x0,	/* FC_RP */
/* 3520 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3522) */
/* 3522 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 3524 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3526 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3528 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3530 */	0xc,		/* FC_DOUBLE */
			0x5b,		/* FC_END */
/* 3532 */	
			0x11, 0x0,	/* FC_RP */
/* 3534 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3536) */
/* 3536 */	
			0x1c,		/* FC_CVARRAY */
			0x7,		/* 7 */
/* 3538 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3540 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			
			0x20,		/* FC_LGVARRAY or FC_SPLIT */
/* 3542 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3544 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3546 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3548 */	0xc,		/* FC_DOUBLE */
			0x5b,		/* FC_END */
/* 3550 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3552 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3554 */	
			0x11, 0x0,	/* FC_RP */
/* 3556 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3558) */
/* 3558 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 3560 */	NdrFcShort( 0x8 ),	/* 8 */
/* 3562 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3564 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 3566 */	0xc,		/* FC_DOUBLE */
			0x5b,		/* FC_END */
/* 3568 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3570 */	NdrFcLong( 0xb ),	/* 11 */
/* 3574 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3576 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3578 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3580 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3582 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3584 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3586 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3588 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3590 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3592 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3594 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 3596 */	NdrFcShort( 0x6 ),	/* Offset= 6 (3602) */
/* 3598 */	
			0x13, 0x0,	/* FC_OP */
/* 3600 */	NdrFcShort( 0xfffffb8c ),	/* Offset= -1140 (2460) */
/* 3602 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 3604 */	NdrFcShort( 0x5 ),	/* 5 */
/* 3606 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3608 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3610 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (3598) */
/* 3612 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3614 */	NdrFcLong( 0xb ),	/* 11 */
/* 3618 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3620 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3622 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3624 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3626 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3628 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3630 */	
			0x12, 0x0,	/* FC_UP */
/* 3632 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3634) */
/* 3634 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x48,		/* 72 */
/* 3636 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3638 */	NdrFcShort( 0x2 ),	/* 2 */
/* 3640 */	NdrFcLong( 0x48746457 ),	/* 1215587415 */
/* 3644 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 3646 */	NdrFcLong( 0x52746457 ),	/* 1383359575 */
/* 3650 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 3652 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (3651) */
/* 3654 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 3656 */	NdrFcShort( 0x6 ),	/* 6 */
/* 3658 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3660 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3662 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (3630) */
/* 3664 */	
			0x12, 0x0,	/* FC_UP */
/* 3666 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (3634) */
/* 3668 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 3670 */	NdrFcShort( 0x7 ),	/* 7 */
/* 3672 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3674 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3676 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (3664) */
/* 3678 */	
			0x12, 0x0,	/* FC_UP */
/* 3680 */	NdrFcShort( 0xfffff9b6 ),	/* Offset= -1610 (2070) */
/* 3682 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3684 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3686 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3688 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3690) */
/* 3690 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3692 */	NdrFcLong( 0x105 ),	/* 261 */
/* 3696 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3698 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3700 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3702 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3704 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3706 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3708 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3710 */	NdrFcLong( 0x10e ),	/* 270 */
/* 3714 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3716 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3718 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3720 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3722 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3724 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3726 */	
			0x12, 0x0,	/* FC_UP */
/* 3728 */	NdrFcShort( 0xfffff986 ),	/* Offset= -1658 (2070) */
/* 3730 */	
			0x12, 0x0,	/* FC_UP */
/* 3732 */	NdrFcShort( 0x6 ),	/* Offset= 6 (3738) */
/* 3734 */	
			0x12, 0x0,	/* FC_UP */
/* 3736 */	NdrFcShort( 0xfffffbd6 ),	/* Offset= -1066 (2670) */
/* 3738 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 3740 */	NdrFcShort( 0x3 ),	/* 3 */
/* 3742 */	NdrFcShort( 0xc ),	/* 12 */
/* 3744 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3746 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (3734) */
/* 3748 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3750 */	NdrFcLong( 0x10e ),	/* 270 */
/* 3754 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3756 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3758 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3760 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3762 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3764 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3766 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3768 */	NdrFcLong( 0x10e ),	/* 270 */
/* 3772 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3774 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3776 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3778 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3780 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3782 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3784 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3786 */	NdrFcLong( 0xe ),	/* 14 */
/* 3790 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3792 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3794 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3796 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3798 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3800 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3802 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 3804 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3806 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3808 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3810 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3812 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3814) */
/* 3814 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3816 */	NdrFcLong( 0xf ),	/* 15 */
/* 3820 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3822 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3824 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3826 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3828 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3830 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3832 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3834 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3836) */
/* 3836 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3838 */	NdrFcLong( 0x100 ),	/* 256 */
/* 3842 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3844 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3846 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3848 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3850 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3852 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3854 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3856 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3858) */
/* 3858 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3860 */	NdrFcLong( 0xf ),	/* 15 */
/* 3864 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3866 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3868 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3870 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3872 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3874 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3876 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3878 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3880) */
/* 3880 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3882 */	NdrFcLong( 0x11b ),	/* 283 */
/* 3886 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3888 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3890 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3892 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3894 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3896 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3898 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3900 */	NdrFcLong( 0x118 ),	/* 280 */
/* 3904 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3906 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3908 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3910 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3912 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3914 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3916 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3918 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3920) */
/* 3920 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3922 */	NdrFcLong( 0x118 ),	/* 280 */
/* 3926 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3928 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3930 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3932 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3934 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3936 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3938 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 3940 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3942 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 3944 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3946 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3948 */	NdrFcLong( 0xf ),	/* 15 */
/* 3952 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3954 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3956 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3958 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3960 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3962 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3964 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3966 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3968) */
/* 3968 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3970 */	NdrFcLong( 0xf ),	/* 15 */
/* 3974 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3976 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3978 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3980 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3982 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3984 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3986 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3988 */	NdrFcLong( 0x10e ),	/* 270 */
/* 3992 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3994 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3996 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3998 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4000 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4002 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4004 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4006 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4008) */
/* 4008 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4010 */	NdrFcLong( 0x10e ),	/* 270 */
/* 4014 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4016 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4018 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4020 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4022 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4024 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4026 */	
			0x12, 0x0,	/* FC_UP */
/* 4028 */	NdrFcShort( 0x18 ),	/* Offset= 24 (4052) */
/* 4030 */	
			0x12, 0x0,	/* FC_UP */
/* 4032 */	NdrFcShort( 0xfffffe72 ),	/* Offset= -398 (3634) */
/* 4034 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4036 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4038 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4040 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4042 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4030) */
/* 4044 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 4046 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4048 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4050 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 4052 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 4054 */	NdrFcShort( 0x1c ),	/* 28 */
/* 4056 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4058 */	NdrFcShort( 0x0 ),	/* Offset= 0 (4058) */
/* 4060 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 4062 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (4034) */
/* 4064 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4066 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4068 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 4070 */	NdrFcShort( 0xffffffe6 ),	/* Offset= -26 (4044) */
/* 4072 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 4074 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4076 */	NdrFcLong( 0x118 ),	/* 280 */
/* 4080 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4082 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4084 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4086 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4088 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4090 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4092 */	
			0x12, 0x0,	/* FC_UP */
/* 4094 */	NdrFcShort( 0xfffffe34 ),	/* Offset= -460 (3634) */
/* 4096 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4098 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4100 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4102 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4104 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4092) */
/* 4106 */	
			0x12, 0x0,	/* FC_UP */
/* 4108 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4110) */
/* 4110 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 4112 */	NdrFcShort( 0x10 ),	/* 16 */
/* 4114 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4116 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4118 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 4120 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4122 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4124) */
/* 4124 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4126 */	NdrFcLong( 0x104 ),	/* 260 */
/* 4130 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4132 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4134 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4136 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4138 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4140 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4142 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 4144 */	NdrFcShort( 0xffffefdc ),	/* Offset= -4132 (12) */
/* 4146 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 4148 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4150) */
/* 4150 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 4152 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4154 */	
			0x11, 0x0,	/* FC_RP */
/* 4156 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4158) */
/* 4158 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 4160 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4162 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4164 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 4166 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 4168 */	NdrFcShort( 0xfffffff6 ),	/* Offset= -10 (4158) */
/* 4170 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4172 */	NdrFcLong( 0x10f ),	/* 271 */
/* 4176 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4178 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4180 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4182 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4184 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4186 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4188 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 4190 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4192 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4194 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4196) */
/* 4196 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4198 */	NdrFcLong( 0x105 ),	/* 261 */
/* 4202 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4204 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4206 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4208 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4210 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4212 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4214 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 4216 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4218 */	
			0x11, 0x0,	/* FC_RP */
/* 4220 */	NdrFcShort( 0xfffff990 ),	/* Offset= -1648 (2572) */
/* 4222 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 4224 */	NdrFcShort( 0x6 ),	/* Offset= 6 (4230) */
/* 4226 */	
			0x13, 0x0,	/* FC_OP */
/* 4228 */	NdrFcShort( 0xfffffdae ),	/* Offset= -594 (3634) */
/* 4230 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4232 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4234 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4236 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4238 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4226) */
/* 4240 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 4242 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4244 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4246 */	NdrFcLong( 0xf ),	/* 15 */
/* 4250 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4252 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4254 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4256 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4258 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4260 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4262 */	
			0x11, 0x0,	/* FC_RP */
/* 4264 */	NdrFcShort( 0xffffef64 ),	/* Offset= -4252 (12) */
/* 4266 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4268 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4270) */
/* 4270 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4272 */	NdrFcLong( 0xf ),	/* 15 */
/* 4276 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4278 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4280 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4282 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4284 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4286 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4288 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 4290 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4292 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 4294 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4296) */
/* 4296 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 4298 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4300 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4302 */	NdrFcLong( 0xe ),	/* 14 */
/* 4306 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4308 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4310 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4312 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4314 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4316 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4318 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4320 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4322) */
/* 4322 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4324 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4328 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4330 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4332 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4334 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4336 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4338 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4340 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4342 */	NdrFcLong( 0xe ),	/* 14 */
/* 4346 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4348 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4350 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4352 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4354 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4356 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4358 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 4360 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4362 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4364 */	NdrFcLong( 0xe ),	/* 14 */
/* 4368 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4370 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4372 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4374 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4376 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4378 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4380 */	
			0x11, 0x0,	/* FC_RP */
/* 4382 */	NdrFcShort( 0xffffeeee ),	/* Offset= -4370 (12) */
/* 4384 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4386 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4388) */
/* 4388 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 4390 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 4392 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 4394 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 4396 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4398 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4400 */	NdrFcLong( 0xe ),	/* 14 */
/* 4404 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4406 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4408 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4410 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4412 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4414 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4416 */	
			0x11, 0x0,	/* FC_RP */
/* 4418 */	NdrFcShort( 0xffffeeca ),	/* Offset= -4406 (12) */
/* 4420 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4422 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4424) */
/* 4424 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 4426 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 4428 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4430 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 4432 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4434 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 4436 */	NdrFcShort( 0xfffffeba ),	/* Offset= -326 (4110) */
/* 4438 */	
			0x12, 0x0,	/* FC_UP */
/* 4440 */	NdrFcShort( 0xfffffeb6 ),	/* Offset= -330 (4110) */
/* 4442 */	
			0x12, 0x0,	/* FC_UP */
/* 4444 */	NdrFcShort( 0xfffffeb2 ),	/* Offset= -334 (4110) */
/* 4446 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4448 */	NdrFcLong( 0x117 ),	/* 279 */
/* 4452 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4454 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4456 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4458 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4460 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4462 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4464 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 4466 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4468 */	
			0x11, 0x0,	/* FC_RP */
/* 4470 */	NdrFcShort( 0xfffffe98 ),	/* Offset= -360 (4110) */
/* 4472 */	
			0x11, 0x0,	/* FC_RP */
/* 4474 */	NdrFcShort( 0xffffee92 ),	/* Offset= -4462 (12) */
/* 4476 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 4478 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 4480 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 4482 */	
			0x12, 0x0,	/* FC_UP */
/* 4484 */	NdrFcShort( 0xfffffcae ),	/* Offset= -850 (3634) */
/* 4486 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4488 */	NdrFcShort( 0x9 ),	/* 9 */
/* 4490 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4492 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4494 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4482) */
/* 4496 */	
			0x11, 0x0,	/* FC_RP */
/* 4498 */	NdrFcShort( 0x8 ),	/* Offset= 8 (4506) */
/* 4500 */	
			0x1d,		/* FC_SMFARRAY */
			0x3,		/* 3 */
/* 4502 */	NdrFcShort( 0x18 ),	/* 24 */
/* 4504 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 4506 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 4508 */	NdrFcShort( 0x18 ),	/* 24 */
/* 4510 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 4512 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4500) */
/* 4514 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 4516 */	
			0x12, 0x0,	/* FC_UP */
/* 4518 */	NdrFcShort( 0xfffffc8c ),	/* Offset= -884 (3634) */
/* 4520 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4522 */	NdrFcShort( 0x9 ),	/* 9 */
/* 4524 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4526 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4528 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4516) */
/* 4530 */	
			0x12, 0x0,	/* FC_UP */
/* 4532 */	NdrFcShort( 0xfffff866 ),	/* Offset= -1946 (2586) */
/* 4534 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4536 */	NdrFcShort( 0xa ),	/* 10 */
/* 4538 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4540 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4542 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4530) */
/* 4544 */	
			0x12, 0x0,	/* FC_UP */
/* 4546 */	NdrFcShort( 0xfffffc70 ),	/* Offset= -912 (3634) */
/* 4548 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4550 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4552 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4554 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4556 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4544) */
/* 4558 */	
			0x12, 0x0,	/* FC_UP */
/* 4560 */	NdrFcShort( 0xfffffc62 ),	/* Offset= -926 (3634) */
/* 4562 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4564 */	NdrFcShort( 0x9 ),	/* 9 */
/* 4566 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4568 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4570 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4558) */
/* 4572 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 4574 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4576 */	
			0x11, 0x0,	/* FC_RP */
/* 4578 */	NdrFcShort( 0xfffffdf2 ),	/* Offset= -526 (4052) */
/* 4580 */	
			0x11, 0x0,	/* FC_RP */
/* 4582 */	NdrFcShort( 0xfffffe28 ),	/* Offset= -472 (4110) */
/* 4584 */	
			0x11, 0x0,	/* FC_RP */
/* 4586 */	NdrFcShort( 0xfffffe24 ),	/* Offset= -476 (4110) */
/* 4588 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4590 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4592) */
/* 4592 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4594 */	NdrFcLong( 0x116 ),	/* 278 */
/* 4598 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4600 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4602 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4604 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4606 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4608 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4610 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4612 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4614) */
/* 4614 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4616 */	NdrFcLong( 0x115 ),	/* 277 */
/* 4620 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4622 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4624 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4626 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4628 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4630 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4632 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 4634 */	NdrFcShort( 0xfffffdf4 ),	/* Offset= -524 (4110) */
/* 4636 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 4638 */	NdrFcShort( 0xfffffdf0 ),	/* Offset= -528 (4110) */
/* 4640 */	
			0x11, 0x0,	/* FC_RP */
/* 4642 */	NdrFcShort( 0x1e ),	/* Offset= 30 (4672) */
/* 4644 */	
			0x13, 0x0,	/* FC_OP */
/* 4646 */	NdrFcShort( 0xfffffc0c ),	/* Offset= -1012 (3634) */
/* 4648 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4650 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4652 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4654 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4656 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4644) */
/* 4658 */	
			0x13, 0x0,	/* FC_OP */
/* 4660 */	NdrFcShort( 0xfffffbfe ),	/* Offset= -1026 (3634) */
/* 4662 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 4664 */	NdrFcShort( 0xb ),	/* 11 */
/* 4666 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4668 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4670 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4658) */
/* 4672 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 4674 */	NdrFcShort( 0x14 ),	/* 20 */
/* 4676 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4678 */	NdrFcShort( 0x0 ),	/* Offset= 0 (4678) */
/* 4680 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4682 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 4684 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (4648) */
/* 4686 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 4688 */	NdrFcShort( 0xffffffe6 ),	/* Offset= -26 (4662) */
/* 4690 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 4692 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 4694 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4696 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4698 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 4700 */	
			0x11, 0x0,	/* FC_RP */
/* 4702 */	NdrFcShort( 0xfffffdb0 ),	/* Offset= -592 (4110) */
/* 4704 */	
			0x12, 0x0,	/* FC_UP */
/* 4706 */	NdrFcShort( 0xfffff5a8 ),	/* Offset= -2648 (2058) */
/* 4708 */	
			0x11, 0x0,	/* FC_RP */
/* 4710 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4712) */
/* 4712 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 4714 */	NdrFcShort( 0x10 ),	/* 16 */
/* 4716 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4718 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4720 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 4722 */	
			0x12, 0x0,	/* FC_UP */
/* 4724 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (4712) */
/* 4726 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4728 */	NdrFcLong( 0x12a ),	/* 298 */
/* 4732 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4734 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4736 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4738 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4740 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4742 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4744 */	
			0x12, 0x0,	/* FC_UP */
/* 4746 */	NdrFcShort( 0xfffff580 ),	/* Offset= -2688 (2058) */
/* 4748 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 4750 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4752) */
/* 4752 */	
			0x13, 0x0,	/* FC_OP */
/* 4754 */	NdrFcShort( 0xfffff77a ),	/* Offset= -2182 (2572) */
/* 4756 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 4758 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4760 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4762 */	NdrFcLong( 0x10f ),	/* 271 */
/* 4766 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4768 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4770 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4772 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4774 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4776 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4778 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 4780 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4782 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 4784 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4786 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4788 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4790) */
/* 4790 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4792 */	NdrFcLong( 0x10f ),	/* 271 */
/* 4796 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4798 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4800 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4802 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4804 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4806 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4808 */	
			0x12, 0x0,	/* FC_UP */
/* 4810 */	NdrFcShort( 0xfffff540 ),	/* Offset= -2752 (2058) */
/* 4812 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 4814 */	NdrFcShort( 0xfffffd70 ),	/* Offset= -656 (4158) */
/* 4816 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4818 */	NdrFcLong( 0x10e ),	/* 270 */
/* 4822 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4824 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4826 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4828 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4830 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4832 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4834 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 4836 */	NdrFcShort( 0x8 ),	/* 8 */
/* 4838 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4840 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 4842 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 4844 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4846 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 4848 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4850 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4852 */	NdrFcLong( 0x10e ),	/* 270 */
/* 4856 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4858 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4860 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4862 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4864 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4866 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4868 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 4870 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4872 */	
			0x11, 0x0,	/* FC_RP */
/* 4874 */	NdrFcShort( 0x18 ),	/* Offset= 24 (4898) */
/* 4876 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 4878 */	NdrFcShort( 0x10 ),	/* 16 */
/* 4880 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 4882 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 4884 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4886 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4888 */	0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 4890 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4892 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 4894 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 4896 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 4898 */	
			0x1c,		/* FC_CVARRAY */
			0x3,		/* 3 */
/* 4900 */	NdrFcShort( 0x10 ),	/* 16 */
/* 4902 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 4904 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 4906 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 4908 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 4910 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 4912 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x4a,		/* FC_VARIABLE_OFFSET */
/* 4914 */	NdrFcShort( 0x10 ),	/* 16 */
/* 4916 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4918 */	NdrFcShort( 0x1 ),	/* 1 */
/* 4920 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4922 */	NdrFcShort( 0x4 ),	/* 4 */
/* 4924 */	0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 4926 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 4928 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 4930 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffc9 ),	/* Offset= -55 (4876) */
			0x5b,		/* FC_END */
/* 4934 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 4936 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 4938 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 4940 */	NdrFcShort( 0x2 ),	/* Offset= 2 (4942) */
/* 4942 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4944 */	NdrFcLong( 0x104 ),	/* 260 */
/* 4948 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4950 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4952 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4954 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4956 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4958 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4960 */	
			0x11, 0x0,	/* FC_RP */
/* 4962 */	NdrFcShort( 0x26 ),	/* Offset= 38 (5000) */
/* 4964 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 4966 */	NdrFcLong( 0x0 ),	/* 0 */
/* 4970 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4972 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4974 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 4976 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4978 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 4980 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 4982 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 4984 */	NdrFcShort( 0x18 ),	/* 24 */
/* 4986 */	NdrFcShort( 0x0 ),	/* 0 */
/* 4988 */	NdrFcShort( 0xc ),	/* Offset= 12 (5000) */
/* 4990 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 4992 */	NdrFcShort( 0xffffec8c ),	/* Offset= -4980 (12) */
/* 4994 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 4996 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffdf ),	/* Offset= -33 (4964) */
			0x5b,		/* FC_END */
/* 5000 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 5002 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5004 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 5006 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5008 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 5010 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5012 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5014 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (4982) */
/* 5016 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5018 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5020 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5022 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 5024 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5026) */
/* 5026 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5028 */	NdrFcLong( 0x1c1 ),	/* 449 */
/* 5032 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5034 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5036 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5038 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5040 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5042 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5044 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5046 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5048 */	
			0x11, 0x0,	/* FC_RP */
/* 5050 */	NdrFcShort( 0xffffec52 ),	/* Offset= -5038 (12) */
/* 5052 */	
			0x11, 0x0,	/* FC_RP */
/* 5054 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5056) */
/* 5056 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5058 */	NdrFcShort( 0x10 ),	/* 16 */
/* 5060 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5062 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5064 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5066 */	NdrFcShort( 0xffffec42 ),	/* Offset= -5054 (12) */
/* 5068 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5070 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 5072 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5074) */
/* 5074 */	
			0x13, 0x0,	/* FC_OP */
/* 5076 */	NdrFcShort( 0x1c ),	/* Offset= 28 (5104) */
/* 5078 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 5080 */	NdrFcShort( 0x28 ),	/* 40 */
/* 5082 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 5084 */	0xb,		/* FC_HYPER */
			0xb,		/* FC_HYPER */
/* 5086 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5088 */	NdrFcShort( 0xffffec2c ),	/* Offset= -5076 (12) */
/* 5090 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5092 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 5094 */	NdrFcShort( 0x30 ),	/* 48 */
/* 5096 */	0x8,		/* FC_LONG */
			0x40,		/* FC_STRUCTPAD4 */
/* 5098 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5100 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (5078) */
/* 5102 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5104 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 5106 */	NdrFcShort( 0x30 ),	/* 48 */
/* 5108 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5110 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 5112 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5114 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (5092) */
/* 5116 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5118 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 5120 */	NdrFcShort( 0x18 ),	/* 24 */
/* 5122 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5124 */	NdrFcShort( 0xffffec08 ),	/* Offset= -5112 (12) */
/* 5126 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 5128 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5130 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5132 */	NdrFcShort( 0x18 ),	/* 24 */
/* 5134 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5136 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5138 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5140 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (5118) */
/* 5142 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5144 */	
			0x11, 0x0,	/* FC_RP */
/* 5146 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5148) */
/* 5148 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5150 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5152 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5154 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5156 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 5158 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5160 */	NdrFcShort( 0x18 ),	/* 24 */
/* 5162 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5164 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5166 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5168 */	NdrFcShort( 0xffffffce ),	/* Offset= -50 (5118) */
/* 5170 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5172 */	
			0x11, 0x0,	/* FC_RP */
/* 5174 */	NdrFcShort( 0xffffebd6 ),	/* Offset= -5162 (12) */
/* 5176 */	
			0x11, 0x0,	/* FC_RP */
/* 5178 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5180) */
/* 5180 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5182 */	NdrFcShort( 0x10 ),	/* 16 */
/* 5184 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5186 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5188 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5190 */	NdrFcShort( 0xffffebc6 ),	/* Offset= -5178 (12) */
/* 5192 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5194 */	
			0x11, 0x0,	/* FC_RP */
/* 5196 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5198) */
/* 5198 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5200 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5202 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5204 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5206 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 5208 */	
			0x11, 0x0,	/* FC_RP */
/* 5210 */	NdrFcShort( 0x14 ),	/* Offset= 20 (5230) */
/* 5212 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 5214 */	NdrFcShort( 0x1 ),	/* 1 */
/* 5216 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 5218 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 5220 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 5222 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 5224 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5226 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (5212) */
/* 5228 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 5230 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5232 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5234 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5236 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5238 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 5240 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 5242 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5244 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5246 */	NdrFcShort( 0x1 ),	/* 1 */
/* 5248 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5250 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5252 */	0x13, 0x0,	/* FC_OP */
/* 5254 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (5222) */
/* 5256 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 5258 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5260 */	
			0x11, 0x0,	/* FC_RP */
/* 5262 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5264) */
/* 5264 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5266 */	NdrFcShort( 0x10 ),	/* 16 */
/* 5268 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5270 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5272 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5274 */	NdrFcShort( 0xffffeb72 ),	/* Offset= -5262 (12) */
/* 5276 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5278 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 5280 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5282) */
/* 5282 */	
			0x13, 0x0,	/* FC_OP */
/* 5284 */	NdrFcShort( 0xc ),	/* Offset= 12 (5296) */
/* 5286 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 5288 */	NdrFcShort( 0x14 ),	/* 20 */
/* 5290 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 5292 */	0x0,		/* 0 */
			NdrFcShort( 0xffffeb5f ),	/* Offset= -5281 (12) */
			0x5b,		/* FC_END */
/* 5296 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5298 */	NdrFcShort( 0x14 ),	/* 20 */
/* 5300 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5302 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5304 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5306 */	NdrFcShort( 0xffffffec ),	/* Offset= -20 (5286) */
/* 5308 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5310 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5312 */	NdrFcLong( 0x1a2 ),	/* 418 */
/* 5316 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5318 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5320 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5322 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5324 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5326 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5328 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 5330 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5332) */
/* 5332 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5334 */	NdrFcLong( 0x1a3 ),	/* 419 */
/* 5338 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5340 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5342 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5344 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5346 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5348 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5350 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5352 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5356 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5358 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5360 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5362 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5364 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5366 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5368 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5370 */	NdrFcLong( 0x1a2 ),	/* 418 */
/* 5374 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5376 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5378 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5380 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5382 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5384 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5386 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 5388 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5390) */
/* 5390 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5392 */	NdrFcLong( 0x1a3 ),	/* 419 */
/* 5396 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5398 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5400 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5402 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5404 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5406 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5408 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5410 */	0xd,		/* FC_ENUM16 */
			0x5c,		/* FC_PAD */
/* 5412 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5414 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5416 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 5418 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5420 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5422 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5424 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 5426 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5428) */
/* 5428 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 5430 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5432) */
/* 5432 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 5434 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5436 */	
			0x11, 0x0,	/* FC_RP */
/* 5438 */	NdrFcShort( 0xffffeace ),	/* Offset= -5426 (12) */
/* 5440 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5442 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5444 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5446 */	NdrFcLong( 0x1a2 ),	/* 418 */
/* 5450 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5452 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5454 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5456 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5458 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5460 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5462 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 5464 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5466) */
/* 5466 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5468 */	NdrFcLong( 0x1a3 ),	/* 419 */
/* 5472 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5474 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5476 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5478 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5480 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5482 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5484 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5486 */	NdrFcLong( 0x0 ),	/* 0 */
/* 5490 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5492 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5494 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5496 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5498 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5500 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5502 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5504 */	NdrFcLong( 0x1a2 ),	/* 418 */
/* 5508 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5510 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5512 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5514 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5516 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5518 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5520 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 5522 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5524) */
/* 5524 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5526 */	NdrFcLong( 0x1a3 ),	/* 419 */
/* 5530 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5532 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5534 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5536 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5538 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5540 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5542 */	
			0x12, 0x0,	/* FC_UP */
/* 5544 */	NdrFcShort( 0xfffff88a ),	/* Offset= -1910 (3634) */
/* 5546 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 5548 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5550 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5552 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5554 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (5542) */
/* 5556 */	
			0x11, 0x0,	/* FC_RP */
/* 5558 */	NdrFcShort( 0xffffea56 ),	/* Offset= -5546 (12) */
/* 5560 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 5562 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5564) */
/* 5564 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 5566 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 5568 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5570 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 5572 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 5574 */	
			0x12, 0x0,	/* FC_UP */
/* 5576 */	NdrFcShort( 0xfffff86a ),	/* Offset= -1942 (3634) */
/* 5578 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 5580 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5582 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5584 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5586 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (5574) */
/* 5588 */	
			0x12, 0x0,	/* FC_UP */
/* 5590 */	NdrFcShort( 0x10 ),	/* Offset= 16 (5606) */
/* 5592 */	
			0x1f,		/* FC_SMVARRAY */
			0x0,		/* 0 */
/* 5594 */	NdrFcShort( 0x400 ),	/* 1024 */
/* 5596 */	NdrFcShort( 0x400 ),	/* 1024 */
/* 5598 */	NdrFcShort( 0x1 ),	/* 1 */
/* 5600 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 5602 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 5604 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 5606 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 5608 */	NdrFcShort( 0x404 ),	/* 1028 */
/* 5610 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5612 */	NdrFcShort( 0x0 ),	/* Offset= 0 (5612) */
/* 5614 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 5616 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffe7 ),	/* Offset= -25 (5592) */
			0x5b,		/* FC_END */
/* 5620 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 5622 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5624 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5626 */	NdrFcLong( 0x10e ),	/* 270 */
/* 5630 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5632 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5634 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 5636 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5638 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 5640 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 5642 */	
			0x12, 0x0,	/* FC_UP */
/* 5644 */	NdrFcShort( 0xfffff826 ),	/* Offset= -2010 (3634) */
/* 5646 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 5648 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5650 */	NdrFcShort( 0x4 ),	/* 4 */
/* 5652 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5654 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (5642) */
/* 5656 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 5658 */	NdrFcShort( 0x18 ),	/* 24 */
/* 5660 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 5662 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 5664 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5666 */	NdrFcShort( 0xfffffddc ),	/* Offset= -548 (5118) */
/* 5668 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5670 */	
			0x11, 0x0,	/* FC_RP */
/* 5672 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5674) */
/* 5674 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 5676 */	NdrFcShort( 0x38 ),	/* 56 */
/* 5678 */	NdrFcShort( 0x0 ),	/* 0 */
/* 5680 */	NdrFcShort( 0x0 ),	/* Offset= 0 (5680) */
/* 5682 */	0xb,		/* FC_HYPER */
			0xb,		/* FC_HYPER */
/* 5684 */	0xb,		/* FC_HYPER */
			0xb,		/* FC_HYPER */
/* 5686 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 5688 */	NdrFcShort( 0xffffe9d4 ),	/* Offset= -5676 (12) */
/* 5690 */	0x8,		/* FC_LONG */
			0x40,		/* FC_STRUCTPAD4 */
/* 5692 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 5694 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 5696 */	NdrFcShort( 0x8 ),	/* 8 */
/* 5698 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 5700 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5702 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 5704 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 5706 */	NdrFcShort( 0x1 ),	/* 1 */
/* 5708 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 5710 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 5712 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 5714 */	
			0x11, 0x0,	/* FC_RP */
/* 5716 */	NdrFcShort( 0xffffe9b8 ),	/* Offset= -5704 (12) */
/* 5718 */	
			0x11, 0x0,	/* FC_RP */
/* 5720 */	NdrFcShort( 0xffffe9b4 ),	/* Offset= -5708 (12) */
/* 5722 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 5724 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5726) */
/* 5726 */	
			0x2f,		/* FC_IP */
			0x5c,		/* FC_PAD */
/* 5728 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 5730 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 5732 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5734 */	NdrFcLong( 0xa9d758a0 ),	/* -1445504864 */
/* 5738 */	NdrFcShort( 0x4617 ),	/* 17943 */
/* 5740 */	NdrFcShort( 0x11cf ),	/* 4559 */
/* 5742 */	0x95,		/* 149 */
			0xfc,		/* 252 */
/* 5744 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 5746 */	0x0,		/* 0 */
			0x68,		/* 104 */
/* 5748 */	0xd,		/* 13 */
			0xb4,		/* 180 */
/* 5750 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5752 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5754 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 5756 */	NdrFcShort( 0x2 ),	/* Offset= 2 (5758) */
/* 5758 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 5760 */	NdrFcLong( 0x4a8df970 ),	/* 1250818416 */
/* 5764 */	NdrFcShort( 0x8d9a ),	/* -29286 */
/* 5766 */	NdrFcShort( 0x11cf ),	/* 4559 */
/* 5768 */	0x88,		/* 136 */
			0x27,		/* 39 */
/* 5770 */	0x0,		/* 0 */
			0xaa,		/* 170 */
/* 5772 */	0x0,		/* 0 */
			0xb5,		/* 181 */
/* 5774 */	0x69,		/* 105 */
			0xf5,		/* 245 */
/* 5776 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5778 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5780 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5782 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 5784 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 5786 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */

			0x0
        }
    };

static const USER_MARSHAL_ROUTINE_QUADRUPLE UserMarshalRoutines[ WIRE_MARSHAL_TABLE_SIZE ] = 
        {
            
            {
            SNB_UserSize
            ,SNB_UserMarshal
            ,SNB_UserUnmarshal
            ,SNB_UserFree
            },
            {
            CLIPFORMAT_UserSize
            ,CLIPFORMAT_UserMarshal
            ,CLIPFORMAT_UserUnmarshal
            ,CLIPFORMAT_UserFree
            },
            {
            ASYNC_STGMEDIUM_UserSize
            ,ASYNC_STGMEDIUM_UserMarshal
            ,ASYNC_STGMEDIUM_UserUnmarshal
            ,ASYNC_STGMEDIUM_UserFree
            },
            {
            STGMEDIUM_UserSize
            ,STGMEDIUM_UserMarshal
            ,STGMEDIUM_UserUnmarshal
            ,STGMEDIUM_UserFree
            },
            {
            FLAG_STGMEDIUM_UserSize
            ,FLAG_STGMEDIUM_UserMarshal
            ,FLAG_STGMEDIUM_UserUnmarshal
            ,FLAG_STGMEDIUM_UserFree
            },
            {
            HBITMAP_UserSize
            ,HBITMAP_UserMarshal
            ,HBITMAP_UserUnmarshal
            ,HBITMAP_UserFree
            },
            {
            HICON_UserSize
            ,HICON_UserMarshal
            ,HICON_UserUnmarshal
            ,HICON_UserFree
            },
            {
            HDC_UserSize
            ,HDC_UserMarshal
            ,HDC_UserUnmarshal
            ,HDC_UserFree
            },
            {
            HWND_UserSize
            ,HWND_UserMarshal
            ,HWND_UserUnmarshal
            ,HWND_UserFree
            },
            {
            HMENU_UserSize
            ,HMENU_UserMarshal
            ,HMENU_UserUnmarshal
            ,HMENU_UserFree
            },
            {
            HGLOBAL_UserSize
            ,HGLOBAL_UserMarshal
            ,HGLOBAL_UserUnmarshal
            ,HGLOBAL_UserFree
            },
            {
            HACCEL_UserSize
            ,HACCEL_UserMarshal
            ,HACCEL_UserUnmarshal
            ,HACCEL_UserFree
            }

        };


static void __RPC_USER IEnumFORMATETC_DVTARGETDEVICEExprEval_0000( PMIDL_STUB_MESSAGE pStubMsg )
{
    DVTARGETDEVICE *pS	=	( DVTARGETDEVICE * )(pStubMsg->StackTop - 12);
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->tdSize - sizeof( DWORD  ) - 4 * sizeof( WORD  ) );
}

static const EXPR_EVAL ExprEvalRoutines[] = 
    {
    IEnumFORMATETC_DVTARGETDEVICEExprEval_0000
    };



/* Standard interface: __MIDL_itf_mega_0000, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IUnknown, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Standard interface: __MIDL_itf_mega_0005, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: AsyncIUnknown, ver. 0.0,
   GUID={0x000e0000,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IClassFactory, ver. 0.0,
   GUID={0x00000001,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IClassFactory_FormatStringOffsetTable[] =
    {
    0,
    34
    };

static const MIDL_STUBLESS_PROXY_INFO IClassFactory_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IClassFactory_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IClassFactory_StubThunkTable[] = 
    {
    IClassFactory_RemoteCreateInstance_Thunk,
    IClassFactory_RemoteLockServer_Thunk
    };

static const MIDL_SERVER_INFO IClassFactory_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IClassFactory_FormatStringOffsetTable[-3],
    &IClassFactory_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IClassFactoryProxyVtbl = 
{
    &IClassFactory_ProxyInfo,
    &IID_IClassFactory,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IClassFactory_CreateInstance_Proxy ,
    IClassFactory_LockServer_Proxy
};

const CInterfaceStubVtbl _IClassFactoryStubVtbl =
{
    &IID_IClassFactory,
    &IClassFactory_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0007, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IMarshal, ver. 0.0,
   GUID={0x00000003,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IMarshal2, ver. 0.0,
   GUID={0x000001cf,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IMalloc, ver. 0.0,
   GUID={0x00000002,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IMallocSpy, ver. 0.0,
   GUID={0x0000001d,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IStdMarshalInfo, ver. 0.0,
   GUID={0x00000018,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IExternalConnection, ver. 0.0,
   GUID={0x00000019,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Standard interface: __MIDL_itf_mega_0013, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IMultiQI, ver. 0.0,
   GUID={0x00000020,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: AsyncIMultiQI, ver. 0.0,
   GUID={0x000e0020,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IInternalUnknown, ver. 0.0,
   GUID={0x00000021,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IEnumUnknown, ver. 0.0,
   GUID={0x00000100,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumUnknown_FormatStringOffsetTable[] =
    {
    62,
    102,
    130,
    152
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumUnknown_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumUnknown_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumUnknown_StubThunkTable[] = 
    {
    IEnumUnknown_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumUnknown_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumUnknown_FormatStringOffsetTable[-3],
    &IEnumUnknown_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumUnknownProxyVtbl = 
{
    &IEnumUnknown_ProxyInfo,
    &IID_IEnumUnknown,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumUnknown_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumUnknown::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumUnknown::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumUnknown::Clone */
};

const CInterfaceStubVtbl _IEnumUnknownStubVtbl =
{
    &IID_IEnumUnknown,
    &IEnumUnknown_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IBindCtx, ver. 0.0,
   GUID={0x0000000e,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IBindCtx_FormatStringOffsetTable[] =
    {
    180,
    208,
    236,
    258,
    286,
    314,
    342,
    376,
    410,
    438
    };

static const MIDL_STUBLESS_PROXY_INFO IBindCtx_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IBindCtx_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IBindCtx_StubThunkTable[] = 
    {
    0,
    0,
    0,
    IBindCtx_RemoteSetBindOptions_Thunk,
    IBindCtx_RemoteGetBindOptions_Thunk,
    0,
    0,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IBindCtx_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IBindCtx_FormatStringOffsetTable[-3],
    &IBindCtx_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(13) _IBindCtxProxyVtbl = 
{
    &IBindCtx_ProxyInfo,
    &IID_IBindCtx,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IBindCtx::RegisterObjectBound */ ,
    (void *) (INT_PTR) -1 /* IBindCtx::RevokeObjectBound */ ,
    (void *) (INT_PTR) -1 /* IBindCtx::ReleaseBoundObjects */ ,
    IBindCtx_SetBindOptions_Proxy ,
    IBindCtx_GetBindOptions_Proxy ,
    (void *) (INT_PTR) -1 /* IBindCtx::GetRunningObjectTable */ ,
    (void *) (INT_PTR) -1 /* IBindCtx::RegisterObjectParam */ ,
    (void *) (INT_PTR) -1 /* IBindCtx::GetObjectParam */ ,
    (void *) (INT_PTR) -1 /* IBindCtx::EnumObjectParam */ ,
    (void *) (INT_PTR) -1 /* IBindCtx::RevokeObjectParam */
};

const CInterfaceStubVtbl _IBindCtxStubVtbl =
{
    &IID_IBindCtx,
    &IBindCtx_ServerInfo,
    13,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumMoniker, ver. 0.0,
   GUID={0x00000102,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumMoniker_FormatStringOffsetTable[] =
    {
    466,
    506,
    534,
    556
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumMoniker_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumMoniker_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumMoniker_StubThunkTable[] = 
    {
    IEnumMoniker_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumMoniker_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumMoniker_FormatStringOffsetTable[-3],
    &IEnumMoniker_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumMonikerProxyVtbl = 
{
    &IEnumMoniker_ProxyInfo,
    &IID_IEnumMoniker,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumMoniker_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumMoniker::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumMoniker::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumMoniker::Clone */
};

const CInterfaceStubVtbl _IEnumMonikerStubVtbl =
{
    &IID_IEnumMoniker,
    &IEnumMoniker_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IRunnableObject, ver. 0.0,
   GUID={0x00000126,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IRunnableObject_FormatStringOffsetTable[] =
    {
    584,
    612,
    640,
    662,
    696
    };

static const MIDL_STUBLESS_PROXY_INFO IRunnableObject_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IRunnableObject_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IRunnableObject_StubThunkTable[] = 
    {
    0,
    0,
    IRunnableObject_RemoteIsRunning_Thunk,
    0,
    0
    };

static const MIDL_SERVER_INFO IRunnableObject_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IRunnableObject_FormatStringOffsetTable[-3],
    &IRunnableObject_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(8) _IRunnableObjectProxyVtbl = 
{
    &IRunnableObject_ProxyInfo,
    &IID_IRunnableObject,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IRunnableObject::GetRunningClass */ ,
    (void *) (INT_PTR) -1 /* IRunnableObject::Run */ ,
    IRunnableObject_IsRunning_Proxy ,
    (void *) (INT_PTR) -1 /* IRunnableObject::LockRunning */ ,
    (void *) (INT_PTR) -1 /* IRunnableObject::SetContainedObject */
};

const CInterfaceStubVtbl _IRunnableObjectStubVtbl =
{
    &IID_IRunnableObject,
    &IRunnableObject_ServerInfo,
    8,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IRunningObjectTable, ver. 0.0,
   GUID={0x00000010,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IRunningObjectTable_FormatStringOffsetTable[] =
    {
    724,
    770,
    798,
    826,
    860,
    894,
    928
    };

static const MIDL_STUBLESS_PROXY_INFO IRunningObjectTable_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IRunningObjectTable_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IRunningObjectTable_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IRunningObjectTable_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(10) _IRunningObjectTableProxyVtbl = 
{
    &IRunningObjectTable_ProxyInfo,
    &IID_IRunningObjectTable,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IRunningObjectTable::Register */ ,
    (void *) (INT_PTR) -1 /* IRunningObjectTable::Revoke */ ,
    (void *) (INT_PTR) -1 /* IRunningObjectTable::IsRunning */ ,
    (void *) (INT_PTR) -1 /* IRunningObjectTable::GetObject */ ,
    (void *) (INT_PTR) -1 /* IRunningObjectTable::NoteChangeTime */ ,
    (void *) (INT_PTR) -1 /* IRunningObjectTable::GetTimeOfLastChange */ ,
    (void *) (INT_PTR) -1 /* IRunningObjectTable::EnumRunning */
};

const CInterfaceStubVtbl _IRunningObjectTableStubVtbl =
{
    &IID_IRunningObjectTable,
    &IRunningObjectTable_ServerInfo,
    10,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IPersist, ver. 0.0,
   GUID={0x0000010c,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IPersist_FormatStringOffsetTable[] =
    {
    956
    };

static const MIDL_STUBLESS_PROXY_INFO IPersist_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPersist_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPersist_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPersist_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IPersistProxyVtbl = 
{
    &IPersist_ProxyInfo,
    &IID_IPersist,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPersist::GetClassID */
};

const CInterfaceStubVtbl _IPersistStubVtbl =
{
    &IID_IPersist,
    &IPersist_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IPersistStream, ver. 0.0,
   GUID={0x00000109,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IPersistStream_FormatStringOffsetTable[] =
    {
    956,
    984,
    1006,
    1034,
    1068
    };

static const MIDL_STUBLESS_PROXY_INFO IPersistStream_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPersistStream_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPersistStream_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPersistStream_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(8) _IPersistStreamProxyVtbl = 
{
    &IPersistStream_ProxyInfo,
    &IID_IPersistStream,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPersist::GetClassID */ ,
    (void *) (INT_PTR) -1 /* IPersistStream::IsDirty */ ,
    (void *) (INT_PTR) -1 /* IPersistStream::Load */ ,
    (void *) (INT_PTR) -1 /* IPersistStream::Save */ ,
    (void *) (INT_PTR) -1 /* IPersistStream::GetSizeMax */
};

const CInterfaceStubVtbl _IPersistStreamStubVtbl =
{
    &IID_IPersistStream,
    &IPersistStream_ServerInfo,
    8,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IMoniker, ver. 0.0,
   GUID={0x0000000f,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IMoniker_FormatStringOffsetTable[] =
    {
    956,
    984,
    1006,
    1034,
    1068,
    1096,
    1142,
    1188,
    1234,
    1274,
    1308,
    1336,
    1364,
    1404,
    1444,
    1472,
    1506,
    1540,
    1580,
    1632
    };

static const MIDL_STUBLESS_PROXY_INFO IMoniker_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IMoniker_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IMoniker_StubThunkTable[] = 
    {
    0,
    0,
    0,
    0,
    0,
    IMoniker_RemoteBindToObject_Thunk,
    IMoniker_RemoteBindToStorage_Thunk,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IMoniker_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IMoniker_FormatStringOffsetTable[-3],
    &IMoniker_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(23) _IMonikerProxyVtbl = 
{
    &IMoniker_ProxyInfo,
    &IID_IMoniker,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPersist::GetClassID */ ,
    (void *) (INT_PTR) -1 /* IPersistStream::IsDirty */ ,
    (void *) (INT_PTR) -1 /* IPersistStream::Load */ ,
    (void *) (INT_PTR) -1 /* IPersistStream::Save */ ,
    (void *) (INT_PTR) -1 /* IPersistStream::GetSizeMax */ ,
    IMoniker_BindToObject_Proxy ,
    IMoniker_BindToStorage_Proxy ,
    (void *) (INT_PTR) -1 /* IMoniker::Reduce */ ,
    (void *) (INT_PTR) -1 /* IMoniker::ComposeWith */ ,
    (void *) (INT_PTR) -1 /* IMoniker::Enum */ ,
    (void *) (INT_PTR) -1 /* IMoniker::IsEqual */ ,
    (void *) (INT_PTR) -1 /* IMoniker::Hash */ ,
    (void *) (INT_PTR) -1 /* IMoniker::IsRunning */ ,
    (void *) (INT_PTR) -1 /* IMoniker::GetTimeOfLastChange */ ,
    (void *) (INT_PTR) -1 /* IMoniker::Inverse */ ,
    (void *) (INT_PTR) -1 /* IMoniker::CommonPrefixWith */ ,
    (void *) (INT_PTR) -1 /* IMoniker::RelativePathTo */ ,
    (void *) (INT_PTR) -1 /* IMoniker::GetDisplayName */ ,
    (void *) (INT_PTR) -1 /* IMoniker::ParseDisplayName */ ,
    (void *) (INT_PTR) -1 /* IMoniker::IsSystemMoniker */
};

const CInterfaceStubVtbl _IMonikerStubVtbl =
{
    &IID_IMoniker,
    &IMoniker_ServerInfo,
    23,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IROTData, ver. 0.0,
   GUID={0xf29f6bc0,0x5021,0x11ce,{0xaa,0x15,0x00,0x00,0x69,0x01,0x29,0x3f}} */

#pragma code_seg(".orpc")
static const unsigned short IROTData_FormatStringOffsetTable[] =
    {
    1660
    };

static const MIDL_STUBLESS_PROXY_INFO IROTData_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IROTData_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IROTData_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IROTData_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IROTDataProxyVtbl = 
{
    &IROTData_ProxyInfo,
    &IID_IROTData,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IROTData::GetComparisonData */
};

const CInterfaceStubVtbl _IROTDataStubVtbl =
{
    &IID_IROTData,
    &IROTData_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumString, ver. 0.0,
   GUID={0x00000101,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumString_FormatStringOffsetTable[] =
    {
    1700,
    1740,
    1768,
    1790
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumString_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumString_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumString_StubThunkTable[] = 
    {
    IEnumString_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumString_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumString_FormatStringOffsetTable[-3],
    &IEnumString_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumStringProxyVtbl = 
{
    &IEnumString_ProxyInfo,
    &IID_IEnumString,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumString_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumString::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumString::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumString::Clone */
};

const CInterfaceStubVtbl _IEnumStringStubVtbl =
{
    &IID_IEnumString,
    &IEnumString_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: ISequentialStream, ver. 0.0,
   GUID={0x0c733a30,0x2a1c,0x11ce,{0xad,0xe5,0x00,0xaa,0x00,0x44,0x77,0x3d}} */

#pragma code_seg(".orpc")
static const unsigned short ISequentialStream_FormatStringOffsetTable[] =
    {
    1818,
    1858
    };

static const MIDL_STUBLESS_PROXY_INFO ISequentialStream_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &ISequentialStream_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK ISequentialStream_StubThunkTable[] = 
    {
    ISequentialStream_RemoteRead_Thunk,
    ISequentialStream_RemoteWrite_Thunk
    };

static const MIDL_SERVER_INFO ISequentialStream_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &ISequentialStream_FormatStringOffsetTable[-3],
    &ISequentialStream_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _ISequentialStreamProxyVtbl = 
{
    &ISequentialStream_ProxyInfo,
    &IID_ISequentialStream,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    ISequentialStream_Read_Proxy ,
    ISequentialStream_Write_Proxy
};

const CInterfaceStubVtbl _ISequentialStreamStubVtbl =
{
    &IID_ISequentialStream,
    &ISequentialStream_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IStream, ver. 0.0,
   GUID={0x0000000c,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IStream_FormatStringOffsetTable[] =
    {
    1818,
    1858,
    1898,
    1938,
    1966,
    2012,
    2040,
    2062,
    2102,
    2142,
    2176
    };

static const MIDL_STUBLESS_PROXY_INFO IStream_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IStream_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IStream_StubThunkTable[] = 
    {
    ISequentialStream_RemoteRead_Thunk,
    ISequentialStream_RemoteWrite_Thunk,
    IStream_RemoteSeek_Thunk,
    0,
    IStream_RemoteCopyTo_Thunk,
    0,
    0,
    0,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IStream_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IStream_FormatStringOffsetTable[-3],
    &IStream_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(14) _IStreamProxyVtbl = 
{
    &IStream_ProxyInfo,
    &IID_IStream,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    ISequentialStream_Read_Proxy ,
    ISequentialStream_Write_Proxy ,
    IStream_Seek_Proxy ,
    (void *) (INT_PTR) -1 /* IStream::SetSize */ ,
    IStream_CopyTo_Proxy ,
    (void *) (INT_PTR) -1 /* IStream::Commit */ ,
    (void *) (INT_PTR) -1 /* IStream::Revert */ ,
    (void *) (INT_PTR) -1 /* IStream::LockRegion */ ,
    (void *) (INT_PTR) -1 /* IStream::UnlockRegion */ ,
    (void *) (INT_PTR) -1 /* IStream::Stat */ ,
    (void *) (INT_PTR) -1 /* IStream::Clone */
};

const CInterfaceStubVtbl _IStreamStubVtbl =
{
    &IID_IStream,
    &IStream_ServerInfo,
    14,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumSTATSTG, ver. 0.0,
   GUID={0x0000000d,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumSTATSTG_FormatStringOffsetTable[] =
    {
    2204,
    2244,
    2272,
    2294
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumSTATSTG_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumSTATSTG_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumSTATSTG_StubThunkTable[] = 
    {
    IEnumSTATSTG_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumSTATSTG_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumSTATSTG_FormatStringOffsetTable[-3],
    &IEnumSTATSTG_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumSTATSTGProxyVtbl = 
{
    &IEnumSTATSTG_ProxyInfo,
    &IID_IEnumSTATSTG,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumSTATSTG_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumSTATSTG::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumSTATSTG::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumSTATSTG::Clone */
};

const CInterfaceStubVtbl _IEnumSTATSTGStubVtbl =
{
    &IID_IEnumSTATSTG,
    &IEnumSTATSTG_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IStorage, ver. 0.0,
   GUID={0x0000000b,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IStorage_FormatStringOffsetTable[] =
    {
    2322,
    2374,
    2432,
    2484,
    2542,
    2588,
    2634,
    2662,
    2684,
    2736,
    2764,
    2798,
    2844,
    2872,
    2906
    };

static const MIDL_STUBLESS_PROXY_INFO IStorage_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IStorage_StubThunkTable[] = 
    {
    0,
    IStorage_RemoteOpenStream_Thunk,
    0,
    0,
    0,
    0,
    0,
    0,
    IStorage_RemoteEnumElements_Thunk,
    0,
    0,
    0,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IStorage_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IStorage_FormatStringOffsetTable[-3],
    &IStorage_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(18) _IStorageProxyVtbl = 
{
    &IStorage_ProxyInfo,
    &IID_IStorage,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IStorage::CreateStream */ ,
    IStorage_OpenStream_Proxy ,
    (void *) (INT_PTR) -1 /* IStorage::CreateStorage */ ,
    (void *) (INT_PTR) -1 /* IStorage::OpenStorage */ ,
    (void *) (INT_PTR) -1 /* IStorage::CopyTo */ ,
    (void *) (INT_PTR) -1 /* IStorage::MoveElementTo */ ,
    (void *) (INT_PTR) -1 /* IStorage::Commit */ ,
    (void *) (INT_PTR) -1 /* IStorage::Revert */ ,
    IStorage_EnumElements_Proxy ,
    (void *) (INT_PTR) -1 /* IStorage::DestroyElement */ ,
    (void *) (INT_PTR) -1 /* IStorage::RenameElement */ ,
    (void *) (INT_PTR) -1 /* IStorage::SetElementTimes */ ,
    (void *) (INT_PTR) -1 /* IStorage::SetClass */ ,
    (void *) (INT_PTR) -1 /* IStorage::SetStateBits */ ,
    (void *) (INT_PTR) -1 /* IStorage::Stat */
};

const CInterfaceStubVtbl _IStorageStubVtbl =
{
    &IID_IStorage,
    &IStorage_ServerInfo,
    18,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IPersistFile, ver. 0.0,
   GUID={0x0000010b,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IPersistFile_FormatStringOffsetTable[] =
    {
    956,
    2940,
    2962,
    2996,
    3030,
    3058
    };

static const MIDL_STUBLESS_PROXY_INFO IPersistFile_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPersistFile_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPersistFile_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPersistFile_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(9) _IPersistFileProxyVtbl = 
{
    &IPersistFile_ProxyInfo,
    &IID_IPersistFile,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPersist::GetClassID */ ,
    (void *) (INT_PTR) -1 /* IPersistFile::IsDirty */ ,
    (void *) (INT_PTR) -1 /* IPersistFile::Load */ ,
    (void *) (INT_PTR) -1 /* IPersistFile::Save */ ,
    (void *) (INT_PTR) -1 /* IPersistFile::SaveCompleted */ ,
    (void *) (INT_PTR) -1 /* IPersistFile::GetCurFile */
};

const CInterfaceStubVtbl _IPersistFileStubVtbl =
{
    &IID_IPersistFile,
    &IPersistFile_ServerInfo,
    9,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IPersistStorage, ver. 0.0,
   GUID={0x0000010a,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IPersistStorage_FormatStringOffsetTable[] =
    {
    956,
    3086,
    3108,
    3136,
    3164,
    3198,
    3226
    };

static const MIDL_STUBLESS_PROXY_INFO IPersistStorage_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPersistStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPersistStorage_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPersistStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(10) _IPersistStorageProxyVtbl = 
{
    &IPersistStorage_ProxyInfo,
    &IID_IPersistStorage,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPersist::GetClassID */ ,
    (void *) (INT_PTR) -1 /* IPersistStorage::IsDirty */ ,
    (void *) (INT_PTR) -1 /* IPersistStorage::InitNew */ ,
    (void *) (INT_PTR) -1 /* IPersistStorage::Load */ ,
    (void *) (INT_PTR) -1 /* IPersistStorage::Save */ ,
    (void *) (INT_PTR) -1 /* IPersistStorage::SaveCompleted */ ,
    (void *) (INT_PTR) -1 /* IPersistStorage::HandsOffStorage */
};

const CInterfaceStubVtbl _IPersistStorageStubVtbl =
{
    &IID_IPersistStorage,
    &IPersistStorage_ServerInfo,
    10,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: ILockBytes, ver. 0.0,
   GUID={0x0000000a,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short ILockBytes_FormatStringOffsetTable[] =
    {
    3248,
    3294,
    3340,
    3362,
    3390,
    3430,
    3470
    };

static const MIDL_STUBLESS_PROXY_INFO ILockBytes_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &ILockBytes_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK ILockBytes_StubThunkTable[] = 
    {
    ILockBytes_RemoteReadAt_Thunk,
    ILockBytes_RemoteWriteAt_Thunk,
    0,
    0,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO ILockBytes_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &ILockBytes_FormatStringOffsetTable[-3],
    &ILockBytes_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(10) _ILockBytesProxyVtbl = 
{
    &ILockBytes_ProxyInfo,
    &IID_ILockBytes,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    ILockBytes_ReadAt_Proxy ,
    ILockBytes_WriteAt_Proxy ,
    (void *) (INT_PTR) -1 /* ILockBytes::Flush */ ,
    (void *) (INT_PTR) -1 /* ILockBytes::SetSize */ ,
    (void *) (INT_PTR) -1 /* ILockBytes::LockRegion */ ,
    (void *) (INT_PTR) -1 /* ILockBytes::UnlockRegion */ ,
    (void *) (INT_PTR) -1 /* ILockBytes::Stat */
};

const CInterfaceStubVtbl _ILockBytesStubVtbl =
{
    &IID_ILockBytes,
    &ILockBytes_ServerInfo,
    10,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumFORMATETC, ver. 0.0,
   GUID={0x00000103,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumFORMATETC_FormatStringOffsetTable[] =
    {
    3504,
    3544,
    3572,
    3594
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumFORMATETC_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumFORMATETC_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumFORMATETC_StubThunkTable[] = 
    {
    IEnumFORMATETC_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumFORMATETC_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumFORMATETC_FormatStringOffsetTable[-3],
    &IEnumFORMATETC_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumFORMATETCProxyVtbl = 
{
    &IEnumFORMATETC_ProxyInfo,
    &IID_IEnumFORMATETC,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumFORMATETC_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumFORMATETC::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumFORMATETC::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumFORMATETC::Clone */
};

const CInterfaceStubVtbl _IEnumFORMATETCStubVtbl =
{
    &IID_IEnumFORMATETC,
    &IEnumFORMATETC_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumSTATDATA, ver. 0.0,
   GUID={0x00000105,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumSTATDATA_FormatStringOffsetTable[] =
    {
    3622,
    3662,
    3690,
    3712
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumSTATDATA_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumSTATDATA_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumSTATDATA_StubThunkTable[] = 
    {
    IEnumSTATDATA_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumSTATDATA_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumSTATDATA_FormatStringOffsetTable[-3],
    &IEnumSTATDATA_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumSTATDATAProxyVtbl = 
{
    &IEnumSTATDATA_ProxyInfo,
    &IID_IEnumSTATDATA,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumSTATDATA_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumSTATDATA::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumSTATDATA::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumSTATDATA::Clone */
};

const CInterfaceStubVtbl _IEnumSTATDATAStubVtbl =
{
    &IID_IEnumSTATDATA,
    &IEnumSTATDATA_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IRootStorage, ver. 0.0,
   GUID={0x00000012,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IRootStorage_FormatStringOffsetTable[] =
    {
    3740
    };

static const MIDL_STUBLESS_PROXY_INFO IRootStorage_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IRootStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IRootStorage_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IRootStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IRootStorageProxyVtbl = 
{
    &IRootStorage_ProxyInfo,
    &IID_IRootStorage,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IRootStorage::SwitchToFile */
};

const CInterfaceStubVtbl _IRootStorageStubVtbl =
{
    &IID_IRootStorage,
    &IRootStorage_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IAdviseSink, ver. 0.0,
   GUID={0x0000010f,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IAdviseSink_FormatStringOffsetTable[] =
    {
    3768,
    3802,
    3836,
    3864,
    3886
    };

static const MIDL_STUBLESS_PROXY_INFO IAdviseSink_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IAdviseSink_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IAdviseSink_StubThunkTable[] = 
    {
    IAdviseSink_RemoteOnDataChange_Thunk,
    IAdviseSink_RemoteOnViewChange_Thunk,
    IAdviseSink_RemoteOnRename_Thunk,
    IAdviseSink_RemoteOnSave_Thunk,
    IAdviseSink_RemoteOnClose_Thunk
    };

static const MIDL_SERVER_INFO IAdviseSink_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IAdviseSink_FormatStringOffsetTable[-3],
    &IAdviseSink_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(8) _IAdviseSinkProxyVtbl = 
{
    &IAdviseSink_ProxyInfo,
    &IID_IAdviseSink,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IAdviseSink_OnDataChange_Proxy ,
    IAdviseSink_OnViewChange_Proxy ,
    IAdviseSink_OnRename_Proxy ,
    IAdviseSink_OnSave_Proxy ,
    IAdviseSink_OnClose_Proxy
};

const CInterfaceStubVtbl _IAdviseSinkStubVtbl =
{
    &IID_IAdviseSink,
    &IAdviseSink_ServerInfo,
    8,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: AsyncIAdviseSink, ver. 0.0,
   GUID={0x00000150,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short AsyncIAdviseSink_FormatStringOffsetTable[] =
    {
    3908,
    3942,
    3964,
    3998,
    4020,
    4048,
    4070,
    4092,
    4114,
    4136
    };

static const MIDL_STUBLESS_PROXY_INFO AsyncIAdviseSink_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &AsyncIAdviseSink_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK AsyncIAdviseSink_StubThunkTable[] = 
    {
    AsyncIAdviseSink_Begin_RemoteOnDataChange_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnDataChange_Thunk,
    AsyncIAdviseSink_Begin_RemoteOnViewChange_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnViewChange_Thunk,
    AsyncIAdviseSink_Begin_RemoteOnRename_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnRename_Thunk,
    AsyncIAdviseSink_Begin_RemoteOnSave_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnSave_Thunk,
    AsyncIAdviseSink_Begin_RemoteOnClose_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnClose_Thunk
    };

static const MIDL_SERVER_INFO AsyncIAdviseSink_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &AsyncIAdviseSink_FormatStringOffsetTable[-3],
    &AsyncIAdviseSink_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(13) _AsyncIAdviseSinkProxyVtbl = 
{
    &AsyncIAdviseSink_ProxyInfo,
    &IID_AsyncIAdviseSink,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    AsyncIAdviseSink_Begin_OnDataChange_Proxy ,
    AsyncIAdviseSink_Finish_OnDataChange_Proxy ,
    AsyncIAdviseSink_Begin_OnViewChange_Proxy ,
    AsyncIAdviseSink_Finish_OnViewChange_Proxy ,
    AsyncIAdviseSink_Begin_OnRename_Proxy ,
    AsyncIAdviseSink_Finish_OnRename_Proxy ,
    AsyncIAdviseSink_Begin_OnSave_Proxy ,
    AsyncIAdviseSink_Finish_OnSave_Proxy ,
    AsyncIAdviseSink_Begin_OnClose_Proxy ,
    AsyncIAdviseSink_Finish_OnClose_Proxy
};

CInterfaceStubVtbl _AsyncIAdviseSinkStubVtbl =
{
    &IID_AsyncIAdviseSink,
    &AsyncIAdviseSink_ServerInfo,
    13,
    0, /* pure interpreted */
    CStdAsyncStubBuffer_METHODS
};


/* Object interface: IAdviseSink2, ver. 0.0,
   GUID={0x00000125,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IAdviseSink2_FormatStringOffsetTable[] =
    {
    3768,
    3802,
    3836,
    3864,
    3886,
    4158
    };

static const MIDL_STUBLESS_PROXY_INFO IAdviseSink2_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IAdviseSink2_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IAdviseSink2_StubThunkTable[] = 
    {
    IAdviseSink_RemoteOnDataChange_Thunk,
    IAdviseSink_RemoteOnViewChange_Thunk,
    IAdviseSink_RemoteOnRename_Thunk,
    IAdviseSink_RemoteOnSave_Thunk,
    IAdviseSink_RemoteOnClose_Thunk,
    IAdviseSink2_RemoteOnLinkSrcChange_Thunk
    };

static const MIDL_SERVER_INFO IAdviseSink2_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IAdviseSink2_FormatStringOffsetTable[-3],
    &IAdviseSink2_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(9) _IAdviseSink2ProxyVtbl = 
{
    &IAdviseSink2_ProxyInfo,
    &IID_IAdviseSink2,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IAdviseSink_OnDataChange_Proxy ,
    IAdviseSink_OnViewChange_Proxy ,
    IAdviseSink_OnRename_Proxy ,
    IAdviseSink_OnSave_Proxy ,
    IAdviseSink_OnClose_Proxy ,
    IAdviseSink2_OnLinkSrcChange_Proxy
};

const CInterfaceStubVtbl _IAdviseSink2StubVtbl =
{
    &IID_IAdviseSink2,
    &IAdviseSink2_ServerInfo,
    9,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: AsyncIAdviseSink2, ver. 0.0,
   GUID={0x00000151,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short AsyncIAdviseSink2_FormatStringOffsetTable[] =
    {
    3908,
    3942,
    3964,
    3998,
    4020,
    4048,
    4070,
    4092,
    4114,
    4136,
    4186,
    4214
    };

static const MIDL_STUBLESS_PROXY_INFO AsyncIAdviseSink2_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &AsyncIAdviseSink2_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK AsyncIAdviseSink2_StubThunkTable[] = 
    {
    AsyncIAdviseSink_Begin_RemoteOnDataChange_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnDataChange_Thunk,
    AsyncIAdviseSink_Begin_RemoteOnViewChange_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnViewChange_Thunk,
    AsyncIAdviseSink_Begin_RemoteOnRename_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnRename_Thunk,
    AsyncIAdviseSink_Begin_RemoteOnSave_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnSave_Thunk,
    AsyncIAdviseSink_Begin_RemoteOnClose_Thunk,
    AsyncIAdviseSink_Finish_RemoteOnClose_Thunk,
    AsyncIAdviseSink2_Begin_RemoteOnLinkSrcChange_Thunk,
    AsyncIAdviseSink2_Finish_RemoteOnLinkSrcChange_Thunk
    };

static const MIDL_SERVER_INFO AsyncIAdviseSink2_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &AsyncIAdviseSink2_FormatStringOffsetTable[-3],
    &AsyncIAdviseSink2_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(15) _AsyncIAdviseSink2ProxyVtbl = 
{
    &AsyncIAdviseSink2_ProxyInfo,
    &IID_AsyncIAdviseSink2,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    AsyncIAdviseSink_Begin_OnDataChange_Proxy ,
    AsyncIAdviseSink_Finish_OnDataChange_Proxy ,
    AsyncIAdviseSink_Begin_OnViewChange_Proxy ,
    AsyncIAdviseSink_Finish_OnViewChange_Proxy ,
    AsyncIAdviseSink_Begin_OnRename_Proxy ,
    AsyncIAdviseSink_Finish_OnRename_Proxy ,
    AsyncIAdviseSink_Begin_OnSave_Proxy ,
    AsyncIAdviseSink_Finish_OnSave_Proxy ,
    AsyncIAdviseSink_Begin_OnClose_Proxy ,
    AsyncIAdviseSink_Finish_OnClose_Proxy ,
    AsyncIAdviseSink2_Begin_OnLinkSrcChange_Proxy ,
    AsyncIAdviseSink2_Finish_OnLinkSrcChange_Proxy
};

CInterfaceStubVtbl _AsyncIAdviseSink2StubVtbl =
{
    &IID_AsyncIAdviseSink2,
    &AsyncIAdviseSink2_ServerInfo,
    15,
    0, /* pure interpreted */
    CStdAsyncStubBuffer_METHODS
};


/* Object interface: IDataObject, ver. 0.0,
   GUID={0x0000010e,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IDataObject_FormatStringOffsetTable[] =
    {
    4236,
    4270,
    4304,
    4332,
    4366,
    4406,
    4440,
    4486,
    4514
    };

static const MIDL_STUBLESS_PROXY_INFO IDataObject_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IDataObject_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IDataObject_StubThunkTable[] = 
    {
    IDataObject_RemoteGetData_Thunk,
    IDataObject_RemoteGetDataHere_Thunk,
    0,
    0,
    IDataObject_RemoteSetData_Thunk,
    0,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IDataObject_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IDataObject_FormatStringOffsetTable[-3],
    &IDataObject_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(12) _IDataObjectProxyVtbl = 
{
    &IDataObject_ProxyInfo,
    &IID_IDataObject,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IDataObject_GetData_Proxy ,
    IDataObject_GetDataHere_Proxy ,
    (void *) (INT_PTR) -1 /* IDataObject::QueryGetData */ ,
    (void *) (INT_PTR) -1 /* IDataObject::GetCanonicalFormatEtc */ ,
    IDataObject_SetData_Proxy ,
    (void *) (INT_PTR) -1 /* IDataObject::EnumFormatEtc */ ,
    (void *) (INT_PTR) -1 /* IDataObject::DAdvise */ ,
    (void *) (INT_PTR) -1 /* IDataObject::DUnadvise */ ,
    (void *) (INT_PTR) -1 /* IDataObject::EnumDAdvise */
};

const CInterfaceStubVtbl _IDataObjectStubVtbl =
{
    &IID_IDataObject,
    &IDataObject_ServerInfo,
    12,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IDataAdviseHolder, ver. 0.0,
   GUID={0x00000110,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IMessageFilter, ver. 0.0,
   GUID={0x00000016,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IRpcChannelBuffer, ver. 0.0,
   GUID={0xD5F56B60,0x593B,0x101A,{0xB5,0x69,0x08,0x00,0x2B,0x2D,0xBF,0x7A}} */


/* Object interface: IRpcChannelBuffer2, ver. 0.0,
   GUID={0x594f31d0,0x7f19,0x11d0,{0xb1,0x94,0x00,0xa0,0xc9,0x0d,0xc8,0xbf}} */


/* Object interface: IAsyncRpcChannelBuffer, ver. 0.0,
   GUID={0xa5029fb6,0x3c34,0x11d1,{0x9c,0x99,0x00,0xc0,0x4f,0xb9,0x98,0xaa}} */


/* Object interface: IRpcChannelBuffer3, ver. 0.0,
   GUID={0x25B15600,0x0115,0x11d0,{0xBF,0x0D,0x00,0xAA,0x00,0xB8,0xDF,0xD2}} */


/* Object interface: IRpcSyntaxNegotiate, ver. 0.0,
   GUID={0x58a08519,0x24c8,0x4935,{0xb4,0x82,0x3f,0xd8,0x23,0x33,0x3a,0x4f}} */


/* Object interface: IRpcProxyBuffer, ver. 0.0,
   GUID={0xD5F56A34,0x593B,0x101A,{0xB5,0x69,0x08,0x00,0x2B,0x2D,0xBF,0x7A}} */


/* Object interface: IRpcStubBuffer, ver. 0.0,
   GUID={0xD5F56AFC,0x593B,0x101A,{0xB5,0x69,0x08,0x00,0x2B,0x2D,0xBF,0x7A}} */


/* Object interface: IPSFactoryBuffer, ver. 0.0,
   GUID={0xD5F569D0,0x593B,0x101A,{0xB5,0x69,0x08,0x00,0x2B,0x2D,0xBF,0x7A}} */


/* Standard interface: __MIDL_itf_mega_0048, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IChannelHook, ver. 0.0,
   GUID={0x1008c4a0,0x7613,0x11cf,{0x9a,0xf1,0x00,0x20,0xaf,0x6e,0x72,0xf4}} */


/* Standard interface: __MIDL_itf_mega_0049, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IConnectionPoint, ver. 0.0,
   GUID={0xB196B286,0xBAB4,0x101A,{0xB6,0x9C,0x00,0xAA,0x00,0x34,0x1D,0x07}} */

#pragma code_seg(".orpc")
static const unsigned short IConnectionPoint_FormatStringOffsetTable[] =
    {
    4542,
    4570,
    4598,
    4632,
    4660
    };

static const MIDL_STUBLESS_PROXY_INFO IConnectionPoint_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IConnectionPoint_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IConnectionPoint_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IConnectionPoint_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(8) _IConnectionPointProxyVtbl = 
{
    &IConnectionPoint_ProxyInfo,
    &IID_IConnectionPoint,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IConnectionPoint::GetConnectionInterface */ ,
    (void *) (INT_PTR) -1 /* IConnectionPoint::GetConnectionPointContainer */ ,
    (void *) (INT_PTR) -1 /* IConnectionPoint::Advise */ ,
    (void *) (INT_PTR) -1 /* IConnectionPoint::Unadvise */ ,
    (void *) (INT_PTR) -1 /* IConnectionPoint::EnumConnections */
};

const CInterfaceStubVtbl _IConnectionPointStubVtbl =
{
    &IID_IConnectionPoint,
    &IConnectionPoint_ServerInfo,
    8,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IConnectionPointContainer, ver. 0.0,
   GUID={0xB196B284,0xBAB4,0x101A,{0xB6,0x9C,0x00,0xAA,0x00,0x34,0x1D,0x07}} */

#pragma code_seg(".orpc")
static const unsigned short IConnectionPointContainer_FormatStringOffsetTable[] =
    {
    4688,
    4716
    };

static const MIDL_STUBLESS_PROXY_INFO IConnectionPointContainer_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IConnectionPointContainer_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IConnectionPointContainer_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IConnectionPointContainer_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IConnectionPointContainerProxyVtbl = 
{
    &IConnectionPointContainer_ProxyInfo,
    &IID_IConnectionPointContainer,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IConnectionPointContainer::EnumConnectionPoints */ ,
    (void *) (INT_PTR) -1 /* IConnectionPointContainer::FindConnectionPoint */
};

const CInterfaceStubVtbl _IConnectionPointContainerStubVtbl =
{
    &IID_IConnectionPointContainer,
    &IConnectionPointContainer_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumConnections, ver. 0.0,
   GUID={0xB196B287,0xBAB4,0x101A,{0xB6,0x9C,0x00,0xAA,0x00,0x34,0x1D,0x07}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumConnections_FormatStringOffsetTable[] =
    {
    4750,
    4790,
    4818,
    4840
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumConnections_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumConnections_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumConnections_StubThunkTable[] = 
    {
    IEnumConnections_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumConnections_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumConnections_FormatStringOffsetTable[-3],
    &IEnumConnections_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumConnectionsProxyVtbl = 
{
    &IEnumConnections_ProxyInfo,
    &IID_IEnumConnections,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumConnections_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumConnections::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumConnections::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumConnections::Clone */
};

const CInterfaceStubVtbl _IEnumConnectionsStubVtbl =
{
    &IID_IEnumConnections,
    &IEnumConnections_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumConnectionPoints, ver. 0.0,
   GUID={0xB196B285,0xBAB4,0x101A,{0xB6,0x9C,0x00,0xAA,0x00,0x34,0x1D,0x07}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumConnectionPoints_FormatStringOffsetTable[] =
    {
    4868,
    4908,
    4936,
    4958
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumConnectionPoints_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumConnectionPoints_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumConnectionPoints_StubThunkTable[] = 
    {
    IEnumConnectionPoints_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumConnectionPoints_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumConnectionPoints_FormatStringOffsetTable[-3],
    &IEnumConnectionPoints_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumConnectionPointsProxyVtbl = 
{
    &IEnumConnectionPoints_ProxyInfo,
    &IID_IEnumConnectionPoints,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumConnectionPoints_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumConnectionPoints::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumConnectionPoints::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumConnectionPoints::Clone */
};

const CInterfaceStubVtbl _IEnumConnectionPointsStubVtbl =
{
    &IID_IEnumConnectionPoints,
    &IEnumConnectionPoints_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0053, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IClientSecurity, ver. 0.0,
   GUID={0x0000013D,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IServerSecurity, ver. 0.0,
   GUID={0x0000013E,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IClassActivator, ver. 0.0,
   GUID={0x00000140,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IClassActivator_FormatStringOffsetTable[] =
    {
    4986
    };

static const MIDL_STUBLESS_PROXY_INFO IClassActivator_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IClassActivator_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IClassActivator_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IClassActivator_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IClassActivatorProxyVtbl = 
{
    &IClassActivator_ProxyInfo,
    &IID_IClassActivator,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IClassActivator::GetClassObject */
};

const CInterfaceStubVtbl _IClassActivatorStubVtbl =
{
    &IID_IClassActivator,
    &IClassActivator_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IRpcOptions, ver. 0.0,
   GUID={0x00000144,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Standard interface: __MIDL_itf_mega_0057, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IFillLockBytes, ver. 0.0,
   GUID={0x99caf010,0x415e,0x11cf,{0x88,0x14,0x00,0xaa,0x00,0xb5,0x69,0xf5}} */

#pragma code_seg(".orpc")
static const unsigned short IFillLockBytes_FormatStringOffsetTable[] =
    {
    5038,
    5078,
    5124,
    5152
    };

static const MIDL_STUBLESS_PROXY_INFO IFillLockBytes_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IFillLockBytes_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IFillLockBytes_StubThunkTable[] = 
    {
    IFillLockBytes_RemoteFillAppend_Thunk,
    IFillLockBytes_RemoteFillAt_Thunk,
    0,
    0
    };

static const MIDL_SERVER_INFO IFillLockBytes_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IFillLockBytes_FormatStringOffsetTable[-3],
    &IFillLockBytes_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IFillLockBytesProxyVtbl = 
{
    &IFillLockBytes_ProxyInfo,
    &IID_IFillLockBytes,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IFillLockBytes_FillAppend_Proxy ,
    IFillLockBytes_FillAt_Proxy ,
    (void *) (INT_PTR) -1 /* IFillLockBytes::SetFillSize */ ,
    (void *) (INT_PTR) -1 /* IFillLockBytes::Terminate */
};

const CInterfaceStubVtbl _IFillLockBytesStubVtbl =
{
    &IID_IFillLockBytes,
    &IFillLockBytes_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IProgressNotify, ver. 0.0,
   GUID={0xa9d758a0,0x4617,0x11cf,{0x95,0xfc,0x00,0xaa,0x00,0x68,0x0d,0xb4}} */

#pragma code_seg(".orpc")
static const unsigned short IProgressNotify_FormatStringOffsetTable[] =
    {
    5180
    };

static const MIDL_STUBLESS_PROXY_INFO IProgressNotify_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IProgressNotify_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IProgressNotify_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IProgressNotify_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IProgressNotifyProxyVtbl = 
{
    &IProgressNotify_ProxyInfo,
    &IID_IProgressNotify,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IProgressNotify::OnProgress */
};

const CInterfaceStubVtbl _IProgressNotifyStubVtbl =
{
    &IID_IProgressNotify,
    &IProgressNotify_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: ILayoutStorage, ver. 0.0,
   GUID={0x0e6d4d90,0x6738,0x11cf,{0x96,0x08,0x00,0xaa,0x00,0x68,0x0d,0xb4}} */


/* Object interface: IBlockingLock, ver. 0.0,
   GUID={0x30f3d47a,0x6447,0x11d1,{0x8e,0x3c,0x00,0xc0,0x4f,0xb9,0x38,0x6d}} */

#pragma code_seg(".orpc")
static const unsigned short IBlockingLock_FormatStringOffsetTable[] =
    {
    5226,
    5254
    };

static const MIDL_STUBLESS_PROXY_INFO IBlockingLock_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IBlockingLock_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IBlockingLock_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IBlockingLock_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IBlockingLockProxyVtbl = 
{
    &IBlockingLock_ProxyInfo,
    &IID_IBlockingLock,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IBlockingLock::Lock */ ,
    (void *) (INT_PTR) -1 /* IBlockingLock::Unlock */
};

const CInterfaceStubVtbl _IBlockingLockStubVtbl =
{
    &IID_IBlockingLock,
    &IBlockingLock_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: ITimeAndNoticeControl, ver. 0.0,
   GUID={0xbc0bf6ae,0x8878,0x11d1,{0x83,0xe9,0x00,0xc0,0x4f,0xc2,0xc6,0xd4}} */

#pragma code_seg(".orpc")
static const unsigned short ITimeAndNoticeControl_FormatStringOffsetTable[] =
    {
    5276
    };

static const MIDL_STUBLESS_PROXY_INFO ITimeAndNoticeControl_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &ITimeAndNoticeControl_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO ITimeAndNoticeControl_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &ITimeAndNoticeControl_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _ITimeAndNoticeControlProxyVtbl = 
{
    &ITimeAndNoticeControl_ProxyInfo,
    &IID_ITimeAndNoticeControl,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* ITimeAndNoticeControl::SuppressChanges */
};

const CInterfaceStubVtbl _ITimeAndNoticeControlStubVtbl =
{
    &IID_ITimeAndNoticeControl,
    &ITimeAndNoticeControl_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOplockStorage, ver. 0.0,
   GUID={0x8d19c834,0x8879,0x11d1,{0x83,0xe9,0x00,0xc0,0x4f,0xc2,0xc6,0xd4}} */

#pragma code_seg(".orpc")
static const unsigned short IOplockStorage_FormatStringOffsetTable[] =
    {
    5310,
    5368
    };

static const MIDL_STUBLESS_PROXY_INFO IOplockStorage_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOplockStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOplockStorage_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOplockStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IOplockStorageProxyVtbl = 
{
    &IOplockStorage_ProxyInfo,
    &IID_IOplockStorage,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOplockStorage::CreateStorageEx */ ,
    (void *) (INT_PTR) -1 /* IOplockStorage::OpenStorageEx */
};

const CInterfaceStubVtbl _IOplockStorageStubVtbl =
{
    &IID_IOplockStorage,
    &IOplockStorage_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: ISurrogate, ver. 1.0,
   GUID={0x00000022,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short ISurrogate_FormatStringOffsetTable[] =
    {
    5426,
    5454
    };

static const MIDL_STUBLESS_PROXY_INFO ISurrogate_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &ISurrogate_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO ISurrogate_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &ISurrogate_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _ISurrogateProxyVtbl = 
{
    &ISurrogate_ProxyInfo,
    &IID_ISurrogate,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* ISurrogate::LoadDllServer */ ,
    (void *) (INT_PTR) -1 /* ISurrogate::FreeSurrogate */
};

const CInterfaceStubVtbl _ISurrogateStubVtbl =
{
    &IID_ISurrogate,
    &ISurrogate_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IGlobalInterfaceTable, ver. 0.0,
   GUID={0x00000146,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IDirectWriterLock, ver. 0.0,
   GUID={0x0e6d4d92,0x6738,0x11cf,{0x96,0x08,0x00,0xaa,0x00,0x68,0x0d,0xb4}} */

#pragma code_seg(".orpc")
static const unsigned short IDirectWriterLock_FormatStringOffsetTable[] =
    {
    5476,
    5504,
    5526
    };

static const MIDL_STUBLESS_PROXY_INFO IDirectWriterLock_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IDirectWriterLock_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IDirectWriterLock_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IDirectWriterLock_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(6) _IDirectWriterLockProxyVtbl = 
{
    &IDirectWriterLock_ProxyInfo,
    &IID_IDirectWriterLock,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IDirectWriterLock::WaitForWriteAccess */ ,
    (void *) (INT_PTR) -1 /* IDirectWriterLock::ReleaseWriteAccess */ ,
    (void *) (INT_PTR) -1 /* IDirectWriterLock::HaveWriteAccess */
};

const CInterfaceStubVtbl _IDirectWriterLockStubVtbl =
{
    &IID_IDirectWriterLock,
    &IDirectWriterLock_ServerInfo,
    6,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: ISynchronize, ver. 0.0,
   GUID={0x00000030,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short ISynchronize_FormatStringOffsetTable[] =
    {
    5548,
    5582,
    5604
    };

static const MIDL_STUBLESS_PROXY_INFO ISynchronize_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &ISynchronize_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO ISynchronize_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &ISynchronize_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(6) _ISynchronizeProxyVtbl = 
{
    &ISynchronize_ProxyInfo,
    &IID_ISynchronize,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* ISynchronize::Wait */ ,
    (void *) (INT_PTR) -1 /* ISynchronize::Signal */ ,
    (void *) (INT_PTR) -1 /* ISynchronize::Reset */
};

const CInterfaceStubVtbl _ISynchronizeStubVtbl =
{
    &IID_ISynchronize,
    &ISynchronize_ServerInfo,
    6,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: ISynchronizeHandle, ver. 0.0,
   GUID={0x00000031,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: ISynchronizeEvent, ver. 0.0,
   GUID={0x00000032,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: ISynchronizeContainer, ver. 0.0,
   GUID={0x00000033,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: ISynchronizeMutex, ver. 0.0,
   GUID={0x00000025,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: ICancelMethodCalls, ver. 0.0,
   GUID={0x00000029,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IAsyncManager, ver. 0.0,
   GUID={0x0000002A,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: ICallFactory, ver. 0.0,
   GUID={0x1c733a30,0x2a1c,0x11ce,{0xad,0xe5,0x00,0xaa,0x00,0x44,0x77,0x3d}} */


/* Object interface: IRpcHelper, ver. 0.0,
   GUID={0x00000149,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IReleaseMarshalBuffers, ver. 0.0,
   GUID={0xeb0cb9e8,0x7996,0x11d2,{0x87,0x2e,0x00,0x00,0xf8,0x08,0x08,0x59}} */


/* Object interface: IWaitMultiple, ver. 0.0,
   GUID={0x0000002B,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IUrlMon, ver. 0.0,
   GUID={0x00000026,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IUrlMon_FormatStringOffsetTable[] =
    {
    5626
    };

static const MIDL_STUBLESS_PROXY_INFO IUrlMon_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IUrlMon_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IUrlMon_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IUrlMon_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IUrlMonProxyVtbl = 
{
    &IUrlMon_ProxyInfo,
    &IID_IUrlMon,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IUrlMon::AsyncGetClassBits */
};

const CInterfaceStubVtbl _IUrlMonStubVtbl =
{
    &IID_IUrlMon,
    &IUrlMon_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IForegroundTransfer, ver. 0.0,
   GUID={0x00000145,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IAddrTrackingControl, ver. 0.0,
   GUID={0x00000147,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IAddrExclusionControl, ver. 0.0,
   GUID={0x00000148,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IPipeByte, ver. 0.0,
   GUID={0xDB2F3ACA,0x2F86,0x11d1,{0x8E,0x04,0x00,0xC0,0x4F,0xB9,0x98,0x9A}} */

#pragma code_seg(".orpc")
static const unsigned short IPipeByte_FormatStringOffsetTable[] =
    {
    5708,
    5748
    };

static const MIDL_STUBLESS_PROXY_INFO IPipeByte_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPipeByte_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPipeByte_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPipeByte_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IPipeByteProxyVtbl = 
{
    &IPipeByte_ProxyInfo,
    &IID_IPipeByte,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPipeByte::Pull */ ,
    (void *) (INT_PTR) -1 /* IPipeByte::Push */
};

const CInterfaceStubVtbl _IPipeByteStubVtbl =
{
    &IID_IPipeByte,
    &IPipeByte_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: AsyncIPipeByte, ver. 0.0,
   GUID={0xDB2F3ACB,0x2F86,0x11d1,{0x8E,0x04,0x00,0xC0,0x4F,0xB9,0x98,0x9A}} */

#pragma code_seg(".orpc")
static const unsigned short AsyncIPipeByte_FormatStringOffsetTable[] =
    {
    5782,
    5810,
    5844,
    5878
    };

static const MIDL_STUBLESS_PROXY_INFO AsyncIPipeByte_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &AsyncIPipeByte_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO AsyncIPipeByte_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &AsyncIPipeByte_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _AsyncIPipeByteProxyVtbl = 
{
    &AsyncIPipeByte_ProxyInfo,
    &IID_AsyncIPipeByte,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* AsyncIPipeByte::Begin_Pull */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeByte::Finish_Pull */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeByte::Begin_Push */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeByte::Finish_Push */
};

CInterfaceStubVtbl _AsyncIPipeByteStubVtbl =
{
    &IID_AsyncIPipeByte,
    &AsyncIPipeByte_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdAsyncStubBuffer_METHODS
};


/* Object interface: IPipeLong, ver. 0.0,
   GUID={0xDB2F3ACC,0x2F86,0x11d1,{0x8E,0x04,0x00,0xC0,0x4F,0xB9,0x98,0x9A}} */

#pragma code_seg(".orpc")
static const unsigned short IPipeLong_FormatStringOffsetTable[] =
    {
    5900,
    5940
    };

static const MIDL_STUBLESS_PROXY_INFO IPipeLong_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPipeLong_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPipeLong_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPipeLong_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IPipeLongProxyVtbl = 
{
    &IPipeLong_ProxyInfo,
    &IID_IPipeLong,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPipeLong::Pull */ ,
    (void *) (INT_PTR) -1 /* IPipeLong::Push */
};

const CInterfaceStubVtbl _IPipeLongStubVtbl =
{
    &IID_IPipeLong,
    &IPipeLong_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: AsyncIPipeLong, ver. 0.0,
   GUID={0xDB2F3ACD,0x2F86,0x11d1,{0x8E,0x04,0x00,0xC0,0x4F,0xB9,0x98,0x9A}} */

#pragma code_seg(".orpc")
static const unsigned short AsyncIPipeLong_FormatStringOffsetTable[] =
    {
    5974,
    6002,
    6036,
    6070
    };

static const MIDL_STUBLESS_PROXY_INFO AsyncIPipeLong_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &AsyncIPipeLong_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO AsyncIPipeLong_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &AsyncIPipeLong_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _AsyncIPipeLongProxyVtbl = 
{
    &AsyncIPipeLong_ProxyInfo,
    &IID_AsyncIPipeLong,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* AsyncIPipeLong::Begin_Pull */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeLong::Finish_Pull */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeLong::Begin_Push */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeLong::Finish_Push */
};

CInterfaceStubVtbl _AsyncIPipeLongStubVtbl =
{
    &IID_AsyncIPipeLong,
    &AsyncIPipeLong_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdAsyncStubBuffer_METHODS
};


/* Object interface: IPipeDouble, ver. 0.0,
   GUID={0xDB2F3ACE,0x2F86,0x11d1,{0x8E,0x04,0x00,0xC0,0x4F,0xB9,0x98,0x9A}} */

#pragma code_seg(".orpc")
static const unsigned short IPipeDouble_FormatStringOffsetTable[] =
    {
    6092,
    6132
    };

static const MIDL_STUBLESS_PROXY_INFO IPipeDouble_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPipeDouble_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPipeDouble_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPipeDouble_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IPipeDoubleProxyVtbl = 
{
    &IPipeDouble_ProxyInfo,
    &IID_IPipeDouble,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPipeDouble::Pull */ ,
    (void *) (INT_PTR) -1 /* IPipeDouble::Push */
};

const CInterfaceStubVtbl _IPipeDoubleStubVtbl =
{
    &IID_IPipeDouble,
    &IPipeDouble_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: AsyncIPipeDouble, ver. 0.0,
   GUID={0xDB2F3ACF,0x2F86,0x11d1,{0x8E,0x04,0x00,0xC0,0x4F,0xB9,0x98,0x9A}} */

#pragma code_seg(".orpc")
static const unsigned short AsyncIPipeDouble_FormatStringOffsetTable[] =
    {
    6166,
    6194,
    6228,
    6262
    };

static const MIDL_STUBLESS_PROXY_INFO AsyncIPipeDouble_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &AsyncIPipeDouble_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO AsyncIPipeDouble_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &AsyncIPipeDouble_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _AsyncIPipeDoubleProxyVtbl = 
{
    &AsyncIPipeDouble_ProxyInfo,
    &IID_AsyncIPipeDouble,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* AsyncIPipeDouble::Begin_Pull */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeDouble::Finish_Pull */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeDouble::Begin_Push */ ,
    (void *) (INT_PTR) -1 /* AsyncIPipeDouble::Finish_Push */
};

CInterfaceStubVtbl _AsyncIPipeDoubleStubVtbl =
{
    &IID_AsyncIPipeDouble,
    &AsyncIPipeDouble_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdAsyncStubBuffer_METHODS
};


/* Object interface: IThumbnailExtractor, ver. 0.0,
   GUID={0x969dc708,0x5c76,0x11d1,{0x8d,0x86,0x00,0x00,0xf8,0x04,0xb0,0x57}} */

#pragma code_seg(".orpc")
static const unsigned short IThumbnailExtractor_FormatStringOffsetTable[] =
    {
    6284,
    6342
    };

static const MIDL_STUBLESS_PROXY_INFO IThumbnailExtractor_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IThumbnailExtractor_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IThumbnailExtractor_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IThumbnailExtractor_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IThumbnailExtractorProxyVtbl = 
{
    &IThumbnailExtractor_ProxyInfo,
    &IID_IThumbnailExtractor,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IThumbnailExtractor::ExtractThumbnail */ ,
    (void *) (INT_PTR) -1 /* IThumbnailExtractor::OnFileUpdated */
};

const CInterfaceStubVtbl _IThumbnailExtractorStubVtbl =
{
    &IID_IThumbnailExtractor,
    &IThumbnailExtractor_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IDummyHICONIncluder, ver. 0.0,
   GUID={0x947990de,0xcc28,0x11d2,{0xa0,0xf7,0x00,0x80,0x5f,0x85,0x8f,0xb1}} */

#pragma code_seg(".orpc")
static const unsigned short IDummyHICONIncluder_FormatStringOffsetTable[] =
    {
    6370
    };

static const MIDL_STUBLESS_PROXY_INFO IDummyHICONIncluder_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IDummyHICONIncluder_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IDummyHICONIncluder_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IDummyHICONIncluder_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IDummyHICONIncluderProxyVtbl = 
{
    &IDummyHICONIncluder_ProxyInfo,
    &IID_IDummyHICONIncluder,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IDummyHICONIncluder::Dummy */
};

const CInterfaceStubVtbl _IDummyHICONIncluderStubVtbl =
{
    &IID_IDummyHICONIncluder,
    &IDummyHICONIncluder_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0086, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IComThreadingInfo, ver. 0.0,
   GUID={0x000001ce,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IProcessInitControl, ver. 0.0,
   GUID={0x72380d55,0x8d2b,0x43a3,{0x85,0x13,0x2b,0x6e,0xf3,0x14,0x34,0xe9}} */

#pragma code_seg(".orpc")
static const unsigned short IProcessInitControl_FormatStringOffsetTable[] =
    {
    6404
    };

static const MIDL_STUBLESS_PROXY_INFO IProcessInitControl_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IProcessInitControl_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IProcessInitControl_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IProcessInitControl_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IProcessInitControlProxyVtbl = 
{
    &IProcessInitControl_ProxyInfo,
    &IID_IProcessInitControl,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IProcessInitControl::ResetInitializerTimeout */
};

const CInterfaceStubVtbl _IProcessInitControlStubVtbl =
{
    &IID_IProcessInitControl,
    &IProcessInitControl_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0088, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IInitializeSpy, ver. 0.0,
   GUID={0x00000034,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Standard interface: __MIDL_itf_mega_0089, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IOleAdviseHolder, ver. 0.0,
   GUID={0x00000111,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IOleCache, ver. 0.0,
   GUID={0x0000011e,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleCache_FormatStringOffsetTable[] =
    {
    6432,
    6472,
    6500,
    6528,
    6556
    };

static const MIDL_STUBLESS_PROXY_INFO IOleCache_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleCache_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleCache_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleCache_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(8) _IOleCacheProxyVtbl = 
{
    &IOleCache_ProxyInfo,
    &IID_IOleCache,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleCache::Cache */ ,
    (void *) (INT_PTR) -1 /* IOleCache::Uncache */ ,
    (void *) (INT_PTR) -1 /* IOleCache::EnumCache */ ,
    (void *) (INT_PTR) -1 /* IOleCache::InitCache */ ,
    (void *) (INT_PTR) -1 /* IOleCache::SetData */
};

const CInterfaceStubVtbl _IOleCacheStubVtbl =
{
    &IID_IOleCache,
    &IOleCache_ServerInfo,
    8,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleCache2, ver. 0.0,
   GUID={0x00000128,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleCache2_FormatStringOffsetTable[] =
    {
    6432,
    6472,
    6500,
    6528,
    6556,
    6596,
    6636
    };

static const MIDL_STUBLESS_PROXY_INFO IOleCache2_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleCache2_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IOleCache2_StubThunkTable[] = 
    {
    0,
    0,
    0,
    0,
    0,
    IOleCache2_RemoteUpdateCache_Thunk,
    0
    };

static const MIDL_SERVER_INFO IOleCache2_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleCache2_FormatStringOffsetTable[-3],
    &IOleCache2_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(10) _IOleCache2ProxyVtbl = 
{
    &IOleCache2_ProxyInfo,
    &IID_IOleCache2,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleCache::Cache */ ,
    (void *) (INT_PTR) -1 /* IOleCache::Uncache */ ,
    (void *) (INT_PTR) -1 /* IOleCache::EnumCache */ ,
    (void *) (INT_PTR) -1 /* IOleCache::InitCache */ ,
    (void *) (INT_PTR) -1 /* IOleCache::SetData */ ,
    IOleCache2_UpdateCache_Proxy ,
    (void *) (INT_PTR) -1 /* IOleCache2::DiscardCache */
};

const CInterfaceStubVtbl _IOleCache2StubVtbl =
{
    &IID_IOleCache2,
    &IOleCache2_ServerInfo,
    10,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleCacheControl, ver. 0.0,
   GUID={0x00000129,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleCacheControl_FormatStringOffsetTable[] =
    {
    6664,
    6692
    };

static const MIDL_STUBLESS_PROXY_INFO IOleCacheControl_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleCacheControl_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleCacheControl_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleCacheControl_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IOleCacheControlProxyVtbl = 
{
    &IOleCacheControl_ProxyInfo,
    &IID_IOleCacheControl,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleCacheControl::OnRun */ ,
    (void *) (INT_PTR) -1 /* IOleCacheControl::OnStop */
};

const CInterfaceStubVtbl _IOleCacheControlStubVtbl =
{
    &IID_IOleCacheControl,
    &IOleCacheControl_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IParseDisplayName, ver. 0.0,
   GUID={0x0000011a,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IParseDisplayName_FormatStringOffsetTable[] =
    {
    6714
    };

static const MIDL_STUBLESS_PROXY_INFO IParseDisplayName_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IParseDisplayName_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IParseDisplayName_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IParseDisplayName_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IParseDisplayNameProxyVtbl = 
{
    &IParseDisplayName_ProxyInfo,
    &IID_IParseDisplayName,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IParseDisplayName::ParseDisplayName */
};

const CInterfaceStubVtbl _IParseDisplayNameStubVtbl =
{
    &IID_IParseDisplayName,
    &IParseDisplayName_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleContainer, ver. 0.0,
   GUID={0x0000011b,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleContainer_FormatStringOffsetTable[] =
    {
    6714,
    6760,
    6794
    };

static const MIDL_STUBLESS_PROXY_INFO IOleContainer_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleContainer_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleContainer_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleContainer_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(6) _IOleContainerProxyVtbl = 
{
    &IOleContainer_ProxyInfo,
    &IID_IOleContainer,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IParseDisplayName::ParseDisplayName */ ,
    (void *) (INT_PTR) -1 /* IOleContainer::EnumObjects */ ,
    (void *) (INT_PTR) -1 /* IOleContainer::LockContainer */
};

const CInterfaceStubVtbl _IOleContainerStubVtbl =
{
    &IID_IOleContainer,
    &IOleContainer_ServerInfo,
    6,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleClientSite, ver. 0.0,
   GUID={0x00000118,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleClientSite_FormatStringOffsetTable[] =
    {
    6822,
    6844,
    6884,
    6912,
    6934,
    6962
    };

static const MIDL_STUBLESS_PROXY_INFO IOleClientSite_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleClientSite_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleClientSite_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleClientSite_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(9) _IOleClientSiteProxyVtbl = 
{
    &IOleClientSite_ProxyInfo,
    &IID_IOleClientSite,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleClientSite::SaveObject */ ,
    (void *) (INT_PTR) -1 /* IOleClientSite::GetMoniker */ ,
    (void *) (INT_PTR) -1 /* IOleClientSite::GetContainer */ ,
    (void *) (INT_PTR) -1 /* IOleClientSite::ShowObject */ ,
    (void *) (INT_PTR) -1 /* IOleClientSite::OnShowWindow */ ,
    (void *) (INT_PTR) -1 /* IOleClientSite::RequestNewObjectLayout */
};

const CInterfaceStubVtbl _IOleClientSiteStubVtbl =
{
    &IID_IOleClientSite,
    &IOleClientSite_ServerInfo,
    9,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleObject, ver. 0.0,
   GUID={0x00000112,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleObject_FormatStringOffsetTable[] =
    {
    6984,
    7012,
    7040,
    7074,
    7102,
    7136,
    7176,
    7216,
    7250,
    7308,
    7336,
    7358,
    7380,
    7408,
    7442,
    7476,
    7510,
    7544,
    7572,
    7600,
    7634
    };

static const MIDL_STUBLESS_PROXY_INFO IOleObject_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleObject_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleObject_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleObject_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(24) _IOleObjectProxyVtbl = 
{
    &IOleObject_ProxyInfo,
    &IID_IOleObject,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleObject::SetClientSite */ ,
    (void *) (INT_PTR) -1 /* IOleObject::GetClientSite */ ,
    (void *) (INT_PTR) -1 /* IOleObject::SetHostNames */ ,
    (void *) (INT_PTR) -1 /* IOleObject::Close */ ,
    (void *) (INT_PTR) -1 /* IOleObject::SetMoniker */ ,
    (void *) (INT_PTR) -1 /* IOleObject::GetMoniker */ ,
    (void *) (INT_PTR) -1 /* IOleObject::InitFromData */ ,
    (void *) (INT_PTR) -1 /* IOleObject::GetClipboardData */ ,
    (void *) (INT_PTR) -1 /* IOleObject::DoVerb */ ,
    (void *) (INT_PTR) -1 /* IOleObject::EnumVerbs */ ,
    (void *) (INT_PTR) -1 /* IOleObject::Update */ ,
    (void *) (INT_PTR) -1 /* IOleObject::IsUpToDate */ ,
    (void *) (INT_PTR) -1 /* IOleObject::GetUserClassID */ ,
    (void *) (INT_PTR) -1 /* IOleObject::GetUserType */ ,
    (void *) (INT_PTR) -1 /* IOleObject::SetExtent */ ,
    (void *) (INT_PTR) -1 /* IOleObject::GetExtent */ ,
    (void *) (INT_PTR) -1 /* IOleObject::Advise */ ,
    (void *) (INT_PTR) -1 /* IOleObject::Unadvise */ ,
    (void *) (INT_PTR) -1 /* IOleObject::EnumAdvise */ ,
    (void *) (INT_PTR) -1 /* IOleObject::GetMiscStatus */ ,
    (void *) (INT_PTR) -1 /* IOleObject::SetColorScheme */
};

const CInterfaceStubVtbl _IOleObjectStubVtbl =
{
    &IID_IOleObject,
    &IOleObject_ServerInfo,
    24,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: IOLETypes, ver. 0.0,
   GUID={0xB0916C84,0x7416,0x101A,{0xBC,0xEA,0x08,0x00,0x2B,0x2B,0x79,0xEF}} */


/* Object interface: IOleWindow, ver. 0.0,
   GUID={0x00000114,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleWindow_FormatStringOffsetTable[] =
    {
    7662,
    7690
    };

static const MIDL_STUBLESS_PROXY_INFO IOleWindow_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleWindow_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleWindow_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleWindow_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IOleWindowProxyVtbl = 
{
    &IOleWindow_ProxyInfo,
    &IID_IOleWindow,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleWindow::GetWindow */ ,
    (void *) (INT_PTR) -1 /* IOleWindow::ContextSensitiveHelp */
};

const CInterfaceStubVtbl _IOleWindowStubVtbl =
{
    &IID_IOleWindow,
    &IOleWindow_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleLink, ver. 0.0,
   GUID={0x0000011d,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleLink_FormatStringOffsetTable[] =
    {
    7718,
    7746,
    7774,
    7808,
    7836,
    7864,
    7892,
    7926,
    7948,
    7976,
    7998
    };

static const MIDL_STUBLESS_PROXY_INFO IOleLink_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleLink_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleLink_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleLink_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(14) _IOleLinkProxyVtbl = 
{
    &IOleLink_ProxyInfo,
    &IID_IOleLink,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleLink::SetUpdateOptions */ ,
    (void *) (INT_PTR) -1 /* IOleLink::GetUpdateOptions */ ,
    (void *) (INT_PTR) -1 /* IOleLink::SetSourceMoniker */ ,
    (void *) (INT_PTR) -1 /* IOleLink::GetSourceMoniker */ ,
    (void *) (INT_PTR) -1 /* IOleLink::SetSourceDisplayName */ ,
    (void *) (INT_PTR) -1 /* IOleLink::GetSourceDisplayName */ ,
    (void *) (INT_PTR) -1 /* IOleLink::BindToSource */ ,
    (void *) (INT_PTR) -1 /* IOleLink::BindIfRunning */ ,
    (void *) (INT_PTR) -1 /* IOleLink::GetBoundSource */ ,
    (void *) (INT_PTR) -1 /* IOleLink::UnbindSource */ ,
    (void *) (INT_PTR) -1 /* IOleLink::Update */
};

const CInterfaceStubVtbl _IOleLinkStubVtbl =
{
    &IID_IOleLink,
    &IOleLink_ServerInfo,
    14,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleItemContainer, ver. 0.0,
   GUID={0x0000011c,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleItemContainer_FormatStringOffsetTable[] =
    {
    6714,
    6760,
    6794,
    8026,
    8078,
    8124
    };

static const MIDL_STUBLESS_PROXY_INFO IOleItemContainer_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleItemContainer_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleItemContainer_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleItemContainer_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(9) _IOleItemContainerProxyVtbl = 
{
    &IOleItemContainer_ProxyInfo,
    &IID_IOleItemContainer,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IParseDisplayName::ParseDisplayName */ ,
    (void *) (INT_PTR) -1 /* IOleContainer::EnumObjects */ ,
    (void *) (INT_PTR) -1 /* IOleContainer::LockContainer */ ,
    (void *) (INT_PTR) -1 /* IOleItemContainer::GetObject */ ,
    (void *) (INT_PTR) -1 /* IOleItemContainer::GetObjectStorage */ ,
    (void *) (INT_PTR) -1 /* IOleItemContainer::IsRunning */
};

const CInterfaceStubVtbl _IOleItemContainerStubVtbl =
{
    &IID_IOleItemContainer,
    &IOleItemContainer_ServerInfo,
    9,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleInPlaceUIWindow, ver. 0.0,
   GUID={0x00000115,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleInPlaceUIWindow_FormatStringOffsetTable[] =
    {
    7662,
    7690,
    8152,
    8180,
    8208,
    8236
    };

static const MIDL_STUBLESS_PROXY_INFO IOleInPlaceUIWindow_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceUIWindow_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleInPlaceUIWindow_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceUIWindow_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(9) _IOleInPlaceUIWindowProxyVtbl = 
{
    &IOleInPlaceUIWindow_ProxyInfo,
    &IID_IOleInPlaceUIWindow,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleWindow::GetWindow */ ,
    (void *) (INT_PTR) -1 /* IOleWindow::ContextSensitiveHelp */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceUIWindow::GetBorder */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceUIWindow::RequestBorderSpace */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceUIWindow::SetBorderSpace */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceUIWindow::SetActiveObject */
};

const CInterfaceStubVtbl _IOleInPlaceUIWindowStubVtbl =
{
    &IID_IOleInPlaceUIWindow,
    &IOleInPlaceUIWindow_ServerInfo,
    9,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleInPlaceActiveObject, ver. 0.0,
   GUID={0x00000117,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleInPlaceActiveObject_FormatStringOffsetTable[] =
    {
    7662,
    7690,
    8270,
    8292,
    8320,
    8348,
    8394
    };

static const MIDL_STUBLESS_PROXY_INFO IOleInPlaceActiveObject_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceActiveObject_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IOleInPlaceActiveObject_StubThunkTable[] = 
    {
    0,
    0,
    IOleInPlaceActiveObject_RemoteTranslateAccelerator_Thunk,
    0,
    0,
    IOleInPlaceActiveObject_RemoteResizeBorder_Thunk,
    0
    };

static const MIDL_SERVER_INFO IOleInPlaceActiveObject_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceActiveObject_FormatStringOffsetTable[-3],
    &IOleInPlaceActiveObject_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(10) _IOleInPlaceActiveObjectProxyVtbl = 
{
    &IOleInPlaceActiveObject_ProxyInfo,
    &IID_IOleInPlaceActiveObject,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleWindow::GetWindow */ ,
    (void *) (INT_PTR) -1 /* IOleWindow::ContextSensitiveHelp */ ,
    IOleInPlaceActiveObject_TranslateAccelerator_Proxy ,
    (void *) (INT_PTR) -1 /* IOleInPlaceActiveObject::OnFrameWindowActivate */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceActiveObject::OnDocWindowActivate */ ,
    IOleInPlaceActiveObject_ResizeBorder_Proxy ,
    (void *) (INT_PTR) -1 /* IOleInPlaceActiveObject::EnableModeless */
};

const CInterfaceStubVtbl _IOleInPlaceActiveObjectStubVtbl =
{
    &IID_IOleInPlaceActiveObject,
    &IOleInPlaceActiveObject_ServerInfo,
    10,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleInPlaceFrame, ver. 0.0,
   GUID={0x00000116,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleInPlaceFrame_FormatStringOffsetTable[] =
    {
    7662,
    7690,
    8152,
    8180,
    8208,
    8236,
    8422,
    8456,
    8496,
    8524,
    8552,
    8580
    };

static const MIDL_STUBLESS_PROXY_INFO IOleInPlaceFrame_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceFrame_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleInPlaceFrame_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceFrame_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(15) _IOleInPlaceFrameProxyVtbl = 
{
    &IOleInPlaceFrame_ProxyInfo,
    &IID_IOleInPlaceFrame,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleWindow::GetWindow */ ,
    (void *) (INT_PTR) -1 /* IOleWindow::ContextSensitiveHelp */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceUIWindow::GetBorder */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceUIWindow::RequestBorderSpace */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceUIWindow::SetBorderSpace */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceUIWindow::SetActiveObject */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceFrame::InsertMenus */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceFrame::SetMenu */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceFrame::RemoveMenus */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceFrame::SetStatusText */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceFrame::EnableModeless */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceFrame::TranslateAccelerator */
};

const CInterfaceStubVtbl _IOleInPlaceFrameStubVtbl =
{
    &IID_IOleInPlaceFrame,
    &IOleInPlaceFrame_ServerInfo,
    15,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleInPlaceObject, ver. 0.0,
   GUID={0x00000113,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleInPlaceObject_FormatStringOffsetTable[] =
    {
    7662,
    7690,
    8614,
    8636,
    8658,
    8692
    };

static const MIDL_STUBLESS_PROXY_INFO IOleInPlaceObject_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceObject_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleInPlaceObject_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceObject_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(9) _IOleInPlaceObjectProxyVtbl = 
{
    &IOleInPlaceObject_ProxyInfo,
    &IID_IOleInPlaceObject,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleWindow::GetWindow */ ,
    (void *) (INT_PTR) -1 /* IOleWindow::ContextSensitiveHelp */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceObject::InPlaceDeactivate */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceObject::UIDeactivate */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceObject::SetObjectRects */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceObject::ReactivateAndUndo */
};

const CInterfaceStubVtbl _IOleInPlaceObjectStubVtbl =
{
    &IID_IOleInPlaceObject,
    &IOleInPlaceObject_ServerInfo,
    9,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IOleInPlaceSite, ver. 0.0,
   GUID={0x00000119,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IOleInPlaceSite_FormatStringOffsetTable[] =
    {
    7662,
    7690,
    8714,
    8736,
    8758,
    8780,
    8832,
    8860,
    8888,
    8910,
    8932,
    8954
    };

static const MIDL_STUBLESS_PROXY_INFO IOleInPlaceSite_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceSite_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IOleInPlaceSite_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IOleInPlaceSite_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(15) _IOleInPlaceSiteProxyVtbl = 
{
    &IOleInPlaceSite_ProxyInfo,
    &IID_IOleInPlaceSite,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IOleWindow::GetWindow */ ,
    (void *) (INT_PTR) -1 /* IOleWindow::ContextSensitiveHelp */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::CanInPlaceActivate */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::OnInPlaceActivate */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::OnUIActivate */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::GetWindowContext */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::Scroll */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::OnUIDeactivate */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::OnInPlaceDeactivate */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::DiscardUndoState */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::DeactivateAndUndo */ ,
    (void *) (INT_PTR) -1 /* IOleInPlaceSite::OnPosRectChange */
};

const CInterfaceStubVtbl _IOleInPlaceSiteStubVtbl =
{
    &IID_IOleInPlaceSite,
    &IOleInPlaceSite_ServerInfo,
    15,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IContinue, ver. 0.0,
   GUID={0x0000012a,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IContinue_FormatStringOffsetTable[] =
    {
    8982
    };

static const MIDL_STUBLESS_PROXY_INFO IContinue_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IContinue_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IContinue_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IContinue_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IContinueProxyVtbl = 
{
    &IContinue_ProxyInfo,
    &IID_IContinue,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IContinue::FContinue */
};

const CInterfaceStubVtbl _IContinueStubVtbl =
{
    &IID_IContinue,
    &IContinue_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IViewObject, ver. 0.0,
   GUID={0x0000010d,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IViewObject_FormatStringOffsetTable[] =
    {
    9004,
    9080,
    9138,
    9184,
    9212,
    9252
    };

static const MIDL_STUBLESS_PROXY_INFO IViewObject_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IViewObject_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IViewObject_StubThunkTable[] = 
    {
    IViewObject_RemoteDraw_Thunk,
    IViewObject_RemoteGetColorSet_Thunk,
    IViewObject_RemoteFreeze_Thunk,
    0,
    0,
    IViewObject_RemoteGetAdvise_Thunk
    };

static const MIDL_SERVER_INFO IViewObject_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IViewObject_FormatStringOffsetTable[-3],
    &IViewObject_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(9) _IViewObjectProxyVtbl = 
{
    &IViewObject_ProxyInfo,
    &IID_IViewObject,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IViewObject_Draw_Proxy ,
    IViewObject_GetColorSet_Proxy ,
    IViewObject_Freeze_Proxy ,
    (void *) (INT_PTR) -1 /* IViewObject::Unfreeze */ ,
    (void *) (INT_PTR) -1 /* IViewObject::SetAdvise */ ,
    IViewObject_GetAdvise_Proxy
};

const CInterfaceStubVtbl _IViewObjectStubVtbl =
{
    &IID_IViewObject,
    &IViewObject_ServerInfo,
    9,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IViewObject2, ver. 0.0,
   GUID={0x00000127,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IViewObject2_FormatStringOffsetTable[] =
    {
    9004,
    9080,
    9138,
    9184,
    9212,
    9252,
    9292
    };

static const MIDL_STUBLESS_PROXY_INFO IViewObject2_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IViewObject2_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IViewObject2_StubThunkTable[] = 
    {
    IViewObject_RemoteDraw_Thunk,
    IViewObject_RemoteGetColorSet_Thunk,
    IViewObject_RemoteFreeze_Thunk,
    0,
    0,
    IViewObject_RemoteGetAdvise_Thunk,
    0
    };

static const MIDL_SERVER_INFO IViewObject2_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IViewObject2_FormatStringOffsetTable[-3],
    &IViewObject2_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(10) _IViewObject2ProxyVtbl = 
{
    &IViewObject2_ProxyInfo,
    &IID_IViewObject2,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IViewObject_Draw_Proxy ,
    IViewObject_GetColorSet_Proxy ,
    IViewObject_Freeze_Proxy ,
    (void *) (INT_PTR) -1 /* IViewObject::Unfreeze */ ,
    (void *) (INT_PTR) -1 /* IViewObject::SetAdvise */ ,
    IViewObject_GetAdvise_Proxy ,
    (void *) (INT_PTR) -1 /* IViewObject2::GetExtent */
};

const CInterfaceStubVtbl _IViewObject2StubVtbl =
{
    &IID_IViewObject2,
    &IViewObject2_ServerInfo,
    10,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IDropSource, ver. 0.0,
   GUID={0x00000121,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IDropTarget, ver. 0.0,
   GUID={0x00000122,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IDropTarget_FormatStringOffsetTable[] =
    {
    9338,
    9384,
    9424,
    9446
    };

static const MIDL_STUBLESS_PROXY_INFO IDropTarget_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IDropTarget_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IDropTarget_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IDropTarget_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IDropTargetProxyVtbl = 
{
    &IDropTarget_ProxyInfo,
    &IID_IDropTarget,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IDropTarget::DragEnter */ ,
    (void *) (INT_PTR) -1 /* IDropTarget::DragOver */ ,
    (void *) (INT_PTR) -1 /* IDropTarget::DragLeave */ ,
    (void *) (INT_PTR) -1 /* IDropTarget::Drop */
};

const CInterfaceStubVtbl _IDropTargetStubVtbl =
{
    &IID_IDropTarget,
    &IDropTarget_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumOLEVERB, ver. 0.0,
   GUID={0x00000104,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumOLEVERB_FormatStringOffsetTable[] =
    {
    9492,
    9532,
    9560,
    9582
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumOLEVERB_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumOLEVERB_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumOLEVERB_StubThunkTable[] = 
    {
    IEnumOLEVERB_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumOLEVERB_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumOLEVERB_FormatStringOffsetTable[-3],
    &IEnumOLEVERB_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumOLEVERBProxyVtbl = 
{
    &IEnumOLEVERB_ProxyInfo,
    &IID_IEnumOLEVERB,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumOLEVERB_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumOLEVERB::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumOLEVERB::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumOLEVERB::Clone */
};

const CInterfaceStubVtbl _IEnumOLEVERBStubVtbl =
{
    &IID_IEnumOLEVERB,
    &IEnumOLEVERB_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0112, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IEnumContextProps, ver. 0.0,
   GUID={0x000001c1,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumContextProps_FormatStringOffsetTable[] =
    {
    9610,
    9650,
    9678,
    9700,
    9728
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumContextProps_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumContextProps_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IEnumContextProps_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumContextProps_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(8) _IEnumContextPropsProxyVtbl = 
{
    &IEnumContextProps_ProxyInfo,
    &IID_IEnumContextProps,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumContextProps::Next */ ,
    (void *) (INT_PTR) -1 /* IEnumContextProps::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumContextProps::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumContextProps::Clone */ ,
    (void *) (INT_PTR) -1 /* IEnumContextProps::Count */
};

const CInterfaceStubVtbl _IEnumContextPropsStubVtbl =
{
    &IID_IEnumContextProps,
    &IEnumContextProps_ServerInfo,
    8,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IContext, ver. 0.0,
   GUID={0x000001c0,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IContextMarshaler, ver. 0.0,
   GUID={0x000001D8,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IObjContext, ver. 0.0,
   GUID={0x000001c6,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IGetContextId, ver. 0.0,
   GUID={0x000001dd,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IAggregator, ver. 0.0,
   GUID={0x000001d8,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: ICall, ver. 0.0,
   GUID={0x000001d6,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IRpcCall, ver. 0.0,
   GUID={0x000001c5,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Standard interface: __MIDL_itf_mega_0120, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: ICallInfo, ver. 0.0,
   GUID={0x000001dc,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IPolicy, ver. 0.0,
   GUID={0x000001c2,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IPolicyAsync, ver. 0.0,
   GUID={0x000001cd,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IPolicySet, ver. 0.0,
   GUID={0x000001c3,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IComObjIdentity, ver. 0.0,
   GUID={0x000001d7,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IPolicyMaker, ver. 0.0,
   GUID={0x000001c4,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IExceptionNotification, ver. 0.0,
   GUID={0x000001db,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IAbandonmentNotification, ver. 0.0,
   GUID={0x000001de,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IMarshalEnvoy, ver. 0.0,
   GUID={0x000001c8,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IWrapperInfo, ver. 0.0,
   GUID={0x5052f924,0x7ab8,0x11d3,{0xb9,0x3f,0x00,0xc0,0x4f,0x99,0x01,0x76}} */


/* Object interface: IComDispatchInfo, ver. 0.0,
   GUID={0x000001d9,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Standard interface: __MIDL_itf_mega_0131, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Standard interface: ObjectRpcBaseTypes, ver. 0.0,
   GUID={0x99fcfe60,0x5260,0x101b,{0xbb,0xcb,0x00,0xaa,0x00,0x21,0x34,0x7a}} */


/* Standard interface: __MIDL_itf_mega_0132, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Standard interface: XmitDefs, ver. 0.1,
   GUID={0x5C0EB534,0xBF9F,0x101A,{0x88,0x18,0x02,0x60,0x8C,0x4D,0x23,0x59}} */


/* Standard interface: MultiQiTypes, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Standard interface: __MIDL_itf_mega_0135, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IRemUnknown, ver. 0.0,
   GUID={0x00000131,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IRemUnknown_FormatStringOffsetTable[] =
    {
    9756,
    9808,
    9848
    };

static const MIDL_STUBLESS_PROXY_INFO IRemUnknown_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IRemUnknown_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IRemUnknown_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IRemUnknown_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(6) _IRemUnknownProxyVtbl = 
{
    &IRemUnknown_ProxyInfo,
    &IID_IRemUnknown,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemQueryInterface */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemAddRef */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemRelease */
};

const CInterfaceStubVtbl _IRemUnknownStubVtbl =
{
    &IID_IRemUnknown,
    &IRemUnknown_ServerInfo,
    6,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: AsyncIRemUnknown, ver. 0.0,
   GUID={0x000e0131,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: AsyncIRemUnknown2, ver. 0.0,
   GUID={0x000e0143,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IRemUnknown2, ver. 0.0,
   GUID={0x00000143,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IRemUnknown2_FormatStringOffsetTable[] =
    {
    9756,
    9808,
    9848,
    9882
    };

static const MIDL_STUBLESS_PROXY_INFO IRemUnknown2_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IRemUnknown2_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IRemUnknown2_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IRemUnknown2_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IRemUnknown2ProxyVtbl = 
{
    &IRemUnknown2_ProxyInfo,
    &IID_IRemUnknown2,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemQueryInterface */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemAddRef */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemRelease */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown2::RemQueryInterface2 */
};

const CInterfaceStubVtbl _IRemUnknown2StubVtbl =
{
    &IID_IRemUnknown2,
    &IRemUnknown2_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IRemoteQI, ver. 0.0,
   GUID={0x00000142,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IRemoteQI_FormatStringOffsetTable[] =
    {
    9934
    };

static const MIDL_STUBLESS_PROXY_INFO IRemoteQI_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IRemoteQI_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IRemoteQI_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IRemoteQI_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IRemoteQIProxyVtbl = 
{
    &IRemoteQI_ProxyInfo,
    &IID_IRemoteQI,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IRemoteQI::RemoteQI */
};

const CInterfaceStubVtbl _IRemoteQIStubVtbl =
{
    &IID_IRemoteQI,
    &IRemoteQI_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0140, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: ISystemActivator, ver. 0.0,
   GUID={0x000001A0,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short ISystemActivator_FormatStringOffsetTable[] =
    {
    9974,
    10008
    };

static const MIDL_STUBLESS_PROXY_INFO ISystemActivator_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &ISystemActivator_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO ISystemActivator_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &ISystemActivator_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _ISystemActivatorProxyVtbl = 
{
    &ISystemActivator_ProxyInfo,
    &IID_ISystemActivator,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* ISystemActivator::GetClassObject */ ,
    (void *) (INT_PTR) -1 /* ISystemActivator::CreateInstance */
};

const CInterfaceStubVtbl _ISystemActivatorStubVtbl =
{
    &IID_ISystemActivator,
    &ISystemActivator_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0141, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IInitActivationPropertiesIn, ver. 0.0,
   GUID={0x000001A1,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IActivationPropertiesIn, ver. 0.0,
   GUID={0x000001A2,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IActivationPropertiesOut, ver. 0.0,
   GUID={0x000001A3,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Standard interface: __MIDL_itf_mega_0144, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IActivationStageInfo, ver. 0.0,
   GUID={0x000001A8,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IActivationStageInfo_FormatStringOffsetTable[] =
    {
    10048,
    10082,
    10110
    };

static const MIDL_STUBLESS_PROXY_INFO IActivationStageInfo_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IActivationStageInfo_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IActivationStageInfo_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IActivationStageInfo_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(6) _IActivationStageInfoProxyVtbl = 
{
    &IActivationStageInfo_ProxyInfo,
    &IID_IActivationStageInfo,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IActivationStageInfo::SetStageAndIndex */ ,
    (void *) (INT_PTR) -1 /* IActivationStageInfo::GetStage */ ,
    (void *) (INT_PTR) -1 /* IActivationStageInfo::GetIndex */
};

const CInterfaceStubVtbl _IActivationStageInfoStubVtbl =
{
    &IID_IActivationStageInfo,
    &IActivationStageInfo_ServerInfo,
    6,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0145, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IServerLocationInfo, ver. 0.0,
   GUID={0x000001A4,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IActivationContextInfo, ver. 0.0,
   GUID={0x000001A5,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IOverrideTargetContext, ver. 0.0,
   GUID={0x000001BA,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IActivationSecurityInfo, ver. 0.0,
   GUID={0x000001A6,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Standard interface: __MIDL_itf_mega_0149, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IActivationAgentInfo, ver. 0.0,
   GUID={0x000001A7,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IActivationAgentInfo_FormatStringOffsetTable[] =
    {
    10138,
    10166,
    10194
    };

static const MIDL_STUBLESS_PROXY_INFO IActivationAgentInfo_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IActivationAgentInfo_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IActivationAgentInfo_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IActivationAgentInfo_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(6) _IActivationAgentInfoProxyVtbl = 
{
    &IActivationAgentInfo_ProxyInfo,
    &IID_IActivationAgentInfo,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IActivationAgentInfo::AddActivationAgent */ ,
    (void *) (INT_PTR) -1 /* IActivationAgentInfo::GetActivationAgentCount */ ,
    (void *) (INT_PTR) -1 /* IActivationAgentInfo::GetActivationAgents */
};

const CInterfaceStubVtbl _IActivationAgentInfoStubVtbl =
{
    &IID_IActivationAgentInfo,
    &IActivationAgentInfo_ServerInfo,
    6,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0150, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IEnumSCMProcessInfo, ver. 0.0,
   GUID={0x8bbbd026,0xde4d,0x46b7,{0x8a,0x90,0x72,0xc6,0x6e,0xb6,0x4a,0xd6}} */


/* Object interface: ISCMProcessControl, ver. 0.0,
   GUID={0x7629798c,0xf1e6,0x4ef0,{0xb5,0x21,0xdc,0x46,0x6f,0xde,0xd2,0x09}} */


/* Standard interface: __MIDL_itf_mega_0152, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: ILocalSystemActivator, ver. 0.0,
   GUID={0x00000132,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short ILocalSystemActivator_FormatStringOffsetTable[] =
    {
    9974,
    10008,
    10222
    };

static const MIDL_STUBLESS_PROXY_INFO ILocalSystemActivator_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &ILocalSystemActivator_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO ILocalSystemActivator_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &ILocalSystemActivator_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(6) _ILocalSystemActivatorProxyVtbl = 
{
    &ILocalSystemActivator_ProxyInfo,
    &IID_ILocalSystemActivator,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* ISystemActivator::GetClassObject */ ,
    (void *) (INT_PTR) -1 /* ISystemActivator::CreateInstance */ ,
    (void *) (INT_PTR) -1 /* ILocalSystemActivator::ObjectServerLoadDll */
};

const CInterfaceStubVtbl _ILocalSystemActivatorStubVtbl =
{
    &IID_ILocalSystemActivator,
    &ILocalSystemActivator_ServerInfo,
    6,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: ISCMLocalActivator, ver. 0.0,
   GUID={0x00000136,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short ISCMLocalActivator_FormatStringOffsetTable[] =
    {
    10256,
    10290
    };

static const MIDL_STUBLESS_PROXY_INFO ISCMLocalActivator_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &ISCMLocalActivator_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO ISCMLocalActivator_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &ISCMLocalActivator_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _ISCMLocalActivatorProxyVtbl = 
{
    &ISCMLocalActivator_ProxyInfo,
    &IID_ISCMLocalActivator,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* ISCMLocalActivator::GetClassObject */ ,
    (void *) (INT_PTR) -1 /* ISCMLocalActivator::CreateInstance */
};

const CInterfaceStubVtbl _ISCMLocalActivatorStubVtbl =
{
    &IID_ISCMLocalActivator,
    &ISCMLocalActivator_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IInterfaceFromWindowProp, ver. 0.0,
   GUID={0x00000135,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IInterfaceFromWindowProp_FormatStringOffsetTable[] =
    {
    10330,
    10376
    };

static const MIDL_STUBLESS_PROXY_INFO IInterfaceFromWindowProp_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IInterfaceFromWindowProp_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IInterfaceFromWindowProp_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IInterfaceFromWindowProp_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IInterfaceFromWindowPropProxyVtbl = 
{
    &IInterfaceFromWindowProp_ProxyInfo,
    &IID_IInterfaceFromWindowProp,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IInterfaceFromWindowProp::GetInterfaceFromWindowProp */ ,
    (void *) (INT_PTR) -1 /* IInterfaceFromWindowProp::PrivDragDrop */
};

const CInterfaceStubVtbl _IInterfaceFromWindowPropStubVtbl =
{
    &IID_IInterfaceFromWindowProp,
    &IInterfaceFromWindowProp_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0155, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IRemUnknownN, ver. 0.0,
   GUID={0x0000013C,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IRemUnknownN_FormatStringOffsetTable[] =
    {
    9756,
    9808,
    9848,
    9882,
    10452,
    10492
    };

static const MIDL_STUBLESS_PROXY_INFO IRemUnknownN_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IRemUnknownN_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IRemUnknownN_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IRemUnknownN_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(9) _IRemUnknownNProxyVtbl = 
{
    &IRemUnknownN_ProxyInfo,
    &IID_IRemUnknownN,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemQueryInterface */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemAddRef */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemRelease */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown2::RemQueryInterface2 */ ,
    (void *) (INT_PTR) -1 /* IRemUnknownN::RemChangeRef */ ,
    (void *) (INT_PTR) -1 /* IRemUnknownN::DoCallback */
};

const CInterfaceStubVtbl _IRemUnknownNStubVtbl =
{
    &IID_IRemUnknownN,
    &IRemUnknownN_ServerInfo,
    9,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_mega_0156, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IRundown, ver. 0.0,
   GUID={0x00000134,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IRundown_FormatStringOffsetTable[] =
    {
    9756,
    9808,
    9848,
    9882,
    10452,
    10492,
    10520
    };

static const MIDL_STUBLESS_PROXY_INFO IRundown_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IRundown_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IRundown_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IRundown_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(10) _IRundownProxyVtbl = 
{
    &IRundown_ProxyInfo,
    &IID_IRundown,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemQueryInterface */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemAddRef */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown::RemRelease */ ,
    (void *) (INT_PTR) -1 /* IRemUnknown2::RemQueryInterface2 */ ,
    (void *) (INT_PTR) -1 /* IRemUnknownN::RemChangeRef */ ,
    (void *) (INT_PTR) -1 /* IRemUnknownN::DoCallback */ ,
    (void *) (INT_PTR) -1 /* IRundown::RundownOid */
};

const CInterfaceStubVtbl _IRundownStubVtbl =
{
    &IID_IRundown,
    &IRundown_ServerInfo,
    10,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IDLLHost, ver. 0.0,
   GUID={0x00000141,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IDLLHost_FormatStringOffsetTable[] =
    {
    10560
    };

static const MIDL_STUBLESS_PROXY_INFO IDLLHost_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IDLLHost_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IDLLHost_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IDLLHost_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(4) _IDLLHostProxyVtbl = 
{
    &IDLLHost_ProxyInfo,
    &IID_IDLLHost,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IDLLHost::DllGetClassObject */
};

const CInterfaceStubVtbl _IDLLHostStubVtbl =
{
    &IID_IDLLHost,
    &IDLLHost_ServerInfo,
    4,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IDocfileAsyncConnectionPoint, ver. 0.0,
   GUID={0x4a8df970,0x8d9a,0x11cf,{0x88,0x27,0x00,0xaa,0x00,0xb5,0x69,0xf5}} */

#pragma code_seg(".orpc")
static const unsigned short IDocfileAsyncConnectionPoint_FormatStringOffsetTable[] =
    {
    10612,
    10646,
    10674,
    10720
    };

static const MIDL_STUBLESS_PROXY_INFO IDocfileAsyncConnectionPoint_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IDocfileAsyncConnectionPoint_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IDocfileAsyncConnectionPoint_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IDocfileAsyncConnectionPoint_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IDocfileAsyncConnectionPointProxyVtbl = 
{
    &IDocfileAsyncConnectionPoint_ProxyInfo,
    &IID_IDocfileAsyncConnectionPoint,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IDocfileAsyncConnectionPoint::AddConnection */ ,
    (void *) (INT_PTR) -1 /* IDocfileAsyncConnectionPoint::RemoveConnection */ ,
    (void *) (INT_PTR) -1 /* IDocfileAsyncConnectionPoint::NotifySinks */ ,
    (void *) (INT_PTR) -1 /* IDocfileAsyncConnectionPoint::GetParent */
};

const CInterfaceStubVtbl _IDocfileAsyncConnectionPointStubVtbl =
{
    &IID_IDocfileAsyncConnectionPoint,
    &IDocfileAsyncConnectionPoint_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IFillInfo, ver. 0.0,
   GUID={0xde2eacd0,0x9c9d,0x11cf,{0x88,0x2a,0x00,0xaa,0x00,0xb5,0x69,0xf5}} */

#pragma code_seg(".orpc")
static const unsigned short IFillInfo_FormatStringOffsetTable[] =
    {
    10748,
    10782
    };

static const MIDL_STUBLESS_PROXY_INFO IFillInfo_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IFillInfo_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IFillInfo_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IFillInfo_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(5) _IFillInfoProxyVtbl = 
{
    &IFillInfo_ProxyInfo,
    &IID_IFillInfo,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IFillInfo::GetFailureInfo */ ,
    (void *) (INT_PTR) -1 /* IFillInfo::GetTerminationStatus */
};

const CInterfaceStubVtbl _IFillInfoStubVtbl =
{
    &IID_IFillInfo,
    &IFillInfo_ServerInfo,
    5,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};

static const MIDL_STUB_DESC Object_StubDesc = 
    {
    0,
    NdrOleAllocate,
    NdrOleFree,
    0,
    0,
    0,
    ExprEvalRoutines,
    0,
    __MIDL_TypeFormatString.Format,
    1, /* -error bounds_check flag */
    0x50002, /* Ndr library version */
    0,
    0x600015b, /* MIDL Version 6.0.347 */
    0,
    UserMarshalRoutines,
    0,  /* notify & notify_flag routine table */
    0x1, /* MIDL flag */
    0, /* cs routines */
    0,   /* proxy/server info */
    0   /* Reserved5 */
    };

const CInterfaceProxyVtbl * _mega_ProxyVtblList[] = 
{
    ( CInterfaceProxyVtbl *) &_IEnumUnknownProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IClassFactoryProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumStringProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumMonikerProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumFORMATETCProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumOLEVERBProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumSTATDATAProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IThumbnailExtractorProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IPersistStreamProxyVtbl,
    ( CInterfaceProxyVtbl *) &_ILockBytesProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IPersistStorageProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IStorageProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IPersistFileProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IStreamProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IPersistProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumSTATSTGProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IViewObjectProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IBindCtxProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IDataObjectProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IMonikerProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IAdviseSinkProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IRunningObjectTableProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IFillLockBytesProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IRootStorageProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleObjectProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleInPlaceObjectProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleWindowProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleInPlaceUIWindowProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleInPlaceFrameProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleInPlaceActiveObjectProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleClientSiteProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleInPlaceSiteProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IParseDisplayNameProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleContainerProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleItemContainerProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleLinkProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleCacheProxyVtbl,
    ( CInterfaceProxyVtbl *) &_ISurrogateProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IDropTargetProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IAdviseSink2ProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IUrlMonProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IRunnableObjectProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IViewObject2ProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleCache2ProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOleCacheControlProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IContinueProxyVtbl,
    ( CInterfaceProxyVtbl *) &_ISynchronizeProxyVtbl,
    ( CInterfaceProxyVtbl *) &_ISequentialStreamProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IRemUnknownProxyVtbl,
    ( CInterfaceProxyVtbl *) &_ILocalSystemActivatorProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IRundownProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IOplockStorageProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IInterfaceFromWindowPropProxyVtbl,
    ( CInterfaceProxyVtbl *) &_ISCMLocalActivatorProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IRemUnknownNProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IClassActivatorProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IDLLHostProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IRemoteQIProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IRemUnknown2ProxyVtbl,
    ( CInterfaceProxyVtbl *) &_AsyncIAdviseSinkProxyVtbl,
    ( CInterfaceProxyVtbl *) &_AsyncIAdviseSink2ProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IProcessInitControlProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IDocfileAsyncConnectionPointProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IBlockingLockProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IConnectionPointContainerProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumConnectionPointsProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IConnectionPointProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumConnectionsProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IDirectWriterLockProxyVtbl,
    ( CInterfaceProxyVtbl *) &_ISystemActivatorProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IProgressNotifyProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IActivationAgentInfoProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IActivationStageInfoProxyVtbl,
    ( CInterfaceProxyVtbl *) &_ITimeAndNoticeControlProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IROTDataProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumContextPropsProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IPipeByteProxyVtbl,
    ( CInterfaceProxyVtbl *) &_AsyncIPipeByteProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IPipeLongProxyVtbl,
    ( CInterfaceProxyVtbl *) &_AsyncIPipeLongProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IPipeDoubleProxyVtbl,
    ( CInterfaceProxyVtbl *) &_AsyncIPipeDoubleProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IFillInfoProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IDummyHICONIncluderProxyVtbl,
    0
};

const CInterfaceStubVtbl * _mega_StubVtblList[] = 
{
    ( CInterfaceStubVtbl *) &_IEnumUnknownStubVtbl,
    ( CInterfaceStubVtbl *) &_IClassFactoryStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumStringStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumMonikerStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumFORMATETCStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumOLEVERBStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumSTATDATAStubVtbl,
    ( CInterfaceStubVtbl *) &_IThumbnailExtractorStubVtbl,
    ( CInterfaceStubVtbl *) &_IPersistStreamStubVtbl,
    ( CInterfaceStubVtbl *) &_ILockBytesStubVtbl,
    ( CInterfaceStubVtbl *) &_IPersistStorageStubVtbl,
    ( CInterfaceStubVtbl *) &_IStorageStubVtbl,
    ( CInterfaceStubVtbl *) &_IPersistFileStubVtbl,
    ( CInterfaceStubVtbl *) &_IStreamStubVtbl,
    ( CInterfaceStubVtbl *) &_IPersistStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumSTATSTGStubVtbl,
    ( CInterfaceStubVtbl *) &_IViewObjectStubVtbl,
    ( CInterfaceStubVtbl *) &_IBindCtxStubVtbl,
    ( CInterfaceStubVtbl *) &_IDataObjectStubVtbl,
    ( CInterfaceStubVtbl *) &_IMonikerStubVtbl,
    ( CInterfaceStubVtbl *) &_IAdviseSinkStubVtbl,
    ( CInterfaceStubVtbl *) &_IRunningObjectTableStubVtbl,
    ( CInterfaceStubVtbl *) &_IFillLockBytesStubVtbl,
    ( CInterfaceStubVtbl *) &_IRootStorageStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleObjectStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleInPlaceObjectStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleWindowStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleInPlaceUIWindowStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleInPlaceFrameStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleInPlaceActiveObjectStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleClientSiteStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleInPlaceSiteStubVtbl,
    ( CInterfaceStubVtbl *) &_IParseDisplayNameStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleContainerStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleItemContainerStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleLinkStubVtbl,
    ( CInterfaceStubVtbl *) &_IOleCacheStubVtbl,
    ( CInterfaceStubVtbl *) &_ISurrogateStubVtbl,
    ( CInterfaceStubVtbl *) &_IDropTargetStubVtbl,
    ( CInterfaceStubVtbl *) &_IAdviseSink2StubVtbl,
    ( CInterfaceStubVtbl *) &_IUrlMonStubVtbl,
    ( CInterfaceStubVtbl *) &_IRunnableObjectStubVtbl,
    ( CInterfaceStubVtbl *) &_IViewObject2StubVtbl,
    ( CInterfaceStubVtbl *) &_IOleCache2StubVtbl,
    ( CInterfaceStubVtbl *) &_IOleCacheControlStubVtbl,
    ( CInterfaceStubVtbl *) &_IContinueStubVtbl,
    ( CInterfaceStubVtbl *) &_ISynchronizeStubVtbl,
    ( CInterfaceStubVtbl *) &_ISequentialStreamStubVtbl,
    ( CInterfaceStubVtbl *) &_IRemUnknownStubVtbl,
    ( CInterfaceStubVtbl *) &_ILocalSystemActivatorStubVtbl,
    ( CInterfaceStubVtbl *) &_IRundownStubVtbl,
    ( CInterfaceStubVtbl *) &_IOplockStorageStubVtbl,
    ( CInterfaceStubVtbl *) &_IInterfaceFromWindowPropStubVtbl,
    ( CInterfaceStubVtbl *) &_ISCMLocalActivatorStubVtbl,
    ( CInterfaceStubVtbl *) &_IRemUnknownNStubVtbl,
    ( CInterfaceStubVtbl *) &_IClassActivatorStubVtbl,
    ( CInterfaceStubVtbl *) &_IDLLHostStubVtbl,
    ( CInterfaceStubVtbl *) &_IRemoteQIStubVtbl,
    ( CInterfaceStubVtbl *) &_IRemUnknown2StubVtbl,
    ( CInterfaceStubVtbl *) &_AsyncIAdviseSinkStubVtbl,
    ( CInterfaceStubVtbl *) &_AsyncIAdviseSink2StubVtbl,
    ( CInterfaceStubVtbl *) &_IProcessInitControlStubVtbl,
    ( CInterfaceStubVtbl *) &_IDocfileAsyncConnectionPointStubVtbl,
    ( CInterfaceStubVtbl *) &_IBlockingLockStubVtbl,
    ( CInterfaceStubVtbl *) &_IConnectionPointContainerStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumConnectionPointsStubVtbl,
    ( CInterfaceStubVtbl *) &_IConnectionPointStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumConnectionsStubVtbl,
    ( CInterfaceStubVtbl *) &_IDirectWriterLockStubVtbl,
    ( CInterfaceStubVtbl *) &_ISystemActivatorStubVtbl,
    ( CInterfaceStubVtbl *) &_IProgressNotifyStubVtbl,
    ( CInterfaceStubVtbl *) &_IActivationAgentInfoStubVtbl,
    ( CInterfaceStubVtbl *) &_IActivationStageInfoStubVtbl,
    ( CInterfaceStubVtbl *) &_ITimeAndNoticeControlStubVtbl,
    ( CInterfaceStubVtbl *) &_IROTDataStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumContextPropsStubVtbl,
    ( CInterfaceStubVtbl *) &_IPipeByteStubVtbl,
    ( CInterfaceStubVtbl *) &_AsyncIPipeByteStubVtbl,
    ( CInterfaceStubVtbl *) &_IPipeLongStubVtbl,
    ( CInterfaceStubVtbl *) &_AsyncIPipeLongStubVtbl,
    ( CInterfaceStubVtbl *) &_IPipeDoubleStubVtbl,
    ( CInterfaceStubVtbl *) &_AsyncIPipeDoubleStubVtbl,
    ( CInterfaceStubVtbl *) &_IFillInfoStubVtbl,
    ( CInterfaceStubVtbl *) &_IDummyHICONIncluderStubVtbl,
    0
};

PCInterfaceName const _mega_InterfaceNamesList[] = 
{
    "IEnumUnknown",
    "IClassFactory",
    "IEnumString",
    "IEnumMoniker",
    "IEnumFORMATETC",
    "IEnumOLEVERB",
    "IEnumSTATDATA",
    "IThumbnailExtractor",
    "IPersistStream",
    "ILockBytes",
    "IPersistStorage",
    "IStorage",
    "IPersistFile",
    "IStream",
    "IPersist",
    "IEnumSTATSTG",
    "IViewObject",
    "IBindCtx",
    "IDataObject",
    "IMoniker",
    "IAdviseSink",
    "IRunningObjectTable",
    "IFillLockBytes",
    "IRootStorage",
    "IOleObject",
    "IOleInPlaceObject",
    "IOleWindow",
    "IOleInPlaceUIWindow",
    "IOleInPlaceFrame",
    "IOleInPlaceActiveObject",
    "IOleClientSite",
    "IOleInPlaceSite",
    "IParseDisplayName",
    "IOleContainer",
    "IOleItemContainer",
    "IOleLink",
    "IOleCache",
    "ISurrogate",
    "IDropTarget",
    "IAdviseSink2",
    "IUrlMon",
    "IRunnableObject",
    "IViewObject2",
    "IOleCache2",
    "IOleCacheControl",
    "IContinue",
    "ISynchronize",
    "ISequentialStream",
    "IRemUnknown",
    "ILocalSystemActivator",
    "IRundown",
    "IOplockStorage",
    "IInterfaceFromWindowProp",
    "ISCMLocalActivator",
    "IRemUnknownN",
    "IClassActivator",
    "IDLLHost",
    "IRemoteQI",
    "IRemUnknown2",
    "AsyncIAdviseSink",
    "AsyncIAdviseSink2",
    "IProcessInitControl",
    "IDocfileAsyncConnectionPoint",
    "IBlockingLock",
    "IConnectionPointContainer",
    "IEnumConnectionPoints",
    "IConnectionPoint",
    "IEnumConnections",
    "IDirectWriterLock",
    "ISystemActivator",
    "IProgressNotify",
    "IActivationAgentInfo",
    "IActivationStageInfo",
    "ITimeAndNoticeControl",
    "IROTData",
    "IEnumContextProps",
    "IPipeByte",
    "AsyncIPipeByte",
    "IPipeLong",
    "AsyncIPipeLong",
    "IPipeDouble",
    "AsyncIPipeDouble",
    "IFillInfo",
    "IDummyHICONIncluder",
    0
};


#define _mega_CHECK_IID(n)	IID_GENERIC_CHECK_IID( _mega, pIID, n)

int __stdcall _mega_IID_Lookup( const IID * pIID, int * pIndex )
{
    IID_BS_LOOKUP_SETUP

    IID_BS_LOOKUP_INITIAL_TEST( _mega, 84, 64 )
    IID_BS_LOOKUP_NEXT_TEST( _mega, 32 )
    IID_BS_LOOKUP_NEXT_TEST( _mega, 16 )
    IID_BS_LOOKUP_NEXT_TEST( _mega, 8 )
    IID_BS_LOOKUP_NEXT_TEST( _mega, 4 )
    IID_BS_LOOKUP_NEXT_TEST( _mega, 2 )
    IID_BS_LOOKUP_NEXT_TEST( _mega, 1 )
    IID_BS_LOOKUP_RETURN_RESULT( _mega, 84, *pIndex )
    
}

static const IID * _AsyncInterfaceTable[] = 
{
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) &IID_AsyncIAdviseSink,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) &IID_AsyncIAdviseSink2,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) -1,
    (IID*) -1,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0,
    (IID*) &IID_AsyncIPipeByte,
    (IID*) -1,
    (IID*) &IID_AsyncIPipeLong,
    (IID*) -1,
    (IID*) &IID_AsyncIPipeDouble,
    (IID*) -1,
    (IID*) 0,
    (IID*) 0,
    (IID*) 0
};

const ExtendedProxyFileInfo mega_ProxyFileInfo = 
{
    (PCInterfaceProxyVtblList *) & _mega_ProxyVtblList,
    (PCInterfaceStubVtblList *) & _mega_StubVtblList,
    (const PCInterfaceName * ) & _mega_InterfaceNamesList,
    0, // no delegation
    & _mega_IID_Lookup, 
    84,
    6,
    (const IID**) &_AsyncInterfaceTable[0], /* table of [async_uuid] interfaces */
    0, /* Filler1 */
    0, /* Filler2 */
    0  /* Filler3 */
};


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

