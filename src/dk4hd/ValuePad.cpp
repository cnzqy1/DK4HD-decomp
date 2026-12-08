#include "Base/UiLayout.h"

#include "ValuePad.h"

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...);
};

class CSystemData {
public:
    int GetBgmVolume() const;
    int GetSeVolume() const;
    BOOL IsBgmEnable() const;
    BOOL IsSeEnable() const;
    void SetBgmEnable(BOOL bEnable);
    void SetBgmVolume(int nVol);
    void SetSeEnable(BOOL bEnable);
    void SetSeVolume(int nVol);
};

class CSound {
public:
    int GetCurrentBgm() const;
    void PlayBgm(int nBgmId, int bForce, int bLoop, float fStartPos);
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos);
    void SetBgmVolume();
    void SetSeVolume();
    void StopBgm(int nFadeMs);
};

class CDk4Game;
class CDk4Game {
public:
    BOOL IsRunning() const; // 0x1400a8ba0
};

extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0
extern CSystemData g_SystemData;             // 0x144298eb0
extern CSound g_Sound;                       // 0x14429f990
extern CDk4Game g_Dk4Game;                   // 0x1442988f0

extern int GetDaysInMonth(int nMonth);                                                           // 0x1402ab9c0

extern POINT ScalePoint(POINT pt, BOOL bScale);                                                  // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                                                     // 0x14002f050
extern RECT MakeRectSize(const POINT& pos, const POINT& size);                                   // 0x1400308a0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);           // 0x140034dc0
extern SIZE MakeSize(int cx, int cy);                                                            // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);                                              // 0x140036210
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern int DeckMinInt(int a, int b);                                                             // 0x140094060
extern BOOL ShowYesNoNarrationId(int nMsgId, ...);                                               // 0x1401484c0
extern void WaitInputRelease();                                                                  // 0x14029ff20
extern char* LongToString(int32_t nValue);                                                       // 0x140246370

#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define MakeRectSize(pt, sz) MakeRectSize((pt), *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))
#define CSurfaceBase_FillColor(s, r, c) CSurface_FillRectColor(static_cast<CSurface*>(s), (r), (c))
#define MinInt DeckMinInt
#define ConfirmMessage ShowYesNoNarrationId
#define CSound_GetBgmId(p) ((p)->GetCurrentBgm())
#define CGame_IsRunning(p) (reinterpret_cast<const CDk4Game*>(p)->IsRunning())
#define g_Game (&g_Dk4Game)

// FUNCTION: DK4HD 0x140293040
inline RECT& operator+=(RECT& rc, const POINT& pt) {
    rc.left += pt.x;
    rc.top += pt.y;
    rc.right += pt.x;
    rc.bottom += pt.y;
    return rc;
}

// FUNCTION: DK4HD 0x1402917e0
CDatePadView::CDatePadView(BOOL bLeapYear) {
    m_bLeapYear = bLeapYear;
    m_nMonth = -1;
    m_nDay = 0;
    m_pBackSurface = NULL;
}

// FUNCTION: DK4HD 0x140291cd0
CInvestmentPadView::CInvestmentPadView()
    : m_nUnit(0),
      m_nSelect(-1),
      m_nMaxIndex(0),
      m_pSurfBtn(NULL),
      m_pSurfBg(NULL),
      m_aRect{
          MakeRectSize(m_aPos[0], m_aSize[0]),
          MakeRectSize(m_aPos[1], m_aSize[1]),
          MakeRectSize(m_aPos[2], m_aSize[2]),
          MakeRectSize(m_aPos[3], m_aSize[3]),
          MakeRectSize(m_aPos[4], m_aSize[4]),
          MakeRectSize(m_aPos[5], m_aSize[5]),
          MakeRectSize(m_aPos[6], m_aSize[6]),
      } {
}

// FUNCTION: DK4HD 0x140292660
CVolumePadView::CVolumePadView() {
    m_nVolume = -1;
    m_bEnable = TRUE;
}

