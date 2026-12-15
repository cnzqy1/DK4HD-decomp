#include "UiLayout.h"

#include "App.h"
#include "Config.h"
#include "InputManager.h"
#include "DisplayManager.h"
#include "MainWindow.h"
#include "String.h"
#include "../DllManager.h"
#include "../Sound.h"
#include <winver.h>
#include <string.h>
#include <steam/steam_api.h>

// Note: 0x1400338a0 (`vector constructor iterator`) is a compiler-synthesized CRT COMDAT
// emitted by TUs constructing arrays of objects with non-trivial ctors and trivial dtors.

// External / header-inline helper classes referenced by App.cpp

struct KtglSubParam1Inner {
    KtglSubParam1Inner();

    uint32_t m_dw00; // +0x00
    uint32_t m_dw04; // +0x04
    uint32_t m_dw08; // +0x08
    uint32_t m_dw0C; // +0x0C
    uint32_t m_dw10; // +0x10
};
static_assert(sizeof(KtglSubParam1Inner) == 0x14, "KtglSubParam1Inner size");

struct KtglSubParam1 {
    KtglSubParam1();

    void* m_p00;                 // +0x00
    uint32_t m_dw08;             // +0x08
    KtglSubParam1Inner m_inner;  // +0x0C..+0x1F
    void* m_p20;                 // +0x20
    void* m_p28;                 // +0x28
    void* m_p30;                 // +0x30
    uint32_t m_dw38;             // +0x38
    uint32_t m_pad3C;            // +0x3C
    void* m_p40;                 // +0x40
    uint32_t m_dw48;             // +0x48
    uint8_t m_b4C;               // +0x4C
    uint8_t m_pad4D[3];          // +0x4D..+0x4F
    void* m_p50;                 // +0x50
    uint32_t m_dw58;             // +0x58
    uint32_t m_pad5C;            // +0x5C
    void* m_p60;                 // +0x60
    void* m_p68;                 // +0x68
    void* m_p70;                 // +0x70
    void* m_p78;                 // +0x78
};
static_assert(sizeof(KtglSubParam1) == 0x80, "KtglSubParam1 size");

struct KtglSubParam2Inner {
    KtglSubParam2Inner();

    uint32_t m_dw00; // +0x00
    uint32_t m_dw04; // +0x04
    uint32_t m_dw08; // +0x08
    uint32_t m_dw0C; // +0x0C
    uint32_t m_dw10; // +0x10
    uint32_t m_dw14; // +0x14
    uint32_t m_dw18; // +0x18
    uint32_t m_dw1C; // +0x1C
    uint32_t m_dw20; // +0x20
    uint32_t m_dw24; // +0x24
    uint8_t m_b28;   // +0x28
    uint8_t m_b29;   // +0x29
    uint8_t m_b2A;   // +0x2A
    uint8_t m_pad2B; // +0x2B
    uint32_t m_dw2C; // +0x2C
};
static_assert(sizeof(KtglSubParam2Inner) == 0x30, "KtglSubParam2Inner size");

struct KtglSubParam2 {
    KtglSubParam2();

    HWND m_hWnd;                 // +0x00
    uint32_t m_dw08;             // +0x08
    KtglSubParam2Inner m_inner;  // +0x0C..+0x3B
    bool m_bWindowed;            // +0x3C
    uint8_t m_b3D;               // +0x3D
    uint8_t m_b3E;               // +0x3E
    uint8_t m_pad3F;             // +0x3F
    void* m_p40;                 // +0x40
    uint32_t m_dw48;             // +0x48
    uint8_t m_arr4C[0x1C];       // +0x4C..+0x67
    uint32_t m_dw68;             // +0x68
    uint32_t m_dw6C;             // +0x6C
    uint32_t m_dw70;             // +0x70
    uint32_t m_pad74;            // +0x74
};
static_assert(sizeof(KtglSubParam2) == 0x78, "KtglSubParam2 size");

