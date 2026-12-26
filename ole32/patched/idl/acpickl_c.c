
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC client stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:06:28 2026
 */
/* Compiler settings for acpickl.idl:
    Oicf, W1, Zp8, env=Win32 (32b run)
    protocol : dce , ms_ext, c_ext, oldnames
    error checks: allocation ref bounds_check enum stub_data 
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
//@@MIDL_FILE_HEADING(  )

#if !defined(_M_IA64) && !defined(_M_AMD64)
#include <string.h>

#include "acpickl.h"

#define TYPE_FORMAT_STRING_SIZE   115                               
#define PROC_FORMAT_STRING_SIZE   1                                 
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


/* Pickling interface: AccCntrlPickle, ver. 1.0,
   GUID={0x52c0e9e2,0xc0c0,0x11cf,{0xae,0xec,0x00,0xaa,0x00,0x44,0xfb,0x89}} */



static const RPC_CLIENT_INTERFACE AccCntrlPickle___RpcClientInterface =
    {
    sizeof(RPC_CLIENT_INTERFACE),
    {{0x52c0e9e2,0xc0c0,0x11cf,{0xae,0xec,0x00,0xaa,0x00,0x44,0xfb,0x89}},{1,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    0,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE AccCntrlPickle_ClientIfHandle = (RPC_IF_HANDLE)& AccCntrlPickle___RpcClientInterface;

static const MIDL_STUB_DESC AccCntrlPickle_StubDesc;

static RPC_BINDING_HANDLE AccCntrlPickle__MIDL_AutoBindHandle;

static MIDL_TYPE_PICKLING_INFO __MIDL_TypePicklingInfo =
    {
    0x33205054, /* Signature & version: TP 1 */
    0x1, /* Flags: Oicf */
    0,
    0,
    0,
    };

size_t
STREAM_ACE_AlignSize(
    handle_t _MidlEsHandle,
    STREAM_ACE * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &AccCntrlPickle_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[42],
                        _pType);
}

void
STREAM_ACE_Encode(
    handle_t _MidlEsHandle,
    STREAM_ACE * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &AccCntrlPickle_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[42],
                     _pType);
}

void
STREAM_ACE_Decode(
    handle_t _MidlEsHandle,
    STREAM_ACE * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &AccCntrlPickle_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[42],
                     _pType);
}

void
STREAM_ACE_Free(
    handle_t _MidlEsHandle,
    STREAM_ACE * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &AccCntrlPickle_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[42],
                   _pType);
}

size_t
STREAM_ACL_AlignSize(
    handle_t _MidlEsHandle,
    STREAM_ACL * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &AccCntrlPickle_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[84],
                        _pType);
}

void
STREAM_ACL_Encode(
    handle_t _MidlEsHandle,
    STREAM_ACL * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &AccCntrlPickle_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[84],
                     _pType);
}

void
STREAM_ACL_Decode(
    handle_t _MidlEsHandle,
    STREAM_ACL * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &AccCntrlPickle_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[84],
                     _pType);
}

void
STREAM_ACL_Free(
    handle_t _MidlEsHandle,
    STREAM_ACL * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &AccCntrlPickle_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[84],
                   _pType);
}

size_t
STREAM_HEADER_AlignSize(
    handle_t _MidlEsHandle,
    STREAM_HEADER * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &AccCntrlPickle_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[106],
                        _pType);
}

void
STREAM_HEADER_Encode(
    handle_t _MidlEsHandle,
    STREAM_HEADER * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &AccCntrlPickle_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[106],
                     _pType);
}

void
STREAM_HEADER_Decode(
    handle_t _MidlEsHandle,
    STREAM_HEADER * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &AccCntrlPickle_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[106],
                     _pType);
}

void
STREAM_HEADER_Free(
    handle_t _MidlEsHandle,
    STREAM_HEADER * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &AccCntrlPickle_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[106],
                   _pType);
}

static const EXPR_EVAL ExprEvalRoutines[];

#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
#endif

