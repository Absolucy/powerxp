
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC server stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:04:47 2026
 */
/* Compiler settings for orcb.idl:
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
#include "orcb.h"

#define TYPE_FORMAT_STRING_SIZE   49                                
#define PROC_FORMAT_STRING_SIZE   79                                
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

/* Standard interface: IOrCallback, ver. 0.0,
   GUID={0x18f70770,0x8e64,0x11cf,{0x9a,0xf1,0x00,0x20,0xaf,0x6e,0x72,0xf4}} */


extern const MIDL_SERVER_INFO IOrCallback_ServerInfo;

extern RPC_DISPATCH_TABLE IOrCallback_DispatchTable;

static const RPC_SERVER_INTERFACE IOrCallback___RpcServerInterface =
    {
    sizeof(RPC_SERVER_INTERFACE),
    {{0x18f70770,0x8e64,0x11cf,{0x9a,0xf1,0x00,0x20,0xaf,0x6e,0x72,0xf4}},{0,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    &IOrCallback_DispatchTable,
    0,
    0,
    0,
    &IOrCallback_ServerInfo,
    0x04000000
    };
RPC_IF_HANDLE _IOrCallback_ServerIfHandle = (RPC_IF_HANDLE)& IOrCallback___RpcServerInterface;

static const MIDL_STUB_DESC IOrCallback_StubDesc;

void __RPC_STUB
IOrCallback_UseProtseq(
    PRPC_MESSAGE _pRpcMessage )
{
    DUALSTRINGARRAY *_M1;
    DUALSTRINGARRAY *_M2;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    handle_t hRpc;
    DUALSTRINGARRAY **ppdsaNewBindings;
    DUALSTRINGARRAY **ppdsaNewSecurity;
    unsigned short wTowerId;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IOrCallback_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    wTowerId = 0;
    ppdsaNewBindings = 0;
    ppdsaNewSecurity = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
            
            if(_StubMsg.Buffer + 2 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             wTowerId = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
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
        ppdsaNewBindings = &_M1;
        _M1 = 0;
        ppdsaNewSecurity = &_M2;
        _M2 = 0;
        
        _RetVal = _UseProtseq(
                      hRpc,
                      wTowerId,
                      ppdsaNewBindings,
                      ppdsaNewSecurity);
        
        _StubMsg.BufferLength = 8;
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaNewBindings,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2] );
        
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaNewSecurity,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaNewBindings,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2] );
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaNewSecurity,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaNewBindings,
                        &__MIDL_TypeFormatString.Format[2] );
        
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaNewSecurity,
                        &__MIDL_TypeFormatString.Format[2] );
        
        }
    RpcEndFinally
    _pRpcMessage->BufferLength = 
        (unsigned int)(_StubMsg.Buffer - (unsigned char *)_pRpcMessage->Buffer);
    
}

