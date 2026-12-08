#pragma once

class CLauncherButton : public CBitmapButton
{
public:
    CLauncherButton();
    virtual ~CLauncherButton();

    BOOL AutoLoad(UINT nID, CWnd* pParent);
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);

    static BITMAPINFO CreateBitmapInfo(CBitmap* pBitmap);

protected:
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);

    DECLARE_MESSAGE_MAP()

protected:
    UINT m_nID;
};

extern CBitmap* g_pBgBitmap;
