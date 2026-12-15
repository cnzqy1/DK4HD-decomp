#include "stdafx.h"
#include "LauncherButton.h"

CBitmap* g_pBgBitmap = NULL;

// FUNCTION: LAUNCHER 0x434550
BEGIN_MESSAGE_MAP(CLauncherButton, CBitmapButton)
    ON_WM_MOUSEMOVE()
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

// FUNCTION: LAUNCHER 0x433970
CLauncherButton::CLauncherButton()
{
    m_nID = 0;
}

// FUNCTION: LAUNCHER 0x4339b0
CLauncherButton::~CLauncherButton()
{
}

// FUNCTION: LAUNCHER 0x433c20
BOOL CLauncherButton::AutoLoad(UINT nID, CWnd* pParent)
{
    if (m_hWnd != NULL)
    {
        UnsubclassWindow();
    }
    m_nID = nID;
    return CBitmapButton::AutoLoad(nID, pParent);
}

// FUNCTION: LAUNCHER 0x433c60
BITMAPINFO CLauncherButton::CreateBitmapInfo(CBitmap* pBitmap)
{
    BITMAP bm;
    pBitmap->GetBitmap(&bm);

    BITMAPINFO bmi;
    ZeroMemory(&bmi, sizeof(BITMAPINFO));

    BITMAPINFOHEADER bmih;
    ZeroMemory(&bmih, sizeof(BITMAPINFOHEADER));
    bmih.biPlanes = bm.bmPlanes;
    bmih.biBitCount = bm.bmBitsPixel;
    bmih.biSize = sizeof(BITMAPINFOHEADER);
    bmih.biHeight = bm.bmHeight;
    bmih.biWidth = bm.bmWidth;
    bmih.biCompression = BI_RGB;

    bmi.bmiHeader = bmih;
    return bmi;
}

