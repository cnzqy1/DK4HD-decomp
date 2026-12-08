#pragma once

#include "Character.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CPerson;

class CCombatScreen : public CSurfaceSprite {
public:
    CCombatScreen();                          // 0x140085f20
    virtual ~CCombatScreen();                 // 0x140086e30

    virtual void Release();                   // 0x14008add0

    BOOL Create(int nMode);                   // 0x140088a20

    POINT m_aPos[1];                          // +0x98
    SIZE m_aSize[1];                          // +0xA0
    int m_nMode;                              // +0xA8
    int m_nPadAC;                             // +0xAC
    CSurface* m_pBackSurf;                    // +0xB0
    CSurfaceSprite* m_pFrameSprite;           // +0xB8
    CSurfaceSprite* m_pOverlaySprite;         // +0xC0
};
static_assert(sizeof(CCombatScreen) == 0x120, "CCombatScreen size");
static_assert(offsetof(CCombatScreen, m_aPos) == 0x98, "CCombatScreen::m_aPos");
static_assert(offsetof(CCombatScreen, m_nMode) == 0xA8, "CCombatScreen::m_nMode");
static_assert(offsetof(CCombatScreen, m_pBackSurf) == 0xB0, "CCombatScreen::m_pBackSurf");
static_assert(offsetof(CCombatScreen, m_pFrameSprite) == 0xB8, "CCombatScreen::m_pFrameSprite");
static_assert(offsetof(CCombatScreen, m_pOverlaySprite) == 0xC0, "CCombatScreen::m_pOverlaySprite");

class CCombatCrewScreen : public CCombatScreen {
public:
    CCombatCrewScreen();                      // 0x140085700
    virtual ~CCombatCrewScreen();             // 0x140086cb0

    virtual void Release();                   // 0x14008ac30

    BOOL Create(int nEnemyPersonId, BOOL bBoxMode); // 0x140087660

    POINT m_aCrewPos[15];                     // +0xC8
    SIZE m_aCrewSize[15];                     // +0x140
};
static_assert(sizeof(CCombatCrewScreen) == 0x210, "CCombatCrewScreen size");
static_assert(offsetof(CCombatCrewScreen, m_aCrewPos) == 0xC8, "CCombatCrewScreen::m_aCrewPos");
static_assert(offsetof(CCombatCrewScreen, m_aCrewSize) == 0x140, "CCombatCrewScreen::m_aCrewSize");

class CCombatMesSprite : public CSurfaceSprite {
public:
    CCombatMesSprite();                       // 0x140085c90
    virtual ~CCombatMesSprite();              // 0x140086d70

    virtual void Release();                   // 0x14008ac70
    virtual void Update();                    // 0x14008c4d0

    void Create(const POINT& ptPos, int nFlip);          // 0x140088630
    void Show(const char* pszText, int nDuration);       // 0x14008cca0

    POINT m_aPos[4];                          // +0x98
    SIZE m_aSize[4];                          // +0xB8
    int m_nTick;                              // +0xD8
    int m_nDuration;                          // +0xDC
    int m_nFlip;                              // +0xE0
    int m_nPadE4;                             // +0xE4
    CSurfaceSprite* m_pTextSprite;            // +0xE8
};
static_assert(sizeof(CCombatMesSprite) == 0x148, "CCombatMesSprite size");
static_assert(offsetof(CCombatMesSprite, m_nTick) == 0xD8, "CCombatMesSprite::m_nTick");
static_assert(offsetof(CCombatMesSprite, m_pTextSprite) == 0xE8, "CCombatMesSprite::m_pTextSprite");

class CDamageAnimeSprite : public CSurfaceSprite {
public:
    CDamageAnimeSprite();                     // 0x140086b10
    virtual ~CDamageAnimeSprite();            // 0x140086fb0

    virtual void Release();                   // 0x14008b680
    virtual void Update();                    // 0x14008c5e0

    BOOL Create();                            // 0x14008a5b0
    void Show(int nSide, int nDamage);        // 0x14008cb00

