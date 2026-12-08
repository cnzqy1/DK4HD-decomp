#include "stdafx.h"
#include "DK4HDLauncherView.h"
#include "ConfigDK4HDDlg.h"
#include "launcher.h"

static_assert(sizeof(CDK4HDLauncherView) == 0x13d8, "CDK4HDLauncherView size mismatch");
static_assert(offsetof(CDK4HDLauncherApp, m_bMediaCenter) == 0xcc, "CDK4HDLauncherApp::m_bMediaCenter offset mismatch");

const int CDK4HDLauncherView::WINDOW_WIDTH = 733;
const int CDK4HDLauncherView::WINDOW_HEIGHT = 639;

namespace
{

static LPCTSTR s_ErrNotInstalled[4] = {
    L"\u300e\u5927\u822a\u6d77\u6642\u4ee3IV with \u30d1\u30ef\u30fc\u30a2\u30c3\u30d7\u30ad\u30c3\u30c8 HD Version\u300f\u306e\u8d77\u52d5\u306b\u5931\u6557\u3057\u307e\u3057\u305f\u3002\n\u30b2\u30fc\u30e0\u304c\u6b63\u3057\u304f\u30a4\u30f3\u30b9\u30c8\u30fc\u30eb\u3055\u308c\u3066\u3044\u306a\u3044\u53ef\u80fd\u6027\u304c\u3042\u308a\u307e\u3059\u3002\n\u30a2\u30f3\u30a4\u30f3\u30b9\u30c8\u30fc\u30eb\u3057\u3066\u3001\u518d\u5ea6\u30a4\u30f3\u30b9\u30c8\u30fc\u30eb\u3092\u884c\u306a\u3063\u3066\u304f\u3060\u3055\u3044\u3002",
    L"\u300e\u5927\u822a\u6d77\u6642\u4ee3\u2163 \u5a01\u529b\u52a0\u5f37\u7248 HD Version\u300f\u555f\u52d5\u5931\u6557\u3002\n\u904a\u6232\u53ef\u80fd\u672a\u6b63\u78ba\u5b89\u88dd\u3002\n\u8acb\u79fb\u9664\u5f8c\u518d\u91cd\u65b0\u5b89\u88dd\u3002",
    L"\u300e\ub300\ud56d\ud574\uc2dc\ub300\u2163 with \ud30c\uc6cc\uc5c5\ud0a4\ud2b8 HD Version\u300f\uc744 \uc2e4\ud589\ud560 \uc218 \uc5c6\uc2b5\ub2c8\ub2e4.\n\uac8c\uc784\uc774 \uc815\uc0c1\uc801\uc73c\ub85c \uc124\uce58\ub418\uc9c0 \uc54a\uc558\uc744 \uac00\ub2a5\uc131\uc774 \ub192\uc2b5\ub2c8\ub2e4.\n\uac8c\uc784\uc744 \uc0ad\uc81c \ud6c4, \ub2e4\uc2dc \uc124\uce58\ub97c \ud574 \uc8fc\uc2ed\uc2dc\uc624.",
    L"\u65e0\u6cd5\u6b63\u5e38\u542f\u52a8\u300a\u5927\u822a\u6d77\u65f6\u4ee3\u2163 \u5a01\u529b\u52a0\u5f3a\u7248\u5957\u88c5 HD Version\u300b\u3002\n\u539f\u56e0\u53ef\u80fd\u4e3a\u6ca1\u6709\u6b63\u5e38\u5b89\u88c5\n\u8bf7\u5378\u8f7d\u6e38\u620f\u540e\u91cd\u65b0\u5b89\u88c5\u3002",
};

static LPCTSTR s_ErrCannotStart[4] = {
    L"\u300e\u5927\u822a\u6d77\u6642\u4ee3IV with \u30d1\u30ef\u30fc\u30a2\u30c3\u30d7\u30ad\u30c3\u30c8 HD Version\u300f\u3092\u958b\u59cb\u3067\u304d\u307e\u305b\u3093\u3002\n\u4ed6\u306e\u30a2\u30d7\u30ea\u30b1\u30fc\u30b7\u30e7\u30f3\u3092\u7d42\u4e86\u3059\u308b\u304b\u3001Windows\u3092\u518d\u8d77\u52d5\u3057\u3066\u304b\u3089\u3001\u3082\u3046\u4e00\u5ea6\u30b2\u30fc\u30e0\u3092\u8d77\u52d5\u3057\u3066\u304f\u3060\u3055\u3044\u3002",
    L"\u7121\u6cd5\u958b\u59cb\u300e\u5927\u822a\u6d77\u6642\u4ee3\u2163 \u5a01\u529b\u52a0\u5f37\u7248 HD Version\u300f\u3002\n\u8acb\u7d50\u675f\u5176\u4ed6\u61c9\u7528\u7a0b\u5f0f\uff0c\u6216\u91cd\u65b0\u555f\u52d5Windows\u5f8c\uff0c\u518d\u555f\u52d5\u904a\u6232\u3002",
    L"\u300e\ub300\ud56d\ud574\uc2dc\ub300\u2163 with \ud30c\uc6cc\uc5c5\ud0a4\ud2b8 HD Version\u300f\uc744 \uc2e4\ud589\ud560 \uc218 \uc5c6\uc2b5\ub2c8\ub2e4.\n\ub2e4\ub978 \ud504\ub85c\uadf8\ub7a8\uc744 \uc885\ub8cc\ud558\uac70\ub098, Windows\ub97c \uc7ac\uc2dc\uc791 \ud6c4 \uac8c\uc784\uc744 \ub2e4\uc2dc \uc2e4\ud589\ud574 \uc8fc\uc2ed\uc2dc\uc624.",
    L"\u65e0\u6cd5\u5f00\u59cb\u300a\u5927\u822a\u6d77\u65f6\u4ee3\u2163 \u5a01\u529b\u52a0\u5f3a\u7248\u5957\u88c5 HD Version\u300b\u3002\n\u8bf7\u5173\u95ed\u5176\u4ed6\u8fd0\u884c\u4e2d\u7684\u8f6f\u4ef6\u6216\u91cd\u542f\u89c6\u7a97\u540e\u518d\u6b21\u542f\u52a8\u6e38\u620f\u3002",
};

static LPCTSTR s_TitleOnConfig[4] = {
    L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 with \u30d1\u30ef\u30fc\u30a2\u30c3\u30d7\u30ad\u30c3\u30c8 HD Version",
    L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 \u5a01\u529b\u52a0\u5f37\u7248 HD Version",
    L"\ub300\ud56d\ud574\uc2dc\ub300\u2163 with \ud30c\uc6cc\uc5c5\ud0a4\ud2b8 HD Version",
    L"\u5927\u822a\u6d77\u65f6\u4ee3\u2163 \u5a01\u529b\u52a0\u5f3a\u7248\u5957\u88c5 HD Version",
};

static LPCTSTR s_ManualUrl[4] = {
    L"https://www.gamecity.ne.jp/manual/dk4HeN38/jp/",
    L"https://www.gamecity.com.tw/manual/d4wpkHD/",
    L"https://www.gamecity.ne.jp/manual/dk4HeN38/kr/",
    L"https://www.gamecity.com.tw/manual/d4wpkHD/sc/",
};

static UINT s_BackBmpIds[4] = {
    141, 142, 143, 145
};

static LPCTSTR s_TitleOnLang[4] = {
    L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 with \u30d1\u30ef\u30fc\u30a2\u30c3\u30d7\u30ad\u30c3\u30c8 HD Version",
    L"\u5927\u822a\u6d77\u6642\u4ee3\u2163 \u5a01\u529b\u52a0\u5f37\u7248 HD Version",
    L"\ub300\ud56d\ud574\uc2dc\ub300\u2163 with \ud30c\uc6cc\uc5c5\ud0a4\ud2b8 HD Version",
    L"\u5927\u822a\u6d77\u65f6\u4ee3\u2163 \u5a01\u529b\u52a0\u5f3a\u7248\u5957\u88c5 HD Version",
};

static LPCTSTR s_LangNames[4] = {
    L"\u65e5\u672c\u8a9e",
    L"\u7e41\u9ad4\u4e2d\u6587",
    L"\ud55c\uad6d\uc5b4",
    L"\u7b80\u4f53\u4e2d\u6587",
};

static const TCHAR s_UrlSupportJP[] = L"http://www.gamecity.ne.jp/support/";
static const TCHAR s_UrlSupportTC[] = L"http://www.gamecity.com.tw/html/support/index.html";
static const TCHAR s_UrlSupportKR[] = L"http://digital-touch.co.kr/sub/sub_04_02.php";
static const TCHAR s_UrlSupportSC[] = L"http://www.gamecity.com.tw/html/support/index.html";

static const TCHAR s_UrlOfficialJP[] = L"https://www.gamecity.ne.jp/d4/hd/";
static const TCHAR s_UrlOfficialTC[] = L"https://www.gamecity.com.tw/d4/hd/";
static const TCHAR s_UrlOfficialKR[] = L"https://www.gamecity.ne.jp/d4/hd/kr/";
static const TCHAR s_UrlOfficialSC[] = L"https://www.gamecity.com.tw/d4/hd/";

} // namespace

