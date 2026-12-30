/* COM identities normally provided by uuid.lib. */
#include <windows.h>
#include <initguid.h>
#include <shlguid.h>
#include <shellapi.h>

DEFINE_OLEGUID(IID_IUnknown, 0, 0, 0);
DEFINE_OLEGUID(IID_IClassFactory, 1, 0, 0);
DEFINE_OLEGUID(IID_IEnumFORMATETC, 0x103, 0, 0);
DEFINE_OLEGUID(IID_IDataObject, 0x10e, 0, 0);
DEFINE_OLEGUID(IID_IDropSource, 0x121, 0, 0);
DEFINE_OLEGUID(IID_IDropTarget, 0x122, 0, 0);
DEFINE_GUID(CLSID_TaskbarList, 0x56fdf344, 0xfd6d, 0x11d0, 0x95, 0x8a, 0, 0x60, 0x97, 0xc9, 0xa0, 0x90);
const GUID GUID_NULL = {0};

#ifndef GUIDS_ONLY
/* PowerXP has no native MPR network provider. Local files remain available. */
DWORD WINAPI WNetOpenEnumW(DWORD scope, DWORD type, DWORD usage, LPNETRESOURCEW resource, LPHANDLE out)
{
	return ERROR_NO_NETWORK;
}
DWORD WINAPI WNetCloseEnum(HANDLE handle) { return ERROR_INVALID_HANDLE; }
DWORD WINAPI WNetEnumResourceW(HANDLE handle, LPDWORD count, LPVOID buf, LPDWORD size)
{
	return ERROR_INVALID_HANDLE;
}
DWORD WINAPI WNetGetResourceParentW(LPNETRESOURCEW resource, LPVOID buf, LPDWORD size)
{
	return ERROR_NO_NETWORK;
}
DWORD WINAPI WNetGetResourceInformationW(LPNETRESOURCEW resource, LPVOID buf, LPDWORD size, LPWSTR *system)
{
	return ERROR_NO_NETWORK;
}
DWORD WINAPI WNetAddConnection2W(LPNETRESOURCEW resource, LPCWSTR password, LPCWSTR user, DWORD flags)
{
	return ERROR_NO_NETWORK;
}

/* The image ships IE but no HTML Help runtime. Open the extracted topic. */
HWND WINAPI HtmlHelpW(HWND owner, LPCWSTR file, UINT command, DWORD_PTR data)
{
	WCHAR path[MAX_PATH] = L"C:\\Program Files\\7-Zip\\Help\\";
	LPCWSTR topic = wcsstr(file, L"::/");
	lstrcpynW(path + lstrlenW(path), topic && topic[3] ? topic + 3 : L"start.htm",
		MAX_PATH - lstrlenW(path));
	for (WCHAR *p = path; *p; ++p)
		if (*p == L'/') *p = L'\\';
	ShellExecuteW(owner, L"open", L"C:\\Program Files\\Internet Explorer\\iexplore.exe",
		path, NULL, SW_SHOWNORMAL);
	return NULL;
}
#endif
