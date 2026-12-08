#include "Base/UiLayout.h"

#include "CombatSingle.h"
#include "Base/SurfaceSprite.h"

enum EPerson {
    PERSON_MIN = 0,
};

enum ESex {
    SEX_MALE = 0,
};

enum EAbility {
    ABILITY_BODY = 0,
};

enum ESkill {
    SKILL_MIN = 0,
};

enum ECondition {
    CONDITION_HEALTHY = 0,
};

enum ESingleEventType {
    SINGLE_EV_SE     = 0,
    SINGLE_EV_MES    = 1,
    SINGLE_EV_DAMAGE = 2,
    SINGLE_EV_END    = 4,
};

enum ESingleSe {
    SINGLE_SE_DUMMY = 0,
};

struct SSingleEvent {
    int m_nFrame;
    int m_nType;
    int m_nParam;

    SSingleEvent();
    SSingleEvent(int nFrame, ESingleEventType eType);
    SSingleEvent(int nFrame, ESingleSe eSe);
};
static_assert(sizeof(SSingleEvent) == 0x0C, "SSingleEvent size");

struct SSingleMove {
    int   m_nFrame;
    POINT m_ptDelta;
};
static_assert(sizeof(SSingleMove) == 0x0C, "SSingleMove size");

class CCombatScreen : public CSurfaceSprite {
public:
    CCombatScreen();
    virtual ~CCombatScreen();
    uint8_t m_pad_cs[0x120 - 0xF0];
};
static_assert(sizeof(CCombatScreen) == 0x120, "CCombatScreen size");

class CCombatSingleScreen : public CCombatScreen {
public:
    CCombatSingleScreen(CPerson* pPlayer, CPerson* pEnemy);
    virtual ~CCombatSingleScreen();

    BOOL Create();
    void ShowMessage(int nSide, const char* pszText, int nFrames);
    void ShowRandomMes(int nSide, int nFrames, const int* panMes, ...);
    void ShowDamage(int nSide, int nDamage);
    void UpdateHP(int nSide);
    BOOL SetScrollX(int nScrollX);
    int GetScrollX() const;

    uint8_t m_pad_css0[0x2E8 - 0xC8];
    int32_t m_nScrollX;
    uint8_t m_pad_css1[0x2F0 - 0x2EC];
};
static_assert(sizeof(CCombatSingleScreen) == 0x348, "CCombatSingleScreen size");
static_assert(offsetof(CCombatSingleScreen, m_nScrollX) == 0x2E8, "CCombatSingleScreen::m_nScrollX");

class CAnimeSprite : public CModelFlatSprite {
public:
    CAnimeSprite();
    virtual ~CAnimeSprite();
    virtual void Update();
    virtual CSurfaceBase* GetSurface() {
        return m_pSurface;
    }

    void SetFrame(int nFrame);
    void ForceNextFrame() { m_nTick = m_nFrameInterval; } // 0x14002cda0
    int GetFrameCount() const;

    CSurface* m_pSurface;      // +0x50
    int m_nPlayState;          // +0x58
    int m_nTick;               // +0x5C
    int m_nFrameIndex;         // +0x60
    int m_nFrameCount;         // +0x64
    int m_nDivCount;           // +0x68
    int m_nFrameInterval;      // +0x6C
    int m_nStopFrame;          // +0x70
    int m_nPad74;              // +0x74
    int* m_pnPatternTable;     // +0x78
};
static_assert(sizeof(CAnimeSprite) == 0x80, "CAnimeSprite size");
static_assert(offsetof(CAnimeSprite, m_nFrameCount) == 0x64, "CAnimeSprite::m_nFrameCount");

class CEffectAnimeSprite : public CAnimeSprite {
public:
    CEffectAnimeSprite();
    virtual ~CEffectAnimeSprite();

    BOOL Create(int nType, const POINT& ptPos, int nPriority);
    void Play();
    void Destroy();

    uint8_t m_pad80[0x08];
};
static_assert(sizeof(CEffectAnimeSprite) == 0x88, "CEffectAnimeSprite size");

class CCharacter : public CAnimeSprite {
public:
    CCharacter();
    virtual ~CCharacter();

    void Create(int nCharaId, int nPriority);
    void Destroy();
    void SetAction(int nAction);
    void SetSpecialDamagePattern(int nSpecialId);
    void StopAtFrame(int nAction);
    void Pause();
    void Resume();
    void SetFlip(int nFlip);
    void SetGratSwordPattern();
    void ShowAt(const POINT& pt);
    void ShowAt(int x, int y);