// FUNCTION: DK4HD 0x140292c50
CDatePadView::~CDatePadView() {
}

// FUNCTION: DK4HD 0x140292da0
CInvestmentPadView::~CInvestmentPadView() {
}

// FUNCTION: DK4HD 0x140292ef0
CVolumePadView::~CVolumePadView() {
}

// FUNCTION: DK4HD 0x140293450
BOOL ShowVolumePad(int nType, int nPriority) {
    CVolumePadView cVolumePadView;
    int nVolume = nType ? g_SystemData.GetSeVolume() : g_SystemData.GetBgmVolume();
    BOOL bEnable = nType ? g_SystemData.IsSeEnable() : g_SystemData.IsBgmEnable();
    BOOL bRet = cVolumePadView.Show(nType, nPriority, bEnable, nVolume);
    g_Sound.SetSeVolume();
    g_Sound.SetBgmVolume();
    return bRet;
}

// FUNCTION: DK4HD 0x140293620
void CDatePadView::SetMonth(int nMonth) {
    if (nMonth < 0) {
        nMonth = 11;
    } else if (nMonth >= 12) {
        nMonth = 0;
    }
    m_nMonth = nMonth;
    int nDays = GetDays();
    m_nDay = MinInt(m_nDay, nDays - 1);
    DrawSurface();
    CView* pChild = GetHeadChild();
    while (pChild != NULL) {
        intptr_t nId = pChild->GetId();
        if (nId >= 4 && nId < 35) {
            if (pChild->GetId() - 4 < nDays) {
                pChild->Open();
            } else {
                pChild->Close();
            }
        }
        pChild = GetNextChild(pChild);
    }
}