// FUNCTION: LAUNCHER 0x435750
IMPLEMENT_DYNCREATE(CDK4HDLauncherView, CBaseView)

// FUNCTION: LAUNCHER 0x435800
BEGIN_MESSAGE_MAP(CDK4HDLauncherView, CBaseView)
    ON_CBN_SELCHANGE(3090, &CDK4HDLauncherView::OnCbnSelchangeLang)
    ON_BN_CLICKED(1019, &CDK4HDLauncherView::OnBnClickedGameStart)
    ON_BN_CLICKED(1109, &CDK4HDLauncherView::OnBnClickedGameStart)
    ON_BN_CLICKED(1209, &CDK4HDLauncherView::OnBnClickedGameStart)
    ON_BN_CLICKED(1409, &CDK4HDLauncherView::OnBnClickedGameStart)
    ON_BN_CLICKED(1020, &CDK4HDLauncherView::OnBnClickedWebManual)
    ON_BN_CLICKED(1110, &CDK4HDLauncherView::OnBnClickedWebManual)
    ON_BN_CLICKED(1210, &CDK4HDLauncherView::OnBnClickedWebManual)
    ON_BN_CLICKED(1410, &CDK4HDLauncherView::OnBnClickedWebManual)
    ON_BN_CLICKED(1004, &CDK4HDLauncherView::OnBnClickedConfig)
    ON_BN_CLICKED(1104, &CDK4HDLauncherView::OnBnClickedConfig)
    ON_BN_CLICKED(1204, &CDK4HDLauncherView::OnBnClickedConfig)
    ON_BN_CLICKED(1404, &CDK4HDLauncherView::OnBnClickedConfig)
    ON_BN_CLICKED(1006, &CDK4HDLauncherView::OnBnClickedSupport)
    ON_BN_CLICKED(1106, &CDK4HDLauncherView::OnBnClickedSupport)
    ON_BN_CLICKED(1206, &CDK4HDLauncherView::OnBnClickedSupport)
    ON_BN_CLICKED(1406, &CDK4HDLauncherView::OnBnClickedSupport)
    ON_BN_CLICKED(1001, &CDK4HDLauncherView::OnBnClickedGameStart)
    ON_BN_CLICKED(1101, &CDK4HDLauncherView::OnBnClickedGameStart)
    ON_BN_CLICKED(1201, &CDK4HDLauncherView::OnBnClickedGameStart)
    ON_BN_CLICKED(1401, &CDK4HDLauncherView::OnBnClickedGameStart)
    ON_BN_CLICKED(1005, &CDK4HDLauncherView::OnBnClickedWebManual)
    ON_BN_CLICKED(1105, &CDK4HDLauncherView::OnBnClickedWebManual)
    ON_BN_CLICKED(1205, &CDK4HDLauncherView::OnBnClickedWebManual)
    ON_BN_CLICKED(1405, &CDK4HDLauncherView::OnBnClickedWebManual)
    ON_BN_CLICKED(1002, &CDK4HDLauncherView::OnBnClickedReadMe)
    ON_BN_CLICKED(1102, &CDK4HDLauncherView::OnBnClickedReadMe)
    ON_BN_CLICKED(1202, &CDK4HDLauncherView::OnBnClickedReadMe)
    ON_BN_CLICKED(1402, &CDK4HDLauncherView::OnBnClickedReadMe)
    ON_BN_CLICKED(1024, &CDK4HDLauncherView::OnBnClickedOfficialSite)
    ON_BN_CLICKED(1124, &CDK4HDLauncherView::OnBnClickedOfficialSite)
    ON_BN_CLICKED(1224, &CDK4HDLauncherView::OnBnClickedOfficialSite)
    ON_BN_CLICKED(1424, &CDK4HDLauncherView::OnBnClickedOfficialSite)
    ON_BN_CLICKED(1009, &CDK4HDLauncherView::OnBnClickedEnquete)
    ON_BN_CLICKED(1010, &CDK4HDLauncherView::OnBnClickedMyGC)
    ON_BN_CLICKED(1011, &CDK4HDLauncherView::OnBnClicked30th)
    ON_BN_CLICKED(1012, &CDK4HDLauncherView::OnBnClickedClose)
    ON_BN_CLICKED(32779, &CDK4HDLauncherView::OnBnClickedExitMenu)
    ON_WM_LBUTTONDOWN()
    ON_WM_MOUSEMOVE()
    ON_WM_LBUTTONUP()
    ON_WM_CANCELMODE()
    ON_WM_CAPTURECHANGED()
    ON_WM_ERASEBKGND()
    ON_WM_CTLCOLOR()
    ON_WM_SHOWWINDOW()
    ON_BN_CLICKED(3081, &CDK4HDLauncherView::OnBnClickedDummy3081)
