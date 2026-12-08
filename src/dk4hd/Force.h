#pragma once

#include <stdint.h>
#include "Scheme.h"

enum ESeaArea {
    SEAAREA_NORTH_EUROPE   = 0,
    SEAAREA_MEDITERRANEAN  = 1,
    SEAAREA_AFRICA         = 2,
    SEAAREA_INDIA          = 3,
    SEAAREA_SOUTHEAST_ASIA = 4,
    SEAAREA_EAST_ASIA      = 5,
    SEAAREA_NEW_WORLD      = 6,
    NUM_SEAAREA            = 7,
    INVALID_SEAAREA        = 8,
};

enum EBattleResult {
    BATTLERESULT_MIN = 0,
    NUM_BATTLERESULT = 5,
};

enum EForceFailure {
    FORCEFAILURE_MIN = 0,
    NUM_FORCEFAILURE = 7,
};

enum ETownShare {
    TOWNSHARE_MIN = 0,
    NUM_TOWNSHARE = 3,
};

enum EForceKind {
    FORCEKIND_MERCHANT  = 0,
    FORCEKIND_PIRATE    = 1,
    FORCEKIND_MILITARY  = 2,
    FORCEKIND_CONQUEROR = 3,
    NUM_FORCEKIND       = 4,
};

enum EForcePolicy {
    FORCEPOLICY_EXPAND  = 0,
    FORCEPOLICY_NORMAL  = 1,
    FORCEPOLICY_WAR     = 2,
    NUM_FORCEPOLICY     = 3,
    INVALID_FORCEPOLICY = 4,
};

enum EForceRelation {
    FORCERELATION_NORMAL   = 0,
    FORCERELATION_ALLIANCE = 1,
    FORCERELATION_WAR      = 2,
    NUM_FORCERELATION      = 3,
    FORCERELATION_NONE     = 4,
};

enum EFleetOrder {
    FLEETORDER_ATTACK_PLAYER = 0,
    FLEETORDER_TRADE         = 1,
    FLEETORDER_CONTRACT      = 2,
    FLEETORDER_CALL_PORT     = 3,
    FLEETORDER_PATROL        = 4,
    FLEETORDER_ATTACK_TOWN   = 5,
    FLEETORDER_RETREAT       = 6,
    FLEETORDER_FLEE          = 7,
    FLEETORDER_ROAM          = 8,
    FLEETORDER_PIRATE        = 9,
};

enum EShipType {
    SHIPTYPE_MIN     = 0,
    NUM_SHIPTYPE     = 39,
    INVALID_SHIPTYPE = 40,
};

enum EShip {
    SHIP_MIN     = 0,
    NUM_SHIP     = 207,
    INVALID_SHIP = 208,
};

struct CBitFlags8 {
    uint8_t m_byFlags;
    void Set(int nBit, int bFlag);
};

class CTown;
class CPerson;
class CFleet;

class CForce : public CObject {
public:
    virtual int GetObjectType() const { return 4; }
    virtual int GetObjectID() const { return GetID(); }
    virtual const char* GetName() const;
    virtual int GetNameLength() const { return 0x12; }
    virtual int IsValid() const { return (m_byHomeTown != INVALID_TOWN) ? 1 : 0; }

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    void AddAttitude(EForce eForce, int nDelta);
    void AddMoney(int nDelta);
    void SubMoney(uint32_t dwAmount);
    void AddSeaPower(ESeaArea eSeaArea, int nDelta);

    int SetPolicyWar(EForce eTarget);
    int SetPolicyExpand();
    int SetPolicyNormal();
    void CheckCeasefire();
    void ClearPactTarget(EForce eForce);
    int CanStub1(EForce eForce);
    int CanEndWarNaturally(EForce eForce);
    int CanStub2(EForce eForce);
    int CanStub3(EForce eForce, int nVal);
    void ReturnWarFleetsToHome();
    void OnShareChanged(ETown eTown, int nDeltaShare, int nNewShare, EForce eOtherForce);
    void CheckOverlordWar(EForce eForce);
    int SellShipForFunds();
    void Think();

    EForce GetPolicyTarget() const;
    EForcePolicy GetPolicy() const;
    EForce GetPactTarget() const;
    ESeaArea GetHomeSeaArea() const;
    CTown* GetHomeTown() const;
    ETown GetHomeTownID() const;
    int GetAttitude(EForce eForce) const;
    EForceKind GetKind() const; // 0x1400f2c00 (Fleet.cpp)
    const char* GetKindName() const;
    EForceRelation GetRelation(EForce eForce) const;
    const char* GetRelationName(EForce eForce) const;
    uint32_t GetMoney() const;
    EForce GetID() const;
    int GetSeaPower(ESeaArea eSeaArea) const;
    int GetTotalSeaPower() const;
    CPerson* GetLeader() const;
    EPerson GetLeaderID() const;
    EForce GetBestFriend() const;
    const char* GetDisplayName() const;
    EForce GetOverlord() const;
    int IsKnown() const;
    int GetPlayerRelationKind() const;
    int GetWarForces(EForce* aeOut, EForce eExclude) const;
    int GetWarForcesSorted(EForce* aeOut, int bSort) const;

