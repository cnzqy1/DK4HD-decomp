#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Culture.h"

struct SGameSeed;
class CSaveDataFile;
class CForce;
class CTradingItem;
class CShipType;
struct SCalendar;

enum EForce {
    FORCE_MIN     = 0,
    NUM_FORCE     = 0x19,
    INVALID_FORCE = 0x1A,
};

enum EShipType {
    SHIPTYPE_MIN = 0,
    NUM_SHIPTYPE = 0x27,
};

enum ESpecialProduct {
    SPECIALPRODUCT_MIN     = 0,
    NUM_SPECIALPRODUCT     = 5,
    INVALID_SPECIALPRODUCT = 6,
};

enum ETown {
    TOWN_MIN     = 0,
    NUM_TOWN     = 0x61,
    INVALID_TOWN = 0x62,
};

enum ETownDevelop {
    TOWNDEVELOP_DEVELOP = 0,
    TOWNDEVELOP_ARMAMENT = 1,
    TOWNDEVELOP_MIN = 0,
    NUM_TOWNDEVELOP = 2,
};

enum ETownFashion {
    TOWNFASHION_MIN     = 0,
    NUM_TOWNFASHION     = 2,
    INVALID_TOWNFASHION = 3,
};

enum ETownShare {
    TOWNSHARE_MIN = 0,
    NUM_TOWNSHARE = 3,
};

enum ETradingItemKind {
    TRADINGITEMKIND_MIN = 0,
    NUM_TRADINGITEMKIND = 0x13,
};

enum ESeaArea {
    SEAAREA_NORTH_EUROPE = 0,
    NUM_SEAAREA = 7,
    SEAAREA_ALL = 8,
};

enum ETownState {
    TOWNSTATE_WAR      = 0,
    TOWNSTATE_PLAGUE   = 1,
    TOWNSTATE_FAMINE   = 2,
    TOWNSTATE_BOOM     = 3,
    TOWNSTATE_BUST     = 4,
    TOWNSTATE_NORMAL   = 0x0C,
};

static const ETradingItem INVALID_TRADINGITEM = (ETradingItem)0x6A;

struct FixTownGoodsSpec {
    uint16_t goods;          // +0x00
    uint16_t devThreshold;   // +0x02
    uint8_t  baseStock;      // +0x04
    uint8_t  pad_05;         // +0x05

    int GetRequiredDevelop() const; // 0x140275330 (Trade.cpp)
};
static_assert(sizeof(FixTownGoodsSpec) == 6, "FixTownGoodsSpec size must be 6");

struct FixTownShare {
    uint8_t force;           // +0x00
    uint8_t share;           // +0x01

    EForce GetForce() const;
    int GetShare() const;
};
static_assert(sizeof(FixTownShare) == 2, "FixTownShare size must be 2");

struct FixTownMarketSlot {
    uint8_t  flags;          // +0x00
    uint8_t  reserved;       // +0x01
    uint16_t price;          // +0x02
    uint8_t  stock;          // +0x04
    uint8_t  bought;         // +0x05

    int GetFlag(int nBit) const;
    void SetFlag(int nBit, int bFlag);
};
static_assert(sizeof(FixTownMarketSlot) == 6, "FixTownMarketSlot size must be 6");

struct STownFashion {
    uint8_t goods;           // +0x00
    uint8_t progress;        // +0x01

    int IsValid() const;
    int AddProgress(int nDelta);
    ETradingItem GetGoods() const;
    int GetProgress() const;                // 0x14014fab0 (MpBar.cpp)
    void Reset();
    void SetInitial(ETradingItem eItem);
    void Set(ETradingItem eItem, int nProgress);
};
static_assert(sizeof(STownFashion) == 2, "STownFashion size must be 2");

struct FixTown {
    char              name[20];                       // +0x00
    SPoint            pos;                            // +0x14
    SPoint            harbourPos;                     // +0x1C
    uint8_t           isCapital;                      // +0x24
    uint8_t           region;                         // +0x25
    uint8_t           sight;                          // +0x26
    uint8_t           pad_27;                         // +0x27
    FixTownGoodsSpec  goodsSpec[NUM_SPECIALPRODUCT];  // +0x28
    uint16_t          flags;                          // +0x46
    uint32_t          facilities;                     // +0x48
    FixTownShare      shares[NUM_TOWNSHARE];          // +0x4C
    uint16_t          develop[NUM_TOWNDEVELOP];       // +0x52
    uint16_t          pad_56;                         // +0x56
    uint32_t          invest[NUM_TOWNDEVELOP];        // +0x58
    FixTownMarketSlot market[NUM_SPECIALPRODUCT];     // +0x60
    STownFashion      fashionGoods[NUM_TOWNFASHION];  // +0x7E
    uint8_t           state;                          // +0x82
    uint8_t           stateCount;                     // +0x83
};
static_assert(sizeof(FixTown) == 0x84, "FixTown size must be 0x84");

