#include "stdafx.h"
#include "ConfigDK4HDDlg.h"
#include "launcher.h"

// The label tables of the dialog. s_DocFolderLabel has external linkage: the original's object holds it (0x7a81e8,
// between the launcher-version and the save-folder labels) although nothing refers to it, and under /Zc:inline
// the compiler emits an unreferenced table only if it has external linkage.
static LPCTSTR s_GameVerLabel[4] = {
    L"\u300e\u5927\u822a\u6d77\u6642\u4ee3IV with \u30d1\u30ef\u30fc\u30a2\u30c3\u30d7\u30ad\u30c3\u30c8 HD Version\u300f \u30d0\u30fc\u30b8\u30e7\u30f3",
    L"\u300e\u5927\u822a\u6d77\u6642\u4ee3\u2163 \u5a01\u529b\u52a0\u5f37\u7248 HD Version\u300f \u7248\u672c",
    L"\u300e\ub300\ud56d\ud574\uc2dc\ub300\u2163 with \ud30c\uc6cc\uc5c5\ud0a4\ud2b8 HD Version \u300f \ubc84\uc804",
    L"\u300e\u5927\u822a\u6d77\u65f6\u4ee3\u2163 \u5a01\u529b\u52a0\u5f3a\u7248\u5957\u88c5 HD Version\u300f \u7248\u672c",
};

static LPCTSTR s_LauncherVerLabel[4] = {
    L"\u30e9\u30f3\u30c1\u30e3\u30fc\u30d0\u30fc\u30b8\u30e7\u30f3",
    L"\u5feb\u6377\u5217\u7248\u672c",
    L"\ub7f0\ucc98 \ubc84\uc804",
    L"\u542f\u52a8\u5668\u7248\u672c",
};

LPCTSTR s_DocFolderLabel[4] = {
    L"\u30c9\u30ad\u30e5\u30e1\u30f3\u30c8\u30d5\u30a9\u30eb\u30c0",
    L"\u6587\u4ef6\u8cc7\u6599\u593e",
    L"Document",
    L"\u8d44\u6599\u6587\u4ef6\u5939",
};

static LPCTSTR s_SaveFolderLabel[4] = {
    L"\u30bb\u30fc\u30d6\u30c7\u30fc\u30bf\u30d5\u30a9\u30eb\u30c0",
    L"\u4fdd\u5b58\u8cc7\u6599\u593e",
    L"\uc800\uc7a5 \ub370\uc774\ud130",
    L"\u4fdd\u5b58\u6587\u4ef6\u5939",
};

static LPCTSTR s_SaveSubDir[4] = {
    L"\\KoeiTecmo\\DK4HD\\Savedata\\ja",
    L"\\KoeiTecmo\\DK4HD\\Savedata\\zh-TW",
    L"\\KoeiTecmo\\DK4HD\\Savedata\\ko",
    L"\\KoeiTecmo\\DK4HD\\Savedata\\zh-CN",
};

