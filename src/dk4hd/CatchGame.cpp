#include "Base/UiLayout.h"

#include "CatchGame.h"
#include "Base/DisplayManager.h"

#pragma warning(disable: 4250) // inherits via dominance

class CSaveObject {
public:
    virtual ~CSaveObject();
};
static_assert(sizeof(CSaveObject) == 0x08, "CSaveObject size");

class CEventSeeker {
public:
    void SetCounterValue(int nIndex, WORD wValue); // 0x1400319e0
    int64_t m_pad[8];
};

class CEvent : public CSaveObject, public CEventSeeker {
public:
    int64_t m_padRest[20];
};

extern CConfig g_Config;                   // 0x144296780
extern CDisplayManager g_DisplayManager;   // 0x1442967d0
extern CEvent g_Event;                     // 0x144297880
extern const int g_anCatchClearMsg[];      // 0x140561e18

extern POINT operator*(const POINT& pt, int nScale); // 0x14002c510
extern BOOL operator==(const SIZE& a, const SIZE& b); // 0x14005ff30
extern int ScaleInt(int nVal, BOOL bScale); // 0x140035190
extern POINT ScalePoint(POINT pt, BOOL bScale); // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale); // 0x14002f050
extern SIZE MakeSize(int cx, int cy);      // 0x1400360c0
extern RECT MakeRectLTRB(int l, int t, int r, int b); // 0x1400307c0
extern RECT MakeRectFromSize(const SIZE& size); // 0x140036130
extern RECT MakeRectSize(const POINT& pos, const POINT& size); // 0x1400308a0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern void ShowHeroMessageTable(const int* panMsgTable, ...); // 0x140147f80

#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))
#define AS_SZ(x) (*reinterpret_cast<const SIZE*>(&(x)))

// FUNCTION: DK4HD 0x14006a970
POINT& operator+=(POINT& a, const POINT& b) {
    a.x += b.x;
    a.y += b.y;
    return a;
}

// FUNCTION: DK4HD 0x14006ef80
void SetRectSize(RECT& rc, const SIZE& sz) {
    rc.right = rc.left + sz.cx;
    rc.bottom = rc.top + sz.cy;
}

// FUNCTION: DK4HD 0x14006b290
static void StepCoord(POINT* pCoord, intptr_t nDir) {
    switch (nDir) {
    case 0:
        --pCoord->x;
        break;
    case 1:
        ++pCoord->x;
        break;
    case 2:
        --pCoord->y;
        break;
    default:
        ++pCoord->y;
        break;
    }
}

// FUNCTION: DK4HD 0x14006b9d0
static void CoordToBoardPos(const POINT* pCoord, POINT* pOut) {
    int nLeft = ((7 - pCoord->y) * 0x98 + pCoord->y * 0x7F) / 7;
    int nRight = ((7 - pCoord->y) * 0x1F0 + pCoord->y * 0x20D) / 7;
    pOut->x = (nLeft * (7 - pCoord->x) + nRight * pCoord->x) / 7;

    int y[8] = { 0x95, 0xB6, 0xD7, 0xF8, 0x11C, 0x141, 0x16A, 0x196 };
    pOut->y = y[pCoord->y];

    *pOut = (*pOut) * 2;
    *pOut += AS_PT(MakeSize(0x13E, 0x38));
}

// FUNCTION: DK4HD 0x14006e370
static BOOL IsValidCoord(const POINT& ptCoord) {
    return (ptCoord.x >= 0 && ptCoord.x < 8 && ptCoord.y >= 0 && ptCoord.y < 8) ? TRUE : FALSE;
}

// --- SDollFlags ---

// FUNCTION: DK4HD 0x14006d690
DWORD SDollFlags::BitMask(int nBit) {
    return 1 << nBit;
}

