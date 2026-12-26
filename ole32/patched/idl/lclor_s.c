
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC server stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:04:42 2026
 */
/* Compiler settings for lclor.idl:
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
#include "lclor.h"

#define TYPE_FORMAT_STRING_SIZE   355                               
#define PROC_FORMAT_STRING_SIZE   261                               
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

/* Standard interface: ILocalObjectExporter, ver. 2.0,
   GUID={0xe60c73e6,0x88f9,0x11cf,{0x9a,0xf1,0x00,0x20,0xaf,0x6e,0x72,0xf4}} */


extern RPC_DISPATCH_TABLE ILocalObjectExporter_DispatchTable;

static const RPC_SERVER_INTERFACE ILocalObjectExporter___RpcServerInterface =
    {
    sizeof(RPC_SERVER_INTERFACE),
    {{0xe60c73e6,0x88f9,0x11cf,{0x9a,0xf1,0x00,0x20,0xaf,0x6e,0x72,0xf4}},{2,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    &ILocalObjectExporter_DispatchTable,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE _ILocalObjectExporter_ServerIfHandle = (RPC_IF_HANDLE)& ILocalObjectExporter___RpcServerInterface;

static const MIDL_STUB_DESC ILocalObjectExporter_StubDesc;

void __RPC_STUB
ILocalObjectExporter_Connect(
    PRPC_MESSAGE _pRpcMessage )
{
    ULONG _M17	=	0;
    DUALSTRINGARRAY *_M18;
    MID _M19	=	0;
    ID _M20	=	0;
    DWORD _M21	=	0;
    WCHAR *_M22;
    DWORD _M23	=	0;
    DWORD _M24	=	0;
    DWORD _M25	=	0;
    USHORT *_M26;
    DWORD _M27	=	0;
    SECPKG *_M28;
    LONG _M29	=	0;
    GUID *_M30;
    DWORD _M31	=	0;
    DWORD _M32	=	0;
    ULONG64 _M33	=	0;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    IPID _pguidRPCSSProcessIdentifierM;
    GUID **aChannelHook;
    SECPKG **aClientSvc;
    USHORT **aServerSvc;
    long cIdsToReserve;
    DWORD dwFlags;
    handle_t hServer;
    DWORD *pAuthnLevel;
    DWORD *pImpLevel;
    WCHAR **pLegacySecurity;
    MID *pLocalMid;
    NDR_SCONTEXT pProcess;
    DWORD *pProcessID;
    DWORD *pScmProcessID;
    ULONG64 *pSignature;
    LONG *pcChannelHook;
    DWORD *pcClientSvc;
    DWORD *pcServerSvc;
    ULONG *pdwTimeoutInSeconds;
    DWORD *pfConnectFlags;
    GUID *pguidRPCSSProcessIdentifier;
    ID *pidReservedBase;
    DUALSTRINGARRAY **ppdsaOrBindings;
    DWORD procID;
    WCHAR *pwszWinstaDesktop;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &ILocalObjectExporter_StubDesc);
    
    hServer = _pRpcMessage->Handle;
    pwszWinstaDesktop = 0;
    procID = 0;
    dwFlags = 0;
    pProcess = 0;
    pdwTimeoutInSeconds = 0;
    ppdsaOrBindings = 0;
    pLocalMid = 0;
    cIdsToReserve = 0;
    pidReservedBase = 0;
    pfConnectFlags = 0;
    pLegacySecurity = 0;
    pAuthnLevel = 0;
    pImpLevel = 0;
    pcServerSvc = 0;
    aServerSvc = 0;
    pcClientSvc = 0;
    aClientSvc = 0;
    pcChannelHook = 0;
    aChannelHook = 0;
    pProcessID = 0;
    pScmProcessID = 0;
    pSignature = 0;
    pguidRPCSSProcessIdentifier = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pwszWinstaDesktop,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             procID = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             dwFlags = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cIdsToReserve = *( long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( long *  )0); }
            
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
        pProcess = NDRSContextUnmarshall( (char *)0, _pRpcMessage->DataRepresentation ); 
        
        pdwTimeoutInSeconds = &_M17;
        ppdsaOrBindings = &_M18;
        _M18 = 0;
        pLocalMid = &_M19;
        pidReservedBase = &_M20;
        pfConnectFlags = &_M21;
        pLegacySecurity = &_M22;
        _M22 = 0;
        pAuthnLevel = &_M23;
        pImpLevel = &_M24;
        pcServerSvc = &_M25;
        aServerSvc = &_M26;
        _M26 = 0;
        pcClientSvc = &_M27;
        aClientSvc = &_M28;
        _M28 = 0;
        pcChannelHook = &_M29;
        aChannelHook = &_M30;
        _M30 = 0;
        pProcessID = &_M31;
        pScmProcessID = &_M32;
        pSignature = &_M33;
        pguidRPCSSProcessIdentifier = &_pguidRPCSSProcessIdentifierM;
        
        _RetVal = _Connect(
                   hServer,
                   pwszWinstaDesktop,
                   procID,
                   dwFlags,
                   ( PHPROCESS * )NDRSContextValue(pProcess),
                   pdwTimeoutInSeconds,
                   ppdsaOrBindings,
                   pLocalMid,
                   cIdsToReserve,
                   pidReservedBase,
                   pfConnectFlags,
                   pLegacySecurity,
                   pAuthnLevel,
                   pImpLevel,
                   pcServerSvc,
                   aServerSvc,
                   pcClientSvc,
                   aClientSvc,
                   pcChannelHook,
                   aChannelHook,
                   pProcessID,
                   pScmProcessID,
                   pSignature,
                   pguidRPCSSProcessIdentifier);
        
        _StubMsg.BufferLength = 492;
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaOrBindings,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[18] );
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)pLegacySecurity,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[50] );
        
        _StubMsg.MaxCount = ( unsigned long  )(pcServerSvc ? *pcServerSvc : 0);
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)aServerSvc,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[54] );
        
        _StubMsg.MaxCount = ( unsigned long  )(pcClientSvc ? *pcClientSvc : 0);
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)aClientSvc,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[72] );
        
        _StubMsg.MaxCount = ( unsigned long  )(pcChannelHook ? *pcChannelHook : 0);
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)aChannelHook,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[114] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrServerContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_SCONTEXT  )pProcess,
                            ( NDR_RUNDOWN  )PHPROCESS_rundown);
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( ULONG *  )_StubMsg.Buffer = *pdwTimeoutInSeconds; _StubMsg.Buffer += sizeof(*( ULONG *  )0); }
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaOrBindings,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[18] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( MID *  )_StubMsg.Buffer = *pLocalMid; _StubMsg.Buffer += sizeof(*( MID *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( ID *  )_StubMsg.Buffer = *pidReservedBase; _StubMsg.Buffer += sizeof(*( ID *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pfConnectFlags; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)pLegacySecurity,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[50] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pAuthnLevel; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pImpLevel; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pcServerSvc; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        _StubMsg.MaxCount = ( unsigned long  )(pcServerSvc ? *pcServerSvc : 0);
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)aServerSvc,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[54] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pcClientSvc; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        _StubMsg.MaxCount = ( unsigned long  )(pcClientSvc ? *pcClientSvc : 0);
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)aClientSvc,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[72] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( LONG *  )_StubMsg.Buffer = *pcChannelHook; _StubMsg.Buffer += sizeof(*( LONG *  )0); }
        
        _StubMsg.MaxCount = ( unsigned long  )(pcChannelHook ? *pcChannelHook : 0);
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)aChannelHook,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[114] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pProcessID; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pScmProcessID; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( ULONG64 *  )_StubMsg.Buffer = *pSignature; _StubMsg.Buffer += sizeof(*( ULONG64 *  )0); }
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)pguidRPCSSProcessIdentifier,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[128] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaOrBindings,
                        &__MIDL_TypeFormatString.Format[18] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)pLegacySecurity,
                        &__MIDL_TypeFormatString.Format[50] );
        
        _StubMsg.MaxCount = ( unsigned long  )(pcServerSvc ? *pcServerSvc : 0);
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)aServerSvc,
                        &__MIDL_TypeFormatString.Format[54] );
        
        _StubMsg.MaxCount = ( unsigned long  )(pcClientSvc ? *pcClientSvc : 0);
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)aClientSvc,
                        &__MIDL_TypeFormatString.Format[72] );
        
        _StubMsg.MaxCount = ( unsigned long  )(pcChannelHook ? *pcChannelHook : 0);
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)aChannelHook,
                        &__MIDL_TypeFormatString.Format[114] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