struct KtglSubParam3 {
    KtglSubParam3();

    uint8_t m_b00;      // +0x00
    uint8_t m_pad01[7]; // +0x01..+0x07
    void* m_p08;        // +0x08
};
static_assert(sizeof(KtglSubParam3) == 0x10, "KtglSubParam3 size");

struct SKtglWrapperInitParam {
    SKtglWrapperInitParam();

    KtglSubParam1 m_sub1; // +0x00
    KtglSubParam2 m_sub2; // +0x80
    KtglSubParam3 m_sub3; // +0xF8
};
static_assert(sizeof(SKtglWrapperInitParam) == 0x108, "SKtglWrapperInitParam size");

class CSystemData {
public:
    void Load();                   // 0x140121ea0
    void SyncSoundVolume();        // 0x140122cb0
    void SetBgmEnable(BOOL b);     // 0x140122540
    void SetSeEnable(BOOL b);      // 0x140122680
    void Save();                   // 0x140122420
};

class CScreenEffect {
public:
    BOOL Create(); // 0x140206330
    void Release(); // 0x140206870
};

class CViewManager {
public:
    void Open();              // 0x14029f990
    void RequestResetMouse(); // 0x14029fdd0
    void Close();             // 0x14029eb50
};

class CRingStringBuffer {
public:
    char* Format(const char* fmt, ...); // 0x140246230
};

class CDk4Game {
public:
    int Run(); // 0x140111da0
};

// External globals & free helpers
extern CConfig g_Config;                         // 0x144296780
extern CInputManager g_DInputManager;           // 0x1442968f0
extern CDk4Game g_Dk4Game;                       // 0x1442988f0
extern CSystemData g_SystemData;                 // 0x144298eb0
extern CScreenEffect g_ScreenEffect;             // 0x14429f040
extern CSound g_Sound;                           // 0x14429f990
extern CRingStringBuffer g_RingStringBuffer;     // 0x14429fac0
extern CViewManager g_ViewManager;               // 0x1442a9650

extern ktgl_bool CKtglWrapper_Init(
    CKtglWrapper* pThis,
    void* pObj,
    void* pParam,
    const char* pszVS,
    const char* pszPS,
    const char*,
    const char*,
    const char*,
    const char*,
    const char*); // 0x14004e300

extern void KtDebugPrintf(const char* fmt, ...); // 0x1402afb10
extern void InitEventDataVersions();             // 0x1400c32b0
extern void WaitInputRelease();                  // 0x14029ff20
extern void RunOpening();                        // 0x1401c7ad0
extern void InitJunctions();                     // 0x1401382c0
extern void InitRouteTables();                   // 0x1401f5460
extern void InitVillages();                      // 0x1402a0530

// Globals owned by App.cpp
HINSTANCE g_hInstance = NULL;                    // 0x140696700
CActiveManager g_ActiveManager;                  // 0x140696720
static uint8_t g_ktglObj[0x3C00000];             // 0x140696740 (60 MiB KTGL static arena; 50 MiB passed to InitWithBuffer)

static void UpdateConfigDlg(HWND hDlg);
void CDisplayManager_ShowSystemCursor(CDisplayManager* pThis);
static BOOL CDllManager_IsLoaded(CDllManager* pThis);

#define DK4_TITLE_STR "\x91\xe5\x8dq\x8a""C\x8e\x9e\x91\xe3\x87W with \x83p\x83\x8f\x81[\x83""A\x83""b\x83v\x83L\x83""b\x83g HD Version"

