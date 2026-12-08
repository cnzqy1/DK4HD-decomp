#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429ca58
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "MpInn.h"
#include "Base/InputManager.h"
#include "ViewManager.h"

enum EBattleResult {
    BATTLERESULT_MIN = 0,
    NUM_BATTLERESULT = 5,
};

enum EItem {
    ITEM_MIN = 0,
    NUM_ITEM = 0xE7,
};

enum EPerson {
    PERSON_MIN     = 0,
    NUM_PERSON     = 0xEB,
    INVALID_PERSON = 0xEC,
};

enum EPost { POST_MIN = 0 };
enum ECondition { CONDITION_HEALTHY = 0 };
enum EMood { MOOD_HIGH = 0 };
enum EInfoLevel { INFO_LEVEL_NONE = 0 };
enum ERequestKind { REQUEST_KIND_LETTER = 0 };
enum ERequestPerson { REQUESTPERSON_MIN = 0 };

struct SElementalMenuItem {
    const char* pszText; // +0x00
    int bVisible;         // +0x08
    int bEnabled;         // +0x0C
    int nFlags;           // +0x10
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size");

struct SMenuOption {
    SMenuOption(int nArg1, int nArg2); // 0x140111910
    int m_bDisableCancel;
    int m_nDefaultIndex;
};
static_assert(sizeof(SMenuOption) == 0x08, "SMenuOption size");

struct SMpInnByteFlag {
    uint8_t m_byFlags;

    static uint8_t BitMask(int nBit);  // 0x14015eba0
    int Get(int nBit) const;           // 0x14015eef0
};

struct SMpInnDwordFlag {
    uint32_t m_dwFlags;

    static uint32_t BitMask(int nBit); // 0x140160540
    int Get(int nBit) const;           // 0x14015fd10
    void Set(int nBit, int bFlag);     // 0x140160ac0
};

struct SMpInnByteVal8 {
    uint8_t m_byVal;
    uint8_t GetA() const; // 0x14015ed30
    int GetB() const;     // 0x14015ed70
    int GetC() const;     // 0x14015ed90
    int GetD() const;     // 0x140161060
    int GetE() const;     // 0x140161080
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};

class CWorldData {
public:
    int GetMonth() const; // 0x1402ab9e0
};

class CPlayerPerson {
public:
    BOOL IsTreasureMapFlag() const;     // 0x140135320
    void SetTreasureMapFlag(int bFlag); // 0x140153f90
};

class CPerson : public CSaveObject {
public:
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual void vfunc_50();
    virtual void vfunc_58();
    virtual int IsPlayer() const;                         // slot 12 (+0x60)

    void AddMentalExp(uint32_t dwMentalExp, BOOL bShowEffect); // 0x1401c82a0
    int GetMaxHP() const;                                 // 0x14008c810
    int GetHP() const;                                    // 0x1401c8ff0
    void SetHP(int nHP);                                  // 0x1401cb7d0
    ECondition GetCondition() const;                      // 0x1401c9890
    void SetCondition(ECondition eCondition);             // 0x1401cb9d0
    EMood GetMood() const;                                // 0x1401c93a0
    void SetMood(EMood eMood);                            // 0x1401cb8f0
    EInfoLevel GetInfoLevel() const;                      // 0x1401c9a10
    void SetInfoLevel(EInfoLevel eLevel, BOOL bOnlyUpgrade); // 0x1401cba20
};

class CForce : public CSaveObject {
public:
    ESeaArea GetHomeSeaArea() const;                      // 0x140109e40
    uint32_t GetMoney() const;                            // 0x14010a5a0
    int GetSeaPower(ESeaArea eSeaArea) const;             // 0x14010a6b0
    CPerson* GetLeader() const;                           // 0x14010a840
    void SubMoney(uint32_t ulAmount);                     // 0x1400aa8d0
};

class CBattleResult : public CSaveObject {
public:
    int GetKind() const;                                  // 0x14010a7a0
    int GetMonth() const;                                 // 0x14010aa10
    EForce GetForce() const;                              // 0x14010aca0
    void Invalidate();                                    // 0x14010ba00

