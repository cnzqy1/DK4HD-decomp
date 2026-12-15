#include "EventScript.h"

#include <stdlib.h>
#include "ScreenEffect.h"

// Canonical enums for MSVC ABI matching
enum EAbility : int;
enum EForce : int;
enum ESeaArea : int;
enum ETradingItem : int;
enum EScheme : int;
enum ESchemeKind : int;
enum EPerson : int;
enum ETown : int;
enum ECondition : int;
enum EInfoLevel : int;
enum EMood : int;
enum EItem : int;
enum ESkill : int;
enum ETownState : int;
enum EForceRelation : int;
enum EForcePolicy : int;
enum EPersonEquip : int;
enum ECabinKind : int;
enum EPost : int;

// External globals and declarations from other TUs
class CDk4Game {
public:
    int GetScenario() const;       // 0x14002ff40
    void SetEndMode(int nMode);    // 0x1400c44e0
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)

    uint8_t m_abPad00[0x88];
    int32_t m_eState;              // +0x88
    int32_t m_nSaveCount;          // +0x8C
    int32_t m_nGameOverReason;     // +0x90
};
extern CDk4Game g_Dk4Game;         // 0x1442988f0

class CDisplayManager {
public:
    void Update();                 // 0x1400469f0
};
extern CDisplayManager g_DisplayManager; // 0x1442967d0

extern void* KtglLoadLinkBinEntry(const char* pszPath, int nEntryIdx, void* pBuf, int nMaxSize); // 0x140053b60

class CPlayerFleetData {
public:
    EPerson GetPostSpeaker(EPost ePost);                       // 0x1401deab0
    EPost GetPersonPost(EPerson ePerson);                      // 0x1401de7f0
    int GetCabinPersons(ECabinKind eCabin, EPerson* paeOut);       // 0x1401dd690
};

class CFleet;
class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();                        // 0x140084870
    CFleet* GetPlayerFleetRaw();                               // 0x14009bd40
};
extern CFleetElement* GetFleetElement();                       // 0x1402a7c30

class CForceElement {
public:
    EForce GetPlayerForceID() const;                           // 0x14010ae00
    EForce GetStrongestForce(ESeaArea eSeaArea) const;         // 0x14010b480
};
extern CForceElement* GetForceElement();                       // 0x1402a7c90

class CScheme;
class CSchemeElement {
public:
    CScheme* GetFreeScheme(EScheme eMin, EScheme eMax);        // 0x140204cf0
    int64_t IsScheduled(ESchemeKind eKind, EForce eActor, EForce eTarget, EForce eTarget2, ETown eTown); // 0x140205250
};
extern CSchemeElement* GetSchemeElement();                     // 0x1402a8a20

template <typename Tag>
struct TByteField {
    int Get() const;
    uint8_t m_byVal;
};

template <typename Tag>
struct TBitFlags8 {
    static uint8_t BitMask(int nBit);
    int Get(int nBit) const;
    uint8_t m_byFlags;
};

struct SFleetFatigueTag {};
struct SFleetOrderTag {};
struct SCultureSeaAreaTag {};
struct SDockShipTag {};
struct SFleetFlagTag {};
struct SGuildFlagTag {};

class CShipElement {
public:
    int GetDockShip(int nSlot) const;                          // 0x1400c5e90

    uint8_t m_abPad00[0x6788];
    TByteField<SDockShipTag> m_aDockShip[1];                       // +0x6788
};
extern CShipElement* GetShipElement();                         // 0x1402a8a80

struct SDate {
    SDate(int nYear, int nMonth, int nDay, int nTick);         // 0x1402ab4a0
    virtual ~SDate();                                          // 0x1402ab6c0

    int32_t m_nYear;   // +0x08
    int32_t m_nMonth;  // +0x0C
    int32_t m_nDay;    // +0x10
    int32_t m_nTick;   // +0x14
};
static_assert(sizeof(SDate) == 0x18, "SDate size must be 0x18");

class CWorldData {
public:
    SDate GetDate() const;                                     // 0x1402ab950
    uint32_t GetDayCount() const;                              // 0x1400c50c0

    uint8_t  m_abPad00[0x10];
    uint32_t m_dwTime;                                         // +0x10
};
extern CWorldData* GetWorldData();                             // 0x1402a8d50

class CPlayerPerson {
public:
    int GetBirthDay() const;                                   // 0x1401e0870
    int GetBirthMonth() const;                                 // 0x1401e0890
};
class CPerson;
extern CPerson* GetPlayerPersonLocal();                        // 0x14009bde0

class CPerson {
public:
    int GetAbility(EAbility eAbility) const;                   // 0x1401c8930
    uint32_t GetTotalExp() const;                              // 0x1401c8c30
    EForce GetForce() const;                                   // 0x1401c8ef0
    int GetHP() const;                                         // 0x1401c8ff0
    int GetTotalLevel() const;                                 // 0x1401c92a0
    uint32_t GetMentalExp() const;                             // 0x1401c930
    int GetMentalLevel() const;                                // 0x1401c9320
    EMood GetMood() const;                                     // 0x1401c93a0
    uint32_t GetPhysicalExp() const;                                // 0x1401c97f0
    int GetPhysicalLevel() const;                                   // 0x1401c9810
    ECondition GetCondition() const;                           // 0x1401c9890
    EInfoLevel GetInfoLevel() const;                           // 0x1401c9a10
    int GetSkill(ESkill eSkill) const;                         // 0x1401c9fd0
    BOOL IsInPlayerMainFleet() const;                          // 0x1401ca500
    BOOL IsPlayerForce() const;                                // 0x1401ca620
    EPersonEquip FindEquippedItem(EItem eItem) const;          // 0x1401cbaf0
};
extern CPerson* GetPerson(int nPersonId);                      // 0x14002fdc0

struct SItemOwner {
    virtual ~SItemOwner();                                     // 0x1401271b0

    int32_t m_eType; // +0x08
    int32_t m_nID;   // +0x0C
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size must be 0x10");

class CItem {
public:
    int CanDiscover() const;                                   // 0x140127260
    SItemOwner GetOwner() const;                               // 0x140127d80
    int IsOwnedByPlayer() const;                               // 0x140128600
};
extern CItem* GetItem(int nItemId);                            // 0x14006fe40

class CFleet {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetCrew();                                      // 0x1400f0fd0 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int GetSupplies(void* panSupply);                   // 0x1400f4b60 (Fleet.cpp)
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;                               // +0x20

    int GetFlag(int nBit) const;                               // 0x1400c4f30
    int GetOrder() const;                                      // 0x1400c4dc0
    int GetFatigue() const;                                    // 0x1400c54f0
    BOOL IsNotSailing() const;                                 // 0x1400c8ac0
    BOOL IsSailing() const;                                    // 0x1400c8c60

