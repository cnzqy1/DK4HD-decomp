#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x1442a9598
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "TradingView.h"
#include "TownInformationView.h"
#include "TownScene.h"
#include "TradingItem.h"
#include "ViewManager.h"

#pragma warning(disable : 4250)

// ============================================================================
// External declarations for functions/types defined in other TUs
// ============================================================================

class CObject;
class CPerson;

extern CBalloon* GetBalloon();
extern CTown* GetTownByID(int eTown);
#define GetTown GetTownByID

#define TV_BALLOON() (GetBalloon())
#define TV_MARKER() (GetSelectMarker())

extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);
extern BOOL CSurface_DrawBoxColor(CSurface* pThis, const RECT* pRect, DWORD dwColor, int nWidth);
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback);

struct SPoint2D {
    int x;
    int y;
};
extern SPoint2D fn_1400ea690(const SPoint2D* pPt, int nSub);
extern POINT operator*(const POINT& ptIn, int nScale);
extern POINT ScalePoint(POINT pt, BOOL bScale);
extern RECT ScaleRect(RECT rc, BOOL bScale);
extern RECT MakeRectLTRB(int l, int t, int r, int b);
extern SIZE MakeSize(int cx, int cy);
#define MakePoint(x, y) (*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize((x), (y)))))

// Fleet.cpp canonical exports

class CForce {
public:
    uint32_t GetMoney() const;
};
extern CForce* GetPlayerForce();

class CShipType {
public:
    virtual ~CShipType();
    virtual void vfn_08();
    virtual const char* GetName() const;
};
extern CShipType* GetShipType(int nTypeId);

class CShipBase {
public:
    int GetCabinCount(int eCabinKind) const;
    CSurface* MakeStillSurface() const;
};

class CShip {
public:
    virtual ~CShip();
    virtual void vfn_08();
    virtual const char* GetName() const;
    virtual int GetShipTypeID() const;
};
extern CShip* GetShipByID(int nShipId);

enum EFleetShip;
enum EPerson;
enum EPost;

class CFleet {
public:
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    CShip* GetShip(EFleetShip eShip);
};

class CPlayerFleetData {
public:
    EPerson GetPostPerson(EPost nRole);
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();
    CFleet* GetPlayerFleetRaw();
};
extern CFleetElement* GetFleetElement();

extern CTradingItem* GetTradingItem(int eItem);

extern CTradingItemElement* GetTradingItemElement();

class CDk4Game;
class CDk4Game {
public:
    int GetCurrentFacility() const;
};
extern CDk4Game g_Dk4Game;

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...);
};
extern CRingStringBuffer g_RingStringBuffer;
extern char* LongToString(int32_t nValue);

extern void ShowNarrationMessageId(int nMsgId, ...);
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);

// ============================================================================
// Constants & inline helpers
// ============================================================================

static const POINT c_sizeItemIcon = { 96, 96 };
static const POINT c_sizeTownInfo = { 708, 936 };
static const POINT c_ptZero = { 0, 0 };

#define TV_BTN_FILE "InfoBox.dk4"
#define TV_ZERO_CPOINT reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 }))
#define TV_CSIZE(cx, cy) reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ (cx), (cy) }))
#define TV_SCALED_FONT(cx, cy) reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ (cx), (cy) }, TRUE)))

