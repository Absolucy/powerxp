
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC client stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:06:01 2026
 */
/* Compiler settings for scm.idl:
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

#include "scm.h"

#define TYPE_FORMAT_STRING_SIZE   319                               
#define PROC_FORMAT_STRING_SIZE   185                               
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


/* Standard interface: ISCM, ver. 0.2,
   GUID={0x412f241e,0xc12a,0x11ce,{0xab,0xff,0x00,0x20,0xaf,0x6e,0x7a,0x17}} */

__declspec(selectany) handle_t any_handle = 0;


static const RPC_CLIENT_INTERFACE ISCM___RpcClientInterface =
    {
    sizeof(RPC_CLIENT_INTERFACE),
    {{0x412f241e,0xc12a,0x11ce,{0xab,0xff,0x00,0x20,0xaf,0x6e,0x7a,0x17}},{0,2}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    0,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE ISCM_ClientIfHandle = (RPC_IF_HANDLE)& ISCM___RpcClientInterface;

static const MIDL_STUB_DESC ISCM_StubDesc;

static RPC_BINDING_HANDLE ISCM__MIDL_AutoBindHandle;


HRESULT ServerRegisterClsid( 
    /* [in] */ handle_t hRpc,
    /* [in] */ PHPROCESS phProcess,
    /* [in] */ RegInput *pregin,
    /* [out] */ RegOutput **ppregout,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    HRESULT _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pregin)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!ppregout)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          0);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 36;
            NdrComplexStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                        (unsigned char *)pregin,
                                        (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[66] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            NdrComplexStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                      (unsigned char *)pregin,
                                      (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[66] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&ppregout,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[78],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( HRESULT *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


void ServerRevokeClsid( 
    /* [in] */ handle_t hRpc,
    /* [in] */ PHPROCESS phProcess,
    /* [in] */ RevokeClasses *prevcls,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!prevcls)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          1);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 36;
            NdrConformantStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                           (unsigned char *)prevcls,
                                           (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[136] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            NdrConformantStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                         (unsigned char *)prevcls,
                                         (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[136] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[20] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
}


void GetThreadID( 
    /* [in] */ handle_t hRpc,
    /* [out] */ DWORD *pThreadID,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pThreadID)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          2);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 0;
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[36] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pThreadID = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
}


void UpdateActivationSettings( 
    /* [in] */ handle_t hRpc,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          3);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 0;
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[48] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
}


