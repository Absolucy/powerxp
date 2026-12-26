
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the proxy stub code */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:06:43 2026
 */
/* Compiler settings for prop.idl:
    Oicf, W1, Zp8, env=Win32 (32b run)
    protocol : dce , ms_ext, c_ext, oldnames
    error checks: allocation ref bounds_check enum stub_data , no_format_optimization
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
//@@MIDL_FILE_HEADING(  )

#if !defined(_M_IA64) && !defined(_M_AMD64)
#define USE_STUBLESS_PROXY


/* verify that the <rpcproxy.h> version is high enough to compile this file*/
#ifndef __REDQ_RPCPROXY_H_VERSION__
#define __REQUIRED_RPCPROXY_H_VERSION__ 440
#endif


#include "rpcproxy.h"
#ifndef __RPCPROXY_H_VERSION__
#error this stub requires an updated version of <rpcproxy.h>
#endif // __RPCPROXY_H_VERSION__


#include "prop.h"

#define TYPE_FORMAT_STRING_SIZE   3457                              
#define PROC_FORMAT_STRING_SIZE   793                               
#define TRANSMIT_AS_TABLE_SIZE    0            
#define WIRE_MARSHAL_TABLE_SIZE   2            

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


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPropertyStorage_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPropertyStorage_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IPropertySetStorage_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IPropertySetStorage_ProxyInfo;


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumSTATPROPSTG_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumSTATPROPSTG_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumSTATPROPSTG_RemoteNext_Proxy( 
    IEnumSTATPROPSTG * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ STATPROPSTG *rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[556],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumSTATPROPSTG_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumSTATPROPSTG *This;
        ULONG celt;
        STATPROPSTG *rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumSTATPROPSTG_Next_Stub(
                                     (IEnumSTATPROPSTG *) pParamStruct->This,
                                     pParamStruct->celt,
                                     pParamStruct->rgelt,
                                     pParamStruct->pceltFetched);
    
}


static const MIDL_STUB_DESC Object_StubDesc;


extern const MIDL_SERVER_INFO IEnumSTATPROPSETSTG_ServerInfo;
extern const MIDL_STUBLESS_PROXY_INFO IEnumSTATPROPSETSTG_ProxyInfo;

/* [call_as] */ HRESULT STDMETHODCALLTYPE IEnumSTATPROPSETSTG_RemoteNext_Proxy( 
    IEnumSTATPROPSETSTG * This,
    /* [in] */ ULONG celt,
    /* [length_is][size_is][out] */ STATPROPSETSTG *rgelt,
    /* [out] */ ULONG *pceltFetched)
{
CLIENT_CALL_RETURN _RetVal;

_RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&Object_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[674],
                  ( unsigned char * )&This);
return ( HRESULT  )_RetVal.Simple;

}

void __RPC_API
IEnumSTATPROPSETSTG_RemoteNext_Thunk(
    PMIDL_STUB_MESSAGE pStubMsg )
{
    #pragma pack(4)
    struct _PARAM_STRUCT
        {
        IEnumSTATPROPSETSTG *This;
        ULONG celt;
        STATPROPSETSTG *rgelt;
        ULONG *pceltFetched;
        HRESULT _RetVal;
        };
    #pragma pack()
    struct _PARAM_STRUCT * pParamStruct;

    pParamStruct = (struct _PARAM_STRUCT *) pStubMsg->StackTop;
    
    /* Call the server */
    
    pParamStruct->_RetVal = IEnumSTATPROPSETSTG_Next_Stub(
                                        (IEnumSTATPROPSETSTG *) pParamStruct->This,
                                        pParamStruct->celt,
                                        pParamStruct->rgelt,
                                        pParamStruct->pceltFetched);
    
}


static const EXPR_EVAL ExprEvalRoutines[];
static const USER_MARSHAL_ROUTINE_QUADRUPLE UserMarshalRoutines[ WIRE_MARSHAL_TABLE_SIZE ];

#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
#endif

#if !(TARGET_IS_NT40_OR_LATER)
#error You need a Windows NT 4.0 or later to run this stub because it uses these features:
#error   -Oif or -Oicf, [wire_marshal] or [user_marshal] attribute.
#error However, your C/C++ compilation flags indicate you intend to run this app on earlier systems.
#error This app will die there with the RPC_X_WRONG_STUB_VERSION error.
#endif


