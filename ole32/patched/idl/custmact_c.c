
#pragma warning( disable: 4049 )  /* more than 64k source lines */

/* this ALWAYS GENERATED file contains the RPC client stubs */


 /* File created by MIDL compiler version 6.00.0347 */
/* at Fri Dec 25 02:05:40 2026
 */
/* Compiler settings for custmact.idl:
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

#include "custmact.h"

#define TYPE_FORMAT_STRING_SIZE   941                               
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


/* Pickling interface: IActivatorCustomMarshal, ver. 0.0,
   GUID={0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}} */



static const RPC_CLIENT_INTERFACE IActivatorCustomMarshal___RpcClientInterface =
    {
    sizeof(RPC_CLIENT_INTERFACE),
    {{0x00000000,0x0000,0x0000,{0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}},{0,0}},
    {{0x8A885D04,0x1CEB,0x11C9,{0x9F,0xE8,0x08,0x00,0x2B,0x10,0x48,0x60}},{2,0}},
    0,
    0,
    0,
    0,
    0,
    0x00000000
    };
RPC_IF_HANDLE IActivatorCustomMarshal_ClientIfHandle = (RPC_IF_HANDLE)& IActivatorCustomMarshal___RpcClientInterface;

static const MIDL_STUB_DESC IActivatorCustomMarshal_StubDesc;

static RPC_BINDING_HANDLE IActivatorCustomMarshal__MIDL_AutoBindHandle;

static MIDL_TYPE_PICKLING_INFO __MIDL_TypePicklingInfo =
    {
    0x33205054, /* Signature & version: TP 1 */
    0x3, /* Flags: Oicf NewCorrDesc */
    0,
    0,
    0,
    };

size_t
CustomOpaqueData_AlignSize(
    handle_t _MidlEsHandle,
    CustomOpaqueData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[32],
                        _pType);
}

void
CustomOpaqueData_Encode(
    handle_t _MidlEsHandle,
    CustomOpaqueData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[32],
                     _pType);
}

void
CustomOpaqueData_Decode(
    handle_t _MidlEsHandle,
    CustomOpaqueData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[32],
                     _pType);
}

void
CustomOpaqueData_Free(
    handle_t _MidlEsHandle,
    CustomOpaqueData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[32],
                   _pType);
}

size_t
InstantiationInfoData_AlignSize(
    handle_t _MidlEsHandle,
    InstantiationInfoData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[82],
                        _pType);
}

void
InstantiationInfoData_Encode(
    handle_t _MidlEsHandle,
    InstantiationInfoData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[82],
                     _pType);
}

void
InstantiationInfoData_Decode(
    handle_t _MidlEsHandle,
    InstantiationInfoData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[82],
                     _pType);
}

void
InstantiationInfoData_Free(
    handle_t _MidlEsHandle,
    InstantiationInfoData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[82],
                   _pType);
}

size_t
LocationInfoData_AlignSize(
    handle_t _MidlEsHandle,
    LocationInfoData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[116],
                        _pType);
}

void
LocationInfoData_Encode(
    handle_t _MidlEsHandle,
    LocationInfoData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[116],
                     _pType);
}

void
LocationInfoData_Decode(
    handle_t _MidlEsHandle,
    LocationInfoData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[116],
                     _pType);
}

void
LocationInfoData_Free(
    handle_t _MidlEsHandle,
    LocationInfoData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[116],
                   _pType);
}

size_t
ActivationContextInfoData_AlignSize(
    handle_t _MidlEsHandle,
    ActivationContextInfoData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[158],
                        _pType);
}

void
ActivationContextInfoData_Encode(
    handle_t _MidlEsHandle,
    ActivationContextInfoData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[158],
                     _pType);
}

void
ActivationContextInfoData_Decode(
    handle_t _MidlEsHandle,
    ActivationContextInfoData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[158],
                     _pType);
}

void
ActivationContextInfoData_Free(
    handle_t _MidlEsHandle,
    ActivationContextInfoData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[158],
                   _pType);
}

size_t
CustomHeader_AlignSize(
    handle_t _MidlEsHandle,
    CustomHeader * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[254],
                        _pType);
}

void
CustomHeader_Encode(
    handle_t _MidlEsHandle,
    CustomHeader * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[254],
                     _pType);
}

void
CustomHeader_Decode(
    handle_t _MidlEsHandle,
    CustomHeader * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[254],
                     _pType);
}

