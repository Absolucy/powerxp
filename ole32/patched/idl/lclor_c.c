
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC client stubs */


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

#define GENERIC_BINDING_TABLE_SIZE   0            


/* Standard interface: ILocalObjectExporter, ver. 2.0,
   GUID={0xe60c73e6,0x88f9,0x11cf,{0x9a,0xf1,0x00,0x20,0xaf,0x6e,0x72,0xf4}} */



static const RPC_CLIENT_INTERFACE ILocalObjectExporter___RpcClientInterface =
    {
    sizeof(RPC_CLIENT_INTERFACE),
    {{0xe60c73e6,0x88f9,0x11cf,{0x9a,0xf1,0x00,0x20,0xaf,0x6e,0x72,0xf4}},{2,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    0,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE ILocalObjectExporter_ClientIfHandle = (RPC_IF_HANDLE)& ILocalObjectExporter___RpcClientInterface;

static const MIDL_STUB_DESC ILocalObjectExporter_StubDesc;

static RPC_BINDING_HANDLE ILocalObjectExporter__MIDL_AutoBindHandle;


/* [fault_status][comm_status] */ error_status_t Connect( 
    /* [in] */ handle_t hServer,
    /* [unique][string][in] */ WCHAR *pwszWinstaDesktop,
    /* [in] */ DWORD procID,
    /* [in] */ DWORD dwFlags,
    /* [out] */ PHPROCESS *pProcess,
    /* [out] */ ULONG *pdwTimeoutInSeconds,
    /* [out] */ DUALSTRINGARRAY **ppdsaOrBindings,
    /* [out] */ MID *pLocalMid,
    /* [in] */ long cIdsToReserve,
    /* [ref][out] */ ID *pidReservedBase,
    /* [out] */ DWORD *pfConnectFlags,
    /* [string][out] */ WCHAR **pLegacySecurity,
    /* [out] */ DWORD *pAuthnLevel,
    /* [out] */ DWORD *pImpLevel,
    /* [out] */ DWORD *pcServerSvc,
    /* [size_is][size_is][out] */ USHORT **aServerSvc,
    /* [out] */ DWORD *pcClientSvc,
    /* [size_is][size_is][out] */ SECPKG **aClientSvc,
    /* [out] */ LONG *pcChannelHook,
    /* [size_is][size_is][out] */ GUID **aChannelHook,
    /* [out] */ DWORD *pProcessID,
    /* [out] */ DWORD *pScmProcessID,
    /* [out] */ ULONG64 *pSignature,
    /* [out] */ GUID *pguidRPCSSProcessIdentifier)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    error_status_t _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pProcess)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pdwTimeoutInSeconds)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!ppdsaOrBindings)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pLocalMid)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pidReservedBase)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pfConnectFlags)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pLegacySecurity)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pAuthnLevel)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pImpLevel)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pcServerSvc)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!aServerSvc)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pcClientSvc)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!aClientSvc)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pcChannelHook)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!aChannelHook)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pProcessID)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pScmProcessID)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pSignature)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pguidRPCSSProcessIdentifier)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ILocalObjectExporter_StubDesc,
                          0);
            
            
            _Handle = hServer;
            
            
            _StubMsg.BufferLength = 24;
            NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char *)pwszWinstaDesktop,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                (unsigned char *)pwszWinstaDesktop,
                                (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( DWORD *  )_StubMsg.Buffer = procID; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( DWORD *  )_StubMsg.Buffer = dwFlags; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( long *  )_StubMsg.Buffer = cIdsToReserve; _StubMsg.Buffer += sizeof(*( long *  )0); }
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            *pProcess = (void *)0;
            NdrClientContextUnmarshall(
                              ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                              ( NDR_CCONTEXT * )pProcess,
                              _Handle);
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pdwTimeoutInSeconds = *( ULONG *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( ULONG *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&ppdsaOrBindings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[18],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
{             *pLocalMid = *( MID *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( MID *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
{             *pidReservedBase = *( ID *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( ID *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pfConnectFlags = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pLegacySecurity,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[50],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pAuthnLevel = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pImpLevel = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pcServerSvc = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&aServerSvc,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[54],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pcClientSvc = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&aClientSvc,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[72],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pcChannelHook = *( LONG *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( LONG *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&aChannelHook,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[114],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pProcessID = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pScmProcessID = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
{             *pSignature = *( ULONG64 *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( ULONG64 *  )0); }
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&pguidRPCSSProcessIdentifier,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[128],
                                       (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )&_RetVal,( unsigned long * )&_RetVal,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


/* [fault_status][comm_status] */ error_status_t AllocateReservedIds( 
    /* [in] */ handle_t hServer,
    /* [in] */ long cIdsToReserve,
    /* [ref][out] */ ID *pidReservedBase)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    error_status_t _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pidReservedBase)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ILocalObjectExporter_StubDesc,
                          1);
            
            
            _Handle = hServer;
            
            
            _StubMsg.BufferLength = 8;
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( long *  )_StubMsg.Buffer = cIdsToReserve; _StubMsg.Buffer += sizeof(*( long *  )0); }
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[90] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
{             *pidReservedBase = *( ID *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( ID *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )&_RetVal,( unsigned long * )&_RetVal,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


/* [fault_status][comm_status] */ error_status_t BulkUpdateOIDs( 
    /* [in] */ handle_t hServer,
    /* [in] */ PHPROCESS phProcess,
    /* [in] */ unsigned long cOidsToBeAdded,
    /* [size_is][in] */ OXID_OID_PAIR aOidsToBeAdded[  ],
    /* [size_is][out] */ long aStatusOfAdds[  ],
    /* [in] */ unsigned long cOidsToBeRemoved,
    /* [size_is][in] */ OID_MID_PAIR aOidsToBeRemoved[  ],
    /* [in] */ unsigned long cServerOidsToFree,
    /* [size_is][in] */ OID aServerOids[  ],
    /* [in] */ unsigned long cServerOidsToUnPin,
    /* [size_is][in] */ OID aServerOidsToUnPin[  ],
    /* [in] */ unsigned long cOxidsToFree,
    /* [size_is][in] */ OXID_REF aOxidsToFree[  ])
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    error_status_t _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ILocalObjectExporter_StubDesc,
                          2);
            
            
            _Handle = hServer;
            
            
            _StubMsg.BufferLength = 76;
            _StubMsg.MaxCount = ( unsigned long  )cOidsToBeAdded;
            
            NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char *)aOidsToBeAdded,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[170] );
            
            _StubMsg.MaxCount = ( unsigned long  )cOidsToBeRemoved;
            
            NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char *)aOidsToBeRemoved,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[202] );
            
            _StubMsg.MaxCount = ( unsigned long  )cServerOidsToFree;
            
            NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char *)aServerOids,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[216] );
            
            _StubMsg.MaxCount = ( unsigned long  )cServerOidsToUnPin;
            
            NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char *)aServerOidsToUnPin,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[226] );
            
            _StubMsg.MaxCount = ( unsigned long  )cOxidsToFree;
            
            NdrComplexArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char *)aOxidsToFree,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[250] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cOidsToBeAdded; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.MaxCount = ( unsigned long  )cOidsToBeAdded;
            
            NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                        (unsigned char *)aOidsToBeAdded,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[170] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cOidsToBeRemoved; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.MaxCount = ( unsigned long  )cOidsToBeRemoved;
            
            NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                        (unsigned char *)aOidsToBeRemoved,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[202] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cServerOidsToFree; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.MaxCount = ( unsigned long  )cServerOidsToFree;
            
            NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                        (unsigned char *)aServerOids,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[216] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cServerOidsToUnPin; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.MaxCount = ( unsigned long  )cServerOidsToUnPin;
            
            NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                        (unsigned char *)aServerOidsToUnPin,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[226] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cOxidsToFree; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.MaxCount = ( unsigned long  )cOxidsToFree;
            
            NdrComplexArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                     (unsigned char *)aOxidsToFree,
                                     (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[250] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[100] );
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aStatusOfAdds,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[184],
                                          (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )&_RetVal,( unsigned long * )&_RetVal,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