static const MIDL_PROC_FORMAT_STRING __MIDL_ProcFormatString =
    {
        0,
        {

	/* Procedure ReadMultiple */

			0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/*  2 */	NdrFcLong( 0x0 ),	/* 0 */
/*  6 */	NdrFcShort( 0x3 ),	/* 3 */
/*  8 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 10 */	NdrFcShort( 0x8 ),	/* 8 */
/* 12 */	NdrFcShort( 0x8 ),	/* 8 */
/* 14 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter cpspec */

/* 16 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 18 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 20 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgpspec */

/* 22 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 24 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 26 */	NdrFcShort( 0x2e ),	/* Type Offset=46 */

	/* Parameter rgpropvar */

/* 28 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 30 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 32 */	NdrFcShort( 0xbd4 ),	/* Type Offset=3028 */

	/* Return value */

/* 34 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 36 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 38 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure WriteMultiple */

/* 40 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 42 */	NdrFcLong( 0x0 ),	/* 0 */
/* 46 */	NdrFcShort( 0x4 ),	/* 4 */
/* 48 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 50 */	NdrFcShort( 0x10 ),	/* 16 */
/* 52 */	NdrFcShort( 0x8 ),	/* 8 */
/* 54 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x5,		/* 5 */

	/* Parameter cpspec */

/* 56 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 58 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 60 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgpspec */

/* 62 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 64 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 66 */	NdrFcShort( 0xbe6 ),	/* Type Offset=3046 */

	/* Parameter rgpropvar */

/* 68 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 70 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 72 */	NdrFcShort( 0xbf8 ),	/* Type Offset=3064 */

	/* Parameter propidNameFirst */

/* 74 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 76 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 78 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 80 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 82 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 84 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DeleteMultiple */

/* 86 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 88 */	NdrFcLong( 0x0 ),	/* 0 */
/* 92 */	NdrFcShort( 0x5 ),	/* 5 */
/* 94 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 96 */	NdrFcShort( 0x8 ),	/* 8 */
/* 98 */	NdrFcShort( 0x8 ),	/* 8 */
/* 100 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter cpspec */

/* 102 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 104 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 106 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgpspec */

/* 108 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 110 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 112 */	NdrFcShort( 0xc0a ),	/* Type Offset=3082 */

	/* Return value */

/* 114 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 116 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 118 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure ReadPropertyNames */

/* 120 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 122 */	NdrFcLong( 0x0 ),	/* 0 */
/* 126 */	NdrFcShort( 0x6 ),	/* 6 */
/* 128 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 130 */	NdrFcShort( 0x8 ),	/* 8 */
/* 132 */	NdrFcShort( 0x8 ),	/* 8 */
/* 134 */	0x7,		/* Oi2 Flags:  srv must size, clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter cpropid */

/* 136 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 138 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 140 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgpropid */

/* 142 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 144 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 146 */	NdrFcShort( 0xc1c ),	/* Type Offset=3100 */

	/* Parameter rglpwstrName */

/* 148 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 150 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 152 */	NdrFcShort( 0xc26 ),	/* Type Offset=3110 */

	/* Return value */

/* 154 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 156 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 158 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure WritePropertyNames */

/* 160 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 162 */	NdrFcLong( 0x0 ),	/* 0 */
/* 166 */	NdrFcShort( 0x7 ),	/* 7 */
/* 168 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 170 */	NdrFcShort( 0x8 ),	/* 8 */
/* 172 */	NdrFcShort( 0x8 ),	/* 8 */
/* 174 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x4,		/* 4 */

	/* Parameter cpropid */

/* 176 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 178 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 180 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgpropid */

/* 182 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 184 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 186 */	NdrFcShort( 0xc44 ),	/* Type Offset=3140 */

	/* Parameter rglpwstrName */

/* 188 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 190 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 192 */	NdrFcShort( 0xc4e ),	/* Type Offset=3150 */

	/* Return value */

/* 194 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 196 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 198 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DeletePropertyNames */

/* 200 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 202 */	NdrFcLong( 0x0 ),	/* 0 */
/* 206 */	NdrFcShort( 0x8 ),	/* 8 */
/* 208 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 210 */	NdrFcShort( 0x8 ),	/* 8 */
/* 212 */	NdrFcShort( 0x8 ),	/* 8 */
/* 214 */	0x6,		/* Oi2 Flags:  clt must size, has return, */
			0x3,		/* 3 */

	/* Parameter cpropid */

/* 216 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 218 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 220 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgpropid */

/* 222 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 224 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 226 */	NdrFcShort( 0xc6c ),	/* Type Offset=3180 */

	/* Return value */

/* 228 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 230 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 232 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Commit */

/* 234 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 236 */	NdrFcLong( 0x0 ),	/* 0 */
/* 240 */	NdrFcShort( 0x9 ),	/* 9 */
/* 242 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 244 */	NdrFcShort( 0x8 ),	/* 8 */
/* 246 */	NdrFcShort( 0x8 ),	/* 8 */
/* 248 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter grfCommitFlags */

/* 250 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 252 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 254 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 256 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 258 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 260 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Revert */

/* 262 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 264 */	NdrFcLong( 0x0 ),	/* 0 */
/* 268 */	NdrFcShort( 0xa ),	/* 10 */
/* 270 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 272 */	NdrFcShort( 0x0 ),	/* 0 */
/* 274 */	NdrFcShort( 0x8 ),	/* 8 */
/* 276 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 278 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 280 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 282 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Enum */

/* 284 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 286 */	NdrFcLong( 0x0 ),	/* 0 */
/* 290 */	NdrFcShort( 0xb ),	/* 11 */
/* 292 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 294 */	NdrFcShort( 0x0 ),	/* 0 */
/* 296 */	NdrFcShort( 0x8 ),	/* 8 */
/* 298 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 300 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 302 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 304 */	NdrFcShort( 0xc76 ),	/* Type Offset=3190 */

	/* Return value */

/* 306 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 308 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 310 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetTimes */

/* 312 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 314 */	NdrFcLong( 0x0 ),	/* 0 */
/* 318 */	NdrFcShort( 0xc ),	/* 12 */
/* 320 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 322 */	NdrFcShort( 0x84 ),	/* 132 */
/* 324 */	NdrFcShort( 0x8 ),	/* 8 */
/* 326 */	0x4,		/* Oi2 Flags:  has return, */
			0x4,		/* 4 */

	/* Parameter pctime */

/* 328 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 330 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 332 */	NdrFcShort( 0x2a6 ),	/* Type Offset=678 */

	/* Parameter patime */

/* 334 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 336 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 338 */	NdrFcShort( 0x2a6 ),	/* Type Offset=678 */

	/* Parameter pmtime */

/* 340 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 342 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 344 */	NdrFcShort( 0x2a6 ),	/* Type Offset=678 */

	/* Return value */

/* 346 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 348 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 350 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SetClass */

/* 352 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 354 */	NdrFcLong( 0x0 ),	/* 0 */
/* 358 */	NdrFcShort( 0xd ),	/* 13 */
/* 360 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 362 */	NdrFcShort( 0x44 ),	/* 68 */
/* 364 */	NdrFcShort( 0x8 ),	/* 8 */
/* 366 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter clsid */

/* 368 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 370 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 372 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Return value */

/* 374 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 376 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 378 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Stat */

/* 380 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 382 */	NdrFcLong( 0x0 ),	/* 0 */
/* 386 */	NdrFcShort( 0xe ),	/* 14 */
/* 388 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 390 */	NdrFcShort( 0x0 ),	/* 0 */
/* 392 */	NdrFcShort( 0xdc ),	/* 220 */
/* 394 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter pstatpsstg */

/* 396 */	NdrFcShort( 0x112 ),	/* Flags:  must free, out, simple ref, */
/* 398 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 400 */	NdrFcShort( 0xca0 ),	/* Type Offset=3232 */

	/* Return value */

/* 402 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 404 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 406 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Create */

/* 408 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 410 */	NdrFcLong( 0x0 ),	/* 0 */
/* 414 */	NdrFcShort( 0x3 ),	/* 3 */
/* 416 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 418 */	NdrFcShort( 0x98 ),	/* 152 */
/* 420 */	NdrFcShort( 0x8 ),	/* 8 */
/* 422 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x6,		/* 6 */

	/* Parameter rfmtid */

/* 424 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 426 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 428 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter pclsid */

/* 430 */	NdrFcShort( 0xa ),	/* Flags:  must free, in, */
/* 432 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 434 */	NdrFcShort( 0xcc0 ),	/* Type Offset=3264 */

	/* Parameter grfFlags */

/* 436 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 438 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 440 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter grfMode */

/* 442 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 444 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 446 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppprstg */

/* 448 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 450 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 452 */	NdrFcShort( 0xcc4 ),	/* Type Offset=3268 */

	/* Return value */

/* 454 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 456 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 458 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Open */

/* 460 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 462 */	NdrFcLong( 0x0 ),	/* 0 */
/* 466 */	NdrFcShort( 0x4 ),	/* 4 */
/* 468 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 470 */	NdrFcShort( 0x4c ),	/* 76 */
/* 472 */	NdrFcShort( 0x8 ),	/* 8 */
/* 474 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter rfmtid */

/* 476 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 478 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 480 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Parameter grfMode */

/* 482 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 484 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 486 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter ppprstg */

/* 488 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 490 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 492 */	NdrFcShort( 0xcde ),	/* Type Offset=3294 */

	/* Return value */

/* 494 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 496 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 498 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Delete */

/* 500 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 502 */	NdrFcLong( 0x0 ),	/* 0 */
/* 506 */	NdrFcShort( 0x5 ),	/* 5 */
/* 508 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 510 */	NdrFcShort( 0x44 ),	/* 68 */
/* 512 */	NdrFcShort( 0x8 ),	/* 8 */
/* 514 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter rfmtid */

/* 516 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 518 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 520 */	NdrFcShort( 0x2b8 ),	/* Type Offset=696 */

	/* Return value */

/* 522 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 524 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 526 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Enum */

/* 528 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 530 */	NdrFcLong( 0x0 ),	/* 0 */
/* 534 */	NdrFcShort( 0x6 ),	/* 6 */
/* 536 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 538 */	NdrFcShort( 0x0 ),	/* 0 */
/* 540 */	NdrFcShort( 0x8 ),	/* 8 */
/* 542 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 544 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 546 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 548 */	NdrFcShort( 0xcf8 ),	/* Type Offset=3320 */

	/* Return value */

/* 550 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 552 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 554 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 556 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 558 */	NdrFcLong( 0x0 ),	/* 0 */
/* 562 */	NdrFcShort( 0x3 ),	/* 3 */
/* 564 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 566 */	NdrFcShort( 0x8 ),	/* 8 */
/* 568 */	NdrFcShort( 0x24 ),	/* 36 */
/* 570 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 572 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 574 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 576 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 578 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 580 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 582 */	NdrFcShort( 0xd24 ),	/* Type Offset=3364 */

	/* Parameter pceltFetched */

/* 584 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 586 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 588 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 590 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 592 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 594 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 596 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 598 */	NdrFcLong( 0x0 ),	/* 0 */
/* 602 */	NdrFcShort( 0x4 ),	/* 4 */
/* 604 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 606 */	NdrFcShort( 0x8 ),	/* 8 */
/* 608 */	NdrFcShort( 0x8 ),	/* 8 */
/* 610 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 612 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 614 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 616 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 618 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 620 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 622 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 624 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 626 */	NdrFcLong( 0x0 ),	/* 0 */
/* 630 */	NdrFcShort( 0x5 ),	/* 5 */
/* 632 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 634 */	NdrFcShort( 0x0 ),	/* 0 */
/* 636 */	NdrFcShort( 0x8 ),	/* 8 */
/* 638 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 640 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 642 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 644 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 646 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 648 */	NdrFcLong( 0x0 ),	/* 0 */
/* 652 */	NdrFcShort( 0x6 ),	/* 6 */
/* 654 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 656 */	NdrFcShort( 0x0 ),	/* 0 */
/* 658 */	NdrFcShort( 0x8 ),	/* 8 */
/* 660 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 662 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 664 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 666 */	NdrFcShort( 0xd3a ),	/* Type Offset=3386 */

	/* Return value */

/* 668 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 670 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 672 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure RemoteNext */

/* 674 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 676 */	NdrFcLong( 0x0 ),	/* 0 */
/* 680 */	NdrFcShort( 0x3 ),	/* 3 */
/* 682 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 684 */	NdrFcShort( 0x8 ),	/* 8 */
/* 686 */	NdrFcShort( 0x24 ),	/* 36 */
/* 688 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x4,		/* 4 */

	/* Parameter celt */

/* 690 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 692 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 694 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter rgelt */

/* 696 */	NdrFcShort( 0x113 ),	/* Flags:  must size, must free, out, simple ref, */
/* 698 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 700 */	NdrFcShort( 0xd54 ),	/* Type Offset=3412 */

	/* Parameter pceltFetched */

/* 702 */	NdrFcShort( 0x2150 ),	/* Flags:  out, base type, simple ref, srv alloc size=8 */
/* 704 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 706 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 708 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 710 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 712 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Skip */

/* 714 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 716 */	NdrFcLong( 0x0 ),	/* 0 */
/* 720 */	NdrFcShort( 0x4 ),	/* 4 */
/* 722 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 724 */	NdrFcShort( 0x8 ),	/* 8 */
/* 726 */	NdrFcShort( 0x8 ),	/* 8 */
/* 728 */	0x4,		/* Oi2 Flags:  has return, */
			0x2,		/* 2 */

	/* Parameter celt */

/* 730 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 732 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 734 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Return value */

/* 736 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 738 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 740 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Reset */

/* 742 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 744 */	NdrFcLong( 0x0 ),	/* 0 */
/* 748 */	NdrFcShort( 0x5 ),	/* 5 */
/* 750 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 752 */	NdrFcShort( 0x0 ),	/* 0 */
/* 754 */	NdrFcShort( 0x8 ),	/* 8 */
/* 756 */	0x4,		/* Oi2 Flags:  has return, */
			0x1,		/* 1 */

	/* Return value */

/* 758 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 760 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 762 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure Clone */

/* 764 */	0x33,		/* FC_AUTO_HANDLE */
			0x6c,		/* Old Flags:  object, Oi2 */
/* 766 */	NdrFcLong( 0x0 ),	/* 0 */
/* 770 */	NdrFcShort( 0x6 ),	/* 6 */
/* 772 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 774 */	NdrFcShort( 0x0 ),	/* 0 */
/* 776 */	NdrFcShort( 0x8 ),	/* 8 */
/* 778 */	0x5,		/* Oi2 Flags:  srv must size, has return, */
			0x2,		/* 2 */

	/* Parameter ppenum */

/* 780 */	NdrFcShort( 0x13 ),	/* Flags:  must size, must free, out, */
/* 782 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 784 */	NdrFcShort( 0xd6a ),	/* Type Offset=3434 */

	/* Return value */

/* 786 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 788 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 790 */	0x8,		/* FC_LONG */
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
			0x2b,		/* FC_NON_ENCAPSULATED_UNION */
			0x9,		/* FC_ULONG */
/*  4 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/*  6 */	NdrFcShort( 0xfffc ),	/* -4 */
/*  8 */	NdrFcShort( 0x2 ),	/* Offset= 2 (10) */
/* 10 */	NdrFcShort( 0x4 ),	/* 4 */
/* 12 */	NdrFcShort( 0x2 ),	/* 2 */
/* 14 */	NdrFcLong( 0x1 ),	/* 1 */
/* 18 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 20 */	NdrFcLong( 0x0 ),	/* 0 */
/* 24 */	NdrFcShort( 0x4 ),	/* Offset= 4 (28) */
/* 26 */	NdrFcShort( 0x0 ),	/* Offset= 0 (26) */
/* 28 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 30 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 32 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 34 */	NdrFcShort( 0x8 ),	/* 8 */
/* 36 */	NdrFcShort( 0x0 ),	/* 0 */
/* 38 */	NdrFcShort( 0x0 ),	/* Offset= 0 (38) */
/* 40 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 42 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffd7 ),	/* Offset= -41 (2) */
			0x5b,		/* FC_END */
/* 46 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 48 */	NdrFcShort( 0x0 ),	/* 0 */
/* 50 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 52 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 54 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 58 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 60 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (32) */
/* 62 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 64 */	
			0x2b,		/* FC_NON_ENCAPSULATED_UNION */
			0x7,		/* FC_USHORT */
/* 66 */	0x0,		/* Corr desc:  */
			0x59,		/* FC_CALLBACK */
/* 68 */	NdrFcShort( 0x0 ),	/* 0 */
/* 70 */	NdrFcShort( 0x2 ),	/* Offset= 2 (72) */
/* 72 */	NdrFcShort( 0x8 ),	/* 8 */
/* 74 */	NdrFcShort( 0x61 ),	/* 97 */
/* 76 */	NdrFcLong( 0x0 ),	/* 0 */
/* 80 */	NdrFcShort( 0x0 ),	/* Offset= 0 (80) */
/* 82 */	NdrFcLong( 0x1 ),	/* 1 */
/* 86 */	NdrFcShort( 0x0 ),	/* Offset= 0 (86) */
/* 88 */	NdrFcLong( 0x10 ),	/* 16 */
/* 92 */	NdrFcShort( 0x8002 ),	/* Simple arm type: FC_CHAR */
/* 94 */	NdrFcLong( 0x11 ),	/* 17 */
/* 98 */	NdrFcShort( 0x8002 ),	/* Simple arm type: FC_CHAR */
/* 100 */	NdrFcLong( 0x2 ),	/* 2 */
/* 104 */	NdrFcShort( 0x8006 ),	/* Simple arm type: FC_SHORT */
/* 106 */	NdrFcLong( 0x12 ),	/* 18 */
/* 110 */	NdrFcShort( 0x8006 ),	/* Simple arm type: FC_SHORT */
/* 112 */	NdrFcLong( 0x3 ),	/* 3 */
/* 116 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 118 */	NdrFcLong( 0x13 ),	/* 19 */
/* 122 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 124 */	NdrFcLong( 0x16 ),	/* 22 */
/* 128 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 130 */	NdrFcLong( 0x17 ),	/* 23 */
/* 134 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 136 */	NdrFcLong( 0xe ),	/* 14 */
/* 140 */	NdrFcShort( 0x208 ),	/* Offset= 520 (660) */
/* 142 */	NdrFcLong( 0x14 ),	/* 20 */
/* 146 */	NdrFcShort( 0x202 ),	/* Offset= 514 (660) */
/* 148 */	NdrFcLong( 0x15 ),	/* 21 */
/* 152 */	NdrFcShort( 0x202 ),	/* Offset= 514 (666) */
/* 154 */	NdrFcLong( 0x4 ),	/* 4 */
/* 158 */	NdrFcShort( 0x800a ),	/* Simple arm type: FC_FLOAT */
/* 160 */	NdrFcLong( 0x5 ),	/* 5 */
/* 164 */	NdrFcShort( 0x800c ),	/* Simple arm type: FC_DOUBLE */
/* 166 */	NdrFcLong( 0xb ),	/* 11 */
/* 170 */	NdrFcShort( 0x8006 ),	/* Simple arm type: FC_SHORT */
/* 172 */	NdrFcLong( 0xffff ),	/* 65535 */
/* 176 */	NdrFcShort( 0x8006 ),	/* Simple arm type: FC_SHORT */
/* 178 */	NdrFcLong( 0xa ),	/* 10 */
/* 182 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 184 */	NdrFcLong( 0x6 ),	/* 6 */
/* 188 */	NdrFcShort( 0x1e4 ),	/* Offset= 484 (672) */
/* 190 */	NdrFcLong( 0x7 ),	/* 7 */
/* 194 */	NdrFcShort( 0x800c ),	/* Simple arm type: FC_DOUBLE */
/* 196 */	NdrFcLong( 0x40 ),	/* 64 */
/* 200 */	NdrFcShort( 0x1de ),	/* Offset= 478 (678) */
/* 202 */	NdrFcLong( 0x48 ),	/* 72 */
/* 206 */	NdrFcShort( 0x1e0 ),	/* Offset= 480 (686) */
/* 208 */	NdrFcLong( 0x47 ),	/* 71 */
/* 212 */	NdrFcShort( 0x1f0 ),	/* Offset= 496 (708) */
/* 214 */	NdrFcLong( 0x8 ),	/* 8 */
/* 218 */	NdrFcShort( 0x226 ),	/* Offset= 550 (768) */
/* 220 */	NdrFcLong( 0xfff ),	/* 4095 */
/* 224 */	NdrFcShort( 0x234 ),	/* Offset= 564 (788) */
/* 226 */	NdrFcLong( 0x41 ),	/* 65 */
/* 230 */	NdrFcShort( 0x24c ),	/* Offset= 588 (818) */
/* 232 */	NdrFcLong( 0x46 ),	/* 70 */
/* 236 */	NdrFcShort( 0x246 ),	/* Offset= 582 (818) */
/* 238 */	NdrFcLong( 0x1e ),	/* 30 */
/* 242 */	NdrFcShort( 0x254 ),	/* Offset= 596 (838) */
/* 244 */	NdrFcLong( 0x1f ),	/* 31 */
/* 248 */	NdrFcShort( 0x252 ),	/* Offset= 594 (842) */
/* 250 */	NdrFcLong( 0xd ),	/* 13 */
/* 254 */	NdrFcShort( 0x250 ),	/* Offset= 592 (846) */
/* 256 */	NdrFcLong( 0x9 ),	/* 9 */
/* 260 */	NdrFcShort( 0x25c ),	/* Offset= 604 (864) */
/* 262 */	NdrFcLong( 0x42 ),	/* 66 */
/* 266 */	NdrFcShort( 0x268 ),	/* Offset= 616 (882) */
/* 268 */	NdrFcLong( 0x44 ),	/* 68 */
/* 272 */	NdrFcShort( 0x262 ),	/* Offset= 610 (882) */
/* 274 */	NdrFcLong( 0x43 ),	/* 67 */
/* 278 */	NdrFcShort( 0x26e ),	/* Offset= 622 (900) */
/* 280 */	NdrFcLong( 0x45 ),	/* 69 */
/* 284 */	NdrFcShort( 0x268 ),	/* Offset= 616 (900) */
/* 286 */	NdrFcLong( 0x49 ),	/* 73 */
/* 290 */	NdrFcShort( 0x274 ),	/* Offset= 628 (918) */
/* 292 */	NdrFcLong( 0x2010 ),	/* 8208 */
/* 296 */	NdrFcShort( 0x6e6 ),	/* Offset= 1766 (2062) */
/* 298 */	NdrFcLong( 0x2011 ),	/* 8209 */
/* 302 */	NdrFcShort( 0x6e0 ),	/* Offset= 1760 (2062) */
/* 304 */	NdrFcLong( 0x2002 ),	/* 8194 */
/* 308 */	NdrFcShort( 0x6da ),	/* Offset= 1754 (2062) */
/* 310 */	NdrFcLong( 0x2012 ),	/* 8210 */
/* 314 */	NdrFcShort( 0x6d4 ),	/* Offset= 1748 (2062) */
/* 316 */	NdrFcLong( 0x2003 ),	/* 8195 */
/* 320 */	NdrFcShort( 0x6ce ),	/* Offset= 1742 (2062) */
/* 322 */	NdrFcLong( 0x2013 ),	/* 8211 */
/* 326 */	NdrFcShort( 0x6c8 ),	/* Offset= 1736 (2062) */
/* 328 */	NdrFcLong( 0x2016 ),	/* 8214 */
/* 332 */	NdrFcShort( 0x6c2 ),	/* Offset= 1730 (2062) */
/* 334 */	NdrFcLong( 0x2017 ),	/* 8215 */
/* 338 */	NdrFcShort( 0x6bc ),	/* Offset= 1724 (2062) */
/* 340 */	NdrFcLong( 0x2004 ),	/* 8196 */
/* 344 */	NdrFcShort( 0x6b6 ),	/* Offset= 1718 (2062) */
/* 346 */	NdrFcLong( 0x2005 ),	/* 8197 */
/* 350 */	NdrFcShort( 0x6b0 ),	/* Offset= 1712 (2062) */
/* 352 */	NdrFcLong( 0x2006 ),	/* 8198 */
/* 356 */	NdrFcShort( 0x6aa ),	/* Offset= 1706 (2062) */
/* 358 */	NdrFcLong( 0x2007 ),	/* 8199 */
/* 362 */	NdrFcShort( 0x6a4 ),	/* Offset= 1700 (2062) */
/* 364 */	NdrFcLong( 0x2008 ),	/* 8200 */
/* 368 */	NdrFcShort( 0x69e ),	/* Offset= 1694 (2062) */
/* 370 */	NdrFcLong( 0x200b ),	/* 8203 */
/* 374 */	NdrFcShort( 0x698 ),	/* Offset= 1688 (2062) */
/* 376 */	NdrFcLong( 0x200e ),	/* 8206 */
/* 380 */	NdrFcShort( 0x692 ),	/* Offset= 1682 (2062) */
/* 382 */	NdrFcLong( 0x2009 ),	/* 8201 */
/* 386 */	NdrFcShort( 0x68c ),	/* Offset= 1676 (2062) */
/* 388 */	NdrFcLong( 0x200d ),	/* 8205 */
/* 392 */	NdrFcShort( 0x686 ),	/* Offset= 1670 (2062) */
/* 394 */	NdrFcLong( 0x200a ),	/* 8202 */
/* 398 */	NdrFcShort( 0x680 ),	/* Offset= 1664 (2062) */
/* 400 */	NdrFcLong( 0x200c ),	/* 8204 */
/* 404 */	NdrFcShort( 0x67a ),	/* Offset= 1658 (2062) */
/* 406 */	NdrFcLong( 0x1010 ),	/* 4112 */
/* 410 */	NdrFcShort( 0x688 ),	/* Offset= 1672 (2082) */
/* 412 */	NdrFcLong( 0x1011 ),	/* 4113 */
/* 416 */	NdrFcShort( 0x6a0 ),	/* Offset= 1696 (2112) */
/* 418 */	NdrFcLong( 0x1002 ),	/* 4098 */
/* 422 */	NdrFcShort( 0x6b8 ),	/* Offset= 1720 (2142) */
/* 424 */	NdrFcLong( 0x1012 ),	/* 4114 */
/* 428 */	NdrFcShort( 0x6d0 ),	/* Offset= 1744 (2172) */
/* 430 */	NdrFcLong( 0x1003 ),	/* 4099 */
/* 434 */	NdrFcShort( 0x6e8 ),	/* Offset= 1768 (2202) */
/* 436 */	NdrFcLong( 0x1013 ),	/* 4115 */
/* 440 */	NdrFcShort( 0x700 ),	/* Offset= 1792 (2232) */
/* 442 */	NdrFcLong( 0x1014 ),	/* 4116 */
/* 446 */	NdrFcShort( 0x71c ),	/* Offset= 1820 (2266) */
/* 448 */	NdrFcLong( 0x1015 ),	/* 4117 */
/* 452 */	NdrFcShort( 0x738 ),	/* Offset= 1848 (2300) */
/* 454 */	NdrFcLong( 0x1004 ),	/* 4100 */
/* 458 */	NdrFcShort( 0x750 ),	/* Offset= 1872 (2330) */
/* 460 */	NdrFcLong( 0x1005 ),	/* 4101 */
/* 464 */	NdrFcShort( 0x768 ),	/* Offset= 1896 (2360) */
/* 466 */	NdrFcLong( 0x100b ),	/* 4107 */
/* 470 */	NdrFcShort( 0x780 ),	/* Offset= 1920 (2390) */
/* 472 */	NdrFcLong( 0x100a ),	/* 4106 */
/* 476 */	NdrFcShort( 0x798 ),	/* Offset= 1944 (2420) */
/* 478 */	NdrFcLong( 0x1006 ),	/* 4102 */
/* 482 */	NdrFcShort( 0x7b4 ),	/* Offset= 1972 (2454) */
/* 484 */	NdrFcLong( 0x1007 ),	/* 4103 */
/* 488 */	NdrFcShort( 0x7cc ),	/* Offset= 1996 (2484) */
/* 490 */	NdrFcLong( 0x1040 ),	/* 4160 */
/* 494 */	NdrFcShort( 0x7e8 ),	/* Offset= 2024 (2518) */
/* 496 */	NdrFcLong( 0x1048 ),	/* 4168 */
/* 500 */	NdrFcShort( 0x804 ),	/* Offset= 2052 (2552) */
/* 502 */	NdrFcLong( 0x1047 ),	/* 4167 */
/* 506 */	NdrFcShort( 0x832 ),	/* Offset= 2098 (2604) */
/* 508 */	NdrFcLong( 0x1008 ),	/* 4104 */
/* 512 */	NdrFcShort( 0x860 ),	/* Offset= 2144 (2656) */
/* 514 */	NdrFcLong( 0x1fff ),	/* 8191 */
/* 518 */	NdrFcShort( 0x88e ),	/* Offset= 2190 (2708) */
/* 520 */	NdrFcLong( 0x101e ),	/* 4126 */
/* 524 */	NdrFcShort( 0x8ba ),	/* Offset= 2234 (2758) */
/* 526 */	NdrFcLong( 0x101f ),	/* 4127 */
/* 530 */	NdrFcShort( 0x8e6 ),	/* Offset= 2278 (2808) */
/* 532 */	NdrFcLong( 0x100c ),	/* 4108 */
/* 536 */	NdrFcShort( 0x906 ),	/* Offset= 2310 (2846) */
/* 538 */	NdrFcLong( 0x4010 ),	/* 16400 */
/* 542 */	NdrFcShort( 0x910 ),	/* Offset= 2320 (2862) */
/* 544 */	NdrFcLong( 0x4011 ),	/* 16401 */
/* 548 */	NdrFcShort( 0x90e ),	/* Offset= 2318 (2866) */
/* 550 */	NdrFcLong( 0x4002 ),	/* 16386 */
/* 554 */	NdrFcShort( 0x90c ),	/* Offset= 2316 (2870) */
/* 556 */	NdrFcLong( 0x4012 ),	/* 16402 */
/* 560 */	NdrFcShort( 0x90a ),	/* Offset= 2314 (2874) */
/* 562 */	NdrFcLong( 0x4003 ),	/* 16387 */
/* 566 */	NdrFcShort( 0x908 ),	/* Offset= 2312 (2878) */
/* 568 */	NdrFcLong( 0x4013 ),	/* 16403 */
/* 572 */	NdrFcShort( 0x906 ),	/* Offset= 2310 (2882) */
/* 574 */	NdrFcLong( 0x4016 ),	/* 16406 */
/* 578 */	NdrFcShort( 0x904 ),	/* Offset= 2308 (2886) */
/* 580 */	NdrFcLong( 0x4017 ),	/* 16407 */
/* 584 */	NdrFcShort( 0x902 ),	/* Offset= 2306 (2890) */
/* 586 */	NdrFcLong( 0x4004 ),	/* 16388 */
/* 590 */	NdrFcShort( 0x900 ),	/* Offset= 2304 (2894) */
/* 592 */	NdrFcLong( 0x4005 ),	/* 16389 */
/* 596 */	NdrFcShort( 0x8fe ),	/* Offset= 2302 (2898) */
/* 598 */	NdrFcLong( 0x400b ),	/* 16395 */
/* 602 */	NdrFcShort( 0x8fc ),	/* Offset= 2300 (2902) */
/* 604 */	NdrFcLong( 0x400e ),	/* 16398 */
/* 608 */	NdrFcShort( 0x8fa ),	/* Offset= 2298 (2906) */
/* 610 */	NdrFcLong( 0x400a ),	/* 16394 */
/* 614 */	NdrFcShort( 0x8f8 ),	/* Offset= 2296 (2910) */
/* 616 */	NdrFcLong( 0x4006 ),	/* 16390 */
/* 620 */	NdrFcShort( 0x8f6 ),	/* Offset= 2294 (2914) */
/* 622 */	NdrFcLong( 0x4007 ),	/* 16391 */
/* 626 */	NdrFcShort( 0x8f4 ),	/* Offset= 2292 (2918) */
/* 628 */	NdrFcLong( 0x4008 ),	/* 16392 */
/* 632 */	NdrFcShort( 0x8f2 ),	/* Offset= 2290 (2922) */
/* 634 */	NdrFcLong( 0x400d ),	/* 16397 */
/* 638 */	NdrFcShort( 0x8fe ),	/* Offset= 2302 (2940) */
/* 640 */	NdrFcLong( 0x4009 ),	/* 16393 */
/* 644 */	NdrFcShort( 0x90e ),	/* Offset= 2318 (2962) */
/* 646 */	NdrFcLong( 0x6000 ),	/* 24576 */
/* 650 */	NdrFcShort( 0x91e ),	/* Offset= 2334 (2984) */
/* 652 */	NdrFcLong( 0x400c ),	/* 16396 */
/* 656 */	NdrFcShort( 0x92e ),	/* Offset= 2350 (3006) */
/* 658 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (657) */
/* 660 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 662 */	NdrFcShort( 0x8 ),	/* 8 */
/* 664 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 666 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 668 */	NdrFcShort( 0x8 ),	/* 8 */
/* 670 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 672 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 674 */	NdrFcShort( 0x8 ),	/* 8 */
/* 676 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 678 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 680 */	NdrFcShort( 0x8 ),	/* 8 */
/* 682 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 684 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 686 */	
			0x13, 0x0,	/* FC_OP */
/* 688 */	NdrFcShort( 0x8 ),	/* Offset= 8 (696) */
/* 690 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/* 692 */	NdrFcShort( 0x8 ),	/* 8 */
/* 694 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 696 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 698 */	NdrFcShort( 0x10 ),	/* 16 */
/* 700 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 702 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 704 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (690) */
			0x5b,		/* FC_END */
/* 708 */	
			0x13, 0x0,	/* FC_OP */
/* 710 */	NdrFcShort( 0xc ),	/* Offset= 12 (722) */
/* 712 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 714 */	NdrFcShort( 0x1 ),	/* 1 */
/* 716 */	0x10,		/* Corr desc:  field pointer,  */
			0x59,		/* FC_CALLBACK */
/* 718 */	NdrFcShort( 0x1 ),	/* 1 */
/* 720 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 722 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 724 */	NdrFcShort( 0xc ),	/* 12 */
/* 726 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 728 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 730 */	NdrFcShort( 0x8 ),	/* 8 */
/* 732 */	NdrFcShort( 0x8 ),	/* 8 */
/* 734 */	0x13, 0x0,	/* FC_OP */
/* 736 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (712) */
/* 738 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 740 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 742 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 744 */	
			0x13, 0x0,	/* FC_OP */
/* 746 */	NdrFcShort( 0xc ),	/* Offset= 12 (758) */
/* 748 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 750 */	NdrFcShort( 0x2 ),	/* 2 */
/* 752 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 754 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 756 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 758 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 760 */	NdrFcShort( 0x8 ),	/* 8 */
/* 762 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (748) */
/* 764 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 766 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 768 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 770 */	NdrFcShort( 0x0 ),	/* 0 */
/* 772 */	NdrFcShort( 0x4 ),	/* 4 */
/* 774 */	NdrFcShort( 0x0 ),	/* 0 */
/* 776 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (744) */
/* 778 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 780 */	NdrFcShort( 0x1 ),	/* 1 */
/* 782 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 784 */	NdrFcShort( 0x0 ),	/* 0 */
/* 786 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 788 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 790 */	NdrFcShort( 0x8 ),	/* 8 */
/* 792 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 794 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 796 */	NdrFcShort( 0x4 ),	/* 4 */
/* 798 */	NdrFcShort( 0x4 ),	/* 4 */
/* 800 */	0x13, 0x0,	/* FC_OP */
/* 802 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (778) */
/* 804 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 806 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 808 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 810 */	NdrFcShort( 0x1 ),	/* 1 */
/* 812 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 814 */	NdrFcShort( 0x0 ),	/* 0 */
/* 816 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 818 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 820 */	NdrFcShort( 0x8 ),	/* 8 */
/* 822 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 824 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 826 */	NdrFcShort( 0x4 ),	/* 4 */
/* 828 */	NdrFcShort( 0x4 ),	/* 4 */
/* 830 */	0x13, 0x0,	/* FC_OP */
/* 832 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (808) */
/* 834 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 836 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 838 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 840 */	
			0x22,		/* FC_C_CSTRING */
			0x5c,		/* FC_PAD */
/* 842 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 844 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 846 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 848 */	NdrFcLong( 0x0 ),	/* 0 */
/* 852 */	NdrFcShort( 0x0 ),	/* 0 */
/* 854 */	NdrFcShort( 0x0 ),	/* 0 */
/* 856 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 858 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 860 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 862 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 864 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 866 */	NdrFcLong( 0x20400 ),	/* 132096 */
/* 870 */	NdrFcShort( 0x0 ),	/* 0 */
/* 872 */	NdrFcShort( 0x0 ),	/* 0 */
/* 874 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 876 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 878 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 880 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 882 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 884 */	NdrFcLong( 0xc ),	/* 12 */
/* 888 */	NdrFcShort( 0x0 ),	/* 0 */
/* 890 */	NdrFcShort( 0x0 ),	/* 0 */
/* 892 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 894 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 896 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 898 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 900 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 902 */	NdrFcLong( 0xb ),	/* 11 */
/* 906 */	NdrFcShort( 0x0 ),	/* 0 */
/* 908 */	NdrFcShort( 0x0 ),	/* 0 */
/* 910 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 912 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 914 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 916 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 918 */	
			0x13, 0x0,	/* FC_OP */
/* 920 */	NdrFcShort( 0x14 ),	/* Offset= 20 (940) */
/* 922 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 924 */	NdrFcLong( 0xc ),	/* 12 */
/* 928 */	NdrFcShort( 0x0 ),	/* 0 */
/* 930 */	NdrFcShort( 0x0 ),	/* 0 */
/* 932 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 934 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 936 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 938 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 940 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 942 */	NdrFcShort( 0x14 ),	/* 20 */
/* 944 */	NdrFcShort( 0x0 ),	/* 0 */
/* 946 */	NdrFcShort( 0xc ),	/* Offset= 12 (958) */
/* 948 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 950 */	NdrFcShort( 0xffffff02 ),	/* Offset= -254 (696) */
/* 952 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 954 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (922) */
/* 956 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 958 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 960 */	NdrFcShort( 0x2 ),	/* Offset= 2 (962) */
/* 962 */	
			0x13, 0x0,	/* FC_OP */
/* 964 */	NdrFcShort( 0x438 ),	/* Offset= 1080 (2044) */
/* 966 */	
			0x2a,		/* FC_ENCAPSULATED_UNION */
			0x49,		/* 73 */
/* 968 */	NdrFcShort( 0x18 ),	/* 24 */
/* 970 */	NdrFcShort( 0xa ),	/* 10 */
/* 972 */	NdrFcLong( 0x8 ),	/* 8 */
/* 976 */	NdrFcShort( 0x58 ),	/* Offset= 88 (1064) */
/* 978 */	NdrFcLong( 0xd ),	/* 13 */
/* 982 */	NdrFcShort( 0x8a ),	/* Offset= 138 (1120) */
/* 984 */	NdrFcLong( 0x9 ),	/* 9 */
/* 988 */	NdrFcShort( 0xb8 ),	/* Offset= 184 (1172) */
/* 990 */	NdrFcLong( 0xc ),	/* 12 */
/* 994 */	NdrFcShort( 0x316 ),	/* Offset= 790 (1784) */
/* 996 */	NdrFcLong( 0x24 ),	/* 36 */
/* 1000 */	NdrFcShort( 0x33e ),	/* Offset= 830 (1830) */
/* 1002 */	NdrFcLong( 0x800d ),	/* 32781 */
/* 1006 */	NdrFcShort( 0x36c ),	/* Offset= 876 (1882) */
/* 1008 */	NdrFcLong( 0x10 ),	/* 16 */
/* 1012 */	NdrFcShort( 0x384 ),	/* Offset= 900 (1912) */
/* 1014 */	NdrFcLong( 0x2 ),	/* 2 */
/* 1018 */	NdrFcShort( 0x39c ),	/* Offset= 924 (1942) */
/* 1020 */	NdrFcLong( 0x3 ),	/* 3 */
/* 1024 */	NdrFcShort( 0x3b4 ),	/* Offset= 948 (1972) */
/* 1026 */	NdrFcLong( 0x14 ),	/* 20 */
/* 1030 */	NdrFcShort( 0x3cc ),	/* Offset= 972 (2002) */
/* 1032 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (1031) */
/* 1034 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 1036 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1038 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1040 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1042 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1044 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 1046 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1048 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1050 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1052 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1054 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1056 */	0x13, 0x0,	/* FC_OP */
/* 1058 */	NdrFcShort( 0xfffffed4 ),	/* Offset= -300 (758) */
/* 1060 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1062 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1064 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 1066 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1068 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1070 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 1072 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1074 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1076 */	0x11, 0x0,	/* FC_RP */
/* 1078 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (1034) */
/* 1080 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1082 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 1084 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1086 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1090 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1092 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1094 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1096 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1098 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1100 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1102 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 1104 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1106 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1108 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1110 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 1114 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 1116 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (1084) */
/* 1118 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1120 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 1122 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1124 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1126 */	NdrFcShort( 0x6 ),	/* Offset= 6 (1132) */
/* 1128 */	0x8,		/* FC_LONG */
			0x36,		/* FC_POINTER */
/* 1130 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1132 */	
			0x11, 0x0,	/* FC_RP */
/* 1134 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (1102) */
/* 1136 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1138 */	NdrFcLong( 0x20400 ),	/* 132096 */
/* 1142 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1144 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1146 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1148 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1150 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1152 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1154 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 1156 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1158 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1160 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1162 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 1166 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 1168 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (1136) */
/* 1170 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1172 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 1174 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1176 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1178 */	NdrFcShort( 0x6 ),	/* Offset= 6 (1184) */
/* 1180 */	0x8,		/* FC_LONG */
			0x36,		/* FC_POINTER */
/* 1182 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1184 */	
			0x11, 0x0,	/* FC_RP */
/* 1186 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (1154) */
/* 1188 */	
			0x2b,		/* FC_NON_ENCAPSULATED_UNION */
			0x9,		/* FC_ULONG */
/* 1190 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 1192 */	NdrFcShort( 0xfff8 ),	/* -8 */
/* 1194 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1196) */
/* 1196 */	NdrFcShort( 0x10 ),	/* 16 */
/* 1198 */	NdrFcShort( 0x2f ),	/* 47 */
/* 1200 */	NdrFcLong( 0x14 ),	/* 20 */
/* 1204 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 1206 */	NdrFcLong( 0x3 ),	/* 3 */
/* 1210 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 1212 */	NdrFcLong( 0x11 ),	/* 17 */
/* 1216 */	NdrFcShort( 0x8001 ),	/* Simple arm type: FC_BYTE */
/* 1218 */	NdrFcLong( 0x2 ),	/* 2 */
/* 1222 */	NdrFcShort( 0x8006 ),	/* Simple arm type: FC_SHORT */
/* 1224 */	NdrFcLong( 0x4 ),	/* 4 */
/* 1228 */	NdrFcShort( 0x800a ),	/* Simple arm type: FC_FLOAT */
/* 1230 */	NdrFcLong( 0x5 ),	/* 5 */
/* 1234 */	NdrFcShort( 0x800c ),	/* Simple arm type: FC_DOUBLE */
/* 1236 */	NdrFcLong( 0xb ),	/* 11 */
/* 1240 */	NdrFcShort( 0x8006 ),	/* Simple arm type: FC_SHORT */
/* 1242 */	NdrFcLong( 0xa ),	/* 10 */
/* 1246 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 1248 */	NdrFcLong( 0x6 ),	/* 6 */
/* 1252 */	NdrFcShort( 0xfffffdbc ),	/* Offset= -580 (672) */
/* 1254 */	NdrFcLong( 0x7 ),	/* 7 */
/* 1258 */	NdrFcShort( 0x800c ),	/* Simple arm type: FC_DOUBLE */
/* 1260 */	NdrFcLong( 0x8 ),	/* 8 */
/* 1264 */	NdrFcShort( 0xdc ),	/* Offset= 220 (1484) */
/* 1266 */	NdrFcLong( 0xd ),	/* 13 */
/* 1270 */	NdrFcShort( 0xda ),	/* Offset= 218 (1488) */
/* 1272 */	NdrFcLong( 0x9 ),	/* 9 */
/* 1276 */	NdrFcShort( 0xe6 ),	/* Offset= 230 (1506) */
/* 1278 */	NdrFcLong( 0x2000 ),	/* 8192 */
/* 1282 */	NdrFcShort( 0xf2 ),	/* Offset= 242 (1524) */
/* 1284 */	NdrFcLong( 0x24 ),	/* 36 */
/* 1288 */	NdrFcShort( 0xf4 ),	/* Offset= 244 (1532) */
/* 1290 */	NdrFcLong( 0x4024 ),	/* 16420 */
/* 1294 */	NdrFcShort( 0xee ),	/* Offset= 238 (1532) */
/* 1296 */	NdrFcLong( 0x4011 ),	/* 16401 */
/* 1300 */	NdrFcShort( 0x11c ),	/* Offset= 284 (1584) */
/* 1302 */	NdrFcLong( 0x4002 ),	/* 16386 */
/* 1306 */	NdrFcShort( 0x11a ),	/* Offset= 282 (1588) */
/* 1308 */	NdrFcLong( 0x4003 ),	/* 16387 */
/* 1312 */	NdrFcShort( 0x118 ),	/* Offset= 280 (1592) */
/* 1314 */	NdrFcLong( 0x4014 ),	/* 16404 */
/* 1318 */	NdrFcShort( 0x116 ),	/* Offset= 278 (1596) */
/* 1320 */	NdrFcLong( 0x4004 ),	/* 16388 */
/* 1324 */	NdrFcShort( 0x114 ),	/* Offset= 276 (1600) */
/* 1326 */	NdrFcLong( 0x4005 ),	/* 16389 */
/* 1330 */	NdrFcShort( 0x112 ),	/* Offset= 274 (1604) */
/* 1332 */	NdrFcLong( 0x400b ),	/* 16395 */
/* 1336 */	NdrFcShort( 0x110 ),	/* Offset= 272 (1608) */
/* 1338 */	NdrFcLong( 0x400a ),	/* 16394 */
/* 1342 */	NdrFcShort( 0x10e ),	/* Offset= 270 (1612) */
/* 1344 */	NdrFcLong( 0x4006 ),	/* 16390 */
/* 1348 */	NdrFcShort( 0x10c ),	/* Offset= 268 (1616) */
/* 1350 */	NdrFcLong( 0x4007 ),	/* 16391 */
/* 1354 */	NdrFcShort( 0x10a ),	/* Offset= 266 (1620) */
/* 1356 */	NdrFcLong( 0x4008 ),	/* 16392 */
/* 1360 */	NdrFcShort( 0x108 ),	/* Offset= 264 (1624) */
/* 1362 */	NdrFcLong( 0x400d ),	/* 16397 */
/* 1366 */	NdrFcShort( 0x10a ),	/* Offset= 266 (1632) */
/* 1368 */	NdrFcLong( 0x4009 ),	/* 16393 */
/* 1372 */	NdrFcShort( 0x11a ),	/* Offset= 282 (1654) */
/* 1374 */	NdrFcLong( 0x6000 ),	/* 24576 */
/* 1378 */	NdrFcShort( 0x12a ),	/* Offset= 298 (1676) */
/* 1380 */	NdrFcLong( 0x400c ),	/* 16396 */
/* 1384 */	NdrFcShort( 0x130 ),	/* Offset= 304 (1688) */
/* 1386 */	NdrFcLong( 0x10 ),	/* 16 */
/* 1390 */	NdrFcShort( 0x8002 ),	/* Simple arm type: FC_CHAR */
/* 1392 */	NdrFcLong( 0x12 ),	/* 18 */
/* 1396 */	NdrFcShort( 0x8006 ),	/* Simple arm type: FC_SHORT */
/* 1398 */	NdrFcLong( 0x13 ),	/* 19 */
/* 1402 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 1404 */	NdrFcLong( 0x15 ),	/* 21 */
/* 1408 */	NdrFcShort( 0x800b ),	/* Simple arm type: FC_HYPER */
/* 1410 */	NdrFcLong( 0x16 ),	/* 22 */
/* 1414 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 1416 */	NdrFcLong( 0x17 ),	/* 23 */
/* 1420 */	NdrFcShort( 0x8008 ),	/* Simple arm type: FC_LONG */
/* 1422 */	NdrFcLong( 0xe ),	/* 14 */
/* 1426 */	NdrFcShort( 0x10e ),	/* Offset= 270 (1696) */
/* 1428 */	NdrFcLong( 0x400e ),	/* 16398 */
/* 1432 */	NdrFcShort( 0x112 ),	/* Offset= 274 (1706) */
/* 1434 */	NdrFcLong( 0x4010 ),	/* 16400 */
/* 1438 */	NdrFcShort( 0x110 ),	/* Offset= 272 (1710) */
/* 1440 */	NdrFcLong( 0x4012 ),	/* 16402 */
/* 1444 */	NdrFcShort( 0x10e ),	/* Offset= 270 (1714) */
/* 1446 */	NdrFcLong( 0x4013 ),	/* 16403 */
/* 1450 */	NdrFcShort( 0x10c ),	/* Offset= 268 (1718) */
/* 1452 */	NdrFcLong( 0x4015 ),	/* 16405 */
/* 1456 */	NdrFcShort( 0x10a ),	/* Offset= 266 (1722) */
/* 1458 */	NdrFcLong( 0x4016 ),	/* 16406 */
/* 1462 */	NdrFcShort( 0x108 ),	/* Offset= 264 (1726) */
/* 1464 */	NdrFcLong( 0x4017 ),	/* 16407 */
/* 1468 */	NdrFcShort( 0x106 ),	/* Offset= 262 (1730) */
/* 1470 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1474 */	NdrFcShort( 0x0 ),	/* Offset= 0 (1474) */
/* 1476 */	NdrFcLong( 0x1 ),	/* 1 */
/* 1480 */	NdrFcShort( 0x0 ),	/* Offset= 0 (1480) */
/* 1482 */	NdrFcShort( 0xffffffff ),	/* Offset= -1 (1481) */
/* 1484 */	
			0x13, 0x0,	/* FC_OP */
/* 1486 */	NdrFcShort( 0xfffffd28 ),	/* Offset= -728 (758) */
/* 1488 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1490 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1494 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1496 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1498 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1500 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1502 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1504 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1506 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1508 */	NdrFcLong( 0x20400 ),	/* 132096 */
/* 1512 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1514 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1516 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1518 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1520 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1522 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1524 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 1526 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1528) */
/* 1528 */	
			0x13, 0x0,	/* FC_OP */
/* 1530 */	NdrFcShort( 0x202 ),	/* Offset= 514 (2044) */
/* 1532 */	
			0x13, 0x0,	/* FC_OP */
/* 1534 */	NdrFcShort( 0x1e ),	/* Offset= 30 (1564) */
/* 1536 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1538 */	NdrFcLong( 0x2f ),	/* 47 */
/* 1542 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1544 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1546 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1548 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1550 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1552 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1554 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 1556 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1558 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1560 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1562 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1564 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 1566 */	NdrFcShort( 0x10 ),	/* 16 */
/* 1568 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1570 */	NdrFcShort( 0xa ),	/* Offset= 10 (1580) */
/* 1572 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 1574 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 1576 */	NdrFcShort( 0xffffffd8 ),	/* Offset= -40 (1536) */
/* 1578 */	0x36,		/* FC_POINTER */
			0x5b,		/* FC_END */
/* 1580 */	
			0x13, 0x0,	/* FC_OP */
/* 1582 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (1554) */
/* 1584 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1586 */	0x1,		/* FC_BYTE */
			0x5c,		/* FC_PAD */
/* 1588 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1590 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 1592 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1594 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1596 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1598 */	0xb,		/* FC_HYPER */
			0x5c,		/* FC_PAD */
/* 1600 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1602 */	0xa,		/* FC_FLOAT */
			0x5c,		/* FC_PAD */
/* 1604 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1606 */	0xc,		/* FC_DOUBLE */
			0x5c,		/* FC_PAD */
/* 1608 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1610 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 1612 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1614 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1616 */	
			0x13, 0x0,	/* FC_OP */
/* 1618 */	NdrFcShort( 0xfffffc4e ),	/* Offset= -946 (672) */
/* 1620 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1622 */	0xc,		/* FC_DOUBLE */
			0x5c,		/* FC_PAD */
/* 1624 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 1626 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1628) */
/* 1628 */	
			0x13, 0x0,	/* FC_OP */
/* 1630 */	NdrFcShort( 0xfffffc98 ),	/* Offset= -872 (758) */
/* 1632 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 1634 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1636) */
/* 1636 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1638 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1642 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1644 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1646 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1648 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1650 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1652 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1654 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 1656 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1658) */
/* 1658 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1660 */	NdrFcLong( 0x20400 ),	/* 132096 */
/* 1664 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1666 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1668 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1670 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1672 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1674 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1676 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 1678 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1680) */
/* 1680 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 1682 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1684) */
/* 1684 */	
			0x13, 0x0,	/* FC_OP */
/* 1686 */	NdrFcShort( 0x166 ),	/* Offset= 358 (2044) */
/* 1688 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 1690 */	NdrFcShort( 0x2 ),	/* Offset= 2 (1692) */
/* 1692 */	
			0x13, 0x0,	/* FC_OP */
/* 1694 */	NdrFcShort( 0x28 ),	/* Offset= 40 (1734) */
/* 1696 */	
			0x15,		/* FC_STRUCT */
			0x7,		/* 7 */
/* 1698 */	NdrFcShort( 0x10 ),	/* 16 */
/* 1700 */	0x6,		/* FC_SHORT */
			0x1,		/* FC_BYTE */
/* 1702 */	0x1,		/* FC_BYTE */
			0x8,		/* FC_LONG */
/* 1704 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 1706 */	
			0x13, 0x0,	/* FC_OP */
/* 1708 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (1696) */
/* 1710 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1712 */	0x2,		/* FC_CHAR */
			0x5c,		/* FC_PAD */
/* 1714 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1716 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 1718 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1720 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1722 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1724 */	0xb,		/* FC_HYPER */
			0x5c,		/* FC_PAD */
/* 1726 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1728 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1730 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 1732 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 1734 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 1736 */	NdrFcShort( 0x20 ),	/* 32 */
/* 1738 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1740 */	NdrFcShort( 0x0 ),	/* Offset= 0 (1740) */
/* 1742 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 1744 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 1746 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 1748 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 1750 */	NdrFcShort( 0xfffffdce ),	/* Offset= -562 (1188) */
/* 1752 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1754 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 1756 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1758 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1760 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1762 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1764 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 1766 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1768 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1770 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1772 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1774 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1776 */	0x13, 0x0,	/* FC_OP */
/* 1778 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (1734) */
/* 1780 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1782 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1784 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 1786 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1788 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1790 */	NdrFcShort( 0x6 ),	/* Offset= 6 (1796) */
/* 1792 */	0x8,		/* FC_LONG */
			0x36,		/* FC_POINTER */
/* 1794 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1796 */	
			0x11, 0x0,	/* FC_RP */
/* 1798 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (1754) */
/* 1800 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 1802 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1804 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1806 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1808 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1810 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 1812 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1814 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1816 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1818 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1820 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1822 */	0x13, 0x0,	/* FC_OP */
/* 1824 */	NdrFcShort( 0xfffffefc ),	/* Offset= -260 (1564) */
/* 1826 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1828 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1830 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 1832 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1834 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1836 */	NdrFcShort( 0x6 ),	/* Offset= 6 (1842) */
/* 1838 */	0x8,		/* FC_LONG */
			0x36,		/* FC_POINTER */
/* 1840 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1842 */	
			0x11, 0x0,	/* FC_RP */
/* 1844 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (1800) */
/* 1846 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 1848 */	NdrFcLong( 0x0 ),	/* 0 */
/* 1852 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1854 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1856 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 1858 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1860 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 1862 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 1864 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 1866 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1868 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1870 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1872 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 1876 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 1878 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (1846) */
/* 1880 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1882 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 1884 */	NdrFcShort( 0x18 ),	/* 24 */
/* 1886 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1888 */	NdrFcShort( 0xa ),	/* Offset= 10 (1898) */
/* 1890 */	0x8,		/* FC_LONG */
			0x36,		/* FC_POINTER */
/* 1892 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 1894 */	NdrFcShort( 0xfffffb52 ),	/* Offset= -1198 (696) */
/* 1896 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 1898 */	
			0x11, 0x0,	/* FC_RP */
/* 1900 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (1864) */
/* 1902 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 1904 */	NdrFcShort( 0x1 ),	/* 1 */
/* 1906 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1908 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1910 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 1912 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 1914 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1916 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1918 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 1920 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1922 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1924 */	0x13, 0x0,	/* FC_OP */
/* 1926 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (1902) */
/* 1928 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1930 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 1932 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 1934 */	NdrFcShort( 0x2 ),	/* 2 */
/* 1936 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1938 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1940 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 1942 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 1944 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1946 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1948 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 1950 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1952 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1954 */	0x13, 0x0,	/* FC_OP */
/* 1956 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (1932) */
/* 1958 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1960 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 1962 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 1964 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1966 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1968 */	NdrFcShort( 0x0 ),	/* 0 */
/* 1970 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 1972 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 1974 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1976 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 1978 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 1980 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1982 */	NdrFcShort( 0x4 ),	/* 4 */
/* 1984 */	0x13, 0x0,	/* FC_OP */
/* 1986 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (1962) */
/* 1988 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 1990 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 1992 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 1994 */	NdrFcShort( 0x8 ),	/* 8 */
/* 1996 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 1998 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2000 */	0xb,		/* FC_HYPER */
			0x5b,		/* FC_END */
/* 2002 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2004 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2006 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2008 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2010 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2012 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2014 */	0x13, 0x0,	/* FC_OP */
/* 2016 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (1992) */
/* 2018 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2020 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2022 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 2024 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2026 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 2028 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2030 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2032 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2034 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 2036 */	NdrFcShort( 0xffd8 ),	/* -40 */
/* 2038 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2040 */	NdrFcShort( 0xffffffee ),	/* Offset= -18 (2022) */
/* 2042 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2044 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 2046 */	NdrFcShort( 0x28 ),	/* 40 */
/* 2048 */	NdrFcShort( 0xffffffee ),	/* Offset= -18 (2030) */
/* 2050 */	NdrFcShort( 0x0 ),	/* Offset= 0 (2050) */
/* 2052 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 2054 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 2056 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2058 */	NdrFcShort( 0xfffffbbc ),	/* Offset= -1092 (966) */
/* 2060 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2062 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2064 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2066 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2068 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2070 */	NdrFcShort( 0xfffffba8 ),	/* Offset= -1112 (958) */
/* 2072 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 2074 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2076 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2078 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2080 */	0x2,		/* FC_CHAR */
			0x5b,		/* FC_END */
/* 2082 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2084 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2086 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2088 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2090 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2092 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2094 */	0x13, 0x0,	/* FC_OP */
/* 2096 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2072) */
/* 2098 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2100 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2102 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 2104 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2106 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2108 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2110 */	0x2,		/* FC_CHAR */
			0x5b,		/* FC_END */
/* 2112 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2114 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2116 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2118 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2120 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2122 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2124 */	0x13, 0x0,	/* FC_OP */
/* 2126 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2102) */
/* 2128 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2130 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2132 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 2134 */	NdrFcShort( 0x2 ),	/* 2 */
/* 2136 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2138 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2140 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 2142 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2144 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2146 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2148 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2150 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2152 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2154 */	0x13, 0x0,	/* FC_OP */
/* 2156 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2132) */
/* 2158 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2160 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2162 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 2164 */	NdrFcShort( 0x2 ),	/* 2 */
/* 2166 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2168 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2170 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 2172 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2174 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2176 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2178 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2180 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2182 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2184 */	0x13, 0x0,	/* FC_OP */
/* 2186 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2162) */
/* 2188 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2190 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2192 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2194 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2196 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2198 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2200 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2202 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2204 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2206 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2208 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2210 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2212 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2214 */	0x13, 0x0,	/* FC_OP */
/* 2216 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2192) */
/* 2218 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2220 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2222 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2224 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2226 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2228 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2230 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2232 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2234 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2236 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2238 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2240 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2242 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2244 */	0x13, 0x0,	/* FC_OP */
/* 2246 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2222) */
/* 2248 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2250 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2252 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 2254 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2256 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2258 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2260 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2262 */	NdrFcShort( 0xfffff9be ),	/* Offset= -1602 (660) */
/* 2264 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2266 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2268 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2270 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2272 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2274 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2276 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2278 */	0x13, 0x0,	/* FC_OP */
/* 2280 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (2252) */
/* 2282 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2284 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2286 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 2288 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2290 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2292 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2294 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2296 */	NdrFcShort( 0xfffff9a2 ),	/* Offset= -1630 (666) */
/* 2298 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2300 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2302 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2304 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2306 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2308 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2310 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2312 */	0x13, 0x0,	/* FC_OP */
/* 2314 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (2286) */
/* 2316 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2318 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2320 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2322 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2324 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2326 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2328 */	0xa,		/* FC_FLOAT */
			0x5b,		/* FC_END */
/* 2330 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2332 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2334 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2336 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2338 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2340 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2342 */	0x13, 0x0,	/* FC_OP */
/* 2344 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2320) */
/* 2346 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2348 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2350 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 2352 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2354 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2356 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2358 */	0xc,		/* FC_DOUBLE */
			0x5b,		/* FC_END */
/* 2360 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2362 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2364 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2366 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2368 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2370 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2372 */	0x13, 0x0,	/* FC_OP */
/* 2374 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2350) */
/* 2376 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2378 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2380 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 2382 */	NdrFcShort( 0x2 ),	/* 2 */
/* 2384 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2386 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2388 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 2390 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2392 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2394 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2396 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2398 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2400 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2402 */	0x13, 0x0,	/* FC_OP */
/* 2404 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2380) */
/* 2406 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2408 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2410 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2412 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2414 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2416 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2418 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2420 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2422 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2424 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2426 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2428 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2430 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2432 */	0x13, 0x0,	/* FC_OP */
/* 2434 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2410) */
/* 2436 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2438 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2440 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 2442 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2444 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2446 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2448 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2450 */	NdrFcShort( 0xfffff90e ),	/* Offset= -1778 (672) */
/* 2452 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2454 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2456 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2458 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2460 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2462 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2464 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2466 */	0x13, 0x0,	/* FC_OP */
/* 2468 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (2440) */
/* 2470 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2472 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2474 */	
			0x1b,		/* FC_CARRAY */
			0x7,		/* 7 */
/* 2476 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2478 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2480 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2482 */	0xc,		/* FC_DOUBLE */
			0x5b,		/* FC_END */
/* 2484 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2486 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2488 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2490 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2492 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2494 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2496 */	0x13, 0x0,	/* FC_OP */
/* 2498 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2474) */
/* 2500 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2502 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2504 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2506 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2508 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2510 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2512 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2514 */	NdrFcShort( 0xfffff8d4 ),	/* Offset= -1836 (678) */
/* 2516 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2518 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2520 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2522 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2524 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2526 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2528 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2530 */	0x13, 0x0,	/* FC_OP */
/* 2532 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (2504) */
/* 2534 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2536 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2538 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2540 */	NdrFcShort( 0x10 ),	/* 16 */
/* 2542 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2544 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2546 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2548 */	NdrFcShort( 0xfffff8c4 ),	/* Offset= -1852 (696) */
/* 2550 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2552 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2554 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2556 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2558 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2560 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2562 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2564 */	0x13, 0x0,	/* FC_OP */
/* 2566 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (2538) */
/* 2568 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2570 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2572 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2574 */	NdrFcShort( 0xc ),	/* 12 */
/* 2576 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2578 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2580 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2582 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 2584 */	NdrFcShort( 0xc ),	/* 12 */
/* 2586 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2588 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2590 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2592 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2594 */	0x13, 0x0,	/* FC_OP */
/* 2596 */	NdrFcShort( 0xfffff8a4 ),	/* Offset= -1884 (712) */
/* 2598 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 2600 */	0x0,		/* 0 */
			NdrFcShort( 0xfffff8a9 ),	/* Offset= -1879 (722) */
			0x5b,		/* FC_END */
/* 2604 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2606 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2608 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2610 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2612 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2614 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2616 */	0x13, 0x0,	/* FC_OP */
/* 2618 */	NdrFcShort( 0xffffffd2 ),	/* Offset= -46 (2572) */
/* 2620 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2622 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2624 */	
			0x13, 0x0,	/* FC_OP */
/* 2626 */	NdrFcShort( 0xfffff8b4 ),	/* Offset= -1868 (758) */
/* 2628 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2630 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2632 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2634 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2636 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (2624) */
/* 2638 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 2640 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2642 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2644 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2646 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 2650 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2652 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (2628) */
/* 2654 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2656 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2658 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2660 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2662 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2664 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2666 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2668 */	0x13, 0x0,	/* FC_OP */
/* 2670 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (2638) */
/* 2672 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2674 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2676 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2678 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2680 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2682 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2684 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2686 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 2688 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2690 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2692 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2694 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2696 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2698 */	0x13, 0x0,	/* FC_OP */
/* 2700 */	NdrFcShort( 0xfffff87e ),	/* Offset= -1922 (778) */
/* 2702 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 2704 */	0x0,		/* 0 */
			NdrFcShort( 0xfffff883 ),	/* Offset= -1917 (788) */
			0x5b,		/* FC_END */
/* 2708 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2710 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2712 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2714 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2716 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2718 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2720 */	0x13, 0x0,	/* FC_OP */
/* 2722 */	NdrFcShort( 0xffffffd2 ),	/* Offset= -46 (2676) */
/* 2724 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2726 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2728 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2730 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2732 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2734 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2736 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2738 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 2740 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2742 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2744 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2746 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2748 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2750 */	0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2752 */	
			0x22,		/* FC_C_CSTRING */
			0x5c,		/* FC_PAD */
/* 2754 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2756 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2758 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2760 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2762 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2764 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2766 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2768 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2770 */	0x13, 0x0,	/* FC_OP */
/* 2772 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (2728) */
/* 2774 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2776 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2778 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 2780 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2782 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2784 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2786 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2788 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 2790 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2792 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2794 */	NdrFcShort( 0x1 ),	/* 1 */
/* 2796 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2798 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2800 */	0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2802 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 2804 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2806 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2808 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 2810 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2812 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 2814 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 2816 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2818 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2820 */	0x13, 0x0,	/* FC_OP */
/* 2822 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (2778) */
/* 2824 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 2826 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 2828 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x7,		/* 7 */
/* 2830 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2832 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 2834 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2836 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 2840 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 2842 */	NdrFcShort( 0xa8 ),	/* Offset= 168 (3010) */
/* 2844 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2846 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 2848 */	NdrFcShort( 0x8 ),	/* 8 */
/* 2850 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2852 */	NdrFcShort( 0x6 ),	/* Offset= 6 (2858) */
/* 2854 */	0x8,		/* FC_LONG */
			0x36,		/* FC_POINTER */
/* 2856 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 2858 */	
			0x13, 0x0,	/* FC_OP */
/* 2860 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (2828) */
/* 2862 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2864 */	0x2,		/* FC_CHAR */
			0x5c,		/* FC_PAD */
/* 2866 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2868 */	0x2,		/* FC_CHAR */
			0x5c,		/* FC_PAD */
/* 2870 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2872 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 2874 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2876 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 2878 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2880 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2882 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2884 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2886 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2888 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2890 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2892 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2894 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2896 */	0xa,		/* FC_FLOAT */
			0x5c,		/* FC_PAD */
/* 2898 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2900 */	0xc,		/* FC_DOUBLE */
			0x5c,		/* FC_PAD */
/* 2902 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2904 */	0x6,		/* FC_SHORT */
			0x5c,		/* FC_PAD */
/* 2906 */	
			0x13, 0x0,	/* FC_OP */
/* 2908 */	NdrFcShort( 0xfffffb44 ),	/* Offset= -1212 (1696) */
/* 2910 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2912 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 2914 */	
			0x13, 0x0,	/* FC_OP */
/* 2916 */	NdrFcShort( 0xfffff73c ),	/* Offset= -2244 (672) */
/* 2918 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 2920 */	0xc,		/* FC_DOUBLE */
			0x5c,		/* FC_PAD */
/* 2922 */	
			0x13, 0x0,	/* FC_OP */
/* 2924 */	NdrFcShort( 0x6 ),	/* Offset= 6 (2930) */
/* 2926 */	
			0x13, 0x0,	/* FC_OP */
/* 2928 */	NdrFcShort( 0xfffff786 ),	/* Offset= -2170 (758) */
/* 2930 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2932 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2934 */	NdrFcShort( 0x4 ),	/* 4 */
/* 2936 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2938 */	NdrFcShort( 0xfffffff4 ),	/* Offset= -12 (2926) */
/* 2940 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 2942 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2944) */
/* 2944 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2946 */	NdrFcLong( 0x0 ),	/* 0 */
/* 2950 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2952 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2954 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2956 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2958 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2960 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2962 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 2964 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2966) */
/* 2966 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 2968 */	NdrFcLong( 0x20400 ),	/* 132096 */
/* 2972 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2974 */	NdrFcShort( 0x0 ),	/* 0 */
/* 2976 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 2978 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2980 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 2982 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 2984 */	
			0x13, 0x0,	/* FC_OP */
/* 2986 */	NdrFcShort( 0xa ),	/* Offset= 10 (2996) */
/* 2988 */	
			0x13, 0x10,	/* FC_OP [pointer_deref] */
/* 2990 */	NdrFcShort( 0x2 ),	/* Offset= 2 (2992) */
/* 2992 */	
			0x13, 0x0,	/* FC_OP */
/* 2994 */	NdrFcShort( 0xfffffc4a ),	/* Offset= -950 (2044) */
/* 2996 */	0xb4,		/* FC_USER_MARSHAL */
			0x83,		/* 131 */
/* 2998 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3000 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3002 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3004 */	NdrFcShort( 0xfffffff0 ),	/* Offset= -16 (2988) */
/* 3006 */	
			0x13, 0x0,	/* FC_OP */
/* 3008 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3010) */
/* 3010 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 3012 */	NdrFcShort( 0x10 ),	/* 16 */
/* 3014 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3016 */	NdrFcShort( 0x0 ),	/* Offset= 0 (3016) */
/* 3018 */	0x6,		/* FC_SHORT */
			0x1,		/* FC_BYTE */
/* 3020 */	0x1,		/* FC_BYTE */
			0x8,		/* FC_LONG */
/* 3022 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3024 */	NdrFcShort( 0xfffff470 ),	/* Offset= -2960 (64) */
/* 3026 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3028 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x7,		/* 7 */
/* 3030 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3032 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3034 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3036 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 3040 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3042 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (3010) */
/* 3044 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3046 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 3048 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3050 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3052 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3054 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 3058 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3060 */	NdrFcShort( 0xfffff42c ),	/* Offset= -3028 (32) */
/* 3062 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3064 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x7,		/* 7 */
/* 3066 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3068 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3070 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3072 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 3076 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3078 */	NdrFcShort( 0xffffffbc ),	/* Offset= -68 (3010) */
/* 3080 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3082 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 3084 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3086 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3088 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3090 */	NdrFcLong( 0xffffffff ),	/* -1 */
/* 3094 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3096 */	NdrFcShort( 0xfffff408 ),	/* Offset= -3064 (32) */
/* 3098 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3100 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 3102 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3104 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3106 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3108 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 3110 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 3112 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3114 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3116 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3118 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 3120 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 3122 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3124 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3126 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3128 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3130 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3132 */	0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 3134 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3136 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 3138 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3140 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 3142 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3144 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3146 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3148 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 3150 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 3152 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3154 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3156 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3158 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 3160 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 3162 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3164 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3166 */	NdrFcShort( 0x1 ),	/* 1 */
/* 3168 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3170 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3172 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 3174 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3176 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 3178 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3180 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 3182 */	NdrFcShort( 0x4 ),	/* 4 */
/* 3184 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3186 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3188 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 3190 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3192 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3194) */
/* 3194 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3196 */	NdrFcLong( 0x139 ),	/* 313 */
/* 3200 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3202 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3204 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3206 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3208 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3210 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3212 */	
			0x11, 0x0,	/* FC_RP */
/* 3214 */	NdrFcShort( 0xfffff618 ),	/* Offset= -2536 (678) */
/* 3216 */	
			0x11, 0x0,	/* FC_RP */
/* 3218 */	NdrFcShort( 0xfffff614 ),	/* Offset= -2540 (678) */
/* 3220 */	
			0x11, 0x0,	/* FC_RP */
/* 3222 */	NdrFcShort( 0xfffff610 ),	/* Offset= -2544 (678) */
/* 3224 */	
			0x11, 0x0,	/* FC_RP */
/* 3226 */	NdrFcShort( 0xfffff61e ),	/* Offset= -2530 (696) */
/* 3228 */	
			0x11, 0x0,	/* FC_RP */
/* 3230 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3232) */
/* 3232 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 3234 */	NdrFcShort( 0x40 ),	/* 64 */
/* 3236 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3238 */	NdrFcShort( 0xfffff612 ),	/* Offset= -2542 (696) */
/* 3240 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3242 */	NdrFcShort( 0xfffff60e ),	/* Offset= -2546 (696) */
/* 3244 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 3246 */	0x0,		/* 0 */
			NdrFcShort( 0xfffff5f7 ),	/* Offset= -2569 (678) */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 3250 */	0x0,		/* 0 */
			NdrFcShort( 0xfffff5f3 ),	/* Offset= -2573 (678) */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 3254 */	0x0,		/* 0 */
			NdrFcShort( 0xfffff5ef ),	/* Offset= -2577 (678) */
			0x8,		/* FC_LONG */
/* 3258 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3260 */	
			0x11, 0x0,	/* FC_RP */
/* 3262 */	NdrFcShort( 0xfffff5fa ),	/* Offset= -2566 (696) */
/* 3264 */	
			0x12, 0x0,	/* FC_UP */
/* 3266 */	NdrFcShort( 0xfffff5f6 ),	/* Offset= -2570 (696) */
/* 3268 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3270 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3272) */
/* 3272 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3274 */	NdrFcLong( 0x138 ),	/* 312 */
/* 3278 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3280 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3282 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3284 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3286 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3288 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3290 */	
			0x11, 0x0,	/* FC_RP */
/* 3292 */	NdrFcShort( 0xfffff5dc ),	/* Offset= -2596 (696) */
/* 3294 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3296 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3298) */
/* 3298 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3300 */	NdrFcLong( 0x138 ),	/* 312 */
/* 3304 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3306 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3308 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3310 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3312 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3314 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3316 */	
			0x11, 0x0,	/* FC_RP */
/* 3318 */	NdrFcShort( 0xfffff5c2 ),	/* Offset= -2622 (696) */
/* 3320 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3322 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3324) */
/* 3324 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3326 */	NdrFcLong( 0x13b ),	/* 315 */
/* 3330 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3332 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3334 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3336 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3338 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3340 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3342 */	
			0x11, 0x0,	/* FC_RP */
/* 3344 */	NdrFcShort( 0x14 ),	/* Offset= 20 (3364) */
/* 3346 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 3348 */	NdrFcShort( 0xc ),	/* 12 */
/* 3350 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3352 */	NdrFcShort( 0x8 ),	/* Offset= 8 (3360) */
/* 3354 */	0x36,		/* FC_POINTER */
			0x8,		/* FC_LONG */
/* 3356 */	0x6,		/* FC_SHORT */
			0x3e,		/* FC_STRUCTPAD2 */
/* 3358 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3360 */	
			0x13, 0x8,	/* FC_OP [simple_pointer] */
/* 3362 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 3364 */	
			0x21,		/* FC_BOGUS_ARRAY */
			0x3,		/* 3 */
/* 3366 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3368 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3370 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3372 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3374 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3376 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3378 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (3346) */
/* 3380 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3382 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3384 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3386 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3388 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3390) */
/* 3390 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3392 */	NdrFcLong( 0x139 ),	/* 313 */
/* 3396 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3398 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3400 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3402 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3404 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3406 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 3408 */	
			0x11, 0x0,	/* FC_RP */
/* 3410 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3412) */
/* 3412 */	
			0x1c,		/* FC_CVARRAY */
			0x3,		/* 3 */
/* 3414 */	NdrFcShort( 0x40 ),	/* 64 */
/* 3416 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x0,		/*  */
/* 3418 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 3420 */	0x29,		/* Corr desc:  parameter, FC_ULONG */
			0x54,		/* FC_DEREFERENCE */
/* 3422 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 3424 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 3426 */	NdrFcShort( 0xffffff3e ),	/* Offset= -194 (3232) */
/* 3428 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 3430 */	
			0x11, 0xc,	/* FC_RP [alloced_on_stack] [simple_pointer] */
/* 3432 */	0x8,		/* FC_LONG */
			0x5c,		/* FC_PAD */
/* 3434 */	
			0x11, 0x10,	/* FC_RP [pointer_deref] */
/* 3436 */	NdrFcShort( 0x2 ),	/* Offset= 2 (3438) */
/* 3438 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 3440 */	NdrFcLong( 0x13b ),	/* 315 */
/* 3444 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3446 */	NdrFcShort( 0x0 ),	/* 0 */
/* 3448 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 3450 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3452 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 3454 */	0x0,		/* 0 */
			0x46,		/* 70 */

			0x0
        }
    };