// FUNCTION: DK4HD 0x1402937c0
BOOL CDatePadView::Create(const POINT& pos, int nPriority) {
    m_pBackSurface = new CSurface();
    SIZE size = ScaleSize(m_aSize[1], TRUE);
    RECT rc = MakeRectSize(POS_ZERO, size);
    m_pBackSurface->Create(reinterpret_cast<const CSize*>(&size));
    m_pBackSurface->LoadG1TEx("InfoBox2.dk4", 0, &rc, NULL, 0, 0);
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), -1, NULL);
    if (bRet) {
        SetBackSurface(m_pBackSurface);
        CSurfaceBase_FillColor(this, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(this, &POS_ZERO, -1);
        for (int i = 0; i < 31; ++i) {
            CPushButton* pBtn = new CPushButton();
            pBtn->Create(GetDayRect(i), i + 4, this);
            pBtn->Open();
        }
        CStandardGraphicalButton* pPrev = new CStandardGraphicalButton();
        rc = ScaleRect(MakeRectSize(m_aPos[6] - m_aPos[1], m_aSize[6]), TRUE);
        pPrev->Create(nPriority, rc, 2, this, "InfoBox.dk4", 0x59, NULL, TRUE, NULL, 0);
        pPrev->Open();
        CStandardGraphicalButton* pNext = new CStandardGraphicalButton();
        rc = ScaleRect(MakeRectSize(m_aPos[7] - m_aPos[1], m_aSize[7]), TRUE);
        pNext->Create(nPriority, rc, 3, this, "InfoBox.dk4", 0x5C, NULL, TRUE, NULL, 0);
        pNext->Open();
        CStandardGraphicalButton* pOk = new CStandardGraphicalButton();
        rc = ScaleRect(MakeRectSize(m_aPos[8] - m_aPos[1], m_aSize[8]), TRUE);
        pOk->Create(nPriority, rc, 0, this, "InfoBox.dk4", 0x14, "\x8c\x88\x92\xe8", TRUE, NULL, 0);
        pOk->Open();
        SetMonth(m_nMonth);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140294500
BOOL CInvestmentPadView::Create(UINT nUnit, UINT nMaxAmount, int nPriority, const POINT* pPos) {
    if (nUnit <= 0) {
        return FALSE;
    }
    m_nUnit = nUnit;
    m_nMaxIndex = nMaxAmount / nUnit - 1;
    SIZE size = ScaleSize(m_aSize[0], TRUE);
    POINT pos = pPos ? ScalePoint(*pPos, TRUE) : ScalePoint(m_aPos[0], TRUE);
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), -1, NULL);
    if (bRet) {
        m_pSurfBg = new CSurface();
        m_pSurfBg->LoadFromFile("InfoBox2.dk4", 0x1C, 0, 0);
        CopyFrom(m_pSurfBg, NULL, NULL);
        m_pSurfBtn = new CSurface();
        m_pSurfBtn->LoadFromFile("InfoBox2.dk4", 0x20, 0, 0);
        for (int nRow = 0; nRow < 4; ++nRow) {
            for (int nCol = 0; nCol < 5; ++nCol) {
                CSurfaceSpritePushButton* pBtn = new CSurfaceSpritePushButton();
                pBtn->Create(
                    nPriority,
                    ScaleRect(
                        MakeRectWH(
                            m_aPos[1].x + nCol * m_aPos[2].x,
                            m_aPos[1].y + nRow * m_aPos[2].y,
                            m_aSize[1].cx,
                            m_aSize[1].cy),
                        TRUE),
                    m_pSurfBtn,
                    m_pSurfBtn,
                    nRow * 5 + nCol + 2,
                    this,
                    TRUE);
                pBtn->Open();
            }
        }
        CStandardGraphicalButton* pOk = new CStandardGraphicalButton();
        pOk->Create(nPriority, ScaleRect(m_aRect[3], TRUE), 0, this, "InfoBox.dk4", 0x14, "\x8c\x88\x92\xe8", TRUE, NULL, 0);
        pOk->Open();
        CStandardGraphicalButton* pCancel = new CStandardGraphicalButton();
        pCancel->Create(nPriority, ScaleRect(m_aRect[4], TRUE), 1, this, "InfoBox.dk4", 0x11, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, 0);
        pCancel->Open();
        SetSelect(0);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1402950e0
BOOL CVolumePadView::Create(const POINT& pos, int nPriority) {
    RECT rcBase = MakeRectSize(pos, ScaleSize(m_aSize[0], TRUE));
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, rcBase, -1, NULL);
    if (bRet) {
        LoadG1TEx("InfoBox2.dk4", 0x27, NULL, NULL, 0, 0);
        POINT pos1;
        SIZE size1 = ScaleSize(m_aSize[5], TRUE);
        for (int i = 0; i < 8; ++i) {
            pos1 = ScalePoint(m_aPos[i + 5] - m_aPos[0], TRUE);
            CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
            pBtn->Create(nPriority, MakeRectSize(pos1, size1), i + 4, this, "InfoBox2.dk4", 0x22, -1, TRUE);
            pBtn->Open();
        }
        pos1 = ScalePoint(m_aPos[2] - m_aPos[0], TRUE);
        size1 = ScaleSize(m_aSize[2], TRUE);
        CStandardGraphicalButton* pOn = new CStandardGraphicalButton();
        pOn->Create(nPriority, MakeRectSize(pos1, size1), 2, this, "InfoBox.dk4", 0x56, "\x82n\x82m", TRUE, NULL, 0);
        pOn->Open();
        pos1 = ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
        size1 = ScaleSize(m_aSize[1], TRUE);
        CStandardGraphicalButton* pOff = new CStandardGraphicalButton();
        pOff->Create(nPriority, MakeRectSize(pos1, size1), 3, this, "InfoBox.dk4", 0x53, "\x82n\x82" "e\x82" "e", TRUE, NULL, 0);
        pOff->Open();
        pos1 = ScalePoint(m_aPos[3] - m_aPos[0], TRUE);
        size1 = ScaleSize(m_aSize[3], TRUE);
        CStandardGraphicalButton* pOk = new CStandardGraphicalButton();
        pOk->Create(nPriority, MakeRectSize(pos1, size1), 0, this, "InfoBox.dk4", 0x35, "\x8c\x88\x92\xe8", TRUE, NULL, 0);
        pOk->Open();
        pos1 = ScalePoint(m_aPos[4] - m_aPos[0], TRUE);
        size1 = ScaleSize(m_aSize[4], TRUE);
        CStandardGraphicalButton* pCancel = new CStandardGraphicalButton();
        pCancel->Create(nPriority, MakeRectSize(pos1, size1), 1, this, "InfoBox.dk4", 0x23, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, 0);
        pCancel->Open();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140295ff0
void CDatePadView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
    GetSelectMarker()->Release();
    if (m_pBackSurface != NULL) {
        m_pBackSurface->Release();
        delete m_pBackSurface;
        m_pBackSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x140296130
void CInvestmentPadView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
    if (m_pSurfBtn != NULL) {
        m_pSurfBtn->Release();
        delete m_pSurfBtn;
        m_pSurfBtn = NULL;
    }
    if (m_pSurfBg != NULL) {
        m_pSurfBg->Release();
        delete m_pSurfBg;
        m_pSurfBg = NULL;
    }
}

// FUNCTION: DK4HD 0x140296300
void CVolumePadView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140296370
void CDatePadView::DrawSurface() {
    CSurfaceBase_FillColor(this, NULL, 0xFF00FF);
    CSurfaceTextArea cWriter(this);
    POINT pos = ScalePoint(m_aPos[5] - m_aPos[1], TRUE);
    SIZE size = ScaleSize(m_aSize[5], TRUE);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(ScaleSize((SIZE{ 20, 40 }), TRUE))));
    const char* pszText;
    cWriter.SetRect(MakeRectSize(pos, size));
    cWriter.SetPos(pos);
    pszText = g_RingStringBuffer.Format("%s\x8c\x8e", LongToString(m_nMonth + 1));
    cWriter.DrawTextCenter(pszText, FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    cWriter.InitArea();
    cWriter.SetTextColor(0xFF191919);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(ScaleSize((SIZE{ 16, 32 }), TRUE))));
    int nDays = GetDays();
    for (int i = 0; i < nDays; ++i) {
        RECT rc = GetDayRect(i);
        cWriter.SetRect(rc);
        cWriter.SetPos(GetRectTopLeft(rc));
        pszText = g_RingStringBuffer.Format("%s", LongToString(i + 1));
        cWriter.DrawTextCenter(pszText, FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    }
    RECT rc = GetDayRect(m_nDay);
    InflateRectAll(rc, 2);
    rc += GetPos();
    GetSelectMarker()->ShowType(rc, 3, NULL, 601);
    Invalidate();
}

// FUNCTION: DK4HD 0x140296970
void CDatePadView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
        EndModal(nId, TRUE);
        break;
    case 1:
        EndModal(nId, TRUE);
        break;
    case 2:
        SetMonth(m_nMonth - 1);
        break;
    case 3:
        SetMonth(m_nMonth + 1);
        break;
    default:
        if (nId >= 4 && nId < 35) {
            m_nDay = static_cast<int>(nId - 4);
            DrawSurface();
        }
        break;
    }
}

