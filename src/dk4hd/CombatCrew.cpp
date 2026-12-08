#include "Base/UiLayout.h"

#include "CombatCrew.h"
#include "ViewManager.h"
#include "Base/Balloon.h"
#include "Base/Config.h"
#include "Base/InputManager.h"

#pragma warning(disable: 4250) // inherits via dominance

// --- External helpers & globals ---
class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
    char* GetBuffer();                        // 0x1402462e0
};

class CSelectSurfaceSprite : public CSurfaceSprite {
public:
    CSelectSurfaceSprite();                   // 0x140205dd0
    virtual ~CSelectSurfaceSprite();
    virtual void Release();
    virtual void Update();

    BOOL Create(const RECT& rc, int nPriority); // 0x140206790

    uint8_t m_pad98[0x10];
};
static_assert(sizeof(CSelectSurfaceSprite) == 0x100, "CSelectSurfaceSprite size");

// FUNCTION: DK4HD 0x140084d10
inline BOOL CMesBalloon::IsShowing() {
    return IsDrawable();
}

class CScreenEffect {
public:
    uint8_t m_pad00[0x70];
    CMesBalloon m_MesBalloon; // +0x70

    // FUNCTION: DK4HD 0x140084810
    CMesBalloon* GetMesBalloon() {
        return &m_MesBalloon;
    }
};

class CDk4Game {
public:
    uint8_t m_pad00[0x88];
    int m_eState;

    // FUNCTION: DK4HD 0x140084cb0
    BOOL IsPlaying() const {
        return m_eState == 1;
    }
};

// FUNCTION: DK4HD 0x140084c90
inline BOOL CDInputManager::IsLButtonDown() const {
    return m_bLButton;
}

enum EPerson;
enum ESkill;
enum EShipCabin {
    SHIP_CABIN_START = 4,
    NUM_SHIPCABIN = 0x1F,
};

class CPerson {
public:
    BOOL CanCommandSubFleet() const;        // 0x1401c8640
    int GetHP() const;                      // 0x1401c8ff0
    EPerson GetID() const;                  // 0x1401c9010
    int GetTotalLevel() const;              // 0x1401c92a0
    int GetSkill(ESkill nSkill) const;      // 0x1401c9fd0
};

extern const char* GetEnemyDisplayName(CPerson* pPerson); // 0x14008c720

class CPlayerFleetData {
public:
    EPerson GetCabinPerson(EShipCabin eCabin); // 0x1401dd7a0
};

class CFleet {
public:
};

class CFleetElement {
public:
    uint8_t m_pad00[0x3600];
    CPlayerFleetData m_PlayerData;

    // FUNCTION: DK4HD 0x140084870
    CPlayerFleetData* GetPlayerFleet() {
        return &m_PlayerData;
    }
};

class CDk4Game;
class CScreenEffect;

extern CConfig g_Config;                    // 0x144296780
extern CInputManager g_DInputManager;      // 0x1442968f0
extern CDk4Game g_Dk4Game;                  // 0x1442988f0
extern CScreenEffect g_ScreenEffect;        // 0x14429f040
extern CSound g_Sound;                      // 0x14429f990
extern CRingStringBuffer g_RingStringBuffer;// 0x14429fac0
extern CViewManager g_ViewManager;          // 0x1442a9650

#define g_RingStrBuf g_RingStringBuffer

extern const int g_anMsgSingleCounter1[];          // 0x14055fde8
extern const int g_anMsgSingleCounter2[];          // 0x14055fe10
extern const int g_anCrewMsgCapture[];      // 0x14055fe38
extern const int g_anCrewMsgStreak[];       // 0x14055fe60
extern const int g_anCrewMsgSpecial[];      // 0x14055fe88

extern CPerson* GetPerson(int nPersonId);                           // 0x14002fdc0
extern CFleetElement* GetFleetElement();                            // 0x1402a7c30
extern int GetCrtRandMod(int nMax);                                 // 0x140140ab0
extern char* LongToString(int nValue);                              // 0x140246370
extern void ExpandMessageText(char* pszDst, const char* pszSrc, CPerson* pSpeaker); // 0x140145190
extern const char* GetMessageText(int nMsgId);                      // 0x140146410
extern int SelectPersonMessageId(CPerson* pPerson, const int* panMsgTable); // 0x140146460
extern int ScaleInt(int nVal, BOOL bScale);                         // 0x140035190
extern POINT ScalePoint(POINT pt, BOOL bScale);                     // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                        // 0x14002f050
extern SIZE MakeSize(int cx, int cy);                               // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);                 // 0x140036210
extern RECT MakeRectSize(const POINT& pos, const POINT& size);      // 0x1400308a0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor); // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern void WaitTrigger();                                          // 0x14029ffb0

#define GetRandom GetCrtRandMod
#define MakePoint(x, y) (*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize((x), (y)))))
#define MakeRectSizeS(pt, sz) MakeRectSize((pt), *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))
#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define AnimeSprite_NextFrame(p) ((p)->ForceNextFrame())

// FUNCTION: DK4HD 0x14007eeb0
template <typename T>
inline T Clamp(T nMin, T nVal, T nMax) {
    if (nVal <= nMin) {
        return nMin;
    }
    if (nMax <= nVal) {
        return nMax;
    }
    return nVal;
}

