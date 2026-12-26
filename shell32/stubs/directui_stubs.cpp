#include "shellprv.h"
#include "duiview.h"

// Clean DirectUI stubs: InitProcess returns E_FAIL so shell32 cleanly falls back
// to classic Win32 folder views without needing duser.dll.

namespace DirectUI
{

HANDLE g_hHeap = NULL;
DWORD g_dwElSlot = TLS_OUT_OF_INDEXES;
UINT g_iGlobalCI = 0;
UINT g_iGlobalPI = 0;

HRESULT InitProcess() { return E_FAIL; }
HRESULT UnInitProcess() { return S_OK; }
HRESULT InitThread() { return E_FAIL; }
HRESULT UnInitThread() { return S_OK; }
ATOM StrToID(LPCWSTR psz) { (void)psz; return 0; }

// Value
void Value::_ZeroRelease() {}
Value* Value::CreateInt(int dValue) { (void)dValue; return NULL; }
Value* Value::CreateBool(bool bValue) { (void)bValue; return NULL; }
Value* Value::CreateString(LPCWSTR pszValue, HINSTANCE hResLoad) { (void)pszValue; (void)hResLoad; return NULL; }
Value* Value::CreateRect(int left, int top, int right, int bottom) { (void)left; (void)top; (void)right; (void)bottom; return NULL; }
Value* Value::CreateColor(COLORREF cr) { (void)cr; return NULL; }
Value* Value::CreateGraphic(HBITMAP hBitmap, BYTE dBlendMode, UINT dBlendValue, bool bFlip, bool bRTL)
{
	(void)hBitmap; (void)dBlendMode; (void)dBlendValue; (void)bFlip; (void)bRTL;
	return NULL;
}
Value* Value::CreateGraphic(HICON hIcon, bool bFlip, bool bRTL)
{
	(void)hIcon; (void)bFlip; (void)bRTL;
	return NULL;
}
Value* Value::CreateAtom(LPCWSTR pszValue) { (void)pszValue; return NULL; }

// Layouts
HRESULT BorderLayout::Create(int dNumParams, int* pParams, Value** ppValue)
{
	(void)dNumParams; (void)pParams;
	if (ppValue) *ppValue = NULL;
	return E_FAIL;
}
HRESULT FillLayout::Create(int dNumParams, int* pParams, Value** ppValue)
{
	(void)dNumParams; (void)pParams;
	if (ppValue) *ppValue = NULL;
	return E_FAIL;
}
HRESULT VerticalFlowLayout::Create(int dNumParams, int* pParams, Value** ppValue)
{
	(void)dNumParams; (void)pParams;
	if (ppValue) *ppValue = NULL;
	return E_FAIL;
}

// Parser
HRESULT Parser::Create(const CHAR* pBuffer, int cCharCount, HANDLE* pHList, PPARSEERRORCB pfnErrorCB, Parser** ppParser)
{
	(void)pBuffer; (void)cCharCount; (void)pHList; (void)pfnErrorCB;
	if (ppParser) *ppParser = NULL;
	return E_FAIL;
}
HRESULT Parser::CreateElement(LPCWSTR pszResID, Element* peSubstitute, Element** ppElement)
{
	(void)pszResID; (void)peSubstitute;
	if (ppElement) *ppElement = NULL;
	return E_FAIL;
}

// Element static members
BTreeLookup<IClassInfo*>* Element::pciMap = NULL;
IClassInfo* Element::Class = NULL;
UID Element::KeyboardNavigate = NULL;
PropertyInfo* Element::ChildrenProp = NULL;
PropertyInfo* Element::VisibleProp = NULL;
PropertyInfo* Element::WidthProp = NULL;
PropertyInfo* Element::HeightProp = NULL;
PropertyInfo* Element::ExtentProp = NULL;
PropertyInfo* Element::LayoutProp = NULL;
PropertyInfo* Element::LayoutPosProp = NULL;
PropertyInfo* Element::PaddingProp = NULL;
PropertyInfo* Element::MarginProp = NULL;
PropertyInfo* Element::BackgroundProp = NULL;
PropertyInfo* Element::ContentProp = NULL;
PropertyInfo* Element::ContentAlignProp = NULL;
PropertyInfo* Element::MouseWithinProp = NULL;
PropertyInfo* Element::IDProp = NULL;
PropertyInfo* Element::SheetProp = NULL;
PropertyInfo* Element::SelectedProp = NULL;
PropertyInfo* Element::AccessibleProp = NULL;
PropertyInfo* Element::AccRoleProp = NULL;
PropertyInfo* Element::AccStateProp = NULL;
PropertyInfo* Element::AccNameProp = NULL;
PropertyInfo* Element::AccDescProp = NULL;
PropertyInfo* Element::AccDefActionProp = NULL;

// Element methods
Element::~Element() {}
HRESULT Element::Create(UINT nCreate, Element** ppe) { (void)nCreate; if (ppe) *ppe = NULL; return E_FAIL; }
HRESULT Element::Initialize(UINT nCreate) { (void)nCreate; return E_FAIL; }
HRESULT Element::Destroy(bool fDelayed) { (void)fDelayed; return S_OK; }
HRESULT Element::DestroyAll() { return S_OK; }
void Element::StartDefer() {}
void Element::EndDefer() {}
Value* Element::GetValue(PropertyInfo* ppi, int iIndex, UpdateCache* puc) { (void)ppi; (void)iIndex; (void)puc; return NULL; }
HRESULT Element::SetValue(PropertyInfo* ppi, int iIndex, Value* pv) { (void)ppi; (void)iIndex; (void)pv; return E_FAIL; }
HRESULT Element::RemoveLocalValue(PropertyInfo* ppi) { (void)ppi; return S_OK; }
bool Element::OnPropertyChanging(PropertyInfo* ppi, int iIndex, Value* pvOld, Value* pvNew) { (void)ppi; (void)iIndex; (void)pvOld; (void)pvNew; return true; }
void Element::OnPropertyChanged(PropertyInfo* ppi, int iIndex, Value* pvOld, Value* pvNew) { (void)ppi; (void)iIndex; (void)pvOld; (void)pvNew; }
void Element::OnGroupChanged(int fGroups, bool bLowPri) { (void)fGroups; (void)bLowPri; }
void Element::OnInput(InputEvent* pInput) { (void)pInput; }
void Element::OnKeyFocusMoved(Element* peFrom, Element* peTo) { (void)peFrom; (void)peTo; }
void Element::OnMouseFocusMoved(Element* peFrom, Element* peTo) { (void)peFrom; (void)peTo; }
void Element::OnDestroy() {}
void Element::FireEvent(Event* pEvent, bool fFull) { (void)pEvent; (void)fFull; }
void Element::OnEvent(Event* pEvent) { (void)pEvent; }
void Element::Paint(HDC hDC, const RECT* prcBounds, const RECT* prcInvalid, RECT* prcSkipBorder, RECT* prcSkipContent)
{
	(void)hDC; (void)prcBounds; (void)prcInvalid; (void)prcSkipBorder; (void)prcSkipContent;
}
SIZE Element::GetContentSize(int dConstW, int dConstH, Surface* psrf)
{
	(void)dConstW; (void)dConstH; (void)psrf;
	SIZE sz = { 0, 0 };
	return sz;
}
HRESULT Element::Add(Element* pe) { (void)pe; return E_FAIL; }
HRESULT Element::Add(Element** ppe, UINT cCount) { (void)ppe; (void)cCount; return E_FAIL; }
HRESULT Element::Insert(Element** ppe, UINT cCount, UINT iInsertIdx) { (void)ppe; (void)cCount; (void)iInsertIdx; return E_FAIL; }
HRESULT Element::Remove(Element** ppe, UINT cCount) { (void)ppe; (void)cCount; return E_FAIL; }
Element* Element::FindDescendent(ATOM atomID) { (void)atomID; return NULL; }
void Element::MapElementPoint(Element* peFrom, const POINT* pptFrom, POINT* pptTo)
{
	(void)peFrom;
	if (pptTo) {
		if (pptFrom) *pptTo = *pptFrom;
		else { pptTo->x = 0; pptTo->y = 0; }
	}
}
Element* Element::GetImmediateChild(Element* peFrom) { (void)peFrom; return NULL; }
Element* Element::GetAdjacent(Element* peFrom, int iNavDir, NavReference const* pnr, bool bKeyable)
{
	(void)peFrom; (void)iNavDir; (void)pnr; (void)bKeyable;
	return NULL;
}
bool Element::EnsureVisible(int x, int y, int cx, int cy) { (void)x; (void)y; (void)cx; (void)cy; return false; }
void Element::SetKeyFocus() {}
UINT Element::MessageCallback(GMSG* pGMsg) { (void)pGMsg; return 0; }
SIZE Element::_UpdateDesiredSize(int dConstW, int dConstH, Surface* psrf)
{
	(void)dConstW; (void)dConstH; (void)psrf;
	SIZE sz = { 0, 0 };
	return sz;
}
void Element::_UpdateLayoutPosition(int dX, int dY) { (void)dX; (void)dY; }
void Element::_UpdateLayoutSize(int dWidth, int dHeight) { (void)dWidth; (void)dHeight; }
void Element::_SelfLayoutDoLayout(int dWidth, int dHeight) { (void)dWidth; (void)dHeight; }
SIZE Element::_SelfLayoutUpdateDesiredSize(int dConstW, int dConstH, Surface* psrf)
{
	(void)dConstW; (void)dConstH; (void)psrf;
	SIZE sz = { 0, 0 };
	return sz;
}
void Element::OnHosted(Element* peNewHost) { (void)peNewHost; }
void Element::OnUnHosted(Element* peOldHost) { (void)peOldHost; }
HRESULT Element::GetAccessibleImpl(IAccessible** ppAccessible) { if (ppAccessible) *ppAccessible = NULL; return E_NOTIMPL; }
HRESULT Element::DefaultAction() { return S_OK; }

// Button
IClassInfo* Button::Class = NULL;
UID Button::Click = NULL;
UID Button::Context = NULL;
HRESULT Button::Create(UINT nActive, Element** ppElement) { (void)nActive; if (ppElement) *ppElement = NULL; return E_FAIL; }
HRESULT Button::Initialize(UINT nActive) { (void)nActive; return E_FAIL; }
void Button::OnInput(InputEvent* pInput) { (void)pInput; }
void Button::OnPropertyChanged(PropertyInfo* ppi, int iIndex, Value* pvOld, Value* pvNew) { (void)ppi; (void)iIndex; (void)pvOld; (void)pvNew; }
HRESULT Button::DefaultAction() { return S_OK; }

// HWNDElement
IClassInfo* HWNDElement::Class = NULL;
PropertyInfo* HWNDElement::WrapKeyboardNavigateProp = NULL;
HRESULT HWNDElement::Initialize(HWND hParent, bool fDblBuffer, UINT nCreate) { (void)hParent; (void)fDblBuffer; (void)nCreate; return E_FAIL; }
void HWNDElement::OnPropertyChanged(PropertyInfo* ppi, int iIndex, Value* pvOld, Value* pvNew) { (void)ppi; (void)iIndex; (void)pvOld; (void)pvNew; }
void HWNDElement::OnGroupChanged(int fGroups, bool bLowPri) { (void)fGroups; (void)bLowPri; }
void HWNDElement::OnDestroy() {}
void HWNDElement::OnEvent(Event* pEvent) { (void)pEvent; }
void HWNDElement::OnInput(InputEvent* pInput) { (void)pInput; }
LRESULT HWNDElement::WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) { (void)hWnd; (void)uMsg; (void)wParam; (void)lParam; return 0; }
Element* HWNDElement::GetKeyFocusedElement() { return NULL; }
HRESULT HWNDElement::GetAccessibleImpl(IAccessible** ppAccessible) { if (ppAccessible) *ppAccessible = NULL; return E_NOTIMPL; }