    uint8_t m_abPad08[0x69];
    TByteField<SFleetFatigueTag>   m_byFatigue;                // +0x71
    TByteField<SFleetOrderTag>     m_byOrder;                  // +0x72
    uint8_t m_abPad73[0x0D];
    TBitFlags8<SFleetFlagTag>      m_byFlags;                  // +0x80
};
static_assert(offsetof(CFleet, m_byFatigue) == 0x71, "m_byFatigue offset");
static_assert(offsetof(CFleet, m_byOrder) == 0x72, "m_byOrder offset");
static_assert(offsetof(CFleet, m_byFlags) == 0x80, "m_byFlags offset");
extern CFleet* GetFleet(int nFleetId);                         // 0x1400bbb60
extern int fn_1400f50a0(void* pFleet, int nGoods);             // 0x1400f50a0
extern int fn_1400f18b0(void* pFleet);                         // 0x1400f18b0

class CForce {
public:
    virtual int vfunc_00() const;
    virtual int vfunc_08() const;
    virtual const char* vfunc_10() const;
    virtual int vfunc_18() const;
    virtual int IsValid() const;                               // +0x20

    EForce GetPolicyTarget() const;                            // 0x140109d50
    EForcePolicy GetPolicy() const;                            // 0x140109da0
    EForce GetPactTarget() const;                              // 0x140109df0
    int GetAttitude(EForce eForce) const;                      // 0x14010a120
    EForceRelation GetRelation(EForce eForce) const;           // 0x14010a440
    uint32_t GetMoney() const;                                 // 0x14010a5a0
    int GetSeaPower(ESeaArea eSeaArea) const;                  // 0x14010a6b0
    int GetTotalSeaPower() const;                              // 0x14010a700
    EForce GetOverlord() const;                                // 0x14010acf0
};
extern CForce* GetForce(int nForceId);                         // 0x14008c7a0 (STATIC in CombatScreen)

class CTown {
public:
    int GetFashionCount() const;                               // 0x14025fb50
    int GetCultureID() const;                                  // 0x1402603d0
    int GetFashionProgress(ETradingItem eGoods) const;         // 0x1402606c0
    ESeaArea GetSeaArea() const;                               // 0x140261390
    int GetShare(EForce eForce) const;                         // 0x1402629a0
    ETownState GetState() const;                               // 0x140262a40
};
extern CTown* GetTownByID(int nTownId);                        // 0x1400a8330

class CCulture {
public:
    int GetSeaArea() const;                                    // 0x1400c63f0

    uint8_t m_abPad00[0x10];
    TByteField<SCultureSeaAreaTag> m_bySeaArea;                // +0x10
};
extern CCulture* GetCulture(int nCultureId);                   // 0x1400bbaf0

class CRemains {
public:
    BOOL IsFlag0Set() const;                                   // 0x1400c89a0

    uint8_t m_abPad00[0x08];
    TBitFlags8<SGuildFlagTag> m_byFlags;                       // +0x08
};
extern CRemains* GetRemains(int nGuildId);                     // 0x1400bc350

extern int GetPostCabin(int nPost);                            // 0x140069180
extern int GetCrtRandMod(int nMax);                            // 0x140140ab0
extern int ResolveEventFleet(int nTargetKind, int nTargetId);  // 0x1400e47c0

extern void ExpandMessageText(char* pszDst, const char* pszSrc, CPerson* pSpeaker); // 0x140145190
extern void ShowCaptionMessage(const char* pszFmt, ...);                            // 0x140144f60
extern void ShowNarrationMessage(const char* pszText, ...);                         // 0x140147210
extern void ShowPersonMessagePos(CPerson* pPerson, int nFace, const char* pszText, ...); // 0x140147770

class CSaveObject {
public:
    virtual ~CSaveObject();
};
static_assert(sizeof(CSaveObject) == 0x08, "CSaveObject size must be 0x08");

class CEvent : public CSaveObject, public CEventSeeker {
public:
    void ExecuteScript(EEventExecute eExecute, SEventTrigger sTrigger, BOOL bFalseBranch); // 0x1400c3b70
    void RunScript(SEventScript rScript, SEventTrigger sTrigger, BOOL bFalseBranch); // 0x1400c3df0
    void UpdateDisplay(); // 0x1400c4520

