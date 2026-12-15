#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x144298840
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "EventUpdate.h"

#include "Base/SurfaceSprite.h"
#include "Dk4Game.h"
#include "Scene.h"
#include "SceneManager.h"
#include "ScreenEffect.h"
#include "Sound.h"
#include "ViewManager.h"

enum ETown : int;
enum ECharacterType : int;
enum EPerson : int;
enum EPost : int;

class CFleet;
class CFleetElement {
public:
    class CPlayerFleetData* GetPlayerFleet(); // 0x140084870
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};
extern CFleetElement* GetFleetElement();
extern BOOL RunCoinGame();

// External singletons and helpers defined in other TUs (avoiding dk4_types.h / View.h clash)
class CDisplayManager {
public:
    CRect GetPrimaryRect();
};
extern CDisplayManager g_DisplayManager;

class CRingStringBuffer {
public:
    char* GetBuffer();
};
extern CRingStringBuffer g_RingStringBuffer;

extern CDk4Game g_Dk4Game;

struct SDispState {
    int32_t m_n0;
    int32_t m_n1;
    int32_t m_n2;
};
static_assert(sizeof(SDispState) == 0x0C, "SDispState size must be 0x0C");

struct SStillInformation {
    SStillInformation(int a, int b, int c);         // 0x1400dfc60
    SStillInformation(int a, int b, int c, int d);  // 0x1400dfbd0

    int32_t m_anData[5];
};
static_assert(sizeof(SStillInformation) == 0x14, "SStillInformation size must be 0x14");

struct SStripeState {
    int32_t m_n0;
    int32_t m_n1;
    int32_t m_n2;
    int32_t m_n3;
    int32_t m_n4;
};
static_assert(sizeof(SStripeState) == 0x14, "SStripeState size must be 0x14");

class CEventSeeker : public CEventData {
public:
    const uint8_t* GetSectionPtr(int nIdx) const;                       // 0x1400be850
    SEventReferenceData GetReferenceData(int nIdx) const;               // 0x1400be920
    SEventDataElementMessage GetMessage(int nIdx) const;                // 0x1400e2bb0
    SEventDataElementMessageTable GetMessageTable() const;              // 0x1400e2c20
    SEventUpdateData GetUpdateData(int nIdx) const;                     // 0x1400e2d30
};
static_assert(sizeof(CEventSeeker) == 0x40, "CEventSeeker size must be 0x40");

class CSaveObject {
public:
    virtual ~CSaveObject();
};
static_assert(sizeof(CSaveObject) == 0x08, "CSaveObject size must be 0x08");

class CEvent : public CSaveObject, public CEventSeeker {
public:
    void SetNextScene(const SSceneDesc& rDesc);                         // 0x1400c1160
    void SetBgColor(COLORREF cr, const SDispState* pDisp, int nFlag);   // 0x1400cae80
    void ClearBack(const SDispState* pDisp);                            // 0x1400cb170
    void ShowBackTown(int nTown, int nMapPoint, const SDispState* pDisp); // 0x1400d3d10
    void ShowBackVillage(int nVillage, const SDispState* pDisp);        // 0x1400d3770
    void ShowBackSeaArea(int nSeaArea, const SDispState* pDisp);        // 0x1400d3a40
    void ShowStill(const SStillInformation* pInfo, const SDispState* pDisp); // 0x1400d4430
    void PlayEventAnimation(int nStillId);                              // 0x1400c9bd0
    void ShowStripe(const SStripeState* pStripe);                       // 0x1400dccd0
    CSurfaceSprite* GetTownStatusSprite() const;                      // 0x1400e3a60
    void SetStopTriggerScan();                                          // 0x1400e4640

    uint8_t      m_abPad48[0x74];      // +0x48
    int32_t      m_bStopTriggerScan;   // +0xBC
    uint8_t      m_abPadC0[0x20];      // +0xC0
    CSurfaceSprite* m_pTownStatusSprite; // +0xE0
};
static_assert(sizeof(CEvent) == 0xE8, "CEvent size must be 0xE8");
static_assert(offsetof(CEvent, m_bStopTriggerScan) == 0xBC, "m_bStopTriggerScan offset");
static_assert(offsetof(CEvent, m_pTownStatusSprite) == 0xE0, "m_pTownStatusSprite offset");
extern CEvent g_Event;

struct SByteHolder {
    int GetByte() const; // 0x1400e4660
    uint8_t m_bVal;
};

class CFleet {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetLastTown() const;         // 0x1400e3880

    uint8_t     m_abPad00[0x70];
    SByteHolder m_byTown;            // +0x70
};

class CPlayerFleetData {
public:
    EPerson GetPostSpeaker(EPost ePost); // 0x1401deab0
};

class CPerson {
public:
    ECharacterType GetCharacterType() const; // 0x1401c94f0
};