// FUNCTION: DK4HD 0x140031ac0
INT_PTR CALLBACK AboutDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_INITDIALOG: {
        char szMyModule[MAX_PATH];
        GetModuleFileNameA(g_hInstance, szMyModule, MAX_PATH);
        DWORD dwHandle;
        DWORD dwSize = GetFileVersionInfoSizeA(szMyModule, &dwHandle);
        BYTE* pBuf = new BYTE[dwSize];
        if (dwHandle == 0) {
            GetFileVersionInfoA(szMyModule, dwHandle, dwSize, pBuf);
            DWORD* lpdwID;
            UINT uSize;
            VerQueryValueA(pBuf, "\\VarFileInfo\\Translation", (LPVOID*)&lpdwID, &uSize);
            if (uSize != 0) {
                char szName[256];
                wsprintfA(
                    szName,
                    "\\StringFileInfo\\%04X%04X\\ProductVersion",
                    LOWORD(*lpdwID),
                    HIWORD(*lpdwID));
                LPVOID lpProductVersion;
                if (VerQueryValueA(pBuf, szName, &lpProductVersion, &uSize)) {
                    char szVersion[1024];
                    wsprintfA(szVersion, "Version %s", (const char*)lpProductVersion);
                    SetDlgItemTextA(hDlg, 1000, szVersion);
                }
            }
        }
        delete[] pBuf;
        HWND hOk = GetDlgItem(hDlg, IDOK);
        SetFocus(hOk);
        return FALSE;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, (LOWORD(wParam) == IDOK) ? TRUE : FALSE);
        }
        return TRUE;
    case WM_DRAWITEM:
        if (wParam == 0x3FB) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140031e70
