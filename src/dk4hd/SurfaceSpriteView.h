#pragma once

#include "View.h"
#include "ScreenEffect.h"
#include "Base/Config.h"
#include "Base/String.h"
#include "Base/SurfaceSprite.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

RECT operator-(const RECT& a, const RECT& b); // 0x14024a300
BOOL DrawGoldRoadHeader(CSurface* pSurface);  // 0x14024f440
BOOL DrawInfoBoxFrame(CSurface* pSurface);    // 0x1402501b0
void DrawTagSurface(CSurface* pSurface, int nIdx); // 0x140251b90

class CModelFlatSpriteView : public virtual CModelFlatSprite, public virtual CRectView {
public:
    CModelFlatSpriteView();                                     // 0x1402473d0
    virtual ~CModelFlatSpriteView();                            // 0x140249130

    // CModelFlatSprite override
    virtual BOOL Draw(CRenderTarget* pTarget);                  // 0x14024fc00

    // CView / CRectView overrides
    virtual void OnOpen();                                      // 0x140251520
    virtual void OnClose();                                     // 0x140251030
    virtual BOOL HitTest(const POINT& pos);                     // 0x140250d50
    virtual void OnMove();                                      // 0x140251140
    virtual void Release();                                     // 0x14024ddf0

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent); // 0x14024bac0

    BOOL IsSub() const { return m_bIsSub; }                     // 0x140250eb0
    void SetSub() { m_bIsSub = TRUE; }                          // 0x140252310
    void SetCreateSub(BOOL bCreateSub) { m_bCreateSub = bCreateSub; } // 0x140144520
    void SetBackSurface(CSurfaceBase* pSurface) { m_pBackSurface = pSurface; } // 0x1400bb800

    CSurfaceBase* m_pBackSurface;   // +0x08
    BOOL m_bCreateSub;              // +0x10
    BOOL m_bIsSub;                  // +0x14
};
static_assert(sizeof(CModelFlatSpriteView) == 0x110, "CModelFlatSpriteView size");

class CSimpleFlatSpriteView : public CModelFlatSpriteView, public CSimpleFlatSprite {
public:
    CSimpleFlatSpriteView();                                    // 0x1402474e0
    virtual ~CSimpleFlatSpriteView();                           // 0x140249210

    BOOL Create(CSurfaceBase* pSurface, int nPriority, const RECT& rc, intptr_t nId, CView* pParent); // 0x14024bcb0
};
static_assert(sizeof(CSimpleFlatSpriteView) == 0x120, "CSimpleFlatSpriteView size");

class CSurfaceSpriteView : public CModelFlatSpriteView, public CSurfaceSprite {
public:
    CSurfaceSpriteView();                                       // 0x140248e60
    virtual ~CSurfaceSpriteView();                              // 0x14024a170

    virtual void Release();                                     // 0x14024e5a0

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent); // 0x14024c950
};
static_assert(sizeof(CSurfaceSpriteView) == 0x1A8, "CSurfaceSpriteView size");

class CSurfaceSpriteModelButton : public CSurfaceSpriteView {
public:
    CSurfaceSpriteModelButton();                                // 0x140247d20
    virtual ~CSurfaceSpriteModelButton();                       // 0x140249710

    virtual void Release();                                     // 0x14024e270
    virtual BOOL UpdateSurface();                               // slot 11 (+0x58) 0x14024ea50
    virtual void Update();                                      // 0x1402509e0
    virtual BOOL CanFocus() { return m_bEnabled; }              // 0x14006e250
    virtual BOOL HitTest(const POINT& pos);                     // 0x140250e20
    virtual BOOL OnFocus(BOOL bFocus);                          // 0x140250f20

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent, BOOL bEnabled); // 0x14024bd40
    BOOL Create(int nPriority, const RECT& rc, CSurface* pSurfNormal, CSurface* pSurfPressed,
                intptr_t nId, CView* pParent, BOOL bEnabled) {  // 0x14006cc50
        m_pSurfNormal = pSurfNormal;
        m_pSurfPressed = pSurfPressed;
        return Create(nPriority, rc, nId, pParent, bEnabled);
    }
    BOOL Create(int nPriority, const RECT& rc, CSurface* pSurfNormal, CSurface* pSurfOver,
                CSurface* pSurfPressed, intptr_t nId, CView* pParent, BOOL bEnabled) { // 0x140181a40
        m_pSurfNormal = pSurfNormal;
        m_pSurfOver = pSurfOver;
        m_pSurfPressed = pSurfPressed;
        return Create(nPriority, rc, nId, pParent, bEnabled);
    }

    BOOL ChangeSurface(CSurface* pSurfNormal, CSurface* pSurfOver, CSurface* pSurfPressed); // 0x14024b660
    BOOL ChangeSurface(CSurface* pSurfNormal, CSurface* pSurfPressed);                      // 0x14024b700
    BOOL ChangeState(int nState);                                                           // 0x14024b780
    void SetHighlight(BOOL bHighlight);                                                     // 0x140251af0

    BOOL IsEnabled() const { return m_bEnabled; }               // 0x14011dc30
    void SetEnabled(BOOL bEnabled) { m_bEnabled = bEnabled; }   // 0x14011f770
    // FUNCTION: DK4HD 0x1401a85f0
    int GetState() const { return m_nState; }

    BOOL m_bEnabled;            // +0xB0
    BOOL m_bHighlight;          // +0xB4
    CSurface* m_pSurfNormal;    // +0xB8
    CSurface* m_pSurfPressed;   // +0xC0
    CSurface* m_pSurfOver;      // +0xC8
    int m_nState;               // +0xD0
    BOOL m_bBlinkActive;        // +0xD4
    BOOL m_bBlinkFadeOut;       // +0xD8
};
static_assert(sizeof(CSurfaceSpriteModelButton) == 0x1D8, "CSurfaceSpriteModelButton size");

