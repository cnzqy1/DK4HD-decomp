#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define CreateGoodwill(a,b,c,d) CreateGoodwill(int, int, int, int)
#define CreateMakeAlliance(a,b,c,d,e) CreateMakeAlliance(int, int, int, int, int)
#define CreateBreakAlliance(a,b,c,d) CreateBreakAlliance(int, int, int, int)
#define CreateCeasefire(a,b,c,d) CreateCeasefire(int, int, int, int)
#define CreateDeclareWar(a,b,c,d) CreateDeclareWar(int, int, int, int)
#define CreateBuyShare(a,b,c,d,e) CreateBuyShare(int, int, int, int, int)
#define CreateSpreadRumor(a,b,c,d,e) CreateSpreadRumor(int, int, int, int, int)
#include "Force.h"
#undef CreateGoodwill
#undef CreateMakeAlliance
#undef CreateBreakAlliance
#undef CreateCeasefire
#undef CreateDeclareWar
#undef CreateBuyShare
#undef CreateSpreadRumor

enum ETownDevelop : int;
enum ESkill : int;
enum EAbility : int;
enum ECountry : int;
enum EInfoLevel : int;

struct FixTownShare {
    uint8_t force;
    uint8_t share;
    EForce GetForce() const;
};

class CTown : public CObject {
public:
    ESeaArea GetSeaArea() const;
    int GetDevelop(ETownDevelop eDev) const;
    ETown GetID() const;
    int IsCapital() const;
    int IsPatrollable() const;
    uint32_t CanContract(EForce eForce) const;
    uint32_t IsHostileToAnyHolder(EForce eForce) const;
    uint32_t GetConnectTowns(ETown* paeOut) const;
    int GetShare(EForce eForce) const;
    uint32_t CanIncreaseShare(EForce eForce, int nFlag) const;
    int IsHomeTown() const;
    uint32_t HasShareOnlyForce(EForce eForce1, EForce eForce2) const;
    FixTownShare* GetShareSlot(int nSlot);
    uint32_t GetOtherShareForces(EForce eForce, EForce* paeOut, int bFlag) const;
    void EraseShare(EForce eForce);
};

class CTownElement {
public:
    CTown* GetTown(int eTown);
    int FindTowns(ETown* paeOut, int (*pfnPred)(CTown*, const void*), const void* pParam);
    int GetConnectShareTowns(ETown* paeOut, ETown eHomeTown, EForce eForce, ESeaArea eSeaArea);
    int GetConnectContractTowns(ETown* paeOut, ETown eHomeTown, EForce eForce, ESeaArea eSeaArea);
    int GetConnectTownsInSeaArea(ETown* paeOut, ETown eHomeTown, ESeaArea eSeaArea);
    int GetShareTownCount(EForce eForce, ESeaArea eSeaArea);
};


class CPerson : public CObject {
public:
    EPerson GetID() const;
    ECountry GetCountry() const;
    int GetSkill(ESkill eSkill) const;
    int GetAbility(EAbility eAbility) const;
    EInfoLevel GetInfoLevel() const;
    EForce GetForce() const;
    void SetForce(EForce eForce);
};

class CPersonElement {
public:
    CPerson* GetPlayerPerson();
};

class CPlayerPerson {
public:
    int HasProofItem(int eSeaArea) const;
    const char* GetForceName() const; // 0x14010a420

    uint8_t m_pad00[0x65];
    char    m_szForceName[19]; // +0x65
};


class CForceFailure;

// FUNCTION: DK4HD 0x140109bb0
EFleetOrder FleetOrderFromByte(const uint8_t& r) {
    return (EFleetOrder)r;
}

// FUNCTION: DK4HD 0x140109bd0
static EForce ForceFromByte(const uint8_t& r) {
    return (EForce)r;
}

