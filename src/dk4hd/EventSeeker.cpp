#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x144298868
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "EventSeeker.h"

#include "Scene.h"
#include "Sound.h"
#include "ViewManager.h"
int MaxInt(int a, int b);  // 0x14008d870 (inline, MenuBase.cpp)

// External types and declarations from other TUs
struct CFile {
    UINT_PTR Read(void* pBuf, DWORD dwSize, DWORD* pdwResult);        // 0x140048070
    UINT_PTR Write(const void* pBuf, DWORD dwSize, DWORD* pdwResult); // 0x140048430
};

class CSaveDataFile : public CFile {
public:
    UINT_PTR ReadByte(uint8_t* pDst, DWORD dwVersion);                // 0x1400e9ca0
    UINT_PTR WriteByte(const uint8_t* pSrc, DWORD dwVersion);         // 0x1400e9d70
    UINT_PTR ReadDword(uint32_t* pDst, DWORD dwVersion);              // 0x1400ea220
    UINT_PTR WriteDword(const uint32_t* pSrc, DWORD dwVersion);       // 0x1400ea2f0

    uint8_t  m_abPad00[0x10];
    uint32_t m_dwDataSize;  // +0x10
    uint32_t m_dwChecksum;   // +0x14
    uint8_t  m_abPad18[0x10];
    uint32_t m_dwVersion;    // +0x28
};
static_assert(offsetof(CSaveDataFile, m_dwDataSize) == 0x10, "m_dwDataSize offset");
static_assert(offsetof(CSaveDataFile, m_dwChecksum) == 0x14, "m_dwChecksum offset");
static_assert(offsetof(CSaveDataFile, m_dwVersion) == 0x28, "m_dwVersion offset");

class CTownScene : public CScene {
public:
    void ResetTownView(); // 0x14026f150
};

// Canonical enums for MSVC ABI matching
enum EAbility : int;
enum EForce : int;
enum ESeaArea : int;
enum ETradingItem : int;
enum EScheme : int;
enum ESchemeKind : int;
enum ECondition : int;
enum EInfoLevel : int;
enum EMood : int;
enum ETownFashion : int;
enum ETownState : int;
enum ESpecialProduct : int;
enum EForceRelation : int;
enum EShipCabin : int;
enum ECabinKind : int;
enum EFleetShip : int;

enum EItemOwnerType {
    ITEMOWNER_PLAYER = 0,
    ITEMOWNER_NONE   = 6,
};

enum EPerson {
    INVALID_PERSON = 0xEC,
};

enum ETown {
    TOWN_MIN = 0,
    NUM_TOWN = 0x61,
};

class CDk4Game {
public:
    int GetCurSceneType() const; // 0x140093ea0
    CScene* GetCurScene() const; // 0x1400e6070
    int GetCurTown() const;      // 0x1400e7130

    uint8_t    m_abPad00[0x08];
    SSceneDesc m_curDesc;  // +0x08
    uint8_t    m_abPad30[0x40];
    CScene*    m_pCurScene;      // +0x70
};
static_assert(offsetof(CDk4Game, m_curDesc) == 0x08, "m_curDesc offset");
static_assert(offsetof(CDk4Game, m_pCurScene) == 0x70, "m_pCurScene offset");
extern CDk4Game* GetDk4Game(); // 0x140112350

class CWorld {
public:
    int AdvanceTick(); // 0x1402a77e0
};
extern CWorld g_World; // 0x1442a9f80

class CWorldData {
public:
    uint32_t GetDayCount() const; // 0x1400c50c0
};
extern CWorldData* GetWorldData(); // 0x1402a8d50

template <typename Tag>
struct TBitFlags8 {
    static uint8_t BitMask(int nBit);
    void Set(int nBit, BOOL bVal);
    uint8_t m_byFlags;
};

struct SFleetFlagSetTag {};

class CPlayerFleetData {
public:
    EShipCabin FindEmptyCabin(ECabinKind eCabinKind);          // 0x1401dd7f0
    EShipCabin FindPersonCabin(EPerson ePersonId);         // 0x1401defe0
    void ClearCabin(EShipCabin eSlot);                     // 0x1401dfd20
    void SetCabinPerson(EShipCabin eSlot, EPerson ePerson); // 0x1401e0280
};

class CShipBase {
public:
    int GetMinCrew() const; // 0x14023f3e0
};

class CShip {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual void vfunc_50();
    virtual void vfunc_58();
    virtual void vfunc_60();
    virtual void vfunc_68();
    virtual void vfunc_70();
    virtual void vfunc_78();
    virtual void SetCrew(int nCrew);           // +0x80

    int BuildCopy(int nShipType, int nTown);   // 0x14022f880
    int GetCaptainID() const;                  // 0x14022fb30
    int GetID() const;                         // 0x140230040
    void SetName(const char* pszName);         // 0x140231b30
    void SetCaptainId(int nPersonId);          // 0x1400e7b20

    uint8_t m_abPad08[0x48];
    uint8_t m_byCaptain; // +0x50
};
static_assert(offsetof(CShip, m_byCaptain) == 0x50, "m_byCaptain offset");
extern CShip* GetShipByID(int nShipId); // 0x1400a8110

class CShipElement {
public:
    CShip* FindFreeShip(); // 0x14022fca0
};
extern CShipElement* GetShipElement(); // 0x1402a8a80

class CFleet {
public:
    int CompactShips();                                 // 0x1400ee370 (Fleet.cpp)
    int Dissolve(int bFlag);                            // 0x1400ef0d0 (Fleet.cpp)
    void RemoveShip(int eFleetShip);                    // 0x1400ef370 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    void DetachShip(int eFleetShip, int eTown);         // 0x1400ef9c0 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
    int IsPlayerForce() const;                          // 0x1400f92e0 (Fleet.cpp)
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;                                       // +0x20

    int GetLeaderPersonId() const; // 0x1400be480
    CShip* GetShip(EFleetShip eSlot); // 0x1400a7f00
    int GetLastTown() const; // 0x1400e3880

    void SetFlag(int nBit, BOOL bVal);                                 // 0x1400e7ac0

    uint8_t m_abPad08[0x78];
    TBitFlags8<SFleetFlagSetTag>       m_byFlags;                      // +0x80
};
static_assert(offsetof(CFleet, m_byFlags) == 0x80, "m_byFlags offset");
extern CFleet* GetFleet(int nFleetId);                                 // 0x1400bbb60
extern void fn_1400ea860(void* pFleet, int nDelta);
extern void fn_1400ec6d0(void* pFleet);
extern void fn_1400ed120(void* pFleet, int nOrder, int nTown);
extern void fn_1400edc80(void* pFleet, int nGoods, int nMode, int nTown, int nUnk, int nDelta);
extern int fn_1400ef490(void* pFleet, int nTown);
extern void fn_1400efa80(void* pFleet, int nDelta);
extern void fn_1400f02a0(void* pFleet);
extern int fn_1400f1ed0(void* pElem, int nPersonId);
extern void fn_1400fc450(void* pFleet, int nDelta);

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();                                // 0x140084870
    CFleet* GetPlayerFleetRaw();                                       // 0x14009bd40
};
extern CFleetElement* GetFleetElement(); // 0x1402a7c30

class CForce {
public:
    void AddAttitude(EForce eForce, int nDelta);                       // 0x1401063c0
    void AddMoney(int nDelta);                                         // 0x1401064d0
    void AddSeaPower(ESeaArea eSeaArea, int nDelta);                   // 0x140106580
    ETown GetHomeTownID() const;                                       // 0x140109f00
    EPerson GetLeaderID() const;                                       // 0x14010a8b0
    void Dissolve();                                                   // 0x14010cfc0
    void SetRelation(EForce eForce, EForceRelation eRel, EForce ePact); // 0x14010d930
    void SetOverlord(EForce eOverlord);                                // 0x14010db20
    void SetPolicy(int nPolicy);                                       // 0x1400e7a70
    void SetPolicyTarget(int nTarget);                                 // 0x1400e7a20