    uint8_t m_pad80[0x18];
};
static_assert(sizeof(CCharacter) == 0x98, "CCharacter size");

class CPerson {
public:
    EPerson GetID() const;
    ESex GetSex() const;
    int GetHP() const;
    int GetAbility(EAbility eAbility) const;
    int GetSkill(ESkill eSkill) const;
    ECondition GetCondition() const;
    void SetCondition(ECondition nHealth);
    void AddHP(int nDelta);
};

class CSound {
public:
    void PlaySe(int nSe, int nBus, int nLoop, float fFade);
    uint8_t m_pad[0x130];
};

class CDk4Game {
public:
    BOOL IsSpecialScenario() const;
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
    uint8_t m_pad[0x98];
};

class CViewManager : public CView {
public:
    BOOL PumpMessage();
    uint8_t m_pad80[0x20];
};

extern CSound g_Sound;
extern CDk4Game g_Dk4Game;
extern CViewManager g_ViewManager;

extern CPerson* GetPerson(int nPersonID);
extern int PersonIDToCharaID(int nPersonID);
extern int GetSpecialKindFromPerson(int nPersonID);
extern BOOL HasSpecialAttack(int nPersonID);
extern const char* GetMessageText(int nMesID);
extern const char* GetEnemyDisplayName(CPerson* pPerson);
extern int GetCrtRandMod(int nMax);
extern int MaxInt(int nVal, int nMin);
extern POINT ScalePoint(POINT pt, int bFlag);

extern const int g_anMsgSingleIntro1[];   // 0x14055fcd0
extern const int g_anMsgSingleIntro2[];   // 0x14055fcf8
extern const int g_anMsgSingleWin[];      // 0x14055fd20
extern const int g_anMsgSingleLose[];     // 0x14055fd48
extern const int g_anMsgSingleCrit[];     // 0x14055fd70
extern const int g_anMsgSingleInjure1[];  // 0x14055fd98
extern const int g_anMsgSingleInjure2[];  // 0x14055fdc0
extern const int g_anMsgSingleCounter1[]; // 0x14055fde8
extern const int g_anMsgSingleCounter2[]; // 0x14055fe10

static BOOL CanUseSpecial(int nPersonID);
static const SSingleEvent* GetNormalEvents(int nType);
static const SSingleEvent* GetSpecialEvents(int nSpecialKind);
static const SSingleMove* GetSpecialEnemyMoves(int nSpecialKind, int nEnemyCharaID);

// Move tables (.rdata 0x140539f00..0x14053a448)
static const SSingleMove c_aasMove027[4][5] = {
    { { 3, { -2, 0 } }, { 4, { 1, 0 } }, { 5, { -1, 0 } }, { 9, { 1, 0 } }, { -1, { 0, 0 } } },
    { { 4, { -1, 0 } }, { 5, { 1, 0 } }, { -1, { 0, 0 } }, { 0, { 0, 0 } }, { 0, { 0, 0 } } },
    { { 3, { -2, 0 } }, { 4, { 1, 0 } }, { 5, { -1, 0 } }, { 9, { -2, 0 } }, { -1, { 0, 0 } } },
    { { 3, { -2, 0 } }, { 4, { 1, 0 } }, { 5, { -1, 0 } }, { -1, { 0, 0 } }, { 0, { 0, 0 } } },
};

static const SSingleMove c_aasMove1[2][10] = {
    { { 5, { -2, 0 } }, { 6, { -1, 0 } }, { 7, { 1, 0 } }, { 9, { -1, 0 } }, { 10, { 1, 0 } },
      { 12, { 2, 0 } }, { 14, { -2, 0 } }, { 15, { -1, 0 } }, { 16, { 1, 0 } }, { -1, { 0, 0 } } },
    { { 6, { -1, 0 } }, { 7, { 1, 0 } }, { 9, { -1, 0 } }, { 10, { 1, 0 } }, { 15, { -1, 0 } },
      { 16, { 1, 0 } }, { -1, { 0, 0 } }, { 0, { 0, 0 } }, { 0, { 0, 0 } }, { 0, { 0, 0 } } },
};

static const SSingleMove c_aasMove3[2][4] = {
    { { 7, { -1, 0 } }, { 8, { 1, 0 } }, { -1, { 0, 0 } }, { 0, { 0, 0 } } },
    { { 5, { -1, 0 } }, { 6, { -1, 0 } }, { 8, { 2, 0 } }, { -1, { 0, 0 } } },
};