namespace
{

struct ST_RES_ENTRY
{
    int width;
    int height;
    int flag;
};

struct ST_DEFAULT_RES
{
    int width;
    int height;
};

struct ST_RADIO_GROUP
{
    int configId;
    int labelId;
    int btnIds[5];
};

struct ST_MONITOR_ENUM
{
    int count;
    std::vector<ST_MONITOR_INFO>* pVec;
};

static ST_RES_ENTRY s_ValidResTable[4] = {
    { 1920, 1080, 1 },
    { 1920, 1080, 0 },
    { 1280,  720, 1 },
    { 1280,  720, 0 },
};

static ST_RES_ENTRY s_EnumResTable[2] = {
    { 1920, 1080, 1 },
    { 1280,  720, 1 },
};

static const ST_DEFAULT_RES s_DefaultResTable[2] = {
    { 1920, 1080 },
    { 1280,  720 },
};

static const ST_RADIO_GROUP s_RadioGroups[7] = {
    {  1, 3059, { 3030, 3031, -1, -1, -1 } },
    { -1, 3052, { 3014,   -1, -1, -1, -1 } },
    {  4, 3054, { 3018, 3019, -1, -1, -1 } },
    {  5, 3055, { 3020, 3021, -1, -1, -1 } },
    { -1, 3075, {   -1,   -1, -1, -1, -1 } },
    { -1, 3076, {   -1,   -1, -1, -1, -1 } },
    { -1, 3110, { 3111,   -1, -1, -1, -1 } },
};

static LPCTSTR s_DlgTitle[4] = {
    L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 with \u30d1\u30ef\u30fc\u30a2\u30c3\u30d7\u30ad\u30c3\u30c8 HD Version \u8d77\u52d5\u74b0\u5883\u8a2d\u5b9a",
    L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 \u5a01\u529b\u52a0\u5f37\u9ad8\u6e05\u7248 \u555f\u52d5\u74b0\u5883\u8a2d\u5b9a",
    L"\ub300\ud56d\ud574\uc2dc\ub300\u2163 with \ud30c\uc6cc\uc5c5\ud0a4\ud2b8 HD Version \uae30\ub3d9\ud658\uacbd \uc124\uc815",
    L"\u5927\u822a\u6d77\u65f6\u4ee3\u2163 \u5a01\u529b\u52a0\u5f37\u9ad8\u6e05\u7248 \u542f\u52a8\u73af\u5883\u8bbe\u5b9a",
};

static int s_CtrlIds[14] = {
    1, 2, 3011, 3091, 3059, 3052, 3054, 3055, 3030, 3031, 3019, 3018, 3021, 3020
};

static LPCTSTR s_CtrlTexts[14][4] = {
    { L"\u6c7a\u5b9a", L"\u6c7a\u5b9a", L"\uacb0\uc815", L"\u786e\u5b9a" },
    { L"\u4e2d\u6b62", L"\u4e2d\u6b62", L"\uc911\uc9c0", L"\u53d6\u6d88" },
    { L"\u521d\u671f\u5316", L"\u521d\u59cb\u5316", L"\ucd08\uae30\ud654", L"\u521d\u59cb\u5316" },
    { L"\u8d77\u52d5\u8a00\u8a9e", L"\u555f\u52d5\u8a9e\u8a00", L"\uae30\ub3d9 \uc5b8\uc5b4", L"\u542f\u52a8\u8bed\u8a00" },
    { L"\u30a6\u30a3\u30f3\u30c9\u30a6\u30e2\u30fc\u30c9", L"\u756b\u9762\u6a21\u5f0f", L"\ucc3d \ubaa8\ub4dc", L"\u89c6\u7a97\u6a21\u5f0f" },
    { L"\u753b\u9762\u30b5\u30a4\u30ba", L"\u756b\u9762\u5927\u5c0f", L"\ud654\uba74 \ud06c\uae30", L"\u753b\u9762\u5927\u5c0f" },
    { L"\uff22\uff27\uff2d", L"\uff22\uff27\uff2d", L"BGM", L"\u80cc\u666f\u97f3\u4e50" },
    { L"\u52b9\u679c\u97f3", L"\u6548\u679c\u97f3", L"\ud6a8\uacfc\uc74c", L"\u97f3\u6548" },
    { L"\uff73\uff68\uff9d\uff84\uff9e\uff73", L"\u8996\u7a97", L"\ucc3d \ud654\uba74", L"\u89c6\u7a97" },
    { L"\uff8c\uff99\uff7d\uff78\uff98\uff70\uff9d", L"\u5168\u87a2\u5e55", L"\uc804\uccb4 \ud654\uba74", L"\u5168\u5c4f\u5e55" },
    { L"\u3042\u308a", L"\u6709", L"\uc788\uc74c", L"\u6709" },
    { L"\u306a\u3057", L"\u7121", L"\uc5c6\uc74c", L"\u65e0" },
    { L"\u3042\u308a", L"\u6709", L"\uc788\uc74c", L"\u6709" },
    { L"\u306a\u3057", L"\u7121", L"\uc5c6\uc74c", L"\u65e0" },
};

// FUNCTION: LAUNCHER 0x432130
static BOOL CheckDirect3DCaps(bool* pbShader2Fail, bool* pbVramFail, bool* pbShader3Fail)
{
    IDirect3D9* pD3D = Direct3DCreate9(D3D_SDK_VERSION);
    if (pD3D == NULL)
    {
        return FALSE;
    }

    D3DCAPS9 caps;
    pD3D->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &caps);
    UINT nMajor = D3DSHADER_VERSION_MAJOR(caps.PixelShaderVersion);
    *pbShader2Fail = (nMajor < 2);
    *pbShader3Fail = (nMajor < 3);