// External cross-TU functions
extern int ShowMenu(CMenuData* pMenuData);                                         // 0x1401439f0
extern void ShowEventMessageByObj(SEventDataElementMessage sMsg);                  // 0x1400c4630
extern void DisplayEventMessage(int nSpeaker, int nFace, int nPos, const char* pText); // 0x1400c46d0
extern void ExpandMessageText(char* pDst, const char* pSrc, CPerson* pCtx);        // 0x140145190
extern void WaitMessageInput(const RECT& rc, int nArg2, const SIZE* pArg3);        // 0x140146e50
extern void DrawTownStatusBar(CSurfaceSprite* pSprite, ETown eTown, int n2, int n3, int n4); // 0x140269180
extern CPerson* GetPlayerPersonLocal();                                            // 0x14009bde0
extern CPerson* GetPerson(int nPersonId);                                          // 0x14002fdc0
extern CFleet* GetFleet(int nFleetId);                                             // 0x1400bbb60
extern int fn_1400f1ed0(void* pElem, int nPersonId);                               // 0x1400f1ed0
extern uint64_t fn_1400eb3b0(void* pElem, int nFleetId);                           // 0x1400eb3b0
extern int fn_1400f3390(void* pElem, int nFleetId);                                // 0x1400f3390
extern int fn_1400f3110(void* pElem);                                              // 0x1400f3110
extern void fn_1400ec6d0(void* pFleet);                                            // 0x1400ec6d0
extern void fn_1400fecc0(void* pFleet, int nVal);                                  // 0x1400fecc0
extern void fn_140101390(void* pFleet, int nTown);                                 // 0x140101390
extern void fn_140101490(void* pFleet);                                            // 0x140101490
extern ETown GetCurrentTownID();                                                   // 0x14026dce0
extern BOOL RunNimGame();                                               // 0x140182b60
extern BOOL RunAcrossGame();                                            // 0x14002c9d0
extern BOOL RunWaterGame();                                             // 0x1402a5770
extern BOOL RunCatchGame();                                             // 0x14006afe0
extern BOOL RunChurchGame();                                            // 0x140076c80
extern BOOL RunStoneWallGame();                                         // 0x140245ec0

// Local enum for character message iteration
enum ECharaMsgType {
    CHARAMSGTYPE_FIRST = 0,
    CHARAMSGTYPE_COUNT = 9,
    CHARAMSGTYPE_NONE  = 10,
};

// Forward declarations of internal helpers in this TU
static ECharaMsgType& operator++(ECharaMsgType& rType);
static void Dk4GameSetEnding(CDk4Game* pGame);
void Dk4GameSetTitle(CDk4Game* pGame);
static void EventDisplayNoop(int a, int b);
static CFleet* GetPlayerFleet();
static CPlayerFleetData* GetPlayerCrewTable();
static int ConvertCrewSlot(int nSlot);
static int GetFadeFrames(int nSpeed);

// =========================================================================
// Data
// =========================================================================
static int s_anFadeFrames[5] = { 12, 24, 64, 128, 0 };
extern const SIZE SIZE_ZERO; // 0x1405488b0

// =========================================================================
// Functions
// =========================================================================

// FUNCTION: DK4HD 0x1400dfce0
CMenuData::CMenuData(const SMenuOption* pUnk)
    : m_pOption(pUnk) {
}

// FUNCTION: DK4HD 0x1400dfd20
CScriptMenuData::CScriptMenuData(const SEventScript& rScript)
    : CMenuData(0)
    , m_sScript(rScript) {
}

// FUNCTION: DK4HD 0x1400dfda0
SEventDataElementMessage::SEventDataElementMessage(const SEventDataElementMessage& rOther)
    : SMemorySeeker(rOther) {
}

// FUNCTION: DK4HD 0x1400dfe00
SEventDataElementMessage::SEventDataElementMessage(const uint8_t* pData)
    : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400dfe60
SEventDataElementMessageTable::SEventDataElementMessageTable(const uint8_t* pData)
    : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400dfec0
SEventUpdateData::SEventUpdateData(const uint8_t* pData)
    : SMemorySeeker(pData) {
}

// FUNCTION: DK4HD 0x1400dff20
SScriptResult::SScriptResult(EScriptJump eJump)
    : m_eAction(SCRIPTACTION_JUMP)
    , m_nParam(eJump) {
}

// FUNCTION: DK4HD 0x1400dff60
SScriptResult::SScriptResult(EScriptBranch eBranch)
    : m_eAction(SCRIPTACTION_BRANCH)
    , m_nParam(eBranch) {
}

// FUNCTION: DK4HD 0x1400dffa0
SScriptResult::SScriptResult(EScriptAction eAction)
    : m_eAction(eAction) {
}

// FUNCTION: DK4HD 0x1400dffd0
static ECharaMsgType& operator++(ECharaMsgType& rType) {
    rType = (ECharaMsgType)(rType + 1);
    return rType;
}

