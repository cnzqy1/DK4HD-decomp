#include "Base/UiLayout.h"

#include "StoneWallGame.h"
#include "EventAnimation.h"
#include "Base/Config.h"
#include "Base/DisplayManager.h"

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
extern CConfig g_Config; // 0x144296780
extern CEvent g_Event;   // 0x144297880

extern POINT ScalePoint(POINT pt, int bFlag);
extern RECT ScaleRect(RECT rc, int bFlag);
extern RECT MakeRectLTRB(int left, int top, int right, int bottom);
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);           // 0x140034dc0

static const RECT c_rcColorKey = { 0, 0, 8, 8 };

#define AS_CSIZE_PTR(expr) ((const CSize*)&(const SIZE&)(expr))

// FUNCTION: DK4HD 0x140243a10
CStonePushButton::CStonePushButton() {
}

// FUNCTION: DK4HD 0x140243cb0
CStoneWallGameView::CStoneWallGameView()
    : m_aptPos{ { 0, 0 }, { 0x11A, 0x11 }, { 0x13E, 0x38 }, { 0x567, 0x3A5 } }
    , m_aptSize{ { 0x780, 0x438 }, { 0x54C, 0x414 }, { 0x504, 0x3C4 }, { 0xC3, 0x43 } }
    , m_nStep(0) {
}

// FUNCTION: DK4HD 0x140243ff0
CStonePushButton::~CStonePushButton() {
}

// FUNCTION: DK4HD 0x1402441a0
CStoneWallGameView::~CStoneWallGameView() {
}

// FUNCTION: DK4HD 0x140244550
BOOL CStonePushButton::Create(int nPriority, const POINT* pPos, INT_PTR nId, CView* pParent) {
    if (!LoadFromFile("EvItem.dk4", (int)(nId + 0x1E), 0, 0)) {
        goto Error;
    }

    CSurfaceBase_SetColorKeyPoint(this, reinterpret_cast<const POINT*>(&c_rcColorKey), -1);

    SIZE size = CSurfaceBase::GetSize();
    RECT rc;
    rc.left = pPos->x;
    rc.top = pPos->y;
    rc.right = pPos->x + size.cx;
    rc.bottom = pPos->y + size.cy;

    if (!CRectView::Create(ScaleRect(rc, 1), nId, pParent)) {
        goto Error;
    }

    CModelFlatSprite::Attach(CRectView::GetScreenRect(), nPriority, NULL);
    CSprite::SetVisible(FALSE);
    return TRUE;

Error:
    Release();
    return FALSE;
}

// FUNCTION: DK4HD 0x140244860
BOOL CStoneWallGameView::Init() {
    if (!CSurfaceSpriteView::Create(1, MakeRectLTRB(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight), 0, NULL)) {
        return FALSE;
    }

    {
        POINT pos = ScalePoint(m_aptPos[0], 1);
        POINT size = ScalePoint(m_aptSize[0], 1);
        RECT rc;
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 8, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aptPos[1], 1);
        size = ScalePoint(m_aptSize[1], 1);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x41, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aptPos[2], 1);
        size = ScalePoint(m_aptSize[2], 1);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("EvItem.dk4", 0x1D, &rc, NULL, 0, 0);
    }

    {
        POINT pos = ScalePoint(m_aptPos[3], 1);
        POINT size = ScalePoint(m_aptSize[3], 1);
        RECT rc;
        rc = MakeRectSize(pos, size);

        CStandardGraphicalButton* pButton = new CStandardGraphicalButton;
        if (!pButton->Create(0x191, rc, 0x14, this, "InfoBox.dk4", 0x20,
                             "\x82\xa0\x82\xab\x82\xe7\x82\xdf\x82\xe9", 1, NULL, 0)) {
            delete pButton;
            return FALSE;
        }
        pButton->CView::Open();
    }

    POINT aptButtonPos[9] = {
        { 0x24A, 0x7A },
        { 0x3B6, 0x8E },
        { 0x4C6, 0x66 },
        { 0x2B1, 0x11A },
        { 0x3DF, 0x117 },
        { 0x4B4, 0x10C },
        { 0x26A, 0x17A },
        { 0x362, 0x180 },
        { 0x4C1, 0x1A5 },
    };

    for (size_t i = 0; i < 9; ++i) {
        CStonePushButton* pStone = new CStonePushButton;
        if (!pStone->Create(0x191, &aptButtonPos[i], i, this)) {
            delete pStone;
            return FALSE;
        }
        pStone->CView::Open();
    }

    return TRUE;
}