// FUNCTION: DK4HD 0x14006e120
BOOL SDollFlags::Get(int nBit) const {
    return m_dwFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14006e9f0
BOOL SDollFlags::Toggle(int nBit) {
    m_dwFlags ^= BitMask(nBit);
    return m_dwFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14006ed40
void SDollFlags::Set(int nBit, BOOL bVal) {
    if (bVal) {
        m_dwFlags |= BitMask(nBit);
    } else {
        m_dwFlags &= ~BitMask(nBit);
    }
}

// --- Constructors & Destructors ---

// FUNCTION: DK4HD 0x140069e20
CCatchGameView::CCatchGameView()
    : m_aPos{
        { 0x13E, 0x038 },
        { 0x11A, 0x011 },
        { 0x48E, 0x3B9 },
        { 0x568, 0x3B9 }
    }
    , m_aSize{
        { 0x504, 0x3C4 },
        { 0x54C, 0x414 },
        { 0x0C0, 0x040 },
        { 0x0C0, 0x040 }
    }
    , m_sizeTarget{ 0x50, 0x28 }
    , m_nWait(-1)
    , m_nTurn(0)
    , m_nTurnCount(1)
    , m_bCleared(FALSE) {
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0]); ++i) {
        m_apPlayerDoll[i] = NULL;
    }
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apChickenDoll) / sizeof(m_apChickenDoll[0]); ++i) {
        m_apChickenDoll[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x14006a240
CDollSprite::CDollSprite(const POINT& ptCoord)
    : m_size{ 0x50, 0xB0 }
    , m_ptInitCoord(ptCoord)
    , m_Flags{ 0 }
    , m_nMoveFrame(-1)
    , m_pSurfNormal(NULL)
    , m_pSurfFlip(NULL) {
}

// FUNCTION: DK4HD 0x14006a310
CMoveTergetButton::CMoveTergetButton() {
}

// FUNCTION: DK4HD 0x14006a5f0
CCatchGameView::~CCatchGameView() {
}

// FUNCTION: DK4HD 0x14006a740
CDollSprite::~CDollSprite() {
}

// FUNCTION: DK4HD 0x14006a790
CMoveTergetButton::~CMoveTergetButton() {
}

// --- CCatchGameView methods ---

// FUNCTION: DK4HD 0x14006ac90
void CCatchGameView::OpenMoveTargets(const POINT& ptBase, BOOL bInit) {
    (void)bInit;
    CMoveTergetButton* pBtn;
    for (intptr_t i = 0; (pBtn = dynamic_cast<CMoveTergetButton*>(GetChild(i))) != NULL; ++i) {
        POINT ptCoordinate = ptBase;
        StepCoord(&ptCoordinate, i);
        if (IsValidCoord(ptCoordinate)) {
            const POINT& ptOther = m_apPlayerDoll[(m_nTurn == 0) ? 1 : 0]->GetCoord();
            if (ptCoordinate != ptOther) {
                pBtn->MoveToCoord(ptCoordinate);
                pBtn->Open();
            } else {
                pBtn->Close();
            }
        } else {
            pBtn->Close();
        }
    }
}

// FUNCTION: DK4HD 0x14006aed0
void CCatchGameView::CheckCatch() {
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apChickenDoll) / sizeof(m_apChickenDoll[0]); ++i) {
        if (AS_SZ(m_apPlayerDoll[m_nTurn]->GetCoord()) == AS_SZ(m_apChickenDoll[i]->GetCoord())) {
            m_apPlayerDoll[m_nTurn]->SetCaught();
            m_apChickenDoll[i]->SetCaught();
        }
    }
}