class CSurfaceSpriteButton : public CSurfaceSpriteModelButton, public virtual CButton {
public:
    CSurfaceSpriteButton();                                     // 0x140247a70
    virtual ~CSurfaceSpriteButton();                            // 0x140249550

    virtual BOOL OnFocus(BOOL bFocus) {                         // 0x14006e520
        CButton::OnFocus(bFocus);
        ChangeState(bFocus ? 3 : 0);
        UpdateSurface();
        return TRUE;
    }
    virtual void OnMouseOver(BOOL bOver);                       // 0x140251200
    virtual void OnPressStateChanged(BOOL bPressed);            // 0x1402516e0
};
static_assert(sizeof(CSurfaceSpriteButton) == 0x1F8, "CSurfaceSpriteButton size");

class CSurfaceSpritePushButton : public CSurfaceSpriteButton, public CPushButton {
public:
    CSurfaceSpritePushButton();                                 // 0x140247f90
    virtual ~CSurfaceSpritePushButton();                        // 0x140249860

    virtual BOOL OnFocus(BOOL bFocus) {                         // 0x14006e610
        CSurfaceSpriteButton::OnFocus(bFocus);
        return TRUE;
    }
    virtual void OnMouseOver(BOOL bOver) {                      // 0x14006e740
        CSurfaceSpriteButton::OnMouseOver(bOver);
    }

    using CRectView::GetPos;
};
static_assert(sizeof(CSurfaceSpritePushButton) == 0x208, "CSurfaceSpritePushButton size");

class CSurfaceSpriteRepeatButton : public CSurfaceSpriteButton, public CRepeatButton {
public:
    CSurfaceSpriteRepeatButton();                               // 0x140248290
    virtual ~CSurfaceSpriteRepeatButton();                      // 0x140249a50
};
static_assert(sizeof(CSurfaceSpriteRepeatButton) == 0x208, "CSurfaceSpriteRepeatButton size");

class CSurfaceSpriteSlideButton : public CSurfaceSpriteModelButton, public CSlideButton {
public:
    CSurfaceSpriteSlideButton();                                // 0x140248570
    virtual ~CSurfaceSpriteSlideButton();                       // 0x140249c30

    virtual void OnMouseOver(BOOL bOver);                       // 0x1402512e0
    virtual void OnSlideStateChanged(BOOL bSliding);            // 0x1402517e0
};
static_assert(sizeof(CSurfaceSpriteSlideButton) == 0x208, "CSurfaceSpriteSlideButton size");

class CSurfaceSpriteStringButton : public CSurfaceSpritePushButton {
public:
    CSurfaceSpriteStringButton();                               // 0x1402487c0
    virtual ~CSurfaceSpriteStringButton();                      // 0x140249db0

    virtual void Release();                                     // 0x14024e2c0
    virtual BOOL UpdateSurface();                               // 0x14024f0e0
    virtual BOOL CanFocus();                                    // 0x14011da60

    void ChangeText(const char* pszText);                       // 0x14024b970
    void Close();                                               // 0x14024ba20
    void Open();                                                // 0x1402518b0

