#include "Base/UiLayout.h"

#include "CombatScreen.h"
#include "ViewManager.h"
#include "ScreenEffect.h"
#include "Base/Config.h"

#include <stdarg.h>

// External globals
extern CConfig g_Config;               // 0x144296780
extern CScreenEffect g_ScreenEffect;   // 0x14429f040
extern CViewManager g_ViewManager;     // 0x1442a9650

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
    char* GetBuffer();                        // 0x1402462e0
};
extern CRingStringBuffer g_RingStringBuffer;  // 0x14429fac0

class CForce {
public:
    virtual ~CForce();                // +0x00
    virtual void vfunc_08();          // +0x08
    virtual const char* GetName();    // +0x10

    uint8_t m_pad08[0x50];
};
static_assert(sizeof(CForce) == 0x58, "CForce size");

enum EForce;
enum EPerson;
enum ESkill;
enum ECondition;

class CForceElement {
public:
    EForce GetPlayerForceID() const;  // 0x14010ae00

    CForce* Get(int nForceID) {       // 0x14008c7e0
        return &m_aForces[nForceID];
    }
    CForce* GetPlayerForce() {        // 0x14008c890
        int nId = static_cast<int>(GetPlayerForceID());
        return &m_aForces[nId];
    }

    uint8_t m_pad00[0x08];
    CForce m_aForces[1];
};

class CPerson {
public:
    virtual ~CPerson();               // +0x00
    virtual void vfunc_08();          // +0x08
    virtual void vfunc_10();          // +0x10
    virtual void vfunc_18();          // +0x18
    virtual void vfunc_20();          // +0x20
    virtual void vfunc_28();          // +0x28
    virtual void vfunc_30();          // +0x30
    virtual void vfunc_38();          // +0x38
    virtual const char* GetName();    // +0x40
    virtual const char* GetShortName(); // +0x48

    EForce GetForce() const;          // 0x1401c8ef0
    int GetHP() const;                // 0x1401c8ff0
    EPerson GetID() const;            // 0x1401c9010
    int GetTotalLevel() const;        // 0x1401c92a0
    const char* GetMoodName() const;  // 0x1401c93f0
    ECondition GetCondition() const;  // 0x1401c9890
    const char* GetConditionName() const;// 0x1401c98e0
    int GetSkillRaw(ESkill nArg0, BOOL nArg1) const; // 0x1401c9dc0
    int GetSkill(ESkill nIdx) const;  // 0x1401c9fd0
    CSurface* CreateFaceSurface() const; // 0x1401cb210

    int GetMaxHP() const {            // 0x14008c810
        return GetMaxHPEx(0);
    }
    int GetMaxHPEx(int nArg) const {  // 0x14008c8f0
        return GetSkillRaw(static_cast<ESkill>(nArg), FALSE);
    }
};

// External helpers
extern CPerson* GetPerson(int nPersonID);                                                   // 0x14002fdc0
extern CForceElement* GetForceElement();                                                    // 0x1402a7c90
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);                                 // 0x1400308a0
extern POINT ScalePoint(POINT pt, BOOL bFlag);                                              // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bFlag);                                                 // 0x14002f050
extern SIZE MakeSize(int cx, int cy);                                                       // 0x1400360c0
extern POINT operator+(const POINT& a, const POINT& b);                                     // 0x14002c620
extern POINT operator-(const POINT& a, const POINT& b);                                     // 0x14002c590
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);      // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
extern int GetCrtRandMod(int nMax);                                                         // 0x140140ab0
extern void ExpandMessageText(char* pszDst, const char* pszSrc, CPerson* pSpeaker);         // 0x140145190
extern const char* GetMessageText(int nMsgId);                                              // 0x140146410
extern int SelectPersonMessageId(CPerson* pPerson, const int* panMsgTable);                 // 0x140146460
extern char* LongToString(int32_t nValue);                                                  // 0x140246370

#define MakeRectSize(pt, sz) MakeRectSize((pt), *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))
#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define MakePoint(x, y) (*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize((x), (y)))))
#define RandInt GetCrtRandMod

inline CForce* GetForce(int nForceID) { // 0x14008c7a0
    return GetForceElement()->Get(nForceID);
}

inline CForce* GetPlayerForce() { // 0x14008c850
    return GetForceElement()->GetPlayerForce();
}

static const POINT g_ptColorKeyZero = { 0, 0 }; // 0x140538278

BOOL DrawCombatNumber(CSurface* pDst, const char* pszNum, int nFontIdx, const POINT* pPos);
const char* GetEnemyDisplayName(CPerson* pPerson);

