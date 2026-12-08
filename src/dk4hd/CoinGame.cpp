#include "Base/UiLayout.h"

#include "CoinGame.h"
#include "Base/Balloon.h"
#include "Base/Config.h"
#include "Base/DisplayManager.h"
#include "Sound.h"

class CScreenEffect {
public:
    CIndicateMarker* GetSelectMarker() { return &m_Marker2; } // 0x14007d5d0

    uint8_t pad_00[0x1D8];
    CIndicateMarker m_Marker2; // +0x1D8
};
extern CScreenEffect g_ScreenEffect; // 0x14429f040
inline CIndicateMarker* GetSelectMarker() { return g_ScreenEffect.GetSelectMarker(); } // 0x14007d5a0

extern CConfig g_Config;
extern CDisplayManager g_DisplayManager;
extern CSound g_Sound;

#pragma warning(push)
#pragma warning(disable: 4250)
class CSurfaceSpriteModelButton : public CSurfaceSpriteView {
public:
    CSurfaceSpriteModelButton();
    virtual ~CSurfaceSpriteModelButton();
    virtual void ssmb_58();

    int64_t m_padSsmb[6];
};
static_assert(sizeof(CSurfaceSpriteModelButton) == 0x1D8, "CSurfaceSpriteModelButton size");

class CSurfaceSpriteButton : public CSurfaceSpriteModelButton, public virtual CButton {
public:
    CSurfaceSpriteButton();
    virtual ~CSurfaceSpriteButton();
    virtual void OnButton(const POINT* pPos);
};
static_assert(sizeof(CSurfaceSpriteButton) == 0x1F8, "CSurfaceSpriteButton size");

class CSurfaceSpritePushButton : public CSurfaceSpriteButton, public CPushButton {
public:
    CSurfaceSpritePushButton();
    virtual ~CSurfaceSpritePushButton();
};
static_assert(sizeof(CSurfaceSpritePushButton) == 0x208, "CSurfaceSpritePushButton size");

class CStandardGraphicalButton : public CSurfaceSpritePushButton {
public:
    CStandardGraphicalButton();
    virtual ~CStandardGraphicalButton();

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                const char* pszFile, int nIdx, const char* pszText,
                int bFlag, const SIZE* pFontSize, int nFlag2); // 0x14024d180
    void ChangeFontSize(const SIZE& size);                     // 0x14024b800

    int64_t m_padSgb[11];
};
static_assert(sizeof(CStandardGraphicalButton) == 0x260, "CStandardGraphicalButton size");
#pragma warning(pop)

class CSaveObject {
public:
    virtual ~CSaveObject();
};
static_assert(sizeof(CSaveObject) == 0x08, "CSaveObject size");

class CEventSeeker {
public:
    void SetCounterValue(int nIdx, WORD wVal); // 0x1400319e0
    int64_t m_pad[8];
};

class CEvent : public CSaveObject, public CEventSeeker {
public:
    int64_t m_padRest[20];
};
extern CEvent g_Event;

class CPerson;
struct SMessageSet;

extern const SMessageSet g_sMsgCoin0; // 0x140561d78
extern const SMessageSet g_sMsgCoin1; // 0x140561d98
extern const SMessageSet g_sMsgCoin2; // 0x140561db8
extern const SMessageSet g_sMsgCoin3; // 0x140561dd8

extern int ScaleInt(int nVal, BOOL bScale);                                      // 0x140035190
extern POINT ScalePoint(POINT pt, BOOL bScale);                                  // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                                     // 0x14002f050
extern RECT MakeRectLTRB(int left, int top, int right, int bottom);              // 0x1400307c0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);             // 0x140034dc0
extern BOOL CSurface_DrawBoxColor(CSurface* pThis, const RECT* pRect, DWORD dwColor, int nWidth);  // 0x140034d40
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback);   // 0x140036de0
extern CPerson* GetPerson(int nPersonId);                                        // 0x14002fdc0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);              // 0x140147810
extern void ShowHeroMessageTable(const int* pMsg, ...);                          // 0x140147f80
extern void ShowHeroMessageId(int nMsgId, ...);                                  // 0x140148040

