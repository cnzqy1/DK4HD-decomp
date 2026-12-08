#include "Base/UiLayout.h"

#include "NimGame.h"
#include "ViewManager.h"
#include "Base/DisplayManager.h"

class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
};

// External globals
extern CDisplayManager g_DisplayManager; // 0x1442967d0
extern CViewManager g_ViewManager;       // 0x1442a9650
extern CSound g_Sound;                   // 0x14429f990

class CDk4Game;
extern CDk4Game g_Dk4Game; // 0x1442988f0
class CDk4Game {
public:
    BOOL IsRunning() const; // 0x1400a8ba0
};
#define DK4GAME_IS_RUNNING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsRunning())

// External helpers
extern CPerson* GetPerson(int nPersonID);                                                   // 0x14002fdc0
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);                                 // 0x1400308a0
extern POINT ScalePoint(POINT pt, BOOL bFlag);                                              // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bFlag);                                                 // 0x14002f050
extern SIZE MakeSize(int cx, int cy);                                                       // 0x1400360c0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern BOOL IsRectContained(const RECT& rcInner, const RECT& rcOuter);                      // 0x140045e00
extern int GetCrtRandMod(int nMax);                                                         // 0x140140ab0
extern void ShowPersonMessage(CPerson* pPerson, const char* pszFmt, ...);                   // 0x140147620
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);                         // 0x140147810
extern BOOL IntersectRectEx(const RECT* a, const RECT* b, RECT* pOut);                      // 0x14003b930
extern RECT ClampRectToArea(const RECT& rc, const RECT& rcArea);                            // 0x1400354f0

#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))
#define AS_SZ(x) (*reinterpret_cast<const SIZE*>(&(x)))

// Local constants (.rdata 0x140570140..0x140570157)
static const POINT g_ptCoinColorKey = { 0, 0 };    // 0x140570140
static const POINT g_ptDeskOffset   = { 318, 56 }; // 0x140570148
static const SIZE  g_szCoin         = { 96, 96 };  // 0x140570150

// Static helpers
static int GetOverlapArea(const POINT& pt1, const POINT& pt2);
static BOOL CheckPercent(int nPercent);
static void ClampCoinPos(POINT& pos);
static BOOL FlipFirstTurn();
static int RandCoinCount();

// FUNCTION: DK4HD 0x14017fbc0
CCoinView::CCoinView() {
    m_nState = 0;
    m_bMoving = FALSE;
    m_pSurfFront = NULL;
    m_pSurfBack = NULL;
}

