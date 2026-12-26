
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC client stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:04:37 2026
 */
/* Compiler settings for privact.idl:
    Oicf, W1, Zp8, env=Win32 (32b run)
    protocol : dce , ms_ext, c_ext, oldnames, robust
    error checks: allocation ref bounds_check enum stub_data , no_format_optimization
    VC __declspec() decoration level: 
         __declspec(uuid()), __declspec(selectany), __declspec(novtable)
         DECLSPEC_UUID(), MIDL_INTERFACE()
*/
//@@MIDL_FILE_HEADING(  )

#if !defined(_M_IA64) && !defined(_M_AMD64)
#include <string.h>

#include "rawprivact.h"

#define TYPE_FORMAT_STRING_SIZE   273                               
#define PROC_FORMAT_STRING_SIZE   309                               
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


/* Standard interface: ISCMActivator, ver. 0.0,
   GUID={0x00000136,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}} */



static const RPC_CLIENT_INTERFACE ISCMActivator___RpcClientInterface =
    {
    sizeof(RPC_CLIENT_INTERFACE),
    {{0x00000136,0x0000,0x0000,{0xC0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}},{0,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    0,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE ISCMActivator_ClientIfHandle = (RPC_IF_HANDLE)& ISCMActivator___RpcClientInterface;

static const MIDL_STUB_DESC ISCMActivator_StubDesc;

static RPC_BINDING_HANDLE ISCMActivator__MIDL_AutoBindHandle;


HRESULT DummyQueryInterfaceISCMActivator( 
    /* [in] */ handle_t rpc,
    /* [ref][in] */ ORPCTHIS *orpcthis,
    /* [ref][in] */ LOCALTHIS *localthis,
    /* [ref][out] */ ORPCTHAT *orpcthat,
    /* [in] */ DWORD dummy)
{

    CLIENT_CALL_RETURN _RetVal;

    _RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&ISCMActivator_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[0],
                  ( unsigned char * )&rpc);
    return ( HRESULT  )_RetVal.Simple;
    
}


HRESULT DummyAddRefISCMActivator( 
    /* [in] */ handle_t rpc,
    /* [ref][in] */ ORPCTHIS *orpcthis,
    /* [ref][in] */ LOCALTHIS *localthis,
    /* [ref][out] */ ORPCTHAT *orpcthat,
    /* [in] */ DWORD dummy)
{

    CLIENT_CALL_RETURN _RetVal;

    _RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&ISCMActivator_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[58],
                  ( unsigned char * )&rpc);
    return ( HRESULT  )_RetVal.Simple;
    
}


HRESULT DummyReleaseISCMActivator( 
    /* [in] */ handle_t rpc,
    /* [ref][in] */ ORPCTHIS *orpcthis,
    /* [ref][in] */ LOCALTHIS *localthis,
    /* [ref][out] */ ORPCTHAT *orpcthat,
    /* [in] */ DWORD dummy)
{

    CLIENT_CALL_RETURN _RetVal;

    _RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&ISCMActivator_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[116],
                  ( unsigned char * )&rpc);
    return ( HRESULT  )_RetVal.Simple;
    
}


HRESULT SCMActivatorGetClassObject( 
    /* [in] */ handle_t rpc,
    /* [ref][in] */ ORPCTHIS *orpcthis,
    /* [ref][in] */ LOCALTHIS *localthis,
    /* [ref][out] */ ORPCTHAT *orpcthat,
    /* [unique][in] */ MInterfacePointer *pActProperties,
    /* [out] */ MInterfacePointer **ppActProperties)
{

    CLIENT_CALL_RETURN _RetVal;

    _RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&ISCMActivator_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[174],
                  ( unsigned char * )&rpc);
    return ( HRESULT  )_RetVal.Simple;
    
}


