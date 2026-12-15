#pragma once

#include "View.h"

class CDeckShipView;
class CCharacter;
class CSurfaceSprite;

enum EShipCabin {
    SHIPCABIN_MIN     = 0,
    NUM_SHIPCABIN     = 0x1F,
    INVALID_SHIPCABIN = 0x20,
};

class CRatGameView : public CView {
public:
    CRatGameView();
    virtual ~CRatGameView();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual void Release();

    BOOL Init();
    void PlayLoop();
    void DrawRemainCount();
    void PlaceInitialRats();
    BOOL HasRatInCabin(EShipCabin eShipCabin);
    void MoveRat(int nRatIndex);
    BOOL Run();
    void ShowStartCountdown();

    CDeckShipView*  m_pDeckShipView;     // +0x80
    CCharacter*     m_apRatChara[20];    // +0x88
    EShipCabin      m_aeRatCabin[20];    // +0x128
    int             m_nRatMax;           // +0x178
    int             m_nRatRemain;        // +0x17C
    DWORD           m_dwPauseTime;       // +0x180
    CSurfaceSprite* m_pTimerSprite;      // +0x188
    CSurfaceSprite* m_pRemainSprite;     // +0x190
};
static_assert(sizeof(CRatGameView) == 0x198, "CRatGameView size");

BOOL RunRatGame();
