#pragma once

#include <stddef.h>
#include <stdint.h>
#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CShip;

enum ECabinKind {
    CABINKIND_MAST    = 0,
    CABINKIND_MAX     = 0x17,
    INVALID_CABINKIND = 0x18,
};

enum ECabinSurface {
    CABINSURFACE_FIRST = 0,
    CABINSURFACE_COUNT = 0x1F,
    CABINSURFACE_NONE  = 0x20,
};

enum EDeckAddParts {
    DECKADDPARTS_FIRST = 0,
    DECKADDPARTS_COUNT = 4,
    DECKADDPARTS_NONE  = 5,
};

enum EAddParts {
    ADDPARTS_MIN  = 0,
    NUM_ADDPARTS  = 9,
    ADDPARTS_NONE = 10,
};

enum EShipCabin {
    SHIPCABIN_MIN     = 0,
    NUM_SHIPCABIN     = 0x1F,
    INVALID_SHIPCABIN = 0x20,
};

enum EShipMast {
    SHIPMAST_MIN = 0,
    NUM_SHIPMAST = 3,
};

enum EDeckShipMode {
    DECKSHIPMODE_PERSONNEL = 0,
    DECKSHIPMODE_REMODEL   = 1,
    DECKSHIPMODE_VIEW      = 2,
    DECKSHIPMODE_PERSONNEL2 = 3,
    DECKSHIPMODE_NOBALLOON = 4,
};

// operator++ of ECabinSurface, EDeckAddParts, EFocusDir, EShipCabin, EShipMast: a static copy in each TU
// that uses them (DeckShip.cpp 0x1400ac1a0.., DeckRemodel.cpp, DeckPersonnel.cpp), as in the original

class CCabinBoxSprite : public CSurfaceSprite {
public:
    CCabinBoxSprite();
    virtual ~CCabinBoxSprite();

    virtual void Release();

    BOOL Create(const POINT& pos, int nPriority);
};
static_assert(sizeof(CCabinBoxSprite) == 0xF0, "CCabinBoxSprite size must be 0xF0");

class CDeckAddSailButton : public CSurfaceSprite, public CPushButton {
public:
    CDeckAddSailButton(BOOL bTopSail);
    virtual ~CDeckAddSailButton();

    virtual void Release();
    virtual void OnMouseOver(BOOL bOver);

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent);

    BOOL m_bTopSail; // +0xA8
};
static_assert(sizeof(CDeckAddSailButton) == 0x1C0, "CDeckAddSailButton size must be 0x1C0");
static_assert(offsetof(CDeckAddSailButton, m_bTopSail) == 0xA8, "CDeckAddSailButton::m_bTopSail offset");

class CDeckAddPartsButton : public CSurfaceSprite, public CPushButton {
public:
    CDeckAddPartsButton();
    virtual ~CDeckAddPartsButton();

    virtual void Release();
    virtual void OnMouseOver(BOOL bOver);

    BOOL Create(EDeckAddParts eDeckAddParts, int nPriority, CView* pParent);
    void SetAddParts(EAddParts eAddParts);

    EAddParts GetAddParts() const { return m_eAddParts; }

    EDeckAddParts m_eDeckAddParts; // +0xA8
    EAddParts     m_eAddParts;     // +0xAC
};
static_assert(sizeof(CDeckAddPartsButton) == 0x1C0, "CDeckAddPartsButton size must be 0x1C0");
static_assert(offsetof(CDeckAddPartsButton, m_eDeckAddParts) == 0xA8, "CDeckAddPartsButton::m_eDeckAddParts offset");
static_assert(offsetof(CDeckAddPartsButton, m_eAddParts) == 0xAC, "CDeckAddPartsButton::m_eAddParts offset");

class CFigureHeadButton : public CSurfaceSprite, public CPushButton {
public:
    CFigureHeadButton();
    virtual ~CFigureHeadButton();

    virtual void Release();
    virtual void OnMouseOver(BOOL bOver);

    BOOL Create(int eItem, int nPriority, CView* pParent);
    void SetFigureHead(int eItem);

    int m_eItem; // +0xA8
};
static_assert(sizeof(CFigureHeadButton) == 0x1C0, "CFigureHeadButton size must be 0x1C0");
static_assert(offsetof(CFigureHeadButton, m_eItem) == 0xA8, "CFigureHeadButton::m_eItem offset");

class CDeckCabinButton : public CPushButton {
public:
    CDeckCabinButton();
    virtual ~CDeckCabinButton();

    virtual void OnMouseOver(BOOL bOver);

    BOOL Create(EShipCabin eShipCabin, ECabinKind eCabinKind, intptr_t nId, CView* pParent);
    void SetCabinKind(ECabinKind eCabinKind);

    EShipCabin m_eShipCabin; // +0x10
    ECabinKind m_eCabinKind; // +0x14
};
static_assert(sizeof(CDeckCabinButton) == 0xD0, "CDeckCabinButton size must be 0xD0");
static_assert(offsetof(CDeckCabinButton, m_eShipCabin) == 0x10, "CDeckCabinButton::m_eShipCabin offset");
static_assert(offsetof(CDeckCabinButton, m_eCabinKind) == 0x14, "CDeckCabinButton::m_eCabinKind offset");

