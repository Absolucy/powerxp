
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC server stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:05:03 2026
 */
/* Compiler settings for irot.idl:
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
#include "irot.h"

#define TYPE_FORMAT_STRING_SIZE   157                               
#define PROC_FORMAT_STRING_SIZE   175                               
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

/* Standard interface: IROT, ver. 0.2,
   GUID={0xB9E79E60,0x3D52,0x11CE,{0xAA,0xA1,0x00,0x00,0x69,0x01,0x29,0x3F}} */


extern RPC_DISPATCH_TABLE IROT_DispatchTable;

static const RPC_SERVER_INTERFACE IROT___RpcServerInterface =
    {
    sizeof(RPC_SERVER_INTERFACE),
    {{0xB9E79E60,0x3D52,0x11CE,{0xAA,0xA1,0x00,0x00,0x69,0x01,0x29,0x3F}},{0,2}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    &IROT_DispatchTable,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE IROT_ServerIfHandle = (RPC_IF_HANDLE)& IROT___RpcServerInterface;

static const MIDL_STUB_DESC IROT_StubDesc;

void __RPC_STUB
IROT_IrotRegister(
    PRPC_MESSAGE _pRpcMessage )
{
    error_status_t _M12	=	0;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    SCMREGKEY _psrkRegisterM;
    DWORD dwProcessId;
    handle_t hRpc;
    FILETIME *pfiletime;
    NDR_SCONTEXT phProcess;
    InterfaceData *pifdObject;
    InterfaceData *pifdObjectName;
    MNKEQBUF *pmkeqbuf;
    error_status_t *prpcstat;
    SCMREGKEY *psrkRegister;
    WCHAR *pwszServerExe;
    WCHAR *pwszWinstaDesktop;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IROT_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pwszWinstaDesktop = 0;
    pmkeqbuf = 0;
    pifdObject = 0;
    pifdObjectName = 0;
    pfiletime = 0;
    dwProcessId = 0;
    pwszServerExe = 0;
    psrkRegister = 0;
    prpcstat = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszWinstaDesktop,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[6],
                                  (unsigned char)0 );
            
            NdrConformantStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                           (unsigned char * *)&pmkeqbuf,
                                           (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[24],
                                           (unsigned char)0 );
            
            NdrComplexStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                        (unsigned char * *)&pifdObject,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[50],
                                        (unsigned char)0 );
            
            NdrComplexStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                        (unsigned char * *)&pifdObjectName,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[50],
                                        (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&pfiletime,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[68],
                                       (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             dwProcessId = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszServerExe,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[6],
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
        psrkRegister = &_psrkRegisterM;
        prpcstat = &_M12;
        
        _RetVal = IrotRegister(
                       hRpc,
                       ( PHPROCESS  )*NDRSContextValue(phProcess),
                       pwszWinstaDesktop,
                       pmkeqbuf,
                       pifdObject,
                       pifdObjectName,
                       pfiletime,
                       dwProcessId,
                       pwszServerExe,
                       psrkRegister,
                       prpcstat);
        
        _StubMsg.BufferLength = 88;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)psrkRegister,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[80] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = *prpcstat; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)pifdObject,
                        &__MIDL_TypeFormatString.Format[32] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)pifdObjectName,
                        &__MIDL_TypeFormatString.Format[32] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IROT_IrotRevoke(
    PRPC_MESSAGE _pRpcMessage )
{
    InterfaceData *_M13;
    InterfaceData *_M14;
    error_status_t _M15	=	0;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    BOOL fServerRevoke;
    handle_t hRpc;
    InterfaceData **pifdName;
    InterfaceData **pifdObject;
    error_status_t *prpcstat;
    SCMREGKEY *psrkRegister;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IROT_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    psrkRegister = 0;
    fServerRevoke = 0;
    pifdObject = 0;
    pifdName = 0;
    prpcstat = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[42] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&psrkRegister,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[80],
                                       (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             fServerRevoke = *( BOOL *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( BOOL *  )0); }
            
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
        pifdObject = &_M13;
        _M13 = 0;
        pifdName = &_M14;
        _M14 = 0;
        prpcstat = &_M15;
        
        _RetVal = IrotRevoke(
                     hRpc,
                     psrkRegister,
                     fServerRevoke,
                     pifdObject,
                     pifdName,
                     prpcstat);
        
        _StubMsg.BufferLength = 36;
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)pifdObject,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[96] );
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)pifdName,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[96] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)pifdObject,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[96] );
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)pifdName,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[96] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = *prpcstat; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)pifdObject,
                        &__MIDL_TypeFormatString.Format[96] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)pifdName,
                        &__MIDL_TypeFormatString.Format[96] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IROT_IrotIsRunning(
    PRPC_MESSAGE _pRpcMessage )
{
    error_status_t _M16	=	0;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t hRpc;
    NDR_SCONTEXT phProcess;
    MNKEQBUF *pmkeqbuf;
    error_status_t *prpcstat;
    WCHAR *pwszWinstaDesktop;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IROT_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pwszWinstaDesktop = 0;
    pmkeqbuf = 0;
    prpcstat = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[64] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszWinstaDesktop,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[6],
                                  (unsigned char)0 );
            
            NdrConformantStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                           (unsigned char * *)&pmkeqbuf,
                                           (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[24],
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
        prpcstat = &_M16;
        
        _RetVal = IrotIsRunning(
                        hRpc,
                        ( PHPROCESS  )*NDRSContextValue(phProcess),
                        pwszWinstaDesktop,
                        pmkeqbuf,
                        prpcstat);
        
        _StubMsg.BufferLength = 36;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = *prpcstat; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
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
IROT_IrotGetObject(
    PRPC_MESSAGE _pRpcMessage )
{
    InterfaceData *_M17;
    error_status_t _M18	=	0;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    SCMREGKEY _psrkRegisterM;
    DWORD dwProcessId;
    handle_t hRpc;
    NDR_SCONTEXT phProcess;
    InterfaceData **pifdObject;
    MNKEQBUF *pmkeqbuf;
    error_status_t *prpcstat;
    SCMREGKEY *psrkRegister;
    WCHAR *pwszWinstaDesktop;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IROT_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pwszWinstaDesktop = 0;
    dwProcessId = 0;
    pmkeqbuf = 0;
    psrkRegister = 0;
    pifdObject = 0;
    prpcstat = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[84] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszWinstaDesktop,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[6],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             dwProcessId = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            NdrConformantStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                           (unsigned char * *)&pmkeqbuf,
                                           (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[24],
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
        psrkRegister = &_psrkRegisterM;
        pifdObject = &_M17;
        _M17 = 0;
        prpcstat = &_M18;
        
        _RetVal = IrotGetObject(
                        hRpc,
                        ( PHPROCESS  )*NDRSContextValue(phProcess),
                        pwszWinstaDesktop,
                        dwProcessId,
                        pmkeqbuf,
                        psrkRegister,
                        pifdObject,
                        prpcstat);
        
        _StubMsg.BufferLength = 88;
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)pifdObject,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[96] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)psrkRegister,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[80] );
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)pifdObject,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[96] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = *prpcstat; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)pifdObject,
                        &__MIDL_TypeFormatString.Format[96] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IROT_IrotNoteChangeTime(
    PRPC_MESSAGE _pRpcMessage )
{
    error_status_t _M19	=	0;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t hRpc;
    FILETIME *pfiletime;
    error_status_t *prpcstat;
    SCMREGKEY *psrkRegister;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IROT_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    psrkRegister = 0;
    pfiletime = 0;
    prpcstat = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[114] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&psrkRegister,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[80],
                                       (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&pfiletime,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[68],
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
        prpcstat = &_M19;
        
        _RetVal = IrotNoteChangeTime(
                             hRpc,
                             psrkRegister,
                             pfiletime,
                             prpcstat);
        
        _StubMsg.BufferLength = 36;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = *prpcstat; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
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
IROT_IrotGetTimeOfLastChange(
    PRPC_MESSAGE _pRpcMessage )
{
    error_status_t _M20	=	0;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    FILETIME _pfiletimeM;
    handle_t hRpc;
    FILETIME *pfiletime;
    NDR_SCONTEXT phProcess;
    MNKEQBUF *pmkeqbuf;
    error_status_t *prpcstat;
    WCHAR *pwszWinstaDesktop;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IROT_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pwszWinstaDesktop = 0;
    pmkeqbuf = 0;
    pfiletime = 0;
    prpcstat = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[130] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszWinstaDesktop,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[6],
                                  (unsigned char)0 );
            
            NdrConformantStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                           (unsigned char * *)&pmkeqbuf,
                                           (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[24],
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
        pfiletime = &_pfiletimeM;
        prpcstat = &_M20;
        
        _RetVal = IrotGetTimeOfLastChange(
                                  hRpc,
                                  ( PHPROCESS  )*NDRSContextValue(phProcess),
                                  pwszWinstaDesktop,
                                  pmkeqbuf,
                                  pfiletime,
                                  prpcstat);
        
        _StubMsg.BufferLength = 80;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)pfiletime,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[68] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = *prpcstat; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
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
IROT_IrotEnumRunning(
    PRPC_MESSAGE _pRpcMessage )
{
    MkInterfaceList *_M21;
    error_status_t _M22	=	0;
    HRESULT _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t hRpc;
    NDR_SCONTEXT phProcess;
    MkInterfaceList **ppMkIFList;
    error_status_t *prpcstat;
    WCHAR *pwszWinstaDesktop;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IROT_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pwszWinstaDesktop = 0;
    ppMkIFList = 0;
    prpcstat = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[154] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszWinstaDesktop,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[6],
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
        ppMkIFList = &_M21;
        _M21 = 0;
        prpcstat = &_M22;
        
        _RetVal = IrotEnumRunning(
                          hRpc,
                          ( PHPROCESS  )*NDRSContextValue(phProcess),
                          pwszWinstaDesktop,
                          ppMkIFList,
                          prpcstat);
        
        _StubMsg.BufferLength = 36;
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppMkIFList,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[108] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppMkIFList,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[108] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = *prpcstat; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( HRESULT *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppMkIFList,
                        &__MIDL_TypeFormatString.Format[108] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}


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
/*  8 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 10 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 12 */	NdrFcShort( 0xa ),	/* Type Offset=10 */
/* 14 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 16 */	NdrFcShort( 0x20 ),	/* Type Offset=32 */
/* 18 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 20 */	NdrFcShort( 0x20 ),	/* Type Offset=32 */
/* 22 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 24 */	NdrFcShort( 0x40 ),	/* Type Offset=64 */
/* 26 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 28 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 30 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 32 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 34 */	NdrFcShort( 0x4c ),	/* Type Offset=76 */
/* 36 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 38 */	NdrFcShort( 0x58 ),	/* Type Offset=88 */
/* 40 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 42 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 44 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 46 */	NdrFcShort( 0x5c ),	/* Type Offset=92 */
/* 48 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 50 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 52 */	NdrFcShort( 0x60 ),	/* Type Offset=96 */
/* 54 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 56 */	NdrFcShort( 0x60 ),	/* Type Offset=96 */
/* 58 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 60 */	NdrFcShort( 0x58 ),	/* Type Offset=88 */
/* 62 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 64 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 66 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 68 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 70 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 72 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 74 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 76 */	NdrFcShort( 0xa ),	/* Type Offset=10 */
/* 78 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 80 */	NdrFcShort( 0x58 ),	/* Type Offset=88 */
/* 82 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 84 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 86 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 88 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 90 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 92 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 94 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 96 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 98 */	NdrFcShort( 0xa ),	/* Type Offset=10 */
/* 100 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 102 */	NdrFcShort( 0x4c ),	/* Type Offset=76 */
/* 104 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 106 */	NdrFcShort( 0x60 ),	/* Type Offset=96 */
/* 108 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 110 */	NdrFcShort( 0x58 ),	/* Type Offset=88 */
/* 112 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 114 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 116 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 118 */	NdrFcShort( 0x5c ),	/* Type Offset=92 */
/* 120 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 122 */	NdrFcShort( 0x40 ),	/* Type Offset=64 */
/* 124 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 126 */	NdrFcShort( 0x58 ),	/* Type Offset=88 */
/* 128 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 130 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 132 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 134 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 136 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 138 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 140 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 142 */	NdrFcShort( 0xa ),	/* Type Offset=10 */
/* 144 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 146 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 148 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 150 */	NdrFcShort( 0x58 ),	/* Type Offset=88 */
/* 152 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 154 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 156 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 158 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 160 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 162 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 164 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 166 */	NdrFcShort( 0x6c ),	/* Type Offset=108 */
/* 168 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 170 */	NdrFcShort( 0x58 ),	/* Type Offset=88 */
/* 172 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */

			0x0
        }
    };

static const MIDL_TYPE_FORMAT_STRING __MIDL_TypeFormatString =
    {
        0,
        {
			NdrFcShort( 0x0 ),	/* 0 */
/*  2 */	0x30,		/* FC_BIND_CONTEXT */
			0x41,		/* Ctxt flags:  in, can't be null */
/*  4 */	0x0,		/* 0 */
			0x1,		/* 1 */
/*  6 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/*  8 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 10 */	
			0x11, 0x0,	/* FC_RP */
/* 12 */	NdrFcShort( 0xc ),	/* Offset= 12 (24) */
/* 14 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 16 */	NdrFcShort( 0x1 ),	/* 1 */
/* 18 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 20 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 22 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 24 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 26 */	NdrFcShort( 0x4 ),	/* 4 */
/* 28 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (14) */
/* 30 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 32 */	
			0x11, 0x0,	/* FC_RP */
/* 34 */	NdrFcShort( 0x10 ),	/* Offset= 16 (50) */
/* 36 */	
			0x1f,		/* FC_SMVARRAY */
			0x0,		/* 0 */
/* 38 */	NdrFcShort( 0x400 ),	/* 1024 */
/* 40 */	NdrFcShort( 0x400 ),	/* 1024 */
/* 42 */	NdrFcShort( 0x1 ),	/* 1 */
/* 44 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 46 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 48 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 50 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 52 */	NdrFcShort( 0x404 ),	/* 1028 */
/* 54 */	NdrFcShort( 0x0 ),	/* 0 */
/* 56 */	NdrFcShort( 0x0 ),	/* Offset= 0 (56) */
/* 58 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 60 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffe7 ),	/* Offset= -25 (36) */
			0x5b,		/* FC_END */
/* 64 */	
			0x11, 0x0,	/* FC_RP */
/* 66 */	NdrFcShort( 0x2 ),	/* Offset= 2 (68) */
/* 68 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 70 */	NdrFcShort( 0x8 ),	/* 8 */
/* 72 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 74 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 76 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 78 */	NdrFcShort( 0x2 ),	/* Offset= 2 (80) */
/* 80 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 82 */	NdrFcShort( 0x10 ),	/* 16 */
/* 84 */	0xb,		/* FC_HYPER */
			0x8,		/* FC_LONG */
/* 86 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 88 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 90 */	0x10,		/* FC_ERROR_STATUS_T */
			0x5c,		/* FC_PAD */
/* 92 */	
			0x11, 0x0,	/* FC_RP */
/* 94 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (80) */
/* 96 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 98 */	NdrFcShort( 0x2 ),	/* Offset= 2 (100) */
/* 100 */	
			0x12, 0x0,	/* FC_UP */
/* 102 */	NdrFcShort( 0xffffffcc ),	/* Offset= -52 (50) */
/* 104 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 106 */	NdrFcShort( 0xffffffda ),	/* Offset= -38 (68) */
/* 108 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 110 */	NdrFcShort( 0x2 ),	/* Offset= 2 (112) */
/* 112 */	
			0x12, 0x0,	/* FC_UP */
/* 114 */	NdrFcShort( 0x20 ),	/* Offset= 32 (146) */
/* 116 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 118 */	NdrFcShort( 0x4 ),	/* 4 */
/* 120 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 122 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 124 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 126 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 128 */	NdrFcShort( 0x4 ),	/* 4 */
/* 130 */	NdrFcShort( 0x0 ),	/* 0 */
/* 132 */	NdrFcShort( 0x1 ),	/* 1 */
/* 134 */	NdrFcShort( 0x0 ),	/* 0 */
/* 136 */	NdrFcShort( 0x0 ),	/* 0 */
/* 138 */	0x12, 0x0,	/* FC_UP */
/* 140 */	NdrFcShort( 0xffffffa6 ),	/* Offset= -90 (50) */
/* 142 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 144 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 146 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 148 */	NdrFcShort( 0x4 ),	/* 4 */
/* 150 */	NdrFcShort( 0xffffffde ),	/* Offset= -34 (116) */
/* 152 */	NdrFcShort( 0x0 ),	/* Offset= 0 (152) */
/* 154 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */

			0x0
        }
    };

static const unsigned short IROT_FormatStringOffsetTable[] =
    {
    0,
    42,
    64,
    84,
    114,
    130,
    154
    };


static const MIDL_STUB_DESC IROT_StubDesc = 
    {
    (void *)& IROT___RpcServerInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    0,
    0,
    0,
    0,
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

static RPC_DISPATCH_FUNCTION IROT_table[] =
    {
    IROT_IrotRegister,
    IROT_IrotRevoke,
    IROT_IrotIsRunning,
    IROT_IrotGetObject,
    IROT_IrotNoteChangeTime,
    IROT_IrotGetTimeOfLastChange,
    IROT_IrotEnumRunning,
    0
    };
RPC_DISPATCH_TABLE IROT_DispatchTable = 
    {
    7,
    IROT_table
    };


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