// FUNCTION: DK4HD 0x14006b350
int CCatchGameView::EvaluateChickenCell(const POINT& ptCoord) {
    if (!IsValidCoord(ptCoord)) {
        return 2;
    }
    if (AS_SZ(m_apChickenDoll[(static_cast<size_t>(m_nTurn) == sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0])) ? 1 : 0]->GetCoord()) == AS_SZ(ptCoord)) {
        return 2;
    }
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0]); ++i) {
        if (AS_SZ(m_apPlayerDoll[i]->GetCoord()) == AS_SZ(ptCoord)) {
            return 2;
        }
    }
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0]); ++i) {
        if (!m_apPlayerDoll[i]->IsCaught() && m_apPlayerDoll[i]->IsAdjacentTo(ptCoord)) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14006b4f0
void CCatchGameView::MoveChicken(CDollSprite* pChicken) {
    POINT ptChiken = pChicken->GetCoord();
    int alMove[4];
    if (ptChiken.x < 4) {
        if (ptChiken.y < 4) {
            if (ptChiken.y < ptChiken.x) {
                alMove[0] = 3;
                alMove[1] = 1;
                alMove[2] = 0;
                alMove[3] = 2;
            } else {
                alMove[0] = 1;
                alMove[1] = 3;
                alMove[2] = 2;
                alMove[3] = 0;
            }
        } else {
            if (ptChiken.y < -ptChiken.x + 7) {
                alMove[0] = 1;
                alMove[1] = 2;
                alMove[2] = 3;
                alMove[3] = 0;
            } else {
                alMove[0] = 2;
                alMove[1] = 1;
                alMove[2] = 0;
                alMove[3] = 3;
            }
        }
    } else {
        if (ptChiken.y < 4) {
            if (ptChiken.y <= -ptChiken.x + 7) {
                alMove[0] = 3;
                alMove[1] = 0;
                alMove[2] = 1;
                alMove[3] = 2;
            } else {
                alMove[0] = 0;
                alMove[1] = 3;
                alMove[2] = 2;
                alMove[3] = 1;
            }
        } else {
            if (ptChiken.y <= ptChiken.x) {
                alMove[0] = 0;
                alMove[1] = 2;
                alMove[2] = 3;
                alMove[3] = 1;
            } else {
                alMove[0] = 2;
                alMove[1] = 0;
                alMove[2] = 1;
                alMove[3] = 3;
            }
        }
    }

    int nFallback = -1;
    for (int i = 0; static_cast<size_t>(i) < sizeof(alMove) / sizeof(alMove[0]); ++i) {
        POINT ptMoveChiken = ptChiken;
        StepCoord(&ptMoveChiken, alMove[i]);
        switch (EvaluateChickenCell(ptMoveChiken)) {
        case 0:
            pChicken->MoveTo(ptMoveChiken);
            return;
        case 1:
            if (nFallback == -1) {
                nFallback = alMove[i];
            }
            break;
        }
    }

    if (nFallback != -1) {
        POINT ptMoveChiken = ptChiken;
        StepCoord(&ptMoveChiken, nFallback);
        pChicken->MoveTo(ptMoveChiken);
    }
}

// FUNCTION: DK4HD 0x14006bbf0
BOOL CCatchGameView::Create() {
    if (!CSurfaceSpriteView::Create(1, MakeRectLTRB(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight), 0, NULL)) {
        return FALSE;
    }

    LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);

    {
        POINT pos = ScalePoint(m_aPos[0], TRUE);
        SIZE size = AS_SZ(ScalePoint(AS_PT(m_aSize[0]), TRUE));
        RECT rc = MakeRectSize(pos, AS_PT(size));
        LoadG1TEx("EvItem.dk4", 0x13, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[1], TRUE);
        size = AS_SZ(ScalePoint(AS_PT(m_aSize[1]), TRUE));
        rc = MakeRectSize(pos, AS_PT(size));
        LoadG1TEx("InfoBox2.dk4", 0x41, &rc, NULL, 0, 0);
    }

    m_pTargetSurfNormal = new CSurface();
    m_pTargetSurfNormal->LoadFromFile("EvItem.dk4", 0x18, 0, 0);

    m_pTargetSurfPressed = new CSurface();
    m_pTargetSurfPressed->LoadFromFile("EvItem.dk4", 0x19, 0, 0);

    for (int i = 0; i <= 3; ++i) {
        CMoveTergetButton* pBtn = new CMoveTergetButton();
        RECT rc = ScaleRect(MakeRectFromSize(m_sizeTarget), TRUE);
        if (!pBtn->Create(1, rc, m_pTargetSurfNormal, m_pTargetSurfPressed, i, this, TRUE)) {
            delete pBtn;
            return FALSE;
        }
        pBtn->UpdateSurface();
        CSurfaceBase_SetColorKeyPoint(pBtn, &POS_ZERO, -1);
    }

    CStandardGraphicalButton* pRetryBtn = new CStandardGraphicalButton();
    RECT rc = ScaleRect(MakeRectSize(m_aPos[2], AS_PT(m_aSize[2])), TRUE);
    pRetryBtn->Create(0x191, rc, 0x14, this, "InfoBox.dk4", 0x20, "\x82\xe2\x82\xe8\x82\xc8\x82\xa8\x82\xb5", TRUE, NULL, FALSE);
    pRetryBtn->Open();

    CStandardGraphicalButton* pGiveUpBtn = new CStandardGraphicalButton();
    rc = ScaleRect(MakeRectSize(m_aPos[3], AS_PT(m_aSize[3])), TRUE);
    pGiveUpBtn->Create(0x191, rc, 0x15, this, "InfoBox.dk4", 0x20, "\x82\xa0\x82\xab\x82\xe7\x82\xdf\x82\xe9", TRUE, NULL, FALSE);
    pGiveUpBtn->Open();

    {
        POINT apt[2] = { { 2, 4 }, { 7, 4 } };
        for (int i = 0; static_cast<size_t>(i) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0]); ++i) {
            m_apPlayerDoll[i] = new CDollSprite(apt[i]);
            m_apPlayerDoll[i]->Create(i + 0x14);
        }
    }

    {
        POINT apt[2] = { { 0, 4 }, { 5, 4 } };
        for (int i = 0; static_cast<size_t>(i) < sizeof(m_apChickenDoll) / sizeof(m_apChickenDoll[0]); ++i) {
            m_apChickenDoll[i] = new CDollSprite(apt[i]);
            m_apChickenDoll[i]->Create(i + 0x16);
        }
    }

    OpenMoveTargets(m_apPlayerDoll[m_nTurn]->GetCoord(), TRUE);
    return TRUE;
}

