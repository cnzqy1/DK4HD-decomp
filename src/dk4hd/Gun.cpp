#include "Base/UiLayout.h"

#include "Gun.h"
#include "Base/Surface.h"

// External types and declarations for Gun.cpp (GameSeed + Gun + HalfAutoBattle)

struct FixPersonName {
    const char* pszFirst;  // +0x00
    const char* pszFamily;   // +0x08
    const char* pszMiddle; // +0x10
};

struct SPoint {
    int x;
    int y;
    SPoint() : x(0), y(0) {}
};
static_assert(sizeof(SPoint) == 8, "SPoint size must be 8");

enum EAbility;
enum ESkill;
enum EMood;
enum EPerson;
enum ETownDevelop;
enum EFleetShip;

// Fleet.cpp canonical exports
extern int   fn_1400f0e30(void* pShip);                      // GetShipCargoHoldCount
extern int   fn_1400f3f50(int nFleetID);                     // GetLocalFleetByFleetID

struct SShipLoad {
    uint8_t m_abyUnk00[8];

    int GetTradingItem() const; // 0x1400f5010 (Fleet.cpp)
};
static_assert(sizeof(SShipLoad) == 8, "SShipLoad size must be 8");

struct SByteValGun0 {
    uint8_t m_byVal;
    int Get() const;
};

struct SByteValGun1 {
    uint8_t m_byVal;
    int Get() const;
};

struct SByteValGun2 {
    uint8_t m_byVal;
    int Get() const;
};

struct SByteValGun3 {
    uint8_t m_byVal;
    int Get() const;
};

struct SByteValGun4 {
    uint8_t m_byVal;
    int Get() const;
};

struct SWordValGun {
    uint16_t m_wVal;
    int Get() const;
};

class CTradingItem {
public:
    uint8_t     m_pad00[0x10];
    SWordValGun m_wBasePrice; // +0x10
    int GetBasePrice() const;
};

class CShipBase {
public:
    CShipBase() noexcept;
    virtual ~CShipBase();
    virtual int IsValid() const = 0;                 // +0x08
    virtual const char* GetName() const = 0;         // +0x10
    virtual int GetShipTypeID() const = 0;           // +0x18
    virtual int GetPrice() const = 0;                // +0x20
    virtual uint8_t GetMastFlags(int nMast) const = 0; // +0x28
    virtual uint16_t GetEquipFlags() const = 0;      // +0x30
    virtual int GetCabinKind(int nIdx) const = 0;    // +0x38
    virtual int GetGunType() const = 0;              // +0x40
    virtual int GetFigureHead() const = 0;           // +0x48
    virtual int GetDurability() const = 0;           // +0x50
    virtual int GetCrew() const = 0;                 // +0x58

    int GetCabinCount(int nKind) const;       // 0x14023e530
    int GetGunAttack() const;                 // 0x14023eb00
    int GetMaxDurability() const;             // 0x14023f2e0
    int GetMinCrew() const;                   // 0x14023f3e0
    int GetSpeed() const;                     // 0x14023fa10
};

class CShipObject : public CShipBase {
public:
    void SubCrew(int);                      // 0x1400fec20 (Fleet.cpp)
    void SubDurability(int);                // 0x1400fec70 (Fleet.cpp)
    CShipObject() noexcept;
    virtual ~CShipObject();
    virtual int GetShipTypeID() const;               // +0x18
    virtual int GetPrice() const;                    // +0x20
    virtual uint8_t GetMastFlags(int nMast) const;   // +0x28
    virtual uint16_t GetEquipFlags() const;          // +0x30
    virtual int GetCabinKind(int nIdx) const;        // +0x38
    virtual int GetGunType() const;                  // +0x40
    virtual int GetFigureHead() const;               // +0x48
    virtual int GetV12() const;                      // +0x60
    virtual int GetV13() const;                      // +0x68
    virtual void SetDurability(int nVal) = 0;        // +0x70
    virtual void ClearShip() = 0;                    // +0x78
    virtual void SetCrew(int nVal) = 0;              // +0x80
    virtual int GetShipID() const = 0;               // +0x88
};

class CShip : public CShipObject {
public:
    virtual ~CShip();
    virtual int IsValid() const;
    virtual const char* GetName() const;
};

class CPerson {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual const char* GetName1() const; // +0x40
    virtual const char* GetName2() const; // +0x48

    void AddExp(uint32_t nExp1, uint32_t nExp2, int bFlag); // 0x1401c8070
    void AddPhysicalExp(uint32_t nExp, int bFlag);               // 0x1401c8470
    int GetAbility(EAbility nIdx) const;                    // 0x1401c8930
    const char* GetFirstAndLastName() const;                // 0x1401c8d70
    int GetSkill(ESkill nIdx) const;                        // 0x1401c9fd0
    void SetMood(EMood nIdx);                               // 0x1401cb8f0
};

class CForce {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual const char* GetName() const; // +0x10

    void AddMoney(int nDelta);           // 0x1401064d0
    uint32_t GetMoney() const;           // 0x14010a5a0
    EPerson GetLeaderID() const;         // 0x14010a8b0
    void SubMoney(uint32_t dwAmount);    // 0x1400aa8d0
};

class CBattleResult {
public:
    void AddSeaBattle(EForce eForce1, EForce eForce2, int bFlag);                             // 0x140106170
    void AddTownAttackByForce(EForce eForce, ETown eTown, EForce eTargetForce, int bFlag);    // 0x140106230
    void AddTownAttack(EForce eForce, ETown eTown, int bFlag);                                // 0x140106300
};

class CForceElement {
public:
    void AddPowerByBattle(EForce eWinner, EForce eLoser); // 0x140106610
    CBattleResult* GetFreeBattleResult();                 // 0x140109fb0
};

class CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const; // +0x10
};

class CLocator {
public:
    virtual SPoint GetPos() const; // +0x00
};