HRESULT RegisterWindowPropInterface( 
    /* [in] */ handle_t hRpc,
    /* [in] */ DWORD_PTR hWnd,
    /* [in] */ STDOBJREF *pStd,
    /* [in] */ OXID_INFO *pOxidInfo,
    /* [out] */ DWORD_PTR *pdwCookie,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    HRESULT _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pStd)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pOxidInfo)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pdwCookie)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          4);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 116;
            NdrSimpleStructBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char *)pOxidInfo,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[198] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( DWORD_PTR *  )_StubMsg.Buffer = hWnd; _StubMsg.Buffer += sizeof(*( DWORD_PTR *  )0); }
            
            NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                     (unsigned char *)pStd,
                                     (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152] );
            
            NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                     (unsigned char *)pOxidInfo,
                                     (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[198] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[56] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pdwCookie = *( DWORD_PTR *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD_PTR *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( HRESULT *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


HRESULT GetWindowPropInterface( 
    /* [in] */ handle_t hRpc,
    /* [in] */ DWORD_PTR hWnd,
    /* [in] */ DWORD_PTR dwCookie,
    /* [in] */ BOOL fRevoke,
    /* [out] */ STDOBJREF *pStd,
    /* [out] */ OXID_INFO *pOxidInfo,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    HRESULT _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pStd)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pOxidInfo)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          5);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 24;
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( DWORD_PTR *  )_StubMsg.Buffer = hWnd; _StubMsg.Buffer += sizeof(*( DWORD_PTR *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( DWORD_PTR *  )_StubMsg.Buffer = dwCookie; _StubMsg.Buffer += sizeof(*( DWORD_PTR *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( BOOL *  )_StubMsg.Buffer = fRevoke; _StubMsg.Buffer += sizeof(*( BOOL *  )0); }
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[78] );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&pStd,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[152],
                                       (unsigned char)0 );
            
            NdrSimpleStructUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                       (unsigned char * *)&pOxidInfo,
                                       (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[198],
                                       (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( HRESULT *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


HRESULT EnableDisableDynamicIPTracking( 
    /* [in] */ handle_t hRpc,
    /* [in] */ PHPROCESS phProcess,
    /* [in] */ BOOL fEnable,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    HRESULT _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          6);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 44;
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( BOOL *  )_StubMsg.Buffer = fEnable; _StubMsg.Buffer += sizeof(*( BOOL *  )0); }
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[100] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( HRESULT *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


HRESULT GetCurrentAddrExclusionList( 
    /* [in] */ handle_t hRpc,
    /* [in] */ PHPROCESS phProcess,
    /* [out] */ DWORD *pdwNumStrings,
    /* [size_is][size_is][out] */ LPWSTR **pppszStrings,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    HRESULT _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pdwNumStrings)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!pppszStrings)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          7);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 36;
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[114] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *pdwNumStrings = *( DWORD *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&pppszStrings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[238],
                                  (unsigned char)0 );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( HRESULT *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


HRESULT SetAddrExclusionList( 
    /* [in] */ handle_t hRpc,
    /* [in] */ PHPROCESS phProcess,
    /* [in] */ DWORD dwNumStrings,
    /* [size_is][unique][in] */ LPWSTR *ppszStrings,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    HRESULT _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          8);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 44;
            _StubMsg.MaxCount = ( unsigned long  )dwNumStrings;
            
            NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char *)ppszStrings,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[276] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            { *( DWORD *  )_StubMsg.Buffer = dwNumStrings; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
            
            _StubMsg.MaxCount = ( unsigned long  )dwNumStrings;
            
            NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                (unsigned char *)ppszStrings,
                                (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[276] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[134] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( HRESULT *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


HRESULT FlushSCMBindings( 
    /* [in] */ handle_t hRpc,
    /* [in] */ PHPROCESS phProcess,
    /* [string][in] */ WCHAR *pszMachineName,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    HRESULT _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pszMachineName)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          9);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 36;
            NdrConformantStringBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                           (unsigned char *)pszMachineName,
                                           (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[312] );
            
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            NdrConformantStringMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                         (unsigned char *)pszMachineName,
                                         (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[312] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[152] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( HRESULT *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
            {
            RpcRaiseException(_Status);
            }
        }
    RpcEndExcept
    return _RetVal;
}


HRESULT RetireServer( 
    /* [in] */ handle_t hRpc,
    /* [in] */ PHPROCESS phProcess,
    /* [in] */ GUID *pguidProcessIdentifier,
    /* [fault_status][comm_status][out] */ error_status_t *prpcstat)
{

    RPC_BINDING_HANDLE _Handle	=	0;
    
    HRESULT _RetVal;
    
    RPC_MESSAGE _RpcMessage;
    
    RPC_STATUS _Status;
    
    MIDL_STUB_MESSAGE _StubMsg;
    
    RpcTryExcept
        {
        if(!pguidProcessIdentifier)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        if(!prpcstat)
            {
            RpcRaiseException(RPC_X_NULL_REF_POINTER);
            }
        RpcTryFinally
            {
            NdrClientInitializeNew(
                          ( PRPC_MESSAGE  )&_RpcMessage,
                          ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                          ( PMIDL_STUB_DESC  )&ISCM_StubDesc,
                          10);
            
            
            _Handle = hRpc;
            
            
            _StubMsg.BufferLength = 104;
            NdrGetBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg, _StubMsg.BufferLength, _Handle );
            
            NdrClientContextMarshall(
                            ( PMIDL_STUB_MESSAGE  )&_StubMsg,
                            ( NDR_CCONTEXT  )phProcess,
                            1);
            NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                     (unsigned char *)pguidProcessIdentifier,
                                     (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[16] );
            
            NdrSendReceive( (PMIDL_STUB_MESSAGE) &_StubMsg, (unsigned char *) _StubMsg.Buffer );
            
            _StubMsg.BufferStart = (unsigned char *) _RpcMessage.Buffer; 
            _StubMsg.BufferEnd   = _StubMsg.BufferStart + _RpcMessage.BufferLength;
            
            if ( (_RpcMessage.DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[168] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
{             *prpcstat = *( error_status_t *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
            
            if(_StubMsg.Buffer + 4 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             _RetVal = *( HRESULT *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( HRESULT *  )0); }
            
            }
        RpcFinally
            {
            NdrFreeBuffer( (PMIDL_STUB_MESSAGE) &_StubMsg );
            
            }
        RpcEndFinally
        
        }
    RpcExcept( 1 )
        {
        if(_Status = NdrMapCommAndFaultStatus(( PMIDL_STUB_MESSAGE  )&_StubMsg,( unsigned long * )prpcstat,( unsigned long * )prpcstat,RpcExceptionCode()))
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
/*  6 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/*  8 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 10 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 12 */	NdrFcShort( 0x4e ),	/* Type Offset=78 */
/* 14 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 16 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 18 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 20 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 22 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 24 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 26 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 28 */	NdrFcShort( 0x6c ),	/* Type Offset=108 */
/* 30 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 32 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 34 */	0x5b,		/* FC_END */
			0x5c,		/* FC_PAD */
/* 36 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 38 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 40 */	NdrFcShort( 0x90 ),	/* Type Offset=144 */
/* 42 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 44 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 46 */	0x5b,		/* FC_END */
			0x5c,		/* FC_PAD */
/* 48 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 50 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 52 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 54 */	0x5b,		/* FC_END */
			0x5c,		/* FC_PAD */
/* 56 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 58 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 60 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 62 */	NdrFcShort( 0x94 ),	/* Type Offset=148 */
/* 64 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 66 */	NdrFcShort( 0xa6 ),	/* Type Offset=166 */
/* 68 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 70 */	NdrFcShort( 0x90 ),	/* Type Offset=144 */
/* 72 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 74 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 76 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 78 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 80 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 82 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 84 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 86 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 88 */	NdrFcShort( 0xe6 ),	/* Type Offset=230 */
/* 90 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 92 */	NdrFcShort( 0xea ),	/* Type Offset=234 */
/* 94 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 96 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 98 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 100 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 102 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 104 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 106 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 108 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 110 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 112 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 114 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 116 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 118 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 120 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 122 */	NdrFcShort( 0x90 ),	/* Type Offset=144 */
/* 124 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 126 */	NdrFcShort( 0xee ),	/* Type Offset=238 */
/* 128 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 130 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 132 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 134 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 136 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 138 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 140 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 142 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 144 */	NdrFcShort( 0x114 ),	/* Type Offset=276 */
/* 146 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 148 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 150 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 152 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 154 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 156 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 158 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 160 */	NdrFcShort( 0x136 ),	/* Type Offset=310 */
/* 162 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 164 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 166 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x8,		/* FC_LONG */
/* 168 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 170 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 172 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 174 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 176 */	NdrFcShort( 0x13a ),	/* Type Offset=314 */
/* 178 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 180 */	NdrFcShort( 0x68 ),	/* Type Offset=104 */
/* 182 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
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
			0x11, 0x0,	/* FC_RP */
/*  8 */	NdrFcShort( 0x3a ),	/* Offset= 58 (66) */
/* 10 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/* 12 */	NdrFcShort( 0x8 ),	/* 8 */
/* 14 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 16 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 18 */	NdrFcShort( 0x10 ),	/* 16 */
/* 20 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 22 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 24 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (10) */
			0x5b,		/* FC_END */
/* 28 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 30 */	NdrFcShort( 0x30 ),	/* 48 */
/* 32 */	NdrFcShort( 0x0 ),	/* 0 */
/* 34 */	NdrFcShort( 0x0 ),	/* Offset= 0 (34) */
/* 36 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 38 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (16) */
/* 40 */	0xb,		/* FC_HYPER */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 42 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffe5 ),	/* Offset= -27 (16) */
			0x8,		/* FC_LONG */
/* 46 */	0x40,		/* FC_STRUCTPAD4 */
			0x5b,		/* FC_END */
/* 48 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x7,		/* 7 */
/* 50 */	NdrFcShort( 0x0 ),	/* 0 */
/* 52 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 54 */	NdrFcShort( 0xfff8 ),	/* -8 */
/* 56 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 60 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 62 */	NdrFcShort( 0xffffffde ),	/* Offset= -34 (28) */
/* 64 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 66 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 68 */	NdrFcShort( 0x8 ),	/* 8 */
/* 70 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (48) */
/* 72 */	NdrFcShort( 0x0 ),	/* Offset= 0 (72) */
/* 74 */	0x8,		/* FC_LONG */
			0x40,		/* FC_STRUCTPAD4 */
/* 76 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 78 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 80 */	NdrFcShort( 0x2 ),	/* Offset= 2 (82) */
/* 82 */	
			0x12, 0x0,	/* FC_UP */
/* 84 */	NdrFcShort( 0xc ),	/* Offset= 12 (96) */
/* 86 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 88 */	NdrFcShort( 0x4 ),	/* 4 */
/* 90 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 92 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 94 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 96 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 98 */	NdrFcShort( 0x4 ),	/* 4 */
/* 100 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (86) */
/* 102 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 104 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 106 */	0x10,		/* FC_ERROR_STATUS_T */
			0x5c,		/* FC_PAD */
/* 108 */	
			0x11, 0x0,	/* FC_RP */
/* 110 */	NdrFcShort( 0x1a ),	/* Offset= 26 (136) */
/* 112 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 114 */	NdrFcShort( 0x14 ),	/* 20 */
/* 116 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 118 */	NdrFcShort( 0xffffff9a ),	/* Offset= -102 (16) */
/* 120 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 122 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 124 */	NdrFcShort( 0x14 ),	/* 20 */
/* 126 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 128 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 130 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 132 */	NdrFcShort( 0xffffffec ),	/* Offset= -20 (112) */
/* 134 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 136 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 138 */	NdrFcShort( 0x4 ),	/* 4 */
/* 140 */	NdrFcShort( 0xffffffee ),	/* Offset= -18 (122) */
/* 142 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 144 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 146 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 148 */	
			0x11, 0x0,	/* FC_RP */
/* 150 */	NdrFcShort( 0x2 ),	/* Offset= 2 (152) */
/* 152 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 154 */	NdrFcShort( 0x28 ),	/* 40 */
/* 156 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 158 */	0xb,		/* FC_HYPER */
			0xb,		/* FC_HYPER */
/* 160 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 162 */	NdrFcShort( 0xffffff6e ),	/* Offset= -146 (16) */
/* 164 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 166 */	
			0x11, 0x0,	/* FC_RP */
/* 168 */	NdrFcShort( 0x1e ),	/* Offset= 30 (198) */
/* 170 */	
			0x15,		/* FC_STRUCT */
			0x1,		/* 1 */
/* 172 */	NdrFcShort( 0x4 ),	/* 4 */
/* 174 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 176 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 178 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 180 */	NdrFcShort( 0x2 ),	/* 2 */
/* 182 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 184 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 186 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 188 */	
			0x17,		/* FC_CSTRUCT */
			0x1,		/* 1 */
/* 190 */	NdrFcShort( 0x4 ),	/* 4 */
/* 192 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (178) */
/* 194 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 196 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 198 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 200 */	NdrFcShort( 0x28 ),	/* 40 */
/* 202 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 204 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 206 */	NdrFcShort( 0x24 ),	/* 36 */
/* 208 */	NdrFcShort( 0x24 ),	/* 36 */
/* 210 */	0x12, 0x0,	/* FC_UP */
/* 212 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (188) */
/* 214 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 216 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 218 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 220 */	NdrFcShort( 0xffffffce ),	/* Offset= -50 (170) */
/* 222 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 224 */	NdrFcShort( 0xffffff30 ),	/* Offset= -208 (16) */
/* 226 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 228 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 230 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 232 */	NdrFcShort( 0xffffffb0 ),	/* Offset= -80 (152) */
/* 234 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 236 */	NdrFcShort( 0xffffffda ),	/* Offset= -38 (198) */
/* 238 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 240 */	NdrFcShort( 0x2 ),	/* Offset= 2 (242) */
/* 242 */	
			0x12, 0x0,	/* FC_UP */
/* 244 */	NdrFcShort( 0x2 ),	/* Offset= 2 (246) */
/* 246 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 248 */	NdrFcShort( 0x4 ),	/* 4 */
/* 250 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 252 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 254 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 256 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 258 */	NdrFcShort( 0x4 ),	/* 4 */
/* 260 */	NdrFcShort( 0x0 ),	/* 0 */
/* 262 */	NdrFcShort( 0x1 ),	/* 1 */
/* 264 */	NdrFcShort( 0x0 ),	/* 0 */
/* 266 */	NdrFcShort( 0x0 ),	/* 0 */
/* 268 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 270 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 272 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 274 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 276 */	
			0x12, 0x0,	/* FC_UP */
/* 278 */	NdrFcShort( 0x2 ),	/* Offset= 2 (280) */
/* 280 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 282 */	NdrFcShort( 0x4 ),	/* 4 */
/* 284 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 286 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 288 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 290 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 292 */	NdrFcShort( 0x4 ),	/* 4 */
/* 294 */	NdrFcShort( 0x0 ),	/* 0 */
/* 296 */	NdrFcShort( 0x1 ),	/* 1 */
/* 298 */	NdrFcShort( 0x0 ),	/* 0 */
/* 300 */	NdrFcShort( 0x0 ),	/* 0 */
/* 302 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 304 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 306 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 308 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 310 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 312 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 314 */	
			0x11, 0x0,	/* FC_RP */
/* 316 */	NdrFcShort( 0xfffffed4 ),	/* Offset= -300 (16) */

			0x0
        }
    };

static const unsigned short ISCM_FormatStringOffsetTable[] =
    {
    0,
    20,
    36,
    48,
    56,
    78,
    100,
    114,
    134,
    152,
    168
    };


static const MIDL_STUB_DESC ISCM_StubDesc = 
    {
    (void *)& ISCM___RpcClientInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    &any_handle,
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