static const USER_MARSHAL_ROUTINE_QUADRUPLE UserMarshalRoutines[ WIRE_MARSHAL_TABLE_SIZE ] = 
        {
            
            {
            BSTR_UserSize
            ,BSTR_UserMarshal
            ,BSTR_UserUnmarshal
            ,BSTR_UserFree
            },
            {
            LPSAFEARRAY_UserSize
            ,LPSAFEARRAY_UserMarshal
            ,LPSAFEARRAY_UserUnmarshal
            ,LPSAFEARRAY_UserFree
            }

        };


static void __RPC_USER IPropertyStorage_PROPVARIANTExprEval_0000( PMIDL_STUB_MESSAGE pStubMsg )
{
    PROPVARIANT *pS	=	( PROPVARIANT * )(pStubMsg->StackTop - 8);
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( ( unsigned short  )pS->vt );
}

static void __RPC_USER IPropertyStorage_CLIPDATAExprEval_0001( PMIDL_STUB_MESSAGE pStubMsg )
{
    CLIPDATA *pS	=	( CLIPDATA * )pStubMsg->StackTop;
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->cbSize - 4 );
}

static const EXPR_EVAL ExprEvalRoutines[] = 
    {
    IPropertyStorage_PROPVARIANTExprEval_0000
    ,IPropertyStorage_CLIPDATAExprEval_0001
    };



