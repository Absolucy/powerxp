
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC client stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Sat Dec 26 08:08:04 2026
 */
/* Compiler settings for eeinfo.idl:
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

#include "EEInfo.h"

#define TYPE_FORMAT_STRING_SIZE   261                               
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


/* Pickling interface: ExtendedError, ver. 1.0,
   GUID={0x14a8831c,0xbc82,0x11d2,{0x8a,0x64,0x00,0x08,0xc7,0x45,0x7e,0x5d}} */



static const RPC_CLIENT_INTERFACE ExtendedError___RpcClientInterface =
    {
    sizeof(RPC_CLIENT_INTERFACE),
    {{0x14a8831c,0xbc82,0x11d2,{0x8a,0x64,0x00,0x08,0xc7,0x45,0x7e,0x5d}},{1,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    0,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE ExtendedError_ClientIfHandle = (RPC_IF_HANDLE)& ExtendedError___RpcClientInterface;

static const MIDL_STUB_DESC ExtendedError_StubDesc;

static RPC_BINDING_HANDLE ExtendedError__MIDL_AutoBindHandle;

size_t
ExtendedErrorInfoPtr_AlignSize(
    handle_t _MidlEsHandle,
    ExtendedErrorInfoPtr * _pType)
{
    return NdrMesTypeAlignSize(
                       _MidlEsHandle,
                       &ExtendedError_StubDesc,
                       ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[2],
                       _pType);
}

void
ExtendedErrorInfoPtr_Encode(
    handle_t _MidlEsHandle,
    ExtendedErrorInfoPtr * _pType)
{
    NdrMesTypeEncode(
                    _MidlEsHandle,
                    &ExtendedError_StubDesc,
                    ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[2],
                    _pType);
}

void
ExtendedErrorInfoPtr_Decode(
    handle_t _MidlEsHandle,
    ExtendedErrorInfoPtr * _pType)
{
    NdrMesTypeDecode(
                    _MidlEsHandle,
                    &ExtendedError_StubDesc,
                    ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[2],
                    _pType);
}


#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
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
			0x12, 0x0,	/* FC_UP */
/*  4 */	NdrFcShort( 0xe4 ),	/* Offset= 228 (232) */
/*  6 */	
			0x2b,		/* FC_NON_ENCAPSULATED_UNION */
			0x6,		/* FC_SHORT */
/*  8 */	0x6,		/* Corr desc: FC_SHORT */
			0x0,		/*  */
/* 10 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 12 */	NdrFcShort( 0x2 ),	/* Offset= 2 (14) */
/* 14 */	NdrFcShort( 0x8 ),	/* 8 */
/* 16 */	NdrFcShort( 0x2 ),	/* 2 */
/* 18 */	NdrFcLong( 0x1 ),	/* 1 */
/* 22 */	NdrFcShort( 0x14 ),	/* Offset= 20 (42) */
/* 24 */	NdrFcLong( 0x2 ),	/* 2 */
/* 28 */	NdrFcShort( 0x0 ),	/* Offset= 0 (28) */
/* 30 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (29) */
/* 32 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 34 */	NdrFcShort( 0x2 ),	/* 2 */
/* 36 */	0x16,		/* Corr desc:  field pointer, FC_SHORT */
			0x0,		/*  */
/* 38 */	NdrFcShort( 0x0 ),	/* 0 */
/* 40 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 42 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 44 */	NdrFcShort( 0x8 ),	/* 8 */
/* 46 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 48 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 50 */	NdrFcShort( 0x4 ),	/* 4 */
/* 52 */	NdrFcShort( 0x4 ),	/* 4 */
/* 54 */	0x12, 0x0,	/* FC_UP */
/* 56 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (32) */
/* 58 */	
			0x5b,		/* FC_END */

			0x6,		/* FC_SHORT */
/* 60 */	0x3e,		/* FC_STRUCTPAD2 */
			0x8,		/* FC_LONG */
/* 62 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 64 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 66 */	NdrFcShort( 0xc ),	/* 12 */
/* 68 */	NdrFcShort( 0x0 ),	/* 0 */
/* 70 */	NdrFcShort( 0x0 ),	/* Offset= 0 (70) */
/* 72 */	0xd,		/* FC_ENUM16 */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 74 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffbb ),	/* Offset= -69 (6) */
			0x5b,		/* FC_END */
/* 78 */	
			0x2b,		/* FC_NON_ENCAPSULATED_UNION */
			0x6,		/* FC_SHORT */
/* 80 */	0x6,		/* Corr desc: FC_SHORT */
			0x0,		/*  */
/* 82 */	NdrFcShort( 0xfff8 ),	/* -8 */
/* 84 */	NdrFcShort( 0x2 ),	/* Offset= 2 (86) */
/* 86 */	NdrFcShort( 0x8 ),	/* 8 */
/* 88 */	NdrFcShort( 0x7 ),	/* 7 */
/* 90 */	NdrFcLong( 0x1 ),	/* 1 */
/* 94 */	NdrFcShort( 0x32 ),	/* Offset= 50 (144) */
/* 96 */	NdrFcLong( 0x2 ),	/* 2 */
/* 100 */	NdrFcShort( 0xffffffc6 ),	/* Offset= -58 (42) */
/* 102 */	NdrFcLong( 0x3 ),	/* 3 */
/* 106 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 108 */	NdrFcLong( 0x4 ),	/* 4 */
/* 112 */	NdrFcShort( 0x8006 ),	/* Simple arm type: FC_SHORT */
/* 114 */	NdrFcLong( 0x5 ),	/* 5 */
/* 118 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 120 */	NdrFcLong( 0x6 ),	/* 6 */
/* 124 */	NdrFcShort( 0x0 ),	/* Offset= 0 (124) */
/* 126 */	NdrFcLong( 0x7 ),	/* 7 */
/* 130 */	NdrFcShort( 0x2e ),	/* Offset= 46 (176) */
/* 132 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (131) */
/* 134 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 136 */	NdrFcShort( 0x1 ),	/* 1 */
/* 138 */	0x16,		/* Corr desc:  field pointer, FC_SHORT */
			0x0,		/*  */
/* 140 */	NdrFcShort( 0x0 ),	/* 0 */
/* 142 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 144 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 146 */	NdrFcShort( 0x8 ),	/* 8 */
/* 148 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 150 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 152 */	NdrFcShort( 0x4 ),	/* 4 */
/* 154 */	NdrFcShort( 0x4 ),	/* 4 */
/* 156 */	0x12, 0x0,	/* FC_UP */
/* 158 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (134) */
/* 160 */	
			0x5b,		/* FC_END */

			0x6,		/* FC_SHORT */
/* 162 */	0x3e,		/* FC_STRUCTPAD2 */
			0x8,		/* FC_LONG */
/* 164 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 166 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 168 */	NdrFcShort( 0x1 ),	/* 1 */
/* 170 */	0x16,		/* Corr desc:  field pointer, FC_SHORT */
			0x0,		/*  */
/* 172 */	NdrFcShort( 0x0 ),	/* 0 */
/* 174 */	0x2,		/* FC_CHAR */
			0x5b,		/* FC_END */
/* 176 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 178 */	NdrFcShort( 0x8 ),	/* 8 */
/* 180 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 182 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 184 */	NdrFcShort( 0x4 ),	/* 4 */
/* 186 */	NdrFcShort( 0x4 ),	/* 4 */
/* 188 */	0x12, 0x0,	/* FC_UP */
/* 190 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (166) */
/* 192 */	
			0x5b,		/* FC_END */

			0x6,		/* FC_SHORT */
/* 194 */	0x3e,		/* FC_STRUCTPAD2 */
			0x8,		/* FC_LONG */
/* 196 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 198 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 200 */	NdrFcShort( 0x10 ),	/* 16 */
/* 202 */	NdrFcShort( 0x0 ),	/* 0 */
/* 204 */	NdrFcShort( 0x0 ),	/* Offset= 0 (204) */
/* 206 */	0xd,		/* FC_ENUM16 */
			0x40,		/* FC_STRUCTPAD4 */
/* 208 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 210 */	NdrFcShort( 0xffffff7c ),	/* Offset= -132 (78) */
/* 212 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 214 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x7,		/* 7 */
/* 216 */	NdrFcShort( 0x0 ),	/* 0 */
/* 218 */	0x6,		/* Corr desc: FC_SHORT */
			0x0,		/*  */
/* 220 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 222 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 226 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 228 */	NdrFcShort( 0xffffffe2 ),	/* Offset= -30 (198) */
/* 230 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 232 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 234 */	NdrFcShort( 0x30 ),	/* 48 */
/* 236 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (214) */
/* 238 */	NdrFcShort( 0x12 ),	/* Offset= 18 (256) */
/* 240 */	0x36,		/* FC_POINTER */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 242 */	0x0,		/* 0 */
			NdrFcShort( 0xffffff4d ),	/* Offset= -179 (64) */
			0x8,		/* FC_LONG */
/* 246 */	0x40,		/* FC_STRUCTPAD4 */
			0xb,		/* FC_HYPER */
/* 248 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 250 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 252 */	0x6,		/* FC_SHORT */
			0x3e,		/* FC_STRUCTPAD2 */
/* 254 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 256 */	
			0x12, 0x0,	/* FC_UP */
/* 258 */	NdrFcShort( 0xffffffe6 ),	/* Offset= -26 (232) */

			0x0
        }
    };

static const unsigned short ExtendedError_FormatStringOffsetTable[] =
    {
    0
    };


static const MIDL_STUB_DESC ExtendedError_StubDesc = 
    {
    (void *)& ExtendedError___RpcClientInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    &ExtendedError__MIDL_AutoBindHandle,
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