    uint8_t            m_abPad48[0x58]; // +0x48
    CEventScriptBuffer m_cScriptBuf;    // +0xA0
};
static_assert(offsetof(CEvent, m_cScriptBuf) == 0xA0, "m_cScriptBuf offset");

extern CEvent g_Event;                 // 0x144297880
static char g_szEventMessageBuf[1024]; // 0x1442979a0

static const char* s_apszScriptFile[7] = {
    "JP/Sc0.dk4",
    "JP/Sc1.dk4",
    "JP/Sc2.dk4",
    "JP/Sc3.dk4",
    "JP/Sc4.dk4",
    "JP/Sc5.dk4",
    "JP/Sc6.dk4",
};

// ============================================================================
// Core Script Buffer, Seekers, and Execution Loop
// ============================================================================

// FUNCTION: DK4HD 0x1400c37e0
CEventScriptBuffer::CEventScriptBuffer() {
    m_nEventId = 0xFFF;
    m_pData = NULL;
}

// FUNCTION: DK4HD 0x1400c3830
SEventDataElementExecute::SEventDataElementExecute(const uint8_t* pData)
    : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400c3890
SEventDataScriptTable::SEventDataScriptTable(const uint8_t* pData)
    : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400c38f0
SEventScript::SEventScript(const SEventScript& rOther)
    : SMemorySeeker(rOther) {
}

// FUNCTION: DK4HD 0x1400c3950
SEventScript::SEventScript(const uint8_t* pData)
    : SMemorySeeker(pData) {
}

// Compiler-synthesized:
// 0x1400c39b0: SMemorySeeker::SMemorySeeker(const SMemorySeeker&)
// 0x1400c3a50: SEventScript::operator=(const SEventScript&)
// 0x1400c3aa0: SMemorySeeker::operator=(const SMemorySeeker&)
// 0x1400c3b00: CEventScriptBuffer::scalar deleting destructor

// FUNCTION: DK4HD 0x1400c39f0
CEventScriptBuffer::~CEventScriptBuffer() {
    Release();
}

// FUNCTION: DK4HD 0x1400c3ad0
static EEventExecute& operator++(EEventExecute& rVal) {
    rVal = (EEventExecute)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1400c3b70
void CEvent::ExecuteScript(EEventExecute eExecute, SEventTrigger sTrigger, BOOL bFalseBranch) {
    if (eExecute == EVENTEXECUTE_NONE) {
        return;
    }
    if (eExecute == EVENTEXECUTE_END) {
        g_Dk4Game.SetEndMode(1);
        return;
    }
    while (((const CDk4Game*)&g_Dk4Game)->IsPlaying()) {
        SEventDataElementExecute sExecute = GetExecuteElement(eExecute);
        int nId = sExecute.GetId();
        switch (sExecute.GetKind()) {
        case 0:
            break;
        case 1: {
            SEventDataScriptTable sScriptTable = GetScriptTable();
            RunScript(sScriptTable.GetScript(nId), sTrigger, bFalseBranch);
            break;
        }
        case 2: {
            m_cScriptBuf.Load(nId);
            RunScript(SEventScript(m_cScriptBuf.GetScriptPtr()), sTrigger, bFalseBranch);
            break;
        }
        }
        if (sExecute.HasUpdateDisplay()) {
            UpdateDisplay();
        }
        if (sExecute.HasContinue()) {
            ++eExecute;
        } else {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400c3df0
void CEvent::RunScript(SEventScript rScript, SEventTrigger sTrigger, BOOL bFalseBranch) {
    int nBranchResult = ToBoolInt(bFalseBranch);
    SEventScript sScript(rScript);
    while (((const CDk4Game*)&g_Dk4Game)->IsPlaying()) {
        int lNextOffset = 0;
        SScriptResult sScriptResult = sScript.Execute(&lNextOffset, nBranchResult);
        BOOL bContinue = TRUE;
        switch (sScriptResult.m_eAction) {
        case SCRIPTACTION_END:
            bContinue = FALSE;
            break;
        case SCRIPTACTION_JUMP:
            if (bFalseBranch) {
                sTrigger.SetFalseScriptId(sScriptResult.m_nParam);
            } else {
                sTrigger.SetTrueScriptId(sScriptResult.m_nParam);
            }
            bContinue = FALSE;
            break;
        case SCRIPTACTION_BRANCH:
            nBranchResult = sScriptResult.m_nParam;
            break;
        }
        if (bContinue) {
            sScript = SEventScript(sScript.m_pData + lNextOffset);
        } else {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400c3fd0
static uint32_t GetExecWordBit(const uint32_t& rVal, int nBit) {
    return (rVal >> nBit) & 1;
}

// FUNCTION: DK4HD 0x1400c4030
static uint32_t GetExecWordBits(const uint32_t& rVal, int nStart, int nEnd) {
    return (rVal >> nStart) & ((1 << (nEnd - nStart + 1)) - 1);
}

// FUNCTION: DK4HD 0x1400c40b0
const uint8_t* CEventScriptBuffer::GetScriptPtr() const {
    return (const uint8_t*)m_pData + 8;
}

// FUNCTION: DK4HD 0x1400c40d0
size_t SEventDataElementExecute::GetUnitSize() const {
    return 2;
}

// FUNCTION: DK4HD 0x1400c40e0
SEventDataElementExecute CEventSeeker::GetExecuteElement(int nIdx) const {
    return SEventDataElementExecute(GetSectionPtr(0) + nIdx * 2);
}

// FUNCTION: DK4HD 0x1400c4150
SEventDataScriptTable CEventSeeker::GetScriptTable() const {
    return SEventDataScriptTable(GetSectionPtr(4));
}

// FUNCTION: DK4HD 0x1400c41b0
int SEventDataElementExecute::GetId() const {
    return (int)GetExecWordBits(GetWord(0), 0, 11);
}

// FUNCTION: DK4HD 0x1400c4210
int SEventDataElementExecute::GetKind() const {
    return (int)GetExecWordBits(GetWord(0), 12, 13);
}

// FUNCTION: DK4HD 0x1400c4270
uint32_t SEventDataScriptTable::GetScriptOffset(int nIdx) const {
    return GetDword(nIdx);
}

// FUNCTION: DK4HD 0x1400c42c0
SEventScript SEventDataScriptTable::GetScript(int nIdx) const {
    return SEventScript(m_pData + GetScriptOffset(nIdx));
}

// FUNCTION: DK4HD 0x1400c4330
BOOL CEventScriptBuffer::Load(int nEventId) {
    if (nEventId != m_nEventId) {
        BOOL bResult = FALSE;
        if (m_pData != NULL) {
            Release();
        }
        m_pData = KtglLoadLinkBinEntry(s_apszScriptFile[g_Dk4Game.GetScenario()], nEventId, m_pData, 0);
        if (m_pData != NULL) {
            bResult = TRUE;
            m_nEventId = nEventId;
        }
        return bResult;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400c4420
BOOL SEventDataElementExecute::HasContinue() const {
    return (BOOL)GetExecWordBit(GetWord(0), 15);
}

// FUNCTION: DK4HD 0x1400c4480
BOOL SEventDataElementExecute::HasUpdateDisplay() const {
    return (BOOL)GetExecWordBit(GetWord(0), 14);
}

// FUNCTION: DK4HD 0x1400c44e0
void CDk4Game::SetEndMode(int nMode) {
    m_eState = 3;
    m_nGameOverReason = nMode;
}

// FUNCTION: DK4HD 0x1400c4520
void CEvent::UpdateDisplay() {
    g_DisplayManager.Update();
}

// FUNCTION: DK4HD 0x1400c4560
void SEventTrigger::SetTrueScriptId(int nScriptId) {
    SetHeaderBits(0, 13, (uint32_t)nScriptId);
}

// FUNCTION: DK4HD 0x1400c45b0
void CEventScriptBuffer::Release() {
    if (m_pData != NULL) {
        delete[] (uint8_t*)m_pData;
        m_pData = NULL;
    }
    m_nEventId = 0xFFF;
}

// ============================================================================
// Event Message Display & Element Accessors
// ============================================================================

// FUNCTION: DK4HD 0x1400c4630
void ShowEventMessageByObj(SEventDataElementMessage sMsg) {
    DisplayEventMessage(sMsg.GetSpeaker(), sMsg.GetPosition(), sMsg.GetFace(), sMsg.GetText());
}

// FUNCTION: DK4HD 0x1400c4aa0
static int ConvertMsgCrewSlot(int nSlot) {
    if (nSlot < 0x10) {
        return nSlot;
    }
    return 0x11;
}

// FUNCTION: DK4HD 0x1400c4a60
static CPlayerFleetData* GetMsgCrewTable() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1400c46d0
void DisplayEventMessage(int nSpeaker, int nPos, int nFace, const char* pszText) {
    g_ScreenEffect.Unmask(NULL);
    ExpandMessageText(g_szEventMessageBuf, pszText, NULL);
    int nDispFace = nFace;
    switch (nPos) {
    case 0:
        ShowPersonMessagePos(GetPerson(nSpeaker), nDispFace, g_szEventMessageBuf);
        break;
    case 1: {
        int nSlot = ConvertMsgCrewSlot(nSpeaker);
        int nPersonId = GetMsgCrewTable()->GetPostSpeaker((EPost)nSlot);
        ShowPersonMessagePos(GetPerson(nPersonId), nDispFace, g_szEventMessageBuf);
        break;
    }
    case 2:
        if (nSpeaker == 0xFE) {
            ShowNarrationMessage(g_szEventMessageBuf);
        } else {
            ShowCaptionMessage(g_szEventMessageBuf);
        }
        break;
    }
}

// FUNCTION: DK4HD 0x1400c4810
static uint32_t GetMsgDwordBits(const uint32_t& rVal, int nStart, int nEnd) {
    return (rVal >> nStart) & ((1 << (nEnd - nStart + 1)) - 1);
}

// FUNCTION: DK4HD 0x1400c4890
int SEventDataElementMessage::GetFace() const {
    return (int)GetMsgDwordBits(GetDword(0), 20, 21);
}

// FUNCTION: DK4HD 0x1400c48f0
int SEventDataElementMessage::GetSpeaker() const {
    return (int)GetMsgDwordBits(GetDword(0), 24, 31);
}

// FUNCTION: DK4HD 0x1400c4950
int SEventDataElementMessage::GetPosition() const {
    return (int)GetMsgDwordBits(GetDword(0), 22, 23);
}

// FUNCTION: DK4HD 0x1400c49b0
const char* SEventDataElementMessage::GetText() const {
    return (const char*)(m_pData + GetTextOffset());
}

// FUNCTION: DK4HD 0x1400c4a00
int SEventDataElementMessage::GetTextOffset() const {
    return (int)GetMsgDwordBits(GetDword(0), 0, 19);
}

// ============================================================================
// Comparison & Utility Helpers
// ============================================================================

// FUNCTION: DK4HD 0x1400c4ac0
static int CompareInt(int nA, int nB) {
    if (nA == nB) {
        return 1;
    }
    if (nA > nB) {
        return 2;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c4b00
static int CompareLong(long lA, long lB) {
    if (lA == lB) {
        return 1;
    }
    if (lA > lB) {
        return 2;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c4b40
static int CompareUint(uint32_t dwA, uint32_t dwB) {
    if (dwA == dwB) {
        return 1;
    }
    if (dwA > dwB) {
        return 2;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c4b80
static int ToBoolFromBool(bool bVal) {
    return bVal ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400c4bd0
static BOOL IsDateEqual(const SDate& rA, const SDate& rB) {
    return (rA.m_nYear == 0xFF || rB.m_nYear == 0xFF || rA.m_nYear == rB.m_nYear)
        && (rA.m_nMonth == 0xFF || rB.m_nMonth == 0xFF || rA.m_nMonth == rB.m_nMonth)
        && (rA.m_nDay == 0xFF || rB.m_nDay == 0xFF || rA.m_nDay == rB.m_nDay)
        && (rA.m_nTick == 0xFF || rB.m_nTick == 0xFF || rA.m_nTick == rB.m_nTick);
}

// FUNCTION: DK4HD 0x1400c4d10
template <>
int TByteField<SFleetFatigueTag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1400c4d30
template <>
int TByteField<SFleetOrderTag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1400c4d50
template <>
uint8_t TBitFlags8<SFleetFlagTag>::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x1400c4da0
uint16_t SEventReserve::GetSlot(int nIdx) const {
    return m_awSlot[nIdx];
}

// FUNCTION: DK4HD 0x1400c4dc0
int CFleet::GetOrder() const {
    return m_byOrder.Get();
}

// FUNCTION: DK4HD 0x1400c4f80
static uint32_t GetRefDwordBit(const uint32_t& rVal, int nBit) {
    return (rVal >> nBit) & 1;
}

// FUNCTION: DK4HD 0x1400c4fe0
static uint32_t GetRefDwordBits(const uint32_t& rVal, int nStart, int nEnd) {
    return (rVal >> nStart) & ((1 << (nEnd - nStart + 1)) - 1);
}

// ============================================================================
// SEventReferenceData Bitfield Accessors & Object Helpers
// ============================================================================

// FUNCTION: DK4HD 0x1400c4e10
int SEventReferenceData::GetFleetLocCulture() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c4e70
int SEventReferenceData::GetFleetLocSeaArea() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c4ed0
int SEventReferenceData::GetFleetLocTown() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c4f30
int CFleet::GetFlag(int nBit) const {
    return m_byFlags.Get(nBit);
}

// FUNCTION: DK4HD 0x1400c5060
int SEventReferenceData::GetDiscoverItemId() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c50c0
uint32_t CWorldData::GetDayCount() const {
    return m_dwTime / 0x30;
}

// FUNCTION: DK4HD 0x1400c50e0
uint16_t CEventSeeker::GetCounterValue(int nSlot) const {
    return m_sReserve.GetSlot(nSlot);
}

// FUNCTION: DK4HD 0x1400c5130
int SEventReferenceData::GetCounterSlot() const {
    return (int)GetRefDwordBits(GetDword(0), 24, 25);
}

// FUNCTION: DK4HD 0x1400c5190
uint16_t SEventReferenceData::GetCounterVal() const {
    return (uint16_t)GetRefDwordBits(GetDword(0), 0, 15);
}

// FUNCTION: DK4HD 0x1400c51f0
int SEventReferenceData::GetPostType() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400c5250
int SEventReferenceData::GetPostPersonId() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c52b0
int SEventReferenceData::GetEventFlagId() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c5310
int SEventReferenceData::GetFleetTargetKind() const {
    return (int)GetRefDwordBits(GetDword(0), 24, 24);
}

// FUNCTION: DK4HD 0x1400c5370
int SEventReferenceData::GetGuildId() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 4);
}

// FUNCTION: DK4HD 0x1400c53d0
int SEventReferenceData::GetOwnedItemId() const {
    return (int)GetRefDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400c5430
int SEventReferenceData::GetShipSlotIndex() const {
    return (int)GetRefDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400c5490
int SEventReferenceData::GetShipTargetVal() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c54f0
int CFleet::GetFatigue() const {
    return m_byFatigue.Get();
}

// FUNCTION: DK4HD 0x1400c5540
template <>
int TBitFlags8<SFleetFlagTag>::Get(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x1400c55a0
int SEventReferenceData::GetFleetSubOp() const {
    return (int)GetRefDwordBits(GetDword(0), 25, 27);
}

// FUNCTION: DK4HD 0x1400c5600
int SEventReferenceData::GetFleetOrderVal() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400c5660
int SEventReferenceData::GetFleetFlagBit() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 2);
}

// FUNCTION: DK4HD 0x1400c56c0
int SEventReferenceData::GetFleetFatigueVal() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400c5720
int SEventReferenceData::GetFleetLocType() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 9);
}

// FUNCTION: DK4HD 0x1400c5780
int SEventReferenceData::GetFleetTargetId() const {
    return (int)GetRefDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400c57e0
int SEventReferenceData::GetForceSubOp() const {
    return (int)GetRefDwordBits(GetDword(0), 24, 27);
}

// FUNCTION: DK4HD 0x1400c5840
int SEventReferenceData::GetForcePolicyVal() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400c58a0
int SEventReferenceData::GetForcePactTarget() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 4);
}

// FUNCTION: DK4HD 0x1400c5900
int SEventReferenceData::GetForceAttitudeVal() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400c5960
int SEventReferenceData::GetForceId() const {
    return (int)GetRefDwordBits(GetDword(0), 16, 20);
}

// FUNCTION: DK4HD 0x1400c59c0
int SEventReferenceData::GetForceMoneyVal() const {
    int nVal = GetForceMoneyMantissa();
    int nExp = GetForceMoneyExp();
    for (int i = 0; i < nExp; i++) {
        nVal *= 10;
    }
    return nVal;
}

// FUNCTION: DK4HD 0x1400c5a50
int SEventReferenceData::GetForceMoneyMantissa() const {
    return (int)GetRefDwordBits(GetDword(0), 3, 15);
}

// FUNCTION: DK4HD 0x1400c5ab0
int SEventReferenceData::GetForceMoneyExp() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 2);
}

// FUNCTION: DK4HD 0x1400c5b10
int SEventReferenceData::GetForcePowerVal() const {
    return GetForcePowerRaw() * 10;
}

// FUNCTION: DK4HD 0x1400c5b50
int SEventReferenceData::GetForcePowerCulture() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 12);
}

// FUNCTION: DK4HD 0x1400c5bb0
int SEventReferenceData::GetForcePowerSubOp() const {
    return (int)GetRefDwordBits(GetDword(0), 22, 23);
}

// FUNCTION: DK4HD 0x1400c5c10
int SEventReferenceData::GetForcePowerSeaArea() const {
    return (int)GetRefDwordBits(GetDword(0), 13, 15);
}

// FUNCTION: DK4HD 0x1400c5c70
int SEventReferenceData::GetForceTargetId() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 12);
}

// FUNCTION: DK4HD 0x1400c5cd0
int SEventReferenceData::GetForceRelKind() const {
    return (int)GetRefDwordBits(GetDword(0), 5, 7);
}

// FUNCTION: DK4HD 0x1400c5d30
int SEventReferenceData::GetKind() const {
    return (int)GetRefDwordBits(GetDword(0), 28, 31);
}

// FUNCTION: DK4HD 0x1400c5d90
int SEventReferenceData::GetPersonId() const {
    return (int)GetRefDwordBits(GetDword(0), 16, 24);
}

// FUNCTION: DK4HD 0x1400c5df0
int SEventReferenceData::GetPersonParamVal() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c5e50
int SEventReferenceData::GetPersonSkillVal() const {
    return GetPersonParamVal() * 5;
}

// FUNCTION: DK4HD 0x1400c5e90
int CShipElement::GetDockShip(int nSlot) const {
    return m_aDockShip[nSlot].Get();
}

// FUNCTION: DK4HD 0x1400c5ef0
static CFleet* GetPlayerFleetHelper() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1400c5f30
static CPlayerFleetData* GetRefCrewTable() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1400c5f70
int SEventReferenceData::GetSupplySubOp() const {
    return (int)GetRefDwordBits(GetDword(0), 24, 27);
}

// FUNCTION: DK4HD 0x1400c5fd0
int SEventReferenceData::GetSupplyVal() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 11);
}

// FUNCTION: DK4HD 0x1400c6030
int SEventReferenceData::GetSupplyGoodsId() const {
    return (int)GetRefDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400c6090
int GetPlayerForceIdHelper() {
    return GetForceElement()->GetPlayerForceID();
}

// FUNCTION: DK4HD 0x1400c60d0
static int ConvertRefCrewSlot(int nSlot) {
    if (nSlot < 0x10) {
        return nSlot;
    }
    return 0x11;
}

// FUNCTION: DK4HD 0x1400c60f0
int SEventReferenceData::GetRandomThreshold() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 9);
}

// FUNCTION: DK4HD 0x1400c6150
int SEventReferenceData::GetPersonSubOp() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400c61b0
template <>
int TBitFlags8<SGuildFlagTag>::Get(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x1400c6210
int SEventReferenceData::GetSchemeKind() const {
    return (int)GetRefDwordBits(GetDword(0), 24, 27);
}

// FUNCTION: DK4HD 0x1400c6270
int SEventReferenceData::GetSchemeTargetForce() const {
    return (int)GetRefDwordBits(GetDword(0), 14, 18);
}

// FUNCTION: DK4HD 0x1400c62d0
int SEventReferenceData::GetSchemeActorForce() const {
    return (int)GetRefDwordBits(GetDword(0), 19, 23);
}

// FUNCTION: DK4HD 0x1400c6330
int SEventReferenceData::GetSchemeTargetForce2() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 4);
}

// FUNCTION: DK4HD 0x1400c6390
int SEventReferenceData::GetSchemeTown() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400c63f0
int CCulture::GetSeaArea() const {
    return m_bySeaArea.Get();
}

// FUNCTION: DK4HD 0x1400c6440
int SEventReferenceData::GetDateDay() const {
    return (int)GetRefDwordBits(GetDword(0), 6, 10);
}

// FUNCTION: DK4HD 0x1400c64a0
int SEventReferenceData::GetDateMonth() const {
    return (int)GetRefDwordBits(GetDword(0), 11, 14);
}

// FUNCTION: DK4HD 0x1400c6500
int SEventReferenceData::GetDateTick() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 5);
}

// FUNCTION: DK4HD 0x1400c6560
int SEventReferenceData::GetDateYear() const {
    return (int)GetRefDwordBits(GetDword(0), 15, 21);
}

// FUNCTION: DK4HD 0x1400c65c0
int SEventReferenceData::GetTownSubOp() const {
    return (int)GetRefDwordBits(GetDword(0), 24, 27);
}

// FUNCTION: DK4HD 0x1400c6620
int SEventReferenceData::GetTownFashionVal() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c6680
int SEventReferenceData::GetTownFashionGoods() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400c66e0
int SEventReferenceData::GetTownShareVal() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400c6740
int SEventReferenceData::GetTownShareForce() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 15);
}