// FUNCTION: DK4HD 0x14027e4b0
static inline EFleetShip& operator++(EFleetShip& e) {
    e = (EFleetShip)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14027e4e0
inline EShipLoad& operator++(EShipLoad& e) {
    e = (EShipLoad)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14027e510
static inline ESpecialProduct& operator++(ESpecialProduct& e) {
    e = (ESpecialProduct)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14027e540
inline ETownFashion& operator++(ETownFashion& e) {
    e = (ETownFashion)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14027e570
static inline ETradingItem& operator++(ETradingItem& e) {
    e = (ETradingItem)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14027e5a0
inline ETradingItemKind& operator++(ETradingItemKind& e) {
    e = (ETradingItemKind)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14027e5d0
inline RECT operator-(const RECT& rc, const POINT& pt) {
    RECT rect;
    rect.left = rc.left - pt.x;
    rect.top = rc.top - pt.y;
    rect.right = rc.right - pt.x;
    rect.bottom = rc.bottom - pt.y;
    return rect;
}

// FUNCTION: DK4HD 0x14027e700
inline POINT operator+(const POINT& ptIn, int n) {
    POINT pt;
    pt.x = ptIn.x + n;
    pt.y = ptIn.y + n;
    return pt;
}

// FUNCTION: DK4HD 0x14027e780
inline RECT& operator-=(RECT& rc, const POINT& pt) {
    rc.left -= pt.x;
    rc.top -= pt.y;
    rc.right -= pt.x;
    rc.bottom -= pt.y;
    return rc;
}

// FUNCTION: DK4HD 0x14028c280
static ETradingItem GetPresentTradingItem() {
    return static_cast<ETradingItem>(GetTradingItemElement()->GetBoomItem());
}

// FUNCTION: DK4HD 0x14028caa0
static CFleet* GetPlayerMainFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x14028cae0
static CPlayerFleetData* GetPlayerActiveFleet() {
    return GetFleetElement()->GetPlayerFleet();
}

// ============================================================================
// CTrade & STradeShipLoad methods defined in TradingView.cpp
// ============================================================================

// FUNCTION: DK4HD 0x14027f210
void CTrade::IncBuyCount(ESpecialProduct eSlot) {
    m_anBuyCount[eSlot]++;
    if (m_abOverLimit[eSlot]) {
        m_anSellCount[eSlot]++;
    }
}

// FUNCTION: DK4HD 0x14028cf70
uint32_t CTrade::GetProductBuyPrice(ESpecialProduct eSlot) const {
    return m_aProductInfo[eSlot].m_dwBuyPrice;
}

// FUNCTION: DK4HD 0x14028ef20
void STradeShipLoad::SetFromSell(const SShipLoad& rSrc) {
    CopyFrom(&rSrc);
    m_bBought = FALSE;
}

// FUNCTION: DK4HD 0x14028f950
void CTrade::DecBuyCount(ESpecialProduct eSlot) {
    if (m_anBuyCount[eSlot] > 0) {
        m_anBuyCount[eSlot]--;
    }
    if (m_abOverLimit[eSlot] && m_anSellCount[eSlot] > 0) {
        m_anSellCount[eSlot]--;
    }
}

// ============================================================================
// TradingItemKind arrival helpers
// ============================================================================

// FUNCTION: DK4HD 0x14028cd90
const char* GetTradingItemKindArrivalName(ETradingItemKind eKind) {
    const char* as_szArrivalDayName[5] = {
        "\x96\x88\x8c\x8e\x93\xfc\x89\xd7",
        "\x8a\xef\x90\x94\x8c\x8e\x93\xfc\x89\xd7",
        "\x8b\xf4\x90\x94\x8c\x8e\x93\xfc\x89\xd7",
        "\x82\x52\x81\x41\x82\x55\x81\x41\x82\x58\x81\x41\x82\x50\x82\x51\x8c\x8e\x93\xfc\x89\xd7",
        NULL
    };
    int nType = GetTradingItemKindArrivalType(eKind);
    return as_szArrivalDayName[nType];
}

// FUNCTION: DK4HD 0x14028ce70
int GetTradingItemKindArrivalType(ETradingItemKind eKind) {
    int nRet;
    switch (eKind) {
    case 0:
    case 1:
    case 5:
    case 8:
    case 17:
        nRet = 0;
        break;
    case 2:
    case 3:
    case 4:
    case 11:
    case 14:
        nRet = 1;
        break;
    case 7:
    case 9:
    case 12:
    case 15:
    case 16:
    case 18:
        nRet = 2;
        break;
    case 6:
    case 10:
    case 13:
        nRet = 3;
        break;
    default:
        nRet = 4;
        break;
    }
    return nRet;
}

// ============================================================================
// CFleetShipView
// ============================================================================

// FUNCTION: DK4HD 0x14027a730
CFleetShipView::CFleetShipView() {
}

// FUNCTION: DK4HD 0x14027d9e0
CFleetShipView::~CFleetShipView() {
}

// FUNCTION: DK4HD 0x14028c950
EFleetShip CFleetShipView::GetShipSlot() {
    return (EFleetShip)GetId();
}

// FUNCTION: DK4HD 0x14028d0c0
CTradingView* CFleetShipView::GetParentTradingView() {
    return dynamic_cast<CTradingView*>(GetParent());
}

// FUNCTION: DK4HD 0x14028d400
void CFleetShipView::OnMouseOver(BOOL bOver) {
    CTradingView* pParent = GetParentTradingView();
    if (pParent != NULL) {
        if (bOver) {
            EFleetShip eShip = GetShipSlot();
            int nShip = GetPlayerMainFleet()->GetShipID(eShip);
            pParent->ShowShipBalloon(nShip, GetScreenPos() + MakePoint(0, 0x30));
        } else {
            pParent->ShowShipBalloon(0xD0, c_ptZero);
        }
        CButton::OnMouseOver(bOver);
    }
}

// ============================================================================
// CShipCargoView
// ============================================================================

// FUNCTION: DK4HD 0x14027bf80
CShipCargoView::CShipCargoView() {
}

// FUNCTION: DK4HD 0x14027df20
CShipCargoView::~CShipCargoView() {
}

// FUNCTION: DK4HD 0x14028cc40
EShipLoad CShipCargoView::GetLoadSlot() {
    return (EShipLoad)(GetId() - 5);
}

// FUNCTION: DK4HD 0x14028d140
CTradingView* CShipCargoView::GetParentTradingView() {
    return dynamic_cast<CTradingView*>(GetParent());
}

// FUNCTION: DK4HD 0x14028d7d0
void CShipCargoView::OnMouseOver(BOOL bOver) {
    CTradingView* pParent = GetParentTradingView();
    if (pParent != NULL) {
        if (bOver) {
            EShipLoad eLoad = GetLoadSlot();
            ETradingItem eItem = static_cast<ETradingItem>(pParent->GetTrade()->GetBuyLoad(pParent->GetSelectedShip(), eLoad)->GetTradingItem());
            pParent->ShowCargoBalloon(eItem, GetScreenPos());
        } else {
            pParent->ShowCargoBalloon((ETradingItem)0x6A, c_ptZero);
        }
        CButton::OnMouseOver(bOver);
    }
}

// FUNCTION: DK4HD 0x14028dc30
void CShipCargoView::OnTrigger(const STriggerState* pState) {
    NotifyParent(GetId(), pState);
}

// ============================================================================
// CWarehouseView
// ============================================================================

// FUNCTION: DK4HD 0x14027d780
CWarehouseView::CWarehouseView() {
}

// FUNCTION: DK4HD 0x14027e350
CWarehouseView::~CWarehouseView() {
}

// FUNCTION: DK4HD 0x14028cca0
EShipLoad CWarehouseView::GetLoadSlot() {
    return (EShipLoad)(GetId() - 10);
}

// FUNCTION: DK4HD 0x14028d240
CTradingView* CWarehouseView::GetParentTradingView() {
    return dynamic_cast<CTradingView*>(GetParent());
}

// FUNCTION: DK4HD 0x14028daa0
void CWarehouseView::OnMouseOver(BOOL bOver) {
    CTradingView* pParent = GetParentTradingView();
    if (pParent != NULL) {
        if (bOver) {
            EShipLoad eLoad = GetLoadSlot();
            ETradingItem eItem = static_cast<ETradingItem>(pParent->GetTrade()->GetSellLoad(pParent->GetSelectedShip(), eLoad)->GetTradingItem());
            pParent->ShowWarehouseBalloon(eItem, GetScreenPos());
        } else {
            pParent->ShowWarehouseBalloon((ETradingItem)0x6A, c_ptZero);
        }
        CButton::OnMouseOver(bOver);
    }
}

// FUNCTION: DK4HD 0x14028dd90
void CWarehouseView::OnTrigger(const STriggerState* pState) {
    NotifyParent(GetId(), pState);
}

// ============================================================================
// CSpecialProductView
// ============================================================================

// FUNCTION: DK4HD 0x14027c1e0
CSpecialProductView::CSpecialProductView() {
}

// FUNCTION: DK4HD 0x14027e080
CSpecialProductView::~CSpecialProductView() {
}

// FUNCTION: DK4HD 0x14028cd00
ESpecialProduct CSpecialProductView::GetShopSlot() {
    return (ESpecialProduct)(GetId() - 15);
}

// FUNCTION: DK4HD 0x14028d1c0
CTradingView* CSpecialProductView::GetParentTradingView() {
    return dynamic_cast<CTradingView*>(GetParent());
}

// FUNCTION: DK4HD 0x14028d950
void CSpecialProductView::OnMouseOver(BOOL bOver) {
    CTradingView* pParent = GetParentTradingView();
    if (pParent != NULL) {
        if (bOver) {
            ESpecialProduct eProduct = pParent->GetTrade()->GetShopSlotProduct(GetShopSlot());
            pParent->ShowSpecialProductBalloon(eProduct, GetScreenPos());
        } else {
            pParent->ShowSpecialProductBalloon((ESpecialProduct)6, c_ptZero);
        }
        CButton::OnMouseOver(bOver);
    }
}

// FUNCTION: DK4HD 0x14028dce0
void CSpecialProductView::OnTrigger(const STriggerState* pState) {
    NotifyParent(GetId(), pState);
}

// ============================================================================
// CPriceInfoTradingItemKindButton
// ============================================================================

// FUNCTION: DK4HD 0x14027a990
CPriceInfoTradingItemKindButton::CPriceInfoTradingItemKindButton() {
}

// FUNCTION: DK4HD 0x14027db40
CPriceInfoTradingItemKindButton::~CPriceInfoTradingItemKindButton() {
}

// FUNCTION: DK4HD 0x14028d000
ETradingItemKind CPriceInfoTradingItemKindButton::GetKind() {
    return (ETradingItemKind)GetId();
}

// FUNCTION: DK4HD 0x14028cb20
CPriceInformationView* CPriceInfoTradingItemKindButton::GetParentPriceView() {
    return dynamic_cast<CPriceInformationView*>(GetParent());
}

// FUNCTION: DK4HD 0x14028d580
void CPriceInfoTradingItemKindButton::OnMouseOver(BOOL bOver) {
    CPriceInformationView* pParent = GetParentPriceView();
    if (pParent != NULL) {
        if (bOver) {
            ETradingItemKind eKind = GetKind();
            pParent->ShowKindBalloon(eKind, GetScreenPos());
        } else {
            pParent->ShowKindBalloon((ETradingItemKind)0x14, c_ptZero);
        }
        CButton::OnMouseOver(bOver);
    }
}

// ============================================================================
// CPriceInformationTradingItemView
// ============================================================================

// FUNCTION: DK4HD 0x14027ab30
CPriceInformationTradingItemView::CPriceInformationTradingItemView() {
}

// FUNCTION: DK4HD 0x14027dc40
CPriceInformationTradingItemView::~CPriceInformationTradingItemView() {
}

// FUNCTION: DK4HD 0x14028cfa0
ETradingItem CPriceInformationTradingItemView::GetTradingItem() {
    return (ETradingItem)(GetId() - 0x16);
}

// FUNCTION: DK4HD 0x14028cba0
CPriceInformationView* CPriceInformationTradingItemView::GetParentPriceView() {
    return dynamic_cast<CPriceInformationView*>(GetParent());
}

// FUNCTION: DK4HD 0x14028d6a0
void CPriceInformationTradingItemView::OnMouseOver(BOOL bOver) {
    CPriceInformationView* pParent = GetParentPriceView();
    if (pParent != NULL) {
        if (bOver) {
            ETradingItem eItem = GetTradingItem();
            pParent->ShowItemBalloon(eItem, GetScreenPos());
        } else {
            pParent->ShowItemBalloon((ETradingItem)0x6A, c_ptZero);
        }
        CButton::OnMouseOver(bOver);
    }
}

// ============================================================================
// CPriceInformationView
// ============================================================================

// FUNCTION: DK4HD 0x14027ad90
CPriceInformationView::CPriceInformationView()
    : m_ptPos{
          { 0x72, 0x7 },
          { 0x328, 0x3b1 },
          { 0x3be, 0x3b1 },
          { 0xc4, 0xd2 },
          { 0xb5, 0x46 },
          { 0x1e0, 0x78 },
          { 0x259, 0xd1 },
      },
      m_ptSize{
          { 0x446, 0x415 },
          { 0x8c, 0x2c },
          { 0x8c, 0x2c },
          { 0xfa, 0x27 },
          { 0x8c, 0x38 },
          { 0x2d8, 0x3a4 },
          { 0x70, 0xc6 },
      },
      m_ptStep{
          { 0, 0 },
          { 0, 0 },
          { 0, 0 },
          { 0, 0 },
          { 0x8c, 0 },
          { 0, 0 },
          { 0x7e, 0xf6 },
      },
      m_ptTextPos{
          { 0x26b, 0x4c },
          { 0xc6, 0xd7 },
          { 0x169, 0xd7 },
          { 0x25f, 0x94 },
          { 0x310, 0x94 },
          { 0x1eb, 0x146 },
          { 0x1eb, 0x170 },
          { 0x26a, 0x14e },
          { 0x26a, 0x175 },
          { 0xcb, 0x98 },
          { 0x154, 0x98 },
      },
      m_ptTextSize{
          { 0x1e3, 0x27 },
          { 0x79, 0x1b },
          { 0x48, 0x1b },
          { 0x87, 0x27 },
          { 0x87, 0x27 },
          { 0x68, 0x27 },
          { 0x68, 0x27 },
          { 0x50, 0x16 },
          { 0x50, 0x16 },
          { 0x62, 0x1e },
          { 0x62, 0x1e },
      },
      m_ptTextStep{
          { 0, 0 },
          { 0, 0x27 },
          { 0, 0x27 },
          { 0, 0 },
          { 0, 0 },
          { 0, 0xf6 },
          { 0, 0xf6 },
          { 0, 0 },
          { 0, 0 },
          { 0, 0 },
          { 0, 0 },
      } {

    m_pBgSurf = NULL;
    m_pBaseTownBtn = NULL;
    m_pCurTownBtn = NULL;

    for (ETownFashion eTownFashion = (ETownFashion)0; eTownFashion < 2; ++eTownFashion) {
        m_pFashionBtn[eTownFashion] = NULL;
    }

    for (ETradingItemKind eTradingItemKind = (ETradingItemKind)0; eTradingItemKind < 19; ++eTradingItemKind) {
        m_pKindBtn[eTradingItemKind] = NULL;
    }

    POINT size = ScalePoint(m_ptSize[6], TRUE);
    m_pBlankFrameSurf = new CSurface();
    m_pBlankFrameSurf->Create((const CSize*)&size);
    m_pBlankFrameSurf->LoadG1TEx("TradeWin.dk4", 2, NULL, NULL, 0, 0);

    for (int i = 0; i < 11; i++) {
        size = ScalePoint(c_sizeItemIcon, TRUE);
        m_pItemIconSurf[i] = new CSurface();
        m_pItemIconSurf[i]->Create((const CSize*)&size);

        size = ScalePoint(m_ptSize[6], TRUE);
        m_pItemFrameSurf[i] = new CSurface();
        m_pItemFrameSurf[i]->Create((const CSize*)&size);
        m_pItemFrameSurf[i]->LoadG1TEx("TradeWin.dk4", 2, NULL, NULL, 0, 0);

        m_pItemFrameSprite[i] = NULL;
        m_pItemView[i] = NULL;
    }

    m_pTownInfoSprite = NULL;
    m_pTownBgSprite = NULL;
    m_pBgCopySurf = NULL;
    m_pTownStatusSprite = NULL;
    m_eCurKind = (ETradingItemKind)20;
    m_ePrevKind = (ETradingItemKind)20;
}

// FUNCTION: DK4HD 0x14027dda0
CPriceInformationView::~CPriceInformationView() {
}

// FUNCTION: DK4HD 0x14027f3b0
void CPriceInformationView::ClearTownSprites() {
    if (m_pTownBgSprite != NULL) {
        if (m_pTownBgSprite != NULL) {
            m_pTownBgSprite->Release();
            m_pTownBgSprite->Detach();
            delete m_pTownBgSprite;
            m_pTownBgSprite = NULL;
        }
    }
    if (m_pTownInfoSprite != NULL) {
        if (m_pTownInfoSprite != NULL) {
            m_pTownInfoSprite->Release();
            m_pTownInfoSprite->Detach();
            delete m_pTownInfoSprite;
            m_pTownInfoSprite = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x14027f5f0
BOOL CPriceInformationView::Create(ETown eTown, ETradingItemKind eKind, int nPriority, intptr_t nId, CView* pParent) {
    POINT pos = ScalePoint(m_ptPos[0], TRUE);
    POINT size = ScalePoint(m_ptSize[0], TRUE);

    m_bShowCurrentTown = FALSE;
    m_eBaseTown = eTown;
    m_eCurTown = eTown;
    m_eCurKind = eKind;

    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), nId, pParent);
    if (bRet) {
        CTown* pTown = GetTown(m_eBaseTown);
        if (pTown != NULL) {
            m_pBgSurf = new CSurface();
            m_pBgSurf->Create((const CSize*)&size);
            m_pBgSurf->LoadG1TEx("TradeWin.dk4", 1, NULL, NULL, 0, 0);
            SetBackSurface(m_pBgSurf);

            m_pBgCopySurf = new CSurface();
            m_pBgCopySurf->Create((const CSize*)&size);
            m_pBgCopySurf->LoadG1TEx("TradeWin.dk4", 1, NULL, NULL, 0, 0);

            UpdateTown();
        }

        pos = ScalePoint(m_ptPos[2] - m_ptPos[0], TRUE);
        size = ScalePoint(m_ptSize[2], TRUE);

        CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
        pCloseBtn->Create(0x19, MakeRectSize(pos, size), 0x15, this, TV_BTN_FILE, 0x11, "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, 0);
        pCloseBtn->Open();

        TV_BALLOON()->Suspend();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140282910
void CPriceInformationView::Release() {
    TV_BALLOON()->Resume();
    ClearTownSprites();

    if (m_pTownStatusSprite != NULL) {
        m_pTownStatusSprite->Release();
        m_pTownStatusSprite->Detach();
        delete m_pTownStatusSprite;
        m_pTownStatusSprite = NULL;
    }

    if (m_pBgCopySurf != NULL) {
        m_pBgCopySurf->Release();
        delete m_pBgCopySurf;
        m_pBgCopySurf = NULL;
    }

    if (m_pBlankFrameSurf != NULL) {
        m_pBlankFrameSurf->Release();
        delete m_pBlankFrameSurf;
        m_pBlankFrameSurf = NULL;
    }

    if (m_pBgSurf != NULL) {
        m_pBgSurf->Release();
        delete m_pBgSurf;
        m_pBgSurf = NULL;
    }

    for (int i = 0; i < 11; i++) {
        if (m_pItemIconSurf[i] != NULL) {
            m_pItemIconSurf[i]->Release();
            delete m_pItemIconSurf[i];
            m_pItemIconSurf[i] = NULL;
        }
        if (m_pItemFrameSurf[i] != NULL) {
            m_pItemFrameSurf[i]->Release();
            delete m_pItemFrameSurf[i];
            m_pItemFrameSurf[i] = NULL;
        }
        if (m_pItemFrameSprite[i] != NULL) {
            m_pItemFrameSprite[i]->Detach();
            delete m_pItemFrameSprite[i];
            m_pItemFrameSprite[i] = NULL;
        }
    }

    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140286900
void CPriceInformationView::SelectFashion(ETownFashion eFashion) {
    ETradingItem eItem = GetFashionItem(eFashion);
    if (eItem != 0x6A) {
        UpdateTradingItem(GetTradingItem(eItem)->GetKind());
    }
}

// FUNCTION: DK4HD 0x140286980
void CPriceInformationView::ShowItemInfo(ETradingItem eItem) {
    ShowNarrationMessageId((int)eItem + 0x94);
}

// FUNCTION: DK4HD 0x1402869d0
void CPriceInformationView::UpdateTradingItem(ETradingItemKind eKind) {
    POINT pos;
    POINT posFrame;
    POINT posOrigin;
    POINT posOriginBuy;
    POINT posOriginSell;
    POINT size;
    RECT rc;

    pos = ScalePoint(m_ptPos[5] - m_ptPos[0], TRUE);
    size = ScalePoint(m_ptSize[5], TRUE);
    rc = MakeRectSize(pos, size);
    CopyFrom(m_pBgCopySurf, &rc, &rc);

    if (eKind == 0x14) {
        return;
    }

    int nRowCount;
    int nCount;
    for (nCount = 0; nCount < 11; nCount++) {
        if (m_pItemView[nCount] != NULL) {
            m_pItemView[nCount]->Release();
            delete m_pItemView[nCount];
            m_pItemView[nCount] = NULL;
        }
        if (m_pItemFrameSprite[nCount] != NULL) {
            m_pItemFrameSprite[nCount]->Detach();
            delete m_pItemFrameSprite[nCount];
            m_pItemFrameSprite[nCount] = NULL;
        }
    }

    nCount = 0;
    posOrigin = m_ptPos[6];
    POINT sizeTradingItemView = ScalePoint(c_sizeItemIcon, TRUE);

    for (ETradingItem eTradingItem = (ETradingItem)0; eTradingItem < 0x69; ++eTradingItem) {
        CTradingItem* pItem = GetTradingItem(eTradingItem);
        if (pItem != NULL && reinterpret_cast<const CTradingItem*>(pItem)->IsOnMarket() && pItem->GetKind() == eKind) {
            if (nCount < 4) {
                pos.x = posOrigin.x + m_ptStep[6].x * nCount;
                pos.y = posOrigin.y;
            } else if (nCount < 8) {
                pos.x = posOrigin.x + m_ptStep[6].x * (nCount - 4);
                pos.y = posOrigin.y + m_ptStep[6].y;
            } else {
                pos.x = posOrigin.x + m_ptStep[6].x * (nCount - 8);
                pos.y = posOrigin.y + m_ptStep[6].y * 2;
            }

            posFrame.x = (pos.x - m_ptPos[0].x) + (m_ptSize[6].x - c_sizeItemIcon.x) / 2;
            posFrame.y = (pos.y - m_ptPos[0].y) + (m_ptSize[6].x - c_sizeItemIcon.y) / 2;

            pos = ScalePoint(pos, TRUE);
            size = ScalePoint(m_ptSize[6], TRUE);

            m_pItemFrameSprite[nCount] = new CSimpleFlatSprite();
            reinterpret_cast<CSimpleFlatSprite*>(m_pItemFrameSprite[nCount])->AttachSurface(MakeRectSize(pos, size), m_pItemFrameSurf[nCount], 0x18, NULL);

            CSurface* pIcon = pItem->CreateLargeIconSurface();
            m_pItemIconSurf[nCount]->CopyFrom(pIcon, NULL, NULL);

            posFrame = ScalePoint(posFrame, TRUE);
            m_pItemView[nCount] = new CPriceInformationTradingItemView();
            m_pItemView[nCount]->Create(m_pItemIconSurf[nCount], 0x18, MakeRectSize(posFrame, sizeTradingItemView), (intptr_t)(eTradingItem + 0x16), this);
            m_pItemView[nCount]->Open();

            if (pIcon != NULL) {
                pIcon->Release();
                delete pIcon;
                pIcon = NULL;
            }

            UpdateTradingItemPrice(eTradingItem, nCount);
            nCount++;
        }
    }

    if (nCount <= 4) {
        nRowCount = 1;
    } else if (nCount <= 8) {
        nRowCount = 2;
    } else {
        nRowCount = 3;
    }

    CSurfaceTextArea cWriter(this);
    cWriter.SetTextColor(0xFFEAEAEA);
    cWriter.SetFontSize(TV_SCALED_FONT(16, 32));

    pos = ScalePoint(m_ptTextPos[3] - m_ptPos[0], TRUE);
    reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
    cWriter.DrawText(GetTradingItemKindPaddedName(eKind), FALSE, NULL);

    pos = ScalePoint(m_ptTextPos[4] - m_ptPos[0], TRUE);
    reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
    cWriter.DrawText(GetTradingItemKindArrivalName(eKind), FALSE, NULL);

    posOriginSell = m_ptTextPos[5] - m_ptPos[0];
    posOriginBuy = m_ptTextPos[6] - m_ptPos[0];

    for (nCount = 0; nCount < nRowCount; nCount++) {
        pos.x = posOriginSell.x;
        pos.y = posOriginSell.y + m_ptTextStep[5].y * nCount;
        pos = ScalePoint(pos, TRUE);
        reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
        cWriter.DrawText("\x94\x84\x82\xe8\x92l", FALSE, NULL);

        pos.x = posOriginBuy.x;
        pos.y = posOriginBuy.y + m_ptTextStep[6].y * nCount;
        pos = ScalePoint(pos, TRUE);
        reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
        cWriter.DrawText("\x94\x83\x82\xa2\x92l", FALSE, NULL);
    }

    Invalidate();
}

// FUNCTION: DK4HD 0x140287c50
void CPriceInformationView::UpdateTradingItemPrice(ETradingItem eItem, int nSlot) {
    POINT pos;
    POINT size;
    RECT rc;
    char szBuff[13];

    BOOL bSoldHere = FALSE;
    BOOL bFashion = FALSE;

    CTown* pTown = GetTown(m_eCurTown);
    if (pTown != NULL) {
        m_pItemFrameSurf[nSlot]->CopyFrom(m_pBlankFrameSurf, NULL, NULL);

        CSurfaceTextArea cWriter(m_pItemFrameSurf[nSlot]);
        if (pTown->GetFashionProgress(eItem) >= 20) {
            bFashion = TRUE;
        }

        cWriter.SetFontSize(TV_SCALED_FONT(11, 22));

        for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
            if (pTown->GetSpecialProductItem(eSpecialProduct, 0) == eItem) {
                int nRank = pTown->GetSpecialProductRank(eSpecialProduct);
                if (nRank < 6) {
                    ETradingItem eAvailItem = pTown->GetSpecialProductItem(eSpecialProduct, 1);

                    pos = ScalePoint(m_ptTextPos[7] - m_ptPos[6], TRUE);
                    size = ScalePoint(m_ptTextSize[7], TRUE);
                    rc = MakeRectSize(pos, size);
                    cWriter.SetRect(rc);
                    reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
                    cWriter.SetTextColor(bFashion ? 0xFF0000FF : 0xFFEAEAEA);
                    wsprintfA(szBuff, "%d", pTown->GetSellPrice(eItem, pTown->GetSpecialProductRank(eSpecialProduct)));
                    cWriter.DrawTextCenter(szBuff, FALSE, TV_ZERO_CPOINT, NULL);
                    cWriter.InitArea();

                    pos = ScalePoint(m_ptTextPos[8] - m_ptPos[6], TRUE);
                    size = ScalePoint(m_ptTextSize[8], TRUE);
                    rc = MakeRectSize(pos, size);
                    cWriter.SetRect(rc);
                    reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
                    cWriter.SetTextColor(bFashion ? 0xFF0000FF : 0xFFEAEAEA);
                    wsprintfA(szBuff, "%d", CalcSellPrice(m_eCurTown, eAvailItem, nRank));
                    cWriter.DrawTextCenter(szBuff, FALSE, TV_ZERO_CPOINT, NULL);
                    cWriter.InitArea();

                    bSoldHere = TRUE;
                }
            }
        }

        if (!bSoldHere) {
            pos = ScalePoint(m_ptTextPos[7] - m_ptPos[6], TRUE);
            size = ScalePoint(m_ptTextSize[7], TRUE);
            rc = MakeRectSize(pos, size);
            cWriter.SetRect(rc);
            reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
            cWriter.SetTextColor(0xFFEAEAEA);
            cWriter.DrawTextCenter("\x81\x5c", FALSE, TV_ZERO_CPOINT, NULL);
            cWriter.InitArea();

            pos = ScalePoint(m_ptTextPos[8] - m_ptPos[6], TRUE);
            size = ScalePoint(m_ptTextSize[8], TRUE);
            rc = MakeRectSize(pos, size);
            cWriter.SetRect(rc);
            reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
            cWriter.SetTextColor(bFashion ? 0xFF0000FF : 0xFFEAEAEA);
            int nPrice = pTown->GetRegionalSellPrice(eItem, 5);
            wsprintfA(szBuff, "%d", nPrice);
            cWriter.DrawTextCenter(szBuff, FALSE, TV_ZERO_CPOINT, NULL);
            cWriter.InitArea();
        }

        cWriter.InitArea();
        cWriter.SetTextColor(0xFFEAEAEA);
    }

    Invalidate();
}

// FUNCTION: DK4HD 0x140289730
void CPriceInformationView::UpdateTown() {
    CTown* pTown = GetTown(m_eCurTown);

    if (m_pBaseTownBtn != NULL) {
        m_pBaseTownBtn->Close();
        m_pBaseTownBtn->Release();
        delete m_pBaseTownBtn;
        m_pBaseTownBtn = NULL;
    }

    if (m_pCurTownBtn != NULL) {
        m_pCurTownBtn->Close();
        m_pCurTownBtn->Release();
        delete m_pCurTownBtn;
        m_pCurTownBtn = NULL;
    }

    POINT pos;
    POINT size;
    RECT rc;
    POINT posOrigin;
    POINT posTypeOrigin;
    POINT posPercentOrigin;
    char szBuff[28];

    for (ETownFashion eTownFashion = (ETownFashion)0; eTownFashion < 2; ++eTownFashion) {
        if (m_pFashionBtn[eTownFashion] != NULL) {
            m_pFashionBtn[eTownFashion]->Close();
            m_pFashionBtn[eTownFashion]->Release();
            delete m_pFashionBtn[eTownFashion];
            m_pFashionBtn[eTownFashion] = NULL;
        }
    }

    for (ETradingItemKind eTradingItemKind = (ETradingItemKind)0; eTradingItemKind < 19; ++eTradingItemKind) {
        if (m_pKindBtn[eTradingItemKind] != NULL) {
            m_pKindBtn[eTradingItemKind]->Close();
            m_pKindBtn[eTradingItemKind]->Release();
            delete m_pKindBtn[eTradingItemKind];
            m_pKindBtn[eTradingItemKind] = NULL;
        }
    }

    UpdateTownInfoSprites();

    CSurfaceTextArea cWriter(this);
    CopyFrom(m_pBgCopySurf, NULL, NULL);

    pos = ScalePoint(m_ptTextPos[0] - m_ptPos[0], TRUE);
    size = ScalePoint(m_ptTextSize[0], TRUE);
    rc = MakeRectSize(pos, size);
    wsprintfA(szBuff, "%s\x91\x8a\x8f\xea\x8f\xee\x95\xf1", pTown->GetName());
    cWriter.SetRect(rc);
    reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
    cWriter.SetTextColor(0xFFEAEAEA);
    cWriter.SetFontSize(TV_SCALED_FONT(16, 32));
    cWriter.DrawTextCenter(szBuff, FALSE, TV_ZERO_CPOINT, NULL);
    cWriter.InitArea();

    pos = ScalePoint(m_ptTextPos[9] - m_ptPos[0], TRUE);
    size = ScalePoint(m_ptTextSize[9], TRUE);
    rc = MakeRectSize(pos, size);
    wsprintfA(szBuff, "\x8e\xed\x97\xde");
    cWriter.SetRect(rc);
    reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.SetFontSize(TV_SCALED_FONT(15, 30));
    cWriter.DrawTextCenter(szBuff, FALSE, TV_ZERO_CPOINT, NULL);
    cWriter.InitArea();

    pos = ScalePoint(m_ptTextPos[10] - m_ptPos[0], TRUE);
    size = ScalePoint(m_ptTextSize[10], TRUE);
    rc = MakeRectSize(pos, size);
    wsprintfA(szBuff, "\x91\x8a\x8f\xea");
    cWriter.SetRect(rc);
    reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
    cWriter.SetTextColor(0xFFB0E2F5);
    cWriter.SetFontSize(TV_SCALED_FONT(15, 30));
    cWriter.DrawTextCenter(szBuff, FALSE, TV_ZERO_CPOINT, NULL);
    cWriter.InitArea();

    int nCount = 0;
    posOrigin = m_ptPos[3] - m_ptPos[0];
    posTypeOrigin = m_ptTextPos[1] - m_ptPos[0];
    posPercentOrigin = m_ptTextPos[2] - m_ptPos[0];

    for (ETradingItemKind eTradingItemKind = (ETradingItemKind)0; eTradingItemKind < 19; ++eTradingItemKind) {
        if (eTradingItemKind != 20) {
            pos.x = posOrigin.x;
            pos.y = posOrigin.y + m_ptSize[3].y * nCount;
            pos = ScalePoint(pos, TRUE);
            size = ScalePoint(m_ptSize[3], TRUE);

            m_pKindBtn[nCount] = new CPriceInfoTradingItemKindButton();
            CPriceInfoTradingItemKindButton* pBtn = m_pKindBtn[nCount];
            pBtn->Create(MakeRectSize(pos, size), (intptr_t)nCount, this);
            pBtn->Open();

            pos.x = posTypeOrigin.x;
            pos.y = posTypeOrigin.y + m_ptTextStep[1].y * nCount;
            pos = ScalePoint(pos, TRUE);
            size = ScalePoint(m_ptTextSize[1], TRUE);
            rc = MakeRectSize(pos, size);
            cWriter.SetTextColor(0xFFEAEAEA);
            cWriter.SetFontSize(TV_SCALED_FONT(12, 24));
            cWriter.SetRect(rc);
            reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
            cWriter.DrawTextCenter(GetTradingItemKindName(eTradingItemKind), FALSE, TV_ZERO_CPOINT, NULL);
            cWriter.InitArea();

            pos.x = posPercentOrigin.x;
            pos.y = posPercentOrigin.y + m_ptTextStep[2].y * nCount;
            pos = ScalePoint(pos, TRUE);
            size = ScalePoint(m_ptTextSize[2], TRUE);
            cWriter.SetTextColor(0xFFB0E2F5);
            cWriter.SetFontSize(TV_SCALED_FONT(11, 22));
            reinterpret_cast<CTextArea*>(&cWriter)->SetPosXY(pos.x, pos.y);
            cWriter.Printf("%3d\x81\x93", pTown->GetMarketPrice(eTradingItemKind));

            nCount++;
        }
    }

    nCount = 0;
    posOrigin = m_ptPos[4] - m_ptPos[0];
    ETradingItem ePrevItem = (ETradingItem)0x6A;

    for (ETownFashion eTownFashion = (ETownFashion)0; eTownFashion < 2; ++eTownFashion) {
        STownFashion* pFashion = (STownFashion*)pTown->GetFashion(eTownFashion);
        pos.x = posOrigin.x + m_ptStep[4].x * nCount;
        pos.y = posOrigin.y;
        pos = ScalePoint(pos, TRUE);
        size = ScalePoint(m_ptSize[4], TRUE);

        if (pFashion->IsValid() && pFashion->GetGoods() != ePrevItem) {
            ePrevItem = pFashion->GetGoods();
            m_pFashionBtn[nCount] = new CStandardGraphicalButton();
            m_pFashionBtn[nCount]->Create(0x19, MakeRectSize(pos, size), (intptr_t)(eTownFashion + 0x13), this, TV_BTN_FILE, 0x50, "\x97\xac\x8ds", TRUE, NULL, 0);
            m_pFashionBtn[nCount]->Open();
            nCount++;
        }
    }

    UpdateTradingItem(m_eCurKind);

    pos = ScalePoint(m_ptPos[1] - m_ptPos[0], TRUE);
    size = ScalePoint(m_ptSize[1], TRUE);

    if (GetCurrentTownID() != m_eBaseTown) {
        m_pBaseTownBtn = new CStandardGraphicalButton();
        m_pBaseTownBtn->Create(0x19, MakeRectSize(pos, size), 0x7F, this, TV_BTN_FILE, 0x11, "\x96\xdf\x82\xe9", TRUE, NULL, 0);
        if (m_bShowCurrentTown) {
            m_pBaseTownBtn->Open();
        }

        m_pCurTownBtn = new CStandardGraphicalButton();
        m_pCurTownBtn->Create(0x19, MakeRectSize(pos, size), 0x80, this, TV_BTN_FILE, 0x11, "\x8c\xbb\x8d\xdd\x92n", TRUE, NULL, 0);
        if (!m_bShowCurrentTown) {
            m_pCurTownBtn->Open();
        }
    }
}

// FUNCTION: DK4HD 0x14028b900
void CPriceInformationView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    if (nId >= 0 && nId < 0x13) {
        m_eCurKind = (ETradingItemKind)nId;
        UpdateTradingItem(m_eCurKind);
    } else if (nId == 0x15) {
        g_ViewManager.EndModal(nId, TRUE);
    } else if (nId >= 0x16 && nId < 0x7F) {
        ShowItemInfo((ETradingItem)(nId - 0x16));
    } else if (nId == 0x13) {
        SelectFashion((ETownFashion)0);
    } else if (nId == 0x14) {
        SelectFashion((ETownFashion)1);
    } else if (nId == 0x7F) {
        m_bShowCurrentTown = FALSE;
        m_eCurTown = m_eBaseTown;
        UpdateTown();
        m_pCurTownBtn->Open();
        m_pBaseTownBtn->Close();
    } else if (nId == 0x80) {
        m_bShowCurrentTown = TRUE;
        m_eCurTown = GetCurrentTownID();
        UpdateTown();
        m_pCurTownBtn->Close();
        m_pBaseTownBtn->Open();
    }
}

// FUNCTION: DK4HD 0x14028c2d0
CView* CPriceInformationView::GetCancelView() {
    CView* pView = GetChild(0x15);
    if (pView != NULL) {
        return pView;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14028c440
ETradingItem CPriceInformationView::GetFashionItem(ETownFashion eFashion) {
    CTown* pTown = GetTown(m_eCurTown);
    STownFashion* pFashion = (STownFashion*)pTown->GetFashion(eFashion);
    return pFashion->GetGoods();
}

// FUNCTION: DK4HD 0x14028c4c0
CView* CPriceInformationView::GetFirstFocusView() {
    CView* pView = GetChild(0x15);
    if (pView != NULL) {
        return pView;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14028c640
CView* CPriceInformationView::GetDefaultFocusView() {
    CView* pView = GetLastFocusView();
    if (pView != NULL) {
        return pView;
    }
    pView = GetChild(0x7F);
    if (pView != NULL && pView->IsActive() && pView->CanFocus()) {
        return pView;
    }
    pView = GetChild(0x80);
    if (pView != NULL && pView->IsActive() && pView->CanFocus()) {
        return pView;
    }
    pView = GetChild(0x15);
    if (pView != NULL && pView->IsActive() && pView->CanFocus()) {
        return pView;
    }
    return GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14028d2f0
BOOL CPriceInformationView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x14028de30
void CPriceInformationView::UpdateTownInfoSprites() {
    ClearTownSprites();
    int nOffsetY = -12;

    RECT rcSrc = ScaleRect(MakeRectSize(MakePoint(0x4B4, nOffsetY + 0x5D), c_sizeTownInfo), TRUE);

    m_pTownBgSprite = new CSurfaceSprite();
    m_pTownBgSprite->LoadFromFile("TownGrp.DK4", 0, 0, 0);
    m_pTownBgSprite->Attach(rcSrc, 0x17, NULL);

    m_pTownInfoSprite = new CSurfaceSprite();
    m_pTownInfoSprite->Create((const CSize*)&c_sizeTownInfo);
    CSurface_FillRectColor(m_pTownInfoSprite, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pTownInfoSprite, &c_ptZero, -1);
    DrawTownInformation(m_pTownInfoSprite, m_eCurTown, TRUE, FALSE);
    m_pTownInfoSprite->Attach(ScaleRect(MakeRectSize(MakePoint(0x4B4, nOffsetY + 0x5D), c_sizeTownInfo), TRUE), 0x17, NULL);

    if (m_pTownStatusSprite != NULL) {
        m_pTownStatusSprite->Release();
        m_pTownStatusSprite->Detach();
        delete m_pTownStatusSprite;
        m_pTownStatusSprite = NULL;
    }

    m_pTownStatusSprite = new CSurfaceSprite();
    DrawTownStatusBar(m_pTownStatusSprite, m_eCurTown, nOffsetY, 0x17, TRUE);
}

// FUNCTION: DK4HD 0x14028e520
void CPriceInformationView::ShowItemBalloon(ETradingItem eItem, const POINT& ptPos) {
    CTradingItem* pItem = NULL;
    if (eItem != 0x6A) {
        pItem = GetTradingItem(eItem);
        TV_BALLOON()->Show(reinterpret_cast<CObject*>(pItem), ptPos, 0, 0, -4, NULL);
    } else {
        TV_BALLOON()->Hide();
    }
}

// FUNCTION: DK4HD 0x14028fab0
void CPriceInformationView::ShowKindBalloon(ETradingItemKind eKind, const POINT& ptPos) {
    char szBuff[24];
    if (eKind != 0x14) {
        wsprintfA(szBuff, "%s", GetTradingItemKindArrivalName(eKind));
        TV_BALLOON()->Show(szBuff, ptPos, 0, 0, -4, NULL);
    } else {
        TV_BALLOON()->Hide();
    }
}

// ============================================================================
// CTradingView
// ============================================================================

// FUNCTION: DK4HD 0x14027c420
CTradingView::CTradingView()
    : m_ptPos{
          { 0x35, 0x2e },
          { 0x89, 0x13d },
          { 0x9a, 0x28a },
          { 0x308, 0x144 },
          { 0x346, 0x2e4 },
          { 0x346, 0x34f },
          { 0x346, 0x30e },
          { 0x3c0, 0x2e4 },
          { 0x3c0, 0x34f },
          { 0x3c0, 0x30e },
          { 0x4a9, 0x2c7 },
          { 0x4a9, 0x35d },
          { 0x4a9, 0x2f9 },
          { 0x4a9, 0x32b },
          { 0x1be, 0x13b },
          { 0x8b, 0x180 },
          { 0xff, 0x180 },
          { 0x2f9, 0x180 },
          { 0x8b, 0x2c6 },
          { 0x93, 0x187 },
          { 0xc8, 0x303 },
          { 0x9a, 0x1fd },
          { 0x9a, 0x224 },
          { 0x89, 0x90 },
          { 0x103, 0x90 },
          { 0x92, 0x99 },
      },
      m_ptSize{
          { 0x554, 0x3b9 },
          { 0x11a, 0x2c },
          { 0x73, 0x1e },
          { 0x72, 0x1e },
          { 0x60, 0x22 },
          { 0x60, 0x22 },
          { 0x60, 0x22 },
          { 0xbc, 0x22 },
          { 0xbc, 0x22 },
          { 0xbc, 0x22 },
          { 0x8c, 0x2e },
          { 0x8c, 0x2e },
          { 0x8c, 0x2e },
          { 0x8c, 0x2e },
          { 0x90, 0x31 },
          { 0x70, 0xc6 },
          { 0x70, 0xc6 },
          { 0x70, 0xc6 },
          { 0x70, 0xc6 },
          { 0x62, 0x62 },
          { 0x2d, 0x2d },
          { 0x54, 0x16 },
          { 0x54, 0x16 },
          { 0x74, 0x74 },
          { 0x74, 0x74 },
          { 0x62, 0x62 },
      } {

    m_pTrade = NULL;

    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        m_pShipSurf[eFleetShip] = NULL;
        m_nShipSlotIndex[eFleetShip] = 6;
        m_pShipFrameSprite[eFleetShip] = NULL;
        m_pShipView[eFleetShip] = NULL;
    }

    m_pShipFrameSurf = new CSurface();
    m_pShipFrameSurf->LoadFromFile("TradeWin.dk4", 4, 0, 0);

    m_pBgSurf = NULL;
    m_pCursorSurf = NULL;
    m_pCursorSprite = NULL;

    m_pBlankFrameSurf = new CSurface();
    m_pBlankFrameSurf->LoadFromFile("TradeWin.dk4", 2, 0, 0);

    for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
        m_pCargoIconSurf[eShipLoad] = NULL;
        m_pCargoFrameSurf[eShipLoad] = new CSurface();
        m_pCargoFrameSurf[eShipLoad]->LoadFromFile("TradeWin.dk4", 2, 0, 0);
        m_pCargoFrameSprite[eShipLoad] = NULL;

        m_pWarehouseIconSurf[eShipLoad] = NULL;
        m_pWarehouseFrameSurf[eShipLoad] = new CSurface();
        m_pWarehouseFrameSurf[eShipLoad]->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(m_pCargoFrameSurf[eShipLoad]->GetSize())));

        m_pWarehouseFrameSprite[eShipLoad] = NULL;
        m_pCargoView[eShipLoad] = NULL;
        m_pCargoFrameSprite[eShipLoad] = NULL;
        m_pSpecialView[eShipLoad] = NULL;
        m_pWarehouseView[eShipLoad] = NULL;
    }

    m_pSaleBadgeSurf = new CSurface();
    m_pSaleBadgeSurf->LoadFromFile("TradeWin.dk4", 3, 0, 0);

    for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
        m_pSpecialIconSurf[eSpecialProduct] = NULL;
        m_pSpecialFrameSurf[eSpecialProduct] = new CSurface();
        m_pSpecialFrameSurf[eSpecialProduct]->LoadFromFile("TradeWin.dk4", 2, 0, 0);
        m_pSpecialFrameSprite[eSpecialProduct] = NULL;
    }

    m_eSelectedShip = (EFleetShip)0;
}

// FUNCTION: DK4HD 0x14027e1d0
CTradingView::~CTradingView() {
}

// FUNCTION: DK4HD 0x14027f280
void CTradingView::ClearCursor() {
    TV_MARKER()->Release();
    if (m_pCursorSprite != NULL) {
        m_pCursorSprite->Detach();
        delete m_pCursorSprite;
        m_pCursorSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x14027fd40
BOOL CTradingView::Create(CTrade* pTrade, ETown eTown, int nPriority, const RECT* pRect, intptr_t nId, CView* pParent) {
    (void)pRect;
    m_pTrade = pTrade;

    POINT posBase = ScalePoint(m_ptPos[0], TRUE);
    POINT sizeBase = ScalePoint(m_ptSize[0], TRUE);
    POINT posItemView1 = ScalePoint(m_ptPos[19], TRUE);
    POINT sizeItemView = ScalePoint(m_ptSize[19], TRUE);
    POINT posShipFrameView = ScalePoint(m_ptPos[23], TRUE);
    POINT distShipFrameView = ScalePoint(m_ptPos[24] - m_ptPos[23], TRUE);
    POINT sizeShipFrameView = ScalePoint(m_ptSize[23], TRUE);
    POINT distFrameShipView = ScalePoint(m_ptPos[25] - m_ptPos[23], TRUE);
    POINT sizeShipView = ScalePoint(m_ptSize[25], TRUE);
    POINT posFrameView1 = ScalePoint(m_ptPos[15], TRUE);
    POINT posFrameView2 = ScalePoint(m_ptPos[17], TRUE);
    POINT posFrameView3 = ScalePoint(m_ptPos[18], TRUE);
    POINT distFrameView = ScalePoint(m_ptPos[16] - m_ptPos[15], TRUE);
    POINT sizeFrameView = ScalePoint(m_ptSize[15], TRUE);
    POINT distFrameItemView = posItemView1 - posFrameView1;

    RECT rcSaleVal = ScaleRect(MakeRectSize(m_ptPos[20] - m_ptPos[18], m_ptSize[20]), TRUE);
    rcSaleVal -= distFrameItemView;

    char szBuff[13];

    m_eTown = eTown;
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(posBase, sizeBase), nId, pParent);
    if (bRet) {
        CTown* pTown = GetTown(eTown);
        if (pTown != NULL) {
            CSurface_FillRectColor(this, NULL, 0xFF00FF);
            CSurfaceBase_SetColorKeyPoint(this, &c_ptZero, -1);

            m_pBgSurf = new CSurface();
            m_pBgSurf->Create((const CSize*)&sizeBase);
            RECT backRect = MakeRectSize(c_ptZero, sizeBase);
            m_pBgSurf->LoadG1TEx("TradeWin.dk4", 0, &backRect, NULL, 0, 0);
            SetBackSurface(m_pBgSurf);

            int nCount = 0;
            for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
                int nShipId = GetPlayerMainFleet()->GetShipID(eFleetShip);
                m_nShipSlotIndex[eFleetShip] = 6;
                if (nShipId != 0xD0) {
                    CShip* pShip = GetShipByID(nShipId);
                    if (pShip != NULL) {
                        POINT posShip;
                        POINT posFrame = posShipFrameView + distShipFrameView * nCount;
                        posShip = (posFrame + distFrameShipView) - posBase;

                        m_pShipFrameSprite[nCount] = new CSimpleFlatSprite();
                        reinterpret_cast<CSimpleFlatSprite*>(m_pShipFrameSprite[nCount])->AttachSurface(MakeRectSize(posFrame, sizeShipFrameView), m_pShipFrameSurf, 0x18, NULL);

                        m_pShipSurf[nCount] = reinterpret_cast<const CShipBase*>(pShip)->MakeStillSurface();
                        m_pShipView[nCount] = new CFleetShipView();
                        m_pShipView[nCount]->Create(m_pShipSurf[nCount], 0x18, MakeRectSize(posShip, sizeShipView), (intptr_t)eFleetShip, this);
                        m_pShipView[nCount]->Open();

                        m_nShipSlotIndex[eFleetShip] = nCount;
                        nCount++;
                    }
                }
            }

            nCount = 0;
            for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
                POINT posFrame = posFrameView2 + distFrameView * nCount;
                m_pWarehouseFrameSprite[nCount] = new CSimpleFlatSprite();
                reinterpret_cast<CSimpleFlatSprite*>(m_pWarehouseFrameSprite[nCount])->AttachSurface(MakeRectSize(posFrame, sizeFrameView), m_pWarehouseFrameSurf[nCount], 0x18, NULL);
                nCount++;
            }

            CSurfaceTextArea cWriter(this);
            cWriter.SetTextColor(0xFFB0E2F5);
            cWriter.SetFontSize(TV_SCALED_FONT(13, 26));

            POINT pos1 = ScalePoint(m_ptPos[3], TRUE) - posBase;
            POINT size1 = ScalePoint(m_ptSize[3], TRUE);
            cWriter.SetRect(MakeRectSize(pos1, size1));
            cWriter.SetPos(pos1);
            cWriter.DrawTextCenter("\x94\x84\x8bp\x95i", FALSE, TV_ZERO_CPOINT, NULL);
            cWriter.InitArea();

            pos1 = ScalePoint(m_ptPos[2], TRUE) - posBase;
            size1 = ScalePoint(m_ptSize[2], TRUE);
            cWriter.SetRect(MakeRectSize(pos1, size1));
            cWriter.SetPos(pos1);
            cWriter.DrawTextCenter("\x93\xc1\x8eY\x95i", FALSE, TV_ZERO_CPOINT, NULL);
            cWriter.InitArea();

            cWriter.SetTextColor(0xFFEAEAEA);
            cWriter.SetFontSize(TV_SCALED_FONT(16, 32));

            cWriter.SetPos(ScalePoint(m_ptPos[4], TRUE) - posBase);
            cWriter.DrawText("\x91\x8d\x8e\xfb\x93\xfc", FALSE, NULL);

            cWriter.SetPos(ScalePoint(m_ptPos[6], TRUE) - posBase);
            cWriter.DrawText("\x91\x8d\x8ex\x8fo", FALSE, NULL);

            cWriter.SetPos(ScalePoint(m_ptPos[5], TRUE) - posBase);
            cWriter.DrawText("\x8e""c  \x8b\xe0", FALSE, NULL);

            nCount = 0;
            for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
                ETradingItem eItem = m_pTrade->GetShopSlotItem(eSpecialProduct);
                if (eItem != 0x6A) {
                    CTradingItem* pItem = GetTradingItem(eItem);
                    if (pItem != NULL) {
                        POINT posItem;
                        POINT posFrame = posFrameView3 + distFrameView * nCount;
                        posItem = (posFrame + distFrameItemView) - posBase;

                        m_pSpecialFrameSprite[nCount] = new CSimpleFlatSprite();
                        reinterpret_cast<CSimpleFlatSprite*>(m_pSpecialFrameSprite[nCount])->AttachSurface(MakeRectSize(posFrame, sizeFrameView), m_pSpecialFrameSurf[nCount], 0x18, NULL);

                        m_pSpecialIconSurf[nCount] = pItem->CreateLargeIconSurface();
                        m_pSpecialIconSurf[nCount]->CopyFrom(m_pSaleBadgeSurf, &rcSaleVal, NULL);

                        m_pSpecialView[nCount] = new CSpecialProductView();
                        m_pSpecialView[nCount]->Create(m_pSpecialIconSurf[nCount], 0x18, MakeRectSize(posItem, sizeItemView), (intptr_t)(nCount + 0xF), this);
                        m_pSpecialView[nCount]->Open();

                        UpdateSpecialProduct((ESpecialProduct)nCount);

                        CSurfaceTextArea cWriterSub(m_pSpecialFrameSurf[nCount]);
                        cWriterSub.SetFontSize(TV_CSIZE(11, 22));
                        cWriterSub.SetTextColor(0xFFEAEAEA);
                        cWriterSub.SetRect(MakeRectSize(m_ptPos[21] - m_ptPos[15], m_ptSize[21]));
                        cWriterSub.SetPos(m_ptPos[21] - m_ptPos[15]);

                        int nRank = m_pTrade->GetShopSlotRank(nCount);
                        if (eItem == GetPresentTradingItem() && nRank == 1) {
                            cWriterSub.DrawTextLegacyCenter("\x81\x9a");
                        } else {
                            wsprintfA(szBuff, "%s\x93\x99\x8b\x89", LongToString(nRank));
                            cWriterSub.DrawTextLegacyCenter(szBuff);
                        }
                        cWriterSub.InitArea();
                        nCount++;
                    }
                }
            }

            cWriter.InitArea();

            m_pCursorSurf = new CSurface();
            m_pCursorSurf->Create((const CSize*)&sizeItemView);
            CSurface_FillRectColor(m_pCursorSurf, NULL, 0xFF00FF);
            CSurfaceBase_SetColorKeyPoint(m_pCursorSurf, &c_ptZero, -1);
            CSurface_DrawBoxColor(m_pCursorSurf, NULL, 0x00FF00, 1);
        }

        UpdateShipCargo();
        UpdateWarehouse();
        UpdateMoneyText();

        CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
        pBtn->Create(0x19, MakeRectSize(ScalePoint(m_ptPos[14], TRUE) - posBase, ScalePoint(m_ptSize[14], TRUE)), 0x18, this, TV_BTN_FILE, 0x11, "\x88\xea\x8a\x87\x94\x84\x8bp", TRUE, NULL, 0);
        pBtn->Open();

        pBtn = new CStandardGraphicalButton();
        pBtn->Create(0x19, MakeRectSize(ScalePoint(m_ptPos[12], TRUE) - posBase, ScalePoint(m_ptSize[12], TRUE)), 0x16, this, TV_BTN_FILE, 0x11, "\x82\xe2\x82\xe8\x92\xbc\x82\xb5", TRUE, NULL, 0);
        pBtn->Open();

        pBtn = new CStandardGraphicalButton();
        pBtn->Create(0x19, MakeRectSize(ScalePoint(m_ptPos[13], TRUE) - posBase, ScalePoint(m_ptSize[13], TRUE)), 0x17, this, TV_BTN_FILE, 0x14, "\x8c\x88\x92\xe8", TRUE, NULL, 0);
        pBtn->Open();

        pBtn = new CStandardGraphicalButton();
        pBtn->Create(0x19, MakeRectSize(ScalePoint(m_ptPos[11], TRUE) - posBase, ScalePoint(m_ptSize[11], TRUE)), 0x19, this, TV_BTN_FILE, 0x11, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, 0);
        pBtn->Open();

        m_nDisplayMode = 0;
        if (static_cast<int>(GetPlayerActiveFleet()->GetPostPerson(static_cast<EPost>(3))) != 0xEC) {
            pBtn = new CStandardGraphicalButton();
            SIZE sizeFont = { 10, 22 };
            pBtn->Create(0x19, MakeRectSize(ScalePoint(m_ptPos[10], TRUE) - posBase, ScalePoint(m_ptSize[10], TRUE)), 0x15, this, TV_BTN_FILE, 0x11, "\x8e""d\x93\xfc\x82\xea\x92l\x95\x5c\x8e\xa6", TRUE, &sizeFont, 0);
            pBtn->Open();
        }

        TV_BALLOON()->Suspend();
    }

    return bRet;
}

// FUNCTION: DK4HD 0x140283050
void CTradingView::Release() {
    TV_BALLOON()->Resume();

    for (EFleetShip eFleetShip = (EFleetShip)0; eFleetShip < 5; ++eFleetShip) {
        if (m_pShipSurf[eFleetShip] != NULL) {
            m_pShipSurf[eFleetShip]->Release();
            delete m_pShipSurf[eFleetShip];
            m_pShipSurf[eFleetShip] = NULL;
        }
        if (m_pShipFrameSprite[eFleetShip] != NULL) {
            m_pShipFrameSprite[eFleetShip]->Detach();
            delete m_pShipFrameSprite[eFleetShip];
            m_pShipFrameSprite[eFleetShip] = NULL;
        }
    }

    if (m_pShipFrameSurf != NULL) {
        m_pShipFrameSurf->Release();
        delete m_pShipFrameSurf;
        m_pShipFrameSurf = NULL;
    }

    for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
        if (m_pCargoIconSurf[eShipLoad] != NULL) {
            m_pCargoIconSurf[eShipLoad]->Release();
            delete m_pCargoIconSurf[eShipLoad];
            m_pCargoIconSurf[eShipLoad] = NULL;
        }
        if (m_pCargoFrameSurf[eShipLoad] != NULL) {
            m_pCargoFrameSurf[eShipLoad]->Release();
            delete m_pCargoFrameSurf[eShipLoad];
            m_pCargoFrameSurf[eShipLoad] = NULL;
        }
        if (m_pCargoFrameSprite[eShipLoad] != NULL) {
            m_pCargoFrameSprite[eShipLoad]->Detach();
            delete m_pCargoFrameSprite[eShipLoad];
            m_pCargoFrameSprite[eShipLoad] = NULL;
        }
        if (m_pWarehouseIconSurf[eShipLoad] != NULL) {
            m_pWarehouseIconSurf[eShipLoad]->Release();
            delete m_pWarehouseIconSurf[eShipLoad];
            m_pWarehouseIconSurf[eShipLoad] = NULL;
        }
        if (m_pWarehouseFrameSurf[eShipLoad] != NULL) {
            m_pWarehouseFrameSurf[eShipLoad]->Release();
            delete m_pWarehouseFrameSurf[eShipLoad];
            m_pWarehouseFrameSurf[eShipLoad] = NULL;
        }
        if (m_pWarehouseFrameSprite[eShipLoad] != NULL) {
            m_pWarehouseFrameSprite[eShipLoad]->Detach();
            delete m_pWarehouseFrameSprite[eShipLoad];
            m_pWarehouseFrameSprite[eShipLoad] = NULL;
        }
    }

    if (m_pBlankFrameSurf != NULL) {
        m_pBlankFrameSurf->Release();
        delete m_pBlankFrameSurf;
        m_pBlankFrameSurf = NULL;
    }

    if (m_pSaleBadgeSurf != NULL) {
        m_pSaleBadgeSurf->Release();
        delete m_pSaleBadgeSurf;
        m_pSaleBadgeSurf = NULL;
    }

    for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
        if (m_pSpecialIconSurf[eSpecialProduct] != NULL) {
            m_pSpecialIconSurf[eSpecialProduct]->Release();
            delete m_pSpecialIconSurf[eSpecialProduct];
            m_pSpecialIconSurf[eSpecialProduct] = NULL;
        }
        if (m_pSpecialFrameSurf[eSpecialProduct] != NULL) {
            m_pSpecialFrameSurf[eSpecialProduct]->Release();
            delete m_pSpecialFrameSurf[eSpecialProduct];
            m_pSpecialFrameSurf[eSpecialProduct] = NULL;
        }
        if (m_pSpecialFrameSprite[eSpecialProduct] != NULL) {
            m_pSpecialFrameSprite[eSpecialProduct]->Detach();
            delete m_pSpecialFrameSprite[eSpecialProduct];
            m_pSpecialFrameSprite[eSpecialProduct] = NULL;
        }
    }

    if (m_pBgSurf != NULL) {
        m_pBgSurf->Release();
        delete m_pBgSurf;
        m_pBgSurf = NULL;
    }

    if (m_pCursorSurf != NULL) {
        m_pCursorSurf->Release();
        delete m_pCursorSurf;
        m_pCursorSurf = NULL;
    }

    ClearCursor();
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1402841e0
void CTradingView::UpdateMoneyText() {
    POINT pos;
    POINT size;
    const char* pszText;
    POINT posBase = ScalePoint(m_ptPos[0], TRUE);

    uint32_t dwIncome = m_pTrade->GetIncome();
    uint32_t dwExpenditure = m_pTrade->GetExpenditure();
    uint32_t dwBalance = GetPlayerForce()->GetMoney() + dwIncome - dwExpenditure;

    RECT rc = ScaleRect(MakeRectLTRB(m_ptPos[7].x, m_ptPos[7].y, m_ptPos[8].x + m_ptSize[8].x, m_ptPos[8].y + m_ptSize[8].y) - m_ptPos[0], TRUE);
    CSurface_FillRectColor(this, &rc, 0xFF00FF);

    CSurfaceTextArea cWriter(this);
    cWriter.SetFontSize(TV_SCALED_FONT(16, 32));
    cWriter.SetTextColor(0xFFEAEAEA);

    pos = ScalePoint(m_ptPos[7] - m_ptPos[0], TRUE);
    size = ScalePoint(m_ptSize[7], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    pszText = g_RingStringBuffer.Format("%d", dwIncome);
    cWriter.DrawTextRight(pszText, NULL);

    pos = ScalePoint(m_ptPos[9] - m_ptPos[0], TRUE);
    size = ScalePoint(m_ptSize[9], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    pszText = g_RingStringBuffer.Format("%d", dwExpenditure);
    cWriter.DrawTextRight(pszText, NULL);

    pos = ScalePoint(m_ptPos[8] - m_ptPos[0], TRUE);
    size = ScalePoint(m_ptSize[8], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    pszText = g_RingStringBuffer.Format("%d", dwBalance);
    cWriter.DrawTextRight(pszText, NULL);

    cWriter.InitArea();
    Invalidate();
}

// FUNCTION: DK4HD 0x140284a40
void CTradingView::UpdateSpecialProduct(ESpecialProduct eSlot) {
    char szBuff[13];
    POINT pos = (m_ptPos[20] - m_ptPos[18]) - m_ptPos[19] + m_ptPos[15];
    RECT rc = ScaleRect(MakeRectSize(pos + 5, *reinterpret_cast<const POINT*>(&static_cast<const SPoint2D&>(fn_1400ea690(reinterpret_cast<const SPoint2D*>(&m_ptSize[20]), 10)))), TRUE);
    CSurface_FillRectColor(m_pSpecialIconSurf[eSlot], &rc, 0);

    CSurfaceTextArea cWriter(m_pSpecialIconSurf[eSlot]);
    cWriter.SetFontSize(TV_SCALED_FONT(11, 22));

    if (m_pTrade->IsOverLimit(m_pTrade->GetShopSlotProduct(eSlot))) {
        cWriter.SetTextColor(0xFF00FFFF);
    } else {
        cWriter.SetTextColor(0xFFEAEAEA);
    }

    wsprintfA(szBuff, "%d", m_pTrade->GetShopSlotStock(eSlot));
    cWriter.SetRect(rc);
    cWriter.DrawTextCenter(szBuff, FALSE, TV_ZERO_CPOINT, NULL);
    cWriter.InitArea();

    RECT rc2 = MakeRectSize(m_ptPos[22] - m_ptPos[15], m_ptSize[22]);
    m_pSpecialFrameSurf[eSlot]->CopyFrom(m_pBlankFrameSurf, &rc2, &rc2);

    CSurfaceTextArea cWriter2(m_pSpecialFrameSurf[eSlot]);
    cWriter2.SetFontSize(TV_CSIZE(11, 22));

    wsprintfA(szBuff, "%6d", m_pTrade->GetProductBuyPrice(m_pTrade->GetShopSlotProduct(eSlot)));
    if (m_pTrade->IsOverLimit(m_pTrade->GetShopSlotProduct(eSlot))) {
        cWriter2.SetTextColor(0xFF00FFFF);
    } else {
        cWriter2.SetTextColor(0xFFEAEAEA);
    }

    cWriter2.SetRect(rc2);
    reinterpret_cast<CTextArea*>(&cWriter2)->SetPosXY(rc2.left, rc2.top);
    cWriter2.DrawTextLegacyCenter(szBuff);
    cWriter2.InitArea();
    cWriter2.SetTextColor(0xFFEAEAEA);
}

// FUNCTION: DK4HD 0x140285190
void CTradingView::UpdateShipCargo() {
    char szBuff[21];

    POINT posBase = ScalePoint(m_ptPos[0], TRUE);
    POINT sizeItemView = ScalePoint(m_ptSize[19], TRUE);
    POINT posFrameView = ScalePoint(m_ptPos[15], TRUE);
    POINT distFrameView = ScalePoint(m_ptPos[16] - m_ptPos[15], TRUE);
    POINT distFrameItemView = ScalePoint(m_ptPos[19] - m_ptPos[15], TRUE);
    POINT sizeFrameView = ScalePoint(m_ptSize[15], TRUE);

    EFleetShip eShip = GetSelectedShip();

    for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
        if (m_pCargoView[eShipLoad] != NULL) {
            m_pCargoView[eShipLoad]->Release();
            delete m_pCargoView[eShipLoad];
            m_pCargoView[eShipLoad] = NULL;
        }
        if (m_pCargoFrameSprite[eShipLoad] != NULL) {
            m_pCargoFrameSprite[eShipLoad]->Detach();
            delete m_pCargoFrameSprite[eShipLoad];
            m_pCargoFrameSprite[eShipLoad] = NULL;
        }
        if (m_pCargoIconSurf[eShipLoad] != NULL) {
            m_pCargoIconSurf[eShipLoad]->Release();
            delete m_pCargoIconSurf[eShipLoad];
            m_pCargoIconSurf[eShipLoad] = NULL;
        }
    }

    if (eShip != 6) {
        POINT pos = ScalePoint(m_ptPos[1], TRUE) - posBase;
        POINT size = ScalePoint(m_ptSize[1], TRUE);
        RECT rc = MakeRectSize(pos, size);
        CSurface_FillRectColor(this, &rc, 0xFF00FF);

        CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(eShip));
        if (pShip != NULL) {
            RECT rcGrade = MakeRectSize(m_ptPos[21] - m_ptPos[15], m_ptSize[21]);
            RECT rcPrice = MakeRectSize(m_ptPos[22] - m_ptPos[15], m_ptSize[22]);
            POINT posGrade;
            posGrade.x = rcGrade.left;
            posGrade.y = rcGrade.top;
            POINT posPrice;
            posPrice.x = rcPrice.left;
            posPrice.y = rcPrice.top;

            ShowShipSelectMarker(m_nShipSlotIndex[eShip], m_pCursorSurf, 0x19);

            CSurfaceTextArea cWriter(this);
            cWriter.SetFontSize(TV_SCALED_FONT(13, 26));
            cWriter.SetTextColor(0xFFB0E2F5);

            pos = ScalePoint(m_ptPos[1], TRUE) - posBase;
            size = ScalePoint(m_ptSize[1], TRUE);
            rc = MakeRectSize(pos, size);
            cWriter.SetRect(rc);
            cWriter.SetPos(pos);
            wsprintfA(szBuff, "%s\x8d\x86", pShip->GetName());
            cWriter.DrawTextCenter(szBuff, FALSE, TV_ZERO_CPOINT, NULL);
            cWriter.InitArea();

            int nCabinCount = reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount(10);
            int nCount = 0;

            for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
                POINT posItem;
                POINT posFrame = posFrameView + distFrameView * nCount;
                posItem = (posFrame + distFrameItemView) - posBase;

                if (nCabinCount > nCount) {
                    m_pCargoFrameSprite[nCount] = new CSimpleFlatSprite();
                    reinterpret_cast<CSimpleFlatSprite*>(m_pCargoFrameSprite[nCount])->AttachSurface(MakeRectSize(posFrame, sizeFrameView), m_pCargoFrameSurf[nCount], 0x18, NULL);
                }

                STradeShipLoad* pLoad = m_pTrade->GetBuyLoad(eShip, eShipLoad);
                if (pLoad->IsValid()) {
                    CTradingItem* pItem = GetTradingItem(static_cast<ETradingItem>(pLoad->GetTradingItem()));
                    if (pItem != NULL) {
                        m_pCargoIconSurf[nCount] = pItem->CreateLargeIconSurface();
                        m_pCargoView[nCount] = new CShipCargoView();
                        m_pCargoView[nCount]->Create(m_pCargoIconSurf[nCount], 0x18, MakeRectSize(posItem, sizeItemView), (intptr_t)(nCount + 5), this);
                        m_pCargoView[nCount]->Open();
                    }
                }

                m_pCargoFrameSurf[nCount]->CopyFrom(m_pBlankFrameSurf, NULL, NULL);
                m_pCargoFrameSurf[nCount]->CopyFrom(m_pBlankFrameSurf, NULL, NULL);

                CSurfaceTextArea cWriterSub(m_pCargoFrameSurf[nCount]);
                cWriterSub.SetFontSize(TV_CSIZE(11, 22));

                if (pLoad->IsValid()) {
                    cWriterSub.SetRect(rcGrade);
                    cWriterSub.SetPos(posGrade);

                    if (!pLoad->IsBought() && m_nDisplayMode == 1) {
                        cWriterSub.SetTextColor(0xFFFFC080);
                        if (pLoad->IsZeroPrice()) {
                            cWriterSub.DrawTextLegacyCenter("\x90\xed\x97\x98\x95i");
                        } else {
                            wsprintfA(szBuff, "%6d", pLoad->GetPrice());
                            cWriterSub.DrawTextLegacyCenter(szBuff);
                        }
                    } else {
                        cWriterSub.SetTextColor(0xFFEAEAEA);
                        if (pLoad->IsBought()) {
                            cWriterSub.SetTextColor(0xFFFF8080);
                        }
                        if (pLoad->IsSpecial()) {
                            cWriterSub.DrawTextLegacyCenter("\x81\x9a");
                        } else {
                            wsprintfA(szBuff, "%s\x93\x99\x8b\x89", LongToString(pLoad->GetRank()));
                            cWriterSub.DrawTextLegacyCenter(szBuff);
                        }
                    }

                    cWriterSub.SetTextColor(0xFFEAEAEA);
                    cWriterSub.SetRect(rcPrice);
                    cWriterSub.SetPos(posPrice);

                    if (!pLoad->IsBought()) {
                        wsprintfA(szBuff, "%6d", CalcSellPrice(m_eTown, static_cast<ETradingItem>(pLoad->GetTradingItem()), pLoad->GetRank()));
                        cWriterSub.DrawTextLegacyCenter(szBuff);
                    } else {
                        wsprintfA(szBuff, "%6d", pLoad->GetPrice());
                        cWriterSub.DrawTextLegacyCenter(szBuff);
                    }
                } else if (nCabinCount > nCount) {
                    cWriterSub.SetTextColor(0xFFEAEAEA);
                    cWriterSub.SetRect(rcGrade);
                    cWriterSub.SetPos(posGrade);
                    cWriterSub.DrawTextLegacyCenter("\x81\x5c");

                    cWriterSub.SetRect(rcPrice);
                    cWriterSub.SetPos(posPrice);
                    cWriterSub.DrawTextLegacyCenter("\x81\x5c");
                }

                cWriterSub.InitArea();
                nCount++;
            }

            Invalidate();
        }
    }
}

// FUNCTION: DK4HD 0x140288830
void CTradingView::UpdateWarehouse() {
    char szBuff[13];

    POINT posBase = ScalePoint(m_ptPos[0], TRUE);
    POINT sizeItemView = ScalePoint(m_ptSize[19], TRUE);
    POINT sizeFrameView = ScalePoint(m_ptSize[15], TRUE);
    POINT posFrameView = ScalePoint(m_ptPos[17], TRUE);
    POINT distFrameView = ScalePoint(m_ptPos[16] - m_ptPos[15], TRUE);
    POINT distFrameItemView = ScalePoint(m_ptPos[19] - m_ptPos[15], TRUE);

    EFleetShip eShip = GetSelectedShip();

    for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
        if (m_pWarehouseView[eShipLoad] != NULL) {
            m_pWarehouseView[eShipLoad]->Release();
            delete m_pWarehouseView[eShipLoad];
            m_pWarehouseView[eShipLoad] = NULL;
        }
        if (m_pWarehouseIconSurf[eShipLoad] != NULL) {
            m_pWarehouseIconSurf[eShipLoad]->Release();
            delete m_pWarehouseIconSurf[eShipLoad];
            m_pWarehouseIconSurf[eShipLoad] = NULL;
        }
    }

    if (eShip != 6) {
        RECT rcGrade = MakeRectSize(m_ptPos[21] - m_ptPos[15], m_ptSize[21]);
        RECT rcPrice = MakeRectSize(m_ptPos[22] - m_ptPos[15], m_ptSize[22]);
        POINT posGrade;
        posGrade.x = rcGrade.left;
        posGrade.y = rcGrade.top;
        POINT posPrice;
        posPrice.x = rcPrice.left;
        posPrice.y = rcPrice.top;

        int nCount = 0;

        for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
            POINT posFrame = posFrameView + distFrameView * nCount;
            POINT posItem = (posFrame + distFrameItemView) - posBase;

            CSurface_FillRectColor(m_pWarehouseFrameSurf[nCount], NULL, 0xFF00FF);

            CSurfaceTextArea cWriter(m_pWarehouseFrameSurf[nCount]);
            cWriter.SetFontSize(TV_CSIZE(11, 22));

            SShipLoad* pLoad = m_pTrade->GetSellLoad(eShip, eShipLoad);
            if (pLoad->IsValid()) {
                CTradingItem* pItem = GetTradingItem(static_cast<ETradingItem>(pLoad->GetTradingItem()));
                if (pItem != NULL) {
                    m_pWarehouseIconSurf[nCount] = pItem->CreateLargeIconSurface();
                    m_pWarehouseView[nCount] = new CWarehouseView();
                    m_pWarehouseView[nCount]->Create(m_pWarehouseIconSurf[nCount], 0x18, MakeRectSize(posItem, sizeItemView), (intptr_t)(nCount + 10), this);
                    m_pWarehouseView[nCount]->Open();

                    cWriter.SetRect(rcGrade);
                    cWriter.SetPos(posGrade);

                    if (m_nDisplayMode == 1) {
                        cWriter.SetTextColor(0xFFFFC080);
                        if (pLoad->IsZeroPrice()) {
                            cWriter.DrawTextLegacyCenter("\x90\xed\x97\x98\x95i");
                        } else {
                            wsprintfA(szBuff, "%6d", pLoad->GetPrice());
                            cWriter.DrawTextLegacyCenter(szBuff);
                        }
                    } else {
                        cWriter.SetTextColor(0xFFEAEAEA);
                        if (pLoad->IsSpecial()) {
                            cWriter.DrawTextLegacyCenter("\x81\x9a");
                        } else {
                            wsprintfA(szBuff, "%s\x93\x99\x8b\x89", LongToString(pLoad->GetRank()));
                            cWriter.DrawTextLegacyCenter(szBuff);
                        }
                    }

                    cWriter.SetTextColor(0xFFEAEAEA);
                    cWriter.SetRect(rcPrice);
                    cWriter.SetPos(posPrice);
                    wsprintfA(szBuff, "%6d", CalcSellPrice(m_eTown, static_cast<ETradingItem>(pLoad->GetTradingItem()), pLoad->GetRank()));
                    cWriter.DrawTextLegacyCenter(szBuff);
                }
            } else {
                cWriter.SetTextColor(0xFFEAEAEA);
                cWriter.SetRect(rcGrade);
                cWriter.SetPos(posGrade);
                cWriter.DrawTextLegacyCenter("\x81\x5c");

                cWriter.SetRect(rcPrice);
                cWriter.SetPos(posPrice);
                cWriter.DrawTextLegacyCenter("\x81\x5c");
            }

            cWriter.InitArea();
            nCount++;
        }
    }
}

// FUNCTION: DK4HD 0x14028b700
void CTradingView::ShowShipSelectMarker(int nSlotIndex, CSurface* pCursorSurf, int nPriority) {
    (void)pCursorSurf;
    (void)nPriority;
    RECT rc = MakeRectSize(m_pShipView[nSlotIndex]->GetScreenPos(), m_pShipView[nSlotIndex]->GetSize());
    TV_MARKER()->ShowType(rc, 3, NULL, 0x259);
}

// FUNCTION: DK4HD 0x14028bc20
void CTradingView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    void* pPerson = GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility());
    switch (nId) {
    case 0x18:
        SellAllCargo();
        break;
    case 0x16:
        if (ShowYesNoPersonId(static_cast<CPerson*>(pPerson), 0x37D)) {
            ShowPersonMessageId(static_cast<CPerson*>(pPerson), 0x37E);
            ResetTrade(FALSE);
        } else {
            ShowPersonMessageId(static_cast<CPerson*>(pPerson), 0x37F);
        }
        break;
    case 0x17:
        if (!m_pTrade->ExecTrade()) {
            g_ViewManager.EndModal(nId, TRUE);
        }
        break;
    case 0x19:
        ResetTrade(TRUE);
        g_ViewManager.EndModal(nId, TRUE);
        break;
    case 0x15: {
        if (m_nDisplayMode == 0) {
            m_nDisplayMode = 1;
        } else {
            m_nDisplayMode = 0;
        }
        const char* szTradingViewMode[2] = {
            "\x8e""d\x93\xfc\x82\xea\x92l\x95\x5c\x8e\xa6",
            "\x93\x99\x8b\x89\x95\x5c\x8e\xa6"
        };
        SIZE sizeFont[2] = {
            { 10, 22 },
            { 11, 22 }
        };
        CStandardGraphicalButton* pBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(0x15));
        pBtn->ChangeFontSize(sizeFont[m_nDisplayMode]);
        pBtn->ChangeText(szTradingViewMode[m_nDisplayMode]);
        UpdateWarehouse();
        UpdateShipCargo();
        break;
    }
    default:
        if (nId >= 0 && nId < 5) {
            SetSelectedShip((EFleetShip)nId);
            UpdateShipCargo();
            UpdateWarehouse();
        }
        if (nId >= 0xF && nId < 0x14) {
            BuySpecialProduct((ESpecialProduct)(nId - 0xF));
        } else if (nId >= 5 && nId < 10) {
            SellCargo((EShipLoad)(nId - 5));
        } else if (nId >= 10 && nId < 0xF) {
            CancelSellWarehouse((EShipLoad)(nId - 10));
        }
        break;
    }
}

// FUNCTION: DK4HD 0x14028c120
void CTradingView::ShowShipBalloon(int eShip, const POINT& ptPos) {
    CShip* pShip = NULL;
    if (eShip != 0xD0) {
        pShip = GetShipByID(eShip);
        int nTypeId = pShip->GetShipTypeID();
        const char* pszText = g_RingStringBuffer.Format("%s\x8d\x86\x0a%s", pShip->GetName(), GetShipType(nTypeId)->GetName());
        TV_BALLOON()->Show(pszText, ptPos, 2, 0, -4, NULL);
    } else {
        TV_BALLOON()->Hide();
    }
}

// FUNCTION: DK4HD 0x14028c390
CView* CTradingView::GetCancelView() {
    CView* pView = GetChild(0x19);
    if (pView != NULL) {
        return pView;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14028c580
CView* CTradingView::GetFirstFocusView() {
    CView* pView = GetChild(0x19);
    if (pView != NULL) {
        return pView;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14028c890
CView* CTradingView::GetDefaultFocusView() {
    CView* pView = GetLastFocusView();
    if (pView != NULL) {
        return pView;
    }
    return GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14028c9c0
CView* CTradingView::GetNextFocusView(CView* pStart, EFocusDir eDir) {
    CStraightViewSeeker cViewSeeker;
    return SeekFocusView(&cViewSeeker, pStart, eDir);
}

// FUNCTION: DK4HD 0x14028cc20
EFleetShip CTradingView::GetSelectedShip() const {
    return m_eSelectedShip;
}

// FUNCTION: DK4HD 0x14028cd70
CTrade* CTradingView::GetTrade() const {
    return m_pTrade;
}

// FUNCTION: DK4HD 0x14028d310
BOOL CTradingView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x14028d350
BOOL CTradingView::OnKey(const DWORD* pKey) {
    return CView::OnKey(pKey);
}

// FUNCTION: DK4HD 0x14028e5d0
void CTradingView::ResetTrade(BOOL bInitOnly) {
    m_pTrade->ResetOverLimitFlags();
    m_pTrade->InitTradeData();
    if (!bInitOnly) {
        UpdateShipCargo();
        UpdateWarehouse();
    }

    for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
        ETradingItem eItem = m_pTrade->GetShopSlotItem(eSpecialProduct);
        if (eItem != 0x6A) {
            CTown* pTown = GetCurrentTown();
            for (ESpecialProduct eSpecialProductCnt = (ESpecialProduct)0; eSpecialProductCnt < 5; ++eSpecialProductCnt) {
                if (pTown->IsSpecialProductAvailable(eSpecialProductCnt)) {
                    ETradingItem eTownItem = pTown->GetSpecialProductItem(eSpecialProductCnt, 0);
                    if (eTownItem != 0x6A && eTownItem == eItem) {
                        m_pTrade->UpdateOverLimit(eSpecialProductCnt, TRUE, TRUE);
                        break;
                    }
                }
            }
        }
    }

    m_pTrade->RefreshBuyPrices();

    if (!bInitOnly) {
        int nCount = 0;
        for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
            ETradingItem eItem = m_pTrade->GetShopSlotItem(eSpecialProduct);
            if (eItem != 0x6A) {
                UpdateSpecialProduct((ESpecialProduct)nCount);
                nCount++;
            }
        }
        UpdateMoneyText();
    }
}

// FUNCTION: DK4HD 0x14028e840
void CTradingView::SellAllCargo() {
    EFleetShip eShip = GetSelectedShip();
    if (eShip != 6) {
        EShipLoad eShipLoadWarehouse = (EShipLoad)0;
        for (EShipLoad eShipLoadCargo = (EShipLoad)0; eShipLoadCargo < 5; ++eShipLoadCargo) {
            STradeShipLoad* pCargo = m_pTrade->GetBuyLoad(eShip, eShipLoadCargo);
            if (pCargo->IsValid() && !pCargo->IsBought()) {
                for (; eShipLoadWarehouse < 5; ++eShipLoadWarehouse) {
                    SShipLoad* pWarehouse = m_pTrade->GetSellLoad(eShip, eShipLoadWarehouse);
                    if (!pWarehouse->IsValid()) {
                        pWarehouse->CopyFrom(pCargo);
                        pCargo->Reset();
                        m_pTrade->AddIncome(CalcSellPrice(m_eTown, static_cast<ETradingItem>(pWarehouse->GetTradingItem()), pWarehouse->GetRank()));
                        break;
                    }
                }
            }
        }

        UpdateShipCargo();
        UpdateWarehouse();
        UpdateMoneyText();
    }
}

// FUNCTION: DK4HD 0x14028ea50
void CTradingView::CancelBuyCargo(EShipLoad eLoad) {
    EFleetShip eShip = GetSelectedShip();
    if (eShip != 6) {
        STradeShipLoad* pCargo = m_pTrade->GetBuyLoad(eShip, eLoad);
        if (pCargo->IsValid()) {
            if (!pCargo->IsBought()) {
                return;
            }
            ETradingItem eItem = static_cast<ETradingItem>(pCargo->GetTradingItem());
            CTown* pTown = GetCurrentTown();
            for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
                if (pTown->IsSpecialProductAvailable(eSpecialProduct)) {
                    ETradingItem eTownItem = pTown->GetSpecialProductItem(eSpecialProduct, 0);
                    if (eTownItem != 0x6A && eTownItem == eItem) {
                        m_pTrade->UpdateOverLimit(eSpecialProduct, FALSE, FALSE);
                        m_pTrade->DecBuyCount(eSpecialProduct);
                        break;
                    }
                }
            }

            for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
                if (m_pTrade->GetShopSlotItem(eSpecialProduct) == eItem) {
                    pCargo->Reset();
                    m_pTrade->AddShopStock(eSpecialProduct, 1);
                    m_pTrade->SubExpenditure(m_pTrade->GetProductBuyPrice(m_pTrade->GetShopSlotProduct(eSpecialProduct)));
                    UpdateShipCargo();
                    UpdateSpecialProduct(eSpecialProduct);
                    UpdateMoneyText();
                    break;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x14028ed10
void CTradingView::SellCargo(EShipLoad eLoad) {
    EFleetShip eShip = GetSelectedShip();
    if (eShip != 6) {
        STradeShipLoad* pCargo = m_pTrade->GetBuyLoad(eShip, eLoad);
        if (pCargo->IsBought()) {
            CancelBuyCargo(eLoad);
            return;
        }

        int nCount = 0;
        for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
            SShipLoad* pWarehouse = m_pTrade->GetSellLoad(eShip, eShipLoad);
            if (!pWarehouse->IsValid() && nCount < 5) {
                pWarehouse->CopyFrom(pCargo);
                pCargo->Reset();
                m_pTrade->AddIncome(CalcSellPrice(m_eTown, static_cast<ETradingItem>(pWarehouse->GetTradingItem()), pWarehouse->GetRank()));
                UpdateShipCargo();
                UpdateWarehouse();
                UpdateMoneyText();
                break;
            }
            nCount++;
        }
    }
}

// FUNCTION: DK4HD 0x14028ef80
void CTradingView::SetSelectedShip(EFleetShip eShip) {
    m_eSelectedShip = eShip;
}

// FUNCTION: DK4HD 0x14028efb0
void CTradingView::BuySpecialProduct(ESpecialProduct eSlot) {
    EFleetShip eShip = GetSelectedShip();
    if (m_pTrade->GetShopSlotStock(eSlot) <= 0) {
        return;
    }
    if (eShip != 6) {
        CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(eShip));
        if (pShip != NULL) {
            int nCabinCount = reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount(10);
            int nCount = 0;
            for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
                STradeShipLoad* pCargo = m_pTrade->GetBuyLoad(eShip, eShipLoad);
                if (!pCargo->IsValid() && nCabinCount > nCount) {
                    m_pTrade->SubShopStock(eSlot, 1);

                    SShipLoad sShipLoad;
                    sShipLoad.Set(
                        m_pTrade->GetShopSlotItem(eSlot),
                        GetCurrentTown()->GetSpecialProductRank(m_pTrade->GetShopSlotProduct(eSlot)),
                        GetCurrentTown()->GetID(),
                        m_pTrade->GetProductBuyPrice(m_pTrade->GetShopSlotProduct(eSlot))
                    );
                    pCargo->Set(sShipLoad, TRUE);
                    m_pTrade->AddExpenditure(pCargo->GetPrice());

                    CTown* pTown = GetCurrentTown();
                    for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
                        if (pTown->IsSpecialProductAvailable(eSpecialProduct)) {
                            ETradingItem eTownItem = pTown->GetSpecialProductItem(eSpecialProduct, 0);
                            if (eTownItem != 0x6A && eTownItem == static_cast<ETradingItem>(pCargo->GetTradingItem())) {
                                m_pTrade->IncBuyCount(eSpecialProduct);
                                m_pTrade->UpdateOverLimit(eSpecialProduct, TRUE, FALSE);
                                break;
                            }
                        }
                    }

                    UpdateSpecialProduct(eSlot);
                    UpdateShipCargo();
                    UpdateMoneyText();
                    return;
                }
                nCount++;
            }
            if (nCabinCount < nCount) {
            }
        }
    }
}

// FUNCTION: DK4HD 0x14028f3e0
void CTradingView::CancelSellWarehouse(EShipLoad eLoad) {
    EFleetShip eShip = GetSelectedShip();
    if (eShip != 6) {
        CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerMainFleet())->GetShip(static_cast<EFleetShip>(eShip));
        if (pShip != NULL) {
            int nCabinCount = reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount(10);
            int nCount = 0;
            for (EShipLoad eShipLoad = (EShipLoad)0; eShipLoad < 5; ++eShipLoad) {
                STradeShipLoad* pCargo = m_pTrade->GetBuyLoad(eShip, eShipLoad);
                if (!pCargo->IsValid() && nCabinCount > nCount) {
                    SShipLoad* pWarehouse = m_pTrade->GetSellLoad(eShip, eLoad);
                    pCargo->SetFromSell(*pWarehouse);
                    pWarehouse->Clear();
                    m_pTrade->SubIncome(CalcSellPrice(m_eTown, static_cast<ETradingItem>(pCargo->GetTradingItem()), pCargo->GetRank()));
                    UpdateWarehouse();
                    UpdateShipCargo();
                    UpdateMoneyText();
                    break;
                } else if (nCabinCount < nCount) {
                    ShowPersonMessageId(static_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())), 0x37B);
                    break;
                }
                nCount++;
            }
        }
    }
}