// FUNCTION: DK4HD 0x140245380
void CStonePushButton::Release() {
    CView::Release();
    CModelFlatSprite::Detach();
    CSurface::Release();
}

// FUNCTION: DK4HD 0x140245430
void CStoneWallGameView::Release() {
    CView::DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1402454a0
void CStoneWallGameView::PlayEndEffect(BOOL bClear) {
    for (INT_PTR i = 0; i < 9; ++i) {
        CStonePushButton* pStone = dynamic_cast<CStonePushButton*>(CView::GetChild(i));
        if (pStone->CSprite::IsDrawable()) {
            RECT rcDst = pStone->CRectView::GetLocalRect();
            RECT rcSrc = pStone->CSurfaceBase::GetRect();
            CSurface::CopyFrom(pStone, &rcDst, &rcSrc);
        }
        pStone->Release();
        delete pStone;
    }

    CStandardGraphicalButton* pGiveUp = dynamic_cast<CStandardGraphicalButton*>(CView::GetChild(0x14));
    pGiveUp->Release();
    delete pGiveUp;

    CEventBackEffect cEventEffect;
    cEventEffect.SetDestSprite(this);

    CSurface* pSurface = new CSurface;
    pSurface->Create(AS_CSIZE_PTR(CSurfaceBase::GetSize()));
    CSurface_FillRectColor(pSurface, NULL, 0);
    cEventEffect.SetSrcSurface(pSurface);

    SDispState sEventDisplayState;
    if (bClear) {
        sEventDisplayState.m_nType = 2;
        sEventDisplayState.m_nParam1 = 0;
        sEventDisplayState.m_nParam2 = 1;
    } else {
        sEventDisplayState.m_nType = 6;
        sEventDisplayState.m_nParam1 = 0;
        sEventDisplayState.m_nParam2 = 2;
    }
    cEventEffect.DoEffect(&sEventDisplayState);

    if (pSurface != NULL) {
        pSurface->Release();
        delete pSurface;
        pSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x140245aa0
void CStoneWallGameView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pParam;
    switch (nId) {
    case 0x14:
        CView::EndModal(0, TRUE);
        g_Event.SetCounterValue(3, 0);
        break;
    default:
        {
            int alRightAnswer[9] = { 4, 7, 6, 4, 0, 3, 1, 5, 2 };
            if ((size_t)m_nStep >= sizeof(alRightAnswer) / sizeof(alRightAnswer[0]) ||
                nId != alRightAnswer[m_nStep]) {
                PlayEndEffect(FALSE);
                CView::EndModal(0, TRUE);
                g_Event.SetCounterValue(3, 1);
            } else if ((size_t)(++m_nStep) == sizeof(alRightAnswer) / sizeof(alRightAnswer[0])) {
                PlayEndEffect(TRUE);
                CView::EndModal(1, TRUE);
                g_Event.SetCounterValue(3, 1);
            } else {
                CStonePushButton* pStone = dynamic_cast<CStonePushButton*>(pSender);
                pStone->CSprite::SetVisible(!pStone->CSprite::IsDrawable());
            }
        }
        break;
    }
}

// FUNCTION: DK4HD 0x140245ec0
BOOL RunStoneWallGame() {
    BOOL bResult = FALSE;
    g_DisplayManager.PushSpriteScreen(NULL);

    CStoneWallGameView* pView = new CStoneWallGameView;
    if (pView->Init()) {
        pView->CView::Open();
        pView->CView::Modal(-1);
        pView->CView::Close();
        bResult = (BOOL)pView->CView::GetModalResult();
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