/* Standard interface: __MIDL_itf_prop_0000, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */


/* Object interface: IUnknown, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */


/* Object interface: IPropertyStorage, ver. 0.0,
   GUID={0x00000138,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IPropertyStorage_FormatStringOffsetTable[] =
    {
    0,
    40,
    86,
    120,
    160,
    200,
    234,
    262,
    284,
    312,
    352,
    380
    };

static const MIDL_STUBLESS_PROXY_INFO IPropertyStorage_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPropertyStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPropertyStorage_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPropertyStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(15) _IPropertyStorageProxyVtbl = 
{
    &IPropertyStorage_ProxyInfo,
    &IID_IPropertyStorage,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::ReadMultiple */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::WriteMultiple */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::DeleteMultiple */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::ReadPropertyNames */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::WritePropertyNames */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::DeletePropertyNames */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::Commit */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::Revert */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::Enum */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::SetTimes */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::SetClass */ ,
    (void *) (INT_PTR) -1 /* IPropertyStorage::Stat */
};

const CInterfaceStubVtbl _IPropertyStorageStubVtbl =
{
    &IID_IPropertyStorage,
    &IPropertyStorage_ServerInfo,
    15,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IPropertySetStorage, ver. 0.0,
   GUID={0x0000013A,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IPropertySetStorage_FormatStringOffsetTable[] =
    {
    408,
    460,
    500,
    528
    };

static const MIDL_STUBLESS_PROXY_INFO IPropertySetStorage_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IPropertySetStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const MIDL_SERVER_INFO IPropertySetStorage_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IPropertySetStorage_FormatStringOffsetTable[-3],
    0,
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IPropertySetStorageProxyVtbl = 
{
    &IPropertySetStorage_ProxyInfo,
    &IID_IPropertySetStorage,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    (void *) (INT_PTR) -1 /* IPropertySetStorage::Create */ ,
    (void *) (INT_PTR) -1 /* IPropertySetStorage::Open */ ,
    (void *) (INT_PTR) -1 /* IPropertySetStorage::Delete */ ,
    (void *) (INT_PTR) -1 /* IPropertySetStorage::Enum */
};

const CInterfaceStubVtbl _IPropertySetStorageStubVtbl =
{
    &IID_IPropertySetStorage,
    &IPropertySetStorage_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumSTATPROPSTG, ver. 0.0,
   GUID={0x00000139,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumSTATPROPSTG_FormatStringOffsetTable[] =
    {
    556,
    596,
    624,
    646
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumSTATPROPSTG_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumSTATPROPSTG_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumSTATPROPSTG_StubThunkTable[] = 
    {
    IEnumSTATPROPSTG_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumSTATPROPSTG_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumSTATPROPSTG_FormatStringOffsetTable[-3],
    &IEnumSTATPROPSTG_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumSTATPROPSTGProxyVtbl = 
{
    &IEnumSTATPROPSTG_ProxyInfo,
    &IID_IEnumSTATPROPSTG,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumSTATPROPSTG_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumSTATPROPSTG::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumSTATPROPSTG::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumSTATPROPSTG::Clone */
};

const CInterfaceStubVtbl _IEnumSTATPROPSTGStubVtbl =
{
    &IID_IEnumSTATPROPSTG,
    &IEnumSTATPROPSTG_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Object interface: IEnumSTATPROPSETSTG, ver. 0.0,
   GUID={0x0000013B,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */

#pragma code_seg(".orpc")
static const unsigned short IEnumSTATPROPSETSTG_FormatStringOffsetTable[] =
    {
    674,
    714,
    742,
    764
    };

static const MIDL_STUBLESS_PROXY_INFO IEnumSTATPROPSETSTG_ProxyInfo =
    {
    &Object_StubDesc,
    __MIDL_ProcFormatString.Format,
    &IEnumSTATPROPSETSTG_FormatStringOffsetTable[-3],
    0,
    0,
    0
    };


static const STUB_THUNK IEnumSTATPROPSETSTG_StubThunkTable[] = 
    {
    IEnumSTATPROPSETSTG_RemoteNext_Thunk,
    0,
    0,
    0
    };

static const MIDL_SERVER_INFO IEnumSTATPROPSETSTG_ServerInfo = 
    {
    &Object_StubDesc,
    0,
    __MIDL_ProcFormatString.Format,
    &IEnumSTATPROPSETSTG_FormatStringOffsetTable[-3],
    &IEnumSTATPROPSETSTG_StubThunkTable[-3],
    0,
    0,
    0};
CINTERFACE_PROXY_VTABLE(7) _IEnumSTATPROPSETSTGProxyVtbl = 
{
    &IEnumSTATPROPSETSTG_ProxyInfo,
    &IID_IEnumSTATPROPSETSTG,
    IUnknown_QueryInterface_Proxy,
    IUnknown_AddRef_Proxy,
    IUnknown_Release_Proxy ,
    IEnumSTATPROPSETSTG_Next_Proxy ,
    (void *) (INT_PTR) -1 /* IEnumSTATPROPSETSTG::Skip */ ,
    (void *) (INT_PTR) -1 /* IEnumSTATPROPSETSTG::Reset */ ,
    (void *) (INT_PTR) -1 /* IEnumSTATPROPSETSTG::Clone */
};

const CInterfaceStubVtbl _IEnumSTATPROPSETSTGStubVtbl =
{
    &IID_IEnumSTATPROPSETSTG,
    &IEnumSTATPROPSETSTG_ServerInfo,
    7,
    0, /* pure interpreted */
    CStdStubBuffer_METHODS
};


/* Standard interface: __MIDL_itf_prop_0114, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */

static const MIDL_STUB_DESC Object_StubDesc = 
    {
    0,
    NdrOleAllocate,
    NdrOleFree,
    0,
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
    UserMarshalRoutines,
    0,  /* notify & notify_flag routine table */
    0x1, /* MIDL flag */
    0, /* cs routines */
    0,   /* proxy/server info */
    0   /* Reserved5 */
    };

const CInterfaceProxyVtbl * _prop_ProxyVtblList[] = 
{
    ( CInterfaceProxyVtbl *) &_IPropertyStorageProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumSTATPROPSTGProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IPropertySetStorageProxyVtbl,
    ( CInterfaceProxyVtbl *) &_IEnumSTATPROPSETSTGProxyVtbl,
    0
};

const CInterfaceStubVtbl * _prop_StubVtblList[] = 
{
    ( CInterfaceStubVtbl *) &_IPropertyStorageStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumSTATPROPSTGStubVtbl,
    ( CInterfaceStubVtbl *) &_IPropertySetStorageStubVtbl,
    ( CInterfaceStubVtbl *) &_IEnumSTATPROPSETSTGStubVtbl,
    0
};

PCInterfaceName const _prop_InterfaceNamesList[] = 
{
    "IPropertyStorage",
    "IEnumSTATPROPSTG",
    "IPropertySetStorage",
    "IEnumSTATPROPSETSTG",
    0
};


#define _prop_CHECK_IID(n)	IID_GENERIC_CHECK_IID( _prop, pIID, n)

int __stdcall _prop_IID_Lookup( const IID * pIID, int * pIndex )
{
    IID_BS_LOOKUP_SETUP

    IID_BS_LOOKUP_INITIAL_TEST( _prop, 4, 2 )
    IID_BS_LOOKUP_NEXT_TEST( _prop, 1 )
    IID_BS_LOOKUP_RETURN_RESULT( _prop, 4, *pIndex )
    
}

const ExtendedProxyFileInfo prop_ProxyFileInfo = 
{
    (PCInterfaceProxyVtblList *) & _prop_ProxyVtblList,
    (PCInterfaceStubVtblList *) & _prop_StubVtblList,
    (const PCInterfaceName * ) & _prop_InterfaceNamesList,
    0, // no delegation
    & _prop_IID_Lookup, 
    4,
    2,
    0, /* table of [async_uuid] interfaces */
    0, /* Filler1 */
    0, /* Filler2 */
    0  /* Filler3 */
};


#endif /* !defined(_M_IA64) && !defined(_M_AMD64)*/

