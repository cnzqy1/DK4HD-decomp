#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x1442a9568
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "Trade.h"
#include "Base/String.h"
#include "RouteMap.h"
#include "ViewManager.h"
#include <string.h>

#pragma warning(disable: 4250)

// ============================================================================
// This TU's views of the enums it has a static operator++ copy for
// ============================================================================

enum EFleetShip { FLEETSHIP_MIN = 0, NUM_FLEETSHIP = 5 };
enum EItem { ITEM_MIN = 0, NUM_ITEM = 0xE7 };
enum EShipLoad { SHIPLOAD_MIN = 0, NUM_SHIPLOAD = 5 };

#define TRADE_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define TRADE_MAX(a, b) (((a) > (b)) ? (a) : (b))

// ============================================================================
// External declarations
// ============================================================================

struct STradeByteVal8 {
    uint8_t m_byVal;
    int Get() const; // 0x1402764e0
};

struct STradeByteVal8B {
    uint8_t m_byVal;
    uint8_t Get() const; // 0x140276e50
};

struct STradeByteVal8C {
    uint8_t m_byVal;
    uint8_t Get() const; // 0x140279bc0
};

struct STradeByteVal8D {
    uint8_t m_byVal;
    uint8_t Get() const; // 0x14027a260
};

struct SWordVal16A {
    uint16_t m_wVal;
    uint16_t Get() const; // 0x14027a280
};

struct SWordVal16B {
    uint16_t m_wVal;
    uint16_t Get() const; // 0x14027a2a0
};

struct STradeByteVal8E {
    uint8_t m_byVal;
    uint8_t Get() const; // 0x14027a2c0
};

struct STradeByteVal8F {
    uint8_t m_byVal;
    uint8_t Get() const; // 0x14027a2e0
};

struct STradeByteVal8G {
    uint8_t m_byVal;
    uint8_t Get() const; // 0x14027a300
};

struct STradeDwordFlag {
    uint32_t m_dwFlags;

    static uint32_t BitMask(int nBit); // 0x140276af0
    uint32_t Get(int nBit) const;      // 0x140275420
    void Set(int nBit, BOOL bOn);      // 0x140279410
};

struct STradeByteFlag {
    uint8_t m_byFlags;

    static uint8_t BitMask(int nBit); // 0x14027a320
    void Set(int nBit, BOOL bOn);     // 0x1402799c0
};

enum EItemOwnerType : int;
enum EItem : int;
enum ESkill : int;
enum ECabinKind : int;
enum EPost : int;
enum EPerson : int;
enum ETradingItemKind : int;
enum ERequestKind : int;
enum EFleetShip : int;

struct SItemOwner {
    SItemOwner(EItemOwnerType nOwnerType); // 0x140127080
    virtual ~SItemOwner();                 // 0x1401271b0

    int m_eType;
    int m_nID;
};

struct SMenuOption {
    SMenuOption(int nArg1 = 0, int nArg2 = 0); // 0x140111910
    int m_bDisableCancel;
    int m_nDefaultIndex;
};

struct SElementalMenuItem {
    const char* m_pszText;
    int m_bVisible;
    int m_bEnabled;
    uint32_t m_uFlags;
};

class CRequest : public CSaveObject {
public:
    ETown GetTownID() const;             // 0x1401520c0
    ERequestKind GetKind() const;        // 0x140135170
    EItem GetItem() const;               // 0x1401351f0
    ETradingItem GetTradingItem() const; // 0x140159ad0
    uint16_t GetCount() const;           // 0x140159010
};

class CItem : public CSaveObject {
public:
    int IsOwnedByPlayer() const;                                              // 0x140128600
    int GetKind() const;                                                      // 0x140127bc0
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip); // 0x1401272d0
};

class CTradingItem : public CSaveObject {
public:
    int GetBasePrice() const;                                                 // 0x140126760
    uint8_t m_pad08[0x0D];
    STradeByteVal8 m_byOriginItem; // +0x15

    int GetRequiredItem() const;                                                                  // 0x140275350
    ETradingItemKind GetKind() const;                                                             // 0x1400f5050 (Fleet.cpp)
    void SetOnMarket();                                                                           // 0x140265830
    int StartGoldRoad(ETown eBuyTown, ETown eSellTown, uint32_t dwBuyPrice, uint32_t dwSellPrice); // 0x140291200
};

class CTradingItemElement {
public:
    int GetBoomItem() const;                                                                      // 0x140141790 (ListView.cpp)
    CTradingItem* Get(int eItem);                                                                 // 0x1400bc550
    int CanCreateGoldRoad(ETradingItem eItem, ETown eTown, uint32_t dwBuyPrice, uint32_t dwSellPrice); // 0x140290040
};

class CPlayerPerson {
public:
    BOOL IsTreasureMapFlag() const;                                   // 0x140135320
    void SetTreasureMapFlag(int bFlag);                               // 0x140153f90
    int GetSex() const;                                               // 0x1401e0910
    void SetSex(int nType);                                           // 0x1401e11a0
};

class CPerson : public CSaveObject {
public:
    int GetSkillWithCabin(ESkill eSkill, ECabinKind eCabin) const;        // 0x1401ca2c0
    void AddMentalExp(uint32_t dwMentalExp, BOOL bShowEffect);        // 0x1401c82a0
};


class CForce : public CSaveObject {
public:
    void SubMoney(uint32_t dwAmount);
    uint32_t GetMoney() const;                        // 0x14010a5a0
    void AddMoney(int nDelta);                        // 0x1401064d0
    void AddSeaPower(ESeaArea eSeaArea, int nDelta);  // 0x140106580
};

class CShipBase {
public:
    int GetCabinCount(int eCabinKind) const;          // 0x14023e530
};

class CShip {
public:
    struct SShipLoad* GetLoad(int);                // 0x1400f2fc0 (Fleet.cpp)
    void ClearLoad(int);                    // 0x1400fce10 (Fleet.cpp)
    void SetLoad(int eLoad, const SShipLoad* pLoad);     // 0x140231940
    int CompactLoads();                               // 0x1402309b0
};

class CFleet {
public:
    CShip* GetShip(EFleetShip eFleetShip);     // 0x1400a7f00
};

class CPlayerFleetData {
public:
    EPerson GetPostPerson(EPost nCabin);              // 0x1401de9d0
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();               // 0x140084870 (CombatCrew.cpp)
    CFleet* GetPlayerFleetRaw();                 // 0x14009bd40
};

class CTownScene {
public:
    int CheckHostile();        // 0x14026eeb0
    void PassDays(int nDays);  // 0x14026b900
    void RefreshView();        // 0x14026d030
};
class CDk4Game {
public:
    int GetCurrentFacility() const; // 0x1400a7e40
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};

class CWorldBasePad {
public:
    uint8_t m_pad00[0x184E8];
};

class CWorld : public CWorldBasePad, public CTradingItemElement {
};

class CTradingView : public CSurfaceSpriteView {
public:
    CTradingView(); // 0x14027c420
    virtual ~CTradingView();

    BOOL Create(CTrade* pTrade, ETown eTown, int nPriority, const RECT* pRc, intptr_t nId, CView* pParent); // 0x14027fd40

    uint8_t m_pad1A8[0x930 - 0x1A8];
};
static_assert(sizeof(CTradingView) == 0x930, "CTradingView size");

class CPriceInformationView : public CSurfaceSpriteView {
public:
    CPriceInformationView(); // 0x14027ad90
    virtual ~CPriceInformationView();

    BOOL Create(ETown eTown, ETradingItemKind eKind, int nPriority, intptr_t nId, CView* pParent); // 0x14027f5f0

    uint8_t m_pad1A8[0x8E8 - 0x1A8];
};
static_assert(sizeof(CPriceInformationView) == 0x8E8, "CPriceInformationView size");

class CTradeMenu {
public:
    int Select(); // 0x14027a6a0
    int m_nSelection;
};

struct SSellGoldRoadParam {
    ETown m_eBuyTown;         // +0x00
    uint32_t m_dwBuyPrice;    // +0x04
    int m_nRank;              // +0x08
    ETradingItem m_eItem;     // +0x0C
    uint32_t m_dwSellPrice;   // +0x10
};
static_assert(sizeof(SSellGoldRoadParam) == 0x14, "SSellGoldRoadParam size");