    BOOL Create(int nPriority, const RECT& rc, CSurface* pSurfNormal, CSurface* pSurfPressed,
                intptr_t nId, CView* pParent, const char* pszText, BOOL bEnabled,
                const SIZE* pFontSize);                         // 0x14024bdf0
    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                const char* pszText, BOOL bEnabled, const SIZE* pFontSize); // 0x14024c080
    BOOL Create(int nPriority, const RECT& rc, CSurface* pSurfNormal, CSurface* pSurfOver,
                CSurface* pSurfPressed, intptr_t nId, CView* pParent, const char* pszText,
                BOOL bEnabled, const SIZE* pFontSize);          // 0x14024d740

    void SetTextAlign(int nAlign);                              // 0x140252570
    int GetTextAlign() const { return m_nTextAlign; }           // 0x140250ed0
    BOOL IsCenter() const { return m_bCenter; }                 // 0x140250d20
    void SetCenter(BOOL bCenter) {                              // 0x1401444a0
        if (m_pSubButton) {
            m_pSubButton->SetCenter(bCenter);
        }
        m_bCenter = bCenter;
    }

    int m_nTextAlign;                           // +0xF0
    BOOL m_bCenter;                             // +0xF4
    CString m_strText;                          // +0xF8
    SIZE m_sizeFont;                            // +0x110
    CSurfaceSpriteStringButton* m_pSubButton;   // +0x118
};
static_assert(sizeof(CSurfaceSpriteStringButton) == 0x238, "CSurfaceSpriteStringButton size");

class CStandardGraphicalButton : public CSurfaceSpritePushButton {
public:
    CStandardGraphicalButton();                                 // 0x1402476a0
    virtual ~CStandardGraphicalButton();                        // 0x140249340

    virtual void Release();                                     // 0x14024de90
    virtual BOOL UpdateSurface();                               // 0x14024e760
    virtual void Move(const POINT& pos);                        // 0x140252220

    void AdjustFontSize(const char* pszFile, int nIdx);         // 0x14024b150
    void AdjustTextOffset(const char* pszFile, int nIdx);       // 0x14024b440
    void ChangeFontSize(const SIZE& size);                      // 0x14024b800
    void ChangeText(const char* pszText);                       // 0x14024b8c0

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                const char* pszFile, int nIdx, const char* pszText, BOOL bEnabled,
                const SIZE* pFontSize, BOOL bVertical);         // 0x14024d180
    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                const char* pszFile, int nNormalIdx, int nPressedIdx, BOOL bEnabled); // 0x14024da00

    CSurface* m_pOwnNormal;                     // +0xF0
    CSurface* m_pOwnPressed;                    // +0xF8
    CSurface* m_pOwnUnused100;                  // +0x100
    CSurface* m_pOwnOver;                       // +0x108
    CString m_strText;                          // +0x110
    SIZE m_sizeFont;                            // +0x128
    BOOL m_bVertical;                           // +0x130
    POINT m_ptTextOffset;                       // +0x134
    CStandardGraphicalButton* m_pSubButton;     // +0x140
};
static_assert(sizeof(CStandardGraphicalButton) == 0x260, "CStandardGraphicalButton size");

class CSurfaceSpriteTagButton : public CSurfaceSprite, public CPushButton {
public:
    CSurfaceSpriteTagButton();                                  // 0x140248b40
    virtual ~CSurfaceSpriteTagButton();                         // 0x140249fa0

    virtual void Release();                                     // 0x14024e400
    virtual void SetPos(const POINT& pt);                       // 0x140252080
    virtual BOOL CanFocus();                                    // 0x140250d00
    virtual void OnTrigger(const STriggerState* pState);        // 0x1402515b0

    BOOL Create(int nPriority, const RECT& rc, CSurface* pSurfActive, CSurface* pSurfInactive,
                intptr_t nId, CView* pParent, const char* pszText, const RECT& rcText,
                const SIZE* pFontSize);                         // 0x14024c2f0
    void SetSelected(BOOL bSelected);                           // 0x140251950
    void SetEnabled(BOOL bEnabled, const SIZE* pFontSize);      // 0x140252330

    CSurface* m_pSurfActive;        // +0xA8
    CSurface* m_pSurfInactive;      // +0xB0
    CSurfaceSprite* m_pTextSprite;  // +0xB8
    CString m_strText;              // +0xC0
    BOOL m_bSelected;               // +0xD8
    BOOL m_bEnabled;                // +0xDC
};
static_assert(sizeof(CSurfaceSpriteTagButton) == 0x1F0, "CSurfaceSpriteTagButton size");

class CTagButtonManager {
public:
    CTagButtonManager();                                        // 0x140249070
    virtual ~CTagButtonManager();                               // 0x14024a2e0

    void ChangeActiveTag(BOOL bNext);                           // 0x14024b540
    BOOL Create(int nCount, const char** ppszTexts, int nType, int nPriority,
                const RECT& rcButton, int nBaseId, CView* pParent, int nStepX,
                const RECT& rcText, int nTextStepX, const SIZE* pFontSize); // 0x14024ca30
    void Release();                                             // 0x14024e600
    void SetActiveTag(int nIndex);                              // 0x140251a60

    int m_nActiveIndex;                     // +0x08
    int m_nCount;                           // +0x0C
    CSurfaceSpriteTagButton* m_apButtons[8];// +0x10
    CSurface* m_pSurfActive;                // +0x50
    CSurface* m_pSurfInactive;              // +0x58
};
static_assert(sizeof(CTagButtonManager) == 0x60, "CTagButtonManager size");

#pragma warning(pop)
