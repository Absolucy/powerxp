
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC server stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:03:45 2026
 */
/* Compiler settings for remact.idl:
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
#include "remact.h"

#define TYPE_FORMAT_STRING_SIZE   315                               
#define PROC_FORMAT_STRING_SIZE   131                               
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

/* Standard interface: IActivation, ver. 0.0,
   GUID={0x4d9f4ab8,0x7d1c,0x11cf,{0x86,0x1e,0x00,0x20,0xaf,0x6e,0x7c,0x57}} */


extern RPC_DISPATCH_TABLE IActivation_DispatchTable;

static const RPC_SERVER_INTERFACE IActivation___RpcServerInterface =
    {
    sizeof(RPC_SERVER_INTERFACE),
    {{0x4d9f4ab8,0x7d1c,0x11cf,{0x86,0x1e,0x00,0x20,0xaf,0x6e,0x7c,0x57}},{0,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    &IActivation_DispatchTable,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE _IActivation_ServerIfHandle = (RPC_IF_HANDLE)& IActivation___RpcServerInterface;

static const MIDL_STUB_DESC IActivation_StubDesc;

void __RPC_STUB
IActivation_RemoteActivation(
    PRPC_MESSAGE _pRpcMessage )
{
    DWORD ClientImpLevel;
    GUID *Clsid;
    DWORD Interfaces;
    DWORD Mode;
    ORPCTHAT *ORPCthat;
    ORPCTHIS *ORPCthis;
    OXID _M6	=	0;
    DUALSTRINGARRAY *_M7;
    DWORD _M8	=	0;
    HRESULT _M9	=	0;
    ORPCTHAT _ORPCthatM;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    COMVERSION _pServerVersionM;
    IPID _pipidRemUnknownM;
    unsigned short ( *aRequestedProtseqs )[  ];
    unsigned short cRequestedProtseqs;
    handle_t hRpc;
    DWORD *pAuthnHint;
    IID *pIIDs;
    MInterfacePointer *pObjectStorage;
    OXID *pOxid;
    HRESULT *pResults;
    COMVERSION *pServerVersion;
    HRESULT *phr;
    IPID *pipidRemUnknown;
    MInterfacePointer **ppInterfaceData;
    DUALSTRINGARRAY **ppdsaOxidBindings;
    WCHAR *pwszObjectName;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IActivation_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    ORPCthis = 0;
    ORPCthat = 0;
    Clsid = 0;
    pwszObjectName = 0;
    pObjectStorage = 0;
    ClientImpLevel = 0;
    Mode = 0;
    Interfaces = 0;
    pIIDs = 0;
    cRequestedProtseqs = 0;
    aRequestedProtseqs = 0;
    pOxid = 0;
    ppdsaOxidBindings = 0;
    pipidRemUnknown = 0;
    pAuthnHint = 0;
    pServerVersion = 0;
    phr = 0;
    ppInterfaceData = 0;
    pResults = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&ORPCthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
                                       (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&Clsid,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[20],
                                       (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszObjectName,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[164],
                                  (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pObjectStorage,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[168],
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
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[190],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
            
            if(_StubMsg.Buffer + 2 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cRequestedProtseqs = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aRequestedProtseqs,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[208],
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
        ORPCthat = &_ORPCthatM;
        ORPCthat -> extensions = 0;
        pOxid = &_M6;
        ppdsaOxidBindings = &_M7;
        _M7 = 0;
        pipidRemUnknown = &_pipidRemUnknownM;
        pAuthnHint = &_M8;
        pServerVersion = &_pServerVersionM;
        phr = &_M9;
        ppInterfaceData = NdrAllocate(&_StubMsg,Interfaces * 4);
        pResults = NdrAllocate(&_StubMsg,Interfaces * 4);
        
        _RetVal = _RemoteActivation(
                            hRpc,
                            ORPCthis,
                            ORPCthat,
                            Clsid,
                            pwszObjectName,
                            pObjectStorage,
                            ClientImpLevel,
                            Mode,
                            Interfaces,
                            pIIDs,
                            cRequestedProtseqs,
                            *aRequestedProtseqs,
                            pOxid,
                            ppdsaOxidBindings,
                            pipidRemUnknown,
                            pAuthnHint,
                            pServerVersion,
                            phr,
                            ppInterfaceData,
                            pResults);
        
        _StubMsg.BufferLength = 208;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)ORPCthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaOxidBindings,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[222] );
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                      (unsigned char *)ppInterfaceData,
                                      (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[266] );
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                      (unsigned char *)pResults,
                                      (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[300] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)ORPCthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( OXID *  )_StubMsg.Buffer = *pOxid; _StubMsg.Buffer += sizeof(*( OXID *  )0); }
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaOxidBindings,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[222] );
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)pipidRemUnknown,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[20] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pAuthnHint; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)pServerVersion,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[6] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = *phr; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                    (unsigned char *)ppInterfaceData,
                                    (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[266] );
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                    (unsigned char *)pResults,
                                    (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[300] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ORPCthis,
                        &__MIDL_TypeFormatString.Format[2] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ORPCthat,
                        &__MIDL_TypeFormatString.Format[136] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaOxidBindings,
                        &__MIDL_TypeFormatString.Format[222] );
        
        _StubMsg.MaxCount = ( unsigned long  )Interfaces;
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppInterfaceData,
                        &__MIDL_TypeFormatString.Format[262] );
        
        if ( pResults )
            _StubMsg.pfnFree( pResults );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}


