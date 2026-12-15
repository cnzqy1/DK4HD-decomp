#include "stdafx.h"
#include "launcher.h"
#include "CommonUtil.h"
#include "DK4HDLauncherCommandLineInfo.h"
#include "ConfigDK4HDDlg.h"
#include "MainFrame.h"
#include <steam/steam_api.h>

static_assert(sizeof(CDK4HDLauncherApp) == 0xdc, "CDK4HDLauncherApp size mismatch");
static_assert(offsetof(CDK4HDLauncherApp, m_bMediaCenter) == 0xcc, "m_bMediaCenter offset mismatch");
static_assert(offsetof(CDK4HDLauncherApp, m_mutex) == 0xd0, "m_mutex offset mismatch");

class CSteamID
{
public:
    CSteamID() {}
    UINT GetAccountID() const { return m_unAccountID; }

    uint32_t m_unAccountID;
    uint32_t m_unHigh;
};

typedef void (__cdecl *SteamAPIWarningMessageHook_t)(int, const char*);

class ISteamClient
{
public:
    virtual void Pad00() = 0;
    virtual void Pad01() = 0;
    virtual void Pad02() = 0;
    virtual void Pad03() = 0;
    virtual void Pad04() = 0;
    virtual void Pad05() = 0;
    virtual void Pad06() = 0;
    virtual void Pad07() = 0;
    virtual void Pad08() = 0;
    virtual void Pad09() = 0;
    virtual void Pad10() = 0;
    virtual void Pad11() = 0;
    virtual void Pad12() = 0;
    virtual void Pad13() = 0;
    virtual void Pad14() = 0;
    virtual void Pad15() = 0;
    virtual void Pad16() = 0;
    virtual void Pad17() = 0;
    virtual void Pad18() = 0;
    virtual void Pad19() = 0;
    virtual void Pad20() = 0;
    virtual void Pad21() = 0;
    virtual void SetWarningMessageHook(SteamAPIWarningMessageHook_t pFunction) = 0;
};

class ISteamUser
{
public:
    virtual void Pad00() = 0;
    virtual void Pad01() = 0;
    virtual CSteamID GetSteamID() = 0;
};

struct SteamContextInitData
{
    void (__cdecl *pFn)(void*);
    uintptr_t counter;
    void* pInterface;
};

// FUNCTION: LAUNCHER 0x42bd10
static void __cdecl InitSteamClientInterface(void* p)
{
    *(void**)p = SteamInternal_CreateInterface(STEAMCLIENT_INTERFACE_VERSION);
}

// FUNCTION: LAUNCHER 0x42bd30
static void __cdecl InitSteamUserInterface(void* p)
{
    *(void**)p = SteamInternal_FindOrCreateUserInterface(SteamAPI_GetHSteamUser(), STEAMUSER_INTERFACE_VERSION);
}

static inline ISteamClient* SteamClient()
{
    static SteamContextInitData s_ctx = { InitSteamClientInterface, 0, NULL };
    return *(ISteamClient**)SteamInternal_ContextInit(&s_ctx);
}

static inline ISteamUser* SteamUser()
{
    static SteamContextInitData s_ctx = { InitSteamUserInterface, 0, NULL };
    return *(ISteamUser**)SteamInternal_ContextInit(&s_ctx);
}

// FUNCTION: LAUNCHER 0x42bec0
extern "C" void __cdecl SteamAPIDebugTextHook(int /*nSeverity*/, const char* /*pchDebugText*/)
{
}