END_MESSAGE_MAP()

// FUNCTION: LAUNCHER 0x4352d0
CDK4HDLauncherView::CDK4HDLauncherView()
    : m_ptDrag(0, 0)
{
    m_nLang = 0;
    m_bExecuting = FALSE;
    m_pConfig = &g_OuterConfig;
    m_vecLang.clear();
}

// FUNCTION: LAUNCHER 0x435540
CDK4HDLauncherView::~CDK4HDLauncherView()
{
}

// FUNCTION: LAUNCHER 0x4357d0
void CDK4HDLauncherView::DoDataExchange(CDataExchange* pDX)
{
    CBaseView::DoDataExchange(pDX);
    DDX_Control(pDX, 3084, m_staticVersion);
}

// FUNCTION: LAUNCHER 0x435810
UINT CDK4HDLauncherView::GetDialogID() const
{
    return 131;
}

// FUNCTION: LAUNCHER 0x435840
void CDK4HDLauncherView::OnBnClickedExitMenu()
{
    AfxGetMainWnd()->PostMessage(WM_COMMAND, ID_APP_EXIT, 0);
}

// FUNCTION: LAUNCHER 0x435880
void CDK4HDLauncherView::OnBnClickedDummy3081()
{
}

// FUNCTION: LAUNCHER 0x435890
void CDK4HDLauncherView::OnBnClicked30th()
{
    if (m_nLang == 0)
    {
        GetApp()->OpenFileOrURL(L"http://www.gamecity.ne.jp/daikoukaijidai30th/");
    }
}

