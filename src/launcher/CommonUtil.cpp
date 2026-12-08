#include "stdafx.h"
#include "CommonUtil.h"
#include <ctype.h>
#include <math.h>
#include <float.h>

BOOL AFXAPI AfxFullPath(LPTSTR lpszPathOut, LPCTSTR lpszFileIn);
void AFXAPI AfxGetRoot(LPCTSTR lpszPath, CString& strRoot);

namespace CommonUtil {

static LPCTSTR s_szNumHalf[10] = {
    _T("0"), _T("1"), _T("2"), _T("3"), _T("4"),
    _T("5"), _T("6"), _T("7"), _T("8"), _T("9"),
};

static LPCTSTR s_szNumFull[10] = {
    L"\uFF10", L"\uFF11", L"\uFF12", L"\uFF13", L"\uFF14",
    L"\uFF15", L"\uFF16", L"\uFF17", L"\uFF18", L"\uFF19",
};

// FUNCTION: LAUNCHER 0x42c750
BOOL StrToInt(LPCTSTR lpszStr, UINT* pVal, int* pSign) throw() {
    if (pSign != NULL) {
        switch (*lpszStr) {
        case _T('+'):
            *pSign = 1;
            ++lpszStr;
            break;
        case _T('-'):
            *pSign = -1;
            ++lpszStr;
            break;
        }
    }
    *pVal = 0;
    for (; *lpszStr != _T('\0'); ++lpszStr) {
        int ch = *lpszStr;
        // the narrow isdigit, as the original calls (0x6884a1 `_isdigit`), not _istdigit (iswdigit under UNICODE)
        if (!isdigit(ch)) {
            return FALSE;
        }
        *pVal = (*pVal) * 10 + (*lpszStr - _T('0'));
        if (*pVal > INT_MAX) {
            return FALSE;
        }
    }
    return TRUE;
}

// FUNCTION: LAUNCHER 0x42c800
void CalcTextRect(LPCTSTR lpszText, CFont* pFont, int nUnused, LPRECT lpRect, CString* pOutStr, int nMaxWidth) throw() {
    (void)nUnused;
    ::SetRectEmpty(lpRect);
    *pOutStr = _T("");

    CClientDC dc(NULL);
    CFont* pOldFont = dc.SelectObject(pFont);

    int nLineWidth = 0;
    int nLineHeight = 0;

    while (lpszText != NULL && *lpszText != _T('\0')) {
        TCHAR szChar[3];
        int nLen;
        BOOL bNewLine = FALSE;
        if (::IsDBCSLeadByte((BYTE)*lpszText)) {
            szChar[0] = *lpszText++;
            szChar[1] = *lpszText++;
            szChar[2] = _T('\0');
            nLen = 2;
        } else {
            nLen = 1;
            szChar[0] = *lpszText++;
            szChar[1] = _T('\0');
            bNewLine = (szChar[0] == _T('\n'));
        }

        if (bNewLine) {
            *pOutStr += _T('\n');
            lpRect->right = max(lpRect->right, nLineWidth);
            lpRect->bottom += nLineHeight;
            nLineHeight = 0;
            nLineWidth = 0;
        } else {
            CSize sz = dc.GetTextExtent(szChar, nLen);
            if (nMaxWidth > 0 && nLineWidth + sz.cx > nMaxWidth) {
                *pOutStr += _T('\n');
                *pOutStr += szChar;
                lpRect->right = max(lpRect->right, nLineWidth);
                lpRect->bottom += nLineHeight;
                nLineWidth = sz.cx;
                nLineHeight = sz.cy;
            } else {
                *pOutStr += szChar;
                nLineWidth += sz.cx;
                nLineHeight = max(sz.cy, nLineHeight);
            }
        }

        if (*lpszText == _T('\0')) {
            lpRect->right = max(lpRect->right, nLineWidth);
            lpRect->bottom += nLineHeight;
        }
    }

    dc.SelectObject(pOldFont);
}

// FUNCTION: LAUNCHER 0x42cb20
DWORD CalcTickDiff(DWORD dwStart, DWORD dwEnd) throw() {
    if (dwEnd < dwStart) {
        return (0xFFFFFFFF - dwStart) + dwEnd;
    }
    return dwEnd - dwStart;
}

// FUNCTION: LAUNCHER 0x42cb40
RECT CenterRect(RECT rcBase, int nWidth, int nHeight) throw() {
    RECT rc = rcBase;
    RECT rcResult;
    if (!::IsRectEmpty(&rc) && nWidth > 0 && nHeight > 0) {
        int nBaseW = rc.right - rc.left;
        if (nBaseW <= nWidth) {
            rcResult.left = rc.left;
            rcResult.right = rc.right;
        } else {
            rcResult.left = rc.left + (nBaseW - nWidth) / 2;
            rcResult.right = rcResult.left + nWidth;
        }

        int nBaseH = rc.bottom - rc.top;
        if (nBaseH <= nHeight) {
            rcResult.top = rc.top;
            rcResult.bottom = rc.bottom;
        } else {
            rcResult.top = rc.top + (nBaseH - nHeight) / 2;
            rcResult.bottom = rcResult.top + nHeight;
        }
    } else {
        ::SetRectEmpty(&rcResult);
    }

    return rcResult;
}

// FUNCTION: LAUNCHER 0x42cc40
int ReturnZero() throw() {
    return 0;
}

// FUNCTION: LAUNCHER 0x42cc50
double PixelToInch(int nPixel, int nDpi) throw() {
    return floor((double)nPixel / (double)nDpi * 100.0) / 100.0;
}

// FUNCTION: LAUNCHER 0x42ccb0
double PixelToMilli(int nPixel, int nDpi) throw() {
    return floor((double)nPixel * 25.4 / (double)nDpi * 100.0) / 100.0;
}

// FUNCTION: LAUNCHER 0x42cd10
int GetLongPathNameEx(LPCTSTR lpszShortPath, LPTSTR lpszLongPath) throw() {
    TCHAR szFullPath[_MAX_PATH];
    if (!AfxFullPath(szFullPath, lpszShortPath)) {
        return 0;
    }

    CString strRoot;
    AfxGetRoot(szFullPath, strRoot);
    lstrcpy(lpszLongPath, strRoot);

    LPCTSTR pCur = szFullPath + strRoot.GetLength();
    BOOL bFirst = TRUE;

    do {
        CString strPart(pCur);
        int nPos = strPart.Find(_T('\\'));
        if (nPos >= 0) {
            CString (CString::*pLeft)(int) const = &CString::Left;
            strPart = (strPart.*pLeft)(nPos);
            pCur += nPos + 1;
        } else {
            pCur += lstrlen(pCur);
        }

        TCHAR szTemp[_MAX_PATH];
        lstrcpy(szTemp, lpszLongPath);
        if (!bFirst) {
            lstrcat(szTemp, _T("\\"));
        }
        lstrcat(szTemp, strPart);

        WIN32_FIND_DATA wfd;
        HANDLE hFind = ::FindFirstFile(szTemp, &wfd);
        if (hFind == INVALID_HANDLE_VALUE) {
            return 0;
        }
        ::FindClose(hFind);

        if (!bFirst) {
            lstrcat(lpszLongPath, _T("\\"));
        }
        lstrcat(lpszLongPath, wfd.cFileName);
        bFirst = FALSE;
    } while (*pCur != _T('\0'));

    return lstrlen(lpszLongPath);
}

// FUNCTION: LAUNCHER 0x42d060
int InchToPixel(double dInch, int nDpi) throw() {
    return (int)(dInch * (double)nDpi);
}

// FUNCTION: LAUNCHER 0x42d080
int MilliToPixel(double dMilli, int nDpi) throw() {
    return (int)(dMilli / 25.4 * (double)nDpi);
}

// FUNCTION: LAUNCHER 0x42d0b0
int GetRand(int nMax) throw() {
    return rand() * (nMax + 1) / (RAND_MAX + 1);
}

// FUNCTION: LAUNCHER 0x42d0e0
SIZE CalcFitSize(SIZE szSrc, SIZE szDst) throw() {
    SIZE sz;
    if (szSrc.cx <= 0 || szSrc.cy <= 0 || szDst.cx <= 0 || szDst.cy <= 0) {
        sz.cx = 0;
        sz.cy = 0;
        return sz;
    }
    if (szSrc.cx <= szDst.cx && szSrc.cy <= szDst.cy) {
        return szSrc;
    }
    double dScaleW = (double)szSrc.cx / (double)szDst.cx;
    double dScaleH = (double)szSrc.cy / (double)szDst.cy;
    if (dScaleW >= dScaleH) {
        sz.cx = szDst.cx;
        sz.cy = ::MulDiv(szSrc.cy, szDst.cx, szSrc.cx);
        return sz;
    } else {
        sz.cx = ::MulDiv(szSrc.cx, szDst.cy, szSrc.cy);
        sz.cy = szDst.cy;
        return sz;
    }
}

// FUNCTION: LAUNCHER 0x42d190
void InitRand() throw() {
    srand(::GetTickCount());
}

// FUNCTION: LAUNCHER 0x42d1b0
BOOL StrToDouble(double* pOutVal, LPCTSTR lpszStr) throw() {
    CString str(lpszStr);
    if (str.IsEmpty()) {
        return FALSE;
    }

    LPTSTR pBuf = str.GetBuffer(0);
    LPTSTR pExp = _tcschr(pBuf, _T('e'));
    if (pExp == NULL) {
        pExp = _tcschr(pBuf, _T('E'));
    }
    if (pExp != NULL) {
        *pExp = _T('\0');
    }

    LPTSTR pDot = _tcschr(pBuf, _T('.'));
    if (pDot != NULL) {
        *pDot = _T('\0');
    }

    int nSign = 1;
    UINT nInt = 0;
    if (!StrToInt(pBuf, &nInt, &nSign)) {
        return FALSE;
    }

    UINT nFrac = 0;
    UINT nFracTmp = 0;
    if (pDot != NULL) {
        if (!StrToInt(pDot, &nFracTmp, NULL)) {
            return FALSE;
        }
        nFrac = nFracTmp;
    }

    int nExpSign = 0;
    UINT nExp = 0;
    UINT nExpTmp = 0;
    if (pExp != NULL) {
        if (!StrToInt(pExp, &nExpTmp, &nExpSign)) {
            return FALSE;
        }
        nExp = nExpTmp;
    }

    int nDigits = 0;
    for (int nDiv = 1000000000; nDiv > 0; nDiv /= 10) {
        int nDigit = (int)(nInt / (UINT)nDiv);
        if (nDigits != 0 || nDigit != 0) {
            ++nDigits;
            *pOutVal = (*pOutVal) * 10.0 + (double)nDigit;
            nInt -= nDigit * nDiv;
        }
    }

    double dScale = 0.1;
    while (nFrac != 0) {
        *pOutVal += (double)(nFrac % 10) * dScale;
        dScale /= 10.0;
        nFrac /= 10;
    }

    if (nSign == -1) {
        *pOutVal *= -1.0;
    }

    if (nExpSign == 1) {
        if (nDigits + nExp - 1 > DBL_MAX_10_EXP) {
            return FALSE;
        }
        for (; nExp != 0; --nExp) {
            *pOutVal *= 10.0;
        }
    } else {
        if (nDigits - (int)nExp - 1 < DBL_MIN_10_EXP) {
            return FALSE;
        }
        for (; nExp != 0; --nExp) {
            *pOutVal /= 10.0;
        }
    }

    return TRUE;
}

// FUNCTION: LAUNCHER 0x42d490
void CalcSquareRect(int nWidth, int nHeight, LPRECT lpRect) throw() {
    if (nWidth <= 0 || nHeight <= 0) {
        lpRect->left = lpRect->right = lpRect->top = lpRect->bottom = 0;
        return;
    }

    if (nWidth == nHeight) {
        lpRect->left = 0;
        lpRect->right = nWidth - 1;
        lpRect->top = 0;
        lpRect->bottom = nHeight - 1;
    } else if (nWidth > nHeight) {
        lpRect->left = (nWidth - nHeight) / 2;
        lpRect->right = lpRect->left + nHeight - 1;
        lpRect->top = 0;
        lpRect->bottom = nHeight - 1;
    } else {
        lpRect->left = 0;
        lpRect->right = nWidth - 1;
        lpRect->top = (nHeight - nWidth) / 2;
        lpRect->bottom = lpRect->top + nWidth - 1;
    }
}

// FUNCTION: LAUNCHER 0x42d550
BOOL WINAPI CreateHalftoneBrush(CBrush* pBrush, COLORREF cr1, COLORREF cr2) throw() {
    struct {
        BITMAPINFOHEADER bmiHeader;
        RGBQUAD bmiColors[2];
        DWORD dwBits[8];
    } dib;

    memset(&dib, 0, sizeof(dib));
    dib.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    dib.bmiHeader.biWidth = 8;
    dib.bmiHeader.biHeight = 8;
    dib.bmiHeader.biPlanes = 1;
    dib.bmiHeader.biBitCount = 1;
    dib.bmiHeader.biCompression = BI_RGB;

    dib.bmiColors[0].rgbBlue = GetBValue(cr2);
    dib.bmiColors[0].rgbGreen = GetGValue(cr2);
    dib.bmiColors[0].rgbRed = GetRValue(cr2);

    dib.bmiColors[1].rgbBlue = GetBValue(cr1);
    dib.bmiColors[1].rgbGreen = GetGValue(cr1);
    dib.bmiColors[1].rgbRed = GetRValue(cr1);

    __declspec(align(16)) static const DWORD pat[8] = {
        0x5555AAAA, 0xAAAA5555, 0x5555AAAA, 0xAAAA5555,
        0x5555AAAA, 0xAAAA5555, 0x5555AAAA, 0xAAAA5555,
    };
    memcpy(dib.dwBits, pat, sizeof(pat));

    HBRUSH hBrush = ::CreateDIBPatternBrushPt(&dib, DIB_RGB_COLORS);
    return pBrush->Attach(hBrush);
}

// FUNCTION: LAUNCHER 0x42d630
BOOL WINAPI FormatNumber(CString& rStr, int nValue, BOOL bZenkaku, BOOL bComma) throw() {
    LPCTSTR* pTbl = s_szNumHalf;
    if (bZenkaku) {
        pTbl = s_szNumFull;
    }
    TCHAR szBuf[10][6];
    memset(szBuf, 0, sizeof(szBuf));

    int i;
    for (i = 0; i < 10; ++i) {
        int nMod = nValue % 10;
        lstrcpy(szBuf[9 - i], pTbl[nMod]);
        if (bComma && i != 0 && (i % 3) == 0) {
            lstrcpy(&szBuf[9 - i][bZenkaku ? 2 : 1], _T(","));
        }
        nValue /= 10;
        if (nValue == 0) {
            break;
        }
    }

    if (i == 10) {
        return FALSE;
    }

    rStr.Empty();
    for (; i >= 0; --i) {
        rStr += szBuf[9 - i];
    }
    return TRUE;
}

// FUNCTION: LAUNCHER 0x42d850
BOOL WINAPI DrawTileBitmap(CDC* pDC, CBitmap* pBitmap, LPCRECT lpRect, POINT ptOffset) throw() {
    BOOL bRet = FALSE;
    CDC memDC;
    if (pBitmap != NULL && pBitmap->GetSafeHandle() != NULL && memDC.CreateCompatibleDC(pDC)) {
        CBitmap* pOldBmp = memDC.SelectObject(pBitmap);
        BITMAP bm;
        pBitmap->GetBitmap(&bm);

        if (ptOffset.x > 0) {
            ptOffset.x = (ptOffset.x % bm.bmWidth) - ptOffset.x;
        }
        if (ptOffset.x < 0) {
            ptOffset.x = -((-ptOffset.x) % bm.bmWidth);
        }

        if (ptOffset.y > 0) {
            ptOffset.y = (ptOffset.y % bm.bmHeight) - ptOffset.y;
        }
        if (ptOffset.y < 0) {
            ptOffset.y = -((-ptOffset.y) % bm.bmHeight);
        }

        for (int y = lpRect->top + ptOffset.y; y < lpRect->bottom; y += bm.bmHeight) {
            int dstY = y;
            int srcY = 0;
            int h = bm.bmHeight;
            if (y < lpRect->top) {
                dstY = lpRect->top;
                srcY = -ptOffset.y;
                h = min(bm.bmHeight - srcY, lpRect->bottom - lpRect->top);
            } else if (y + bm.bmHeight > lpRect->bottom) {
                h = lpRect->bottom - y;
            }

            for (int x = lpRect->left + ptOffset.x; x < lpRect->right; x += bm.bmWidth) {
                int dstX = x;
                int srcX = 0;
                int w = bm.bmWidth;
                if (x < lpRect->left) {
                    dstX = lpRect->left;
                    srcX = -ptOffset.x;
                    w = min(bm.bmWidth - srcX, lpRect->right - lpRect->left);
                } else if (x + bm.bmWidth > lpRect->right) {
                    w = lpRect->right - x;
                }
                pDC->BitBlt(dstX, dstY, w, h, &memDC, srcX, srcY, SRCCOPY);
            }
        }

        memDC.SelectObject(pOldBmp);
        bRet = TRUE;
    }
    return bRet;
}

// FUNCTION: LAUNCHER 0x42dac0
BOOL WINAPI RegisterWindowClass(LPCTSTR lpszClassName, UINT nStyle, HCURSOR hCursor, HBRUSH hbrBackground, HICON hIcon, HICON hIconSm) throw() {
    WNDCLASSEX wcex;
    if (::GetClassInfoEx(AfxGetInstanceHandle(), lpszClassName, &wcex)) {
        return TRUE;
    }

    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = nStyle;
    wcex.lpfnWndProc = AfxGetAfxWndProc();
    wcex.cbWndExtra = 0;
    wcex.cbClsExtra = 0;
    wcex.hInstance = AfxGetInstanceHandle();
    wcex.hIcon = hIcon;
    wcex.hCursor = hCursor;
    wcex.hbrBackground = hbrBackground;
    wcex.lpszMenuName = NULL;
    wcex.lpszClassName = lpszClassName;
    wcex.hIconSm = hIconSm;

    return ::RegisterClassEx(&wcex) != 0;
}

// FUNCTION: LAUNCHER 0x42db80
int HexToInt(LPCSTR lpszHex) throw() {
    int nResult = 0;
    while (lpszHex != NULL && *lpszHex != '\0') {
        if (::IsDBCSLeadByte((BYTE)*lpszHex)) {
            break;
        }
        int nDigit;
        if (*lpszHex >= '0' && *lpszHex <= '9') {
            nDigit = *lpszHex - '0';
        } else if (*lpszHex >= 'a' && *lpszHex <= 'f') {
            nDigit = *lpszHex - 'a' + 10;
        } else if (*lpszHex >= 'A' && *lpszHex <= 'F') {
            nDigit = *lpszHex - 'A' + 10;
        } else {
            break;
        }
        nResult = (nResult << 4) + nDigit;
        ++lpszHex;
    }
    return nResult;
}

} // namespace CommonUtil
