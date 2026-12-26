
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC client stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Sat Dec 26 08:07:40 2026
 */
/* Compiler settings for conv.idl:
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

#include "conv.h"

#define TYPE_FORMAT_STRING_SIZE   75                                
#define PROC_FORMAT_STRING_SIZE   275                               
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


/* Standard interface: conv, ver. 3.0,
   GUID={0x333a2276,0x0000,0x0000,{0x0d,0x00,0x00,0x80,0x9c,0x00,0x00,0x00}} */



static const RPC_CLIENT_INTERFACE conv___RpcClientInterface =
    {
    sizeof(RPC_CLIENT_INTERFACE),
    {{0x333a2276,0x0000,0x0000,{0x0d,0x00,0x00,0x80,0x9c,0x00,0x00,0x00}},{3,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    0,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE _conv_ClientIfHandle = (RPC_IF_HANDLE)& conv___RpcClientInterface;

static const MIDL_STUB_DESC conv_StubDesc;

static RPC_BINDING_HANDLE conv__MIDL_AutoBindHandle;


/* [async][idempotent] */ void  _conv_who_are_you( 
    /* [in] */ PRPC_ASYNC_STATE conv_who_are_you_AsyncHandle,
    /* [in] */ handle_t Binding,
    /* [ref][in] */ UUID *pUuid,
    /* [in] */ unsigned long ServerBootTime,
    /* [ref][out] */ unsigned long *SequenceNumber,
    /* [fault_status][comm_status][ref][out] */ error_status_t *Status)
{

    NdrAsyncClientCall(
                      ( PMIDL_STUB_DESC  )&conv_StubDesc,
                      (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0],
                      ( unsigned char * )&conv_who_are_you_AsyncHandle);
    
}


/* [async][idempotent] */ void  _conv_who_are_you2( 
    /* [in] */ PRPC_ASYNC_STATE conv_who_are_you2_AsyncHandle,
    /* [in] */ handle_t Binding,
    /* [ref][in] */ UUID *pUuid,
    /* [in] */ unsigned long ServerBootTime,
    /* [ref][out] */ unsigned long *SequenceNumber,
    /* [ref][out] */ UUID *CASUuid,
    /* [fault_status][comm_status][ref][out] */ error_status_t *Status)
{

    NdrAsyncClientCall(
                      ( PMIDL_STUB_DESC  )&conv_StubDesc,
                      (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[44],
                      ( unsigned char * )&conv_who_are_you2_AsyncHandle);
    
}


/* [async][idempotent] */ void  _conv_are_you_there( 
    /* [in] */ PRPC_ASYNC_STATE conv_are_you_there_AsyncHandle,
    /* [in] */ handle_t Binding,
    /* [ref][in] */ UUID *pUuid,
    /* [in] */ unsigned long ServerBootTime,
    /* [fault_status][comm_status][ref][out] */ error_status_t *Status)
{

    NdrAsyncClientCall(
                      ( PMIDL_STUB_DESC  )&conv_StubDesc,
                      (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[94],
                      ( unsigned char * )&conv_are_you_there_AsyncHandle);
    
}


/* [async][idempotent] */ void  _conv_who_are_you_auth( 
    /* [in] */ PRPC_ASYNC_STATE conv_who_are_you_auth_AsyncHandle,
    /* [in] */ handle_t Binding,
    /* [ref][in] */ UUID *pUuid,
    /* [in] */ unsigned long ServerBootTime,
    /* [size_is][in] */ byte InData[  ],
    /* [in] */ long InLength,
    /* [in] */ long OutMaxLength,
    /* [ref][out] */ unsigned long *SequenceNumber,
    /* [ref][out] */ UUID *CASUuid,
    /* [size_is][length_is][out] */ byte OutData[  ],
    /* [out] */ long *pOutLength,
    /* [fault_status][comm_status][ref][out] */ error_status_t *Status)
{

    NdrAsyncClientCall(
                      ( PMIDL_STUB_DESC  )&conv_StubDesc,
                      (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[132],
                      ( unsigned char * )&conv_who_are_you_auth_AsyncHandle);
    
}


/* [async][idempotent] */ void  _conv_who_are_you_auth_more( 
    /* [in] */ PRPC_ASYNC_STATE conv_who_are_you_auth_more_AsyncHandle,
    /* [in] */ handle_t Binding,
    /* [ref][in] */ UUID *pUuid,
    /* [in] */ unsigned long ServerBootTime,
    /* [in] */ long Index,
    /* [in] */ long OutMaxLength,
    /* [size_is][length_is][out] */ byte OutData[  ],
    /* [out] */ long *pOutLength,
    /* [fault_status][comm_status][ref][out] */ error_status_t *Status)
{

    NdrAsyncClientCall(
                      ( PMIDL_STUB_DESC  )&conv_StubDesc,
                      (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[212],
                      ( unsigned char * )&conv_who_are_you_auth_more_AsyncHandle);
    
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

	/* Procedure conv_who_are_you */

			0x0,		/* 0 */
			0x69,		/* Old Flags:  full ptr, comm or fault/decode */
/*  2 */	NdrFcLong( 0x1 ),	/* 1 */
/*  6 */	NdrFcShort( 0x0 ),	/* 0 */
/*  8 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 10 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 12 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 14 */	NdrFcShort( 0x4c ),	/* 76 */
/* 16 */	NdrFcShort( 0x38 ),	/* 56 */
/* 18 */	0x80,		/* Oi2 Flags:  has async handle */
			0x4,		/* 4 */

	/* Parameter Binding */

/* 20 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 22 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 24 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter pUuid */

/* 26 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 28 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 30 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ServerBootTime */

/* 32 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 34 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 36 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter SequenceNumber */

/* 38 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 40 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 42 */	0x10,		/* FC_ERROR_STATUS_T */
			0x0,		/* 0 */

	/* Procedure conv_who_are_you2 */


	/* Parameter Status */

/* 44 */	0x0,		/* 0 */
			0x69,		/* Old Flags:  full ptr, comm or fault/decode */
/* 46 */	NdrFcLong( 0x1 ),	/* 1 */
/* 50 */	NdrFcShort( 0x1 ),	/* 1 */
/* 52 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 54 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 56 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 58 */	NdrFcShort( 0x4c ),	/* 76 */
/* 60 */	NdrFcShort( 0x7c ),	/* 124 */
/* 62 */	0x80,		/* Oi2 Flags:  has async handle */
			0x5,		/* 5 */

	/* Parameter Binding */

/* 64 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 66 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 68 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter pUuid */

/* 70 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 72 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 74 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ServerBootTime */

/* 76 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 78 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 80 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter SequenceNumber */

/* 82 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 84 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 86 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter CASUuid */

/* 88 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 90 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 92 */	0x10,		/* FC_ERROR_STATUS_T */
			0x0,		/* 0 */

	/* Procedure conv_are_you_there */


	/* Parameter Status */

/* 94 */	0x0,		/* 0 */
			0x69,		/* Old Flags:  full ptr, comm or fault/decode */
/* 96 */	NdrFcLong( 0x1 ),	/* 1 */
/* 100 */	NdrFcShort( 0x2 ),	/* 2 */
/* 102 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 104 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 106 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 108 */	NdrFcShort( 0x4c ),	/* 76 */
/* 110 */	NdrFcShort( 0x1c ),	/* 28 */
/* 112 */	0x80,		/* Oi2 Flags:  has async handle */
			0x3,		/* 3 */

	/* Parameter Binding */

/* 114 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 116 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 118 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter pUuid */

/* 120 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 122 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 124 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ServerBootTime */

/* 126 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 128 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 130 */	0x10,		/* FC_ERROR_STATUS_T */
			0x0,		/* 0 */

	/* Procedure conv_who_are_you_auth */


	/* Parameter Status */

/* 132 */	0x0,		/* 0 */
			0x69,		/* Old Flags:  full ptr, comm or fault/decode */
/* 134 */	NdrFcLong( 0x1 ),	/* 1 */
/* 138 */	NdrFcShort( 0x3 ),	/* 3 */
/* 140 */	NdrFcShort( 0x30 ),	/* x86 Stack size/offset = 48 */
/* 142 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 144 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 146 */	NdrFcShort( 0x5c ),	/* 92 */
/* 148 */	NdrFcShort( 0x98 ),	/* 152 */
/* 150 */	0x83,		/* Oi2 Flags:  srv must size, clt must size, has async handle */
			0xa,		/* 10 */

	/* Parameter Binding */

/* 152 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 154 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 156 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter pUuid */

/* 158 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 160 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 162 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ServerBootTime */

/* 164 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 166 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 168 */	NdrFcShort( 0x24 ),	/* Type Offset=36 */

	/* Parameter InData */

/* 170 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 172 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 174 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter InLength */

/* 176 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 178 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 180 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter OutMaxLength */

/* 182 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 184 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 186 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter SequenceNumber */

/* 188 */	NdrFcShort( 0x4112 ),	/* Flags:  must free, out, simple ref, srv alloc size=16 */
/* 190 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 192 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter CASUuid */

/* 194 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 196 */	NdrFcShort( 0x24 ),	/* x86 Stack size/offset = 36 */
/* 198 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */

	/* Parameter OutData */

/* 200 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 202 */	NdrFcShort( 0x28 ),	/* x86 Stack size/offset = 40 */
/* 204 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pOutLength */

/* 206 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 208 */	NdrFcShort( 0x2c ),	/* x86 Stack size/offset = 44 */
/* 210 */	0x10,		/* FC_ERROR_STATUS_T */
			0x0,		/* 0 */

	/* Procedure conv_who_are_you_auth_more */


	/* Parameter Status */

/* 212 */	0x0,		/* 0 */
			0x69,		/* Old Flags:  full ptr, comm or fault/decode */
/* 214 */	NdrFcLong( 0x1 ),	/* 1 */
/* 218 */	NdrFcShort( 0x4 ),	/* 4 */
/* 220 */	NdrFcShort( 0x24 ),	/* x86 Stack size/offset = 36 */
/* 222 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 224 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 226 */	NdrFcShort( 0x5c ),	/* 92 */
/* 228 */	NdrFcShort( 0x38 ),	/* 56 */
/* 230 */	0x81,		/* Oi2 Flags:  srv must size, has async handle */
			0x7,		/* 7 */

	/* Parameter Binding */

/* 232 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 234 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 236 */	NdrFcShort( 0xc ),	/* Type Offset=12 */

	/* Parameter pUuid */

/* 238 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 240 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 242 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ServerBootTime */

/* 244 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 246 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 248 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter Index */

/* 250 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 252 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 254 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter OutMaxLength */

/* 256 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 258 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 260 */	NdrFcShort( 0x3c ),	/* Type Offset=60 */

	/* Parameter OutData */

/* 262 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 264 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 266 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter pOutLength */

/* 268 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 270 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 272 */	0x10,		/* FC_ERROR_STATUS_T */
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
			0x11, 0x0,	/* FC_RP */
/*  4 */	NdrFcShort( 0x8 ),	/* Offset= 8 (12) */
/*  6 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/*  8 */	NdrFcShort( 0x8 ),	/* 8 */
/* 10 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 12 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 14 */	NdrFcShort( 0x10 ),	/* 16 */
/* 16 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 18 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 20 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (6) */
			0x5b,		/* FC_END */
/* 24 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 26 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 28 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 30 */	0x10,		/* FC_ERROR_STATUS_T */
			0x5c,		/* FC_PAD */
/* 32 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 34 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (12) */
/* 36 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 38 */	NdrFcShort( 0x1 ),	/* 1 */
/* 40 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 42 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 44 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 46 */	
			0x1c,		/* FC_CVARRAY */
			0x0,		/* 0 */
/* 48 */	NdrFcShort( 0x1 ),	/* 1 */
/* 50 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 52 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 54 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x54,		/* FC_DEREFERENCE */
/* 56 */	NdrFcShort( 0x28 ),	/* x86 Stack size/offset = 40 */
/* 58 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 60 */	
			0x1c,		/* FC_CVARRAY */
			0x0,		/* 0 */
/* 62 */	NdrFcShort( 0x1 ),	/* 1 */
/* 64 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x0,		/*  */
/* 66 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 68 */	0x28,		/* Corr desc:  parameter, FC_LONG */
			0x54,		/* FC_DEREFERENCE */
/* 70 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 72 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */

			0x0
        }
    };

static const unsigned short conv_FormatStringOffsetTable[] =
    {
    0,
    44,
    94,
    132,
    212
    };


static const COMM_FAULT_OFFSETS conv_CommFaultOffsets[] = 
{
	{ 20, 20 },	/* x86 Offsets for conv_who_are_you */
	{ 24, 24 },	/* x86 Offsets for conv_who_are_you2 */
	{ 16, 16 },	/* x86 Offsets for conv_are_you_there */
	{ 44, 44 },	/* x86 Offsets for conv_who_are_you_auth */
	{ 32, 32 } 	/* x86 Offsets for conv_who_are_you_auth_more */
};


static const MIDL_STUB_DESC conv_StubDesc = 
    {
    (void *)& conv___RpcClientInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    &conv__MIDL_AutoBindHandle,
    0,
    0,
    0,
    0,
    __MIDL_TypeFormatString.Format,
    1, /* -error bounds_check flag */
    0x50000, /* Ndr library version */
    0,
    0x600015b, /* MIDL Version 6.0.347 */
    conv_CommFaultOffsets,
    0,
    0,  /* notify & notify_flag routine table */
    0x1, /* MIDL flag */
    0, /* cs routines */
    0,   /* proxy/server info */
    0   /* Reserved5 */
    };


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