#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))
#define AS_SZ(x) (*reinterpret_cast<const SIZE*>(&(x)))

static void CalcCoinPos(int nPos, POINT* pPt);                                   // 0x14007e6f0

// GLOBAL: DK4HD 0x140536138
static const POINT c_ptZero = { 0, 0 };
// GLOBAL: DK4HD 0x140536140
static const POINT c_ptCoinBase = { 336, 490 };
// GLOBAL: DK4HD 0x140536148
static const POINT c_ptCoinSize = { 96, 96 };

// FUNCTION: DK4HD 0x14007ee50
RECT& SetRectValues(RECT& rc, int left, int top, int right, int bottom) {
    rc.left = left;
    rc.top = top;
    rc.right = right;
    rc.bottom = bottom;
    return rc;
}

// FUNCTION: DK4HD 0x140078a20
CBlinkSurfaceSprite::CBlinkSurfaceSprite()
    : m_nBlinkCount(0) {
}

// FUNCTION: DK4HD 0x140078b60
CCoinGameView::CCoinGameView()
    : m_aptPos{
        { 0x13E, 0x38 },
        { 0x11A, 0x11 },
        { 0x148, 0x3F },
        { 0x175, 0x21C },
        { 0x1BA, 0x1EB },
        { 0x163, 0x1EB },
        { 0x48C, 0x3A5 },
        { 0x565, 0x3A5 },
    }
    , m_aptSize{
        { 0x504, 0x3C4 },
        { 0x54C, 0x414 },
        { 0x4F4, 0x3BC },
        { 0x7A, 0x2E },
        { 0x44, 0x2E },
        { 0x44, 0x2E },
        { 0xC3, 0x43 },
        { 0xC3, 0x43 },
    }
    , m_pCoinSurface0(NULL)
    , m_pCoinSurface1(NULL)
    , m_nSelect(-1)
    , m_nLeftMove(0)
    , m_nRightMove(0)
    , m_nMoveCount(-1)
    , m_nActiveMask(0)
    , m_nTurnCount(0)
    , m_pFrameSprite(NULL) {
}

// FUNCTION: DK4HD 0x140079060
CCoinSprite::CCoinSprite(int nPriority, CSurfaceBase* pSurface, int nPos, const int* pnMoveCount)
    : m_pSurface(pSurface)
    , m_nInitPos(nPos)
    , m_nPos(nPos)
    , m_pnMoveCount(pnMoveCount) {
    CalcCoinPos(nPos, &m_ptTarget);
    RECT rc = MakeRectSize(m_ptTarget, ScalePoint(c_ptCoinSize, TRUE));
    Attach(rc, nPriority, NULL);
}

// FUNCTION: DK4HD 0x140079250
CBlinkSurfaceSprite::~CBlinkSurfaceSprite() {
}

// FUNCTION: DK4HD 0x140079310
CCoinGameView::~CCoinGameView() {
}

// FUNCTION: DK4HD 0x140079460
CCoinSprite::~CCoinSprite() {
    Detach();
}

// FUNCTION: DK4HD 0x140079750
BOOL RunCoinGame() {
    BOOL bResult = FALSE;
    g_DisplayManager.PushSpriteScreen(NULL);

    CCoinGameView* pView = new CCoinGameView;
    if (pView->Init()) {
        pView->CView::Open();
        pView->Explain();
        if (pView->CreateButtons()) {
            pView->CView::Modal(-1);
        }
        pView->CView::Close();
        bResult = (BOOL)pView->CView::GetModalResult();
        g_Event.CEventSeeker::SetCounterValue(3, (WORD)pView->GetTurnCount());
    }

    if (pView != NULL) {
        pView->Release();
        pView->CModelFlatSprite::Detach();
        delete pView;
        pView = NULL;
    }

    g_DisplayManager.PopSpriteScreen();
    return bResult;
}