namespace
{

class CCoInitialize
{
public:
    CCoInitialize()
    {
        m_hr = ::CoInitialize(NULL);
    }
    ~CCoInitialize()
    {
        if (SUCCEEDED(m_hr))
        {
            ::CoUninitialize();
        }
    }

private:
    HRESULT m_hr;
};

static LPCTSTR s_ErrFatal[4] = {
    L"\u81f4\u547d\u7684\u306a\u30a8\u30e9\u30fc\u304c\u767a\u751f\u3057\u305f\u305f\u3081\u3001\u8d77\u52d5\u306b\u5931\u6557\u3057\u307e\u3057\u305f\u3002\nWindows\u3092\u518d\u8d77\u52d5\u3057\u3066\u304b\u3089\u3001\u3082\u3046\u4e00\u5ea6\u30b2\u30fc\u30e0\u3092\u8d77\u52d5\u3057\u3066\u304f\u3060\u3055\u3044\u3002",
    L"\u56e0\u767c\u751f\u56b4\u91cd\u932f\u8aa4\uff0c\u555f\u52d5\u5931\u6557\u3002\n\u8acb\u91cd\u65b0\u958b\u555fWindows\u5f8c\u518d\u555f\u52d5\u904a\u6232\u3002",
    L"\uce58\uba85\uc801\uc778 \uc624\ub958\uac00 \ubc1c\uc0dd\ud558\uc5ec \uc2e4\ud589\ud558\uc9c0 \ubabb\ud588\uc2b5\ub2c8\ub2e4.\nWindows\ub97c \uc7ac\uc2dc\uc791 \ud6c4 \uac8c\uc784\uc744 \ub2e4\uc2dc \uc2e4\ud589\ud574 \uc8fc\uc2ed\uc2dc\uc624.",
    L"\u7531\u4e8e\u53d1\u751f\u4e86\u4e25\u91cd\u9519\u8bef\uff0c\u542f\u52a8\u5931\u8d25\u3002\n\u8bf7\u91cd\u542f\u89c6\u7a97\u540e\u518d\u542f\u52a8\u6e38\u620f\u3002",
};

static LPCTSTR s_ErrSmallDisplay[4] = {
    L"\u3054\u5229\u7528\u4e2d\u306e\u30c7\u30a3\u30b9\u30d7\u30ec\u30a4\u306e\u753b\u9762\u30b5\u30a4\u30ba\u304c\u5c0f\u3055\u3059\u304e\u308b\u305f\u3081\u3001\u30b2\u30fc\u30e0\u3092\u958b\u59cb\u3059\u308b\u3053\u3068\u304c\u3067\u304d\u307e\u305b\u3093\u3002\n\uff081280 \u00d7 720\uff09\u3082\u3057\u304f\u306f\uff081920 \u00d7 1080\uff09\u4ee5\u4e0a\u306e\u753b\u9762\u30b5\u30a4\u30ba\u304c\u8868\u793a\u3067\u304d\u308b\u30c7\u30a3\u30b9\u30d7\u30ec\u30a4\u3067\u518d\u5ea6\u304a\u8a66\u3057\u304f\u3060\u3055\u3044\u3002",
    L"\u56e0\u60a8\u6240\u4f7f\u7528\u7684\u986f\u793a\u5668\u986f\u793a\u9818\u57df\u904e\u5c0f\uff0c\u7121\u6cd5\u958b\u59cb\u904a\u6232\u3002\n\u8acb\u5148\u78ba\u4fdd\uff081280 \u00d7 720\uff09\u6216\uff081920 \u00d7 1080\uff09\u4ee5\u4e0a\u7684\u986f\u793a\u9818\u57df\u5f8c\u518d\u8a66\u4e00\u6b21\u3002",
    L"\ud574\uc0c1\ub3c4\uac00 \ub108\ubb34 \uc791\uc544 \uac8c\uc784\uc744 \uc2e4\ud589\ud560 \uc218 \uc5c6\uc2b5\ub2c8\ub2e4.\n(1280x720) \ub610\ub294 (1920x1080) \uc774\uc0c1\uc758 \ud574\uc0c1\ub3c4\ub97c \uc9c0\uc6d0\ud558\ub294 \ub514\uc2a4\ud50c\ub808\uc774\ub97c \uc0ac\uc6a9\ud574 \ub2e4\uc2dc \uc2e4\ud589\ud574 \uc8fc\uc2ed\uc2dc\uc624.",
    L"\u60a8\u6240\u4f7f\u7528\u7684\u663e\u793a\u5668\u5206\u8fa8\u7387\u8fc7\u4f4e\uff0c\u65e0\u6cd5\u5f00\u59cb\u6e38\u620f\u3002\u8bf7\u786e\u4fdd\u652f\u6301\uff081280 \u00d7 720\uff09\u6216 \uff081920 \u00d7 1080\uff09\u4ee5\u4e0a\u7684\u5206\u8fa8\u7387\u540e\u518d\u6b21\u542f\u52a8\u6e38\u620f\u3002",
};

static LPCTSTR s_AppTitle[4] = {
    L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 with \u30d1\u30ef\u30fc\u30a2\u30c3\u30d7\u30ad\u30c3\u30c8 HD Version",
    L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 \u5a01\u529b\u52a0\u5f37\u7248 HD Version",
    L"\ub300\ud56d\ud574\uc2dc\ub300\u2163 with \ud30c\uc6cc\uc5c5\ud0a4\ud2b8 HD Version",
    L"\u5927\u822a\u6d77\u65f6\u4ee3\u2163 \u5a01\u529b\u52a0\u5f3a\u7248\u5957\u88c5 HD Version",
};

static char s_szUnused[260];
static DWORD s_dwUnused;

} // namespace