static const SSingleMove c_aasMove4[3][3] = {
    { { 10, { -4, 0 } }, { 16, { 4, 0 } }, { -1, { 0, 0 } } },
    { { 11, { -1, 0 } }, { 16, { 1, 0 } }, { -1, { 0, 0 } } },
    { { 10, { -3, 0 } }, { 16, { 3, 0 } }, { -1, { 0, 0 } } },
};

static const SSingleMove c_aasMove5[3][3] = {
    { { 16, { -6, 0 } }, { -1, { 0, 0 } }, { 0, { 0, 0 } } },
    { { 16, { -2, 0 } }, { 19, { 1, 0 } }, { -1, { 0, 0 } } },
    { { 16, { -5, 0 } }, { 17, { 1, 0 } }, { -1, { 0, 0 } } },
};

static const SSingleMove c_aasMove6[2][7] = {
    { { 7, { -6, 0 } }, { 8, { -1, 0 } }, { 9, { 1, 0 } }, { 10, { 1, 0 } },
      { 11, { -2, 0 } }, { 12, { 1, 0 } }, { -1, { 0, 0 } } },
    { { 7, { -2, 0 } }, { 8, { -1, 0 } }, { 9, { 1, 0 } }, { 11, { -1, 0 } },
      { 12, { 1, 0 } }, { 14, { -1, 0 } }, { -1, { 0, 0 } } },
};

static const SSingleMove c_asMove8[2] = {
    { 0, { 26, 0 } }, { -1, { 0, 0 } },
};

static const SSingleMove c_aasMove9[2][2] = {
    { { 11, { -6, 0 } }, { 12, { 1, 0 } } },
    { { 11, { -3, 0 } }, { 12, { 1, 0 } } },
};

static const SSingleMove c_asAttMove3[2] = {
    { 9, { 9, 0 } }, { -1, { 0, 0 } },
};

static const SSingleMove c_asAttMove7[2] = {
    { 9, { 9, 0 } }, { -1, { 0, 0 } },
};

// FUNCTION: DK4HD 0x14008d8d0
CCombatSingle::CCombatSingle() {
    m_pScreen = NULL;
    m_nPlayerCounter = 0;
    m_nEnemyCounter = 0;
    m_nDamage = 0;
    m_bPlayerSpecial = 0;
    m_bEnemySpecial = 0;
    m_pPlayerChara = NULL;
    m_pEnemyChara = NULL;
    m_nEnemyCharaID = 0x38;
    m_pPlayerPerson = NULL;
    m_pEnemyPerson = NULL;
}

// FUNCTION: DK4HD 0x14008da10
SSingleEvent::SSingleEvent(int nFrame, ESingleEventType eType) {
    m_nFrame = nFrame;
    m_nType = eType;
}

// FUNCTION: DK4HD 0x14008da50
SSingleEvent::SSingleEvent(int nFrame, ESingleSe eSe) {
    m_nFrame = nFrame;
    m_nType = 0;
    m_nParam = eSe;
}

// FUNCTION: DK4HD 0x14008daa0
SSingleEvent::SSingleEvent() {
    m_nFrame = 0;
    m_nType = 4;
}

// FUNCTION: DK4HD 0x14008dad0
CCombatSingle::~CCombatSingle() {
}

// FUNCTION: DK4HD 0x14008dbb0
void CCombatSingle::PlayAction(const SSingleEvent* pEvents, const SSingleMove* pMovePlayer, const SSingleMove* pMoveEnemy, int nFrames, int nAct, int nMesID) {
    BOOL bPlayer = (nAct % 2 == 0) ? TRUE : FALSE;
    int nEvIdx = 0;
    int nPlIdx = 0;
    int nEnIdx = 0;
    for (int i = 0; i < nFrames; ++i) {
        while (pEvents[nEvIdx].m_nFrame == i) {
            switch (pEvents[nEvIdx].m_nType) {
            case 0:
                g_Sound.PlaySe(pEvents[nEvIdx].m_nParam, 2, 1, 0.0f);
                break;
            case 1:
                if (nMesID != -1) {
                    m_pScreen->ShowMessage(bPlayer, GetMessageText(nMesID), 30);
                }
                break;
            case 2:
                CalcDamage(nAct);
                break;
            }
            ++nEvIdx;
        }

        if (pMovePlayer != NULL && pMovePlayer[nPlIdx].m_nFrame == i) {
            POINT pos = m_pPlayerChara->GetPos() + pMovePlayer[nPlIdx].m_ptDelta;
            m_pPlayerChara->SetPos(pos);
            ++nPlIdx;
        }

        if (pMoveEnemy != NULL && pMoveEnemy[nEnIdx].m_nFrame == i) {
            POINT pos = m_pEnemyChara->GetPos() + pMoveEnemy[nEnIdx].m_ptDelta;
            m_pEnemyChara->SetPos(pos);
            ++nEnIdx;
        }

        for (int j = 0; j < 3; ++j) {
            g_ViewManager.PumpMessage();
        }
    }
}