// FUNCTION: DK4HD 0x140296b10
void CInvestmentPadView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
    case 1:
        EndModal(nId, TRUE);
        break;
    default:
        if (nId >= 2 && nId < 22) {
            SetSelect(static_cast<int>(nId - 2));
        }
        break;
    }
}

// FUNCTION: DK4HD 0x140296c00
void CVolumePadView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
    case 1:
        EndModal(nId, TRUE);
        break;
    case 2:
        SetEnable(TRUE);
        break;
    case 3:
        SetEnable(FALSE);
        break;
    default:
        if (nId >= 4 && nId < 12) {
            SetVolume(static_cast<int>(nId - 4));
        }
        break;
    }
}

// FUNCTION: DK4HD 0x140296d30
UINT CInvestmentPadView::GetAmount(int nIndex) const {
    return m_nUnit * (nIndex + 1);
}

// FUNCTION: DK4HD 0x140296d60
UINT CInvestmentPadView::GetSelectAmount() const {
    return GetAmount(m_nSelect);
}

// FUNCTION: DK4HD 0x140296db0
int CDatePadView::GetDays() const {
    int nDays = GetDaysInMonth(m_nMonth);
    if (m_bLeapYear && m_nMonth == 1) {
        return nDays + 1;
    }
    return nDays;
}