    uint8_t m_abPad00[0x52];
    uint8_t m_byPolicy;       // +0x52
    uint8_t m_byPolicyTarget; // +0x53
};
static_assert(offsetof(CForce, m_byPolicy) == 0x52, "m_byPolicy offset");
static_assert(offsetof(CForce, m_byPolicyTarget) == 0x53, "m_byPolicyTarget offset");
extern CForce* GetForce(int nForceId); // 0x14008c7a0 (STATIC in CombatScreen)
extern CForce* GetPlayerForce();       // 0x14008c850 (STATIC in CombatScreen)

struct SItemOwner {
    SItemOwner(EItemOwnerType eType); // 0x140127080
    SItemOwner(EPerson ePerson);      // 0x1401270c0
    SItemOwner(ETown eTown);          // 0x140127160
    virtual ~SItemOwner();            // 0x1401271b0

    int32_t m_eType; // +0x08
    int32_t m_nID;   // +0x0C
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size must be 0x10");

class CItem {
public:
    virtual int vfunc_00() const;
    virtual int vfunc_08() const;
    virtual const char* GetName() const;    // +0x10

    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip); // 0x1401272d0
    void SetDiscoverable(int bFlag);                                           // 0x140128dd0
};
extern CItem* GetItem(int nItemId); // 0x14006fe40

class CPerson {
public:
    virtual int vfunc_00() const;
    virtual int vfunc_08() const;
    virtual const char* GetName() const;    // +0x10
    virtual int vfunc_18() const;
    virtual int vfunc_20() const;
    virtual void vfunc_28();
    virtual int vfunc_30();
    virtual int vfunc_38();
    virtual int vfunc_40();
    virtual int vfunc_48();
    virtual int vfunc_50();
    virtual int vfunc_58();
    virtual BOOL IsInPlayerGroup() const;   // +0x60

    int GetMaxHP() const;                                       // 0x14008c810
    BOOL AddAbility(EAbility eAbility, int nDelta);             // 0x1401c7f90
    void AddHP(int nDelta);                                     // 0x1401c8230
    void AddMentalExpSilent(uint32_t dwExp);                    // 0x1401c8300
    void AddPhysicalExpSilent(uint32_t dwExp);                       // 0x1401c84d0
    EForce GetForce() const;                                    // 0x1401c8ef0
    const char* GetFullName() const;                            // 0x1401c8f40
    void SetForce(EForce eForce);                               // 0x1401cb780
    void SetHP(int nHP);                                        // 0x1401cb7d0
    void SetMood(EMood eMood);                                  // 0x1401cb8f0
    void SetCondition(ECondition eCond);                        // 0x1401cb9d0
    void SetInfoLevel(EInfoLevel eLevel, BOOL bOnlyUpgrade);    // 0x1401cba20
};
extern CPerson* GetPerson(int nPersonId); // 0x14002fdc0

class CScheme {
public:
    int Create(ESchemeKind eKind, EForce eActorForce, EPerson eActorPerson, EForce eTargetForce, int nDays, ETown eTown, EForce eTargetForce2); // 0x140201020

    int CreateBreakAlliance(int nActorForce, int nActorPerson, int nTargetForce, int nDays);                      // 0x1400e5340
    int CreateBuyShare(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays);                // 0x1400e53d0
    int CreateCeasefire(int nActorForce, int nActorPerson, int nTargetForce, int nDays);                          // 0x1400e5460
    int CreateDeclareWar(int nActorForce, int nActorPerson, int nTargetForce, int nDays);                         // 0x1400e54f0
    int CreateGoodwill(int nActorForce, int nActorPerson, int nTargetForce, int nDays);                           // 0x1400e5580
    int CreateIntimidate(int nActorForce, int nActorPerson, int nTargetForce, int nDays);                         // 0x1400e5610
    int CreateMakeAlliance(int nActorForce, int nActorPerson, int nTargetForce, int nTargetForce2, int nDays);    // 0x1400e56a0
    int CreateLureFleet(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays);               // 0x1400e5730
    int CreateForgeDocument(int nActorForce, int nActorPerson, int nTargetForce, int nTargetForce2, int nDays);   // 0x1400e57c0
    int CreateSpreadRumor(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays);             // 0x1400e5850
};

class CSchemeElement {
public:
    CScheme* GetFreeScheme(EScheme eMin, EScheme eMax); // 0x140204cf0
    CScheme* GetFreePlayerSchemeSeeker();               // 0x1400e60f0
};
extern CSchemeElement* GetSchemeElement(); // 0x1402a8a20

class CTown {
public:
    uint32_t ChangeShare(EForce eForce, int nDelta, int bFlag1, int bUseFloor); // 0x14025e560
    int GetCultureID() const;                                                   // 0x1402603d0
    ETownFashion GetEmptyFashionIndex() const;                                  // 0x1402604f0
    ESeaArea GetSeaArea() const;                                                // 0x140261390
    ESpecialProduct FindSpecialProduct(ETradingItem eGoods) const;              // 0x140261d80
    ETownFashion FindFashion(ETradingItem eGoods) const;                        // 0x140262630
    ETownState GetState() const;                                                // 0x140262a40
    void ResetFashionItem(ETradingItem eGoods);                                 // 0x140265220
    void SetExists(int bFlag);                                                  // 0x1402657e0
    void SetFacility(int nFacility, int bFlag);                                 // 0x1402658e0
    void SetState(ETownState eState, int nCount);                               // 0x140265da0
    void SetFashionSecond(ETradingItem eGoods, int nProgress);                  // 0x140266540
    void SetFashionSlot(ETownFashion eSlot, ETradingItem eGoods, int nProgress); // 0x1402665b0
};
extern CTown* GetTownByID(int nTownId); // 0x1400a8330

struct SFashionSlot {
    BOOL AddProgress(int nDelta); // 0x1400e9e60
    int Reset();                  // 0x1400ea140

    uint8_t m_byGoods;    // +0x00
    uint8_t m_byProgress; // +0x01
};

class CSaveObject {
public:
    virtual ~CSaveObject();
};
static_assert(sizeof(CSaveObject) == 0x08, "CSaveObject size must be 0x08");

class CEvent : public CSaveObject, public CEventSeeker {
};
extern CEvent g_Event; // 0x144297880

extern int GetPostCabin(int nPost);                     // 0x140069180
extern int GetPlayerForceIdHelper();                    // 0x1400c6090
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0
extern int GetMaxInt(int nA, int nB);                   // 0x14003ab90 -> Base/Config.cpp
extern void ShowNarrationMessageId(int nMsgId, ...);    // 0x1401472a0

// ============================================================================
// CEventSeeker, Fleet Resolution, Compare Result, Trigger Reference Seekers
// ============================================================================

// FUNCTION: DK4HD 0x1400e46a0
CEventSeeker::CEventSeeker()
    : CEventData() {
}

// FUNCTION: DK4HD 0x1400e4700
CEventSeeker::~CEventSeeker() {
}

// Compiler-synthesized:
// 0x1400e4750: CEventSeeker::scalar deleting destructor