ILocalObjectExporter_AllocateReservedIds(
    PRPC_MESSAGE _pRpcMessage )
{
    ID _M34	=	0;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    long cIdsToReserve;
    handle_t hServer;
    ID *pidReservedBase;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &ILocalObjectExporter_StubDesc);
    
    hServer = _pRpcMessage->Handle;
    cIdsToReserve = 0;
    pidReservedBase = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[90] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cIdsToReserve = *( long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( long *  )0); }
            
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
        pidReservedBase = &_M34;
        
        _RetVal = _AllocateReservedIds(
                               hServer,
                               cIdsToReserve,
                               pidReservedBase);
        
        _StubMsg.BufferLength = 44;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( ID *  )_StubMsg.Buffer = *pidReservedBase; _StubMsg.Buffer += sizeof(*( ID *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
ILocalObjectExporter_BulkUpdateOIDs(
    PRPC_MESSAGE _pRpcMessage )
{
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    OXID_OID_PAIR ( *aOidsToBeAdded )[  ];
    OID_MID_PAIR ( *aOidsToBeRemoved )[  ];
    OXID_REF ( *aOxidsToFree )[  ];
    OID ( *aServerOids )[  ];
    OID ( *aServerOidsToUnPin )[  ];
    long ( *aStatusOfAdds )[  ];
    unsigned long cOidsToBeAdded;
    unsigned long cOidsToBeRemoved;
    unsigned long cOxidsToFree;
    unsigned long cServerOidsToFree;
    unsigned long cServerOidsToUnPin;
    handle_t hServer;
    NDR_SCONTEXT phProcess;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &ILocalObjectExporter_StubDesc);
    
    hServer = _pRpcMessage->Handle;
    cOidsToBeAdded = 0;
    aOidsToBeAdded = 0;
    aStatusOfAdds = 0;
    cOidsToBeRemoved = 0;
    aOidsToBeRemoved = 0;
    cServerOidsToFree = 0;
    aServerOids = 0;
    cServerOidsToUnPin = 0;
    aServerOidsToUnPin = 0;
    cOxidsToFree = 0;
    aOxidsToFree = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[100] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cOidsToBeAdded = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aOidsToBeAdded,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[170],
                                          (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cOidsToBeRemoved = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aOidsToBeRemoved,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[202],
                                          (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cServerOidsToFree = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aServerOids,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[216],
                                          (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cServerOidsToUnPin = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aServerOidsToUnPin,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[226],
                                          (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cOxidsToFree = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrComplexArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&aOxidsToFree,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[250],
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
        aStatusOfAdds = NdrAllocate(&_StubMsg,cOidsToBeAdded * 4);
        
        _RetVal = _BulkUpdateOIDs(
                          hServer,
                          ( PHPROCESS  )*NDRSContextValue(phProcess),
                          cOidsToBeAdded,
                          *aOidsToBeAdded,
                          *aStatusOfAdds,
                          cOidsToBeRemoved,
                          *aOidsToBeRemoved,
                          cServerOidsToFree,
                          *aServerOids,
                          cServerOidsToUnPin,
                          *aServerOidsToUnPin,
                          cOxidsToFree,
                          *aOxidsToFree);
        
        _StubMsg.BufferLength = 8;
        _StubMsg.MaxCount = ( unsigned long  )cOidsToBeAdded;
        
        NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                      (unsigned char *)*aStatusOfAdds,
                                      (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[184] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.MaxCount = ( unsigned long  )cOidsToBeAdded;
        
        NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                    (unsigned char *)*aStatusOfAdds,
                                    (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[184] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        if ( aStatusOfAdds )
            _StubMsg.pfnFree( aStatusOfAdds );
        
        _StubMsg.MaxCount = ( unsigned long  )cOxidsToFree;
        
        NdrComplexArrayFree( &_StubMsg,
                             (unsigned char *)aOxidsToFree,
                             &__MIDL_TypeFormatString.Format[250] );
        
        if ( aOxidsToFree )
            _StubMsg.pfnFree( aOxidsToFree );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
ILocalObjectExporter_ClientResolveOXID(
    PRPC_MESSAGE _pRpcMessage )
{
    MID _M35	=	0;
    unsigned short _M36	=	0;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    OXID_INFO _poxidInfoM;
    long fApartment;
    handle_t hServer;
    unsigned short *pAuthnSvc;
    MID *pLocalMidOfRemote;
    NDR_SCONTEXT phProcess;
    OXID_INFO *poxidInfo;
    OXID *poxidServer;
    DUALSTRINGARRAY *pssaServerObjectResolverBindings;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &ILocalObjectExporter_StubDesc);
    
    hServer = _pRpcMessage->Handle;
    poxidServer = 0;
    pssaServerObjectResolverBindings = 0;
    fApartment = 0;
    poxidInfo = 0;
    pLocalMidOfRemote = 0;
    pAuthnSvc = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[142] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            poxidServer = ( OXID * )_StubMsg.Buffer;
            _StubMsg.Buffer += sizeof( OXID  );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pssaServerObjectResolverBindings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             fApartment = *( long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( long *  )0); }
            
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
        poxidInfo = &_poxidInfoM;
        poxidInfo -> psa = 0;
        pLocalMidOfRemote = &_M35;
        pAuthnSvc = &_M36;
        
        _RetVal = _ClientResolveOXID(
                             hServer,
                             ( PHPROCESS  )*NDRSContextValue(phProcess),
                             poxidServer,
                             pssaServerObjectResolverBindings,
                             fApartment,
                             poxidInfo,
                             pLocalMidOfRemote,
                             pAuthnSvc);
        
        _StubMsg.BufferLength = 70;
        NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                   (unsigned char *)poxidInfo,
                                   (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[284] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)poxidInfo,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[284] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( MID *  )_StubMsg.Buffer = *pLocalMidOfRemote; _StubMsg.Buffer += sizeof(*( MID *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
        { *( unsigned short *  )_StubMsg.Buffer = *pAuthnSvc; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)poxidInfo,
                        &__MIDL_TypeFormatString.Format[272] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
ILocalObjectExporter_ServerAllocateOXIDAndOIDs(
    PRPC_MESSAGE _pRpcMessage )
{
    OXID _M37	=	0;
    unsigned long _M38	=	0;
    DWORD64 _M39	=	0;
    DUALSTRINGARRAY *_M40;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    OID ( *aOid )[  ];
    unsigned long cOids;
    long fApartment;
    handle_t hServer;
    unsigned long *pcOidsAllocated;
    DUALSTRINGARRAY *pdsaSecurityBindings;
    DUALSTRINGARRAY *pdsaStringBindings;
    DWORD64 *pdwOrBindingsID;
    NDR_SCONTEXT phProcess;
    OXID_INFO *poxidInfo;
    OXID *poxidServer;
    DUALSTRINGARRAY **ppdsaOrBindings;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &ILocalObjectExporter_StubDesc);
    
    hServer = _pRpcMessage->Handle;
    poxidServer = 0;
    fApartment = 0;
    cOids = 0;
    aOid = 0;
    pcOidsAllocated = 0;
    poxidInfo = 0;
    pdsaStringBindings = 0;
    pdsaSecurityBindings = 0;
    pdwOrBindingsID = 0;
    ppdsaOrBindings = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[172] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             fApartment = *( long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( long *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cOids = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&poxidInfo,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[284],
                                       (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pdsaStringBindings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22],
                                  (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pdsaSecurityBindings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22],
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
        poxidServer = &_M37;
        aOid = NdrAllocate(&_StubMsg,cOids * 8);
        pcOidsAllocated = &_M38;
        pdwOrBindingsID = &_M39;
        ppdsaOrBindings = &_M40;
        _M40 = 0;
        
        _RetVal = _ServerAllocateOXIDAndOIDs(
                                     hServer,
                                     ( PHPROCESS  )*NDRSContextValue(phProcess),
                                     poxidServer,
                                     fApartment,
                                     cOids,
                                     *aOid,
                                     pcOidsAllocated,
                                     poxidInfo,
                                     pdsaStringBindings,
                                     pdsaSecurityBindings,
                                     pdwOrBindingsID,
                                     ppdsaOrBindings);
        
        _StubMsg.BufferLength = 108;
        _StubMsg.MaxCount = ( unsigned long  )cOids;
        
        NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                      (unsigned char *)*aOid,
                                      (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[320] );
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaOrBindings,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[18] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( OXID *  )_StubMsg.Buffer = *poxidServer; _StubMsg.Buffer += sizeof(*( OXID *  )0); }
        
        _StubMsg.MaxCount = ( unsigned long  )cOids;
        
        NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                    (unsigned char *)*aOid,
                                    (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[320] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( unsigned long *  )_StubMsg.Buffer = *pcOidsAllocated; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( DWORD64 *  )_StubMsg.Buffer = *pdwOrBindingsID; _StubMsg.Buffer += sizeof(*( DWORD64 *  )0); }
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaOrBindings,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[18] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        if ( aOid )
            _StubMsg.pfnFree( aOid );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)poxidInfo,
                        &__MIDL_TypeFormatString.Format[330] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaOrBindings,
                        &__MIDL_TypeFormatString.Format[18] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
ILocalObjectExporter_ServerAllocateOIDs(
    PRPC_MESSAGE _pRpcMessage )
{
    unsigned long _M41	=	0;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    OID ( *aOidsAlloc )[  ];
    OID ( *aOidsReturn )[  ];
    unsigned long cOidsAlloc;
    unsigned long cOidsReturn;
    handle_t hServer;
    unsigned long *pcOidsAllocated;
    NDR_SCONTEXT phProcess;
    OXID *poxidServer;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &ILocalObjectExporter_StubDesc);
    
    hServer = _pRpcMessage->Handle;
    poxidServer = 0;
    cOidsReturn = 0;
    aOidsReturn = 0;
    cOidsAlloc = 0;
    aOidsAlloc = 0;
    pcOidsAllocated = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[216] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            poxidServer = ( OXID * )_StubMsg.Buffer;
            _StubMsg.Buffer += sizeof( OXID  );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cOidsReturn = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aOidsReturn,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[334],
                                          (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cOidsAlloc = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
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
        aOidsAlloc = NdrAllocate(&_StubMsg,cOidsAlloc * 8);
        pcOidsAllocated = &_M41;
        
        _RetVal = _ServerAllocateOIDs(
                              hServer,
                              ( PHPROCESS  )*NDRSContextValue(phProcess),
                              poxidServer,
                              cOidsReturn,
                              *aOidsReturn,
                              cOidsAlloc,
                              *aOidsAlloc,
                              pcOidsAllocated);
        
        _StubMsg.BufferLength = 36;
        _StubMsg.MaxCount = ( unsigned long  )cOidsAlloc;
        
        NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                      (unsigned char *)*aOidsAlloc,
                                      (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[344] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.MaxCount = ( unsigned long  )cOidsAlloc;
        
        NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                    (unsigned char *)*aOidsAlloc,
                                    (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[344] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( unsigned long *  )_StubMsg.Buffer = *pcOidsAllocated; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        if ( aOidsAlloc )
            _StubMsg.pfnFree( aOidsAlloc );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
ILocalObjectExporter_ServerFreeOXIDAndOIDs(
    PRPC_MESSAGE _pRpcMessage )
{
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    OID ( *aOids )[  ];
    unsigned long cOids;
    handle_t hServer;
    OXID oxidServer;
    NDR_SCONTEXT phProcess;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &ILocalObjectExporter_StubDesc);
    
    hServer = _pRpcMessage->Handle;
    oxidServer = 0;
    cOids = 0;
    aOids = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[244] );
            
            phProcess = NdrServerContextUnmarshall(( PMIDL_STUB_MESSAGE  )&_StubMsg);
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            
            if(_StubMsg.Buffer + 8 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             oxidServer = *( OXID *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( OXID *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cOids = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aOids,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[320],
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
        
        _RetVal = _ServerFreeOXIDAndOIDs(
                                 hServer,
                                 ( PHPROCESS  )*NDRSContextValue(phProcess),
                                 oxidServer,
                                 cOids,
                                 *aOids);
        
        _StubMsg.BufferLength = 8;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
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
/*  6 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/*  8 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 10 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 12 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 14 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 16 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 18 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 20 */	NdrFcShort( 0x12 ),	/* Type Offset=18 */
/* 22 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 24 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */
/* 26 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 28 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 30 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */
/* 32 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 34 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 36 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 38 */	NdrFcShort( 0x32 ),	/* Type Offset=50 */
/* 40 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 42 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 44 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 46 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 48 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 50 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 52 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 54 */	NdrFcShort( 0x36 ),	/* Type Offset=54 */
/* 56 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 58 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 60 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 62 */	NdrFcShort( 0x48 ),	/* Type Offset=72 */
/* 64 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 66 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 68 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 70 */	NdrFcShort( 0x72 ),	/* Type Offset=114 */
/* 72 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 74 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 76 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 78 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 80 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 82 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */
/* 84 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 86 */	NdrFcShort( 0x9a ),	/* Type Offset=154 */
/* 88 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 90 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 92 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 94 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 96 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */
/* 98 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 100 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 102 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 104 */	NdrFcShort( 0x9e ),	/* Type Offset=158 */
/* 106 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 108 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 110 */	NdrFcShort( 0xaa ),	/* Type Offset=170 */
/* 112 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 114 */	NdrFcShort( 0xb8 ),	/* Type Offset=184 */
/* 116 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 118 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 120 */	NdrFcShort( 0xca ),	/* Type Offset=202 */
/* 122 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 124 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 126 */	NdrFcShort( 0xd8 ),	/* Type Offset=216 */
/* 128 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 130 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 132 */	NdrFcShort( 0xe2 ),	/* Type Offset=226 */
/* 134 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 136 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 138 */	NdrFcShort( 0xfa ),	/* Type Offset=250 */
/* 140 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 142 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 144 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 146 */	NdrFcShort( 0x9e ),	/* Type Offset=158 */
/* 148 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 150 */	NdrFcShort( 0x10c ),	/* Type Offset=268 */
/* 152 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 154 */	NdrFcShort( 0x16 ),	/* Type Offset=22 */
/* 156 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 158 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 160 */	NdrFcShort( 0x110 ),	/* Type Offset=272 */
/* 162 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 164 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */
/* 166 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 168 */	NdrFcShort( 0x13c ),	/* Type Offset=316 */
/* 170 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 172 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 174 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 176 */	NdrFcShort( 0x9e ),	/* Type Offset=158 */
/* 178 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 180 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */
/* 182 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 184 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 186 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 188 */	NdrFcShort( 0x140 ),	/* Type Offset=320 */
/* 190 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 192 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 194 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 196 */	NdrFcShort( 0x14a ),	/* Type Offset=330 */
/* 198 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 200 */	NdrFcShort( 0x16 ),	/* Type Offset=22 */
/* 202 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 204 */	NdrFcShort( 0x16 ),	/* Type Offset=22 */
/* 206 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 208 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */
/* 210 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 212 */	NdrFcShort( 0x12 ),	/* Type Offset=18 */
/* 214 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 216 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 218 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 220 */	NdrFcShort( 0x9e ),	/* Type Offset=158 */
/* 222 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 224 */	NdrFcShort( 0x10c ),	/* Type Offset=268 */
/* 226 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 228 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 230 */	NdrFcShort( 0x14e ),	/* Type Offset=334 */
/* 232 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 234 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 236 */	NdrFcShort( 0x158 ),	/* Type Offset=344 */
/* 238 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 240 */	NdrFcShort( 0xe ),	/* Type Offset=14 */
/* 242 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 244 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 246 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 248 */	NdrFcShort( 0x9e ),	/* Type Offset=158 */
/* 250 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xb,		/* FC_HYPER */
/* 252 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 254 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 256 */	NdrFcShort( 0x140 ),	/* Type Offset=320 */
/* 258 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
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
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/*  4 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/*  6 */	
			0x11, 0x0,	/* FC_RP */
/*  8 */	NdrFcShort( 0x2 ),	/* Offset= 2 (10) */
/* 10 */	0x30,		/* FC_BIND_CONTEXT */
			0xa0,		/* Ctxt flags:  via ptr, out, */
/* 12 */	0x0,		/* 0 */
			0x4,		/* 4 */
/* 14 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 16 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 18 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 20 */	NdrFcShort( 0x2 ),	/* Offset= 2 (22) */
/* 22 */	
			0x12, 0x0,	/* FC_UP */
/* 24 */	NdrFcShort( 0xc ),	/* Offset= 12 (36) */
/* 26 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 28 */	NdrFcShort( 0x2 ),	/* 2 */
/* 30 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 32 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 34 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 36 */	
			0x17,		/* FC_CSTRUCT */
			0x1,		/* 1 */
/* 38 */	NdrFcShort( 0x4 ),	/* 4 */
/* 40 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (26) */
/* 42 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 44 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 46 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 48 */	0xb,		/* FC_HYPER */
			0x5c,		/* FC_PAD */
/* 50 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 52 */	NdrFcShort( 0xffffffce ),	/* Offset= -50 (2) */
/* 54 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 56 */	NdrFcShort( 0x2 ),	/* Offset= 2 (58) */
/* 58 */	
			0x12, 0x0,	/* FC_UP */
/* 60 */	NdrFcShort( 0x2 ),	/* Offset= 2 (62) */
/* 62 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 64 */	NdrFcShort( 0x2 ),	/* 2 */
/* 66 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 68 */	NdrFcShort( 0x38 ),	/* x86 Stack size/offset = 56 */
/* 70 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 72 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 74 */	NdrFcShort( 0x2 ),	/* Offset= 2 (76) */
/* 76 */	
			0x12, 0x0,	/* FC_UP */
/* 78 */	NdrFcShort( 0x12 ),	/* Offset= 18 (96) */
/* 80 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 82 */	NdrFcShort( 0x8 ),	/* 8 */
/* 84 */	NdrFcShort( 0x0 ),	/* 0 */
/* 86 */	NdrFcShort( 0x6 ),	/* Offset= 6 (92) */
/* 88 */	0x36,		/* FC_POINTER */
			0x6,		/* FC_SHORT */
/* 90 */	0x3e,		/* FC_STRUCTPAD2 */
			0x5b,		/* FC_END */
/* 92 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 94 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 96 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 98 */	NdrFcShort( 0x0 ),	/* 0 */
/* 100 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 102 */	NdrFcShort( 0x40 ),	/* x86 Stack size/offset = 64 */
/* 104 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 108 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 110 */	NdrFcShort( 0xffffffe2 ),	/* Offset= -30 (80) */
/* 112 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 114 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 116 */	NdrFcShort( 0x2 ),	/* Offset= 2 (118) */
/* 118 */	
			0x12, 0x0,	/* FC_UP */
/* 120 */	NdrFcShort( 0x14 ),	/* Offset= 20 (140) */
/* 122 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/* 124 */	NdrFcShort( 0x8 ),	/* 8 */
/* 126 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 128 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 130 */	NdrFcShort( 0x10 ),	/* 16 */
/* 132 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 134 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 136 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (122) */
			0x5b,		/* FC_END */
/* 140 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 142 */	NdrFcShort( 0x10 ),	/* 16 */
/* 144 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x54,		/* FC_DEREFERENCE */
/* 146 */	NdrFcShort( 0x48 ),	/* x86 Stack size/offset = 72 */
/* 148 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 150 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (128) */
/* 152 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 154 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 156 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (128) */
/* 158 */	0x30,		/* FC_BIND_CONTEXT */
			0x41,		/* Ctxt flags:  in, can't be null */
/* 160 */	0x0,		/* 0 */
			0x1,		/* 1 */
/* 162 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 164 */	NdrFcShort( 0x18 ),	/* 24 */
/* 166 */	0xb,		/* FC_HYPER */
			0xb,		/* FC_HYPER */
/* 168 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 170 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 172 */	NdrFcShort( 0x18 ),	/* 24 */
/* 174 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 176 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 178 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 180 */	NdrFcShort( 0xffffffee ),	/* Offset= -18 (162) */
/* 182 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 184 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 186 */	NdrFcShort( 0x4 ),	/* 4 */
/* 188 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 190 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 192 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 194 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 196 */	NdrFcShort( 0x10 ),	/* 16 */
/* 198 */	0xb,		/* FC_HYPER */
			0xb,		/* FC_HYPER */
/* 200 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 202 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 204 */	NdrFcShort( 0x10 ),	/* 16 */
/* 206 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 208 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 210 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 212 */	NdrFcShort( 0xffffffee ),	/* Offset= -18 (194) */
/* 214 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 216 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 218 */	NdrFcShort( 0x8 ),	/* 8 */
/* 220 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 222 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 224 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 226 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 228 */	NdrFcShort( 0x8 ),	/* 8 */
/* 230 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 232 */	NdrFcShort( 0x24 ),	/* x86 Stack size/offset = 36 */
/* 234 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 236 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 238 */	NdrFcShort( 0x18 ),	/* 24 */
/* 240 */	NdrFcShort( 0x0 ),	/* 0 */
/* 242 */	NdrFcShort( 0x0 ),	/* Offset= 0 (242) */
/* 244 */	0xb,		/* FC_HYPER */
			0xb,		/* FC_HYPER */
/* 246 */	0x8,		/* FC_LONG */
			0x40,		/* FC_STRUCTPAD4 */
/* 248 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 250 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x7,		/* 7 */
/* 252 */	NdrFcShort( 0x0 ),	/* 0 */
/* 254 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 256 */	NdrFcShort( 0x2c ),	/* x86 Stack size/offset = 44 */
/* 258 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 262 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 264 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (236) */
/* 266 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 268 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 270 */	0xb,		/* FC_HYPER */
			0x5c,		/* FC_PAD */
/* 272 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 274 */	NdrFcShort( 0xa ),	/* Offset= 10 (284) */
/* 276 */	
			0x15,		/* FC_STRUCT */
			0x1,		/* 1 */
/* 278 */	NdrFcShort( 0x4 ),	/* 4 */
/* 280 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 282 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 284 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 286 */	NdrFcShort( 0x28 ),	/* 40 */
/* 288 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 290 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 292 */	NdrFcShort( 0x24 ),	/* 36 */
/* 294 */	NdrFcShort( 0x24 ),	/* 36 */
/* 296 */	0x12, 0x0,	/* FC_UP */
/* 298 */	NdrFcShort( 0xfffffefa ),	/* Offset= -262 (36) */
/* 300 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 302 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 304 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 306 */	NdrFcShort( 0xffffffe2 ),	/* Offset= -30 (276) */
/* 308 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 310 */	NdrFcShort( 0xffffff4a ),	/* Offset= -182 (128) */
/* 312 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 314 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 316 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 318 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 320 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 322 */	NdrFcShort( 0x8 ),	/* 8 */
/* 324 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 326 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 328 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 330 */	
			0x11, 0x0,	/* FC_RP */
/* 332 */	NdrFcShort( 0xffffffd0 ),	/* Offset= -48 (284) */
/* 334 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 336 */	NdrFcShort( 0x8 ),	/* 8 */
/* 338 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 340 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 342 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 344 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 346 */	NdrFcShort( 0x8 ),	/* 8 */
/* 348 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 350 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 352 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */

			0x0
        }
    };

static const unsigned short ILocalObjectExporter_FormatStringOffsetTable[] =
    {
    0,
    90,
    100,
    142,
    172,
    216,
    244
    };


static const MIDL_STUB_DESC ILocalObjectExporter_StubDesc = 
    {
    (void *)& ILocalObjectExporter___RpcServerInterface,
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

static RPC_DISPATCH_FUNCTION ILocalObjectExporter_table[] =
    {
    ILocalObjectExporter_Connect,
    ILocalObjectExporter_AllocateReservedIds,
    ILocalObjectExporter_BulkUpdateOIDs,
    ILocalObjectExporter_ClientResolveOXID,
    ILocalObjectExporter_ServerAllocateOXIDAndOIDs,
    ILocalObjectExporter_ServerAllocateOIDs,
    ILocalObjectExporter_ServerFreeOXIDAndOIDs,
    0
    };
RPC_DISPATCH_TABLE ILocalObjectExporter_DispatchTable = 
    {
    7,
    ILocalObjectExporter_table
    };


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

