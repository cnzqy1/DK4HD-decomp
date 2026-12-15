#pragma once

#include <stdint.h>
#include "Base/Surface.h"
#include "Town.h"

class CSaveDataFile;
struct SGameSeed;

class CTradingItem {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    int Save(CSaveDataFile* pFile) const;
    int Load(CSaveDataFile* pFile);

    int GetID() const;
    BOOL IsOnMarket() const; // 0x1401eac60 (OrganizeLoad.cpp)
    int GetGoldRoadState() const;
    uint32_t GetGoldRoadReward() const;
    ETradingItemKind GetKind() const;

    int DecGoldRoadMonths();
    void SetGoldRoadExpired();
    void SetGoldRoadEstablished();
    void SetGoldRoadActive();

    CSurface* CreateSmallIconSurface() const;
    CSurface* CreateLargeIconSurface() const;

    int StartGoldRoad(ETown eBuyTown, ETown eSellTown, uint32_t dwBuyPrice, uint32_t dwSellPrice);

    const char* m_pszName;          // +0x08
    uint16_t    m_wBasePrice;       // +0x10
    uint16_t    m_wDevPerGrade;     // +0x12
    uint8_t     m_byCategory;       // +0x14
    uint8_t     m_byOriginItem;     // +0x15
    uint8_t     m_byFlags;          // +0x16
    uint8_t     m_pad17;            // +0x17
    int         m_nGoldRoadState;   // +0x18
    int         m_nGoldRoadMonths;  // +0x1C
    ETown       m_eBuyTown;         // +0x20
    ETown       m_eSellTown;        // +0x24
    uint32_t    m_dwBuyPrice;       // +0x28
    uint32_t    m_dwSellPrice;      // +0x2C
    uint32_t    m_dwGoldRoadReward; // +0x30
    uint32_t    m_pad34[3];         // +0x34..+0x3F
};
static_assert(sizeof(CTradingItem) == 0x40, "CTradingItem size");

class CTradingItemElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();                        // slot 3 (World.cpp)

    CTradingItem* Get(int eItem);
    const CTradingItem* Get(int eItem) const;

    int CanCreateGoldRoad(ETradingItem eItem, ETown eTown, uint32_t dwBuyPrice, uint32_t dwSellPrice);
    int GetTotalGoldRoadReward();
    int GetActiveGoldRoadCount();
    int GetBoomItem() const; // 0x140141790 (ListView.cpp)
    const char* GetDiscoveringGoldRoadName();
    int FindNextGoldRoad(int nStart);
    int GetID(const CTradingItem* pItem) const;
    uint32_t IsRewardMonth(ETradingItemKind eKind);
    void PromotePendingGoldRoads();
    void ActivateEstablishedGoldRoads();
    virtual void Update(const SCalendar& rCal); // slot 4: picks the year's present item
    void UpdateGoldRoadRewards(const SCalendar* pTime);

    CTradingItem m_aTradingItem[0x69];     // +0x0008..+0x1A47
    uint8_t      m_byPresentItem;   // +0x1A48
    uint8_t      m_pad1A49[7];      // +0x1A49..+0x1A4F
};
static_assert(offsetof(CTradingItemElement, m_byPresentItem) == 0x1A48, "CTradingItemElement::m_byPresentItem");

const char* GetTradingItemKindPaddedName(ETradingItemKind eKind);
const char* GetTradingItemKindName(ETradingItemKind eKind);