/* [fault_status][comm_status] */ error_status_t ClientResolveOXID( 
    /* [in] */ handle_t hServer,
    /* [in] */ PHPROCESS phProcess,
    /* [ref][in] */ OXID *poxidServer,
    /* [unique][in] */ DUALSTRINGARRAY *pssaServerObjectResolverBindings,
    /* [in] */ long fApartment,
    /* [ref][out] */ OXID_INFO *poxidInfo,
    /* [out] */ MID *pLocalMidOfRemote,
    /* [out] */ unsigned short *pAuthnSvc)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    error_status_t _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!poxidServer)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!poxidInfo)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pLocalMidOfRemote)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pAuthnSvc)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ILocalObjectExporter_StubDesc,
                          3);
            
            
            _Handle = hServer;
            
            
            _StubMsg.BufferLength = 80;
            NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char *)pssaServerObjectResolverBindings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            { *( OXID *  )_StubMsg.Buffer = *poxidServer; _StubMsg.Buffer += sizeof(*( OXID *  )0); }
            
            NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                (unsigned char *)pssaServerObjectResolverBindings,
                                (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( long *  )_StubMsg.Buffer = fApartment; _StubMsg.Buffer += sizeof(*( long *  )0); }
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[142] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&poxidInfo,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[284],
                                       (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
{             *pLocalMidOfRemote = *( MID *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( MID *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
{             *pAuthnSvc = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )&_RetVal,( unsigned long * )&_RetVal,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


/* [fault_status][comm_status] */ error_status_t ServerAllocateOXIDAndOIDs( 
    /* [in] */ handle_t hServer,
    /* [in] */ PHPROCESS phProcess,
    /* [ref][out] */ OXID *poxidServer,
    /* [in] */ long fApartment,
    /* [in] */ unsigned long cOids,
    /* [size_is][out] */ OID aOid[  ],
    /* [out] */ unsigned long *pcOidsAllocated,
    /* [ref][in] */ OXID_INFO *poxidInfo,
    /* [unique][in] */ DUALSTRINGARRAY *pdsaStringBindings,
    /* [unique][in] */ DUALSTRINGARRAY *pdsaSecurityBindings,
    /* [out] */ DWORD64 *pdwOrBindingsID,
    /* [out] */ DUALSTRINGARRAY **ppdsaOrBindings)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    error_status_t _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!poxidServer)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pcOidsAllocated)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!poxidInfo)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pdwOrBindingsID)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!ppdsaOrBindings)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ILocalObjectExporter_StubDesc,
                          4);
            
            
            _Handle = hServer;
            
            
            _StubMsg.BufferLength = 52;
            NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char *)poxidInfo,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[284] );
            
            NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char *)pdsaStringBindings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22] );
            
            NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char *)pdsaSecurityBindings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( long *  )_StubMsg.Buffer = fApartment; _StubMsg.Buffer += sizeof(*( long *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cOids; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                     (unsigned char *)poxidInfo,
                                     (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[284] );
            
            NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                (unsigned char *)pdsaStringBindings,
                                (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22] );
            
            NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                (unsigned char *)pdsaSecurityBindings,
                                (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[22] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[172] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
{             *poxidServer = *( OXID *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( OXID *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aOid,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[320],
                                          (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pcOidsAllocated = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
{             *pdwOrBindingsID = *( DWORD64 *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD64 *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&ppdsaOrBindings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[18],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )&_RetVal,( unsigned long * )&_RetVal,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


/* [fault_status][comm_status] */ error_status_t ServerAllocateOIDs( 
    /* [in] */ handle_t hServer,
    /* [in] */ PHPROCESS phProcess,
    /* [ref][in] */ OXID *poxidServer,
    /* [in] */ unsigned long cOidsReturn,
    /* [size_is][in] */ OID aOidsReturn[  ],
    /* [in] */ unsigned long cOidsAlloc,
    /* [size_is][out] */ OID aOidsAlloc[  ],
    /* [out] */ unsigned long *pcOidsAllocated)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    error_status_t _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!poxidServer)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pcOidsAllocated)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ILocalObjectExporter_StubDesc,
                          5);
            
            
            _Handle = hServer;
            
            
            _StubMsg.BufferLength = 88;
            _StubMsg.MaxCount = ( unsigned long  )cOidsReturn;
            
            NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char *)aOidsReturn,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[334] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            { *( OXID *  )_StubMsg.Buffer = *poxidServer; _StubMsg.Buffer += sizeof(*( OXID *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cOidsReturn; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.MaxCount = ( unsigned long  )cOidsReturn;
            
            NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                        (unsigned char *)aOidsReturn,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[334] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cOidsAlloc; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[216] );
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aOidsAlloc,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[344],
                                          (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pcOidsAllocated = *( unsigned long *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )&_RetVal,( unsigned long * )&_RetVal,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


/* [fault_status][comm_status] */ error_status_t ServerFreeOXIDAndOIDs( 
    /* [in] */ handle_t hServer,
    /* [in] */ PHPROCESS phProcess,
    /* [in] */ OXID oxidServer,
    /* [in] */ unsigned long cOids,
    /* [size_is][in] */ OID aOids[  ])
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    error_status_t _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ILocalObjectExporter_StubDesc,
                          6);
            
            
            _Handle = hServer;
            
            
            _StubMsg.BufferLength = 60;
            _StubMsg.MaxCount = ( unsigned long  )cOids;
            
            NdrConformantArrayBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char *)aOids,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[320] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            { *( OXID *  )_StubMsg.Buffer = oxidServer; _StubMsg.Buffer += sizeof(*( OXID *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( unsigned long *  )_StubMsg.Buffer = cOids; _StubMsg.Buffer += sizeof(*( unsigned long *  )0); }
            
            _StubMsg.MaxCount = ( unsigned long  )cOids;
            
            NdrConformantArrayMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                        (unsigned char *)aOids,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[320] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[244] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )&_RetVal,( unsigned long * )&_RetVal,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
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
    (void *)& ILocalObjectExporter___RpcClientInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    &ILocalObjectExporter__MIDL_AutoBindHandle,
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


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