    EForce GetTargetForce() const;                        // 0x14015ef50
    ETown GetTargetTown() const;                          // 0x1401600f0
    int IsWin() const;                                    // 0x140160270

    uint8_t m_byField08;       // +0x08
    SMpInnByteVal8 m_byTargetForce; // +0x09
    SMpInnByteVal8 m_byTown;  // +0x0A
    SMpInnByteFlag m_flags;         // +0x0B
};

class CForceFailure : public CSaveObject {
public:
    EForce GetForce() const;                              // 0x14010a2a0
    void Invalidate();                                    // 0x14010ba20

    int GetKind() const;                                  // 0x14015f9e0
    ETown GetTown() const;                                // 0x140160140
    ETradingItem GetTradingItem() const;                  // 0x140160190

    uint8_t m_byField08;       // +0x08
    SMpInnByteVal8 m_byKind;        // +0x09
    SMpInnByteVal8 m_byTown;        // +0x0A
    SMpInnByteVal8 m_byTradingItem;        // +0x0B
};

class CBattleResult;
class CForceFailure;

class CForceElement {
public:
    CBattleResult* GetBattleResult(int nId);                     // 0x1400bbac0
    CForceFailure* GetForceFailure(int nId);                     // 0x1400bbc10
};

class CTradingItem : public CSaveObject {
public:
};

class CItem : public CSaveObject {
public:
    int IsFlag5() const;                                  // 0x140128670
    int CanDiscover() const;                              // 0x140127260
};

class CRequest : public CSaveObject {
public:
    ERequestKind GetKind() const;                         // 0x140135170
    ETown GetTownID() const;                              // 0x1401520c0
    int GetSubID() const;                                 // 0x140151c40
    ETown GetOriginTownID() const;                        // 0x1401591f0
};

class CFleet {
public:
    void SetFatigue(int nVal);                              // 0x140160a70
    int GetFatigue() const; // 0x1400c54f0

    uint8_t m_pad00[0x71];     // +0x00..+0x70
    uint8_t m_byFatigue;         // +0x71
};

class CPlayerFleetData {
public:
    EPerson GetPostPerson(EPost ePost);                   // 0x1401de9d0
    int CollectMemberPersons(uint8_t nFlags, EPerson* paOut); // 0x1401dddb0
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();                   // 0x140084870
    CFleet* GetPlayerFleetRaw();                     // 0x14009bd40
};

class CTownScene {
public:
    int CheckHostile();                                   // 0x14026eeb0
    void RefreshView();                                   // 0x14026d030
    void PassDays(int nDays);                             // 0x14026b900
};

class CDk4Game {
public:
    int GetCurrentFacility() const;                       // 0x1400a7e40
    int GetScenario() const;                              // 0x14002ff40
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
struct SRequestPerson;
struct SExtraSpeaker;

extern CDk4Game g_Dk4Game;                                // 0x1442988f0
extern CInputManager g_DInputManager;                    // 0x1442968f0
extern CRingStringBuffer g_RingStringBuffer;              // 0x14429fac0

extern CWorldData* GetWorldData();                        // 0x1402a8d50
extern CForceElement* GetForceElement();                  // 0x1402a7c90
extern CFleetElement* GetFleetElement();                  // 0x1402a7c30
extern CPerson* GetPerson(int nId);                       // 0x14002fdc0
extern CItem* GetItem(int nItemID);                       // 0x14006fe40
extern CForce* GetForce(int nForceID);                    // 0x14008c7a0
extern CForce* GetPlayerForce();                          // 0x14008c850
extern BOOL CheckEventFlag(int nFlag);                    // 0x14009bb80
extern CPerson* GetPlayerPersonLocal();                   // 0x14009bde0
extern CTown* GetTownByID(int eTown);                     // 0x1400a8330
extern CRequest* GetRequest(int nId);                     // 0x1400bc3c0
extern CTradingItem* GetTradingItem(int nId);             // 0x1400bc510
extern int GetCrtRandMod(int nMod);                       // 0x140140ab0
extern int DeckMinInt(int a, int b);                      // 0x140094060
extern CTown* GetCurrentTown();                           // 0x14026dc80
extern ETown GetCurrentTownID();                          // 0x14026dce0
extern char* LongToString(int32_t nValue);                // 0x140246370
extern const SRequestPerson* GetRequestPerson(ERequestPerson ePerson); // 0x1401f34b0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...); // 0x140147810
extern void ShowExtraMessageId(const SExtraSpeaker* pSpeaker, int nMsgId, ...); // 0x1401478b0
extern void ShowPostMessageTable(int nPost, const int* panMsg, ...); // 0x140147a10
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...); // 0x1401487a0
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOption); // 0x1401443f0

