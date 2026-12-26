
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC server stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:04:58 2026
 */
/* Compiler settings for odeth.idl:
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
#include "rawodeth.h"

#define TYPE_FORMAT_STRING_SIZE   193                               
#define PROC_FORMAT_STRING_SIZE   85                                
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

/* Standard interface: __MIDL_itf_odeth_0000, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Standard interface: __MIDL_itf_odeth_0107, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Standard interface: IRundown, ver. 0.0,
   GUID={0x00000134,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


extern const MIDL_SERVER_INFO IRundown_ServerInfo;

extern RPC_DISPATCH_TABLE IRundown_DispatchTable;

static const RPC_SERVER_INTERFACE IRundown___RpcServerInterface =
    {
    sizeof(RPC_SERVER_INTERFACE),
    {{0x00000134,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}},{0,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    &IRundown_DispatchTable,
    0,
    0,
    0,
    &IRundown_ServerInfo,
    0x04000000
    };
RPC_IF_HANDLE _IRundown_ServerIfHandle = (RPC_IF_HANDLE)& IRundown___RpcServerInterface;

static const MIDL_STUB_DESC IRundown_StubDesc;

void __RPC_STUB
IRundown_DummyQueryInterfaceIOSCM(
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
                          &IRundown_StubDesc);
    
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
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[62] );
            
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
        
        _RetVal = _DummyQueryInterfaceIOSCM(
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
IRundown_DummyAddRefIOSCM(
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
                          &IRundown_StubDesc);
    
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
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[62] );
            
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
        
        _RetVal = _DummyAddRefIOSCM(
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
IRundown_DummyReleaseIOSCM(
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
                          &IRundown_StubDesc);
    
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
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[62] );
            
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
        
        _RetVal = _DummyReleaseIOSCM(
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
IRundown_DummyRemQuery(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t handle;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRundown_StubDesc);
    
    handle = _pRpcMessage->Handle;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[80] );
            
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
        
        _RetVal = _DummyRemQuery(handle);
        
        _StubMsg.BufferLength = 8;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRundown_DummyRemAddRef(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t handle;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRundown_StubDesc);
    
    handle = _pRpcMessage->Handle;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[80] );
            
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
        
        _RetVal = _DummyRemAddRef(handle);
        
        _StubMsg.BufferLength = 8;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRundown_DummyRemRelease(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t handle;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRundown_StubDesc);
    
    handle = _pRpcMessage->Handle;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[80] );
            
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
        
        _RetVal = _DummyRemRelease(handle);
        
        _StubMsg.BufferLength = 8;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRundown_DummyRemChangeRef(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t handle;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRundown_StubDesc);
    
    handle = _pRpcMessage->Handle;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[80] );
            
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
        
        _RetVal = _DummyRemChangeRef(handle);
        
        _StubMsg.BufferLength = 8;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRundown_DummyRemQueryInterface2(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t handle;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRundown_StubDesc);
    
    handle = _pRpcMessage->Handle;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[80] );
            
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
        
        _RetVal = _DummyRemQueryInterface2(handle);
        
        _StubMsg.BufferLength = 8;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IRundown_DummyDoCallBack(
    PRPC_MESSAGE _pRpcMessage )
{
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t handle;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IRundown_StubDesc);
    
    handle = _pRpcMessage->Handle;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[80] );
            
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
        
        _RetVal = _DummyDoCallBack(handle);
        
        _StubMsg.BufferLength = 8;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

static const EXPR_EVAL ExprEvalRoutines[];

#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
#endif

#if !(TARGET_IS_NT50_OR_LATER)
#error You need a Windows 2000 or later to run this stub because it uses these features:
#error   [async] attribute.
#error However, your C/C++ compilation flags indicate you intend to run this app on earlier systems.
#error This app will die there with the RPC_X_WRONG_STUB_VERSION error.
#endif


static const MIDL_PROC_FORMAT_STRING __MIDL_ProcFormatString =
    {
        0,
        {

	/* Procedure RawRundownOid */

			0x0,		/* 0 */
			0x68,		/* Old Flags:  comm or fault/decode */
/*  2 */	NdrFcLong( 0x0 ),	/* 0 */
/*  6 */	NdrFcShort( 0x9 ),	/* 9 */
/*  8 */	NdrFcShort( 0x24 ),	/* x86 Stack size/offset = 36 */
/* 10 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 12 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 14 */	NdrFcShort( 0x34 ),	/* 52 */
/* 16 */	NdrFcShort( 0x8 ),	/* 8 */
/* 18 */	0x87,		/* Oi2 Flags:  srv must size, clt must size, has return, has async handle */
			0x7,		/* 7 */

	/* Parameter rpc */