#if !(TARGET_IS_NT40_OR_LATER)
#error You need a Windows NT 4.0 or later to run this stub because it uses these features:
#error   -Oif or -Oicf.
#error However, your C/C++ compilation flags indicate you intend to run this app on earlier systems.
#error This app will die there with the RPC_X_WRONG_STUB_VERSION error.
#endif


static const MIDL_PROC_FORMAT_STRING __MIDL_ProcFormatString =
    {
        0,
        {

			0x0
        }
    };

static const MIDL_TYPE_FORMAT_STRING __MIDL_TypeFormatString =
    {
        0,
        {
			NdrFcShort( 0x0 ),	/* 0 */
/*  2 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/*  4 */	NdrFcShort( 0x6 ),	/* 6 */
/*  6 */	0x2,		/* FC_CHAR */
			0x5b,		/* FC_END */
/*  8 */	
			0x15,		/* FC_STRUCT */
			0x0,		/* 0 */
/* 10 */	NdrFcShort( 0x6 ),	/* 6 */
/* 12 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 14 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (2) */
/* 16 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 18 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 20 */	NdrFcShort( 0x4 ),	/* 4 */
/* 22 */	0x4,		/* Corr desc: FC_USMALL */
			0x0,		/*  */
/* 24 */	NdrFcShort( 0xfff9 ),	/* -7 */
/* 26 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 28 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 30 */	NdrFcShort( 0x8 ),	/* 8 */
/* 32 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (18) */
/* 34 */	0x2,		/* FC_CHAR */
			0x2,		/* FC_CHAR */
/* 36 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 38 */	NdrFcShort( 0xffffffe2 ),	/* Offset= -30 (8) */
/* 40 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 42 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 44 */	NdrFcShort( 0x18 ),	/* 24 */
/* 46 */	NdrFcShort( 0x0 ),	/* 0 */
/* 48 */	NdrFcShort( 0xa ),	/* Offset= 10 (58) */
/* 50 */	0x8,		/* FC_LONG */
			0xd,		/* FC_ENUM16 */
/* 52 */	0xd,		/* FC_ENUM16 */
			0xd,		/* FC_ENUM16 */
/* 54 */	0x36,		/* FC_POINTER */
			0x36,		/* FC_POINTER */
/* 56 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 58 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 60 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 62 */	
			0x12, 0x0,	/* FC_UP */
/* 64 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (28) */
/* 66 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 68 */	NdrFcShort( 0x0 ),	/* 0 */
/* 70 */	0x10,		/* Corr desc:  field pointer,  */
			0x59,		/* FC_CALLBACK */
/* 72 */	NdrFcShort( 0x0 ),	/* 0 */
/* 74 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 78 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 80 */	NdrFcShort( 0xffffffda ),	/* Offset= -38 (42) */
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
/* 98 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (66) */
/* 100 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 102 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 104 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 106 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 108 */	NdrFcShort( 0x8 ),	/* 8 */
/* 110 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 112 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */

			0x0
        }
    };

static void __RPC_USER AccCntrlPickle_STREAM_ACLExprEval_0000( PMIDL_STUB_MESSAGE pStubMsg )
{
    STREAM_ACL *pS	=	( STREAM_ACL * )pStubMsg->StackTop;
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->ulNumOfDenyEntries + pS->ulNumOfGrantEntries );
}

static const EXPR_EVAL ExprEvalRoutines[] = 
    {
    AccCntrlPickle_STREAM_ACLExprEval_0000
    };


static const unsigned short AccCntrlPickle_FormatStringOffsetTable[] =
    {
    0
    };


static const MIDL_STUB_DESC AccCntrlPickle_StubDesc = 
    {
    (void *)& AccCntrlPickle___RpcClientInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    &AccCntrlPickle__MIDL_AutoBindHandle,
    0,
    0,
    ExprEvalRoutines,
    0,
    __MIDL_TypeFormatString.Format,
    1, /* -error bounds_check flag */
    0x20000, /* Ndr library version */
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