// FUNCTION: DK4HD 0x140085700
CCombatCrewScreen::CCombatCrewScreen()
    : m_aCrewPos{
        { 0x9A, 0x1AD },
        { 0x1AE, 0x200 },
        { 0x14F, 0x1E2 },
        { 0x152, 0x1E6 },
        { 0x205, 0x16 },
        { 0xBD, 0xFC },
        { 0xF1, 0xFC },
        { 0xBD, 0x12C },
        { 0x396, 0xFC },
        { 0x3CA, 0xFC },
        { 0x396, 0x12C },
        { 0x9B, 0xB0 },
        { 0x374, 0xB0 },
        { 0xB1, 0xC0 },
        { 0x38A, 0xC0 }
    }
    , m_aCrewSize{
        { 0x48A, 0x1F8 },
        { 0x25A, 0xAC },
        { 0x320, 0x190 },
        { 0x31B, 0x188 },
        { 0x1C2, 0x138 },
        { 0x30, 0x30 },
        { 0x30, 0x30 },
        { 0x30, 0x30 },
        { 0x30, 0x30 },
        { 0x30, 0x30 },
        { 0x30, 0x30 },
        { 0x1AE, 0x3E },
        { 0x1AE, 0x3E },
        { 0x180, 0x1E },
        { 0x180, 0x1E }
    }
{
}

// FUNCTION: DK4HD 0x140085c90
CCombatMesSprite::CCombatMesSprite()
    : m_aPos{
        { 0x136, 0x39 },
        { 0x163, 0x2DF },
        { 0x193, 0x2FE },
        { 0x193, 0x58 }
    }
    , m_aSize{
        { 0x326, 0xB2 },
        { 0x326, 0xB2 },
        { 0x29A, 0x74 },
        { 0x29B, 0x74 }
    }
{
    m_nTick = 0;
    m_nDuration = 0;
    m_pTextSprite = NULL;
}

// FUNCTION: DK4HD 0x140085f20
CCombatScreen::CCombatScreen()
    : m_aPos{
        { 0, 0 }
    }
    , m_aSize{
        { 0x780, 0x438 }
    }
{
    m_nMode = 0;
    m_pBackSurf = NULL;
}

// FUNCTION: DK4HD 0x1400860c0
CCombatSingleScreen::CCombatSingleScreen(CPerson* pPlayer, CPerson* pEnemy)
    : m_aSinglePos{
        { 0x2A, 0x1 },
        { 0x3F, 0x16 },
        { 0x49F, 0x291 },
        { 0x136, 0x39 },
        { 0x163, 0x2DF },
        { 0x142, 0x168 },
        { 0xA7, 0xF7 },
        { 0x48B, 0x27C },
        { 0x193, 0x2FE },
        { 0x193, 0x58 },
        { 0x466, 0x177 },
        { 0x466, 0x19A },
        { 0x466, 0x1BD },
        { 0x445, 0x1E6 },
        { 0x445, 0x20E },
        { 0x15C, 0x1A6 },
        { 0x15C, 0x1C9 },
        { 0x15C, 0x1EC },
        { 0x139, 0x214 },
        { 0x139, 0x23C },
        { 0xC2, 0x169 },
        { 0x3DA, 0x249 },
        { 0xF6, 0x1A6 },
        { 0xF6, 0x1C9 },
        { 0xF6, 0x1EA },
        { 0x403, 0x178 },
        { 0x403, 0x19B },
        { 0x403, 0x1BC },
        { 0x201, 0x168 }
    }
    , m_aSingleSize{
        { 0x10C, 0x158 },
        { 0xE0, 0x120 },
        { 0xE1, 0x120 },
        { 0x326, 0xB2 },
        { 0x326, 0xB2 },
        { 0x360, 0x100 },
        { 0x46A, 0x1BA },
        { 0x10C, 0x158 },
        { 0x29A, 0x74 },
        { 0x29B, 0x74 },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x88, 0x1C },
        { 0x88, 0x1C },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x88, 0x1C },
        { 0x88, 0x1C },
        { 0x118, 0x20 },
        { 0x118, 0x20 },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x54, 0x1C },
        { 0x1B2, 0x100 }
    }
{
    m_pPlayer = pPlayer;
    m_pEnemy = pEnemy;
    m_pPlayerStatus = NULL;
    m_pEnemyStatus = NULL;
    m_pPlayerMes = NULL;
    m_pEnemyMes = NULL;
    m_pDamage = NULL;
    m_nScrollX = 0;
}