extern CDk4Game g_Dk4Game;                      // 0x1442988f0
extern CTradeMenu g_TradeMenu;                  // 0x1442a9580
extern CViewManager g_ViewManager;              // 0x1442a9650
extern CWorld g_World;                          // 0x1442a9f80

extern CRequest* GetRequest(int nForce);                                       // 0x1400bc3c0
extern CPerson* GetPlayerPersonLocal();                                        // 0x14009bde0
extern int GetPlayerPersonIDLocal();                                           // 0x14009be20
extern CForce* GetPlayerForce();                                               // 0x14008c850
extern int GetPlayerForceIdHelper();                                           // 0x1400c6090
extern CPerson* GetPerson(int nPersonID);                                      // 0x14002fdc0
extern CItem* GetItem(int nItemID);                                            // 0x14006fe40
extern CTown* GetTownByID(int eTown);                                          // 0x1400a8330
extern CTown* GetCurrentTown();                                                // 0x14026dc80
extern ETown GetCurrentTownID();                                               // 0x14026dce0
extern CTradingItem* GetTradingItem(int eItem);                                // 0x1400bc510
extern CTradingItemElement* GetTradingItemElement();                           // 0x1402a8c90
extern CFleetElement* GetFleetElement();                                       // 0x1402a7c30
extern uint32_t ClampUint(uint32_t dwMin, uint32_t dwVal, uint32_t dwMax);     // 0x1401c7e80 STATIC in Person.cpp
extern uint32_t MaxUint32(uint32_t dwA, uint32_t dwB);                         // 0x1400ea3c0
extern int GetCrtRandMod(int nMax);                                            // 0x140140ab0
extern char* LongToString(int32_t nValue);                                     // 0x140246370
extern UINT ShowInvestmentPad(UINT nUnit, UINT nMaxAmount, int nPriority);     // 0x1402972a0
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOption); // 0x1401443f0
extern void ShowNarrationMessageId(int nMsgId, ...);                           // 0x1401472a0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);            // 0x140147810
extern void ShowPostMessageTable(int nPost, const int* panMsgTable, ...);      // 0x140147a10
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);              // 0x1401487a0
extern BOOL ShowYesNoPostTable(int nPost, const int* panMsgTable, ...);        // 0x1401489b0

extern void fn_1400edc80(void*, int, int, int, int, int);
extern int fn_1400f50a0(void*, int);

extern int Culture_GetItemPrice(CCulture* pCulture, ETradingItem eItem);       // 0x1401695e0
extern void Culture_SetItemPrice(CCulture* pCulture, ETradingItem eItem, int nPrice); // 0x14016bd10

static const int c_anConfirmTradeMsg[10] = { 0xC, -1, 0xD, 0xE, 0xF, 0x10, 0x11, 0x12, -1, 0 }; // 0x14055e8d8
static const int c_anHaggleMsg[10] = { 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0 };     // 0x14055e900
static const int c_anOverLimitMsg[10] = { 0x381, -1, 0x382, 0x383, 0x384, 0x385, 0x386, 0x387, 0x388, 0 }; // 0x14055f130
static const RECT c_rcTradingViewInit = { 0, 0, 8, 8 };                                     // 0x1405a49d0

static SElementalMenuItem s_aTradeMenuItems[4] = { // 0x140689eb0
    { "\x8c\xf0\x88\xd5", 1, 1, 0 },
    { "\x8f\xa4\x8b\xc6\x93\x8a\x8e\x91", 1, 1, 0 },
    { "\x91\x8a\x8f\xea\x8f\xee\x95\xf1", 1, 1, 0 },
    { "\x8c\xf0\x88\xd5\x8f\x8a\x82\xf0\x8fo\x82\xe9", 1, 1, 0 },
};

// ============================================================================
// Small COMDAT / inline helpers
// ============================================================================