// FUNCTION: DK4HD 0x1400e47c0
int ResolveEventFleet(int nTargetKind, int nTargetId) {
    int nPersonId = 0xEC;
    switch (nTargetKind) {
    case 0:
        nPersonId = nTargetId;
        break;
    case 1: {
        int nForceId = nTargetId;
        nPersonId = GetForce(nForceId)->GetLeaderID();
        break;
    }
    }
    if (nPersonId >= 0 && nPersonId < 0xEB) {
        return fn_1400f1ed0(GetFleetElement(), nPersonId);
    }
    return 0x46;
}

// FUNCTION: DK4HD 0x1400e4880
BOOL CheckCompareResult(int nCmpResult, int nCmpOp) {
    switch (nCmpOp) {
    case 0:
        return (nCmpResult == 0) ? 1 : 0;
    case 1:
        return (nCmpResult == 1) ? 1 : 0;
    case 2:
        return (nCmpResult == 2) ? 1 : 0;
    case 3:
        return (nCmpResult == 0 || nCmpResult == 1) ? 1 : 0;
    case 4:
        return (nCmpResult == 0 || nCmpResult == 2) ? 1 : 0;
    case 5:
        return (nCmpResult == 1 || nCmpResult == 2) ? 1 : 0;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400e4a10
static EEventRefKind& operator++(EEventRefKind& rVal) {
    rVal = (EEventRefKind)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400e4a40
static uint32_t GetTrigDwordBits(const uint32_t& rVal, int nStart, int nEnd) {
    return (rVal >> nStart) & ((1 << (nEnd - nStart + 1)) - 1);
}

// FUNCTION: DK4HD 0x1400e52b0
static size_t Align4Size(size_t nSize) {
    return ((nSize + 3) / 4) * 4;
}

// FUNCTION: DK4HD 0x1400e4ac0
size_t SEventTriggerReference::GetUnitSize() const {
    int nSize = GetMultiOffset();
    int nMultiCount = GetCount(6);
    for (int i = 0; i < nMultiCount; i++) {
        SEventTriggerReferenceMultiple sMultiple(m_pData + nSize);
        nSize += (int)sMultiple.GetUnitSize();
    }
    return Align4Size((size_t)nSize);
}

// FUNCTION: DK4HD 0x1400e4bb0
size_t SEventTriggerReferenceMultiple::GetUnitSize() const {
    return (size_t)GetValidCount() * 2 + 2;
}

// FUNCTION: DK4HD 0x1400e4c00
int SEventTriggerReference::GetCount(int eKind) const {
    int nShift = (3 - (eKind % 4)) * 8;
    int nDwordIdx = (eKind < 4) ? 0 : 1;
    return (int)GetTrigDwordBits(GetDword(nDwordIdx), nShift, nShift + 7);
}

// FUNCTION: DK4HD 0x1400e4cc0
int SEventTriggerReference::GetRefId(int nIdx) const {
    const uint16_t* pw = (const uint16_t*)(m_pData + 8);
    return pw[nIdx];
}

// FUNCTION: DK4HD 0x1400e4d20
int SEventTriggerReferenceMultiple::GetRefId(int eIdx) const {
    int nPos = 0;
    for (int i = 0; i < eIdx; i++) {
        if (GetRefKind(i) != 7) {
            nPos++;
        }
    }
    const uint16_t* pw = (const uint16_t*)(m_pData + 2) + nPos;
    return *pw;
}

// FUNCTION: DK4HD 0x1400e4dd0
int SEventTriggerReference::GetMultiOffset() const {
    return (int)((size_t)GetTotalSingleCount() * 2 + 8);
}

// FUNCTION: DK4HD 0x1400e4e20
const uint8_t* SEventTriggerReference::GetMultiPtr() const {
    return m_pData + GetMultiOffset();
}

// FUNCTION: DK4HD 0x1400e4e70
int SEventTriggerReferenceMultiple::GetValidCount() const {
    int nCount = 0;
    for (int i = 0; i < 4; i++) {
        if (GetRefKind(i) != 7) {
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1400e4f00
int SEventTriggerReferenceMultiple::GetRefKind(int eIdx) const {
    int nShift = (3 - eIdx) * 4;
    int nVal = (int)GetTrigDwordBits(GetWord(0), nShift, nShift + 3);
    if (nVal != 0) {
        return nVal - 1;
    } else {
        return 7;
    }
}

// FUNCTION: DK4HD 0x1400e4fa0
int SEventTriggerReference::GetTotalSingleCount() const {
    int nTotal = 0;
    for (EEventRefKind eKind = EVENTREFKIND_MIN; eKind < NUM_EVENTREFKIND; ++eKind) {
        nTotal += GetCount(eKind);
    }
    return nTotal;
}

// FUNCTION: DK4HD 0x1400e5040
BOOL SEventTriggerMultipleTown::HasTown(int nTownId) const {
    int nDwordIdx = nTownId / 32;
    int nBitIdx = nTownId % 32;
    return (GetDword(3 - nDwordIdx) & (1 << nBitIdx)) > 0;
}

// FUNCTION: DK4HD 0x1400e50f0
void SEventTrigger::SetFlagBit(int nBit, BOOL bVal) {
    if (bVal) {
        *m_pdw |= (1 << nBit);
    } else {
        *m_pdw &= ~(1 << nBit);
    }
}

// FUNCTION: DK4HD 0x1400e5170
void SEventTrigger::SetHeaderBits(int nStart, int nEnd, uint32_t dwVal) {
    uint32_t* pdw = m_pdw;
    uint32_t dwMask = (1 << (nEnd - nStart + 1)) - 1;
    *pdw &= ~(dwMask << nStart);
    *pdw |= (dwVal << nStart);
}

// FUNCTION: DK4HD 0x1400e5240
void SEventTrigger::SetFalseScriptId(int nScriptId) {
    if (nScriptId == 0) {
        SetDisabled(TRUE);
    }
    SetHeaderBits(16, 29, (uint32_t)nScriptId);
}

// ============================================================================
// Scheme Wrappers & RecruitOrDismissPerson
// ============================================================================

enum EFleet {
    FLEET_MIN = 0,
    NUM_FLEET = 0x45,
};

enum EFleetShip : int {
    FLEETSHIP_SECOND = 1,
    NUM_FLEETSHIP = 5,
};

// FUNCTION: DK4HD 0x1400e52e0
static EFleet& operator++(EFleet& rVal) {
    rVal = (EFleet)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400e5310
static EFleetShip& operator++(EFleetShip& rVal) {
    rVal = (EFleetShip)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400e5340
int CScheme::CreateBreakAlliance(int nActorForce, int nActorPerson, int nTargetForce, int nDays) {
    return Create((ESchemeKind)2, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)0x62, (EForce)0x1A);
}

// FUNCTION: DK4HD 0x1400e53d0
int CScheme::CreateBuyShare(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays) {
    return Create((ESchemeKind)9, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)nTown, (EForce)0x1A);
}

// FUNCTION: DK4HD 0x1400e5460
int CScheme::CreateCeasefire(int nActorForce, int nActorPerson, int nTargetForce, int nDays) {
    return Create((ESchemeKind)3, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)0x62, (EForce)0x1A);
}

// FUNCTION: DK4HD 0x1400e54f0
int CScheme::CreateDeclareWar(int nActorForce, int nActorPerson, int nTargetForce, int nDays) {
    return Create((ESchemeKind)4, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)0x62, (EForce)0x1A);
}

// FUNCTION: DK4HD 0x1400e5580
int CScheme::CreateGoodwill(int nActorForce, int nActorPerson, int nTargetForce, int nDays) {
    return Create((ESchemeKind)0, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)0x62, (EForce)0x1A);
}

// FUNCTION: DK4HD 0x1400e5610
int CScheme::CreateIntimidate(int nActorForce, int nActorPerson, int nTargetForce, int nDays) {
    return Create((ESchemeKind)5, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)0x62, (EForce)0x1A);
}

// FUNCTION: DK4HD 0x1400e56a0
int CScheme::CreateMakeAlliance(int nActorForce, int nActorPerson, int nTargetForce, int nTargetForce2, int nDays) {
    return Create((ESchemeKind)1, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)0x62, (EForce)nTargetForce2);
}

// FUNCTION: DK4HD 0x1400e5730
int CScheme::CreateLureFleet(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays) {
    return Create((ESchemeKind)6, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)nTown, (EForce)0x1A);
}