// FUNCTION: DK4HD 0x140109bf0
static uint8_t ForceToByte(const EForce& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x140109c10
static EForcePolicy ForcePolicyFromByte(const uint8_t& r) {
    return (EForcePolicy)r;
}

// FUNCTION: DK4HD 0x140109c30
static uint8_t ForcePolicyToByte(const EForcePolicy& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x140109c50
static uint8_t ForceAttitudeToByte(const int& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x140109c70
static int ForceAttitudeFromByte(const uint8_t& r) {
    return r;
}

// FUNCTION: DK4HD 0x140109c90
static uint8_t ForceFailKindToByte(const int& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x140109cb0
static uint16_t ForcePowerToWord(const int& r) {
    return (uint16_t)r;
}

// FUNCTION: DK4HD 0x140109cd0
static int ForcePowerFromWord(const uint16_t& r) {
    return r;
}

// FUNCTION: DK4HD 0x140109cf0
EForceKind ForceKindFromByte(const uint8_t& r) {  // external: emitted though unreferenced, as in the original
    return (EForceKind)r;
}

// FUNCTION: DK4HD 0x140109d10
static EForceRelation ForceRelationFromByte(const uint8_t& r) {
    return (EForceRelation)r;
}

// FUNCTION: DK4HD 0x140109d30
static uint8_t ForceRelationToByte(const EForceRelation& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x14010cb90
static EPerson PersonFromByte(const uint8_t& r) {
    return (EPerson)r;
}

// FUNCTION: DK4HD 0x14010dc00
static ETown TownFromByte(const uint8_t& r) {
    return (ETown)r;
}

// FUNCTION: DK4HD 0x14010dc20
static uint8_t TownToByte(const ETown& r) {
    return (uint8_t)r;
}

// FUNCTION: DK4HD 0x14010dc40
static uint8_t TradingItemToByte(const int& r) {
    return (uint8_t)r;
}

class CFleet : public CObject {
public:
    int Dissolve(int bFlag);                            // 0x1400ef0d0 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    int GetDestTown() const;                            // 0x1400f0be0 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int GetLeaderPersonId() const;
    int GetLastTown() const;
    int GetOrder() const; // 0x1400c4dc0
};

class CFleetElement;

class CShipType {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual uint32_t GetPrice() const; // +0x20
};

class CShipTypeElement {
public:
    int GetShipTypesByArea(int eSeaArea, int* paeOut) const;
};

class CShip {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual uint32_t GetPrice() const; // +0x20
};

class CShipElement {
public:
    int GetNpcShipsByType(int eShipType, int* paeOut);
    CShip* GetShip(int eShip);
};


class CWorldData {
public:
    int GetMonth() const;
    int GetTime() const;
};


struct SCalendar {
public:
    int IsMonthStart() const; // 0x14010c040
    int IsHalfYearStart() const; // 0x1400f8ce0 (Fleet.cpp)

    uint8_t m_pad00[0x0C];
    int     m_nMonth; // +0x0C
    uint8_t m_pad10[0x0C];
    int     m_nMonthPhase;   // +0x1C
};

class CSaveDataFile {
public:
    uint64_t ReadByte(unsigned char* pVal, unsigned long dwVersion);
    uint64_t Read(unsigned short* pVal, unsigned int dwVersion);
    int ReadDword(unsigned int* pVal, unsigned int dwVersion);
    uint64_t WriteByte(const unsigned char* pVal, unsigned long dwVersion);
    uint64_t Write(const unsigned short* pVal, unsigned int dwVersion);
    int WriteDword(const unsigned int* pVal, unsigned int dwVersion);
};

class CDk4Game {
public:
    int GetScenario() const;
    void SetEndMode(int nReason);
};

class CSound {
public:
    void PlaySe(int nId, int nArg2, int nArg3, float fArg4);
};

extern CDk4Game g_Dk4Game;
extern CSound g_Sound;

extern CFleet* GetFleet(int eFleet);
extern CForceFailure* GetForceFailure(int eSeaArea);
extern CPerson* GetPerson(int ePerson);
extern CShipType* GetShipType(int eShipType);
extern CForceElement* GetForceElement();
extern CFleetElement* GetFleetElement();
extern CTownElement* GetTownElement();
extern CPersonElement* GetPersonElement();
extern CSchemeElement* GetSchemeElement();
extern CShipElement* GetShipElement();
extern CShipTypeElement* GetShipTypeElement();
extern CWorldData* GetWorldData();
extern int GetPlayerForceIdHelper();
extern const char* GetFixForceName(int eForce);
extern int ClampInt(int nMin, int nVal, int nMax);
extern int GetCrtRandMod(int nMax);
extern char* LongToString(int nVal);
extern const char* GetMessageText(int nId);
extern void ShowNarrationMessageId(int nId, ...);
extern void ShowNarrationMessage(const char* szFmt, ...);

extern void fn_1400ed120(void* pFleet, int eOrder, int eTown);
extern void fn_1400eda40(void* pFleet);
extern int fn_1400ef3f0(void* pFleet, int nSlot);
extern void fn_1400efbd0(void* pFleetElem, int eForce);
extern int fn_1400f27d0(void* pFleetElem, int eForce, void* paeOut);
extern int fn_1400f4e30(void* pFleet);
extern int fn_1400f5240(void* pFleet);
extern int fn_1400f8ef0(void* pFleet);


extern CForce* GetForce(int eForce);  // 0x14008c7a0
extern CForce* GetPlayerForce();      // 0x14008c850
CTown* GetTownByID(int eTown);  // 0x1400a8330 (DeckRemodel.cpp)
#define Force_GetTown(e) GetTownByID((int)(e))
CShip* GetShipByID(int eShip);  // 0x1400a8110 (DeckRemodel.cpp)
#define Force_GetShip(e) GetShipByID((int)(e))
CPerson* GetPlayerPersonLocal();  // 0x14009bde0 (DeckPersonnel.cpp)
#define Force_GetPlayerData() ((CPlayerPerson*)GetPlayerPersonLocal())

static const char* s_aszRelationName[NUM_FORCERELATION] = {
    "\x92\xca\x8f\xed",
    "\x93\xaf\x96\xbf\x92\x86",
    "\x8c\xf0\x90\xed\x92\x86",
};

struct SExpandableData {
    EForce eForce;
};

struct SBribe {
    ETown  eTown;
    EForce eForce;
};

class CForceFleet {
public:
    void Init(EForce eForce);
    int GetCount() const;
    int IsOrdered(int nIndex) const;
    CFleet* GetFleet(int nIndex) const;
    void Command(int nIndex, EFleetOrder eOrder, ETown eTown);
    int IsRemain() const;
    int GetNextIndex() const;
    int GetRandomIndex() const;

    EFleet m_aeFleet[NUM_FLEET];   // +0x000
    int    m_abOrdered[NUM_FLEET]; // +0x114
    int    m_nCount;                  // +0x228
    int    m_nOrderedCount;           // +0x22C
};
static_assert(sizeof(CForceFleet) == 0x230, "CForceFleet size must be 0x230");

class CEnemyForce {
public:
    void Init(EForce eForce);
    int GetCount() const;
    int IsEnemy(EForce eForce) const;

    EForce m_aeForce[NUM_FORCE]; // +0x00
    int    m_nCount;                // +0x64
};
static_assert(sizeof(CEnemyForce) == 0x68, "CEnemyForce size must be 0x68");

// FUNCTION: DK4HD 0x14010b8b0
static EBattleResult& operator++(EBattleResult& r) {
    r = (EBattleResult)(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x14010b8e0
static EFleet& operator++(EFleet& r) {
    r = (EFleet)(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x14010b910
static EForce& operator++(EForce& r) {
    r = (EForce)(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x14010b940
static EPerson& operator++(EPerson& r) {
    r = (EPerson)(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x14010b970
static ESeaArea& operator++(ESeaArea& r) {
    r = (ESeaArea)(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x14010b9a0
static ETown& operator++(ETown& r) {
    r = (ETown)(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x14010b9d0
static ETownShare& operator++(ETownShare& r) {
    r = (ETownShare)(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x140106070
uint32_t MinUInt(uint32_t a, uint32_t b) {
    return (a < b) ? a : b;
}

// FUNCTION: DK4HD 0x1401060d0
void CForceFailure::Set(EForce eForce, int eKind, ETown eTown, int nTradingItem) {
    m_byForce = ForceToByte(eForce);
    m_byKind = ForceFailKindToByte(eKind);
    m_byTown = TownToByte(eTown);
    m_byTradingItem = TradingItemToByte(nTradingItem);
}

// FUNCTION: DK4HD 0x140106170
void CBattleResult::AddSeaBattle(EForce eForce1, EForce eForce2, int bFlag) {
    if (eForce1 != INVALID_FORCE && eForce2 != INVALID_FORCE) {
        m_byForce = ForceToByte(eForce1);
        m_byTargetForce = ForceToByte(eForce2);
        m_byTown = INVALID_TOWN;
        m_Flags.Set(0, bFlag);
        SetCurrentMonth();
    }
}

// FUNCTION: DK4HD 0x140106230
void CBattleResult::AddTownAttackByForce(EForce eForce, ETown eTown, EForce eTargetForce, int bFlag) {
    if (eForce != INVALID_FORCE && eTown != INVALID_TOWN && eTargetForce != INVALID_FORCE) {
        m_byForce = ForceToByte(eForce);
        m_byTown = TownToByte(eTown);
        m_byTargetForce = ForceToByte(eTargetForce);
        m_Flags.Set(0, bFlag);
        SetCurrentMonth();
    }
}

// FUNCTION: DK4HD 0x140106300
void CBattleResult::AddTownAttack(EForce eForce, ETown eTown, int bFlag) {
    if (eForce != INVALID_FORCE && eTown != INVALID_TOWN) {
        m_byForce = ForceToByte(eForce);
        m_byTargetForce = INVALID_FORCE;
        m_byTown = TownToByte(eTown);
        m_Flags.Set(0, bFlag);
        SetCurrentMonth();
    }
}

// FUNCTION: DK4HD 0x1401063c0
void CForce::AddAttitude(EForce eForce, int nDelta) {
    if (eForce != GetID()) {
        if (IsLowerID(eForce)) {
            m_abyAttitude[eForce] = ForceAttitudeToByte(ClampInt(0, m_abyAttitude[eForce] + nDelta, 100));
            UpdatePolicy();
            ::GetForce((int)eForce)->UpdatePolicy();
        } else {
            ::GetForce((int)eForce)->AddAttitude(GetID(), nDelta);
        }
    }
}

// FUNCTION: DK4HD 0x1401064d0
void CForce::AddMoney(int nDelta) {
    if (nDelta > 0) {
        m_dwMoney = MinUInt(m_dwMoney + nDelta, 99999999);
    } else {
        uint32_t dwSub = (uint32_t)(-nDelta);
        if (m_dwMoney < dwSub) {
            m_dwMoney = 0;
        } else {
            m_dwMoney -= dwSub;
        }
    }
}

// FUNCTION: DK4HD 0x140106580
void CForce::AddSeaPower(ESeaArea eSeaArea, int nDelta) {
    if (nDelta != 0) {
        m_awSeaPower[eSeaArea] = ForcePowerToWord(ClampInt(0, m_awSeaPower[eSeaArea] + nDelta, 9999));
    }
}

// FUNCTION: DK4HD 0x140106610
void CForceElement::AddPowerByBattle(EForce eWinner, EForce eLoser) {
    if (eWinner != INVALID_FORCE && eLoser != INVALID_FORCE) {
        CForce* pLoser = Get((int)eLoser);
        ETown eHomeTown = pLoser->GetHomeTownID();
        if (eHomeTown != INVALID_TOWN) {
            ESeaArea eSeaArea = Force_GetTown(eHomeTown)->GetSeaArea();
            CForce* pWinner = Get((int)eWinner);
            int nPrevPower = pWinner->GetSeaPower(eSeaArea);
            int nGain = pLoser->GetSeaPower(eSeaArea) / 50;
            switch (g_Dk4Game.GetScenario()) {
            case 1:
            case 4:
                nGain *= 2;
                break;
            }
            pWinner->AddSeaPower(eSeaArea, nGain);
            if (eWinner == GetPlayerForceID()) {
                int nDiff = pWinner->GetSeaPower(eSeaArea) - nPrevPower;
                if (nDiff > 0) {
                    ShowNarrationMessageId(0x12A, LongToString(nDiff));
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401067b0
int CForce::SetPolicyWar(EForce eTarget) {
    int bChanged = (m_byPolicy != FORCEPOLICY_WAR) ? 1 : 0;
    m_byPolicy = ForcePolicyToByte(FORCEPOLICY_WAR);
    m_byPolicyTarget = ForceToByte(eTarget);
    return bChanged;
}

// FUNCTION: DK4HD 0x140106850
int CForce::SetPolicyExpand() {
    int bChanged = (m_byPolicy != FORCEPOLICY_EXPAND) ? 1 : 0;
    m_byPolicy = ForcePolicyToByte(FORCEPOLICY_EXPAND);
    m_byPolicyTarget = INVALID_FORCE;
    return bChanged;
}

// FUNCTION: DK4HD 0x1401068e0
int CForce::SetPolicyNormal() {
    int bChanged = (m_byPolicy != FORCEPOLICY_NORMAL) ? 1 : 0;
    m_byPolicy = ForcePolicyToByte(FORCEPOLICY_NORMAL);
    m_byPolicyTarget = INVALID_FORCE;
    return bChanged;
}

// FUNCTION: DK4HD 0x140106970
void CForce::CheckCeasefire() {
    EForce aeWarForce[NUM_FORCE];
    int nCount = GetWarForces(aeWarForce, (EForce)GetPlayerForceIdHelper());
    for (int i = 0; i < nCount; ++i) {
        EForce eWarForce = aeWarForce[i];
        if (GetCrtRandMod(10) == 0 && CanEndWarNaturally(eWarForce)) {
            SetRelation(eWarForce, FORCERELATION_NORMAL, INVALID_FORCE);
            AddAttitude(eWarForce, GetCrtRandMod(10) + 26);
            if (IsKnown() > 0 && ::GetForce(eWarForce)->IsKnown() > 0) {
                g_Sound.PlaySe(1, 2, 1, 0.0f);
                ShowNarrationMessageId(0x17F, GetName(), ::GetForce(eWarForce)->GetName());
            }
        }
    }
    if (GetRelation((EForce)GetPlayerForceIdHelper()) == FORCERELATION_WAR) {
        ESeaArea eHomeSeaArea = GetHomeSeaArea();
        if (GetSeaPower(eHomeSeaArea) < GetPlayerForce()->GetSeaPower(eHomeSeaArea) / 2 && GetCrtRandMod(20) == 0) {
            CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
            if (pScheme != 0) {
                pScheme->CreateCeasefire(GetID(), GetLeaderID(), (EForce)GetPlayerForceIdHelper(), GetCrtRandMod(5) + 5);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140106d50
static uint8_t BitMask8(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x140106da0
void CForce::ClearPactTarget(EForce eForce) {
    if (!IsPlayerForce() && eForce == (EForce)GetPlayerForceIdHelper()) {
        m_byPactTarget = INVALID_FORCE;
    }
}

// FUNCTION: DK4HD 0x140106e00
int CForce::CanStub1(EForce eForce) {
    (void)eForce;
    return 1;
}

// FUNCTION: DK4HD 0x140106e20
int CForce::CanEndWarNaturally(EForce eForce) {
    if (!IsPlayerForce()) {
        if (IsAlliedWithPlayer() && GetPactTarget() == eForce) {
            return 0;
        }
        if (eForce != (EForce)GetPlayerForceIdHelper()) {
            CForce* pForce = ::GetForce((int)eForce);
            if (pForce->IsAlliedWithPlayer() && pForce->GetPactTarget() == GetID()) {
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x140106f00
int CForce::CanStub2(EForce eForce) {
    (void)eForce;
    return 1;
}

// FUNCTION: DK4HD 0x140106f20
int CForce::CanStub3(EForce eForce, int nVal) {
    (void)eForce;
    (void)nVal;
    return 1;
}

// FUNCTION: DK4HD 0x140106f40
void CForce::ReturnWarFleetsToHome() {
    EForce eForce = GetID();
    for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
        CFleet* pFleet = ::GetFleet(eFleet);
        if (pFleet->IsValid() && (EForce)pFleet->GetForceID() == eForce) {
            switch (reinterpret_cast<const CFleet*>(pFleet)->GetOrder()) {
            case FLEETORDER_ATTACK_PLAYER:
            case FLEETORDER_PATROL:
            case FLEETORDER_ATTACK_TOWN:
            case FLEETORDER_ROAM:
            case FLEETORDER_PIRATE:
                fn_1400eda40(pFleet);
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140107050
void CForce::OnShareChanged(ETown eTown, int nDeltaShare, int nNewShare, EForce eOtherForce) {
    CTown* pTown = Force_GetTown(eTown);
    AddSeaPower(pTown->GetSeaArea(), (nDeltaShare * (pTown->GetDevelop((ETownDevelop)0) + pTown->GetDevelop((ETownDevelop)1) + 1000)) / 2000);
    if (nDeltaShare < 0 && eOtherForce != INVALID_FORCE && eOtherForce != GetID()) {
        AddAttitude(eOtherForce, (nNewShare > 0) ? -1 : -10);
    }
    if (nNewShare <= 0) {
        OnShareLost(eTown);
    }
}

// FUNCTION: DK4HD 0x140107190
static int PredHasOtherShare(CTown* pTown, const void* pParam) {
    EForce eForce = *(EForce*)pParam;
    EForce aeForce[2];
    if ((int)pTown->GetOtherShareForces(eForce, aeForce, 1) > 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140107220
static int PredExpandable(CTown* pTown, const void* pParam) {
    SExpandableData* pData = (SExpandableData*)pParam;
    if (pTown->CanContract(pData->eForce)) {
        ESeaArea eSeaArea = pTown->GetSeaArea();
        ETown aeConnectTown[8];
        int nCount = pTown->GetConnectTowns(aeConnectTown);
        if (nCount > 0) {
            for (int i = 0; i < nCount; ++i) {
                CTown* pConnectTown = Force_GetTown(aeConnectTown[i]);
                if (pConnectTown->GetSeaArea() == eSeaArea && pConnectTown->GetShare(pData->eForce) > 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140107390
static int PredPatrolTown(CTown* pTown, const void* pParam) {
    if (!pTown->IsPatrollable()) {
        return 0;
    }
    EForce eForce = *(EForce*)pParam;
    if (pTown->IsHostileToAnyHolder(eForce)) {
        ETown aeConnectTown[8];
        int nCount = pTown->GetConnectTowns(aeConnectTown);
        for (int i = 0; i < nCount; ++i) {
            if (Force_GetTown(aeConnectTown[i])->GetShare(eForce) > 0) {
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401074d0
void CForceFleet::Command(int nIndex, EFleetOrder eOrder, ETown eTown) {
    fn_1400ed120(::GetFleet(m_aeFleet[nIndex]), (int)(eOrder), (int)(eTown));
    m_abOrdered[nIndex] = 1;
    ++m_nOrderedCount;
}

// FUNCTION: DK4HD 0x140107580
void CForce::CheckOverlordWar(EForce eForce) {
    if (GetOverlord() == eForce) {
        ClearOverlord();
    }
}

// FUNCTION: DK4HD 0x1401075e0
int CForce::SellShipForFunds() {
    EForce eForce = GetID();
    EPerson eLeader = GetLeaderID();
    EFleet aeLoneLocalFleet[NUM_FLEET];
    int nLoneCount = 0;
    for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
        CFleet* pFleet = ::GetFleet(eFleet);
        if (pFleet->IsValid() && (EForce)pFleet->GetForceID() == eForce && (EPerson)pFleet->GetLeaderPersonId() != eLeader) {
            int nSlot = fn_1400f4e30(pFleet);
            if (nSlot != 6 && nSlot != 0) {
                int nPrice = fn_1400ef3f0(pFleet, nSlot);
                AddMoney(nPrice);
                return 1;
            } else {
                aeLoneLocalFleet[nLoneCount++] = eFleet;
            }
        }
    }
    EFleet eLeaderFleet = INVALID_FLEET;
    for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
        CFleet* pFleet = ::GetFleet(eFleet);
        if (pFleet->IsValid() && (EForce)pFleet->GetForceID() == eForce && (EPerson)pFleet->GetLeaderPersonId() != eLeader) {
            eLeaderFleet = eFleet;
            break;
        }
    }
    if (eLeaderFleet != INVALID_FLEET) {
        CFleet* pFleet = ::GetFleet(eLeaderFleet);
        int nSlot = fn_1400f4e30(pFleet);
        if (nSlot != 6 && nSlot != 0) {
            int nPrice = fn_1400ef3f0(pFleet, nSlot);
            AddMoney(nPrice);
            return 1;
        }
    }
    if (nLoneCount > 0) {
        CFleet* pFleet = ::GetFleet(aeLoneLocalFleet[GetCrtRandMod(nLoneCount)]);
        int nPrice = fn_1400ef3f0(pFleet, 0);
        pFleet->Dissolve(0);
        AddMoney(nPrice);
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401079d0
void CForce::Think() {
    EForcePolicy ePolicy = GetPolicy();
    EForce eThisForce = GetID();
    CForceFleet cForceFleet;
    cForceFleet.Init(eThisForce);

    if (ePolicy == FORCEPOLICY_NORMAL) {
        for (int i = 0; i < cForceFleet.GetCount(); ++i) {
            if (cForceFleet.IsOrdered(i)) {
                continue;
            }
            CFleet* pFleet = cForceFleet.GetFleet(i);
            if (reinterpret_cast<const CFleet*>(pFleet)->GetOrder() == FLEETORDER_PATROL ||
                (reinterpret_cast<const CFleet*>(pFleet)->GetOrder() == FLEETORDER_CALL_PORT && (ETown)pFleet->GetTownID() == (ETown)pFleet->GetDestTown())) {
                ETown aeConnectTown[8];
                int nConnectCount = GetTownElement()->GetConnectShareTowns(aeConnectTown, GetHomeTownID(), eThisForce, INVALID_SEAAREA);
                if (nConnectCount > 0) {
                    cForceFleet.Command(i, FLEETORDER_TRADE, aeConnectTown[GetCrtRandMod(nConnectCount)]);
                } else {
                    nConnectCount = GetTownElement()->GetConnectContractTowns(aeConnectTown, GetHomeTownID(), eThisForce, INVALID_SEAAREA);
                    if (nConnectCount > 0) {
                        cForceFleet.Command(i, FLEETORDER_CONTRACT, aeConnectTown[GetCrtRandMod(nConnectCount)]);
                    } else {
                        CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
                        if (GetMoney() < 11000) {
                            pScheme = 0;
                        }
                        if (pScheme != 0) {
                            EForce aeWarForce[NUM_FORCE];
                            int nWarCount = 0;
                            for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
                                if (GetRelation(eForce) == FORCERELATION_WAR) {
                                    aeWarForce[nWarCount++] = eForce;
                                }
                            }
                            if (nWarCount > 0 && GetCrtRandMod(10) == 0) {
                                pScheme->CreateCeasefire(eThisForce, GetLeaderID(), aeWarForce[GetCrtRandMod(nWarCount)], GetCrtRandMod(5) + 5);
                                return;
                            }
                        }
                        nConnectCount = GetTownElement()->GetConnectTownsInSeaArea(aeConnectTown, GetHomeTownID(), GetHomeSeaArea());
                        if (GetCrtRandMod(3) == 0) {
                            cForceFleet.Command(i, FLEETORDER_PATROL, aeConnectTown[GetCrtRandMod(nConnectCount)]);
                            return;
                        }
                        if (pScheme != 0 && GetCrtRandMod(10) == 0) {
                            ETown eTargetTown = aeConnectTown[GetCrtRandMod(nConnectCount)];
                            FixTownShare* pShare = Force_GetTown(eTargetTown)->GetShareSlot(0);
                            if (pShare != 0) {
                                pScheme->CreateSpreadRumor(eThisForce, GetLeaderID(), pShare->GetForce(), eTargetTown, GetCrtRandMod(5) + 5);
                                return;
                            }
                        }
                    }
                }
            }
        }
        if (GetOverlord() != INVALID_FORCE) {
            return;
        }
    }

    if (ePolicy == FORCEPOLICY_EXPAND) {
        int bFound = 0;
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = Force_GetTown(eTown);
            if (pTown->IsValid() && pTown->GetShare(eThisForce) > 0 && pTown->CanIncreaseShare(eThisForce, 0)) {
                bFound = 1;
                break;
            }
        }
        if (!bFound) {
            SExpandableData sExpandableData;
            sExpandableData.eForce = eThisForce;
            ETown aeExpandTown[NUM_TOWN];
            int nExpandCount = GetTownElement()->FindTowns(aeExpandTown, PredExpandable, &sExpandableData);
            if (nExpandCount > 0) {
                for (int i = 0; i < cForceFleet.GetCount(); ++i) {
                    if (cForceFleet.IsOrdered(i)) {
                        continue;
                    }
                    CFleet* pFleet = cForceFleet.GetFleet(i);
                    if (reinterpret_cast<const CFleet*>(pFleet)->GetOrder() == FLEETORDER_TRADE) {
                        cForceFleet.Command(i, FLEETORDER_CONTRACT, aeExpandTown[GetCrtRandMod(nExpandCount)]);
                    }
                }
            } else {
                int nRand = GetCrtRandMod(3);
                if (nRand > 0) {
                    int abForce[NUM_FORCE];
                    int bAny = 0;
                    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
                        abForce[eForce] = 0;
                    }
                    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
                        CTown* pTown = Force_GetTown(eTown);
                        if (pTown->IsValid()) {
                            EForce aeForce[2];
                            int nForceCount = pTown->GetOtherShareForces(eThisForce, aeForce, 0);
                            if (nForceCount > 0) {
                                for (int i = 0; i < nForceCount; ++i) {
                                    abForce[aeForce[i]] = 1;
                                }
                                bAny = 1;
                            }
                        }
                    }
                    if (bAny) {
                        int nMinAttitude = 100;
                        EForce eMinForce = INVALID_FORCE;
                        for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
                            if (abForce[eForce]) {
                                int nAttitude = ::GetForce((int)eForce)->GetAttitude(eThisForce);
                                if (nAttitude < nMinAttitude) {
                                    nMinAttitude = nAttitude;
                                    eMinForce = eForce;
                                }
                            }
                        }
                        if (eMinForce != INVALID_FORCE) {
                            AddAttitude(eMinForce, -nRand);
                        }
                    }
                }
            }
        }
    }

    if (!IsProtagonistWorld0Force() && GetMoney() >= 11000) {
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = Force_GetTown(eTown);
            if (pTown->IsValid()) {
                EForce aeForce[2];
                int nForceCount = pTown->GetOtherShareForces(eThisForce, aeForce, 0);
                for (int i = 0; i < nForceCount; ++i) {
                    CForce* pOtherForce = ::GetForce(aeForce[i]);
                    EForceRelation eRel = pOtherForce->GetRelation(eThisForce);
                    if (eRel != FORCERELATION_WAR &&
                        (pOtherForce->GetAttitude(eThisForce) < 20 ||
                         (aeForce[i] == GetPactTarget() && pOtherForce->GetAttitude(eThisForce) < 40))) {
                        if (eRel == FORCERELATION_NORMAL) {
                            if (pOtherForce->GetOverlord() != GetID()) {
                                CPerson* pMyLeader = GetLeader();
                                CPerson* pOtherLeader = pOtherForce->GetLeader();
                                if (pMyLeader->GetCountry() != pOtherLeader->GetCountry()) {
                                    CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
                                    if (pScheme != 0) {
                                        pScheme->CreateDeclareWar(eThisForce, pMyLeader->GetID(), aeForce[i], 5);
                                        ((CForce*)this)->SubMoney(1000);
                                    }
                                }
                            }
                        } else if (eRel == FORCERELATION_ALLIANCE) {
                            CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
                            if (pScheme != 0) {
                                pScheme->CreateBreakAlliance(eThisForce, GetLeaderID(), aeForce[i], 5);
                                ((CForce*)this)->SubMoney(1000);
                            }
                        }
                    }
                }
            }
        }
    }

    CEnemyForce cEnemyForce;
    cEnemyForce.Init(eThisForce);
    if (cEnemyForce.GetCount() > 0) {
        if ((GetPolicy() == FORCEPOLICY_EXPAND || GetPolicy() == FORCEPOLICY_WAR) && cForceFleet.IsRemain()) {
            if (GetPolicy() == FORCEPOLICY_WAR) {
                ETown aeTown[NUM_TOWN];
                int nTownCount = GetTownElement()->FindTowns(aeTown, PredPatrolTown, &eThisForce);
                int nFleetIdx = cForceFleet.GetRandomIndex();
                if (nTownCount > 0 && nFleetIdx != -1) {
                    cForceFleet.Command(nFleetIdx, FLEETORDER_PATROL, aeTown[GetCrtRandMod(nTownCount)]);
                }
            }
            if (cForceFleet.IsRemain()) {
                ETown aeTown[NUM_TOWN];
                int nTownCount = GetTownElement()->FindTowns(aeTown, PredHasOtherShare, &eThisForce);
                for (int i = 0; i < nTownCount && cForceFleet.IsRemain(); ++i) {
                    int nFleetIdx = cForceFleet.GetNextIndex();
                    cForceFleet.Command(nFleetIdx, FLEETORDER_TRADE, aeTown[i]);
                }
            }
        }

        CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
        if (pScheme != 0 &&
            (eThisForce == 4 || eThisForce == 3) &&
            GetCrtRandMod(20) == 0 &&
            (uint32_t)(GetTotalSeaPower() * 200) < GetMoney() &&
            GetMoney() >= 11000) {
            SBribe asBribe[NUM_FORCE];
            int nBribeCount = 0;
            for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
                CTown* pTown = Force_GetTown(eTown);
                if (pTown->IsValid() && !pTown->IsHomeTown()) {
                    EForce aeForce[2];
                    int nForceCount = pTown->GetOtherShareForces(eThisForce, aeForce, 0);
                    if (nForceCount > 0) {
                        EForce eTarget = aeForce[0];
                        if (nForceCount >= 2 &&
                            ::GetForce(aeForce[1])->GetAttitude(eThisForce) < ::GetForce(aeForce[0])->GetAttitude(eThisForce)) {
                            eTarget = aeForce[1];
                        }
                        asBribe[nBribeCount].eTown = eTown;
                        asBribe[nBribeCount].eForce = eTarget;
                        ++nBribeCount;
                    }
                }
            }
            if (nBribeCount > 0) {
                SBribe* pBribe = &asBribe[GetCrtRandMod(nBribeCount)];
                pScheme->CreateBuyShare(eThisForce, GetLeaderID(), pBribe->eForce, pBribe->eTown, GetCrtRandMod(5) + 5);
                ((CForce*)this)->SubMoney(1000);
            }
        }
    }

    if (IsProtagonistWorld0Force() &&
        GetMoney() >= 11000 &&
        GetPlayerForce()->GetRelation(eThisForce) == FORCERELATION_WAR) {
        CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
        if (pScheme != 0) {
            pScheme->CreateCeasefire(eThisForce, GetLeaderID(), (EForce)GetPlayerForceIdHelper(), GetCrtRandMod(5) + 5);
            ((CForce*)this)->SubMoney(1000);
        }
    }

    if ((eThisForce == 16 || eThisForce == 15) &&
        cForceFleet.IsRemain() &&
        GetPlayerForce()->GetRelation(eThisForce) == FORCERELATION_WAR &&
        GetCrtRandMod(3) == 0) {
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN && cForceFleet.IsRemain(); ++eTown) {
            CTown* pTown = Force_GetTown(eTown);
            if (pTown->IsValid() &&
                !pTown->IsHomeTown() &&
                pTown->GetSeaArea() == SEAAREA_SOUTHEAST_ASIA &&
                pTown->HasShareOnlyForce((EForce)GetPlayerForceIdHelper(), eThisForce)) {
                int nFleetIdx = cForceFleet.GetNextIndex();
                cForceFleet.Command(nFleetIdx, FLEETORDER_ATTACK_TOWN, eTown);
            }
        }
    }

    if ((eThisForce == 6 || eThisForce == 0) &&
        GetMoney() >= 11000 &&
        GetHomeTown()->GetSeaArea() == SEAAREA_MEDITERRANEAN) {
        CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
        if (pScheme != 0) {
            if (GetRelation((EForce)GetPlayerForceIdHelper()) != FORCERELATION_ALLIANCE &&
                GetPlayerForce()->GetSeaPower(SEAAREA_MEDITERRANEAN) > 0 &&
                GetAttitude((EForce)GetPlayerForceIdHelper()) >= 45) {
                if (GetCrtRandMod(20) == 0) {
                    pScheme->CreateGoodwill(eThisForce, GetLeaderID(), (EForce)GetPlayerForceIdHelper(), GetCrtRandMod(5) + 5);
                    ((CForce*)this)->SubMoney(1000);
                }
            } else if (GetCrtRandMod(20) == 0) {
                EForce aeThirdForce[NUM_FORCE];
                int nCount = GetForceElement()->GetHomeSeaAreaForces(aeThirdForce, SEAAREA_MEDITERRANEAN, eThisForce, (EForce)GetPlayerForceIdHelper());
                if (nCount > 0) {
                    pScheme->CreateGoodwill(eThisForce, GetLeaderID(), aeThirdForce[GetCrtRandMod(nCount)], GetCrtRandMod(5) + 5);
                    ((CForce*)this)->SubMoney(1000);
                }
            }
        }
    }

    CPerson* pLeader = GetLeader();
    if (eThisForce != 23 && eThisForce != 20 && eThisForce != 21 &&
        pLeader != 0 && pLeader->GetSkill((ESkill)8) >= 200) {
        CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
        for (ETown eTown = TOWN_MIN; GetMoney() >= 11000 && pScheme != 0 && eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = Force_GetTown(eTown);
            if (pTown->IsValid() && !pTown->IsHomeTown()) {
                EForce aeForce[2];
                int nForceCount = pTown->GetOtherShareForces(eThisForce, aeForce, 0);
                if (nForceCount > 0 && GetCrtRandMod(40) == 0) {
                    EForce eTarget = aeForce[0];
                    if (nForceCount >= 2 &&
                        ::GetForce(aeForce[1])->GetAttitude(eThisForce) < ::GetForce(aeForce[0])->GetAttitude(eThisForce)) {
                        eTarget = aeForce[1];
                    }
                    pScheme->CreateSpreadRumor(eThisForce, GetLeaderID(), eTarget, eTown, GetCrtRandMod(5) + 5);
                    pScheme = GetSchemeElement()->GetFreeAIScheme();
                    ((CForce*)this)->SubMoney(1000);
                }
            }
        }
    }

    ETown eHomeTown = GetHomeTownID();
    if (eHomeTown != INVALID_TOWN && ((const CPlayerPerson*)Force_GetPlayerData())->HasProofItem((int)Force_GetTown(eHomeTown)->GetSeaArea())) {
        AddAttitude((EForce)GetPlayerForceIdHelper(), GetCrtRandMod(4));
    }

    if (GetMoney() >= 11000) {
        CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
        if (pScheme != 0) {
            EForce eBestFriend = GetBestFriend();
            if (eBestFriend != INVALID_FORCE &&
                GetAttitude(eBestFriend) >= 90 &&
                GetRelation(eBestFriend) != FORCERELATION_ALLIANCE) {
                EForce aeForce[NUM_FORCE];
                int nWarCount = GetWarForces(aeForce, eBestFriend);
                if (nWarCount > 0) {
                    CForce* pBestFriend = ::GetForce(eBestFriend);
                    for (int i = 0; i < nWarCount; ++i) {
                        if (pBestFriend->GetRelation(aeForce[i]) != FORCERELATION_ALLIANCE) {
                            pScheme->CreateMakeAlliance(eThisForce, GetLeaderID(), eBestFriend, aeForce[i], GetCrtRandMod(5) + 5);
                            ((CForce*)this)->SubMoney(1000);
                            break;
                        }
                    }
                }
            }
        }
    }

    if (GetMoney() >= 11000) {
        CScheme* pScheme = GetSchemeElement()->GetFreeAIScheme();
        if (pScheme != 0) {
            int bTarget = 0;
            switch (g_Dk4Game.GetScenario()) {
            case 0:
                bTarget = (eThisForce == 7);
                break;
            case 1:
                bTarget = (eThisForce == 9 || eThisForce == 19);
                break;
            case 2:
                bTarget = (eThisForce == 4);
                break;
            }
            if (bTarget) {
                EForceRelation eRel = GetRelation((EForce)GetPlayerForceIdHelper());
                if (eRel != FORCERELATION_WAR) {
                    if (GetCrtRandMod(5) == 0 && GetAttitude((EForce)GetPlayerForceIdHelper()) <= 35) {
                        pScheme->CreateGoodwill(eThisForce, GetLeaderID(), (EForce)GetPlayerForceIdHelper(), GetCrtRandMod(5) + 5);
                        ((CForce*)this)->SubMoney(1000);
                    }
                } else {
                    if (GetCrtRandMod(5) == 0) {
                        pScheme->CreateCeasefire(eThisForce, GetLeaderID(), (EForce)GetPlayerForceIdHelper(), GetCrtRandMod(5) + 5);
                        ((CForce*)this)->SubMoney(1000);
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140109d50
EForce CForce::GetPolicyTarget() const {
    return ForceFromByte(m_byPolicyTarget);
}

// FUNCTION: DK4HD 0x140109da0
EForcePolicy CForce::GetPolicy() const {
    return ForcePolicyFromByte(m_byPolicy);
}

// FUNCTION: DK4HD 0x140109df0
EForce CForce::GetPactTarget() const {
    return ForceFromByte(m_byPactTarget);
}

// FUNCTION: DK4HD 0x140109e40
ESeaArea CForce::GetHomeSeaArea() const {
    CTown* pTown = GetHomeTown();
    if (pTown != 0) {
        return pTown->GetSeaArea();
    }
    return INVALID_SEAAREA;
}

// FUNCTION: DK4HD 0x140109ea0
CTown* CForce::GetHomeTown() const {
    ETown eTown = GetHomeTownID();
    if (eTown != INVALID_TOWN) {
        return Force_GetTown(eTown);
    }
    return 0;
}

// FUNCTION: DK4HD 0x140109f00
ETown CForce::GetHomeTownID() const {
    return TownFromByte(m_byHomeTown);
}

// FUNCTION: DK4HD 0x140109f50
EBattleResult CForceElement::GetBattleResultID(const CBattleResult* pObj) const {
    EBattleResult eID = (EBattleResult)(pObj - m_aBattleResult);
    return eID;
}

// FUNCTION: DK4HD 0x140109fb0
CBattleResult* CForceElement::GetFreeBattleResult() {
    for (EBattleResult eBattleResult = BATTLERESULT_MIN; eBattleResult < NUM_BATTLERESULT; ++eBattleResult) {
        if (!m_aBattleResult[eBattleResult].IsValid()) {
            return &m_aBattleResult[eBattleResult];
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14010a080
CScheme* CSchemeElement::GetFreeAIScheme() {
    return GetFreeScheme((EScheme)14, (EScheme)24);
}

// FUNCTION: DK4HD 0x14010a0d0
CFleet* CForceFleet::GetFleet(int nIndex) const {
    return ::GetFleet(m_aeFleet[nIndex]);
}

// FUNCTION: DK4HD 0x14010a120
int CForce::GetAttitude(EForce eForce) const {
    if (eForce != GetID()) {
        if (IsLowerID(eForce)) {
            return ForceAttitudeFromByte(m_abyAttitude[eForce]);
        } else {
            return ::GetForce((int)eForce)->GetAttitude(GetID());
        }
    }
    return 100;
}

// FUNCTION: DK4HD 0x14010a1e0
ESeaArea CForceElement::GetForceFailureID(const CForceFailure* pObj) const {
    ESeaArea eID = (ESeaArea)(pObj - m_aForceFailure);
    return eID;
}

// FUNCTION: DK4HD 0x14010a240
EForce CForceElement::GetForceID(const CForce* pObj) const {
    EForce eID = (EForce)(pObj - m_aForce);
    return eID;
}

// FUNCTION: DK4HD 0x14010a2a0
EForce CForceFailure::GetForce() const {
    return ForceFromByte(m_byForce);
}

// FUNCTION: DK4HD 0x14010a2f0
EForce FixTownShare::GetForce() const {
    return ForceFromByte(force);
}

// FUNCTION: DK4HD 0x14010a330
const char* CForce::GetKindName() const {
    EForceKind eKind = this->GetKind();
    if (eKind >= FORCEKIND_MERCHANT && eKind < NUM_FORCEKIND) {
        const char* aszString[NUM_FORCEKIND] = {
            "\x8f\xa4\x90" "l",
            "\x8a" "C\x91\xaf",
            "\x8c" "R\x90" "l",
            "\x90\xaa\x95\x9e\x8e\xd2",
        };
        return aszString[eKind];
    }
    return "";
}

// FUNCTION: DK4HD 0x14010a420
const char* CPlayerPerson::GetForceName() const {
    return m_szForceName;
}

// FUNCTION: DK4HD 0x14010a440
EForceRelation CForce::GetRelation(EForce eForce) const {
    if (eForce != GetID()) {
        if (IsLowerID(eForce)) {
            return ForceRelationFromByte(m_abyRelation[eForce]);
        } else {
            return ::GetForce((int)eForce)->GetRelation(GetID());
        }
    }
    return FORCERELATION_NORMAL;
}

// FUNCTION: DK4HD 0x14010a500
const char* CForce::GetRelationName(EForce eForce) const {
    EForceRelation eRel = GetRelation(eForce);
    if (eRel >= FORCERELATION_NORMAL && eRel < NUM_FORCERELATION) {
        if (IsPlayerOverlord()) {
            return "\x90" "e\x90\xa8\x97\xcd";
        }
        return s_aszRelationName[eRel];
    }
    return "\x92\xca\x8f\xed";
}

// FUNCTION: DK4HD 0x14010a5a0
uint32_t CForce::GetMoney() const {
    return m_dwMoney;
}

// FUNCTION: DK4HD 0x14010a5c0
EBattleResult CBattleResult::GetID() const {
    return GetForceElement()->GetBattleResultID(this);
}

// FUNCTION: DK4HD 0x14010a610
EForce CForce::GetID() const {
    return GetForceElement()->GetForceID(this);
}

// FUNCTION: DK4HD 0x14010a660
ESeaArea CForceFailure::GetID() const {
    return GetForceElement()->GetForceFailureID(this);
}

// FUNCTION: DK4HD 0x14010a6b0
int CForce::GetSeaPower(ESeaArea eSeaArea) const {
    return ForcePowerFromWord(m_awSeaPower[eSeaArea]);
}

// FUNCTION: DK4HD 0x14010a700
int CForce::GetTotalSeaPower() const {
    int nTotal = 0;
    for (ESeaArea eSeaArea = SEAAREA_NORTH_EUROPE; eSeaArea < NUM_SEAAREA; ++eSeaArea) {
        nTotal += GetSeaPower(eSeaArea);
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x14010a7a0
int CBattleResult::GetKind() const {
    if (IsValid()) {
        if (m_byTown != INVALID_TOWN) {
            if (m_byTargetForce != INVALID_FORCE) {
                return 2;
            } else {
                return 1;
            }
        } else {
            if (m_byTargetForce != INVALID_FORCE) {
                return 0;
            }
        }
    }
    return 4;
}

// FUNCTION: DK4HD 0x14010a840
CPerson* CForce::GetLeader() const {
    if (m_byLeader != INVALID_PERSON) {
        return ::GetPerson(PersonFromByte(m_byLeader));
    }
    return 0;
}

// FUNCTION: DK4HD 0x14010a8b0
EPerson CForce::GetLeaderID() const {
    return PersonFromByte(m_byLeader);
}

// FUNCTION: DK4HD 0x14010a900
EForce CForce::GetBestFriend() const {
    EForce eThisForce = GetID();
    int nMaxAttitude = 0;
    EForce eBestForce = INVALID_FORCE;
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (eForce != eThisForce && ::GetForce((int)eForce)->IsValid()) {
            int nAttitude = GetAttitude(eForce);
            if (nMaxAttitude < nAttitude) {
                nMaxAttitude = nAttitude;
                eBestForce = eForce;
            }
        }
    }
    return eBestForce;
}

// FUNCTION: DK4HD 0x14010aa10
int CBattleResult::GetMonth() const {
    return m_byMonth;
}

// FUNCTION: DK4HD 0x14010aa30
const char* CBattleResult::GetName() const {
    if (GetForce() != INVALID_FORCE) {
        return ::GetForce(GetForce())->GetName();
    }
    return "";
}

// FUNCTION: DK4HD 0x14010aab0
const char* CForce::GetName() const {
    if (IsPlayerForce()) {
        return Force_GetPlayerData()->GetForceName();
    } else {
        return GetFixForceName(GetID());
    }
}

// FUNCTION: DK4HD 0x14010ab20
const char* CForceFailure::GetName() const {
    if (GetForce() != INVALID_FORCE) {
        return ::GetForce(GetForce())->GetName();
    }
    return "";
}

// FUNCTION: DK4HD 0x14010aba0
const char* CForce::GetDisplayName() const {
    if (IsPlayerForce() || IsKnown() > 0) {
        return GetName();
    } else {
        return "\x81" "H";
    }
}

// FUNCTION: DK4HD 0x14010ac20
int CForceFleet::GetNextIndex() const {
    for (int i = 0; i < m_nCount; ++i) {
        if (!m_abOrdered[i]) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x14010aca0
EForce CBattleResult::GetForce() const {
    return ForceFromByte(m_byForce);
}

// FUNCTION: DK4HD 0x14010acf0
EForce CForce::GetOverlord() const {
    return ForceFromByte(m_byOverlord);
}

// FUNCTION: DK4HD 0x14010ad40
EForce GetScenarioPlayerForce(int nScenario) {
    EForce aeForce[7] = {
        (EForce)0,
        (EForce)2,
        (EForce)1,
        (EForce)3,
        (EForce)20,
        (EForce)13,
        (EForce)21,
    };
    return aeForce[nScenario];
}

// FUNCTION: DK4HD 0x14010ae00
EForce CForceElement::GetPlayerForceID() const {
    return GetScenarioPlayerForce(g_Dk4Game.GetScenario());
}

// FUNCTION: DK4HD 0x14010ae50
int CForce::IsKnown() const {
    CPerson* pLeader = GetLeader();
    if (pLeader != 0) {
        return pLeader->GetInfoLevel();
    }
    return 0;
}

// FUNCTION: DK4HD 0x14010aeb0
int CForce::GetPlayerRelationKind() const {
    if (GetID() == (EForce)GetPlayerForceIdHelper()) {
        return 0;
    } else if (GetOverlord() == (EForce)GetPlayerForceIdHelper()) {
        return 4;
    } else {
        switch (GetRelation((EForce)GetPlayerForceIdHelper())) {
        case FORCERELATION_WAR:
            return 3;
        case FORCERELATION_ALLIANCE:
            return 2;
        default:
            return 1;
        }
    }
}

// FUNCTION: DK4HD 0x14010af80
int CForceFleet::GetRandomIndex() const {
    int anIndex[NUM_FLEET];
    int nCount = 0;
    for (int i = 0; i < m_nCount; ++i) {
        if (!m_abOrdered[i]) {
            anIndex[nCount++] = i;
        }
    }
    if (nCount > 0) {
        return anIndex[GetCrtRandMod(nCount)];
    }
    return -1;
}

// FUNCTION: DK4HD 0x14010b0d0
int CForceElement::GetSeaAreaForces(EForce* aeOut, ESeaArea eSeaArea) const {
    int abExistShare[NUM_FORCE];
    for (int i = 0; i < NUM_FORCE; ++i) {
        abExistShare[i] = 0;
    }
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = Force_GetTown(eTown);
        if (pTown->IsValid() && pTown->GetSeaArea() == eSeaArea) {
            for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
                FixTownShare* pShare = pTown->GetShareSlot(eTownShare);
                if (pShare != 0) {
                    abExistShare[pShare->GetForce()] = 1;
                }
            }
        }
    }
    int nCount = 0;
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (abExistShare[eForce]) {
            aeOut[nCount++] = eForce;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14010b340
int CForceElement::GetHomeSeaAreaForces(EForce* aeOut, ESeaArea eSeaArea, EForce eExcl1, EForce eExcl2) const {
    int nCount = 0;
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (eForce != eExcl1 && eForce != eExcl2 &&
            m_aForce[eForce].IsValid() && m_aForce[eForce].GetHomeSeaArea() == eSeaArea) {
            aeOut[nCount++] = eForce;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14010b480
EForce CForceElement::GetStrongestForce(ESeaArea eSeaArea) const {
    int nMaxPower = 0;
    EForce eBestForce = INVALID_FORCE;
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (m_aForce[eForce].IsValid()) {
            int nPower = m_aForce[eForce].GetSeaPower(eSeaArea);
            if (nMaxPower < nPower) {
                nMaxPower = nPower;
                eBestForce = eForce;
            }
        }
    }
    return eBestForce;
}

// FUNCTION: DK4HD 0x14010b590
int CEnemyForce::GetCount() const {
    return m_nCount;
}

// FUNCTION: DK4HD 0x14010b5b0
int CForceFleet::GetCount() const {
    return m_nCount;
}

// FUNCTION: DK4HD 0x14010b5d0
int CForce::GetWarForces(EForce* aeOut, EForce eExclude) const {
    int nCount = 0;
    EForce eThisForce = GetID();
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (eForce != eThisForce && eForce != eExclude && GetRelation(eForce) == FORCERELATION_WAR) {
            aeOut[nCount++] = eForce;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14010b6c0
int CForce::GetWarForcesSorted(EForce* aeOut, int bSort) const {
    int nCount = 0;
    EForce eThisForce = GetID();
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (eForce != eThisForce && GetRelation(eForce) == FORCERELATION_WAR) {
            aeOut[nCount++] = eForce;
        }
    }
    if (bSort) {
        for (int i = 0; i < nCount - 1; ++i) {
            for (int j = i + 1; j < nCount; ++j) {
                if (GetAttitude(aeOut[i]) > GetAttitude(aeOut[j])) {
                    EForce eTmp = aeOut[i];
                    aeOut[i] = aeOut[j];
                    aeOut[j] = eTmp;
                }
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14010ba00
void CBattleResult::Invalidate() {
    m_byForce = INVALID_FORCE;
}

// FUNCTION: DK4HD 0x14010ba20
void CForceFailure::Invalidate() {
    m_byForce = INVALID_FORCE;
}

// FUNCTION: DK4HD 0x14010ba40
void CBattleResult::Init(SGameSeed* pInfo) {
    (void)pInfo;
    Invalidate();
}

// FUNCTION: DK4HD 0x14010ba80
void CEnemyForce::Init(EForce eOwnForce) {
    m_nCount = 0;
    CForce* pForce = ::GetForce((int)eOwnForce);
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (eForce == eOwnForce) {
            continue;
        }
        if (pForce->GetRelation(eForce) == FORCERELATION_WAR) {
            m_aeForce[m_nCount] = eForce;
            ++m_nCount;
        }
    }
}

// FUNCTION: DK4HD 0x14010bb70
void CForceElement::Init(SGameSeed* pInfo) {
    for (int i = 0; i < NUM_FORCE; ++i) {
        m_aForce[i].Init(pInfo);
    }
    for (int i = 0; i < NUM_FORCEFAILURE; ++i) {
        m_aForceFailure[i].Init(pInfo);
    }
    for (int i = 0; i < NUM_BATTLERESULT; ++i) {
        m_aBattleResult[i].Init(pInfo);
    }
}

// FUNCTION: DK4HD 0x14010bcd0
void CForceFailure::Init(SGameSeed* pInfo) {
    (void)pInfo;
    Invalidate();
}

// FUNCTION: DK4HD 0x14010bd10
void CForceFleet::Init(EForce eForce) {
    m_nOrderedCount = 0;
    m_nCount = fn_1400f27d0(GetFleetElement(), (int)(eForce), m_aeFleet);
    for (int i = 0; i < m_nCount; ++i) {
        m_abOrdered[i] = 0;
    }
}

// FUNCTION: DK4HD 0x14010bde0
int CForce::IsAlliedWithPlayer() const {
    return (GetRelation((EForce)GetPlayerForceIdHelper()) == FORCERELATION_ALLIANCE) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14010be50
static int IsTownKindPatrollable(int nKind) {
    (void)nKind;
    return 1;
}

// FUNCTION: DK4HD 0x14010be60
int CTown::IsPatrollable() const {
    return IsTownKindPatrollable(GetID());
}

// FUNCTION: DK4HD 0x14010beb0
int CForceFleet::IsOrdered(int nIndex) const {
    return m_abOrdered[nIndex];
}

// FUNCTION: DK4HD 0x14010bee0
int CForce::IsAtWar(EForce eForce) const {
    return (GetRelation(eForce) == FORCERELATION_WAR) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14010bf50
int CEnemyForce::IsEnemy(EForce eForce) const {
    for (int i = 0; i < m_nCount; ++i) {
        if (m_aeForce[i] == eForce) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14010bfd0
int CForceFleet::IsRemain() const {
    return (m_nOrderedCount < m_nCount) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14010c040
int SCalendar::IsMonthStart() const {
    return (m_nMonthPhase == 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14010c0a0
int CForce::IsPlayerVassal() const {
    return (GetOverlord() == (EForce)GetPlayerForceIdHelper()) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14010c110
int CForce::IsPlayerForce() const {
    return (GetID() == GetForceElement()->GetPlayerForceID()) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14010c190
int CForce::IsPlayerOverlord() const {
    return (GetID() == GetPlayerForce()->GetOverlord()) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14010c210
int CForce::IsProtagonistWorld0Force() const {
    switch (GetID()) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 1;
    default:
        return 0;
    }
}

// FUNCTION: DK4HD 0x14010c270
int CForce::IsLowerID(EForce eForce) const {
    return (GetID() < eForce) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14010c2e0
void CForce::SetPactTarget(EForce eAlly, EForce eTarget) {
    if (!IsPlayerForce() && eAlly == (EForce)GetPlayerForceIdHelper()) {
        m_byPactTarget = ForceToByte(eTarget);
    }
}

// FUNCTION: DK4HD 0x14010c350
int CBattleResult::Load(CSaveDataFile* pFile) {
    pFile->ReadByte(&m_byForce, 0);
    pFile->ReadByte(&m_byTargetForce, 0);
    pFile->ReadByte(&m_byTown, 0);
    pFile->ReadByte(&m_Flags.m_byFlags, 0);
    pFile->ReadByte(&m_byMonth, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14010c430
int CForce::Load(CSaveDataFile* pFile) {
    pFile->ReadByte(&m_byHomeTown, 0);
    pFile->ReadDword(&m_dwMoney, 0);
    for (int i = 0; i < NUM_SEAAREA; ++i) {
        pFile->Read(&m_awSeaPower[i], 0);
    }
    pFile->ReadByte(&m_byOverlord, 0);
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (IsLowerID(eForce)) {
            pFile->ReadByte(&m_abyRelation[eForce], 0);
            pFile->ReadByte(&m_abyAttitude[eForce], 0);
        }
    }
    pFile->ReadByte(&m_byPactTarget, 0);
    pFile->ReadByte(&m_byPolicy, 0);
    pFile->ReadByte(&m_byPolicyTarget, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14010c610
int CForceElement::Load(CSaveDataFile* pFile) {
    for (int i = 0; i < NUM_FORCE; ++i) {
        m_aForce[i].Load(pFile);
    }
    for (int i = 0; i < NUM_FORCEFAILURE; ++i) {
        m_aForceFailure[i].Load(pFile);
    }
    for (int i = 0; i < NUM_BATTLERESULT; ++i) {
        m_aBattleResult[i].Load(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x14010c780
int CForceFailure::Load(CSaveDataFile* pFile) {
    pFile->ReadByte(&m_byForce, 0);
    pFile->ReadByte(&m_byKind, 0);
    pFile->ReadByte(&m_byTown, 0);
    pFile->ReadByte(&m_byTradingItem, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14010c840
void CForce::OnShareLost(ETown eLostTown) {
    const int nMinMoney = 1000;
    int nShareTownCount = GetTownElement()->GetShareTownCount(GetID(), INVALID_SEAAREA);
    int bDissolve = 0;
    if (nShareTownCount <= 0) {
        bDissolve = 1;
    } else if (nShareTownCount <= 1) {
        bDissolve = (GetMoney() < (uint32_t)nMinMoney) ? 1 : 0;
        if (bDissolve && SellShipForFunds()) {
            bDissolve = (GetMoney() < (uint32_t)nMinMoney) ? 1 : 0;
        }
    }
    if (bDissolve) {
        Dissolve();
        return;
    }
    if (eLostTown == GetHomeTownID()) {
        ETown eNextBaseTown = INVALID_TOWN;
        ETown eNextBaseCity = INVALID_TOWN;
        int nMaxTownShare = 0;
        int nMaxCityShare = 0;
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = Force_GetTown(eTown);
            if (pTown->IsValid()) {
                int nShare = pTown->GetShare(GetID());
                if (nMaxTownShare < nShare) {
                    eNextBaseTown = eTown;
                    nMaxTownShare = pTown->GetShare(GetID());
                }
                if (pTown->IsCapital() == 1 && nMaxCityShare < nShare) {
                    if (nMaxCityShare < nShare) {
                        eNextBaseCity = eTown;
                        nMaxCityShare = nShare;
                    }
                }
            }
        }
        if (eNextBaseCity != INVALID_TOWN) {
            m_byHomeTown = TownToByte(eNextBaseCity);
        } else if (eNextBaseTown != INVALID_TOWN) {
            m_byHomeTown = TownToByte(eNextBaseTown);
        }
    }
}

// FUNCTION: DK4HD 0x14010cbb0
int CForce::ChoosePolicy() {
    if (IsPlayerForce()) {
        return 0;
    }
    if (GetOverlord() != INVALID_FORCE || GetMoney() < (uint32_t)(GetTotalSeaPower() * 30)) {
        return SetPolicyNormal();
    }
    if (GetPolicy() == FORCEPOLICY_WAR) {
        EForce eTarget = GetPolicyTarget();
        if (eTarget == INVALID_FORCE || !::GetForce(eTarget)->IsValid()) {
            return SetPolicyNormal();
        }
    }
    EForce eWarTarget = INVALID_FORCE;
    if (IsAlliedWithPlayer()) {
        EForce ePactTarget = GetPactTarget();
        if (GetRelation(ePactTarget) == FORCERELATION_WAR) {
            eWarTarget = ePactTarget;
        }
    }
    if (eWarTarget == INVALID_FORCE) {
        int bGotVying = 0;
        int abVying[NUM_FORCE];
        for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
            if (eForce == GetID()) {
                continue;
            }
            if (GetRelation(eForce) == FORCERELATION_WAR) {
                if (!bGotVying) {
                    GetVyingForces(GetID(), abVying);
                    bGotVying = 1;
                }
                if (abVying[eForce]) {
                    eWarTarget = eForce;
                    break;
                }
            }
        }
    }
    if (eWarTarget != INVALID_FORCE) {
        return SetPolicyWar(eWarTarget);
    }
    if (GetID() != 0 && GetID() != 6) {
        CPerson* pLeader = GetLeader();
        if (pLeader != 0 &&
            pLeader->GetSkill((ESkill)1) > 200 &&
            GetCrtRandMod(2) == 0 &&
            (uint32_t)(GetTotalSeaPower() * 200) < GetMoney()) {
            return SetPolicyExpand();
        }
    }
    return SetPolicyNormal();
}

// FUNCTION: DK4HD 0x14010cf80
void CForce::ClearOverlord() {
    SetOverlord(INVALID_FORCE);
}

// FUNCTION: DK4HD 0x14010cfc0
void CForce::Dissolve() {
    EForce eThisForce = GetID();
    if (GetHomeTownID() != INVALID_TOWN) {
        const char* szFmt = GetMessageText(0x16B);
        g_Sound.PlaySe(0x38, 2, 1, 0.0f);
        ShowNarrationMessage(szFmt, GetName());
    }
    if (IsPlayerForce()) {
        g_Dk4Game.SetEndMode(0);
        return;
    }
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = Force_GetTown(eTown);
        pTown->EraseShare(eThisForce);
    }
    fn_1400efbd0(GetFleetElement(), (int)(eThisForce));
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (eForce != eThisForce) {
            CForce* pForce = ::GetForce((int)eForce);
            pForce->SetRelation(eThisForce, FORCERELATION_NONE, INVALID_FORCE);
            if (pForce->GetPolicyTarget() == eThisForce) {
                pForce->SetPolicyNormal();
            }
            if (pForce->GetPactTarget() == eThisForce) {
                pForce->SetRelation((EForce)GetPlayerForceIdHelper(), FORCERELATION_NORMAL, INVALID_FORCE);
            }
            if (pForce->GetOverlord() == eThisForce) {
                pForce->ClearOverlord();
            }
        }
    }
    GetSchemeElement()->RemoveForce(eThisForce);
    for (ESeaArea eSeaArea = SEAAREA_NORTH_EUROPE; eSeaArea < NUM_SEAAREA; ++eSeaArea) {
        CForceFailure* pFailure = (CForceFailure*)GetForceFailure(eSeaArea);
        if (pFailure->IsValid() && pFailure->GetForce() == eThisForce) {
            pFailure->Invalidate();
        }
    }
    for (EPerson ePerson = PERSON_MIN; ePerson < NUM_PERSON; ++ePerson) {
        CPerson* pPerson = ::GetPerson(ePerson);
        if (pPerson->GetForce() == eThisForce) {
            pPerson->SetForce(INVALID_FORCE);
        }
    }
    m_byHomeTown = INVALID_TOWN;
}

// FUNCTION: DK4HD 0x14010d350
int CBattleResult::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte(&m_byForce, 0);
    pFile->WriteByte(&m_byTargetForce, 0);
    pFile->WriteByte(&m_byTown, 0);
    pFile->WriteByte(&m_Flags.m_byFlags, 0);
    pFile->WriteByte(&m_byMonth, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14010d430
int CForce::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte(&m_byHomeTown, 0);
    pFile->WriteDword(&m_dwMoney, 0);
    for (int i = 0; i < NUM_SEAAREA; ++i) {
        pFile->Write(&m_awSeaPower[i], 0);
    }
    pFile->WriteByte(&m_byOverlord, 0);
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (IsLowerID(eForce)) {
            pFile->WriteByte(&m_abyRelation[eForce], 0);
            pFile->WriteByte(&m_abyAttitude[eForce], 0);
        }
    }
    pFile->WriteByte(&m_byPactTarget, 0);
    pFile->WriteByte(&m_byPolicy, 0);
    pFile->WriteByte(&m_byPolicyTarget, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14010d610
int CForceElement::Save(CSaveDataFile* pFile) const {
    for (int i = 0; i < NUM_FORCE; ++i) {
        m_aForce[i].Save(pFile);
    }
    for (int i = 0; i < NUM_FORCEFAILURE; ++i) {
        m_aForceFailure[i].Save(pFile);
    }
    for (int i = 0; i < NUM_BATTLERESULT; ++i) {
        m_aBattleResult[i].Save(pFile);
    }
    return 1;
}

// FUNCTION: DK4HD 0x14010d780
int CForceFailure::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte(&m_byForce, 0);
    pFile->WriteByte(&m_byKind, 0);
    pFile->WriteByte(&m_byTown, 0);
    pFile->WriteByte(&m_byTradingItem, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14010d840
void CForce::SetHomeTown(ETown eTown) {
    m_byHomeTown = TownToByte(eTown);
}

// FUNCTION: DK4HD 0x14010d890
inline void CBitFlags8::Set(int nBit, int bFlag) {
    if (bFlag) {
        m_byFlags |= BitMask8(nBit);
    } else {
        m_byFlags &= ~BitMask8(nBit);
    }
}

// FUNCTION: DK4HD 0x14010d930
void CForce::SetRelation(EForce eForce, EForceRelation eRel, EForce ePactTarget) {
    if (IsLowerID(eForce)) {
        CForce* pOtherForce = ::GetForce((int)eForce);
        if (eRel == FORCERELATION_ALLIANCE) {
            SetPactTarget(eForce, ePactTarget);
            pOtherForce->SetPactTarget(GetID(), ePactTarget);
        } else if (m_abyRelation[eForce] == FORCERELATION_ALLIANCE) {
            ClearPactTarget(eForce);
            pOtherForce->ClearPactTarget(GetID());
        }
        if (eRel == FORCERELATION_WAR) {
            CheckOverlordWar(eForce);
            pOtherForce->CheckOverlordWar(GetID());
        }
        m_abyRelation[eForce] = ForceRelationToByte(eRel);
        UpdatePolicy();
        pOtherForce->UpdatePolicy();
    } else {
        ::GetForce((int)eForce)->SetRelation(GetID(), eRel, ePactTarget);
    }
}

// FUNCTION: DK4HD 0x14010dad0
void CBattleResult::SetCurrentMonth() {
    m_byMonth = (uint8_t)GetWorldData()->GetMonth();
}

// FUNCTION: DK4HD 0x14010db20
void CForce::SetOverlord(EForce eOverlord) {
    m_byOverlord = ForceToByte(eOverlord);
    UpdatePolicy();
    if (eOverlord != INVALID_FORCE) {
        ::GetForce(eOverlord)->UpdatePolicy();
    }
}

// FUNCTION: DK4HD 0x14010dba0
void CForce::UpdatePolicy() {
    if (IsValid()) {
        ChoosePolicy();
    }
}

// FUNCTION: DK4HD 0x14010dc60
void CForceElement::Update(const SCalendar& rCal) {
    EForce ePlayerForce = GetPlayerForceID();
    if (rCal.IsMonthStart()) {
        for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
            if (!m_aForce[eForce].IsValid() || eForce == ePlayerForce || eForce == 24) {
                continue;
            }
            m_aForce[eForce].Think();
            m_aForce[eForce].CheckCeasefire();
        }
        int nExpireMonth = (rCal.m_nMonth + 9) % 12;
        for (EBattleResult eBattleResult = BATTLERESULT_MIN; eBattleResult < NUM_BATTLERESULT; ++eBattleResult) {
            if (m_aBattleResult[eBattleResult].IsValid() &&
                m_aBattleResult[eBattleResult].GetMonth() == nExpireMonth) {
                m_aBattleResult[eBattleResult].Invalidate();
            }
        }
        if (g_Dk4Game.GetScenario() == 6 && (uint32_t)((const CWorldData*)GetWorldData())->GetTime() > 0) {
            EForce eOverlord = m_aForce[ePlayerForce].GetOverlord();
            if (eOverlord != INVALID_FORCE) {
                uint32_t dwTax = m_aForce[ePlayerForce].GetMoney() / 100;
                if (dwTax > 0) {
                    ShowNarrationMessageId(0x167, m_aForce[eOverlord].GetName(), LongToString((int)dwTax));
                    m_aForce[eOverlord].AddMoney((int)dwTax);
                    ((CForce*)&m_aForce[ePlayerForce])->SubMoney(dwTax);
                }
            }
        }
    }
    if (rCal.IsHalfYearStart()) {
        for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
            CFleet* pFleet = ::GetFleet(eFleet);
            if (!pFleet->IsValid() || fn_1400f8ef0(pFleet)) {
                continue;
            }
            EForce eForce = (EForce)pFleet->GetForceID();
            if (eForce != INVALID_FORCE && eForce != ePlayerForce && fn_1400f5240(pFleet) != 6) {
                CForce* pForce = Get((int)eForce);
                EShipType eSelectedType = INVALID_SHIPTYPE;
                EShipType aeShipType[NUM_SHIPTYPE];
                ETown eTown = pForce->GetHomeTownID();
                if (eTown == INVALID_TOWN) {
                    eTown = (ETown)((const CFleet*)pFleet)->GetLastTown();
                    if (eTown == INVALID_TOWN) {
                        continue;
                    }
                }
                ESeaArea eSeaArea = Force_GetTown(eTown)->GetSeaArea();
                int nTypeCount = GetShipTypeElement()->GetShipTypesByArea((int)(eSeaArea), (int*)(aeShipType));
                if (nTypeCount > 0) {
                    CPerson* pLeader = pForce->GetLeader();
                    if (pLeader != 0 && pLeader->GetAbility((EAbility)3) + GetCrtRandMod(20) >= 70) {
                        uint32_t dwMaxPrice = 0;
                        for (int i = 0; i < nTypeCount; ++i) {
                            uint32_t dwPrice = GetShipType(aeShipType[i])->GetPrice();
                            if (dwMaxPrice < dwPrice) {
                                eSelectedType = aeShipType[i];
                                dwMaxPrice = dwPrice;
                            }
                        }
                    } else {
                        eSelectedType = aeShipType[GetCrtRandMod(nTypeCount)];
                    }
                }
                if (eSelectedType != INVALID_SHIPTYPE) {
                    EShip aeShip[NUM_SHIP];
                    int nShipCount = GetShipElement()->GetNpcShipsByType((int)(eSelectedType), (int*)(aeShip));
                    if (nShipCount > 0) {
                        EShip eShip = aeShip[GetCrtRandMod(nShipCount)];
                        CShip* pShip = Force_GetShip(eShip);
                        uint32_t dwPrice = pShip->GetPrice();
                        if (dwPrice * 20 < pForce->GetMoney()) {
                            int bAdded = pFleet->AddShip((int)(eShip), 6);
                            if (bAdded) {
                                ((CForce*)pForce)->SubMoney(dwPrice);
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x14010e4d0
void GetVyingForces(EForce eForce, int* abVying) {
    for (int i = 0; i < NUM_FORCE; ++i) {
        abVying[i] = 0;
    }
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = Force_GetTown(eTown);
        if (pTown->IsValid() && pTown->GetShare(eForce) > 0) {
            for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
                FixTownShare* pShare = pTown->GetShareSlot(eTownShare);
                if (pShare != 0) {
                    abVying[pShare->GetForce()] = 1;
                }
            }
        }
    }
}
