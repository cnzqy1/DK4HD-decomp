#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x1442a95c0
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "TradingItem.h"
#include "Base/File.h"

enum EPerson : int;

class CSaveDataFile : public CFile {
public:
    UINT_PTR ReadByte(uint8_t* pVal, DWORD dwVersion);          // 0x1400e9ca0
    uint32_t ReadDword(uint32_t* pVal, DWORD dwVersion);        // 0x140178d10
    BOOL ReadDword(uint32_t* pVal, uint32_t dwVersion);         // 0x1400c1ee0
    uint32_t Read(ETown* pVal, DWORD dwVersion);                // 0x14028fd70

    UINT_PTR WriteByte(const uint8_t* pVal, DWORD dwVersion);   // 0x1400e9d70
    uint32_t Write(const int* pVal, DWORD dwVersion);           // 0x14028fe40
    BOOL WriteDword(const uint32_t* pVal, uint32_t dwVersion);  // 0x1400c1fb0
    uint32_t Write(const ETown* pVal, DWORD dwVersion);         // 0x14028ff10

    DWORD m_dwDataSize; // +0x10
    DWORD m_dwChecksum;  // +0x14
    DWORD m_dwUnk18;     // +0x18
    DWORD m_dwUnk1C;     // +0x1C
    DWORD m_dwUnk20;     // +0x20
    DWORD m_dwUnk24;     // +0x24
    DWORD m_dwVersion;   // +0x28
};
static_assert(offsetof(CSaveDataFile, m_dwVersion) == 0x28, "CSaveDataFile::m_dwVersion");

class CWorldData {
public:
    void GetMonthDayTick(int* pnMonth, int* pnDay, int* pnTick) const;
};

class CPerson {
public:
    EPerson GetID() const;       // 0x1401c9010
    BOOL IsPlayerForce() const;  // 0x1401ca620
};

class CForce {
public:
    void AddMoney(int nDelta);
};

extern CTradingItemElement* GetTradingItemElement();
extern CWorldData* GetWorldData();
extern CTown* GetTownByID(int eTown);                           // 0x1400a8330
extern CPerson* GetPlayerPersonLocal();                         // 0x14009bde0
extern CPerson* GetPerson(int nPersonId);                       // 0x14002fdc0
extern CForce* GetPlayerForce();                                // STATIC in CombatScreen
extern int GetTradingItemKindArrivalType(ETradingItemKind eKind); // 0x14028ce70
inline int Abs(int nVal) { // 0x1400856a0
    return (nVal > 0) ? nVal : -nVal;
}
extern int GetCrtRandMod(int nMax);                             // 0x140140ab0
extern void ShowNarrationMessageId(int nMsgId, ...);            // 0x1401472a0
extern void ShowNarrationMessage(const char* pszFmt, ...);      // 0x140147210
extern POINT ScalePoint(POINT pt, BOOL bFlag);                  // 0x14002efa0

static const SIZE c_szLargeIcon = { 96, 96 };
static const SIZE c_szSmallIcon = { 48, 48 };

