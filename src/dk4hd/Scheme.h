#pragma once

#include <stdint.h>
#include "Village.h"

struct SGameSeed;
class CSaveDataFile;
struct SCalendar;

enum EScheme {
    SCHEME_MIN = 0,
    NUM_SCHEME = 24,
};

enum ESchemeKind {
    SCHEMEKIND_GOODWILL       = 0,
    SCHEMEKIND_MAKE_ALLIANCE  = 1,
    SCHEMEKIND_BREAK_ALLIANCE = 2,
    SCHEMEKIND_CEASEFIRE      = 3,
    SCHEMEKIND_DECLARE_WAR    = 4,
    SCHEMEKIND_INTIMIDATE     = 5,
    SCHEMEKIND_LURE_FLEET     = 6,
    SCHEMEKIND_FORGE_DOCUMENT = 7,
    SCHEMEKIND_SPREAD_RUMOR   = 8,
    SCHEMEKIND_BUY_SHARE      = 9,
    NUM_SCHEMEKIND            = 10,
    INVALID_SCHEMEKIND        = 11,
};

enum EForce {
    FORCE_MIN     = 0,
    NUM_FORCE     = 25,
    INVALID_FORCE = 26,
};

enum EPerson {
    PERSON_MIN     = 0,
    NUM_PERSON     = 235,
    INVALID_PERSON = 236,
};

enum ETown {
    TOWN_MIN     = 0,
    NUM_TOWN     = 97,
    INVALID_TOWN = 98,
};

enum EFleet {
    FLEET_MIN     = 0,
    NUM_FLEET     = 69,
    INVALID_FLEET = 70,
};

class CScheme : public CObject {
public:
    virtual int GetObjectType() const { return 0x0D; }
    virtual int GetObjectID() const { return GetID(); }
    virtual const char* GetName() const;
    virtual int GetNameLength() const { return 0x0A; }
    virtual int IsValid() const { return (m_byKind != INVALID_SCHEMEKIND) ? 1 : 0; }

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int Create(ESchemeKind eKind, EForce eActorForce, EPerson eActorPerson,
               EForce eTargetForce, int nDays, ETown eTown, EForce eTargetForce2);
    int CreateGoodwill(EForce eActorForce, EPerson eActorPerson, EForce eTargetForce, int nDays);
    int CreateMakeAlliance(EForce eActorForce, EPerson eActorPerson, EForce eTargetForce, EForce eTargetForce2, int nDays);
    int CreateBreakAlliance(EForce eActorForce, EPerson eActorPerson, EForce eTargetForce, int nDays);
    int CreateCeasefire(EForce eActorForce, EPerson eActorPerson, EForce eTargetForce, int nDays);
    int CreateDeclareWar(EForce eActorForce, EPerson eActorPerson, EForce eTargetForce, int nDays);
    int CreateBuyShare(EForce eActorForce, EPerson eActorPerson, EForce eTargetForce, ETown eTown, int nDays);
    int CreateSpreadRumor(EForce eActorForce, EPerson eActorPerson, EForce eTargetForce, ETown eTown, int nDays);
    void Execute();
    void ExecuteBreakAlliance();
    void ExecuteBuyShare();
    void ExecuteCeasefire();
    void ExecuteDeclareWar();
    void ExecuteGoodwill();
    void ExecuteIntimidate();
    void ExecuteMakeAlliance();
    void ExecuteLureFleet();
    void ExecuteForgeDocument();
    void ExecuteSpreadRumor();

    EForce GetTargetForce() const;
    EForce GetActorForce() const;
    uint32_t GetDueTime() const;
    int GetID() const;
    EPerson GetActorPerson() const;
    ESchemeKind GetKind() const;
    EForce GetTargetForce2() const;
    ETown GetTown() const;

    void Invalidate();
    int IsPlayerRelated() const;
    int IsPlayerInvolved() const;

    uint8_t  m_byKind;          // +0x08
    uint8_t  m_byActorForce;    // +0x09
    uint8_t  m_byActorPerson;   // +0x0A
    uint8_t  m_byTargetForce;   // +0x0B
    uint8_t  m_byTown;          // +0x0C
    uint8_t  m_byTargetForce2;  // +0x0D
    uint8_t  m_pad0E[2];        // +0x0E..+0x0F
    uint32_t m_dwDueTime;       // +0x10
    uint8_t  m_pad14[4];        // +0x14..+0x17
};
static_assert(sizeof(CScheme) == 0x18, "CScheme size must be 0x18");

class CSchemeElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int GetElementKind() const { return 0x0B; }
    virtual void Update(const SCalendar& rCal);

    CScheme* Get(int eScheme);
    CScheme* GetFreeScheme(EScheme eMin, EScheme eMax);
    CScheme* GetFreeAIScheme();
    int GetID(const CScheme* pScheme) const;
    int64_t IsScheduled(ESchemeKind eKind, EForce eActorForce, EForce eTargetForce,
                        EForce eTargetForce2, ETown eTown);
    void RemoveForce(EForce eForce);

    CScheme m_aScheme[NUM_SCHEME]; // +0x08
};
static_assert(sizeof(CSchemeElement) == 0x248, "CSchemeElement size must be 0x248");

const char* GetSchemeKindName(ESchemeKind eKind);
int IsCovertScheme(ESchemeKind eKind);