/* 20 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 22 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 24 */	NdrFcShort( 0x6a ),	/* Type Offset=106 */

	/* Parameter orpcthis */

/* 26 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 28 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 30 */	NdrFcShort( 0x8c ),	/* Type Offset=140 */

	/* Parameter localthis */

/* 32 */	NdrFcShort( 0x2113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=8 */
/* 34 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 36 */	NdrFcShort( 0x98 ),	/* Type Offset=152 */

	/* Parameter orpcthat */

/* 38 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 40 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 42 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter cOid */

/* 44 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 46 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 48 */	NdrFcShort( 0xac ),	/* Type Offset=172 */

	/* Parameter aOid */

/* 50 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 52 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 54 */	NdrFcShort( 0xb6 ),	/* Type Offset=182 */

	/* Parameter aRundownStatus */

/* 56 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 58 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 60 */	0x10,		/* FC_ERROR_STATUS_T */
			0x0,		/* 0 */

	/* Return value */

/* 62 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 64 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 66 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 68 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 70 */	NdrFcShort( 0x88 ),	/* Type Offset=136 */
/* 72 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 74 */	NdrFcShort( 0x94 ),	/* Type Offset=148 */
/* 76 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 78 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 80 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 82 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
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
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 174 */	NdrFcShort( 0x8 ),	/* 8 */
/* 176 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 178 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 180 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 182 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 184 */	NdrFcShort( 0x1 ),	/* 1 */
/* 186 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 188 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 190 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */

			0x0
        }
    };

static void __RPC_USER IRundown_ORPC_EXTENTExprEval_0000( PMIDL_STUB_MESSAGE pStubMsg )
{
    ORPC_EXTENT *pS	=	( ORPC_EXTENT * )(pStubMsg->StackTop - 20);
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->size + 7 & ~7 );
}

static void __RPC_USER IRundown_ORPC_EXTENT_ARRAYExprEval_0001( PMIDL_STUB_MESSAGE pStubMsg )
{
    ORPC_EXTENT_ARRAY *pS	=	( ORPC_EXTENT_ARRAY * )pStubMsg->StackTop;
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->size + 1 & ~1 );
}

static const EXPR_EVAL ExprEvalRoutines[] = 
    {
    IRundown_ORPC_EXTENTExprEval_0000
    ,IRundown_ORPC_EXTENT_ARRAYExprEval_0001
    };


static const unsigned short IRundown_FormatStringOffsetTable[] =
    {
    62,
    62,
    62,
    80,
    80,
    80,
    80,
    80,
    80,
    0
    };


static const MIDL_STUB_DESC IRundown_StubDesc = 
    {
    (void *)& IRundown___RpcServerInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    0,
    0,
    0,
    ExprEvalRoutines,
    0,
    __MIDL_TypeFormatString.Format,
    1, /* -error bounds_check flag */
    0x50000, /* Ndr library version */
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

static RPC_DISPATCH_FUNCTION IRundown_table[] =
    {
    IRundown_DummyQueryInterfaceIOSCM,
    IRundown_DummyAddRefIOSCM,
    IRundown_DummyReleaseIOSCM,
    IRundown_DummyRemQuery,
    IRundown_DummyRemAddRef,
    IRundown_DummyRemRelease,
    IRundown_DummyRemChangeRef,
    IRundown_DummyRemQueryInterface2,
    IRundown_DummyDoCallBack,
    NdrAsyncServerCall,
    0
    };
RPC_DISPATCH_TABLE IRundown_DispatchTable = 
    {
    10,
    IRundown_table
    };

static const SERVER_ROUTINE IRundown_ServerRoutineTable[] = 
    {
    (SERVER_ROUTINE)_DummyQueryInterfaceIOSCM,
    (SERVER_ROUTINE)_DummyAddRefIOSCM,
    (SERVER_ROUTINE)_DummyReleaseIOSCM,
    (SERVER_ROUTINE)_DummyRemQuery,
    (SERVER_ROUTINE)_DummyRemAddRef,
    (SERVER_ROUTINE)_DummyRemRelease,
    (SERVER_ROUTINE)_DummyRemChangeRef,
    (SERVER_ROUTINE)_DummyRemQueryInterface2,
    (SERVER_ROUTINE)_DummyDoCallBack,
    (SERVER_ROUTINE)_RawRundownOid
    };

static const MIDL_SERVER_INFO IRundown_ServerInfo = 
    {
    &IRundown_StubDesc,
    IRundown_ServerRoutineTable,
    __MIDL_ProcFormatString.Format,
    IRundown_FormatStringOffsetTable,
    0,
    0,
    0,
    0};


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

