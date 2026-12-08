#pragma once

#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CArrowButton : public CSurfaceSpriteRepeatButton {
public:
    CArrowButton();                                                            // 0x140207660
    virtual ~CArrowButton();                                                   // 0x140207e40

    virtual BOOL CanFocus() { return FALSE; }                                  // 0x14020b3a0
};
static_assert(sizeof(CArrowButton) == 0x208, "CArrowButton size");

class CScrollBox : public CSurfaceSpriteSlideButton {
public:
    CScrollBox(BOOL bBlink);                                                   // 0x140207be0
    virtual ~CScrollBox();                                                     // 0x140208180

    virtual void Update();                                                     // 0x14020a4f0
    virtual BOOL CanFocus() { return FALSE; }                                  // 0x14020b3d0
    virtual void OnMouseOver(BOOL bOver);                                      // 0x14020bc40

    using CRectView::GetPos;

    BOOL m_bBlink;                                                             // +0x110
    BOOL m_bOver;                                                              // +0x114
    int m_nBlinkCount;                                                         // +0x118
};
static_assert(sizeof(CScrollBox) == 0x218, "CScrollBox size");

class CScrollBar {
public:
    CScrollBar();                                                              // 0x140207920
    virtual void OnChangePos() {}                                              // 0x14020bd00
    virtual ~CScrollBar();                                                     // 0x140208000

    int GetMaxPos() const;                                                     // 0x14020a5e0
    BOOL Init(int nTotal, int nPage, int nPos);                                // 0x14020a880
    BOOL IsEnable() const { return m_bEnabled; }                               // 0x14020b400
    int GetTotal() const { return m_nTotal; }                                  // 0x14013c770
    int GetPage() const { return m_nPage; }                                    // 0x14013cda0
    int GetPos() const { return m_nPos; }                                      // 0x14013ce60
    BOOL PageDown();                                                           // 0x14020b480
    BOOL PageUp();                                                             // 0x14020b4d0
    BOOL LineDown(int nStep);                                                  // 0x14020b530
    BOOL LineUp(int nStep);                                                    // 0x14020b580
    BOOL SetPos(int nPos);                                                     // 0x14020c020

    BOOL m_bEnabled;                                                           // +0x08
    int m_nTotal;                                                              // +0x0C
    int m_nPage;                                                               // +0x10
    int m_nPos;                                                                // +0x14
};
static_assert(sizeof(CScrollBar) == 0x18, "CScrollBar size");

class CScrollBarView : public CScrollBar, public CRepeatButton {
public:
    CScrollBarView();                                                          // 0x140207960
    virtual ~CScrollBarView();                                                 // 0x140208020

    // CScrollBar overrides & own virtual
    virtual void OnChangePos();                                                // 0x14020bd10
    virtual void LoadSurfaces(const RECT& rc);                                 // 0x14020a950

    // CView / CRectView / CButton overrides
    virtual BOOL CanFocus() { return FALSE; }                                  // 0x14013d560
    virtual void OnOpen();                                                     // 0x14020bdb0
    virtual void OnClose();                                                    // 0x14020b980
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14020a3d0
    virtual BOOL OnChar(DWORD dwChar);                                         // 0x14020bf40
    virtual void Release();                                                    // 0x140209d30
    virtual void OnButton(const POINT* pPos);                                  // 0x14020b5f0
    virtual BOOL IsFocusCursor() { return FALSE; }                             // 0x14013d630
    virtual BOOL IsOverCursor() { return FALSE; }                              // 0x14013d730

    void AdjustBoxPos();                                                       // 0x1402086d0
    BOOL Create(int nStyle, int nTotal, int nPage, int nPos, int nPriority,
                const RECT& rcBar, intptr_t nId, CView* pParent);              // 0x1402087b0
    CPoint GetScrollBoxPos() const;                                            // 0x14020a600
    int GetTrackLength() const;                                                // 0x14020a7f0
    BOOL IsVertical() const;                                                   // 0x14020b420
    BOOL OnUnusedEvent(void* pArg1, void* pArg2, void* pArg3);                 // 0x14020bb00
    BOOL SetPosFromBoxPos(const POINT& ptBox);                                 // 0x14020c0d0
    BOOL SetPos(int nPos) {                                                    // 0x14013a020
        if (CScrollBar::SetPos(nPos)) {
            AdjustBoxPos();
            return TRUE;
        }
        return FALSE;
    }

    RECT m_rcBar;                                                              // +0x28
    SIZE m_sizeArrow;                                                          // +0x38
    int m_nBoxCapHeight;                                                       // +0x40
    int m_nBoxMidHeight;                                                       // +0x44
    CSurfaceSprite* m_pBackSprite;                                             // +0x48
    CSurfaceSprite* m_pFrontSprite;                                            // +0x50
    CSurface* m_apSurf[9];                                                     // +0x58
    int m_nStyle;                                                              // +0xA0
    CArrowButton* m_pSmallArrow;                                               // +0xA8
    CArrowButton* m_pLargeArrow;                                               // +0xB0
    CScrollBox* m_pScrollBox;                                                  // +0xB8
    RECT m_rcTrack;                                                            // +0xC0
    SIZE m_sizeScrollBox;                                                      // +0xD0
};
static_assert(sizeof(CScrollBarView) == 0x198, "CScrollBarView size");

#pragma warning(pop)