void
CustomHeader_Free(
    handle_t _MidlEsHandle,
    CustomHeader * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[254],
                   _pType);
}

size_t
PropsOutInfo_AlignSize(
    handle_t _MidlEsHandle,
    PropsOutInfo * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[364],
                        _pType);
}

void
PropsOutInfo_Encode(
    handle_t _MidlEsHandle,
    PropsOutInfo * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[364],
                     _pType);
}

void
PropsOutInfo_Decode(
    handle_t _MidlEsHandle,
    PropsOutInfo * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[364],
                     _pType);
}

void
PropsOutInfo_Free(
    handle_t _MidlEsHandle,
    PropsOutInfo * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[364],
                   _pType);
}

size_t
SecurityInfoData_AlignSize(
    handle_t _MidlEsHandle,
    SecurityInfoData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[556],
                        _pType);
}

void
SecurityInfoData_Encode(
    handle_t _MidlEsHandle,
    SecurityInfoData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[556],
                     _pType);
}

void
SecurityInfoData_Decode(
    handle_t _MidlEsHandle,
    SecurityInfoData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[556],
                     _pType);
}

void
SecurityInfoData_Free(
    handle_t _MidlEsHandle,
    SecurityInfoData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[556],
                   _pType);
}

size_t
ScmRequestInfoData_AlignSize(
    handle_t _MidlEsHandle,
    ScmRequestInfoData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[668],
                        _pType);
}

void
ScmRequestInfoData_Encode(
    handle_t _MidlEsHandle,
    ScmRequestInfoData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[668],
                     _pType);
}

void
ScmRequestInfoData_Decode(
    handle_t _MidlEsHandle,
    ScmRequestInfoData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[668],
                     _pType);
}

void
ScmRequestInfoData_Free(
    handle_t _MidlEsHandle,
    ScmRequestInfoData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[668],
                   _pType);
}

size_t
ScmReplyInfoData_AlignSize(
    handle_t _MidlEsHandle,
    ScmReplyInfoData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[808],
                        _pType);
}

void
ScmReplyInfoData_Encode(
    handle_t _MidlEsHandle,
    ScmReplyInfoData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[808],
                     _pType);
}

void
ScmReplyInfoData_Decode(
    handle_t _MidlEsHandle,
    ScmReplyInfoData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[808],
                     _pType);
}

void
ScmReplyInfoData_Free(
    handle_t _MidlEsHandle,
    ScmReplyInfoData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[808],
                   _pType);
}

size_t
InstanceInfoData_AlignSize(
    handle_t _MidlEsHandle,
    InstanceInfoData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[838],
                        _pType);
}

void
InstanceInfoData_Encode(
    handle_t _MidlEsHandle,
    InstanceInfoData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[838],
                     _pType);
}

void
InstanceInfoData_Decode(
    handle_t _MidlEsHandle,
    InstanceInfoData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[838],
                     _pType);
}

void
InstanceInfoData_Free(
    handle_t _MidlEsHandle,
    InstanceInfoData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[838],
                   _pType);
}

size_t
MarshalledStgInfo_AlignSize(
    handle_t _MidlEsHandle,
    MarshalledStgInfo * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[898],
                        _pType);
}

void
MarshalledStgInfo_Encode(
    handle_t _MidlEsHandle,
    MarshalledStgInfo * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[898],
                     _pType);
}

void
MarshalledStgInfo_Decode(
    handle_t _MidlEsHandle,
    MarshalledStgInfo * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[898],
                     _pType);
}

void
MarshalledStgInfo_Free(
    handle_t _MidlEsHandle,
    MarshalledStgInfo * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[898],
                   _pType);
}

size_t
SpecialPropertiesData_AlignSize(
    handle_t _MidlEsHandle,
    SpecialPropertiesData * _pType)
{
    return NdrMesTypeAlignSize2(
                        _MidlEsHandle,
                        ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                        &IActivatorCustomMarshal_StubDesc,
                        ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[918],
                        _pType);
}

void
SpecialPropertiesData_Encode(
    handle_t _MidlEsHandle,
    SpecialPropertiesData * _pType)
{
    NdrMesTypeEncode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[918],
                     _pType);
}

void
SpecialPropertiesData_Decode(
    handle_t _MidlEsHandle,
    SpecialPropertiesData * _pType)
{
    NdrMesTypeDecode2(
                     _MidlEsHandle,
                     ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                     &IActivatorCustomMarshal_StubDesc,
                     ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[918],
                     _pType);
}