// FUNCTION: DK4HD 0x140079a20
BOOL CBlinkSurfaceSprite::Create() {
    SIZE ptSize = { 0x44, 0x2E };
    ptSize = AS_SZ(ScalePoint(AS_PT(ptSize), TRUE));
    if (!CSurface::Create((const CSize*)&ptSize)) {
        return FALSE;
    }
    RECT rc = MakeRectSize(c_ptZero, *(POINT*)&ptSize);
    LoadG1TEx("InfoBox.dk4", 0x5C, &rc, NULL, 0, 0);
    return TRUE;
}

// FUNCTION: DK4HD 0x140079bb0
BOOL CCoinGameView::Init() {
    if (!CSurfaceSpriteView::Create(0x191, MakeRectLTRB(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight), 0, NULL)) {
        return FALSE;
    }

    LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);

    POINT pos;
    POINT size;
    RECT rc;

    m_pFrameSprite = new CSurfaceSprite;
    m_pFrameSprite->Create((const CSize*)&(const SIZE&)GetRectSize(CModelFlatSprite::GetRect()));
    m_pFrameSprite->CModelFlatSprite::Attach(CModelFlatSprite::GetRect(), 0x192, NULL);

    pos = ScalePoint(m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[0], TRUE);
    rc = MakeRectSize(pos, size);
    LoadG1TEx("EvItem.dk4", 0x0E, &rc, NULL, 0, 0);

    pos = ScalePoint(m_aptPos[1], TRUE);
    size = ScalePoint(m_aptSize[1], TRUE);
    rc = MakeRectSize(pos, size);
    LoadG1TEx("InfoBox2.dk4", 0x41, &rc, NULL, 0, 0);

    pos = ScalePoint(m_aptPos[2], TRUE);
    size = ScalePoint(m_aptSize[2], TRUE);
    rc = MakeRectSize(pos, size);
    m_pFrameSprite->CopyFrom(this, NULL, NULL);
    CSurface_FillRectColor(m_pFrameSprite, &rc, 0xFF00FF);

    m_pCoinSurface0 = new CSurface;
    m_pCoinSurface0->LoadFromFile("EvItem.dk4", 0x0B, 0, 0);
    CSurfaceBase_SetColorKeyPoint(m_pCoinSurface0, &c_ptZero, -1);

    m_pCoinSurface1 = new CSurface;
    m_pCoinSurface1->LoadFromFile("EvItem.dk4", 0x0D, 0, 0);
    CSurfaceBase_SetColorKeyPoint(m_pCoinSurface1, &c_ptZero, -1);

    for (intptr_t i = 0; i < 5; ++i) {
        m_apCoin[i] = new CCoinSprite(0x191, (i % 2 == 0) ? m_pCoinSurface0 : m_pCoinSurface1, (int)i, &m_nMoveCount);
    }

    return TRUE;
}