/* Standard interface: IRemoteSCMActivator, ver. 0.0,
   GUID={0x000001A0,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


extern RPC_DISPATCH_TABLE IRemoteSCMActivator_DispatchTable;

static const RPC_SERVER_INTERFACE IRemoteSCMActivator___RpcServerInterface =
    {
    sizeof(RPC_SERVER_INTERFACE),
    {{0x000001A0,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}},{0,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    &IRemoteSCMActivator_DispatchTable,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE _IRemoteSCMActivator_ServerIfHandle = (RPC_IF_HANDLE)& IRemoteSCMActivator___RpcServerInterface;

static const MIDL_STUB_DESC IRemoteSCMActivator_StubDesc;

void __RPC_STUB
IRemoteSCMActivator_DummyQueryInterfaceIRemoteSCMActivator(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    DWORD dummy;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteSCMActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    orpcthat = 0;
    dummy = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[72] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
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
        
        _RetVal = _DummyQueryInterfaceIRemoteSCMActivator(
                                                  rpc,
                                                  orpcthis,
                                                  orpcthat,
                                                  dummy);
        
        _StubMsg.BufferLength = 8;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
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
                        &__MIDL_TypeFormatString.Format[136] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRemoteSCMActivator_DummyAddRefIRemoteSCMActivator(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    DWORD dummy;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteSCMActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    orpcthat = 0;
    dummy = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[72] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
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
        
        _RetVal = _DummyAddRefIRemoteSCMActivator(
                                          rpc,
                                          orpcthis,
                                          orpcthat,
                                          dummy);
        
        _StubMsg.BufferLength = 8;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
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
                        &__MIDL_TypeFormatString.Format[136] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRemoteSCMActivator_DummyReleaseIRemoteSCMActivator(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    DWORD dummy;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteSCMActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    orpcthat = 0;
    dummy = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[72] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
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
        
        _RetVal = _DummyReleaseIRemoteSCMActivator(
                                           rpc,
                                           orpcthis,
                                           orpcthat,
                                           dummy);
        
        _StubMsg.BufferLength = 8;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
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
                        &__MIDL_TypeFormatString.Format[136] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRemoteSCMActivator_RemoteGetClassObject(
    PRPC_MESSAGE _pRpcMessage )
{
    MInterfacePointer *_M10;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    MInterfacePointer *pActProperties;
    MInterfacePointer **ppActProperties;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteSCMActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    orpcthat = 0;
    pActProperties = 0;
    ppActProperties = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[86] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
                                       (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pActProperties,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[168],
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
        ppActProperties = &_M10;
        _M10 = 0;
        
        _RetVal = _RemoteGetClassObject(
                                rpc,
                                orpcthis,
                                orpcthat,
                                pActProperties,
                                ppActProperties);
        
        _StubMsg.BufferLength = 8;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppActProperties,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[310] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppActProperties,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[310] );
        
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
                        &__MIDL_TypeFormatString.Format[136] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppActProperties,
                        &__MIDL_TypeFormatString.Format[310] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRemoteSCMActivator_RemoteCreateInstance(
    PRPC_MESSAGE _pRpcMessage )
{
    MInterfacePointer *_M11;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    ORPCTHAT _orpcthatM;
    ORPCTHAT *orpcthat;
    ORPCTHIS *orpcthis;
    MInterfacePointer *pActProperties;
    MInterfacePointer *pUnkOuter;
    MInterfacePointer **ppActProperties;
    handle_t rpc;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRemoteSCMActivator_StubDesc);
    
    rpc = _pRpcMessage->Handle;
    orpcthis = 0;
    orpcthat = 0;
    pUnkOuter = 0;
    pActProperties = 0;
    ppActProperties = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[106] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&orpcthis,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106],
                                       (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pUnkOuter,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[168],
                                  (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pActProperties,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[168],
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
        ppActProperties = &_M11;
        _M11 = 0;
        
        _RetVal = _RemoteCreateInstance(
                                rpc,
                                orpcthis,
                                orpcthat,
                                pUnkOuter,
                                pActProperties,
                                ppActProperties);
        
        _StubMsg.BufferLength = 8;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)orpcthat,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppActProperties,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[310] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)orpcthat,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[140] );
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppActProperties,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[310] );
        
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
                        &__MIDL_TypeFormatString.Format[136] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppActProperties,
                        &__MIDL_TypeFormatString.Format[310] );
        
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
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/*  8 */	NdrFcShort( 0x88 ),	/* Type Offset=136 */
/* 10 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 12 */	NdrFcShort( 0xa0 ),	/* Type Offset=160 */
/* 14 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 16 */	NdrFcShort( 0xa4 ),	/* Type Offset=164 */
/* 18 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 20 */	NdrFcShort( 0xa8 ),	/* Type Offset=168 */
/* 22 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 24 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 26 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 28 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 30 */	NdrFcShort( 0xbe ),	/* Type Offset=190 */
/* 32 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x6,		/* FC_SHORT */
/* 34 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 36 */	NdrFcShort( 0xd0 ),	/* Type Offset=208 */
/* 38 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 40 */	NdrFcShort( 0xda ),	/* Type Offset=218 */
/* 42 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 44 */	NdrFcShort( 0xde ),	/* Type Offset=222 */
/* 46 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 48 */	NdrFcShort( 0xfa ),	/* Type Offset=250 */
/* 50 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 52 */	NdrFcShort( 0xfe ),	/* Type Offset=254 */
/* 54 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 56 */	NdrFcShort( 0x102 ),	/* Type Offset=258 */
/* 58 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 60 */	NdrFcShort( 0xfe ),	/* Type Offset=254 */
/* 62 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 64 */	NdrFcShort( 0x106 ),	/* Type Offset=262 */
/* 66 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 68 */	NdrFcShort( 0x128 ),	/* Type Offset=296 */
/* 70 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 72 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 74 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 76 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 78 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 80 */	NdrFcShort( 0x88 ),	/* Type Offset=136 */
/* 82 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 84 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 86 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 88 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 90 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 92 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 94 */	NdrFcShort( 0x88 ),	/* Type Offset=136 */
/* 96 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 98 */	NdrFcShort( 0xa8 ),	/* Type Offset=168 */
/* 100 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 102 */	NdrFcShort( 0x136 ),	/* Type Offset=310 */
/* 104 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 106 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 108 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 110 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 112 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 114 */	NdrFcShort( 0x88 ),	/* Type Offset=136 */
/* 116 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 118 */	NdrFcShort( 0xa8 ),	/* Type Offset=168 */
/* 120 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 122 */	NdrFcShort( 0xa8 ),	/* Type Offset=168 */
/* 124 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 126 */	NdrFcShort( 0x136 ),	/* Type Offset=310 */
/* 128 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */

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
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 138 */	NdrFcShort( 0x2 ),	/* Offset= 2 (140) */
/* 140 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 142 */	NdrFcShort( 0x8 ),	/* 8 */
/* 144 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 146 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 148 */	NdrFcShort( 0x4 ),	/* 4 */
/* 150 */	NdrFcShort( 0x4 ),	/* 4 */
/* 152 */	0x12, 0x0,	/* FC_UP */
/* 154 */	NdrFcShort( 0xffffffba ),	/* Offset= -70 (84) */
/* 156 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 158 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 160 */	
			0x11, 0x0,	/* FC_RP */