// FUNCTION: DK4HD 0x140296e30
RECT CDatePadView::GetDayRect(int nDay) const {
    int nCol = nDay % 7;
    int nRow = nDay / 7;
    POINT pos = ScalePoint(m_aPos[2] - m_aPos[1], TRUE);
    SIZE size = ScaleSize(m_aSize[2], TRUE);
    SIZE dist = ScaleSize(MakeSize(m_aPos[3].x - m_aPos[2].x, m_aPos[4].y - m_aPos[2].y), TRUE);
    pos.x += nCol * dist.cx;
    pos.y += nRow * dist.cy;
    return MakeRectSize(pos, size);
}

// FUNCTION: DK4HD 0x140297120
UINT CInvestmentPadView::Show(UINT nUnit, UINT nMaxAmount, int nPriority) {
    if (Create(nUnit, nMaxAmount, nPriority, NULL)) {
        SetSelect(0);
        Open();
        Modal(-1);
        Close();
    }
    UINT nRet = 0;
    if (GetModalResult() == 0) {
        nRet = GetSelectAmount();
    }
    Release();
    return nRet;
}

// FUNCTION: DK4HD 0x1402972a0
UINT ShowInvestmentPad(UINT nUnit, UINT nMaxAmount, int nPriority) {
    CInvestmentPadView cPadView;
    return cPadView.Show(nUnit, nMaxAmount, nPriority);
}

// FUNCTION: DK4HD 0x140297390
BOOL ShowDatePad(int* pMonth, int* pDay, BOOL bLeapYear, BOOL bConfirm, int nPriority) {
    CDatePadView cDatePadView(bLeapYear);
    return cDatePadView.Show(pMonth, pDay, bConfirm, nPriority);
}

// FUNCTION: DK4HD 0x1402974a0
BOOL CDatePadView::Show(int* pMonth, int* pDay, BOOL bConfirm, int nPriority) {
    BOOL bRet = FALSE;
    m_nMonth = *pMonth;
    m_nDay = *pDay;
    POINT pos = ScalePoint(m_aPos[1], TRUE);
    if (Create(pos, nPriority)) {
        Open();
        while (CGame_IsRunning(g_Game)) {
            Modal(-1);
            if (GetModalResult() == 0) {
                if (!bConfirm || ConfirmMessage(0x69)) {
                    *pMonth = m_nMonth;
                    *pDay = m_nDay;
                    bRet = TRUE;
                    break;
                }
            } else if (GetModalResult() == 1) {
                bRet = TRUE;
                break;
            }
        }
        Close();
    }
    Release();
    return bRet;
}

// FUNCTION: DK4HD 0x140297730
BOOL CVolumePadView::Show(int nType, int nPriority, BOOL bEnable, int nVolume) {
    m_nType = nType;
    POINT pos = ScalePoint(m_aPos[0], TRUE);
    if (Create(pos, nPriority)) {
        SetEnable(bEnable);
        SetVolume(nVolume);
        Open();
        Modal(-1);
        Close();
    }
    BOOL bRet = FALSE;
    if (GetModalResult() == 0) {
        bRet = TRUE;
    } else {
        SetEnable(bEnable);
        SetVolume(nVolume);
    }
    Release();
    return bRet;
}

// FUNCTION: DK4HD 0x140297a10
BOOL CDatePadView::OnCancel() {
    WaitInputRelease();
    EndModal(1, TRUE);
    return TRUE;
}

