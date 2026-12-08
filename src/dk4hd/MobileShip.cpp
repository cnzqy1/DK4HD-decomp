#include "Base/UiLayout.h"

#include "MobileShip.h"
#include "OceanMapData.h"

// ==========================================================================
// External class stubs, helpers, and prototypes used by MobileShip.cpp
// ==========================================================================

enum EAbility;
enum ETownDevelop;
enum EPost;
enum EItemOwnerType {
    ITEMOWNER_PLAYER = 0,
};

class CSaveDataFile {
public:
    uint64_t ReadByte(unsigned char* pDst, unsigned long dwMinVer);        // 0x1400e9ca0
    uint64_t WriteByte(const unsigned char* pSrc, unsigned long dwMinVer); // 0x1400e9d70
    uint64_t Read(unsigned short* pDst, unsigned int dwMinVer);            // 0x140091a70
    uint64_t Write(const unsigned short* pSrc, unsigned int dwMinVer);     // 0x140091b40
    uint64_t ReadDword(unsigned int* pDst, unsigned long dwMinVer);        // 0x1400ea220
    uint64_t WriteDword(const unsigned int* pSrc, unsigned long dwMinVer); // 0x1400ea2f0
};

#define LoadByte(p, v)  ReadByte(reinterpret_cast<unsigned char*>(p), (v))
#define SaveByte(p, v)  WriteByte(reinterpret_cast<const unsigned char*>(p), (v))
#define LoadWord(p, v)  Read(reinterpret_cast<unsigned short*>(p), (v))
#define SaveWord(p, v)  Write(reinterpret_cast<const unsigned short*>(p), (v))
#define LoadDword(p, v) ReadDword(reinterpret_cast<unsigned int*>(p), (v))
#define SaveDword(p, v) WriteDword(reinterpret_cast<const unsigned int*>(p), (v))

struct SItemOwner {
    SItemOwner(EItemOwnerType eType); // 0x140127080
    virtual ~SItemOwner();            // 0x1401271b0

    int m_eType;
    int m_nID;
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size must be 0x10");

class CItem {
public:
    BOOL ChangeOwner(const SItemOwner& rOwner, int nSlot, BOOL bAutoEquip); // 0x1401272d0
};

class CPerson {
public:
    int GetAbility(EAbility nAbility) const; // 0x1401c8930
    int GetSkill(ESkill nSkill) const;       // 0x1401c9fd0
};

class CForce {
public:
    CPerson* GetLeader() const; // 0x14010a840
};

class CTown {
public:
    int GetDevelop(ETownDevelop nKind) const; // 0x140262580
};

class CShip : public CShipObject {
public:
    BOOL IsPlayerShip() const;       // 0x140135510
    CPerson* GetCaptain() const;     // 0x14022fad0
    int GetFigureHeadItem() const;   // 0x14022ff70
};

// Fleet.cpp canonical exports

struct SMobileFleet {
    uint8_t m_byFleet;
    uint8_t m_bySide;
    uint8_t m_byUnk02;
    uint8_t m_byUnk03;

    int GetFleetID() const;   // 0x1400f2100 (Fleet.cpp)
    int GetSide() const;      // 0x1400f3440 (Fleet.cpp)
    int IsValid() const;      // 0x1400f88f0 (Fleet.cpp)
    int IsPlayerSide() const; // 0x1400f9420 (Fleet.cpp)
};
static_assert(sizeof(SMobileFleet) == 4, "SMobileFleet size must be 4");

class CFleetShip {
public:
    virtual ~CFleetShip();
    EMobileShip GetMobileShipID() const; // 0x14014a0f0

    uint8_t         m_byShip;       // +0x08
    SByteMobileShip m_byMobileShip; // +0x09
    uint8_t         m_pad0A[6];     // +0x0A..+0x0F
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size must be 0x10");

class CFleet : public CSaveObject, public CLocator {
public:
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    class CForce* GetForce() const;                     // 0x1400f2770 (Fleet.cpp)
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
    int GetFlagshipId() const;                    // 0x1400beb20
    EMobileShip GetMobileShipID(int nSlot) const; // 0x140149e20
    CAngle GetCourse() const;                     // 0x1400f1100 (Fleet.cpp)

    uint8_t    m_pad10[8]; // +0x10..+0x17
    CFleetShip m_aShip[5]; // +0x18..+0x67
};
static_assert(offsetof(CFleet, m_aShip) == 0x18, "CFleet::m_aShip offset");

class CPlayerFleetData {
public:
    int GetPostAbility(EPost nPost, EAbility nAbility); // 0x1401de8d0
    CPerson* GetPostSpeakerPtr(EPost nPost);            // 0x1401de960

    uint8_t m_pad00[0x138];
};
static_assert(sizeof(CPlayerFleetData) == 0x138, "CPlayerFleetData size");

class CFleetElement {
public:
    struct SMobileFleet* GetMobileFleet(int);      // 0x1400f3360 (Fleet.cpp)
    int GetPlayerDeckSkill(int, int);       // 0x1400f3ef0 (Fleet.cpp)
    CPlayerFleetData* GetPlayerFleet();               // 0x140084870 (CombatCrew.cpp)
    int GetPlayerDeckAbility(int nPost, int nAbility); // 0x14014a380
    CFleet* GetPlayerFleetRaw();                       // 0x14009bd40

