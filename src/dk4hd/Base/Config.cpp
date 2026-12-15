#include "Config.h"
#include <mbctype.h>

// GLOBAL: DK4HD 0x144296780
CConfig g_Config;

// External geometry operators defined in AcrossGame.cpp / Balloon.cpp
extern POINT operator*(const POINT& pt, int n);          // 0x14002c510
extern POINT operator-(const POINT& a, const POINT& b);  // 0x14002c590
extern POINT operator+(const POINT& a, const POINT& b);  // 0x14002c620
extern POINT operator/(const SIZE& a, int n);            // 0x140033f30
extern SIZE MakeSize(int cx, int cy);                    // 0x1400360c0
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);  // 0x1400308a0
extern SIZE GetRectSize(const RECT& rc);                 // 0x140035c20
extern POINT GetRectTopLeft(const RECT& rc);             // 0x14002fca0

static const SIZE c_sizeMinScreen = { 1280, 720 };
static const RECT c_rcZero = { 0, 0, 0, 0 };

// FUNCTION: DK4HD 0x140039dd0
CConfig::CConfig() {
    InitDefault();
    if (IsExistRegistry()) {
        LoadRegistry();
    } else {
        CreateRegistry();
    }
    AdjustScreenMode();
    SaveRegistry();
}

// FUNCTION: DK4HD 0x140039e60
CConfig::~CConfig() {
}

// FUNCTION: DK4HD 0x140039e70
DWORD CConfig::GetEnvironment() {
    DWORD dwRet = 0;
    HKEY hKeyResult = NULL;
    LONG lResult = RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\KoeiTecmo\\DK4HD\\System Config", 0, KEY_ALL_ACCESS, &hKeyResult);
    if (lResult == ERROR_SUCCESS) {
        DWORD dwData = 0;
        if (ReadRegDword(hKeyResult, "Environment", &dwData)) {
            dwRet = dwData;
        }
        RegCloseKey(hKeyResult);
    }
    return dwRet;
}

// FUNCTION: DK4HD 0x140039f60
void CConfig::CreateRegistry() {
    HKEY hKeyResult = NULL;
    DWORD dwDisposition = 0;
    LONG lResult = RegCreateKeyExA(
        HKEY_CURRENT_USER,
        "SOFTWARE\\KoeiTecmo\\DK4HD\\System Config",
        0,
        "",
        REG_OPTION_NON_VOLATILE,
        KEY_ALL_ACCESS,
        NULL,
        &hKeyResult,
        &dwDisposition);
    if (lResult == ERROR_SUCCESS) {
        RegCloseKey(hKeyResult);
    }
    SaveRegistry();
}

// FUNCTION: DK4HD 0x14003a060
void CConfig::DeleteRegistryValues() {
    HKEY hKeyResult = NULL;
    LONG lResult = RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\KoeiTecmo\\DK4HD\\System Config", 0, KEY_ALL_ACCESS, &hKeyResult);
    if (lResult == ERROR_SUCCESS) {
        RegDeleteValueA(hKeyResult, "SCREEN_MODE");
        RegDeleteValueA(hKeyResult, "SCREEN_W");
        RegDeleteValueA(hKeyResult, "SCREEN_H");
        RegDeleteValueA(hKeyResult, "BGM_MODE");
        RegDeleteValueA(hKeyResult, "SE_MODE");
        RegDeleteValueA(hKeyResult, "CURSOR_MODE");
        RegDeleteValueA(hKeyResult, "REG_VER");
        RegDeleteValueA(hKeyResult, "ADAPTER_NO");
        RegDeleteValueA(hKeyResult, "CG_QUALITY");
        RegDeleteValueA(hKeyResult, "MOVIE_MODE");
        RegDeleteValueA(hKeyResult, "VOICE_MODE");
    }
}