    {
        IDirect3DDevice9* pDevice = NULL;
        D3DPRESENT_PARAMETERS d3dpp;
        ZeroMemory(&d3dpp, sizeof(d3dpp));
        d3dpp.Windowed = TRUE;
        d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
        d3dpp.BackBufferFormat = D3DFMT_UNKNOWN;

        if (FAILED(pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
                                      GetApp()->GetMainWindow()->GetSafeHwnd(),
                                      D3DCREATE_MIXED_VERTEXPROCESSING, &d3dpp, &pDevice)))
        {
            if (FAILED(pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
                                          GetApp()->GetMainWindow()->GetSafeHwnd(),
                                          D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d3dpp, &pDevice)))
            {
                pD3D->Release();
                return FALSE;
            }
        }

        *pbVramFail = (pDevice->GetAvailableTextureMem() < 0x3200000);
        if (pDevice != NULL)
        {
            pDevice->Release();
        }
    }

    return TRUE;
}

// FUNCTION: LAUNCHER 0x432320
static LPCTSTR GetFileVersionStr(LPCTSTR lpszFileName, LPTSTR lpszOut)
{
    if (lpszOut == NULL)
    {
        return L"error";
    }

    DWORD dwHandle;
    DWORD dwSize = ::GetFileVersionInfoSize(lpszFileName, &dwHandle);
    if (dwSize != 0)
    {
        BYTE* pBuf = new BYTE[dwSize];
        if (::GetFileVersionInfo(lpszFileName, 0, dwSize, pBuf))
        {
            VS_FIXEDFILEINFO* pFixed;
            UINT uLen;
            if (::VerQueryValue(pBuf, L"\\", (LPVOID*)&pFixed, &uLen))
            {
                if (uLen != 0)
                {
                    _swprintf(lpszOut, L"%d.%d.%d.%d",
                              HIWORD(pFixed->dwFileVersionMS),
                              LOWORD(pFixed->dwFileVersionMS),
                              HIWORD(pFixed->dwFileVersionLS),
                              LOWORD(pFixed->dwFileVersionLS));
                }
            }
            else
            {
                _swprintf(lpszOut, L"error");
            }
        }
        else
        {
            _swprintf(lpszOut, L"error");
        }

        if (pBuf != NULL)
        {
            delete pBuf;
        }
    }
    else
    {
        _swprintf(lpszOut, L"error");
    }

    return lpszOut;
}

// FUNCTION: LAUNCHER 0x433480
static bool CompareDisplayMode(const ST_DISPLAY_MODE& a, const ST_DISPLAY_MODE& b)
{
    if (a.m_nWidth < b.m_nWidth)
    {
        return false;
    }
    if (a.m_nWidth <= b.m_nWidth)
    {
        if (a.m_nHeight < b.m_nHeight)
        {
            return false;
        }
        if (a.m_nHeight <= b.m_nHeight)
        {
            if (a.m_nRefresh > b.m_nRefresh)
            {
                return false;
            }
        }
    }
    return true;
}

} // namespace

static_assert(sizeof(CConfigDK4HDDlg) == 0x460, "CConfigDK4HDDlg size mismatch");

// FUNCTION: LAUNCHER 0x432300
IMPLEMENT_DYNAMIC(CConfigDK4HDDlg, CDialog)

// FUNCTION: LAUNCHER 0x4322f0
BEGIN_MESSAGE_MAP(CConfigDK4HDDlg, CDialog)
    ON_BN_CLICKED(IDOK, &CConfigDK4HDDlg::OnBnClickedOk)
    ON_BN_CLICKED(IDCANCEL, &CConfigDK4HDDlg::OnBnClickedCancel)
    ON_BN_CLICKED(3011, &CConfigDK4HDDlg::OnBnClickedDefault)
    ON_CBN_SELCHANGE(3014, &CConfigDK4HDDlg::OnCbnSelchangeResolution)
    ON_COMMAND_RANGE(3015, 3031, &CConfigDK4HDDlg::OnBnClickedRadio)
END_MESSAGE_MAP()

