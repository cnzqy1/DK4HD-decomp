#pragma once

#include "Trade.h"

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
    INVALID_FLEETSHIP = 6
};

enum EShipLoad {
    SHIPLOAD_MIN = 0,
    NUM_SHIPLOAD = 5
};

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CTradingView;
class CPriceInformationView;

class CPriceInformationTradingItemView : public CSimpleFlatSpriteView, public CPushButton {
public:
    CPriceInformationTradingItemView();          // 0x14027ab30
    virtual ~CPriceInformationTradingItemView(); // 0x14027dc40

    virtual void OnMouseOver(BOOL bOver); // 0x14028d6a0

    ETradingItem GetTradingItem();              // 0x14028cfa0
    CPriceInformationView* GetParentPriceView();// 0x14028cba0
};
static_assert(sizeof(CPriceInformationTradingItemView) == 0x148, "CPriceInformationTradingItemView size");

class CShipCargoView : public CSimpleFlatSpriteView, public CPushButton {
public:
    CShipCargoView();          // 0x14027bf80
    virtual ~CShipCargoView(); // 0x14027df20

    virtual void OnMouseOver(BOOL bOver);                // 0x14028d7d0
    virtual void OnTrigger(const STriggerState* pState); // 0x14028dc30

    EShipLoad GetLoadSlot();              // 0x14028cc40
    CTradingView* GetParentTradingView(); // 0x14028d140
};
static_assert(sizeof(CShipCargoView) == 0x148, "CShipCargoView size");

class CWarehouseView : public CSimpleFlatSpriteView, public CPushButton {
public:
    CWarehouseView();          // 0x14027d780
    virtual ~CWarehouseView(); // 0x14027e350

    virtual void OnMouseOver(BOOL bOver);                // 0x14028daa0
    virtual void OnTrigger(const STriggerState* pState); // 0x14028dd90

    EShipLoad GetLoadSlot();              // 0x14028cca0
    CTradingView* GetParentTradingView(); // 0x14028d240
};
static_assert(sizeof(CWarehouseView) == 0x148, "CWarehouseView size");

class CSpecialProductView : public CSimpleFlatSpriteView, public CRepeatButton {
public:
    CSpecialProductView();          // 0x14027c1e0
    virtual ~CSpecialProductView(); // 0x14027e080

    virtual void OnMouseOver(BOOL bOver);                // 0x14028d950
    virtual void OnTrigger(const STriggerState* pState); // 0x14028dce0

    ESpecialProduct GetShopSlot();        // 0x14028cd00
    CTradingView* GetParentTradingView(); // 0x14028d1c0
};
static_assert(sizeof(CSpecialProductView) == 0x148, "CSpecialProductView size");

class CPriceInfoTradingItemKindButton : public CPushButton {
public:
    CPriceInfoTradingItemKindButton();          // 0x14027a990
    virtual ~CPriceInfoTradingItemKindButton(); // 0x14027db40

    virtual void OnMouseOver(BOOL bOver); // 0x14028d580

    ETradingItemKind GetKind();                 // 0x14028d000
    CPriceInformationView* GetParentPriceView();// 0x14028cb20
};
static_assert(sizeof(CPriceInfoTradingItemKindButton) == 0xC8, "CPriceInfoTradingItemKindButton size");

class CFleetShipView : public CSimpleFlatSpriteView, public CPushButton {
public:
    CFleetShipView();          // 0x14027a730
    virtual ~CFleetShipView(); // 0x14027d9e0

    virtual void OnMouseOver(BOOL bOver); // 0x14028d400

    EFleetShip GetShipSlot();             // 0x14028c950
    CTradingView* GetParentTradingView(); // 0x14028d0c0
};
static_assert(sizeof(CFleetShipView) == 0x148, "CFleetShipView size");

class CTradingView : public CSurfaceSpriteView, public CTrade {
public:
    CTradingView();          // 0x14027c420
    virtual ~CTradingView(); // 0x14027e1d0

    virtual void Release();                                                  // 0x140283050
    virtual CView* GetNextFocusView(CView* pStart, EFocusDir eDir);          // 0x14028c9c0
    virtual CView* GetFirstFocusView();                                      // 0x14028c580
    virtual CView* GetDefaultFocusView();                                    // 0x14028c890
    virtual BOOL IsModalBarrier();                                           // 0x14028d310
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x14028bc20
    virtual BOOL OnKey(const DWORD* pKey);                                   // 0x14028d350
    virtual CView* GetCancelView();                                          // 0x14028c390