class CFleet : public CSaveObject, public CLocator {
public:
    void OnBattleEnd(int bWin);                         // 0x1400ed190 (Fleet.cpp)
    void OnTownBattleEnd(int bWin, int eTown);          // 0x1400ed560 (Fleet.cpp)
    int CompactShips();                                 // 0x1400ee370 (Fleet.cpp)
    int Dissolve(int bFlag);                            // 0x1400ef0d0 (Fleet.cpp)
    void RemoveShip(int eFleetShip);                    // 0x1400ef370 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    int GetLoadList(void* pasShipLoad);                 // 0x1400f2450 (Fleet.cpp)
    class CForce* GetForce() const;                     // 0x1400f2770 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int GetID();                                        // 0x1400f2f20 (Fleet.cpp)
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    int IsPlayerForce() const;                          // 0x1400f92e0 (Fleet.cpp)
    void RemoveCargo(int nCount);                       // 0x1400fc230 (Fleet.cpp)
    int GetLeaderPersonId() const; // 0x1400be480
    CShip* GetShip(EFleetShip eSlot); // 0x1400a7f00
    int GetFatigue() const; // 0x1400c54f0
};

struct SLocalFleet {
    void AddMoney(int);                     // 0x1400ea900 (Fleet.cpp)
};

class CFleetElement {
public:
    struct SLocalFleet* GetLocalFleet(int);        // 0x1400f4020 (Fleet.cpp)
};

class CMobileShipElement {
public:
    uint8_t      m_pad00[0xFF8];
    SByteValGun3 m_byTown; // +0xFF8

    ETown GetCurrentTown() const;
};

class CTown : public CSaveObject, public CLocator {
public:
    void AddArmament(int nDelta);                 // 0x14025dbc0
    int DecreaseShareByCapture(EForce eWinner);   // 0x14025f190
    ETown GetID() const;                          // 0x140260a10
    int GetPlayerShare() const;                   // 0x140261090
    int GetDevelop(ETownDevelop eDevelop) const;  // 0x140262580
    void SetHostile(int bFlag);                   // 0x140265a30

    void SubArmament(int nDelta);
};

class CTownElement {
public:
    int DecreaseShareByBattleArea(EForce eLoser, const SPoint* pPos, EForce eWinner); // 0x14025f010
};

// External functions
extern const FixPersonName* GetFixPersonName(int nID);     // 0x1402ac5f0
extern EForce GetScenarioPlayerForce(int nScenario);       // 0x14010ad40
extern const char* GetFixForceName(int nID);               // 0x1402ac5d0
extern CShip* GetShipByID(int eShip);                      // 0x1400a8110
extern int DeckMinInt(int a, int b);                       // 0x140094060
extern int MaxInt(int a, int b);                           // 0x14008d870
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
extern CTradingItem* GetTradingItem(int nID);              // 0x1400bc510
extern int GetCrtRandMod(int nMax);                        // 0x140140ab0
extern void ShowPersonMessageTable(CPerson* pPerson, const int* pMsgTable, ...); // 0x1401476c0
extern void ShowNarrationMessageId(int nMsgID, ...);       // 0x1401472a0
extern CForceElement* GetForceElement();                   // 0x1402a7c90
extern CFleetElement* GetFleetElement();                   // 0x1402a7c30
extern CTownElement* GetTownElement();                     // 0x1402a8c30
extern CMobileShipElement* GetMobileShipElement();         // 0x1402a8050
extern char* LongToString(int32_t nValue);                 // 0x140246370
extern CForce* GetForce(int eForce);                       // 0x14008c7a0
extern int GetPlayerForceIdHelper();                       // 0x1400c6090
extern int GetGunPower(int nGunType, int nGunCount);       // 0x14023eaa0

#define MinInt DeckMinInt
#define GetRandom GetCrtRandMod
#define ShowCommanderMessage ShowPersonMessageTable
#define ShowTownBattleMessage ShowNarrationMessageId
#define GetLocalFleetByFleetID fn_1400f3f50
#define GetForceByID GetForce
#define GetPlayerForceID() (static_cast<EForce>(GetPlayerForceIdHelper()))
#define CalcTownGunPower GetGunPower
#define GetShipCargoHoldCount(p) fn_1400f0e30(const_cast<CShipObject*>(static_cast<const CShipObject*>(p)))

// External message ID tables in MobileShip.cpp .rdata
extern const int g_anMsgSeaWin[10];           // 0x140560ca8
extern const int g_anMsgSeaWinFlee[10];       // 0x140560cd0
extern const int g_anMsgSeaLose[10];          // 0x140560cf8
extern const int g_anMsgSeaLoseFlee[10];      // 0x140560d20
extern const int g_anMsgTownWinSurrender[10]; // 0x140560dc0
extern const int g_anMsgTownAttackStart[10];  // 0x140560de8
extern const int g_anMsgShipSinkEnemy[10];    // 0x140560e10
extern const int g_anMsgShipSinkAlly[10];     // 0x140560e38
extern const int g_anMsgShipBoardEnemy[10];   // 0x140560e60
extern const int g_anMsgShipBoardAlly[10];    // 0x140560e88
extern const int g_anMsgSeaLoot[10];          // 0x140560eb0
extern const int g_anMsgTownBombardStart[10]; // 0x140560ed8
extern const int g_anMsgTownWinCapture[10];   // 0x140560fa0
extern const int g_anMsgTownLoseDefeat[10];   // 0x140560fc8
extern const int g_anMsgTownLoseRetreat[10];  // 0x140560ff0

// Local enums and helper functions for AutoBattle
enum EBattleSide {
    BATTLESIDE_0     = 0,
    BATTLESIDE_1     = 1,
    NUM_BATTLESIDE   = 2,
    BATTLESIDE_NONE  = 3,
};

// Static fixed gun data (0x140685120)
static SFixGun g_aFixGun[6] = {
    { "\x83\x5A\x81\x5B\x83\x4A\x81\x5B",                     1,  10 },
    { "\x83\x4A\x83\x8B\x83\x6F\x83\x8A\x83\x93",             2,  50 },
    { "\x83\x79\x83\x68\x83\x8D",                             3,  70 },
    { "\x83\x4A\x83\x6D\x83\x93",                             4, 100 },
    { "\x8F\x64\x83\x4A\x83\x6D\x83\x93",                     5, 200 },
    { "\x83\x4C\x83\x83\x83\x8D\x83\x6C\x81\x5B\x83\x68",     5, 250 },
};