HRESULT SCMActivatorCreateInstance( 
    /* [in] */ handle_t rpc,
    /* [ref][in] */ ORPCTHIS *orpcthis,
    /* [ref][in] */ LOCALTHIS *localthis,
    /* [ref][out] */ ORPCTHAT *orpcthat,
    /* [unique][in] */ MInterfacePointer *pUnkOuter,
    /* [unique][in] */ MInterfacePointer *pActProperties,
    /* [out] */ MInterfacePointer **ppActProperties)
{

    CLIENT_CALL_RETURN _RetVal;

    _RetVal = NdrClientCall2(
                  ( PMIDL_STUB_DESC  )&ISCMActivator_StubDesc,
                  (PFORMAT_STRING) &__MIDL_ProcFormatString.Format[238],
                  ( unsigned char * )&rpc);
    return ( HRESULT  )_RetVal.Simple;
    
}

static const EXPR_EVAL ExprEvalRoutines[];

#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
#endif

#if !(TARGET_IS_NT50_OR_LATER)
#error You need a Windows 2000 or later to run this stub because it uses these features:
#error   /robust command line switch.
#error However, your C/C++ compilation flags indicate you intend to run this app on earlier systems.
#error This app will die there with the RPC_X_WRONG_STUB_VERSION error.
#endif