// FUNCTION: LAUNCHER 0x431610
CConfigDK4HDDlg::CConfigDK4HDDlg(CWnd* pParent)
    : CDialog(CConfigDK4HDDlg::IDD, pParent)
{
    m_vecDisplayMode.clear();
    m_hrCoInit = ::CoInitialize(NULL);
    CheckDirect3DCaps(&m_bShader2Fail, &m_bVramFail, &m_bShader3Fail);
    memset(m_szPad, 0, sizeof(m_szPad));
    m_pConfig = &g_OuterConfig;
    m_bWindowModeEnable = true;
    m_bFullScreenEnable = true;
    m_nLang = 0;
}

// FUNCTION: LAUNCHER 0x431820
CConfigDK4HDDlg::~CConfigDK4HDDlg()
{
    if (SUCCEEDED(m_hrCoInit))
    {
        ::CoUninitialize();
    }
}

namespace std
{
template<>
inline __declspec(noinline) void vector<ST_DISPLAY_MODE>::_Reserve(size_type _Count)
{
    if (_Unused_capacity() < _Count)
    {
        if (max_size() - size() < _Count)
        {
            _Xlen();
        }
        _Reallocate(_Grow_to(size() + _Count));
    }
}
} // namespace std

// FUNCTION: LAUNCHER 0x431c20
IDirect3D9* CConfigDK4HDDlg::EnumDisplayModes(std::vector<ST_DISPLAY_MODE>* pVecMode, UINT uAdapter,
                                              bool bWindowMode, bool bBorderless, DWORD* pErrFlags)
{
    pVecMode->clear();
    *pErrFlags = 0;

    IDirect3D9* pD3D = Direct3DCreate9(D3D_SDK_VERSION);
    if (pD3D == NULL)
    {
        *pErrFlags |= 1;
        return NULL;
    }

    if (bWindowMode)
    {
        int cxScreen = ::GetSystemMetrics(SM_CXSCREEN);
        int cyScreen = ::GetSystemMetrics(SM_CYSCREEN);
        int cxBorder = ::GetSystemMetrics(SM_CXFIXEDFRAME);
        int cyBorder = ::GetSystemMetrics(SM_CYFIXEDFRAME);

        for (UINT i = 0; i < 2; ++i)
        {
            if (cxScreen >= s_EnumResTable[i].width + cxBorder &&
                cyScreen >= s_EnumResTable[i].height + cyBorder)
            {
                ST_DISPLAY_MODE mode;
                mode.m_nWidth = s_EnumResTable[i].width;
                mode.m_nHeight = s_EnumResTable[i].height;
                mode.m_nBpp = 32;
                mode.m_nRefresh = 32;
                if (std::find(pVecMode->begin(), pVecMode->end(), mode) == pVecMode->end())
                {
                    pVecMode->push_back(mode);
                }
            }
        }

        HMONITOR hMonitor = pD3D->GetAdapterMonitor(uAdapter);
        MONITORINFO mi;
        mi.cbSize = sizeof(MONITORINFO);
        ::GetMonitorInfo(hMonitor, &mi);

        RECT* pRect = bBorderless ? &mi.rcMonitor : &mi.rcWork;
        for (UINT i = 0; i < 2; ++i)
        {
            if (s_DefaultResTable[i].width <= pRect->right - pRect->left &&
                s_DefaultResTable[i].height <= pRect->bottom - pRect->top)
            {
                bool bExists = false;
                for (int j = 0; j < (int)pVecMode->size(); ++j)
                {
                    if ((*pVecMode)[j].m_nWidth == s_DefaultResTable[i].width &&
                        (*pVecMode)[j].m_nHeight == s_DefaultResTable[i].height)
                    {
                        bExists = true;
                        break;
                    }
                }
                if (!bExists)
                {
                    ST_DISPLAY_MODE mode;
                    mode.m_nWidth = s_DefaultResTable[i].width;
                    mode.m_nHeight = s_DefaultResTable[i].height;
                    pVecMode->push_back(mode);
                }
            }
        }
    }
    else
    {
        int cxScreen = ::GetSystemMetrics(SM_CXSCREEN);
        int cyScreen = ::GetSystemMetrics(SM_CYSCREEN);
        if (cxScreen / 16 == cyScreen / 9)
        {
            int nCount = pD3D->GetAdapterModeCount(uAdapter, D3DFMT_X8R8G8B8);
            for (int i = 0; i < nCount; ++i)
            {
                D3DDISPLAYMODE d3ddm;
                if (pD3D->EnumAdapterModes(uAdapter, D3DFMT_X8R8G8B8, i, &d3ddm) != D3D_OK)
                {
                    *pErrFlags |= 0x1000;
                    return pD3D;
                }

                if ((int)d3ddm.Width / 16 == (int)d3ddm.Height / 9 &&
                    (int)d3ddm.Width <= cxScreen &&
                    (int)d3ddm.Height <= cyScreen)
                {
                    bool bFound = false;
                    for (UINT j = 0; j < 2; ++j)
                    {
                        if (s_EnumResTable[j].width == (int)d3ddm.Width &&
                            s_EnumResTable[j].height == (int)d3ddm.Height)
                        {
                            bFound = true;
                            break;
                        }
                    }

                    if (bFound)
                    {
                        ST_DISPLAY_MODE mode;
                        mode.m_nWidth = d3ddm.Width;
                        mode.m_nHeight = d3ddm.Height;
                        mode.m_nBpp = 32;
                        if (pD3D->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, d3ddm.Format,
                                                    0, D3DRTYPE_TEXTURE, D3DFMT_X8R8G8B8) == D3D_OK)
                        {
                            mode.m_nRefresh = 32;
                            if (std::find(pVecMode->begin(), pVecMode->end(), mode) == pVecMode->end())
                            {
                                pVecMode->push_back(mode);
                            }
                        }
                    }
                }
            }
        }
    }

    if (pVecMode->empty())
    {
        *pErrFlags |= 2;
    }

    return pD3D;
}

