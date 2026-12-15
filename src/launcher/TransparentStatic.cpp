#include "stdafx.h"
#include "TransparentStatic.h"

// FUNCTION: LAUNCHER 0x4308a0
CTransparentStatic::CTransparentStatic() {
}

// FUNCTION: LAUNCHER 0x4308d0
CTransparentStatic::~CTransparentStatic() {
}

// FUNCTION: LAUNCHER 0x4309c0
BEGIN_MESSAGE_MAP(CTransparentStatic, CStatic)
    ON_MESSAGE(WM_SETTEXT, &CTransparentStatic::OnSetText)
END_MESSAGE_MAP()

// FUNCTION: LAUNCHER 0x4309e0
LRESULT CTransparentStatic::OnSetText(WPARAM wParam, LPARAM lParam) {
    LRESULT Result = Default();
    CRect Rect(0, 0, 0, 0);
    GetClientRect(&Rect);
    MapWindowPoints(GetParent(), &Rect);
    GetParent()->InvalidateRect(&Rect);
    GetParent()->UpdateWindow();
    return Result;
}