// FUNCTION: DK4HD 0x14028f670
void CTradingView::ShowCargoBalloon(ETradingItem eItem, const POINT& ptPos) {
    CTradingItem* pItem = NULL;
    if (eItem != 0x6A) {
        pItem = GetTradingItem(eItem);
        ETradingItemKind eKind = pItem->GetKind();
        const char* pszText = g_RingStringBuffer.Format(
            "%s\x0a%s    %3d\x81\x93",
            pItem->GetName(),
            GetTradingItemKindName(eKind),
            GetCurrentTown()->GetMarketPrice(eKind)
        );
        TV_BALLOON()->Show(pszText, ptPos, 0, 0, -4, NULL);
    } else {
        TV_BALLOON()->Hide();
    }
}

// FUNCTION: DK4HD 0x14028f7d0
void CTradingView::ShowSpecialProductBalloon(ESpecialProduct eSlot, const POINT& ptPos) {
    CTradingItem* pItem = NULL;
    if (eSlot != 6) {
        pItem = GetTradingItem(GetCurrentTown()->GetSpecialProductItem(eSlot, 1));
        ETradingItemKind eKind = pItem->GetKind();
        const char* pszText = g_RingStringBuffer.Format(
            "%s\x0a%s    %3d\x81\x93",
            pItem->GetName(),
            GetTradingItemKindName(eKind),
            GetCurrentTown()->GetMarketPrice(eKind)
        );
        TV_BALLOON()->Show(pszText, ptPos, 0, 0, -4, NULL);
    } else {
        TV_BALLOON()->Hide();
    }
}