// FUNCTION: LAUNCHER 0x4358b0
void CDK4HDLauncherView::OnBnClickedConfig()
{
    CConfigDK4HDDlg dlg;
    dlg.DoModal();

    int nOldLang = m_nLang;
    if (g_OuterConfig.Load())
    {
        m_nLang = g_OuterConfig.GetInt(0);
    }

    if (m_nLang != nOldLang)
    {
        GetApp()->GetMainWindow()->SetWindowText(s_TitleOnConfig[m_nLang]);
        LoadBackBitmaps();
        g_pBgBitmap = &m_bmpBack[m_nLang];
        {
            CDC* pDC = GetDC();
            CDC memDC;
            memDC.CreateCompatibleDC(pDC);
            memDC.SelectObject(g_pBgBitmap);
            pDC->BitBlt(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, &memDC, 0, 0, SRCCOPY);
        }
        SetupControls();
        UpdateButtonVisibility();
        RedrawWindow();
    }
}

// FUNCTION: LAUNCHER 0x435aa0
void CDK4HDLauncherView::OnBnClickedSupport()
{
    if (GetApp()->ExecSysView(NULL) != 0)
    {
        switch (m_nLang)
        {
        case 0:
            GetApp()->OpenFileOrURL(s_UrlSupportJP);
            break;
        case 1:
            GetApp()->OpenFileOrURL(s_UrlSupportTC);
            break;
        case 2:
            GetApp()->OpenFileOrURL(s_UrlSupportKR);
            break;
        case 3:
            GetApp()->OpenFileOrURL(s_UrlSupportSC);
            break;
        }
    }
}