// FUNCTION: DK4HD 0x14006d0d0
void CCatchGameView::Release() {
    DestroyChildren();
    if (m_pTargetSurfNormal != NULL) {
        m_pTargetSurfNormal->Release();
        delete m_pTargetSurfNormal;
        m_pTargetSurfNormal = NULL;
    }
    if (m_pTargetSurfPressed != NULL) {
        m_pTargetSurfPressed->Release();
        delete m_pTargetSurfPressed;
        m_pTargetSurfPressed = NULL;
    }
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0]); ++i) {
        if (m_apPlayerDoll[i] != NULL) {
            m_apPlayerDoll[i]->Release();
            m_apPlayerDoll[i]->Detach();
            delete m_apPlayerDoll[i];
            m_apPlayerDoll[i] = NULL;
        }
    }
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apChickenDoll) / sizeof(m_apChickenDoll[0]); ++i) {
        if (m_apChickenDoll[i] != NULL) {
            m_apChickenDoll[i]->Release();
            m_apChickenDoll[i]->Detach();
            delete m_apChickenDoll[i];
            m_apChickenDoll[i] = NULL;
        }
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x14006d710
void CCatchGameView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (!m_bCleared) {
        switch (nId) {
        case 0x14:
            Reset();
            break;
        case 0x15:
            EndModal(0, TRUE);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
            {
                CMoveTergetButton* pBtn;
                for (intptr_t i = 0; (pBtn = dynamic_cast<CMoveTergetButton*>(GetChild(i))) != NULL; ++i) {
                    pBtn->Close();
                }
                POINT ptCoordinate = m_apPlayerDoll[m_nTurn]->GetCoord();
                StepCoord(&ptCoordinate, nId);
                m_apPlayerDoll[m_nTurn]->MoveTo(ptCoordinate);
                m_nWait = 11;
            }
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14006d970
void CCatchGameView::Update() {
    if (m_nWait > 0) {
        --m_nWait;
    } else if (m_nWait == 0) {
        m_nWait = -1;
        if (m_nTurn != -1) {
            if (static_cast<size_t>(m_nTurn) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0])) {
                CheckCatch();
            }
            for (int i = 0; static_cast<size_t>(i) < sizeof(m_apAllDoll) / sizeof(m_apAllDoll[0]); ++i) {
                if (static_cast<size_t>(++m_nTurn) == sizeof(m_apAllDoll) / sizeof(m_apAllDoll[0])) {
                    m_nTurn = 0;
                    ++m_nTurnCount;
                }
                if (static_cast<size_t>(m_nTurn) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0])) {
                    if (!m_apAllDoll[m_nTurn]->IsCaught()) {
                        OpenMoveTargets(m_apAllDoll[m_nTurn]->GetCoord(), FALSE);
                        goto L_done;
                    }
                } else {
                    if (!m_apAllDoll[m_nTurn]->IsCaught()) {
                        m_nWait = 11;
                        MoveChicken(m_apAllDoll[m_nTurn]);
                        goto L_done;
                    }
                }
            }
            m_nTurn = -1;
            m_nWait = 80;
            for (int i = 0; static_cast<size_t>(i) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0]); ++i) {
                m_apPlayerDoll[i]->StartCelebrate();
            }
            for (int i = 0; static_cast<size_t>(i) < sizeof(m_apChickenDoll) / sizeof(m_apChickenDoll[0]); ++i) {
                m_apChickenDoll[i]->StartCelebrate();
            }
            m_bCleared = TRUE;