// FUNCTION: DK4HD 0x1400c67a0
int SEventReferenceData::GetTownId() const {
    return (int)GetRefDwordBits(GetDword(0), 16, 23);
}

// FUNCTION: DK4HD 0x1400c6800
int SEventReferenceData::GetTownStateVal() const {
    return (int)GetRefDwordBits(GetDword(0), 8, 11);
}

enum EFleet {
    FLEET_MIN = 0,
    NUM_FLEET = 0x45,
};

// FUNCTION: DK4HD 0x1400c6860
static EFleet& operator++(EFleet& rVal) {
    rVal = (EFleet)((int)rVal + 1);
    return rVal;
}

// ============================================================================
// SEventReferenceData::Evaluate & 15 Condition Evaluators
// ============================================================================

// FUNCTION: DK4HD 0x1400c6890
int SEventReferenceData::Evaluate() const {
    switch (GetKind()) {
    case 0:
        return EvalRandom();
    case 1:
        return EvalEventFlag();
    case 2:
        return EvalItemDiscover();
    case 3:
        return EvalPersonPost();
    case 4:
        return EvalItemOwned();
    case 5:
        return EvalShipSlot();
    case 6:
        return EvalDate();
    case 7:
        return EvalPerson();
    case 8:
        return EvalSupply();
    case 9:
        return EvalFleet();
    case 10:
        return EvalForce();
    case 11:
        return EvalTown();
    case 12:
        return EvalScheme();
    case 13:
        return EvalCounter();
    case 14:
        return EvalGuild();
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c6a40
int SEventReferenceData::EvalCounter() const {
    int nSlot = GetCounterSlot();
    if (g_Event.IsCounterSet(nSlot)) {
        int nDays = g_Event.GetCounterValue(nSlot);
        if (IsCounterRelative()) {
            nDays = (int)GetWorldData()->GetDayCount() - nDays;
        }
        return CompareLong(nDays, GetCounterVal());
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c6b20
int SEventReferenceData::EvalItemDiscover() const {
    int nItemId = GetDiscoverItemId();
    if (nItemId >= 0 && nItemId < 0xE7) {
        return GetItem(nItemId)->CanDiscover() ? 1 : 0;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c6bc0
int SEventReferenceData::EvalEventFlag() const {
    return ((const CEventData*)((const char*)&g_Event + 8))->GetEventFlag(GetEventFlagId()) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400c6c30
int SEventReferenceData::EvalItemOwned() const {
    int nItemId = GetOwnedItemId();
    if (nItemId >= 0 && nItemId < 0xE7) {
        CItem* pItem = GetItem(nItemId);
        if (pItem->IsOwnedByPlayer()) {
            return 1;
        }
        SItemOwner sItemOwner = pItem->GetOwner();
        if (sItemOwner.m_eType == 2 && GetPerson(sItemOwner.m_nID)->IsInPlayerMainFleet()) {
            return 1;
        }
        return 0;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c6d60
int SEventReferenceData::EvalShipSlot() const {
    int nSlot = GetShipSlotIndex();
    int nTarget = GetShipTargetVal() + 0x64;
    if (GetShipElement()->GetDockShip(nSlot) == nTarget) {
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c6de0
int SEventReferenceData::EvalPersonPost() const {
    int nPersonId = GetPostPersonId();
    int nPostType = GetPostType();
    if (nPostType >= 0 && nPostType < 0x11) {
        int nSlot = nPostType;
        if (nPersonId >= 0 && nPersonId < 0xEB) {
            int nPost = GetRefCrewTable()->GetPersonPost((EPerson)nPersonId);
            if (nPost == ConvertRefCrewSlot(nSlot)) {
                return 1;
            }
        } else {
            int aePerson[31];
            if (GetRefCrewTable()->GetCabinPersons((ECabinKind)GetPostCabin(ConvertRefCrewSlot(nSlot)), (EPerson*)aePerson) > 0) {
                return 1;
            }
        }
    } else if (nPostType == 0xFE) {
        if (nPersonId >= 0 && nPersonId < 0xEB) {
            if (GetPerson(nPersonId)->IsInPlayerMainFleet()) {
                return 1;
            }
        }
    } else if (nPostType == 0xFF) {
        if (nPersonId >= 0 && nPersonId < 0xEB) {
            if (GetPerson(nPersonId)->IsPlayerForce()) {
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c6fe0
int SEventReferenceData::EvalFleet() const {
    int nFleetId = ResolveEventFleet(GetFleetTargetKind(), GetFleetTargetId());
    if (nFleetId != 0x46) {
        CFleet* pFleet = GetFleet(nFleetId);
        switch (GetFleetSubOp()) {
        case 0:
            return ToBoolInt(pFleet->IsNotSailing());
        case 1:
            if (GetFleetTargetKind() == 0) {
                return EvalFleetLocation(pFleet);
            } else {
                int nForceId = GetFleetTargetId();
                for (EFleet _eFleet = FLEET_MIN; _eFleet < NUM_FLEET; ++_eFleet) {
                    pFleet = GetFleet(_eFleet);
                    if (pFleet != NULL && pFleet->IsValid() && pFleet->GetForceID() == nForceId) {
                        if (EvalFleetLocation(pFleet) == 1) {
                            return 1;
                        }
                    }
                }
            }
            return 0;
        case 2:
            return CompareInt(pFleet->GetFatigue(), GetFleetFatigueVal());
        case 3:
            return ToBoolFromBool(pFleet->GetOrder() == GetFleetOrderVal());
        case 4:
            return ToBoolInt(pFleet->GetFlag(GetFleetFlagBit()));
        }
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c72a0
int SEventReferenceData::EvalForce() const {
    int nForceId = GetForceId();
    if (nForceId >= 0 && nForceId < 0x19) {
        CForce* pForce = GetForce(nForceId);
        switch (GetForceSubOp()) {
        case 0:
            return ToBoolInt(pForce->IsValid());
        case 1:
            return CompareUint(pForce->GetMoney(), (uint32_t)GetForceMoneyVal());
        case 2: {
            int nOverlord = pForce->GetOverlord();
            if (nOverlord != 0x1A) {
                int nTarget = GetForceTargetId();
                if (nTarget >= 0 && nTarget < 0x19) {
                    return ToBoolFromBool(nOverlord == nTarget);
                } else {
                    return 1;
                }
            } else {
                return 0;
            }
        }
        case 3: {
            int nTarget = GetForceTargetId();
            if (nTarget >= 0 && nTarget < 0x19) {
                int nRelKind = GetForceRelKind();
                if (nRelKind == 1) {
                    if (pForce->GetRelation((EForce)nTarget) == 1) {
                        int nPactTarget = GetForcePactTarget();
                        int nPlayerForce = GetPlayerForceIdHelper();
                        if (nPactTarget >= 0 && nPactTarget < 0x19
                            && (nForceId == nPlayerForce || nTarget == nPlayerForce)) {
                            return ToBoolFromBool(pForce->GetPactTarget() == nPactTarget);
                        } else {
                            return 1;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return ToBoolFromBool(pForce->GetRelation((EForce)nTarget) == nRelKind);
                }
            }
            break;
        }
        case 4: {
            int nTarget = GetForceTargetId();
            if (nTarget >= 0 && nTarget < 0x19) {
                return CompareInt(pForce->GetAttitude((EForce)nTarget), GetForceAttitudeVal());
            }
            break;
        }
        case 5: {
            switch (GetForcePowerSubOp()) {
            case 0: {
                int nCulture = GetForcePowerCulture();
                if (nCulture >= 0 && nCulture < 0x15) {
                    return ToBoolFromBool(GetForceElement()->GetStrongestForce((ESeaArea)GetCulture(nCulture)->GetSeaArea()) == nForceId);
                }
                break;
            }
            case 1: {
                int nSeaArea = GetForcePowerSeaArea();
                if (nSeaArea >= 0 && nSeaArea < 7) {
                    return ToBoolFromBool(GetForceElement()->GetStrongestForce((ESeaArea)nSeaArea) == nForceId);
                }
                break;
            }
            case 2: {
                int nSeaArea = GetForcePowerSeaArea();
                if (nSeaArea >= 0 && nSeaArea < 7) {
                    return CompareInt(pForce->GetSeaPower((ESeaArea)nSeaArea), GetForcePowerVal());
                }
                break;
            }
            case 3:
                return CompareInt(pForce->GetTotalSeaPower(), GetForcePowerVal());
            }
            break;
        }
        case 6:
            return ToBoolFromBool(pForce->GetPolicy() == GetForcePolicyVal());
        case 7:
            return ToBoolFromBool(pForce->GetPolicyTarget() == GetForceTargetId());
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c78c0
int SEventReferenceData::EvalPerson() const {
    int nPersonId = GetPersonId();
    if (nPersonId >= 0 && nPersonId < 0xEB) {
        CPerson* pPerson = GetPerson(nPersonId);
        int nSubOp = GetPersonSubOp();
        switch (nSubOp) {
        case 6:
            return CompareLong(pPerson->GetHP(), GetPersonParamVal());
        case 7:
        case 8:
        case 9: {
            int nItemId = GetPersonParamVal();
            if (nItemId >= 0 && nItemId < 0xE7) {
                return ToBoolFromBool(pPerson->FindEquippedItem((EItem)nItemId) != 6);
            }
            break;
        }
        case 10: {
            int nCond = GetPersonParamVal();
            return ToBoolFromBool(pPerson->GetCondition() == nCond);
        }
        case 11: {
            int nMood = GetPersonParamVal();
            return ToBoolFromBool(pPerson->GetMood() == nMood);
        }
        case 12: {
            int nInfo = GetPersonParamVal();
            return ToBoolFromBool(pPerson->GetInfoLevel() == nInfo);
        }
        case 13:
            return CompareLong(pPerson->GetTotalLevel(), GetPersonParamVal());
        case 14:
            return CompareLong(pPerson->GetPhysicalLevel(), GetPersonParamVal());
        case 15:
            return CompareLong(pPerson->GetMentalLevel(), GetPersonParamVal());
        case 16:
            return CompareUint(pPerson->GetTotalExp(), (uint32_t)GetPersonParamVal());
        case 17:
            return CompareUint(pPerson->GetPhysicalExp(), (uint32_t)GetPersonParamVal());
        case 18:
            return CompareUint(pPerson->GetMentalExp(), (uint32_t)GetPersonParamVal());
        case 29: {
            int nForce = GetPersonParamVal();
            return ToBoolFromBool(pPerson->GetForce() == nForce);
        }
        default:
            if (nSubOp >= 0 && nSubOp < 6) {
                int nAbility = nSubOp;
                if (nAbility >= 0 && nAbility < 6) {
                    return CompareLong(pPerson->GetAbility((EAbility)nAbility), GetPersonParamVal());
                }
            } else if (nSubOp >= 0x13 && nSubOp < 0x1D) {
                int nSkill = nSubOp - 0x13;
                if (nSkill >= 0 && nSkill < 0x0A) {
                    return CompareLong(pPerson->GetSkill((ESkill)nSkill), GetPersonSkillVal());
                }
            }
            break;
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c7e10
int SEventReferenceData::EvalSupply() const {
    int nSubOp = GetSupplySubOp();
    switch (nSubOp) {
    case 0: {
        int nGoods = GetSupplyGoodsId();
        if (nGoods >= 0 && nGoods < 0x69) {
            return CompareInt(fn_1400f50a0(GetPlayerFleetHelper(), nGoods), GetSupplyVal());
        }
        break;
    }
    case 1:
    case 2: {
        int anSupply[2];
        GetPlayerFleetHelper()->GetSupplies(anSupply);
        if (nSubOp == 1) {
            return CompareInt(anSupply[0], GetSupplyVal());
        } else {
            return CompareInt(anSupply[1], GetSupplyVal());
        }
    }
    case 3:
        return CompareInt(GetPlayerFleetHelper()->GetCrew(), GetSupplyVal());
    case 4:
        return CompareInt(fn_1400f18b0(GetPlayerFleetHelper()), GetSupplyVal());
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c8000
int SEventReferenceData::EvalRandom() const {
    int nThreshold = GetRandomThreshold();
    int nRoll = GetCrtRandMod(1000);
    if (nRoll < nThreshold) {
        return 0;
    } else if (nThreshold == nRoll) {
        return 1;
    } else {
        return 2;
    }
}

// FUNCTION: DK4HD 0x1400c8090
int SEventReferenceData::EvalGuild() const {
    int nGuildId = GetGuildId();
    if (nGuildId >= 0 && nGuildId < 0x19) {
        return ToBoolInt(GetRemains(nGuildId)->IsFlag0Set());
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c8110
int SEventReferenceData::EvalScheme() const {
    int nActor = GetSchemeActorForce();
    int nTarget = GetSchemeTargetForce();
    if (nActor >= 0 && nActor < 0x19 && nTarget >= 0 && nTarget < 0x19) {
        int nKind = GetSchemeKind();
        switch (nKind) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
            return ToBoolInt((int)GetSchemeElement()->IsScheduled((ESchemeKind)nKind, (EForce)nActor, (EForce)nTarget, (EForce)0x1A, (ETown)0x62));
        case 1:
        case 7:
            return ToBoolInt((int)GetSchemeElement()->IsScheduled((ESchemeKind)nKind, (EForce)nActor, (EForce)nTarget, (EForce)GetSchemeTargetForce2(), (ETown)0x62));
        case 6:
        case 8:
        case 9:
            return ToBoolInt((int)GetSchemeElement()->IsScheduled((ESchemeKind)nKind, (EForce)nActor, (EForce)nTarget, (EForce)0x1A, (ETown)GetSchemeTown()));
        case 10:
            return ToBoolFromBool(GetSchemeElement()->GetFreeScheme((EScheme)0, (EScheme)0x18) != NULL);
        }
    }
    return 1;
}

static BOOL IsDateGreaterOrEqual(const SDate& rA, const SDate& rB);

// FUNCTION: DK4HD 0x1400c8350
int SEventReferenceData::EvalDate() const {
    int nYear = GetDateYear();
    int nMonth = GetDateMonth();
    int nDay = GetDateDay();
    int nTick = GetDateTick();
    if (nYear >= 0x63) {
        nYear = 0xFF;
    }
    if (nMonth == 0x0C) {
        nMonth = ((CPlayerPerson*)GetPlayerPersonLocal())->GetBirthMonth();
    } else if (nMonth > 0x0C) {
        nMonth = 0xFF;
    }
    if (nDay == 0x1F) {
        nDay = ((CPlayerPerson*)GetPlayerPersonLocal())->GetBirthDay();
    } else if (nDay > 0x1F) {
        nDay = 0xFF;
    }
    if (nTick >= 0x30) {
        nTick = 0xFF;
    }
    SDate sCheckDate(nYear, nMonth, nDay, nTick);
    SDate sWorldDate = GetWorldData()->GetDate();
    if (IsDateEqual(sCheckDate, sWorldDate)) {
        return 1;
    } else if (IsDateGreaterOrEqual(sWorldDate, sCheckDate)) {
        return 2;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c85a0
int SEventReferenceData::EvalTown() const {
    int nTownId = GetTownId();
    if (nTownId >= 0 && nTownId < 0x61) {
        CTown* pTown = GetTownByID(nTownId);
        switch (GetTownSubOp()) {
        case 0: {
            int nForce = GetTownShareForce();
            if (nForce >= 0 && nForce < 0x19) {
                return CompareInt(pTown->GetShare((EForce)nForce), GetTownShareVal());
            }
            break;
        }
        case 1: {
            int nGoods = GetTownFashionGoods();
            if (nGoods == 0xFF) {
                return ToBoolFromBool(pTown->GetFashionCount() < 2);
            } else if (nGoods == 0xFE) {
                return ToBoolFromBool(pTown->GetFashionCount() > 0);
            } else {
                int nItem = nGoods;
                if (nItem >= 0 && nItem < 0x69) {
                    return CompareInt(pTown->GetFashionProgress((ETradingItem)nItem), GetTownFashionVal());
                }
            }
            break;
        }
        case 2: {
            int nState = GetTownStateVal();
            if (nState >= 0 && nState < 0x0D) {
                return ToBoolFromBool(pTown->GetState() == nState);
            }
            break;
        }
        }
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400c87f0
static BOOL IsDateGreaterOrEqual(const SDate& rA, const SDate& rB) {
    if (rA.m_nYear != 0xFF && rB.m_nYear != 0xFF) {
        if (rA.m_nYear > rB.m_nYear) {
            return TRUE;
        } else if (rA.m_nYear < rB.m_nYear) {
            return FALSE;
        }
    }
    if (rA.m_nMonth != 0xFF && rB.m_nMonth != 0xFF) {
        if (rA.m_nMonth > rB.m_nMonth) {
            return TRUE;
        } else if (rA.m_nMonth < rB.m_nMonth) {
            return FALSE;
        }
    }
    if (rA.m_nDay != 0xFF && rB.m_nDay != 0xFF) {
        if (rA.m_nDay > rB.m_nDay) {
            return TRUE;
        } else if (rA.m_nDay < rB.m_nDay) {
            return FALSE;
        }
    }
    if (rA.m_nTick != 0xFF && rB.m_nTick != 0xFF) {
        if (rA.m_nTick > rB.m_nTick) {
            return TRUE;
        } else if (rA.m_nTick < rB.m_nTick) {
            return FALSE;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400c89a0
BOOL CRemains::IsFlag0Set() const {
    return (m_byFlags.Get(0) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400c8a10
int SEventReferenceData::IsCounterRelative() const {
    return (int)GetRefDwordBit(GetDword(0), 16);
}

// FUNCTION: DK4HD 0x1400c8a70
BOOL CEventSeeker::IsCounterSet(int nSlot) const {
    return m_sReserve.IsSet(nSlot);
}

// FUNCTION: DK4HD 0x1400c8ac0
BOOL CFleet::IsNotSailing() const {
    return !IsSailing() ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400c8b20
int SEventReferenceData::EvalFleetLocation(CFleet* pFleet) const {
    int nTownId = pFleet->GetTownID();
    if (nTownId != 0x62) {
        CTown* pTown = GetTownByID(nTownId);
        int nLocType = GetFleetLocType();
        switch (nLocType) {
        case 0:
            if (nTownId == GetFleetLocTown()) {
                return 1;
            }
            break;
        case 1:
            if (pTown->GetCultureID() == GetFleetLocCulture()) {
                return 1;
            }
            break;
        case 2:
            if (pTown->GetSeaArea() == GetFleetLocSeaArea()) {
                return 1;
            }
            break;
        case 3:
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400c8c60
BOOL CFleet::IsSailing() const {
    return (m_byFlags.Get(0) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400c8cd0
BOOL SEventReserve::IsSet(int nIdx) const {
    return (m_awSlot[nIdx] != 0xFFFF) ? 1 : 0;
}

// FUNCTION: DK4HD 0x1400c8d40
template <>
uint8_t TBitFlags8<SGuildFlagTag>::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x1400c8d90
template <>
int TByteField<SCultureSeaAreaTag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1400c8db0
template <>
int TByteField<SDockShipTag>::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1400c8dd0
int SEventReferenceData::GetForcePowerRaw() const {
    return (int)GetRefDwordBits(GetDword(0), 0, 12);
}