// FUNCTION: LAUNCHER 0x435b50
void CDK4HDLauncherView::OnBnClickedGameStart()
{
    if (m_bExecuting)
    {
        return;
    }

    m_bExecuting = TRUE;
    int nRet;
    if (GetApp()->IsMediaCenter())
    {
        nRet = GetApp()->ExecGame(L"-m");
    }
    else
    {
        nRet = GetApp()->ExecGame(NULL);
    }

    switch (nRet)
    {
    case 0:
        AfxGetMainWnd()->PostMessage(WM_COMMAND, ID_APP_EXIT, 0);
        break;
    case 1:
        AfxMessageBox(s_ErrNotInstalled[m_nLang], MB_ICONEXCLAMATION);
        m_bExecuting = FALSE;
        break;
    case 2:
        AfxMessageBox(s_ErrCannotStart[m_nLang], MB_ICONEXCLAMATION);
        m_bExecuting = FALSE;
        break;
    }
}

// FUNCTION: LAUNCHER 0x435c40
void CDK4HDLauncherView::OnBnClickedWebManual()
{
    if ((UINT)m_nLang < 4)
    {
        GetApp()->OpenFileOrURL(s_ManualUrl[m_nLang]);
    }
}

// FUNCTION: LAUNCHER 0x435c80
void CDK4HDLauncherView::OnBnClickedReadMe()
{
    switch (m_nLang)
    {
    case 0:
        GetApp()->OpenFileOrURL(L"ReadMe_JP.txt");
        break;
    case 1:
        GetApp()->OpenFileOrURL(L"ReadMe_TC.txt");
        break;
    case 2:
        GetApp()->OpenFileOrURL(L"ReadMe_KR.txt");
        break;
    case 3:
        GetApp()->OpenFileOrURL(L"ReadMe_SC.txt");
        break;
    }
}

// FUNCTION: LAUNCHER 0x435d10
void CDK4HDLauncherView::OnBnClickedEnquete()
{
    if (m_nLang == 0)
    {
        GetApp()->OpenFileOrURL(L"http://www.gamecity.ne.jp/member/steam/enquete.htm");
    }
}

// FUNCTION: LAUNCHER 0x435d30
void CDK4HDLauncherView::OnBnClickedClose()
{
    if (!m_bExecuting)
    {
        m_bExecuting = TRUE;
        AfxGetMainWnd()->PostMessage(WM_COMMAND, ID_APP_EXIT, 0);
    }

    if (GetApp()->IsMediaCenter())
    {
        LaunchMediaCenter();
    }
}

// FUNCTION: LAUNCHER 0x435da0
void CDK4HDLauncherView::OnBnClickedMyGC()
{
    if (m_nLang == 0)
    {
        GetApp()->OpenFileOrURL(L"https://my.gamecity.ne.jp/appmygc/MyGCLogin");
    }
}

// FUNCTION: LAUNCHER 0x435dc0
void CDK4HDLauncherView::OnBnClickedOfficialSite()
{
    switch (m_nLang)
    {
    case 0:
        GetApp()->OpenFileOrURL(s_UrlOfficialJP);
        break;
    case 2:
        GetApp()->OpenFileOrURL(s_UrlOfficialKR);
        break;
    case 1:
        GetApp()->OpenFileOrURL(s_UrlOfficialTC);
        break;
    case 3:
        GetApp()->OpenFileOrURL(s_UrlOfficialSC);
        break;
    }
}

// FUNCTION: LAUNCHER 0x435e50
void CDK4HDLauncherView::OnCancel()
{
    AfxGetMainWnd()->PostMessage(WM_COMMAND, ID_APP_EXIT, 0);
}

// FUNCTION: LAUNCHER 0x435e90
void CDK4HDLauncherView::OnCancelMode()
{
    CBaseView::OnCancelMode();
    m_bDragging = FALSE;
}

// FUNCTION: LAUNCHER 0x435eb0
void CDK4HDLauncherView::OnCaptureChanged(CWnd* pWnd)
{
    CBaseView::OnCaptureChanged(pWnd);
    if (m_bDragging && pWnd != this)
    {
        m_bDragging = FALSE;
    }
}

