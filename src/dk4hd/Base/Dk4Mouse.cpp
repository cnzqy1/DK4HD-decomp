#include "Dk4Mouse.h"
#include "DisplayManager.h"

// External helpers defined in other Base/ or game TUs
extern RECT MakeRectSize(const POINT& pt, const POINT& size);                                             // 0x1400308a0
extern RECT MakeRectFromSize(const SIZE& size);                                                           // 0x140036130
extern BOOL IntersectRectEx(const RECT* pA, const RECT* pB, RECT* pOut);                                  // 0x14003b930
extern BOOL CalcClippedSubRect(const RECT& rDest, const RECT& rClipDest, const RECT& rSrc, RECT* pOutSrc);// 0x14003bed0

// FUNCTION: DK4HD 0x140046ad0
CDk4Mouse::CDk4Mouse() {
    m_nVisible = 1;
    m_nState = 0;
}

// FUNCTION: DK4HD 0x140046b50
CDk4Mouse::~CDk4Mouse() {
}

// FUNCTION: DK4HD 0x140046c10
void CDk4Mouse::SetPos(const POINT* pPt) {
    m_ptPrev = m_ptCur;
    m_ptCur = *pPt;
}

// FUNCTION: DK4HD 0x140046c60
void CDk4Mouse::Term() {
    CSurface::Release();
}

// FUNCTION: DK4HD 0x140046ca0
BOOL CDk4Mouse::CalcClipRect(const POINT* pPt, RECT* pDestRect, RECT* pSrcRect) {
    SIZE size = GetSize();
    RECT rcDest;
    rcDest = MakeRectSize(*pPt, reinterpret_cast<const POINT&>(size));
    CRect rcPrimary = g_DisplayManager.GetPrimaryRect();
    if (IntersectRectEx(&rcPrimary, &rcDest, pDestRect)) {
        return CalcClippedSubRect(rcDest, *pDestRect, MakeRectFromSize(size), pSrcRect);
    }
    return 0;
}

// FUNCTION: DK4HD 0x140046e40
BOOL CDk4Mouse::LoadCursorG1T() {
    return LoadFromFile("res/cursor.g1t", 0, 0, 0);
}

// FUNCTION: DK4HD 0x140046ea0
BOOL CDk4Mouse::Restore() {
    CSurface::Restore();
    return LoadCursorG1T();
}

// FUNCTION: DK4HD 0x140046ef0
BOOL CDk4Mouse::Create() {
    return LoadCursorG1T();
}