/* 162 */	NdrFcShort( 0xffffff72 ),	/* Offset= -142 (20) */
/* 164 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 166 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 168 */	
			0x12, 0x0,	/* FC_UP */
/* 170 */	NdrFcShort( 0xc ),	/* Offset= 12 (182) */
/* 172 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 174 */	NdrFcShort( 0x1 ),	/* 1 */
/* 176 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 178 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 180 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 182 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 184 */	NdrFcShort( 0x4 ),	/* 4 */
/* 186 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (172) */
/* 188 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 190 */	
			0x12, 0x0,	/* FC_UP */
/* 192 */	NdrFcShort( 0x2 ),	/* Offset= 2 (194) */
/* 194 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 196 */	NdrFcShort( 0x10 ),	/* 16 */
/* 198 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 200 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 202 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 204 */	NdrFcShort( 0xffffff48 ),	/* Offset= -184 (20) */
/* 206 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 208 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 210 */	NdrFcShort( 0x2 ),	/* 2 */
/* 212 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 214 */	NdrFcShort( 0x28 ),	/* x86 Stack size/offset = 40 */
/* 216 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 218 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 220 */	0xb,		/* FC_HYPER */
			0x5c,		/* FC_PAD */
/* 222 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 224 */	NdrFcShort( 0x2 ),	/* Offset= 2 (226) */
/* 226 */	
			0x12, 0x0,	/* FC_UP */