// FUNCTION: DK4HD 0x1400e57c0
int CScheme::CreateForgeDocument(int nActorForce, int nActorPerson, int nTargetForce, int nTargetForce2, int nDays) {
    return Create((ESchemeKind)7, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)0x62, (EForce)nTargetForce2);
}

// FUNCTION: DK4HD 0x1400e5850
int CScheme::CreateSpreadRumor(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays) {
    return Create((ESchemeKind)8, (EForce)nActorForce, (EPerson)nActorPerson, (EForce)nTargetForce, nDays, (ETown)nTown, (EForce)0x1A);
}

// FUNCTION: DK4HD 0x1400e6c90
static CFleet* GetUpdPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1400e6d60
static CPlayerFleetData* GetUpdCrewTable() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1400e58e0
static BOOL RecruitOrDismissPerson(int nPersonId, BOOL bRecruit, int nCabinKind) {
    if (nPersonId >= 0 && nPersonId < 0xEB) {
        if (bRecruit) {
            CPerson* pPerson = GetPerson(nPersonId);
            pPerson->SetForce((EForce)GetPlayerForceIdHelper());
            pPerson->SetInfoLevel((EInfoLevel)2, TRUE);
            if (nCabinKind != 0x18) {
                int nSlot = GetUpdCrewTable()->FindEmptyCabin((ECabinKind)nCabinKind);
                if (nSlot >= 0 && nSlot < 0x1F) {
                    GetUpdCrewTable()->SetCabinPerson((EShipCabin)nSlot, (EPerson)nPersonId);
                }
            }
            pPerson->SetHP(pPerson->GetMaxHP());
            g_ViewManager.Sleep(500);
            g_Sound.PlaySe(0x30, 2, 1, 0.0f);
            ShowNarrationMessageId(0x16F, pPerson->GetFullName());
        } else {
            int nSlot = GetUpdCrewTable()->FindPersonCabin((EPerson)nPersonId);
            if (nSlot != 0x20) {
                GetUpdCrewTable()->ClearCabin((EShipCabin)nSlot);
            } else {
                BOOL bFound = FALSE;
                CFleet* pPlayerFleet = GetUpdPlayerFleet();
                for (EFleetShip eFleetShip = FLEETSHIP_SECOND; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                    CShip* pShip = pPlayerFleet->GetShip((EFleetShip)eFleetShip);
                    if (pShip != NULL && pShip->GetCaptainID() == nPersonId) {
                        pShip->SetCaptainId(0xEC);
                        pPlayerFleet->DetachShip(eFleetShip, GetPlayerForce()->GetHomeTownID());
                        bFound = TRUE;
                        break;
                    }
                }
                if (!bFound) {
                    for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
                        CFleet* pFleet = GetFleet(eFleet);
                        if (pFleet->IsValid() && pFleet->GetLeaderPersonId() == nPersonId) {
                            fn_1400ef490(pFleet, 0x62);
                        }
                    }
                }
            }
            GetPerson(nPersonId)->SetForce((EForce)0x1A);
        }
        return TRUE;
    }
    return FALSE;
}

// ============================================================================
// SEventUpdateData Bitfield Accessors & Helpers
// ============================================================================

// FUNCTION: DK4HD 0x1400e5c60
template <>
uint8_t TBitFlags8<SFleetFlagSetTag>::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x1400e5cb0
static uint8_t ToByteForceTarget(const int& rVal) {
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x1400e5cd0
static uint8_t ToByteForcePolicy(const int& rVal) {
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x1400e5e70
static uint32_t GetUpdDwordBit(const uint32_t& rVal, int nBit) {
    return (rVal >> nBit) & 1;
}

// FUNCTION: DK4HD 0x1400e5ed0
static uint32_t GetUpdDwordBits(const uint32_t& rVal, int nStart, int nEnd) {
    return (rVal >> nStart) & ((1 << (nEnd - nStart + 1)) - 1);
}

// FUNCTION: DK4HD 0x1400e5cf0
int SEventUpdateData::GetGiveItemId() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400e5d50
int SEventUpdateData::GetShipSlot() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 18);
}

// FUNCTION: DK4HD 0x1400e5db0
int SEventUpdateData::GetShipTypeOffset() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400e5e10
int SEventUpdateData::GetShipTownId() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e5f50
int SEventUpdateData::GetFleetShipTypeOffset() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e5fb0
int SEventUpdateData::GetTownStateNew() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 3);
}

// FUNCTION: DK4HD 0x1400e6010
int SEventUpdateData::GetTownStateCulture() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400e6070
CScene* CDk4Game::GetCurScene() const {
    return m_pCurScene;
}

// FUNCTION: DK4HD 0x1400e6090
int SEventUpdateData::GetDiscoverItemId() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e60f0
CScheme* CSchemeElement::GetFreePlayerSchemeSeeker() {
    return GetFreeScheme((EScheme)0, (EScheme)4);
}

// FUNCTION: DK4HD 0x1400e6140
int SEventUpdateData::GetCounterDelta() const {
    uint32_t dw = GetUpdDwordBits(GetDword(0), 0, 16);
    if (dw & 0x10000) {
        return (int)(dw | 0xFFFE0000);
    } else {
        return (int)dw;
    }
}

// FUNCTION: DK4HD 0x1400e61d0
int SEventUpdateData::GetCounterSlot() const {
    return (int)GetUpdDwordBits(GetDword(0), 24, 25);
}

// FUNCTION: DK4HD 0x1400e6230
int SEventUpdateData::GetEventFlagId() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e6290
int SEventUpdateData::GetFleetTargetKind() const {
    return (int)GetUpdDwordBits(GetDword(0), 24, 24);
}

// FUNCTION: DK4HD 0x1400e62f0
int SEventUpdateData::GetTownStateScope() const {
    return (int)GetUpdDwordBits(GetDword(0), 14, 15);
}

// FUNCTION: DK4HD 0x1400e6350
int SEventUpdateData::GetPostSlot() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 12);
}

// FUNCTION: DK4HD 0x1400e63b0
int SEventUpdateData::GetPostPersonId() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e6410
int SEventUpdateData::GetFleetSubOp() const {
    return (int)GetUpdDwordBits(GetDword(0), 25, 27);
}

// FUNCTION: DK4HD 0x1400e6470
int SEventUpdateData::GetFleetDelta() const {
    uint32_t dw = GetUpdDwordBits(GetDword(0), 0, 7);
    if (dw & 0x80) {
        return (int)(dw | 0xFFFFFF00);
    } else {
        return (int)dw;
    }
}

// FUNCTION: DK4HD 0x1400e6500
int SEventUpdateData::GetFleetOrderType() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400e6560
int SEventUpdateData::GetFleetOrderTown() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e65c0
int SEventUpdateData::GetFleetFlagBit() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e6620
int SEventUpdateData::GetFleetTargetId() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400e6680
int SEventUpdateData::GetFleetShipSlot() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 10);
}

// FUNCTION: DK4HD 0x1400e66e0
int SEventUpdateData::GetForceAttitudeDelta() const {
    uint32_t dw = GetUpdDwordBits(GetDword(0), 0, 7);
    if (dw & 0x80) {
        return (int)(dw | 0xFFFFFF00);
    } else {
        return (int)dw;
    }
}