class CDeckShipView : public CSurfaceSpriteView {
public:
    CDeckShipView();
    virtual ~CDeckShipView();

    virtual void Release();
    virtual CView* GetNextFocusView(CView* pStart, EFocusDir eDir);
    virtual CView* GetFirstFocusView();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual CView* GetCancelView();

    BOOL Create(CShip* pShip, int nMode, int nPriority, CView* pParent);
    void CreateViewParts(int nPriority);
    void CreatePersonnelParts();
    void CreateRemodelParts(int nPriority);
    CDeckCabinButton* GetCabinButton(int nIdx); // 0x140092840
    CDeckAddPartsButton* GetAddPartsButton(EDeckAddParts eDeckAddParts); // 0x1400a7a00 (inline, DeckRemodel.cpp)
    CFigureHeadButton* GetFigureHeadButton();                             // 0x1400a7c00 (inline, DeckRemodel.cpp)

    CSurface* GetAddPartsSurface(EAddParts eAddParts);
    CDeckAddSailButton* GetAddSailButton(EShipMast eShipMast, BOOL bTopSail);
    int GetMode() const { return m_nMode; }
    CDeckCabinButton* GetFocusCabinButton();

    void UpdateAddParts();
    void GetCabinNeighbors(EShipCabin eShipCabin, EShipCabin* paNeighbors);
    void SetStaySailVisible(EShipMast eShipMast, BOOL bVisible);
    void SetTopSailVisible(EShipMast eShipMast, BOOL bVisible);
    void DrawCabin(EShipCabin eShipCabin, ECabinKind eCabinKind);
    void DrawMastSail(EShipMast eShipMast, int nSailType);

    POINT m_aPos[5] = {
        { 0x000, 0x000 },
        { 0x13F, 0x03C },
        { 0x11A, 0x011 },
        { 0x2C3, 0x00B },
        { 0x150, 0x38C },
    };                                          // +0xB0..+0xD7
    SIZE m_aSize[5] = {
        { 0x780, 0x438 },
        { 0x500, 0x3C0 },
        { 0x54C, 0x414 },
        { 0x200, 0x06A },
        { 0x424, 0x070 },
    };                                          // +0xD8..+0xFF
    CShip* m_pShip;                             // +0x100
    int m_nMode;                                // +0x108
    CDeckCabinButton* m_apCabinButton[31];      // +0x110..+0x207
    CDeckAddSailButton* m_apTopSailButton[3];   // +0x208..+0x21F
    CDeckAddSailButton* m_apStaySailButton[3];  // +0x220..+0x237
    CDeckAddPartsButton* m_apAddPartsButton[4]; // +0x238..+0x257
    CFigureHeadButton* m_pFigureHeadButton;     // +0x258
    CSurface* m_apCabinSurface[31];             // +0x260..+0x357
    CSurface* m_apAddPartsSurface[7];           // +0x358..+0x38F
};
static_assert(sizeof(CDeckShipView) == 0x488, "CDeckShipView size must be 0x488");
static_assert(offsetof(CDeckShipView, m_aPos) == 0xB0, "CDeckShipView::m_aPos offset");
static_assert(offsetof(CDeckShipView, m_aSize) == 0xD8, "CDeckShipView::m_aSize offset");
static_assert(offsetof(CDeckShipView, m_pShip) == 0x100, "CDeckShipView::m_pShip offset");
static_assert(offsetof(CDeckShipView, m_nMode) == 0x108, "CDeckShipView::m_nMode offset");
static_assert(offsetof(CDeckShipView, m_apCabinButton) == 0x110, "CDeckShipView::m_apCabinButton offset");
static_assert(offsetof(CDeckShipView, m_apTopSailButton) == 0x208, "CDeckShipView::m_apTopSailButton offset");
static_assert(offsetof(CDeckShipView, m_apStaySailButton) == 0x220, "CDeckShipView::m_apStaySailButton offset");
static_assert(offsetof(CDeckShipView, m_apAddPartsButton) == 0x238, "CDeckShipView::m_apAddPartsButton offset");
static_assert(offsetof(CDeckShipView, m_pFigureHeadButton) == 0x258, "CDeckShipView::m_pFigureHeadButton offset");
static_assert(offsetof(CDeckShipView, m_apCabinSurface) == 0x260, "CDeckShipView::m_apCabinSurface offset");
static_assert(offsetof(CDeckShipView, m_apAddPartsSurface) == 0x358, "CDeckShipView::m_apAddPartsSurface offset");

const char* GetAddPartsName(EAddParts eAddParts);
POINT GetAddPartsPos(EDeckAddParts eDeckAddParts);
POINT GetShipCabinPos(EShipCabin eShipCabin);
int GetDeckShipGraphicIndex(CShip* pShip);

#pragma warning(pop)