void
SpecialPropertiesData_Free(
    handle_t _MidlEsHandle,
    SpecialPropertiesData * _pType)
{
    NdrMesTypeFree2(
                   _MidlEsHandle,
                   ( PMIDL_TYPE_PICKLING_INFO  )&__MIDL_TypePicklingInfo,
                   &IActivatorCustomMarshal_StubDesc,
                   ( PFORMAT_STRING  )&__MIDL_TypeFormatString.Format[918],
                   _pType);
}

static const EXPR_EVAL ExprEvalRoutines[];

#if !defined(__RPC_WIN32__)
#error  Invalid build platform for this stub.
#endif

#if !(TARGET_IS_NT50_OR_LATER)
#error You need a Windows 2000 or later to run this stub because it uses these features:
#error   /robust command line switch, [encode] or [decode] with -Oicf.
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
/*  4 */	NdrFcShort( 0x8 ),	/* 8 */
/*  6 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/*  8 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 10 */	NdrFcShort( 0x10 ),	/* 16 */
/* 12 */	0x8,		/* FC_LONG */
			0x6,		/* FC_SHORT */
/* 14 */	0x6,		/* FC_SHORT */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 16 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffff1 ),	/* Offset= -15 (2) */
			0x5b,		/* FC_END */
/* 20 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 22 */	NdrFcShort( 0x1 ),	/* 1 */
/* 24 */	0x10,		/* Corr desc:  field pointer,  */
			0x59,		/* FC_CALLBACK */
/* 26 */	NdrFcShort( 0x0 ),	/* 0 */
/* 28 */	NdrFcShort( 0x0 ),	/* Corr flags:  */
/* 30 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 32 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 34 */	NdrFcShort( 0x20 ),	/* 32 */
/* 36 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 38 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 40 */	NdrFcShort( 0x1c ),	/* 28 */
/* 42 */	NdrFcShort( 0x1c ),	/* 28 */
/* 44 */	0x12, 0x0,	/* FC_UP */
/* 46 */	NdrFcShort( 0xffffffe6 ),	/* Offset= -26 (20) */
/* 48 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 50 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffd5 ),	/* Offset= -43 (8) */
			0x8,		/* FC_LONG */
/* 54 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 56 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 58 */	
			0x15,		/* FC_STRUCT */
			0x1,		/* 1 */
/* 60 */	NdrFcShort( 0x4 ),	/* 4 */
/* 62 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 64 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 66 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 68 */	NdrFcShort( 0x10 ),	/* 16 */
/* 70 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 72 */	NdrFcShort( 0x1c ),	/* 28 */
/* 74 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 76 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 78 */	NdrFcShort( 0xffffffba ),	/* Offset= -70 (8) */
/* 80 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 82 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 84 */	NdrFcShort( 0x30 ),	/* 48 */
/* 86 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 88 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 90 */	NdrFcShort( 0x24 ),	/* 36 */
/* 92 */	NdrFcShort( 0x24 ),	/* 36 */
/* 94 */	0x12, 0x0,	/* FC_UP */
/* 96 */	NdrFcShort( 0xffffffe2 ),	/* Offset= -30 (66) */
/* 98 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 100 */	0x0,		/* 0 */
			NdrFcShort( 0xffffffa3 ),	/* Offset= -93 (8) */
			0x8,		/* FC_LONG */
/* 104 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 106 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 108 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 110 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 112 */	NdrFcShort( 0xffffffca ),	/* Offset= -54 (58) */
/* 114 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 116 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 118 */	NdrFcShort( 0x10 ),	/* 16 */
/* 120 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 122 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 124 */	NdrFcShort( 0x0 ),	/* 0 */
/* 126 */	NdrFcShort( 0x0 ),	/* 0 */
/* 128 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 130 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 132 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 134 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 136 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 138 */	
			0x1b,		/* FC_CARRAY */
			0x0,		/* 0 */
/* 140 */	NdrFcShort( 0x1 ),	/* 1 */
/* 142 */	0x9,		/* Corr desc: FC_ULONG */
			0x0,		/*  */
/* 144 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 146 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 148 */	0x1,		/* FC_BYTE */
			0x5b,		/* FC_END */
/* 150 */	
			0x17,		/* FC_CSTRUCT */
			0x3,		/* 3 */