INT_PTR CALLBACK ConfigDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static CConfig s_config;

    switch (uMsg) {
    case WM_INITDIALOG:
        s_config = g_Config;
        UpdateConfigDlg(hDlg);
        return TRUE;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDOK:
        case IDCANCEL: {
            BOOL bOk = (LOWORD(wParam) == IDOK);
            if (bOk) {
                g_Config.m_nField18 = IsDlgButtonChecked(hDlg, 0x3F4);
                g_Config.m_nField2C = IsDlgButtonChecked(hDlg, 0x3E8);
                g_Config.m_nField24 = IsDlgButtonChecked(hDlg, 0x3EE);
                g_Config.m_nField20 = IsDlgButtonChecked(hDlg, 0x3ED);
                g_Config.m_nFullScreen = IsDlgButtonChecked(hDlg, 0x3EF);
                g_Config.m_nField30 = IsDlgButtonChecked(hDlg, 0x3F0);
                g_Config.SaveRegistry();
            }
            EndDialog(hDlg, bOk);
            break;
        }
        case IDABORT:
            g_Config.DeleteRegistryValues();
            g_Config.InitDefault();
        case IDRETRY:
            g_Config = s_config;
            UpdateConfigDlg(hDlg);
            break;
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140032160
static void UpdateConfigDlg(HWND hDlg) {
    HWND hCombo = GetDlgItem(hDlg, 0x3F2);
    SendMessageA(hCombo, CB_RESETCONTENT, 0, 0);
    CheckRadioButton(hDlg, 0x3F4, 0x3F5, g_Config.m_nField18 ? 0x3F4 : 0x3F5);
    CheckDlgButton(hDlg, 0x3E8, g_Config.m_nField2C);
    CheckDlgButton(hDlg, 0x3EE, g_Config.m_nField24 ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(hDlg, 0x3ED, g_Config.m_nField20 ? BST_CHECKED : BST_UNCHECKED);
    CheckDlgButton(hDlg, 0x3EF, g_Config.m_nFullScreen);
    CheckDlgButton(hDlg, 0x3F0, g_Config.m_nField30);
    HWND hReset = GetDlgItem(hDlg, IDABORT);
    EnableWindow(hReset, g_Config.GetEnvironment());
}

// FUNCTION: DK4HD 0x140032310
KtglSubParam1::KtglSubParam1() {
}

// FUNCTION: DK4HD 0x140032360
CActiveManager::CActiveManager() {
    Init();
}

// FUNCTION: DK4HD 0x1400323a0
KtglSubParam1Inner::KtglSubParam1Inner() {
    m_dw00 = 0x20;
    m_dw04 = 0x64;
    m_dw08 = 0x64;
    m_dw0C = 0x64;
    m_dw10 = 0x64;
}

// FUNCTION: DK4HD 0x140032400
KtglSubParam2Inner::KtglSubParam2Inner() {
    m_dw00 = 0x400;
    m_dw04 = 0x10;
    m_dw08 = 0x400000;
    m_dw0C = 0x40000;
    m_dw10 = 0x20;
    m_dw14 = 0x80;
    m_dw18 = 3;
    m_dw1C = 0x10000;
    m_dw20 = 8;
    m_dw24 = 0x400;
    m_b28 = 0;
    m_b29 = 0;
    m_b2A = 0;
    m_dw2C = 0;
}

// FUNCTION: DK4HD 0x1400324e0
SKtglWrapperInitParam::SKtglWrapperInitParam() {
    m_sub1.m_p00 = NULL;
    m_sub1.m_dw08 = 0;
    m_sub1.m_p20 = NULL;
    m_sub1.m_dw38 = 1;
    m_sub1.m_p28 = NULL;
    m_sub1.m_p30 = NULL;
    m_sub1.m_p40 = NULL;
    m_sub1.m_dw48 = 0;
    m_sub1.m_b4C = 0;
    m_sub1.m_p50 = NULL;
    m_sub1.m_dw58 = 0;
    m_sub1.m_p60 = NULL;
    m_sub1.m_p68 = NULL;
    m_sub1.m_p70 = NULL;
    m_sub1.m_p78 = NULL;
}

// FUNCTION: DK4HD 0x140032640
KtglSubParam3::KtglSubParam3() {
    m_b00 = 0;
    m_p08 = NULL;
}

// FUNCTION: DK4HD 0x140032670
KtglSubParam2::KtglSubParam2() {
    m_hWnd = NULL;
    m_dw08 = 4;
    m_bWindowed = true;
    m_b3D = 0;
    m_b3E = 0;
    m_p40 = NULL;
    m_dw48 = 0;
    memset(m_arr4C, 0, sizeof(m_arr4C));
    m_dw68 = 0;
    m_dw6C = 0;
    m_dw70 = 0;
}

// FUNCTION: DK4HD 0x140032770
SKtSoundInitParam::SKtSoundInitParam(
    void* p00,
    uint32_t dw08,
    uint32_t dw0C,
    uint32_t dw10,
    uint32_t dw14,
    uint32_t dw18,
    uint32_t dw1C,
    uint32_t dw20,
    uint32_t dw24,
    void* p28,
    uint32_t dw30,
    uint32_t dw34,
    void* p38) {
    m_pExternalEngine = p00;
    m_dwField08 = dw08;
    m_dwField0C = dw0C;
    m_dwHeapSize0 = dw10;
    m_dwHeapSize1 = dw14;
    m_dwHeapSize2 = dw18;
    m_dwHeapSize3 = dw1C;
    m_dwField20 = dw20;
    m_dwField24 = dw24;
    m_pExtension = p28;
    m_dwField30 = dw30;
    m_dwField34 = dw34;
    m_pExistingSystem = p38;
}

// FUNCTION: DK4HD 0x140032860
void CActiveManager::ChangeActive(BOOL bActive) {
    if (m_bActive != bActive) {
        m_bActive = bActive;
        g_DInputManager.SetActive(bActive);
        g_DInputManager.OnActivate();
        if (bActive && g_DisplayManager.IsReady()) {
            g_MainWindow.ChangeDisplayMode(g_Config.m_nFullScreen);
            g_ViewManager.RequestResetMouse();
        } else if (g_Config.m_nFullScreen) {
            ShowWindow(g_MainWindow.GetHwnd(), SW_MINIMIZE);
        }
    }
}

// FUNCTION: DK4HD 0x140032950
void OnActivateApp(BOOL bInactive) {
    g_ActiveManager.SetInactive(bInactive);
}

// FUNCTION: DK4HD 0x140032990
void CActiveManager::SetInactive(BOOL bInactive) {
    if (m_bEnabled && m_bInactive != bInactive) {
        m_bInactive = bInactive;
        if (g_DisplayManager.IsFullscreenMode()) {
            g_DisplayManager.OnActivate(m_bInactive);
        }
        m_bEnabled = FALSE;
        ChangeActive(!bInactive);
        m_bEnabled = TRUE;
    }
}

// FUNCTION: DK4HD 0x140032a70
void OnIconicApp(BOOL bIconic) {
    g_ActiveManager.SetIconic(bIconic);
}

// FUNCTION: DK4HD 0x140032ab0
void CActiveManager::SetIconic(BOOL bIconic) {
    if (m_bEnabled && m_bIconic != bIconic) {
        m_bIconic = bIconic;
        if (g_DisplayManager.IsFullscreenMode()) {
            g_DisplayManager.OnDisplayModeChange(m_bIconic);
        }
        m_bEnabled = FALSE;
        ChangeActive(!m_bIconic);
        m_bEnabled = TRUE;
    }
}

// FUNCTION: DK4HD 0x140032ba0
void CDisplayManager_ShowSystemCursor(CDisplayManager* pThis) {
    (void)pThis;
    SetCursor(NULL);
    ShowCursor(TRUE);
}

// FUNCTION: DK4HD 0x140032bf0
CKtglWrapper* GetKtglWrapper() {
    return &g_KtglWrapper;
}

// FUNCTION: DK4HD 0x140032c00
HWND CMainWindow::GetHwnd() {
    return m_hWnd;
}

// FUNCTION: DK4HD 0x140032c20
void CActiveManager::Init() {
    m_bActive = TRUE;
    m_bEnabled = FALSE;
    m_bInactive = FALSE;
    m_bIconic = FALSE;
}

// FUNCTION: DK4HD 0x140032c70
BOOL CActiveManager::IsActive() {
    if (g_Config.m_nFullScreen) {
        return (m_bEnabled && !m_bInactive && !m_bIconic) ? TRUE : FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140032d00
BOOL CDDrawManager::IsReady() {
    return (IsInitialized() && !m_bInactive && !m_bIconic) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140032d80
BOOL IsAppActive() {
    return g_ActiveManager.IsActive();
}

// FUNCTION: DK4HD 0x140032db0
static BOOL CDllManager_IsLoaded(CDllManager* pThis) {
    return (pThis->m_hModule != NULL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140032e10
BOOL CMainWindow::IsRunning() {
    return m_bCreated;
}

// FUNCTION: DK4HD 0x140032e30
BOOL CDDrawManager::IsFullscreenMode() {
    return FALSE;
}

// FUNCTION: DK4HD 0x140032e40
void CDInputManager::SetActive(BOOL bActive) {
    m_bInitialized = bActive;
}

// FUNCTION: DK4HD 0x140032e60
void CActiveManager::SetEnabled(BOOL bEnabled) {
    m_bEnabled = bEnabled;
}

// FUNCTION: DK4HD 0x140032e80
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    g_hInstance = hInstance;
    HANDLE hMutex = OpenMutexA(MUTEX_ALL_ACCESS, FALSE, "KOUKAI4PK_MUTEX");
    if (hMutex == NULL) {
        hMutex = CreateMutexA(NULL, FALSE, "KOUKAI4PK_MUTEX");
    } else {
        HWND hWnd = FindWindowA("KT_DK4_PK_HD_WINDOW_NAME", NULL);
        if (hWnd != NULL) {
            ShowWindow(hWnd, SW_RESTORE);
            BringWindowToTop(hWnd);
        } else {
            CDisplayManager_ShowSystemCursor(&g_DisplayManager);
            MessageBoxA(
                NULL,
                "\x91O\x89\xf1\x82\xcc\x91\xe5\x8dq\x8a""C\x8e\x9e\x91\xe3\x87W with \x83p\x83\x8f\x81[\x83""A\x83""b\x83v\x83L\x83""b\x83g HD Version\x82\xaa\x89\xbd\x82\xe7\x82\xa9\x82\xcc\x8c\xb4\x88\xf6\x82\xc5\x88\xd9\x8f\xed\x8fI\x97\xb9\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7",
                "\x91\xe5\x8dq\x8a""C\x8e\x9e\x91\xe3\x87W with \x83p\x83\x8f\x81[\x83""A\x83""b\x83v\x83L\x83""b\x83g HD Version\x82\xcc\x8bN\x93\xae\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd",
                MB_ICONEXCLAMATION);
            g_DisplayManager.Present();
        }
        return 0;
    }

    for (int i = 0; i < 2; i++) {
        CDllManager cDllMgr(i);
        if (!CDllManager_IsLoaded(&cDllMgr)) {
            const char* pszMsg = g_RingStringBuffer.Format(
                "World%d.DLL\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1", i);
            CDisplayManager_ShowSystemCursor(&g_DisplayManager);
            MessageBoxA(NULL, pszMsg, DK4_TITLE_STR, MB_OK);
            g_DisplayManager.Present();
            return 0;
        }
    }

    if ((BOOL)g_MainWindow.Create(hInstance, nCmdShow, g_Config.m_nFullScreen)) {
        HWND hWnd = g_MainWindow.GetHwnd();
        if (SteamAPI_RestartAppIfNecessary(0x15BDA0)) {
            KtDebugPrintf("SteamAPI_RestartAppIfNecessary() failed");
            return -1;
        }
        if (!SteamAPI_Init()) {
            KtDebugPrintf("SteamApi_Init() failed");
            return -1;
        }

        SKtglWrapperInitParam initParams;
        initParams.m_sub2.m_bWindowed = (g_Config.m_nFullScreen == 0) ? true : false;
        initParams.m_sub2.m_hWnd = hWnd;
        initParams.m_sub2.m_inner.m_dw20 = 0x80;
        if (!CKtglWrapper_Init(
                GetKtglWrapper(),
                g_ktglObj,
                &initParams,
                "res/basic.vpo",
                "res/basic.fpo",
                "figure.vpo",
                "figure.fpo",
                "figureinstance.vpo",
                "res/sample.g1t",
                "res/ascii.g1t")) {
            GetKtglWrapper()->Release();
            KtDebugPrintf("#### KTGLInit error\n");
            return -1;
        }

        CString szString("DK4PK");
        SKtSoundInitParam soundParams(
            NULL, 0x3053, 1,
            0xA00000, 0xA00000, 0xA00000,
            0, 0, 0,
            NULL, 0, 2, NULL);
        int nSoundErr = g_Sound.Init(&soundParams, "res/GlobalConfig.ktsl2gcbin");
        BOOL bSoundOk = (nSoundErr == 0);
        switch (nSoundErr) {
        case 0:
            break;
        case 1:
            CDisplayManager_ShowSystemCursor(&g_DisplayManager);
            bSoundOk = (MessageBoxA(
                hWnd,
                "\x8c\xf8\x89\xca\x89\xb9\x8d\xc4\x90\xb6\x82\xaa\x82\xc5\x82\xab\x82\xc8\x82\xad\x82\xc8\x82\xc1\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81""A\x82\xb1\x82\xcc\x82\xdc\x82\xdc\x91\xb1\x82\xaf\x82\xdc\x82\xb7\x82\xa9\x81H",
                DK4_TITLE_STR,
                MB_YESNO | MB_ICONEXCLAMATION) == IDYES);
            g_DisplayManager.Present();
            break;
        case 2:
            CDisplayManager_ShowSystemCursor(&g_DisplayManager);
            MessageBoxA(
                hWnd,
                "\x82""b\x82""c\x83h\x83\x89\x83""C\x83u\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd",
                DK4_TITLE_STR,
                MB_ICONEXCLAMATION);
            g_DisplayManager.Present();
            break;
        case 3: {
            char szBuf[256];
            wsprintfA(
                szBuf,
                "\x81w%s\x81x\x82\xcc\x82""b\x82""c\x81|\x82q\x82n\x82l\x82\xf0\x83h\x83\x89\x83""C\x83u\x82\xc9\x91}\x93\xfc\x82\xb5\x82\xc4\x82\xa9\x82\xe7\x8e\xc0\x8ds\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2",
                DK4_TITLE_STR);
            MessageBoxA(hWnd, szBuf, DK4_TITLE_STR, MB_ICONEXCLAMATION);
            break;
        }
        default:
            CDisplayManager_ShowSystemCursor(&g_DisplayManager);
            MessageBoxA(
                hWnd,
                "\x83T\x83""E\x83\x93\x83h\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd",
                DK4_TITLE_STR,
                MB_ICONEXCLAMATION);
            g_DisplayManager.Present();
            break;
        }

        if (bSoundOk) {
            InitEventDataVersions();
            BOOL bFirst = TRUE;
            BOOL bRestart = FALSE;
            do {
                g_MainWindow.ChangeDisplayMode(g_Config.m_nFullScreen);
                if (g_DisplayManager.Init(g_Config.m_nFullScreen, NULL)) {
                    g_DisplayManager.SetForceFullUpdate(g_Config.m_nField30);
                    if (g_DInputManager.Init()) {
                        g_ActiveManager.Init();
                        g_ActiveManager.SetEnabled(TRUE);
                        g_SystemData.Load();
                        g_SystemData.SyncSoundVolume();
                        g_SystemData.SetBgmEnable(g_Config.m_nBgmMode == 1);
                        g_SystemData.SetSeEnable(g_Config.m_nSeMode == 1);
                        g_Sound.SetBgmVolume();
                        g_Sound.SetSeVolume();
                        g_ScreenEffect.Create();
                        g_ViewManager.Open();
                        WaitInputRelease();
                        WaitInputRelease();
                        if (bFirst) {
                            bFirst = FALSE;
                            RunOpening();
                            InitJunctions();
                            InitRouteTables();
                            InitVillages();
                        }
                        if (g_MainWindow.IsRunning()) {
                            bRestart = g_Dk4Game.Run();
                        }
                        g_SystemData.Save();
                        g_ViewManager.Close();
                        g_ScreenEffect.Release();
                        g_ActiveManager.SetEnabled(FALSE);
                    } else {
                        CDisplayManager_ShowSystemCursor(&g_DisplayManager);
                        MessageBoxA(
                            hWnd,
                            "\x93\xfc\x97\xcd\x8f\x88\x97\x9d\x8cn\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n\x83L\x81[\x83{\x81[\x83h\x82\xe2\x83}\x83""E\x83X\x82\xf0\x8f\x88\x97\x9d\x82\xb5\x82\xc4\x82\xa2\x82\xe9\x83""A\x83v\x83\x8a\x83P\x81[\x83V\x83\x87\x83\x93\x82\xf0\x8fI\x97\xb9\x82\xb5\x82\xc4\x82\xa9\x82\xe7\x8d\xc4\x8e\xc0\x8ds\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2",
                            DK4_TITLE_STR,
                            MB_ICONEXCLAMATION);
                        g_DisplayManager.Present();
                    }
                    g_DInputManager.Release();
                }
                g_DisplayManager.Release();
            } while (bRestart);
        }
        g_Sound.Terminate();
    }

    SteamAPI_Shutdown();
    GetKtglWrapper()->Release();
    return 0;
}