#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())
#define DK4GAME_CUR_FACILITY() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())

static SElementalMenuItem s_aMultiStayMenu[4] = {         // 0x140688150
    { "\x82R\x93\xfa", 1, 1, 0 },
    { "\x82P\x82O\x93\xfa", 1, 1, 0 },
    { "\x82R\x82O\x93\xfa", 1, 1, 0 },
    { "\x82\xe2\x82\xdf\x82\xe9", 1, 1, 0 },
};

static int s_nMultiStayCursor = 0;                        // 0x14429ca70
static int s_nInnMenuCursor = 0;                          // 0x14429ca74

// FUNCTION: DK4HD 0x14015eba0
uint8_t SMpInnByteFlag::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x140160540
uint32_t SMpInnDwordFlag::BitMask(int nBit) {
    return (uint32_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x14015ed30
uint8_t SMpInnByteVal8::GetA() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14015ed50
uint8_t fn_14015ed50(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x14015ed70
int SMpInnByteVal8::GetB() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14015ed90
int SMpInnByteVal8::GetC() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140160a30
uint8_t fn_140160a30(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x140160a50
uint8_t fn_140160a50(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x140161060
int SMpInnByteVal8::GetD() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140161080
int SMpInnByteVal8::GetE() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14015eef0
int SMpInnByteFlag::Get(int nBit) const {
    return m_byFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14015fd10
int SMpInnDwordFlag::Get(int nBit) const {
    return m_dwFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x140160ac0
void SMpInnDwordFlag::Set(int nBit, int bFlag) {
    if (bFlag) {
        m_dwFlags |= BitMask(nBit);
    } else {
        m_dwFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x14015ef50
EForce CBattleResult::GetTargetForce() const {
    return (EForce)m_byTargetForce.GetB();
}

// FUNCTION: DK4HD 0x14015f9e0
int CForceFailure::GetKind() const {
    return m_byKind.GetC();
}

// FUNCTION: DK4HD 0x1401600f0
ETown CBattleResult::GetTargetTown() const {
    return (ETown)m_byTown.GetD();
}

// FUNCTION: DK4HD 0x140160140
ETown CForceFailure::GetTown() const {
    return (ETown)m_byTown.GetD();
}

// FUNCTION: DK4HD 0x140160190
ETradingItem CForceFailure::GetTradingItem() const {
    return (ETradingItem)m_byTradingItem.GetE();
}

// FUNCTION: DK4HD 0x140160270
int CBattleResult::IsWin() const {
    return (m_flags.Get(0) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140160a70
void CFleet::SetFatigue(int nVal) {
    m_byFatigue = reinterpret_cast<const SMpInnByteVal8*>(&nVal)->GetA();
}

// FUNCTION: DK4HD 0x14015fc90
static CFleet* GetPlayerFleetPtr() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x14015fcd0
static CPlayerFleetData* GetPlayerCrewPtr() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1401601e0
static EBattleResult& operator++(EBattleResult& e) {
    e = (EBattleResult)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140160210
static EForce& operator++(EForce& e) {
    e = (EForce)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140160240
static EItem& operator++(EItem& e) {
    e = (EItem)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14015eae0
CInn::CInn() {
}

// FUNCTION: DK4HD 0x14015eb10
CInn::~CInn() {
}

// FUNCTION: DK4HD 0x14015ebf0
static void CheckSpecialRequestHint() {
    CRequest* pReq = GetRequest(0x45);
    if (GetCrtRandMod(2) == 0 && pReq->IsValid() && reinterpret_cast<const CRequest*>(pReq)->GetKind() == 3 &&
        reinterpret_cast<const CRequest*>(pReq)->GetTownID() == GetCurrentTownID() &&
        !reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->IsTreasureMapFlag()) {
        reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapFlag(1);
        ShowExtraMessageId(reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)reinterpret_cast<const CRequest*>(pReq)->GetSubID())),
                           0xB4A, GetTownByID(pReq->GetOriginTownID())->GetName());
    }
}

// FUNCTION: DK4HD 0x14015edb0
const char* CInn::FormatResultMonth(CBattleResult* pResult, int nCurMonth) {
    int nMonth = pResult->GetMonth();
    if (nCurMonth - nMonth == 1 || nCurMonth + 12 - nMonth == 1) {
        return g_RingStringBuffer.Format("\x90\xe6\x8c\x8e");
    } else if (nCurMonth == nMonth) {
        return g_RingStringBuffer.Format("\x8d\xa1\x8c\x8e");
    } else if (nCurMonth > nMonth) {
        return g_RingStringBuffer.Format("%s\x83J\x8c\x8e\x91O", LongToString(nCurMonth - nMonth));
    }
    return g_RingStringBuffer.Format("%s\x83J\x8c\x8e\x91O", LongToString(nCurMonth + 12 - nMonth));
}

// FUNCTION: DK4HD 0x14015efa0
uint32_t CInn::ReportSeaBattleRumor(ESeaArea eSeaArea) {
    EBattleResult aeBattleResult[NUM_BATTLERESULT];
    int nCount = 0;
    for (EBattleResult eBattleResult = BATTLERESULT_MIN; eBattleResult < NUM_BATTLERESULT; ++eBattleResult) {
        CBattleResult* pResult = reinterpret_cast<CBattleResult*>(GetForceElement()->GetBattleResult(eBattleResult));
        if (pResult != NULL && pResult->IsValid() && pResult->GetKind() == 0) {
            EForce eTarget = pResult->GetTargetForce();
            if (eTarget != INVALID_FORCE) {
                CForce* pTarget = GetForce(eTarget);
                if (pTarget != NULL && pTarget->GetHomeSeaArea() == eSeaArea) {
                    aeBattleResult[nCount] = eBattleResult;
                    nCount++;
                }
            }
        }
    }

    if (nCount > 0) {
        CBattleResult* pResult = reinterpret_cast<CBattleResult*>(GetForceElement()->GetBattleResult(aeBattleResult[GetCrtRandMod(nCount)]));
        if (pResult != NULL) {
            const char* pszMonth = FormatResultMonth(pResult, GetWorldData()->GetMonth());
            CForce* pForce = GetForce(pResult->GetForce());
            CForce* pTarget = GetForce(pResult->GetTargetForce());
            CPerson* pHost = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
            ShowPersonMessageId(pHost, pResult->IsWin() ? 0x584 : 0x585, pszMonth, pForce->GetName(), pTarget->GetName());
            pResult->Invalidate();
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015f330
uint32_t CInn::ReportTownAttackRumor(ESeaArea eSeaArea) {
    EBattleResult aeBattleResult[NUM_BATTLERESULT];
    int nCount = 0;
    for (EBattleResult eBattleResult = BATTLERESULT_MIN; eBattleResult < NUM_BATTLERESULT; ++eBattleResult) {
        CBattleResult* pResult = reinterpret_cast<CBattleResult*>(GetForceElement()->GetBattleResult(eBattleResult));
        if (pResult != NULL && pResult->IsValid() && pResult->GetKind() == 1) {
            ETown eTown = pResult->GetTargetTown();
            if (eTown != INVALID_TOWN) {
                CTown* pTown = GetTownByID(eTown);
                if (pTown != NULL && pTown->GetSeaArea() == eSeaArea) {
                    aeBattleResult[nCount] = eBattleResult;
                    nCount++;
                }
            }
        }
    }

    if (nCount > 0) {
        CBattleResult* pResult = reinterpret_cast<CBattleResult*>(GetForceElement()->GetBattleResult(aeBattleResult[GetCrtRandMod(nCount)]));
        if (pResult != NULL) {
            const char* pszMonth = FormatResultMonth(pResult, GetWorldData()->GetMonth());
            CForce* pForce = GetForce(pResult->GetForce());
            CTown* pTown = GetTownByID(pResult->GetTargetTown());
            CPerson* pHost = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
            ShowPersonMessageId(pHost, pResult->IsWin() ? 0x586 : 0x587, pszMonth, pForce->GetName(), pTown->GetName());
            pResult->Invalidate();
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015f6c0
void CInn::ReportForceFailure(CForceFailure* pFailure) {
    const char* pszTown = GetTownByID(pFailure->GetTown())->GetName();
    const char* pszItem = GetTradingItem(pFailure->GetTradingItem())->GetName();
    const char* pszForce = GetForce(pFailure->GetForce())->GetName();
    CPerson* pHost = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    if (pFailure->GetKind() == 0) {
        ShowPersonMessageId(pHost, 0x576, pszTown, pszItem);
        ShowPersonMessageId(pHost, 0x577, pszForce);
    } else {
        ShowPersonMessageId(pHost, 0x578, pszTown, pszItem);
        ShowPersonMessageId(pHost, 0x579, pszForce);
    }
    pFailure->Invalidate();
}

// FUNCTION: DK4HD 0x14015f860
void CInn::CheckMorningRumor() {
    EPerson ePerson = GetPlayerCrewPtr()->GetPostPerson((EPost)2);
    if (ePerson != INVALID_PERSON) {
        CPerson* pPerson = GetPerson(ePerson);
        ESeaArea eSeaArea = GetCurrentTown()->GetSeaArea();
        CForceFailure* pFailure = reinterpret_cast<CForceFailure*>(GetForceElement()->GetForceFailure(eSeaArea));
        if (pFailure->IsValid()) {
            ReportForceFailure(pFailure);
            pPerson->AddMentalExp(30, 1);
        } else if (ReportUnknownForceRumor(eSeaArea)) {
            pPerson->AddMentalExp(100, 1);
        } else if (ReportSeaBattleRumor(eSeaArea) || ReportTownAttackRumor(eSeaArea) || ReportTownCaptureRumor(eSeaArea)) {
            pPerson->AddMentalExp(20, 1);
        }
    }
}

// FUNCTION: DK4HD 0x14015fa30
uint32_t CInn::ReportUnknownForceRumor(ESeaArea eSeaArea) {
    EForce aeForceTable[NUM_FORCE];
    int nCount = 0;
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        CForce* pForce = GetForce(eForce);
        if (pForce != NULL && pForce->IsValid() && pForce->GetSeaPower(eSeaArea) > 0) {
            CPerson* pLeader = pForce->GetLeader();
            if (pLeader != NULL && !pLeader->IsPlayer() && pLeader->GetInfoLevel() == 1) {
                aeForceTable[nCount] = eForce;
                nCount++;
            }
        }
    }

    if (nCount > 0) {
        CForce* pForce = GetForce(aeForceTable[GetCrtRandMod(nCount)]);
        pForce->GetLeader()->SetInfoLevel((EInfoLevel)2, 1);
        static const int c_anMsg[] = { 0x57A, 0x57B, 0x57C, 0x57D, 0x57E, 0x57F, 0x580, 0x581, 0x582, 0 };
        ShowPostMessageTable(2, c_anMsg, pForce->GetName());
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015fd60
uint32_t CInn::ReportTownCaptureRumor(ESeaArea eSeaArea) {
    EBattleResult aeBattleResult[NUM_BATTLERESULT];
    int nCount = 0;
    for (EBattleResult eBattleResult = BATTLERESULT_MIN; eBattleResult < NUM_BATTLERESULT; ++eBattleResult) {
        CBattleResult* pResult = reinterpret_cast<CBattleResult*>(GetForceElement()->GetBattleResult(eBattleResult));
        if (pResult != NULL && pResult->IsValid() && pResult->GetKind() == 2) {
            ETown eTown = pResult->GetTargetTown();
            if (eTown != INVALID_TOWN) {
                CTown* pTown = GetTownByID(eTown);
                if (pTown != NULL && pTown->GetSeaArea() == eSeaArea) {
                    aeBattleResult[nCount] = eBattleResult;
                    nCount++;
                }
            }
        }
    }

    if (nCount > 0) {
        CBattleResult* pResult = reinterpret_cast<CBattleResult*>(GetForceElement()->GetBattleResult(aeBattleResult[GetCrtRandMod(nCount)]));
        if (pResult != NULL) {
            const char* pszMonth = FormatResultMonth(pResult, GetWorldData()->GetMonth());
            CForce* pTarget = GetForce(pResult->GetTargetForce());
            CTown* pTown = GetTownByID(pResult->GetTargetTown());
            CPerson* pHost = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
            ShowPersonMessageId(pHost, pResult->IsWin() ? 0x584 : 0x585, pszMonth, pTown->GetName(), pTarget->GetName());
            pResult->Invalidate();
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140160e30
static uint32_t CheckTreasureRumor() {
    EItem aeItem[NUM_ITEM];
    int nCount = 0;
    for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
        CItem* pItem = GetItem((int)eItem);
        if (pItem->IsFlag5() && pItem->CanDiscover()) {
            aeItem[nCount] = eItem;
            nCount++;
        }
    }

    if (nCount > 0) {
        CItem* pItem = GetItem((int)aeItem[GetCrtRandMod(nCount)]);
        CPerson* pPerson = GetPerson((g_Dk4Game.GetScenario() == 0) ? (EPerson)0x57 : (EPerson)0x58);
        ShowPersonMessageId(pPerson, 0x589, pItem->GetName(), reinterpret_cast<const CLocator*>((const char*)pItem + 8)->GetCoordString());
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401610a0
static int SelectInnMenu(int* pnCursor) {
    SElementalMenuItem me[3] = {
        { "\x88\xea\x93\xfa\x94\x91\x82\xdc\x82\xe9", 1, 1, 0 },
        { "\x91\xb1\x82\xaf\x82\xc4\x94\x91\x82\xdc\x82\xe9", 1, 1, 0 },
        { "\x8fh\x89\xae\x82\xf0\x8fo\x82\xe9", 1, 1, 0 },
    };
    SMenuOption sMenuOption(0, 0);
    *pnCursor = ShowElementalMenu(me, 3, &sMenuOption);
    return *pnCursor;
}

// FUNCTION: DK4HD 0x1401602e0
void CInn::Enter(CTownScene* pTownScene, int* pbHeardRumor) {
    m_pTownScene = pTownScene;
    if (m_pTownScene->CheckHostile()) {
        return;
    }

    CheckSpecialRequestHint();

    ShowPersonMessageId(reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY())), 0x44);

    if (*pbHeardRumor == 0 && GetCrtRandMod(3) == 0 && CheckEventFlag(4) && CheckTreasureRumor()) {
        *pbHeardRumor = 1;
    }

    pTownScene->RefreshView();

    while (DK4GAME_IS_PLAYING()) {
        switch (SelectInnMenu(&s_nInnMenuCursor)) {
        case 0:
            StayOneDay();
            break;
        case 1:
            StayMultiDays();
            break;
        case 2:
            pTownScene->RefreshView();
            s_nInnMenuCursor = 0;
            return;
        }
    }

    pTownScene->RefreshView();
}

// FUNCTION: DK4HD 0x140160470
void CInn::StayOneDay() {
    CPerson* pHost = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    if (GetPlayerForce()->GetMoney() < 1) {
        ShowPersonMessageId(pHost, 0x583);
    } else if (ShowYesNoPersonId(pHost, 0x571)) {
        ShowPersonMessageId(pHost, 0x572);
        ExecuteStayDay(1);
    }
}

// FUNCTION: DK4HD 0x140160590
void CInn::RecoverFleetTired(int bSingleDay) {
    int nTired = reinterpret_cast<const CFleet*>(GetPlayerFleetPtr())->GetFatigue();
    if (nTired > 0) {
        int nRecover = bSingleDay ? (GetCrtRandMod(3) + 4) : (GetCrtRandMod(5) + 5);
        nRecover = DeckMinInt(nRecover, nTired);
        GetPlayerFleetPtr()->SetFatigue(nTired - nRecover);
    }
}

// FUNCTION: DK4HD 0x140160660
void CInn::RecoverCompanions(int bSingleDay) {
    EPerson aeCompanion[NUM_PERSON];
    int nCount = GetPlayerCrewPtr()->CollectMemberPersons(0x1F, aeCompanion);
    for (int i = 0; i < nCount; i++) {
        EPerson ePerson = aeCompanion[i];
        if (ePerson != INVALID_PERSON) {
            CPerson* pPerson = GetPerson(ePerson);
            int nMaxHp = pPerson->GetMaxHP();
            int nHp = pPerson->GetHP();
            if (nMaxHp != nHp) {
                int nNewHp = DeckMinInt(nHp + nMaxHp / 20, nMaxHp);
                pPerson->SetHP(nNewHp);
            }

            switch (pPerson->GetCondition()) {
            case 1:
            case 2:
                pPerson->SetCondition((ECondition)0);
                break;
            case 5:
                if (!bSingleDay || GetCrtRandMod(3) == 0) {
                    pPerson->SetCondition((ECondition)0);
                }
                break;
            case 3:
                if (GetCrtRandMod(3) == 0) {
                    pPerson->SetCondition((ECondition)2);
                }
                break;
            case 4:
                if (GetCrtRandMod(3) == 0) {
                    pPerson->SetCondition((ECondition)3);
                }
                break;
            }

            switch (pPerson->GetMood()) {
            case 5:
                pPerson->SetMood((EMood)4);
                break;
            case 3:
                if ((bSingleDay && GetCrtRandMod(2) == 0) || (!bSingleDay && GetCrtRandMod(3) > 0)) {
                    pPerson->SetMood((EMood)2);
                }
                break;
            case 4:
                if ((bSingleDay && GetCrtRandMod(2) == 0) || (!bSingleDay && GetCrtRandMod(3) > 0)) {
                    pPerson->SetMood((EMood)3);
                }
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140160b50
void CInn::ExecuteStayDay(int bSingleDay) {
    RecoverCompanions(bSingleDay);
    RecoverFleetTired(bSingleDay);
    GetPlayerForce()->SubMoney(1);
    m_pTownScene->PassDays(1);
    CheckMorningRumor();
}

// FUNCTION: DK4HD 0x140160be0
void CInn::StayMultiDays() {
    CPerson* pHost = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    int nDays = 0;
    SMenuOption sMenuOption(0, 0);
    while (DK4GAME_IS_PLAYING()) {
        ShowPersonMessageId(pHost, 0x573);
        s_nMultiStayCursor = ShowElementalMenu(s_aMultiStayMenu, 4, &sMenuOption);
        switch (s_nMultiStayCursor) {
        case 0:
            nDays = 3;
            break;
        case 1:
            nDays = 10;
            break;
        case 2:
            nDays = 30;
            break;
        case 3:
            s_nMultiStayCursor = 0;
            return;
        }

        if (GetPlayerForce()->GetMoney() >= (uint32_t)nDays) {
            if (ShowYesNoPersonId(pHost, 0x574, LongToString(nDays))) {
                ShowPersonMessageId(pHost, 0x575);
                s_nMultiStayCursor = 0;
                break;
            }
        } else {
            ShowPersonMessageId(pHost, 0x583);
        }
    }

    for (int i = 0; i < nDays; i++) {
        g_ViewManager.PumpMessage();
        if (g_DInputManager.IsKeyPressed(1, FALSE) && ShowYesNoPersonId(pHost, 0x588)) {
            break;
        }
        ExecuteStayDay(0);
    }
}
