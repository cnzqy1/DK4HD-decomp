#include "CaptionSurfaceSprite.h"
#include "Base/TextArea.h"

// External Base/ helpers (Base/Balloon.cpp / AcrossGame.cpp)
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor); // 0x140034dc0
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);                            // 0x1400308a0
extern RECT ScaleRect(RECT rc, BOOL bScale);                                           // 0x14002f050

// FUNCTION: DK4HD 0x140069730
CCaptionSurfaceSprite::CCaptionSurfaceSprite() {
}

// FUNCTION: DK4HD 0x140069850
CCaptionSurfaceSprite::~CCaptionSurfaceSprite() {
}

// FUNCTION: DK4HD 0x1400699f0
BOOL CCaptionSurfaceSprite::Create() {
    CSize sizeCaption;
    sizeCaption.cx = 0x4BA;
    sizeCaption.cy = 0xA0;
    BOOL bRet = CSurface::Create(&sizeCaption);
    return bRet;
}

// FUNCTION: DK4HD 0x140069a70
const char* CCaptionSurfaceSprite::WriteText(const char* pszText) {
    CSurface_FillRectColor(this, NULL, 0xFF00FF);
    Invalidate();
    CSurfaceTextArea cWriter(this);
    cWriter.SetLineHeight(1);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ 20, 40 })));
    cWriter.SetTextColor(0xFFEAEAEA);
    cWriter.SetMargin(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ 0, 14 })));
    return cWriter.DrawText(pszText, 0, NULL);
}

// FUNCTION: DK4HD 0x140069c60
void CCaptionSurfaceSprite::Attach() {
    CSize sizeCaption;
    sizeCaption.cx = 0x4BA;
    sizeCaption.cy = 0xA0;
    CPoint posCaption;
    posCaption.x = 0x161;
    posCaption.y = 0x31B;
    RECT rc = MakeRectSize(posCaption, *reinterpret_cast<const POINT*>(&sizeCaption));
    rc = ScaleRect(rc, 1);
    CModelFlatSprite::Attach(rc, 701, NULL);
}