// FUNCTION: DK4HD 0x140086b10
CDamageAnimeSprite::CDamageAnimeSprite() {
    m_nTick = 0;
}

// FUNCTION: DK4HD 0x140086c50
CEffectAnimeSprite::CEffectAnimeSprite() {
}

// FUNCTION: DK4HD 0x140086cb0
CCombatCrewScreen::~CCombatCrewScreen() {
}

// FUNCTION: DK4HD 0x140086d70
CCombatMesSprite::~CCombatMesSprite() {
}

// FUNCTION: DK4HD 0x140086e30
CCombatScreen::~CCombatScreen() {
}

// FUNCTION: DK4HD 0x140086ef0
CCombatSingleScreen::~CCombatSingleScreen() {
}

// FUNCTION: DK4HD 0x140086fb0
CDamageAnimeSprite::~CDamageAnimeSprite() {
}

// FUNCTION: DK4HD 0x140087070
CEffectAnimeSprite::~CEffectAnimeSprite() {
}

// FUNCTION: DK4HD 0x1400875b0
void CEffectAnimeSprite::Play() {
    g_ViewManager.SetLocked(TRUE);
    int nFrames = m_nFrameCount * m_nFrameInterval;
    for (int i = 0; i < nFrames; ++i) {
        g_ViewManager.PumpMessage();
    }
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x140087660
BOOL CCombatCrewScreen::Create(int nEnemyPersonId, BOOL bBoxMode) {
    CCombatScreen::Create(1);

    RECT rc;
    POINT pos = ScalePoint(m_aCrewPos[4], TRUE);
    SIZE size = ScaleSize(m_aCrewSize[4], TRUE);
    rc = MakeRectSize(pos, size);
    LoadG1TEx("CmScreen.dk4", 11, &rc, NULL, 0, 0);

    pos = ScalePoint(m_aCrewPos[11], TRUE);
    size = ScaleSize(m_aCrewSize[11], TRUE);
    rc = MakeRectSize(pos, size);
    LoadG1TEx("CmScreen.dk4", 12, &rc, NULL, 0, 0);

    pos = ScalePoint(m_aCrewPos[12], TRUE);
    size = ScaleSize(m_aCrewSize[12], TRUE);
    rc = MakeRectSize(pos, size);
    LoadG1TEx("CmScreen.dk4", 12, &rc, NULL, 0, 0);

    if (bBoxMode) {
        int y;
        CSurface* pTile = new CSurface();
        pTile->LoadFromFile("CmScreen.dk4", 5, 0, 0);

        RECT rc = ScaleRect(MakeRectSize(m_aCrewPos[0], m_aCrewSize[0]), TRUE);
        LoadG1TEx("CmScreen.dk4", 14, &rc, NULL, 0, 0);

        POINT posGrid = ScalePoint(MakePoint(0xD1, 0x1E5), TRUE);
        SIZE size = ScaleSize(MakeSize(0xD2, 0x62), TRUE);
        for (y = 0; y < 4; ++y) {
            for (int x = 0; x < 5; ++x) {
                POINT pos = posGrid + MakePoint(x * size.cx, y * size.cy);
                RECT rcDst = MakeRectSize(pos, size);
                CopyFrom(pTile, &rcDst, NULL);
            }
        }
        if (pTile != NULL) {
            pTile->Release();
            delete pTile;
            pTile = NULL;
        }
    } else {
        RECT rc = ScaleRect(MakeRectSize(m_aCrewPos[2], m_aCrewSize[2]), TRUE);
        CopyFrom(m_pBackSurf, &rc, NULL);
        rc = ScaleRect(MakeRectSize(m_aCrewPos[0], m_aCrewSize[0]), TRUE);
        m_pFrameSprite->Attach(rc, 0xD6, NULL);
    }

    int nEnemyForce = static_cast<int>(GetPerson(nEnemyPersonId)->GetForce());

    {
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize((const CSize*)&(const SIZE&)ScaleSize((SIZE{ 15, 30 }), TRUE));
        cWriter.SetTextColor(0xFFB0E2F5);

        POINT pos = ScalePoint(m_aCrewPos[13], TRUE);
        SIZE size = ScaleSize(m_aCrewSize[13], TRUE);
        RECT rc = MakeRectSize(pos, size);
        cWriter.SetPos(pos);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter(
            (nEnemyForce != 0x1A) ? GetForce(nEnemyForce)->GetName() : "\x8a\x43\x91\xaf",
            FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);

        pos = ScalePoint(m_aCrewPos[14], TRUE);
        size = ScaleSize(m_aCrewSize[14], TRUE);
        rc = MakeRectSize(pos, size);
        cWriter.SetPos(pos);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter(
            GetPlayerForce()->GetName(),
            FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);

        cWriter.InitArea();
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140088630
void CCombatMesSprite::Create(const POINT& ptPos, int nFlip) {
    m_nFlip = nFlip;
    LoadFromFile("CmScreen.dk4", 2, nFlip, 0);
    SIZE size = ScaleSize(m_aSize[0], TRUE);
    CSurfaceBase_SetColorKeyPoint(this, &g_ptColorKeyZero, -1);
    Attach(MakeRectSize(ptPos, size), 0xD7, NULL);

    m_pTextSprite = new CSurfaceSprite();
    m_pTextSprite->Create((const CSize*)&size);
    CSurface_FillRectColor(m_pTextSprite, NULL, 0x00FF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pTextSprite, &g_ptColorKeyZero, -1);
    m_pTextSprite->Attach(MakeRectSize(ptPos, size), 0xD7, NULL);
    m_pTextSprite->SetVisible(FALSE);
    SetVisible(FALSE);
}

// FUNCTION: DK4HD 0x140088a20
BOOL CCombatScreen::Create(int nMode) {
    m_nMode = nMode;
    POINT pos = ScalePoint(m_aPos[0], TRUE);
    SIZE size = ScaleSize(m_aSize[0], TRUE);
    RECT rc = MakeRectSize(pos, size);

    CSurface::Create((const CSize*)&size);
    LoadG1TEx("CmScreen.dk4", 13, &rc, NULL, 0, 0);
    Attach(rc, 0xD3, NULL);

    m_pOverlaySprite = new CSurfaceSprite();
    m_pOverlaySprite->Create((const CSize*)&size);
    m_pOverlaySprite->Attach(rc, 0xD8, NULL);

    int nBgIdx = (m_nMode == 0) ? 0 : 3;
    m_pFrameSprite = new CSurfaceSprite();
    m_pFrameSprite->LoadFromFile("CmScreen.dk4", nBgIdx, 0, 0);

    m_pBackSurf = new CSurface();
    m_pBackSurf->LoadFromFile("CmScreen.dk4", nBgIdx + 1, 0, 0);

    return TRUE;
}

// FUNCTION: DK4HD 0x140088f50
BOOL CCombatSingleScreen::Create() {
    CCombatScreen::Create(0);

    m_sizeBg = ScaleSize(m_aSingleSize[5], TRUE);
    m_sizeViewport = ScaleSize(m_aSingleSize[28], TRUE);
    m_ptViewport = ScalePoint(m_aSinglePos[28], TRUE);
    m_nScrollX = (m_sizeBg.cx - m_sizeViewport.cx) / 2;
    UpdateBackground();

    POINT pos = ScalePoint(m_aSinglePos[6], TRUE);
    SIZE size = ScaleSize(m_aSingleSize[6], TRUE);
    RECT rc = MakeRectSize(pos, size);
    m_pFrameSprite->Attach(rc, 0xD6, NULL);

    {
        CSurfaceTextArea cWriter(m_pOverlaySprite);
        cWriter.SetFontSize((const CSize*)&(const SIZE&)ScaleSize((SIZE{ 16, 32 }), TRUE));

        pos = ScalePoint(m_aSinglePos[20], TRUE);
        size = ScaleSize(m_aSingleSize[20], TRUE);
        cWriter.SetRect(MakeRectSize(pos, size));
        cWriter.SetPos(pos);
        cWriter.DrawTextCenter(GetEnemyDisplayName(m_pEnemy), FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);

        pos = ScalePoint(m_aSinglePos[21], TRUE);
        size = ScaleSize(m_aSingleSize[21], TRUE);
        cWriter.SetRect(MakeRectSize(pos, size));
        cWriter.SetPos(pos);
        cWriter.DrawTextCenter(m_pPlayer->GetName(), FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
    }

    size = ScaleSize(*(const SIZE*)&(const POINT&)((m_aSinglePos[19] + *reinterpret_cast<const POINT*>(&m_aSingleSize[19])) - m_aSinglePos[22]), TRUE);

    m_pEnemyStatus = new CSurfaceSprite();
    m_pEnemyStatus->Create((const CSize*)&size);
    CSurface_FillRectColor(m_pEnemyStatus, NULL, 0x00FF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pEnemyStatus, &g_ptColorKeyZero, -1);
    pos = ScalePoint(m_aSinglePos[22], TRUE);
    m_pEnemyStatus->Attach(MakeRectSize(pos, size), 0xD7, NULL);

    m_pPlayerStatus = new CSurfaceSprite();
    m_pPlayerStatus->Create((const CSize*)&size);
    CSurface_FillRectColor(m_pPlayerStatus, NULL, 0x00FF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pPlayerStatus, &g_ptColorKeyZero, -1);
    pos = ScalePoint(m_aSinglePos[25], TRUE);
    m_pPlayerStatus->Attach(MakeRectSize(pos, size), 0xD7, NULL);

    UpdateHP(TRUE);
    UpdateHP(FALSE);

    m_pPlayerMes = new CCombatMesSprite();
    pos = ScalePoint(m_aSinglePos[4], TRUE);
    m_pPlayerMes->Create(pos, 1);

    m_pEnemyMes = new CCombatMesSprite();
    pos = ScalePoint(m_aSinglePos[3], TRUE);
    m_pEnemyMes->Create(pos, 0);

    m_pDamage = new CDamageAnimeSprite();
    m_pDamage->Create();

    pos = ScalePoint(m_aSinglePos[2], TRUE);
    size = ScaleSize(m_aSingleSize[2], TRUE);
    RECT rcDst = MakeRectSize(pos, size);
    CSurface* pFace = m_pPlayer->CreateFaceSurface();
    m_pOverlaySprite->CopyFrom(pFace, &rcDst, NULL);
    if (pFace != NULL) {
        pFace->Release();
        delete pFace;
        pFace = NULL;
    }

    pos = ScalePoint(m_aSinglePos[1], TRUE);
    size = ScaleSize(m_aSingleSize[1], TRUE);
    rcDst = MakeRectSize(pos, size);
    pFace = m_pEnemy->CreateFaceSurface();
    m_pOverlaySprite->CopyFrom(pFace, &rcDst, NULL);
    if (pFace != NULL) {
        pFace->Release();
        delete pFace;
        pFace = NULL;
    }

    pos = ScalePoint(m_aSinglePos[7], TRUE);
    size = ScaleSize(m_aSingleSize[7], TRUE);
    RECT rcFrame = MakeRectSize(pos, size);
    CSurface* pFrame = new CSurface();
    pFrame->LoadFromFile("FirstGrp.dk4", 0, 0, 0);
    m_pOverlaySprite->CopyFrom(pFrame, &rcFrame, NULL);
    if (pFrame != NULL) {
        pFrame->Release();
        delete pFrame;
        pFrame = NULL;
    }

    pos = ScalePoint(m_aSinglePos[0], TRUE);
    size = ScaleSize(m_aSingleSize[0], TRUE);
    rcFrame = MakeRectSize(pos, size);
    pFrame = new CSurface();
    pFrame->LoadFromFile("FirstGrp.dk4", 0, 0, 0);
    m_pOverlaySprite->CopyFrom(pFrame, &rcFrame, NULL);
    if (pFrame != NULL) {
        pFrame->Release();
        delete pFrame;
        pFrame = NULL;
    }

    return TRUE;
}

// FUNCTION: DK4HD 0x14008a5b0
BOOL CDamageAnimeSprite::Create() {
    SIZE size = ScaleSize((SIZE{ 0x4C, 0x1C }), TRUE);
    CSurface::Create((const CSize*)&size);
    CSurface_FillRectColor(this, NULL, 0x00FF00FF);
    CSurfaceBase_SetColorKeyPoint(this, &g_ptColorKeyZero, -1);
    Attach(MakeRect(g_ptColorKeyZero, *(const POINT*)&size), 0xD7, NULL);
    SetVisible(FALSE);
    return TRUE;
}

// FUNCTION: DK4HD 0x14008a770
BOOL CEffectAnimeSprite::Create(int nType, const POINT& ptPos, int nPriority) {
    m_nType = nType;
    CAnimeSprite::Init();
    SIZE size = MakeSize(0x100, 0xB0);
    CAnimeSprite::Attach(MakeRectSize(ptPos, ScaleSize(size, TRUE)), nPriority);

    m_pSurface = new CSurface();
    m_pSurface->LoadFromFile("CmScreen.dk4", nType + 8, 0, 0);
    CSurfaceBase_SetColorKeyPoint(m_pSurface, &g_ptColorKeyZero, -1);
    int nHeight = m_pSurface->GetSize().cy;
    SetSrcRect(MakeRect(g_ptColorKeyZero, *(const POINT*)&size));
    m_nDivCount = nHeight / size.cy;
    if (m_nDivCount == 0) {
        CAnimeSprite::Destroy();
    }

    int s_anAnime[23] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
        12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22
    };
    m_nFrameCount = m_nDivCount;
    m_nFrameInterval = (m_nType == 0) ? 3 : 2;
    SetPatternTable(s_anAnime);
    return TRUE;
}

// FUNCTION: DK4HD 0x14008ac30
void CCombatCrewScreen::Release() {
    CCombatScreen::Release();
}

// FUNCTION: DK4HD 0x14008ac70
void CCombatMesSprite::Release() {
    if (m_pTextSprite != NULL) {
        m_pTextSprite->Release();
        m_pTextSprite->Detach();
        delete m_pTextSprite;
        m_pTextSprite = NULL;
    }
    CSurface::Release();
    Detach();
}

// FUNCTION: DK4HD 0x14008add0
void CCombatScreen::Release() {
    if (m_pFrameSprite != NULL) {
        m_pFrameSprite->Release();
        m_pFrameSprite->Detach();
        delete m_pFrameSprite;
        m_pFrameSprite = NULL;
    }
    if (m_pOverlaySprite != NULL) {
        m_pOverlaySprite->Release();
        m_pOverlaySprite->Detach();
        delete m_pOverlaySprite;
        m_pOverlaySprite = NULL;
    }
    if (m_pBackSurf != NULL) {
        m_pBackSurf->Release();
        delete m_pBackSurf;
        m_pBackSurf = NULL;
    }
    Detach();
    CSurface::Release();
}

// FUNCTION: DK4HD 0x14008b120
void CCombatSingleScreen::Release() {
    if (m_pPlayerStatus != NULL) {
        m_pPlayerStatus->Release();
        m_pPlayerStatus->Detach();
        delete m_pPlayerStatus;
        m_pPlayerStatus = NULL;
    }
    if (m_pEnemyStatus != NULL) {
        m_pEnemyStatus->Release();
        m_pEnemyStatus->Detach();
        delete m_pEnemyStatus;
        m_pEnemyStatus = NULL;
    }
    if (m_pPlayerMes != NULL) {
        m_pPlayerMes->Release();
        m_pPlayerMes->Detach();
        delete m_pPlayerMes;
        m_pPlayerMes = NULL;
    }
    if (m_pEnemyMes != NULL) {
        m_pEnemyMes->Release();
        m_pEnemyMes->Detach();
        delete m_pEnemyMes;
        m_pEnemyMes = NULL;
    }
    if (m_pDamage != NULL) {
        m_pDamage->Release();
        delete m_pDamage;
        m_pDamage = NULL;
    }
    CCombatScreen::Release();
}

// FUNCTION: DK4HD 0x14008b680
void CDamageAnimeSprite::Release() {
    CSurface::Release();
    Detach();
}

// FUNCTION: DK4HD 0x14008b6f0
void CEffectAnimeSprite::Destroy() {
    CAnimeSprite::Destroy();
}

// FUNCTION: DK4HD 0x14008b730
void CCombatSingleScreen::UpdateBackground() {
    SIZE size = m_sizeViewport;
    RECT rcDst = MakeRectSize(m_ptViewport, size);
    RECT rcSrc = MakeRectSize(MakePoint(m_nScrollX, 0), size);
    CopyFrom(m_pBackSurf, &rcDst, &rcSrc);
    Invalidate();
}

// FUNCTION: DK4HD 0x14008b940
BOOL DrawCombatNumber(CSurface* pDst, const char* pszNum, int nFontIdx, const POINT* pPos) {
    return g_ScreenEffect.DrawNumber(pDst, pszNum, nFontIdx, pPos);
}

// FUNCTION: DK4HD 0x14008b9b0
void CCombatSingleScreen::DrawStatusBox(CSurfaceSprite* pSprite, CPerson* pPerson) {
    CSurface_FillRectColor(pSprite, NULL, 0x00FF00FF);

    CSurfaceTextArea cWriter(pSprite);
    cWriter.SetFontSize((const CSize*)&(const SIZE&)ScaleSize((SIZE{ 14, 28 }), TRUE));
    cWriter.SetTextColor(0xFFEAEAEA);

    POINT pos = ScalePoint(m_aSinglePos[22] - m_aSinglePos[22], TRUE);
    cWriter.SetPos(pos);
    cWriter.Printf("\x83\x8c\x83\x78\x83\x8b");

    pos = ScalePoint(m_aSinglePos[23] - m_aSinglePos[22], TRUE);
    cWriter.SetPos(pos);
    cWriter.Printf("\x8c\x95\x93\xac\x8f\x70");

    pos = ScalePoint(m_aSinglePos[24] - m_aSinglePos[22], TRUE);
    cWriter.SetPos(pos);
    cWriter.Printf("HP");

    cWriter.SetTextColor(0xFFB0E2F5);

    pos = ScalePoint(m_aSinglePos[15] - m_aSinglePos[22], TRUE);
    SIZE size = ScaleSize(m_aSingleSize[15], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawTextRight(LongToString(pPerson->GetTotalLevel()), NULL);

    pos = ScalePoint(m_aSinglePos[16] - m_aSinglePos[22], TRUE);
    size = ScaleSize(m_aSingleSize[16], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawTextRight(LongToString(pPerson->GetSkill(static_cast<ESkill>(5))), NULL);

    cWriter.InitArea();

    pos = ScalePoint(m_aSinglePos[19] - m_aSinglePos[22], TRUE);
    cWriter.SetPos(pos);
    cWriter.DrawText(pPerson->GetMoodName(), FALSE, NULL);

    int nHpPercent = (pPerson->GetHP() * 100) / pPerson->GetMaxHP();
    if (nHpPercent < 20) {
        cWriter.SetTextColor(0xFF0000FF);
    } else if (nHpPercent < 50) {
        cWriter.SetTextColor(0xFF00FFFF);
    }

    pos = ScalePoint(m_aSinglePos[17] - m_aSinglePos[22], TRUE);
    size = ScaleSize(m_aSingleSize[17], TRUE);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.DrawTextRight(LongToString(pPerson->GetHP()), NULL);

    cWriter.InitArea();

    switch (static_cast<int>(pPerson->GetCondition())) {
    case 2:
        cWriter.SetTextColor(0xFF00FFFF);
        break;
    case 3:
        cWriter.SetTextColor(0xFF0000FF);
        break;
    default:
        cWriter.SetTextColor(0xFFB0E2F5);
        break;
    }

    pos = ScalePoint(m_aSinglePos[18] - m_aSinglePos[22], TRUE);
    cWriter.SetPos(pos);
    cWriter.DrawText(pPerson->GetConditionName(), FALSE, NULL);

    pSprite->Invalidate();
}

// FUNCTION: DK4HD 0x14008c420
void CCombatSingleScreen::UpdateHP(BOOL bPlayer) {
    if (bPlayer) {
        DrawStatusBox(m_pPlayerStatus, m_pPlayer);
    } else {
        DrawStatusBox(m_pEnemyStatus, m_pEnemy);
    }
}

// FUNCTION: DK4HD 0x14008c4d0
void CCombatMesSprite::Update() {
    if (IsDrawable()) {
        if (++m_nTick >= m_nDuration) {
            SetVisible(FALSE);
            m_pTextSprite->SetVisible(FALSE);
        }
    }
}

// FUNCTION: DK4HD 0x14008c5e0
void CDamageAnimeSprite::Update() {
    if (++m_nTick <= 15) {
        SetPos(CModelFlatSprite::GetPos() + MakePoint(RandInt(3) * 2 - 2, -2));
    } else {
        SetVisible(FALSE);
    }
}

// FUNCTION: DK4HD 0x14008c720
const char* GetEnemyDisplayName(CPerson* pPerson) {
    if (static_cast<int>(pPerson->GetID()) >= 0x27 && static_cast<int>(pPerson->GetID()) <= 0x38) {
        return pPerson->GetShortName();
    }
    return pPerson->GetName();
}

// FUNCTION: DK4HD 0x14008c990
BOOL CCombatSingleScreen::SetScrollX(int nScrollX) {
    BOOL bInRange = (nScrollX > 0 && nScrollX < m_sizeBg.cx - m_sizeViewport.cx);
    m_nScrollX = Clamp<int>(0, nScrollX, m_sizeBg.cx - m_sizeViewport.cx);
    UpdateBackground();
    return bInRange;
}

// FUNCTION: DK4HD 0x14008ca90
void CCombatSingleScreen::ShowDamage(BOOL bPlayer, int nDamage) {
    if (m_pDamage != NULL) {
        m_pDamage->Show(bPlayer, nDamage);
    }
}

// FUNCTION: DK4HD 0x14008cb00
void CDamageAnimeSprite::Show(int nSide, int nDamage) {
    CSurface_FillRectColor(this, NULL, 0x00FF00FF);
    char* pszNum = g_RingStringBuffer.Format("%d", nDamage);
    DrawCombatNumber(this, pszNum, 0, NULL);
    m_nTick = 0;
    POINT pos = ScalePoint(MakePoint(nSide ? 0x290 : 0x2EB, 0x1B2), TRUE);
    SetPos(pos);
    SetVisible(TRUE);
}

// FUNCTION: DK4HD 0x14008cca0
void CCombatMesSprite::Show(const char* pszText, int nDuration) {
    m_nTick = 0;
    m_nDuration = nDuration;
    SetVisible(TRUE);
    CSurface_FillRectColor(m_pTextSprite, NULL, 0x00FF00FF);
    m_pTextSprite->SetVisible(TRUE);

    POINT pos = ScalePoint(m_aPos[3] - m_aPos[0], TRUE);
    if (m_nFlip) {
        pos.x = ScalePoint(*reinterpret_cast<const POINT*>(&m_aSize[0]) - *reinterpret_cast<const POINT*>(&m_aSize[3]), TRUE).x - pos.x;
    }
    SIZE size = ScaleSize(m_aSize[3], TRUE);

    char* pszBuf = g_RingStringBuffer.GetBuffer();
    ExpandMessageText(pszBuf, pszText, NULL);

    CSurfaceTextArea cWriter(m_pTextSprite);
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.SetMargin((const CSize*)&(const SIZE&)MakeSize(0, 2));
    cWriter.SetFontSize((const CSize*)&(const SIZE&)ScaleSize((SIZE{ 16, 32 }), TRUE));
    cWriter.SetTextColor(0xFF191919);
    cWriter.DrawText(pszBuf, FALSE, NULL);
}

// FUNCTION: DK4HD 0x14008d0e0
void CCombatSingleScreen::ShowRandomMes(BOOL bPlayer, int nDuration, const int* panMsgTable, ...) {
    va_list vl;
    va_start(vl, panMsgTable);
    char* pszBuf = g_RingStringBuffer.GetBuffer();
    wvsprintfA(pszBuf, GetMessageText(SelectPersonMessageId(bPlayer ? m_pPlayer : m_pEnemy, panMsgTable)), vl);
    ShowMessage(bPlayer, pszBuf, nDuration);
    va_end(vl);
}

// FUNCTION: DK4HD 0x14008d1f0
void CCombatSingleScreen::ShowMessage(BOOL bPlayer, const char* pszText, int nDuration) {
    if (bPlayer) {
        m_pPlayerMes->Show(pszText, nDuration);
    } else {
        m_pEnemyMes->Show(pszText, nDuration);
    }
}

// FUNCTION: DK4HD 0x14008d280
void ShowCombatStartBanner(POINT ptPos, int nPriority) {
    CSurfaceSprite* pSprite = new CSurfaceSprite();
    pSprite->LoadFromFile("CmScreen.dk4", 10, 0, 0);

    SIZE size = ScaleSize((SIZE{ 0x25A, 0xAC }), TRUE);
    if (ptPos.x < 0) {
        ptPos.x = (g_Config.m_nScreenWidth - size.cx) / 2;
    }
    if (ptPos.y < 0) {
        ptPos.y = (g_Config.m_nScreenHeight - size.cy) / 2;
    }

    POINT start = MakePoint(ptPos.x, -size.cy);
    CSurfaceBase_SetColorKeyPoint(pSprite, &g_ptColorKeyZero, -1);
    pSprite->Attach(MakeRectSize(start, size), nPriority, NULL);

    g_ViewManager.SetLocked(TRUE);

    POINT end = MakePoint(start.x, ptPos.y);
    int i;
    for (i = 0; i <= 15; ++i) {
        pSprite->SetPos(LerpPoint(start, end, i, 15));
        g_ViewManager.PumpMessage();
    }
    for (i = 0; i <= 15; ++i) {
        g_ViewManager.PumpMessage();
    }

    start = end;
    end = MakePoint(start.x, g_Config.m_nScreenHeight + size.cy);
    for (i = 0; i <= 15; ++i) {
        pSprite->SetPos(LerpPoint(start, end, i, 15));
        g_ViewManager.PumpMessage();
    }

    g_ViewManager.SetLocked(FALSE);

    if (pSprite != NULL) {
        pSprite->Release();
        pSprite->Detach();
        delete pSprite;
        pSprite = NULL;
    }
}