CDK4HDLauncherApp theApp;

// FUNCTION: LAUNCHER 0x42b290
BEGIN_MESSAGE_MAP(CDK4HDLauncherApp, CWinApp)
END_MESSAGE_MAP()

// FUNCTION: LAUNCHER 0x42a710
CDK4HDLauncherApp::CDK4HDLauncherApp()
{
    s_szUnused[0] = '\0';
    s_dwUnused = 0;
    m_bMediaCenter = false;
}

// FUNCTION: LAUNCHER 0x42b1a0
CDK4HDLauncherApp* GetApp()
{
    return &theApp;
}

// FUNCTION: LAUNCHER 0x42b2f0
CWnd* CDK4HDLauncherApp::GetMainWindow()
{
    return m_pMainWnd;
}

// FUNCTION: LAUNCHER 0x42b1e0
int CDK4HDLauncherApp::GetDefaultLanguage()
{
    LANGID langId = ::GetUserDefaultLangID();
    ::GetUserDefaultUILanguage();
    ::GetUserDefaultLCID();

    switch (langId)
    {
    case 0x0411:
        return 0;
    case 0x0404:
        return 1;
    case 0x0412:
        return 2;
    case 0x0804:
        return 3;
    default:
        return 0;
    }
}

// FUNCTION: LAUNCHER 0x42b240
BOOL CDK4HDLauncherApp::GetInstallPath(CString& rStrPath)
{
    rStrPath = L"";
    rStrPath = L"";
    return TRUE;
}

// FUNCTION: LAUNCHER 0x42b280
BOOL CDK4HDLauncherApp::IsOfficialSiteEnabled()
{
    return TRUE;
}

// FUNCTION: LAUNCHER 0x42b2a0
UINT CDK4HDLauncherApp::GetSteamAccountId()
{
    ISteamUser* pUser = SteamUser();
    if (pUser == NULL)
    {
        return 0;
    }
    CSteamID steamId = pUser->GetSteamID();
    return steamId.GetAccountID();
}