// FUNCTION: DK4HD 0x1400847e0
inline CMesBalloon* GetMesBalloon() {
    return g_ScreenEffect.GetMesBalloon();
}

// FUNCTION: DK4HD 0x140084830
static CPlayerFleetData* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140084a90
static EShipCabin& operator++(EShipCabin& rVal) {
    rVal = static_cast<EShipCabin>(static_cast<int>(rVal) + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140084570
static POINT GetBoxPos(int nIndex) {
    return ScalePoint(MakePoint((nIndex % 5) * 0xD2 + 0xD1, (nIndex / 5) * 0x62 + 0x1E5), TRUE);
}

// FUNCTION: DK4HD 0x1400846f0
static int GetEnemyRank(int nEnemyPersonId) {
    switch (nEnemyPersonId) {
    case 39:
    case 42:
    case 45:
        return 0;
    case 1:
    case 4:
    case 5:
    case 19:
    case 48:
    case 52:
        return 1;
    case 3:
    case 30:
    case 44:
    case 54:
    case 55:
        return 2;
    case 46:
    case 47:
    case 50:
    case 51:
    case 53:
        return 3;
    default:
        return 4;
    }
}

// FUNCTION: DK4HD 0x140084610
static int CalcEnemyBonusPower(int nEnemyPersonId) {
    int nRank = GetEnemyRank(nEnemyPersonId);
    int anBonus[5] = { 50, 40, 30, 20, 10 };
    return GetPerson(nEnemyPersonId)->GetTotalLevel() * anBonus[nRank] / 100;
}

// FUNCTION: DK4HD 0x1400848d0
static POINT CalcWinMarkerStartPos(CCharacter* pChara1, CCharacter* pChara2) {
    POINT pos1 = pChara1->GetPos();
    POINT pos2 = pChara2->GetPos();
    int nMinX = (pos1.x < pos2.x) ? pos1.x : pos2.x;
    int nMaxX = (pos1.x > pos2.x) ? pos1.x : pos2.x;
    int nX = (nMaxX + (nMinX + static_cast<int>(112.0f * (1.0f * g_Config.m_nScreenWidth / 1920.0f)) - nMaxX) / 2)
        - static_cast<int>(48.0f * (1.0f * g_Config.m_nScreenWidth / 1920.0f)) / 2;
    return MakePoint(nX, pos1.y);
}

// FUNCTION: DK4HD 0x140084f00
static int CollectCrewPersons(int* panPersons) {
    int nCount = 0;
    CPlayerFleetData* pFleet = GetPlayerFleet();
    for (EShipCabin eShipCabin = SHIP_CABIN_START; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        int nPersonId = static_cast<int>(pFleet->GetCabinPerson(eShipCabin));
        if (nPersonId != 0xEC && GetPerson(nPersonId)->CanCommandSubFleet()) {
            panPersons[nCount] = nPersonId;
            if (++nCount >= 20) {
                break;
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140084ff0
static void CompactPersonArray(int* panPersons) {
    for (int i = 0; i < 19; ++i) {
        if (panPersons[i] == 0xEC) {
            BOOL bFound = FALSE;
            for (int j = i + 1; j < 20; ++j) {
                if (panPersons[j] != 0xEC) {
                    panPersons[i] = panPersons[j];
                    panPersons[j] = 0xEC;
                    bFound = TRUE;
                    break;
                }
            }
            if (!bFound) {
                break;
            }
        }
    }
}

// --- Constructors & Destructors ---

// FUNCTION: DK4HD 0x14007ef00
CCombatCrew::CCombatCrew()
    : m_aPos{
        { 0x1AE, 0x200 },
        { 0x0BD, 0x0FC },
        { 0x0F1, 0x0FC },
        { 0x0BD, 0x12C },
        { 0x396, 0x0FC },
        { 0x3CA, 0x0FC },
        { 0x396, 0x12C }
    }
    , m_aSize{
        { 0x25A, 0x0AC },
        { 0x030, 0x030 },
        { 0x030, 0x030 },
        { 0x030, 0x030 },
        { 0x030, 0x030 },
        { 0x030, 0x030 },
        { 0x030, 0x030 }
    }
    , m_pEnemyLeader(NULL)
    , m_nEnemyPower(0)
    , m_nCrewCount(0)
    , m_nPlayerMorale(100)
    , m_nEnemyMorale(100)
    , m_pScreen(NULL)
    , m_nMarkerCount(0)
    , m_pSylphid(NULL) {
    for (int i = 0; i < 20; ++i) {
        m_anPersonId[i] = 0xEC;
        m_apMarkers[i] = NULL;
    }
    m_Result.m_nWinCount = 0;
    m_Result.m_nLoseCount = 0;
    m_Result.m_nCapturePersonId = 0xEC;
}

// FUNCTION: DK4HD 0x14007f2d0
CCombatCrewBox::CCombatCrewBox() {
    m_pCurPlayer = NULL;
    m_pCurEnemy = NULL;
    m_nStreakCount = 0;
    m_nLastOutcome = 2;
}

// FUNCTION: DK4HD 0x14007f390
CCombatCrewDeck::CCombatCrewDeck() {
    for (int i = 0; i < 20; ++i) {
        m_apPlayerChara[i] = NULL;
        m_apEnemyChara[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x14007f460
CCombatCrewSylphid::CCombatCrewSylphid()
    : m_nTick(0)
    , m_nDuration(0) {
}

// FUNCTION: DK4HD 0x14007f4d0
CWinMarkerSprite::CWinMarkerSprite()
    : m_nFrame(0) {
}

// FUNCTION: DK4HD 0x14007f610
CCombatCrew::~CCombatCrew() {
}

// FUNCTION: DK4HD 0x14007f690
CCombatCrewBox::~CCombatCrewBox() {
}

// FUNCTION: DK4HD 0x14007f6f0
CCombatCrewDeck::~CCombatCrewDeck() {
}

// FUNCTION: DK4HD 0x14007f750
CCombatCrewSylphid::~CCombatCrewSylphid() {
}

// FUNCTION: DK4HD 0x14007f7a0
CWinMarkerSprite::~CWinMarkerSprite() {
}

// --- CCombatCrew methods ---

// FUNCTION: DK4HD 0x14007fb20
void CCombatCrew::AddMorale(BOOL bPlayer, int nDelta) {
    if (bPlayer) {
        m_nPlayerMorale = Clamp(50, m_nPlayerMorale + nDelta, 200);
    } else {
        m_nEnemyMorale = Clamp(50, m_nEnemyMorale + nDelta, 200);
    }
}

// FUNCTION: DK4HD 0x140080640
void CCombatCrew::ShowResult() {
    if (m_Result.m_nWinCount == m_nCrewCount) {
        g_Sound.PlaySe(7, 2, 1, 0.0f);
        POINT pos = ScalePoint(m_aPos[0], TRUE);
        ShowCombatStartBanner(pos, 0x191);
    } else {
        SIZE size = ScaleSize(m_aSize[0], TRUE);
        POINT posResult = ScalePoint(m_aPos[0], TRUE);
        POINT pos = posResult;
        pos.y = -size.cy;

        CSurfaceSprite* pSprite = new CSurfaceSprite();
        pSprite->Create(reinterpret_cast<const CSize*>(&size));
        pSprite->Attach(MakeRectSizeS(pos, size), 0xD7, NULL);
        CSurface_FillRectColor(pSprite, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(pSprite, &POS_ZERO, -1);

        const char* pszText = g_RingStrBuf.Format(
            "%s\x8f\x9f%s\x94\x73",
            LongToString(m_Result.m_nWinCount),
            LongToString(m_Result.m_nLoseCount));

        {
            CSurfaceTextArea cWriter(pSprite);
            cWriter.SetFontSize(reinterpret_cast<const CSize*>(&(const SIZE&)ScaleSize((SIZE{ 0x14, 0x28 }), TRUE)));
            cWriter.DrawTextCenter(pszText, FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
        }

        int i;
        POINT posEnd = posResult;
        for (i = 0; i <= 15; ++i) {
            pSprite->SetPos(LerpPoint(pos, posEnd, i, 15));
            g_ViewManager.PumpMessage();
        }
        for (i = 0; i <= 15; ++i) {
            g_ViewManager.PumpMessage();
        }
        pos = posEnd;
        posEnd.y = g_Config.m_nScreenHeight;
        for (i = 0; i <= 15; ++i) {
            pSprite->SetPos(LerpPoint(pos, posEnd, i, 15));
            g_ViewManager.PumpMessage();
        }

        if (pSprite != NULL) {
            pSprite->Release();
            pSprite->Detach();
            delete pSprite;
            pSprite = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x140080df0
void CCombatCrew::ShowCapture() {
    if (m_Result.m_nCapturePersonId == 0xEC) {
        return;
    }

    CPerson* pCaptor = GetPerson(m_Result.m_nCapturePersonId);
    if (pCaptor->GetHP() <= 30 || m_pEnemyLeader->GetHP() <= 30) {
        m_Result.m_nCapturePersonId = 0xEC;
        return;
    }

    const char* pszText = g_RingStrBuf.Format(
        GetMessageText(SelectPersonMessageId(pCaptor, g_anCrewMsgCapture)),
        GetEnemyDisplayName(m_pEnemyLeader));

    POINT pos = GetBoxPos(m_nLeaderIdx);
    SIZE size = ScaleSize((SIZE{ 0xD2, 0x62 }), TRUE);
    CSelectSurfaceSprite* pSelect = new CSelectSurfaceSprite();
    pSelect->Create(MakeRectSizeS(pos, size), 0xD4);

    CCharacter* pOldEnemy = m_cCharaMgr.GetCharacterByIndex(m_nCrewCount + m_nLeaderIdx);
    POINT posChara = pOldEnemy->GetPos();

    CCharacter* pLeaderChara = new CCharacter();
    pLeaderChara->Create(PersonIDToCharaID(m_pEnemyLeader->GetID()), 0xD4);
    pLeaderChara->SetFlip(1);
    pLeaderChara->ShowAt(posChara + ScalePoint(MakePoint(-16, 4), TRUE));

    int i;
    for (i = 0; i <= 7; ++i) {
        pLeaderChara->SetVisible((i % 4 >= 2) ? TRUE : FALSE);
        g_ViewManager.PumpMessage();
    }
    for (i = 0; i <= 7; ++i) {
        pLeaderChara->SetVisible(i % 2);
        g_ViewManager.PumpMessage();
    }
    pOldEnemy->SetPriority(0xD7);
    for (i = 0; i <= 7; ++i) {
        pOldEnemy->SetVisible(i % 2);
        g_ViewManager.PumpMessage();
    }
    for (i = 0; i <= 7; ++i) {
        pOldEnemy->SetVisible((i % 4 >= 2) ? TRUE : FALSE);
        g_ViewManager.PumpMessage();
    }
    pOldEnemy->SetVisible(FALSE);

    GetMesBalloon()->Show(pszText, MakeRectSizeS(pos, size), 2, 0, NULL, -4);
    for (i = 0; i <= 30; ++i) {
        g_ViewManager.PumpMessage();
    }
    WaitTrigger();
    GetMesBalloon()->Hide();

    if (pLeaderChara != NULL) {
        pLeaderChara->Destroy();
        delete pLeaderChara;
        pLeaderChara = NULL;
    }
    if (pSelect != NULL) {
        pSelect->Release();
        delete pSelect;
        pSelect = NULL;
    }
}

// FUNCTION: DK4HD 0x1400816b0
int CCombatCrew::JudgeBout(int nIdx) {
    CPerson* pPerson = GetPerson(m_anPersonId[nIdx]);
    int nPlayerPower = pPerson->GetSkill(static_cast<ESkill>(5)) * m_nPlayerMorale / 100;
    int nEnemyPower = m_nEnemyPower * m_nEnemyMorale / 100;
    if (m_nLeaderIdx != nIdx) {
        nEnemyPower = (nEnemyPower * 8) / 10;
    }
    if (static_cast<unsigned int>(Abs(nPlayerPower - nEnemyPower)) > static_cast<unsigned int>(GetRandom(70))) {
        return (nPlayerPower > nEnemyPower) ? 0 : 1;
    }
    return 2;
}

// FUNCTION: DK4HD 0x140081be0
BOOL CCombatCrew::CreateCommon(int nEnemyPersonId, BOOL bBoxMode) {
    m_pEnemyLeader = GetPerson(nEnemyPersonId);
    CView::Create(-1, NULL);

    m_pScreen = new CCombatCrewScreen();
    m_pScreen->Create(nEnemyPersonId, bBoxMode);
    m_cCharaMgr.Create(m_nCrewCount * 2);
    m_pSylphid = new CCombatCrewSylphid();
    return TRUE;
}

// FUNCTION: DK4HD 0x140082ba0
void CCombatCrew::Release() {
    if (m_pSylphid != NULL) {
        m_pSylphid->Hide();
        delete m_pSylphid;
        m_pSylphid = NULL;
    }
    for (int i = 0; i < 20; ++i) {
        if (m_apMarkers[i] != NULL) {
            m_apMarkers[i]->Release();
            m_apMarkers[i]->Detach();
            delete m_apMarkers[i];
            m_apMarkers[i] = NULL;
        }
    }
    m_cCharaMgr.Destroy();
    if (m_pScreen != NULL) {
        m_pScreen->Release();
        delete m_pScreen;
        m_pScreen = NULL;
    }
    CView::Release();
}

// FUNCTION: DK4HD 0x1400850f0
void CCombatCrew::SpawnWinMarker(BOOL bPlayerWin, const POINT& ptStart) {
    int nCount = bPlayerWin ? m_Result.m_nWinCount : m_Result.m_nLoseCount;
    int nBase = bPlayerWin ? 4 : 1;
    POINT posFirst = ScalePoint(m_aPos[nBase], TRUE);
    POINT dist = ScalePoint(MakePoint(m_aPos[nBase + 1].x - m_aPos[nBase].x, m_aPos[nBase + 2].y - m_aPos[nBase].y), TRUE);
    POINT end = posFirst + MakePoint(dist.x * (nCount % 7), dist.y * (nCount / 7));
    int nType = bPlayerWin ? 0 : 1;
    m_apMarkers[m_nMarkerCount] = new CWinMarkerSprite();
    m_apMarkers[m_nMarkerCount]->Create(nType, ptStart, end);
    ++m_nMarkerCount;
}

// --- CCombatCrewBox methods ---

// FUNCTION: DK4HD 0x140080410
void CCombatCrewBox::PlaySpecialEffect(int nIdx, BOOL bPlayer) {
    g_Sound.PlaySe(0x4C, 2, 1, 0.0f);
    POINT pos = GetBoxPos(nIdx);
    pos.x += ScaleInt((bPlayer ? 0x5E : 4) - 0x48, TRUE);
    pos.y += ScaleInt(-31, TRUE);

    CEffectAnimeSprite* pEffect = new CEffectAnimeSprite();
    pEffect->Create(0, pos, 0xD3);
    pEffect->Play();
    if (pEffect != NULL) {
        pEffect->Destroy();
        delete pEffect;
        pEffect = NULL;
    }
}

// FUNCTION: DK4HD 0x140081800
SCombatCrewResult CCombatCrewBox::Run(int nEnemyPersonId) {
    if (Create(nEnemyPersonId)) {
        Open();
        BattleLoop();
        ShowResult();
        ShowCapture();
        Close();
    }
    Release();
    return m_Result;
}

// FUNCTION: DK4HD 0x140081d70
BOOL CCombatCrewBox::Create(int nEnemyPersonId) {
    int i;
    if (!g_Dk4Game.IsPlaying()) {
        return FALSE;
    }

    int aePerson[20];
    m_nCrewCount = CollectCrewPersons(aePerson);
    if (m_nCrewCount < 4) {
        return FALSE;
    }

    CreateCommon(nEnemyPersonId, TRUE);

    for (i = 0; i < m_nCrewCount; ++i) {
        int nPick = GetRandom(m_nCrewCount - i);
        m_anPersonId[i] = aePerson[nPick];
        aePerson[nPick] = 0xEC;
        CompactPersonArray(aePerson);
    }

    for (i = 0; i < m_nCrewCount; ++i) {
        POINT pos = GetBoxPos(i) + ScalePoint(MakePoint(0, -8), TRUE);
        CCharacter* pChara = NULL;

        pChara = m_cCharaMgr.CreateAt(i, PersonIDToCharaID(m_anPersonId[i]), 0xD4);
        pChara->ShowAt(pos + ScalePoint(MakePoint(0x46, 1), TRUE));
        pChara->SetAction(0x13);
        pChara->Pause();

        pChara = m_cCharaMgr.CreateAt(m_nCrewCount + i, 0x32, 0xD4);
        pChara->ShowAt(pos + ScalePoint(MakePoint(0x1C, 1), TRUE));
        pChara->SetFlip(1);
        pChara->SetAction(0x13);
        pChara->Pause();
    }

    m_nLeaderIdx = GetRandom(m_nCrewCount);
    m_nEnemyPower = m_pEnemyLeader->GetSkill(static_cast<ESkill>(5)) + CalcEnemyBonusPower(nEnemyPersonId);
    return TRUE;
}

// FUNCTION: DK4HD 0x140082ed0
void CCombatCrewBox::Release() {
    CCombatCrew::Release();
}

// FUNCTION: DK4HD 0x1400833d0
void CCombatCrewBox::BattleLoop() {
    int nIdx = 0;
    while (g_Dk4Game.IsPlaying()) {
        m_pCurPlayer = m_cCharaMgr.GetCharacterByIndex(nIdx);
        m_pCurEnemy = m_cCharaMgr.GetCharacterByIndex(m_nCrewCount + nIdx);

        TriggerSpecialOrSpeech(nIdx);

        m_pCurPlayer->Resume();
        m_pCurEnemy->Resume();

        int nOutcome = JudgeBout(nIdx);
        switch (nOutcome) {
        case 0:
            m_pCurPlayer->StopAtFrame(8);
            m_pCurEnemy->SetAction(0x16);
            SpawnWinMarker(TRUE, CalcWinMarkerStartPos(m_pCurPlayer, m_pCurEnemy));
            ++m_Result.m_nWinCount;
            if (m_nLeaderIdx == nIdx) {
                m_Result.m_nCapturePersonId = m_anPersonId[nIdx];
            }
            break;
        case 1:
            m_pCurPlayer->SetAction(0x16);
            m_pCurEnemy->StopAtFrame(8);
            SpawnWinMarker(FALSE, CalcWinMarkerStartPos(m_pCurPlayer, m_pCurEnemy));
            ++m_Result.m_nLoseCount;
            break;
        case 2:
            m_pCurPlayer->StopAtFrame(0);
            m_pCurEnemy->StopAtFrame(0);
            break;
        }

        UpdateMoraleAndStreak(nOutcome);

        int i;
        for (i = 0; i < 24; ++i) {
            g_ViewManager.PumpMessage();
        }

        g_Sound.PlaySe((nOutcome == 2) ? 3 : 0x19, 2, 1, 0.0f);

        for (; i < 33; ++i) {
            g_ViewManager.PumpMessage();
        }

        if (m_pSylphid->IsRegistered()) {
            m_pSylphid->Hide();
        }

        if (++nIdx >= m_nCrewCount) {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400839b0
void CCombatCrewBox::UpdateMoraleAndStreak(int nOutcome) {
    if (nOutcome != 2) {
        if (nOutcome != m_nLastOutcome) {
            m_nStreakCount = 0;
        }
        ++m_nStreakCount;
        switch (nOutcome) {
        case 0:
            AddMorale(TRUE, 5);
            AddMorale(FALSE, -5);
            m_bStreakPlayer = TRUE;
            break;
        case 1:
            AddMorale(TRUE, -5);
            AddMorale(FALSE, 5);
            m_bStreakPlayer = FALSE;
            break;
        }
    } else {
        m_nStreakCount = 0;
    }
    m_nLastOutcome = nOutcome;
}

// FUNCTION: DK4HD 0x140083b10
void CCombatCrewBox::TriggerSpecialOrSpeech(int nIdx) {
    POINT pos = GetBoxPos(nIdx);
    RECT rcBox;
    SIZE size = ScaleSize((SIZE{ 0x40, 0x60 }), TRUE);
    POINT apos[2] = {
        ScalePoint(POINT{ 0x1C, 8 }, TRUE),
        ScalePoint(POINT{ 0x6E, 8 }, TRUE)
    };
    BOOL bPlayer = (GetRandom(2) == 0) ? TRUE : FALSE;

    if ((m_nStreakCount / 3) != 0 && GetRandom(2) == 0) {
        bPlayer = (m_bStreakPlayer == 0) ? TRUE : FALSE;
        int nPersonId = bPlayer ? m_anPersonId[nIdx] : 0xA7;
        CPerson* pSpeaker = GetPerson(nPersonId);
        rcBox = MakeRectSizeS(pos + apos[bPlayer], size);
        m_pSylphid->ShowMessage(
            60,
            GetMessageText(SelectPersonMessageId(pSpeaker, g_anCrewMsgSpecial)),
            pSpeaker,
            rcBox,
            1);
        PlaySpecialEffect(nIdx, bPlayer);
        AddMorale(bPlayer, 50);
        AddMorale(!bPlayer, -20);
        m_nStreakCount = 0;
    } else if ((m_nStreakCount / 4) != 0 && (m_nStreakCount % 4) == 0) {
        bPlayer = m_bStreakPlayer;
        int nPersonId = bPlayer ? m_anPersonId[nIdx] : 0xA7;
        CPerson* pSpeaker = GetPerson(nPersonId);
        rcBox = MakeRectSizeS(pos + apos[bPlayer], size);
        m_pSylphid->ShowMessage(
            30,
            GetMessageText(SelectPersonMessageId(pSpeaker, g_anCrewMsgStreak)),
            pSpeaker,
            rcBox,
            1);
        AddMorale(bPlayer, 20);
    } else if (GetRandom(4) == 0) {
        int nPersonId = bPlayer ? m_anPersonId[nIdx] : 0xA7;
        CPerson* pSpeaker = GetPerson(nPersonId);
        rcBox = MakeRectSizeS(pos + apos[bPlayer], size);
        m_pSylphid->ShowMessage(
            30,
            GetMessageText(SelectPersonMessageId(pSpeaker, GetRandom(2) ? g_anMsgSingleCounter1 : g_anMsgSingleCounter2)),
            pSpeaker,
            rcBox,
            1);
        AddMorale(bPlayer, 10);
        AddMorale(!bPlayer, -5);
    }
}

// --- CCombatCrewDeck methods ---

// FUNCTION: DK4HD 0x14007fbe0
void CCombatCrewDeck::StepFrame(BOOL bAllowFast) {
    int i;
    for (i = 0; i < 3; ++i) {
        g_ViewManager.PumpMessage();
        if (bAllowFast && (g_DInputManager.IsLButtonDown() || g_DInputManager.IsAnyKeyPressed(FALSE))) {
            for (int j = 0; j < 20; ++j) {
                if (m_anPersonId[j] != 0xEC) {
                    for (int k = i + 1; k < 3; ++k) {
                        m_apPlayerChara[j]->Update();
                        m_apEnemyChara[j]->Update();
                    }
                }
            }
            break;
        }
    }

    for (i = 0; i < 20; ++i) {
        if (m_aBoutState[i].m_nFrame == 6 && m_aBoutState[i].m_nOutcome != 3) {
            g_Sound.PlaySe((m_aBoutState[i].m_nOutcome == 2) ? 3 : 0x19, 2, 1, 0.0f);
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14007fe40
void CCombatCrewDeck::AdvanceApproach() {
    int i;
    for (i = 0; i <= 7; ++i) {
        g_ViewManager.PumpMessage();
    }

    for (i = 0; i < m_nCrewCount * 2; ++i) {
        m_cCharaMgr.GetCharacterByIndex(i)->SetAction(0x12);
    }

    int ax[20] = {
        0x1A9, 0x26C, 0x32D, 0x402,
        0x183, 0x245, 0x306, 0x3DB,
        0x1CA, 0x290, 0x351, 0x404,
        0x177, 0x21E, 0x2DF, 0x3B4,
        0x1E3, 0x2A5, 0x357, 0x3ED
    };
    for (i = 0; i < 20; ++i) {
        ax[i] = static_cast<int>(ax[i] * (1.0f * g_Config.m_nScreenWidth / 1920.0f));
    }

    const int nGap = 0x24;
    while (g_Dk4Game.IsPlaying()) {
        int nStep = 4;
        if (g_DInputManager.IsLButtonDown() || g_DInputManager.IsAnyKeyPressed(FALSE)) {
            nStep *= 2;
        }

        BOOL bDone = TRUE;
        for (i = 0; i < 20; ++i) {
            if (m_anPersonId[i] != 0xEC) {
                POINT pos = m_apPlayerChara[i]->GetPos();
                if (pos.x > ax[i]) {
                    bDone = FALSE;
                    pos.x -= nStep;
                    m_apPlayerChara[i]->SetPos(pos);
                } else {
                    m_apPlayerChara[i]->ShowAt(ax[i], pos.y);
                }

                pos = m_apEnemyChara[i]->GetPos();
                if (pos.x < ax[i] - nGap) {
                    bDone = FALSE;
                    pos.x += nStep;
                    m_apEnemyChara[i]->SetPos(pos);
                } else {
                    m_apEnemyChara[i]->ShowAt(ax[i] - nGap, pos.y);
                }
            }
        }

        if (bDone) {
            break;
        }

        for (i = 0; i < 2; ++i) {
            g_ViewManager.PumpMessage();
        }
        for (i = 0; i < m_nCrewCount * 2; ++i) {
            AnimeSprite_NextFrame(m_cCharaMgr.GetCharacterByIndex(i));
        }
    }
}

// FUNCTION: DK4HD 0x1400818d0
SCombatCrewResult CCombatCrewDeck::Run(int nEnemyPersonId) {
    if (Create(nEnemyPersonId)) {
        Open();
        AdvanceApproach();
        BattleLoop();
        ShowResult();
        Close();
    }
    Release();
    return m_Result;
}

// FUNCTION: DK4HD 0x140082270
BOOL CCombatCrewDeck::Create(int nEnemyPersonId) {
    int i;
    if (!g_Dk4Game.IsPlaying()) {
        return FALSE;
    }

    int aePerson[20];
    m_nCrewCount = CollectCrewPersons(aePerson);
    if (m_nCrewCount < 4) {
        return FALSE;
    }

    CreateCommon(nEnemyPersonId, FALSE);

    int nLeaderPick = GetRandom(m_nCrewCount);
    for (i = 0; i < m_nCrewCount; ++i) {
        int nSlot = 0;
        for (int j = 0; j < 3; ++j) {
            nSlot = GetRandom(20);
            if (m_anPersonId[nSlot] == 0xEC) {
                goto L_found;
            }
        }
        while (m_anPersonId[nSlot] != 0xEC) {
            if (++nSlot >= 20) {
                nSlot = 0;
            }
        }
L_found:
        m_anPersonId[nSlot] = aePerson[i];
        if (i == nLeaderPick) {
            m_nLeaderIdx = nSlot;
        }
    }

    RECT rcDeck = ScaleRect(MakeRectWH(0x152, 0x1E6, 0x31B, 0x188), TRUE);
    SIZE dist = MakeSize(GetRectWidth(rcDeck) / 20, GetRectHeight(rcDeck) / 6);
    int nCreated = 0;
    for (i = 0; i < 20; ++i) {
        if (m_anPersonId[i] != 0xEC) {
            POINT pos = MakePoint(
                rcDeck.right - dist.cx * (4 - i % 4),
                rcDeck.top + (i / 4) * dist.cy + dist.cy / 2);

            m_apPlayerChara[i] = m_cCharaMgr.CreateAt(nCreated, PersonIDToCharaID(m_anPersonId[i]), 0xD4);
            m_apPlayerChara[i]->ShowAt(pos);

            pos.x = rcDeck.left + dist.cx * (i % 4);
            int nEnemyCharaId = (i == m_nLeaderIdx) ? PersonIDToCharaID(nEnemyPersonId) : 0x32;
            m_apEnemyChara[i] = m_cCharaMgr.CreateAt(m_nCrewCount + nCreated, nEnemyCharaId, 0xD4);
            m_apEnemyChara[i]->SetFlip(1);
            m_apEnemyChara[i]->ShowAt(pos);
            ++nCreated;
        }
    }

    int nBonus = CalcEnemyBonusPower(nEnemyPersonId);
    if (nBonus > 0) {
        nBonus = GetRandom(nBonus);
    }
    m_nEnemyPower = m_pEnemyLeader->GetSkill(static_cast<ESkill>(5)) + nBonus;
    return TRUE;
}

// FUNCTION: DK4HD 0x140082f10
void CCombatCrewDeck::Release() {
    CCombatCrew::Release();
}

// FUNCTION: DK4HD 0x140082f50
void CCombatCrewDeck::ResolveBout(int nIdx) {
    m_aBoutState[nIdx].m_nOutcome = JudgeBout(nIdx);
    switch (m_aBoutState[nIdx].m_nOutcome) {
    case 0:
        m_apPlayerChara[nIdx]->StopAtFrame(8);
        m_apEnemyChara[nIdx]->SetAction(0x16);
        SpawnWinMarker(TRUE, CalcWinMarkerStartPos(m_apPlayerChara[nIdx], m_apEnemyChara[nIdx]));
        ++m_Result.m_nWinCount;
        if (!m_pSylphid->IsRegistered() && GetRandom(5) == 0) {
            CPerson* pPerson = GetPerson(m_anPersonId[nIdx]);
            m_pSylphid->ShowMessage(
                24,
                GetMessageText(SelectPersonMessageId(pPerson, g_anMsgSingleCounter1)),
                pPerson,
                m_apPlayerChara[nIdx]->GetRect(),
                1);
        }
        break;
    case 1:
        m_apPlayerChara[nIdx]->SetAction(0x16);
        m_apEnemyChara[nIdx]->StopAtFrame(8);
        SpawnWinMarker(FALSE, CalcWinMarkerStartPos(m_apPlayerChara[nIdx], m_apEnemyChara[nIdx]));
        ++m_Result.m_nLoseCount;
        break;
    default:
        if (m_aBoutState[nIdx].m_nRound == 7) {
            m_apPlayerChara[nIdx]->StopAtFrame(0);
            m_apEnemyChara[nIdx]->StopAtFrame(0);
        }
        break;
    }
    m_aBoutState[nIdx].m_nFrame = 0;
    ++m_aBoutState[nIdx].m_nRound;
}

// FUNCTION: DK4HD 0x1400837c0
void CCombatCrewDeck::BattleLoop() {
    StartBattle();
    int i;
    int nLastIdx = 0;
    while (g_Dk4Game.IsPlaying() && !IsAllFinished()) {
        for (i = 0; i < 20; ++i) {
            if (m_aBoutState[i].m_nRound < 8) {
                if (++m_aBoutState[i].m_nFrame >= 11) {
                    if (m_aBoutState[i].m_nOutcome == 2) {
                        ResolveBout(i);
                        nLastIdx = i;
                    } else {
                        m_aBoutState[i].m_nRound = 8;
                    }
                }
            }
        }
        StepFrame(TRUE);
    }

    for (i = 0; i < 11; ++i) {
        ++m_aBoutState[nLastIdx].m_nFrame;
        StepFrame(TRUE);
    }
}

// FUNCTION: DK4HD 0x140084bd0
BOOL CCombatCrewDeck::IsAllFinished() {
    for (int i = 0; i < 20; ++i) {
        if (m_aBoutState[i].m_nOutcome == 2 && m_aBoutState[i].m_nRound < 8) {
            return FALSE;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140084dc0
void CCombatCrewDeck::InitBoutState() {
    for (int i = 0; i < 20; ++i) {
        if (m_anPersonId[i] != 0xEC) {
            m_aBoutState[i].m_nFrame = GetRandom(11);
            m_aBoutState[i].m_nRound = 0;
            m_aBoutState[i].m_nOutcome = 3;
        } else {
            m_aBoutState[i].m_nFrame = 0;
            m_aBoutState[i].m_nRound = 8;
            m_aBoutState[i].m_nOutcome = 0;
        }
    }
}

// FUNCTION: DK4HD 0x1400854b0
void CCombatCrewDeck::StartBattle() {
    InitBoutState();
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 20; ++j) {
            if (m_aBoutState[j].m_nRound < 8) {
                if (++m_aBoutState[j].m_nFrame >= 11) {
                    m_apPlayerChara[j]->SetAction(0x13);
                    m_apEnemyChara[j]->SetAction(0x13);
                    m_aBoutState[j].m_nFrame = 0;
                    m_aBoutState[j].m_nOutcome = 2;
                }
            }
        }
        StepFrame(TRUE);
    }
}

// --- CCombatCrewSylphid methods ---

// FUNCTION: DK4HD 0x140084380
void CCombatCrewSylphid::Update() {
    if (++m_nTick >= m_nDuration) {
        if (GetMesBalloon()->IsShowing()) {
            GetMesBalloon()->Hide();
        }
    }
}

// FUNCTION: DK4HD 0x140084ac0
void CCombatCrewSylphid::ShowMessage(int nDuration, const char* pszMsg, CPerson* pSpeaker, const RECT& rcTarget, int nDir) {
    m_nTick = 0;
    m_nDuration = nDuration;
    Register();
    char* pszBuf = g_RingStrBuf.GetBuffer();
    ExpandMessageText(pszBuf, pszMsg, pSpeaker);
    GetMesBalloon()->Show(pszBuf, rcTarget, nDir, 0, NULL, -4);
}

// FUNCTION: DK4HD 0x140085650
void CCombatCrewSylphid::Hide() {
    GetMesBalloon()->Hide();
    Unregister();
}

// --- CWinMarkerSprite methods ---

// FUNCTION: DK4HD 0x1400829b0
BOOL CWinMarkerSprite::Create(int nType, const POINT& ptStart, const POINT& ptEnd) {
    m_ptStart = ptStart;
    m_ptEnd = ptEnd;
    LoadFromFile("CmScreen.dk4", nType + 6, 0, 0);
    SIZE size = ScaleSize((SIZE{ 0x30, 0x30 }), TRUE);
    Attach(MakeRectSizeS(m_ptStart, size), 0xD7, NULL);
    CSurfaceBase_SetColorKeyPoint(this, &POS_ZERO, -1);
    return TRUE;
}

// FUNCTION: DK4HD 0x140084420
void CWinMarkerSprite::Update() {
    if (GetPos() != m_ptEnd) {
        if (++m_nFrame > 20) {
            SetPos(LerpPoint(m_ptStart, m_ptEnd, m_nFrame - 20, 30));
        }
    }
}

// --- Entry points ---

// FUNCTION: DK4HD 0x1400819a0
SCombatCrewResult RunCombatCrewBox(int nEnemyPersonId) {
    CCombatCrewBox cCombatCrew;
    return cCombatCrew.Run(nEnemyPersonId);
}

// FUNCTION: DK4HD 0x140081ac0
SCombatCrewResult RunCombatCrewDeck(int nEnemyPersonId) {
    CCombatCrewDeck cCombatCrew;
    return cCombatCrew.Run(nEnemyPersonId);
}