// FUNCTION: DK4HD 0x14008e000
void CCombatSingle::PlaySpecialAttack(int nAct) {
    BOOL bPlayer = (nAct % 2 == 0) ? TRUE : FALSE;
    CCharacter* pAttackerChara = bPlayer ? m_pPlayerChara : m_pEnemyChara;
    CCharacter* pDefenderChara = bPlayer ? m_pEnemyChara : m_pPlayerChara;
    CPerson* pAttacker = bPlayer ? m_pPlayerPerson : m_pEnemyPerson;

    pAttackerChara->SetAction(0x14);
    pDefenderChara->SetAction(0x17);
    pAttackerChara->Pause();
    pDefenderChara->Pause();

    g_Sound.PlaySe(0x4C, 2, 1, 0.0f);

    POINT pos = ScalePoint(POINT{ (bPlayer ? 0x2CC : 0x278) - 0x48, 0x1AA }, 1);
    CEffectAnimeSprite* pEffect = new CEffectAnimeSprite;
    if (!pAttacker->GetSex()) {
        pEffect->Create(0, pos, 0xD3);
    } else {
        pEffect->Create(1, pos, 0xD5);
    }
    pEffect->Play();
    if (pEffect != NULL) {
        pEffect->Destroy();
        delete pEffect;
        pEffect = NULL;
    }

    pAttackerChara->Resume();
    pDefenderChara->Resume();

    int nKind = GetSpecialKindFromPerson(pAttacker->GetID());
    int nMesID = 0x1045;
    switch (pAttacker->GetID()) {
    case 3:  nMesID = 0x753; break;
    case 25: nMesID = 0x752; break;
    case 13: nMesID = 0x75E; break;
    case 5:  nMesID = 0x761; break;
    case 6:  nMesID = 0x762; break;
    case 28: nMesID = 0x75F; break;
    case 19: nMesID = 0x756; break;
    case 12: nMesID = 0x757; break;
    case 24: nMesID = 0x758; break;
    case 31: nMesID = 0x763; break;
    case 10: nMesID = 0x754; break;
    case 15: nMesID = 0x755; break;
    case 18: nMesID = 0x75A; break;
    case 23: nMesID = 0x759; break;
    case 14: nMesID = 0x767; break;
    case 1:  nMesID = 0x75C; break;
    case 20: nMesID = 0x75B; break;
    case 30: nMesID = 0x766; break;
    case 4:  nMesID = 0x760; break;
    case 9:  nMesID = 0x80C; break;
    case 17: nMesID = 0x75D; break;
    case 33: nMesID = 0x764; break;
    case 37: nMesID = 0x765; break;
    }

    if (nKind == 8) {
        pDefenderChara->SetAction(0x18);
    } else {
        pDefenderChara->SetSpecialDamagePattern(nKind);
    }

    const SSingleMove* pAttMove = NULL;
    switch (nKind) {
    case 3: pAttMove = c_asAttMove3; break;
    case 7: pAttMove = c_asAttMove7; break;
    }

    if (nKind == 8) {
        pAttackerChara->SetPriority(0xD4);
        pDefenderChara->SetPriority(0xD5);
    } else {
        pAttackerChara->SetPriority(0xD5);
        pDefenderChara->SetPriority(0xD4);
    }

    PlayAction(GetSpecialEvents(nKind), pAttMove, GetSpecialEnemyMoves(nKind, m_nEnemyCharaID), pAttackerChara->GetFrameCount(), nAct, nMesID);

    m_pPlayerChara->SetAction(0x15);
    m_pEnemyChara->SetAction(0x15);
    m_pPlayerChara->Pause();
    m_pEnemyChara->Pause();

    m_pPlayerChara->ShowAt(ScalePoint(POINT{ 0x2B4, 0x1C2 }, 1));
    m_pEnemyChara->ShowAt(ScalePoint(POINT{ 0x290, 0x1C2 }, 1));
}