static const MIDL_PROC_FORMAT_STRING __MIDL_ProcFormatString =
    {
        0,
        {

	/* Procedure DummyQueryInterfaceISCMActivator */

			0x0,		/* 0 */
			0x48,		/* Old Flags:  */
/*  2 */	NdrFcLong( 0x0 ),	/* 0 */
/*  6 */	NdrFcShort( 0x0 ),	/* 0 */
/*  8 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 10 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 12 */	NdrFcShort( 0x0 ),	/* x86 Stack size/offset = 0 */
/* 14 */	NdrFcShort( 0x34 ),	/* 52 */
/* 16 */	NdrFcShort( 0x8 ),	/* 8 */
/* 18 */	0x47,		/* Oi2 Flags:  srv must size, clt must size, has return, has ext, */
			0x5,		/* 5 */
/* 20 */	0x8,		/* 8 */
			0x7,		/* Ext Flags:  new corr desc, clt corr check, srv corr check, */
/* 22 */	NdrFcShort( 0x2 ),	/* 2 */
/* 24 */	NdrFcShort( 0x2 ),	/* 2 */
/* 26 */	NdrFcShort( 0x0 ),	/* 0 */

	/* Parameter rpc */

/* 28 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 30 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 32 */	NdrFcShort( 0x6e ),	/* Type Offset=110 */

	/* Parameter orpcthis */

/* 34 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 36 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 38 */	NdrFcShort( 0x90 ),	/* Type Offset=144 */

	/* Parameter localthis */

/* 40 */	NdrFcShort( 0x2113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=8 */
/* 42 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 44 */	NdrFcShort( 0x9c ),	/* Type Offset=156 */

	/* Parameter orpcthat */

/* 46 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 48 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 50 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dummy */

/* 52 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 54 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 56 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DummyAddRefISCMActivator */


	/* Return value */

/* 58 */	0x0,		/* 0 */
			0x48,		/* Old Flags:  */
/* 60 */	NdrFcLong( 0x0 ),	/* 0 */
/* 64 */	NdrFcShort( 0x1 ),	/* 1 */
/* 66 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 68 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 70 */	NdrFcShort( 0x0 ),	/* x86 Stack size/offset = 0 */
/* 72 */	NdrFcShort( 0x34 ),	/* 52 */
/* 74 */	NdrFcShort( 0x8 ),	/* 8 */
/* 76 */	0x47,		/* Oi2 Flags:  srv must size, clt must size, has return, has ext, */
			0x5,		/* 5 */
/* 78 */	0x8,		/* 8 */
			0x7,		/* Ext Flags:  new corr desc, clt corr check, srv corr check, */
/* 80 */	NdrFcShort( 0x2 ),	/* 2 */
/* 82 */	NdrFcShort( 0x2 ),	/* 2 */
/* 84 */	NdrFcShort( 0x0 ),	/* 0 */

	/* Parameter rpc */

/* 86 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 88 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 90 */	NdrFcShort( 0x6e ),	/* Type Offset=110 */

	/* Parameter orpcthis */

/* 92 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 94 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 96 */	NdrFcShort( 0x90 ),	/* Type Offset=144 */

	/* Parameter localthis */

/* 98 */	NdrFcShort( 0x2113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=8 */
/* 100 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 102 */	NdrFcShort( 0x9c ),	/* Type Offset=156 */

	/* Parameter orpcthat */

/* 104 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 106 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 108 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dummy */

/* 110 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 112 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 114 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure DummyReleaseISCMActivator */


	/* Return value */

/* 116 */	0x0,		/* 0 */
			0x48,		/* Old Flags:  */
/* 118 */	NdrFcLong( 0x0 ),	/* 0 */
/* 122 */	NdrFcShort( 0x2 ),	/* 2 */
/* 124 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 126 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 128 */	NdrFcShort( 0x0 ),	/* x86 Stack size/offset = 0 */
/* 130 */	NdrFcShort( 0x34 ),	/* 52 */
/* 132 */	NdrFcShort( 0x8 ),	/* 8 */
/* 134 */	0x47,		/* Oi2 Flags:  srv must size, clt must size, has return, has ext, */
			0x5,		/* 5 */
/* 136 */	0x8,		/* 8 */
			0x7,		/* Ext Flags:  new corr desc, clt corr check, srv corr check, */
/* 138 */	NdrFcShort( 0x2 ),	/* 2 */
/* 140 */	NdrFcShort( 0x2 ),	/* 2 */
/* 142 */	NdrFcShort( 0x0 ),	/* 0 */

	/* Parameter rpc */

/* 144 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 146 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 148 */	NdrFcShort( 0x6e ),	/* Type Offset=110 */

	/* Parameter orpcthis */

/* 150 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 152 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 154 */	NdrFcShort( 0x90 ),	/* Type Offset=144 */

	/* Parameter localthis */

/* 156 */	NdrFcShort( 0x2113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=8 */
/* 158 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 160 */	NdrFcShort( 0x9c ),	/* Type Offset=156 */

	/* Parameter orpcthat */

/* 162 */	NdrFcShort( 0x48 ),	/* Flags:  in, base type, */
/* 164 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 166 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Parameter dummy */

/* 168 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 170 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 172 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SCMActivatorGetClassObject */


	/* Return value */

/* 174 */	0x0,		/* 0 */
			0x48,		/* Old Flags:  */
/* 176 */	NdrFcLong( 0x0 ),	/* 0 */
/* 180 */	NdrFcShort( 0x3 ),	/* 3 */
/* 182 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 184 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 186 */	NdrFcShort( 0x0 ),	/* x86 Stack size/offset = 0 */
/* 188 */	NdrFcShort( 0x2c ),	/* 44 */
/* 190 */	NdrFcShort( 0x8 ),	/* 8 */
/* 192 */	0x47,		/* Oi2 Flags:  srv must size, clt must size, has return, has ext, */
			0x6,		/* 6 */
/* 194 */	0x8,		/* 8 */
			0x7,		/* Ext Flags:  new corr desc, clt corr check, srv corr check, */
/* 196 */	NdrFcShort( 0x3 ),	/* 3 */
/* 198 */	NdrFcShort( 0x3 ),	/* 3 */
/* 200 */	NdrFcShort( 0x0 ),	/* 0 */

	/* Parameter rpc */

/* 202 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 204 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 206 */	NdrFcShort( 0x6e ),	/* Type Offset=110 */

	/* Parameter orpcthis */

/* 208 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 210 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 212 */	NdrFcShort( 0x90 ),	/* Type Offset=144 */

	/* Parameter localthis */

/* 214 */	NdrFcShort( 0x2113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=8 */
/* 216 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 218 */	NdrFcShort( 0x9c ),	/* Type Offset=156 */

	/* Parameter orpcthat */

/* 220 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 222 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 224 */	NdrFcShort( 0xd4 ),	/* Type Offset=212 */

	/* Parameter pActProperties */

/* 226 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 228 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 230 */	NdrFcShort( 0xec ),	/* Type Offset=236 */

	/* Parameter ppActProperties */

/* 232 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 234 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 236 */	0x8,		/* FC_LONG */
			0x0,		/* 0 */

	/* Procedure SCMActivatorCreateInstance */


	/* Return value */

/* 238 */	0x0,		/* 0 */
			0x48,		/* Old Flags:  */
/* 240 */	NdrFcLong( 0x0 ),	/* 0 */
/* 244 */	NdrFcShort( 0x4 ),	/* 4 */
/* 246 */	NdrFcShort( 0x20 ),	/* x86 Stack size/offset = 32 */
/* 248 */	0x32,		/* FC_BIND_PRIMITIVE */
			0x0,		/* 0 */
/* 250 */	NdrFcShort( 0x0 ),	/* x86 Stack size/offset = 0 */
/* 252 */	NdrFcShort( 0x2c ),	/* 44 */
/* 254 */	NdrFcShort( 0x8 ),	/* 8 */
/* 256 */	0x47,		/* Oi2 Flags:  srv must size, clt must size, has return, has ext, */
			0x7,		/* 7 */
/* 258 */	0x8,		/* 8 */
			0x7,		/* Ext Flags:  new corr desc, clt corr check, srv corr check, */
/* 260 */	NdrFcShort( 0x3 ),	/* 3 */
/* 262 */	NdrFcShort( 0x4 ),	/* 4 */
/* 264 */	NdrFcShort( 0x0 ),	/* 0 */

	/* Parameter rpc */

/* 266 */	NdrFcShort( 0x10b ),	/* Flags:  must size, must free, in, simple ref, */
/* 268 */	NdrFcShort( 0x4 ),	/* x86 Stack size/offset = 4 */
/* 270 */	NdrFcShort( 0x6e ),	/* Type Offset=110 */

	/* Parameter orpcthis */

/* 272 */	NdrFcShort( 0x10a ),	/* Flags:  must free, in, simple ref, */
/* 274 */	NdrFcShort( 0x8 ),	/* x86 Stack size/offset = 8 */
/* 276 */	NdrFcShort( 0x90 ),	/* Type Offset=144 */

	/* Parameter localthis */

/* 278 */	NdrFcShort( 0x2113 ),	/* Flags:  must size, must free, out, simple ref, srv alloc size=8 */
/* 280 */	NdrFcShort( 0xc ),	/* x86 Stack size/offset = 12 */
/* 282 */	NdrFcShort( 0x9c ),	/* Type Offset=156 */

	/* Parameter orpcthat */

/* 284 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 286 */	NdrFcShort( 0x10 ),	/* x86 Stack size/offset = 16 */
/* 288 */	NdrFcShort( 0x100 ),	/* Type Offset=256 */

	/* Parameter pUnkOuter */

/* 290 */	NdrFcShort( 0xb ),	/* Flags:  must size, must free, in, */
/* 292 */	NdrFcShort( 0x14 ),	/* x86 Stack size/offset = 20 */
/* 294 */	NdrFcShort( 0x104 ),	/* Type Offset=260 */

	/* Parameter pActProperties */

/* 296 */	NdrFcShort( 0x2013 ),	/* Flags:  must size, must free, out, srv alloc size=8 */
/* 298 */	NdrFcShort( 0x18 ),	/* x86 Stack size/offset = 24 */
/* 300 */	NdrFcShort( 0x108 ),	/* Type Offset=264 */

	/* Parameter ppActProperties */

/* 302 */	NdrFcShort( 0x70 ),	/* Flags:  out, return, base type, */
/* 304 */	NdrFcShort( 0x1c ),	/* x86 Stack size/offset = 28 */
/* 306 */	0x8,		/* FC_LONG */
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
/*  4 */	NdrFcShort( 0x6a ),	/* Offset= 106 (110) */
/*  6 */	
			0x15,		/* FC_STRUCT */
			0x1,		/* 1 */
/*  8 */	NdrFcShort( 0x4 ),	/* 4 */
/* 10 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 12 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 14 */	
			0x1d,		/* FC_SMFARRAY */
			0x0,		/* 0 */
/* 16 */	NdrFcShort( 0x8 ),	/* 8 */
/* 18 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 20 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 22 */	NdrFcShort( 0x10 ),	/* 16 */
/* 24 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 26 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 28 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (14) */
			0x5b,		/* FC_END */
/* 32 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 34 */	NdrFcShort( 0x1 ),	/* 1 */
/* 36 */	0x0,		/* Corr desc:  */
			0x59,		/* FC_CALLBACK */
/* 38 */	NdrFcShort( 0x0 ),	/* 0 */
/* 40 */	NdrFcShort( 0x0 ),	/* Corr flags:  */
/* 42 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 44 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 46 */	NdrFcShort( 0x14 ),	/* 20 */
/* 48 */	NdrFcShort( 0xfffffff0 ),	/* Offset= -16 (32) */
/* 50 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 52 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (20) */
/* 54 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 56 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 58 */	NdrFcShort( 0x4 ),	/* 4 */
/* 60 */	0x10,		/* Corr desc:  field pointer,  */
			0x59,		/* FC_CALLBACK */
/* 62 */	NdrFcShort( 0x1 ),	/* 1 */
/* 64 */	NdrFcShort( 0x0 ),	/* Corr flags:  */
/* 66 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 68 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 70 */	NdrFcShort( 0x4 ),	/* 4 */
/* 72 */	NdrFcShort( 0x0 ),	/* 0 */
/* 74 */	NdrFcShort( 0x1 ),	/* 1 */
/* 76 */	NdrFcShort( 0x0 ),	/* 0 */
/* 78 */	NdrFcShort( 0x0 ),	/* 0 */
/* 80 */	0x12, 0x0,	/* FC_UP */
/* 82 */	NdrFcShort( 0xffffffda ),	/* Offset= -38 (44) */
/* 84 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 86 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 88 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 90 */	NdrFcShort( 0xc ),	/* 12 */
/* 92 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 94 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 96 */	NdrFcShort( 0x8 ),	/* 8 */
/* 98 */	NdrFcShort( 0x8 ),	/* 8 */
/* 100 */	0x12, 0x0,	/* FC_UP */
/* 102 */	NdrFcShort( 0xffffffd2 ),	/* Offset= -46 (56) */
/* 104 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 106 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 108 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 110 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 112 */	NdrFcShort( 0x20 ),	/* 32 */
/* 114 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 116 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 118 */	NdrFcShort( 0x1c ),	/* 28 */
/* 120 */	NdrFcShort( 0x1c ),	/* 28 */
/* 122 */	0x12, 0x0,	/* FC_UP */
/* 124 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (88) */
/* 126 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 128 */	0x0,		/* 0 */
			NdrFcShort( 0xffffff85 ),	/* Offset= -123 (6) */
			0x8,		/* FC_LONG */
/* 132 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 134 */	0x0,		/* 0 */
			NdrFcShort( 0xffffff8d ),	/* Offset= -115 (20) */
			0x8,		/* FC_LONG */
/* 138 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 140 */	
			0x11, 0x0,	/* FC_RP */
/* 142 */	NdrFcShort( 0x2 ),	/* Offset= 2 (144) */
/* 144 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 146 */	NdrFcShort( 0x8 ),	/* 8 */
/* 148 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 150 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 152 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 154 */	NdrFcShort( 0x2 ),	/* Offset= 2 (156) */
/* 156 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 158 */	NdrFcShort( 0x8 ),	/* 8 */
/* 160 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 162 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 164 */	NdrFcShort( 0x4 ),	/* 4 */
/* 166 */	NdrFcShort( 0x4 ),	/* 4 */
/* 168 */	0x12, 0x0,	/* FC_UP */
/* 170 */	NdrFcShort( 0xffffffae ),	/* Offset= -82 (88) */
/* 172 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 174 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 176 */	
			0x11, 0x0,	/* FC_RP */
/* 178 */	NdrFcShort( 0xffffffbc ),	/* Offset= -68 (110) */
/* 180 */	
			0x11, 0x0,	/* FC_RP */
/* 182 */	NdrFcShort( 0xffffffda ),	/* Offset= -38 (144) */
/* 184 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 186 */	NdrFcShort( 0xffffffe2 ),	/* Offset= -30 (156) */
/* 188 */	
			0x11, 0x0,	/* FC_RP */
/* 190 */	NdrFcShort( 0xffffffb0 ),	/* Offset= -80 (110) */
/* 192 */	
			0x11, 0x0,	/* FC_RP */
/* 194 */	NdrFcShort( 0xffffffce ),	/* Offset= -50 (144) */
/* 196 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 198 */	NdrFcShort( 0xffffffd6 ),	/* Offset= -42 (156) */
/* 200 */	
			0x11, 0x0,	/* FC_RP */
/* 202 */	NdrFcShort( 0xffffffa4 ),	/* Offset= -92 (110) */
/* 204 */	
			0x11, 0x0,	/* FC_RP */
/* 206 */	NdrFcShort( 0xffffffc2 ),	/* Offset= -62 (144) */
/* 208 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 210 */	NdrFcShort( 0xffffffca ),	/* Offset= -54 (156) */
/* 212 */	
			0x12, 0x0,	/* FC_UP */
/* 214 */	NdrFcShort( 0xe ),	/* Offset= 14 (228) */
/* 216 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 218 */	NdrFcShort( 0x1 ),	/* 1 */
/* 220 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 222 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 224 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 226 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 228 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 230 */	NdrFcShort( 0x4 ),	/* 4 */
/* 232 */	NdrFcShort( 0xfffffff0 ),	/* Offset= -16 (216) */
/* 234 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 236 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 238 */	NdrFcShort( 0x2 ),	/* Offset= 2 (240) */
/* 240 */	
			0x12, 0x0,	/* FC_UP */
/* 242 */	NdrFcShort( 0xfffffff2 ),	/* Offset= -14 (228) */
/* 244 */	
			0x11, 0x0,	/* FC_RP */
/* 246 */	NdrFcShort( 0xffffff78 ),	/* Offset= -136 (110) */
/* 248 */	
			0x11, 0x0,	/* FC_RP */
/* 250 */	NdrFcShort( 0xffffff96 ),	/* Offset= -106 (144) */
/* 252 */	
			0x11, 0x4,	/* FC_RP [alloced_on_stack] */
/* 254 */	NdrFcShort( 0xffffff9e ),	/* Offset= -98 (156) */
/* 256 */	
			0x12, 0x0,	/* FC_UP */
/* 258 */	NdrFcShort( 0xffffffe2 ),	/* Offset= -30 (228) */
/* 260 */	
			0x12, 0x0,	/* FC_UP */
/* 262 */	NdrFcShort( 0xffffffde ),	/* Offset= -34 (228) */
/* 264 */	
			0x11, 0x14,	/* FC_RP [alloced_on_stack] [pointer_deref] */
/* 266 */	NdrFcShort( 0x2 ),	/* Offset= 2 (268) */
/* 268 */	
			0x12, 0x0,	/* FC_UP */
/* 270 */	NdrFcShort( 0xffffffd6 ),	/* Offset= -42 (228) */

			0x0
        }
    };

static void __RPC_USER ISCMActivator_ORPC_EXTENTExprEval_0000( PMIDL_STUB_MESSAGE pStubMsg )
{
    ORPC_EXTENT *pS	=	( ORPC_EXTENT * )(pStubMsg->StackTop - 20);
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->size + 7 & ~7 );
}

static void __RPC_USER ISCMActivator_ORPC_EXTENT_ARRAYExprEval_0001( PMIDL_STUB_MESSAGE pStubMsg )
{
    ORPC_EXTENT_ARRAY *pS	=	( ORPC_EXTENT_ARRAY * )pStubMsg->StackTop;
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->size + 1 & ~1 );
}

static const EXPR_EVAL ExprEvalRoutines[] = 
    {
    ISCMActivator_ORPC_EXTENTExprEval_0000
    ,ISCMActivator_ORPC_EXTENT_ARRAYExprEval_0001
    };


static const unsigned short ISCMActivator_FormatStringOffsetTable[] =
    {
    0,
    58,
    116,
    174,
    238
    };


static const MIDL_STUB_DESC ISCMActivator_StubDesc = 
    {
    (void *)& ISCMActivator___RpcClientInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    &ISCMActivator__MIDL_AutoBindHandle,
    0,
    0,
    ExprEvalRoutines,
    0,
    __MIDL_TypeFormatString.Format,
    1, /* -error bounds_check flag */
    0x50002, /* Ndr library version */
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

