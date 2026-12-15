#pragma once

#include "View.h"
#include "CombatScreen.h"
#include "Base/DisplayManager.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CPerson;

struct SCombatCrewResult {
    int m_nWinCount;         // +0x00
    int m_nLoseCount;        // +0x04
    int m_nCapturePersonId;  // +0x08
};
static_assert(sizeof(SCombatCrewResult) == 0x0C, "SCombatCrewResult size");

struct SDeckBoutState {
    int m_nFrame;            // +0x00
    int m_nRound;            // +0x04
    int m_nOutcome;          // +0x08
};
static_assert(sizeof(SDeckBoutState) == 0x0C, "SDeckBoutState size");

class CCombatCrewSylphid : public CSylphid {
public:
    CCombatCrewSylphid();    // 0x14007f460
    virtual void Update();   // 0x140084380
    virtual ~CCombatCrewSylphid(); // 0x14007f750

    void ShowMessage(int nDuration, const char* pszMsg, CPerson* pSpeaker, const RECT& rcTarget, int nDir); // 0x140084ac0
    void Hide();             // 0x140085650
    BOOL IsRegistered() { return m_bRegistered; } // 0x140084bb0

    int m_nTick;             // +0x18
    int m_nDuration;         // +0x1C
};
static_assert(sizeof(CCombatCrewSylphid) == 0x20, "CCombatCrewSylphid size");

class CWinMarkerSprite : public CSurfaceSprite {
public:
    CWinMarkerSprite();      // 0x14007f4d0
    virtual ~CWinMarkerSprite(); // 0x14007f7a0
    virtual void Update();   // 0x140084420

    BOOL Create(int nType, const POINT& ptStart, const POINT& ptEnd); // 0x1400829b0

    POINT m_ptStart;         // +0x98
    POINT m_ptEnd;           // +0xA0
    int m_nFrame;            // +0xA8
    int m_nPadAC;            // +0xAC
};
static_assert(sizeof(CWinMarkerSprite) == 0x108, "CWinMarkerSprite size");
static_assert(offsetof(CWinMarkerSprite, m_ptStart) == 0x98, "CWinMarkerSprite::m_ptStart");
static_assert(offsetof(CWinMarkerSprite, m_ptEnd) == 0xA0, "CWinMarkerSprite::m_ptEnd");
static_assert(offsetof(CWinMarkerSprite, m_nFrame) == 0xA8, "CWinMarkerSprite::m_nFrame");

class CCombatCrew : public CView {
public:
    CCombatCrew();           // 0x14007ef00
    virtual ~CCombatCrew();  // 0x14007f610
    virtual void Release();  // 0x140082ba0

    void AddMorale(BOOL bPlayer, int nDelta); // 0x14007fb20
    void ShowResult();       // 0x140080640
    void ShowCapture();      // 0x140080df0
    int JudgeBout(int nIdx); // 0x1400816b0
    BOOL CreateCommon(int nEnemyPersonId, BOOL bBoxMode); // 0x140081be0
    void SpawnWinMarker(BOOL bPlayerWin, const POINT& ptStart); // 0x1400850f0

    POINT m_aPos[7];                      // +0x80
    SIZE m_aSize[7];                      // +0xB8
    CPerson* m_pEnemyLeader;              // +0xF0
    int m_nLeaderIdx;                     // +0xF8
    int m_nEnemyPower;                    // +0xFC
    int m_nCrewCount;                     // +0x100
    int m_anPersonId[20];                 // +0x104
    int m_nPad154;                        // +0x154
    CCharacterManager m_cCharaMgr;        // +0x158
    int m_nPlayerMorale;                  // +0x3F8
    int m_nEnemyMorale;                   // +0x3FC
    CCombatCrewScreen* m_pScreen;         // +0x400
    int m_nMarkerCount;                   // +0x408
    int m_nPad40C;                        // +0x40C
    CWinMarkerSprite* m_apMarkers[20];    // +0x410
    SCombatCrewResult m_Result;           // +0x4B0
    int m_nPad4BC;                        // +0x4BC
    CCombatCrewSylphid* m_pSylphid;       // +0x4C0
};
static_assert(sizeof(CCombatCrew) == 0x4C8, "CCombatCrew size");
static_assert(offsetof(CCombatCrew, m_aPos) == 0x80, "CCombatCrew::m_aPos");
static_assert(offsetof(CCombatCrew, m_aSize) == 0xB8, "CCombatCrew::m_aSize");
static_assert(offsetof(CCombatCrew, m_pEnemyLeader) == 0xF0, "CCombatCrew::m_pEnemyLeader");
static_assert(offsetof(CCombatCrew, m_cCharaMgr) == 0x158, "CCombatCrew::m_cCharaMgr");
static_assert(offsetof(CCombatCrew, m_pScreen) == 0x400, "CCombatCrew::m_pScreen");
static_assert(offsetof(CCombatCrew, m_apMarkers) == 0x410, "CCombatCrew::m_apMarkers");
static_assert(offsetof(CCombatCrew, m_Result) == 0x4B0, "CCombatCrew::m_Result");
static_assert(offsetof(CCombatCrew, m_pSylphid) == 0x4C0, "CCombatCrew::m_pSylphid");