    BOOL Create(CTrade* pTrade, ETown eTown, int nPriority, const RECT* pRect, intptr_t nId, CView* pParent); // 0x14027fd40
    void ClearCursor();                                                                    // 0x14027f280
    void UpdateMoneyText();                                                                // 0x1402841e0
    void UpdateSpecialProduct(ESpecialProduct eSlot);                                      // 0x140284a40
    void UpdateShipCargo();                                                                // 0x140285190
    void UpdateWarehouse();                                                                // 0x140288830
    void ShowShipSelectMarker(int nSlotIndex, CSurface* pCursorSurf, int nPriority);       // 0x14028b700
    void ShowShipBalloon(int eShip, const POINT& ptPos);                                   // 0x14028c120
    void ShowCargoBalloon(ETradingItem eItem, const POINT& ptPos);                         // 0x14028f670
    void ShowSpecialProductBalloon(ESpecialProduct eSlot, const POINT& ptPos);             // 0x14028f7d0
    void ShowWarehouseBalloon(ETradingItem eItem, const POINT& ptPos);                     // 0x14028fc10
    void ResetTrade(BOOL bInitOnly);                                                       // 0x14028e5d0
    void SellAllCargo();                                                                   // 0x14028e840
    void CancelBuyCargo(EShipLoad eLoad);                                                  // 0x14028ea50
    void SellCargo(EShipLoad eLoad);                                                       // 0x14028ed10
    void SetSelectedShip(EFleetShip eShip);                                                // 0x14028ef80
    void BuySpecialProduct(ESpecialProduct eSlot);                                         // 0x14028efb0
    void CancelSellWarehouse(EShipLoad eLoad);                                             // 0x14028f3e0

    EFleetShip GetSelectedShip() const; // 0x14028cc20
    CTrade* GetTrade() const;           // 0x14028cd70

    POINT m_ptPos[26];                        // +0x3E0
    POINT m_ptSize[26];                       // +0x4B0
    ETown m_eTown;                            // +0x580
    int m_pad584;                             // +0x584
    CTrade* m_pTrade;                         // +0x588
    int m_nDisplayMode;                       // +0x590
    int m_pad594;                             // +0x594
    CSurface* m_pShipSurf[5];                 // +0x598
    CSurface* m_pShipFrameSurf;               // +0x5C0
    CSurface* m_pCargoIconSurf[5];            // +0x5C8
    CSurface* m_pCargoFrameSurf[5];           // +0x5F0
    CSurface* m_pWarehouseIconSurf[5];        // +0x618
    CSurface* m_pWarehouseFrameSurf[5];       // +0x640
    CSurface* m_pSpecialIconSurf[5];          // +0x668
    CSurface* m_pSpecialFrameSurf[5];         // +0x690
    CSurface* m_pSaleBadgeSurf;               // +0x6B8
    CSurface* m_pBgSurf;                      // +0x6C0
    CSurface* m_pCursorSurf;                  // +0x6C8
    CSurface* m_pBlankFrameSurf;              // +0x6D0
    CSimpleFlatSprite* m_pCursorSprite;       // +0x6D8
    CFleetShipView* m_pShipView[5];           // +0x6E0
    CShipCargoView* m_pCargoView[5];          // +0x708
    CWarehouseView* m_pWarehouseView[5];      // +0x730
    CSpecialProductView* m_pSpecialView[5];   // +0x758
    CSimpleFlatSprite* m_pShipFrameSprite[5]; // +0x780
    CSimpleFlatSprite* m_pCargoFrameSprite[5];// +0x7A8
    CSimpleFlatSprite* m_pWarehouseFrameSprite[5]; // +0x7D0
    CSimpleFlatSprite* m_pSpecialFrameSprite[5];   // +0x7F8
    EFleetShip m_eSelectedShip;               // +0x820
    int m_nShipSlotIndex[5];                  // +0x824
};
static_assert(sizeof(CTradingView) == 0x930, "CTradingView size");
static_assert(offsetof(CTradingView, m_ptPos) == 0x3E0, "CTradingView::m_ptPos");
static_assert(offsetof(CTradingView, m_eTown) == 0x580, "CTradingView::m_eTown");
static_assert(offsetof(CTradingView, m_pTrade) == 0x588, "CTradingView::m_pTrade");
static_assert(offsetof(CTradingView, m_pShipView) == 0x6E0, "CTradingView::m_pShipView");
static_assert(offsetof(CTradingView, m_eSelectedShip) == 0x820, "CTradingView::m_eSelectedShip");
static_assert(offsetof(CTradingView, m_nShipSlotIndex) == 0x824, "CTradingView::m_nShipSlotIndex");

