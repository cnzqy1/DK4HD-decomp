#include "Base/UiLayout.h"

#include "ScrollBar.h"

extern RECT MakeRectSize(const POINT& pos, const POINT& size);                                   // 0x1400308a0
extern POINT operator-(const POINT& a, const POINT& b);                                          // 0x14002c590
extern SIZE MakeSize(int cx, int cy);                                                            // 0x1400360c0
extern RECT MakeRectFromSize(const SIZE& size);                                                  // 0x140036130
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern int GetMaxInt(int a, int b);                                                              // 0x14003ab90
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)

// SeaArea data table (no RTTI; contiguous with ScrollBar.cpp in binary)
struct SSeaAreaData {
    BOOL Contains(const POINT& pt) const; // 0x1401fca00

    const char* m_pszName; // +0x00
    POINT m_posMin;        // +0x08
    POINT m_posMax;        // +0x10
    int m_anNeighbor[8];   // +0x18..+0x37
};
static_assert(sizeof(SSeaAreaData) == 0x38, "SSeaAreaData size");

static const SSeaAreaData c_aSeaAreaData[8] = {
    { "\x96k\x8a" "C",              { 19200, 2720 }, { 22880,  5120 }, { 8, 8, 8, 8, 1, 6, 8, 8 } },
    { "\x92n\x92\x86\x8a" "C",      { 17760, 3840 }, { 24320,  8160 }, { 0, 8, 8, 8, 2, 8, 6, 8 } },
    { "\x83" "A\x83t\x83\x8a\x83J", { 16640, 8000 }, { 26368, 14400 }, { 1, 3, 8, 8, 8, 8, 8, 6 } },
    { "\x83" "C\x83\x93\x83h\x97m", { 24320, 5920 }, { 31360, 10560 }, { 8, 8, 8, 4, 8, 2, 8, 8 } },
    { "\x93\x8c\x93\xec\x83" "A\x83W\x83" "A", { 30560, 8000 }, { 35200, 11200 }, { 5, 8, 8, 8, 8, 8, 8, 3 } },
    { "\x93\x8c\x83" "A\x83W\x83" "A", { 31360, 5056 }, { 35840, 8000 }, { 8, 8, 8, 8, 4, 8, 8, 8 } },
    { "\x90V\x91\xe5\x97\xa4",      {  7040, 5200 }, { 16640, 11520 }, { 8, 0, 1, 2, 8, 8, 8, 8 } },
    { "\x91S\x90\xa2\x8a" "E",      {     0,    0 }, { 40000, 20000 }, { 8, 8, 8, 8, 8, 8, 8, 8 } },
};

static int s_anSeaAreaOrder[7] = { 0, 1, 3, 2, 4, 5, 6 };

// FUNCTION: DK4HD 0x14020c240
static RECT MakeSlideLimitRect(BOOL bVertical, const RECT& rcTrack, const SIZE& sizeBox) {
    if (bVertical) {
        RECT rc;
        rc.left = rcTrack.left;
        rc.top = rcTrack.top;
        rc.right = rcTrack.left;
        rc.bottom = rcTrack.bottom - sizeBox.cy;
        return rc;
    } else {
        RECT rc;
        rc.left = rcTrack.left;
        rc.top = rcTrack.top;
        rc.right = rcTrack.right - sizeBox.cx;
        rc.bottom = rcTrack.top;
        return rc;
    }
}

// FUNCTION: DK4HD 0x140207660
CArrowButton::CArrowButton() {
}

// FUNCTION: DK4HD 0x140207920
CScrollBar::CScrollBar() {
    m_bEnabled = FALSE;
}