// FUNCTION: LAUNCHER 0x432020
void CConfigDK4HDDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

// FUNCTION: LAUNCHER 0x432420
void CConfigDK4HDDlg::UpdateRadioButtons()
{
    for (int i = 0; i < 7; ++i)
    {
        int nConfigId = s_RadioGroups[i].configId;
        if (nConfigId != -1)
        {
            int nVal = m_pConfig->GetInt(nConfigId);
            for (int j = 0; j < 5; ++j)
            {
                int nCtrlId = s_RadioGroups[i].btnIds[j];
                if (nCtrlId != -1)
                {
                    CButton* pBtn = (CButton*)GetDlgItem(nCtrlId);
                    if (j == nVal)
                    {
                        pBtn->SetCheck(BST_CHECKED);
                    }
                    else
                    {
                        pBtn->SetCheck(BST_UNCHECKED);
                    }

                    if (nCtrlId == 3030)
                    {
                        pBtn->EnableWindow(m_bWindowModeEnable);
                    }
                    else if (nCtrlId == 3031)
                    {
                        pBtn->EnableWindow(m_bFullScreenEnable);
                    }
                    else
                    {
                        pBtn->EnableWindow(TRUE);
                    }
                }
            }
        }
    }
}

// FUNCTION: LAUNCHER 0x432520
bool CConfigDK4HDDlg::UpdateDisplayModes()
{
    DWORD dwErr = 0;

    EnumDisplayModes(&m_vecDisplayMode, 0, true, false, &dwErr);
    if (dwErr & 2)
    {
        m_bWindowModeEnable = false;
        CButton* pBtn = (CButton*)GetDlgItem(3030);
        pBtn->SetCheck(BST_UNCHECKED);
        pBtn->EnableWindow(FALSE);
        ((CButton*)GetDlgItem(3031))->SetCheck(BST_CHECKED);
        m_pConfig->SetInt(1, 1);
    }

    EnumDisplayModes(&m_vecDisplayMode, 0, false, false, &dwErr);
    if (dwErr & 2)
    {
        m_bFullScreenEnable = false;
        CButton* pBtn = (CButton*)GetDlgItem(3031);
        pBtn->SetCheck(BST_UNCHECKED);
        pBtn->EnableWindow(FALSE);
        ((CButton*)GetDlgItem(3030))->SetCheck(BST_CHECKED);
        m_pConfig->SetInt(1, 0);
    }

    IDirect3D9* pD3D = EnumDisplayModes(&m_vecDisplayMode, 0, m_pConfig->GetInt(1) == 0, false, &dwErr);
    if (pD3D != NULL)
    {
        pD3D->Release();
    }

    if (!m_bWindowModeEnable && !m_bFullScreenEnable)
    {
        return false;
    }

    std::sort(m_vecDisplayMode.begin(), m_vecDisplayMode.end(), CompareDisplayMode);

    if (!UpdateResolutionCombo())
    {
        return false;
    }

    return true;
}

