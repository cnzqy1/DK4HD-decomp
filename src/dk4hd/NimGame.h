#pragma once

#include "SurfaceSpriteView.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CPerson;

class CCoinView : public CSurfaceSpritePushButton {
public:
    CCoinView();                                                               // 0x14017fbc0
    virtual ~CCoinView();                                                      // 0x1401802d0

    virtual void Release();                                                    // 0x140181b10
    virtual void Update();                                                     // 0x140182020

    BOOL Create(const POINT& pos, intptr_t nId, CView* pParent);               // 0x140180be0

    int GetState() const { return m_nState; }                                  // 0x140182210
    BOOL IsMoving() const { return m_bMoving; }                                // 0x140182900
    void SetState(int nState) { m_nState = nState; }                           // 0x140182e70

    void StartMove(const POINT& ptStart, const POINT& ptEnd, int nFrames);     // 0x140182920
    void MoveTo(const POINT& ptEnd, int nFrames);                              // 0x1401829b0
    void ReturnToOrigin(int nFrames);                                          // 0x140182a60

    int m_nState;           // +0xF0
    POINT m_ptOrigin;       // +0xF4
    BOOL m_bMoving;         // +0xFC
    POINT m_ptStart;        // +0x100
    POINT m_ptEnd;          // +0x108
    int m_nMoveCur;         // +0x110
    int m_nMoveMax;         // +0x114
    CSurface* m_pSurfFront; // +0x118
    CSurface* m_pSurfBack;  // +0x120
};
static_assert(sizeof(CCoinView) == 0x240, "CCoinView size");
static_assert(offsetof(CCoinView, m_nState) == 0xF0, "CCoinView::m_nState");
static_assert(offsetof(CCoinView, m_ptOrigin) == 0xF4, "CCoinView::m_ptOrigin");
static_assert(offsetof(CCoinView, m_bMoving) == 0xFC, "CCoinView::m_bMoving");
static_assert(offsetof(CCoinView, m_pSurfFront) == 0x118, "CCoinView::m_pSurfFront");
static_assert(offsetof(CCoinView, m_pSurfBack) == 0x120, "CCoinView::m_pSurfBack");

class CNimGameManager : public CSurfaceSpriteView {
public:
    CNimGameManager(CPerson* pOpponent);                                       // 0x14017fef0
    virtual ~CNimGameManager();                                                // 0x1401804b0

    virtual BOOL IsModalBarrier() { return TRUE; }                             // 0x1401828f0
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x140181ce0
    virtual CView* GetCancelView() { return NULL; }                            // 0x140182200

    BOOL Create();                                                             // 0x140181030
    void OpenCoins();                                                          // 0x140180a60
    void PlayerTurn();                                                         // 0x140180b30
    void CpuTurn();                                                            // 0x140180890
    void Destroy();                                                            // 0x1401827c0
    void FinishTurn();                                                         // 0x140182f40
    void SetDecideButtonVisible(BOOL bVisible);                                // 0x140182ea0
    int CountCoinsByState(int nState);                                         // 0x140182230
    int CountMovingCoins();                                                    // 0x140182430
    CPoint CalcSelectedCoinPos(int nIndex);                                    // 0x1401824d0
    int PickRandomAvailableCoin();                                             // 0x140182650

    POINT m_aPos[5];            // +0xB0
    SIZE m_aSize[5];            // +0xD8
    CPerson* m_pOpponent;       // +0x100
    int m_nCoinCount;           // +0x108
    CCoinView* m_apCoins[17];   // +0x110
    int m_nReserved198;         // +0x198
    BOOL m_bPlayerTurn;         // +0x19C
};
static_assert(sizeof(CNimGameManager) == 0x298, "CNimGameManager size");
static_assert(offsetof(CNimGameManager, m_aPos) == 0xB0, "CNimGameManager::m_aPos");
static_assert(offsetof(CNimGameManager, m_aSize) == 0xD8, "CNimGameManager::m_aSize");
static_assert(offsetof(CNimGameManager, m_pOpponent) == 0x100, "CNimGameManager::m_pOpponent");
static_assert(offsetof(CNimGameManager, m_nCoinCount) == 0x108, "CNimGameManager::m_nCoinCount");
static_assert(offsetof(CNimGameManager, m_apCoins) == 0x110, "CNimGameManager::m_apCoins");
static_assert(offsetof(CNimGameManager, m_bPlayerTurn) == 0x19C, "CNimGameManager::m_bPlayerTurn");

BOOL RunNimGame();                                                             // 0x140182b60

#pragma warning(pop)