class CPriceInformationView : public CSurfaceSpriteView, public CTrade {
public:
    CPriceInformationView();          // 0x14027ad90
    virtual ~CPriceInformationView(); // 0x14027dda0

    virtual void Release();                                                  // 0x140282910
    virtual CView* GetFirstFocusView();                                      // 0x14028c4c0
    virtual CView* GetDefaultFocusView();                                    // 0x14028c640
    virtual BOOL IsModalBarrier();                                           // 0x14028d2f0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x14028b900
    virtual CView* GetCancelView();                                          // 0x14028c2d0

    BOOL Create(ETown eTown, ETradingItemKind eKind, int nPriority, intptr_t nId, CView* pParent); // 0x14027f5f0
    void ClearTownSprites();                                               // 0x14027f3b0
    void SelectFashion(ETownFashion eFashion);                             // 0x140286900
    void ShowItemInfo(ETradingItem eItem);                                 // 0x140286980
    void UpdateTradingItem(ETradingItemKind eKind);                        // 0x1402869d0
    void UpdateTradingItemPrice(ETradingItem eItem, int nSlot);            // 0x140287c50
    void UpdateTown();                                                     // 0x140289730
    ETradingItem GetFashionItem(ETownFashion eFashion);                    // 0x14028c440
    void UpdateTownInfoSprites();                                          // 0x14028de30
    void ShowItemBalloon(ETradingItem eItem, const POINT& ptPos);          // 0x14028e520
    void ShowKindBalloon(ETradingItemKind eKind, const POINT& ptPos);      // 0x14028fab0

    POINT m_ptPos[7];                                    // +0x3E0
    POINT m_ptSize[7];                                   // +0x418
    POINT m_ptStep[7];                                   // +0x450
    POINT m_ptTextPos[11];                               // +0x488
    POINT m_ptTextSize[11];                              // +0x4E0
    POINT m_ptTextStep[11];                              // +0x538
    ETown m_eBaseTown;                                   // +0x590
    ETown m_eCurTown;                                    // +0x594
    ETradingItemKind m_eCurKind;                         // +0x598
    ETradingItemKind m_ePrevKind;                        // +0x59C
    BOOL m_bShowCurrentTown;                             // +0x5A0
    int m_pad5A4;                                        // +0x5A4
    CSurface* m_pItemIconSurf[11];                       // +0x5A8
    CSurface* m_pItemFrameSurf[11];                      // +0x600
    CSurface* m_pBgSurf;                                 // +0x658
    CSurfaceSprite* m_pTownBgSprite;                     // +0x660
    CSurfaceSprite* m_pTownInfoSprite;                   // +0x668
    CSurface* m_pBgCopySurf;                             // +0x670
    CSurfaceSprite* m_pTownStatusSprite;                 // +0x678
    CSurface* m_pBlankFrameSurf;                         // +0x680
    CSimpleFlatSprite* m_pItemFrameSprite[11];           // +0x688
    CPriceInformationTradingItemView* m_pItemView[11];   // +0x6E0
    CStandardGraphicalButton* m_pCurTownBtn;             // +0x738
    CStandardGraphicalButton* m_pBaseTownBtn;            // +0x740
    CStandardGraphicalButton* m_pFashionBtn[2];          // +0x748
    CPriceInfoTradingItemKindButton* m_pKindBtn[19];     // +0x758
};
static_assert(sizeof(CPriceInformationView) == 0x8E8, "CPriceInformationView size");
static_assert(offsetof(CPriceInformationView, m_ptPos) == 0x3E0, "CPriceInformationView::m_ptPos");
static_assert(offsetof(CPriceInformationView, m_eBaseTown) == 0x590, "CPriceInformationView::m_eBaseTown");
static_assert(offsetof(CPriceInformationView, m_pItemIconSurf) == 0x5A8, "CPriceInformationView::m_pItemIconSurf");
static_assert(offsetof(CPriceInformationView, m_pKindBtn) == 0x758, "CPriceInformationView::m_pKindBtn");

#pragma warning(pop)

const char* GetTradingItemKindArrivalName(ETradingItemKind eKind); // 0x14028cd90
int GetTradingItemKindArrivalType(ETradingItemKind eKind);         // 0x14028ce70