/* 152 */	NdrFcShort( 0x4 ),	/* 4 */
/* 154 */	NdrFcShort( 0xfffffff0 ),	/* Offset= -16 (138) */
/* 156 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 158 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 160 */	NdrFcShort( 0x18 ),	/* 24 */
/* 162 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 164 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 166 */	NdrFcShort( 0x10 ),	/* 16 */
/* 168 */	NdrFcShort( 0x10 ),	/* 16 */
/* 170 */	0x12, 0x0,	/* FC_UP */
/* 172 */	NdrFcShort( 0xffffffea ),	/* Offset= -22 (150) */
/* 174 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 176 */	NdrFcShort( 0x14 ),	/* 20 */
/* 178 */	NdrFcShort( 0x14 ),	/* 20 */
/* 180 */	0x12, 0x0,	/* FC_UP */
/* 182 */	NdrFcShort( 0xffffffe0 ),	/* Offset= -32 (150) */
/* 184 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 186 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 188 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 190 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 192 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 194 */	NdrFcShort( 0x10 ),	/* 16 */
/* 196 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 198 */	NdrFcShort( 0x10 ),	/* 16 */
/* 200 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 202 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 204 */	NdrFcShort( 0xffffff3c ),	/* Offset= -196 (8) */
/* 206 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 208 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 210 */	NdrFcShort( 0x4 ),	/* 4 */
/* 212 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 214 */	NdrFcShort( 0x10 ),	/* 16 */
/* 216 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 218 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 220 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 222 */	NdrFcShort( 0x20 ),	/* 32 */
/* 224 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 226 */	NdrFcShort( 0x8 ),	/* 8 */
/* 228 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 230 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 232 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 234 */	NdrFcShort( 0x20 ),	/* 32 */
/* 236 */	NdrFcShort( 0x0 ),	/* 0 */
/* 238 */	NdrFcShort( 0x1 ),	/* 1 */
/* 240 */	NdrFcShort( 0x1c ),	/* 28 */
/* 242 */	NdrFcShort( 0x1c ),	/* 28 */
/* 244 */	0x12, 0x0,	/* FC_UP */
/* 246 */	NdrFcShort( 0xffffff1e ),	/* Offset= -226 (20) */
/* 248 */	
			0x5b,		/* FC_END */

			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 250 */	0x0,		/* 0 */
			NdrFcShort( 0xffffff25 ),	/* Offset= -219 (32) */
			0x5b,		/* FC_END */
/* 254 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 256 */	NdrFcShort( 0x30 ),	/* 48 */
/* 258 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 260 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 262 */	NdrFcShort( 0x24 ),	/* 36 */
/* 264 */	NdrFcShort( 0x24 ),	/* 36 */
/* 266 */	0x12, 0x0,	/* FC_UP */
/* 268 */	NdrFcShort( 0xffffffb4 ),	/* Offset= -76 (192) */
/* 270 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 272 */	NdrFcShort( 0x28 ),	/* 40 */
/* 274 */	NdrFcShort( 0x28 ),	/* 40 */
/* 276 */	0x12, 0x0,	/* FC_UP */
/* 278 */	NdrFcShort( 0xffffffba ),	/* Offset= -70 (208) */
/* 280 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 282 */	NdrFcShort( 0x2c ),	/* 44 */
/* 284 */	NdrFcShort( 0x2c ),	/* 44 */
/* 286 */	0x12, 0x0,	/* FC_UP */
/* 288 */	NdrFcShort( 0xffffffbc ),	/* Offset= -68 (220) */
/* 290 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 292 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 294 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 296 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 298 */	NdrFcShort( 0xfffffede ),	/* Offset= -290 (8) */
/* 300 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 302 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 304 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 306 */	NdrFcShort( 0x10 ),	/* 16 */
/* 308 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 310 */	NdrFcShort( 0x0 ),	/* 0 */
/* 312 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 314 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 316 */	NdrFcShort( 0xfffffecc ),	/* Offset= -308 (8) */
/* 318 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 320 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 322 */	NdrFcShort( 0x4 ),	/* 4 */
/* 324 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 326 */	NdrFcShort( 0x0 ),	/* 0 */
/* 328 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 330 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 332 */	
			0x1b,		/* FC_CARRAY */
			0x3,		/* 3 */
/* 334 */	NdrFcShort( 0x4 ),	/* 4 */
/* 336 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 338 */	NdrFcShort( 0x0 ),	/* 0 */
/* 340 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 342 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 344 */	
			0x48,		/* FC_VARIABLE_REPEAT */
			0x49,		/* FC_FIXED_OFFSET */
