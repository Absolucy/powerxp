
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC server stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:03:39 2026
 */
/* Compiler settings for objex.idl:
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
#include "objex.h"

#define TYPE_FORMAT_STRING_SIZE   115                               
#define PROC_FORMAT_STRING_SIZE   161                               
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

/* Standard interface: IObjectExporter, ver. 0.0,
   GUID={0x99fcfec4,0x5260,0x101b,{0xbb,0xcb,0x00,0xaa,0x00,0x21,0x34,0x7a}} */


extern const MIDL_SERVER_INFO IObjectExporter_ServerInfo;

extern RPC_DISPATCH_TABLE IObjectExporter_DispatchTable;

static const RPC_SERVER_INTERFACE IObjectExporter___RpcServerInterface =
    {
    sizeof(RPC_SERVER_INTERFACE),
    {{0x99fcfec4,0x5260,0x101b,{0xbb,0xcb,0x00,0xaa,0x00,0x21,0x34,0x7a}},{0,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    &IObjectExporter_DispatchTable,
    0,
    0,
    0,
    &IObjectExporter_ServerInfo,
    0x04000000
    };
RPC_IF_HANDLE _IObjectExporter_ServerIfHandle = (RPC_IF_HANDLE)& IObjectExporter___RpcServerInterface;

static const MIDL_STUB_DESC IObjectExporter_StubDesc;

void __RPC_STUB
IObjectExporter_ResolveOxid(
    PRPC_MESSAGE _pRpcMessage )
{
    DUALSTRINGARRAY *_M4;
    DWORD _M5	=	0;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    IPID _pipidRemUnknownM;
    unsigned short ( *arRequestedProtseqs )[  ];
    unsigned short cRequestedProtseqs;
    handle_t hRpc;
    DWORD *pAuthnHint;
    OXID *pOxid;
    IPID *pipidRemUnknown;
    DUALSTRINGARRAY **ppdsaOxidBindings;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IObjectExporter_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pOxid = 0;
    cRequestedProtseqs = 0;
    arRequestedProtseqs = 0;
    ppdsaOxidBindings = 0;
    pipidRemUnknown = 0;
    pAuthnHint = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            pOxid = ( OXID * )_StubMsg.Buffer;
            _StubMsg.Buffer += sizeof( OXID  );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
            
            if(_StubMsg.Buffer + 2 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cRequestedProtseqs = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&arRequestedProtseqs,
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
        ppdsaOxidBindings = &_M4;
        _M4 = 0;
        pipidRemUnknown = &_pipidRemUnknownM;
        pAuthnHint = &_M5;
        
        _RetVal = _ResolveOxid(
                       hRpc,
                       pOxid,
                       cRequestedProtseqs,
                       *arRequestedProtseqs,
                       ppdsaOxidBindings,
                       pipidRemUnknown,
                       pAuthnHint);
        
        _StubMsg.BufferLength = 104;
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaOxidBindings,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[16] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaOxidBindings,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[16] );
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)pipidRemUnknown,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[54] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pAuthnHint; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaOxidBindings,
                        &__MIDL_TypeFormatString.Format[16] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IObjectExporter_SimplePing(
    PRPC_MESSAGE _pRpcMessage )
{
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t hRpc;
    SETID *pSetId;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IObjectExporter_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pSetId = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[26] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            pSetId = ( SETID * )_StubMsg.Buffer;
            _StubMsg.Buffer += sizeof( SETID  );
            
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
        
        _RetVal = _SimplePing(hRpc,pSetId);
        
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

void __RPC_STUB
IObjectExporter_ComplexPing(
    PRPC_MESSAGE _pRpcMessage )
{
    OID ( *AddToSet )[  ];
    OID ( *DelFromSet )[  ];
    unsigned short SequenceNum;
    unsigned short _M6	=	0;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    unsigned short cAddToSet;
    unsigned short cDelFromSet;
    handle_t hRpc;
    unsigned short *pPingBackoffFactor;
    SETID *pSetId;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IObjectExporter_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pSetId = 0;
    SequenceNum = 0;
    cAddToSet = 0;
    cDelFromSet = 0;
    AddToSet = 0;
    DelFromSet = 0;
    pPingBackoffFactor = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[34] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            pSetId = ( SETID * )_StubMsg.Buffer;
            _StubMsg.Buffer += sizeof( SETID  );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
            
            if(_StubMsg.Buffer + 2 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             SequenceNum = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
            
            if(_StubMsg.Buffer + 2 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cAddToSet = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
            
            if(_StubMsg.Buffer + 2 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cDelFromSet = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&AddToSet,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[70],
                                  (unsigned char)0 );
            
            NdrPointerUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                  (unsigned char * *)&DelFromSet,
                                  (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[84],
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
        pPingBackoffFactor = &_M6;
        
        _RetVal = _ComplexPing(
                       hRpc,
                       pSetId,
                       SequenceNum,
                       cAddToSet,
                       cDelFromSet,
                       *AddToSet,
                       *DelFromSet,
                       pPingBackoffFactor);
        
        _StubMsg.BufferLength = 70;
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
        { *( SETID *  )_StubMsg.Buffer = *pSetId; _StubMsg.Buffer += sizeof(*( SETID *  )0); }
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
        { *( unsigned short *  )_StubMsg.Buffer = *pPingBackoffFactor; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
        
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
IObjectExporter_ResolveOxid2(
    PRPC_MESSAGE _pRpcMessage )
{
    DUALSTRINGARRAY *_M7;
    DWORD _M8	=	0;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    COMVERSION _pComVersionM;
    IPID _pipidRemUnknownM;
    unsigned short ( *arRequestedProtseqs )[  ];
    unsigned short cRequestedProtseqs;
    handle_t hRpc;
    DWORD *pAuthnHint;
    COMVERSION *pComVersion;
    OXID *pOxid;
    IPID *pipidRemUnknown;
    DUALSTRINGARRAY **ppdsaOxidBindings;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IObjectExporter_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    pOxid = 0;
    cRequestedProtseqs = 0;
    arRequestedProtseqs = 0;
    ppdsaOxidBindings = 0;
    pipidRemUnknown = 0;
    pAuthnHint = 0;
    pComVersion = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[86] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 7) & ~ 0x7);
            pOxid = ( OXID * )_StubMsg.Buffer;
            _StubMsg.Buffer += sizeof( OXID  );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
            
            if(_StubMsg.Buffer + 2 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cRequestedProtseqs = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&arRequestedProtseqs,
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
        ppdsaOxidBindings = &_M7;
        _M7 = 0;
        pipidRemUnknown = &_pipidRemUnknownM;
        pAuthnHint = &_M8;
        pComVersion = &_pComVersionM;
        
        _RetVal = _ResolveOxid2(
                        hRpc,
                        pOxid,
                        cRequestedProtseqs,
                        *arRequestedProtseqs,
                        ppdsaOxidBindings,
                        pipidRemUnknown,
                        pAuthnHint,
                        pComVersion);
        
        _StubMsg.BufferLength = 144;
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaOxidBindings,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[16] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaOxidBindings,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[16] );
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)pipidRemUnknown,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[54] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( DWORD *  )_StubMsg.Buffer = *pAuthnHint; _StubMsg.Buffer += sizeof(*( DWORD *  )0); }
        
        NdrSimpleStructMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                                 (unsigned char *)pComVersion,
                                 (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[106] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaOxidBindings,
                        &__MIDL_TypeFormatString.Format[16] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}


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
			0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/*  2 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/*  4 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/*  6 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x6,		/* FC_SHORT */
/*  8 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 10 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 12 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 14 */	NdrFcShort( 0x10 ),	/* Type Offset=16 */
/* 16 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 18 */	NdrFcShort( 0x2c ),	/* Type Offset=44 */
/* 20 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 22 */	NdrFcShort( 0x42 ),	/* Type Offset=66 */
/* 24 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 26 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 28 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 30 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 32 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 34 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 36 */	
			0x50,		/* FC_IN_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 38 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 40 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x6,		/* FC_SHORT */
/* 42 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x6,		/* FC_SHORT */
/* 44 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x6,		/* FC_SHORT */
/* 46 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 48 */	NdrFcShort( 0x46 ),	/* Type Offset=70 */
/* 50 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 52 */	NdrFcShort( 0x54 ),	/* Type Offset=84 */
/* 54 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 56 */	NdrFcShort( 0x62 ),	/* Type Offset=98 */
/* 58 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */

	/* Procedure ServerAlive */

/* 60 */	0x0,		/* 0 */
			0x68,		/* Old Flags:  comm or fault/decode */
/* 62 */	NdrFcLong( 0x1 ),	/* 1 */
/* 66 */	NdrFcShort( 0x3 ),	/* 3 */
/* 68 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 70 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 72 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 74 */	NdrFcShort( 0x0 ),	/* 0 */
/* 76 */	NdrFcShort( 0x8 ),	/* 8 */
/* 78 */	0x84,		/* Oi2 Flags:  has return, has async handle */
			0x1,		/* 1 */

	/* Parameter hRpc */

/* 80 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 82 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 84 */	0x10,		/* FC_ERROR_STATUS_T */
			0x0,		/* 0 */

	/* Return value */

/* 86 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 88 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 90 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 92 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x6,		/* FC_SHORT */
/* 94 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 96 */	NdrFcShort( 0x6 ),	/* Type Offset=6 */
/* 98 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 100 */	NdrFcShort( 0x10 ),	/* Type Offset=16 */
/* 102 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 104 */	NdrFcShort( 0x2c ),	/* Type Offset=44 */
/* 106 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 108 */	NdrFcShort( 0x42 ),	/* Type Offset=66 */
/* 110 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 112 */	NdrFcShort( 0x66 ),	/* Type Offset=102 */
/* 114 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */

	/* Procedure ServerAlive2 */

/* 116 */	0x0,		/* 0 */
			0x68,		/* Old Flags:  comm or fault/decode */
/* 118 */	NdrFcLong( 0x1 ),	/* 1 */
/* 122 */	NdrFcShort( 0x5 ),	/* 5 */
/* 124 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 126 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 128 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 130 */	NdrFcShort( 0x0 ),	/* 0 */
/* 132 */	NdrFcShort( 0x4c ),	/* 76 */
/* 134 */	0x85,		/* Oi2 Flags:  srv must size, has return, has async handle */
			0x4,		/* 4 */

	/* Parameter hRpc */

/* 136 */	NdrFcShort( 0x2112 ),	/* Flags:  must free, out, simple ref, srv alloc size=8 */
/* 138 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 140 */	NdrFcShort( 0x6a ),	/* Type Offset=106 */

	/* Parameter pComVersion */

/* 142 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 144 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 146 */	NdrFcShort( 0x10 ),	/* Type Offset=16 */

	/* Parameter ppdsaOrBindings */

/* 148 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 150 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 152 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pReserved */

/* 154 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 156 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 158 */	0x10,		/* FC_ERROR_STATUS_T */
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
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/*  4 */	0xb,		/* FC_HYPER */
			0x5c,		/* FC_PAD */
/*  6 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/*  8 */	NdrFcShort( 0x2 ),	/* 2 */
/* 10 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 12 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 14 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 16 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 18 */	NdrFcShort( 0x2 ),	/* Offset= 2 (20) */
/* 20 */	
			0x12, 0x0,	/* FC_UP */
/* 22 */	NdrFcShort( 0xc ),	/* Offset= 12 (34) */
/* 24 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 26 */	NdrFcShort( 0x2 ),	/* 2 */
/* 28 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 30 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 32 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 34 */	
			0x17,		/* FC_CSTRUCT */
			0x1,		/* 1 */
/* 36 */	NdrFcShort( 0x4 ),	/* 4 */
/* 38 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (24) */
/* 40 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 42 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 44 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 46 */	NdrFcShort( 0x8 ),	/* Offset= 8 (54) */
/* 48 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/* 50 */	NdrFcShort( 0x8 ),	/* 8 */
/* 52 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 54 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 56 */	NdrFcShort( 0x10 ),	/* 16 */
/* 58 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 60 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 62 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (48) */
			0x5b,		/* FC_END */
/* 66 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 68 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 70 */	
			0x12,		/* FC_UP */
			0x0,		/* 0 */
/* 72 */	NdrFcShort( 0x2 ),	/* Offset= 2 (74) */
/* 74 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 76 */	NdrFcShort( 0x8 ),	/* 8 */
/* 78 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 80 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 82 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 84 */	
			0x12,		/* FC_UP */
			0x0,		/* 0 */
/* 86 */	NdrFcShort( 0x2 ),	/* Offset= 2 (88) */
/* 88 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 90 */	NdrFcShort( 0x8 ),	/* 8 */
/* 92 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 94 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 96 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 98 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 100 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 102 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 104 */	NdrFcShort( 0x2 ),	/* Offset= 2 (106) */
/* 106 */	
			0x15,		/* FC_STRUCT */
			0x1,		/* 1 */
/* 108 */	NdrFcShort( 0x4 ),	/* 4 */
/* 110 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 112 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */

			0x0
        }
    };

static const unsigned short IObjectExporter_FormatStringOffsetTable[] =
    {
    0,
    26,
    34,
    60,
    86,
    116
    };


static const MIDL_STUB_DESC IObjectExporter_StubDesc = 
    {
    (void *)& IObjectExporter___RpcServerInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    0,
    0,
    0,
    0,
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

static RPC_DISPATCH_FUNCTION IObjectExporter_table[] =
    {
    IObjectExporter_ResolveOxid,
    IObjectExporter_SimplePing,
    IObjectExporter_ComplexPing,
    NdrAsyncServerCall,
    IObjectExporter_ResolveOxid2,
    NdrAsyncServerCall,
    0
    };
RPC_DISPATCH_TABLE IObjectExporter_DispatchTable = 
    {
    6,
    IObjectExporter_table
    };

static const SERVER_ROUTINE IObjectExporter_ServerRoutineTable[] = 
    {
    (SERVER_ROUTINE)_ResolveOxid,
    (SERVER_ROUTINE)_SimplePing,
    (SERVER_ROUTINE)_ComplexPing,
    (SERVER_ROUTINE)_ServerAlive,
    (SERVER_ROUTINE)_ResolveOxid2,
    (SERVER_ROUTINE)_ServerAlive2
    };

static const MIDL_SERVER_INFO IObjectExporter_ServerInfo = 
    {
    &IObjectExporter_StubDesc,
    IObjectExporter_ServerRoutineTable,
    __MIDL_ProcFormatString.Format,
    IObjectExporter_FormatStringOffsetTable,
    0,
    0,
    0,
    0};


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

