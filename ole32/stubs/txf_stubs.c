/* Clean-room CallFrame / ComPs forwards & stubs for XP SP1 PowerPC ole32.dll. */
#include <windows.h>
#include <objbase.h>
#include <rpcproxy.h>

HRESULT WINAPI CoGetInterceptor(
	REFIID iidIntercepted,
	IUnknown *punkOuter,
	REFIID iid,
	void **ppv)
{
	(void)iidIntercepted;
	(void)punkOuter;
	(void)iid;
	if (ppv)
		*ppv = NULL;
	return E_NOINTERFACE;
}

HRESULT WINAPI CoGetInterceptorFromTypeInfo(
	REFIID iidIntercepted,
	IUnknown *punkOuter,
	ITypeInfo *typeInfo,
	REFIID iid,
	void **ppv)
{
	(void)iidIntercepted;
	(void)punkOuter;
	(void)typeInfo;
	(void)iid;
	if (ppv)
		*ppv = NULL;
	return E_NOINTERFACE;
}

HRESULT WINAPI CoGetInterceptorForOle32(
	REFIID iidIntercepted,
	IUnknown *punkOuter,
	REFIID iid,
	void **ppv)
{
	return CoGetInterceptor(iidIntercepted, punkOuter, iid, ppv);
}

HRESULT WINAPI ComPs_NdrDllRegisterProxy(
	HMODULE hDll,
	const ProxyFileInfo **pProxyFileList,
	const CLSID *pclsid)
{
	return NdrDllRegisterProxy(hDll, pProxyFileList, pclsid);
}

HRESULT WINAPI ComPs_NdrDllUnregisterProxy(
	HMODULE hDll,
	const ProxyFileInfo **pProxyFileList,
	const CLSID *pclsid)
{
	return NdrDllUnregisterProxy(hDll, pProxyFileList, pclsid);
}

HRESULT WINAPI ComPs_NdrDllGetClassObject(
	REFCLSID rclsid,
	REFIID riid,
	void **ppv,
	const ProxyFileInfo **pProxyFileList,
	const CLSID *pclsid,
	CStdPSFactoryBuffer *pPSFactoryBuffer)
{
	return NdrDllGetClassObject(rclsid, riid, ppv, pProxyFileList, pclsid, pPSFactoryBuffer);
}

HRESULT WINAPI ComPs_NdrDllCanUnloadNow(CStdPSFactoryBuffer *pPSFactoryBuffer)
{
	return NdrDllCanUnloadNow(pPSFactoryBuffer);
}

HRESULT STDMETHODCALLTYPE ComPs_CStdStubBuffer_QueryInterface(
	IRpcStubBuffer *This,
	REFIID riid,
	void **ppvObject)
{
	return CStdStubBuffer_QueryInterface(This, riid, ppvObject);
}

ULONG STDMETHODCALLTYPE ComPs_CStdStubBuffer_AddRef(IRpcStubBuffer *This)
{
	return CStdStubBuffer_AddRef(This);
}

ULONG STDMETHODCALLTYPE ComPs_NdrCStdStubBuffer_Release(
	IRpcStubBuffer *This,
	IPSFactoryBuffer *pPSF)
{
	return NdrCStdStubBuffer_Release(This, pPSF);
}

ULONG STDMETHODCALLTYPE ComPs_NdrCStdStubBuffer2_Release(
	IRpcStubBuffer *This,
	IPSFactoryBuffer *pPSF)
{
	return NdrCStdStubBuffer2_Release(This, pPSF);
}

HRESULT STDMETHODCALLTYPE ComPs_CStdStubBuffer_Connect(
	IRpcStubBuffer *This,
	IUnknown *pUnkServer)
{
	return CStdStubBuffer_Connect(This, pUnkServer);
}

void STDMETHODCALLTYPE ComPs_CStdStubBuffer_Disconnect(IRpcStubBuffer *This)
{
	CStdStubBuffer_Disconnect(This);
}

