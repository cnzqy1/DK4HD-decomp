#include "Base/UiLayout.h"

#include "SurfaceSpriteView.h"
#include <string.h>
class CAnimeSprite { public: CRect GetSrcRect() const; };                                // 0x140070350 (Character.cpp)
const char* CString_GetStr(const CString* pThis);  // 0x140115290 (GameMenu.cpp)
#define CStringEx_GetBuffer(p) (reinterpret_cast<const CString*>(p)->GetBuffer())  // 0x1400a82a0 (DeckRemodel.cpp)

extern CConfig g_Config; // 0x144296780

// External Base/Balloon.cpp & AcrossGame.cpp helpers
extern POINT ScalePoint(POINT pt, BOOL bScale);                                        // 0x14002efa0
extern POINT operator*(const POINT& pt, int n);                                        // 0x14002c510
extern POINT operator-(const POINT& a, const POINT& b);                                // 0x14002c590
extern RECT& OffsetRectX(RECT& rc, int dx);                                            // 0x140034340
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor); // 0x140034dc0
extern SIZE MakeSize(int cx, int cy);                                                  // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);                                    // 0x140036210
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern BOOL operator==(const SIZE& a, const SIZE& b);                                  // 0x14005ff30
extern RECT MakeRectSize(const POINT& pos, const POINT& size);                         // 0x1400308a0

#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define CSurfaceBase_FillColor(s, r, c) CSurface_FillRectColor(static_cast<CSurface*>(s), (r), (c))

// Accessor extensions for read-only headers
struct VbTable2 {
    int selfOff;
    int vbase1Off;
};

// GLOBAL: DK4HD 0x1442a9490
static int s_nBlinkTimer;

// FUNCTION: DK4HD 0x1402473d0
CModelFlatSpriteView::CModelFlatSpriteView() {
    m_pBackSurface = NULL;
    m_bCreateSub = FALSE;
    m_bIsSub = FALSE;
}

// FUNCTION: DK4HD 0x1402474e0
CSimpleFlatSpriteView::CSimpleFlatSpriteView() {
}

// FUNCTION: DK4HD 0x1402476a0
CStandardGraphicalButton::CStandardGraphicalButton()
    : m_pOwnNormal(NULL)
    , m_pOwnPressed(NULL)
    , m_pOwnOver(NULL)
    , m_strText(0, NULL)
{
    m_pSubButton = NULL;
    m_bCreateSub = FALSE;
    m_sizeFont = ScaleSize((SIZE{ 15, 30 }), TRUE);
    m_ptTextOffset = POINT{ 0, 0 };
}

// FUNCTION: DK4HD 0x140247a70
CSurfaceSpriteButton::CSurfaceSpriteButton() {
}

// FUNCTION: DK4HD 0x140247d20
CSurfaceSpriteModelButton::CSurfaceSpriteModelButton() {
    m_bEnabled = TRUE;
    m_bHighlight = FALSE;
    m_pSurfNormal = NULL;
    m_pSurfPressed = NULL;
    m_pSurfOver = NULL;
    m_nState = 4;
}

// FUNCTION: DK4HD 0x140247f90
CSurfaceSpritePushButton::CSurfaceSpritePushButton() {
}

// FUNCTION: DK4HD 0x140248290
CSurfaceSpriteRepeatButton::CSurfaceSpriteRepeatButton() {
}

// FUNCTION: DK4HD 0x140248570
CSurfaceSpriteSlideButton::CSurfaceSpriteSlideButton() {
}

// FUNCTION: DK4HD 0x1402487c0
CSurfaceSpriteStringButton::CSurfaceSpriteStringButton()
    : m_nTextAlign(0)
    , m_bCenter(TRUE)
    , m_strText(0, NULL)
{
    m_pSubButton = NULL;
    m_bCreateSub = FALSE;
    m_sizeFont = MakeSize(6, 12);
}

// FUNCTION: DK4HD 0x140248b40
CSurfaceSpriteTagButton::CSurfaceSpriteTagButton()
    : m_pSurfActive(NULL)
    , m_pSurfInactive(NULL)
    , m_pTextSprite(NULL)
    , m_strText(0, NULL)
{
    m_bSelected = FALSE;
    m_bEnabled = TRUE;
}

// FUNCTION: DK4HD 0x140248e60
CSurfaceSpriteView::CSurfaceSpriteView() {
}