// FUNCTION: DK4HD 0x14008e9c0
int CCombatSingle::DecideTurnResult() {
    int nPlayerRate = MaxInt(m_pPlayerPerson->GetSkill((ESkill)5) / 20, 1);
    int nEnemyRate = MaxInt(m_pEnemyPerson->GetSkill((ESkill)5) / 20, 1);
    BOOL bPlyrWin = (GetCrtRandMod(nPlayerRate) >= GetCrtRandMod(nEnemyRate)) ? TRUE : FALSE;
    CPerson* pWinner = bPlyrWin ? m_pPlayerPerson : m_pEnemyPerson;

    if (CheckCounter(&bPlyrWin)) {
        if (GetCrtRandMod(3) == 0 || (bPlyrWin && m_nPlayerCounter == 1) || (!bPlyrWin && m_nEnemyCounter == 1)) {
            m_pScreen->ShowRandomMes(bPlyrWin, 30, GetCrtRandMod(2) ? g_anMsgSingleCounter1 : g_anMsgSingleCounter2);
        }
        return bPlyrWin ? 4 : 5;
    }

    if (pWinner->GetAbility((EAbility)5) / 10 > GetCrtRandMod(100)) {
        if (HasSpecialAttack(pWinner->GetID())) {
            if (bPlyrWin) {
                if (m_bPlayerSpecial) {
                    return 6;
                }
            } else {
                if (m_bEnemySpecial) {
                    return 7;
                }
            }
        }
        if (bPlyrWin && GetCrtRandMod(5) == 0) {
            m_pScreen->ShowRandomMes(bPlyrWin, 30, g_anMsgSingleCrit);
        }
        return bPlyrWin ? 2 : 3;
    }

    return bPlyrWin ? 0 : 1;
}

