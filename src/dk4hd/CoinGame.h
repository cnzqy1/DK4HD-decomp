#pragma once

#include "Base/BaseTypes.h"
#include "Base/SurfaceSprite.h"
#include "View.h"

#ifndef DK4_CSURFACESPRITEVIEW_DEFINED
#define DK4_CSURFACESPRITEVIEW_DEFINED

#pragma warning(push)
#pragma warning(disable: 4250)
class CModelFlatSpriteView : public virtual CModelFlatSprite, public virtual CRectView {
public:
    CModelFlatSpriteView();
    virtual ~CModelFlatSpriteView();
    virtual BOOL Draw(CRenderTarget* pTarget);
    virtual void OnOpen();
    virtual void OnClose();
    virtual BOOL HitTest(const POINT& pos);
    virtual void OnMove();

    int64_t m_padMfsv0;
    int64_t m_padMfsv1;
};
static_assert(sizeof(CModelFlatSpriteView) == 0x110, "CModelFlatSpriteView size");

class CSurfaceSpriteView : public CModelFlatSpriteView, public CSurfaceSprite {
public:
    CSurfaceSpriteView();
    virtual ~CSurfaceSpriteView();
    virtual void Release();

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent); // 0x14024c950
};
static_assert(sizeof(CSurfaceSpriteView) == 0x1A8, "CSurfaceSpriteView size");
#pragma warning(pop)

#endif // DK4_CSURFACESPRITEVIEW_DEFINED

#pragma warning(push)
#pragma warning(disable: 4250)
class CBlinkSurfaceSprite : public CSurfaceSprite {
public:
    CBlinkSurfaceSprite();                     // 0x140078a20
    virtual ~CBlinkSurfaceSprite();            // 0x140079250
    virtual BOOL Draw(CRenderTarget* pTarget); // 0x14007b8a0
    virtual void Update();                     // 0x14007cd40

    BOOL Create();                             // 0x140079a20

    int m_nBlinkCount; // +0x98
};
static_assert(sizeof(CBlinkSurfaceSprite) == 0xF8, "CBlinkSurfaceSprite size");
#pragma warning(pop)

class CCoinSprite : public CModelFlatSprite {
public:
    CCoinSprite(int nPriority, CSurfaceBase* pSurface, int nPos, const int* pnMoveCount); // 0x140079060
    virtual ~CCoinSprite();            // 0x140079460
    virtual void Update();             // 0x14007d320
    virtual CSurfaceBase* GetSurface() { return m_pSurface; } // 0x14007d5f0

    int GetColor() const { return m_nInitPos % 2; }    // 0x14007d500
    int GetPosIndex() const { return m_nPos; }         // 0x14007d580

    void Move(int nDelta);             // 0x14007e5c0
    void SetPosIndex(int nPos);        // 0x14007e640
    void Reset();                      // 0x14007e8d0

    CSurfaceBase* m_pSurface;   // +0x50
    int           m_nInitPos;   // +0x58
    int           m_nPos;       // +0x5C
    const int*    m_pnMoveCount;// +0x60
    POINT         m_ptTarget;   // +0x68
};
static_assert(sizeof(CCoinSprite) == 0x70, "CCoinSprite size");

#pragma warning(push)
#pragma warning(disable: 4250)
class CCoinGameView : public CSurfaceSpriteView {
public:
    CCoinGameView();                                                           // 0x140078b60
    virtual ~CCoinGameView();                                                  // 0x140079310
    virtual void Release();                                                    // 0x14007b4f0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14007b970
    virtual void Update();                                                     // 0x14007cdd0
    virtual CView* GetCancelView();                                            // 0x14007d470

    BOOL Init();                       // 0x140079bb0
    BOOL CreateButtons();              // 0x14007a580
    CCoinSprite* GetCoin(int nIdx);    // 0x14007d520
    int GetTurnCount() const { return m_nTurnCount; } // 0x14007d560
    void Explain();                    // 0x14007d620
    BOOL IsOverLimit();                // 0x14007e3a0
    BOOL IsClear();                    // 0x14007e450
    void ResetCoins();                 // 0x14007e790
    void Reset();                      // 0x14007e960

    POINT           m_aptPos[8];       // +0xB0
    POINT           m_aptSize[8];      // +0xF0
    CSurface*       m_pCoinSurface0;   // +0x130
    CSurface*       m_pCoinSurface1;   // +0x138
    int             m_nSelect;         // +0x140
    int             m_nLeftMove;       // +0x144
    int             m_nRightMove;      // +0x148
    CCoinSprite*    m_apCoin[5];       // +0x150
    int             m_nMoveCount;      // +0x178
    int             m_nActiveMask;     // +0x17C
    int             m_nTurnCount;      // +0x180
    CSurfaceSprite* m_pFrameSprite;    // +0x188
};
static_assert(sizeof(CCoinGameView) == 0x288, "CCoinGameView size");
#pragma warning(pop)

BOOL RunCoinGame();                    // 0x140079750
