#pragma once

#include "Town.h"
#include "SurfaceSpriteView.h"

class CTownScene;

struct SShipLoad {
    uint8_t m_byTradingItem; // +0x00
    uint8_t m_byRank;        // +0x01
    uint8_t m_byTown;        // +0x02
    uint8_t m_pad03;         // +0x03
    int32_t m_nPrice;        // +0x04

    void Clear();                                                  // 0x1400fce60 (Fleet.cpp)
    int GetTradingItem() const;                                    // 0x1400f5010 (Fleet.cpp)
    int GetRank()  const;                                          // 0x1400f4f80 (Fleet.cpp)
    int IsValid() const;                                           // 0x1400f89b0 (Fleet.cpp)
    void Set(int eTradingItem, int nRank, int eTown, int nPrice);  // 0x1400fe8b0 (Fleet.cpp)
    int GetPrice() const;                                          // 0x1401ea990 (OrganizeLoad.cpp)
    int GetTown() const;                                           // 0x1401ea9b0 (OrganizeLoad.cpp)
    BOOL IsZeroPrice() const;                                      // 0x140230860 (Ship.cpp)
    BOOL IsSpecial() const;                                        // 0x1402308c0 (Ship.cpp)
    void CopyFrom(const SShipLoad* pSrc);                          // 0x140231a20 (Ship.cpp)
};
static_assert(sizeof(SShipLoad) == 0x08, "SShipLoad size");

struct STradeShipLoad : public SShipLoad {
    int IsBought() const;                                  // 0x1402764a0
    void Reset();                                          // 0x140277040
    void Set(SShipLoad load, BOOL bBought);                // 0x1402793b0
    void SetFromSell(const SShipLoad& rSrc);               // 0x14028ef20

    BOOL m_bBought; // +0x08
};
static_assert(sizeof(STradeShipLoad) == 0x0C, "STradeShipLoad size");

struct STradeProductInfo {
    uint32_t m_dwBuyPrice;       // +0x00
    uint32_t m_dwDoubleBuyPrice; // +0x04
    uint32_t m_dwSellPrice;      // +0x08
    int m_nAvailStock;           // +0x0C
    int m_nTotalStock;           // +0x10
};
static_assert(sizeof(STradeProductInfo) == 0x14, "STradeProductInfo size");

struct STradeShopSlot {
    int GetStock() const;                // 0x140275640
    ESpecialProduct GetProduct() const;  // 0x140275660
    int GetRank() const;                 // 0x1402758c0
    ETradingItem GetItem() const;        // 0x1402758e0
    BOOL IsValid() const;                // 0x1402762f0
    void Reset();                        // 0x140276e70

    ESpecialProduct m_eSpecialProduct; // +0x00
    ETradingItem m_eTradingItem;       // +0x04
    int m_nRank;                       // +0x08
    int m_nStock;                      // +0x0C
};
static_assert(sizeof(STradeShopSlot) == 0x10, "STradeShopSlot size");

class CTrade {
public:
    CTrade();          // 0x140274740
    virtual ~CTrade(); // 0x140274780

    void Enter(CTownScene* pTownScene);                                                              // 0x140276500
    void DoTrade();                                                                                  // 0x140279fa0
    void DoInvest();                                                                                 // 0x140275f80
    void DoMarketPriceInfo();                                                                        // 0x140276b40
    BOOL ExecTrade();                                                                                // 0x1402770f0

    void InitTradeData();                                                                            // 0x140279be0
    void InitProductTable();                                                                         // 0x1402794a0
    void RefreshBuyPrices();                                                                         // 0x140276eb0
    void CommitShipLoads();                                                                          // 0x1402797b0
    void CheckSpecialProductUnlock();                                                                // 0x140274c40
    void CheckGoldRoad();                                                                            // 0x140275a20
    void ResetOverLimitFlags();                                                                      // 0x140275f00
    BOOL CanBuyOverLimit() const;                                                                    // 0x1402761a0
    void UpdateOverLimit(ESpecialProduct eSlot, BOOL bBuy, BOOL bInit);                              // 0x140278d60
    BOOL TryHaggle(uint32_t* pdwIncome, uint32_t* pdwExpenditure, int ePerson);                      // 0x140276cb0