// FUNCTION: DK4HD 0x1400e6770
int SEventUpdateData::GetForceMoneyMantissa() const {
    uint32_t dw = GetUpdDwordBits(GetDword(0), 3, 15);
    if (dw & 0x1000) {
        return (int)(dw | 0xFFFFE000);
    } else {
        return (int)dw;
    }
}

// FUNCTION: DK4HD 0x1400e6800
int SEventUpdateData::GetForceMoneyExp() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 2);
}

// FUNCTION: DK4HD 0x1400e6860
int SEventUpdateData::GetForcePowerDelta() const {
    return GetForcePowerDeltaRaw() * 10;
}

// FUNCTION: DK4HD 0x1400e68a0
int SEventUpdateData::GetForcePolicyVal() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400e6900
int SEventUpdateData::GetForceId() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400e6960
int SEventUpdateData::GetForceRelKind() const {
    return (int)GetUpdDwordBits(GetDword(0), 5, 7);
}

// FUNCTION: DK4HD 0x1400e69c0
int SEventUpdateData::GetForceMoneyVal() const {
    int nVal = GetForceMoneyMantissa();
    int nExp = GetForceMoneyExp();
    for (int i = 0; i < nExp; i++) {
        nVal *= 10;
    }
    return nVal;
}

// FUNCTION: DK4HD 0x1400e6a50
int SEventUpdateData::GetForceTargetId() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400e6ab0
int SEventUpdateData::GetForceSeaArea() const {
    return (int)GetUpdDwordBits(GetDword(0), 13, 15);
}

// FUNCTION: DK4HD 0x1400e6b10
int SEventUpdateData::GetForcePactTarget() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 4);
}

// FUNCTION: DK4HD 0x1400e6b70
int SEventUpdateData::GetKind() const {
    return (int)GetUpdDwordBits(GetDword(0), 28, 31);
}

// FUNCTION: DK4HD 0x1400e6bd0
int SEventUpdateData::GetAdvanceDays() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 15);
}

// FUNCTION: DK4HD 0x1400e6c30
int SEventUpdateData::GetPersonId() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400e6cd0
int SEventUpdateData::GetSupplyDelta() const {
    uint32_t dw = GetUpdDwordBits(GetDword(0), 0, 15);
    if (dw & 0x8000) {
        return (int)(dw | 0xFFFF0000);
    } else {
        return (int)dw;
    }
}

// FUNCTION: DK4HD 0x1400e6da0
int SEventUpdateData::GetSupplySubOp() const {
    return (int)GetUpdDwordBits(GetDword(0), 24, 27);
}

// FUNCTION: DK4HD 0x1400e6e00
int SEventUpdateData::GetSupplyGoodsId() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400e6e60
static int ConvertUpdCrewSlot(int nSlot) {
    if (nSlot < 0x10) {
        return nSlot;
    }
    return 0x11;
}

// FUNCTION: DK4HD 0x1400e6e80
int SEventUpdateData::GetSchemeKind() const {
    return (int)GetUpdDwordBits(GetDword(0), 24, 27);
}

// FUNCTION: DK4HD 0x1400e6ee0
int SEventUpdateData::GetSchemeTargetForce() const {
    return (int)GetUpdDwordBits(GetDword(0), 14, 18);
}

// FUNCTION: DK4HD 0x1400e6f40
int SEventUpdateData::GetSchemeActorForce() const {
    return (int)GetUpdDwordBits(GetDword(0), 19, 23);
}

// FUNCTION: DK4HD 0x1400e6fa0
int SEventUpdateData::GetSchemeDays() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 13);
}

// FUNCTION: DK4HD 0x1400e7000
int SEventUpdateData::GetSchemeTargetForce2() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 4);
}

// FUNCTION: DK4HD 0x1400e7060
int SEventUpdateData::GetSchemeTown() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400e70c0
int SEventUpdateData::GetTownStateSeaArea() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400e7120
static int ShipSlotToShipId(int nSlot) {
    return nSlot;
}

// FUNCTION: DK4HD 0x1400e7130
int CDk4Game::GetCurTown() const {
    return m_curDesc.GetTown();
}

// FUNCTION: DK4HD 0x1400e7180
int SEventUpdateData::GetTownId() const {
    return (int)GetUpdDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400e71e0
int SEventUpdateData::GetTownFashionProgress() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e7240
int SEventUpdateData::GetTownShareDelta() const {
    uint32_t dw = GetUpdDwordBits(GetDword(0), 0, 7);
    if (dw & 0x80) {
        return (int)(dw | 0xFFFFFF00);
    } else {
        return (int)dw;
    }
}

// FUNCTION: DK4HD 0x1400e72d0
int SEventUpdateData::GetTownShareForce() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400e7330
int SEventUpdateData::GetTownFacilityId() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 11);
}

// FUNCTION: DK4HD 0x1400e7390
int SEventUpdateData::GetTownShopItemId() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e73f0
int SEventUpdateData::GetTownFashionGoods() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400e7450
int SEventUpdateData::GetTownStateCond() const {
    return (int)GetUpdDwordBits(GetDword(0), 4, 7);
}

// FUNCTION: DK4HD 0x1400e74b0
int SEventUpdateData::GetForceSubOp() const {
    return (int)GetUpdDwordBits(GetDword(0), 24, 27);
}

// FUNCTION: DK4HD 0x1400e7510
int SEventUpdateData::GetPersonParamVal() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e7570
int SEventUpdateData::GetPersonExpVal() const {
    return GetPersonParamVal() * 100;
}