/* 346 */	NdrFcShort( 0x4 ),	/* 4 */
/* 348 */	NdrFcShort( 0x0 ),	/* 0 */
/* 350 */	NdrFcShort( 0x1 ),	/* 1 */
/* 352 */	NdrFcShort( 0x0 ),	/* 0 */
/* 354 */	NdrFcShort( 0x0 ),	/* 0 */
/* 356 */	0x12, 0x0,	/* FC_UP */
/* 358 */	NdrFcShort( 0xffffff30 ),	/* Offset= -208 (150) */
/* 360 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 362 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 364 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 366 */	NdrFcShort( 0x10 ),	/* 16 */
/* 368 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 370 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 372 */	NdrFcShort( 0x4 ),	/* 4 */
/* 374 */	NdrFcShort( 0x4 ),	/* 4 */
/* 376 */	0x12, 0x0,	/* FC_UP */
/* 378 */	NdrFcShort( 0xffffffb6 ),	/* Offset= -74 (304) */
/* 380 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 382 */	NdrFcShort( 0x8 ),	/* 8 */
/* 384 */	NdrFcShort( 0x8 ),	/* 8 */
/* 386 */	0x12, 0x0,	/* FC_UP */
/* 388 */	NdrFcShort( 0xffffffbc ),	/* Offset= -68 (320) */
/* 390 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 392 */	NdrFcShort( 0xc ),	/* 12 */
/* 394 */	NdrFcShort( 0xc ),	/* 12 */
/* 396 */	0x12, 0x0,	/* FC_UP */
/* 398 */	NdrFcShort( 0xffffffbe ),	/* Offset= -66 (332) */
/* 400 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 402 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 404 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 406 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 408 */	NdrFcShort( 0x2 ),	/* 2 */
/* 410 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 412 */	NdrFcShort( 0x4 ),	/* 4 */
/* 414 */	NdrFcShort( 0x0 ),	/* Corr flags:  */
/* 416 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 418 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 420 */	NdrFcShort( 0x2 ),	/* 2 */
/* 422 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 424 */	NdrFcShort( 0xc ),	/* 12 */
/* 426 */	NdrFcShort( 0x0 ),	/* Corr flags:  */
/* 428 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 430 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 432 */	NdrFcShort( 0x2 ),	/* 2 */
/* 434 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x57,		/* FC_ADD_1 */
/* 436 */	NdrFcShort( 0x14 ),	/* 20 */
/* 438 */	NdrFcShort( 0x0 ),	/* Corr flags:  */
/* 440 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 442 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 444 */	NdrFcShort( 0x1c ),	/* 28 */
/* 446 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 448 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 450 */	NdrFcShort( 0x0 ),	/* 0 */
/* 452 */	NdrFcShort( 0x0 ),	/* 0 */
/* 454 */	0x12, 0x0,	/* FC_UP */
/* 456 */	NdrFcShort( 0xffffffce ),	/* Offset= -50 (406) */
/* 458 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 460 */	NdrFcShort( 0x8 ),	/* 8 */
/* 462 */	NdrFcShort( 0x8 ),	/* 8 */
/* 464 */	0x12, 0x0,	/* FC_UP */
/* 466 */	NdrFcShort( 0xffffffd0 ),	/* Offset= -48 (418) */
/* 468 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 470 */	NdrFcShort( 0x10 ),	/* 16 */
/* 472 */	NdrFcShort( 0x10 ),	/* 16 */
/* 474 */	0x12, 0x0,	/* FC_UP */
/* 476 */	NdrFcShort( 0xffffffd2 ),	/* Offset= -46 (430) */
/* 478 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 480 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 482 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 484 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 486 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 488 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 490 */	NdrFcShort( 0x1c ),	/* 28 */
/* 492 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 494 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 496 */	NdrFcShort( 0x8 ),	/* 8 */
/* 498 */	NdrFcShort( 0x8 ),	/* 8 */
/* 500 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 502 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 504 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 506 */	NdrFcShort( 0x14 ),	/* 20 */
/* 508 */	NdrFcShort( 0x14 ),	/* 20 */
/* 510 */	0x12, 0x0,	/* FC_UP */
/* 512 */	NdrFcShort( 0xffffffba ),	/* Offset= -70 (442) */
/* 514 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 516 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 518 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 520 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 522 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 524 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 526 */	NdrFcShort( 0x10 ),	/* 16 */
/* 528 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 530 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 532 */	NdrFcShort( 0x4 ),	/* 4 */
/* 534 */	NdrFcShort( 0x4 ),	/* 4 */
/* 536 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 538 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 540 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 542 */	NdrFcShort( 0x8 ),	/* 8 */
/* 544 */	NdrFcShort( 0x8 ),	/* 8 */
/* 546 */	0x12, 0x0,	/* FC_UP */
/* 548 */	NdrFcShort( 0xffffffc4 ),	/* Offset= -60 (488) */
/* 550 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 552 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 554 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 556 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 558 */	NdrFcShort( 0xc ),	/* 12 */
/* 560 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 562 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 564 */	NdrFcShort( 0x4 ),	/* 4 */
/* 566 */	NdrFcShort( 0x4 ),	/* 4 */
/* 568 */	0x12, 0x0,	/* FC_UP */
/* 570 */	NdrFcShort( 0xffffffd2 ),	/* Offset= -46 (524) */
/* 572 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 574 */	NdrFcShort( 0x8 ),	/* 8 */
/* 576 */	NdrFcShort( 0x8 ),	/* 8 */
/* 578 */	0x12, 0x0,	/* FC_UP */
/* 580 */	NdrFcShort( 0xffffff76 ),	/* Offset= -138 (442) */
/* 582 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 584 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 586 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 588 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 590 */	NdrFcShort( 0x2 ),	/* 2 */
/* 592 */	0x19,		/* Corr desc:  field pointer, FC_ULONG */
			0x0,		/*  */