/* 228 */	NdrFcShort( 0xc ),	/* Offset= 12 (240) */
/* 230 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 232 */	NdrFcShort( 0x2 ),	/* 2 */
/* 234 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 236 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 238 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 240 */	
			0x17,		/* FC_CSTRUCT */
			0x1,		/* 1 */
/* 242 */	NdrFcShort( 0x4 ),	/* 4 */
/* 244 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (230) */
/* 246 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 248 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 250 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 252 */	NdrFcShort( 0xffffff18 ),	/* Offset= -232 (20) */
/* 254 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 256 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 258 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 260 */	NdrFcShort( 0xffffff02 ),	/* Offset= -254 (6) */
/* 262 */	
			0x11, 0x0,	/* FC_RP */
/* 264 */	NdrFcShort( 0x2 ),	/* Offset= 2 (266) */
/* 266 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 268 */	NdrFcShort( 0x4 ),	/* 4 */
/* 270 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 272 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 274 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 276 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 278 */	NdrFcShort( 0x4 ),	/* 4 */
/* 280 */	NdrFcShort( 0x0 ),	/* 0 */
/* 282 */	NdrFcShort( 0x1 ),	/* 1 */
/* 284 */	NdrFcShort( 0x0 ),	/* 0 */
/* 286 */	NdrFcShort( 0x0 ),	/* 0 */
/* 288 */	0x12, 0x0,	/* FC_UP */
/* 290 */	NdrFcShort( 0xffffff94 ),	/* Offset= -108 (182) */
/* 292 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 294 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 296 */	
			0x11, 0x0,	/* FC_RP */
/* 298 */	NdrFcShort( 0x2 ),	/* Offset= 2 (300) */
/* 300 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 302 */	NdrFcShort( 0x4 ),	/* 4 */
/* 304 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 306 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 308 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 310 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 312 */	NdrFcShort( 0xffffff70 ),	/* Offset= -144 (168) */

			0x0
        }
    };

static void __RPC_USER IActivation_ORPC_EXTENTExprEval_0000( PMIDL_STUB_MESSAGE pStubMsg )
{
    ORPC_EXTENT *pS	=	( ORPC_EXTENT * )(pStubMsg->StackTop - 20);
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->size + 7 & ~7 );
}

static void __RPC_USER IActivation_ORPC_EXTENT_ARRAYExprEval_0001( PMIDL_STUB_MESSAGE pStubMsg )
{
    ORPC_EXTENT_ARRAY *pS	=	( ORPC_EXTENT_ARRAY * )pStubMsg->StackTop;
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->size + 1 & ~1 );
}

static const EXPR_EVAL ExprEvalRoutines[] = 
    {
    IActivation_ORPC_EXTENTExprEval_0000
    ,IActivation_ORPC_EXTENT_ARRAYExprEval_0001
    };


static const unsigned short IActivation_FormatStringOffsetTable[] =
    {
    0
    };


static const MIDL_STUB_DESC IActivation_StubDesc = 
    {
    (void *)& IActivation___RpcServerInterface,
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

static RPC_DISPATCH_FUNCTION IActivation_table[] =
    {
    IActivation_RemoteActivation,
    0
    };
RPC_DISPATCH_TABLE IActivation_DispatchTable = 
    {
    1,
    IActivation_table
    };

static const unsigned short IRemoteSCMActivator_FormatStringOffsetTable[] =
    {
    72,
    72,
    72,
    86,
    106
    };


static const MIDL_STUB_DESC IRemoteSCMActivator_StubDesc = 
    {
    (void *)& IRemoteSCMActivator___RpcServerInterface,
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

static RPC_DISPATCH_FUNCTION IRemoteSCMActivator_table[] =
    {
    IRemoteSCMActivator_DummyQueryInterfaceIRemoteSCMActivator,
    IRemoteSCMActivator_DummyAddRefIRemoteSCMActivator,
    IRemoteSCMActivator_DummyReleaseIRemoteSCMActivator,
    IRemoteSCMActivator_RemoteGetClassObject,
    IRemoteSCMActivator_RemoteCreateInstance,
    0
    };
RPC_DISPATCH_TABLE IRemoteSCMActivator_DispatchTable = 
    {
    5,
    IRemoteSCMActivator_table
    };


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