    int m_nTick;                              // +0x98
    int m_nUnused9C[3];                       // +0x9C
};
static_assert(sizeof(CDamageAnimeSprite) == 0x100, "CDamageAnimeSprite size");
static_assert(offsetof(CDamageAnimeSprite, m_nTick) == 0x98, "CDamageAnimeSprite::m_nTick");

class CEffectAnimeSprite : public CAnimeSprite {
public:
    CEffectAnimeSprite();                     // 0x140086c50
    virtual ~CEffectAnimeSprite();            // 0x140087070

    BOOL Create(int nType, const POINT& ptPos, int nPriority); // 0x14008a770
    void Play();                              // 0x1400875b0
    void Destroy();                           // 0x14008b6f0

    int m_nType;                              // +0x80
    int m_nPad84;                             // +0x84
};
static_assert(sizeof(CEffectAnimeSprite) == 0x88, "CEffectAnimeSprite size");
static_assert(offsetof(CEffectAnimeSprite, m_nType) == 0x80, "CEffectAnimeSprite::m_nType");

class CCombatSingleScreen : public CCombatScreen {
public:
    CCombatSingleScreen(CPerson* pPlayer, CPerson* pEnemy); // 0x1400860c0
    virtual ~CCombatSingleScreen();           // 0x140086ef0

    virtual void Release();                   // 0x14008b120

    BOOL Create();                            // 0x140088f50
    void UpdateBackground();                  // 0x14008b730
    void DrawStatusBox(CSurfaceSprite* pSprite, CPerson* pPerson); // 0x14008b9b0
    void UpdateHP(BOOL bPlayer);              // 0x14008c420
    BOOL SetScrollX(int nScrollX);            // 0x14008c990
    void ShowDamage(BOOL bPlayer, int nDamage); // 0x14008ca90
    void ShowRandomMes(BOOL bPlayer, int nDuration, const int* panMsgTable, ...); // 0x14008d0e0
    void ShowMessage(BOOL bPlayer, const char* pszText, int nDuration); // 0x14008d1f0

    int GetScrollX() const { return m_nScrollX; }

    POINT m_aSinglePos[29];                   // +0xC8
    SIZE m_aSingleSize[29];                   // +0x1B0
    SIZE m_sizeBg;                            // +0x298
    SIZE m_sizeViewport;                      // +0x2A0
    POINT m_ptViewport;                       // +0x2A8
    CPerson* m_pPlayer;                       // +0x2B0
    CPerson* m_pEnemy;                        // +0x2B8
    CSurfaceSprite* m_pPlayerStatus;          // +0x2C0
    CSurfaceSprite* m_pEnemyStatus;           // +0x2C8
    CCombatMesSprite* m_pPlayerMes;           // +0x2D0
    CCombatMesSprite* m_pEnemyMes;            // +0x2D8
    CDamageAnimeSprite* m_pDamage;            // +0x2E0
    int m_nScrollX;                           // +0x2E8
    int m_nPad2EC;                            // +0x2EC
};
static_assert(sizeof(CCombatSingleScreen) == 0x348, "CCombatSingleScreen size");
static_assert(offsetof(CCombatSingleScreen, m_aSinglePos) == 0xC8, "CCombatSingleScreen::m_aSinglePos");
static_assert(offsetof(CCombatSingleScreen, m_aSingleSize) == 0x1B0, "CCombatSingleScreen::m_aSingleSize");
static_assert(offsetof(CCombatSingleScreen, m_sizeBg) == 0x298, "CCombatSingleScreen::m_sizeBg");
static_assert(offsetof(CCombatSingleScreen, m_pPlayer) == 0x2B0, "CCombatSingleScreen::m_pPlayer");
static_assert(offsetof(CCombatSingleScreen, m_pDamage) == 0x2E0, "CCombatSingleScreen::m_pDamage");
static_assert(offsetof(CCombatSingleScreen, m_nScrollX) == 0x2E8, "CCombatSingleScreen::m_nScrollX");

void ShowCombatStartBanner(POINT ptPos, int nPriority); // 0x14008d280

#pragma warning(pop)