/* 594 */	NdrFcShort( 0x14 ),	/* 20 */
/* 596 */	NdrFcShort( 0x0 ),	/* Corr flags:  */
/* 598 */	0x5,		/* FC_WCHAR */
			0x5b,		/* FC_END */
/* 600 */	
			0x16,		/* FC_PSTRUCT */
			0x7,		/* 7 */
/* 602 */	NdrFcShort( 0x18 ),	/* 24 */
/* 604 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 606 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 608 */	NdrFcShort( 0x4 ),	/* 4 */
/* 610 */	NdrFcShort( 0x4 ),	/* 4 */
/* 612 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 614 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 616 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 618 */	NdrFcShort( 0x10 ),	/* 16 */
/* 620 */	NdrFcShort( 0x10 ),	/* 16 */
/* 622 */	0x12, 0x0,	/* FC_UP */
/* 624 */	NdrFcShort( 0xffffffdc ),	/* Offset= -36 (588) */
/* 626 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 628 */	0x8,		/* FC_LONG */
			0xb,		/* FC_HYPER */
/* 630 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 632 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 634 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 636 */	NdrFcShort( 0x2 ),	/* 2 */
/* 638 */	0x17,		/* Corr desc:  field pointer, FC_USHORT */
			0x0,		/*  */
/* 640 */	NdrFcShort( 0x4 ),	/* 4 */
/* 642 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 644 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 646 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 648 */	NdrFcShort( 0xc ),	/* 12 */
/* 650 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 652 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 654 */	NdrFcShort( 0x8 ),	/* 8 */
/* 656 */	NdrFcShort( 0x8 ),	/* 8 */
/* 658 */	0x12, 0x0,	/* FC_UP */
/* 660 */	NdrFcShort( 0xffffffe6 ),	/* Offset= -26 (634) */
/* 662 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 664 */	0x6,		/* FC_SHORT */
			0x3e,		/* FC_STRUCTPAD2 */
/* 666 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 668 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 670 */	NdrFcShort( 0x8 ),	/* 8 */
/* 672 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 674 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 676 */	NdrFcShort( 0x0 ),	/* 0 */
/* 678 */	NdrFcShort( 0x0 ),	/* 0 */
/* 680 */	0x12, 0x0,	/* FC_UP */
/* 682 */	NdrFcShort( 0xffffffae ),	/* Offset= -82 (600) */
/* 684 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 686 */	NdrFcShort( 0x4 ),	/* 4 */
/* 688 */	NdrFcShort( 0x4 ),	/* 4 */
/* 690 */	0x12, 0x0,	/* FC_UP */
/* 692 */	NdrFcShort( 0xffffffd2 ),	/* Offset= -46 (646) */
/* 694 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 696 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 698 */	
			0x1b,		/* FC_CARRAY */
			0x1,		/* 1 */
/* 700 */	NdrFcShort( 0x2 ),	/* 2 */
/* 702 */	0x7,		/* Corr desc: FC_USHORT */
			0x0,		/*  */