class CSaveObject : public CObject {
public:
    virtual void Init(SGameSeed* pInfo) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
};
static_assert(sizeof(CSaveObject) == 8, "CSaveObject size must be 8");

struct SCalendar {   // view of the RTTI struct SCalendar (WorldData.h); no vptr / SDate base declared here
public:
    int IsEvery10Days() const; // 0x1402642b0
    int IsEvery2Days() const;  // 0x140264320
    int IsMonthStart() const;  // 0x14010c040 (Force.cpp)
    int IsEvery3Days() const;  // 0x1400f8620 (Fleet.cpp)
    int IsDayStart() const;    // 0x1400f87e0 (Fleet.cpp)
    int IsMonthEnd() const;    // 0x1400f8a10 (Fleet.cpp)

    uint8_t  m_pad00[0x0C];
    int      m_nMonth;     // +0x0C
    uint8_t  m_pad10[0x08];
    uint32_t m_dwTotalTicks;     // +0x18
};

class CEvent {
public:
    int IsRunning() const;

    uint8_t m_pad00[0xB8];
    int     m_bRunning; // +0xB8
};

class CAdman : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int Apply(int nProgress);                // 0x1400e9ef0 (EventSeeker.cpp)
    int GetTown() const;                     // 0x1400e9ff0 (EventSeeker.cpp)
    int GetGoods() const;                    // 0x1400ea040 (EventSeeker.cpp)
    void SetTown(ETown eTown);               // 0x140265d50
    void SetTradingItem(ETradingItem eItem); // 0x140265e20

    uint8_t m_byTown;   // +0x08 (INVALID_TOWN = none)
    uint8_t m_byGoods;  // +0x09 (0x6A = none)
    uint8_t m_pad0A[6]; // +0x0A..+0x0F
};
static_assert(sizeof(CAdman) == 0x10, "CAdman size must be 0x10");

class CTown : public CSaveObject, public CLocator {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    virtual SPoint GetPos() const;
    virtual SPoint GetHarbourPos() const;
    virtual int GetLocatorObject() const;

    void AddInvest(ETownDevelop eDevelop, EForce eForce, uint32_t dwAmount);
    void AddArmament(int nDelta);
    void AddBought(ESpecialProduct eSlot, int nDelta);
    void ApproachMarketPrices(const int* anTargetPrice);
    void ApproachMarketPrice(ETradingItemKind eKind, int nTarget);
    int AdvanceFashion(ETownFashion eFashion, int nDelta);
    int AdvanceFashionByLots(ETownFashion eFashion, int nLots);
    void AdvanceStateMonth();
    uint32_t CanAddShare(EForce eForce) const;
    uint32_t CanIncreaseShare(EForce eForce, int bNeedExisting) const;
    uint32_t CanContract(EForce eForce) const;
    uint32_t ChangeShare(EForce eForce, int nDelta, int bFlag1, int bUseFloor);
    void ChargeSpecialProducts(const int* abSpCharge);
    void ChargeSpecialProduct(ESpecialProduct eSlot);
    uint32_t DecreaseShare(EForce eForce, int nDelta);
    int DecreaseShareByBattle(EForce eLoser, EForce eWinner);
    int DecreaseShareByCapture(EForce eWinner);
    uint32_t Develop();
    void EraseShare(EForce eForce);
    int GetFashionCount() const;