// FUNCTION: DK4HD 0x14003a1f0
void CConfig::AdjustScreenMode() {
    int nScreenW = GetSystemMetrics(SM_CXSCREEN);
    int nScreenH = GetSystemMetrics(SM_CYSCREEN);
    int nFrameW = (m_nScreenMode != 0) ? 0 : GetSystemMetrics(SM_CXFIXEDFRAME);
    int nFrameH = (m_nScreenMode != 0) ? 0 : GetSystemMetrics(SM_CYFIXEDFRAME);

    if (m_nScreenMode == 1) {
        int nW = GetSystemMetrics(SM_CXSCREEN);
        int nH = GetSystemMetrics(SM_CYSCREEN);
        if (nW / 16 != nH / 9) {
            m_nScreenMode = 0;
            m_nFullScreen = 0;
        }
    }

    if (nScreenH < m_nScreenHeight + nFrameH) {
        if (m_nScreenWidth == c_sizeMinScreen.cx && m_nScreenHeight == c_sizeMinScreen.cy) {
            m_nScreenMode = 1;
            m_nFullScreen = 1;
        } else {
            m_nScreenWidth = c_sizeMinScreen.cx;
            m_nScreenHeight = c_sizeMinScreen.cy;
            AdjustScreenMode();
        }
    }
}