L_done:;
        } else {
            ShowHeroMessageTable(g_anCatchClearMsg);
            EndModal(1, TRUE);
        }
    }
    CSprite::Update();
}

// FUNCTION: DK4HD 0x14006e870
void CCatchGameView::Reset() {
    m_nWait = -1;
    m_nTurn = 0;
    m_nTurnCount = 1;
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apPlayerDoll) / sizeof(m_apPlayerDoll[0]); ++i) {
        m_apPlayerDoll[i]->Reset();
    }
    for (int i = 0; static_cast<size_t>(i) < sizeof(m_apChickenDoll) / sizeof(m_apChickenDoll[0]); ++i) {
        m_apChickenDoll[i]->Reset();
    }
    OpenMoveTargets(m_apPlayerDoll[m_nTurn]->GetCoord(), FALSE);
}

// --- CDollSprite methods ---

// FUNCTION: DK4HD 0x14006ccf0
BOOL CDollSprite::Create(int nG1tIdx) {
    m_ptCoord = m_ptInitCoord;
    SetFlag(2, (nG1tIdx >= 0x16) ? TRUE : FALSE);

    m_pSurfNormal = new CSurface();
    if (!m_pSurfNormal->LoadFromFile("EvItem.dk4", nG1tIdx, 0, 0)) {
        return FALSE;
    }
    CSurfaceBase_SetColorKeyPoint(m_pSurfNormal, &POS_ZERO, -1);

    m_pSurfFlip = new CSurface();
    if (!m_pSurfFlip->LoadFromFile("EvItem.dk4", nG1tIdx, 1, 0)) {
        return FALSE;
    }
    CSurfaceBase_SetColorKeyPoint(m_pSurfFlip, &POS_ZERO, -1);

    CalcTargetPos();

    RECT rc;
    rc.left = rc.top = 0;
    SetRectSize(rc, AS_SZ(ScalePoint(AS_PT(m_size), TRUE)));
    SetSrcRect(rc);

    rc.left = m_ptTargetPos.x;
    rc.top = m_ptTargetPos.y;
    SetRectSize(rc, AS_SZ(ScalePoint(AS_PT(m_size), TRUE)));
    Attach(rc, m_ptCoord.y + 0xC9, NULL);
    return TRUE;
}

// FUNCTION: DK4HD 0x14006d510
void CDollSprite::Release() {
    if (m_pSurfNormal != NULL) {
        m_pSurfNormal->Release();
        delete m_pSurfNormal;
        m_pSurfNormal = NULL;
    }
    if (m_pSurfFlip != NULL) {
        m_pSurfFlip->Release();
        delete m_pSurfFlip;
        m_pSurfFlip = NULL;
    }
}

// FUNCTION: DK4HD 0x14006dcd0
void CDollSprite::Update() {
    if (m_nMoveFrame >= 0) {
        if (m_nMoveFrame == 0) {
            if (IsCelebrating()) {
                m_nMoveFrame = 20;
                POINT pos;
                CoordToBoardPos(&m_ptCoord, &pos);
                if (GetFlag(1) ? GetFlag(2) : !GetFlag(2)) {
                    m_ptTargetPos.x = ScaleInt(pos.x - m_size.cx / 2 - 40, TRUE);
                    m_ptTargetPos.y = ScaleInt(pos.y - m_size.cy + 10, TRUE);
                    SetPriority(m_ptCoord.y + 0xC9);
                } else {
                    m_ptTargetPos.x = ScaleInt(pos.x - m_size.cx / 2 + 40, TRUE);
                    m_ptTargetPos.y = ScaleInt(pos.y - m_size.cy + 70, TRUE);
                    SetPriority(m_ptCoord.y + 0xCA);
                }
            } else {
                SnapToTarget();
            }
        } else {
            if (IsCaught() && m_nMoveFrame == 10) {
                ToggleFlag(1);
                POINT pos;
                CoordToBoardPos(&m_ptCoord, &pos);
                m_ptTargetPos.y = ScaleInt(pos.y - m_size.cy + 30, TRUE);
            }
            POINT pt = GetPos();
            pt.x = (pt.x * m_nMoveFrame + m_ptTargetPos.x) / (m_nMoveFrame + 1);
            pt.y = (pt.y * m_nMoveFrame + m_ptTargetPos.y) / (m_nMoveFrame + 1);
            SetPos(pt);
            --m_nMoveFrame;
        }
    }
    CSprite::Update();
}