    uint32_t GetConnectTowns(ETown* aeTown) const;
    CCulture* GetCulture() const;
    int GetCultureID() const;
    int GetActiveFashionCount() const;
    ETownFashion GetEmptyFashionIndex() const;
    EForce GetExclusiveForce() const;
    STownFashion* GetFashion(ETownFashion eFashion);
    STownFashion* GetLatestFashion();               // 0x140152110 (MpBar.cpp)
    int GetFashionProgress(ETradingItem eItem) const;
    int GetFashionRate(int nKind) const;
    int GetCultureFactor(int nKind) const;
    const FixTown* GetFixTown() const;
    ETown GetID() const;
    uint32_t GetInvest(ETownDevelop eDevelop) const;
    int GetInvestMinimum(ETownDevelop eDevelop) const;
    int HasFacility(int eFacility) const;
    void* GetGuildPerson(int nArg) const;
    int GetGuildPersonID(int nArg) const;
    int GetMarketPrice(ETradingItemKind eKind) const;
    void* GetWaitress() const;
    int GetWaitressID() const;
    int GetGoodsDevThreshold(ESpecialProduct eSlot) const;
    STownFashion* GetFirstFashion();
    int GetPlayerAvailShare() const;
    int GetPlayerShare() const;
    int GetFixBaseStock(ESpecialProduct eSlot) const;
    int GetHomeBasePoint(EForce eForce) const;
    int GetSightID() const;
    ESeaArea GetSeaArea() const;
    int GetShipTypes(EShipType* aeShipType, int nShipClass) const;
    int GetShareForces(EForce* aeForce) const;
    void ApplyStatePriceRate(uint32_t* pdwValue) const;
    int GetBaseStock(ESpecialProduct eSlot) const;
    const FixTownGoodsSpec* GetGoodsSpec(ESpecialProduct eSlot) const;
    int GetSpecialProductRank(ESpecialProduct eSlot) const;
    ESpecialProduct FindSpecialProduct(ETradingItem eItem) const;
    ETradingItem GetSpecialProductItem(ESpecialProduct eSlot, int bCheckAvailable) const;
    int GetBought(ESpecialProduct eSlot) const;
    int GetMarketSlotPrice(ESpecialProduct eSlot) const;
    int GetPurchaseQuota(ESpecialProduct eSlot, EForce eForce) const;
    int GetBuyPrice(ESpecialProduct eSlot) const;
    int GetStock(ESpecialProduct eSlot) const;
    FixTownMarketSlot* GetMarketSlot(ESpecialProduct eSlot);
    int GetDevelop(ETownDevelop eDevelop) const;
    ETownFashion FindFashion(ETradingItem eItem) const;
    int IsCapital() const;
    const char* GetKindName() const;
    void* GetFacilityPerson(int nFacility) const;
    int GetFacilityPersonID(int nFacility) const;
    FixTownShare* GetShareSlot(int nIndex);
    int GetShare(EForce eForce) const;
    ETownState GetState() const;
    const char* GetStateName() const;
    int GetStateCount() const;
    int CalcPrice(int nBasePrice, ETradingItem eItem, int nRank) const;
    int GetSellPrice(ETradingItem eItem, int nRank) const;
    int GetRegionalSellPrice(ETradingItem eItem, int nRank) const;
    uint32_t GetOtherShareForces(EForce eForce, EForce* aeForce, int bEnemyOnly) const;
    void SubMarketPrice(ETradingItemKind eKind, int nDelta);
    void AddMarketPrice(ETradingItemKind eKind, int nDelta);
    void UpdateDevelopFacilities();
    uint32_t IncreaseShare(EForce eForce, int nDelta, int bIgnoreWar, int bUseProtect);
    uint32_t OnSellFashionItems(EForce eForce, const int* anFashionLots, int nTotalLots);
    void AdjustMarketPricesBuy(ETradingItemKind eKind, uint32_t dwLots, uint32_t dwPrice);
    void AdjustMarketPricesSell(ETradingItemKind eKind, uint32_t dwLots, uint32_t dwPrice);
    int IsExists() const;
    int IsAtPos(const SPoint* pPos) const;
    int IsHomeTown() const;
    int IsDiscovered() const;
    int IsFacilityOpen(int eFacility) const;
    uint32_t IsFriendlyToForce(EForce eForce) const;
    int IsHostile() const;
    uint32_t HasShareOnlyForce(EForce eTarget, EForce eExclude) const;
    int SellsItem(ETradingItem eItem) const;
    int IsSpecialProductAvailable(ESpecialProduct eSlot) const;
    int IsSpecialProductLocked(ESpecialProduct eSlot) const;
    uint32_t IsHostileToAnyHolder(EForce eForce) const;
    void ResetAllFashions();
    void ResetFashionItem(ETradingItem eItem);
    void ResetState();
    void SetExists(int bFlag);
    void SetDiscovered(int bFlag);
    void SetFacility(int eFacility, int bFlag);
    void SetMarketPrice(ETradingItemKind eKind, int nPrice);
    void SetHostile(int bFlag);
    void UnlockSpecialProduct(ESpecialProduct eSlot);
    void SetBought(ESpecialProduct eSlot, int nBought);
    void SetMarketSlotPrice(ESpecialProduct eSlot, int nPrice);
    void SetStock(ESpecialProduct eSlot, int nStock);
    void SetState(ETownState eState, int nCount);
    int SellLargeAmount(EForce eForce, ETradingItem eItem, int nFashionLots, int nTotalLots);
    void SortShares();
    void SetFashionInitial(ETradingItem eItem);
    void SetFashionSecond(ETradingItem eItem, int nProgress);
    void SetFashionSlot(ETownFashion eSlot, ETradingItem eItem, int nProgress);
    void SetFashionFirst(ETradingItem eItem, int nProgress);
    void SubStock(ESpecialProduct eSlot, int nDelta);