// FUNCTION: DK4HD 0x140297a90
void CVolumePadView::UpdateButtons() {
    CView* pChild = GetHeadChild();
    while (pChild != NULL) {
        intptr_t nId = pChild->GetId();
        if (nId >= 4 && nId < 12) {
            CSurfaceSpritePushButton* pBtn = dynamic_cast<CSurfaceSpritePushButton*>(pChild);
            if (pBtn != NULL) {
                if (m_bEnable) {
                    pBtn->Open();
                    pBtn->SetVisible(nId <= m_nVolume + 4);
                } else {
                    pBtn->Close();
                    pBtn->SetVisible(FALSE);
                }
            }
        }
        pChild = GetNextChild(pChild);
    }
}

// FUNCTION: DK4HD 0x140297cc0
void CInvestmentPadView::SetSelect(int nSelect) {
    nSelect = MinInt(nSelect, m_nMaxIndex);
    if (m_nSelect != nSelect) {
        m_nSelect = nSelect;
        {
            RECT rcText = ScaleRect(m_aRect[5], TRUE);
            CSurfaceTextArea cWriter(this);
            cWriter.SetTextColor(0xFFB0E2F5);
            cWriter.SetRect(rcText);
            cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(ScaleSize((SIZE{ 13, 26 }), TRUE))));
            cWriter.DrawTextCenter("\x93\x8a\x8e\x91\x8az", FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
        }
        {
            RECT rcText = ScaleRect(m_aRect[6], TRUE);
            CSurfaceBase_FillColor(this, &rcText, 0xFF00FF);
            CopyFrom(m_pSurfBg, &rcText, &m_aRect[6]);
            CSurfaceTextArea cWriter(this);
            cWriter.SetTextColor(0xFFB0E2F5);
            cWriter.SetRect(rcText);
            cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(ScaleSize((SIZE{ 13, 26 }), TRUE))));
            cWriter.DrawTextCenter(LongToString(GetSelectAmount()), FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
            cWriter.InitArea();
        }
        CView* pChild = GetHeadChild();
        while (pChild != NULL) {
            intptr_t nId = pChild->GetId();
            if (nId >= 2 && nId < 22) {
                CSurfaceSpritePushButton* pBtn = dynamic_cast<CSurfaceSpritePushButton*>(pChild);
                if (pBtn != NULL) {
                    pBtn->SetVisible(nId <= m_nSelect + 2);
                }
            }
            pChild = GetNextChild(pChild);
        }
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140298370
void CVolumePadView::SetEnable(BOOL bEnable) {
    if (m_bEnable != bEnable) {
        m_bEnable = bEnable;
        UpdateButtons();
        if (m_nType != 0) {
            g_SystemData.SetSeEnable(bEnable);
            if (bEnable) {
                g_Sound.PlaySe(1, 2, 1, 0.0f);
                g_SystemData.SetSeVolume(m_nVolume);
                g_Sound.SetSeVolume();
            }
        } else {
            g_SystemData.SetBgmEnable(bEnable);
            int nBgmId = CSound_GetBgmId(&g_Sound);
            if (bEnable) {
                g_Sound.PlayBgm(nBgmId, 1, 1, 0.0f);
                g_SystemData.SetBgmVolume(m_nVolume);
                g_Sound.SetBgmVolume();
            } else {
                g_Sound.StopBgm(0);
                g_Sound.PlayBgm(nBgmId, 0, 1, 0.0f);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140298540
void CVolumePadView::SetVolume(int nVolume) {
    nVolume = MinInt(nVolume, 8);
    if (m_nVolume != nVolume) {
        m_nVolume = nVolume;
        UpdateButtons();
        if (m_nType != 0) {
            g_SystemData.SetSeVolume(m_nVolume);
            g_Sound.SetSeVolume();
            g_Sound.PlaySe(0, 2, 1, 0.0f);
        } else {
            g_SystemData.SetBgmVolume(m_nVolume);
            g_Sound.SetBgmVolume();
        }
    }
}