// Forward declarations of internal classes
class CBattleShip : public CShipObject {
public:
    CBattleShip();

    virtual int IsValid() const;          // +0x08 -> 0x140126c70
    virtual const char* GetName() const;  // +0x10 -> 0x1401266a0
    virtual int GetDurability() const;    // +0x50 -> 0x1401265d0
    virtual int GetCrew() const;          // +0x58 -> 0x140126590
    virtual void SetDurability(int nVal); // +0x70 -> 0x140126e90
    virtual void ClearShip();             // +0x78 -> 0x140123970
    virtual void SetCrew(int nVal);       // +0x80 -> 0x140126e10
    virtual int GetShipID() const;        // +0x88 -> 0x140126950

    void InitShip(EShip eShip);
    void Clear();
    int GetDodgeStat() const;
    CShip* GetShip() const;
    int IsAlive() const;
    int IsBoarded() const;
    void SetBoarded();

    EShip m_eShip;       // +0x08
    int   m_nDodge;      // +0x0C
    int   m_nDurability; // +0x10
    int   m_nCrew;       // +0x14
    int   m_bBoarded;    // +0x18
    int   m_pad1C;       // +0x1C
};
static_assert(sizeof(CBattleShip) == 0x20, "CBattleShip size must be 0x20");

class CBattleFleet {
public:
    CBattleFleet(CFleet* pFleet);
    ~CBattleFleet();

    void AddCommanderExp(int nExp);
    uint32_t CalcLoot();
    CPerson* GetCommander() const;
    CBattleShip* GetShip(EFleetShip eSlot);
    int GetFatigue() const;
    CFleet* GetFleet() const;
    int GetGunSkill() const;
    int GetLuck() const;
    EFleetShip GetRandomAliveShip();
    int GetNavSkill() const;
    int GetSwordSkill() const;
    void CaptureShips(CBattleFleet* pLoser);
    int IsPlayerRelated() const;
    void SinkShip(EFleetShip eSlot);

    CBattleShip m_aShip[NUM_FLEETSHIP]; // +0x00..+0x9F
    CFleet*     m_pFleet;               // +0xA0
    int         m_nGunSkill;            // +0xA8
    int         m_nNavSkill;            // +0xAC
    int         m_nSwordSkill;          // +0xB0
    int         m_nLuck;                // +0xB4
};
static_assert(sizeof(CBattleFleet) == 0xB8, "CBattleFleet size must be 0xB8");

// Helper functions

// FUNCTION: DK4HD 0x140122fa0
int DayToIndex(int nDay) {
    return nDay - 1;
}

// FUNCTION: DK4HD 0x140122fb0
int ScenarioToPerson(int nScenario) {
    return nScenario;
}

// FUNCTION: DK4HD 0x140122e90
SGameSeed::SGameSeed(int nScenario) {
    m_pDllMgr = nullptr;
    Init(nScenario, 1);
}

// FUNCTION: DK4HD 0x140122f10
SGameSeed::~SGameSeed() {
}

// FUNCTION: DK4HD 0x140122fc0
void SGameSeed::Init(int nScenario, int bFairData) {
    m_nScenario = nScenario;
    m_bFairData = bFairData;

    const FixPersonName* pPersonName = GetFixPersonName(ScenarioToPerson(m_nScenario));
    lstrcpyA(m_szName1, pPersonName->pszFirst);
    if (pPersonName->pszMiddle) {
        lstrcpyA(m_szName2, pPersonName->pszMiddle);
    } else {
        m_szName2[0] = '\0';
    }
    lstrcpyA(m_szName3, pPersonName->pszFamily);

    const char* pszForceName = GetFixForceName(GetScenarioPlayerForce(m_nScenario));
    lstrcpyA(m_szName4, pszForceName);

    struct SBirthday {
        int nMonth;
        int nDay;
    };
    static const SBirthday asBirthday[7] = {
        { 2,  DayToIndex(5)  },
        { 6,  DayToIndex(12) },
        { 7,  DayToIndex(20) },
        { 5,  DayToIndex(7)  },
        { 10, DayToIndex(17) },
        { 4,  DayToIndex(25) },
        { 0,  DayToIndex(8)  },
    };
    m_nBirthMonth = asBirthday[m_nScenario].nMonth;
    m_nBirthDay = asBirthday[m_nScenario].nDay;

    for (int i = 0; i < 3; ++i) {
        m_anAnswer[i] = 11;
    }
}

// FUNCTION: DK4HD 0x1401232d0
int GetGunRange(int nType) {
    switch (nType) {
    case 0:
    case 2:
    case 3:
    case 4:
        return 0x46;
    case 1:
    case 5:
        return 0x62;
    default:
        return 0;
    }
}

// FUNCTION: DK4HD 0x140123340
const SFixGun* GetFixGun(int nType) {
    if (nType >= 0 && nType < 6) {
        return &g_aFixGun[nType];
    }
    return nullptr;
}

// FUNCTION: DK4HD 0x140123380
CSurface* CreateGunSurface(int nIndex) {
    CSurface* pSurface = new CSurface;
    pSurface->LoadFromFile("Gun.dk4", nIndex, 0, 0);
    return pSurface;
}