// FUNCTION: LAUNCHER 0x435ef0
void CDK4HDLauncherView::OnCbnSelchangeLang()
{
    CComboBox* pCombo = (CComboBox*)GetDlgItem(3090);
    int nSel = pCombo->GetCurSel();
    if (nSel < 0 || nSel >= (int)m_vecLang.size())
    {
        return;
    }

    if (m_nLang != nSel)
    {
        m_pConfig->SetInt(0, nSel);
        m_pConfig->Save();
        m_nLang = nSel;

        GetApp()->GetMainWindow()->SetWindowText(s_TitleOnLang[nSel]);
        LoadBackBitmaps();
        g_pBgBitmap = &m_bmpBack[m_nLang];
        {
            CDC* pDC = GetDC();
            CDC memDC;
            memDC.CreateCompatibleDC(pDC);
            memDC.SelectObject(g_pBgBitmap);
            pDC->BitBlt(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, &memDC, 0, 0, SRCCOPY);
        }
        SetupControls();
        UpdateButtonVisibility();
        RedrawWindow();
    }
}

// FUNCTION: LAUNCHER 0x4360d0
HBRUSH CDK4HDLauncherView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    if (nCtlColor == CTLCOLOR_STATIC)
    {
        pDC->SetBkMode(TRANSPARENT);
        pDC->SetTextColor(RGB(255, 255, 255));
        return (HBRUSH)::GetStockObject(NULL_BRUSH);
    }
    return CBaseView::OnCtlColor(pDC, pWnd, nCtlColor);
}

// FUNCTION: LAUNCHER 0x436120
BOOL CDK4HDLauncherView::OnEraseBkgnd(CDC* pDC)
{
    BOOL bRet = TRUE;
    CDC memDC;
    int nLang = m_nLang;
    if (m_bmpBack[nLang].GetSafeHandle() != NULL && memDC.CreateCompatibleDC(pDC))
    {
        CRect rcClient(0, 0, 0, 0);
        GetClientRect(&rcClient);
        BITMAP bm;
        m_bmpBack[nLang].GetBitmap(&bm);
        CBitmap* pOldBmp = memDC.SelectObject(&m_bmpBack[nLang]);
        pDC->BitBlt(0, 0,
            (rcClient.Width() < bm.bmWidth) ? rcClient.Width() : bm.bmWidth,
            (rcClient.Height() < bm.bmHeight) ? rcClient.Height() : bm.bmHeight,
            &memDC, 0, 0, SRCCOPY);
        memDC.SelectObject(pOldBmp);
    }
    else
    {
        bRet = CBaseView::OnEraseBkgnd(pDC);
    }
    return bRet;
}

// FUNCTION: LAUNCHER 0x4362d0
void CDK4HDLauncherView::OnInitView()
{
    CBaseView::OnInitView();
    LoadBackBitmaps();

    if (g_OuterConfig.Load())
    {
        m_nLang = g_OuterConfig.GetInt(0);
    }

    CRect rc(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    ::AdjustWindowRectEx(&rc, GetStyle(), FALSE, GetExStyle());

    int cx = ::GetSystemMetrics(SM_CXSCREEN);
    int cy = ::GetSystemMetrics(SM_CYSCREEN);
    MoveWindow((cx - WINDOW_WIDTH) / 2, (cy - WINDOW_HEIGHT) / 2, WINDOW_WIDTH, WINDOW_HEIGHT, TRUE);

    LOGFONT lf;
    ZeroMemory(&lf, sizeof(lf));
    lf.lfHeight = -12;
    lf.lfWeight = FW_NORMAL;
    lf.lfCharSet = DEFAULT_CHARSET;
    ::LoadString(AfxGetResourceHandle(), 7000, lf.lfFaceName, sizeof(lf.lfFaceName));

    if (m_font.CreateFontIndirect(&lf))
    {
        m_staticVersion.SetFont(&m_font, TRUE);
    }

    SetupControls();
    UpdateButtonEnable();
    UpdateButtonVisibility();
    UpdateLangCombo();
}

// FUNCTION: LAUNCHER 0x436470
void CDK4HDLauncherView::OnLButtonDown(UINT nFlags, CPoint point)
{
    if (!m_bDragging)
    {
        m_bDragging = TRUE;
        m_ptDrag = point;
        SetCapture();
        return;
    }
    CBaseView::OnLButtonDown(nFlags, point);
}

// FUNCTION: LAUNCHER 0x4364d0
void CDK4HDLauncherView::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_bDragging)
    {
        m_bDragging = FALSE;
        ::ReleaseCapture();
        return;
    }
    CBaseView::OnLButtonUp(nFlags, point);
}