// FUNCTION: DK4HD 0x14007a580
BOOL CCoinGameView::CreateButtons() {
    for (intptr_t i = 0; i < 4; ++i) {
        CPushButton* pBtn = new CPushButton;
        CRect rc = GetCoin((int)i)->GetDestRect();
        rc.right += ScaleInt(0x60, TRUE);
        if (!pBtn->CRectView::Create(rc, i, this)) {
            delete pBtn;
            return FALSE;
        }
        pBtn->CView::Open();
    }

    CStandardGraphicalButton* pResetBtn = new CStandardGraphicalButton;
    RECT rc = ScaleRect(MakeRectSize(m_aptPos[6], m_aptSize[6]), TRUE);
    pResetBtn->Create(0x191, rc, 4, this, "InfoBox.dk4", 0x20, "\x82\xe2\x82\xe8\x82\xc8\x82\xa8\x82\xb5", 1, NULL, 0);
    pResetBtn->CView::Open();

    CStandardGraphicalButton* pGiveUpBtn = new CStandardGraphicalButton;
    rc = ScaleRect(MakeRectSize(m_aptPos[7], m_aptSize[7]), TRUE);
    pGiveUpBtn->Create(0x191, rc, 5, this, "InfoBox.dk4", 0x20, "\x82\xa0\x82\xab\x82\xe7\x82\xdf\x82\xe9", 1, NULL, 0);
    pGiveUpBtn->CView::Open();

    CStandardGraphicalButton* pLeftBtn = new CStandardGraphicalButton;
    rc = ScaleRect(MakeRectSize(m_aptPos[5], m_aptSize[5]), TRUE);
    pLeftBtn->Create(0x191, rc, 6, this, "InfoBox.dk4", 0x59, NULL, 1, NULL, 0);

    CStandardGraphicalButton* pRightBtn = new CStandardGraphicalButton;
    rc = ScaleRect(MakeRectSize(m_aptPos[4], m_aptSize[4]), TRUE);
    pRightBtn->Create(0x191, rc, 7, this, "InfoBox.dk4", 0x5C, NULL, 1, NULL, 0);

    CStandardGraphicalButton* pCancelBtn = new CStandardGraphicalButton;
    rc = ScaleRect(MakeRectSize(m_aptPos[3], m_aptSize[3]), TRUE);
    pCancelBtn->Create(0x191, rc, 8, this, "InfoBox.dk4", 0x29, "\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b", 1, NULL, 0);

    SIZE psSize = AS_SZ(ScalePoint(POINT{ 9, 0x16 }, TRUE));
    pCancelBtn->ChangeFontSize(psSize);

    return TRUE;
}