// FUNCTION: DK4HD 0x14006e190
CSurfaceBase* CDollSprite::GetSurface() {
    return GetFlag(1) ? m_pSurfFlip : m_pSurfNormal;
}

// FUNCTION: DK4HD 0x14006e3f0
BOOL CDollSprite::IsAdjacentTo(const POINT& ptCoord) const {
    for (intptr_t i = 0; i <= 3; ++i) {
        POINT ptCoordinate2 = m_ptCoord;
        StepCoord(&ptCoordinate2, i);
        if (AS_SZ(ptCoordinate2) == AS_SZ(ptCoord)) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14006e4b0
void CDollSprite::MoveTo(const POINT& ptCoord) {
    m_nMoveFrame = 10;
    m_ptCoord = ptCoord;
    CalcTargetPos();
}

// FUNCTION: DK4HD 0x14006e7f0
void CDollSprite::Reset() {
    if (!IsCelebrating()) {
        SetFlag(0, FALSE);
        m_ptCoord = m_ptInitCoord;
        CalcTargetPos();
        SnapToTarget();
    }
}

// FUNCTION: DK4HD 0x14006ebe0
void CDollSprite::StartCelebrate() {
    SetFlag(3, TRUE);
    m_nMoveFrame = 10;
    POINT pos;
    CoordToBoardPos(&m_ptCoord, &pos);
    m_ptTargetPos.x = ScaleInt(pos.x - (!GetFlag(2) ? (m_size.cx / 2 + 20) : (m_size.cx / 2 - 20)), TRUE);
}

// FUNCTION: DK4HD 0x14006edd0
void CDollSprite::CalcTargetPos() {
    POINT pos;
    CoordToBoardPos(&m_ptCoord, &pos);
    m_ptTargetPos.x = ScaleInt(pos.x - (GetFlag(2) ? (m_size.cx / 2 + 20) : (m_size.cx / 2 - 20)), TRUE);
    m_ptTargetPos.y = ScaleInt(pos.y - m_size.cy + 30, TRUE);
}

// FUNCTION: DK4HD 0x14006eed0
void CDollSprite::SnapToTarget() {
    SetPos(m_ptTargetPos);
    m_nMoveFrame = -1;
    DWORD dwPriority = m_ptCoord.y + 0xC9;
    if (dwPriority != GetPriority()) {
        SetPriority(dwPriority);
    }
}

// --- CMoveTergetButton method ---

// FUNCTION: DK4HD 0x14006eab0
void CMoveTergetButton::MoveToCoord(const POINT& ptCoord) {
    POINT pos;
    CoordToBoardPos(&ptCoord, &pos);
    pos = ScalePoint(pos, TRUE);
    pos.x -= CSurfaceBase::GetSize().cx / 2;
    pos.y -= CSurfaceBase::GetSize().cy / 2;
    Move(pos);
}

// --- Entry point ---

// FUNCTION: DK4HD 0x14006afe0
BOOL RunCatchGame() {
    BOOL bResult = FALSE;
    g_DisplayManager.PushSpriteScreen(NULL);

    CCatchGameView* pView = new CCatchGameView();
    if (pView->Create()) {
        pView->Open();
        pView->Modal(-1);
        pView->Close();
        bResult = static_cast<BOOL>(pView->GetModalResult());
        g_Event.CEventSeeker::SetCounterValue(3, static_cast<WORD>(pView->GetTurnCount()));
    }

    if (pView != NULL) {
        pView->Release();
        pView->Detach();
        delete pView;
        pView = NULL;
    }

    g_DisplayManager.PopSpriteScreen();
    return bResult;
}