// FUNCTION: LAUNCHER 0x436500
void CDK4HDLauncherView::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_bDragging)
    {
        if (GetCapture() == this)
        {
            CPoint pt = point;
            ClientToScreen(&pt);
            pt -= m_ptDrag;

            CRect rcClient(0, 0, 0, 0);
            CRect rcMain(0, 0, 0, 0);
            GetClientRect(&rcClient);
            ClientToScreen(&rcClient);
            AfxGetMainWnd()->GetWindowRect(&rcMain);
            AfxGetMainWnd()->SetWindowPos(NULL,
                rcMain.left + (pt.x - rcClient.left),
                rcMain.top + (pt.y - rcClient.top),
                0, 0, SWP_NOSIZE | SWP_NOZORDER);
            return;
        }
        m_bDragging = FALSE;
    }
    CBaseView::OnMouseMove(nFlags, point);
}

// FUNCTION: LAUNCHER 0x436650
void CDK4HDLauncherView::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CBaseView::OnShowWindow(bShow, nStatus);
    ::SetFocus(NULL);
}

// FUNCTION: LAUNCHER 0x436670
BOOL CDK4HDLauncherView::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CBaseView::PreCreateWindow(cs))
    {
        return FALSE;
    }
    cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
    cs.style = WS_SYSMENU;
    return TRUE;
}

// FUNCTION: LAUNCHER 0x4366b0
bool CDK4HDLauncherView::LaunchMediaCenter()
{
    if (::GetSystemMetrics(SM_MEDIACENTER) == 0)
    {
        return false;
    }

    TCHAR szPath[MAX_PATH];
    if (::ExpandEnvironmentStrings(L"%SystemRoot%\\ehome\\ehshell.exe", szPath, MAX_PATH) == 0)
    {
        return false;
    }

    if (::GetFileAttributes(szPath) == INVALID_FILE_ATTRIBUTES)
    {
        return false;
    }

    return ((int)::ShellExecute(NULL, L"open", szPath, NULL, NULL, SW_SHOWNORMAL) > 32);
}

// FUNCTION: LAUNCHER 0x436760
void CDK4HDLauncherView::UpdateButtonEnable()
{
    BOOL bInstalled = GetApp()->IsGameInstalled();
    for (int i = 0; i < 4; ++i)
    {
        m_btnGameStart[i].EnableWindow(bInstalled);
        m_btnReadMe[i].EnableWindow(bInstalled);
        m_btnConfig[i].EnableWindow(bInstalled);
        m_btnWebManual[i].EnableWindow(bInstalled);
        m_btnSupport[i].EnableWindow(TRUE);
        m_btnOfficialSite[i].EnableWindow(TRUE);
    }
    m_btnEnquete.EnableWindow(TRUE);
    m_btnMyGC.EnableWindow(TRUE);
    m_btn30th.EnableWindow(TRUE);
    m_btnClose.EnableWindow(TRUE);
}

// FUNCTION: LAUNCHER 0x436840
void CDK4HDLauncherView::LoadBackBitmaps()
{
    for (int i = 0; i < 4; ++i)
    {
        m_bmpBack[i].DeleteObject();
    }
    for (UINT i = 0; i < 4; ++i)
    {
        m_bmpBack[i].LoadBitmap(s_BackBmpIds[i]);
    }
    g_pBgBitmap = &m_bmpBack[m_nLang];
}