// FUNCTION: DK4HD 0x14003a3b0
BOOL CConfig::IsExistRegistry() {
    HKEY hKeyResult = NULL;
    LONG lResult = RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\KoeiTecmo\\DK4HD\\System Config", 0, KEY_ALL_ACCESS, &hKeyResult);
    if (lResult == ERROR_SUCCESS) {
        RegCloseKey(hKeyResult);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14003a460
BOOL CConfig::ReadRegDword(HKEY hKey, const char* pszName, DWORD* pdwOut) {
    DWORD dwGetDataType = REG_DWORD;
    DWORD dwGetDataSize = sizeof(DWORD);
    DWORD dwGetData;
    INT_PTR lResult = RegQueryValueExA(hKey, pszName, NULL, &dwGetDataType, (LPBYTE)&dwGetData, &dwGetDataSize);
    if (lResult == ERROR_SUCCESS && dwGetDataType == REG_DWORD && dwGetDataSize == sizeof(DWORD)) {
        *pdwOut = dwGetData;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14003a560
BOOL CConfig::LoadRegistry() {
    BOOL bRet = FALSE;
    HKEY hKeyResult = NULL;
    LONG lResult = RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\KoeiTecmo\\DK4HD\\System Config", 0, KEY_ALL_ACCESS, &hKeyResult);
    if (lResult == ERROR_SUCCESS) {
        bRet = TRUE;
        DWORD dwGetData;
        if (ReadRegDword(hKeyResult, "SCREEN_MODE", &dwGetData)) {
            m_nScreenMode = dwGetData;
        } else {
            bRet = FALSE;
        }
        if (ReadRegDword(hKeyResult, "SCREEN_W", &dwGetData)) {
            m_nScreenWidth = dwGetData;
        } else {
            bRet = FALSE;
        }
        if (ReadRegDword(hKeyResult, "SCREEN_H", &dwGetData)) {
            m_nScreenHeight = dwGetData;
        } else {
            bRet = FALSE;
        }
        if (ReadRegDword(hKeyResult, "BGM_MODE", &dwGetData)) {
            m_nBgmMode = dwGetData;
        } else {
            bRet = FALSE;
        }
        if (ReadRegDword(hKeyResult, "SE_MODE", &dwGetData)) {
            m_nSeMode = dwGetData;
        } else {
            bRet = FALSE;
        }
        m_nCursorMode = 1;
        m_nFullScreen = (m_nScreenMode == 1) ? 1 : 0;
        RegCloseKey(hKeyResult);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x14003a7b0
void CConfig::InitDefault() {
    m_nScreenMode = 0;
    m_nScreenWidth = 1920;
    m_nScreenHeight = 1080;
    m_nBgmMode = 1;
    m_nSeMode = 1;
    m_nCursorMode = 1;
    m_nField18 = 0;
    m_nField1C = 1;
    m_nField20 = 1;
    m_nField24 = 0;
    m_nFullScreen = 0;
    m_nField2C = 0;
    m_nField30 = 1;
    m_uCodePage = GetACP();
}

// FUNCTION: DK4HD 0x14003a8b0
BOOL CConfig::WriteRegDword(HKEY hKey, const char* pszName, DWORD dwData) {
    INT_PTR lResult = RegSetValueExA(hKey, pszName, 0, REG_DWORD, (const BYTE*)&dwData, sizeof(DWORD));
    if (lResult != ERROR_SUCCESS) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14003a940
BOOL CConfig::SaveRegistry() {
    BOOL bRet = FALSE;
    HKEY hKeyResult = NULL;
    LONG lResult = RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\KoeiTecmo\\DK4HD\\System Config", 0, KEY_ALL_ACCESS, &hKeyResult);
    if (lResult == ERROR_SUCCESS) {
        bRet = TRUE;
        DWORD dwData = 1;
        if (!WriteRegDword(hKeyResult, "Environment", dwData)) {
            bRet = FALSE;
        }
        dwData = m_nScreenMode;
        if (!WriteRegDword(hKeyResult, "SCREEN_MODE", dwData)) {
            bRet = FALSE;
        }
        dwData = m_nScreenWidth;
        if (!WriteRegDword(hKeyResult, "SCREEN_W", dwData)) {
            bRet = FALSE;
        }
        dwData = m_nScreenHeight;
        if (!WriteRegDword(hKeyResult, "SCREEN_H", dwData)) {
            bRet = FALSE;
        }
        dwData = m_nBgmMode;
        if (!WriteRegDword(hKeyResult, "BGM_MODE", dwData)) {
            bRet = FALSE;
        }
        dwData = m_nSeMode;
        if (!WriteRegDword(hKeyResult, "SE_MODE", dwData)) {
            bRet = FALSE;
        }
        dwData = 1;
        if (!WriteRegDword(hKeyResult, "CURSOR_MODE", dwData)) {
            bRet = FALSE;
        }
        RegCloseKey(hKeyResult);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x14003ab90
int GetMaxInt(int a, int b) {
    return (a > b) ? a : b;
}

// FUNCTION: DK4HD 0x14003abf0
int GetMinInt(int a, int b) {
    return (a < b) ? a : b;
}

// FUNCTION: DK4HD 0x14003ac50
SIZE operator*(const SIZE& a, const SIZE& b) {
    SIZE pt;
    pt.cx = a.cx * b.cx;
    pt.cy = a.cy * b.cy;
    return pt;
}

// FUNCTION: DK4HD 0x14003ace0
RECT operator*(const RECT& rc, int n) {
    RECT rect;
    rect.left = rc.left * n;
    rect.top = rc.top * n;
    rect.right = rc.right * n;
    rect.bottom = rc.bottom * n;
    return rect;
}

// FUNCTION: DK4HD 0x14003ae00
RECT operator+(const RECT& a, const RECT& b) {
    RECT rect;
    rect.left = a.left + b.left;
    rect.top = a.top + b.top;
    rect.right = a.right + b.right;
    rect.bottom = a.bottom + b.bottom;
    return rect;
}

// FUNCTION: DK4HD 0x14003af30
RECT operator&(const RECT& a, const RECT& b) {
    RECT rcConjunction;
    if (IntersectRectEx(&a, &b, &rcConjunction)) {
        return rcConjunction;
    }
    return c_rcZero;
}

// FUNCTION: DK4HD 0x14003b030
RECT operator/(const RECT& rc, int n) {
    RECT rect;
    rect.left = rc.left / n;
    rect.top = rc.top / n;
    rect.right = rc.right / n;
    rect.bottom = rc.bottom / n;
    return rect;
}

// FUNCTION: DK4HD 0x14003b150
RECT operator|(const RECT& a, const RECT& b) {
    RECT rcValid;
    rcValid.left = (a.left < b.left) ? a.left : b.left;
    rcValid.top = (a.top < b.top) ? a.top : b.top;
    rcValid.right = (a.right > b.right) ? a.right : b.right;
    rcValid.bottom = (a.bottom > b.bottom) ? a.bottom : b.bottom;
    return rcValid;
}

// FUNCTION: DK4HD 0x14003b330
int GetLineLength(const char* psz, int* pnLetter, int* pbExistKanji) {
    int nWidth = 0;
    int nLetter = 0;
    int bExistKanji = 0;
    const char* p = psz;
    while (*p != '\0' && *p != '\n') {
        if (*p == 0x1b && *(p + 1) != '\0') {
            ++p;
            switch (*p) {
            case 'A':
            case 'C':
                if (*(p + 1) != '\0') {
                    ++p;
                }
                break;
            }
            ++p;
        } else if (_ismbblead(*p) && *(p + 1) != '\0') {
            bExistKanji = TRUE;
            ++nLetter;
            nWidth += 2;
            p += 2;
        } else {
            ++nLetter;
            ++nWidth;
            ++p;
        }
    }
    if (pnLetter != NULL) {
        *pnLetter = nLetter;
    }
    if (pbExistKanji != NULL) {
        *pbExistKanji = bExistKanji;
    }
    return nWidth;
}

// FUNCTION: DK4HD 0x14003b510
BOOL IntersectRectHelper(const RECT& a, const RECT& b, RECT& rOut) {
    rOut.left = GetMaxInt(a.left, b.left);
    rOut.top = GetMaxInt(a.top, b.top);
    rOut.right = GetMinInt(a.right, b.right);
    rOut.bottom = GetMinInt(a.bottom, b.bottom);
    return IsValidRect(rOut);
}

// FUNCTION: DK4HD 0x14003b5f0
RECT CalcTextCenterRect(const RECT& rcArea, const char* psz, const SIZE& sizeFont, BOOL bVertical) {
    if (psz != NULL) {
        int nLetter = 0;
        BOOL bExistKanji = FALSE;
        int nWidth = GetLineLength(psz, &nLetter, &bExistKanji);
        SIZE size = bVertical
            ? MakeSize(bExistKanji ? (sizeFont.cx * 2) : sizeFont.cx, sizeFont.cy * nLetter)
            : MakeSize(sizeFont.cx * nWidth, sizeFont.cy);
        POINT pos = reinterpret_cast<const SIZE&>(reinterpret_cast<const POINT&>(static_cast<const SIZE&>(GetRectSize(rcArea))) - reinterpret_cast<const POINT&>(size)) / 2;
        return MakeRectSize(GetRectTopLeft(rcArea) + pos, reinterpret_cast<const POINT&>(size));
    }
    return c_rcZero;
}

// FUNCTION: DK4HD 0x14003b930
BOOL IntersectRectEx(const RECT* pA, const RECT* pB, RECT* pOut) {
    pOut->left = (pA->left > pB->left) ? pA->left : pB->left;
    pOut->top = (pA->top > pB->top) ? pA->top : pB->top;
    pOut->right = (pA->right < pB->right) ? pA->right : pB->right;
    pOut->bottom = (pA->bottom < pB->bottom) ? pA->bottom : pB->bottom;
    return (pOut->left < pOut->right && pOut->top < pOut->bottom) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14003bac0
RECT CalcAspectFitRect(const SIZE& sizeSrc, const RECT& rcArea, DWORD dwScale) {
    if (sizeSrc.cx > 0 && sizeSrc.cy > 0) {
        SIZE sizeArea = GetRectSize(rcArea);
        RECT rcDst;
        int nScaleX = sizeArea.cx * dwScale / sizeSrc.cx;
        int nScaleY = sizeArea.cy * dwScale / sizeSrc.cy;
        if (nScaleX < nScaleY) {
            int nH = sizeSrc.cy * sizeArea.cx / sizeSrc.cx;
            rcDst.left = rcArea.left;
            rcDst.right = rcArea.right;
            rcDst.top = (sizeArea.cy - nH) / 2 + rcArea.top;
            rcDst.bottom = rcDst.top + nH;
        } else {
            int nW = sizeSrc.cx * sizeArea.cy / sizeSrc.cy;
            rcDst.left = (sizeArea.cx - nW) / 2 + rcArea.left;
            rcDst.right = rcDst.left + nW;
            rcDst.top = rcArea.top;
            rcDst.bottom = rcArea.bottom;
        }
        return rcDst;
    }
    return rcArea;
}

// FUNCTION: DK4HD 0x14003bd60
POINT MapPointBetweenRects(const RECT& rc1, const POINT& pt1, const RECT& rc2) {
    SIZE size1 = GetRectSize(rc1);
    if (size1.cx > 0 && size1.cy > 0) {
        SIZE size2 = GetRectSize(rc2);
        POINT pos2;
        pos2.x = (pt1.x - rc1.left) * size2.cx / size1.cx + rc2.left;
        pos2.y = (pt1.y - rc1.top) * size2.cy / size1.cy + rc2.top;
        return pos2;
    }
    return GetRectTopLeft(rc1);
}

// FUNCTION: DK4HD 0x14003bed0
BOOL CalcClippedSubRect(const RECT& rc1, const RECT& rcSub1, const RECT& rc2, RECT* pOut) {
    SIZE size1 = GetRectSize(rc1);
    if (size1.cx > 0 && size1.cy > 0) {
        SIZE size2 = GetRectSize(rc2);
        pOut->left = (rcSub1.left - rc1.left) * size2.cx / size1.cx + rc2.left;
        pOut->top = (rcSub1.top - rc1.top) * size2.cy / size1.cy + rc2.top;
        pOut->right = (rcSub1.right - rc1.right) * size2.cx / size1.cx + rc2.right;
        pOut->bottom = (rcSub1.bottom - rc1.bottom) * size2.cy / size1.cy + rc2.bottom;
        return (pOut->left < pOut->right && pOut->top < pOut->bottom) ? TRUE : FALSE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14003c100
SIZE CalcMultiLineTextSize(const char* psz, const SIZE& sizeFont, const SIZE& sizeSpace) {
    SIZE xyLetter = GetMultiLineTextExtent(psz);
    SIZE size = xyLetter * reinterpret_cast<const SIZE&>(static_cast<const POINT&>(reinterpret_cast<const POINT&>(sizeFont) + reinterpret_cast<const POINT&>(sizeSpace)));
    if (xyLetter.cx > 0) {
        size.cx -= sizeSpace.cx;
    }
    if (xyLetter.cy > 0) {
        size.cy -= sizeSpace.cy;
    }
    return size;
}

// FUNCTION: DK4HD 0x14003c210
SIZE GetMultiLineTextExtent(const char* psz) {
    int nMaxWidth = 0;
    int nLine = 0;
    const char* pLineStart = psz;
    const char* p = psz;
    for (;;) {
        if (*p == '\n' || *p == '\0') {
            int nWidth = GetLineLength(pLineStart, NULL, NULL);
            if (nMaxWidth < nWidth) {
                nMaxWidth = nWidth;
            }
            ++nLine;
            if (*p == '\0') {
                break;
            }
            ++p;
            pLineStart = p;
        } else {
            ++p;
        }
    }
    return MakeSize(nMaxWidth, nLine);
}

// FUNCTION: DK4HD 0x14003c330
POINT LerpPoint(const POINT& pt1, const POINT& pt2, int nCur, int nMax) {
    if (nMax > 0) {
        return reinterpret_cast<const SIZE&>(static_cast<const POINT&>(pt1 * (nMax - nCur) + pt2 * nCur)) / nMax;
    }
    return pt2;
}

// FUNCTION: DK4HD 0x14003c400
RECT LerpRect(const RECT& rc1, const RECT& rc2, int nCur, int nMax) {
    if (nMax > 0) {
        return (rc1 * (nMax - nCur) + rc2 * nCur) / nMax;
    }
    return rc2;
}

// FUNCTION: DK4HD 0x14003c5d0
BOOL IsValidRect(const RECT& rc) {
    return (rc.top < rc.bottom && rc.left < rc.right) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14003c640
RECT& InflateRectX(RECT& rc, int dx) {
    rc.left -= dx;
    rc.right += dx;
    return rc;
}

// FUNCTION: DK4HD 0x14003c690
RECT& InflateRectSize(RECT& rc, const SIZE& sz) {
    rc.left -= sz.cx;
    rc.right += sz.cx;
    rc.top -= sz.cy;
    rc.bottom += sz.cy;
    return rc;
}

// FUNCTION: DK4HD 0x14003c720
RECT& InflateRectAll(RECT& rc, int d) {
    rc.left -= d;
    rc.right += d;
    rc.top -= d;
    rc.bottom += d;
    return rc;
}

// FUNCTION: DK4HD 0x14003c7a0
RECT& InflateRectY(RECT& rc, int dy) {
    rc.top -= dy;
    rc.bottom += dy;
    return rc;
}