// HWNDHost
IClassInfo* HWNDHost::Class = NULL;
HRESULT HWNDHost::Initialize(UINT nCreate, UINT nActive) { (void)nCreate; (void)nActive; return E_FAIL; }
void HWNDHost::OnPropertyChanged(PropertyInfo* ppi, int iIndex, Value* pvOld, Value* pvNew) { (void)ppi; (void)iIndex; (void)pvOld; (void)pvNew; }
void HWNDHost::OnInput(InputEvent* pInput) { (void)pInput; }
void HWNDHost::OnDestroy() {}
bool HWNDHost::OnNotify(UINT nMsg, WPARAM wParam, LPARAM lParam, LRESULT* plRet) { (void)nMsg; (void)wParam; (void)lParam; (void)plRet; return false; }
BOOL HWNDHost::OnAdjustWindowSize(int x, int y, UINT uFlags) { (void)x; (void)y; (void)uFlags; return FALSE; }
UINT HWNDHost::MessageCallback(GMSG* pGMsg) { (void)pGMsg; return 0; }
void HWNDHost::Paint(HDC hDC, const RECT* prcBounds, const RECT* prcInvalid, RECT* prcSkipBorder, RECT* prcSkipContent)
{
	(void)hDC; (void)prcBounds; (void)prcInvalid; (void)prcSkipBorder; (void)prcSkipContent;
}
void HWNDHost::Detach() {}
HRESULT HWNDHost::GetAccessibleImpl(IAccessible** ppAccessible) { if (ppAccessible) *ppAccessible = NULL; return E_NOTIMPL; }
void HWNDHost::OnHosted(Element* peNewHost) { (void)peNewHost; }
void HWNDHost::OnUnHosted(Element* peOldHost) { (void)peOldHost; }

} // namespace DirectUI

HRESULT GetTemplateInfoFromHandle(HANDLE h, UCHAR* pKey, DWORD* pdwSize)
{
	(void)h; (void)pKey;
	if (pdwSize) *pdwSize = 0;
	return E_NOTIMPL;
}