// FUNCTION: DK4HD 0x1400e75b0
int SEventUpdateData::GetPersonSubOp() const {
    return (int)GetUpdDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400e7610
int SEventUpdateData::GetTownSubOp() const {
    return (int)GetUpdDwordBits(GetDword(0), 24, 27);
}

// FUNCTION: DK4HD 0x1400e7670
static ETown& operator++(ETown& rVal) {
    rVal = (ETown)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400e76a0
int SEventUpdateData::GetGiveItemFlag() const {
    return (int)GetUpdDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e7700
BOOL SEventUpdateData::GetDiscoverFlag() const {
    return (BOOL)GetUpdDwordBit(GetDword(0), 16);
}

// FUNCTION: DK4HD 0x1400e7760
BOOL SEventUpdateData::IsCounterSetToday() const {
    return (BOOL)GetUpdDwordBit(GetDword(0), 23);
}

// FUNCTION: DK4HD 0x1400e77c0
BOOL SEventUpdateData::GetEventFlagVal() const {
    return (BOOL)GetUpdDwordBit(GetDword(0), 16);
}

// FUNCTION: DK4HD 0x1400e7820
BOOL SEventUpdateData::GetPostRecruitFlag() const {
    return (BOOL)GetUpdDwordBit(GetDword(0), 16);
}

// FUNCTION: DK4HD 0x1400e7880
BOOL SEventUpdateData::GetFleetFlagVal() const {
    return (BOOL)GetUpdDwordBit(GetDword(0), 8);
}

// FUNCTION: DK4HD 0x1400e78e0
BOOL SEventUpdateData::IsCounterSetVal() const {
    return (BOOL)GetUpdDwordBit(GetDword(0), 22);
}

// FUNCTION: DK4HD 0x1400e7940
BOOL SEventUpdateData::GetTownExistsFlag() const {
    return (BOOL)GetUpdDwordBit(GetDword(0), 0);
}

// FUNCTION: DK4HD 0x1400e7990
BOOL SEventUpdateData::GetTownFacilityFlag() const {
    return (BOOL)GetUpdDwordBit(GetDword(0), 0);
}

// FUNCTION: DK4HD 0x1400e79e0
uint8_t ToByteUnreferencedA(const int& rVal) {
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x1400e7a00
static uint8_t ToByteCaptain(const int& rVal) {
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x1400e7a20
void CForce::SetPolicyTarget(int nTarget) {
    m_byPolicyTarget = ToByteForceTarget(nTarget);
}

// FUNCTION: DK4HD 0x1400e7a70
void CForce::SetPolicy(int nPolicy) {
    m_byPolicy = ToByteForcePolicy(nPolicy);
}

// FUNCTION: DK4HD 0x1400e7ac0
void CFleet::SetFlag(int nBit, BOOL bVal) {
    m_byFlags.Set(nBit, bVal);
}

// FUNCTION: DK4HD 0x1400e7b20
void CShip::SetCaptainId(int nPersonId) {
    m_byCaptain = ToByteCaptain(nPersonId);
}

// FUNCTION: DK4HD 0x1400e7b70
void CEventSeeker::SetEventFlag(int nFlagId, BOOL bOn) {
    m_sFlags.SetFlag(nFlagId, bOn);
}

// FUNCTION: DK4HD 0x1400e7bd0
template <>
void TBitFlags8<SFleetFlagSetTag>::Set(int nBit, BOOL bVal) {
    if (bVal) {
        m_byFlags |= BitMask(nBit);
    } else {
        m_byFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x1400e7c70
uint8_t ToByteUnreferencedB(const int& rVal) {
    return (uint8_t)rVal;
}

// ============================================================================
// SEventUpdateData::Execute & 13 Update Handlers
// ============================================================================

// FUNCTION: DK4HD 0x1400e7c90
BOOL SEventUpdateData::Execute() const {
    switch (GetKind()) {
    case 0:
        return ExecEventFlag();
    case 1:
        return ExecItemDiscover();
    case 2:
        return ExecPersonPost();
    case 3:
        return ExecItemGive();
    case 4:
        return ExecShipCreate();
    case 5:
        return ExecAdvanceDays();
    case 6:
        return ExecPerson();
    case 7:
        return ExecSupply();
    case 8:
        return ExecFleet();
    case 9:
        return ExecForce();
    case 10:
        return ExecTown();
    case 11:
        return ExecScheme();
    case 12:
        return ExecCounter();
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e7e10
BOOL SEventUpdateData::ExecItemGive() const {
    int nItemId = GetGiveItemId();
    if (nItemId >= 0 && nItemId < 0xE7) {
        if (GetGiveItemFlag()) {
            CItem* pItem = GetItem(nItemId);
            pItem->ChangeOwner(ITEMOWNER_PLAYER, 6, 0);
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ShowNarrationMessageId(0x16E, pItem->GetName());
        } else {
            GetItem(nItemId)->ChangeOwner(ITEMOWNER_NONE, 6, 0);
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e7fa0
BOOL SEventUpdateData::ExecShipCreate() const {
    int nSlot = GetShipSlot();
    if (nSlot >= 0 && nSlot < 8) {
        int nShipType = GetShipTypeOffset() + 0x64;
        if (nShipType >= 0 && nShipType < 0xCF) {
            int nTownId = GetShipTownId();
            if (nTownId >= 0 && nTownId < 0x61) {
                int nShipId = ShipSlotToShipId(nSlot);
                CShip* pShip = GetShipByID(nShipId);
                pShip->BuildCopy(nShipType, nTownId);
                if (nSlot == 3) {
                    pShip->SetName("\x83G\x83\x8a\x83\x85\x83V\x83I\x83\x93");
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e80b0
BOOL SEventUpdateData::ExecCounter() const {
    if (IsCounterSetToday()) {
        g_Event.SetCounterValue(GetCounterSlot(), (uint16_t)GetWorldData()->GetDayCount());
    } else if (IsCounterSetVal()) {
        g_Event.SetCounterValue(GetCounterSlot(), (uint16_t)MaxInt(0, GetCounterDelta()));
    } else {
        int nSlot = GetCounterSlot();
        if (g_Event.IsCounterSet(nSlot)) {
            int nNewVal = g_Event.GetCounterValue(nSlot) + GetCounterDelta();
            g_Event.SetCounterValue(nSlot, (uint16_t)Clamp<int>(0, nNewVal, 0xFFFE));
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400e8250
BOOL SEventUpdateData::ExecItemDiscover() const {
    int nItemId = GetDiscoverItemId();
    if (nItemId >= 0 && nItemId < 0xE7) {
        GetItem(nItemId)->SetDiscoverable(GetDiscoverFlag());
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e82e0
BOOL SEventUpdateData::ExecEventFlag() const {
    int nFlagId = GetEventFlagId();
    if (nFlagId >= 0 && nFlagId < 0x100) {
        g_Event.SetEventFlag(nFlagId, GetEventFlagVal());
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e8370
BOOL SEventUpdateData::ExecPersonPost() const {
    int nPostSlot = GetPostSlot();
    int nCrewSlot = ConvertUpdCrewSlot(nPostSlot);
    int nCabinKind = GetPostCabin(nCrewSlot);
    return RecruitOrDismissPerson(GetPostPersonId(), GetPostRecruitFlag(), nCabinKind);
}

// FUNCTION: DK4HD 0x1400e8410
BOOL SEventUpdateData::ExecFleet() const {
    int nFleetId = ResolveEventFleet(GetFleetTargetKind(), GetFleetTargetId());
    if (nFleetId >= 0 && nFleetId < 0x45) {
        CFleet* pFleet = GetFleet(nFleetId);
        switch (GetFleetSubOp()) {
        case 0:
            pFleet->Dissolve(0);
            return TRUE;
        case 1:
            fn_1400ea860(pFleet, GetFleetDelta());
            return TRUE;
        case 2: {
            int nTownId = GetFleetOrderTown();
            int nOrder = GetFleetOrderType();
            if (nOrder == 0) {
                nTownId = GetUpdPlayerFleet()->GetTownID();
                if (nTownId == 0x62) {
                    nTownId = GetUpdPlayerFleet()->GetLastTown();
                }
            }
            fn_1400ed120(pFleet, nOrder, nTownId);
            return TRUE;
        }
        case 3:
            pFleet->SetFlag(GetFleetFlagBit(), GetFleetFlagVal());
            if (GetFleetFlagBit() == 0 && !GetFleetFlagVal()) {
                fn_1400ec6d0(pFleet);
            }
            return TRUE;
        case 4: {
            int nSlot = GetFleetShipSlot();
            int nShipType = GetFleetShipTypeOffset() + 0x64;
            if (GetDk4Game()->GetCurSceneType() != 0) {
                if (pFleet->IsPlayerForce()) {
                    if (!pFleet->IsPlayerFleet()) {
                        int nHomeTown = GetPlayerForce()->GetHomeTownID();
                        if (nHomeTown != 0x62) {
                            CShip* pShip = GetShipElement()->FindFreeShip();
                            if (pShip != NULL) {
                                pShip->BuildCopy(nShipType, nHomeTown);
                                pShip->SetCrew(((const CShipBase*)pShip)->GetMinCrew());
                                pFleet->RemoveShip(nSlot);
                                pFleet->AddShip(pShip->GetID(), nSlot);
                            }
                        }
                    }
                } else {
                    pFleet->RemoveShip(nSlot);
                    pFleet->AddShip(nShipType, nSlot);
                }
                pFleet->CompactShips();
                return TRUE;
            }
            break;
        }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e87d0
BOOL SEventUpdateData::ExecForce() const {
    int nForceId = GetForceId();
    if (nForceId >= 0 && nForceId < 0x19) {
        CForce* pForce = GetForce(nForceId);
        switch (GetForceSubOp()) {
        case 0:
            pForce->Dissolve();
            return TRUE;
        case 1:
            pForce->AddMoney(GetForceMoneyVal());
            return TRUE;
        case 2: {
            int nOverlord = GetForceTargetId();
            if (nOverlord >= 0 && nOverlord < 0x19) {
                pForce->SetOverlord((EForce)nOverlord);
            } else {
                pForce->SetOverlord((EForce)0x1A);
            }
            return TRUE;
        }
        case 3: {
            int nTarget = GetForceTargetId();
            if (nTarget >= 0 && nTarget < 0x19) {
                int nRel = GetForceRelKind();
                int nPact = 0x1A;
                if (nRel == 1) {
                    nPact = GetForcePactTarget();
                }
                pForce->SetRelation((EForce)nTarget, (EForceRelation)nRel, (EForce)nPact);
                return TRUE;
            }
            return FALSE;
        }
        case 4: {
            int nTarget = GetForceTargetId();
            if (nTarget >= 0 && nTarget < 0x19) {
                pForce->AddAttitude((EForce)nTarget, GetForceAttitudeDelta());
                return TRUE;
            }
            return FALSE;
        }
        case 5: {
            int nPolicy = GetForcePolicyVal();
            if (nPolicy >= 0 && nPolicy < 3) {
                pForce->SetPolicy(nPolicy);
            }
            return TRUE;
        }
        case 6: {
            int nTarget = GetForceTargetId();
            if (nTarget >= 0 && nTarget < 0x19) {
                pForce->SetPolicyTarget(nTarget);
                return TRUE;
            }
            return FALSE;
        }
        case 7: {
            int nSeaArea = GetForceSeaArea();
            if (nSeaArea >= 0 && nSeaArea < 7) {
                pForce->AddSeaPower((ESeaArea)nSeaArea, GetForcePowerDelta());
            }
            return FALSE;
        }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e8af0
BOOL SEventUpdateData::ExecAdvanceDays() const {
    int nTicks = GetAdvanceDays() * 0x30;
    for (int i = 0; i < nTicks; i++) {
        g_World.AdvanceTick();
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400e8b70
BOOL SEventUpdateData::ExecPerson() const {
    int nPersonId = GetPersonId();
    if (nPersonId >= 0 && nPersonId < 0xEB) {
        CPerson* pPerson = GetPerson(nPersonId);
        int nSubOp = GetPersonSubOp();
        switch (nSubOp) {
        case 6:
            pPerson->AddHP(GetPersonParamVal());
            return TRUE;
        case 7:
        case 8:
        case 9: {
            int nItemId = GetPersonParamVal();
            if (nItemId >= 0 && nItemId < 0xE7) {
                GetItem(nItemId)->ChangeOwner((EPerson)nPersonId, 6, 1);
                if (pPerson->IsInPlayerGroup()) {
                    g_Sound.PlaySe(1, 2, 1, 0.0f);
                    ShowNarrationMessageId(0x157, pPerson->GetName(), GetItem(nItemId)->GetName());
                }
                return TRUE;
            }
            return FALSE;
        }
        case 10:
            pPerson->SetCondition((ECondition)GetPersonParamVal());
            return TRUE;
        case 11:
            pPerson->SetMood((EMood)GetPersonParamVal());
            return TRUE;
        case 12:
            pPerson->SetInfoLevel((EInfoLevel)GetPersonParamVal(), TRUE);
            return TRUE;
        case 13:
            pPerson->AddPhysicalExpSilent((uint32_t)GetPersonExpVal());
            return TRUE;
        case 14:
            pPerson->AddMentalExpSilent((uint32_t)GetPersonExpVal());
            return TRUE;
        case 15: {
            int nForce = GetPersonParamVal();
            if (nForce >= 0 && nForce < 0x19) {
                int nCurForce = pPerson->GetForce();
                if (nForce == GetPlayerForceIdHelper() || nCurForce == GetPlayerForceIdHelper()) {
                    RecruitOrDismissPerson(nPersonId, (nForce == GetPlayerForceIdHelper()) ? 1 : 0, 0x18);
                } else {
                    pPerson->SetForce((EForce)nForce);
                }
                return TRUE;
            }
            return FALSE;
        }
        default:
            if (nSubOp >= 0 && nSubOp < 6) {
                int nAbility = nSubOp;
                pPerson->AddAbility((EAbility)nAbility, GetPersonParamVal());
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e9000
BOOL SEventUpdateData::ExecSupply() const {
    CFleet* pFleet = GetUpdPlayerFleet();
    switch (GetSupplySubOp()) {
    case 0: {
        int nGoods = GetSupplyGoodsId();
        if (nGoods >= 0 && nGoods < 0x69) {
            int nDelta = GetSupplyDelta();
            fn_1400edc80(pFleet, nGoods, 3, 0x62, 0, nDelta);
            return TRUE;
        }
        return FALSE;
    }
    case 1:
    case 2:
        fn_1400f02a0(pFleet);
        return TRUE;
    case 3:
        fn_1400efa80(pFleet, GetSupplyDelta());
        return TRUE;
    case 4:
        fn_1400fc450(pFleet, GetSupplyDelta());
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e9170
BOOL SEventUpdateData::ExecScheme() const {
    CScheme* pScheme = GetSchemeElement()->GetFreePlayerSchemeSeeker();
    if (pScheme == NULL) {
        pScheme = GetSchemeElement()->GetFreeScheme((EScheme)0, (EScheme)0x18);
    }
    if (pScheme != NULL) {
        int nKind = GetSchemeKind();
        if (nKind >= 0 && nKind < 10) {
            int nActorForce = GetSchemeActorForce();
            if (nActorForce >= 0 && nActorForce < 0x19) {
                int nActorPerson = GetForce(nActorForce)->GetLeaderID();
                int nTargetForce = GetSchemeTargetForce();
                if (nTargetForce >= 0 && nTargetForce < 0x19) {
                    int nDays = GetSchemeDays();
                    switch (nKind) {
                    case 0:
                        pScheme->CreateGoodwill(nActorForce, nActorPerson, nTargetForce, nDays);
                        return TRUE;
                    case 2:
                        pScheme->CreateBreakAlliance(nActorForce, nActorPerson, nTargetForce, nDays);
                        return TRUE;
                    case 3:
                        pScheme->CreateCeasefire(nActorForce, nActorPerson, nTargetForce, nDays);
                        return TRUE;
                    case 4:
                        pScheme->CreateDeclareWar(nActorForce, nActorPerson, nTargetForce, nDays);
                        return TRUE;
                    case 5:
                        pScheme->CreateIntimidate(nActorForce, nActorPerson, nTargetForce, nDays);
                        return TRUE;
                    case 1:
                        pScheme->CreateMakeAlliance(nActorForce, nActorPerson, nTargetForce, GetSchemeTargetForce2(), nDays);
                        return TRUE;
                    case 7:
                        pScheme->CreateForgeDocument(nActorForce, nActorPerson, nTargetForce, GetSchemeTargetForce2(), nDays);
                        return TRUE;
                    case 6:
                        pScheme->CreateLureFleet(nActorForce, nActorPerson, nTargetForce, GetSchemeTown(), nDays);
                        return TRUE;
                    case 8:
                        pScheme->CreateSpreadRumor(nActorForce, nActorPerson, nTargetForce, GetSchemeTown(), nDays);
                        return TRUE;
                    case 9:
                        pScheme->CreateBuyShare(nActorForce, nActorPerson, nTargetForce, GetSchemeTown(), nDays);
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e9570
BOOL SEventUpdateData::ExecTown() const {
    ETown eTown = (ETown)GetTownId();
    if (eTown >= TOWN_MIN && eTown < NUM_TOWN) {
        CTown* pTown = GetTownByID(eTown);
        switch (GetTownSubOp()) {
        case 0: {
            int nForce = GetTownShareForce();
            if (nForce >= 0 && nForce < 0x19) {
                pTown->ChangeShare((EForce)nForce, GetTownShareDelta(), 1, 1);
                return TRUE;
            }
            return FALSE;
        }
        case 1: {
            int nGoods = GetTownFashionGoods();
            if (nGoods >= 0 && nGoods < 0x69) {
                int nProgress = GetTownFashionProgress();
                if (nProgress < 0xC8) {
                    int nSlot = pTown->GetEmptyFashionIndex();
                    pTown->SetFashionSlot((ETownFashion)nSlot, (ETradingItem)nGoods, nProgress);
                } else {
                    pTown->ResetFashionItem((ETradingItem)nGoods);
                }
            }
            return FALSE;
        }
        case 2: {
            int nFacility = GetTownFacilityId();
            if (nFacility >= 0 && nFacility < 0x0C) {
                pTown->SetFacility(nFacility, GetTownFacilityFlag());
                CDk4Game* pGame = GetDk4Game();
                if (pGame->GetCurSceneType() == 2 && pGame->GetCurTown() == eTown) {
                    CScene* pScene = pGame->GetCurScene();
                    CTownScene* pTownScene = dynamic_cast<CTownScene*>(pScene);
                    if (pTownScene != NULL) {
                        pTownScene->ResetTownView();
                    }
                }
            }
            return FALSE;
        }
        case 3: {
            int nItemId = GetTownShopItemId();
            if (nItemId >= 0 && nItemId < 0xE7) {
                GetItem(nItemId)->ChangeOwner(SItemOwner(eTown), 6, 0);
            }
            return FALSE;
        }
        case 4:
            pTown->SetExists(GetTownExistsFlag());
            return FALSE;
        case 5: {
            int nScope = GetTownStateScope();
            int nCondState = GetTownStateCond();
            int nNewState = GetTownStateNew();
            switch (nScope) {
            case 0:
                if (nCondState == 0x0E || pTown->GetState() == nCondState) {
                    pTown->SetState((ETownState)nNewState, 1);
                }
                break;
            case 1: {
                int nCulture = GetTownStateCulture();
                for (eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
                    pTown = GetTownByID(eTown);
                    if (pTown->GetCultureID() == nCulture) {
                        if (nCondState == 0x0E || pTown->GetState() == nCondState) {
                            pTown->SetState((ETownState)nNewState, 1);
                        }
                    }
                }
                break;
            }
            case 2: {
                int nSeaArea = GetTownStateSeaArea();
                for (eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
                    pTown = GetTownByID(eTown);
                    if (pTown->GetSeaArea() == nSeaArea) {
                        if (nCondState == 0x0E || pTown->GetState() == nCondState) {
                            pTown->SetState((ETownState)nNewState, 1);
                        }
                    }
                }
                break;
            }
            case 3:
                for (eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
                    pTown = GetTownByID(eTown);
                    if (nCondState == 0x0E || pTown->GetState() == nCondState) {
                        pTown->SetState((ETownState)nNewState, 1);
                    }
                }
                break;
            }
            break;
        }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400e9c10
int SEventUpdateData::GetForcePowerDeltaRaw() const {
    uint32_t dw = GetUpdDwordBits(GetDword(0), 0, 12);
    if (dw & 0x1000) {
        return (int)(dw | 0xFFFFE000);
    } else {
        return (int)dw;
    }
}

// ============================================================================
// CAdman, Fashion Slot, SaveDataFile Helpers, and Utility Templates
// ============================================================================

// FUNCTION: DK4HD 0x1400e9ca0
UINT_PTR CSaveDataFile::ReadByte(uint8_t* pDst, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        DWORD dwRet = (DWORD)Read(pDst, 1, &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pDst;
        return dwRet;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400e9d70
UINT_PTR CSaveDataFile::WriteByte(const uint8_t* pSrc, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        DWORD dwRet = (DWORD)Write(pSrc, 1, &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pSrc;
        return dwRet;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400e9e40
static uint8_t ToByteProgress(const uint32_t& rVal) {
    return (uint8_t)rVal;
}

// FUNCTION: DK4HD 0x1400e9e60
BOOL SFashionSlot::AddProgress(int nDelta) {
    int nVal = m_byProgress + nDelta;
    if (nVal > 200) {
        Reset();
        return FALSE;
    } else {
        m_byProgress = ToByteProgress(nVal);
        return TRUE;
    }
}

// FUNCTION: DK4HD 0x1400e9ef0
BOOL CAdman::Apply(int nProgress) {
    BOOL bResult = FALSE;
    if (GetTown() != 0x62 && GetGoods() != 0x6A) {
        CTown* pTown = ::GetTownByID(GetTown());
        if (pTown->GetState() == 0x0C) {
            int nGoods = GetGoods();
            if (pTown->FindSpecialProduct((ETradingItem)nGoods) == 6 && pTown->FindFashion((ETradingItem)nGoods) == 3) {
                pTown->SetFashionSecond((ETradingItem)nGoods, nProgress);
                bResult = TRUE;
            }
        }
    }
    return bResult;
}

// FUNCTION: DK4HD 0x1400e9ff0
int CAdman::GetTown() const {
    return m_byTown.Get();
}

// FUNCTION: DK4HD 0x1400ea040
int CAdman::GetGoods() const {
    return m_byGoods.Get();
}

// FUNCTION: DK4HD 0x1400ea090
void CAdman::Init(SGameSeed* pInfo) {
    (void)pInfo;
    m_byTown.m_byVal = 0x62;
    m_byGoods.m_byVal = 0x6A;
}

// FUNCTION: DK4HD 0x1400ea0c0
BOOL CAdman::Load(CSaveDataFile* pFile) {
    pFile->ReadByte(&m_byTown.m_byVal, 0);
    pFile->ReadByte(&m_byGoods.m_byVal, 0);
    return TRUE;
}

// FUNCTION: DK4HD 0x1400ea140
int SFashionSlot::Reset() {
    m_byGoods = 0x6A;
    return 0x6A;
}

// FUNCTION: DK4HD 0x1400ea160
BOOL CAdman::Save(CSaveDataFile* pFile) const {
    pFile->WriteByte(&m_byTown.m_byVal, 0);
    pFile->WriteByte(&m_byGoods.m_byVal, 0);
    return TRUE;
}

// FUNCTION: DK4HD 0x1400ea1e0
template <>
int TByteField<SAdmanTownTag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1400ea200
template <>
int TByteField<SAdmanGoodsTag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1400ea220
UINT_PTR CSaveDataFile::ReadDword(uint32_t* pDst, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        DWORD dwRet = (DWORD)Read(pDst, 4, &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pDst;
        return dwRet;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400ea2f0
UINT_PTR CSaveDataFile::WriteDword(const uint32_t* pSrc, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        DWORD dwRet = (DWORD)Write(pSrc, 4, &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pSrc;
        return dwRet;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400ea3c0
uint32_t MaxUint32(uint32_t dwA, uint32_t dwB) {
    return (dwA > dwB) ? dwA : dwB;
}

// FUNCTION: DK4HD 0x1400ea420
int ClampInt(int nMin, int nVal, int nMax) {
    if (nVal <= nMin) {
        return nMin;
    }
    if (nMax <= nVal) {
        return nMax;
    }
    return nVal;
}
