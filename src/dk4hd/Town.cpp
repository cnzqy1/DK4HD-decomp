#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x1442a94c8
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#include "Town.h"

enum EForceRelation : int;

struct SPoint2D {
    int32_t x;
    int32_t y;
};
struct FixTown;

class CPerson;
class CPlayerPerson {
public:
    int HasAdmanFlag() const; // 0x14016a260 (MpPlaza.cpp)
};
class CPersonElement {
public:
    CPerson* GetPlayerPerson();
    int GetGrowthParamByMonth(int nIdx, int nMonth) const;
    int GetGrowthParamRaw(int nIdx, int nParamIdx) const;
};


class CTownRoute {
public:
    int GetConnectTowns(ETown eTown, ETown* aeTown) const;
};

class CFleet {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
};
class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw();
};

class CWorldData;

class CTradingItemElement {
public:
    int GetBoomItem() const; // 0x140141790 (ListView.cpp)
};

class CDk4Game {
public:
    int GetScenario() const;
    int IsSpecialScenario() const;
};

class COldMapManager {
public:
    int Load(CSaveDataFile* pFile);
    int Save(CSaveDataFile* pFile);
};

class CSound {
public:
    void PlaySe(int nArg1, int nArg2, int nArg3, float fArg4);
};

class CSaveDataFile {
public:
    uint64_t ReadByte(unsigned char* pData, unsigned long dwVersion);
    uint64_t Read(unsigned short* pData, unsigned int dwVersion);
    int ReadDword(unsigned int* pData, unsigned int dwVersion);
    uint64_t WriteByte(const unsigned char* pData, unsigned long dwVersion);
    uint64_t Write(const unsigned short* pData, unsigned int dwVersion);
    int WriteDword(const unsigned int* pData, unsigned int dwVersion);
};

struct SFashionSlot {
    int AddProgress(int nDelta);
    int Reset();
};

class CForce : public CObject {
public:
    void AddAttitude(EForce eTarget, int nDelta);
    void AddMoney(int nDelta);
    void AddSeaPower(ESeaArea eSeaArea, int nDelta);
    void OnShareChanged(ETown eTown, int nDelta, int nNewShare, EForce eCauseForce);
    ETown GetHomeTownID() const;
    EForceRelation GetRelation(EForce eForce) const;
    EForce GetOverlord() const;
    int IsKnown() const;
    int IsAtWar(EForce eForce) const;
    void SetHomeTown(ETown eTown);
};

class CTradingItem : public CObject {
public:
    int GetBasePrice() const; // 0x140126760 (Gun.cpp)
    void SetOnMarket();
    int GetDevInterval() const;
    int IsOnMarket() const; // 0x1401eac60 (OrganizeLoad.cpp)
    ETradingItemKind GetKind() const; // 0x1400f5050 (Fleet.cpp)

    uint8_t  m_pad08[0x0A];
    uint16_t m_wDevPerGrade; // +0x12
    uint8_t  m_pad14[2];
    uint8_t  m_byFlags;      // +0x16
};

class CShipType {
public:
    int GetGrade() const;
    int GetRequiredDevelop() const;

    uint8_t  m_pad00[0x46];
    uint16_t m_wRequiredDevelop; // +0x46
};

template <typename T>
T Clamp(T nMin, T nVal, T nMax);

// Canonical globals
extern CDk4Game g_Dk4Game;
extern CEvent g_Event;
extern CTownRoute g_TownRoute;
extern COldMapManager g_OldMap;
extern CSound g_Sound;

// Canonical free functions
extern int GetPlayerForceIdHelper();
extern CForce* GetForce(int eForce);  // 0x14008c7a0
extern CForce* GetPlayerForce();      // 0x14008c850
extern CPersonElement* GetPersonElement();
extern CPerson* GetPerson(int ePerson);
extern CTradingItem* GetTradingItem(int eItem);
extern CShipType* GetShipType(int eShipType);
extern CTownElement* GetTownElement();
extern CCulture* GetCulture(int eCulture);
extern CTradingItemElement* GetTradingItemElement();
extern CFleetElement* GetFleetElement();
extern CWorldData* GetWorldData();
extern const FixTown* GetFixTown(int eTown);
extern const char* GetFixTownName(int eTown);
extern int MaxInt(int a, int b);
extern int DeckMinInt(int a, int b);
extern int GetCrtRandMod(int nMax);
extern SPoint2D GetCrustAbsDelta(const SPoint2D& a, const SPoint2D& b);
extern int GetDistanceRank(const SPoint2D& a, const SPoint2D& b, int* pOut);
extern void ShowNarrationMessageId(int nMsgId, ...);
extern char* LongToString(int nVal);

extern int fn_1400f2a90(void* pFleetElem, int eForce);
extern int fn_1400f5480(void* pWorldData);
extern int fn_1400f8840(void* pShipType, int eSeaArea);

// Private static inline helpers (header-inlines with no external def)
CPerson* GetPlayerPersonLocal();  // 0x14009bde0 (DeckPersonnel.cpp)
#define Town_GetPlayerPerson() GetPlayerPersonLocal()
CTown* GetTownByID(int eTown);  // 0x1400a8330 (DeckRemodel.cpp)
#define Town_GetTown(e) GetTownByID((int)(e))
uint32_t MinUInt(uint32_t a, uint32_t b);  // 0x140106070 (Force.cpp)
#define Town_MinU32(a, b) MinUInt((a), (b))
uint32_t ClampUint(uint32_t dwMin, uint32_t dwVal, uint32_t dwMax);  // 0x1401c7e80 (Person.cpp)
#define Town_ClampU32(a, v, b) ClampUint((a), (v), (b))
int Culture_GetItemPrice(CCulture* pCulture, ETradingItem eItem);  // 0x1401695e0 (MpPlaza.cpp)
#define Town_GetCulturePrice(c, e) Culture_GetItemPrice((c), (e))
#define Town_GetCultureSeaArea(c) ((ESeaArea)(c)->GetSeaArea())  // CCulture::GetSeaArea 0x1400c63f0 (EventScript.cpp)
#define Town_GetAdman(e) ((e)->GetAdman())  // CTownElement::GetAdman 0x1400bba60 (DivideCrew.cpp)

// GLOBAL: DK4HD 0x140689c60
static const char* g_apszTownStateName[13] = {
    "\x90\xed\x91\x88",
    "\x89u\x95""a",
    "\x8bQ\xe9[",
    "\x8d""D\x8ci\x8b""C",
    "\x95s\x8ci\x8b""C",
    "\x92\xb2\x96\xa1\x97\xbf\x95s\x91\xab",
    "\x8d\x81\x90h\x97\xbf\x95s\x91\xab",
    "\x9an\x8d""D\x95i\x95s\x91\xab",
    "\x8e\xf0\x97\xde\x95s\x91\xab",
    "\x91@\x88\xdb\x95s\x91\xab",
    "\x90\xf5\x97\xbf\x95s\x91\xab",
    "\x8dz\x90\xce\x95s\x91\xab",
    "\x92\xca\x8f\xed",
};

struct SDevelopFacilityData {
    int nDevelop;
    int nArmament;
    int nFacility;
};

// GLOBAL: DK4HD 0x1405a0e30
static const SDevelopFacilityData g_aDevelopFacilityData[4][6] = {
    {
        { 1500,    0, 7 },
        { 2500,  500, 0 },
        { 4000, 1000, 8 },
        { 4500, 2000, 4 },
        { 5000, 5000, 2 },
        { 9999, 9999, 5 },
    },
    {
        {    0,  500, 1 },
        { 1000, 1000, 0 },
        { 2000, 2000, 8 },
        { 2500, 3000, 4 },
        { 4000, 6000, 2 },
        { 9999, 9999, 5 },
    },
    {
        {    0,  500, 1 },
        { 1000, 1000, 0 },
        { 2000, 1500, 4 },
        { 3500, 2000, 8 },
        { 6000, 4000, 2 },
        { 9999, 9999, 5 },
    },
    {
        { 1000,    0, 7 },
        { 2000, 2000, 0 },
        { 3000, 3000, 8 },
        { 4000, 4000, 4 },
        { 6000, 6000, 2 },
        { 9999, 9999, 5 },
    },
};

// GLOBAL: DK4HD 0x140689ce0
static int g_anFashionSpreadRate[8] = {
    10, 15, 20, 25, 30, 35, 40, 45,
};

// GLOBAL: DK4HD 0x140689d10
static int g_anTargetPriceNormal[NUM_TRADINGITEMKIND] = {
    100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
    100, 100, 100, 100, 100, 100, 100, 100, 100,
};

// GLOBAL: DK4HD 0x140689d70
static int g_anTargetPricePlague[NUM_TRADINGITEMKIND] = {
    120, 120, 120, 120, 120,  60,  60,  60,  60,  60,
     60,  60,  60,  60, 200,  60,  60,  60,  60,
};

// GLOBAL: DK4HD 0x140689dd0
static int g_anTargetPriceWar[NUM_TRADINGITEMKIND] = {
    150, 150, 150, 150, 150, 150, 150, 150, 150, 150,
    150, 150, 150, 150, 150, 150, 200, 150, 150,
};

// GLOBAL: DK4HD 0x140689e30
static int g_anTargetPriceFamine[NUM_TRADINGITEMKIND] = {
    180, 140, 140, 140, 140,  80,  80,  80,  80,  80,
     80,  80,  80,  80,  80,  80,  80,  80,  80,
};

// GLOBAL: DK4HD 0x1405a1130
static const ETownState g_aeStateTable[8][10] = {
    { (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)1, (ETownState)1, (ETownState)3, (ETownState)3, (ETownState)4, (ETownState)4, (ETownState)5 },
    { (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)1, (ETownState)1, (ETownState)3, (ETownState)3, (ETownState)4, (ETownState)4, (ETownState)5 },
    { (ETownState)0, (ETownState)1, (ETownState)1, (ETownState)1, (ETownState)2, (ETownState)2, (ETownState)2, (ETownState)3, (ETownState)4, (ETownState)5 },
    { (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)1, (ETownState)1, (ETownState)2, (ETownState)2, (ETownState)3, (ETownState)4, (ETownState)5 },
    { (ETownState)0, (ETownState)0, (ETownState)1, (ETownState)1, (ETownState)2, (ETownState)2, (ETownState)2, (ETownState)3, (ETownState)4, (ETownState)5 },
    { (ETownState)0, (ETownState)0, (ETownState)1, (ETownState)1, (ETownState)2, (ETownState)2, (ETownState)2, (ETownState)3, (ETownState)4, (ETownState)5 },
    { (ETownState)1, (ETownState)1, (ETownState)1, (ETownState)1, (ETownState)2, (ETownState)2, (ETownState)3, (ETownState)4, (ETownState)5, (ETownState)5 },
    { (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)0, (ETownState)0 },
};