// FUNCTION: DK4HD 0x14017fef0
CNimGameManager::CNimGameManager(CPerson* pOpponent)
    : m_aPos{
        { 0x13E, 0x38 },
        { 0x11A, 0x11 },
        { 0x148, 0x3F },
        { 0x48C, 0x3A5 },
        { 0x565, 0x3A5 }
    }
    , m_aSize{
        { 0x504, 0x3C4 },
        { 0x54C, 0x414 },
        { 0x4F4, 0x3BC },
        { 0xC3, 0x43 },
        { 0xC3, 0x43 }
    }
{
    m_pOpponent = pOpponent;
    m_nCoinCount = 0;
    for (int i = 0; i < 17; ++i) {
        m_apCoins[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1401802d0
CCoinView::~CCoinView() {
}

// FUNCTION: DK4HD 0x1401804b0
CNimGameManager::~CNimGameManager() {
    for (int i = 0; i < 17; ++i) {
    }
}

// FUNCTION: DK4HD 0x140180890
void CNimGameManager::CpuTurn() {
    m_bPlayerTurn = FALSE;
    int nRemain = CountCoinsByState(1);
    int nTake = 0;
    if (nRemain % 4 == 1) {
        nTake = GetCrtRandMod(3) + 1;
    } else if (nRemain <= 4) {
        nTake = nRemain - 1;
    } else {
        int nMod = nRemain % 4;
        if (nMod <= 0) {
            nTake = 3;
        } else {
            nTake = nMod - 1;
        }
    }

    for (int i = 0; i < nTake; ++i) {
        int nIdx = PickRandomAvailableCoin();
        CCoinView* pCoin = m_apCoins[nIdx];
        CPoint posEnd = CalcSelectedCoinPos(CountCoinsByState(2));
        pCoin->MoveTo(posEnd, 22);
        pCoin->SetState(2);
        WaitTimeOrTrigger(GetCrtRandMod(7), NULL);
    }
    FinishTurn();
}

// FUNCTION: DK4HD 0x140180a60
void CNimGameManager::OpenCoins() {
    for (int i = 0; i < m_nCoinCount; ++i) {
        m_apCoins[i]->Open();
        m_apCoins[i]->SetState(1);
    }
}

// FUNCTION: DK4HD 0x140180b30
void CNimGameManager::PlayerTurn() {
    m_bPlayerTurn = TRUE;
    SetDecideButtonVisible(TRUE);
    Modal(-1);
    FinishTurn();
    SetDecideButtonVisible(FALSE);
}

// FUNCTION: DK4HD 0x140180be0
BOOL CCoinView::Create(const POINT& pos, intptr_t nId, CView* pParent) {
    m_ptOrigin = pos;
    RECT rc = ScaleRect(MakeRectSize(pos, AS_PT(g_szCoin)), TRUE);

    m_pSurfFront = new CSurface();
    m_pSurfFront->LoadFromFile("EvItem.dk4", 11, 0, 0);

    m_pSurfBack = new CSurface();
    m_pSurfBack->LoadFromFile("EvItem.dk4", 12, 0, 0);

    if (CSurfaceSpriteModelButton::Create(1, rc, m_pSurfFront, m_pSurfFront, m_pSurfFront, nId, pParent, TRUE)) {
        if (GetCrtRandMod(2)) {
            ChangeSurface(m_pSurfFront, m_pSurfFront, m_pSurfFront);
        } else {
            ChangeSurface(m_pSurfBack, m_pSurfBack, m_pSurfBack);
        }
        CSurfaceBase_SetColorKeyPoint(this, &g_ptCoinColorKey, -1);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140181030
BOOL CNimGameManager::Create() {
    CRect rcPrimary = g_DisplayManager.GetPrimaryRect();
    SIZE sizePrimary = GetRectSize(rcPrimary);
    (void)sizePrimary;

    if (CSurfaceSpriteView::Create(1, rcPrimary, -1, NULL)) {
        LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);

        POINT pos = ScalePoint(m_aPos[0], TRUE);
        SIZE size = AS_SZ(ScalePoint(AS_PT(m_aSize[0]), TRUE));
        RECT rc = MakeRectSize(pos, AS_PT(size));
        LoadG1TEx("EvItem.dk4", 14, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[1], TRUE);
        size = AS_SZ(ScalePoint(AS_PT(m_aSize[1]), TRUE));
        rc = MakeRectSize(pos, AS_PT(size));
        LoadG1TEx("InfoBox2.dk4", 0x41, &rc, NULL, 0, 0);

        m_nCoinCount = RandCoinCount();
        for (int i = 0; i < m_nCoinCount; ++i) {
            m_apCoins[i] = new CCoinView();
            int nRetry = 0;
            POINT posDesk;
            BOOL bOverlap;
            do {
                posDesk.x = m_aPos[0].x + GetCrtRandMod(m_aSize[0].cx - g_szCoin.cx);
                posDesk.y = m_aPos[0].y + GetCrtRandMod(m_aSize[0].cy - g_szCoin.cy);
                ClampCoinPos(posDesk);
                bOverlap = FALSE;
                for (int j = 0; j < i; ++j) {
                    POINT posCoin = m_apCoins[j]->CModelFlatSprite::GetPos();
                    int nArea = GetOverlapArea(posDesk, posCoin);
                    if ((g_szCoin.cx * g_szCoin.cy) / 4 < nArea) {
                        bOverlap = TRUE;
                        break;
                    }
                }
            } while (bOverlap && DK4GAME_IS_RUNNING() && ++nRetry < 5000);
            m_apCoins[i]->Create(posDesk, i, this);
        }

        CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
        pos = ScalePoint(m_aPos[4], TRUE);
        size = AS_SZ(ScalePoint(AS_PT(m_aSize[4]), TRUE));
        pBtn->Create(1, MakeRectSize(pos, AS_PT(size)), 18, this, "InfoBox.dk4", 0x35, "\x8c\x88\x92\xe8", TRUE, NULL, FALSE);

        Open();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140181b10
void CCoinView::Release() {
    CSurfaceSpriteModelButton::Release();
    if (m_pSurfFront != NULL) {
        m_pSurfFront->Release();
        delete m_pSurfFront;
        m_pSurfFront = NULL;
    }
    if (m_pSurfBack != NULL) {
        m_pSurfBack->Release();
        delete m_pSurfBack;
        m_pSurfBack = NULL;
    }
}

// FUNCTION: DK4HD 0x140181ce0
void CNimGameManager::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (m_bPlayerTurn) {
        switch (nId) {
        case 18: {
            int nSel = CountCoinsByState(2);
            if (nSel >= 1 && nSel <= 3) {
                SetModal(FALSE);
            } else {
                ShowPersonMessageId(m_pOpponent, 0xB2A);
            }
            break;
        }
        default:
            if (nId >= 0 && nId < 17) {
                int nIdx = (int)nId;
                CCoinView* pCoin = m_apCoins[nIdx];
                const int nSelectFrames = 15;
                const int nReturnFrames = 15;
                if (pCoin->GetState() == 1) {
                    if (CountCoinsByState(2) < 3) {
                        CPoint posEnd = CalcSelectedCoinPos(CountCoinsByState(2));
                        pCoin->MoveTo(posEnd, nSelectFrames);
                        pCoin->SetState(2);
                    }
                } else {
                    pCoin->ReturnToOrigin(nReturnFrames);
                    pCoin->SetState(1);
                    int nPos = 0;
                    for (int i = 0; i < m_nCoinCount; ++i) {
                        if (m_apCoins[i]->GetState() == 2) {
                            m_apCoins[i]->MoveTo(CalcSelectedCoinPos(nPos), nSelectFrames);
                            ++nPos;
                        }
                    }
                }
            }
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140182020
void CCoinView::Update() {
    if (m_bMoving) {
        ++m_nMoveCur;
        if (m_nMoveMax > 0 && m_nMoveMax <= m_nMoveCur) {
            Move(m_ptEnd);
            m_bMoving = FALSE;
        } else {
            POINT pos = LerpPoint(m_ptStart, m_ptEnd, m_nMoveCur, m_nMoveMax);
            Move(pos);
        }
    }
}

// FUNCTION: DK4HD 0x140182230
int CNimGameManager::CountCoinsByState(int nState) {
    int nCount = 0;
    for (int i = 0; i < m_nCoinCount; ++i) {
        if (m_apCoins[i]->GetState() == nState) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401822e0
static int GetOverlapArea(const POINT& pt1, const POINT& pt2) {
    RECT rcConjunction;
    if (IntersectRectEx(&(const RECT&)MakeRectSize(pt1, AS_PT(g_szCoin)), &(const RECT&)MakeRectSize(pt2, AS_PT(g_szCoin)), &rcConjunction)) {
        SIZE size = GetRectSize(rcConjunction);
        return size.cx * size.cy;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140182430
int CNimGameManager::CountMovingCoins() {
    int nCount = 0;
    for (int i = 0; i < m_nCoinCount; ++i) {
        if (m_apCoins[i]->IsMoving()) {
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401824d0
CPoint CNimGameManager::CalcSelectedCoinPos(int nIndex) {
    if (m_bPlayerTurn) {
        return *(const CPoint*)&(const POINT&)(m_aPos[2] + AS_PT(MakeSize((g_szCoin.cx + 16) * nIndex + 16, m_aSize[2].cy - g_szCoin.cy - 16)));
    } else {
        return *(const CPoint*)&(const POINT&)(m_aPos[2] + AS_PT(MakeSize(m_aSize[2].cx - (g_szCoin.cx + 16) * (nIndex + 1), 16)));
    }
}

// FUNCTION: DK4HD 0x140182650
int CNimGameManager::PickRandomAvailableCoin() {
    int anIndexTable[17];
    int nCount = 0;
    for (int i = 0; i < m_nCoinCount; ++i) {
        if (m_apCoins[i]->GetState() == 1) {
            anIndexTable[nCount] = i;
            ++nCount;
        }
    }
    if (nCount > 0) {
        return anIndexTable[GetCrtRandMod(nCount)];
    }
    return -1;
}

// FUNCTION: DK4HD 0x1401827c0
void CNimGameManager::Destroy() {
    Close();
    DestroyChildren();
    Release();
    for (int i = 0; i < 17; ++i) {
        m_apCoins[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x140182920
void CCoinView::StartMove(const POINT& ptStart, const POINT& ptEnd, int nFrames) {
    m_bMoving = TRUE;
    m_ptStart = ptStart;
    m_ptEnd = ptEnd;
    m_nMoveMax = nFrames;
    m_nMoveCur = 0;
}

// FUNCTION: DK4HD 0x1401829b0
void CCoinView::MoveTo(const POINT& ptEnd, int nFrames) {
    StartMove(CModelFlatSprite::GetPos(), ScalePoint(ptEnd, TRUE), nFrames);
}

// FUNCTION: DK4HD 0x140182a60
void CCoinView::ReturnToOrigin(int nFrames) {
    MoveTo(m_ptOrigin, nFrames);
}

// FUNCTION: DK4HD 0x140182b60
BOOL RunNimGame() {
    g_DisplayManager.PushSpriteScreen(NULL);
    BOOL bWin = FALSE;
    CPerson* pOpponent = GetPerson(0x17);
    CNimGameManager cNimGame(pOpponent);
    if (cNimGame.Create()) {
        ShowPersonMessage(pOpponent, "\x90\xe6\x8d\x55\x8c\xe3\x8d\x55\x82\xf0\x82\xab\x82\xdf\x82\xe6\x82\xa4\x82\xa9\x81\x42");
        BOOL bPlayerFirst = FlipFirstTurn();
        ShowPersonMessage(pOpponent, bPlayerFirst
            ? "\x82\xa0\x82\xf1\x82\xbd\x82\xcc\x94\xd4\x82\xa9\x82\xe7\x82\xbe\x82\xba\x81\x42"
            : "\x89\xb4\x82\xa9\x82\xe7\x82\xa2\x82\xa9\x82\xb9\x82\xc4\x82\xe0\x82\xe7\x82\xa4\x82\xba\x81\x42");
        cNimGame.OpenCoins();
        while (DK4GAME_IS_RUNNING()) {
            if (bPlayerFirst) {
                cNimGame.PlayerTurn();
            } else {
                cNimGame.CpuTurn();
            }
            int nRemain = cNimGame.CountCoinsByState(1);
            if (nRemain <= 1) {
                if (nRemain <= 0) {
                    bWin = !bPlayerFirst;
                } else {
                    bWin = bPlayerFirst;
                }
                break;
            }
            bPlayerFirst = !bPlayerFirst;
        }
    }
    WaitInputRelease();
    WaitTimeOrTrigger(150, NULL);
    cNimGame.Destroy();
    g_DisplayManager.PopSpriteScreen();
    return bWin;
}

// FUNCTION: DK4HD 0x140182e10
static BOOL CheckPercent(int nPercent) {
    return (GetCrtRandMod(100) < nPercent) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140182ea0
void CNimGameManager::SetDecideButtonVisible(BOOL bVisible) {
    CView* pBtn = GetChild(18);
    if (pBtn != NULL) {
        if (bVisible) {
            pBtn->Open();
        } else {
            pBtn->Close();
        }
    }
}

// FUNCTION: DK4HD 0x140182f40
void CNimGameManager::FinishTurn() {
    int nWait = 0;
    while (CountMovingCoins() > 0 && DK4GAME_IS_RUNNING() && ++nWait < 5000) {
        g_ViewManager.PumpMessage();
    }
    BOOL bSound = FALSE;
    for (int i = 0; i < m_nCoinCount; ++i) {
        CCoinView* pCoin = m_apCoins[i];
        if (pCoin->GetState() == 2) {
            pCoin->SetState(3);
            pCoin->Close();
            bSound = TRUE;
        }
    }
    if (bSound) {
        g_Sound.PlaySe(9, 2, 1, 0.0f);
    }
}

// FUNCTION: DK4HD 0x1401830c0
static void ClampCoinPos(POINT& pos) {
    RECT rcArea1 = { 0x50, 0x80, 0x230, 0x170 };
    RECT rcArea2 = { 0xA0, 0x3C, 0x1E0, 0x1A4 };
    rcArea1 = (rcArea1 * 2) + g_ptDeskOffset;
    rcArea2 = (rcArea2 * 2) + g_ptDeskOffset;

    RECT rcCoin = MakeRectSize(pos, AS_PT(g_szCoin));
    BOOL bIn1 = IsRectContained(rcCoin, rcArea1);
    BOOL bIn2 = IsRectContained(rcCoin, rcArea2);
    if (bIn1 && bIn2) {
    } else if (!bIn1) {
        pos = GetRectTopLeft(ClampRectToArea(rcCoin, rcArea1));
    } else {
        pos = GetRectTopLeft(ClampRectToArea(rcCoin, rcArea2));
    }
}

// FUNCTION: DK4HD 0x140183460
static BOOL FlipFirstTurn() {
    g_Sound.PlaySe(9, 2, 1, 0.0f);
    return CheckPercent(50);
}

// FUNCTION: DK4HD 0x1401834c0
static int RandCoinCount() {
    return GetCrtRandMod(8) + 10;
}