// FUNCTION: DK4HD 0x140249070
CTagButtonManager::CTagButtonManager() {
    m_nActiveIndex = 0;
    m_nCount = 0;
    m_pSurfActive = NULL;
    m_pSurfInactive = NULL;
    for (int i = 0; i < 8; ++i) {
        m_apButtons[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x140249130
CModelFlatSpriteView::~CModelFlatSpriteView() {
}

// FUNCTION: DK4HD 0x140249210
CSimpleFlatSpriteView::~CSimpleFlatSpriteView() {
}

// FUNCTION: DK4HD 0x140249340
CStandardGraphicalButton::~CStandardGraphicalButton() {
    Release();
}

// FUNCTION: DK4HD 0x140249550
CSurfaceSpriteButton::~CSurfaceSpriteButton() {
}

// FUNCTION: DK4HD 0x140249710
CSurfaceSpriteModelButton::~CSurfaceSpriteModelButton() {
}

// FUNCTION: DK4HD 0x140249860
CSurfaceSpritePushButton::~CSurfaceSpritePushButton() {
}

// FUNCTION: DK4HD 0x140249a50
CSurfaceSpriteRepeatButton::~CSurfaceSpriteRepeatButton() {
}

// FUNCTION: DK4HD 0x140249c30
CSurfaceSpriteSlideButton::~CSurfaceSpriteSlideButton() {
}

// FUNCTION: DK4HD 0x140249db0
CSurfaceSpriteStringButton::~CSurfaceSpriteStringButton() {
}

// FUNCTION: DK4HD 0x140249fa0
CSurfaceSpriteTagButton::~CSurfaceSpriteTagButton() {
}

// FUNCTION: DK4HD 0x14024a170
CSurfaceSpriteView::~CSurfaceSpriteView() {
}

// FUNCTION: DK4HD 0x14024a2e0
CTagButtonManager::~CTagButtonManager() {
}

// FUNCTION: DK4HD 0x14024a300
RECT operator-(const RECT& a, const RECT& b) {
    RECT rect;
    rect.left = a.left - b.left;
    rect.top = a.top - b.top;
    rect.right = a.right - b.right;
    rect.bottom = a.bottom - b.bottom;
    return rect;
}

// FUNCTION: DK4HD 0x14024b150
void CStandardGraphicalButton::AdjustFontSize(const char* pszFile, int nIdx) {
    if (m_bCreateSub && m_pSubButton) {
        m_pSubButton->AdjustFontSize(pszFile, nIdx);
    }
    if (strcmp(pszFile, "InfoBox.dk4") == 0) {
        switch (nIdx) {
        case 17:
        case 20:
        case 41:
        case 62:
        case 104:
            m_sizeFont = ScaleSize((SIZE{ 11, 22 }), TRUE);
            break;
        case 68:
        case 71:
            m_sizeFont = ScaleSize((SIZE{ 13, 26 }), TRUE);
            break;
        case 74:
        case 77:
            m_sizeFont = ScaleSize((SIZE{ 14, 28 }), TRUE);
            break;
        }
    } else if (strcmp(pszFile, "RouteFrm.dk4") == 0) {
        switch (nIdx) {
        case 2:
        case 5:
            m_sizeFont = ScaleSize((SIZE{ 12, 24 }), TRUE);
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14024b440
void CStandardGraphicalButton::AdjustTextOffset(const char* pszFile, int nIdx) {
    if (m_bCreateSub && m_pSubButton) {
        m_pSubButton->AdjustTextOffset(pszFile, nIdx);
    }
    if (strcmp(pszFile, "InfoBox.dk4") == 0) {
        switch (nIdx) {
        case 17:
        case 20:
            m_ptTextOffset = ScalePoint(POINT{ 6, 0 }, TRUE);
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14024b540
void CTagButtonManager::ChangeActiveTag(BOOL bNext) {
    m_apButtons[m_nActiveIndex]->SetSelected(FALSE);
    int nDelta = bNext ? 1 : -1;
    m_nActiveIndex += nDelta;
    if (m_nActiveIndex < 0) {
        m_nActiveIndex += m_nCount;
    }
    if (m_nActiveIndex >= m_nCount) {
        m_nActiveIndex -= m_nCount;
    }
    m_apButtons[m_nActiveIndex]->SetSelected(TRUE);
}

// FUNCTION: DK4HD 0x14024b660
BOOL CSurfaceSpriteModelButton::ChangeSurface(CSurface* pSurfNormal, CSurface* pSurfOver, CSurface* pSurfPressed) {
    m_pSurfNormal = pSurfNormal;
    m_pSurfOver = pSurfOver;
    m_pSurfPressed = pSurfPressed;
    return UpdateSurface();
}

// FUNCTION: DK4HD 0x14024b700
BOOL CSurfaceSpriteModelButton::ChangeSurface(CSurface* pSurfNormal, CSurface* pSurfPressed) {
    m_pSurfNormal = pSurfNormal;
    m_pSurfPressed = pSurfPressed;
    return UpdateSurface();
}

// FUNCTION: DK4HD 0x14024b780
BOOL CSurfaceSpriteModelButton::ChangeState(int nState) {
    if (m_nState != nState) {
        m_nState = nState;
        return UpdateSurface();
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14024b800
void CStandardGraphicalButton::ChangeFontSize(const SIZE& size) {
    m_sizeFont = ScaleSize(size, TRUE);
    UpdateSurface();
    if (m_bCreateSub && m_pSubButton) {
        m_pSubButton->ChangeFontSize(size);
    }
}

// FUNCTION: DK4HD 0x14024b8c0
void CStandardGraphicalButton::ChangeText(const char* pszText) {
    m_strText.Create(pszText);
    UpdateSurface();
    if (m_bCreateSub && m_pSubButton) {
        m_pSubButton->ChangeText(pszText);
    }
}

// FUNCTION: DK4HD 0x14024b970
void CSurfaceSpriteStringButton::ChangeText(const char* pszText) {
    if (!IsSub() && m_pSubButton) {
        m_pSubButton->ChangeText(pszText);
    }
    m_strText.Create(pszText);
    UpdateSurface();
}

// FUNCTION: DK4HD 0x14024ba20
void CSurfaceSpriteStringButton::Close() {
    CView::Close();
    if (!IsSub() && m_pSubButton) {
        m_pSubButton->Close();
    }
}

// FUNCTION: DK4HD 0x14024bac0
BOOL CModelFlatSpriteView::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    BOOL bRet = CRectView::Create(rc, nId, pParent);
    if (bRet) {
        SIZE size = GetRectSize(rc);
        CModelFlatSprite::Attach(MakeRectSize(GetScreenPos(), *reinterpret_cast<const POINT*>(&size)), nPriority, NULL);
        CSprite::SetVisible(FALSE);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x14024bcb0
BOOL CSimpleFlatSpriteView::Create(CSurfaceBase* pSurface, int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    reinterpret_cast<CSimpleFlatSprite*>(reinterpret_cast<char*>(this) + 0x18)->SetSurface(pSurface);
    return CModelFlatSpriteView::Create(nPriority, rc, nId, pParent);
}

// FUNCTION: DK4HD 0x14024bd40
BOOL CSurfaceSpriteModelButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent, BOOL bEnabled) {
    m_bEnabled = bEnabled;
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, rc, nId, pParent);
    if (bRet) {
        ChangeState(0);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14024bdf0
BOOL CSurfaceSpriteStringButton::Create(int nPriority, const RECT& rc, CSurface* pSurfNormal, CSurface* pSurfPressed,
                                        intptr_t nId, CView* pParent, const char* pszText, BOOL bEnabled,
                                        const SIZE* pFontSize) {
    if (pFontSize) {
        m_sizeFont = *pFontSize;
    }
    m_strText.Create(pszText);
    if (m_bCreateSub && !IsSub()) {
        m_pSubButton = new CSurfaceSpriteStringButton();
        if (m_pSubButton) {
            m_pSubButton->SetSub();
            m_pSubButton->Create(nPriority, rc, pSurfNormal, pSurfPressed, nId, pParent, pszText, bEnabled, pFontSize);
        }
    }
    return CSurfaceSpriteModelButton::Create(nPriority, rc, pSurfNormal, pSurfPressed, nId, pParent, bEnabled);
}

// FUNCTION: DK4HD 0x14024c080
BOOL CSurfaceSpriteStringButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                                        const char* pszText, BOOL bEnabled, const SIZE* pFontSize) {
    if (pFontSize) {
        m_sizeFont = *pFontSize;
    }
    m_strText.Create(pszText);
    if (m_bCreateSub && !IsSub()) {
        m_pSubButton = new CSurfaceSpriteStringButton();
        if (m_pSubButton) {
            m_pSubButton->SetSub();
            m_pSubButton->SetTextAlign(GetTextAlign());
            m_pSubButton->SetCenter(IsCenter());
            m_pSubButton->Create(nPriority, rc, nId, pParent, pszText, bEnabled, pFontSize);
        }
    }
    return CSurfaceSpriteModelButton::Create(nPriority, rc, nId, pParent, bEnabled);
}

// FUNCTION: DK4HD 0x14024c2f0
BOOL CSurfaceSpriteTagButton::Create(int nPriority, const RECT& rc, CSurface* pSurfActive, CSurface* pSurfInactive,
                                     intptr_t nId, CView* pParent, const char* pszText, const RECT& rcText,
                                     const SIZE* pFontSize) {
    m_pSurfActive = pSurfActive;
    m_pSurfInactive = pSurfInactive;
    m_strText.Create(pszText);
    BOOL bRet = CRectView::Create(rc, nId, pParent);
    if (bRet) {
        CSurface::Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
        CModelFlatSprite::Attach(GetScreenRect(), nPriority, NULL);
        CSurfaceBase_FillColor(this, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(this, &POS_ZERO, -1);
        m_pTextSprite = new CSurfaceSprite();
        SIZE zeroSize = { 0, 0 };
        if (GetRectSize(rcText) == zeroSize) {
            m_pTextSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
            CSurfaceBase_FillColor(m_pTextSprite, NULL, 0xFF00FF);
            CSurfaceBase_SetColorKeyPoint(m_pTextSprite, &POS_ZERO, -1);
            m_pTextSprite->Attach(GetScreenRect(), nPriority, NULL);
        } else {
            m_pTextSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rcText))));
            CSurfaceBase_FillColor(m_pTextSprite, NULL, 0xFF00FF);
            CSurfaceBase_SetColorKeyPoint(m_pTextSprite, &POS_ZERO, -1);
            m_pTextSprite->Attach(GetScreenRect() + (rcText - rc), nPriority, NULL);
        }
        SetSelected(FALSE);
        SetEnabled(TRUE, pFontSize);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x14024c950
BOOL CSurfaceSpriteView::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    SIZE size = GetRectSize(rc);
    BOOL bRet = CSurface::Create(reinterpret_cast<const CSize*>(&size));
    if (bRet) {
        bRet = CModelFlatSpriteView::Create(nPriority, rc, nId, pParent);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x14024ca30
BOOL CTagButtonManager::Create(int nCount, const char** ppszTexts, int nType, int nPriority,
                               const RECT& rcButton, int nBaseId, CView* pParent, int nStepX,
                               const RECT& rcFirstText, int nTextStepX, const SIZE* pFontSize) {
    m_nCount = nCount;
    RECT rc;
    SIZE size = GetRectSize(rcButton);
    RECT rcText;
    SIZE textsize = GetRectSize(rcFirstText);
    int nGfxIdx = 0x17;
    switch (nType) {
    case 0:
        nGfxIdx = 0x15;
        break;
    case 1:
        nGfxIdx = 0x13;
        break;
    }
    m_pSurfActive = new CSurface();
    m_pSurfInactive = new CSurface();
    if (nType != 2) {
        m_pSurfActive->LoadFromFile("InfoBox2.dk4", nGfxIdx, 0, 0);
        m_pSurfInactive->LoadFromFile("InfoBox2.dk4", nGfxIdx + 1, 0, 0);
        switch (nType) {
        case 0:
            rc = RECT{ 0, 0x5D, 0x24C, 0x69 };
            m_pSurfActive->FillRect(&rc, 0xFF00FF);
            break;
        case 1:
            rc = RECT{ 0, 0x5B, 0xA8, 0x60 };
            m_pSurfActive->FillRect(&rc, 0xFF00FF);
            break;
        }
    } else {
        m_pSurfActive->Create((const CSize*)&size);
        m_pSurfInactive->Create((const CSize*)&size);
        DrawTagSurface(m_pSurfActive, nGfxIdx);
        DrawTagSurface(m_pSurfInactive, nGfxIdx + 1);
    }
    rc = rcButton;
    rcText = rcFirstText;
    for (int i = 0; i < m_nCount; ++i) {
        m_apButtons[i] = new CSurfaceSpriteTagButton();
        m_apButtons[i]->Create(nPriority, rc, m_pSurfActive, m_pSurfInactive, nBaseId + i,
                               pParent, ppszTexts[i], rcText, pFontSize);
        m_apButtons[i]->Open();
        OffsetRectX(rc, size.cx + nStepX);
        OffsetRectX(rcText, textsize.cx + nTextStepX);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14024d180
BOOL CStandardGraphicalButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                                      const char* pszFile, int nIdx, const char* pszText, BOOL bEnabled,
                                      const SIZE* pFontSize, BOOL bVertical) {
    if (m_bCreateSub && !IsSub()) {
        m_pSubButton = new CStandardGraphicalButton();
        if (m_pSubButton) {
            m_pSubButton->SetSub();
            m_pSubButton->Create(nPriority, rc, nId, pParent, pszFile, nIdx, pszText, bEnabled, pFontSize, bVertical);
        }
    }
    if (nIdx != -1) {
        m_pOwnNormal = new CSurface();
        m_pOwnNormal->LoadFromFile(pszFile, nIdx, 0, 0);
        m_pOwnOver = new CSurface();
        m_pOwnOver->LoadFromFile(pszFile, nIdx + 1, 0, 0);
        m_pOwnPressed = new CSurface();
        m_pOwnPressed->LoadFromFile(pszFile, nIdx + 2, 0, 0);
    }
    if (pFontSize) {
        m_sizeFont = *pFontSize;
        m_sizeFont = ScaleSize(m_sizeFont, TRUE);
    } else {
        AdjustFontSize(pszFile, nIdx);
    }
    AdjustTextOffset(pszFile, nIdx);
    m_strText.Create(pszText);
    m_bVertical = bVertical;
    return CSurfaceSpriteModelButton::Create(nPriority, rc, m_pOwnNormal, m_pOwnOver, m_pOwnPressed, nId, pParent, bEnabled);
}

// FUNCTION: DK4HD 0x14024d740
BOOL CSurfaceSpriteStringButton::Create(int nPriority, const RECT& rc, CSurface* pSurfNormal, CSurface* pSurfOver,
                                        CSurface* pSurfPressed, intptr_t nId, CView* pParent, const char* pszText,
                                        BOOL bEnabled, const SIZE* pFontSize) {
    if (pFontSize) {
        m_sizeFont = *pFontSize;
    }
    m_strText.Create(pszText);
    if (m_bCreateSub && !IsSub()) {
        m_pSubButton = new CSurfaceSpriteStringButton();
        if (m_pSubButton) {
            m_pSubButton->SetSub();
            m_pSubButton->Create(nPriority, rc, pSurfNormal, pSurfOver, pSurfPressed, nId, pParent, pszText, bEnabled, pFontSize);
        }
    }
    return CSurfaceSpriteModelButton::Create(nPriority, rc, pSurfNormal, pSurfOver, pSurfPressed, nId, pParent, bEnabled);
}

// FUNCTION: DK4HD 0x14024da00
BOOL CStandardGraphicalButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                                      const char* pszFile, int nNormalIdx, int nPressedIdx, BOOL bEnabled) {
    if (m_bCreateSub && !IsSub()) {
        m_pSubButton = new CStandardGraphicalButton();
        if (m_pSubButton) {
            m_pSubButton->SetSub();
            m_pSubButton->Create(nPriority, rc, nId, pParent, pszFile, nNormalIdx, nPressedIdx, bEnabled);
        }
    }
    if (nNormalIdx != -1) {
        m_pOwnNormal = new CSurface();
        m_pOwnNormal->LoadFromFile(pszFile, nNormalIdx, 0, 0);
    }
    if (nPressedIdx != -1) {
        m_pOwnPressed = new CSurface();
        m_pOwnPressed->LoadFromFile(pszFile, nPressedIdx, 0, 0);
    }
    return CSurfaceSpriteModelButton::Create(nPriority, rc, m_pOwnNormal, m_pOwnPressed, nId, pParent, bEnabled);
}

// FUNCTION: DK4HD 0x14024ddf0
void CModelFlatSpriteView::Release() {
    CView::Release();
    CModelFlatSprite::Detach();
}

// FUNCTION: DK4HD 0x14024de90
void CStandardGraphicalButton::Release() {
    CSurfaceSpriteModelButton::Release();
    if (m_pSubButton) {
        m_pSubButton->Release();
        delete m_pSubButton;
        m_pSubButton = NULL;
    }
    if (m_pOwnNormal) {
        m_pOwnNormal->Release();
        delete m_pOwnNormal;
        m_pOwnNormal = NULL;
    }
    if (m_pOwnPressed) {
        m_pOwnPressed->Release();
        delete m_pOwnPressed;
        m_pOwnPressed = NULL;
    }
    if (m_pOwnOver) {
        m_pOwnOver->Release();
        delete m_pOwnOver;
        m_pOwnOver = NULL;
    }
    CView::DestroyChildren();
}

// FUNCTION: DK4HD 0x14024e270
void CSurfaceSpriteModelButton::Release() {
    CSurfaceSpriteView::Release();
    m_nState = 4;
}

// FUNCTION: DK4HD 0x14024e2c0
void CSurfaceSpriteStringButton::Release() {
    CSurfaceSpriteModelButton::Release();
    if (m_pSubButton) {
        m_pSubButton->Release();
        delete m_pSubButton;
        m_pSubButton = NULL;
    }
}

// FUNCTION: DK4HD 0x14024e400
void CSurfaceSpriteTagButton::Release() {
    if (m_pTextSprite) {
        m_pTextSprite->Release();
        m_pTextSprite->Detach();
        delete m_pTextSprite;
        m_pTextSprite = NULL;
    }
    CSurface::Release();
    CModelFlatSprite::Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x14024e5a0
void CSurfaceSpriteView::Release() {
    CModelFlatSpriteView::Release();
    CSurface::Release();
}

// FUNCTION: DK4HD 0x14024e600
void CTagButtonManager::Release() {
    if (m_pSurfActive) {
        m_pSurfActive->Release();
        delete m_pSurfActive;
        m_pSurfActive = NULL;
    }
    if (m_pSurfInactive) {
        m_pSurfInactive->Release();
        delete m_pSurfInactive;
        m_pSurfInactive = NULL;
    }
}

// FUNCTION: DK4HD 0x14024e760
BOOL CStandardGraphicalButton::UpdateSurface() {
    if (m_bCreateSub && m_pSubButton) {
        m_pSubButton->UpdateSurface();
    }
    if (CSurfaceSpriteModelButton::UpdateSurface() &&
        CStringEx_GetBuffer(&m_strText) &&
        lstrlenA(CString_GetStr(&m_strText)) > 0)
    {
        CSurfaceTextArea cTextArea(this);
        cTextArea.SetFontSize(reinterpret_cast<const CSize*>(&m_sizeFont));
        cTextArea.SetTextColor(IsEnabled() ? ((m_nState == 1) ? 0xFFEAEAEA : 0xFFF0F0F0) : 0xFF191919);
        cTextArea.SetRect(reinterpret_cast<const CAnimeSprite*>(
            reinterpret_cast<char*>(this) + (*reinterpret_cast<const VbTable2* const*>(reinterpret_cast<char*>(this) + 0x98))->vbase1Off + 0x98
        )->GetSrcRect());
        cTextArea.DrawTextCenter(CString_GetStr(&m_strText), m_bVertical, *reinterpret_cast<const CPoint*>(&m_ptTextOffset), NULL);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14024ea50
BOOL CSurfaceSpriteModelButton::UpdateSurface() {
    BOOL bRet = FALSE;
    if (CSurfaceBase::IsValid()) {
        CSurface* pSurf = m_pSurfNormal;
        if (m_nState == 2 && m_pSurfPressed) {
            pSurf = m_pSurfPressed;
        } else if ((m_nState == 3 || m_nState == 1) && m_pSurfOver) {
            pSurf = m_pSurfOver;
        }
        if (pSurf) {
            CopyFrom(pSurf, NULL, NULL);
        } else {
            const int nSmallLeft = 16;
            const int nSmallRight = 16;
            const int nLargeBorder = 106;
            const int nLargeMinH = 68;
            const int nLargeMinW = 212;
            (void)nSmallLeft;
            (void)nSmallRight;
            (void)nLargeBorder;
            (void)nLargeMinH;
            (void)nLargeMinW;
            SIZE size = CSurfaceBase::GetSize();
            int nType = 0;
            int nMinW = (int)(212.0f * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
            int nMinH = (int)(68.0f * (1.0f * (float)g_Config.m_nScreenHeight / 1080.0f));
            int nBorderW = 0;
            if (m_nState == 3 || m_nState == 1) {
                if (size.cy < nMinH || size.cx < nMinW) {
                    nBorderW = (int)(16.0f * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
                    nType = (m_bHighlight == 0) ? 0 : 1;
                } else {
                    nBorderW = (int)(106.0f * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
                    nType = 3;
                }
            } else {
                if (size.cy < nMinH || size.cx < nMinW) {
                    nBorderW = (int)(16.0f * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
                    nType = (m_bHighlight == 0) ? 0 : 1;
                } else {
                    nBorderW = (int)(106.0f * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
                    nType = (m_nState == 2) ? 4 : 2;
                }
            }
            RECT rcMiddle;
            rcMiddle.left = nBorderW;
            rcMiddle.top = 0;
            rcMiddle.right = size.cx - nBorderW;
            rcMiddle.bottom = size.cy;
            RECT rcLeft;
            rcLeft.left = 0;
            rcLeft.top = 0;
            rcLeft.right = nBorderW;
            rcLeft.bottom = size.cy;
            RECT rcRight;
            rcRight.left = size.cx - nBorderW;
            rcRight.top = 0;
            rcRight.right = size.cx;
            rcRight.bottom = size.cy;
            CopyFrom(g_ScreenEffect.GetInfoBox(nType, 1), &rcMiddle, NULL);
            CopyFrom(g_ScreenEffect.GetInfoBox(nType, 0), &rcLeft, NULL);
            CopyFrom(g_ScreenEffect.GetInfoBox(nType, 2), &rcRight, NULL);
        }
        bRet = TRUE;
        Invalidate();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x14024f0e0
BOOL CSurfaceSpriteStringButton::UpdateSurface() {
    if (!IsSub() && m_pSubButton) {
        m_pSubButton->UpdateSurface();
    }
    if (CSurfaceSpriteModelButton::UpdateSurface() &&
        CStringEx_GetBuffer(&m_strText) &&
        lstrlenA(CString_GetStr(&m_strText)) > 0)
    {
        CSurfaceTextArea cTextArea(this);
        cTextArea.SetFontSize(reinterpret_cast<const CSize*>(&m_sizeFont));
        cTextArea.SetTextColor(IsEnabled() ? ((m_nState == 1) ? 0xFFEAEAEA : 0xFFF0F0F0) : 0xFF191919);
        reinterpret_cast<CTextArea*>(&cTextArea)->SetField1C(m_nTextAlign);
        if (m_bCenter) {
            cTextArea.DrawTextCenter(CString_GetStr(&m_strText), FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
        } else {
            reinterpret_cast<CTextArea*>(&cTextArea)->SetPosXY(m_sizeFont.cx * 3, (int)((float)m_sizeFont.cy * 0.6f));
            cTextArea.DrawText(CString_GetStr(&m_strText), FALSE, NULL);
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14024f440
BOOL DrawGoldRoadHeader(CSurface* pSurface) {
    if (pSurface) {
        CSurface* pHeader = new CSurface();
        pHeader->LoadFromFile("GoldRoad.dk4", 4, 0, 0);
        SIZE sizeFrame = pSurface->GetSize();
        SIZE sizeHeader = pHeader->GetSize();
        int nRightDstX = sizeFrame.cx - sizeFrame.cy;
        int nRightSrcX = sizeHeader.cx - sizeHeader.cy;
        int nMidDstX = nRightDstX / 2;
        int nMidSrcX = nRightSrcX / 2;
        RECT rcDest;
        RECT rcSrc;
        rcDest = MakeRectWH(0, 0, sizeFrame.cy, sizeFrame.cy);
        rcSrc = MakeRectWH(0, 0, sizeHeader.cy, sizeHeader.cy);
        pSurface->CopyFrom(pHeader, &rcDest, &rcSrc);

        rcDest = MakeRectWH(nRightDstX, 0, sizeFrame.cy, sizeFrame.cy);
        rcSrc = MakeRectWH(nRightSrcX, 0, sizeHeader.cy, sizeHeader.cy);
        pSurface->CopyFrom(pHeader, &rcDest, &rcSrc);

        rcDest = MakeRectWH(nMidDstX, 0, sizeFrame.cy, sizeFrame.cy);
        rcSrc = MakeRectWH(nMidSrcX, 0, sizeHeader.cy, sizeHeader.cy);
        pSurface->CopyFrom(pHeader, &rcDest, &rcSrc);

        rcDest = MakeRectWH(sizeFrame.cy, 0, nMidDstX - sizeFrame.cy, sizeFrame.cy);
        rcSrc = MakeRectWH(sizeHeader.cy, 0, nMidSrcX - sizeHeader.cy, sizeHeader.cy);
        pSurface->CopyFrom(pHeader, &rcDest, &rcSrc);

        rcDest = MakeRectWH(nMidDstX + sizeFrame.cy, 0, nRightDstX - nMidDstX - sizeFrame.cy, sizeFrame.cy);
        rcSrc = MakeRectWH(nMidSrcX + sizeHeader.cy, 0, nRightSrcX - nMidSrcX - sizeHeader.cy, sizeHeader.cy);
        pSurface->CopyFrom(pHeader, &rcDest, &rcSrc);

        if (pHeader) {
            pHeader->Release();
            delete pHeader;
            pHeader = NULL;
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14024fc00
BOOL CModelFlatSpriteView::Draw(CRenderTarget* pTarget) {
    RECT rcDest;
    if (pTarget->IntersectClipRect(GetDestRect(), &rcDest)) {
        RECT rcSurface;
        if (CalcClippedSubRect(GetDestRect(), rcDest,
                               reinterpret_cast<const CAnimeSprite*>(
                                   reinterpret_cast<char*>(this) + (*reinterpret_cast<const VbTable2* const*>(this))->vbase1Off
                               )->GetSrcRect(),
                               &rcSurface))
        {
            if (m_pBackSurface) {
                RECT _rcSrc = m_pBackSurface->GetRect();
                if (CalcClippedSubRect(GetDestRect(), rcDest,
                                       reinterpret_cast<const CAnimeSprite*>(
                                           reinterpret_cast<char*>(this) + (*reinterpret_cast<const VbTable2* const*>(this))->vbase1Off
                                       )->GetSrcRect(),
                                       &_rcSrc))
                {
                    if (m_pBackSurface->IsColorKeyValid()) {
                        pTarget->Blt(m_pBackSurface, &rcDest, &_rcSrc, 0x1008000, NULL);
                    } else {
                        pTarget->Blt(m_pBackSurface, &rcDest, &_rcSrc, 0x1000000, NULL);
                    }
                }
            }
            if (GetSurface()->IsColorKeyValid()) {
                return pTarget->Blt(GetSurface(), &rcDest, &rcSurface, 0x1008000, NULL);
            } else {
                return pTarget->Blt(GetSurface(), &rcDest, &rcSurface, 0x1000000, NULL);
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1402501b0
BOOL DrawInfoBoxFrame(CSurface* pSurface) {
    if (pSurface) {
        SIZE sizeFrame = pSurface->GetSize();
        SIZE size = ScaleSize((SIZE{ 0x78, 0x78 }), TRUE);
        RECT rc;
        rc = MakeRectSize(POS_ZERO, *reinterpret_cast<const POINT*>(&size));
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x30, &rc, NULL, 0, 0);

        rc = MakeRectWH(size.cx, 0, sizeFrame.cx - size.cx * 2, size.cy);
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x31, &rc, NULL, 0, 0);

        rc = MakeRectWH(sizeFrame.cx - size.cx, 0, size.cx, size.cy);
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x32, &rc, NULL, 0, 0);

        rc = MakeRectWH(0, size.cy, size.cx, sizeFrame.cy - size.cy * 2);
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x33, &rc, NULL, 0, 0);

        rc = MakeRectSize(*reinterpret_cast<const POINT*>(&size), *reinterpret_cast<const POINT*>(&sizeFrame) - (*reinterpret_cast<const POINT*>(&size) * 2));
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x34, &rc, NULL, 0, 0);

        rc = MakeRectWH(sizeFrame.cx - size.cx, size.cy, size.cx, sizeFrame.cy - size.cy * 2);
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x35, &rc, NULL, 0, 0);

        rc = MakeRectWH(0, sizeFrame.cy - size.cy, size.cx, size.cy);
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x36, &rc, NULL, 0, 0);

        rc = MakeRectWH(size.cx, sizeFrame.cy - size.cy, sizeFrame.cx - size.cx * 2, size.cy);
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x37, &rc, NULL, 0, 0);

        rc = MakeRectWH(sizeFrame.cx - size.cx, sizeFrame.cy - size.cy, size.cx, size.cy);
        pSurface->LoadG1TEx("InfoBox2.dk4", 0x38, &rc, NULL, 0, 0);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1402509e0
void CSurfaceSpriteModelButton::Update() {
    if (m_nState == 3 && m_bCreateSub) {
        if (!m_bBlinkActive) {
            m_bBlinkActive = TRUE;
            m_nAlpha = 0xFF;
            m_bBlinkFadeOut = TRUE;
            s_nBlinkTimer = 0;
        }
        if (m_bBlinkFadeOut) {
            m_nAlpha -= 12;
            if (m_nAlpha < 0) {
                m_bBlinkFadeOut = (s_nBlinkTimer >= 5) ? FALSE : TRUE;
                m_nAlpha = 0;
            }
        } else {
            m_nAlpha += 10;
            if (m_nAlpha > 0xFF) {
                m_bBlinkFadeOut = (s_nBlinkTimer >= 5) ? TRUE : FALSE;
                m_nAlpha = 0xFF;
            }
        }
        if (s_nBlinkTimer >= 5) {
            s_nBlinkTimer = 0;
        } else {
            ++s_nBlinkTimer;
        }
        Invalidate();
    } else if (m_nAlpha != 0xFF) {
        m_bBlinkActive = FALSE;
        m_nAlpha = 0xFF;
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140250c60
CSurface* CScreenEffect::GetInfoBox(int nType, int nPart) {
    return m_apInfoBox[nType][nPart];
}

// FUNCTION: DK4HD 0x140250d00
BOOL CSurfaceSpriteTagButton::CanFocus() {
    return m_bEnabled;
}

// FUNCTION: DK4HD 0x140250d50
BOOL CModelFlatSpriteView::HitTest(const POINT& pos) {
    if (IsDrawable()) {
        return CRectView::HitTest(pos);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140250e20
BOOL CSurfaceSpriteModelButton::HitTest(const POINT& pos) {
    if (IsEnabled()) {
        return CRectView::HitTest(pos);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140250f20
BOOL CSurfaceSpriteModelButton::OnFocus(BOOL bFocus) {
    CView::OnFocus(bFocus);
    ChangeState(bFocus ? 3 : 0);
    UpdateSurface();
    return TRUE;
}

// FUNCTION: DK4HD 0x140251030
void CModelFlatSpriteView::OnClose() {
    CView::OnClose();
    CSprite::SetVisible(FALSE);
}

// FUNCTION: DK4HD 0x140251140
void CModelFlatSpriteView::OnMove() {
    CModelFlatSprite::SetPos(GetScreenPos());
    CRectView::OnMove();
}

// FUNCTION: DK4HD 0x140251200
void CSurfaceSpriteButton::OnMouseOver(BOOL bOver) {
    if (m_nState != 3) {
        ChangeState(bOver ? 1 : 0);
    }
    CButton::OnMouseOver(bOver);
}

// FUNCTION: DK4HD 0x1402512e0
void CSurfaceSpriteSlideButton::OnMouseOver(BOOL bOver) {
    ChangeState(bOver ? 1 : 0);
    if (bOver) {
        GetOverMarker()->ShowType(GetScreenRect(), IsFocus() ? 2 : 1, static_cast<CView*>(this), 0x259);
    } else {
        GetOverMarker()->Release();
    }
    CView::OnMouseOver(bOver);
}

// FUNCTION: DK4HD 0x140251520
void CModelFlatSpriteView::OnOpen() {
    CView::OnOpen();
    CSprite::SetVisible(TRUE);
}

// FUNCTION: DK4HD 0x1402515b0
void CSurfaceSpriteTagButton::OnTrigger(const STriggerState* pState) {
    STriggerState sNewState(pState->m_nState, m_bEnabled ? 0x0F : 2, pState->m_pos);
    CButton::OnTrigger(&sNewState);
}

// FUNCTION: DK4HD 0x1402516e0
void CSurfaceSpriteButton::OnPressStateChanged(BOOL bPressed) {
    if (bPressed) {
        ChangeState(2);
    } else {
        ChangeState(IsFocus() ? 3 : 0);
    }
    CButton::OnPressStateChanged(bPressed);
}

// FUNCTION: DK4HD 0x1402517e0
void CSurfaceSpriteSlideButton::OnSlideStateChanged(BOOL bSliding) {
    if (bSliding) {
        ChangeState(2);
    } else {
        ChangeState(IsFocus() ? 3 : 0);
    }
    CSlideButton::OnSlideStateChanged(bSliding);
}

// FUNCTION: DK4HD 0x14011da60
BOOL CSurfaceSpriteStringButton::CanFocus() {
    if (!IsEnabled()) {
        return FALSE;
    }
    return CView::CanFocus();
}

// FUNCTION: DK4HD 0x1402518b0
void CSurfaceSpriteStringButton::Open() {
    if (!IsSub() && m_pSubButton) {
        m_pSubButton->Open();
    }
    CView::Open();
}

// FUNCTION: DK4HD 0x140251950
void CSurfaceSpriteTagButton::SetSelected(BOOL bSelected) {
    CSurfaceBase_FillColor(this, NULL, 0xFF00FF);
    m_bSelected = bSelected;
    if (m_bSelected) {
        CopyFrom(m_pSurfActive, NULL, NULL);
    } else {
        CopyFrom(m_pSurfInactive, NULL, NULL);
    }
    Invalidate();
}

// FUNCTION: DK4HD 0x140251a60
void CTagButtonManager::SetActiveTag(int nIndex) {
    m_apButtons[m_nActiveIndex]->SetSelected(FALSE);
    m_nActiveIndex = nIndex;
    m_apButtons[m_nActiveIndex]->SetSelected(TRUE);
}

// FUNCTION: DK4HD 0x140251af0
void CSurfaceSpriteModelButton::SetHighlight(BOOL bHighlight) {
    BOOL bChanged = (m_bHighlight != bHighlight) ? TRUE : FALSE;
    m_bHighlight = bHighlight;
    if (bChanged) {
        UpdateSurface();
    }
}

// FUNCTION: DK4HD 0x140251b90
void DrawTagSurface(CSurface* pSurface, int nIdx) {
    SIZE size = pSurface->GetSize();
    CSurface* pSrc = new CSurface();
    CSurfaceBase_FillColor(pSurface, NULL, 0xFF00FF);
    pSrc->LoadFromFile("InfoBox2.dk4", nIdx, 0, 0);

    RECT rcDst = MakeRectWH(0, 0, 16, 16);
    RECT rcSrc = MakeRectWH(0, 0, 16, 16);
    pSurface->CopyFrom(pSrc, &rcDst, &rcSrc);

    rcDst = MakeRectWH(size.cx - 16, 0, 16, 16);
    rcSrc = MakeRectWH(32, 0, 16, 16);
    pSurface->CopyFrom(pSrc, &rcDst, &rcSrc);

    rcDst = MakeRectWH(16, 0, size.cx - 32, 16);
    rcSrc = MakeRectWH(16, 0, 16, 16);
    pSurface->CopyFrom(pSrc, &rcDst, &rcSrc);

    if (pSrc) {
        pSrc->Release();
        delete pSrc;
        pSrc = NULL;
    }
}

// FUNCTION: DK4HD 0x140252080
#pragma warning(push)
#pragma warning(disable: 4717)
void CSurfaceSpriteTagButton::SetPos(const POINT& pt) {
    CRectView::Move(pt);
    SetPos(GetScreenPos());
    m_pTextSprite->SetPos(GetScreenPos());
}
#pragma warning(pop)

// FUNCTION: DK4HD 0x140252220
void CStandardGraphicalButton::Move(const POINT& pos) {
    if (m_pSubButton) {
        m_pSubButton->Move(pos);
    }
    CRectView::Move(pos);
}

// FUNCTION: DK4HD 0x140252330
void CSurfaceSpriteTagButton::SetEnabled(BOOL bEnabled, const SIZE* pFontSize) {
    m_bEnabled = bEnabled;
    CSurfaceBase_FillColor(m_pTextSprite, NULL, 0xFF00FF);
    CSurfaceTextArea cWriter(m_pTextSprite);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(pFontSize));
    cWriter.SetTextColor(m_bEnabled ? 0xFFEAEAEA : 0xFF808080);
    cWriter.DrawTextCenter(CString_GetStr(&m_strText), FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    m_pTextSprite->Invalidate();
}

// FUNCTION: DK4HD 0x140252570
void CSurfaceSpriteStringButton::SetTextAlign(int nAlign) {
    if (m_pSubButton) {
        m_pSubButton->SetTextAlign(nAlign);
    }
    m_nTextAlign = nAlign;
}

// FUNCTION: DK4HD 0x1402525f0
void CTextArea::SetField1C(int nVal) {
    m_nField1C = nVal;
}

// FUNCTION: DK4HD 0x140252610
BOOL Unused_140252610() {
    return FALSE;
}