// FUNCTION: DK4HD 0x14028fd70
uint32_t CSaveDataFile::Read(ETown* pVal, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        BOOL bRet = (BOOL)CFile::Read(pVal, 4, &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *(DWORD*)pVal;
        return bRet;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14028fe40
uint32_t CSaveDataFile::Write(const int* pVal, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        BOOL bRet = (BOOL)CFile::Write(pVal, 4, &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *(const DWORD*)pVal;
        return bRet;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14028ff10
uint32_t CSaveDataFile::Write(const ETown* pVal, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        BOOL bRet = (BOOL)CFile::Write(pVal, 4, &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *(const DWORD*)pVal;
        return bRet;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14028ffe0
static ESpecialProduct& operator++(ESpecialProduct& e) {
    e = (ESpecialProduct)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140290010
static ETown& operator++(ETown& e) {
    e = (ETown)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140290040
int CTradingItemElement::CanCreateGoldRoad(ETradingItem eItem, ETown eTown, uint32_t dwBuyPrice, uint32_t dwSellPrice) {
    CTradingItem* pItem = Get(eItem);
    if (pItem->GetGoldRoadState() >= 2) {
        return FALSE;
    }
    if (dwBuyPrice <= 0 || dwBuyPrice >= dwSellPrice || eTown == INVALID_TOWN) {
        return FALSE;
    }
    if (dwBuyPrice * 5 > dwSellPrice) {
        return FALSE;
    }
    if (GetPlayerPersonLocal()->GetID() == 6 && !GetPerson(0x24)->IsPlayerForce()) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140290130
int CTradingItemElement::GetTotalGoldRoadReward() {
    int nTotal = 0;
    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = &m_aTradingItem[i];
        if (pItem->GetGoldRoadState() != 3) {
            continue;
        }
        nTotal += pItem->GetGoldRoadReward();
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1402901e0
int CTradingItemElement::GetActiveGoldRoadCount() {
    int nCount = 0;
    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = &m_aTradingItem[i];
        if (pItem->GetGoldRoadState() == 3) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140290280
const char* CTradingItemElement::GetDiscoveringGoldRoadName() {
    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = Get(i);
        if (pItem->GetGoldRoadState() == 1) {
            return pItem->GetName();
        }
    }
    return "";
}

// FUNCTION: DK4HD 0x140290320
int CTradingItemElement::FindNextGoldRoad(int nStart) {
    for (; nStart < 0x69; ++nStart) {
        CTradingItem* pItem = Get(nStart);
        if (pItem->GetGoldRoadState() >= 1 && pItem->GetGoldRoadState() < 4) {
            return nStart;
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x1402903c0
int CTradingItem::GetID() const {
    return GetTradingItemElement()->GetID(this);
}

// FUNCTION: DK4HD 0x140290410
int CTradingItemElement::GetID(const CTradingItem* pItem) const {
    int nId = (int)(pItem - m_aTradingItem);
    return nId;
}

// FUNCTION: DK4HD 0x140290470
const char* GetTradingItemKindPaddedName(ETradingItemKind eKind) {
    const char* as_szTradingItemKindName[19] = {
        "\x90H\x97\xbf\x95i",
        "\x92\xb2\x96\xa1\x97\xbf",
        " \x92\xbf\x96\xa1 ",
        "\x8d\x81\x90h\x97\xbf",
        "\x9an\x8d" "D\x95i",
        " \x8e\xf0\x97\xde ",
        "\x8bM\x8b\xe0\x91\xae",
        "\x8dH\x8c|\x95i",
        " \x91@\x88\xdb ",
        " \x90" "D\x95\xa8 ",
        "\xe6\xd2\x91\xf2\x95i",
        " \x8d\x81\x97\xbf ",
        "\x91\x95\x8f\xfc\x95i",
        " \x95\xf3\x90\xce ",
        "  \x96\xf2  ",
        " \x90\xf5\x97\xbf ",
        " \x95\x90\x8a\xed ",
        " \x8dz\x90\xce ",
        " \x8eG\x89\xdd ",
    };
    if (eKind >= NUM_TRADINGITEMKIND) {
        return NULL;
    }
    return as_szTradingItemKindName[eKind];
}

// FUNCTION: DK4HD 0x140290650
const char* GetTradingItemKindName(ETradingItemKind eKind) {
    const char* as_szTradingItemKindName[19] = {
        "\x90H\x97\xbf\x95i",
        "\x92\xb2\x96\xa1\x97\xbf",
        "\x92\xbf\x96\xa1",
        "\x8d\x81\x90h\x97\xbf",
        "\x9an\x8d" "D\x95i",
        "\x8e\xf0\x97\xde",
        "\x8bM\x8b\xe0\x91\xae",
        "\x8dH\x8c|\x95i",
        "\x91@\x88\xdb",
        "\x90" "D\x95\xa8",
        "\xe6\xd2\x91\xf2\x95i",
        "\x8d\x81\x97\xbf",
        "\x91\x95\x8f\xfc\x95i",
        "\x95\xf3\x90\xce",
        "\x96\xf2",
        "\x90\xf5\x97\xbf",
        "\x95\x90\x8a\xed",
        "\x8dz\x90\xce",
        "\x8eG\x89\xdd",
    };
    if (eKind >= NUM_TRADINGITEMKIND) {
        return NULL;
    }
    return as_szTradingItemKindName[eKind];
}

// FUNCTION: DK4HD 0x140290830
uint32_t CTradingItemElement::IsRewardMonth(ETradingItemKind eKind) {
    int nMonth;
    int nDay;
    int nTime;
    GetWorldData()->GetMonthDayTick(&nMonth, &nDay, &nTime);
    ++nMonth;
    switch (GetTradingItemKindArrivalType(eKind)) {
    case 0:
        return TRUE;
    case 1:
        if (nMonth % 2 == 1) {
            return TRUE;
        }
        break;
    case 2:
        if (nMonth % 2 == 0) {
            return TRUE;
        }
        break;
    case 3:
        if (nMonth % 3 == 0) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140290960
int CTradingItem::DecGoldRoadMonths() {
    --m_nGoldRoadMonths;
    if (m_nGoldRoadMonths < 0) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1402909a0
void CTradingItem::SetGoldRoadExpired() {
    m_nGoldRoadState = 5;
}

// FUNCTION: DK4HD 0x1402909c0
void CTradingItem::SetGoldRoadEstablished() {
    m_nGoldRoadState = 3;
}

// FUNCTION: DK4HD 0x1402909e0
void CTradingItem::SetGoldRoadActive() {
    m_nGoldRoadState = 4;
}

// FUNCTION: DK4HD 0x140290a00
void CTradingItemElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < 0x69; ++i) {
        m_aTradingItem[i].CTradingItem::Init(pInfo);
    }
    m_byPresentItem = (uint8_t)INVALID_TRADINGITEM;
}

// FUNCTION: DK4HD 0x140290a90
int CTradingItem::Load(CSaveDataFile* pFile) {
    pFile->ReadByte(&m_byFlags, 0);
    pFile->ReadDword((uint32_t*)&m_nGoldRoadState, 0UL);
    pFile->ReadDword((uint32_t*)&m_nGoldRoadMonths, 0UL);
    pFile->Read(&m_eBuyTown, 0);
    pFile->Read(&m_eSellTown, 0);
    pFile->ReadDword(&m_dwBuyPrice, 0U);
    pFile->ReadDword(&m_dwSellPrice, 0U);
    pFile->ReadDword(&m_dwGoldRoadReward, 0U);
    return TRUE;
}

// FUNCTION: DK4HD 0x140290bd0
int CTradingItemElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < 0x69; ++i) {
        m_aTradingItem[i].Load(pFile);
    }
    pFile->ReadByte(&m_byPresentItem, 0);
    return TRUE;
}

// FUNCTION: DK4HD 0x140290c80
CSurface* CTradingItem::CreateSmallIconSurface() const {
    CSurface* pSurface = new CSurface();
    pSurface->Create(reinterpret_cast<const CSize*>(&c_szSmallIcon));
    pSurface->LoadG1TEx("TItem24.dk4", GetID(), NULL, NULL, 0, 0);
    return pSurface;
}

// FUNCTION: DK4HD 0x140290d90
CSurface* CTradingItem::CreateLargeIconSurface() const {
    CSurface* pSurface = new CSurface();
    SIZE size = *(const SIZE*)&ScalePoint(*(const POINT*)&c_szLargeIcon, TRUE);
    pSurface->Create(reinterpret_cast<const CSize*>(&size));
    pSurface->LoadG1TEx("TItem48.dk4", GetID(), NULL, NULL, 0, 0);
    return pSurface;
}

// FUNCTION: DK4HD 0x140290ef0
int CTradingItem::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte(&m_byFlags, 0);
    pFile->Write(&m_nGoldRoadState, 0);
    pFile->Write(&m_nGoldRoadMonths, 0);
    pFile->Write(&m_eBuyTown, 0);
    pFile->Write(&m_eSellTown, 0);
    pFile->WriteDword(&m_dwBuyPrice, 0U);
    pFile->WriteDword(&m_dwSellPrice, 0U);
    pFile->WriteDword(&m_dwGoldRoadReward, 0U);
    return TRUE;
}

// FUNCTION: DK4HD 0x140291030
int CTradingItemElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < 0x69; ++i) {
        m_aTradingItem[i].Save(pFile);
    }
    pFile->WriteByte(&m_byPresentItem, 0);
    return TRUE;
}

// FUNCTION: DK4HD 0x1402910e0
void CTradingItemElement::PromotePendingGoldRoads() {
    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = &m_aTradingItem[i];
        if (pItem->GetGoldRoadState() == 2) {
            pItem->SetGoldRoadEstablished();
        }
    }
}

// FUNCTION: DK4HD 0x140291170
void CTradingItemElement::ActivateEstablishedGoldRoads() {
    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = &m_aTradingItem[i];
        if (pItem->GetGoldRoadState() == 3) {
            pItem->SetGoldRoadActive();
        }
    }
}

// FUNCTION: DK4HD 0x140291200
int CTradingItem::StartGoldRoad(ETown eBuyTown, ETown eSellTown, uint32_t dwBuyPrice, uint32_t dwSellPrice) {
    if (m_nGoldRoadState >= 3) {
        return FALSE;
    }
    m_nGoldRoadState = 1;
    m_nGoldRoadMonths = 0x18;
    m_eBuyTown = eBuyTown;
    m_eSellTown = eSellTown;
    m_dwBuyPrice = dwBuyPrice;
    m_dwSellPrice = dwSellPrice;
    m_dwGoldRoadReward = (uint32_t)Abs((int)((m_dwSellPrice - m_dwBuyPrice) * 4));
    return TRUE;
}

// FUNCTION: DK4HD 0x1402912e0
static uint8_t TradingItemToByte(const ETradingItem& rItem) {
    return (uint8_t)rItem;
}

// FUNCTION: DK4HD 0x140291300
uint8_t TownToByte_TradingItem(const ETown& rTown) {
    return (uint8_t)rTown;
}

// FUNCTION: DK4HD 0x140291320
void CTradingItemElement::Update(const SCalendar& rCal) {
    (void)rCal;
    ETradingItem aeTradingItem[0x69];
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = GetTownByID(eTown);
        if (pTown->GetPlayerShare() >= 100) {
            for (ESpecialProduct eProduct = SPECIALPRODUCT_MIN; eProduct < NUM_SPECIALPRODUCT; ++eProduct) {
                ETradingItem eItem = pTown->GetSpecialProductItem(eProduct, 1);
                if (eItem != INVALID_TRADINGITEM && pTown->GetSpecialProductRank(eProduct) == 1) {
                    int bFound = FALSE;
                    for (int i = 0; i < nCount; ++i) {
                        if (aeTradingItem[i] == eItem) {
                            bFound = TRUE;
                            break;
                        }
                    }
                    if (!bFound) {
                        aeTradingItem[nCount] = eItem;
                        ++nCount;
                    }
                }
            }
        }
    }
    if (nCount > 0) {
        ETradingItem eTradingItem = aeTradingItem[GetCrtRandMod(nCount)];
        int bSame = (eTradingItem == (ETradingItem)m_byPresentItem) ? TRUE : FALSE;
        ShowNarrationMessageId(bSame ? 0x84 : 0x82, Get(eTradingItem)->GetName());
        m_byPresentItem = TradingItemToByte(eTradingItem);
    } else {
        if ((ETradingItem)m_byPresentItem != INVALID_TRADINGITEM) {
            ShowNarrationMessageId(0x83);
        }
        m_byPresentItem = (uint8_t)INVALID_TRADINGITEM;
    }
}

// FUNCTION: DK4HD 0x1402916b0
void CTradingItemElement::UpdateGoldRoadRewards(const SCalendar* pTime) {
    (void)pTime;
    int nTotal = 0;
    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = &m_aTradingItem[i];
        uint32_t bReward = IsRewardMonth(pItem->GetKind());
        if (pItem->GetGoldRoadState() == 4) {
            if (bReward) {
                nTotal += pItem->GetGoldRoadReward();
            }
            if (pItem->DecGoldRoadMonths() == 1) {
                pItem->SetGoldRoadExpired();
            }
        }
    }
    if (nTotal == 0) {
        return;
    }
    ShowNarrationMessage(
        "\x83M\x83\x8b\x83h\x82\xa9\x82\xe7\x81" "A\x89\xa9\x8b\xe0\x8dq\x98H\x82\xcc\x94\xad\x8c\xa9\x95\xf1\x8f\xa7\x8b\xe0\x82\xc6\x82\xb5\x82\xc4\n\x8b\xe0\x89\xdd%d\x96\x87\x82\xcc\x95\xf1\x8f\xa7\x8b\xe0\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb5\x82\xbd\x81" "B",
        nTotal);
    GetPlayerForce()->AddMoney(nTotal);
}