HRESULT STDMETHODCALLTYPE ComPs_CStdStubBuffer_Invoke(
	IRpcStubBuffer *This,
	RPCOLEMESSAGE *pRpcMsg,
	IRpcChannelBuffer *pRpcChannelBuffer)
{
	return CStdStubBuffer_Invoke(This, pRpcMsg, pRpcChannelBuffer);
}

IRpcStubBuffer *STDMETHODCALLTYPE ComPs_CStdStubBuffer_IsIIDSupported(
	IRpcStubBuffer *This,
	REFIID riid)
{
	return CStdStubBuffer_IsIIDSupported(This, riid);
}

ULONG STDMETHODCALLTYPE ComPs_CStdStubBuffer_CountRefs(IRpcStubBuffer *This)
{
	return CStdStubBuffer_CountRefs(This);
}

HRESULT STDMETHODCALLTYPE ComPs_CStdStubBuffer_DebugServerQueryInterface(
	IRpcStubBuffer *This,
	void **ppv)
{
	return CStdStubBuffer_DebugServerQueryInterface(This, ppv);
}

void STDMETHODCALLTYPE ComPs_CStdStubBuffer_DebugServerRelease(
	IRpcStubBuffer *This,
	void *pv)
{
	CStdStubBuffer_DebugServerRelease(This, pv);
}

HRESULT STDMETHODCALLTYPE ComPs_IUnknown_QueryInterface_Proxy(
	IUnknown *This,
	REFIID riid,
	void **ppvObject)
{
	return IUnknown_QueryInterface_Proxy(This, riid, ppvObject);
}

ULONG STDMETHODCALLTYPE ComPs_IUnknown_AddRef_Proxy(IUnknown *This)
{
	return IUnknown_AddRef_Proxy(This);
}

ULONG STDMETHODCALLTYPE ComPs_IUnknown_Release_Proxy(IUnknown *This)
{
	return IUnknown_Release_Proxy(This);
}

CLIENT_CALL_RETURN __cdecl ComPs_NdrClientCall2(
	PMIDL_STUB_DESC pStubDescriptor,
	PFORMAT_STRING pFormat,
	...)
{
	va_list ap;
	void *first;
	va_start(ap, pFormat);
	first = va_arg(ap, void *);
	va_end(ap);
	return NdrClientCall2(pStubDescriptor, pFormat, first);
}

CLIENT_CALL_RETURN WINAPI ComPs_NdrClientCall2_va(
	PMIDL_STUB_DESC pStubDescriptor,
	PFORMAT_STRING pFormat,
	va_list args)
{
	return NdrClientCall2(pStubDescriptor, pFormat, *(void **)args);
}

LONG_PTR WINAPI ComPs_NdrStubCall2(
	struct IRpcStubBuffer *pThis,
	struct IRpcChannelBuffer *pChannel,
	PRPC_MESSAGE pRpcMsg,
	unsigned long *pdwStubPhase)
{
	return NdrStubCall2(pThis, pChannel, pRpcMsg, pdwStubPhase);
}

void WINAPI ComPs_NdrStubForwardingFunction(
	struct IRpcStubBuffer *This,
	struct IRpcChannelBuffer *pChannel,
	PRPC_MESSAGE pmsg,
	DWORD *pdwStubPhase)
{
	NdrStubForwardingFunction(This, pChannel, pmsg, pdwStubPhase);
}

BOOL WINAPI TxfDllMain(HINSTANCE hInst, DWORD dwReason, LPVOID lpReserved)
{
	(void)hInst;
	(void)dwReason;
	(void)lpReserved;
	return TRUE;
}

HRESULT WINAPI TxfDllRegisterServer(void)
{
	return S_OK;
}

PSID psidMySid = NULL;

void CallOutputFunctions(const char *buffer)
{
	(void)buffer;
}