    uint8_t          m_pad00[0x3600];    // +0x0000..+0x35FF
    CPlayerFleetData m_PlayerData;  // +0x3600..+0x3737
    uint8_t          m_pad3738[0x90]; // +0x3738..+0x37C7 the six local fleets (Fleet.h m_aLocalFleet)
};
static_assert(offsetof(CFleetElement, m_PlayerData) == 0x3600, "CFleetElement::m_PlayerData");

// External global getters & math helpers
CItem* GetItem(int eItem);                                       // 0x14006fe40
int DeckMinInt(int a, int b);                                    // 0x140094060
CShip* GetShipByID(int eShip);                                   // 0x1400a8110
CTown* GetTownByID(int eTown);                                   // 0x1400a8330
CFleet* GetFleet(int eFleet);                                    // 0x1400bbb60
int GetCrtRandMod(int nMax);                                     // 0x140140ab0
unsigned int IntSqrtScaled(unsigned int dwVal, unsigned int dwScale); // 0x140140e10
CFleetElement* GetFleetElement();                                // 0x1402a7c30
CMobileShipElement* GetMobileShipElement();                      // 0x1402a8050

#define MinInt DeckMinInt
#define RandInt GetCrtRandMod
#define IntSqrt IntSqrtScaled
#define GetTown GetTownByID

// Local helper forward declarations
static EMobileFleet& operator++(EMobileFleet& rVal);       // 0x140148e40
static EMobileShip& operator++(EMobileShip& rVal);         // 0x140148e70
static EShell& operator++(EShell& rVal);                   // 0x140148ea0
static ESkill& operator++(ESkill& rVal);                   // 0x140148ed0
static uint8_t FleetToByte(const EFleet& rVal);            // 0x140149850
static CFleet* GetPlayerFleet();                           // 0x14014a2b0
static CPlayerFleetData* GetPlayerFleetData();             // 0x14014a2f0
static int GetPlayerDeckAbility(int nPost, int nAbility);  // 0x14014a330
static int GetPlayerDeckSkill(int nPost, int nSkill);      // 0x14014a5c0
static uint8_t MobileShipToByte(const EMobileShip& rVal);  // 0x14014b6b0
static uint8_t ModeToByte(const int& rVal);                // 0x14014b740
static uint8_t ShipToByte(const EShip& rVal);              // 0x14014ca80
static uint16_t CrewToWord(const int& rVal);               // 0x14014caa0
static uint16_t DurabilityToWord(const int& rVal);         // 0x14014cae0
static uint8_t TownToByte(const ETown& rVal);              // 0x14014cb40

// ==========================================================================
// MobileShip.cpp function implementations (102 functions: 0x140148e40..0x14014cbd0)
// ==========================================================================

// FUNCTION: DK4HD 0x140148e40
static EMobileFleet& operator++(EMobileFleet& rVal)
{
    rVal = (EMobileFleet)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140148e70
static EMobileShip& operator++(EMobileShip& rVal)
{
    rVal = (EMobileShip)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140148ea0
static EShell& operator++(EShell& rVal)
{
    rVal = (EShell)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140148ed0
static ESkill& operator++(ESkill& rVal)
{
    rVal = (ESkill)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140148f00
BOOL CMobileShip::Attach(EFleet eFleet, int nSlot)
{
    CFleet* pFleet = GetFleet(eFleet);
    if (pFleet != NULL) {
        EShip eShip = static_cast<EShip>(pFleet->GetShipID(nSlot));
        if (eShip != INVALID_SHIP) {
            CShip* pShip = GetShipByID(eShip);
            m_byShip.m_byVal = ShipToByte(eShip);
            m_Pos = *reinterpret_cast<const CCrustPos*>(&static_cast<const SPoint&>(pFleet->GetPos()));
            m_byAngle = static_cast<uint8_t>(reinterpret_cast<const CFleet*>(pFleet)->GetCourse().Get());
            m_wDurability.m_wVal = DurabilityToWord(pShip->GetDurability());
            m_wCrew.m_wVal = CrewToWord(pShip->GetCrew());
            m_byMode.m_byVal = ModeToByte(8);
            m_Flags.m_byFlags = 0;
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401490f0
void CMobileShipElement::AddLocus(EMobileFleet eMobileFleet, const SLocus& rLocus)
{
    for (int i = 0x40; i > 0; --i) {
        m_aLocus[eMobileFleet][i] = m_aLocus[eMobileFleet][i - 1];
    }
    m_aLocus[eMobileFleet][0] = rLocus;
}

// FUNCTION: DK4HD 0x140149200
void CMobileShipElement::AddFloatPos(const SWorldPos& rPos)
{
    for (int i = 0; i < 6; ++i) {
        uint8_t byMask = (uint8_t)(1 << i);
        if ((m_byItemFlags & byMask) == 0) {
            m_byItemFlags |= byMask;
            m_aFloatPos[i] = rPos;
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1401492e0
CItem* CMobileShip::CaptureFigureHead()
{
    EItem eItem = static_cast<EItem>(GetShip()->GetFigureHeadItem());
    if (eItem != INVALID_ITEM) {
        CItem* pItem = GetItem(eItem);
        if (eItem != (EItem)0x79) {
            pItem->ChangeOwner(ITEMOWNER_PLAYER, 6, FALSE);
            if (GetMaxDurability() < GetDurability()) {
                SetDurability(GetMaxDurability());
            }
            return pItem;
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140149420
BOOL CBattleGun::CanFire() const
{
    return (m_wReloadCount == m_wReloadMax) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140149480
void CBattleGun::Clear()
{
    m_wReloadMax = 0;
}

// FUNCTION: DK4HD 0x1401494a0
void CMobileShip::ClearShip()
{
    Invalidate();
}

// FUNCTION: DK4HD 0x1401494e0
BOOL CMobileShip::Commit()
{
    CShip* pShip = GetShip();
    if (pShip != NULL) {
        if (pShip->IsPlayerShip()) {
            pShip->SetDurability(m_wDurability.Get());
            pShip->SetCrew(m_wCrew.Get());
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401495c0
void CShell::Create(CBattleGun* pGun, int nDamage, SWorldPos ptStart, SWorldPos ptTarget)
{
    m_byShooter.m_byVal = MobileShipToByte(pGun->GetMobileShipID());
    m_wTime = 0;
    m_wDamage = (uint16_t)nDamage;
    m_Pos = ptStart;
    m_wTimeMax = (uint16_t)(IntSqrt(VecWorldLengthSq(GetWorldDelta(*reinterpret_cast<const SPoint2D*>(&ptTarget), *reinterpret_cast<const SPoint2D*>(&m_Pos))), 1) / 4);
    m_TargetPos.x = ptTarget.x + RandInt(m_wTimeMax * 0x180) - (m_wTimeMax * 0x180) / 2;
    m_TargetPos.y = ptTarget.y + RandInt(m_wTimeMax * 0x180) - (m_wTimeMax * 0x180) / 2;
    m_Vel = GetWorldDelta(*reinterpret_cast<const SPoint2D*>(&m_Pos), *reinterpret_cast<const SPoint2D*>(&m_TargetPos));
    pGun->SetFired(VectorToAngle(m_Vel));
    m_Vel.x /= m_wTimeMax;
    m_Vel.y /= m_wTimeMax;
}

// FUNCTION: DK4HD 0x140149830
EFleet SByteFleet::Get() const
{
    return (EFleet)m_byVal;
}

// FUNCTION: DK4HD 0x140149850
static uint8_t FleetToByte(const EFleet& rVal)
{
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x140149870
CBattleGun* CMobileShip::GetBattleGun() const
{
    EMobileShip eID = GetMobileShipElement()->GetID(this);
    return GetMobileShipElement()->GetBattleGun(eID);
}

// FUNCTION: DK4HD 0x1401498d0
CBattleGun* CMobileShipElement::GetBattleGun(int nIdx)
{
    return &m_aBattleGun[nIdx];
}

// FUNCTION: DK4HD 0x140149900
int CMobileShipElement::GetBattleGunID(const CBattleGun* pGun) const
{
    int nID = (int)(pGun - m_aBattleGun);
    return nID;
}

// FUNCTION: DK4HD 0x140149970
CTown* CMobileShipElement::GetBattleTown() const
{
    return (m_byTown.Get() == INVALID_TOWN) ? NULL : GetTown(m_byTown.Get());
}

// FUNCTION: DK4HD 0x140149a00
SPoint SWorldPos::ToCrustPos() const
{
    SPoint pos;
    pos.x = x / 128;
    pos.y = y / 128;
    return pos;
}

// FUNCTION: DK4HD 0x140149aa0
EMobileShip CMobileShipElement::GetEmptyMobileShip(EMobileFleet eMobileFleet)
{
    int nStart = eMobileFleet * 5;
    int nEnd = (eMobileFleet + 1) * 5;
    for (EMobileShip eMobileShip = (EMobileShip)nStart; eMobileShip < nEnd; ++eMobileShip) {
        if (!m_aMobileShip[eMobileShip].IsValid()) {
            return eMobileShip;
        }
    }
    return INVALID_MOBILESHIP;
}

// FUNCTION: DK4HD 0x140149b80
EFleet CMobileShipElement::GetFixedTargetFleet() const
{
    return m_byTargetFleet.Get();
}

// FUNCTION: DK4HD 0x140149bd0
EFleet CMobileShip::GetFleetID() const
{
    return static_cast<EFleet>(GetMobileFleet()->GetFleetID());
}

#define MS_MIN(a, b) ((a) < (b) ? (a) : (b))

// FUNCTION: DK4HD 0x140149c20
int CShell::GetHeight() const
{
    return MS_MIN(m_wTimeMax / 3, MS_MIN(m_wTime, m_wTimeMax - m_wTime)) * 2;
}

#undef MS_MIN

// FUNCTION: DK4HD 0x140149d50
EMobileShip CMobileShip::GetID() const
{
    return GetMobileShipElement()->GetID(this);
}

// FUNCTION: DK4HD 0x140149da0
const SLocus* CMobileShipElement::GetLocus(EMobileFleet eMobileFleet, int nSlot) const
{
    return &m_aLocus[eMobileFleet][(nSlot * 16) / 2];
}

// FUNCTION: DK4HD 0x140149e20
EMobileShip CFleet::GetMobileShipID(int nSlot) const
{
    return m_aShip[nSlot].GetMobileShipID();
}

// FUNCTION: DK4HD 0x140149e80
SMobileFleet* CMobileShip::GetMobileFleet() const
{
    return static_cast<SMobileFleet*>(GetFleetElement()->GetMobileFleet(GetMobileFleetID()));
}

// FUNCTION: DK4HD 0x140149ee0
EMobileFleet CMobileShip::GetMobileFleetID() const
{
    return (EMobileFleet)(GetID() / 5);
}

// FUNCTION: DK4HD 0x140149f30
CMobileShip* CBattleGun::GetMobileShip() const
{
    return GetMobileShipElement()->GetMobileShip(GetMobileShipID());
}

// FUNCTION: DK4HD 0x140149f90
CMobileShip* CMobileShipElement::GetMobileShip(EMobileShip eID)
{
    if (eID >= 0 && eID < NUM_MOBILESHIP) {
        return &m_aMobileShip[eID];
    } else {
        return NULL;
    }
}

// FUNCTION: DK4HD 0x140149fd0
CMobileShip* CShell::GetMobileShip() const
{
    return GetMobileShipElement()->GetMobileShip(GetMobileShipID());
}

// FUNCTION: DK4HD 0x14014a030
int CBitFlags8::GetFlag(int nBit) const
{
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14014a090
EMobileShip CBattleGun::GetMobileShipID() const
{
    int nID = GetMobileShipElement()->GetBattleGunID(this);
    if (nID >= NUM_MOBILESHIP) {
        return INVALID_MOBILESHIP;
    }
    return (EMobileShip)nID;
}

// FUNCTION: DK4HD 0x14014a0f0
EMobileShip CFleetShip::GetMobileShipID() const
{
    return m_byMobileShip.Get();
}

// FUNCTION: DK4HD 0x14014a140
EMobileShip CMobileShipElement::GetID(const CMobileShip* pShip) const
{
    EMobileShip eID = (EMobileShip)(pShip - m_aMobileShip);
    return eID;
}

// FUNCTION: DK4HD 0x14014a1a0
EMobileShip CShell::GetMobileShipID() const
{
    return m_byShooter.Get();
}

// FUNCTION: DK4HD 0x14014a1f0
CShell* CMobileShipElement::GetEmptyShell()
{
    for (EShell eShell = SHELL_MIN; eShell < NUM_SHELL; ++eShell) {
        if (!m_aShell[eShell].IsValidShell()) {
            return &m_aShell[eShell];
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14014a2b0
static CFleet* GetPlayerFleet()
{
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x14014a2f0
static CPlayerFleetData* GetPlayerFleetData()
{
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x14014a330
static int GetPlayerDeckAbility(int nPost, int nAbility)
{
    return GetFleetElement()->GetPlayerDeckAbility(nPost, nAbility);
}

// FUNCTION: DK4HD 0x14014a380
int CFleetElement::GetPlayerDeckAbility(int nPost, int nAbility)
{
    return m_PlayerData.GetPostAbility(static_cast<EPost>(nPost), static_cast<EAbility>(nAbility));
}

// FUNCTION: DK4HD 0x14014a3e0
int CMobileShip::GetPostAbility(int nPost, int nAbility) const
{
    CFleet* pFleet = GetFleet(GetFleetID());
    if (pFleet->IsPlayerFleet()) {
        if (GetShipID() == pFleet->GetFlagshipId()) {
            return GetPlayerDeckAbility(nPost, nAbility);
        } else {
            return GetShip()->GetCaptain()->GetAbility(static_cast<EAbility>(nAbility));
        }
    } else {
        return static_cast<CPerson*>(pFleet->GetLeaderPerson())->GetAbility(static_cast<EAbility>(nAbility));
    }
}

// FUNCTION: DK4HD 0x14014a4e0
CPerson* CMobileShip::GetPostPerson(int nPost) const
{
    SMobileFleet* pMF = GetMobileFleet();
    CFleet* pFleet = GetFleet(pMF->GetFleetID());
    if (pMF->GetSide() == 0) {
        if (GetID() == pFleet->GetMobileShipID(0)) {
            return GetPlayerFleetData()->GetPostSpeakerPtr(static_cast<EPost>(nPost));
        } else {
            return GetShip()->GetCaptain();
        }
    } else {
        return static_cast<CPerson*>(pFleet->GetLeaderPerson());
    }
}

// FUNCTION: DK4HD 0x14014a5c0
static int GetPlayerDeckSkill(int nPost, int nSkill)
{
    return GetFleetElement()->GetPlayerDeckSkill(nPost, nSkill);
}

// FUNCTION: DK4HD 0x14014a610
int CMobileShip::GetPostSkill(int nPost, int nSkill) const
{
    CFleet* pFleet = GetFleet(GetFleetID());
    if (pFleet->IsPlayerFleet()) {
        if (GetShipID() == pFleet->GetFlagshipId()) {
            return GetPlayerDeckSkill(nPost, nSkill);
        } else {
            return GetShip()->GetCaptain()->GetSkill(static_cast<ESkill>(nSkill));
        }
    } else {
        return static_cast<CPerson*>(pFleet->GetLeaderPerson())->GetSkill(static_cast<ESkill>(nSkill));
    }
}

// FUNCTION: DK4HD 0x14014a710
EFleet CMobileShipElement::GetTargetFleet(BOOL bAllowEnemy) const
{
    if (!bAllowEnemy) {
        return GetFixedTargetFleet();
    }
    for (EMobileFleet eMobileFleet = MOBILEFLEET_MIN; eMobileFleet < NUM_MOBILEFLEET; ++eMobileFleet) {
        SMobileFleet* pMF = static_cast<SMobileFleet*>(GetFleetElement()->GetMobileFleet(eMobileFleet));
        if (pMF->IsValid() && pMF->GetSide() == 2) {
            return static_cast<EFleet>(pMF->GetFleetID());
        }
    }
    return INVALID_FLEET;
}

// FUNCTION: DK4HD 0x14014a7f0
void CMobileShip::Invalidate()
{
    if (m_byShip.m_byVal != INVALID_SHIP) {
        m_byShip.m_byVal = INVALID_SHIP;
        GetBattleGun()->Clear();
    }
}

// FUNCTION: DK4HD 0x14014a860
void CBattleGun::Init(SGameSeed* pInfo)
{
    (void)pInfo;
    m_bFired = FALSE;
    Clear();
}

// FUNCTION: DK4HD 0x14014a8b0
void CMobileShip::Init(SGameSeed* pInfo)
{
    (void)pInfo;
    Invalidate();
}

// FUNCTION: DK4HD 0x14014a900
void CMobileShipElement::Init(SGameSeed* pInfo)
{
    int i;
    for (i = 0; i < NUM_MOBILESHIP; ++i) {
        m_aMobileShip[i].Init(pInfo);
    }
    for (i = 0; i < 0x15; ++i) {
        m_aBattleGun[i].Init(pInfo);
    }
    for (i = 0; i < NUM_SHELL; ++i) {
        m_aShell[i].Init(pInfo);
    }
    m_byTown.m_byVal = TownToByte(INVALID_TOWN);
    m_wTownDurability = 0;
    m_byItemFlags = 0;
    m_byTargetFleet.m_byVal = FleetToByte(INVALID_FLEET);
}

// FUNCTION: DK4HD 0x14014aad0
void CShell::Init(SGameSeed* pInfo)
{
    (void)pInfo;
    Clear();
}

// FUNCTION: DK4HD 0x14014ab10
BOOL CMobileShip::IsActive() const
{
    if (!IsValid()) {
        return FALSE;
    }
    switch (GetMode()) {
    case 4:
    case 5:
    case 6:
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14014ab90
BOOL CMobileShipElement::IsFloatPosActive(int nIdx) const
{
    return (m_byItemFlags & (1 << nIdx)) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014ac00
BOOL CShell::IsFinished() const
{
    return (m_wTime >= m_wTimeMax + 3) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014ac70
BOOL CShell::IsFlying() const
{
    return (m_wTime < m_wTimeMax) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014acd0
BOOL CMobileShip::IsFlag(int nBit) const
{
    return (m_Flags.GetFlag(nBit) > 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014ad40
BOOL CMobileShip::IsNormalShip() const
{
    return IsNormalShipType(GetShipTypeID());
}

// FUNCTION: DK4HD 0x14014ad90
BOOL IsNormalShipType(int nType)
{
    return (nType < 0x22) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014ade0
BOOL CBattleGun::IsActive() const
{
    return (m_wReloadMax != 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014ae40
BOOL IsValidShellID(int nID)
{
    return (nID >= 0 && nID < NUM_SHELL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014aea0
BOOL CMobileShip::IsPlayerSide() const
{
    return GetMobileFleet()->IsPlayerSide();
}

// FUNCTION: DK4HD 0x14014aef0
BOOL CShell::IsValidShell() const
{
    return (m_wTimeMax > 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014af50
BOOL CMobileShipElement::HasFixedTargetFleet() const
{
    return (m_byTargetFleet.Get() != INVALID_FLEET) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14014afc0
int CBattleGun::Load(CSaveDataFile* pFile)
{
    ((CSaveDataFile*)pFile)->LoadWord(&m_wReloadCount, 0);
    ((CSaveDataFile*)pFile)->LoadWord(&m_wReloadMax, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14014b040
int CMobileShip::Load(CSaveDataFile* pFile)
{
    ((CSaveDataFile*)pFile)->LoadByte(&m_byShip, 0);
    ((CSaveDataFile*)pFile)->LoadDword(&m_Pos.x, 0);
    ((CSaveDataFile*)pFile)->LoadDword(&m_Pos.y, 0);
    ((CSaveDataFile*)pFile)->LoadByte(&m_byAngle, 0);
    ((CSaveDataFile*)pFile)->LoadWord(&m_wDurability, 0);
    ((CSaveDataFile*)pFile)->LoadWord(&m_wCrew, 0);
    ((CSaveDataFile*)pFile)->LoadByte(&m_byMode, 0);
    ((CSaveDataFile*)pFile)->LoadByte(&m_Flags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14014b180
int CMobileShipElement::Load(CSaveDataFile* pFile)
{
    int i;
    for (i = 0; i < NUM_MOBILESHIP; ++i) {
        m_aMobileShip[i].Load(pFile);
    }
    for (i = 0; i < 0x15; ++i) {
        m_aBattleGun[i].Load(pFile);
    }
    for (i = 0; i < NUM_SHELL; ++i) {
        m_aShell[i].Load(pFile);
    }
    ((CSaveDataFile*)pFile)->LoadByte(&m_byTown, 0);
    ((CSaveDataFile*)pFile)->LoadWord(&m_wTownDurability, 0);
    for (i = 0; i < NUM_MOBILEFLEET; ++i) {
        for (int j = 0; j < 0x41; ++j) {
            ((CSaveDataFile*)pFile)->LoadByte(&m_aLocus[i][j].m_byAngle, 0);
            ((CSaveDataFile*)pFile)->LoadDword(&m_aLocus[i][j].m_Pos.x, 0);
            ((CSaveDataFile*)pFile)->LoadDword(&m_aLocus[i][j].m_Pos.y, 0);
        }
    }
    ((CSaveDataFile*)pFile)->LoadByte(&m_byItemFlags, 0);
    for (i = 0; i < 6; ++i) {
        ((CSaveDataFile*)pFile)->LoadDword(&m_aFloatPos[i].x, 0);
        ((CSaveDataFile*)pFile)->LoadDword(&m_aFloatPos[i].y, 0);
    }
    ((CSaveDataFile*)pFile)->LoadByte(&m_byTargetFleet, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14014b510
int CShell::Load(CSaveDataFile* pFile)
{
    ((CSaveDataFile*)pFile)->LoadDword(&m_TargetPos.x, 0);
    ((CSaveDataFile*)pFile)->LoadDword(&m_TargetPos.y, 0);
    ((CSaveDataFile*)pFile)->LoadDword(&m_Pos.x, 0);
    ((CSaveDataFile*)pFile)->LoadDword(&m_Pos.y, 0);
    ((CSaveDataFile*)pFile)->LoadDword(&m_Vel.x, 0);
    ((CSaveDataFile*)pFile)->LoadDword(&m_Vel.y, 0);
    ((CSaveDataFile*)pFile)->LoadWord(&m_wTime, 0);
    ((CSaveDataFile*)pFile)->LoadWord(&m_wTimeMax, 0);
    ((CSaveDataFile*)pFile)->LoadWord(&m_wDamage, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14014b670
EMobileFleet SByteMobileFleet::Get() const
{
    return (EMobileFleet)m_byVal;
}

// FUNCTION: DK4HD 0x14014b690
EMobileShip SByteMobileShip::Get() const
{
    return (EMobileShip)m_byVal;
}

// FUNCTION: DK4HD 0x14014b6b0
static uint8_t MobileShipToByte(const EMobileShip& rVal)
{
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x14014b6d0
uint8_t CBitFlags8::BitMask(int nBit)
{
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x14014b720
int SByteMode::Get() const
{
    return m_byVal;
}

// FUNCTION: DK4HD 0x14014b740
static uint8_t ModeToByte(const int& rVal)
{
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x14014b760
void CMobileShipElement::MoveFloatPos(int nPower, COceanMapData* pMap)
{
    for (int i = 0; i < 6; ++i) {
        if (IsFloatPosActive(i)) {
            SWorldPos pos = m_aFloatPos[i];
            pos.x += RandInt(nPower * 2 + 1);
            pos.y += RandInt(nPower * 2 + 1);
            if (pMap == NULL || !pMap->IsNotOceanPos((*(const POINT*)(&(pos.ToCrustPos()))))) {
                m_aFloatPos[i] = pos;
            }
        }
    }
}

// FUNCTION: DK4HD 0x14014b8b0
void CBattleGun::ResetReload()
{
    m_wReloadCount = 0;
    SetReloadMax();
}

// FUNCTION: DK4HD 0x14014b900
void CMobileShip::RestoreStats()
{
    int nTotal = 0;
    CPerson* pPerson = NULL;
    EFleet eFleet = GetFleetID();
    CForce* pForce = static_cast<CForce*>(GetFleet(eFleet)->GetForce());
    if (pForce != NULL) {
        pPerson = pForce->GetLeader();
    } else {
        pPerson = static_cast<CPerson*>(GetFleet(eFleet)->GetLeaderPerson());
    }
    if (pPerson != NULL) {
        for (ESkill eSkill = SKILL_MIN; eSkill < NUM_SKILL; ++eSkill) {
            nTotal += pPerson->GetSkill(eSkill);
        }
    } else {
        nTotal = RandInt(300) + 300;
    }
    int nMinCrew = GetMinCrew();
    int nMaxCrew = GetMaxCrew();
    int nCrew = nMinCrew + (nMaxCrew - nMinCrew) * nTotal / 600 + 5;
    SetCrew(MinInt(nCrew - RandInt(6), nMaxCrew));
    SetDurability(GetMaxDurability());
}

// FUNCTION: DK4HD 0x14014bb20
void CMobileShip::ResetBattleState()
{
    m_byMode.m_byVal = ModeToByte(8);
    m_Flags.m_byFlags = 0;
}

// FUNCTION: DK4HD 0x14014bb80
void CMobileShipElement::ResetBattleTown()
{
    if (m_byTown.Get() != INVALID_TOWN) {
        m_byTown.m_byVal = TownToByte(INVALID_TOWN);
        if (m_aBattleGun[0x14].IsActive()) {
            m_aBattleGun[0x14].Clear();
        }
    }
}

// FUNCTION: DK4HD 0x14014bc40
int CBattleGun::Save(CSaveDataFile* pFile) const
{
    ((CSaveDataFile*)pFile)->SaveWord(&m_wReloadCount, 0);
    ((CSaveDataFile*)pFile)->SaveWord(&m_wReloadMax, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14014bcc0
int CMobileShip::Save(CSaveDataFile* pFile) const
{
    ((CSaveDataFile*)pFile)->SaveByte(&m_byShip, 0);
    ((CSaveDataFile*)pFile)->SaveDword(&m_Pos.x, 0);
    ((CSaveDataFile*)pFile)->SaveDword(&m_Pos.y, 0);
    ((CSaveDataFile*)pFile)->SaveByte(&m_byAngle, 0);
    ((CSaveDataFile*)pFile)->SaveWord(&m_wDurability, 0);
    ((CSaveDataFile*)pFile)->SaveWord(&m_wCrew, 0);
    ((CSaveDataFile*)pFile)->SaveByte(&m_byMode, 0);
    ((CSaveDataFile*)pFile)->SaveByte(&m_Flags, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14014be00
int CMobileShipElement::Save(CSaveDataFile* pFile) const
{
    int i;
    for (i = 0; i < NUM_MOBILESHIP; ++i) {
        m_aMobileShip[i].Save(pFile);
    }
    for (i = 0; i < 0x15; ++i) {
        m_aBattleGun[i].Save(pFile);
    }
    for (i = 0; i < NUM_SHELL; ++i) {
        m_aShell[i].Save(pFile);
    }
    ((CSaveDataFile*)pFile)->SaveByte(&m_byTown, 0);
    ((CSaveDataFile*)pFile)->SaveWord(&m_wTownDurability, 0);
    for (i = 0; i < NUM_MOBILEFLEET; ++i) {
        for (int j = 0; j < 0x41; ++j) {
            ((CSaveDataFile*)pFile)->SaveByte(&m_aLocus[i][j].m_byAngle, 0);
            ((CSaveDataFile*)pFile)->SaveDword(&m_aLocus[i][j].m_Pos.x, 0);
            ((CSaveDataFile*)pFile)->SaveDword(&m_aLocus[i][j].m_Pos.y, 0);
        }
    }
    ((CSaveDataFile*)pFile)->SaveByte(&m_byItemFlags, 0);
    for (i = 0; i < 6; ++i) {
        ((CSaveDataFile*)pFile)->SaveDword(&m_aFloatPos[i].x, 0);
        ((CSaveDataFile*)pFile)->SaveDword(&m_aFloatPos[i].y, 0);
    }
    ((CSaveDataFile*)pFile)->SaveByte(&m_byTargetFleet, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14014c190
int CShell::Save(CSaveDataFile* pFile) const
{
    ((CSaveDataFile*)pFile)->SaveDword(&m_TargetPos.x, 0);
    ((CSaveDataFile*)pFile)->SaveDword(&m_TargetPos.y, 0);
    ((CSaveDataFile*)pFile)->SaveDword(&m_Pos.x, 0);
    ((CSaveDataFile*)pFile)->SaveDword(&m_Pos.y, 0);
    ((CSaveDataFile*)pFile)->SaveDword(&m_Vel.x, 0);
    ((CSaveDataFile*)pFile)->SaveDword(&m_Vel.y, 0);
    ((CSaveDataFile*)pFile)->SaveWord(&m_wTime, 0);
    ((CSaveDataFile*)pFile)->SaveWord(&m_wTimeMax, 0);
    ((CSaveDataFile*)pFile)->SaveWord(&m_wDamage, 0);
    return 1;
}

// FUNCTION: DK4HD 0x14014c2f0
void CMobileShipElement::SetAllLocus(EMobileFleet eMobileFleet, const SLocus& rLocus)
{
    for (int i = 0; i < sizeof(m_aLocus[0]) / sizeof(m_aLocus[0][0]); ++i) {
        m_aLocus[eMobileFleet][i] = rLocus;
    }
}

// FUNCTION: DK4HD 0x14014c390
void CMobileShipElement::SetBattleTown(ETown eTown)
{
    m_byTown.m_byVal = TownToByte(eTown);
    int nArmament = GetTown(eTown)->GetDevelop(static_cast<ETownDevelop>(1));
    m_wTownDurability = (uint16_t)(nArmament - nArmament / 10);
    if (!m_aBattleGun[0x14].IsActive()) {
        m_aBattleGun[0x14].ResetReload();
    }
}

// FUNCTION: DK4HD 0x14014c480
void CMobileShip::SetCrew(int nCrew)
{
    if (IsNormalShip() && nCrew < GetMinCrew() / 4 && !IsFlag(0)) {
        SetFlag(0, TRUE);
    }
    m_wCrew.m_wVal = CrewToWord(nCrew);
    // Figurehead 0x0B (item 200, the admiral's statue): a ship of the other side keeps at least 1 crew.
    if (m_wCrew.m_wVal == 0 && GetFigureHead() == 0x0B && GetMobileFleet()->GetSide() != 0) {
        m_wCrew.m_wVal = 1;
    }
}

// FUNCTION: DK4HD 0x14014c580
void CMobileShip::SetDurability(int nDur)
{
    if (IsNormalShip() && nDur < GetMaxDurability() / 4 && !IsFlag(0)) {
        SetFlag(0, TRUE);
    }
    m_wDurability.m_wVal = DurabilityToWord(nDur);
    if (m_wDurability.m_wVal == 0) {
        switch (GetFigureHead()) {
        case 7:                 // figurehead 7 (item 121, the devil's statue): never sinks
            m_wDurability.m_wVal = 1;
            break;
        case 0x0B:              // figurehead 0x0B (item 200, the admiral's statue): the other side keeps 1
            if (GetMobileFleet()->GetSide() != 0) {
                m_wDurability.m_wVal = 1;
            }
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14014c6b0
void CBattleGun::SetFired(const CAngle& rAngle)
{
    ResetReload();
    m_bFired = TRUE;
    m_Angle = rAngle;
}

// FUNCTION: DK4HD 0x14014c720
void CMobileShip::SetFlag(int nBit, BOOL bVal)
{
    m_Flags.SetFlag(nBit, bVal);
}

// FUNCTION: DK4HD 0x14014c780
void CBitFlags8::SetFlag(int nBit, BOOL bVal)
{
    if (bVal) {
        m_byFlags |= BitMask(nBit);
    } else {
        m_byFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x14014c820
void CShell::Clear()
{
    m_wTime = 0;
    m_wTimeMax = 0;
    m_wDamage = 0;
    m_Pos.x = 0;
    m_Pos.y = 0;
    m_TargetPos.x = 0;
    m_TargetPos.y = 0;
}

// FUNCTION: DK4HD 0x14014c890
void CBattleGun::SetReloadMax()
{
    int nBase = 1;
    int nSkillTerm = 1;
    CMobileShip* pShip = GetMobileShip();
    if (pShip != NULL) {
        if (pShip->IsValid()) {
            nBase = 5 - pShip->GetCabinCount(8);
            if (pShip->GetShipID() == GetPlayerFleet()->GetFlagshipId()) {
                nSkillTerm = (1100 - GetPlayerDeckSkill(9, 6)) / 10;
            } else {
                nSkillTerm = (550 - pShip->GetPostSkill(9, 6)) / 10;
            }
        }
    } else {
        nBase = 0;
        int nArm = GetMobileShipElement()->GetBattleTown()->GetDevelop(static_cast<ETownDevelop>(1)) / 20 + 1;
        nSkillTerm = (550 - nArm) / 10;
    }
    if (nSkillTerm <= 0) {
        nSkillTerm = 1;
    }
    m_wReloadMax = (uint16_t)(nBase + nSkillTerm);
}

// FUNCTION: DK4HD 0x14014ca60
EShip SByteShip::Get() const
{
    return (EShip)m_byVal;
}

// FUNCTION: DK4HD 0x14014ca80
static uint8_t ShipToByte(const EShip& rVal)
{
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x14014caa0
static uint16_t CrewToWord(const int& rVal)
{
    return (uint16_t)rVal;
}

// FUNCTION: DK4HD 0x14014cac0
int SWordCrew::Get() const
{
    return m_wVal;
}

// FUNCTION: DK4HD 0x14014cae0
static uint16_t DurabilityToWord(const int& rVal)
{
    return (uint16_t)rVal;
}

// FUNCTION: DK4HD 0x14014cb00
int SWordDurability::Get() const
{
    return m_wVal;
}

// FUNCTION: DK4HD 0x14014cb20
ETown SByteTown::Get() const
{
    return (ETown)m_byVal;
}

// FUNCTION: DK4HD 0x14014cb40
static uint8_t TownToByte(const ETown& rVal)
{
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x14014cb60
void CBattleGun::Update()
{
    if (IsActive() && !CanFire()) {
        ++m_wReloadCount;
    }
}

// FUNCTION: DK4HD 0x14014cbd0
void CShell::Update()
{
    if (IsValidShell()) {
        ++m_wTime;
        if (IsFlying()) {
            AddWorldPos(reinterpret_cast<SPoint2D*>(&m_Pos), m_Vel);
        } else if (IsFinished()) {
            Clear();
        }
    }
}