/* 704 */	NdrFcShort( 0xfffc ),	/* -4 */
/* 706 */	NdrFcShort( 0x1 ),	/* Corr flags:  early, */
/* 708 */	0x6,		/* FC_SHORT */
			0x5b,		/* FC_END */
/* 710 */	
			0x17,		/* FC_CSTRUCT */
			0x1,		/* 1 */
/* 712 */	NdrFcShort( 0x4 ),	/* 4 */
/* 714 */	NdrFcShort( 0xfffffff0 ),	/* Offset= -16 (698) */
/* 716 */	0x6,		/* FC_SHORT */
			0x6,		/* FC_SHORT */
/* 718 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 720 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 722 */	NdrFcShort( 0x28 ),	/* 40 */
/* 724 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 726 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 728 */	NdrFcShort( 0x24 ),	/* 36 */
/* 730 */	NdrFcShort( 0x24 ),	/* 36 */
/* 732 */	0x12, 0x0,	/* FC_UP */
/* 734 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (710) */
/* 736 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 738 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 740 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 742 */	NdrFcShort( 0xfffffd54 ),	/* Offset= -684 (58) */
/* 744 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 746 */	NdrFcShort( 0xfffffd1e ),	/* Offset= -738 (8) */
/* 748 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 750 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 752 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 754 */	NdrFcShort( 0x50 ),	/* 80 */
/* 756 */	NdrFcShort( 0x0 ),	/* 0 */
/* 758 */	NdrFcShort( 0x10 ),	/* Offset= 16 (774) */
/* 760 */	0xb,		/* FC_HYPER */
			0x36,		/* FC_POINTER */
/* 762 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 764 */	NdrFcShort( 0xffffffd4 ),	/* Offset= -44 (720) */
/* 766 */	0x40,		/* FC_STRUCTPAD4 */
			0xb,		/* FC_HYPER */
/* 768 */	0x8,		/* FC_LONG */
			0x36,		/* FC_POINTER */
/* 770 */	0x8,		/* FC_LONG */
			0x40,		/* FC_STRUCTPAD4 */
/* 772 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 774 */	
			0x12, 0x0,	/* FC_UP */
/* 776 */	NdrFcShort( 0xffffffbe ),	/* Offset= -66 (710) */
/* 778 */	
			0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 780 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 782 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x7,		/* 7 */
/* 784 */	NdrFcShort( 0x28 ),	/* 40 */
/* 786 */	NdrFcShort( 0x0 ),	/* 0 */
/* 788 */	NdrFcShort( 0x10 ),	/* Offset= 16 (804) */
/* 790 */	0xb,		/* FC_HYPER */
			0x36,		/* FC_POINTER */
/* 792 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 794 */	NdrFcShort( 0xfffffcee ),	/* Offset= -786 (8) */
/* 796 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 798 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffd1b ),	/* Offset= -741 (58) */
			0x40,		/* FC_STRUCTPAD4 */
/* 802 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 804 */	
			0x12, 0x0,	/* FC_UP */
/* 806 */	NdrFcShort( 0xffffffa0 ),	/* Offset= -96 (710) */
/* 808 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 810 */	NdrFcShort( 0x8 ),	/* 8 */
/* 812 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 814 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 816 */	NdrFcShort( 0x0 ),	/* 0 */
/* 818 */	NdrFcShort( 0x0 ),	/* 0 */
/* 820 */	0x12, 0x0,	/* FC_UP */
/* 822 */	NdrFcShort( 0xffffffba ),	/* Offset= -70 (752) */
/* 824 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 826 */	NdrFcShort( 0x4 ),	/* 4 */
/* 828 */	NdrFcShort( 0x4 ),	/* 4 */
/* 830 */	0x12, 0x0,	/* FC_UP */
/* 832 */	NdrFcShort( 0xffffffce ),	/* Offset= -50 (782) */
/* 834 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 836 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 838 */	
			0x16,		/* FC_PSTRUCT */
			0x3,		/* 3 */
/* 840 */	NdrFcShort( 0x10 ),	/* 16 */
/* 842 */	
			0x4b,		/* FC_PP */
			0x5c,		/* FC_PAD */
/* 844 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 846 */	NdrFcShort( 0x0 ),	/* 0 */
/* 848 */	NdrFcShort( 0x0 ),	/* 0 */
/* 850 */	0x12, 0x8,	/* FC_UP [simple_pointer] */
/* 852 */	
			0x25,		/* FC_C_WSTRING */
			0x5c,		/* FC_PAD */