// FUNCTION: DK4HD 0x1402747a0
static EFleetShip& operator++(EFleetShip& e) {
    e = (EFleetShip)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1402747d0
static EItem& operator++(EItem& e) {
    e = (EItem)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140274800
static EShipLoad& operator++(EShipLoad& e) {
    e = (EShipLoad)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140274830
inline ESpecialProduct& operator++(ESpecialProduct& e) {
    e = (ESpecialProduct)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140274860
static inline ETown& operator++(ETown& e) {
    e = (ETown)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140274890
inline ETradingItem& operator++(ETradingItem& e) {
    e = (ETradingItem)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1402748c0
static ETradingItemKind& operator++(ETradingItemKind& e) {
    e = (ETradingItemKind)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140275330
int FixTownGoodsSpec::GetRequiredDevelop() const {
    return devThreshold;
}

// FUNCTION: DK4HD 0x1402764e0
int STradeByteVal8::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140276e50
uint8_t STradeByteVal8B::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140279bc0
uint8_t STradeByteVal8C::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14027a260
uint8_t STradeByteVal8D::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14027a280
uint16_t SWordVal16A::Get() const {
    return m_wVal;
}

// FUNCTION: DK4HD 0x14027a2a0
uint16_t SWordVal16B::Get() const {
    return m_wVal;
}

// FUNCTION: DK4HD 0x14027a2c0
uint8_t STradeByteVal8E::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14027a2e0
uint8_t STradeByteVal8F::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14027a300
uint8_t STradeByteVal8G::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140275350
int CTradingItem::GetRequiredItem() const {
    return m_byOriginItem.Get();
}

// FUNCTION: DK4HD 0x140276af0
uint32_t STradeDwordFlag::BitMask(int nBit) {
    return (uint32_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x140275420
uint32_t STradeDwordFlag::Get(int nBit) const {
    return m_dwFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x140279410
void STradeDwordFlag::Set(int nBit, BOOL bOn) {
    if (bOn) {
        m_dwFlags |= BitMask(nBit);
    } else {
        m_dwFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x14027a320
uint8_t STradeByteFlag::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x1402799c0
void STradeByteFlag::Set(int nBit, BOOL bOn) {
    if (bOn) {
        m_byFlags |= BitMask(nBit);
    } else {
        m_byFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x140275220
static ETradingItem GetGlobalFashionItem() {
    return (ETradingItem)GetTradingItemElement()->GetBoomItem();
}

// FUNCTION: DK4HD 0x140275260
static uint32_t Town_GetInvestMaximum(const CTown* pTown, ETownDevelop eDevelop) {
    return pTown->GetInvestMinimum(eDevelop) * 20;
}

// FUNCTION: DK4HD 0x1402753a0
static CFleet* GetPlayerMainFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1402753e0
static CPlayerFleetData* GetPlayerFleetData() {
    return GetFleetElement()->GetPlayerFleet();
}

// ============================================================================
// STradeShipLoad / STradeShopSlot methods
// ============================================================================

// FUNCTION: DK4HD 0x1402764a0
int STradeShipLoad::IsBought() const {
    return m_bBought;
}

// FUNCTION: DK4HD 0x140277040
void STradeShipLoad::Reset() {
    Clear();
    m_bBought = FALSE;
}

// FUNCTION: DK4HD 0x1402793b0
void STradeShipLoad::Set(SShipLoad load, BOOL bBought) {
    CopyFrom(&load);
    m_bBought = bBought;
}

// FUNCTION: DK4HD 0x140275640
int STradeShopSlot::GetStock() const {
    return m_nStock;
}

// FUNCTION: DK4HD 0x140275660
ESpecialProduct STradeShopSlot::GetProduct() const {
    return m_eSpecialProduct;
}

// FUNCTION: DK4HD 0x1402758c0
int STradeShopSlot::GetRank() const {
    return m_nRank;
}

// FUNCTION: DK4HD 0x1402758e0
ETradingItem STradeShopSlot::GetItem() const {
    return m_eTradingItem;
}

// FUNCTION: DK4HD 0x1402762f0
BOOL STradeShopSlot::IsValid() const {
    return (m_eTradingItem != INVALID_TRADINGITEM) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140276e70
void STradeShopSlot::Reset() {
    m_eSpecialProduct = INVALID_SPECIALPRODUCT;
    m_eTradingItem = INVALID_TRADINGITEM;
    m_nStock = 0;
}

// ============================================================================
// Free trade helper functions
// ============================================================================

// FUNCTION: DK4HD 0x1402751a0
int GetTownProductStock(ETown eTown, ESpecialProduct eSlot) {
    if (eTown != INVALID_TOWN && eSlot != INVALID_SPECIALPRODUCT) {
        CTown* pTown = GetTownByID(eTown);
        if (pTown) {
            int nStock = pTown->GetStock(eSlot);
            return nStock;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1402752b0
int GetMarketPriceInfoFee(ETown eTargetTown, ETown eCurTown) {
    int nFee = 200;
    if (eTargetTown == eCurTown) {
        nFee = 0;
    } else if (GetTownByID(eTargetTown)->GetPlayerShare() > 0) {
        nFee = 50;
    }
    return nFee;
}

// FUNCTION: DK4HD 0x1402763b0
ESpecialProduct FindSpecialProductSlot(ETown eTown, ETradingItem eItem) {
    if (eItem != INVALID_TRADINGITEM && eTown != INVALID_TOWN) {
        CTown* pTown = GetTownByID(eTown);
        if (pTown) {
            for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
                if (pTown->GetSpecialProductItem(eSpecialProduct, TRUE) == eItem &&
                    pTown->GetSpecialProductRank(eSpecialProduct) < 6) {
                    return eSpecialProduct;
                }
            }
        }
    }
    return INVALID_SPECIALPRODUCT;
}

// FUNCTION: DK4HD 0x140275900
uint32_t CalcSellPrice(ETown eTown, ETradingItem eItem, int nRank) {
    uint32_t dwPrice = 1;
    if (eItem != INVALID_TRADINGITEM && eTown != INVALID_TOWN) {
        ESpecialProduct eSlot = FindSpecialProductSlot(eTown, eItem);
        CTown* pTown = GetTownByID(eTown);
        if (pTown) {
            if (eSlot != INVALID_SPECIALPRODUCT) {
                dwPrice = pTown->GetSellPrice(eItem, nRank);
                dwPrice /= 2;
            } else {
                dwPrice = pTown->GetRegionalSellPrice(eItem, nRank);
            }
        }
        if (GetPlayerPersonIDLocal() == 2) {
            dwPrice = (dwPrice * 105) / 100;
        }
    }
    return MaxUint32(1, dwPrice);
}

// FUNCTION: DK4HD 0x140274a70
static void CheckTradeDeliverRequest() {
    CRequest* pReq = GetRequest(0x45);
    if (pReq->IsValid() && ((const CRequest*)pReq)->GetTownID() == GetCurrentTownID() && !((const CPlayerPerson*)GetPlayerPersonLocal())->IsTreasureMapFlag()) {
        void* pPerson = GetCurrentTown()->GetGuildPerson(((const CDk4Game*)&g_Dk4Game)->GetCurrentFacility());
        if (((const CRequest*)pReq)->GetKind() == 2) {
            ETradingItem eItem = pReq->GetTradingItem();
            int nHave = fn_1400f50a0(GetPlayerMainFleet(), eItem);
            if (nHave >= pReq->GetCount()) {
                fn_1400edc80(GetPlayerMainFleet(), eItem, 3, INVALID_TOWN, 0, -(int)pReq->GetCount());
                ((CPlayerPerson*)GetPlayerPersonLocal())->SetTreasureMapFlag(TRUE);
                ShowPersonMessageId((CPerson*)pPerson, 0xB49, GetTradingItem(eItem)->GetName());
            }
        }
    }
}

// FUNCTION: DK4HD 0x140276850
static void TriggerNewProductFashion(ETradingItem eItem) {
    ETown eTownNotFashionTable[97];
    ETown eTownShareTable[97];
    int nNotFashionCount = 0;
    int nShareCount = 0;
    ETown eTown;
    for (eTown = (ETown)0; eTown < 0x61; ++eTown) {
        eTownNotFashionTable[eTown] = INVALID_TOWN;
        CTown* pTown = GetTownByID(eTown);
        if (pTown && pTown->GetPlayerShare() > 0) {
            eTownShareTable[nShareCount] = eTown;
            nShareCount++;
            STownFashion* pFashion = pTown->GetFashion((ETownFashion)0);
            if (!pFashion->IsValid()) {
                eTownNotFashionTable[nNotFashionCount] = eTown;
                nNotFashionCount++;
            }
        }
    }

    if (nNotFashionCount > 0) {
        eTown = eTownNotFashionTable[GetCrtRandMod(nNotFashionCount)];
    } else if (nShareCount > 0) {
        eTown = eTownShareTable[GetCrtRandMod(nShareCount)];
    } else {
        return;
    }

    CTown* pTargetTown = GetTownByID(eTown);
    if (pTargetTown && pTargetTown->FindFashion(eItem) == (ETownFashion)3) {
        pTargetTown->SetFashionFirst(eItem, 1);
        ShowNarrationMessageId(0xFD, pTargetTown->GetName());
    }
}

// FUNCTION: DK4HD 0x14027a370
static BOOL ShowTownMarketPrice(ETown eTown, void* pPerson) {
    BOOL bShown = FALSE;
    CTown* pTown = GetTownByID(eTown);
    if (pTown) {
        uint32_t dwFee = GetMarketPriceInfoFee(eTown, GetCurrentTownID());
        if (GetPlayerForce()->GetMoney() >= dwFee) {
            ((CForce*)GetPlayerForce())->SubMoney(dwFee);
            bShown = TRUE;
        } else {
            ShowPersonMessageId((CPerson*)pPerson, 0x38C);
            bShown = FALSE;
        }
        if (bShown) {
            CPriceInformationView* pView = new CPriceInformationView;
            pView->Create(eTown, (ETradingItemKind)FALSE, 0x17, -1, NULL);
            pView->Open();
            g_ViewManager.EndModal(-1, TRUE);
            g_ViewManager.SetModal(TRUE);
            while (((const CDk4Game*)&g_Dk4Game)->IsPlaying() && g_ViewManager.CView::IsModal()) {
                g_ViewManager.PumpMessage();
            }
            pView->Close();
            pView->DestroyChildren();
            pView->Release();
            delete pView;
        }
    }
    return bShown;
}

// FUNCTION: DK4HD 0x14027a6a0
int CTradeMenu::Select() {
    SMenuOption sMenuOption(0, 0);
    m_nSelection = ShowElementalMenu(s_aTradeMenuItems, 4, &sMenuOption);
    return m_nSelection;
}

// ============================================================================
// CTrade methods
// ============================================================================

// FUNCTION: DK4HD 0x140274740
CTrade::CTrade() {
    m_bGoldRoadStarted = FALSE;
}

// FUNCTION: DK4HD 0x140274780
CTrade::~CTrade() {
}

// FUNCTION: DK4HD 0x140274960
void CTrade::AddShopStock(int nSlot, int nDelta) {
    m_aShopSlot[nSlot].m_nStock += nDelta;
}

// FUNCTION: DK4HD 0x140279a60
void CTrade::SubShopStock(int nSlot, int nDelta) {
    if (m_aShopSlot[nSlot].m_nStock - nDelta < 0) {
        m_aShopSlot[nSlot].m_nStock = 0;
    } else {
        m_aShopSlot[nSlot].m_nStock -= nDelta;
    }
}

// FUNCTION: DK4HD 0x1402749b0
void CTrade::AddExpenditure(uint32_t dwAmount) {
    m_dwTotalExpenditure = ClampUint(0, m_dwTotalExpenditure + dwAmount, 99999999);
}

// FUNCTION: DK4HD 0x140274a10
void CTrade::AddIncome(uint32_t dwAmount) {
    m_dwTotalIncome = ClampUint(0, m_dwTotalIncome + dwAmount, 99999999);
}

// FUNCTION: DK4HD 0x140279b00
void CTrade::SubExpenditure(uint32_t dwAmount) {
    m_dwTotalExpenditure = ClampUint(0, m_dwTotalExpenditure - dwAmount, 99999999);
}

// FUNCTION: DK4HD 0x140279b60
void CTrade::SubIncome(uint32_t dwAmount) {
    m_dwTotalIncome = ClampUint(0, m_dwTotalIncome - dwAmount, 99999999);
}

// FUNCTION: DK4HD 0x140275880
uint32_t CTrade::GetExpenditure() const {
    return m_dwTotalExpenditure;
}

// FUNCTION: DK4HD 0x1402758a0
uint32_t CTrade::GetIncome() const {
    return m_dwTotalIncome;
}

// FUNCTION: DK4HD 0x140275610
int CTrade::GetAvailStock(ESpecialProduct eSlot) const {
    return m_aProductInfo[eSlot].m_nAvailStock;
}

// FUNCTION: DK4HD 0x140275680
STradeShipLoad* CTrade::GetBuyLoad(int eShip, int eLoad) {
    return &m_aaBuyLoad[eShip][eLoad];
}

// FUNCTION: DK4HD 0x140275840
SShipLoad* CTrade::GetSellLoad(int eShip, int eLoad) {
    return &m_aaSellLoad[eShip][eLoad];
}

// FUNCTION: DK4HD 0x1402756c0
int CTrade::GetShopSlotStock(int nSlot) const {
    return m_aShopSlot[nSlot].GetStock();
}

// FUNCTION: DK4HD 0x140275720
ESpecialProduct CTrade::GetShopSlotProduct(int nSlot) const {
    return m_aShopSlot[nSlot].GetProduct();
}

// FUNCTION: DK4HD 0x140275780
int CTrade::GetShopSlotRank(int nSlot) const {
    return m_aShopSlot[nSlot].GetRank();
}

// FUNCTION: DK4HD 0x1402757e0
ETradingItem CTrade::GetShopSlotItem(int nSlot) const {
    return m_aShopSlot[nSlot].GetItem();
}

// FUNCTION: DK4HD 0x1402762d0
BOOL CTrade::IsOverLimit(ESpecialProduct eSlot) const {
    return m_abOverLimit[eSlot];
}

// FUNCTION: DK4HD 0x140276350
BOOL CTrade::IsShopSlotValid(int nSlot) const {
    return m_aShopSlot[nSlot].IsValid();
}

// FUNCTION: DK4HD 0x1402764c0
BOOL CTrade::IsSingleLotBonus(ESpecialProduct eSlot) const {
    return m_abSingleLotBonus[eSlot];
}

// FUNCTION: DK4HD 0x140277090
void CTrade::ResetShopSlot(int nSlot) {
    m_aShopSlot[nSlot].Reset();
}

// FUNCTION: DK4HD 0x140279920
void CTrade::SetShopSlot(int nSlot, ESpecialProduct eSlot, ETradingItem eItem, int nRank, int nStock) {
    m_aShopSlot[nSlot].m_eSpecialProduct = eSlot;
    m_aShopSlot[nSlot].m_eTradingItem = eItem;
    m_aShopSlot[nSlot].m_nRank = nRank;
    m_aShopSlot[nSlot].m_nStock = nStock;
}

// FUNCTION: DK4HD 0x140275470
int CTrade::GetBuyableStock(ESpecialProduct eSlot) const {
    CTown* pTown = GetCurrentTown();
    int nBase = pTown->GetBaseStock(eSlot);
    int nStock = pTown->GetStock(eSlot);
    int nBought = pTown->GetBought(eSlot);
    return TRADE_MAX(0, TRADE_MIN(nStock, nBase * pTown->GetShare((EForce)GetPlayerForceIdHelper()) / 100 - nBought));
}

// FUNCTION: DK4HD 0x140275f00
void CTrade::ResetOverLimitFlags() {
    for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
        m_abOverLimit[eSpecialProduct] = FALSE;
    }
}

// FUNCTION: DK4HD 0x140274c40
void CTrade::CheckSpecialProductUnlock() {
    EItem aeItem[231];
    ESpecialProduct aeSpecialProduct[5];
    CTown* pTown = GetCurrentTown();
    void* pPerson = pTown->GetGuildPerson(((const CDk4Game*)&g_Dk4Game)->GetCurrentFacility());
    CRequest* pReq = GetRequest(0x45);
    int nCount = 0;

    for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
        if (!pReq->IsValid() || eItem != ((const CRequest*)pReq)->GetItem()) {
            CItem* pItem = GetItem(eItem);
            if (pItem && pItem->IsOwnedByPlayer() && pItem->GetKind() == 0) {
                for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
                    ETradingItem eGoods = pTown->GetSpecialProductItem(eSpecialProduct, FALSE);
                    if (eGoods != INVALID_TRADINGITEM) {
                        CTradingItem* pGoods = GetTradingItem(eGoods);
                        if (pGoods &&
                            pGoods->GetRequiredItem() == (int)eItem &&
                            pTown->IsSpecialProductLocked(eSpecialProduct) &&
                            pTown->GetDevelop((ETownDevelop)0) >= pTown->GetGoodsSpec(eSpecialProduct)->GetRequiredDevelop()) {
                            aeItem[nCount] = eItem;
                            aeSpecialProduct[nCount] = eSpecialProduct;
                            nCount++;
                        }
                    }
                }
            }
        }
    }

    if (nCount > 0) {
        int nIdx = GetCrtRandMod(nCount);
        ESpecialProduct eSlot = aeSpecialProduct[nIdx];
        if (eSlot != INVALID_SPECIALPRODUCT) {
            ETradingItem eGoods = pTown->GetSpecialProductItem(eSlot, FALSE);
            if (eGoods != INVALID_TRADINGITEM) {
                CItem* pItem = GetItem(aeItem[nIdx]);
                CTradingItem* pGoods = GetTradingItem(eGoods);
                if (pItem && pGoods) {
                    if (ShowYesNoPersonId((CPerson*)pPerson, 0x374, pItem->GetName(), pGoods->GetName())) {
                        pGoods->SetOnMarket();
                        pTown->UnlockSpecialProduct(eSlot);
                        pItem->ChangeOwner((EItemOwnerType)6, 6, 0);
                        ShowPersonMessageId((CPerson*)pPerson, 0x375);
                        TriggerNewProductFashion(eGoods);
                    } else {
                        ShowPersonMessageId((CPerson*)pPerson, 0x376);
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140275a20
void CTrade::CheckGoldRoad() {
    int nCount = 0;
    SSellGoldRoadParam SellParam[25];

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            ETown eBuyTown = (ETown)m_aaSellLoad[i][j].GetTown();
            uint32_t dwBuyPrice = (uint32_t)m_aaSellLoad[i][j].GetPrice();
            int nRank = m_aaSellLoad[i][j].GetRank();
            ETradingItem eItem = (ETradingItem)m_aaSellLoad[i][j].GetTradingItem();
            if (eItem == INVALID_TRADINGITEM) {
                continue;
            }
            if (eBuyTown == INVALID_TOWN) {
                continue;
            }
            uint32_t dwSellPrice = CalcSellPrice(GetCurrentTownID(), eItem, nRank);
            SellParam[nCount].m_eBuyTown = eBuyTown;
            SellParam[nCount].m_dwBuyPrice = dwBuyPrice;
            SellParam[nCount].m_nRank = nRank;
            SellParam[nCount].m_eItem = eItem;
            SellParam[nCount].m_dwSellPrice = dwSellPrice;
            nCount++;
        }
    }

    if (nCount == 0) {
        return;
    }

    int nCreated = 0;
    for (int i = 0; i < nCount; i++) {
        if (!g_World.CanCreateGoldRoad(
                SellParam[i].m_eItem, SellParam[i].m_eBuyTown, SellParam[i].m_dwBuyPrice, SellParam[i].m_dwSellPrice)) {
            continue;
        }
        CTradingItem* pItem = g_World.Get(SellParam[i].m_eItem);
        pItem->StartGoldRoad(SellParam[i].m_eBuyTown, GetCurrentTownID(), SellParam[i].m_dwBuyPrice, SellParam[i].m_dwSellPrice);
        nCreated++;
    }

    if (nCreated == 0) {
        return;
    }
    m_bGoldRoadStarted = TRUE;
}

// FUNCTION: DK4HD 0x140275f80
void CTrade::DoInvest() {
    CTown* pTown = GetCurrentTown();
    CForce* pForce = GetPlayerForce();
    void* pPerson = pTown->GetGuildPerson(((const CDk4Game*)&g_Dk4Game)->GetCurrentFacility());
    uint32_t dwMin = pTown->GetInvestMinimum((ETownDevelop)0);
    uint32_t dwMax = Town_GetInvestMaximum(pTown, (ETownDevelop)0);
    uint32_t dwMoney = pForce->GetMoney();
    int nShare = pTown->GetShare((EForce)GetPlayerForceIdHelper());

    if (nShare > 0) {
        ShowPersonMessageId((CPerson*)pPerson, 0x38B);
    } else {
        ShowPersonMessageId((CPerson*)pPerson, 0x38A);
    }

    if (dwMoney < dwMin) {
        ShowPersonMessageId((CPerson*)pPerson, 0x37A);
        return;
    }

    if (dwMoney < dwMax) {
        dwMax = dwMoney;
    }

    uint32_t dwAmount = ShowInvestmentPad(dwMin, dwMax, 0x191);
    if (dwAmount == 0) {
        ShowPersonMessageId((CPerson*)pPerson, 0x378);
        return;
    }

    ShowPersonMessageId((CPerson*)pPerson, 0x379);
    ((CForce*)pForce)->SubMoney(dwAmount);
    pTown->AddInvest((ETownDevelop)0, (EForce)GetPlayerForceIdHelper(), dwAmount);
    if (nShare > 0) {
        pTown->ChangeShare((EForce)GetPlayerForceIdHelper(), (int)(dwAmount / dwMin), FALSE, TRUE);
    }

    m_pTownScene->PassDays(1);
    m_pTownScene->RefreshView();
}

// FUNCTION: DK4HD 0x1402761a0
BOOL CTrade::CanBuyOverLimit() const {
    CTown* pTown = GetCurrentTown();
    if (pTown->GetPlayerShare() < 100) {
        int ePerson = GetPlayerFleetData()->GetPostPerson((EPost)3);
        if (ePerson != 0xEC) {
            CPerson* pPerson = GetPerson(ePerson);
            if (pPerson && pPerson->GetSkillWithCabin((ESkill)(4), (ECabinKind)(0x14)) >= 160) {
                for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
                    if (pTown->IsSpecialProductAvailable(eSpecialProduct) && pTown->GetStock(eSpecialProduct) > 0) {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140276500
void CTrade::Enter(CTownScene* pTownScene) {
    CTown* pTown = GetCurrentTown();
    void* pPerson = pTown->GetGuildPerson(((const CDk4Game*)&g_Dk4Game)->GetCurrentFacility());
    const char* pszFacility = "\x91\x8d\x93\xc2\x95{";
    BOOL bHasShare;

    m_pTownScene = pTownScene;
    if (m_pTownScene->CheckHostile()) {
        return;
    }

    CheckTradeDeliverRequest();

    if (pTown->IsFacilityOpen(6)) {
        pszFacility = "\x89\xa4\x8b{";
    }

    m_bHaggled = FALSE;
    m_bVisited = FALSE;

    InitTradeData();
    ResetOverLimitFlags();
    CheckSpecialProductUnlock();
    InitProductTable();

    if (!m_bVisited) {
        m_bVisited = TRUE;
        m_bHaggled = FALSE;

        ETownState eState = pTown->GetState();
        int nMsgId;
        const char* pszParam = NULL;
        if (eState == (ETownState)0) {
            nMsgId = 0x393;
        } else if (eState == (ETownState)3) {
            nMsgId = 0x394;
        } else if (eState == (ETownState)4) {
            nMsgId = 0x395;
        } else if (GetGlobalFashionItem() != INVALID_TRADINGITEM && GetCrtRandMod(2) == 0) {
            nMsgId = 0x3A0;
            pszParam = GetTradingItem(GetGlobalFashionItem())->GetName();
        } else {
            nMsgId = 9;
        }
        ShowPersonMessageId((CPerson*)pPerson, nMsgId, pszParam);
    } else {
        ShowPersonMessageId((CPerson*)pPerson, 0x377);
    }

    if (pTown->GetShare((EForce)GetPlayerForceIdHelper()) > 0) {
        bHasShare = TRUE;
    } else {
        bHasShare = FALSE;
    }

    while (((const CDk4Game*)&g_Dk4Game)->IsPlaying()) {
        switch (g_TradeMenu.Select()) {
        case 0:
            if (bHasShare) {
                DoTrade();
                InitProductTable();
            } else {
                ShowPersonMessageId((CPerson*)pPerson, 0x389, pszFacility);
            }
            break;
        case 1:
            DoInvest();
            InitProductTable();
            break;
        case 2:
            DoMarketPriceInfo();
            break;
        case 3:
            g_TradeMenu.m_nSelection = 0;
            return;
        }
        m_pTownScene->RefreshView();
    }
}

// FUNCTION: DK4HD 0x140276b40
void CTrade::DoMarketPriceInfo() {
    void* pPerson = GetCurrentTown()->GetGuildPerson(((const CDk4Game*)&g_Dk4Game)->GetCurrentFacility());
    ShowPersonMessageId((CPerson*)pPerson, 0x13);

    CMarketPriceRouteMap cRouteMap;
    cRouteMap.CreateAndOpen(9);
    while (((const CDk4Game*)&g_Dk4Game)->IsPlaying()) {
        ETown eTown = (ETown)cRouteMap.SelectTown();
        if (eTown != INVALID_TOWN) {
            if (ShowTownMarketPrice(eTown, pPerson)) {
                cRouteMap.RefreshCurPos();
            }
        } else {
            break;
        }
    }
    cRouteMap.CloseAndRelease();
}

// FUNCTION: DK4HD 0x140276cb0
BOOL CTrade::TryHaggle(uint32_t* pdwIncome, uint32_t* pdwExpenditure, int ePerson) {
    CPerson* pPerson = GetPerson(ePerson);
    if (pPerson) {
        int nSkill = pPerson->GetSkillWithCabin((ESkill)(4), (ECabinKind)(0x14));
        int nProb = TRADE_MIN(100, (nSkill - 60) / 2);
        if (GetCrtRandMod(100) < nProb) {
            int nRate = TRADE_MIN(15, (GetCurrentTown()->GetPlayerShare() + 6) / 7);
            *pdwIncome = (*pdwIncome * (100 + nRate)) / 100;
            *pdwExpenditure = (*pdwExpenditure * (100 - nRate)) / 100;
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140276eb0
void CTrade::RefreshBuyPrices() {
    CTown* pTown = GetCurrentTown();
    int nSlot = 0;
    for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
        if (eSpecialProduct != INVALID_SPECIALPRODUCT) {
            int nRank = pTown->GetSpecialProductRank(eSpecialProduct);
            if (nRank < 6) {
                ETradingItem eItem = pTown->GetSpecialProductItem(eSpecialProduct, FALSE);
                if (eItem != INVALID_TRADINGITEM) {
                    if (IsOverLimit(GetShopSlotProduct(nSlot))) {
                        m_aProductInfo[eSpecialProduct].m_dwBuyPrice = m_aProductInfo[eSpecialProduct].m_dwDoubleBuyPrice;
                    } else {
                        m_aProductInfo[eSpecialProduct].m_dwBuyPrice = pTown->GetSellPrice(eItem, pTown->GetSpecialProductRank(eSpecialProduct));
                    }
                    nSlot++;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1402770f0
BOOL CTrade::ExecTrade() {
    uint32_t ulTotalIncome = GetIncome();
    uint32_t ulTotalExpenditure = GetExpenditure();
    CTown* pTown = GetCurrentTown();
    void* pPerson = pTown->GetGuildPerson(((const CDk4Game*)&g_Dk4Game)->GetCurrentFacility());

    if (ulTotalIncome > 0 || ulTotalExpenditure > 0) {
        uint32_t dwNeedMoney = 0;
        if (ulTotalExpenditure > ulTotalIncome) {
            dwNeedMoney = ulTotalExpenditure - ulTotalIncome;
        }

        if (GetPlayerForce()->GetMoney() >= dwNeedMoney) {
            if (!ShowYesNoPostTable(3, c_anConfirmTradeMsg)) {
                return TRUE;
            }

            BOOL bHaggle = FALSE;
            int ePerson = GetPlayerFleetData()->GetPostPerson((EPost)3);
            if (ePerson != 0xEC && !m_bHaggled) {
                bHaggle = TryHaggle(&ulTotalIncome, &ulTotalExpenditure, ePerson);
            }

            if (ulTotalExpenditure > ulTotalIncome) {
                ((CForce*)GetPlayerForce())->SubMoney(ulTotalExpenditure - ulTotalIncome);
            } else {
                GetPlayerForce()->AddMoney((int)(ulTotalIncome - ulTotalExpenditure));
            }

            CommitShipLoads();

            int anBuyTradingItemKindNum[19];
            int anSellTradingItemKindNum[19];
            int anSellTradingItemNum[105];
            uint32_t aulBuyTradingItemKindExpenses[19];
            uint32_t aulSellTradingItemKindExpenses[19];

            memset(anBuyTradingItemKindNum, 0, sizeof(anBuyTradingItemKindNum));
            memset(anSellTradingItemKindNum, 0, sizeof(anSellTradingItemKindNum));
            memset(anSellTradingItemNum, 0, sizeof(anSellTradingItemNum));
            memset(aulBuyTradingItemKindExpenses, 0, sizeof(aulBuyTradingItemKindExpenses));
            memset(aulSellTradingItemKindExpenses, 0, sizeof(aulSellTradingItemKindExpenses));

            for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                CShip* pShip = ((CFleet*)GetPlayerMainFleet())->GetShip((EFleetShip)eFleetShip);
                if (pShip) {
                    int nCargoCount = ((const CShipBase*)pShip)->GetCabinCount(0x0A);
                    int nIdx = 0;
                    for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
                        if (nCargoCount > nIdx) {
                            STradeShipLoad* pBuy = GetBuyLoad(eFleetShip, eShipLoad);
                            if (pBuy->IsValid() && pBuy->IsBought()) {
                                int eKind = GetTradingItem((ETradingItem)pBuy->GetTradingItem())->GetKind();
                                anBuyTradingItemKindNum[eKind]++;
                                aulBuyTradingItemKindExpenses[eKind] += pTown->GetSellPrice((ETradingItem)pBuy->GetTradingItem(), pBuy->GetRank());
                            }
                            SShipLoad* pSell = GetSellLoad(eFleetShip, eShipLoad);
                            if (pSell->IsValid()) {
                                int eKind = GetTradingItem((ETradingItem)pSell->GetTradingItem())->GetKind();
                                anSellTradingItemKindNum[eKind]++;
                                aulSellTradingItemKindExpenses[eKind] += CalcSellPrice(GetCurrentTownID(), (ETradingItem)pSell->GetTradingItem(), pSell->GetRank());
                                anSellTradingItemNum[(ETradingItem)pSell->GetTradingItem()]++;
                            }
                        }
                        nIdx++;
                    }
                }
            }

            for (ETradingItemKind eTradingItemKind = TRADINGITEMKIND_MIN; eTradingItemKind < NUM_TRADINGITEMKIND; ++eTradingItemKind) {
                if (anBuyTradingItemKindNum[eTradingItemKind] > 0) {
                    pTown->AdjustMarketPricesBuy(
                        (ETradingItemKind)eTradingItemKind,
                        (uint32_t)anBuyTradingItemKindNum[eTradingItemKind],
                        aulBuyTradingItemKindExpenses[eTradingItemKind] / (uint32_t)anBuyTradingItemKindNum[eTradingItemKind]);
                }
                if (anSellTradingItemKindNum[eTradingItemKind] > 0) {
                    pTown->AdjustMarketPricesSell(
                        (ETradingItemKind)eTradingItemKind,
                        (uint32_t)anSellTradingItemKindNum[eTradingItemKind],
                        aulSellTradingItemKindExpenses[eTradingItemKind] / (uint32_t)anSellTradingItemKindNum[eTradingItemKind]);
                }
            }

            int nTotalCargo = 0;
            for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                CShip* pShip = ((CFleet*)GetPlayerMainFleet())->GetShip((EFleetShip)eFleetShip);
                if (pShip) {
                    nTotalCargo += ((const CShipBase*)pShip)->GetCabinCount(0x0A);
                }
            }

            int nHalfCargo;
            if (nTotalCargo % 2) {
                nHalfCargo = nTotalCargo / 2 + 1;
            } else {
                nHalfCargo = nTotalCargo / 2;
            }

            STownFashion* pFashion0 = pTown->GetFashion((ETownFashion)0);
            STownFashion* pFashion1 = pTown->GetFashion((ETownFashion)1);
            ETradingItem eFashionItem0 = INVALID_TRADINGITEM;
            ETradingItem eFashionItem1 = INVALID_TRADINGITEM;
            int nFashionSold0 = 0;
            int nFashionSold1 = 0;

            for (ETradingItem eTradingItem = (ETradingItem)0; eTradingItem < 0x69; ++eTradingItem) {
                if (anSellTradingItemNum[eTradingItem] >= 15) {
                    uint32_t dwBasePrice = (uint32_t)((const CTradingItem*)GetTradingItem(eTradingItem))->GetBasePrice();
                    CCulture* pCulture = pTown->GetCulture();
                    uint32_t dwCurPrice = Culture_GetItemPrice(pCulture, eTradingItem);
                    if (dwBasePrice > 0 && dwBasePrice > dwCurPrice) {
                        dwCurPrice += ((dwBasePrice - dwCurPrice) * 2) / 10;
                        Culture_SetItemPrice(pCulture, eTradingItem, (dwCurPrice < dwBasePrice) ? dwCurPrice : dwBasePrice);
                    }
                }
                if (pFashion1->GetGoods() == eTradingItem) {
                    nFashionSold1 = anSellTradingItemNum[eTradingItem];
                    if (nFashionSold1 > 0) {
                        eFashionItem1 = eTradingItem;
                    }
                } else if (pFashion0->GetGoods() == eTradingItem) {
                    nFashionSold0 = anSellTradingItemNum[eTradingItem];
                    if (nFashionSold0 > 0) {
                        eFashionItem0 = eTradingItem;
                    }
                }
            }

            int nSlot = 0;
            for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
                if (pTown->IsSpecialProductAvailable(eSpecialProduct)) {
                    ETradingItem eGoods = pTown->GetSpecialProductItem(eSpecialProduct, FALSE);
                    if (eGoods != INVALID_TRADINGITEM) {
                        int nBoughtDelta;
                        if (GetBuyableStock(eSpecialProduct) == 0 && !m_abOverLimit[eSpecialProduct]) {
                            if (GetShopSlotStock(nSlot) > 0 || pTown->GetStock(eSpecialProduct) == 0) {
                                nBoughtDelta = 0;
                            } else {
                                nBoughtDelta = m_anBuyCount[eSpecialProduct];
                            }
                        } else {
                            nBoughtDelta = m_anBuyCount[eSpecialProduct];
                        }

                        m_aProductInfo[eSpecialProduct].m_nAvailStock = GetShopSlotStock(nSlot);
                        if (pTown->GetStock(eSpecialProduct) != GetShopSlotStock(nSlot)) {
                            int nNewStock = pTown->GetStock(eSpecialProduct) - nBoughtDelta;
                            pTown->SetStock(eSpecialProduct, nNewStock);
                        }
                        pTown->AddBought(eSpecialProduct, nBoughtDelta);
                        nSlot++;
                    }
                }
            }

            CPerson* pHero = GetPlayerPersonLocal();
            BOOL bFashionBonus = FALSE;
            BOOL bFashionSmall = FALSE;
            int nFashionBonusLots = 0;
            int nFashionTotalLots = nFashionSold1 + nFashionSold0;

            if (bHaggle) {
                ShowPostMessageTable(3, c_anHaggleMsg);
            }

            if (pTown->GetPlayerShare() < 80) {
                if (eFashionItem1 != INVALID_TRADINGITEM && eFashionItem0 != INVALID_TRADINGITEM) {
                    if (nFashionSold1 >= nHalfCargo && nFashionSold0 >= nHalfCargo) {
                        ShowPersonMessageId((CPerson*)
                            pPerson,
                            bHaggle ? 0x391 : 0x38F,
                            GetTradingItem(eFashionItem1)->GetName(),
                            GetTradingItem(eFashionItem0)->GetName());
                        bFashionBonus = TRUE;
                        nFashionBonusLots += anSellTradingItemNum[eFashionItem1];
                        nFashionBonusLots += anSellTradingItemNum[eFashionItem0];
                    }
                } else if (eFashionItem1 != INVALID_TRADINGITEM || eFashionItem0 != INVALID_TRADINGITEM) {
                    ETradingItem eOne;
                    if (eFashionItem1 != INVALID_TRADINGITEM) {
                        eOne = eFashionItem1;
                    } else {
                        eOne = eFashionItem0;
                    }
                    if (nFashionSold1 >= nHalfCargo || nFashionSold0 >= nHalfCargo) {
                        ShowPersonMessageId((CPerson*)pPerson, bHaggle ? 0x392 : 0x390, GetTradingItem(eOne)->GetName());
                        bFashionBonus = TRUE;
                        nFashionBonusLots += anSellTradingItemNum[eOne];
                    }
                }

                if (bFashionBonus) {
                    ShowPersonMessageId((CPerson*)pPerson, 0x38D);
                    ShowPersonMessageId((CPerson*)pPerson, 0x38E);
                    pTown->ChangeShare((EForce)GetPlayerForceIdHelper(), nFashionBonusLots / 6 + 1, TRUE, TRUE);
                } else if (nFashionSold1 > 0 || nFashionSold0 > 0) {
                    bFashionSmall = TRUE;
                }
            } else if (pTown->GetPlayerShare() >= 80) {
                if (((const CPlayerPerson*)pHero)->GetSex() == 2) {
                    if (nFashionTotalLots >= 10 && nFashionTotalLots <= 15) {
                        if (eFashionItem1 != INVALID_TRADINGITEM && eFashionItem0 != INVALID_TRADINGITEM) {
                            ShowPersonMessageId((CPerson*)
                                pPerson,
                                bHaggle ? 0x391 : 0x38F,
                                GetTradingItem(eFashionItem1)->GetName(),
                                GetTradingItem(eFashionItem0)->GetName());
                            bFashionBonus = TRUE;
                        } else if (eFashionItem1 != INVALID_TRADINGITEM || eFashionItem0 != INVALID_TRADINGITEM) {
                            ETradingItem eOne;
                            if (eFashionItem1 != INVALID_TRADINGITEM) {
                                eOne = eFashionItem1;
                            } else {
                                eOne = eFashionItem0;
                            }
                            ShowPersonMessageId((CPerson*)pPerson, bHaggle ? 0x392 : 0x390, GetTradingItem(eOne)->GetName());
                            bFashionBonus = TRUE;
                        }

                        if (bFashionBonus) {
                            ShowPersonMessageId((CPerson*)pPerson, 0x396);
                            ShowPersonMessageId((CPerson*)pPerson, 0x39B);
                            ShowPersonMessageId((CPerson*)pPerson, 0x38E);
                            ((CPlayerPerson*)pHero)->SetSex(0);
                        } else if (nFashionTotalLots > 0) {
                            bFashionSmall = TRUE;
                        }
                    } else if (nFashionTotalLots >= 16) {
                        if (eFashionItem1 != INVALID_TRADINGITEM && eFashionItem0 != INVALID_TRADINGITEM) {
                            ShowPersonMessageId((CPerson*)
                                pPerson,
                                bHaggle ? 0x391 : 0x38F,
                                GetTradingItem(eFashionItem1)->GetName(),
                                GetTradingItem(eFashionItem0)->GetName());
                            bFashionBonus = TRUE;
                        } else if (eFashionItem1 != INVALID_TRADINGITEM || eFashionItem0 != INVALID_TRADINGITEM) {
                            ETradingItem eOne;
                            if (eFashionItem1 != INVALID_TRADINGITEM) {
                                eOne = eFashionItem1;
                            } else {
                                eOne = eFashionItem0;
                            }
                            ShowPersonMessageId((CPerson*)pPerson, bHaggle ? 0x392 : 0x390, GetTradingItem(eOne)->GetName());
                            bFashionBonus = TRUE;
                        }

                        if (bFashionBonus) {
                            ShowPersonMessageId((CPerson*)pPerson, bHaggle ? 0x397 : 0x39A);
                            ShowPersonMessageId((CPerson*)pPerson, 0x39C);
                            ShowPersonMessageId((CPerson*)pPerson, 0x38E);
                            ((CPlayerPerson*)pHero)->SetSex(1);
                        } else if (nFashionTotalLots > 0) {
                            bFashionSmall = TRUE;
                        }
                    } else if (nFashionTotalLots > 0) {
                        bFashionSmall = TRUE;
                    }
                } else if (((const CPlayerPerson*)pHero)->GetSex() == 0) {
                    if (nFashionTotalLots >= 16) {
                        if (eFashionItem1 != INVALID_TRADINGITEM && eFashionItem0 != INVALID_TRADINGITEM) {
                            ShowPersonMessageId((CPerson*)
                                pPerson,
                                bHaggle ? 0x391 : 0x38F,
                                GetTradingItem(eFashionItem1)->GetName(),
                                GetTradingItem(eFashionItem0)->GetName());
                            bFashionBonus = TRUE;
                        } else if (eFashionItem1 != INVALID_TRADINGITEM || eFashionItem0 != INVALID_TRADINGITEM) {
                            ETradingItem eOne;
                            if (eFashionItem1 != INVALID_TRADINGITEM) {
                                eOne = eFashionItem1;
                            } else {
                                eOne = eFashionItem0;
                            }
                            ShowPersonMessageId((CPerson*)pPerson, bHaggle ? 0x392 : 0x390, GetTradingItem(eOne)->GetName());
                            bFashionBonus = TRUE;
                        }

                        if (bFashionBonus) {
                            ShowPersonMessageId((CPerson*)pPerson, 0x398);
                            ShowPersonMessageId((CPerson*)pPerson, 0x399);
                            ShowPersonMessageId((CPerson*)pPerson, 0x39D);
                            ShowPersonMessageId((CPerson*)pPerson, 0x38E);
                            ((CPlayerPerson*)pHero)->SetSex(1);
                        } else if (nFashionTotalLots > 0) {
                            bFashionSmall = TRUE;
                        }
                    } else if (nFashionTotalLots > 0) {
                        bFashionSmall = TRUE;
                    }
                } else if (nFashionTotalLots > 0) {
                    bFashionSmall = TRUE;
                }
            }

            if (bFashionSmall) {
                ShowPersonMessageId((CPerson*)pPerson, bHaggle ? 0x39E : 0x39F);
                ShowPersonMessageId((CPerson*)pPerson, 0x38E);
            } else if (!bFashionBonus) {
                ShowPersonMessageId((CPerson*)pPerson, bHaggle ? 0x0B : 0x0A);
            }

            if ((bFashionBonus || bFashionSmall) &&
                (eFashionItem1 != INVALID_TRADINGITEM || eFashionItem0 != INVALID_TRADINGITEM) &&
                nFashionTotalLots > 0) {
                int nPower = nFashionTotalLots;
                if (GetPlayerPersonIDLocal() == 2) {
                    nPower *= 2;
                }
                GetPlayerForce()->AddSeaPower(GetCurrentTown()->GetSeaArea(), nPower);
                ShowNarrationMessageId(0x12A, LongToString(nPower));
            }

            GetPlayerPersonLocal()->AddMentalExp(10, TRUE);
            if (ePerson != 0xEC) {
                CPerson* pAccountant = GetPerson(ePerson);
                if (pAccountant) {
                    if (bHaggle) {
                        pAccountant->AddMentalExp(10, TRUE);
                        m_bHaggled = TRUE;
                    } else {
                        pAccountant->AddMentalExp(5, TRUE);
                    }
                }
            }

            if (nFashionSold1 > 0) {
                pTown->AdvanceFashionByLots((ETownFashion)1, nFashionSold1);
            }
            if (nFashionSold0 > 0) {
                pTown->AdvanceFashionByLots((ETownFashion)0, nFashionSold0);
            }

            CheckGoldRoad();
            m_pTownScene->RefreshView();
            m_pTownScene->PassDays(1);
            return FALSE;
        } else {
            ShowPersonMessageId((CPerson*)pPerson, 0x380);
            return TRUE;
        }
    }

    ShowPersonMessageId((CPerson*)pPerson, 0x378);
    return FALSE;
}

// FUNCTION: DK4HD 0x140278d60
void CTrade::UpdateOverLimit(ESpecialProduct eSlot, BOOL bBuy, BOOL bInit) {
    CTown* pTown = GetCurrentTown();
    int nStock = pTown->GetStock(eSlot);
    int nBought = pTown->GetBought(eSlot);

    if (bBuy) {
        if (pTown->GetPlayerShare() < 100) {
            int ePerson = GetPlayerFleetData()->GetPostPerson((EPost)3);
            if (ePerson != 0xEC) {
                CPerson* pPerson = GetPerson(ePerson);
                if (pPerson && pPerson->GetSkillWithCabin((ESkill)(4), (ECabinKind)(0x14)) >= 160) {
                    if (nStock > 0 &&
                        (GetAvailStock(eSlot) == 0 || (GetAvailStock(eSlot) - m_anBuyCount[eSlot]) == 0) &&
                        (nBought + m_anBuyCount[eSlot]) > 0) {
                        m_aProductInfo[eSlot].m_dwBuyPrice = m_aProductInfo[eSlot].m_dwDoubleBuyPrice;
                        if (bInit) {
                            m_aProductInfo[eSlot].m_nAvailStock = m_aProductInfo[eSlot].m_nTotalStock;
                        } else {
                            for (ESpecialProduct eSpecialProductCnt = (ESpecialProduct)0; eSpecialProductCnt < 5; ++eSpecialProductCnt) {
                                if (m_aShopSlot[eSpecialProductCnt].m_eTradingItem == pTown->GetSpecialProductItem(eSlot, TRUE)) {
                                    m_aShopSlot[eSpecialProductCnt].m_nStock = m_aProductInfo[eSlot].m_nTotalStock - m_anBuyCount[eSlot];
                                    break;
                                }
                            }
                        }
                        m_abOverLimit[eSlot] = TRUE;
                        return;
                    }
                    if (GetBuyableStock(eSlot) == 0 && (pTown->GetBought(eSlot) != 0 || pTown->GetStock(eSlot) <= 0)) {
                        m_abOverLimit[eSlot] = TRUE;
                    }
                }
            }
        }
    } else if (m_abOverLimit[eSlot]) {
        int nBuyable = GetBuyableStock(eSlot);
        if (nBuyable == 0 && IsSingleLotBonus(eSlot)) {
            nBuyable = 1;
        }
        if (m_anBuyCount[eSlot] == nBuyable) {
            for (ESpecialProduct eSpecialProductCnt = (ESpecialProduct)0; eSpecialProductCnt < 5; ++eSpecialProductCnt) {
                ETradingItem eGoods = pTown->GetSpecialProductItem(eSlot, TRUE);
                if (m_aShopSlot[eSpecialProductCnt].m_eTradingItem == eGoods) {
                    if ((pTown->GetBaseStock(eSlot) * pTown->GetShare((EForce)GetPlayerForceIdHelper())) / 100 >= pTown->GetBought(eSlot)) {
                        m_aProductInfo[eSlot].m_dwBuyPrice = pTown->GetSellPrice(eGoods, pTown->GetSpecialProductRank(eSlot));
                        m_aShopSlot[eSpecialProductCnt].m_nStock = 0;
                    }
                    break;
                }
            }
            if (GetBuyableStock(eSlot) == 0 && pTown->GetBought(eSlot) > 0) {
                m_abOverLimit[eSlot] = TRUE;
            } else {
                m_abOverLimit[eSlot] = FALSE;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1402794a0
void CTrade::InitProductTable() {
    CTown* pTown = GetCurrentTown();
    ETown eTown = GetCurrentTownID();

    for (ESpecialProduct eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
        m_anMaxBuyCount[eSpecialProduct] = 0;
        m_abOverLimit[eSpecialProduct] = FALSE;
        m_abSingleLotBonus[eSpecialProduct] = FALSE;

        if (eSpecialProduct != INVALID_SPECIALPRODUCT) {
            int nRank = pTown->GetSpecialProductRank(eSpecialProduct);
            if (nRank < 6) {
                ETradingItem eItem = pTown->GetSpecialProductItem(eSpecialProduct, FALSE);
                if (eItem != INVALID_TRADINGITEM) {
                    int nBought = pTown->GetBought(eSpecialProduct);
                    uint32_t dwPrice = pTown->GetSellPrice(eItem, pTown->GetSpecialProductRank(eSpecialProduct));
                    m_aProductInfo[eSpecialProduct].m_dwBuyPrice = dwPrice;
                    m_aProductInfo[eSpecialProduct].m_dwDoubleBuyPrice = m_aProductInfo[eSpecialProduct].m_dwBuyPrice * 2;
                    m_aProductInfo[eSpecialProduct].m_nAvailStock = GetBuyableStock(eSpecialProduct);
                    if (m_aProductInfo[eSpecialProduct].m_nAvailStock == 0 && nBought == 0 && pTown->GetStock(eSpecialProduct) > 0) {
                        m_aProductInfo[eSpecialProduct].m_nAvailStock = 1;
                        m_abSingleLotBonus[eSpecialProduct] = TRUE;
                    }
                    m_aProductInfo[eSpecialProduct].m_nTotalStock = GetTownProductStock(eTown, eSpecialProduct);
                    m_aProductInfo[eSpecialProduct].m_dwSellPrice = CalcSellPrice(eTown, eItem, nRank);
                    UpdateOverLimit(eSpecialProduct, TRUE, TRUE);
                    m_anMaxBuyCount[eSpecialProduct] = m_aProductInfo[eSpecialProduct].m_nAvailStock;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1402797b0
void CTrade::CommitShipLoads() {
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = ((CFleet*)GetPlayerMainFleet())->GetShip((EFleetShip)eFleetShip);
        if (pShip) {
            int nCargoCount = ((const CShipBase*)pShip)->GetCabinCount(0x0A);
            int nIdx = 0;
            for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
                if (nCargoCount > nIdx) {
                    pShip->ClearLoad(eShipLoad);
                    STradeShipLoad* pLoad = GetBuyLoad(eFleetShip, eShipLoad);
                    if (pLoad->IsValid()) {
                        pShip->SetLoad(eShipLoad, pLoad);
                    }
                }
                nIdx++;
            }
            pShip->CompactLoads();
        }
    }
}

// FUNCTION: DK4HD 0x140279be0
void CTrade::InitTradeData() {
    EFleetShip eFleetShip;
    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
            GetBuyLoad(eFleetShip, eShipLoad)->Reset();
            GetSellLoad(eFleetShip, eShipLoad)->Clear();
        }
    }

    ESpecialProduct eSpecialProduct;
    for (eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
        ResetShopSlot(eSpecialProduct);
        m_anBuyCount[eSpecialProduct] = 0;
        m_anSellCount[eSpecialProduct] = 0;
    }

    m_dwTotalExpenditure = 0;
    m_dwTotalIncome = 0;

    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = ((CFleet*)GetPlayerMainFleet())->GetShip((EFleetShip)eFleetShip);
        if (pShip) {
            pShip->CompactLoads();
            for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
                SShipLoad* pLoad = (SShipLoad*)pShip->GetLoad(eShipLoad);
                if (pLoad->IsValid()) {
                    GetBuyLoad(eFleetShip, eShipLoad)->Set(*pLoad, FALSE);
                }
            }
        }
    }

    int nSlot = 0;
    for (eSpecialProduct = (ESpecialProduct)0; eSpecialProduct < 5; ++eSpecialProduct) {
        if (eSpecialProduct != INVALID_SPECIALPRODUCT) {
            CTown* pTown = GetCurrentTown();
            if (pTown->GetSpecialProductRank(eSpecialProduct) < 6) {
                ETradingItem eItem = pTown->GetSpecialProductItem(eSpecialProduct, TRUE);
                if (eItem != INVALID_TRADINGITEM) {
                    int nRank = pTown->GetSpecialProductRank(eSpecialProduct);
                    SetShopSlot(nSlot, eSpecialProduct, eItem, nRank, m_anMaxBuyCount[eSpecialProduct]);
                    nSlot++;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140279fa0
void CTrade::DoTrade() {
    InitTradeData();
    if (CanBuyOverLimit()) {
        ShowPostMessageTable(3, c_anOverLimitMsg);
    }

    CTradingView* pView = new CTradingView;
    pView->Create(this, GetCurrentTownID(), 0x17, &c_rcTradingViewInit, -1, NULL);
    pView->Open();
    g_ViewManager.EndModal(-1, TRUE);
    g_ViewManager.SetModal(TRUE);
    while (((const CDk4Game*)&g_Dk4Game)->IsPlaying() && g_ViewManager.CView::IsModal()) {
        g_ViewManager.PumpMessage();
    }
    pView->Close();
    pView->DestroyChildren();
    pView->Release();
    delete pView;
}