// FUNCTION: DK4HD 0x1400e0000
SScriptResult SEventScript::ExecControl(int* pnStep, int nBranchResult) const {
    BOOL bSkip = TRUE;
    switch (GetOpSub()) {
    case 0:
        *pnStep += 2;
        if (IsJumpBranch()) {
            return SScriptResult((EScriptJump)GetJumpTarget());
        } else {
            return SScriptResult(SCRIPTACTION_END);
        }
    case 1:
        goto L_Skip;
    case 2:
        bSkip = (nBranchResult == 0);
        goto L_Skip;
    case 3:
        bSkip = (nBranchResult == 1);
        goto L_Skip;
    case 4:
        bSkip = (nBranchResult == 2);
    L_Skip:
        *pnStep += 2;
        if (bSkip) {
            *pnStep += GetSkipOffset();
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    case 5:
        g_ViewManager.Sleep(GetWaitTime() * 100);
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    return SScriptResult(SCRIPTACTION_NEXT);
}

// FUNCTION: DK4HD 0x1400e0250
SScriptResult SEventScript::ExecMenu(int* pnStep) const {
    int nCount = 0;
    switch (GetOpSub()) {
    case 0:
        WaitMessageInput(g_DisplayManager.GetPrimaryRect(), 0, NULL);
        return SScriptResult(SCRIPTACTION_NEXT);
    case 2:
        nCount = 3;
        goto L_Menu;
    case 1:
        nCount = 2;
    L_Menu:
        *pnStep += nCount * sizeof(uint16_t);
        *pnStep += (int)((nCount == 2) ? GetMenuEntryVal(1) : GetMenuEntryVal(2));
        {
            const char* pText = (const char*)(m_pData + *pnStep);
            while (*pText) {
                ++pText;
                ++(*pnStep);
            }
            ++(*pnStep);
            *pnStep = AlignEven(*pnStep);

            CScriptMenuData sMenuData(*this);
            int nSel = ShowMenu(&sMenuData);
            if (nSel >= 0 && nSel < 3) {
                return SScriptResult((EScriptBranch)nSel);
            } else {
                return SScriptResult(SCRIPTACTION_END);
            }
        }
    }
    return SScriptResult(SCRIPTACTION_NEXT);
}

// FUNCTION: DK4HD 0x1400e0560
SScriptResult SEventScript::ExecCheck(int* pnStep) const {
    switch (GetOpSub()) {
    case 0: {
        *pnStep += 2;
        BOOL bResult = TRUE;
        int nRefId = GetCheckRefId();
        if (nRefId == 0xFFFF) {
            *pnStep = (int)(*pnStep + sizeof(uint32_t));
            SEventReferenceData sRefData(GetInlineCheckData());
            bResult = sRefData.Evaluate();
        } else {
            SEventReferenceData sRefData = g_Event.GetReferenceData(nRefId);
            bResult = sRefData.Evaluate();
        }
        *pnStep = AlignEven(*pnStep);
        return SScriptResult((EScriptBranch)bResult);
    }
    case 1: {
        *pnStep += 2;
        int nEventId = GetEventId();
        BOOL bExec = ToBoolInt(g_Event.IsEventExecuted(nEventId));
        return SScriptResult((EScriptBranch)bExec);
    }
    }
    return SScriptResult(SCRIPTACTION_NEXT);
}

// FUNCTION: DK4HD 0x1400e07c0
SScriptResult SEventScript::ExecDisplay(int* pnStep) const {
    switch (GetOpSub()) {
    case 0: {
        *pnStep += 4;
        int nMsgId = GetMessageId();
        if (nMsgId == 0xFFFF) {
            const uint8_t* pText = GetInlineMessageText();
            DisplayEventMessage(GetInlineMessageSpeaker(), GetInlineMessageFace(), GetInlineMessagePos(), (const char*)pText);
            const char* pCur = (const char*)pText;
            while (*pCur) {
                ++pCur;
                ++(*pnStep);
            }
            ++(*pnStep);
            *pnStep = AlignEven(*pnStep);
        } else {
            SEventDataElementMessage sElementMessage = g_Event.GetMessage(nMsgId);
            ShowEventMessageByObj(sElementMessage);
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 1: {
        *pnStep = (int)(*pnStep + sizeof(uint16_t) * 11);
        ECharaMsgType eMaxType = CHARAMSGTYPE_NONE;
        uint32_t dwMaxOff = 0;
        for (ECharaMsgType eType = CHARAMSGTYPE_FIRST; eType < CHARAMSGTYPE_COUNT; ++eType) {
            if (!IsCharaMsgEntryRef(eType)) {
                uint32_t dwOff = GetCharaMsgEntryVal(eType);
                if (dwMaxOff <= dwOff) {
                    dwMaxOff = dwOff;
                    eMaxType = eType;
                }
            }
        }
        if (eMaxType != CHARAMSGTYPE_NONE) {
            *pnStep += (int)dwMaxOff;
            const char* pCur = GetCharaMsgText(eMaxType);
            while (*pCur) {
                ++pCur;
                ++(*pnStep);
            }
            ++(*pnStep);
            *pnStep = AlignEven(*pnStep);
        }
        int nSlot = GetCharaMsgSlot();
        int nCrewSlot = ConvertCrewSlot(nSlot);
        int nPersonId = ((CPlayerFleetData*)GetPlayerCrewTable())->GetPostSpeaker((EPost)nCrewSlot);
        if (nPersonId >= 0 && nPersonId < 0xEB) {
            int nCharaType = GetPerson(nPersonId)->GetCharacterType();
            DisplayEventMessage(nPersonId, 0, GetCharaMsgPos(), GetCharaMsgText(nCharaType));
            return SScriptResult(SCRIPTACTION_NEXT);
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 2:
        EventDisplayNoop(GetUnkDisplayArg1(), GetUnkDisplayArg2());
        return SScriptResult(SCRIPTACTION_NEXT);
    case 3:
        if (IsFadeIn()) {
            g_ScreenEffect.FadeIn(TRUE, GetFadeFrames(GetFadeSpeed()), 0);
        } else {
            g_ScreenEffect.FadeOut(TRUE, GetFadeFrames(GetFadeSpeed()));
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    case 4:
        if (IsFadeIn()) {
            g_ScreenEffect.FadeIn(FALSE, GetFadeFrames(GetFadeSpeed()), 0);
        } else {
            g_ScreenEffect.FadeOut(FALSE, GetFadeFrames(GetFadeSpeed()));
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    case 5: {
        *pnStep += 4;
        COLORREF cr = RGB(GetBgColorR(), GetBgColorG(), GetBgColorB());
        SDispState sDispState;
        sDispState.m_n0 = GetBgDisp0();
        sDispState.m_n1 = GetBgDisp1();
        sDispState.m_n2 = GetBgDisp2();
        g_Event.SetBgColor(cr, &sDispState, GetBgFlag());
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 6: {
        *pnStep += 2;
        SDispState sDispState;
        sDispState.m_n0 = GetBackDisp0();
        sDispState.m_n1 = GetBackDisp1();
        sDispState.m_n2 = GetBackDisp2();
        switch (GetBackKind()) {
        case 0:
            g_Event.ShowBackTown(GetBackTownId(), GetBackMapPointId(), &sDispState);
            break;
        case 1:
            g_Event.ShowBackVillage(GetBackVillageId(), &sDispState);
            break;
        case 2:
            g_Event.ShowBackSeaArea(GetBackSeaAreaId(), &sDispState);
            break;
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 7: {
        SDispState sDispState;
        sDispState.m_n0 = GetClearDisp0();
        sDispState.m_n1 = GetClearDisp1();
        sDispState.m_n2 = GetClearDisp2();
        g_Event.ClearBack(&sDispState);
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 8: {
        BOOL bTypeA = IsStillTypeA();
        *pnStep += 2;
        if (!bTypeA) {
            *pnStep += 4;
        }
        SDispState sDispState;
        sDispState.m_n0 = GetStillDisp0();
        sDispState.m_n1 = GetStillDisp1();
        sDispState.m_n2 = GetStillDisp2();
        if (bTypeA) {
            SStillInformation cStillInformation(GetStillParam1(), GetStillParam0(), GetStillParamA());
            g_Event.ShowStill(&cStillInformation, &sDispState);
        } else {
            SStillInformation cStillInformation(GetStillParam1(), GetStillParam0(), GetStillParam2(), GetStillParam3());
            g_Event.ShowStill(&cStillInformation, &sDispState);
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 9:
        g_Event.PlayEventAnimation(GetRemoveStillId());
        return SScriptResult(SCRIPTACTION_NEXT);
    case 10: {
        *pnStep += 4;
        SStripeState sStripeState;
        sStripeState.m_n0 = GetStripe0();
        sStripeState.m_n1 = GetStripe1();
        sStripeState.m_n2 = GetStripe2();
        sStripeState.m_n3 = GetStripe3();
        sStripeState.m_n4 = GetStripe4();
        g_Event.ShowStripe(&sStripeState);
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 11: {
        CSurfaceSprite* pView = g_Event.GetTownStatusSprite();
        if (pView) {
            switch (GetTownInfoOp()) {
            case 0:
                pView->SetVisible(TRUE);
            case 1:
                DrawTownStatusBar(pView, GetCurrentTownID(), 0, 1, 0);
                break;
            case 2:
                pView->SetVisible(FALSE);
                break;
            }
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    }
    return SScriptResult(SCRIPTACTION_NEXT);
}

// FUNCTION: DK4HD 0x1400e1710
SScriptResult SEventScript::ExecSound(int* pnStep) const {
    switch (GetOpSub()) {
    case 0:
        g_Sound.StopBgm(GetBgmStopFade());
        return SScriptResult(SCRIPTACTION_NEXT);
    case 1: {
        int nBgmId = GetBgmId();
        if (nBgmId == 0xFF) {
            GetDk4Game()->RestoreBgm();
        } else {
            g_Sound.PlayBgm(nBgmId + 2, 1, 1, 0.0f);
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 2: {
        int nSeId = GetSeStopId();
        int nFade = 0;
        if (IsEnvWave(nSeId)) {
            g_Sound.IsSePlaying(nSeId);
        }
        g_Sound.StopSe(nSeId, nFade);
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 3: {
        int nSeId = GetSePlayId();
        int nType = 2;
        if (IsEnvWave(nSeId)) {
            g_Sound.StopBgm(0);
            nType = 1;
        }
        g_Sound.PlaySe(nSeId, nType, 1, 0.0f);
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 4:
    case 5:
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    return SScriptResult(SCRIPTACTION_NEXT);
}

// FUNCTION: DK4HD 0x1400e19b0
SScriptResult SEventScript::ExecGame(int* pnStep) const {
    switch (GetOpSub()) {
    case 0:
        return SScriptResult(SCRIPTACTION_NEXT);
    case 1: {
        BOOL bWin = TRUE;
        switch (GetMinigameKind()) {
        case 0: bWin = RunCoinGame(); break;
        case 1: bWin = RunNimGame(); break;
        case 2: bWin = RunAcrossGame(); break;
        case 3: bWin = RunWaterGame(); break;
        case 4: bWin = RunCatchGame(); break;
        case 5: bWin = RunChurchGame(); break;
        case 6: bWin = RunStoneWallGame(); break;
        }
        return SScriptResult((EScriptBranch)ToBoolInt(bWin));
    }
    case 2: {
        int nTown = GetPlayerFleet()->GetTownID();
        if (nTown == INVALID_SCENETOWN) {
            nTown = GetPlayerFleet()->GetLastTown();
        }
        ESceneMapPoint eMapPoint = IsTownMapPointSpecified()
            ? (ESceneMapPoint)GetTownMapPoint()
            : SCENEMAPPOINT_STREET;
        g_Event.SetNextScene(SSceneDesc((ESceneTown)nTown, eMapPoint));
        if (!IsTownMapPointSpecified()) {
            g_Event.SetStopTriggerScan();
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 3: {
        *pnStep += 2;
        int nTownParam = GetMoveTownId();
        int nTown = INVALID_SCENETOWN;
        if (nTownParam >= 0 && nTownParam < 0x61) {
            nTown = nTownParam;
        } else if (nTownParam == 0xFF) {
            nTown = GetPlayerFleet()->GetLastTown();
        }
        if (nTown >= 0 && nTown < 0x61) {
            int nPersonId = GetMovePersonId();
            if (nPersonId >= 0 && nPersonId < 0xEB) {
                int nFleetId = fn_1400f1ed0(GetFleetElement(), nPersonId);
                if (nFleetId != SCENEFLEET_INVALID) {
                    fn_140101390(GetFleet(nFleetId), nTown);
                }
            }
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 4: {
        int nPersonId = GetMovePersonId();
        if (nPersonId >= 0 && nPersonId < 0xEB) {
            int nFleetId = fn_1400f1ed0(GetFleetElement(), nPersonId);
            if (nFleetId != SCENEFLEET_INVALID) {
                fn_1400ec6d0(GetFleet(nFleetId));
                fn_140101490(GetFleet(nFleetId));
                if ((int)fn_1400eb3b0(GetFleetElement(), nFleetId)) {
                    int nSeaArea = fn_1400f3390(GetFleetElement(), nFleetId);
                    if (nSeaArea != 5 && nSeaArea == fn_1400f3110(GetFleetElement())) {
                        g_Event.SetNextScene((ESceneFleet)nFleetId);
                    }
                }
            }
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    case 5:
        switch (GetGameEndMode()) {
        case 0:
            Dk4GameSetEnding(&g_Dk4Game);
            break;
        case 1:
            g_Dk4Game.SetEndMode(1);
            break;
        default:
            Dk4GameSetTitle(&g_Dk4Game);
            break;
        }
        return SScriptResult(SCRIPTACTION_END);
    case 6: {
        int nParam = GetSpecialFleetParam();
        if (nParam >= 0 && nParam < 6) {
            fn_1400fecc0(GetFleet(0x3E), nParam);
            fn_140101490(GetFleet(0x3E));
            if ((int)fn_1400eb3b0(GetFleetElement(), 0x3E)) {
                int nSeaArea = fn_1400f3390(GetFleetElement(), 0x3E);
                if (nSeaArea != 5 && nSeaArea == fn_1400f3110(GetFleetElement())) {
                    g_Event.SetNextScene((ESceneFleet)0x3E);
                }
            }
        }
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    }
    return SScriptResult(SCRIPTACTION_NEXT);
}

// FUNCTION: DK4HD 0x1400e20f0
SScriptResult SEventScript::ExecUpdate(int* pnStep) const {
    switch (GetOpSub()) {
    case 0: {
        *pnStep += 2;
        int nRefId = GetUpdateRefId();
        BOOL bResult = TRUE;
        if (nRefId == 0xFFFF) {
            *pnStep = (int)(*pnStep + sizeof(uint32_t));
            SEventUpdateData sUpdateData(GetInlineUpdateData());
            bResult = sUpdateData.Execute();
        } else {
            SEventUpdateData sRefData = g_Event.GetUpdateData(nRefId);
            bResult = sRefData.Execute();
        }
        *pnStep = AlignEven(*pnStep);
        return SScriptResult(SCRIPTACTION_NEXT);
    }
    }
    return SScriptResult(SCRIPTACTION_NEXT);
}

// FUNCTION: DK4HD 0x1400e22b0
SScriptResult SEventScript::Execute(int* pnStep, int nBranchResult) const {
    *pnStep = 2;
    switch (GetOpGroup()) {
    case 0: return ExecControl(pnStep, nBranchResult);
    case 1: return ExecMenu(pnStep);
    case 2: return ExecDisplay(pnStep);
    case 3: return ExecSound(pnStep);
    case 4: return ExecCheck(pnStep);
    case 5: return ExecUpdate(pnStep);
    case 6: return ExecGame(pnStep);
    }
    return SScriptResult(SCRIPTACTION_NEXT);
}

// FUNCTION: DK4HD 0x1400e2480
static void Dk4GameSetEnding(CDk4Game* pGame) {
    pGame->m_eState = 4;
}

// FUNCTION: DK4HD 0x1400e24a0
static void EventDisplayNoop(int a, int b) {
}

// FUNCTION: DK4HD 0x1400e24b0
int SEventScript::GetStillParamA() const {
    return GetWordBits(GetWord(1), 11, 14);
}

// FUNCTION: DK4HD 0x1400e2510
int SEventScript::GetBgColorB() const {
    return GetWordBits(GetWord(1), 0, 7);
}

// FUNCTION: DK4HD 0x1400e2570
int SEventScript::GetBgColorG() const {
    return GetWordBits(GetWord(1), 8, 15);
}

// FUNCTION: DK4HD 0x1400e25d0
int SEventScript::GetBgDisp0() const {
    return GetWordBits(GetWord(2), 12, 15);
}

// FUNCTION: DK4HD 0x1400e2630
int SEventScript::GetBgDisp1() const {
    return GetWordBits(GetWord(2), 10, 11);
}

// FUNCTION: DK4HD 0x1400e2690
int SEventScript::GetBgColorR() const {
    return GetWordBits(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e26f0
int SEventScript::GetBgDisp2() const {
    return GetWordBits(GetWord(2), 8, 9);
}

// FUNCTION: DK4HD 0x1400e2750
int SEventScript::GetBackVillageId() const {
    return GetWordBits(GetWord(1), 0, 9);
}

// FUNCTION: DK4HD 0x1400e27b0
int SEventScript::GetBackDisp0() const {
    return GetWordBits(GetWord(0), 4, 7);
}

// FUNCTION: DK4HD 0x1400e2810
int SEventScript::GetBackDisp1() const {
    return GetWordBits(GetWord(0), 2, 3);
}

// FUNCTION: DK4HD 0x1400e2870
int SEventScript::GetBackSeaAreaId() const {
    return GetWordBits(GetWord(1), 0, 9);
}

// FUNCTION: DK4HD 0x1400e28d0
int SEventScript::GetBackTownId() const {
    return GetWordBits(GetWord(1), 0, 9);
}

// FUNCTION: DK4HD 0x1400e2930
int SEventScript::GetBackMapPointId() const {
    return GetWordBits(GetWord(1), 10, 13);
}

// FUNCTION: DK4HD 0x1400e2990
int SEventScript::GetBackDisp2() const {
    return GetWordBits(GetWord(0), 0, 1);
}

// FUNCTION: DK4HD 0x1400e29f0
int SEventScript::GetBgmStopFade() const {
    return GetWordBits(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e2a50
uint32_t GetWordBit(const uint32_t& rVal, int nBit) {
    return (rVal >> nBit) & 1;
}

// FUNCTION: DK4HD 0x1400e2ab0
uint32_t GetWordBits(const uint32_t& rVal, int nStart, int nEnd) {
    return (rVal >> nStart) & ((1 << (nEnd - nStart + 1)) - 1);
}

// FUNCTION: DK4HD 0x1400e2b30
size_t SEventUpdateData::GetUnitSize() const {
    return 4;
}

// FUNCTION: DK4HD 0x1400e2b40
int CScriptMenuData::GetCancelIndex() {
    return -1;
}

// FUNCTION: DK4HD 0x1400e2b50
int SEventScript::GetWaitTime() const {
    return GetWordBits(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e2bb0
SEventDataElementMessage CEventSeeker::GetMessage(int nIdx) const {
    return GetMessageTable().GetElement(nIdx);
}

// FUNCTION: DK4HD 0x1400e2c20
SEventDataElementMessageTable CEventSeeker::GetMessageTable() const {
    return SEventDataElementMessageTable(GetSectionPtr(1));
}

// FUNCTION: DK4HD 0x1400e2c80
int SEventScript::GetMessageId() const {
    return GetWord(1);
}

// FUNCTION: DK4HD 0x1400e2cc0
int CScriptMenuData::GetCount() {
    return (m_sScript.GetOpSub() == 1) ? 2 : 3;
}

// FUNCTION: DK4HD 0x1400e2d30
SEventUpdateData CEventSeeker::GetUpdateData(int nIdx) const {
    return SEventUpdateData(GetSectionPtr(3) + nIdx * sizeof(uint32_t));
}

// FUNCTION: DK4HD 0x1400e2da0
int SEventScript::GetMoveTownId() const {
    return GetWordBits(GetWord(1), 0, 7);
}

// FUNCTION: DK4HD 0x1400e2e00
int SEventScript::GetRemoveStillId() const {
    return GetWordBits(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e2e60
int SEventScript::GetStripe0() const {
    return GetWordBits(GetWord(2), 0, 9);
}

// FUNCTION: DK4HD 0x1400e2ec0
int SEventScript::GetBackKind() const {
    return GetWordBits(GetWord(1), 14, 15);
}

// FUNCTION: DK4HD 0x1400e2f20
int SEventScript::GetCheckRefId() const {
    return GetWord(1);
}

// FUNCTION: DK4HD 0x1400e2f60
int SEventScript::GetUpdateRefId() const {
    return GetWord(1);
}

// FUNCTION: DK4HD 0x1400e2fa0
int SEventScript::GetGameEndMode() const {
    return GetWordBits(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e3000
int SEventScript::GetInlineMessagePos() const {
    return GetWordBits(GetWord(2), 4, 5);
}

// FUNCTION: DK4HD 0x1400e3060
int SEventScript::GetInlineMessageSpeaker() const {
    return GetWordBits(GetWord(2), 8, 15);
}

// FUNCTION: DK4HD 0x1400e30c0
int SEventScript::GetInlineMessageFace() const {
    return GetWordBits(GetWord(2), 6, 7);
}

// FUNCTION: DK4HD 0x1400e3120
const uint8_t* SEventScript::GetInlineCheckData() const {
    return m_pData + 4;
}

// FUNCTION: DK4HD 0x1400e3140
int SEventScript::GetCharaMsgPos() const {
    return GetWordBits(GetWord(11), 6, 7);
}

// FUNCTION: DK4HD 0x1400e31a0
int SEventScript::GetCharaMsgSlot() const {
    return GetWordBits(GetWord(11), 8, 15);
}

// FUNCTION: DK4HD 0x1400e3200
const uint8_t* SEventScript::GetInlineUpdateData() const {
    return m_pData + 4;
}

// FUNCTION: DK4HD 0x1400e3220
int SEventScript::GetJumpTarget() const {
    return GetWordBits(GetWord(1), 0, 14);
}

// FUNCTION: DK4HD 0x1400e3280
const uint8_t* SEventScript::GetInlineMessageText() const {
    return m_pData + 6;
}

// FUNCTION: DK4HD 0x1400e32a0
int SEventScript::GetClearDisp0() const {
    return GetWordBits(GetWord(0), 4, 7);
}

// FUNCTION: DK4HD 0x1400e3300
int SEventScript::GetClearDisp2() const {
    return GetWordBits(GetWord(0), 0, 1);
}

// FUNCTION: DK4HD 0x1400e3360
int SEventScript::GetStillDisp0() const {
    return GetWordBits(GetWord(0), 4, 7);
}

// FUNCTION: DK4HD 0x1400e33c0
int SEventScript::GetClearDisp1() const {
    return GetWordBits(GetWord(0), 2, 3);
}

// FUNCTION: DK4HD 0x1400e3420
int SEventScript::GetStillDisp1() const {
    return GetWordBits(GetWord(0), 2, 3);
}

// FUNCTION: DK4HD 0x1400e3480
int SEventScript::GetStillParam2() const {
    return GetWord(2);
}

// FUNCTION: DK4HD 0x1400e34c0
int SEventScript::GetStillParam3() const {
    return GetWord(3);
}

// FUNCTION: DK4HD 0x1400e3500
int SEventScript::GetStillDisp2() const {
    return GetWordBits(GetWord(0), 0, 1);
}

// FUNCTION: DK4HD 0x1400e3560
int SEventScript::GetStillParam0() const {
    return GetWordBits(GetWord(1), 0, 7);
}

// FUNCTION: DK4HD 0x1400e35c0
int SEventScript::GetStillParam1() const {
    return GetWordBits(GetWord(1), 8, 9);
}

// FUNCTION: DK4HD 0x1400e3620
int SEventScript::GetEventId() const {
    return GetWord(1);
}

// FUNCTION: DK4HD 0x1400e3660
int SEventScript::GetTownMapPoint() const {
    return GetWordBits(GetWord(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400e36c0
const char* SEventScript::GetMenuInlineText(int nIdx) const {
    int nCount = (GetOpSub() == 1) ? 2 : 3;
    return (const char*)(m_pData + 2 + nCount * sizeof(uint16_t)) + GetMenuEntryVal(nIdx);
}

// FUNCTION: DK4HD 0x1400e3770
uint32_t SEventScript::GetMenuEntryVal(int nIdx) const {
    return GetWord(nIdx + 1);
}

// FUNCTION: DK4HD 0x1400e37c0
BOOL SEventScript::IsMenuEntryRef(int nIdx) const {
    return GetWordBit(GetWord(0), 7 - nIdx) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1400e3840
int SEventScript::GetSkipOffset() const {
    return GetWord(1);
}

// FUNCTION: DK4HD 0x1400e3880
int CFleet::GetLastTown() const {
    return m_byTown.GetByte();
}

// FUNCTION: DK4HD 0x1400e38d0
int SEventScript::GetOpGroup() const {
    return GetWordBits(GetWord(0), 13, 15);
}

// FUNCTION: DK4HD 0x1400e3930
SEventDataElementMessage SEventDataElementMessageTable::GetElement(int nIdx) const {
    return SEventDataElementMessage(m_pData + GetElementOffset(nIdx));
}

// FUNCTION: DK4HD 0x1400e39a0
int SEventScript::GetMinigameKind() const {
    return GetWordBits(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e3a00
int SEventScript::GetOpSub() const {
    return GetWordBits(GetWord(0), 8, 12);
}

// FUNCTION: DK4HD 0x1400e3a60
CSurfaceSprite* CEvent::GetTownStatusSprite() const {
    return m_pTownStatusSprite;
}

// FUNCTION: DK4HD 0x1400e3a80
int SEventScript::GetTownInfoOp() const {
    return GetWordBits(GetWord(0), 0, 1);
}

// FUNCTION: DK4HD 0x1400e3ae0
int SEventScript::GetUnkDisplayArg1() const {
    return GetWordBits(GetWord(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400e3b40
uint32_t SEventDataElementMessageTable::GetElementOffset(int nIdx) const {
    return GetDword(nIdx);
}

// FUNCTION: DK4HD 0x1400e3b90
int SEventScript::GetFadeSpeed() const {
    return GetWordBits(GetWord(0), 0, 2);
}

// FUNCTION: DK4HD 0x1400e3bf0
int SEventScript::GetStripe3() const {
    return GetWordBits(GetWord(0), 4, 5);
}

// FUNCTION: DK4HD 0x1400e3c50
int SEventScript::GetBgmId() const {
    return GetWordBits(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e3cb0
int SEventScript::GetSePlayId() const {
    return GetWordBits(GetWord(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400e3d10
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1400e3d50
static CPlayerFleetData* GetPlayerCrewTable() {
    return (CPlayerFleetData*)GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1400e3d90
static int ConvertCrewSlot(int nSlot) {
    if (nSlot < 0x10) {
        return nSlot;
    }
    return 0x11;
}

// FUNCTION: DK4HD 0x1400e3db0
int SEventScript::GetMovePersonId() const {
    return GetWordBits(GetWord(0), 0, 7);
}

// FUNCTION: DK4HD 0x1400e3e10
int SEventScript::GetSpecialFleetParam() const {
    return GetWordBits(GetWord(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400e3e70
int SEventScript::GetSeStopId() const {
    return GetWordBits(GetWord(0), 0, 6);
}

// FUNCTION: DK4HD 0x1400e3ed0
int SEventScript::GetStripe2() const {
    return GetWordBits(GetWord(0), 3, 3);
}

// FUNCTION: DK4HD 0x1400e3f30
int SEventScript::GetStripe1() const {
    return GetWordBits(GetWord(0), 6, 7);
}

// FUNCTION: DK4HD 0x1400e3f90
static int GetFadeFrames(int nSpeed) {
    if (nSpeed >= 0 && nSpeed < 5) {
        return s_anFadeFrames[nSpeed];
    }
    return 0x18;
}

// FUNCTION: DK4HD 0x1400e3fd0
const char* CScriptMenuData::GetText(int nIdx) {
    char* pBuf = g_RingStringBuffer.GetBuffer();
    if (!m_sScript.IsMenuEntryRef(nIdx)) {
        ExpandMessageText(pBuf, m_sScript.GetMenuInlineText(nIdx), GetPlayerPersonLocal());
    } else {
        int nMsgId = m_sScript.GetMenuEntryVal(nIdx);
        SEventDataElementMessage sElementMessage = g_Event.GetMessage(nMsgId);
        ExpandMessageText(pBuf, sElementMessage.GetText(), GetPlayerPersonLocal());
    }
    return pBuf;
}

// FUNCTION: DK4HD 0x1400e4130
const char* SEventScript::GetCharaMsgText(int nType) const {
    uint32_t dwVal = GetCharaMsgEntryVal(nType);
    if (!IsCharaMsgEntryRef(nType)) {
        return (const char*)(m_pData + 0x18 + dwVal);
    } else {
        SEventDataElementMessage sElementData = g_Event.GetMessage(dwVal);
        return sElementData.GetText();
    }
}

// FUNCTION: DK4HD 0x1400e4200
uint32_t SEventScript::GetCharaMsgEntryVal(int nType) const {
    return GetWord(nType + 2);
}

// FUNCTION: DK4HD 0x1400e4250
BOOL SEventScript::IsCharaMsgEntryRef(int nType) const {
    return GetWordBit(GetWord(1), 15 - nType) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1400e42e0
int SEventScript::GetStripe4() const {
    return GetWordBits(GetWord(1), 0, 8);
}

// FUNCTION: DK4HD 0x1400e4340
int SEventScript::GetBgFlag() const {
    return GetWordBit(GetWord(2), 7);
}

// FUNCTION: DK4HD 0x1400e43a0
inline BOOL CMenuData::IsCenterText() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400e43b0
int SEventScript::IsJumpBranch() const {
    return GetWordBit(GetWord(1), 15);
}

// FUNCTION: DK4HD 0x1400e4410
inline BOOL CMenuData::UseSubButton() {
    return 0;
}

// FUNCTION: DK4HD 0x1400e4420
int SEventScript::IsStillTypeA() const {
    return GetWordBit(GetWord(1), 15);
}

// FUNCTION: DK4HD 0x1400e4480
int SEventScript::IsTownMapPointSpecified() const {
    return GetWordBit(GetWord(0), 7);
}

// FUNCTION: DK4HD 0x1400e44e0
inline BOOL CMenuData::HasDimBackground() {
    return 0;
}

// FUNCTION: DK4HD 0x1400e44f0
int SEventScript::GetUnkDisplayArg2() const {
    return GetWordBit(GetWord(0), 7);
}

// FUNCTION: DK4HD 0x1400e4550
int SEventScript::IsFadeIn() const {
    return GetWordBit(GetWord(0), 7);
}

// FUNCTION: DK4HD 0x1400e45b0
inline BOOL CMenuData::IsVisible(int nIdx) {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400e45d0
inline BOOL CMenuData::IsEnabled(int nIdx) {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400e45f0
inline SIZE CMenuData::GetMinButtonSize() {
    return SIZE_ZERO;
}

// FUNCTION: DK4HD 0x1400e4620
void Dk4GameSetTitle(CDk4Game* pGame) {
    pGame->m_eState = 0;
}

// FUNCTION: DK4HD 0x1400e4640
void CEvent::SetStopTriggerScan() {
    m_bStopTriggerScan = TRUE;
}

// FUNCTION: DK4HD 0x1400e4660
int SByteHolder::GetByte() const {
    return m_bVal;
}

// FUNCTION: DK4HD 0x1400e4680
int AlignEven(int nVal) {
    return ((nVal + 1) / 2) * 2;
}