class CCombatCrewBox : public CCombatCrew {
public:
    CCombatCrewBox();        // 0x14007f2d0
    virtual ~CCombatCrewBox(); // 0x14007f690
    virtual void Release();  // 0x140082ed0

    void PlaySpecialEffect(int nIdx, BOOL bPlayer); // 0x140080410
    SCombatCrewResult Run(int nEnemyPersonId);      // 0x140081800
    BOOL Create(int nEnemyPersonId);                // 0x140081d70
    void BattleLoop();                              // 0x1400833d0
    void UpdateMoraleAndStreak(int nOutcome);       // 0x1400839b0
    void TriggerSpecialOrSpeech(int nIdx);          // 0x140083b10

    int m_bStreakPlayer;          // +0x4C8
    int m_nStreakCount;           // +0x4CC
    int m_nLastOutcome;           // +0x4D0
    int m_nPad4D4;                // +0x4D4
    CCharacter* m_pCurPlayer;     // +0x4D8
    CCharacter* m_pCurEnemy;      // +0x4E0
    int m_nPad4E8[2];             // +0x4E8
};
static_assert(sizeof(CCombatCrewBox) == 0x4F0, "CCombatCrewBox size");
static_assert(offsetof(CCombatCrewBox, m_bStreakPlayer) == 0x4C8, "CCombatCrewBox::m_bStreakPlayer");
static_assert(offsetof(CCombatCrewBox, m_pCurPlayer) == 0x4D8, "CCombatCrewBox::m_pCurPlayer");
static_assert(offsetof(CCombatCrewBox, m_pCurEnemy) == 0x4E0, "CCombatCrewBox::m_pCurEnemy");

class CCombatCrewDeck : public CCombatCrew {
public:
    CCombatCrewDeck();       // 0x14007f390
    virtual ~CCombatCrewDeck(); // 0x14007f6f0
    virtual void Release();  // 0x140082f10

    void StepFrame(BOOL bAllowFast);     // 0x14007fbe0
    void AdvanceApproach();              // 0x14007fe40
    SCombatCrewResult Run(int nEnemyPersonId); // 0x1400818d0
    BOOL Create(int nEnemyPersonId);     // 0x140082270
    void ResolveBout(int nIdx);          // 0x140082f50
    void BattleLoop();                   // 0x1400837c0
    BOOL IsAllFinished();                // 0x140084bd0
    void InitBoutState();                // 0x140084dc0
    void StartBattle();                  // 0x1400854b0

    CCharacter* m_apPlayerChara[20];     // +0x4C8
    CCharacter* m_apEnemyChara[20];      // +0x568
    SDeckBoutState m_aBoutState[20];     // +0x608
};
static_assert(sizeof(CCombatCrewDeck) == 0x6F8, "CCombatCrewDeck size");
static_assert(offsetof(CCombatCrewDeck, m_apPlayerChara) == 0x4C8, "CCombatCrewDeck::m_apPlayerChara");
static_assert(offsetof(CCombatCrewDeck, m_apEnemyChara) == 0x568, "CCombatCrewDeck::m_apEnemyChara");
static_assert(offsetof(CCombatCrewDeck, m_aBoutState) == 0x608, "CCombatCrewDeck::m_aBoutState");

SCombatCrewResult RunCombatCrewBox(int nEnemyPersonId);  // 0x1400819a0
SCombatCrewResult RunCombatCrewDeck(int nEnemyPersonId); // 0x140081ac0

#pragma warning(pop)