// FUNCTION: LAUNCHER 0x433d00
void CLauncherButton::DrawItem(LPDRAWITEMSTRUCT lpDIS)
{
    CDC* pDC = CDC::FromHandle(lpDIS->hDC);

    CBitmap* pBitmap = &m_bitmap;
    UINT state = lpDIS->itemState;
    if ((state & ODS_SELECTED) && m_bitmapSel.m_hObject != NULL)
    {
        pBitmap = &m_bitmapSel;
    }
    else if ((state & ODS_FOCUS) && m_bitmapFocus.m_hObject != NULL)
    {
        pBitmap = &m_bitmapFocus;
    }
    else if ((state & ODS_DISABLED) && m_bitmapDisabled.m_hObject != NULL)
    {
        pBitmap = &m_bitmapDisabled;
    }

    BITMAPINFO biBtn = CreateBitmapInfo(pBitmap);
    LPBYTE lpBtnBits = (LPBYTE)HeapAlloc(
        GetProcessHeap(),
        HEAP_ZERO_MEMORY,
        biBtn.bmiHeader.biWidth * biBtn.bmiHeader.biWidth * 4);
    pBitmap->GetBitmapBits(biBtn.bmiHeader.biWidth * biBtn.bmiHeader.biHeight * 4, lpBtnBits);

    if (::GetDeviceCaps(lpDIS->hDC, BITSPIXEL) != 32)
    {
        CDC memDC;
        memDC.CreateCompatibleDC(pDC);
        memDC.SelectObject(pBitmap);

        CRect rect(0, 0, 0, 0);
        rect.CopyRect(&lpDIS->rcItem);

        ::BitBlt(pDC->GetSafeHdc(), 0, 0, rect.Width(), rect.Height(), memDC.GetSafeHdc(), 0, 0, SRCCOPY);
        ::DeleteDC(memDC.GetSafeHdc());
    }
    else
    {
        if (g_pBgBitmap == NULL)
        {
            return;
        }

        CRect rect(0, 0, 0, 0);
        CRect rcBtn(0, 0, 0, 0);
        CRect rcParent(0, 0, 0, 0);
        rect.CopyRect(&lpDIS->rcItem);

        GetParent()->GetWindowRect(&rcParent);
        GetWindowRect(&rcBtn);

        int offsetX = rcBtn.left - rcParent.left;
        int offsetY = rcBtn.top - rcParent.top;

        BITMAPINFO biBg = CreateBitmapInfo(g_pBgBitmap);
        LPBYTE lpBgBits = (LPBYTE)HeapAlloc(
            GetProcessHeap(),
            HEAP_ZERO_MEMORY,
            biBg.bmiHeader.biWidth * biBg.bmiHeader.biWidth * 4);
        g_pBgBitmap->GetBitmapBits(biBg.bmiHeader.biWidth * biBg.bmiHeader.biHeight * 4, lpBgBits);

        CDC memDC;
        memDC.CreateCompatibleDC(pDC);

        LPBYTE lpDstBits;
        HBITMAP hBitmap = ::CreateDIBSection(memDC.GetSafeHdc(), &biBtn, DIB_RGB_COLORS, (void**)&lpDstBits, NULL, 0);
        CBitmap* pDibBitmap = CBitmap::FromHandle(hBitmap);

        if (biBtn.bmiHeader.biHeight < 0)
        {
            biBtn.bmiHeader.biHeight = -biBtn.bmiHeader.biHeight;
        }
        if (biBtn.bmiHeader.biWidth < 0)
        {
            biBtn.bmiHeader.biWidth = -biBtn.bmiHeader.biWidth;
        }

        for (UINT y = 0; y < (UINT)biBtn.bmiHeader.biHeight; ++y)
        {
            for (UINT x = 0; x < (UINT)biBtn.bmiHeader.biWidth; ++x)
            {
                UINT btnIdx = (y * biBtn.bmiHeader.biWidth + x) * 4;
                UINT dstIdx = ((biBtn.bmiHeader.biHeight - y - 1) * biBtn.bmiHeader.biWidth + x) * 4;
                UINT bgIdx = ((offsetY + y) * biBg.bmiHeader.biWidth + (offsetX + x)) * 4;

                BYTE alpha;
                if (m_nID == 0x3f2 || m_nID == 0x3f3 || m_nID == 0x3f1)
                {
                    alpha = 0xFF;
                }
                else if (m_nID >= 0x91)
                {
                    // Original omitted parens around (b & g & r) == 0xFF; C++ parses as b & g & (r == 0xFF)
                    if (lpBtnBits[btnIdx + 0] & lpBtnBits[btnIdx + 1] & (lpBtnBits[btnIdx + 2] == 0xFF))
                    {
                        alpha = 0x00;
                    }
                    else
                    {
                        alpha = 0xFF;
                    }
                }
                else
                {
                    alpha = lpBtnBits[btnIdx + 3];
                }

                for (int c = 0; c < 3; ++c)
                {
                    lpDstBits[dstIdx + c] = (BYTE)(lpBgBits[bgIdx + c] * (255 - alpha) / 255 + lpBtnBits[btnIdx + c] * alpha / 255);
                }
            }
        }

        memDC.SelectObject(CBitmap::FromHandle(hBitmap));

        ::BitBlt(pDC->GetSafeHdc(), 0, 0, rect.Width(), rect.Height(), memDC.GetSafeHdc(), 0, 0, SRCCOPY);
        HeapFree(GetProcessHeap(), 0, lpBgBits);
        ::DeleteDC(memDC.GetSafeHdc());
        ::DeleteObject(pDibBitmap);
    }

    HeapFree(GetProcessHeap(), 0, lpBtnBits);
}

// FUNCTION: LAUNCHER 0x434570
BOOL CLauncherButton::OnEraseBkgnd(CDC* /*pDC*/)
{
    return FALSE;
}

// FUNCTION: LAUNCHER 0x434580
void CLauncherButton::OnMouseMove(UINT nFlags, CPoint point)
{
    if (GetCapture() == this)
    {
        CRect rect(0, 0, 0, 0);
        GetClientRect(&rect);
        if (!rect.PtInRect(point))
        {
            ReleaseCapture();
            ::SetFocus(NULL);
        }
    }
    else
    {
        if (GetActiveWindow() == AfxGetMainWnd())
        {
            SetCapture();
            SetFocus();
        }
    }

    CBitmapButton::OnMouseMove(nFlags, point);
}