// FUNCTION: LAUNCHER 0x432710
bool CConfigDK4HDDlg::IsValidResolution(int nWidth, int nHeight)
{
    for (UINT i = 0; i < 4; ++i)
    {
        if (s_ValidResTable[i].width == nWidth && s_ValidResTable[i].height == nHeight)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: LAUNCHER 0x432750
BOOL CALLBACK CConfigDK4HDDlg::MonitorEnumProc(HMONITOR hMonitor, HDC /*hdcMonitor*/, LPRECT /*lprcMonitor*/, LPARAM dwData)
{
    ST_MONITOR_ENUM* pParam = (ST_MONITOR_ENUM*)dwData;
    std::vector<ST_MONITOR_INFO>* pVec = pParam->pVec;
    MONITORINFOEXW mi;
    mi.cbSize = sizeof(MONITORINFOEXW);
    ::GetMonitorInfoW(hMonitor, &mi);

    ST_MONITOR_INFO info;
    info.m_nIndex = pParam->count;
    wcscpy_s(info.m_szDevice, sizeof(info.m_szDevice), mi.szDevice);

    if (std::find(pVec->begin(), pVec->end(), info) == pVec->end())
    {
        pVec->push_back(info);
        pParam->count++;
    }

    return TRUE;
}

// FUNCTION: LAUNCHER 0x432810
void CConfigDK4HDDlg::OnBnClickedCancel()
{
    KillTimer(1);
    OnCancel();
}

// FUNCTION: LAUNCHER 0x432830
void CConfigDK4HDDlg::OnBnClickedDefault()
{
    m_pConfig->Init();
    UpdateRadioButtons();
    UpdateDisplayModes();
}

// FUNCTION: LAUNCHER 0x432860
void CConfigDK4HDDlg::OnBnClickedOk()
{
    KillTimer(1);
    SaveConfig();
    OnOK();
}

// FUNCTION: LAUNCHER 0x432890
void CConfigDK4HDDlg::OnBnClickedRadio(UINT nID)
{
    int nConfig = -1;
    int nVal = 0;
    if (nID >= 3030 && nID <= 3031)
    {
        nConfig = 1;
        nVal = nID - 3030;
    }
    else if (nID >= 3018 && nID <= 3019)
    {
        nConfig = 4;
        nVal = nID - 3018;
    }
    else if (nID >= 3020 && nID <= 3021)
    {
        nConfig = 5;
        nVal = nID - 3020;
    }

    if (nConfig != -1)
    {
        m_pConfig->SetInt(nConfig, nVal);
    }

    if (nID >= 3030 && nID <= 3031)
    {
        UpdateRadioButtons();
        UpdateDisplayModes();
    }
}

// FUNCTION: LAUNCHER 0x432930
void CConfigDK4HDDlg::OnCbnSelchangeResolution()
{
    CComboBox* pCombo = (CComboBox*)GetDlgItem(3014);
    int nSel = pCombo->GetCurSel();
    if (nSel >= 0 && nSel < (int)m_vecDisplayMode.size())
    {
        m_pConfig->SetInt(2, m_vecDisplayMode[nSel].m_nWidth);
        m_pConfig->SetInt(3, m_vecDisplayMode[nSel].m_nHeight);
    }
}

// FUNCTION: LAUNCHER 0x4329c0
BOOL CConfigDK4HDDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    SetWindowText(L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 with \u30d1\u30ef\u30fc\u30a2\u30c3\u30d7\u30ad\u30c3\u30c8 HD Version \u8d77\u52d5\u74b0\u5883\u8a2d\u5b9a");

    LOGFONT lf;
    ZeroMemory(&lf, sizeof(lf));
    lf.lfWeight = FW_BOLD;
    lf.lfHeight = 30;
    lf.lfCharSet = DEFAULT_CHARSET;
    m_font.CreateFontIndirect(&lf);

    LoadConfig();
    SetDefaultButtonText();
    UpdateRadioButtons();

    if (UpdateDisplayModes())
    {
        UpdateVersionAndSavePath();
        int nLang = 0;
        if (m_pConfig != NULL)
        {
            nLang = m_pConfig->GetInt(0);
            m_nLang = nLang;
        }
        UpdateLanguage(nLang);
    }

    return TRUE;
}

// FUNCTION: LAUNCHER 0x432b20
BOOL CConfigDK4HDDlg::LoadConfig()
{
    m_pConfig = &g_OuterConfig;
    if (!m_pConfig->Load())
    {
        m_pConfig->Init();
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: LAUNCHER 0x432b60
void CConfigDK4HDDlg::SetDefaultButtonText()
{
    CWnd* pWnd = GetDlgItem(IDOK);
    pWnd->SetWindowText(L"\u6c7a\u5b9a");
    pWnd = GetDlgItem(IDCANCEL);
    pWnd->SetWindowText(L"\u4e2d\u6b62");
    pWnd = GetDlgItem(3011);
    pWnd->SetWindowText(L"\u521d\u671f\u5316");
}

// FUNCTION: LAUNCHER 0x432bc0
void CConfigDK4HDDlg::UpdateLanguage(int nLang)
{
    if (nLang >= 4)
    {
        return;
    }

    SetWindowText(s_DlgTitle[nLang]);

    for (UINT i = 0; i < 14; ++i)
    {
        SetDlgItemText(s_CtrlIds[i], s_CtrlTexts[i][nLang]);
    }

    UpdateVersionAndSavePath();
}

// FUNCTION: LAUNCHER 0x432e00
bool CConfigDK4HDDlg::UpdateResolutionCombo()
{
    int nIndex = 0;
    CComboBox* pCombo = (CComboBox*)GetDlgItem(3014);
    pCombo->ResetContent();

    bool bFound = false;
    for (std::vector<ST_DISPLAY_MODE>::iterator it = m_vecDisplayMode.begin();
         it != m_vecDisplayMode.end(); ++it, ++nIndex)
    {
        int nWidth = it->m_nWidth;
        int nHeight = it->m_nHeight;
        CString str;
        str.Format(L"%dx%d", nWidth, nHeight);
        pCombo->AddString(str);

        if (nWidth == m_pConfig->GetInt(2) && nHeight == m_pConfig->GetInt(3))
        {
            pCombo->SetCurSel(nIndex);
            bFound = true;
        }
    }

    if (!bFound)
    {
        std::vector<ST_DISPLAY_MODE>::iterator it = m_vecDisplayMode.begin();
        m_pConfig->SetInt(2, it->m_nWidth);
        m_pConfig->SetInt(3, it->m_nHeight);
        pCombo->SetCurSel(0);
    }

    return true;
}

// FUNCTION: LAUNCHER 0x433000
bool CConfigDK4HDDlg::UpdateVersionAndSavePath()
{
    int nLang = 0;
    if (m_pConfig != NULL)
    {
        nLang = m_pConfig->GetInt(0);
    }

    TCHAR szText[256];
    TCHAR szVer[256];
    switch (nLang)
    {
    case 0:
        _swprintf(szText, L"%s %s", s_GameVerLabel[0], GetFileVersionStr(L"DK4HD_jp.exe", szVer));
        break;
    case 1:
        _swprintf(szText, L"%s %s", s_GameVerLabel[1], GetFileVersionStr(L"DK4HD_tc.exe", szVer));
        break;
    case 2:
        _swprintf(szText, L"%s %s", s_GameVerLabel[2], GetFileVersionStr(L"DK4HD_kr.exe", szVer));
        break;
    case 3:
        _swprintf(szText, L"%s %s", s_GameVerLabel[3], GetFileVersionStr(L"DK4HD_sc.exe", szVer));
        break;
    default:
        break;
    }

    SetDlgItemText(3075, szText);

    _swprintf(szText, L"%s %s", s_LauncherVerLabel[nLang], GetFileVersionStr(L"DK4HDLauncher.exe", szVer));
    SetDlgItemText(3076, szText);

    SetDlgItemText(3110, s_SaveFolderLabel[nLang]);

    TCHAR szPath[MAX_PATH];
    if (::SHGetFolderPath(m_hWnd, CSIDL_PERSONAL, NULL, SHGFP_TYPE_CURRENT, szPath) == S_OK)
    {
        wcsncat(szPath, s_SaveSubDir[nLang], sizeof(szPath));
        SetDlgItemText(3111, szPath);
    }

    return true;
}

// FUNCTION: LAUNCHER 0x4331f0
BOOL CConfigDK4HDDlg::SaveConfig()
{
    m_pConfig->Save();
    return TRUE;
}