// FUNCTION: DK4HD 0x14007b4f0
void CCoinGameView::Release() {
    DestroyChildren();
    for (int i = 0; i < 5; ++i) {
        delete m_apCoin[i];
    }
    if (m_pCoinSurface0 != NULL) {
        m_pCoinSurface0->Release();
        delete m_pCoinSurface0;
        m_pCoinSurface0 = NULL;
    }
    if (m_pCoinSurface1 != NULL) {
        m_pCoinSurface1->Release();
        delete m_pCoinSurface1;
        m_pCoinSurface1 = NULL;
    }
    if (m_pFrameSprite != NULL) {
        m_pFrameSprite->Release();
        m_pFrameSprite->CModelFlatSprite::Detach();
        delete m_pFrameSprite;
        m_pFrameSprite = NULL;
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x14007b8a0
BOOL CBlinkSurfaceSprite::Draw(CRenderTarget* pTarget) {
    BOOL bDraw = m_nBlinkCount & 0x10;
    ++m_nBlinkCount;
    if (bDraw) {
        return CModelFlatSprite::Draw(pTarget);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14007b970
void CCoinGameView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 4:
        Reset();
        break;
    case 5:
        EndModal(0, TRUE);
        break;
    default:
        if (nId < 4) {
            m_nActiveMask = 0;
            for (intptr_t i = 0; i < 4; ++i) {
                CView* pChild = GetChild(i);
                if (pChild != NULL && pChild->IsActive()) {
                    m_nActiveMask |= (1 << i);
                    pChild->Close();
                }
            }

            int nBasePos = m_apCoin[nId]->GetPosIndex();
            for (intptr_t i = 0; i < 5; ++i) {
                CCoinSprite* pCoin = m_apCoin[i];
                if (i < nId) {
                    if (pCoin->GetPosIndex() == nBasePos - (nId - i)) {
                        ++m_nLeftMove;
                    }
                } else if (i > nId + 1) {
                    if (pCoin->GetPosIndex() == nBasePos + (i - nId)) {
                        ++m_nRightMove;
                    }
                }
            }

            CCoinSprite* pSelCoin = GetCoin((int)nId);
            POINT ptPos = pSelCoin->GetPos();

            if (m_nLeftMove > 0) {
                CStandardGraphicalButton* pBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(6));
                if (pBtn != NULL) {
                    POINT pt = ptPos;
                    pt += ScalePoint(m_aptPos[5] - c_ptCoinBase, TRUE);
                    pBtn->Move(pt);
                    pBtn->Open();
                }
            }

            if (m_nRightMove > 0) {
                CStandardGraphicalButton* pBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(7));
                if (pBtn != NULL) {
                    POINT pt = ptPos;
                    pt += ScalePoint(m_aptPos[4] - c_ptCoinBase, TRUE);
                    pBtn->Move(pt);
                    pBtn->Open();
                }
            }

            CStandardGraphicalButton* pCancelBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(8));
            if (pCancelBtn != NULL) {
                POINT pt = ptPos;
                pt += ScalePoint(m_aptPos[3] - c_ptCoinBase, TRUE);
                pCancelBtn->Move(pt);
                pCancelBtn->Open();
            }

            m_nSelect = (int)nId;
        } else {
            int nMove = (nId == 6) ? -m_nLeftMove : m_nRightMove;
            if (nId != 8) {
                ++m_nTurnCount;
                int nOtherMove = (nId == 6) ? 2 : -2;
                for (intptr_t i = 0; i < 5; ++i) {
                    CCoinSprite* pCoin = m_apCoin[i];
                    if (i == m_nSelect || i == m_nSelect + 1) {
                        pCoin->Move(nMove);
                    } else {
                        pCoin->Move(nOtherMove);
                    }
                }

                CCoinSprite* apMoveCoinSprite[2] = {
                    m_apCoin[m_nSelect],
                    m_apCoin[m_nSelect + 1],
                };
                m_apCoin[m_nSelect + 1] = NULL;
                m_apCoin[m_nSelect] = NULL;

                if (nId == 6) {
                    for (intptr_t i = 1; i <= m_nLeftMove; ++i) {
                        m_apCoin[m_nSelect - i + 2] = m_apCoin[m_nSelect - i];
                        m_apCoin[m_nSelect - i] = NULL;
                    }
                } else {
                    for (intptr_t i = 1; i <= m_nRightMove; ++i) {
                        m_apCoin[m_nSelect + 1 + i - 2] = m_apCoin[m_nSelect + 1 + i];
                        m_apCoin[m_nSelect + 1 + i] = NULL;
                    }
                }

                m_apCoin[m_nSelect + nMove] = apMoveCoinSprite[0];
                m_apCoin[m_nSelect + nMove + 1] = apMoveCoinSprite[1];
                m_nSelect += nMove;
                m_nMoveCount = 0x14;
            } else {
                for (intptr_t i = 0; i < 4; ++i) {
                    CPushButton* pBtn = dynamic_cast<CPushButton*>(GetChild(i));
                    if (pBtn != NULL && (m_nActiveMask & (1 << i))) {
                        pBtn->Open();
                        if (i == m_nSelect) {
                            ChangeFocus(pBtn, TRUE);
                        }
                    }
                }
                m_nSelect = -1;
            }

            if (m_nLeftMove > 0) {
                CStandardGraphicalButton* pBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(6));
                if (pBtn != NULL) {
                    CView* pView = pBtn;
                    (void)pView;
                    pBtn->Close();
                }
                m_nLeftMove = 0;
            }

            if (m_nRightMove > 0) {
                CStandardGraphicalButton* pBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(7));
                if (pBtn != NULL) {
                    CView* pView = pBtn;
                    (void)pView;
                    pBtn->Close();
                }
                m_nRightMove = 0;
            }

            CStandardGraphicalButton* pCancelBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(8));
            if (pCancelBtn != NULL) {
                CView* pView = pCancelBtn;
                (void)pView;
                pCancelBtn->Close();
            }
        }
        break;
    }
}