    int GetBuyableStock(ESpecialProduct eSlot) const;                                                // 0x140275470
    int GetAvailStock(ESpecialProduct eSlot) const;                                                  // 0x140275610
    BOOL IsOverLimit(ESpecialProduct eSlot) const;                                                   // 0x1402762d0
    BOOL IsSingleLotBonus(ESpecialProduct eSlot) const;                                              // 0x1402764c0
    uint32_t GetProductBuyPrice(ESpecialProduct eSlot) const;                                        // 0x14028cf70
    void IncBuyCount(ESpecialProduct eSlot);                                                         // 0x14027f210
    void DecBuyCount(ESpecialProduct eSlot);                                                         // 0x14028f950

    STradeShipLoad* GetBuyLoad(int eShip, int eLoad);                                                // 0x140275680
    SShipLoad* GetSellLoad(int eShip, int eLoad);                                                    // 0x140275840

    void AddExpenditure(uint32_t dwAmount);                                                          // 0x1402749b0
    void AddIncome(uint32_t dwAmount);                                                               // 0x140274a10
    void SubExpenditure(uint32_t dwAmount);                                                          // 0x140279b00
    void SubIncome(uint32_t dwAmount);                                                               // 0x140279b60
    uint32_t GetExpenditure() const;                                                                 // 0x140275880
    uint32_t GetIncome() const;                                                                      // 0x1402758a0

    void SetShopSlot(int nSlot, ESpecialProduct eSlot, ETradingItem eItem, int nRank, int nStock);   // 0x140279920
    void ResetShopSlot(int nSlot);                                                                   // 0x140277090
    void AddShopStock(int nSlot, int nDelta);                                                        // 0x140274960
    void SubShopStock(int nSlot, int nDelta);                                                        // 0x140279a60
    int GetShopSlotStock(int nSlot) const;                                                           // 0x1402756c0
    ESpecialProduct GetShopSlotProduct(int nSlot) const;                                             // 0x140275720
    int GetShopSlotRank(int nSlot) const;                                                            // 0x140275780
    ETradingItem GetShopSlotItem(int nSlot) const;                                                   // 0x1402757e0
    BOOL IsShopSlotValid(int nSlot) const;                                                           // 0x140276350

    CTownScene* m_pTownScene;                 // +0x08
    BOOL m_bVisited;                          // +0x10
    BOOL m_bHaggled;                          // +0x14
    uint32_t m_dwTotalExpenditure;            // +0x18
    uint32_t m_dwTotalIncome;                 // +0x1C
    int m_anBuyCount[5];                      // +0x20
    int m_anSellCount[5];                     // +0x34
    int m_anMaxBuyCount[5];                   // +0x48
    BOOL m_abOverLimit[5];                    // +0x5C
    BOOL m_abSingleLotBonus[5];               // +0x70
    STradeProductInfo m_aProductInfo[5];      // +0x84
    STradeShipLoad m_aaBuyLoad[5][5];         // +0xE8
    SShipLoad m_aaSellLoad[5][5];             // +0x214
    STradeShopSlot m_aShopSlot[5];            // +0x2DC
    BOOL m_bGoldRoadStarted;                  // +0x32C
};
static_assert(sizeof(CTrade) == 0x330, "CTrade size");
static_assert(offsetof(CTrade, m_pTownScene) == 0x08, "CTrade::m_pTownScene");
static_assert(offsetof(CTrade, m_dwTotalExpenditure) == 0x18, "CTrade::m_dwTotalExpenditure");
static_assert(offsetof(CTrade, m_anBuyCount) == 0x20, "CTrade::m_anBuyCount");
static_assert(offsetof(CTrade, m_abOverLimit) == 0x5C, "CTrade::m_abOverLimit");
static_assert(offsetof(CTrade, m_aProductInfo) == 0x84, "CTrade::m_aProductInfo");
static_assert(offsetof(CTrade, m_aaBuyLoad) == 0xE8, "CTrade::m_aaBuyLoad");
static_assert(offsetof(CTrade, m_aaSellLoad) == 0x214, "CTrade::m_aaSellLoad");
static_assert(offsetof(CTrade, m_aShopSlot) == 0x2DC, "CTrade::m_aShopSlot");
static_assert(offsetof(CTrade, m_bGoldRoadStarted) == 0x32C, "CTrade::m_bGoldRoadStarted");

uint32_t CalcSellPrice(ETown eTown, ETradingItem eItem, int nRank);   // 0x140275900
ESpecialProduct FindSpecialProductSlot(ETown eTown, ETradingItem eItem); // 0x1402763b0
int GetTownProductStock(ETown eTown, ESpecialProduct eSlot);          // 0x1402751a0
int GetMarketPriceInfoFee(ETown eTargetTown, ETown eCurTown);         // 0x1402752b0