// FUNCTION: DK4HD 0x14028fc10
void CTradingView::ShowWarehouseBalloon(ETradingItem eItem, const POINT& ptPos) {
    CTradingItem* pItem = NULL;
    if (eItem != 0x6A) {
        pItem = GetTradingItem(eItem);
        ETradingItemKind eKind = pItem->GetKind();
        const char* pszText = g_RingStringBuffer.Format(
            "%s\x0a%s    %3d\x81\x93",
            pItem->GetName(),
            GetTradingItemKindName(eKind),
            GetCurrentTown()->GetMarketPrice(eKind)
        );
        TV_BALLOON()->Show(pszText, ptPos, 0, 0, -4, NULL);
    } else {
        TV_BALLOON()->Hide();
    }
}

// ============================================================================
// Small COMDAT / bleed helpers from TradingView.cpp & TradingItem.cpp boundary
// ============================================================================

struct STVFlagTag {};
struct STVField0Tag {};
struct STVField1Tag {};
struct STVField2Tag {};
struct STVField3Tag {};
struct STVField4Tag {};
struct STVField5Tag {};
struct STVField6Tag {};

template <typename Tag>
struct TBitFlags8 {
    uint8_t m_byFlags;
    static uint8_t BitMask(int nBit);
    int Get(int nBit) const;
};

template <typename Tag>
struct TByteField {
    uint8_t m_byVal;
    int Get() const;
};

// FUNCTION: DK4HD 0x14028fbc0
template <>
uint8_t TBitFlags8<STVFlagTag>::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x14028d060
template <>
int TBitFlags8<STVFlagTag>::Get(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14028f650
template <>
int TByteField<STVField0Tag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14028f9f0
template <>
int TByteField<STVField1Tag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14028fa10
template <>
int TByteField<STVField2Tag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14028fa30
template <>
int TByteField<STVField3Tag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14028fa50
template <>
int TByteField<STVField4Tag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14028fa70
template <>
int TByteField<STVField5Tag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14028fa90
template <>
int TByteField<STVField6Tag>::Get() const {
    return m_byVal;
}