/* 854 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 856 */	NdrFcShort( 0x8 ),	/* 8 */
/* 858 */	NdrFcShort( 0x8 ),	/* 8 */
/* 860 */	0x12, 0x0,	/* FC_UP */
/* 862 */	NdrFcShort( 0xfffffd38 ),	/* Offset= -712 (150) */
/* 864 */	
			0x46,		/* FC_NO_REPEAT */
			0x5c,		/* FC_PAD */
/* 866 */	NdrFcShort( 0xc ),	/* 12 */
/* 868 */	NdrFcShort( 0xc ),	/* 12 */
/* 870 */	0x12, 0x0,	/* FC_UP */
/* 872 */	NdrFcShort( 0xfffffd2e ),	/* Offset= -722 (150) */
/* 874 */	
			0x5b,		/* FC_END */

			0x8,		/* FC_LONG */
/* 876 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 878 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 880 */	
			0x2f,		/* FC_IP */
			0x5a,		/* FC_CONSTANT_IID */
/* 882 */	NdrFcLong( 0xb ),	/* 11 */
/* 886 */	NdrFcShort( 0x0 ),	/* 0 */
/* 888 */	NdrFcShort( 0x0 ),	/* 0 */
/* 890 */	0xc0,		/* 192 */
			0x0,		/* 0 */
/* 892 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 894 */	0x0,		/* 0 */
			0x0,		/* 0 */
/* 896 */	0x0,		/* 0 */
			0x46,		/* 70 */
/* 898 */	
			0x1a,		/* FC_BOGUS_STRUCT */
			0x3,		/* 3 */
/* 900 */	NdrFcShort( 0x4 ),	/* 4 */
/* 902 */	NdrFcShort( 0x0 ),	/* 0 */
/* 904 */	NdrFcShort( 0x8 ),	/* Offset= 8 (912) */
/* 906 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 908 */	NdrFcShort( 0xffffffe4 ),	/* Offset= -28 (880) */
/* 910 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */
/* 912 */	
			0x1d,		/* FC_SMFARRAY */
			0x3,		/* 3 */
/* 914 */	NdrFcShort( 0x20 ),	/* 32 */
/* 916 */	0x8,		/* FC_LONG */
			0x5b,		/* FC_END */
/* 918 */	
			0x15,		/* FC_STRUCT */
			0x3,		/* 3 */
/* 920 */	NdrFcShort( 0x50 ),	/* 80 */
/* 922 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 924 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 926 */	0x8,		/* FC_LONG */
			0x4c,		/* FC_EMBEDDED_COMPLEX */
/* 928 */	0x0,		/* 0 */
			NdrFcShort( 0xfffffc67 ),	/* Offset= -921 (8) */
			0x8,		/* FC_LONG */
/* 932 */	0x8,		/* FC_LONG */
			0x8,		/* FC_LONG */
/* 934 */	0x4c,		/* FC_EMBEDDED_COMPLEX */
			0x0,		/* 0 */
/* 936 */	NdrFcShort( 0xffffffe8 ),	/* Offset= -24 (912) */
/* 938 */	0x5c,		/* FC_PAD */
			0x5b,		/* FC_END */

			0x0
        }
    };

static void __RPC_USER IActivatorCustomMarshal_CustomOpaqueDataExprEval_0000( PMIDL_STUB_MESSAGE pStubMsg )
{
    CustomOpaqueData *pS	=	( CustomOpaqueData * )pStubMsg->StackTop;
    
    pStubMsg->Offset = 0;
    pStubMsg->MaxCount = ( unsigned long ) ( pS->dataLength + 7 & ~7 );
}

static const EXPR_EVAL ExprEvalRoutines[] = 
    {
    IActivatorCustomMarshal_CustomOpaqueDataExprEval_0000
    };


static const unsigned short IActivatorCustomMarshal_FormatStringOffsetTable[] =
    {
    0
    };


static const MIDL_STUB_DESC IActivatorCustomMarshal_StubDesc = 
    {
    (void *)& IActivatorCustomMarshal___RpcClientInterface,
    MIDL_user_allocate,
    MIDL_user_free,
    &IActivatorCustomMarshal__MIDL_AutoBindHandle,
    0,
    0,
    ExprEvalRoutines,
    0,
    __MIDL_TypeFormatString.Format,
    1, /* -error bounds_check flag */
    0x50004, /* Ndr library version */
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

