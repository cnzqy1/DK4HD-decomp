#pragma once

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS

// The original's precompiled header, as far as its object shows it:
// - no WINVER / _WIN32_WINNT definitions and no VC_EXTRALEAN (the SDK defaults), afxwin.h, afxext.h, then afxdisp.h:
//   the PCH object holds CLSID_WinFormsControl, which only afxocc.h (end of afxdisp.h) defines, and the order of its
//   .rdata items (a hash order over the front end's symbols) is the original's only with these macros.
// - between afxext.h and afxdisp.h the original has more declarations, and its sources name steam_api.lib there
//   (steam_api.dll precedes oledlg.dll, afxdisp.h's library, in the import directory). What stood there is not
//   recoverable; afxinet.h is the one MFC header that puts CLSID_WinFormsControl in the original's place.
// - gdiplus.h is not part of it (the PCH object has no Gdiplus::Generic*Buffer statics), yet gdiplus.lib, imm32.lib
//   and winmm.lib are named by the sources: their DLLs precede oleacc.dll, which an MFC library member names first.
#include <afxwin.h>
#include <afxext.h>
#include <afxinet.h>
#pragma comment(lib, "steam_api.lib")
#include <afxdisp.h>
#include <afxdtctl.h>
#include <afxcmn.h>
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "imm32.lib")
#pragma comment(lib, "winmm.lib")

#include <shlobj.h>
#include <d3d9.h>
#include <steam/steam_api.h>

#include <vector>
#include <string>
#include <algorithm>