// FUNCTION: DK4HD 0x14008ed50
BOOL CCombatSingle::Run(int nPlayerID, int nEnemyID) {
    if (Init(nPlayerID, nEnemyID)) {
        CView::Open();
        PlayIntro();
        BattleLoop();
        PlayFinish();
        CView::Close();
    }
    Release();
    if (m_pPlayerPerson == NULL) {
        return TRUE;
    }
    return (m_pPlayerPerson->GetHP() > 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14008ee50
BOOL RunCombatSingle(int nPlayerID, int nEnemyID) {
    CCombatSingle cCombatSingle;
    return cCombatSingle.Run(nPlayerID, nEnemyID);
}

// FUNCTION: DK4HD 0x14008ef00
BOOL CCombatSingle::Init(int nPlayerID, int nEnemyID) {
    CView::Create((INT_PTR)-1, NULL);

    m_pPlayerPerson = GetPerson(nPlayerID);
    m_pEnemyPerson = GetPerson(nEnemyID);

    m_pScreen = new CCombatSingleScreen(m_pPlayerPerson, m_pEnemyPerson);
    m_pScreen->Create();

    m_pPlayerChara = new CCharacter;
    m_pPlayerChara->Create(PersonIDToCharaID(nPlayerID), 0xD4);
    m_pPlayerChara->ShowAt(ScalePoint(POINT{ 0x2B4, 0x1C2 }, 1));

    m_nEnemyCharaID = PersonIDToCharaID(nEnemyID);
    m_pEnemyChara = new CCharacter;
    m_pEnemyChara->Create(m_nEnemyCharaID, 0xD4);
    m_pEnemyChara->SetFlip(1);
    m_pEnemyChara->ShowAt(ScalePoint(POINT{ 0x290, 0x1C2 }, 1));

    m_bPlayerSpecial = (m_nEnemyCharaID >= 0x27 && m_nEnemyCharaID < 0x31) ? 1 : 0;
    if (!m_bPlayerSpecial) {
        m_bPlayerSpecial = CanUseSpecial(m_pPlayerPerson->GetID());
    }

    m_bEnemySpecial = CanUseSpecial(m_pEnemyPerson->GetID());
    if (m_pEnemyPerson->GetID() != 5 || g_Dk4Game.IsSpecialScenario()) {
        m_bEnemySpecial = 1;
    } else {
        m_bEnemySpecial = 0;
    }

    return TRUE;
}

// FUNCTION: DK4HD 0x14008f3c0
void CCombatSingle::CalcDamage(int nAct) {
    BOOL bPlayer = (nAct % 2 == 0) ? TRUE : FALSE;
    CPerson* pAttacker = bPlayer ? m_pPlayerPerson : m_pEnemyPerson;
    CPerson* pDefender = bPlayer ? m_pEnemyPerson : m_pPlayerPerson;

    m_nDamage = pAttacker->GetSkill((ESkill)5) / 8 + GetCrtRandMod(5) + 1;

    switch (nAct) {
    case 0:
    case 1:
        break;
    case 4:
    case 5:
        m_nDamage /= 3;
        {
            int nRand = m_nDamage / 4;
            if (nRand > 0) {
                m_nDamage += GetCrtRandMod(nRand);
            }
        }
        break;
    case 2:
    case 3:
        m_nDamage = m_nDamage * 3 / 2;
        break;
    case 6:
    case 7:
        m_nDamage = m_nDamage * 3 / 2 + GetCrtRandMod(10) + 10;
        break;
    }

    int nHP = pDefender->GetHP();
    m_nDamage = (m_nDamage <= 1) ? 1 : ((nHP <= m_nDamage) ? nHP : m_nDamage);

    m_pScreen->ShowDamage((nAct % 2 == 0) ? 1 : 0, m_nDamage);
    CheckInjury(nAct);
}

// FUNCTION: DK4HD 0x14008f780
void CCombatSingle::CheckInjury(int nAct) {
    BOOL bInjure = FALSE;
    switch (nAct) {
    case 0:
    case 1:
        bInjure = (GetCrtRandMod(20) == 0) ? TRUE : FALSE;
        break;
    case 2:
    case 3:
    case 6:
    case 7:
        bInjure = (GetCrtRandMod(10) == 0) ? TRUE : FALSE;
        break;
    }

    if (bInjure) {
        BOOL bPlayer = (nAct % 2 == 0) ? TRUE : FALSE;
        CPerson* pDefender = bPlayer ? m_pEnemyPerson : m_pPlayerPerson;
        switch (pDefender->GetCondition()) {
        case 0:
        case 1:
            pDefender->SetCondition((ECondition)2);
            break;
        case 2:
            pDefender->SetCondition((ECondition)3);
            break;
        }
        m_pScreen->ShowRandomMes(bPlayer, 30, g_anMsgSingleInjure1);
        m_pScreen->ShowRandomMes(!bPlayer, 30, g_anMsgSingleInjure2);
    }
}

// FUNCTION: DK4HD 0x14008f9d0
void CCombatSingle::Release() {
    if (m_pPlayerChara != NULL) {
        m_pPlayerChara->Destroy();
        delete m_pPlayerChara;
        m_pPlayerChara = NULL;
    }

    if (m_pEnemyChara != NULL) {
        m_pEnemyChara->Destroy();
        delete m_pEnemyChara;
        m_pEnemyChara = NULL;
    }

    if (m_pScreen != NULL) {
        m_pScreen->Release();
        delete m_pScreen;
        m_pScreen = NULL;
    }

    CView::Release();
}

// FUNCTION: DK4HD 0x14008fc20
void CCombatSingle::BattleLoop() {
    int nEnemyType = 0;
    int i;
    switch (m_nEnemyCharaID) {
    case 0x28:
    case 0x2A:
    case 0x2C:
        nEnemyType = 1;
        break;
    case 0x2B:
        nEnemyType = 2;
        break;
    case 0x2D:
        nEnemyType = 3;
        break;
    }

    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
        m_pPlayerChara->SetAction(0x15);
        m_pEnemyChara->SetAction(0x15);

        int nAct = DecideTurnResult();
        switch (nAct) {
        case 0:
        case 2:
        case 4:
            m_pPlayerChara->StopAtFrame(8);
            m_pEnemyChara->SetAction(0x17);
            if (GetCrtRandMod(10) == 0) {
                m_pScreen->ShowRandomMes(1, 30, GetCrtRandMod(2) ? g_anMsgSingleCounter1 : g_anMsgSingleCounter2);
            }
            PlayAction(GetNormalEvents(0), NULL, NULL, 11, nAct, 0x1045);
            break;
        case 1:
        case 3:
        case 5:
            m_pPlayerChara->SetAction(0x17);
            if (nEnemyType == 1) {
                m_pEnemyChara->StopAtFrame(12);
                m_pPlayerChara->SetGratSwordPattern();
            } else {
                m_pEnemyChara->StopAtFrame(8);
            }
            if (GetCrtRandMod(10) == 0) {
                m_pScreen->ShowRandomMes(0, 30, GetCrtRandMod(2) ? g_anMsgSingleCounter1 : g_anMsgSingleCounter2);
            }
            PlayAction(GetNormalEvents(nEnemyType), NULL, NULL, m_pEnemyChara->GetFrameCount(), nAct, 0x1045);
            break;
        case 6:
        case 7:
            PlaySpecialAttack(nAct);
            break;
        }

        if (ApplyDamage(nAct)) {
            break;
        }
        StepWalk(nAct);
    }

    for (i = 0; i < 15; ++i) {
        g_ViewManager.PumpMessage();
    }
}

// FUNCTION: DK4HD 0x140090060
BOOL CCombatSingle::ApplyDamage(int nAct) {
    BOOL bPlayer = (nAct % 2 == 0) ? TRUE : FALSE;
    CPerson* pDefender = bPlayer ? m_pEnemyPerson : m_pPlayerPerson;

    pDefender->AddHP(-m_nDamage);
    m_pScreen->UpdateHP(!bPlayer);

    return (pDefender->GetHP() <= 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140090190
void CCombatSingle::PlayFinish() {
    BOOL bPlyrWin = (m_pPlayerPerson->GetHP() > 0) ? TRUE : FALSE;
    CCharacter* pWinnerChara = bPlyrWin ? m_pPlayerChara : m_pEnemyChara;
    CCharacter* pLoserChara = bPlyrWin ? m_pEnemyChara : m_pPlayerChara;

    pWinnerChara->SetAction(0x15);
    pWinnerChara->SetFrame(0);
    pWinnerChara->Pause();

    pLoserChara->SetFlip(bPlyrWin ? 0 : 1);
    pLoserChara->SetAction(0x12);

    if (bPlyrWin) {
        m_pScreen->ShowRandomMes(0, 30, g_anMsgSingleWin);
    } else {
        m_pScreen->ShowRandomMes(1, 30, g_anMsgSingleLose);
    }

    int nStep = bPlyrWin ? -2 : 2;
    for (int i = 0; i < 30; ++i) {
        POINT pos = pLoserChara->GetPos();
        pLoserChara->ShowAt(pos.x + nStep, pos.y);
        pLoserChara->ForceNextFrame();
        g_ViewManager.PumpMessage();
    }
}

// FUNCTION: DK4HD 0x140090420
static BOOL CanUseSpecial(int nPersonID) {
    switch (GetSpecialKindFromPerson(nPersonID)) {
    case 0:
    case 1:
    case 2:
    case 6:
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140090490
int CAnimeSprite::GetFrameCount() const {
    return m_nFrameCount;
}

// FUNCTION: DK4HD 0x1400904b0
static const SSingleEvent* GetNormalEvents(int nType) {
    static const SSingleEvent c_aasEvents[4][4] = {
        { SSingleEvent(8, (ESingleSe)0x19), SSingleEvent(8, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(6, (ESingleSe)0x19), SSingleEvent(10, (ESingleSe)0x19), SSingleEvent(10, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(8, (ESingleSe)0x19), SSingleEvent(8, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(8, (ESingleSe)0x04), SSingleEvent(8, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
    };
    return c_aasEvents[nType];
}

// FUNCTION: DK4HD 0x140090750
int CCombatSingleScreen::GetScrollX() const {
    return m_nScrollX;
}

// FUNCTION: DK4HD 0x140090770
static const SSingleEvent* GetSpecialEvents(int nSpecialKind) {
    static const SSingleEvent c_aasEvents[11][7] = {
        { SSingleEvent(0, SINGLE_EV_MES), SSingleEvent(4, (ESingleSe)0x19), SSingleEvent(5, (ESingleSe)0x19), SSingleEvent(7, (ESingleSe)0x19), SSingleEvent(7, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(0, SINGLE_EV_MES), SSingleEvent(5, (ESingleSe)0x19), SSingleEvent(9, (ESingleSe)0x19), SSingleEvent(15, (ESingleSe)0x19), SSingleEvent(15, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(0, SINGLE_EV_MES), SSingleEvent(3, (ESingleSe)0x19), SSingleEvent(5, (ESingleSe)0x19), SSingleEvent(8, (ESingleSe)0x19), SSingleEvent(8, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(8, SINGLE_EV_MES), SSingleEvent(8, (ESingleSe)0x03), SSingleEvent(12, (ESingleSe)0x19), SSingleEvent(12, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(9, SINGLE_EV_MES), SSingleEvent(11, (ESingleSe)0x19), SSingleEvent(11, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(6, SINGLE_EV_MES), SSingleEvent(16, (ESingleSe)0x19), SSingleEvent(16, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(0, SINGLE_EV_MES), SSingleEvent(9, (ESingleSe)0x19), SSingleEvent(11, (ESingleSe)0x19), SSingleEvent(11, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(0, SINGLE_EV_MES), SSingleEvent(3, (ESingleSe)0x0B), SSingleEvent(5, (ESingleSe)0x0B), SSingleEvent(7, (ESingleSe)0x0B), SSingleEvent(7, SINGLE_EV_DAMAGE), SSingleEvent(9, (ESingleSe)0x2D), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(0, SINGLE_EV_MES), SSingleEvent(19, (ESingleSe)0x2D), SSingleEvent(19, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(0, SINGLE_EV_MES), SSingleEvent(11, (ESingleSe)0x19), SSingleEvent(14, (ESingleSe)0x19), SSingleEvent(14, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
        { SSingleEvent(0, SINGLE_EV_MES), SSingleEvent(17, (ESingleSe)0x19), SSingleEvent(17, SINGLE_EV_DAMAGE), SSingleEvent(-1, SINGLE_EV_END) },
    };
    return c_aasEvents[nSpecialKind];
}

// FUNCTION: DK4HD 0x140090fd0
static const SSingleMove* GetSpecialEnemyMoves(int nSpecialKind, int nEnemyCharaID) {
    int nType = 0;
    switch (nEnemyCharaID) {
    case 0x2A: nType = 1; break;
    case 5:    nType = 2; break;
    case 0x2D: nType = 3; break;
    }

    switch (nSpecialKind) {
    case 0:
    case 2:
    case 7:
        return c_aasMove027[nType];
    case 1:
        return c_aasMove1[(nEnemyCharaID == 0x2A) ? 1 : 0];
    case 3:
        return c_aasMove3[(nEnemyCharaID == 0x2A) ? 1 : 0];
    case 4:
        return c_aasMove4[nType % 3];
    case 5:
        return c_aasMove5[nType % 3];
    case 6:
        return c_aasMove6[(nEnemyCharaID == 0x2A) ? 1 : 0];
    case 8:
        return c_asMove8;
    case 9:
        return c_aasMove9[(nEnemyCharaID == 0x2A) ? 1 : 0];
    case 10:
        return NULL;
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140091250
BOOL CCombatSingle::CheckCounter(int* pbPlyrWin) {
    BOOL bPlayerDanger = (m_pPlayerPerson->GetHP() - m_pEnemyPerson->GetSkill((ESkill)5) / 8 <= 0) ? TRUE : FALSE;
    BOOL bEnemyDanger = (m_pEnemyPerson->GetHP() - m_pPlayerPerson->GetSkill((ESkill)5) / 8 <= 0) ? TRUE : FALSE;

    if (bPlayerDanger && bEnemyDanger) {
        return 0;
    }

    int anAttackPoint[4] = { 75, 40, 10, 5 };
    if (bPlayerDanger && m_nPlayerCounter < 4 && GetCrtRandMod(100) < anAttackPoint[m_nPlayerCounter]) {
        ++m_nPlayerCounter;
        *pbPlyrWin = 1;
        return 1;
    }
    if (bEnemyDanger && m_nEnemyCounter < 4 && GetCrtRandMod(100) < anAttackPoint[m_nEnemyCounter]) {
        ++m_nEnemyCounter;
        *pbPlyrWin = 0;
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140091510
void CCombatSingle::StepWalk(int nAct) {
    BOOL bPlayer = (nAct % 2 == 0) ? TRUE : FALSE;
    m_pPlayerChara->SetAction(0x12);
    m_pEnemyChara->SetAction(0x12);

    POINT posWalk = { 4, 0 };
    m_pPlayerChara->SetPos(m_pPlayerChara->GetPos() + posWalk);
    m_pEnemyChara->SetPos(m_pEnemyChara->GetPos() - posWalk);

    int nScrollX = m_pScreen->GetScrollX();
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            g_ViewManager.PumpMessage();
        }
        m_pPlayerChara->ForceNextFrame();
        m_pEnemyChara->ForceNextFrame();
        nScrollX += bPlayer ? -4 : 4;
        if (!m_pScreen->SetScrollX(nScrollX)) {
            break;
        }
    }

    m_pPlayerChara->SetPos(m_pPlayerChara->GetPos() - posWalk);
    m_pEnemyChara->SetPos(m_pEnemyChara->GetPos() + posWalk);
}

// FUNCTION: DK4HD 0x1400918c0
void CCombatSingle::PlayIntro() {
    m_pPlayerChara->SetAction(0x15);
    m_pPlayerChara->Pause();
    m_pEnemyChara->SetAction(0x15);
    m_pEnemyChara->Pause();

    int i;
    m_pScreen->ShowRandomMes(1, 45, g_anMsgSingleIntro1, GetEnemyDisplayName(m_pEnemyPerson));
    for (i = 0; i <= 15; ++i) {
        g_ViewManager.PumpMessage();
    }
    m_pScreen->ShowRandomMes(0, 30, g_anMsgSingleIntro2);
    for (i = 0; i <= 15; ++i) {
        g_ViewManager.PumpMessage();
    }

    m_pPlayerChara->Resume();
    m_pEnemyChara->Resume();
}