// FUNCTION: DK4HD 0x140123770
EBattleSide& operator++(EBattleSide& rVal) {
    rVal = (EBattleSide)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1401237a0
static inline EFleetShip& operator++(EFleetShip& rVal) {
    rVal = (EFleetShip)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140126710
EBattleSide GetOtherSide(EBattleSide eSide) {
    return (eSide == BATTLESIDE_0) ? BATTLESIDE_1 : BATTLESIDE_0;
}

// FUNCTION: DK4HD 0x140126cd0
int IsFlagship(EFleetShip eSlot) {
    return (eSlot == FLEETSHIP_MIN) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140126db0
inline int CheckPercent(int nPercent) {
    return (GetRandom(100) < nPercent) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1401267b0
SLocalFleet* GetLocalFleet(int nIdx) {
    return static_cast<SLocalFleet*>(GetFleetElement()->GetLocalFleet(nIdx));
}

// FUNCTION: DK4HD 0x140123440
CBattleFleet::CBattleFleet(CFleet* pFleet) {
    m_pFleet = pFleet;
    m_nGunSkill = 0;
    m_nNavSkill = 0;
    m_nSwordSkill = 0;
    m_nLuck = 0;

    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        EShip eShip = static_cast<EShip>(m_pFleet->GetShipID(eFleetShip));
        if (eShip != INVALID_SHIP) {
            m_aShip[eFleetShip].InitShip(eShip);
        }
    }

    CPerson* pCommander = static_cast<CPerson*>(m_pFleet->GetLeaderPerson());
    if (pCommander) {
        m_nGunSkill = pCommander->GetSkill(static_cast<ESkill>(6));
        m_nNavSkill = pCommander->GetSkill(static_cast<ESkill>(2));
        m_nSwordSkill = pCommander->GetSkill(static_cast<ESkill>(5));
        m_nLuck = pCommander->GetAbility(static_cast<EAbility>(5));
    }
}

// FUNCTION: DK4HD 0x140123660
CBattleShip::CBattleShip() {
    m_eShip = INVALID_SHIP;
    m_bBoarded = 0;
}

// FUNCTION: DK4HD 0x1401236d0
CBattleFleet::~CBattleFleet() {
}

// FUNCTION: DK4HD 0x140123840
void CBattleFleet::AddCommanderExp(int nExp) {
    CPerson* pCommander = GetCommander();
    if (pCommander) {
        pCommander->AddPhysicalExp(static_cast<uint32_t>(nExp), 1);
    }
}

// FUNCTION: DK4HD 0x1401238b0
void CBattleShip::InitShip(EShip eShip) {
    m_eShip = eShip;
    m_nDurability = GetShipByID(eShip)->GetDurability();
    m_nCrew = GetShipByID(eShip)->GetCrew();
    m_nDodge = GetShipByID(eShip)->GetSpeed();
}

// FUNCTION: DK4HD 0x140123970
void CBattleShip::ClearShip() {
}

// FUNCTION: DK4HD 0x140123980
uint32_t CBattleFleet::CalcLoot() {
    int nLostHolds = 0;
    int nCabinCount = 0;
    int nDurabilitySum = 0;
    uint32_t dwLoot = 0;

    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CBattleShip* pShip = &m_aShip[eFleetShip];
        if (pShip->IsValid() && pShip->IsBoarded()) {
            nLostHolds += GetShipCargoHoldCount(pShip);
            nCabinCount += pShip->GetCabinCount(9);
            nDurabilitySum += pShip->GetDurability();
            if (IsFlagship(eFleetShip)) {
                CForce* pForce = static_cast<CForce*>(m_pFleet->GetForce());
                if (pForce) {
                    uint32_t dwForceLoot = 0;
                    if (pForce->GetLeaderID() == m_pFleet->GetLeaderPersonId()) {
                        dwForceLoot = pForce->GetMoney() / 10;
                    } else {
                        dwForceLoot = pForce->GetMoney() / 20;
                    }
                    pForce->SubMoney(dwForceLoot);
                    dwLoot += dwForceLoot;
                }
            }
            SinkShip(eFleetShip);
        }
    }

    SShipLoad asShipLoad[25];
    int nCargoCount = MinInt(nLostHolds, m_pFleet->GetLoadList(asShipLoad));
    if (nCargoCount > 0) {
        for (int i = 0; i < nCargoCount; ++i) {
            CTradingItem* pItem = reinterpret_cast<CTradingItem*>(GetTradingItem(asShipLoad[i].GetTradingItem()));
            dwLoot += pItem->GetBasePrice();
        }
        m_pFleet->RemoveCargo(nCargoCount);
    }

    dwLoot += nCabinCount * 100;
    dwLoot += nDurabilitySum * 100;
    return dwLoot;
}

// FUNCTION: DK4HD 0x140123d30
void CBattleShip::Clear() {
    m_eShip = INVALID_SHIP;
}

// FUNCTION: DK4HD 0x140123d50
int SByteValGun0::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140123d70
void ExecAutoSeaBattle(CFleet* pInvadeFleet, CFleet* pTargetFleet) {
    pInvadeFleet->CompactShips();
    pTargetFleet->CompactShips();

    int bInvadeFig10 = 0;
    for (EFleetShip eInvadeFleetShip = FLEETSHIP_MIN; eInvadeFleetShip < NUM_FLEETSHIP; ++eInvadeFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(pInvadeFleet)->GetShip(static_cast<EFleetShip>(eInvadeFleetShip));
        if (pShip && pShip->IsValid() && pShip->GetFigureHead() == 10) {
            bInvadeFig10 = 1;
            break;
        }
    }

    int bTargetFig10 = 0;
    for (EFleetShip eTargetFleetShip = FLEETSHIP_MIN; eTargetFleetShip < NUM_FLEETSHIP; ++eTargetFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(pTargetFleet)->GetShip(static_cast<EFleetShip>(eTargetFleetShip));
        if (pShip && pShip->IsValid() && pShip->GetFigureHead() == 10) {
            bTargetFig10 = 1;
            break;
        }
    }

    CBattleFleet cInvadeData(pInvadeFleet);
    CBattleFleet cTargetData(pTargetFleet);

    int bInvadeFirst = 1;
    CPerson* pInvadeCmd = static_cast<CPerson*>(pInvadeFleet->GetLeaderPerson());
    CPerson* pTargetCmd = static_cast<CPerson*>(pTargetFleet->GetLeaderPerson());

    if (bTargetFig10) {
        pInvadeCmd->SetMood(static_cast<EMood>(5));
        for (EFleetShip eInvadeFleetShip = FLEETSHIP_MIN; eInvadeFleetShip < NUM_FLEETSHIP; ++eInvadeFleetShip) {
            CShip* pShip = reinterpret_cast<CFleet*>(pInvadeFleet)->GetShip(static_cast<EFleetShip>(eInvadeFleetShip));
            if (pShip && pShip->IsValid()) {
                pShip->SubCrew(pShip->GetCrew() / 10);
            }
        }
    }

    if (bInvadeFig10) {
        pTargetCmd->SetMood(static_cast<EMood>(5));
        for (EFleetShip eTargetFleetShip = FLEETSHIP_MIN; eTargetFleetShip < NUM_FLEETSHIP; ++eTargetFleetShip) {
            CShip* pShip = reinterpret_cast<CFleet*>(pTargetFleet)->GetShip(static_cast<EFleetShip>(eTargetFleetShip));
            if (pShip && pShip->IsValid()) {
                pShip->SubCrew(pShip->GetCrew() / 10);
            }
        }
    }

    if (pInvadeCmd->GetSkill(static_cast<ESkill>(1)) < pTargetCmd->GetSkill(static_cast<ESkill>(1))) {
        bInvadeFirst = 0;
    }

    CBattleFleet* apBattleData[NUM_BATTLESIDE] = {
        bInvadeFirst ? &cInvadeData : &cTargetData,
        bInvadeFirst ? &cTargetData : &cInvadeData,
    };

    int bFlee = 0;
    EBattleSide eWinner = BATTLESIDE_NONE;

    do {
        for (EFleetShip eAttackerFleetShip = FLEETSHIP_MIN; eWinner == BATTLESIDE_NONE && eAttackerFleetShip < NUM_FLEETSHIP; ++eAttackerFleetShip) {
            for (EBattleSide eSide = BATTLESIDE_0; eWinner == BATTLESIDE_NONE && eSide < NUM_BATTLESIDE; ++eSide) {
                CBattleFleet* pAtkFleet = apBattleData[eSide];
                CBattleFleet* pDefFleet = apBattleData[GetOtherSide(eSide)];
                CBattleShip* pAtkShip = pAtkFleet->GetShip(eAttackerFleetShip);
                if (pAtkShip->IsAlive()) {
                    EFleetShip eTargetSlot = pDefFleet->GetRandomAliveShip();
                    if (eTargetSlot != INVALID_FLEETSHIP) {
                        CBattleShip* pDefShip = pDefFleet->GetShip(eTargetSlot);
                        int bHit = (GetRandom(500) <= MaxInt(0, pAtkFleet->GetGunSkill() - pDefShip->GetDodgeStat() - pDefFleet->GetNavSkill() / 5));
                        if (bHit) {
                            int nDamage = pAtkShip->GetGunAttack() * (pAtkFleet->GetLuck() + 500) / 500;
                            pDefShip->SubDurability(nDamage);
                            pAtkFleet->AddCommanderExp(20);
                            pDefFleet->AddCommanderExp(10);
                            if (pDefShip->GetDurability() <= 0) {
                                if (pAtkFleet->IsPlayerRelated()) {
                                    ShowCommanderMessage(pAtkFleet->GetCommander(), g_anMsgShipSinkEnemy, pDefShip->GetName());
                                } else if (pDefFleet->IsPlayerRelated()) {
                                    ShowCommanderMessage(pDefFleet->GetCommander(), g_anMsgShipSinkAlly, pDefShip->GetName());
                                }
                                pAtkFleet->AddCommanderExp(50);
                                pDefFleet->AddCommanderExp(50);
                                pDefFleet->SinkShip(eTargetSlot);
                                if (IsFlagship(eTargetSlot)) {
                                    eWinner = eSide;
                                }
                            }
                        } else {
                            pAtkFleet->AddCommanderExp(5);
                        }
                    }
                }
            }
        }

        for (EFleetShip eAttackerFleetShip = FLEETSHIP_MIN; eWinner == BATTLESIDE_NONE && eAttackerFleetShip < NUM_FLEETSHIP; ++eAttackerFleetShip) {
            for (EBattleSide eSide = BATTLESIDE_0; eWinner == BATTLESIDE_NONE && eSide < NUM_BATTLESIDE; ++eSide) {
                CBattleFleet* pAtkFleet = apBattleData[eSide];
                CBattleFleet* pDefFleet = apBattleData[GetOtherSide(eSide)];
                CBattleShip* pAtkShip = pAtkFleet->GetShip(eAttackerFleetShip);
                if (pAtkShip->IsAlive()) {
                    EFleetShip eTargetSlot = pDefFleet->GetRandomAliveShip();
                    if (eTargetSlot != INVALID_FLEETSHIP) {
                        CBattleShip* pDefShip = pDefFleet->GetShip(eTargetSlot);
                        int bBoard = (GetRandom(200) <= MaxInt(0, pAtkShip->GetDodgeStat() + pAtkFleet->GetNavSkill() / 5 - pDefShip->GetDodgeStat() / 2 - pDefFleet->GetNavSkill() / 10));
                        if (bBoard) {
                            int nAtkDmg = (pAtkFleet->GetSwordSkill() / 8 - pAtkFleet->GetFatigue() / 10) * (pAtkFleet->GetLuck() + 500) / 500;
                            if (pAtkShip->GetFigureHead() == 8) {
                                nAtkDmg += nAtkDmg / 5;
                            }
                            int nDefDmg = (pDefFleet->GetSwordSkill() / 8 - pDefFleet->GetFatigue() / 10) * (pDefFleet->GetLuck() + 500) / 500;
                            if (pDefShip->GetFigureHead() == 8) {
                                nDefDmg += nDefDmg / 5;
                            }
                            pDefShip->SubCrew(nAtkDmg);
                            pAtkShip->SubCrew(nDefDmg);
                            pAtkFleet->AddCommanderExp(15);
                            pDefFleet->AddCommanderExp(15);

                            int bCaptured = 0;
                            if (pDefShip->GetCrew() <= 0) {
                                bCaptured = 1;
                            } else if (!IsFlagship(eTargetSlot) && pDefShip->GetDurability() < pDefShip->GetMaxDurability() / 2 && pDefShip->GetCrew() < pDefShip->GetMinCrew()) {
                                int nMinCrew = pDefShip->GetMinCrew();
                                int nShortage = nMinCrew - pDefShip->GetCrew();
                                if (CheckPercent(nShortage * 50 / nMinCrew)) {
                                    bCaptured = 1;
                                }
                            }

                            if (bCaptured) {
                                if (pAtkFleet->IsPlayerRelated()) {
                                    ShowCommanderMessage(pAtkFleet->GetCommander(), g_anMsgShipBoardEnemy, pDefShip->GetName());
                                } else if (pDefFleet->IsPlayerRelated()) {
                                    ShowCommanderMessage(pDefFleet->GetCommander(), g_anMsgShipBoardAlly, pDefShip->GetName());
                                }
                                pAtkFleet->AddCommanderExp(50);
                                pDefFleet->AddCommanderExp(50);
                                pDefShip->SetBoarded();
                                if (IsFlagship(eTargetSlot)) {
                                    eWinner = eSide;
                                }
                            }

                            if (pAtkShip->GetCrew() <= 0 && IsFlagship(eAttackerFleetShip)) {
                                eWinner = GetOtherSide(eSide);
                            }
                        }
                    }
                }
            }
        }

        if (eWinner == BATTLESIDE_NONE) {
            CBattleShip* pFlag0 = apBattleData[0]->GetShip(FLEETSHIP_MIN);
            CBattleShip* pFlag1 = apBattleData[1]->GetShip(FLEETSHIP_MIN);
            if (pFlag1->GetDurability() <= 30 || pFlag1->GetCrew() <= 30) {
                eWinner = BATTLESIDE_0;
                bFlee = 1;
            } else if (pFlag0->GetDurability() <= 30 || pFlag0->GetCrew() <= 30) {
                eWinner = BATTLESIDE_1;
                bFlee = 1;
            }
        }
    } while (eWinner == BATTLESIDE_NONE);

    CBattleFleet* pWinData = apBattleData[eWinner];
    CBattleFleet* pLoseData = apBattleData[GetOtherSide(eWinner)];
    CPerson* pWinCmd = static_cast<CPerson*>(pWinData->GetFleet()->GetLeaderPerson());
    CPerson* pLoseCmd = static_cast<CPerson*>(pLoseData->GetFleet()->GetLeaderPerson());

    if (pWinData->IsPlayerRelated()) {
        if (!bFlee) {
            ShowCommanderMessage(pWinCmd, g_anMsgSeaWin, pLoseCmd->GetName1(), pLoseCmd->GetName2());
        } else {
            ShowCommanderMessage(pWinCmd, g_anMsgSeaWinFlee, pLoseCmd->GetName1(), pLoseCmd->GetName2());
        }
    } else if (pLoseData->IsPlayerRelated()) {
        if (!bFlee) {
            ShowCommanderMessage(pLoseCmd, g_anMsgSeaLose, pWinCmd->GetName1(), pWinCmd->GetName2());
        } else {
            ShowCommanderMessage(pLoseCmd, g_anMsgSeaLoseFlee, pWinCmd->GetName1(), pWinCmd->GetName2());
        }
    } else {
        CBattleResult* pResult = GetForceElement()->GetFreeBattleResult();
        if (pResult) {
            pResult->AddSeaBattle(
                static_cast<EForce>(pInvadeFleet->GetForceID()),
                static_cast<EForce>(pTargetFleet->GetForceID()),
                pWinData->GetFleet()->GetID() == pInvadeFleet->GetID());
        }
    }

    EForce eWinForce = static_cast<EForce>(pWinData->GetFleet()->GetForceID());
    if (eWinForce != INVALID_FORCE) {
        uint32_t dwLoot = pLoseData->CalcLoot();
        if (dwLoot > 0) {
            if (pWinData->IsPlayerRelated()) {
                ShowCommanderMessage(pWinCmd, g_anMsgSeaLoot, LongToString(dwLoot));
            }
            int nLocalFleet = GetLocalFleetByFleetID(pWinData->GetFleet()->GetID());
            if (nLocalFleet != 7) {
                GetLocalFleet(nLocalFleet)->AddMoney(static_cast<int>(dwLoot));
            } else {
                GetForceByID(eWinForce)->AddMoney(dwLoot);
            }
        }
    } else {
        pWinData->CaptureShips(pLoseData);
    }

    EForce eLoseForce = static_cast<EForce>(pLoseData->GetFleet()->GetForceID());
    if (eLoseForce != INVALID_FORCE && !bFlee) {
        GetTownElement()->DecreaseShareByBattleArea(eLoseForce, &static_cast<const SPoint&>(pWinData->GetFleet()->GetPos()), eWinForce);
    }

    if (bFlee != 1) {
        GetForceElement()->AddPowerByBattle(eWinForce, eLoseForce);
    }

    if (pLoseData->GetFleet()->CompactShips() > 0) {
        pLoseData->GetFleet()->OnBattleEnd(0);
    } else {
        pLoseData->GetFleet()->Dissolve(0);
    }

    if (pWinData->GetFleet()->CompactShips() > 0) {
        pWinData->GetFleet()->OnBattleEnd(1);
    } else {
        pWinData->GetFleet()->Dissolve(0);
    }
}

// FUNCTION: DK4HD 0x140125650
void ExecAutoTownBattle(CFleet* pFleet, CTown* pTown, EForce eTargetForce) {
    if (GetMobileShipElement()->GetCurrentTown() == pTown->GetID()) {
        return;
    }

    EForce eFleetForce = static_cast<EForce>(pFleet->GetForceID());
    if (eTargetForce != INVALID_FORCE) {
        if (pFleet->IsPlayerForce()) {
            ShowCommanderMessage(static_cast<CPerson*>(pFleet->GetLeaderPerson()), g_anMsgTownAttackStart, pTown->GetName());
        } else if (eTargetForce == GetPlayerForceID() && eFleetForce != INVALID_FORCE) {
            ShowTownBattleMessage(0x64, pTown->GetName(), GetForceByID(eFleetForce)->GetName());
        }
    } else {
        if (pFleet->IsPlayerForce()) {
            pTown->SetHostile(1);
            ShowCommanderMessage(static_cast<CPerson*>(pFleet->GetLeaderPerson()), g_anMsgTownBombardStart, pTown->GetName());
        } else if (pTown->GetPlayerShare() > 0) {
            if (eFleetForce != INVALID_FORCE) {
                ShowTownBattleMessage(0x166, pTown->GetName(), GetForceByID(eFleetForce)->GetName());
            } else {
                CPerson* pCmd = static_cast<CPerson*>(pFleet->GetLeaderPerson());
                if (pCmd) {
                    ShowTownBattleMessage(0x65, pTown->GetName(), pCmd->GetFirstAndLastName());
                }
            }
        }
    }

    int bPlayerShare = (pTown->GetPlayerShare() > 0);
    int nInitArmament = pTown->GetDevelop(static_cast<ETownDevelop>(1));
    int nArmBonus = nInitArmament / 10 - 1;
    int nGunType = 1;
    int nTownGunSkill = Clamp<int>(1, pTown->GetDevelop(static_cast<ETownDevelop>(1)) / 20 + 1, 500);
    int nGunCount = Clamp<int>(0, pTown->GetDevelop(static_cast<ETownDevelop>(1)) / 3000, 3);
    int nTownDamage = CalcTownGunPower(nGunType, nGunCount);

    CBattleFleet cBattleFleet(pFleet);
    CPerson* pCommander = static_cast<CPerson*>(pFleet->GetLeaderPerson());

    int nResult = 2;
    int bSpecial = 0;

    do {
        int nPrevTier = 0;
        if (nInitArmament > 0) {
            nPrevTier = (pTown->GetDevelop(static_cast<ETownDevelop>(1)) + nArmBonus) * 10 / nInitArmament;
        }

        EFleetShip eTargetSlot = cBattleFleet.GetRandomAliveShip();
        if (eTargetSlot == INVALID_FLEETSHIP) {
            nResult = 1;
            bSpecial = 0;
            break;
        }

        CBattleShip* pTargetShip = cBattleFleet.GetShip(eTargetSlot);
        if (GetRandom(300) <= MaxInt(1, nTownGunSkill - pTargetShip->GetSpeed() - cBattleFleet.GetNavSkill() / 5)) {
            pTargetShip->SubDurability(nTownDamage);
            if (pCommander) {
                pCommander->AddPhysicalExp(static_cast<uint32_t>(10), 1);
            }
            if (pTargetShip->GetDurability() <= 0) {
                cBattleFleet.GetCommander()->AddExp(static_cast<uint32_t>(50), static_cast<uint32_t>(50), 1);
                cBattleFleet.SinkShip(eTargetSlot);
                if (IsFlagship(eTargetSlot)) {
                    nResult = 1;
                    bSpecial = 0;
                }
            }
        }

        if (nResult == 2) {
            for (EFleetShip eFleetShip = FLEETSHIP_MIN; nResult == 2 && eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                CBattleShip* pShip = cBattleFleet.GetShip(eFleetShip);
                if (pShip->IsAlive()) {
                    int bHit = (GetRandom(500) <= cBattleFleet.GetGunSkill());
                    int nExp = bHit ? 20 : 5;
                    if (bHit) {
                        int nDamage = pShip->GetGunAttack();
                        pTown->SubArmament(nDamage);
                        if (pTown->GetDevelop(static_cast<ETownDevelop>(1)) <= 0) {
                            nExp += 50;
                            nResult = 0;
                            bSpecial = 0;
                        }
                    }
                    if (pCommander) {
                        pCommander->AddPhysicalExp(static_cast<uint32_t>(nExp), 1);
                    }
                }
            }
        }

        if (nResult == 2) {
            CBattleShip* pFlagship = cBattleFleet.GetShip(FLEETSHIP_MIN);
            if (pFlagship->GetCrew() <= 0) {
                nResult = 1;
                bSpecial = 0;
            } else if (pFlagship->GetDurability() <= 30) {
                nResult = 1;
                bSpecial = 1;
            } else if (nInitArmament > 0) {
                int nCurTier = (pTown->GetDevelop(static_cast<ETownDevelop>(1)) + nArmBonus) * 10 / nInitArmament;
                if (nCurTier < nPrevTier) {
                    if (GetRandom(100) < (pCommander ? pCommander->GetSkill(static_cast<ESkill>(7)) / 12 : 0)) {
                        nResult = 0;
                        bSpecial = 1;
                    }
                }
            }
        }
    } while (nResult == 2);

    if (bPlayerShare) {
        if (nResult == 1) {
            if (!bSpecial) {
                ShowTownBattleMessage(0x5F);
            } else {
                ShowTownBattleMessage(0x60);
            }
        } else {
            if (!bSpecial) {
                ShowTownBattleMessage(0x61, pTown->GetName());
            } else {
                ShowTownBattleMessage(0x62, pTown->GetName());
            }
        }
    } else if (pFleet->IsPlayerForce()) {
        if (pCommander) {
            if (nResult == 0) {
                if (!bSpecial) {
                    ShowCommanderMessage(pCommander, g_anMsgTownWinCapture);
                } else {
                    ShowCommanderMessage(pCommander, g_anMsgTownWinSurrender, pTown->GetName());
                }
            } else {
                if (!bSpecial) {
                    ShowCommanderMessage(pCommander, g_anMsgTownLoseDefeat);
                } else {
                    ShowCommanderMessage(pCommander, g_anMsgTownLoseRetreat);
                }
            }
        }
    } else {
        CBattleResult* pResult = GetForceElement()->GetFreeBattleResult();
        if (pResult) {
            if (eTargetForce != INVALID_FORCE) {
                pResult->AddTownAttackByForce(eTargetForce, pTown->GetID(), static_cast<EForce>(pFleet->GetForceID()), nResult == 1);
            } else {
                pResult->AddTownAttack(static_cast<EForce>(pFleet->GetForceID()), pTown->GetID(), nResult == 0);
            }
        }
    }

    if (nResult == 0) {
        pTown->DecreaseShareByCapture(eFleetForce);
    }

    if (pFleet->CompactShips() > 0) {
        pFleet->OnTownBattleEnd(nResult == 0, pTown->GetID());
    } else {
        pFleet->Dissolve(0);
    }

    int nCurArmament = pTown->GetDevelop(static_cast<ETownDevelop>(1));
    pTown->AddArmament((nInitArmament - nCurArmament) * 6 / 10);
}

// FUNCTION: DK4HD 0x1401264c0
CPerson* CBattleFleet::GetCommander() const {
    return static_cast<CPerson*>(m_pFleet->GetLeaderPerson());
}

// FUNCTION: DK4HD 0x140126510
CBattleShip* CBattleFleet::GetShip(EFleetShip eSlot) {
    return &m_aShip[eSlot];
}

// FUNCTION: DK4HD 0x140126540
ETown CMobileShipElement::GetCurrentTown() const {
    return (ETown)m_byTown.Get();
}

// FUNCTION: DK4HD 0x140126590
int CBattleShip::GetCrew() const {
    return m_nCrew;
}

// FUNCTION: DK4HD 0x1401265b0
int CBattleShip::GetDodgeStat() const {
    return m_nDodge;
}

// FUNCTION: DK4HD 0x1401265d0
int CBattleShip::GetDurability() const {
    return m_nDurability;
}

// FUNCTION: DK4HD 0x1401265f0
int CBattleFleet::GetFatigue() const {
    return reinterpret_cast<const CFleet*>(m_pFleet)->GetFatigue();
}

// FUNCTION: DK4HD 0x140126640
CFleet* CBattleFleet::GetFleet() const {
    return m_pFleet;
}

// FUNCTION: DK4HD 0x140126660
int CBattleFleet::GetGunSkill() const {
    return m_nGunSkill;
}

// FUNCTION: DK4HD 0x140126680
int CBattleFleet::GetLuck() const {
    return m_nLuck;
}

// FUNCTION: DK4HD 0x1401266a0
const char* CBattleShip::GetName() const {
    CShip* pShip = GetShip();
    if (pShip) {
        return pShip->GetName();
    }
    return nullptr;
}

// FUNCTION: DK4HD 0x140126760
int CTradingItem::GetBasePrice() const {
    return m_wBasePrice.Get();
}

// FUNCTION: DK4HD 0x1401267f0
EFleetShip CBattleFleet::GetRandomAliveShip() {
    int nCount = 0;
    EFleetShip aeFleetShipIndex[NUM_FLEETSHIP];
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        if (m_aShip[eFleetShip].IsAlive()) {
            aeFleetShipIndex[nCount] = eFleetShip;
            ++nCount;
        }
    }
    if (nCount > 0) {
        return aeFleetShipIndex[GetRandom(nCount)];
    }
    return INVALID_FLEETSHIP;
}

// FUNCTION: DK4HD 0x140126910
CShip* CBattleShip::GetShip() const {
    return GetShipByID(m_eShip);
}

// FUNCTION: DK4HD 0x140126950
int CBattleShip::GetShipID() const {
    return m_eShip;
}

// FUNCTION: DK4HD 0x140126970
int CBattleFleet::GetNavSkill() const {
    return m_nNavSkill;
}

// FUNCTION: DK4HD 0x140126990
int CBattleFleet::GetSwordSkill() const {
    return m_nSwordSkill;
}

// FUNCTION: DK4HD 0x1401269b0
void CBattleFleet::CaptureShips(CBattleFleet* pLoser) {
    int aeShip[NUM_FLEETSHIP];
    int nCount = 0;
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CBattleShip* pShip = pLoser->GetShip(eFleetShip);
        if (pShip->IsValid() && pShip->IsBoarded()) {
            CShip* pOrigShip = GetShipByID((EShip)pShip->GetShipID());
            aeShip[nCount] = pOrigShip->GetShipTypeID() + 100;
            ++nCount;
        }
    }

    int nIdx = 0;
    if (nCount > 0) {
        for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            CBattleShip* pShip = &m_aShip[eFleetShip];
            if (!pShip->IsValid()) {
                m_pFleet->AddShip(aeShip[nIdx++], eFleetShip);
                --nCount;
                if (nCount <= 0) {
                    break;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140126c00
int CBattleShip::IsAlive() const {
    return IsValid() && !m_bBoarded;
}

// FUNCTION: DK4HD 0x140126c70
int CBattleShip::IsValid() const {
    return (m_eShip != INVALID_SHIP) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140126d20
int CBattleFleet::IsPlayerRelated() const {
    return m_pFleet->IsPlayerForce();
}

// FUNCTION: DK4HD 0x140126d70
int CBattleShip::IsBoarded() const {
    return m_bBoarded;
}

// FUNCTION: DK4HD 0x140126d90
int SByteValGun1::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140126e10
void CBattleShip::SetCrew(int nVal) {
    m_nCrew = nVal;
    if (m_nCrew <= 0 && GetFigureHead() == 11) {
        m_nCrew = 1;
    }
}

// FUNCTION: DK4HD 0x140126e90
void CBattleShip::SetDurability(int nVal) {
    m_nDurability = nVal;
    if (m_nDurability <= 0) {
        switch (GetFigureHead()) {
        case 7:
        case 11:
            m_nDurability = 1;
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140126f20
int SByteValGun2::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140126f40
void CBattleFleet::SinkShip(EFleetShip eSlot) {
    m_pFleet->RemoveShip(eSlot);
    m_aShip[eSlot].Clear();
}

// FUNCTION: DK4HD 0x140126fb0
void CTown::SubArmament(int nDelta) {
    AddArmament(-nDelta);
}

// FUNCTION: DK4HD 0x140127000
void CBattleShip::SetBoarded() {
    m_bBoarded = 1;
}

// FUNCTION: DK4HD 0x140127020
int SByteValGun3::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140127040
int SByteValGun4::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140127060
int SWordValGun::Get() const {
    return m_wVal;
}
