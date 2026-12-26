/*
 * Minimal stubs for Error Reporting config (pfrcfg.lib) and WMI GUIDs used by sysdm.cpl.
 */

#include <windows.h>
#include <initguid.h>
#include <pfrcfg.h>

DEFINE_GUID(CLSID_WbemLocator,        0x4590f811, 0x1d3a, 0x11d0, 0x89, 0x1f, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24);
DEFINE_GUID(IID_IWbemLocator,         0xdc12a687, 0x737f, 0x11cf, 0x88, 0x4d, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24);
DEFINE_GUID(IID_IEnumWbemClassObject, 0x027947e1, 0xd731, 0x11ce, 0xa3, 0x57, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01);

CPFFaultClientCfg::CPFFaultClientCfg(void)
{
	ZeroMemory(this, sizeof(*this));
}

CPFFaultClientCfg::~CPFFaultClientCfg(void) {}
HRESULT CPFFaultClientCfg::Read(EReadOptions ero) { (void)ero; return E_FAIL; }
BOOL CPFFaultClientCfg::HasWriteAccess(void) { return FALSE; }
BOOL CPFFaultClientCfg::set_ShowUI(EEnDis ees) { m_eedUI = ees; return FALSE; }
BOOL CPFFaultClientCfg::set_DoReport(EEnDis ees) { m_eedReport = ees; return FALSE; }
BOOL CPFFaultClientCfg::set_AllOrNone(EIncEx eie) { m_eieApps = eie; return FALSE; }
BOOL CPFFaultClientCfg::set_IncMSApps(EIncEx eie) { m_eieMS = eie; return FALSE; }
BOOL CPFFaultClientCfg::set_IncWinComp(EIncEx eie) { m_eieWin = eie; return FALSE; }
BOOL CPFFaultClientCfg::set_IncKernel(EIncEx eie) { m_eieKernel = eie; return FALSE; }
BOOL CPFFaultClientCfg::set_IncShutdown(EIncEx eie) { m_eieShutdown = eie; return FALSE; }
BOOL CPFFaultClientCfg::set_ForceQueueMode(BOOL f) { m_fForceQueue = f; return FALSE; }
HRESULT CPFFaultClientCfg::Write(void) { return E_FAIL; }
HRESULT CPFFaultClientCfg::InitList(EPFListType t) { (void)t; return E_FAIL; }
HRESULT CPFFaultClientCfg::get_ListRegInfo(EPFListType t, DWORD *pcch, DWORD *pc)
{
	(void)t;
	if (pcch) *pcch = 0;
	if (pc) *pc = 0;
	return E_FAIL;
}
HRESULT CPFFaultClientCfg::get_ListRegApp(EPFListType t, DWORD i, LPWSTR s, DWORD cch, DWORD *p)
{
	(void)t; (void)i; (void)cch;
	if (s && cch) *s = 0;
	if (p) *p = 0;
	return E_FAIL;
}
HRESULT CPFFaultClientCfg::add_ListApp(EPFListType t, LPCWSTR s) { (void)t; (void)s; return E_FAIL; }
HRESULT CPFFaultClientCfg::del_ListApp(EPFListType t, LPWSTR s) { (void)t; (void)s; return E_FAIL; }
HRESULT CPFFaultClientCfg::mod_ListApp(EPFListType t, LPWSTR s, DWORD c) { (void)t; (void)s; (void)c; return E_FAIL; }
HRESULT CPFFaultClientCfg::ClearChanges(EPFListType t) { (void)t; return S_OK; }
HRESULT CPFFaultClientCfg::CommitChanges(EPFListType t) { (void)t; return E_FAIL; }
BOOL CPFFaultClientCfg::IsOnList(EPFListType t, LPCWSTR s) { (void)t; (void)s; return FALSE; }