    int IsAlliedWithPlayer() const;
    int IsAtWar(EForce eForce) const;
    int IsPlayerVassal() const;
    int IsPlayerForce() const;
    int IsPlayerOverlord() const;
    int IsProtagonistWorld0Force() const;
    int IsLowerID(EForce eForce) const;
    void SetPactTarget(EForce eAlly, EForce eTarget);
    void OnShareLost(ETown eTown);
    int ChoosePolicy();
    void ClearOverlord();
    void Dissolve();
    void SetHomeTown(ETown eTown);
    void SetRelation(EForce eForce, EForceRelation eRel, EForce ePactTarget);
    void SetOverlord(EForce eOverlord);
    void UpdatePolicy();

    uint8_t  m_byLeader;                      // +0x08
    uint8_t  m_byKind;                        // +0x09
    uint8_t  m_byHomeTown;                    // +0x0A
    uint8_t  m_pad0B;                         // +0x0B
    uint32_t m_dwMoney;                       // +0x0C
    uint16_t m_awSeaPower[NUM_SEAAREA];    // +0x10..+0x1D
    uint8_t  m_byOverlord;                    // +0x1E
    uint8_t  m_abyRelation[NUM_FORCE];     // +0x1F..+0x37
    uint8_t  m_abyAttitude[NUM_FORCE];     // +0x38..+0x50
    uint8_t  m_byPactTarget;                  // +0x51
    uint8_t  m_byPolicy;                      // +0x52
    uint8_t  m_byPolicyTarget;                // +0x53
    uint8_t  m_pad54[4];                      // +0x54..+0x57
};
static_assert(sizeof(CForce) == 0x58, "CForce size must be 0x58");

class CForceFailure : public CObject {
public:
    virtual int GetObjectType() const { return 0x0F; }
    virtual int GetObjectID() const { return GetID(); }
    virtual const char* GetName() const;
    virtual int GetNameLength() const { return 0x12; }
    virtual int IsValid() const { return (m_byForce != INVALID_FORCE) ? 1 : 0; }

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    void Set(EForce eForce, int eKind, ETown eTown, int nTradingItem);
    EForce GetForce() const;
    ESeaArea GetID() const;
    void Invalidate();

    uint8_t m_byForce; // +0x08
    uint8_t m_byKind;  // +0x09
    uint8_t m_byTown;  // +0x0A
    uint8_t m_byTradingItem;   // +0x0B
    uint8_t m_pad0C[4];
};
static_assert(sizeof(CForceFailure) == 0x10, "CForceFailure size must be 0x10");

class CBattleResult : public CObject {
public:
    virtual int GetObjectType() const { return 0x12; }
    virtual int GetObjectID() const { return GetID(); }
    virtual const char* GetName() const;
    virtual int GetNameLength() const { return 0x12; }
    virtual int IsValid() const { return (m_byForce != INVALID_FORCE) ? 1 : 0; }

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    void AddSeaBattle(EForce eForce1, EForce eForce2, int bFlag);
    void AddTownAttackByForce(EForce eForce, ETown eTown, EForce eTargetForce, int bFlag);
    void AddTownAttack(EForce eForce, ETown eTown, int bFlag);
    EBattleResult GetID() const;
    int GetKind() const;
    int GetMonth() const;
    EForce GetForce() const;
    void Invalidate();
    void SetCurrentMonth();

    uint8_t    m_byForce;       // +0x08
    uint8_t    m_byTargetForce; // +0x09
    uint8_t    m_byTown;        // +0x0A
    CBitFlags8 m_Flags;         // +0x0B
    uint8_t    m_byMonth;       // +0x0C
    uint8_t    m_pad0D[3];      // +0x0D..+0x0F
};
static_assert(sizeof(CBattleResult) == 0x10, "CBattleResult size must be 0x10");

class CForceElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int GetElementKind() const { return 3; }
    virtual void Update(const SCalendar& rCal);

    CForce* Get(int eForce);
    CForce* GetPlayerForce();
    CForce* GetForce(EForce eForce);
    void AddPowerByBattle(EForce eWinner, EForce eLoser);
    EBattleResult GetBattleResultID(const CBattleResult* pObj) const;
    CBattleResult* GetFreeBattleResult();
    ESeaArea GetForceFailureID(const CForceFailure* pObj) const;
    EForce GetForceID(const CForce* pObj) const;
    EForce GetPlayerForceID() const;
    int GetSeaAreaForces(EForce* aeOut, ESeaArea eSeaArea) const;
    int GetHomeSeaAreaForces(EForce* aeOut, ESeaArea eSeaArea, EForce eExcl1, EForce eExcl2) const;
    EForce GetStrongestForce(ESeaArea eSeaArea) const;

    CForce        m_aForce[NUM_FORCE];             // +0x008..+0x89F
    CForceFailure m_aForceFailure[NUM_FORCEFAILURE];  // +0x8A0..+0x90F
    CBattleResult m_aBattleResult[NUM_BATTLERESULT];  // +0x910..+0x95F
};
static_assert(sizeof(CForceElement) == 0x960, "CForceElement size must be 0x960");

EForce GetScenarioPlayerForce(int nScenario);
void GetVyingForces(EForce eForce, int* abVying);