void __RPC_STUB
IOrCallback_GetCustomProtseqInfo(
    PRPC_MESSAGE _pRpcMessage )
{
    DUALSTRINGARRAY *_M3;
    error_status_t _RetVal;
    MIDL_STUB_MESSAGE _StubMsg;
    unsigned short ( *aMachineProtseqs )[  ];
    unsigned short cMachineProtseqs;
    handle_t hRpc;
    DUALSTRINGARRAY **ppdsaCustomProtseqs;
    RPC_STATUS _Status;
    
    ((void)(_Status));
    NdrServerInitializeNew(
                          _pRpcMessage,
                          &_StubMsg,
                          &IOrCallback_StubDesc);
    
    hRpc = _pRpcMessage->Handle;
    cMachineProtseqs = 0;
    aMachineProtseqs = 0;
    ppdsaCustomProtseqs = 0;
    RpcTryFinally
        {
        RpcTryExcept
            {
            if ( (_pRpcMessage->DataRepresentation & 0X0000FFFFUL) != NDR_LOCAL_DATA_REPRESENTATION )
                NdrConvert( (PMIDL_STUB_MESSAGE) &_StubMsg, (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[14] );
            
            _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 1) & ~ 0x1);
            
            if(_StubMsg.Buffer + 2 > _StubMsg.BufferEnd)
                {
                RpcRaiseException(RPC_X_BAD_STUB_DATA);
                }
{             cMachineProtseqs = *( unsigned short *  )_StubMsg.Buffer; _StubMsg.Buffer += sizeof(*( unsigned short *  )0); }
            
            NdrConformantArrayUnmarshall( (PMIDL_STUB_MESSAGE) &_StubMsg,
                                          (unsigned char * *)&aMachineProtseqs,
                                          (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[30],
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
        ppdsaCustomProtseqs = &_M3;
        _M3 = 0;
        
        _RetVal = _GetCustomProtseqInfo(
                                hRpc,
                                cMachineProtseqs,
                                *aMachineProtseqs,
                                ppdsaCustomProtseqs);
        
        _StubMsg.BufferLength = 8;
        NdrPointerBufferSize( (PMIDL_STUB_MESSAGE) &_StubMsg,
                              (unsigned char *)ppdsaCustomProtseqs,
                              (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2] );
        
        _pRpcMessage->BufferLength = _StubMsg.BufferLength;
        
        _Status = I_RpcGetBuffer( _pRpcMessage ); 
        if ( _Status )
            RpcRaiseException( _Status );
        
        _StubMsg.Buffer = (unsigned char *) _pRpcMessage->Buffer;
        
        NdrPointerMarshall( (PMIDL_STUB_MESSAGE)& _StubMsg,
                            (unsigned char *)ppdsaCustomProtseqs,
                            (PFORMAT_STRING) &__MIDL_TypeFormatString.Format[2] );
        
        _StubMsg.Buffer = (unsigned char *)(((long)_StubMsg.Buffer + 3) & ~ 0x3);
        { *( error_status_t *  )_StubMsg.Buffer = _RetVal; _StubMsg.Buffer += sizeof(*( error_status_t *  )0); }
        
        }
    RpcFinally
        {
        NdrPointerFree( &_StubMsg,
                        (unsigned char *)ppdsaCustomProtseqs,
                        &__MIDL_TypeFormatString.Format[2] );
        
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
/*  2 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x6,		/* FC_SHORT */
/*  4 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/*  6 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/*  8 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 10 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 12 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */
/* 14 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0xf,		/* FC_IGNORE */
/* 16 */	0x4e,		/* FC_IN_PARAM_BASETYPE */
			0x6,		/* FC_SHORT */
/* 18 */	
			0x4d,		/* FC_IN_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 20 */	NdrFcShort( 0x1e ),	/* Type Offset=30 */
/* 22 */	
			0x51,		/* FC_OUT_PARAM */
			0x1,		/* x86 stack size = 1 */
/* 24 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */
/* 26 */	0x53,		/* FC_RETURN_PARAM_BASETYPE */
			0x10,		/* FC_ERROR_STATUS_T */

	/* Procedure UpdateResolverBindings */

/* 28 */	0x0,		/* 0 */
			0x68,		/* Old Flags:  comm or fault/decode */
/* 30 */	NdrFcLong( 0x0 ),	/* 0 */
/* 34 */	NdrFcShort( 0x2 ),	/* 2 */
/* 36 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 38 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 40 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 42 */	NdrFcShort( 0x24 ),	/* 36 */
/* 44 */	NdrFcShort( 0x2c ),	/* 44 */
/* 46 */	0x87,		/* Oi2 Flags:  srv must size, clt must size, has return, has async handle */
			0x5,		/* 5 */

	/* Parameter hRpc */

/* 48 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 50 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 52 */	NdrFcShort( 0x14 ),	/* Type Offset=20 */

	/* Parameter pdsaResolverBindings */

/* 54 */	NdrFcShort( 0x158 ),	/* Flags:  in, out, base type, simple ref, */
/* 56 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 58 */	0xb,		/* FC_HYPER */
			0x0,		/* 0 */

	/* Parameter pdwBindingsID */

/* 60 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 62 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 64 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */

	/* Parameter ppdsaNewBindings */

/* 66 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 68 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 70 */	NdrFcShort( 0x2 ),	/* Type Offset=2 */

	/* Parameter ppdsaNewSecurity */

/* 72 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 74 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 76 */	0x10,		/* FC_ERROR_STATUS_T */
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
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/*  4 */	NdrFcShort( 0x2 ),	/* Offset= 2 (6) */
/*  6 */	
			0x12, 0x0,	/* FC_UP */
/*  8 */	NdrFcShort( 0xc ),	/* Offset= 12 (20) */
/* 10 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 12 */	NdrFcShort( 0x2 ),	/* 2 */
/* 14 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 16 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 18 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 20 */	
			0x17,		/* FC_CSTRUCT */
			0x1,		/* 1 */
/* 22 */	NdrFcShort( 0x4 ),	/* 4 */
/* 24 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (10) */
/* 26 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 28 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 30 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 32 */	NdrFcShort( 0x2 ),	/* 2 */
/* 34 */	0x27,		/* Corr desc:  parameter, FC_USHORT */
			0x0,		/*  */
/* 36 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 38 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 40 */	
			0x11, 0x0,	/* FC_RP */
/* 42 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (20) */
/* 44 */	
			0x11, 0x8,	/* FC_RP [simple_pointer] */
/* 46 */	0xb,		/* FC_HYPER */
			0x5c,		/* FC_PAD */

			0x0
        }
    };

static const unsigned short IOrCallback_FormatStringOffsetTable[] =
    {
    0,
    14,
    28
    };


static const MIDL_STUB_DESC IOrCallback_StubDesc = 
    {
    (void *)& IOrCallback___RpcServerInterface,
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

static RPC_DISPATCH_FUNCTION IOrCallback_table[] =
    {
    IOrCallback_UseProtseq,
    IOrCallback_GetCustomProtseqInfo,
    NdrAsyncServerCall,
    0
    };
RPC_DISPATCH_TABLE IOrCallback_DispatchTable = 
    {
    3,
    IOrCallback_table
    };

static const SERVER_ROUTINE IOrCallback_ServerRoutineTable[] = 
    {
    (SERVER_ROUTINE)_UseProtseq,
    (SERVER_ROUTINE)_GetCustomProtseqInfo,
    (SERVER_ROUTINE)_UpdateResolverBindings
    };

static const MIDL_SERVER_INFO IOrCallback_ServerInfo = 
    {
    &IOrCallback_StubDesc,
    IOrCallback_ServerRoutineTable,
    __MIDL_ProcFormatString.Format,
    IOrCallback_FormatStringOffsetTable,
    0,
    0,
    0,
    0};


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