// FUNCTION: DK4HD 0x14007cd40
void CBlinkSurfaceSprite::Update() {
    if ((m_nBlinkCount & 0x0F) == 0) {
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x14007cdd0
void CCoinGameView::Update() {
    if (m_nMoveCount > 0) {
        --m_nMoveCount;
    } else if (m_nMoveCount == 0) {
        m_nMoveCount = -1;
        if (IsClear()) {
            EndModal(1, TRUE);
        } else if (IsOverLimit()) {
            g_Sound.PlaySe(9, 2, 1, 0.0f);
            ShowPersonMessageId(GetPerson(0x17), 0xDAA);
            Reset();
        } else {
            for (intptr_t i = 0; i < 4; ++i) {
                CPushButton* pBtn = dynamic_cast<CPushButton*>(GetChild(i));
                if (pBtn != NULL) {
                    CCoinSprite* pCoin0 = GetCoin((int)i);
                    CCoinSprite* pCoin1 = GetCoin((int)(i + 1));
                    CCoinSprite* pCoinPrev = GetCoin((int)(i - 1));
                    CCoinSprite* pCoinNext = GetCoin((int)(i + 2));

                    if (pCoin0->GetPosIndex() + 1 == pCoin1->GetPosIndex() &&
                        pCoin0->GetColor() != pCoin1->GetColor() &&
                        ((pCoinPrev != NULL && pCoin0->GetPosIndex() - 1 == pCoinPrev->GetPosIndex()) ||
                         (pCoinNext != NULL && pCoin0->GetPosIndex() + 2 == pCoinNext->GetPosIndex()))) {
                        CRect rc = pCoin0->GetDestRect();
                        pBtn->Move(*(POINT*)&rc);
                        pBtn->Open();
                        if (i == m_nSelect) {
                            ChangeFocus(pBtn, TRUE);
                        }
                    }
                }
            }
            m_nSelect = -1;
        }
    }
}

// FUNCTION: DK4HD 0x14007d320
void CCoinSprite::Update() {
    if (*m_pnMoveCount > 0) {
        POINT pt = GetPos();
        pt.x = (pt.x * (*m_pnMoveCount) + m_ptTarget.x) / (*m_pnMoveCount + 1);
        pt.y = (pt.y * (*m_pnMoveCount) + m_ptTarget.y) / (*m_pnMoveCount + 1);
        SetPos(pt);
    } else if (*m_pnMoveCount == 0) {
        SetPos(m_ptTarget);
    }
}

// FUNCTION: DK4HD 0x14007d470
CView* CCoinGameView::GetCancelView() {
    CView* pChild = GetChild(8);
    if (pChild != NULL && pChild->IsActive()) {
        return pChild;
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14007d520
CCoinSprite* CCoinGameView::GetCoin(int nIdx) {
    if (nIdx >= 0 && nIdx < 5) {
        return m_apCoin[nIdx];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14007d620
void CCoinGameView::Explain() {
    POINT pt;
    CPerson* pPerson = GetPerson(0x17);

    CSurfaceSprite* pBoxSprite = new CSurfaceSprite;
    SIZE ptSize = *(SIZE*)&ScalePoint(c_ptCoinSize, TRUE);
    ptSize.cx += ScaleInt(0x60, TRUE);
    if (!pBoxSprite->Create((const CSize*)&ptSize)) {
        delete pBoxSprite;
        return;
    }

    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = ptSize.cx;
    rc.bottom = ptSize.cy;
    CSurface_FillRectColor(pBoxSprite, &rc, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(pBoxSprite, &c_ptZero, -1);
    CSurface_DrawBoxColor(pBoxSprite, &rc, 0x00FF00, 1);

    CBlinkSurfaceSprite* pBlinkSprite = new CBlinkSurfaceSprite;
    pBlinkSprite->Create();

    ShowPersonMessageId(pPerson, 0xD8D);

    m_apCoin[1]->Move(3);
    m_apCoin[4]->Move(-3);
    CCoinSprite* pTmp = m_apCoin[1];
    m_apCoin[1] = m_apCoin[4];
    m_apCoin[4] = pTmp;
    m_nMoveCount = 0x0A;

    ShowPersonMessageId(pPerson, 0xD8E);
    if (m_nMoveCount != -1) {
        m_nMoveCount = 0;
        g_DisplayManager.Update();
    }

    ShowHeroMessageTable(reinterpret_cast<const int*>(&g_sMsgCoin0));
    ShowPersonMessageId(pPerson, 0xD92);

    pt = m_apCoin[2]->GetPos();
    SetRectValues(rc, pt.x, pt.y, pt.x + ptSize.cx, pt.y + ptSize.cy);
    GetSelectMarker()->ShowType(rc, 3, NULL, 0x259);
    ShowPersonMessageId(pPerson, 0xD93);

    pt = m_apCoin[1]->GetPos();
    GetSelectMarker()->SetPos(pt);
    ShowPersonMessageId(pPerson, 0xD94);

    GetSelectMarker()->Release();
    ShowHeroMessageId(0xD95);

    pt = m_apCoin[2]->GetPos();
    SetRectValues(rc, pt.x, pt.y, pt.x + ptSize.cx, pt.y + ptSize.cy);
    GetSelectMarker()->ShowType(rc, 3, NULL, 0x259);
    ShowPersonMessageId(pPerson, 0xD96);

    GetSelectMarker()->Release();
    m_apCoin[2]->Move(-4);
    m_apCoin[3]->Move(-4);
    m_nMoveCount = 0x0A;
    ShowPersonMessageId(pPerson, 0xD97);
    if (m_nMoveCount != -1) {
        m_nMoveCount = 0;
        g_DisplayManager.Update();
    }

    ShowHeroMessageTable(reinterpret_cast<const int*>(&g_sMsgCoin1));

    m_apCoin[2]->SetPosIndex(2);
    m_apCoin[3]->SetPosIndex(3);
    m_nMoveCount = 0;
    ShowPersonMessageId(pPerson, 0xD9B);

    GetSelectMarker()->ShowType(rc, 3, NULL, 0x259);
    ShowPersonMessageId(pPerson, 0xD9C);

    m_apCoin[2]->Move(3);
    m_apCoin[3]->Move(3);
    m_nMoveCount = 0x0A;
    GetSelectMarker()->Release();
    ShowPersonMessageId(pPerson, 0xD9D);
    if (m_nMoveCount != -1) {
        m_nMoveCount = 0;
        g_DisplayManager.Update();
    }

    pt = m_apCoin[2]->GetPos();
    SetRectValues(rc, pt.x, pt.y, pt.x + ptSize.cx, pt.y + ptSize.cy);
    GetSelectMarker()->ShowType(rc, 3, NULL, 0x259);

    pt = m_apCoin[2]->GetPos();
    SIZE ptSize2 = pBlinkSprite->GetSize();
    pt += ScalePoint(m_aptPos[4] - c_ptCoinBase, TRUE);
    SetRectValues(rc, pt.x, pt.y, pt.x + ptSize2.cx, pt.y + ptSize2.cy);
    pBlinkSprite->CModelFlatSprite::Attach(rc, 0x191, NULL);

    ShowHeroMessageId(0xD9E);
    ShowPersonMessageId(pPerson, 0xD9F);

    GetSelectMarker()->Release();
    pBlinkSprite->CModelFlatSprite::Detach();

    ShowHeroMessageTable(reinterpret_cast<const int*>(&g_sMsgCoin2));
    ResetCoins();
    ShowPersonMessageId(pPerson, 0xDA3);
    ShowHeroMessageId(0xDA4);
    ShowPersonMessageId(pPerson, 0xDA5);
    ShowHeroMessageTable(reinterpret_cast<const int*>(&g_sMsgCoin3));
    ShowPersonMessageId(pPerson, 0xDA9);

    if (pBlinkSprite != NULL) {
        pBlinkSprite->Release();
        delete pBlinkSprite;
        pBlinkSprite = NULL;
    }
    if (pBoxSprite != NULL) {
        pBoxSprite->Release();
        delete pBoxSprite;
        pBoxSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x14007e3a0
BOOL CCoinGameView::IsOverLimit() {
    const int nLimit = 5;
    const int nMin = -nLimit;
    const int nMax = 5 + nLimit - 1;
    if (m_apCoin[0]->GetPosIndex() <= nMin) {
        return TRUE;
    }
    if (m_apCoin[4]->GetPosIndex() >= nMax) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14007e450
BOOL CCoinGameView::IsClear() {
    if (m_apCoin[0]->GetColor() != m_apCoin[1]->GetColor() ||
        m_apCoin[3]->GetColor() != m_apCoin[4]->GetColor()) {
        return FALSE;
    }
    int nBase = m_apCoin[0]->GetPosIndex();
    for (intptr_t i = 1; i < 5; ++i) {
        if (m_apCoin[i]->GetPosIndex() != nBase + i) {
            return FALSE;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14007e5c0
void CCoinSprite::Move(int nDelta) {
    CalcCoinPos(m_nPos += nDelta, &m_ptTarget);
}

// FUNCTION: DK4HD 0x14007e640
void CCoinSprite::SetPosIndex(int nPos) {
    m_nPos = nPos;
    CalcCoinPos(nPos, &m_ptTarget);
}

// FUNCTION: DK4HD 0x14007e6f0
static void CalcCoinPos(int nPos, POINT* pPt) {
    *pPt = ScalePoint(c_ptCoinBase, TRUE);
    int nStep = ScaleInt(0x60, TRUE);
    pPt->x += (nPos + 4) * nStep;
}

// FUNCTION: DK4HD 0x14007e790
void CCoinGameView::ResetCoins() {
    CCoinSprite* apCoinSprite[5];
    for (intptr_t i = 0; i < 5; ++i) {
        apCoinSprite[i] = m_apCoin[i];
    }
    for (intptr_t i = 0; i < 5; ++i) {
        apCoinSprite[i]->Reset();
        m_apCoin[apCoinSprite[i]->GetPosIndex()] = apCoinSprite[i];
    }
}

// FUNCTION: DK4HD 0x14007e8d0
void CCoinSprite::Reset() {
    m_nPos = m_nInitPos;
    CalcCoinPos(m_nPos, &m_ptTarget);
    SetPos(m_ptTarget);
}

// FUNCTION: DK4HD 0x14007e960
void CCoinGameView::Reset() {
    m_nTurnCount = 0;
    ResetCoins();

    for (intptr_t i = 0; i < 4; ++i) {
        CPushButton* pBtn = dynamic_cast<CPushButton*>(GetChild(i));
        if (pBtn != NULL) {
            CCoinSprite* pCoin = GetCoin((int)i);
            CRect rc = pCoin->GetDestRect();
            pBtn->Move(*(POINT*)&rc);
            pBtn->Open();
        }
    }

    if (m_nLeftMove > 0) {
        CStandardGraphicalButton* pBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(6));
        if (pBtn != NULL) {
            pBtn->Close();
        }
        m_nLeftMove = 0;
    }

    if (m_nRightMove > 0) {
        CStandardGraphicalButton* pBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(7));
        if (pBtn != NULL) {
            pBtn->Close();
        }
        m_nRightMove = 0;
    }

    CStandardGraphicalButton* pCancelBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(8));
    CView* pCancelView = pCancelBtn;
    if (pCancelBtn != NULL && pCancelView->IsActive()) {
        pCancelBtn->Close();
    }

    m_nSelect = -1;
}