// FUNCTION: LAUNCHER 0x4368e0
void CDK4HDLauncherView::SetupControls()
{
    m_btnGameStart[0].AutoLoad(1001, this);
    m_btnGameStart[1].AutoLoad(1101, this);
    m_btnGameStart[2].AutoLoad(1201, this);
    m_btnGameStart[3].AutoLoad(1401, this);

    m_btnReadMe[0].AutoLoad(1002, this);
    m_btnReadMe[1].AutoLoad(1102, this);
    m_btnReadMe[2].AutoLoad(1202, this);
    m_btnReadMe[3].AutoLoad(1402, this);

    m_btnConfig[0].AutoLoad(1004, this);
    m_btnConfig[1].AutoLoad(1104, this);
    m_btnConfig[2].AutoLoad(1204, this);
    m_btnConfig[3].AutoLoad(1404, this);

    m_btnWebManual[0].AutoLoad(1005, this);
    m_btnWebManual[1].AutoLoad(1105, this);
    m_btnWebManual[2].AutoLoad(1205, this);
    m_btnWebManual[3].AutoLoad(1405, this);

    m_btnSupport[0].AutoLoad(1006, this);
    m_btnSupport[1].AutoLoad(1106, this);
    m_btnSupport[2].AutoLoad(1206, this);
    m_btnSupport[3].AutoLoad(1406, this);

    m_btnEnquete.AutoLoad(1009, this);
    m_btnMyGC.AutoLoad(1010, this);
    m_btn30th.AutoLoad(1011, this);
    m_btnClose.AutoLoad(1012, this);

    m_btnOfficialSite[0].AutoLoad(1024, this);
    m_btnOfficialSite[1].AutoLoad(1124, this);
    m_btnOfficialSite[2].AutoLoad(1224, this);
    m_btnOfficialSite[3].AutoLoad(1424, this);

    for (int i = 0; i < 4; ++i)
    {
        m_btnGameStart[i].SetWindowPos(NULL, 494, 168, 232, 100, SWP_NOZORDER);
        m_btnReadMe[i].SetWindowPos(NULL, 494, 284, 232, 40, SWP_NOZORDER);
        m_btnConfig[i].SetWindowPos(NULL, 494, 336, 232, 40, SWP_NOZORDER);
        m_btnWebManual[i].SetWindowPos(NULL, 494, 388, 232, 40, SWP_NOZORDER);
        m_btnSupport[i].SetWindowPos(NULL, 494, 440, 232, 40, SWP_NOZORDER);
        m_btnOfficialSite[i].SetWindowPos(NULL, 494, 492, 232, 40, SWP_NOZORDER);
    }

    m_btnEnquete.SetWindowPos(NULL, 45, 560, 202, 46, SWP_NOZORDER);
    m_btnMyGC.SetWindowPos(NULL, 264, 560, 202, 46, SWP_NOZORDER);
    m_btn30th.SetWindowPos(NULL, 485, 560, 202, 46, SWP_NOZORDER);
    m_btnClose.SetWindowPos(NULL, 708, 13, 18, 18, SWP_NOZORDER);
    m_staticVersion.SetWindowPos(NULL, 131, 382, 48, 15, SWP_NOZORDER);
}

// FUNCTION: LAUNCHER 0x436d10
void CDK4HDLauncherView::UpdateButtonVisibility()
{
    for (UINT i = 0; i < 4; ++i)
    {
        m_btnGameStart[i].ShowWindow(i == (UINT)m_nLang);
        m_btnReadMe[i].ShowWindow(i == (UINT)m_nLang);
        m_btnConfig[i].ShowWindow(i == (UINT)m_nLang);
        m_btnWebManual[i].ShowWindow(i == (UINT)m_nLang);
        m_btnSupport[i].ShowWindow(i == (UINT)m_nLang);
        m_btnOfficialSite[i].ShowWindow(i == (UINT)m_nLang && CDK4HDLauncherApp::IsOfficialSiteEnabled());
    }

    m_btnClose.ShowWindow(SW_SHOWNORMAL);

    if (m_nLang != 0)
    {
        m_btnEnquete.ShowWindow(SW_HIDE);
        m_btnMyGC.ShowWindow(SW_HIDE);
        m_btn30th.ShowWindow(SW_HIDE);
    }
    else
    {
        m_btnEnquete.ShowWindow(SW_SHOWNORMAL);
        m_btnMyGC.ShowWindow(SW_SHOWNORMAL);
        m_btn30th.ShowWindow(SW_SHOWNORMAL);
    }
}

// FUNCTION: LAUNCHER 0x436e80
bool CDK4HDLauncherView::UpdateLangCombo()
{
    m_vecLang.clear();
    int nLang = m_pConfig->GetInt(0);

    CComboBox* pCombo = (CComboBox*)GetDlgItem(3090);
    pCombo->SetWindowPos(NULL, 496, 12, 208, 146, SWP_NOZORDER);
    pCombo->ShowWindow(SW_SHOWNORMAL);

    m_nLang = nLang;
    pCombo->ResetContent();

    for (UINT i = 0; i < 4; ++i)
    {
        m_vecLang.push_back(i);
        int nIdx = pCombo->AddString(s_LangNames[i]);
        if (nLang == (int)i)
        {
            pCombo->SetCurSel(nIdx);
        }
    }

    return true;
}