// FUNCTION: DK4HD 0x140207960
CScrollBarView::CScrollBarView() {
    m_pBackSprite = NULL;
    m_pFrontSprite = NULL;
    m_pSmallArrow = NULL;
    m_pLargeArrow = NULL;
    m_pScrollBox = NULL;
    for (int i = 0; i < 9; ++i) {
        m_apSurf[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x140207be0
CScrollBox::CScrollBox(BOOL bBlink) {
    m_bBlink = bBlink;
    m_bOver = FALSE;
}

// FUNCTION: DK4HD 0x140207e40
CArrowButton::~CArrowButton() {
}

// FUNCTION: DK4HD 0x140208000
CScrollBar::~CScrollBar() {
}

// FUNCTION: DK4HD 0x140208020
CScrollBarView::~CScrollBarView() {
    Release();
}

// FUNCTION: DK4HD 0x140208180
CScrollBox::~CScrollBox() {
}

// FUNCTION: DK4HD 0x1402086d0
void CScrollBarView::AdjustBoxPos() {
    if (IsEnable() && m_pScrollBox != NULL) {
        m_pScrollBox->Move(GetScrollBoxPos());
    }
}

// FUNCTION: DK4HD 0x1402087b0
BOOL CScrollBarView::Create(int nStyle, int nTotal, int nPage, int nPos, int nPriority,
                            const RECT& rcBar, intptr_t nId, CView* pParent) {
    if (CRectView::Create(rcBar, nId, pParent)) {
        m_nStyle = nStyle;
        if (Init(nTotal, nPage, nPos)) {
            POINT pos = GetParent()->GetScreenPos() + GetRectTopLeft(rcBar);
            SIZE size = GetRectSize(rcBar);
            RECT rc = MakeRectSize(pos, *reinterpret_cast<const POINT*>(&size));
            m_pBackSprite = new CSurfaceSprite();
            m_pBackSprite->Create(reinterpret_cast<const CSize*>(&size));
            m_pBackSprite->Attach(rc, nPriority, NULL);
            m_pFrontSprite = new CSurfaceSprite();
            m_pFrontSprite->Create(reinterpret_cast<const CSize*>(&size));
            m_pFrontSprite->Attach(rc, nPriority + 2, NULL);
            LoadSurfaces(rcBar);
            m_sizeScrollBox = MakeSize(16, 16);
            m_rcTrack = m_rcBar;
            if (m_nStyle == 0) {
                m_rcTrack.top += m_sizeArrow.cy;
                m_rcTrack.bottom -= m_sizeArrow.cy;
                m_sizeScrollBox.cx = GetRectWidth(m_rcTrack);
                if (GetTotal() > 0) {
                    m_sizeScrollBox.cy = GetMaxInt(m_sizeScrollBox.cy, (GetRectHeight(m_rcTrack) * GetPage()) / GetTotal());
                }
            } else {
                m_rcTrack.left += m_sizeArrow.cx;
                m_rcTrack.right -= m_sizeArrow.cx;
                if (GetTotal() > 0) {
                    m_sizeScrollBox.cx = GetMaxInt(m_sizeScrollBox.cx, (GetRectWidth(m_rcTrack) * GetPage()) / GetTotal());
                }
                m_sizeScrollBox.cy = GetRectHeight(m_rcTrack);
            }
            if (m_apSurf[4] == NULL && m_apSurf[7] != NULL) {
                m_apSurf[4] = new CSurface();
                m_apSurf[4]->Create(reinterpret_cast<const CSize*>(&m_sizeScrollBox));
                if (m_nBoxMidHeight <= m_sizeScrollBox.cy) {
                    RECT rcUpper = { 0, 0, m_sizeScrollBox.cx, m_nBoxCapHeight };
                    RECT rcLower = { 0, m_sizeScrollBox.cy - m_nBoxCapHeight, m_sizeScrollBox.cx, m_sizeScrollBox.cy };
                    for (int y = m_nBoxCapHeight; y < m_sizeScrollBox.cy - m_nBoxCapHeight; y += m_nBoxMidHeight) {
                        rc = RECT{ 0, y, m_sizeScrollBox.cx, y + m_nBoxMidHeight };
                        m_apSurf[4]->CopyFrom(m_apSurf[7], &rc, NULL);
                    }
                    if (m_apSurf[6] != NULL && m_apSurf[8] != NULL) {
                        m_apSurf[4]->CopyFrom(m_apSurf[6], &rcUpper, NULL);
                        m_apSurf[4]->CopyFrom(m_apSurf[8], &rcLower, NULL);
                    }
                } else {
                    m_apSurf[4]->CopyFrom(m_apSurf[7], NULL, NULL);
                }
            }
            m_pScrollBox = new CScrollBox(m_nStyle == 1);
            SIZE _sizeScrollBox = m_sizeScrollBox;
            if (m_nStyle == 1) {
            }
            RECT rcScrollBox = MakeRectSize(POS_ZERO, *reinterpret_cast<const POINT*>(&_sizeScrollBox));
            m_pScrollBox->Create(nPriority + 1, rcScrollBox, m_apSurf[4], m_apSurf[5], 2, this, TRUE);
            m_pScrollBox->Move(GetScrollBoxPos());
            if (m_nStyle == 1) {
                CSurfaceBase_SetColorKeyPoint(m_pScrollBox, &POS_ZERO, -1);
            }
            m_pScrollBox->Open();
            m_pScrollBox->SetLimitRect(MakeSlideLimitRect(IsVertical(), m_rcTrack, m_sizeScrollBox));
            if (m_apSurf[0] != NULL && m_apSurf[2] != NULL) {
                m_pSmallArrow = new CArrowButton();
                RECT rcSmallArrow = MakeRectFromSize(m_sizeArrow);
                m_pSmallArrow->Create(nPriority + 1, rcSmallArrow, m_apSurf[0], m_apSurf[1], 0, this, TRUE);
                m_pSmallArrow->Open();
                m_pLargeArrow = new CArrowButton();
                RECT rcLargeArrow = MakeRectSize(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(GetRectSize(rcBar))) - *reinterpret_cast<const POINT*>(&m_sizeArrow), *reinterpret_cast<const POINT*>(&m_sizeArrow));
                m_pLargeArrow->Create(nPriority + 1, rcLargeArrow, m_apSurf[2], m_apSurf[3], 1, this, TRUE);
                m_pLargeArrow->Open();
            }
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140209d30
void CScrollBarView::Release() {
    if (m_pSmallArrow != NULL) {
        m_pSmallArrow->Release();
        delete m_pSmallArrow;
        m_pSmallArrow = NULL;
    }
    if (m_pLargeArrow != NULL) {
        m_pLargeArrow->Release();
        delete m_pLargeArrow;
        m_pLargeArrow = NULL;
    }
    if (m_pScrollBox != NULL) {
        m_pScrollBox->Release();
        delete m_pScrollBox;
        m_pScrollBox = NULL;
    }
    if (m_pBackSprite != NULL) {
        m_pBackSprite->Release();
        m_pBackSprite->Detach();
        delete m_pBackSprite;
        m_pBackSprite = NULL;
    }
    if (m_pFrontSprite != NULL) {
        m_pFrontSprite->Release();
        m_pFrontSprite->Detach();
        delete m_pFrontSprite;
        m_pFrontSprite = NULL;
    }
    CView::Release();
    for (int i = 0; i < 9; ++i) {
        if (m_apSurf[i] != NULL) {
            m_apSurf[i]->Release();
            delete m_apSurf[i];
            m_apSurf[i] = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x14020a3d0
void CScrollBarView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    if (IsEnable()) {
        switch (nId) {
        case 0:
            LineUp(1);
            break;
        case 1:
            LineDown(1);
            break;
        case 2: {
            const POINT* pPos = static_cast<const POINT*>(pParam);
            if (pPos != NULL) {
                SetPosFromBoxPos(*pPos);
            }
            break;
        }
        }
    }
}

// FUNCTION: DK4HD 0x14020a4f0
void CScrollBox::Update() {
    if (m_bOver) {
        if (++m_nBlinkCount > 7) {
            m_nBlinkCount = 0;
            ChangeState(GetState() == 0 ? 2 : 0);
        }
    }
}

// FUNCTION: DK4HD 0x14020a5e0
int CScrollBar::GetMaxPos() const {
    return m_nTotal - m_nPage;
}

// FUNCTION: DK4HD 0x14020a600
CPoint CScrollBarView::GetScrollBoxPos() const {
    if (IsEnable()) {
        int nOffset = (CScrollBar::GetPos() * GetTrackLength()) / GetMaxPos();
        if (IsVertical()) {
            return *reinterpret_cast<const CPoint*>(&static_cast<const SIZE&>(MakeSize(m_rcTrack.left, m_rcTrack.top + nOffset)));
        } else {
            return *reinterpret_cast<const CPoint*>(&static_cast<const SIZE&>(MakeSize(
                m_rcTrack.left + nOffset,
                m_rcTrack.top - (m_pScrollBox->CRectView::GetSize().y - m_sizeScrollBox.cy))));
        }
    }
    return *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(GetRectTopLeft(m_rcTrack)));
}

// FUNCTION: DK4HD 0x14020a7f0
int CScrollBarView::GetTrackLength() const {
    if (IsVertical()) {
        return GetRectHeight(m_rcTrack) - m_sizeScrollBox.cy;
    } else {
        return GetRectWidth(m_rcTrack) - m_sizeScrollBox.cx;
    }
}

// FUNCTION: DK4HD 0x14020a880
BOOL CScrollBar::Init(int nTotal, int nPage, int nPos) {
    m_nTotal = nTotal;
    m_nPage = nPage;
    m_bEnabled = (m_nTotal > 0 && m_nPage < m_nTotal);
    m_nPos = -1;
    SetPos(nPos);
    return m_bEnabled;
}

// FUNCTION: DK4HD 0x14020a950
void CScrollBarView::LoadSurfaces(const RECT& rc) {
    m_sizeArrow = GetRectSize(rc);
    if (m_nStyle == 0) {
        m_sizeArrow.cy = m_sizeArrow.cx;
    } else {
        m_sizeArrow.cx = (m_sizeArrow.cy * 3) / 2;
    }
    m_rcBar = MakeRectSize(POS_ZERO, *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(GetRectSize(rc))));
    if (m_nStyle == 0) {
        m_apSurf[0] = new CSurface();
        m_apSurf[0]->LoadFromFile("InfoBox2.dk4", 0x2C, 0, 0);
        m_apSurf[1] = new CSurface();
        m_apSurf[1]->LoadFromFile("InfoBox2.dk4", 0x2D, 0, 0);
        m_apSurf[2] = new CSurface();
        m_apSurf[2]->LoadFromFile("InfoBox2.dk4", 0x2A, 0, 0);
        m_apSurf[3] = new CSurface();
        m_apSurf[3]->LoadFromFile("InfoBox2.dk4", 0x2B, 0, 0);
        m_nBoxCapHeight = 8;
        m_nBoxMidHeight = 8;
        m_apSurf[7] = new CSurface();
        m_apSurf[7]->LoadFromFile("InfoBox2.dk4", 0x23, 0, 0);
        m_apSurf[6] = new CSurface();
        m_apSurf[6]->LoadFromFile("InfoBox2.dk4", 0x24, 0, 0);
        m_apSurf[8] = new CSurface();
        m_apSurf[8]->LoadFromFile("InfoBox2.dk4", 0x25, 0, 0);
    } else {
        m_apSurf[0] = new CSurface();
        m_apSurf[0]->LoadFromFile("InfoBox.dk4", 0, 0, 0);
        m_apSurf[2] = new CSurface();
        m_apSurf[2]->LoadFromFile("InfoBox.dk4", 1, 0, 0);
        m_apSurf[4] = new CSurface();
        m_apSurf[4]->LoadFromFile("mainbox.dk4", 1, 0, 0);
        m_apSurf[5] = new CSurface();
        m_apSurf[5]->LoadFromFile("mainbox.dk4", 2, 0, 0);
    }
}

// FUNCTION: DK4HD 0x14020b420
BOOL CScrollBarView::IsVertical() const {
    return m_nStyle == 0;
}

// FUNCTION: DK4HD 0x14020b480
BOOL CScrollBar::PageDown() {
    return SetPos(m_nPos + m_nPage);
}

// FUNCTION: DK4HD 0x14020b4d0
BOOL CScrollBar::PageUp() {
    return SetPos(m_nPos - m_nPage);
}

// FUNCTION: DK4HD 0x14020b530
BOOL CScrollBar::LineDown(int nStep) {
    return SetPos(m_nPos + nStep);
}

// FUNCTION: DK4HD 0x14020b580
BOOL CScrollBar::LineUp(int nStep) {
    return SetPos(m_nPos - nStep);
}

// FUNCTION: DK4HD 0x14020b5f0
void CScrollBarView::OnButton(const POINT* pPos) {
    if (IsEnable() && pPos != NULL) {
        BOOL bPageDown = FALSE;
        CPoint posScrollBar = m_pScrollBox->GetPos();
        SIZE sizeBox = GetRectSize(m_pScrollBox->CModelFlatSprite::GetRect());
        if (IsVertical()) {
            if (posScrollBar.y <= pPos->y && pPos->y <= posScrollBar.y + sizeBox.cy) {
                return;
            }
        } else {
            if (posScrollBar.x <= pPos->x && pPos->x <= posScrollBar.x + sizeBox.cx) {
                return;
            }
        }
        if (IsVertical()) {
            bPageDown = (posScrollBar.y < pPos->y);
        } else {
            bPageDown = (posScrollBar.x < pPos->x);
        }
        if (bPageDown) {
            PageDown();
        } else {
            PageUp();
        }
    }
}

// FUNCTION: DK4HD 0x14020b980
void CScrollBarView::OnClose() {
    if (m_pSmallArrow != NULL) {
        m_pSmallArrow->OnClose();
    }
    if (m_pLargeArrow != NULL) {
        m_pLargeArrow->OnClose();
    }
    if (m_pScrollBox != NULL) {
        m_pScrollBox->OnClose();
    }
}

// FUNCTION: DK4HD 0x14020bb00
BOOL CScrollBarView::OnUnusedEvent(void* pArg1, void* pArg2, void* pArg3) {
    (void)pArg1;
    (void)pArg2;
    (void)pArg3;
    IsEnable();
    return FALSE;
}

// FUNCTION: DK4HD 0x14020bc40
void CScrollBox::OnMouseOver(BOOL bOver) {
    if (m_bBlink) {
        m_bOver = bOver;
        m_nBlinkCount = 15;
        if (!bOver) {
            ChangeState(0);
        }
    } else {
        CSurfaceSpriteSlideButton::OnMouseOver(bOver);
    }
}

// FUNCTION: DK4HD 0x14020bd10
void CScrollBarView::OnChangePos() {
    AdjustBoxPos();
    NotifyParent(GetId(), NULL);
}

// FUNCTION: DK4HD 0x14020bdb0
void CScrollBarView::OnOpen() {
    if (m_pSmallArrow != NULL) {
        m_pSmallArrow->OnOpen();
    }
    if (m_pLargeArrow != NULL) {
        m_pLargeArrow->OnOpen();
    }
    if (m_pScrollBox != NULL) {
        m_pScrollBox->OnOpen();
    }
}

// FUNCTION: DK4HD 0x14020bf40
BOOL CScrollBarView::OnChar(DWORD dwChar) {
    dwChar = static_cast<int>(dwChar) / 120;
    if (static_cast<int>(dwChar) != 0) {
        if (static_cast<int>(dwChar) > 0) {
            LineUp(static_cast<int>(dwChar));
        } else {
            LineDown(-static_cast<int>(dwChar));
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14020c020
BOOL CScrollBar::SetPos(int nPos) {
    if (!m_bEnabled) {
        nPos = 0;
    } else {
        nPos = Clamp<int>(0, nPos, GetMaxPos());
    }
    if (m_nPos != nPos) {
        m_nPos = nPos;
        OnChangePos();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14020c0d0
BOOL CScrollBarView::SetPosFromBoxPos(const POINT& ptBox) {
    if (IsEnable()) {
        int nOffset = 0;
        if (IsVertical()) {
            nOffset = ptBox.y - m_rcTrack.top;
        } else {
            nOffset = ptBox.x - m_rcTrack.left;
        }
        int nHalfStep = GetTrackLength() / (GetMaxPos() * 2);
        int nPos = ((nOffset + nHalfStep) * GetMaxPos()) / GetTrackLength();
        nPos = Clamp<int>(0, nPos, GetMaxPos());
        return CScrollBar::SetPos(nPos);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14020c3f0
const SSeaAreaData* GetSeaAreaData(int nSeaArea) {
    if (nSeaArea >= 0 && nSeaArea < 7) {
        return &c_aSeaAreaData[nSeaArea];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14020c430
const SSeaAreaData* GetSeaAreaMapData(int nSeaAreaMap) {
    if (nSeaAreaMap >= 0 && nSeaAreaMap < 8) {
        return &c_aSeaAreaData[nSeaAreaMap];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14020c470
int GetSeaAreaFromPos(const POINT& pt) {
    for (int i = 0; i < 7; ++i) {
        if (c_aSeaAreaData[s_anSeaAreaOrder[i]].Contains(pt)) {
            return s_anSeaAreaOrder[i];
        }
    }
    return 8;
}