// FUNCTION: LAUNCHER 0x42b8b0
BOOL CDK4HDLauncherApp::IsFileExist(LPCTSTR lpszPath)
{
    HANDLE hFile = ::CreateFile(lpszPath, 0, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (hFile != INVALID_HANDLE_VALUE)
    {
        ::CloseHandle(hFile);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: LAUNCHER 0x42b8f0
BOOL CDK4HDLauncherApp::IsGameInstalled()
{
    return TRUE;
}

// FUNCTION: LAUNCHER 0x42b900
BOOL CDK4HDLauncherApp::HasSavedResolution()
{
    BOOL bRet = FALSE;
    HKEY hKey = NULL;
    if (::RegOpenKeyEx(HKEY_CURRENT_USER, L"SOFTWARE\\KoeiTecmo\\DK4HD\\System Config", 0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        DWORD dwType = REG_DWORD;
        BYTE buf[MAX_PATH];
        DWORD dwSize = sizeof(buf);
        if (::RegQueryValueEx(hKey, L"SCREEN_W", NULL, &dwType, buf, &dwSize) == ERROR_SUCCESS)
        {
            if (dwType == REG_DWORD)
            {
                bRet = TRUE;
            }
        }
    }
    if (hKey != NULL)
    {
        ::RegCloseKey(hKey);
    }
    return bRet;
}

// FUNCTION: LAUNCHER 0x42ad00
int CDK4HDLauncherApp::ExecApp(LPCTSTR lpszExeName, LPCTSTR /*lpszParam*/)
{
    CString strPath;
    GetInstallPath(strPath);
    if (strPath.ReverseFind(L'\\') != strPath.GetLength() - 1)
    {
        strPath += L'\\';
    }
    strPath += lpszExeName;

    if (!IsFileExist(strPath))
    {
        return 1;
    }

    SHELLEXECUTEINFO sei = { 0 };
    sei.cbSize = sizeof(SHELLEXECUTEINFO);
    sei.fMask = SEE_MASK_NOCLOSEPROCESS;
    sei.lpVerb = L"Open";
    sei.hwnd = NULL;
    sei.lpFile = strPath;
    sei.nShow = SW_SHOW;
    sei.lpParameters = NULL;
    sei.hInstApp = NULL;
    if (!::ShellExecuteEx(&sei))
    {
        return 2;
    }
    return 0;
}

// FUNCTION: LAUNCHER 0x42ab00
int CDK4HDLauncherApp::ExecGame(LPCTSTR lpszParam)
{
    int nLang = GetDefaultLanguage();
    if (g_OuterConfig.Load())
    {
        nLang = g_OuterConfig.GetInt(0);
    }

    switch (nLang)
    {
    case 0:
        return ExecApp(L"DK4HD_jp.exe", lpszParam);
    case 1:
        return ExecApp(L"DK4HD_tc.exe", lpszParam);
    case 2:
        return ExecApp(L"DK4HD_kr.exe", lpszParam);
    case 3:
        return ExecApp(L"DK4HD_sc.exe", lpszParam);
    default:
        return ExecApp(L"DK4HD_jp.exe", lpszParam);
    }
}

// FUNCTION: LAUNCHER 0x42ac10
int CDK4HDLauncherApp::ExecGame2(LPCTSTR lpszParam)
{
    int nLang = GetDefaultLanguage();
    if (g_OuterConfig.Load())
    {
        nLang = g_OuterConfig.GetInt(0);
    }

    switch (nLang)
    {
    case 1:
        return ExecApp(L"DK4HD_tc.exe", lpszParam);
    case 2:
        return ExecApp(L"DK4HD_kr.exe", lpszParam);
    case 3:
        return ExecApp(L"DK4HD_sc.exe", lpszParam);
    default:
        return ExecApp(L"DK4HD_jp.exe", lpszParam);
    }
}

// FUNCTION: LAUNCHER 0x42aee0
int CDK4HDLauncherApp::ExecSysView(LPCTSTR lpszParam)
{
    int nLang = GetDefaultLanguage();
    if (g_OuterConfig.Load())
    {
        nLang = g_OuterConfig.GetInt(0);
    }

    switch (nLang)
    {
    case 1:
        return ExecApp(L"DK4HDKTSYSVIEW_tc.exe", lpszParam);
    case 2:
        return ExecApp(L"DK4HDKTSYSVIEW_kr.exe", lpszParam);
    case 3:
        return ExecApp(L"DK4HDKTSYSVIEW_sc.exe", lpszParam);
    default:
        return ExecApp(L"DK4HDKTSYSVIEW_jp.exe", lpszParam);
    }
}

// FUNCTION: LAUNCHER 0x42b0d0
int CDK4HDLauncherApp::ExitInstance()
{
    SteamAPI_Shutdown();
    return CWinApp::ExitInstance();
}

// FUNCTION: LAUNCHER 0x42b300
BOOL CDK4HDLauncherApp::InitInstance()
{
    CWinApp::InitInstance();

    CCoInitialize coInit;

    SetRegistryKey(L"KoeiTecmo");
    free((void*)m_pszProfileName);
    m_pszProfileName = _tcsdup(L"DK4HD_JP");

    CDK4HDLauncherCommandLineInfo cmdInfo;
    ParseCommandLine(cmdInfo);

    CString strMutex(L"KT_DK4HD_MUTEX");
    if (CMutexObject::CheckDuplicate(strMutex, L"KT_DK4HD_WINDOW"))
    {
        return FALSE;
    }

    strMutex = L"KT_DK4HD_LAUNCHER_MUTEX";
    if (CMutexObject::CheckDuplicate(strMutex, L"KT_DK4HD_LAUNCHER_WINDOW"))
    {
        return FALSE;
    }

    m_mutex.Create(strMutex);

    if (SteamAPI_RestartAppIfNecessary(1424800))
    {
        return TRUE;
    }

    if (!SteamAPI_Init())
    {
        ::MessageBox(NULL, L"Steam must be running to play this game.\n", L"Error", MB_ICONERROR);
        return TRUE;
    }

    SteamClient()->SetWarningMessageHook(&SteamAPIDebugTextHook);

    int nLang = GetDefaultLanguage();
    if (g_OuterConfig.Load())
    {
        nLang = g_OuterConfig.GetInt(0);
    }

    UINT nIconId = 80 + nLang;
    HICON hIconSm = ::LoadIcon(AfxGetResourceHandle(), MAKEINTRESOURCE(nIconId));
    HICON hIcon = ::LoadIcon(AfxGetResourceHandle(), MAKEINTRESOURCE(nIconId));
    HCURSOR hCursor = ::LoadCursor(NULL, IDC_ARROW);
    if (!CommonUtil::RegisterWindowClass(
            L"KT_DK4HD_LAUNCHER_WINDOW",
            0,
            hCursor,
            NULL,
            hIcon,
            hIconSm))
    {
        AfxMessageBox(s_ErrFatal[nLang], MB_ICONEXCLAMATION);
        return FALSE;
    }

    m_bMediaCenter = cmdInfo.m_bMediaCenter;

    if (!HasSavedResolution())
    {
        int cx = ::GetSystemMetrics(SM_CXFULLSCREEN);
        int cy = ::GetSystemMetrics(SM_CYFULLSCREEN);
        SIZE szInit = g_InitRes;
        if (szInit.cx <= cx && szInit.cy <= cy)
        {
            if (!g_OuterConfig.Load())
            {
                g_OuterConfig.Init();
                g_OuterConfig.SetInt(0, nLang);
            }
            g_OuterConfig.SetInt(2, szInit.cx);
            g_OuterConfig.SetInt(3, szInit.cy);
            g_OuterConfig.Save();
            nLang = g_OuterConfig.GetInt(0);
        }
    }

    {
        int cx = ::GetSystemMetrics(SM_CXFULLSCREEN);
        int cy = ::GetSystemMetrics(SM_CYFULLSCREEN);
        if (s_ResDef.szMin.cx > cx || s_ResDef.szMin.cy > cy)
        {
            std::vector<ST_DISPLAY_MODE> vecModes;
            DWORD dwErr = 0;
            CConfigDK4HDDlg::EnumDisplayModes(&vecModes, 0, false, true, &dwErr);
            bool bOk = false;
            for (std::vector<ST_DISPLAY_MODE>::iterator it = vecModes.begin(); it != vecModes.end(); ++it)
            {
                if (it->m_nWidth >= s_ResDef.szMin.cx && it->m_nHeight >= s_ResDef.szMin.cy)
                {
                    bOk = true;
                    break;
                }
            }
            if (!bOk)
            {
                AfxMessageBox(s_ErrSmallDisplay[nLang], MB_ICONEXCLAMATION);
                return FALSE;
            }
        }
    }

    if (cmdInfo.m_nMode == 3)
    {
        CConfigDK4HDDlg dlg;
        m_pMainWnd = &dlg;
        dlg.DoModal();
        return FALSE;
    }

    CMainFrame* pFrame = (CMainFrame*)RUNTIME_CLASS(CMainFrame)->CreateObject();
    if (pFrame == NULL)
    {
        AfxMessageBox(s_ErrFatal[nLang], MB_ICONEXCLAMATION);
        return FALSE;
    }
    if (!pFrame->LoadFrame(128, WS_OVERLAPPEDWINDOW, NULL, NULL))
    {
        AfxMessageBox(s_ErrFatal[nLang], MB_ICONEXCLAMATION);
        return FALSE;
    }

    m_pMainWnd = pFrame;
    pFrame->SetWindowText(s_AppTitle[nLang]);
    m_pMainWnd->ShowWindow(SW_SHOW);
    m_pMainWnd->UpdateWindow();
    return TRUE;
}

// FUNCTION: LAUNCHER 0x42bab0
BOOL CDK4HDLauncherApp::OnIdle(LONG lCount)
{
    if (lCount <= 1)
    {
        CWinApp::OnIdle(lCount);
        return TRUE;
    }
    return OnIdleMain(lCount);
}

// FUNCTION: LAUNCHER 0x42bae0
BOOL CDK4HDLauncherApp::OnIdleMain(LONG lCount)
{
    if (m_pMainWnd != NULL && m_pMainWnd->GetSafeHwnd() != NULL)
    {
        ((CMainFrame*)m_pMainWnd)->OnIdle();
    }
    return (lCount < 2);
}

// FUNCTION: LAUNCHER 0x42bb10
BOOL CDK4HDLauncherApp::OpenFileOrURL(LPCTSTR lpszPath)
{
    return ((UINT_PTR)::ShellExecute(NULL, L"open", lpszPath, NULL, NULL, SW_SHOWNORMAL) > 32);
}