// GLOBAL: DK4HD 0x1405a1280
static const int g_anShortageTable[8][10] = {
    { 1, 1, 1, 1, 2, 2, 2, 4, 5, 6 },
    { 1, 1, 1, 1, 2, 2, 2, 4, 5, 6 },
    { 0, 0, 3, 3, 4, 4, 4, 5, 6, 6 },
    { 0, 1, 1, 1, 2, 2, 5, 5, 6, 6 },
    { 0, 0, 2, 2, 3, 3, 4, 4, 5, 6 },
    { 0, 0, 2, 3, 3, 4, 4, 5, 5, 6 },
    { 0, 0, 1, 1, 2, 2, 3, 3, 4, 6 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

// Forward-declare static helpers defined later in Town.cpp
static EForce& operator++(EForce& e);
static EShipType& operator++(EShipType& e);
static ESpecialProduct& operator++(ESpecialProduct& e);
static ETown& operator++(ETown& e);
static ETownDevelop& operator++(ETownDevelop& e);
static ETownFashion& operator++(ETownFashion& e);
static ETownShare& operator++(ETownShare& e);
static ETradingItem& operator++(ETradingItem& e);
static ETradingItemKind& operator++(ETradingItemKind& e);

static int IsConnectableTown(ETown eTown);
static uint32_t FacilityFlagBit(int eBit);
static uint16_t PriceToWord(const int& val);
static int PriceFromWord(const uint16_t& val);
static uint32_t FlagBit32B(int eBit);
static int SightFromByte(const uint8_t& val);
static uint8_t FlagBit8A(int eBit);
static uint8_t ShareToByte(const int& val);
static int ShareFromByte(const uint8_t& val);
static uint8_t SpecialProductFlagBit(int eBit);
static uint8_t StockToByte(const int& val);
static int StockFromByte(const uint8_t& val);
static uint16_t TownDevelopToWord(const int& val);
static int TownDevelopFromWord(const uint16_t& val);
static uint16_t TownFlagBit(int eBit);
static ETownState TownStateFromByte(const uint8_t& val);
static uint8_t TownStateToByte(const ETownState& val);
static uint8_t TownToByte(const ETown& val);
static ETradingItem TradingItemFromWord(const uint16_t& val);
static uint8_t TradingItemToByte(const ETradingItem& val);
static uint16_t TradingPriceToWord(const int& val);
static int TradingPriceFromWord(const uint16_t& val);
static uint8_t FlagBit8B(int eBit);
static void SetFacilityFlag(uint32_t* pdwFlags, int eBit, int bFlag);
static void SetTownFlag(uint16_t* pwFlags, int eBit, int bFlag);
static void SetFlag8B(uint8_t* pbyFlags, int eBit, int bFlag);
static int IsInSeaArea(CTown* pTown, const void* pUserData);

// FUNCTION: DK4HD 0x14025dae0
int AgeFromByte(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x14025db00
static uint8_t AgeToByte(const int& val) {
    return (uint8_t)val;
}

// FUNCTION: DK4HD 0x14025db20
void CTown::AddInvest(ETownDevelop eDevelop, EForce eForce, uint32_t dwAmount) {
    if (IsHomeTown() && eForce != (EForce)GetPlayerForceIdHelper()) {
        return;
    }
    m_adwInvest[eDevelop] = Town_MinU32(0x98967FU, m_adwInvest[eDevelop] + dwAmount);
}

// FUNCTION: DK4HD 0x14025dbc0
void CTown::AddArmament(int nDelta) {
    m_awDevelop[1] = TownDevelopToWord(MaxInt(0, m_awDevelop[1] + nDelta));
}

// FUNCTION: DK4HD 0x14025dc50
void CTown::AddBought(ESpecialProduct eSlot, int nDelta) {
    SetBought(eSlot, GetBought(eSlot) + nDelta);
}

// FUNCTION: DK4HD 0x14025dcc0
void CTown::ApproachMarketPrices(const int* anTargetPrice) {
    for (ETradingItemKind eTradingItemKind = TRADINGITEMKIND_MIN; eTradingItemKind < NUM_TRADINGITEMKIND; ++eTradingItemKind) {
        ApproachMarketPrice(eTradingItemKind, anTargetPrice[eTradingItemKind]);
    }
}

// FUNCTION: DK4HD 0x14025dd50
void CTown::ApproachMarketPrice(ETradingItemKind eKind, int nTarget) {
    int nMarketPrice = PriceFromWord(m_awPriceRate[eKind]);
    if (nMarketPrice < nTarget) {
        nMarketPrice = nMarketPrice + (nTarget - nMarketPrice + 9) / 10 + GetCrtRandMod(2);
    } else if (nMarketPrice == nTarget) {
        nMarketPrice = nMarketPrice - GetCrtRandMod(2) + GetCrtRandMod(2);
    } else {
        nMarketPrice = nMarketPrice + (nTarget - nMarketPrice - 9) / 10 - GetCrtRandMod(2);
    }
    nMarketPrice = Clamp<int>(25, nMarketPrice, 500);
    m_awPriceRate[eKind] = PriceToWord(nMarketPrice);
}

// FUNCTION: DK4HD 0x14025dee0
int CTown::AdvanceFashion(ETownFashion eFashion, int nDelta) {
    if (m_aFashion[eFashion].IsValid()) {
        return ((SFashionSlot*)&(m_aFashion[eFashion]))->AddProgress(nDelta);
    }
    return 0;
}

// FUNCTION: DK4HD 0x14025df60
int CTown::AdvanceFashionByLots(ETownFashion eFashion, int nLots) {
    int nDelta;
    int nStep = nLots / 8 + 1;
    nDelta = nStep * (GetCultureFactor(1) + 1) + 5;
    return AdvanceFashion(eFashion, nDelta);
}

// FUNCTION: DK4HD 0x14025e000
void CTown::AdvanceStateMonth() {
    if (m_byStateCount < 7) {
        ++m_byStateCount;
    } else {
        ResetState();
    }
}

// FUNCTION: DK4HD 0x14025e070
uint32_t CTown::CanAddShare(EForce eForce) const {
    if (IsHomeTown() && eForce != (EForce)GetPlayerForceIdHelper()) {
        return 0;
    }
    CForce* pForce = ::GetForce(eForce);
    (void)pForce;
    int bHas = 0;
    int nCount = 0;
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        if (m_aShare[eTownShare].force != INVALID_FORCE) {
            ++nCount;
            if (eForce == m_aShare[eTownShare].force) {
                bHas = 1;
            }
        }
    }
    return (bHas || nCount < 3) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14025e1b0
uint32_t CTown::CanIncreaseShare(EForce eForce, int bNeedExisting) const {
    if (IsHomeTown() && eForce != (EForce)GetPlayerForceIdHelper()) {
        return 0;
    }
    CForce* pForce = ::GetForce(eForce);
    int bHas = 0;
    int nCount = 0;
    int nProtectedTotal = 0;
    int nTotal = 0;
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        EForce eCurForce = m_aShare[eTownShare].GetForce();
        if (eCurForce != INVALID_FORCE) {
            ++nCount;
            int nCurShare = m_aShare[eTownShare].share;
            nTotal += nCurShare;
            if (eCurForce == eForce) {
                bHas = 1;
                nProtectedTotal += nCurShare;
            } else if (pForce->IsAtWar(eCurForce)) {
                nProtectedTotal += DeckMinInt(nCurShare, GetHomeBasePoint(eCurForce));
            } else {
                nProtectedTotal += nCurShare;
            }
        }
    }
    if (bNeedExisting) {
        return (bHas && nProtectedTotal < 100) ? 1 : 0;
    } else {
        return ((bHas || (nCount < 3 && nTotal < 100)) && nProtectedTotal < 100) ? 1 : 0;
    }
}

// FUNCTION: DK4HD 0x14025e420
uint32_t CTown::CanContract(EForce eForce) const {
    if (IsHomeTown() && eForce != (EForce)GetPlayerForceIdHelper()) {
        return 0;
    }
    int nCount = 0;
    int nTotal = 0;
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        if (m_aShare[eTownShare].force != INVALID_FORCE) {
            ++nCount;
            if (eForce == m_aShare[eTownShare].force) {
                return 0;
            }
            nTotal += m_aShare[eTownShare].share;
        }
    }
    return (nCount < 3 && nTotal < 100) ? 1 : 0;
}

static EForce ForceFromByte(const uint8_t& val);

// FUNCTION: DK4HD 0x14025e560
uint32_t CTown::ChangeShare(EForce eForce, int nDelta, int bFlag1, int bUseFloor) {
    if (nDelta == 0) {
        return 0;
    }
    struct SShareData {
        EForce eForce;
        int    nDelta;
        int    nNewShare;
    };
    SShareData asShareData[4];
    int bFound = 0;
    for (int i = 0; i < 3; ++i) {
        asShareData[i].eForce = ForceFromByte(m_aShare[i].force);
        asShareData[i].nDelta = m_aShare[i].share;
        if (asShareData[i].eForce == eForce) {
            bFound = 1;
        }
    }
    asShareData[3].eForce = INVALID_FORCE;
    asShareData[3].nDelta = 0;
    if (!bFound) {
        asShareData[3].eForce = eForce;
    }
    uint32_t bChanged = 0;
    if (nDelta > 0) {
        bChanged = (uint32_t)IncreaseShare(eForce, nDelta, bFlag1, bUseFloor);
        if (bChanged && eForce >= FORCE_MIN && eForce < NUM_FORCE) {
            CForce* pForce = ::GetForce(eForce);
            if (pForce->GetHomeTownID() == INVALID_TOWN) {
                pForce->SetHomeTown(GetID());
            }
        }
    } else {
        bChanged = (uint32_t)DecreaseShare(eForce, -nDelta);
    }
    if (bChanged) {
        bFound = 0;
        for (int i = 0; i < 4; ++i) {
            asShareData[i].nNewShare = 0;
            for (int j = 0; j < 3; ++j) {
                if (m_aShare[j].force == eForce) {
                    bFound = 1;
                }
                if (asShareData[i].eForce == m_aShare[j].force) {
                    asShareData[i].nDelta = m_aShare[j].share - asShareData[i].nDelta;
                    asShareData[i].nNewShare = m_aShare[j].share;
                    break;
                }
            }
        }
        if (!bFound) {
            for (int i = 0; i < 3; ++i) {
                if (asShareData[i].eForce == eForce) {
                    asShareData[i].nDelta *= -1;
                    break;
                }
            }
        }
        for (int i = 0; i < 4; ++i) {
            if (asShareData[i].eForce != INVALID_FORCE && asShareData[i].nDelta != 0) {
                ::GetForce(asShareData[i].eForce)->OnShareChanged(GetID(), asShareData[i].nDelta, asShareData[i].nNewShare, eForce);
            }
        }
    }
    return bChanged;
}

// FUNCTION: DK4HD 0x14025eb20
void CTown::ChargeSpecialProducts(const int* abSpCharge) {
    for (ESpecialProduct eSpecialProduct = SPECIALPRODUCT_MIN; eSpecialProduct < NUM_SPECIALPRODUCT; ++eSpecialProduct) {
        ETradingItem eItem = GetSpecialProductItem(eSpecialProduct, 1);
        if (eItem != INVALID_TRADINGITEM) {
            if (abSpCharge[GetTradingItem(eItem)->GetKind()]) {
                ChargeSpecialProduct(eSpecialProduct);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14025ebf0
void CTown::ChargeSpecialProduct(ESpecialProduct eSlot) {
    int nSupply = GetBaseStock(eSlot);
    m_aMarket[eSlot].stock = StockToByte(nSupply);
    m_aMarket[eSlot].bought = 0;
}

// FUNCTION: DK4HD 0x14025ec90
static int CultureFromByte(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x14025ecb0
uint32_t CTown::DecreaseShare(EForce eForce, int nDelta) {
    for (int i = 0; i < 3; ++i) {
        if (m_aShare[i].force == eForce) {
            int nShare = m_aShare[i].share;
            nShare = MaxInt(0, nShare - nDelta);
            if (nShare > 0) {
                m_aShare[i].share = ShareToByte(nShare);
            } else {
                m_aShare[i].force = INVALID_FORCE;
            }
            SortShares();
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14025ede0
int CTown::DecreaseShareByBattle(EForce eLoser, EForce eWinner) {
    int bChanged = 0;
    for (int i = 0; i < 3; ++i) {
        EForce eCurForce = ForceFromByte(m_aShare[i].force);
        if (eCurForce == eLoser) {
            int nOldShare = m_aShare[i].share;
            int nLoss = 2;
            int nShare = MaxInt(0, nOldShare - 2);
            if (nShare > 0) {
                m_aShare[i].share = ShareToByte(nShare);
            } else {
                m_aShare[i].force = INVALID_FORCE;
            }
            SortShares();
            if (eWinner != INVALID_FORCE && GetShare(eWinner) > 0) {
                IncreaseShare(eWinner, 1, 0, 1);
            }
            ::GetForce(eLoser)->OnShareChanged(GetID(), -2, nShare, eWinner);
            bChanged = 1;
        }
    }
    SortShares();
    return bChanged;
}

// The point that DecreaseShareByBattleArea passes to IsWithinArea30 through FindTowns' user data.
struct SArea30Data {
    SPoint2D pos;
};

static int IsWithinArea30(CTown* pTown, const void* pUserData);

// FUNCTION: DK4HD 0x14025f010
int CTownElement::DecreaseShareByBattleArea(EForce eLoser, const SPoint* pPos, EForce eWinner) {
    int bChanged = 0;
    SArea30Data sArea30Data;
    sArea30Data.pos.x = pPos->x;
    sArea30Data.pos.y = pPos->y;
    ETown aeArea30Town[NUM_TOWN];
    int nCount = FindTowns(aeArea30Town, IsWithinArea30, &sArea30Data);
    if (nCount > 0) {
        for (int i = 0; i < nCount; ++i) {
            if (((CTownElement*)this)->GetTown((int)(aeArea30Town[i]))->DecreaseShareByBattle(eLoser, eWinner)) {
                bChanged = 1;
            }
        }
    }
    return bChanged;
}

// FUNCTION: DK4HD 0x14025f190
int CTown::DecreaseShareByCapture(EForce eWinner) {
    int nHolderCount = 0;
    for (int i = 0; i < 3; ++i) {
        if (m_aShare[i].force != INVALID_FORCE) {
            ++nHolderCount;
        }
    }
    int bChanged = 0;
    if (nHolderCount > 0) {
        int nLoss = 12 / nHolderCount;
        for (int i = 0; i < 3; ++i) {
            EForce eCurForce = ForceFromByte(m_aShare[i].force);
            if (eCurForce != INVALID_FORCE) {
                if (eWinner != INVALID_FORCE) {
                    CForce* pWinner = ::GetForce(eWinner);
                    pWinner->AddAttitude(eCurForce, -50);
                }
                int nShare = m_aShare[i].share;
                nShare = MaxInt(0, nShare - nLoss);
                if (nShare > 0) {
                    m_aShare[i].share = ShareToByte(nShare);
                } else {
                    m_aShare[i].force = INVALID_FORCE;
                    --nHolderCount;
                }
                ::GetForce(eCurForce)->OnShareChanged(GetID(), -50, nShare, INVALID_FORCE);
            }
        }
        bChanged = 1;
    }
    if (eWinner != INVALID_FORCE && nHolderCount < 3) {
        ChangeShare(eWinner, 10, 0, 1);
    }
    return bChanged;
}

// FUNCTION: DK4HD 0x14025f420
uint32_t CTown::Develop() {
    int nOldDev = GetDevelop(TOWNDEVELOP_DEVELOP);
    FixTownShare* pSlot0 = GetShareSlot(0);
    int bExclusive = (pSlot0 && pSlot0->GetShare() == 100) ? 1 : 0;
    int nTotalGain = 0;
    for (ETownDevelop eTownDevelop = TOWNDEVELOP_MIN; eTownDevelop < NUM_TOWNDEVELOP; ++eTownDevelop) {
        int nCur = GetDevelop(eTownDevelop);
        int nStart = nCur;
        int nInvest = (int)GetInvest(eTownDevelop);
        while (nInvest > 0) {
            int nRank = nCur / 1000;
            uint32_t dwCost = (uint32_t)((nRank + 1) * (bExclusive ? 10 : 20));
            int nGain = MaxInt(1, (int)((uint32_t)nInvest / dwCost));
            int nToNext = (nRank + 1) * 1000 - nCur;
            if (nGain <= nToNext) {
                nCur += nGain;
                nInvest -= (int)(nGain * dwCost);
            } else {
                nCur += nToNext;
                nInvest -= (int)(nToNext * dwCost);
            }
        }
        int nNewDevelopment = DeckMinInt(9999, nCur);
        m_awDevelop[eTownDevelop] = TownDevelopToWord(nNewDevelopment);
        m_adwInvest[eTownDevelop] = 0;
        nTotalGain += m_awDevelop[eTownDevelop] - nStart;
    }
    int nCurDev = GetDevelop(TOWNDEVELOP_DEVELOP);
    if (nOldDev * 3 / 2 <= nCurDev) {
        if (GetState() == TOWNSTATE_BUST) {
            ResetState();
            ShowNarrationMessageId(0x80, GetName());
        } else if (GetState() == TOWNSTATE_NORMAL && nOldDev * 2 <= nCurDev) {
            SetState(TOWNSTATE_BOOM, 1);
            ShowNarrationMessageId(0x81, GetName());
        }
    }
    for (ESpecialProduct eSpecialProduct = SPECIALPRODUCT_MIN; eSpecialProduct < NUM_SPECIALPRODUCT; ++eSpecialProduct) {
        const FixTownGoodsSpec* pSpec = GetGoodsSpec(eSpecialProduct);
        ETradingItem eItem = TradingItemFromWord(pSpec->goods);
        if (eItem != INVALID_TRADINGITEM) {
            if (!((const CTradingItem*)GetTradingItem(eItem))->IsOnMarket()) {
                if (pSpec->devThreshold <= m_awDevelop[0] && !m_aMarket[eSpecialProduct].GetFlag(0)) {
                    GetTradingItem(eItem)->SetOnMarket();
                }
            }
        }
    }
    if (nTotalGain != 0) {
        ESeaArea eSeaArea = GetSeaArea();
        for (int i = 0; i < 3; ++i) {
            if (m_aShare[i].force != INVALID_FORCE) {
                CForce* pForce = ::GetForce(ForceFromByte(m_aShare[i].force));
                pForce->AddSeaPower(eSeaArea, nTotalGain * m_aShare[i].share / 2000);
            }
        }
        if (IsHomeTown()) {
            UpdateDevelopFacilities();
        }
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14025fa40
void CTown::EraseShare(EForce eForce) {
    for (int i = 0; i < 3; ++i) {
        if (m_aShare[i].force == eForce) {
            m_aShare[i].force = INVALID_FORCE;
            m_aShare[i].share = 0;
        }
    }
    SortShares();
}

// FUNCTION: DK4HD 0x14025faf0
static int FacilityFromByte(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x14025fb10
static EForce ForceFromByte(const uint8_t& val) {
    return (EForce)val;
}

// FUNCTION: DK4HD 0x14025fb30
static uint8_t ForceToByte(const EForce& val) {
    return (uint8_t)val;
}

// FUNCTION: DK4HD 0x14025fb50
int CTown::GetFashionCount() const {
    int nCount = 0;
    for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
        if (m_aFashion[eTownFashion].IsValid()) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14025fc00
static int GetTradingItemSeasonFactor() {
    return GetTradingItemElement()->GetBoomItem();
}

// FUNCTION: DK4HD 0x14025fc40
int GetCapitalTowns(ETown* aeTown, ESeaArea eSeaArea) {
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = Town_GetTown(eTown);
        if (pTown->IsCapital() == 1) {
            if (eSeaArea == SEAAREA_ALL || pTown->GetSeaArea() == eSeaArea) {
                aeTown[nCount] = eTown;
                ++nCount;
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14025fd20
int CTownElement::GetConnectContractTowns(ETown* aeTown, ETown eTown, EForce eForce, ESeaArea eSeaArea) {
    ETown _aeTown[8];
    int nConnect = GetConnectTownsInSeaArea(_aeTown, eTown, eSeaArea);
    int nCount = 0;
    for (int i = 0; i < nConnect; ++i) {
        if (((CTownElement*)this)->GetTown((int)(_aeTown[i]))->CanContract(eForce)) {
            aeTown[nCount] = _aeTown[i];
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14025fe70
int CTownElement::GetConnectShareTowns(ETown* aeTown, ETown eTown, EForce eForce, ESeaArea eSeaArea) {
    ETown _aeTown[8];
    int nConnect = GetConnectTownsInSeaArea(_aeTown, eTown, eSeaArea);
    int nCount = 0;
    for (int i = 0; i < nConnect; ++i) {
        if (((CTownElement*)this)->GetTown((int)(_aeTown[i]))->GetShare(eForce) > 0) {
            aeTown[nCount] = _aeTown[i];
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14025ffc0
SPoint CTown::GetHarbourPos() const {
    return GetFixTown()->harbourPos;
}

// FUNCTION: DK4HD 0x140260020
uint32_t CTown::GetConnectTowns(ETown* aeTown) const {
    ETown eID = GetID();
    if (!IsConnectableTown(eID)) {
        return 0;
    }
    ETown _aeTown[8];
    int nConnect = g_TownRoute.GetConnectTowns(eID, _aeTown);
    int nCount = 0;
    for (int i = 0; i < nConnect; ++i) {
        ETown eTown = _aeTown[i];
        if (Town_GetTown(eTown)->IsValid()) {
            aeTown[nCount] = eTown;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1402601a0
int CTownElement::GetConnectTownsInSeaArea(ETown* aeTown, ETown eTown, ESeaArea eSeaArea) {
    ETown _aeTown[8];
    int nConnect = m_aTown[eTown].GetConnectTowns(_aeTown);
    int nCount = 0;
    for (int i = 0; i < nConnect; ++i) {
        CTown* pTown = ((CTownElement*)this)->GetTown((int)(_aeTown[i]));
        if (eSeaArea == SEAAREA_ALL || pTown->GetSeaArea() == eSeaArea) {
            aeTown[nCount] = _aeTown[i];
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140260310
SPoint CTown::GetPos() const {
    return GetFixTown()->pos;
}

// FUNCTION: DK4HD 0x140260370
CCulture* CTown::GetCulture() const {
    int eCulture = GetCultureID();
    if (eCulture != 0x16) {
        return ::GetCulture(eCulture);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1402603d0
int CTown::GetCultureID() const {
    return CultureFromByte(GetFixTown()->region);
}

// FUNCTION: DK4HD 0x140260420
int CTown::GetActiveFashionCount() const {
    int nCount = 0;
    for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
        if (m_aFashion[eTownFashion].IsValid() && ((const STownFashion*)&(m_aFashion[eTownFashion]))->GetProgress() >= 0x15) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1402604f0
ETownFashion CTown::GetEmptyFashionIndex() const {
    ETownFashion eResult = (ETownFashion)1;
    int nMaxProgress = 0;
    for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
        if (m_aFashion[eTownFashion].IsValid()) {
            int nProgress = ((const STownFashion*)&(m_aFashion[eTownFashion]))->GetProgress();
            if (nMaxProgress < nProgress) {
                nMaxProgress = nProgress;
                eResult = eTownFashion;
            }
        } else {
            return eTownFashion;
        }
    }
    return eResult;
}

// FUNCTION: DK4HD 0x1402605f0
EForce CTown::GetExclusiveForce() const {
    if (m_aShare[0].force != INVALID_FORCE && m_aShare[0].share >= 100) {
        return ForceFromByte(m_aShare[0].force);
    }
    return INVALID_FORCE;
}

// FUNCTION: DK4HD 0x140260690
STownFashion* CTown::GetFashion(ETownFashion eFashion) {
    return &m_aFashion[eFashion];
}

// FUNCTION: DK4HD 0x1402606c0
int CTown::GetFashionProgress(ETradingItem eItem) const {
    for (int i = 0; i < 2; ++i) {
        if (m_aFashion[i].goods == eItem) {
            return m_aFashion[i].progress;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140260740
int CTown::GetFashionRate(int nKind) const {
    switch (GetCultureFactor(nKind)) {
    case 0:
        return 1;
    case 1:
        return GetCrtRandMod(2) + 1;
    case 2:
        return GetCrtRandMod(2) + 2;
    case 3:
        return 3;
    case 4:
        return GetCrtRandMod(2) + 3;
    case 5:
        return GetCrtRandMod(2) + 4;
    case 6:
        return 5;
    default:
        return GetCrtRandMod(0x0B);
    }
}

// FUNCTION: DK4HD 0x140260850
int GetFashionBonusFlag(int nVal) {
    return (nVal < 100) ? 0 : 1;
}

// FUNCTION: DK4HD 0x1402608a0
int CCulture::GetFactor(int nKind) const {
    return FacilityFromByte(m_abyFactor[nKind]);
}

// FUNCTION: DK4HD 0x1402608f0
int CTown::GetCultureFactor(int nKind) const {
    CCulture* pCulture = GetCulture();
    if (pCulture != NULL) {
        int nFactor = ((const CCulture*)pCulture)->GetFactor(nKind);
        return nFactor;
    }
    return 7;
}

// FUNCTION: DK4HD 0x140260970
const FixTown* CTown::GetFixTown() const {
    return ::GetFixTown((int)GetID());
}

// FUNCTION: DK4HD 0x1402609c0
int CTradingItem::GetDevInterval() const {
    return TownDevelopFromWord(m_wDevPerGrade);
}

// FUNCTION: DK4HD 0x140260a10
ETown CTown::GetID() const {
    return GetTownElement()->GetID(this);
}

// FUNCTION: DK4HD 0x140260a60
uint32_t CTown::GetInvest(ETownDevelop eDevelop) const {
    return m_adwInvest[eDevelop];
}

// FUNCTION: DK4HD 0x140260a80
int CTown::GetInvestMinimum(ETownDevelop eDevelop) const {
    return MaxInt(1, GetDevelop(eDevelop) / 2);
}

// FUNCTION: DK4HD 0x140260ae0
ETradingItemKind GetShortageItemKind(ETownState eState) {
    switch (eState) {
    case (ETownState)5:
        return (ETradingItemKind)1;
    case (ETownState)6:
        return (ETradingItemKind)3;
    case (ETownState)7:
        return (ETradingItemKind)4;
    case (ETownState)8:
        return (ETradingItemKind)5;
    case (ETownState)9:
        return (ETradingItemKind)8;
    case (ETownState)10:
        return (ETradingItemKind)0x0F;
    case (ETownState)11:
        return (ETradingItemKind)0x11;
    default:
        return (ETradingItemKind)0x14;
    }
}

// FUNCTION: DK4HD 0x140260bb0
int GetFacilityFlag(const uint32_t* pdwFlags, int eBit) {
    return *pdwFlags & FacilityFlagBit(eBit);
}

// FUNCTION: DK4HD 0x140260c00
void* CTown::GetGuildPerson(int nArg) const {
    int ePerson = GetGuildPersonID(nArg);
    if (ePerson != 0xEC) {
        return GetPerson(ePerson);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140260c70
int CTown::GetGuildPersonID(int nArg) const {
    return GetPersonElement()->GetGrowthParamByMonth(GetCultureID(), nArg);
}

// FUNCTION: DK4HD 0x140260ce0
int CTown::GetMarketPrice(ETradingItemKind eKind) const {
    return PriceFromWord(m_awPriceRate[eKind]);
}

// FUNCTION: DK4HD 0x140260d30
void* CTown::GetWaitress() const {
    int ePerson = GetWaitressID();
    if (ePerson != 0xEC) {
        return GetPerson(ePerson);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140260d90
int CTown::GetWaitressID() const {
    if (IsFacilityOpen(6)) {
        return GetPersonElement()->GetGrowthParamRaw(GetCultureID(), 6);
    } else if (IsFacilityOpen(7)) {
        return GetPersonElement()->GetGrowthParamRaw(GetCultureID(), 7);
    } else {
        return GetPersonElement()->GetGrowthParamRaw(GetCultureID(), 0x0C);
    }
}

// FUNCTION: DK4HD 0x140260e90
const char* CTown::GetName() const {
    return GetFixTownName(GetID());
}

// FUNCTION: DK4HD 0x140260ee0
int CShipType::GetRequiredDevelop() const {
    return m_wRequiredDevelop;
}

// FUNCTION: DK4HD 0x140260f00
int CTown::GetGoodsDevThreshold(ESpecialProduct eSlot) const {
    return GetGoodsSpec(eSlot)->devThreshold;
}

// FUNCTION: DK4HD 0x140260f50
STownFashion* CTown::GetFirstFashion() {
    return &m_aFashion[0];
}

// FUNCTION: DK4HD 0x140260f80
CFleet* GetPlayerFleetUnknown() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140260fc0
int CTown::GetPlayerAvailShare() const {
    EForce ePlayerForce = (EForce)GetPlayerForceIdHelper();
    int nOtherShare = 0;
    for (int i = 0; i < 3; ++i) {
        if (m_aShare[i].force != INVALID_FORCE && m_aShare[i].force != ePlayerForce) {
            nOtherShare += ShareFromByte(m_aShare[i].share);
        }
    }
    return 100 - nOtherShare;
}

// FUNCTION: DK4HD 0x140261090
int CTown::GetPlayerShare() const {
    return GetShare((EForce)GetPlayerForceIdHelper());
}

// FUNCTION: DK4HD 0x1402610e0
uint32_t GetFlag32B(const uint32_t* pdwFlags, int eBit) {
    return *pdwFlags & FlagBit32B(eBit);
}

// FUNCTION: DK4HD 0x140261130
int CTown::GetFixBaseStock(ESpecialProduct eSlot) const {
    return GetGoodsSpec(eSlot)->baseStock;
}

// FUNCTION: DK4HD 0x140261180
int CTown::GetHomeBasePoint(EForce eForce) const {
    CForce* pForce = ::GetForce(eForce);
    if (pForce->GetHomeTownID() == GetID()) {
        return fn_1400f2a90(GetFleetElement(), eForce);
    }
    return 0;
}

// FUNCTION: DK4HD 0x140261210
int CTown::GetSightID() const {
    return SightFromByte(GetFixTown()->sight);
}

// FUNCTION: DK4HD 0x140261260
ETown GetRandomTown(ESeaArea eSeaArea) {
    ETown aeTown[NUM_TOWN];
    int nCount = GetTownElement()->GetSeaAreaTowns(aeTown, eSeaArea);
    if (nCount > 0) {
        return aeTown[GetCrtRandMod(nCount)];
    }
    return INVALID_TOWN;
}

// FUNCTION: DK4HD 0x140261330
int GetFlag8A(const uint8_t* pbyFlags, int eBit) {
    return *pbyFlags & FlagBit8A(eBit);
}

// FUNCTION: DK4HD 0x140261390
ESeaArea CTown::GetSeaArea() const {
    return (ESeaArea)Town_GetCultureSeaArea(GetCulture());
}

// FUNCTION: DK4HD 0x1402613e0
int CTownElement::GetSeaAreaTowns(ETown* aeTown, ESeaArea eSeaArea) {
    return FindTowns(aeTown, IsInSeaArea, &eSeaArea);
}

// FUNCTION: DK4HD 0x140261440
int CTown::GetShipTypes(EShipType* aeShipType, int nShipClass) const {
    ESeaArea eSeaArea = GetSeaArea();
    int nThreshold = (GetDevelop(TOWNDEVELOP_DEVELOP) + GetDevelop(TOWNDEVELOP_ARMAMENT) / 2) / 5
                     + fn_1400f5480(GetWorldData()) * 30;
    int nCount = 0;
    for (EShipType eShipType = SHIPTYPE_MIN; eShipType < NUM_SHIPTYPE; ++eShipType) {
        CShipType* pShipType = GetShipType(eShipType);
        if (pShipType != NULL) {
            if (fn_1400f8840(pShipType, (int)(eSeaArea))) {
                if (pShipType->GetRequiredDevelop() <= nThreshold) {
                    if (nShipClass == 4 || pShipType->GetGrade() == nShipClass) {
                        aeShipType[nCount] = (EShipType)(eShipType + 100);
                        ++nCount;
                    }
                }
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1402615e0
int CTown::GetShareForces(EForce* aeForce) const {
    int nCount = 0;
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        EForce eForce = ForceFromByte(m_aShare[eTownShare].force);
        if (eForce != INVALID_FORCE) {
            aeForce[nCount] = eForce;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1402616b0
int CTownElement::GetShareTowns(ETown* aeTown, ETown eExcludeTown, EForce eForce, ESeaArea eSeaArea) {
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        if (eTown != eExcludeTown && m_aTown[eTown].IsValid() &&
            (eSeaArea == SEAAREA_ALL || m_aTown[eTown].GetSeaArea() == eSeaArea) &&
            m_aTown[eTown].GetShare(eForce) > 0) {
            aeTown[nCount] = eTown;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140261820
int CTownElement::GetShareTownCount(EForce eForce, ESeaArea eSeaArea) {
    int nCount = 0;
    ETown aeSeaAreaTown[NUM_TOWN];
    int nTownCount = GetSeaAreaTowns(aeSeaAreaTown, eSeaArea);
    for (int i = 0; i < nTownCount; ++i) {
        CTown* pTown = GetTownAt(aeSeaAreaTown[i]);
        if (pTown->GetShare(eForce) > 0) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140261970
int CTownElement::GetFashionTowns(ETown* aeTown, ETown eExcludeTown, EForce eForce, ETradingItem eItem, ESeaArea eSeaArea) {
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = &m_aTown[eTown];
        if (eTown != eExcludeTown && pTown->IsValid() &&
            (eSeaArea == SEAAREA_ALL || pTown->GetSeaArea() == eSeaArea) &&
            pTown->GetShare(eForce) > 0 && pTown->GetFashionProgress(eItem) > 0) {
            aeTown[nCount] = eTown;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140261ac0
void CTown::ApplyStatePriceRate(uint32_t* pdwValue) const {
    switch (GetState()) {
    case TOWNSTATE_WAR:
        *pdwValue *= 2;
        break;
    case TOWNSTATE_BOOM:
        *pdwValue = *pdwValue * 12 / 10;
        break;
    case TOWNSTATE_BUST:
        *pdwValue = *pdwValue * 8 / 10;
        break;
    default:
        break;
    }
}

// FUNCTION: DK4HD 0x140261b80
int CTown::GetBaseStock(ESpecialProduct eSlot) const {
    int nBase = GetFixTown()->goodsSpec[eSlot].baseStock;
    return nBase * (GetDevelop(TOWNDEVELOP_DEVELOP) / 50 + 100) / 100;
}

// FUNCTION: DK4HD 0x140261c10
const FixTownGoodsSpec* CTown::GetGoodsSpec(ESpecialProduct eSlot) const {
    return &GetFixTown()->goodsSpec[eSlot];
}

// FUNCTION: DK4HD 0x140261c60
int CTown::GetSpecialProductRank(ESpecialProduct eSlot) const {
    if (IsSpecialProductAvailable(eSlot)) {
        int nDiff = GetDevelop(TOWNDEVELOP_DEVELOP) - GetGoodsDevThreshold(eSlot);
        if (nDiff >= 0) {
            CTradingItem* pItem = GetTradingItem(GetSpecialProductItem(eSlot, 1));
            if (pItem->GetDevInterval() > 0) {
                return Clamp<int>(1, 6 - nDiff / pItem->GetDevInterval(), 5);
            } else {
                return 5;
            }
        }
    }
    return 6;
}

// FUNCTION: DK4HD 0x140261d80
ESpecialProduct CTown::FindSpecialProduct(ETradingItem eItem) const {
    if (eItem != INVALID_TRADINGITEM) {
        for (ESpecialProduct eSpecialProduct = SPECIALPRODUCT_MIN; eSpecialProduct < NUM_SPECIALPRODUCT; ++eSpecialProduct) {
            if (GetSpecialProductItem(eSpecialProduct, 1) == eItem) {
                return eSpecialProduct;
            }
        }
    }
    return INVALID_SPECIALPRODUCT;
}

// FUNCTION: DK4HD 0x140261e30
ETradingItem CTown::GetSpecialProductItem(ESpecialProduct eSlot, int bCheckAvailable) const {
    if (!bCheckAvailable || IsSpecialProductAvailable(eSlot)) {
        return TradingItemFromWord(GetGoodsSpec(eSlot)->goods);
    }
    return INVALID_TRADINGITEM;
}

// FUNCTION: DK4HD 0x140261eb0
int CTown::GetBought(ESpecialProduct eSlot) const {
    return StockFromByte(m_aMarket[eSlot].bought);
}

// FUNCTION: DK4HD 0x140261f10
int CTown::GetMarketSlotPrice(ESpecialProduct eSlot) const {
    return TradingPriceFromWord(m_aMarket[eSlot].price);
}

// FUNCTION: DK4HD 0x140261f70
int CTown::GetPurchaseQuota(ESpecialProduct eSlot, EForce eForce) const {
    int nStock = GetStock(eSlot);
    int nFixBase = GetFixBaseStock(eSlot);
    int nQuota = nFixBase * GetShare(eForce) / 100;
    if (eForce == (EForce)GetPlayerForceIdHelper()) {
        int nAvail = DeckMinInt(nStock, nQuota - GetBought(eSlot));
        return MaxInt(0, nAvail);
    } else {
        int nAvail = DeckMinInt(nStock, nStock - nFixBase * GetPlayerAvailShare() / 100 + GetBought(eSlot));
        int nCap = DeckMinInt(nAvail, nQuota);
        return MaxInt(0, nCap);
    }
}

// FUNCTION: DK4HD 0x1402620e0
int CTown::GetBuyPrice(ESpecialProduct eSlot) const {
    return CalcPrice(GetMarketSlotPrice(eSlot), GetSpecialProductItem(eSlot, 1), GetSpecialProductRank(eSlot));
}

// FUNCTION: DK4HD 0x140262180
int FixTownMarketSlot::GetFlag(int nBit) const {
    return flags & SpecialProductFlagBit(nBit);
}

// FUNCTION: DK4HD 0x1402621e0
int CTown::GetStock(ESpecialProduct eSlot) const {
    return StockFromByte(m_aMarket[eSlot].stock);
}

// FUNCTION: DK4HD 0x140262240
int CTownElement::GetSellItemTowns(ETown* aeTown, ETown eExcludeTown, EForce eForce, ETradingItem eItem, ESeaArea eSeaArea) {
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = &m_aTown[eTown];
        if (eTown != eExcludeTown && pTown->IsValid() &&
            (eSeaArea == SEAAREA_ALL || pTown->GetSeaArea() == eSeaArea) &&
            pTown->GetShare(eForce) > 0) {
            ESpecialProduct eSlot = pTown->FindSpecialProduct(eItem);
            if (eSlot != INVALID_SPECIALPRODUCT && pTown->GetPurchaseQuota(eSlot, eForce) > 0) {
                aeTown[nCount] = eTown;
                ++nCount;
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1402623d0
FixTownMarketSlot* CTown::GetMarketSlot(ESpecialProduct eSlot) {
    return &m_aMarket[eSlot];
}

// FUNCTION: DK4HD 0x140262400
int CTownElement::FindTowns(ETown* aeTown, TownPredicateFn pfnPred, const void* pUserData) {
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        if (GetTownAt(eTown)->IsValid() && pfnPred(GetTownAt(eTown), pUserData)) {
            aeTown[nCount] = eTown;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140262510
const char* GetTownDevelopName(ETownDevelop eDevelop) {
    switch (eDevelop) {
    case TOWNDEVELOP_DEVELOP:
        return "\x94\xad\x93W\x93x";
    case TOWNDEVELOP_ARMAMENT:
        return "\x95\x90\x91\x95\x93x";
    default:
        return "";
    }
}

// FUNCTION: DK4HD 0x140262580
int CTown::GetDevelop(ETownDevelop eDevelop) const {
    return TownDevelopFromWord(m_awDevelop[eDevelop]);
}

// FUNCTION: DK4HD 0x1402625d0
static int GetTownFlag(const uint16_t* pwFlags, int eBit) {
    return *pwFlags & TownFlagBit(eBit);
}

// FUNCTION: DK4HD 0x140262630
ETownFashion CTown::FindFashion(ETradingItem eItem) const {
    for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
        if (m_aFashion[eTownFashion].goods == eItem) {
            return eTownFashion;
        }
    }
    return INVALID_TOWNFASHION;
}

// FUNCTION: DK4HD 0x1402626d0
ETown CTownElement::GetID(const CTown* pTown) const {
    ETown eID = (ETown)(pTown - m_aTown);
    return eID;
}

// FUNCTION: DK4HD 0x140262730
int CTown::IsCapital() const {
    return GetFixTown()->isCapital ? 1 : 0;
}

// FUNCTION: DK4HD 0x140262790
const char* CTown::GetKindName() const {
    switch (IsCapital()) {
    case 0:
        return "\x8d`";
    case 1:
        return "\x93s\x8es";
    default:
        return "";
    }
}

// FUNCTION: DK4HD 0x140262810
void* CTown::GetFacilityPerson(int nFacility) const {
    int ePerson = GetFacilityPersonID(nFacility);
    if (ePerson != 0xEC) {
        return GetPerson(ePerson);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140262880
int CTown::GetFacilityPersonID(int nFacility) const {
    return GetPersonElement()->GetGrowthParamRaw(GetCultureID(), nFacility);
}

// FUNCTION: DK4HD 0x1402628f0
CTown* CTownElement::GetTownAt(ETown eTown) {
    return &m_aTown[eTown];
}

// FUNCTION: DK4HD 0x140262920
FixTownShare* CTown::GetShareSlot(int nIndex) {
    if (nIndex >= 0 && nIndex < 3 && m_aShare[nIndex].GetForce() != INVALID_FORCE) {
        return &m_aShare[nIndex];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1402629a0
int CTown::GetShare(EForce eForce) const {
    for (int i = 0; i < 3; ++i) {
        if (m_aShare[i].force == eForce) {
            return ShareFromByte(m_aShare[i].share);
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140262a40
ETownState CTown::GetState() const {
    return TownStateFromByte(m_byState);
}

// FUNCTION: DK4HD 0x140262a90
const char* CTown::GetStateName() const {
    ETownState eState = GetState();
    if (eState >= 0 && eState < 0x0D) {
        return g_apszTownStateName[eState];
    }
    return "\x92\xca\x8f\xed";
}

// FUNCTION: DK4HD 0x140262b00
int CTown::GetStateCount() const {
    return m_byStateCount;
}

// FUNCTION: DK4HD 0x140262b20
int CTown::CalcPrice(int nBasePrice, ETradingItem eItem, int nRank) const {
    ETradingItemKind eKind = GetTradingItem(eItem)->GetKind();
    uint32_t dwFashionRate = 100;
    int nFashion = GetFashionProgress(eItem);
    if (nFashion >= 21) {
        if (nFashion <= 100) {
            dwFashionRate = nFashion + 100;
        } else if (nFashion < 200) {
            dwFashionRate = 200 - nFashion + 100;
        }
    }
    uint32_t dwRankRate;
    switch (nRank) {
    case 1:
        dwRankRate = (eItem == GetTradingItemSeasonFactor()) ? 200 : 150;
        break;
    case 2:
        dwRankRate = 130;
        break;
    case 3:
        dwRankRate = 120;
        break;
    case 4:
        dwRankRate = 110;
        break;
    default:
        dwRankRate = 100;
        break;
    }
    uint32_t dwMarketPrice = GetMarketPrice(eKind);
    uint32_t dwPrice = (uint32_t)nBasePrice * dwRankRate * dwMarketPrice / 100 * dwFashionRate / 10000;
    return Town_ClampU32(1, dwPrice, 999999);
}

// FUNCTION: DK4HD 0x140262cd0
int CTown::GetSellPrice(ETradingItem eItem, int nRank) const {
    CTradingItem* pItem = GetTradingItem(eItem);
    ESpecialProduct eSlot = FindSpecialProduct(eItem);
    if (eSlot != INVALID_SPECIALPRODUCT) {
        return CalcPrice(GetMarketSlotPrice(eSlot), eItem, nRank);
    } else {
        return CalcPrice(((const CTradingItem*)pItem)->GetBasePrice(), eItem, nRank);
    }
}

// FUNCTION: DK4HD 0x140262da0
int CTown::GetRegionalSellPrice(ETradingItem eItem, int nRank) const {
    return CalcPrice(Town_GetCulturePrice(GetCulture(), eItem), eItem, nRank);
}

// FUNCTION: DK4HD 0x140262e10
int GetFlag8B(const uint8_t* pbyFlags, int eBit) {
    return *pbyFlags & FlagBit8B(eBit);
}

// FUNCTION: DK4HD 0x140262e70
uint32_t CTown::GetOtherShareForces(EForce eForce, EForce* aeForce, int bEnemyOnly) const {
    int bHasSelf = 0;
    EForce aeSharedForce[3];
    int nCount = 0;
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        EForce eCurForce = ForceFromByte(m_aShare[eTownShare].force);
        if (eCurForce != INVALID_FORCE) {
            if (eCurForce == eForce) {
                bHasSelf = 1;
            } else if (!bEnemyOnly || ::GetForce(eForce)->GetRelation(eCurForce) == 2) {
                aeSharedForce[nCount] = eCurForce;
                ++nCount;
            }
        }
    }
    if (bHasSelf) {
        for (int i = 0; i < nCount; ++i) {
            aeForce[i] = aeSharedForce[i];
        }
        return nCount;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140263030
void CTown::SubMarketPrice(ETradingItemKind eKind, int nDelta) {
    int nMarketPrice = MaxInt(25, m_awPriceRate[eKind] - nDelta);
    m_awPriceRate[eKind] = PriceToWord(nMarketPrice);
}

// FUNCTION: DK4HD 0x1402630d0
void CTown::AddMarketPrice(ETradingItemKind eKind, int nDelta) {
    int nMarketPrice = DeckMinInt(m_awPriceRate[eKind] + nDelta, 500);
    m_awPriceRate[eKind] = PriceToWord(nMarketPrice);
}

// FUNCTION: DK4HD 0x140263170
void CTown::UpdateDevelopFacilities() {
    const int nMax = 6;
    int nScenario = g_Dk4Game.IsSpecialScenario() ? 2 : g_Dk4Game.GetScenario();
    const SDevelopFacilityData* pData = g_aDevelopFacilityData[nScenario];
    for (int i = 0; i < nMax; ++i) {
        if (pData->nDevelop <= GetDevelop(TOWNDEVELOP_DEVELOP) &&
            pData->nArmament <= GetDevelop(TOWNDEVELOP_ARMAMENT)) {
            SetFacility(pData->nFacility, 1);
        } else {
            break;
        }
        ++pData;
    }
}

// FUNCTION: DK4HD 0x1402632a0
static EForce& operator++(EForce& e) {
    e = (EForce)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1402632d0
static EShipType& operator++(EShipType& e) {
    e = (EShipType)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140263300
static ESpecialProduct& operator++(ESpecialProduct& e) {
    e = (ESpecialProduct)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140263330
static ETown& operator++(ETown& e) {
    e = (ETown)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140263360
static ETownDevelop& operator++(ETownDevelop& e) {
    e = (ETownDevelop)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140263390
static ETownFashion& operator++(ETownFashion& e) {
    e = (ETownFashion)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1402633c0
static ETownShare& operator++(ETownShare& e) {
    e = (ETownShare)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1402633f0
static ETradingItem& operator++(ETradingItem& e) {
    e = (ETradingItem)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140263420
static ETradingItemKind& operator++(ETradingItemKind& e) {
    e = (ETradingItemKind)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140263450
uint32_t CTown::IncreaseShare(EForce eForce, int nDelta, int bIgnoreWar, int bUseProtect) {
    if (!g_Event.IsRunning() && IsHomeTown() && eForce != (EForce)GetPlayerForceIdHelper()) {
        return 0;
    }
    if (nDelta <= 0) {
        return 0;
    }
    CForce* pForce = ::GetForce(eForce);
    int nSelfSlot = -1;
    int nSlotCount = 1;
    int nSelfShare = 0;
    int nStealableCount = 0;
    int nStealableTotal = 0;
    int nEmptySlot = -1;
    int nTotalShare = 0;
    int anProtectShare[3];
    for (int i = 0; i < 3; ++i) {
        anProtectShare[i] = 0;
        EForce eCurForce = ForceFromByte(m_aShare[i].force);
        if (eCurForce != INVALID_FORCE) {
            int nCurShare = ShareFromByte(m_aShare[i].share);
            if (eCurForce == eForce) {
                nSelfSlot = i;
                nSelfShare = nCurShare;
            } else {
                if (bIgnoreWar || pForce->IsAtWar(eCurForce)) {
                    ++nStealableCount;
                    if (bUseProtect) {
                        anProtectShare[i] = GetHomeBasePoint(eCurForce);
                    }
                    nStealableTotal += MaxInt(0, nCurShare - anProtectShare[i]);
                }
                ++nSlotCount;
            }
            nTotalShare += nCurShare;
        } else if (nEmptySlot == -1) {
            nEmptySlot = i;
        }
    }
    nDelta = DeckMinInt(nDelta, 100 - nSelfShare);
    if (nDelta <= 0) {
        return 0;
    }
    if (nSlotCount <= 1) {
        m_aShare[0].force = ForceToByte(eForce);
        m_aShare[0].share = ShareToByte(nSelfShare + nDelta);
        return 1;
    } else {
        if (nEmptySlot != -1 || nSelfSlot != -1) {
            if (nSelfSlot == -1) {
                nSelfSlot = nEmptySlot;
            }
            m_aShare[nSelfSlot].force = ForceToByte(eForce);
            int nFreeShare = 100 - nTotalShare;
            if (nDelta <= nFreeShare) {
                m_aShare[nSelfSlot].share = ShareToByte(nSelfShare + nDelta);
            } else if (nStealableCount <= 0) {
                m_aShare[nSelfSlot].share = ShareToByte(nSelfShare + nFreeShare);
            } else {
                int nNeedSteal = DeckMinInt(nDelta - nFreeShare, nStealableTotal);
                int nPerForce = nNeedSteal / nStealableCount;
                int nRem = nNeedSteal % nStealableCount;
                int nCarry = 0;
                int nRemSlot = -1;
                for (int i = 2; i >= 0; --i) {
                    EForce eCurForce = ForceFromByte(m_aShare[i].force);
                    if (eCurForce != INVALID_FORCE && eCurForce != eForce &&
                        (bIgnoreWar || pForce->IsAtWar(eCurForce))) {
                        int nShareAmount = ShareFromByte(m_aShare[i].share);
                        int nProtect = anProtectShare[i];
                        if (nPerForce + nProtect <= nShareAmount) {
                            nShareAmount -= nPerForce;
                            if (nProtect < nShareAmount) {
                                int nExtra = DeckMinInt(nShareAmount - nProtect, nCarry);
                                nShareAmount -= nExtra;
                                nCarry -= nExtra;
                            }
                        } else {
                            if (nProtect < nShareAmount) {
                                nCarry += nPerForce - (nShareAmount - nProtect);
                                nShareAmount = nProtect;
                            } else {
                                nCarry += nPerForce;
                            }
                        }
                        if (nRem > 0 && nProtect < nShareAmount) {
                            nRemSlot = i;
                        }
                        if (nShareAmount > 0) {
                            m_aShare[i].share = ShareToByte(nShareAmount);
                        } else {
                            m_aShare[i].force = INVALID_FORCE;
                        }
                    }
                }
                if (nRem > 0 && nRemSlot != -1) {
                    int nShareAmount = m_aShare[nRemSlot].share;
                    nShareAmount -= nRem;
                    if (nShareAmount > 0) {
                        m_aShare[nRemSlot].share = ShareToByte(nShareAmount);
                    } else {
                        m_aShare[nRemSlot].force = INVALID_FORCE;
                    }
                }
                m_aShare[nSelfSlot].share = ShareToByte(nSelfShare + nFreeShare + nNeedSteal);
            }
            SortShares();
            return 1;
        } else {
            return 0;
        }
    }
}

// FUNCTION: DK4HD 0x140263d60
uint32_t CTown::OnSellFashionItems(EForce eForce, const int* anFashionLots, int nTotalLots) {
    ETradingItem eMaxItem = INVALID_TRADINGITEM;
    int nMaxLots = 0;
    int nFashionSum = 0;
    for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
        if (anFashionLots[eTownFashion] > 0) {
            nFashionSum += anFashionLots[eTownFashion];
            if (nMaxLots < anFashionLots[eTownFashion]) {
                nMaxLots = anFashionLots[eTownFashion];
                eMaxItem = GetFashion(eTownFashion)->GetGoods();
            }
            AdvanceFashionByLots(eTownFashion, anFashionLots[eTownFashion]);
        }
    }
    if (nFashionSum > 0) {
        SellLargeAmount(eForce, eMaxItem, nFashionSum, nTotalLots);
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140263f00
void CTown::AdjustMarketPricesBuy(ETradingItemKind eKind, uint32_t dwLots, uint32_t dwPrice) {
    uint32_t dwTotalPrice = 0;
    int nCount = 0;
    for (ETradingItem eTradingItem = TRADINGITEM_MIN; eTradingItem < NUM_TRADINGITEM; ++eTradingItem) {
        CTradingItem* pItem = GetTradingItem(eTradingItem);
        if (pItem->GetKind() == eKind && ((const CTradingItem*)pItem)->IsOnMarket()) {
            dwTotalPrice += GetSellPrice(eTradingItem, 4);
            ++nCount;
        }
    }
    if (nCount > 0) {
        dwTotalPrice /= (uint32_t)nCount;
        if (dwTotalPrice > 0) {
            int nDelta = (int)(dwPrice * dwLots / dwTotalPrice);
            nDelta = Clamp<int>(1, nDelta, 13);
            AddMarketPrice(eKind, nDelta);
        }
    }
}

// FUNCTION: DK4HD 0x140264070
void CTown::AdjustMarketPricesSell(ETradingItemKind eKind, uint32_t dwLots, uint32_t dwPrice) {
    uint32_t dwTotalPrice = 0;
    int nCount = 0;
    for (ETradingItem eTradingItem = TRADINGITEM_MIN; eTradingItem < NUM_TRADINGITEM; ++eTradingItem) {
        CTradingItem* pItem = GetTradingItem(eTradingItem);
        if (pItem->GetKind() == eKind && ((const CTradingItem*)pItem)->IsOnMarket()) {
            dwTotalPrice += GetRegionalSellPrice(eTradingItem, 4);
            ++nCount;
        }
    }
    if (nCount > 0) {
        dwTotalPrice /= (uint32_t)nCount;
        if (dwTotalPrice > 0) {
            int nDelta = (int)(dwPrice * dwLots / dwTotalPrice);
            nDelta = Clamp<int>(1, nDelta, 13);
            SubMarketPrice(eKind, nDelta);
        }
    }
}

// FUNCTION: DK4HD 0x1402641e0
void CTownElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < NUM_TOWN; ++i) {
        m_aTown[i].Init(pInfo);
    }
    m_Adman.Init(pInfo);
}

// FUNCTION: DK4HD 0x1402642b0
int SCalendar::IsEvery10Days() const {
    return (m_dwTotalTicks % 0x1E0 == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140264320
int SCalendar::IsEvery2Days() const {
    return (m_dwTotalTicks % 0x60 == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140264390
static int IsConnectableTown(ETown eTown) {
    (void)eTown;
    return 1;
}

// FUNCTION: DK4HD 0x1402643a0
int CTown::IsExists() const {
    return (GetTownFlag(&m_wFlags, 0) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140264410
int CTown::IsAtPos(const SPoint* pPos) const {
    return (GetDistanceRank(*(const SPoint2D*)&GetHarbourPos(), *(const SPoint2D*)pPos, NULL) <= 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1402644b0
int IsScenarioHomeTown(ETown eTown, int nScenario) {
    switch (nScenario) {
    case 0:
        return (eTown == (ETown)0x56) ? 1 : 0;
    case 1:
        return (eTown == (ETown)0x57) ? 1 : 0;
    case 2:
        return (eTown == (ETown)0x58) ? 1 : 0;
    case 3:
        return (eTown == (ETown)0x59) ? 1 : 0;
    case 6:
        switch (eTown) {
        case (ETown)0x59:
        case (ETown)0x5A:
        case (ETown)0x5C:
        case (ETown)0x5E:
        case (ETown)0x5F:
        case (ETown)0x60:
            return 1;
        }
        break;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140264600
int CTown::IsHomeTown() const {
    return IsScenarioHomeTown(GetID(), g_Dk4Game.GetScenario());
}

// FUNCTION: DK4HD 0x140264660
int CTown::IsDiscovered() const {
    return (GetTownFlag(&m_wFlags, 1) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1402646d0
int CTown::IsFacilityOpen(int eFacility) const {
    return (GetFacilityFlag(&m_dwFacilities, eFacility) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140264740
uint32_t CTown::IsFriendlyToForce(EForce eForce) const {
    CForce* pForce = ::GetForce(eForce);
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        EForce eCurForce = ForceFromByte(m_aShare[eTownShare].force);
        if (eCurForce != INVALID_FORCE) {
            CForce* pCurForce = ::GetForce(eCurForce);
            if (eCurForce == eForce || pForce->GetRelation(eCurForce) == 1 ||
                pForce->GetOverlord() == eCurForce || pCurForce->GetOverlord() == eForce) {
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140264860
int CTown::IsHostile() const {
    return (GetTownFlag(&m_wFlags, 2) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1402648d0
int CEvent::IsRunning() const {
    return m_bRunning;
}

// FUNCTION: DK4HD 0x1402648f0
uint32_t CTown::HasShareOnlyForce(EForce eTarget, EForce eExclude) const {
    uint32_t bFound = 0;
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        EForce eCurForce = ForceFromByte(m_aShare[eTownShare].force);
        if (eCurForce != INVALID_FORCE) {
            if (eCurForce == eExclude) {
                return 0;
            }
            if (eCurForce == eTarget) {
                bFound = 1;
            }
        }
    }
    return bFound;
}

// FUNCTION: DK4HD 0x1402649d0
int CTown::SellsItem(ETradingItem eItem) const {
    return (FindSpecialProduct(eItem) != INVALID_SPECIALPRODUCT) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140264a40
int CTown::IsSpecialProductAvailable(ESpecialProduct eSlot) const {
    const FixTownGoodsSpec* pSpec = GetGoodsSpec(eSlot);
    ETradingItem eItem = TradingItemFromWord(pSpec->goods);
    if (eItem != INVALID_TRADINGITEM && ((const CTradingItem*)GetTradingItem(eItem))->IsOnMarket() &&
        pSpec->devThreshold <= m_awDevelop[0] && !m_aMarket[eSlot].GetFlag(0)) {
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140264b20
int CTown::IsSpecialProductLocked(ESpecialProduct eSlot) const {
    return (m_aMarket[eSlot].GetFlag(0) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140264ba0
uint32_t CTown::IsHostileToAnyHolder(EForce eForce) const {
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        EForce eCurForce = ForceFromByte(m_aShare[eTownShare].force);
        if (eCurForce != INVALID_FORCE && eCurForce != eForce) {
            if (::GetForce(eForce)->GetRelation(eCurForce) == 2) {
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140264c80
int CTown::Load(CSaveDataFile* pFile) {
    pFile->Read(&m_wFlags, 0);
    pFile->ReadDword(&m_dwFacilities, 0);
    for (int i = 0; i < 2; ++i) {
        pFile->Read(&m_awDevelop[i], 0);
        pFile->ReadDword(&m_adwInvest[i], 0);
    }
    for (int i = 0; i < 3; ++i) {
        pFile->ReadByte(&m_aShare[i].force, 0);
        pFile->ReadByte(&m_aShare[i].share, 0);
    }
    for (int i = 0; i < 5; ++i) {
        pFile->ReadByte(&m_aMarket[i].flags, 0);
        pFile->Read(&m_aMarket[i].price, 0);
        pFile->ReadByte(&m_aMarket[i].stock, 0);
        pFile->ReadByte(&m_aMarket[i].bought, 0);
    }
    for (int i = 0; i < 19; ++i) {
        pFile->Read(&m_awPriceRate[i], 0);
    }
    for (int i = 0; i < 2; ++i) {
        pFile->ReadByte(&m_aFashion[i].goods, 0);
        pFile->ReadByte(&m_aFashion[i].progress, 0);
    }
    pFile->ReadByte(&m_byState, 0);
    pFile->ReadByte(&m_byStateCount, 0);
    g_OldMap.Load(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x140264fd0
int CTownElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_TOWN; ++i) {
        m_aTown[i].Load(pFile);
    }
    m_Adman.Load(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x1402650a0
static uint32_t FacilityFlagBit(int eBit) {
    return 1U << eBit;
}

// FUNCTION: DK4HD 0x1402650f0
static uint16_t PriceToWord(const int& val) {
    return (uint16_t)val;
}

// FUNCTION: DK4HD 0x140265110
static int PriceFromWord(const uint16_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x140265130
static uint32_t FlagBit32B(int eBit) {
    return 1U << eBit;
}

// FUNCTION: DK4HD 0x140265180
static int SightFromByte(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x1402651a0
void CTown::ResetAllFashions() {
    for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
        ((SFashionSlot*)&(m_aFashion[eTownFashion]))->Reset();
    }
}

// FUNCTION: DK4HD 0x140265220
void CTown::ResetFashionItem(ETradingItem eItem) {
    for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
        if (m_aFashion[eTownFashion].GetGoods() == eItem) {
            ((SFashionSlot*)&(m_aFashion[eTownFashion]))->Reset();
        }
    }
}

// FUNCTION: DK4HD 0x1402652d0
void CTown::ResetState() {
    m_byState = TOWNSTATE_NORMAL;
    m_byStateCount = 0;
}

// FUNCTION: DK4HD 0x1402652f0
static int CheckPercent(int nPercent) {  // Town.obj's own copy (Gun.cpp's is 0x140126db0)
    return (GetCrtRandMod(100) < nPercent) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140265350
int CTown::Save(CSaveDataFile* pFile) const {
    pFile->Write(&m_wFlags, 0);
    pFile->WriteDword(&m_dwFacilities, 0);
    for (int i = 0; i < 2; ++i) {
        pFile->Write(&m_awDevelop[i], 0);
        pFile->WriteDword(&m_adwInvest[i], 0);
    }
    for (int i = 0; i < 3; ++i) {
        pFile->WriteByte(&m_aShare[i].force, 0);
        pFile->WriteByte(&m_aShare[i].share, 0);
    }
    for (int i = 0; i < 5; ++i) {
        pFile->WriteByte(&m_aMarket[i].flags, 0);
        pFile->Write(&m_aMarket[i].price, 0);
        pFile->WriteByte(&m_aMarket[i].stock, 0);
        pFile->WriteByte(&m_aMarket[i].bought, 0);
    }
    for (int i = 0; i < 19; ++i) {
        pFile->Write(&m_awPriceRate[i], 0);
    }
    for (int i = 0; i < 2; ++i) {
        pFile->WriteByte(&m_aFashion[i].goods, 0);
        pFile->WriteByte(&m_aFashion[i].progress, 0);
    }
    pFile->WriteByte(&m_byState, 0);
    pFile->WriteByte(&m_byStateCount, 0);
    g_OldMap.Save(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x1402656a0
int CTownElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_TOWN; ++i) {
        m_aTown[i].Save(pFile);
    }
    m_Adman.Save(pFile);
    return 1;
}

// FUNCTION: DK4HD 0x140265770
int SeaAreaFromByte(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x140265790
static uint8_t FlagBit8A(int eBit) {
    return (uint8_t)(1 << eBit);
}

// FUNCTION: DK4HD 0x1402657e0
void CTown::SetExists(int bFlag) {
    SetTownFlag(&m_wFlags, 0, bFlag);
}

// FUNCTION: DK4HD 0x140265830
void CTradingItem::SetOnMarket() {
    SetFlag8B(&m_byFlags, 0, 1);
}

// FUNCTION: DK4HD 0x140265880
void CTown::SetDiscovered(int bFlag) {
    SetTownFlag(&m_wFlags, 1, bFlag);
}

// FUNCTION: DK4HD 0x1402658e0
void CTown::SetFacility(int eFacility, int bFlag) {
    SetFacilityFlag(&m_dwFacilities, eFacility, bFlag);
}

// FUNCTION: DK4HD 0x140265940
static void SetFacilityFlag(uint32_t* pdwFlags, int eBit, int bFlag) {
    if (bFlag) {
        *pdwFlags |= FacilityFlagBit(eBit);
    } else {
        *pdwFlags &= ~FacilityFlagBit(eBit);
    }
}

// FUNCTION: DK4HD 0x1402659d0
void CTown::SetMarketPrice(ETradingItemKind eKind, int nPrice) {
    m_awPriceRate[eKind] = PriceToWord(nPrice);
}

// FUNCTION: DK4HD 0x140265a30
void CTown::SetHostile(int bFlag) {
    SetTownFlag(&m_wFlags, 2, bFlag);
}

// FUNCTION: DK4HD 0x140265a90
void CTown::UnlockSpecialProduct(ESpecialProduct eSlot) {
    m_aMarket[eSlot].SetFlag(0, 0);
}

// FUNCTION: DK4HD 0x140265af0
void CTown::SetBought(ESpecialProduct eSlot, int nBought) {
    m_aMarket[eSlot].bought = StockToByte(nBought);
}

// FUNCTION: DK4HD 0x140265b50
void CTown::SetMarketSlotPrice(ESpecialProduct eSlot, int nPrice) {
    m_aMarket[eSlot].price = TradingPriceToWord(nPrice);
}

// FUNCTION: DK4HD 0x140265bb0
void FixTownMarketSlot::SetFlag(int nBit, int bFlag) {
    if (bFlag) {
        flags |= SpecialProductFlagBit(nBit);
    } else {
        flags &= ~SpecialProductFlagBit(nBit);
    }
}

// FUNCTION: DK4HD 0x140265c50
void CTown::SetStock(ESpecialProduct eSlot, int nStock) {
    m_aMarket[eSlot].stock = StockToByte(nStock);
}

// FUNCTION: DK4HD 0x140265cb0
static void SetTownFlag(uint16_t* pwFlags, int eBit, int bFlag) {
    if (bFlag) {
        *pwFlags |= TownFlagBit(eBit);
    } else {
        *pwFlags &= ~TownFlagBit(eBit);
    }
}

// FUNCTION: DK4HD 0x140265d50
void CAdman::SetTown(ETown eTown) {
    m_byTown = TownToByte(eTown);
}

// FUNCTION: DK4HD 0x140265da0
void CTown::SetState(ETownState eState, int nCount) {
    m_byState = TownStateToByte(eState);
    m_byStateCount = (uint8_t)nCount;
    if (eState != TOWNSTATE_NORMAL) {
        ResetAllFashions();
    }
}

// FUNCTION: DK4HD 0x140265e20
void CAdman::SetTradingItem(ETradingItem eItem) {
    m_byGoods = TradingItemToByte(eItem);
}

// FUNCTION: DK4HD 0x140265e70
static void SetFlag8B(uint8_t* pbyFlags, int eBit, int bFlag) {
    if (bFlag) {
        *pbyFlags |= FlagBit8B(eBit);
    } else {
        *pbyFlags &= ~FlagBit8B(eBit);
    }
}

// FUNCTION: DK4HD 0x140265f10
static uint8_t ShareToByte(const int& val) {
    return (uint8_t)val;
}

// FUNCTION: DK4HD 0x140265f30
static int ShareFromByte(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x140265f50
int ShipTypeFromByte(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x140265f70
int CTown::SellLargeAmount(EForce eForce, ETradingItem eItem, int nFashionLots, int nTotalLots) {
    int nShareGain = 0;
    int nCurShare = GetShare(eForce);
    if (nCurShare < 80 && nTotalLots / 2 <= nFashionLots) {
        nShareGain = 2;
    }
    if (nShareGain > 0) {
        int nPlayerShareBefore = GetPlayerShare();
        ChangeShare(eForce, nShareGain, 1, 0);
        if (IsDiscovered() && ::GetForce(eForce)->IsKnown() > 0) {
            CTradingItem* pItem = GetTradingItem(eItem);
            CForce* pForce = ::GetForce(eForce);
            ShowNarrationMessageId(0x66, GetName(), pForce->GetName(), pItem->GetName());
            if (nPlayerShareBefore > 0 && GetPlayerShare() < nPlayerShareBefore) {
                g_Sound.PlaySe(2, 2, 1, 0.0f);
                ShowNarrationMessageId(0x67, GetPlayerForce()->GetName());
            }
        }
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1402661f0
void CTown::SortShares() {
    for (int i = 0; i < 2; ++i) {
        for (int j = i; j < 3; ++j) {
            int nShareI = (m_aShare[i].force != INVALID_FORCE) ? m_aShare[i].share : 0;
            int nShareJ = (m_aShare[j].force != INVALID_FORCE) ? m_aShare[j].share : 0;
            if (nShareI < nShareJ) {
                FixTownShare sTmp = m_aShare[i];
                m_aShare[i] = m_aShare[j];
                m_aShare[j] = sTmp;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140266380
static uint8_t SpecialProductFlagBit(int eBit) {
    return (uint8_t)(1 << eBit);
}

// FUNCTION: DK4HD 0x1402663d0
static uint8_t StockToByte(const int& val) {
    return (uint8_t)val;
}

// FUNCTION: DK4HD 0x1402663f0
static int StockFromByte(const uint8_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x140266410
void STownFashion::SetInitial(ETradingItem eItem) {
    goods = TradingItemToByte(eItem);
    progress = 0x14;
}

// FUNCTION: DK4HD 0x140266470
void CTown::SetFashionInitial(ETradingItem eItem) {
    m_aFashion[0].SetInitial(eItem);
}

// FUNCTION: DK4HD 0x1402664d0
void STownFashion::Set(ETradingItem eItem, int nProgress) {
    goods = TradingItemToByte(eItem);
    progress = AgeToByte(nProgress);
}

// FUNCTION: DK4HD 0x140266540
void CTown::SetFashionSecond(ETradingItem eItem, int nProgress) {
    m_aFashion[1].Set(eItem, nProgress);
}

// FUNCTION: DK4HD 0x1402665b0
void CTown::SetFashionSlot(ETownFashion eSlot, ETradingItem eItem, int nProgress) {
    if (eSlot >= TOWNFASHION_MIN && eSlot < NUM_TOWNFASHION) {
        m_aFashion[eSlot].Set(eItem, nProgress);
    }
}

// FUNCTION: DK4HD 0x140266630
void CTown::SetFashionFirst(ETradingItem eItem, int nProgress) {
    m_aFashion[0].Set(eItem, nProgress);
}

// FUNCTION: DK4HD 0x1402666a0
void CTown::SubStock(ESpecialProduct eSlot, int nDelta) {
    int nStock = StockFromByte(m_aMarket[eSlot].stock);
    m_aMarket[eSlot].stock = StockToByte(MaxInt(0, nStock - nDelta));
}

// FUNCTION: DK4HD 0x140266750
ETown TownFromByte(const uint8_t& val) {
    return (ETown)val;
}

// FUNCTION: DK4HD 0x140266770
static uint8_t TownToByte(const ETown& val) {
    return (uint8_t)val;
}

// FUNCTION: DK4HD 0x140266790
static uint16_t TownDevelopToWord(const int& val) {
    return (uint16_t)val;
}

// FUNCTION: DK4HD 0x1402667b0
static int TownDevelopFromWord(const uint16_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x1402667d0
static uint16_t TownFlagBit(int eBit) {
    return (uint16_t)(1 << eBit);
}

// FUNCTION: DK4HD 0x140266820
static ETownState TownStateFromByte(const uint8_t& val) {
    return (ETownState)val;
}

// FUNCTION: DK4HD 0x140266840
static uint8_t TownStateToByte(const ETownState& val) {
    return (uint8_t)val;
}

// FUNCTION: DK4HD 0x140266860
static ETradingItem TradingItemFromWord(const uint16_t& val) {
    return (ETradingItem)(uint8_t)val;
}

// FUNCTION: DK4HD 0x140266880
static uint8_t TradingItemToByte(const ETradingItem& val) {
    return (uint8_t)val;
}

// FUNCTION: DK4HD 0x1402668a0
static uint16_t TradingPriceToWord(const int& val) {
    return (uint16_t)val;
}

// FUNCTION: DK4HD 0x1402668c0
static int TradingPriceFromWord(const uint16_t& val) {
    return val;
}

// FUNCTION: DK4HD 0x1402668e0
uint8_t TradingItemKindToByte(const ETradingItemKind& val) {
    return (uint8_t)val;
}

// FUNCTION: DK4HD 0x140266900
static uint8_t FlagBit8B(int eBit) {
    return (uint8_t)(1 << eBit);
}

// FUNCTION: DK4HD 0x140266950
void CTownElement::Update(const SCalendar& rCal) {
    if (rCal.IsEvery10Days()) {
        ETown eTown = GetRandomTown(SEAAREA_ALL);
        CTown* pTown = ((CTownElement*)this)->GetTown((int)(eTown));
        if (pTown->GetState() == TOWNSTATE_NORMAL && !pTown->GetFirstFashion()->IsValid()) {
            ETradingItem eItem = INVALID_TRADINGITEM;
            int nTry = 0;
            do {
                eItem = (ETradingItem)GetCrtRandMod(NUM_TRADINGITEM);
            } while (!((const CTradingItem*)GetTradingItem(eItem))->IsOnMarket() && ++nTry < 2000);
            if (((const CTradingItem*)GetTradingItem(eItem))->IsOnMarket() && GetCrtRandMod(100) < 20 &&
                pTown->FindSpecialProduct(eItem) == INVALID_SPECIALPRODUCT &&
                pTown->FindFashion(eItem) == INVALID_TOWNFASHION) {
                pTown->SetFashionFirst(eItem, 1);
            }
        }
    }

    if (rCal.IsEvery2Days()) {
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            if (m_aTown[eTown].IsValid()) {
                for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
                    STownFashion* pFashion = &m_aTown[eTown].m_aFashion[eTownFashion];
                    if (pFashion->IsValid()) {
                        int nKind = GetFashionBonusFlag(((const STownFashion*)pFashion)->GetProgress());
                        ((SFashionSlot*)pFashion)->AddProgress(m_aTown[eTown].GetFashionRate(nKind));
                    }
                }
            }
        }
    }

    if (rCal.IsDayStart()) {
        CAdman* pAdman = Town_GetAdman(this);
        if (reinterpret_cast<const CPlayerPerson*>(Town_GetPlayerPerson())->HasAdmanFlag()) {
            pAdman->SetTown((ETown)GetPlayerFleetUnknown()->GetTownID());
        } else if ((ETown)pAdman->GetTown() == INVALID_TOWN) {
            pAdman->SetTown(GetRandomTown(SEAAREA_ALL));
        } else if (GetCrtRandMod(10) == 0) {
            ETown aeConnectTown[8];
            int nCount = GetConnectTownsInSeaArea(aeConnectTown, (ETown)pAdman->GetTown(), SEAAREA_ALL);
            if (nCount > 0) {
                pAdman->SetTown(aeConnectTown[GetCrtRandMod(nCount)]);
            }
        }
        if ((ETradingItem)pAdman->GetGoods() == INVALID_TRADINGITEM) {
            ETradingItem aeTradingItem[NUM_TRADINGITEM];
            int nCount = 0;
            for (ETradingItem eTradingItem = TRADINGITEM_MIN; eTradingItem < NUM_TRADINGITEM; ++eTradingItem) {
                if (((const CTradingItem*)GetTradingItem(eTradingItem))->IsOnMarket()) {
                    aeTradingItem[nCount] = eTradingItem;
                    ++nCount;
                }
            }
            if (nCount > 0) {
                pAdman->SetTradingItem(aeTradingItem[GetCrtRandMod(nCount)]);
            }
        } else if (GetCrtRandMod(20) == 0) {
            pAdman->SetTradingItem(INVALID_TRADINGITEM);
        }
        pAdman->Apply(GetCrtRandMod(5) + 5);
    }

    if (rCal.IsEvery3Days()) {
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            if (m_aTown[eTown].IsValid()) {
                STownFashion* pFashion = &m_aTown[eTown].m_aFashion[0];
                if (pFashion->IsValid()) {
                    int nProgress = ((const STownFashion*)pFashion)->GetProgress();
                    if (nProgress > 70 && nProgress < 120) {
                        int eCulture = m_aTown[eTown].GetCultureID();
                        ETown aeConnectTown[8];
                        int nConnectNum = GetConnectTownsInSeaArea(aeConnectTown, eTown, SEAAREA_ALL);
                        for (int i = 0; i < nConnectNum; ++i) {
                            CTown* pConnTown = &m_aTown[aeConnectTown[i]];
                            if (pConnTown->IsValid() && pConnTown->GetState() == TOWNSTATE_NORMAL &&
                                pConnTown->GetCultureID() == eCulture) {
                                if (pConnTown->GetFirstFashion()->IsValid()) {
                                    int nConnProgress = ((const STownFashion*)pConnTown->GetFirstFashion())->GetProgress();
                                    if (nConnProgress >= 1 && nConnProgress <= 200) {
                                        continue;
                                    }
                                }
                                ETradingItem eItem = pFashion->GetGoods();
                                if (CheckPercent(g_anFashionSpreadRate[pConnTown->GetCultureFactor(0)]) &&
                                    pConnTown->FindSpecialProduct(eItem) == INVALID_SPECIALPRODUCT) {
                                    pConnTown->SetFashionInitial(eItem);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (rCal.IsMonthStart()) {
        ETown aeAbnormalTown[NUM_TOWN];
        int nAbnormalCount = 0;
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            if (m_aTown[eTown].IsValid()) {
                ETownState eState = m_aTown[eTown].GetState();
                if (eState != TOWNSTATE_NORMAL) {
                    ETradingItemKind eKind = GetShortageItemKind(eState);
                    if (eKind != (ETradingItemKind)0x14) {
                        m_aTown[eTown].ResetState();
                        m_aTown[eTown].SubMarketPrice(eKind, 50);
                    } else {
                        if (m_aTown[eTown].GetStateCount() >= 3 && GetCrtRandMod(3) == 0) {
                            if (eState == TOWNSTATE_WAR) {
                                m_aTown[eTown].SetMarketPrice((ETradingItemKind)0x10, 80);
                            }
                            m_aTown[eTown].ResetState();
                        } else {
                            m_aTown[eTown].AdvanceStateMonth();
                        }
                    }
                    if (m_aTown[eTown].GetState() != TOWNSTATE_NORMAL) {
                        aeAbnormalTown[nAbnormalCount] = eTown;
                        ++nAbnormalCount;
                    }
                }
            }
        }
        if (nAbnormalCount > 0) {
            ETown eSrcTown = aeAbnormalTown[GetCrtRandMod(nAbnormalCount)];
            ETown aeConnectTown[8];
            int nConnectCount = g_TownRoute.GetConnectTowns(eSrcTown, aeConnectTown);
            if (nConnectCount > 0) {
                ETown eDstTown = aeConnectTown[GetCrtRandMod(nConnectCount)];
                if (((CTownElement*)this)->GetTown((int)(eDstTown))->GetState() != ((CTownElement*)this)->GetTown((int)(eSrcTown))->GetState()) {
                    ((CTownElement*)this)->GetTown((int)(eDstTown))->SetState(((CTownElement*)this)->GetTown((int)(eSrcTown))->GetState(), 1);
                }
            }
        }
        if (GetCrtRandMod(10) == 0) {
            ETown eTown = GetRandomTown(SEAAREA_ALL);
            const int nProbNum = 10;
            ESeaArea eSeaArea = ((CTownElement*)this)->GetTown((int)(eTown))->GetSeaArea();
            int nIndex = GetCrtRandMod(nProbNum);
            ETownState eState = g_aeStateTable[eSeaArea][nIndex];
            if (eState != (ETownState)5) {
                ((CTownElement*)this)->GetTown((int)(eTown))->SetState(eState, 1);
            } else {
                const int nShortageNum = 7;
                (void)nShortageNum;
                int nShortageIndex = GetCrtRandMod(nProbNum);
                ETownState eShortageState = (ETownState)(g_anShortageTable[eSeaArea][nShortageIndex] + 5);
                ((CTownElement*)this)->GetTown((int)(eTown))->SetState(eShortageState, 1);
            }
        }
    }

    if (rCal.IsMonthStart()) {
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = &m_aTown[eTown];
            if (pTown->IsValid()) {
                switch (pTown->GetState()) {
                case TOWNSTATE_NORMAL:
                    pTown->ApproachMarketPrices(g_anTargetPriceNormal);
                    break;
                case TOWNSTATE_PLAGUE:
                    pTown->ApproachMarketPrices(g_anTargetPricePlague);
                    break;
                case TOWNSTATE_WAR:
                    if (pTown->GetStateCount() == 1) {
                        pTown->SetMarketPrice((ETradingItemKind)0x10, 150);
                    } else {
                        pTown->ApproachMarketPrices(g_anTargetPriceWar);
                    }
                    // fall through
                case TOWNSTATE_FAMINE:
                    pTown->ApproachMarketPrices(g_anTargetPriceFamine);
                    break;
                case TOWNSTATE_BOOM:
                    for (ETradingItemKind eTradingItemKind = TRADINGITEMKIND_MIN; eTradingItemKind < NUM_TRADINGITEMKIND; ++eTradingItemKind) {
                        pTown->AddMarketPrice(eTradingItemKind, GetCrtRandMod(2) + 4);
                    }
                    break;
                case TOWNSTATE_BUST:
                    for (ETradingItemKind eTradingItemKind = TRADINGITEMKIND_MIN; eTradingItemKind < NUM_TRADINGITEMKIND; ++eTradingItemKind) {
                        pTown->SubMarketPrice(eTradingItemKind, GetCrtRandMod(2) + 2);
                    }
                    break;
                default:
                    {
                        ETradingItemKind eKind = GetShortageItemKind(pTown->GetState());
                        if (eKind != (ETradingItemKind)0x14) {
                            pTown->AddMarketPrice(eKind, 50);
                        }
                    }
                    break;
                }
            }
            for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
                STownFashion* pFashion = pTown->GetFashion(eTownFashion);
                if (pFashion->IsValid()) {
                    ETradingItemKind eKind = GetTradingItem(pFashion->GetGoods())->GetKind();
                    if (((const STownFashion*)pFashion)->GetProgress() < 120) {
                        pTown->AddMarketPrice(eKind, pTown->GetCultureFactor(0) + GetCrtRandMod(5) + 4);
                    } else {
                        pTown->SubMarketPrice(eKind, GetCrtRandMod(pTown->GetCultureFactor(1) + 1));
                    }
                }
            }
        }
    }

    if (rCal.IsMonthStart()) {
        int abSpCharge[NUM_TRADINGITEMKIND] = { 0 };
        abSpCharge[0] = 1;
        abSpCharge[1] = 1;
        abSpCharge[5] = 1;
        abSpCharge[8] = 1;
        abSpCharge[17] = 1;
        if ((rCal.m_nMonth + 1) % 2 != 0) {
            abSpCharge[2] = 1;
            abSpCharge[3] = 1;
            abSpCharge[4] = 1;
            abSpCharge[11] = 1;
            abSpCharge[14] = 1;
        } else {
            abSpCharge[7] = 1;
            abSpCharge[9] = 1;
            abSpCharge[12] = 1;
            abSpCharge[15] = 1;
            abSpCharge[16] = 1;
            abSpCharge[18] = 1;
        }
        if ((rCal.m_nMonth + 1) % 3 == 0) {
            abSpCharge[6] = 1;
            abSpCharge[10] = 1;
            abSpCharge[13] = 1;
        }
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            if (m_aTown[eTown].IsValid()) {
                m_aTown[eTown].Develop();
                m_aTown[eTown].ChargeSpecialProducts(abSpCharge);
            }
        }
    }

    if (rCal.IsMonthEnd()) {
        uint32_t aulExclusiveProfit[NUM_FORCE];
        for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
            aulExclusiveProfit[eForce] = 0;
        }
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            if (m_aTown[eTown].IsValid()) {
                EForce eExclusive = m_aTown[eTown].GetExclusiveForce();
                if (eExclusive != INVALID_FORCE) {
                    uint32_t ulProfit = m_aTown[eTown].GetDevelop(TOWNDEVELOP_DEVELOP) / 10;
                    ETownState eState = m_aTown[eTown].GetState();
                    if (eState == TOWNSTATE_BOOM) {
                        ulProfit = ulProfit * 3 / 2;
                    } else if (eState == TOWNSTATE_BUST) {
                        ulProfit /= 2;
                    }
                    aulExclusiveProfit[eExclusive] += ulProfit;
                }
            }
        }
        for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
            if (aulExclusiveProfit[eForce] > 0) {
                if (eForce == (EForce)GetPlayerForceIdHelper()) {
                    ShowNarrationMessageId(0x5A, GetPlayerForce()->GetName(), LongToString((int)aulExclusiveProfit[eForce]));
                }
                ::GetForce(eForce)->AddMoney(aulExclusiveProfit[eForce]);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140268260
static int IsWithinArea30(CTown* pTown, const void* pUserData) {
    const int nMaxX = 0x0D05;
    const int nMaxY = 0x0D05;
    const SArea30Data* pData = (const SArea30Data*)pUserData;
    SPoint2D distance = GetCrustAbsDelta(pData->pos, *(const SPoint2D*)&pTown->GetPos());
    return (distance.x <= nMaxX && distance.y <= nMaxY) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140268370
static int IsInSeaArea(CTown* pTown, const void* pUserData) {
    ESeaArea eSeaArea = *(const ESeaArea*)pUserData;
    if (eSeaArea == SEAAREA_ALL) {
        return 1;
    } else {
        return (pTown->GetSeaArea() == eSeaArea) ? 1 : 0;
    }
}