    uint16_t        m_wFlags;                              // +0x10
    uint16_t        m_pad12;                               // +0x12
    uint32_t        m_dwFacilities;                        // +0x14
    FixTownShare    m_aShare[NUM_TOWNSHARE];               // +0x18
    uint16_t        m_awDevelop[NUM_TOWNDEVELOP];          // +0x1E
    uint16_t        m_pad22;                               // +0x22
    uint32_t        m_adwInvest[NUM_TOWNDEVELOP];          // +0x24
    FixTownMarketSlot m_aMarket[NUM_SPECIALPRODUCT];       // +0x2C
    uint16_t        m_awPriceRate[NUM_TRADINGITEMKIND];    // +0x4A
    STownFashion    m_aFashion[NUM_TOWNFASHION];           // +0x70
    uint8_t         m_byState;                             // +0x74
    uint8_t         m_byStateCount;                        // +0x75
    uint16_t        m_pad76;                               // +0x76
};
static_assert(sizeof(CTown) == 0x78, "CTown size must be 0x78");
static_assert(offsetof(CTown, m_wFlags) == 0x10, "CTown::m_wFlags offset");
static_assert(offsetof(CTown, m_dwFacilities) == 0x14, "CTown::m_dwFacilities offset");
static_assert(offsetof(CTown, m_aShare) == 0x18, "CTown::m_aShare offset");
static_assert(offsetof(CTown, m_awDevelop) == 0x1E, "CTown::m_awDevelop offset");
static_assert(offsetof(CTown, m_adwInvest) == 0x24, "CTown::m_adwInvest offset");
static_assert(offsetof(CTown, m_aMarket) == 0x2C, "CTown::m_aMarket offset");
static_assert(offsetof(CTown, m_awPriceRate) == 0x4A, "CTown::m_awPriceRate offset");
static_assert(offsetof(CTown, m_aFashion) == 0x70, "CTown::m_aFashion offset");
static_assert(offsetof(CTown, m_byState) == 0x74, "CTown::m_byState offset");
static_assert(offsetof(CTown, m_byStateCount) == 0x75, "CTown::m_byStateCount offset");

typedef int (*TownPredicateFn)(CTown* pTown, const void* pUserData);

class CTownElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int GetElementType() const;
    virtual void Update(const SCalendar& rCal);

    int DecreaseShareByBattleArea(EForce eLoser, const SPoint* pPos, EForce eWinner);
    int GetConnectContractTowns(ETown* aeTown, ETown eTown, EForce eForce, ESeaArea eSeaArea);
    int GetConnectShareTowns(ETown* aeTown, ETown eTown, EForce eForce, ESeaArea eSeaArea);
    int GetConnectTownsInSeaArea(ETown* aeTown, ETown eTown, ESeaArea eSeaArea);
    int GetSeaAreaTowns(ETown* aeTown, ESeaArea eSeaArea);
    int GetShareTowns(ETown* aeTown, ETown eExcludeTown, EForce eForce, ESeaArea eSeaArea);
    int GetShareTownCount(EForce eForce, ESeaArea eSeaArea);
    int GetFashionTowns(ETown* aeTown, ETown eExcludeTown, EForce eForce, ETradingItem eItem, ESeaArea eSeaArea);
    int GetSellItemTowns(ETown* aeTown, ETown eExcludeTown, EForce eForce, ETradingItem eItem, ESeaArea eSeaArea);
    int FindTowns(ETown* aeTown, TownPredicateFn pfnPred, const void* pUserData);
    ETown GetID(const CTown* pTown) const;
    CTown* GetTownAt(ETown eTown);
    class CAdman* GetAdman();                                     // 0x1400bba60 (DivideCrew.cpp)
    CTown* GetTown(int eTown);
    CTown* GetAt(ETown eTown);

    CTown     m_aTown[NUM_TOWN]; // +0x08..+0x2D7F
    CAdman m_Adman;        // +0x2D80
};
static_assert(offsetof(CTownElement, m_aTown) == 0x08, "CTownElement::m_aTown offset");
static_assert(offsetof(CTownElement, m_Adman) == 0x2D80, "CTownElement::m_Adman offset");
static_assert(sizeof(CTownElement) == 0x2D90, "CTownElement size must be 0x2D90");

const char* GetTownDevelopName(ETownDevelop eDevelop);
int GetCapitalTowns(ETown* aeTown, ESeaArea eSeaArea);
ETown GetRandomTown(ESeaArea eSeaArea);
int IsScenarioHomeTown(ETown eTown, int nScenario);
