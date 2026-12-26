/******************************Module*Header*******************************\
* Module Name: wowshlp.h                                                   *
*                                                                          *
* Declarations of Shell services provided to WOW.                          *
*                                                                          *
* Created: 9-June-1993                                                     *
*                                                                          *
* Copyright (c) 1993-1998 Microsoft Corporation                            *
\**************************************************************************/

typedef DWORD (APIENTRY *LPFNWOWSHELLEXECCB) (LPSTR, WORD, LPSTR);
typedef DWORD (APIENTRY *LPFNWOWSHELLEXECCB_NT4) (LPSTR, WORD);


UINT APIENTRY DragQueryFileAorW(
   HDROP hDrop,
   UINT wFile,
   PVOID lpFile,
   UINT cb,
   BOOL fNeedAnsi,
   BOOL fShorten);

HINSTANCE APIENTRY WOWShellExecute(
   HWND hwnd,
   LPCSTR lpOperation,
   LPCSTR lpFile,
   LPSTR lpParameters,
   LPCSTR lpDirectory,
   INT nShowCmd,
   LPVOID lpfnWowShellExecCB);

