
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC server stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:06:12 2026
 */
/* Compiler settings for forward.idl:
    Os, W1, Zp8, env=Win32 (32b run)
    protocol : dce , ms_ext, c_ext, oldnames
    error checks: allocation ref bounds_check enum stub_data 
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
//@@MIDL_FILE_HEADING(  )

#if !defined(_M_IA64) && !defined(_M_AMD64)
#include <string.h>
#include "rawforward.h"

#define TYPE_FORMAT_STRING_SIZE   429                               
#define PROC_FORMAT_STRING_SIZE   97                                
#define TRANSMIT_AS_TABLE_SIZE    0            
#define WIRE_MARSHAL_TABLE_SIZE   0            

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

/* Standard interface: __MIDL_itf_forward_0000, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Standard interface: IRemoteActivator, ver. 1.0,
   GUID={0x260613d0,0x1655,0x11d0,{0xaf,0x92,0x00,0xaa,0x00,0xb5,0x06,0x86}} */


extern RPC_DISPATCH_TABLE IRemoteActivator_DispatchTable;

static const RPC_SERVER_INTERFACE IRemoteActivator___RpcServerInterface =
    {
    sizeof(RPC_SERVER_INTERFACE),
    {{0x260613d0,0x1655,0x11d0,{0xaf,0x92,0x00,0xaa,0x00,0xb5,0x06,0x86}},{1,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    &IRemoteActivator_DispatchTable,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE _IRemoteActivator_ServerIfHandle = (RPC_IF_HANDLE)& IRemoteActivator___RpcServerInterface;

static const MIDL_STUB_DESC IRemoteActivator_StubDesc;

void __RPC_STUB
IRemoteActivator_DummyQueryInterfaceRemact(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    DWORD dummy;
    LOCALTHIS *localthis;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    localthis = 0;
    orpcthat = 0;
    dummy = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
                                       (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&localthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140],
                                       (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             dummy = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            if(_StubMsg.Buffer > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
            }
        RpcExcept( RPC_BAD_STUB_DATA_EXCEPTION_FILTER )
            {
            RpcRaiseException(RPC_X_BAD_STUB_DATA);
            }
        RpcEndExcept
        orpcthat = &_orpcthatM;
        orpcthat -> extensions = 0;
        
        _RetVal = _DummyQueryInterfaceRemact(
                                     rpc,
                                     orpcthis,
                                     localthis,
                                     orpcthat,
                                     dummy);
        
        _StubMsg.BufferLength = 8;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)orpcthis,
                        &__MIDL_TypeFormatString.Format[2] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)orpcthat,
                        &__MIDL_TypeFormatString.Format[148] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRemoteActivator_DummyAddRefRemact(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    DWORD dummy;
    LOCALTHIS *localthis;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    localthis = 0;
    orpcthat = 0;
    dummy = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
                                       (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&localthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140],
                                       (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             dummy = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            if(_StubMsg.Buffer > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
            }
        RpcExcept( RPC_BAD_STUB_DATA_EXCEPTION_FILTER )
            {
            RpcRaiseException(RPC_X_BAD_STUB_DATA);
            }
        RpcEndExcept
        orpcthat = &_orpcthatM;
        orpcthat -> extensions = 0;
        
        _RetVal = _DummyAddRefRemact(
                             rpc,
                             orpcthis,
                             localthis,
                             orpcthat,
                             dummy);
        
        _StubMsg.BufferLength = 8;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)orpcthis,
                        &__MIDL_TypeFormatString.Format[2] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)orpcthat,
                        &__MIDL_TypeFormatString.Format[148] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRemoteActivator_DummyReleaseRemact(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    DWORD dummy;
    LOCALTHIS *localthis;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    localthis = 0;
    orpcthat = 0;
    dummy = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
                                       (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&localthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140],
                                       (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             dummy = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            if(_StubMsg.Buffer > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
            }
        RpcExcept( RPC_BAD_STUB_DATA_EXCEPTION_FILTER )
            {
            RpcRaiseException(RPC_X_BAD_STUB_DATA);
            }
        RpcEndExcept
        orpcthat = &_orpcthatM;
        orpcthat -> extensions = 0;
        
        _RetVal = _DummyReleaseRemact(
                              rpc,
                              orpcthis,
                              localthis,
                              orpcthat,
                              dummy);
        
        _StubMsg.BufferLength = 8;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)orpcthis,
                        &__MIDL_TypeFormatString.Format[2] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)orpcthat,
                        &__MIDL_TypeFormatString.Format[148] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRemoteActivator_ActivateOnRemoteMachine(
    PRPC_MESSAGE _pRpcMessage )
{
    DWORD ClientImpLevel;
    const GUID *Clsid;
    DWORD Interfaces;
    DWORD Mode;
    DWORD _M10	=	0;
    HRESULT _M11	=	0;
    USHORT _M7	=	0;
    OXID _M8	=	0;
    DUALSTRINGARRAY *_M9;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    IPID _pipidRemUnknownM;
    LOCALTHIS *localthis;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    COAUTHINFO *pAuthInfo;
    DWORD *pAuthnHint;
    IID *pIIDs;
    MInterfacePointer *pObjectStorage;
    OXID *pOxid;
    USHORT *pProtseqId;
    HRESULT *pResults;
    HRESULT *phr;
    IPID *pipidRemUnknown;
    MInterfacePointer **ppInterfaceData;
    DUALSTRINGARRAY **ppdsaOxidBindings;
    WCHAR *pwszPathForServer;
    WCHAR *pwszServerName;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    localthis = 0;
    orpcthat = 0;
    Clsid = 0;
    pwszServerName = 0;
    pwszPathForServer = 0;
    pAuthInfo = 0;
    pObjectStorage = 0;
    ClientImpLevel = 0;
    Mode = 0;
    Interfaces = 0;
    pIIDs = 0;
    pProtseqId = 0;
    pOxid = 0;
    ppdsaOxidBindings = 0;
    pipidRemUnknown = 0;
    pAuthnHint = 0;
    phr = 0;
    ppInterfaceData = 0;
    pResults = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[18] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
                                       (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&localthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140],
                                       (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&Clsid,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[20],
                                       (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszServerName,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[176],
                                  (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszPathForServer,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[176],
                                  (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pAuthInfo,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[180],
                                  (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pObjectStorage,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[296],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             ClientImpLevel = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             Mode = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             Interfaces = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pIIDs,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[318],
                                  (unsigned char)0 );
            
            if(_StubMsg.Buffer > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
            }
        RpcExcept( RPC_BAD_STUB_DATA_EXCEPTION_FILTER )
            {
            RpcRaiseException(RPC_X_BAD_STUB_DATA);
            }
        RpcEndExcept
        orpcthat = &_orpcthatM;
        orpcthat -> extensions = 0;
        pProtseqId = &_M7;
        pOxid = &_M8;
        ppdsaOxidBindings = &_M9;
        _M9 = 0;
        pipidRemUnknown = &_pipidRemUnknownM;
        pAuthnHint = &_M10;
        phr = &_M11;
        ppInterfaceData = NdrAllocate(&_StubMsg,Interfaces * 4);
        pResults = NdrAllocate(&_StubMsg,Interfaces * 4);
        
        _RetVal = _ActivateOnRemoteMachine(
                                   rpc,
                                   orpcthis,
                                   localthis,
                                   orpcthat,
                                   Clsid,
                                   pwszServerName,
                                   pwszPathForServer,
                                   pAuthInfo,
                                   pObjectStorage,
                                   ClientImpLevel,
                                   Mode,
                                   Interfaces,
                                   pIIDs,
                                   pProtseqId,
                                   pOxid,
                                   ppdsaOxidBindings,
                                   pipidRemUnknown,
                                   pAuthnHint,
                                   phr,
                                   ppInterfaceData,
                                   pResults);
        
        _StubMsg.BufferLength = 194;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaOxidBindings,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[344] );
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                      (unsigned char *)ppInterfaceData,
                                      (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[384] );
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                      (unsigned char *)pResults,
                                      (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[418] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
        { *( USHORT *  )_StubMsg.Buffer = *pProtseqId; _StubMsg.Buffer += sizeof(*( USHORT *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( OXID *  )_StubMsg.Buffer = *pOxid; _StubMsg.Buffer += sizeof(*( OXID *  )0); }
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaOxidBindings,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[344] );
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)pipidRemUnknown,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[20] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pAuthnHint; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = *phr; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                    (unsigned char *)ppInterfaceData,
                                    (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[384] );
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                    (unsigned char *)pResults,
                                    (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[418] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)orpcthis,
                        &__MIDL_TypeFormatString.Format[2] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)orpcthat,
                        &__MIDL_TypeFormatString.Format[148] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)pAuthInfo,
                        &__MIDL_TypeFormatString.Format[180] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaOxidBindings,
                        &__MIDL_TypeFormatString.Format[344] );
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppInterfaceData,
                        &__MIDL_TypeFormatString.Format[380] );
        
        if ( pResults )
            _StubMsg.pfnFree( pResults );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

static const EXPR_EVAL ExprEvalRoutines[];

#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
#endif

static const MIDL_PROC_FORMAT_STRING __MIDL_ProcFormatString =
    {
        0,
        {
			0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/*  2 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/*  4 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/*  6 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/*  8 */	NdrFcShort( 0x88 ),	/* Type Offset=136 */
/* 10 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 12 */	NdrFcShort( 0x94 ),	/* Type Offset=148 */
/* 14 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 16 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 18 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 20 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 22 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 24 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 26 */	NdrFcShort( 0x88 ),	/* Type Offset=136 */
/* 28 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 30 */	NdrFcShort( 0x94 ),	/* Type Offset=148 */
/* 32 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 34 */	NdrFcShort( 0xac ),	/* Type Offset=172 */
/* 36 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 38 */	NdrFcShort( 0xb0 ),	/* Type Offset=176 */
/* 40 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 42 */	NdrFcShort( 0xb0 ),	/* Type Offset=176 */
/* 44 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 46 */	NdrFcShort( 0xb4 ),	/* Type Offset=180 */
/* 48 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 50 */	NdrFcShort( 0x128 ),	/* Type Offset=296 */
/* 52 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 54 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 56 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 58 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 60 */	NdrFcShort( 0x13e ),	/* Type Offset=318 */
/* 62 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 64 */	NdrFcShort( 0x150 ),	/* Type Offset=336 */
/* 66 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 68 */	NdrFcShort( 0x154 ),	/* Type Offset=340 */
/* 70 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 72 */	NdrFcShort( 0x158 ),	/* Type Offset=344 */
/* 74 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 76 */	NdrFcShort( 0x174 ),	/* Type Offset=372 */
/* 78 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 80 */	NdrFcShort( 0x178 ),	/* Type Offset=376 */
/* 82 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 84 */	NdrFcShort( 0x178 ),	/* Type Offset=376 */
/* 86 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 88 */	NdrFcShort( 0x17c ),	/* Type Offset=380 */
/* 90 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 92 */	NdrFcShort( 0x19e ),	/* Type Offset=414 */
/* 94 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */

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
/*  4 */	NdrFcShort( 0x66 ),	/* Offset= 102 (106) */
/*  6 */	
			0x15,		/* FC_STRUCT */
			0x1,		/* 1 */
/*  8 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 12 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 14 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/* 16 */	NdrFcShort( 0x8 ),	/* 8 */
/* 18 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 20 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 22 */	NdrFcShort( 0x10 ),	/* 16 */
/* 24 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 26 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 28 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (14) */
			0x5b,		/* FC_END */
/* 32 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 34 */	NdrFcShort( 0x1 ),	/* 1 */
/* 36 */	0x0,		/* Corr desc:  */
			0x59,		/* FC_CALLBACK */
/* 38 */	NdrFcShort( 0x0 ),	/* 0 */
/* 40 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 42 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 44 */	NdrFcShort( 0x14 ),	/* 20 */
/* 46 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (32) */
/* 48 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 50 */	NdrFcShort( 0xffffffe2 ),	/* Offset= -30 (20) */
/* 52 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 54 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 56 */	NdrFcShort( 0x4 ),	/* 4 */
/* 58 */	0x10,		/* Corr desc:  field pointer,  */
			0x59,		/* FC_CALLBACK */
/* 60 */	NdrFcShort( 0x1 ),	/* 1 */
/* 62 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 64 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 66 */	NdrFcShort( 0x4 ),	/* 4 */
/* 68 */	NdrFcShort( 0x0 ),	/* 0 */
/* 70 */	NdrFcShort( 0x1 ),	/* 1 */
/* 72 */	NdrFcShort( 0x0 ),	/* 0 */
/* 74 */	NdrFcShort( 0x0 ),	/* 0 */
/* 76 */	0x12, 0x0,	/* FC_UP */
/* 78 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (42) */
/* 80 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 82 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 84 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 86 */	NdrFcShort( 0xc ),	/* 12 */
/* 88 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 90 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 92 */	NdrFcShort( 0x8 ),	/* 8 */
/* 94 */	NdrFcShort( 0x8 ),	/* 8 */
/* 96 */	0x12, 0x0,	/* FC_UP */
/* 98 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (54) */
/* 100 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 102 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 104 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 106 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 108 */	NdrFcShort( 0x20 ),	/* 32 */
/* 110 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 112 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 114 */	NdrFcShort( 0x1c ),	/* 28 */
/* 116 */	NdrFcShort( 0x1c ),	/* 28 */
/* 118 */	0x12, 0x0,	/* FC_UP */
/* 120 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (84) */
/* 122 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 124 */	0x0,		/* 0 */
			NdrFcShort( 0xffffff89 ),	/* Offset= -119 (6) */
			0x8,		/* FC_LONG */
/* 128 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 130 */	0x0,		/* 0 */
			NdrFcShort( 0xffffff91 ),	/* Offset= -111 (20) */
			0x8,		/* FC_LONG */
/* 134 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 136 */	
			0x11, 0x0,	/* FC_RP */
/* 138 */	NdrFcShort( 0x2 ),	/* Offset= 2 (140) */
/* 140 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 142 */	NdrFcShort( 0x8 ),	/* 8 */
/* 144 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 146 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 148 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 150 */	NdrFcShort( 0x2 ),	/* Offset= 2 (152) */
/* 152 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 154 */	NdrFcShort( 0x8 ),	/* 8 */
/* 156 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 158 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 160 */	NdrFcShort( 0x4 ),	/* 4 */
/* 162 */	NdrFcShort( 0x4 ),	/* 4 */
/* 164 */	0x12, 0x0,	/* FC_UP */
/* 166 */	NdrFcShort( 0xffffffae ),	/* Offset= -82 (84) */
/* 168 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 170 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 172 */	
			0x11, 0x0,	/* FC_RP */
/* 174 */	NdrFcShort( 0xffffff66 ),	/* Offset= -154 (20) */
/* 176 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 178 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 180 */	
			0x12, 0x0,	/* FC_UP */
/* 182 */	NdrFcShort( 0x4e ),	/* Offset= 78 (260) */
/* 184 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 186 */	NdrFcShort( 0x2 ),	/* 2 */
/* 188 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 190 */	NdrFcShort( 0x4 ),	/* 4 */
/* 192 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 194 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 196 */	NdrFcShort( 0x2 ),	/* 2 */
/* 198 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 200 */	NdrFcShort( 0xc ),	/* 12 */
/* 202 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 204 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 206 */	NdrFcShort( 0x2 ),	/* 2 */
/* 208 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 210 */	NdrFcShort( 0x14 ),	/* 20 */
/* 212 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 214 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 216 */	NdrFcShort( 0x1c ),	/* 28 */
/* 218 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 220 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 222 */	NdrFcShort( 0x0 ),	/* 0 */
/* 224 */	NdrFcShort( 0x0 ),	/* 0 */
/* 226 */	0x12, 0x0,	/* FC_UP */
/* 228 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (184) */
/* 230 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 232 */	NdrFcShort( 0x8 ),	/* 8 */
/* 234 */	NdrFcShort( 0x8 ),	/* 8 */
/* 236 */	0x12, 0x0,	/* FC_UP */
/* 238 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (194) */
/* 240 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 242 */	NdrFcShort( 0x10 ),	/* 16 */
/* 244 */	NdrFcShort( 0x10 ),	/* 16 */
/* 246 */	0x12, 0x0,	/* FC_UP */
/* 248 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (204) */
/* 250 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 252 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 254 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 256 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 258 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 260 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 262 */	NdrFcShort( 0x1c ),	/* 28 */
/* 264 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 266 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 268 */	NdrFcShort( 0x8 ),	/* 8 */
/* 270 */	NdrFcShort( 0x8 ),	/* 8 */
/* 272 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 274 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 276 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 278 */	NdrFcShort( 0x14 ),	/* 20 */
/* 280 */	NdrFcShort( 0x14 ),	/* 20 */
/* 282 */	0x12, 0x0,	/* FC_UP */
/* 284 */	NdrFcShort( 0xffffffba ),	/* Offset= -70 (214) */
/* 286 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 288 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 290 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 292 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 294 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 296 */	
			0x12, 0x0,	/* FC_UP */
/* 298 */	NdrFcShort( 0xc ),	/* Offset= 12 (310) */
/* 300 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 302 */	NdrFcShort( 0x1 ),	/* 1 */
/* 304 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 306 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 308 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 310 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 312 */	NdrFcShort( 0x4 ),	/* 4 */
/* 314 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (300) */
/* 316 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 318 */	
			0x12, 0x0,	/* FC_UP */
/* 320 */	NdrFcShort( 0x2 ),	/* Offset= 2 (322) */
/* 322 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 324 */	NdrFcShort( 0x10 ),	/* 16 */
/* 326 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 328 */	NdrFcShort( 0x2c ),	/* x86 Stack size/offset = 44 */
/* 330 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 332 */	NdrFcShort( 0xfffffec8 ),	/* Offset= -312 (20) */
/* 334 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 336 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 338 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 340 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 342 */	0xb,		/* FC_HYPER */
			0x5c,		/* FC_PAD */
/* 344 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 346 */	NdrFcShort( 0x2 ),	/* Offset= 2 (348) */
/* 348 */	
			0x12, 0x0,	/* FC_UP */
/* 350 */	NdrFcShort( 0xc ),	/* Offset= 12 (362) */
/* 352 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 354 */	NdrFcShort( 0x2 ),	/* 2 */
/* 356 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 358 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 360 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 362 */	
			0x17,		/* FC_CSTRUCT */
			0x1,		/* 1 */
/* 364 */	NdrFcShort( 0x4 ),	/* 4 */
/* 366 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (352) */
/* 368 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 370 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 372 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 374 */	NdrFcShort( 0xfffffe9e ),	/* Offset= -354 (20) */
/* 376 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 378 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 380 */	
			0x11, 0x0,	/* FC_RP */
/* 382 */	NdrFcShort( 0x2 ),	/* Offset= 2 (384) */
/* 384 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 386 */	NdrFcShort( 0x4 ),	/* 4 */
/* 388 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 390 */	NdrFcShort( 0x2c ),	/* x86 Stack size/offset = 44 */
/* 392 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 394 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 396 */	NdrFcShort( 0x4 ),	/* 4 */
/* 398 */	NdrFcShort( 0x0 ),	/* 0 */
/* 400 */	NdrFcShort( 0x1 ),	/* 1 */
/* 402 */	NdrFcShort( 0x0 ),	/* 0 */
/* 404 */	NdrFcShort( 0x0 ),	/* 0 */
/* 406 */	0x12, 0x0,	/* FC_UP */
/* 408 */	NdrFcShort( 0xffffff9e ),	/* Offset= -98 (310) */
/* 410 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 412 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 414 */	
			0x11, 0x0,	/* FC_RP */
/* 416 */	NdrFcShort( 0x2 ),	/* Offset= 2 (418) */
/* 418 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 420 */	NdrFcShort( 0x4 ),	/* 4 */
/* 422 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 424 */	NdrFcShort( 0x2c ),	/* x86 Stack size/offset = 44 */
/* 426 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */

			0x0
        }
    };

static void __RPC_USER IRemoteActivator_ORPC_EXTENTExprEval_0000( PMIDL_STUB_MESSAGE pStubMsg )
{
    ORPC_EXTENT *pS	=	( ORPC_EXTENT * )(pStubMsg->StackTop - 20);
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->size + 7 & ~7 );
}

static void __RPC_USER IRemoteActivator_ORPC_EXTENT_ARRAYExprEval_0001( PMIDL_STUB_MESSAGE pStubMsg )
{
    ORPC_EXTENT_ARRAY *pS	=	( ORPC_EXTENT_ARRAY * )pStubMsg->StackTop;
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->size + 1 & ~1 );
}

static const EXPR_EVAL ExprEvalRoutines[] = 
    {
    IRemoteActivator_ORPC_EXTENTExprEval_0000
    ,IRemoteActivator_ORPC_EXTENT_ARRAYExprEval_0001
    };


static const unsigned short IRemoteActivator_FormatStringOffsetTable[] =
    {
    0,
    0,
    0,
    18
    };


static const MIDL_STUB_DESC IRemoteActivator_StubDesc = 
    {
    (void *)& IRemoteActivator___RpcServerInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    0,
    0,
    0,
    ExprEvalRoutines,
    0,
    __MIDL_TypeFormatString.Format,
    1, /* -error bounds_check flag */
    0x10001, /* Ndr library version */
    0,
    0x600015b, /* MIDL Version 6.0.347 */
    0,
    0,
    0,  /* notify & notify_flag routine table */
    0x1, /* MIDL flag */
    0, /* cs routines */
    0,   /* proxy/server info */
    0   /* Reserved5 */
    };

static RPC_DISPATCH_FUNCTION IRemoteActivator_table[] =
    {
    IRemoteActivator_DummyQueryInterfaceRemact,
    IRemoteActivator_DummyAddRefRemact,
    IRemoteActivator_DummyReleaseRemact,
    IRemoteActivator_ActivateOnRemoteMachine,
    0
    };
RPC_DISPATCH_TABLE IRemoteActivator_DispatchTable = 
    {
    4,
    IRemoteActivator_table
    };


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

