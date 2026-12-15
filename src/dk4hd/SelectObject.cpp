#include "Base/UiLayout.h"

#include "SelectObject.h"
#include "Sound.h"
#include <time.h>

#pragma warning(disable: 4250) // inherits via dominance

// ============================================================================
// External declarations
// ============================================================================

class CRingStringBuffer {
public:
    CRingStringBuffer();
    virtual ~CRingStringBuffer();

    char* Format(const char* pszFormat, ...);
    char* GetBuffer();
};

extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0
extern CSound g_Sound;                       // 0x14429f990

extern POINT ScalePoint(POINT pt, BOOL bScale);              // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                 // 0x14002f050
extern SIZE MakeSize(int cx, int cy);                        // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);          // 0x140036210
extern int MakeObjectID(int eType, int nIndex);              // 0x1400bbc80
extern void WaitInputRelease();                              // 0x14029ff20

class CPerson : public CSaveObject {
public:
    virtual const char* GetFirstName() const; // +0x40 (slot 8)
};

class CTown : public CSaveObject {
};


class CFleet : public CSaveObject {
public:
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    int GetDestTown() const;                            // 0x1400f0be0 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
    int IsPlayerForce() const;                          // 0x1400f92e0 (Fleet.cpp)
    int GetOrder() const; // 0x1400c4dc0
};

extern CTown* GetTownByID(int eTown); // 0x1400a8330

class CSurfaceTextAreaEx : public CSurfaceTextArea {
public:
    BOOL SetFontSize(const POINT& pt) {
        return CSurfaceTextArea::SetFontSize(reinterpret_cast<const CSize*>(&pt));
    }
};

// ============================================================================
// Unreferenced byte-unpack helpers present in SelectObject.obj
// ============================================================================

struct SSelectObjectByteUnpack {
    uint8_t m_byVal;
    int UnpackByteA() const;
    int UnpackByteB() const;
};

// FUNCTION: DK4HD 0x14021b440
int SSelectObjectByteUnpack::UnpackByteA() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14021c630
int SSelectObjectByteUnpack::UnpackByteB() const {
    return m_byVal;
}

// ============================================================================
// COLBDrawLine
// ============================================================================

// FUNCTION: DK4HD 0x140215b80
COLBDrawLine::COLBDrawLine() {
}

// FUNCTION: DK4HD 0x140216f60
COLBDrawLine::~COLBDrawLine() {
}

// ============================================================================
// CSelectFleetDrawLine
// ============================================================================

// FUNCTION: DK4HD 0x140215ed0
CSelectFleetDrawLine::CSelectFleetDrawLine() {
}

// FUNCTION: DK4HD 0x140219920
void CSelectFleetDrawLine::Draw(CObject* pObj, CSurfaceTextArea* pWriter, CSurface* pSurf,
                                const RECT& rcLine, BOOL bFocus, BOOL bSelect) {
    CFleet* pFleet = dynamic_cast<CFleet*>(pObj);
    if (bSelect) {
        pSurf->LoadG1TEx("InfoBox.dk4", 0x43, &rcLine, NULL, 0, 0);
    } else if (bFocus) {
        pSurf->LoadG1TEx("InfoBox.dk4", 0x42, &rcLine, NULL, 0, 0);
    } else {
        pSurf->LoadG1TEx("InfoBox.dk4", 0x41, &rcLine, NULL, 0, 0);
    }

    char* pszText = g_RingStringBuffer.GetBuffer();
    reinterpret_cast<CSurfaceTextArea*>(pWriter)->SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 13, 26 }, TRUE))));
    wsprintfA(pszText, "%s\x8a\xcd\x91\xe0", reinterpret_cast<CPerson*>(pFleet->GetLeaderPerson())->GetFirstName());

    char szBuf[31];
    BOOL bHasOrder = FALSE;
    if (!pFleet->IsPlayerFleet() && pFleet->IsPlayerForce()) {
        bHasOrder = TRUE;
        int eTown = pFleet->GetDestTown();
        CTown* pTown = (eTown != 0x62) ? GetTownByID(eTown) : NULL;
        switch (reinterpret_cast<const CFleet*>(pFleet)->GetOrder()) {
        case 1:
            lstrcpyA(szBuf, "\x81i\x8a" "C\x88\xe6\x88\xcf\x94" "C");
            if (pTown) {
                lstrcatA(szBuf, "\x81@");
                lstrcatA(szBuf, pTown->GetName());
            }
            lstrcatA(szBuf, "\x81j");
            break;
        case 2:
            lstrcpyA(szBuf, "\x81i\x8c_\x96\xf1\x81j");
            break;
        case 3:
            lstrcpyA(szBuf, "\x81i\x8a\xf1\x8d`");
            if (pTown) {
                lstrcatA(szBuf, "\x81@");
                lstrcatA(szBuf, pTown->GetName());
            }
            lstrcatA(szBuf, "\x81j");
            break;
        case 4:
            lstrcpyA(szBuf, "\x81i\x8f\xa3\x89\xfa");
            if (pTown) {
                lstrcatA(szBuf, "\x81@");
                lstrcatA(szBuf, pTown->GetName());
            }
            lstrcatA(szBuf, "\x81j");
            break;
        case 5:
            lstrcpyA(szBuf, "\x81i\x8aX\x8dU\x8c\x82");
            if (pTown) {
                lstrcatA(szBuf, "\x81@");
                lstrcatA(szBuf, pTown->GetName());
            }
            lstrcatA(szBuf, "\x81j");
            break;
        case 6:
            lstrcpyA(szBuf, "\x81i\x94s\x91\x96\x81j");
            break;
        case 7:
            lstrcpyA(szBuf, "\x81i\x93\xa6\x96S\x81j");
            break;
        default:
            bHasOrder = FALSE;
            break;
        }
    }

    if (bHasOrder) {
        lstrcatA(pszText, "\x81@");
        lstrcatA(pszText, szBuf);
    }
    pWriter->DrawTextCenter(pszText, FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);
}

// ============================================================================
// CSelectObjectFuncView
// ============================================================================

// FUNCTION: DK4HD 0x140216330
CSelectObjectFuncView::CSelectObjectFuncView()
    : m_nObjectCount(0)
{
}

// FUNCTION: DK4HD 0x1402172a0
CSelectObjectFuncView::~CSelectObjectFuncView() {
}

// FUNCTION: DK4HD 0x140218040
BOOL CSelectObjectFuncView::Create(COLBDrawLine* pDrawer, int nPriority) {
    return Create(m_anObjectKey, m_nObjectCount, pDrawer, NULL, nPriority, TRUE);
}

// FUNCTION: DK4HD 0x1402180d0
BOOL CSelectObjectFuncView::Create(const int* panObjectKey, int nCount, COLBDrawLine* pDrawer,
                                   const POINT* pPos, int nPriority, BOOL bCancel) {
    return CSelectObjectView::Create(panObjectKey, nCount, pDrawer, 0, pPos, nPriority, bCancel);
}

// ============================================================================
// CSelectFleetView
// ============================================================================

// FUNCTION: DK4HD 0x140215f30
CSelectFleetView::CSelectFleetView() {
}

// FUNCTION: DK4HD 0x140217000
CSelectFleetView::~CSelectFleetView() {
}

// FUNCTION: DK4HD 0x140217e50
BOOL CSelectFleetView::Create(const int* paeFleet, int nCount, int nPriority,
                              COLBDrawLine* pDrawer) {
    m_nObjectCount = (nCount < 0xCF) ? nCount : 0xCF;
    for (int i = 0; i < m_nObjectCount; ++i) {
        m_anObjectKey[i] = MakeObjectID(8, paeFleet[i]);
    }
    return CSelectObjectFuncView::Create(pDrawer, nPriority);
}

// ============================================================================
// CSelectForceView
// ============================================================================

// FUNCTION: DK4HD 0x140216130
CSelectForceView::CSelectForceView() {
}

// FUNCTION: DK4HD 0x140217150
CSelectForceView::~CSelectForceView() {
}

// FUNCTION: DK4HD 0x140217f50
BOOL CSelectForceView::Create(const int* paeForce, int nCount, int nPriority) {
    m_nObjectCount = (nCount < 0xCF) ? nCount : 0xCF;
    for (int i = 0; i < m_nObjectCount; ++i) {
        m_anObjectKey[i] = MakeObjectID(4, paeForce[i]);
    }
    return CSelectObjectFuncView::Create(NULL, nPriority);
}

// ============================================================================
// CSelectTownView
// ============================================================================

// FUNCTION: DK4HD 0x140216d60
CSelectTownView::CSelectTownView() {
}

// FUNCTION: DK4HD 0x140217540
CSelectTownView::~CSelectTownView() {
}

// FUNCTION: DK4HD 0x140219320
BOOL CSelectTownView::Create(const int* paeTown, int nCount, int nPriority) {
    m_nObjectCount = (nCount < 0xCF) ? nCount : 0xCF;
    for (int i = 0; i < m_nObjectCount; ++i) {
        m_anObjectKey[i] = MakeObjectID(5, paeTown[i]);
    }
    return CSelectObjectFuncView::Create(NULL, nPriority);
}

// ============================================================================
// CSaveDataScrollView
// ============================================================================

// FUNCTION: DK4HD 0x14021b7d0
void CSaveDataScrollView::LoadSurfaces(const RECT& rcIn) {
    POINT pos = ScalePoint(m_aPos[0] - m_aPos[4], TRUE);
    POINT size = ScalePoint(m_aSize[0], TRUE);
    m_rcBar = MakeRectSize(pos, size);
    m_sizeArrow = *reinterpret_cast<const SIZE*>(&POS_ZERO);
    m_nBoxCapHeight = ScalePoint(m_aSize[1], TRUE).y;
    m_nBoxMidHeight = ScalePoint(m_aSize[2], TRUE).y;

    m_apSurf[6] = new CSurface();
    m_apSurf[6]->LoadFromFile("FirstGrp.dk4", 0x20, 0, 0);

    m_apSurf[7] = new CSurface();
    m_apSurf[7]->LoadFromFile("FirstGrp.dk4", 0x21, 0, 0);

    m_apSurf[8] = new CSurface();
    m_apSurf[8]->LoadFromFile("FirstGrp.dk4", 0x22, 0, 0);

    m_pBackSprite->LoadG1TEx("FirstGrp.dk4", 0x1F, &m_rcBar, NULL, 0, 0);

    RECT rc = MakeRectSize(POS_ZERO, reinterpret_cast<const POINT&>(static_cast<const SIZE&>(GetRectSize(rcIn))));
    m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 0x1E, &rc, NULL, 0, 0);
}

// ============================================================================
// CSelectSaveDataView
// ============================================================================

// FUNCTION: DK4HD 0x140216540
CSelectSaveDataView::CSelectSaveDataView()
    : m_aPos{
        { 0x4A, 0x97 },
        { 0x676, 0x3AC },
        { 0x7D, 0xD9 },
        { 0x7D, 0x170 },
        { 0x7D, 0x207 },
        { 0x7D, 0x29E },
        { 0x7D, 0x335 },
        { 0x632, 0x92 },
        { 0x61B, 0x68 },
        { 0x199, 0x52 },
        { 0x1FA, 0x77 },
        { 0xF2, 0x50 },
        { 0x206, 0x52 },
        { 0x310, 0x52 },
        { 0xE2, 0x16 },
        { 0x3E6, 0x19 },
        { 0x47D, 0x19 },
        { 0x4D1, 0x1A },
        { 0x14, 0x15 },
        { 0x66, 0x11 },
        { 0, 0x35 },
    }
    , m_aSize{
        { 0x5E6, 0x356 },
        { 0xC0, 0x40 },
        { 0x57F, 0x92 },
        { 0x57F, 0x92 },
        { 0x57F, 0x92 },
        { 0x57F, 0x92 },
        { 0x57F, 0x92 },
        { 0x2E, 0x35A },
        { 0x5E, 0x38C },
        { 0x344, 0x80 },
        { 0x285, 0x36 },
        { 0xC8, 0x28 },
        { 0xFE, 0x28 },
        { 0x8E, 0x28 },
        { 0x2F2, 0x28 },
        { 0x78, 0x28 },
        { 0x50, 0x2A },
        { 0xA8, 0x64 },
        { 0x3C, 0x28 },
        { 0x70, 0x70 },
        { 0x57F, 0x28 },
    }
{
}

// FUNCTION: DK4HD 0x1402173f0
CSelectSaveDataView::~CSelectSaveDataView() {
}

// FUNCTION: DK4HD 0x140218160
BOOL CSelectSaveDataView::Create(const SSaveDataHeader* pSaveData, const BOOL* pbValid,
                                 int nCount, BOOL bLoadMode, int nPriority, int nInitIndex) {
    m_nSaveCount = nCount;
    m_pSaveData = pSaveData;
    m_pbValid = pbValid;
    m_bLoadMode = bLoadMode;
    m_nNewestIndex = -1;
    m_nFocusIndex = -1;

    time_t tNewest = 0;
    for (int i = 0; i < m_nSaveCount; ++i) {
        if (m_pbValid[i] && m_pSaveData[i].m_tSaveTime > tNewest) {
            tNewest = m_pSaveData[i].m_tSaveTime;
            m_nNewestIndex = i;
        }
    }

    POINT pos;
    POINT size;
    RECT rc = ScaleRect(MakeRectWH(0, 0, 1920, 1080), TRUE);
    if (CSurfaceSpriteView::Create(nPriority, rc, -1, NULL)) {
        pos = ScalePoint(m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[0], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("FirstGrp.dk4", 0x18, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[9], TRUE);
        size = ScalePoint(m_aSize[9], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("FirstGrp.dk4", 0x19, &rc, NULL, 0, 0);

        CSurfaceTextArea cWriter(this);
        reinterpret_cast<CSurfaceTextArea&>(cWriter).SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 25, 50 }, TRUE))));
        cWriter.SetTextColor(0xFFB0E2F5);
        pos = ScalePoint(m_aPos[10], TRUE);
        size = ScalePoint(m_aSize[10], TRUE);
        cWriter.SetRect(MakeRectSize(pos, size));
        cWriter.SetPos(pos);
        if (m_bLoadMode) {
            cWriter.DrawTextCenter("\x83\x8d\x81[\x83h", FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);
        } else {
            cWriter.DrawTextCenter("\x83Z\x81[\x83u", FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);
        }
        cWriter.InitArea();

        for (int i = 0; i < (m_nSaveCount < 5 ? m_nSaveCount : 5); ++i) {
            m_apBtn[i] = new CPushButton();
            pos = ScalePoint(m_aPos[i + 2], TRUE);
            size = ScalePoint(m_aSize[i + 2], TRUE);
            rc = MakeRectSize(pos, size);
            m_apBtn[i]->Create(rc, i, this);
            m_apBtn[i]->Open();
        }

        m_pNumSurf = new CSurface();
        m_pNumSurf->LoadFromFile("FirstGrp.dk4", 0x1C, 0, 0);

        m_pCancelBtn = new CStandardGraphicalButton();
        pos = ScalePoint(m_aPos[1], TRUE);
        size = ScalePoint(m_aSize[1], TRUE);
        m_pCancelBtn->Create(nPriority, MakeRectSize(pos, size), 7, this,
                             "InfoBox.dk4", 0x20, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b",
                             TRUE, NULL, 0);
        m_pCancelBtn->Open();

        pos = ScalePoint(m_aPos[8], TRUE);
        size = ScalePoint(m_aSize[8], TRUE);
        rc = MakeRectSize(pos, size);
        m_pScrollBar = new CSaveDataScrollView;
        m_pScrollBar->Create(0, m_nSaveCount, 5, 0, GetPriority(), rc, 6, this);
        m_pScrollBar->Open();

        int nScroll = m_nNewestIndex;
        if (nInitIndex >= 0 && nInitIndex < m_nSaveCount) {
            nScroll = nInitIndex;
            m_nFocusIndex = nInitIndex;
        }
        m_pScrollBar->LineDown(nScroll);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140219460
void CSelectSaveDataView::Release() {
    CSurfaceSpriteView::Release();
    if (m_pCancelBtn) {
        m_pCancelBtn->Release();
        delete m_pCancelBtn;
        m_pCancelBtn = NULL;
    }
    if (m_pScrollBar) {
        m_pScrollBar->Release();
        delete m_pScrollBar;
        m_pScrollBar = NULL;
    }
    for (int i = 0; i < (m_nSaveCount < 5 ? m_nSaveCount : 5); ++i) {
        if (m_apBtn[i]) {
            m_apBtn[i]->Release();
            delete m_apBtn[i];
            m_apBtn[i] = NULL;
        }
    }
    if (m_pNumSurf) {
        m_pNumSurf->Release();
        delete m_pNumSurf;
        m_pNumSurf = NULL;
    }
    WaitInputRelease();
}

// FUNCTION: DK4HD 0x140219fb0
void CSelectSaveDataView::DrawSaveSlot(const RECT& rcSlot, int nIndex) {
    POINT pos;
    POINT size;
    RECT rc;
    char* pszTitle;
    CSurfaceTextArea cWriter(this);
    reinterpret_cast<CSurfaceTextArea&>(cWriter).SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 20, 40 }, TRUE))));

    if (m_pbValid[nIndex]) {
        LoadG1TEx("FirstGrp.dk4", 0x1A, &rcSlot, NULL, 0, 0);

        pos = ScalePoint(m_aPos[11], TRUE) + GetRectTopLeft(rcSlot);
        cWriter.SetPos(pos);
        cWriter.Printf("\x83Z\x81[\x83u\x93\xfa\x8e\x9e");

        pos = ScalePoint(m_aPos[15], TRUE) + GetRectTopLeft(rcSlot);
        cWriter.SetPos(pos);
        cWriter.Printf("\x83\x8c\x83x\x83\x8b");

        pos = ScalePoint(m_aPos[14], TRUE) + GetRectTopLeft(rcSlot);
        size = ScalePoint(m_aSize[14], TRUE);
        cWriter.SetTextColor(0xFFB0E2F5);
        cWriter.SetRect(MakeRectSize(pos, size));
        cWriter.SetPos(pos);
        pszTitle = g_RingStringBuffer.Format("%s\x81" "E%s",
                                             m_pSaveData[nIndex].m_szName1,
                                             m_pSaveData[nIndex].m_szName3);
        cWriter.DrawTextCenter(pszTitle, FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);
        cWriter.InitArea();

        pos = ScalePoint(m_aPos[16], TRUE) + GetRectTopLeft(rcSlot);
        cWriter.SetPos(pos);
        cWriter.Printf("%d", m_pSaveData[nIndex].m_nFaceId);

        pos = ScalePoint(m_aPos[12], TRUE) + GetRectTopLeft(rcSlot);
        cWriter.SetPos(pos);
        struct tm ltm;
        localtime_s(&ltm, &m_pSaveData[nIndex].m_tSaveTime);
        cWriter.Printf("%04d/%02d/%02d %02d:%02d",
                       ltm.tm_year + 1900, ltm.tm_mon + 1, ltm.tm_mday,
                       ltm.tm_hour, ltm.tm_min);

        pos = ScalePoint(m_aPos[19], TRUE) + GetRectTopLeft(rcSlot);
        size = ScalePoint(m_aSize[19], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("FirstGrp.dk4", m_pSaveData[nIndex].m_eScenario + 0x10, &rc, NULL, 0, 0);

        if (nIndex == m_nNewestIndex) {
            pos = ScalePoint(m_aPos[17], TRUE) + GetRectTopLeft(rcSlot);
            size = ScalePoint(m_aSize[17], TRUE);
            rc = MakeRectSize(pos, size);
            LoadG1TEx("FirstGrp.dk4", 0x1D, &rc, NULL, 0, 0);
        }
    } else {
        LoadG1TEx("FirstGrp.dk4", 0x1B, &rcSlot, NULL, 0, 0);

        pos = ScalePoint(m_aPos[20], TRUE) + GetRectTopLeft(rcSlot);
        size = ScalePoint(m_aSize[20], TRUE);
        cWriter.SetTextColor(0xFFB0E2F5);
        cWriter.SetRect(MakeRectSize(pos, size));
        cWriter.SetPos(pos);
        cWriter.DrawTextCenter("\x82m\x82\x8f \x82" "c\x82\x81\x82\x94\x82\x81",
                               FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);
        cWriter.InitArea();
    }

    pos = ScalePoint(m_aPos[18], TRUE) + GetRectTopLeft(rcSlot);
    size = ScalePoint(m_aSize[18], TRUE);
    RECT rcDst = MakeRectWH(pos.x, pos.y, size.x / 2, size.y);
    SIZE sizeNum = m_pNumSurf->GetSize();
    sizeNum.cx /= 10;
    RECT rcSrc = MakeRectSize(
        reinterpret_cast<const POINT&>(static_cast<const SIZE&>(MakeSize(((nIndex + 1) / 10) * sizeNum.cx, 0))),
        reinterpret_cast<const POINT&>(sizeNum));
    CopyFrom(m_pNumSurf, &rcDst, &rcSrc);

    rcDst = MakeRectWH(pos.x + size.x / 2, pos.y, size.x / 2, size.y);
    rcSrc = MakeRectSize(
        reinterpret_cast<const POINT&>(static_cast<const SIZE&>(MakeSize(((nIndex + 1) % 10) * sizeNum.cx, 0))),
        reinterpret_cast<const POINT&>(sizeNum));
    CopyFrom(m_pNumSurf, &rcDst, &rcSrc);
}

// FUNCTION: DK4HD 0x14021afc0
void CSelectSaveDataView::DrawAllSlots() {
    int nTop = m_pScrollBar->CScrollBar::GetPos();
    for (int i = 0; i < (m_nSaveCount < 5 ? m_nSaveCount : 5); ++i) {
        POINT pos = ScalePoint(m_aPos[i + 2], TRUE);
        POINT size = ScalePoint(m_aSize[i + 2], TRUE);
        RECT rc = MakeRectSize(pos, size);
        DrawSaveSlot(rc, i + nTop);
    }
}

// FUNCTION: DK4HD 0x14021b230
void CSelectSaveDataView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 6:
        DrawAllSlots();
        Invalidate();
        break;
    case 7:
        g_Sound.PlaySe(0x10, 2, 1, 0.0f);
        EndModal(-1, TRUE);
        break;
    default:
        if (nId >= 0 && nId < 5) {
            int nSlot = static_cast<int>(nId);
            int nPos = m_pScrollBar->CScrollBar::GetPos();
            if (!m_bLoadMode || m_pbValid[nSlot + nPos]) {
                EndModal(nSlot + nPos, TRUE);
            }
        }
        break;
    }
}

// FUNCTION: DK4HD 0x14021b470
CView* CSelectSaveDataView::GetCancelView() {
    CView* pChild = GetChild(7);
    if (pChild) {
        return pChild;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x14021b540
CView* CSelectSaveDataView::GetFirstFocusView() {
    int nSlot = 0;
    if (m_pScrollBar && m_pScrollBar->IsEnable()) {
        nSlot = m_nNewestIndex - m_pScrollBar->CScrollBar::GetPos();
        if (m_nFocusIndex >= 0 && m_nFocusIndex < m_nSaveCount) {
            nSlot = m_nFocusIndex - m_pScrollBar->CScrollBar::GetPos();
        }
        nSlot = (nSlot < 4) ? nSlot : 4;
        nSlot = (nSlot > 0) ? nSlot : 0;
    }
    CView* pChild = GetChild(nSlot);
    if (pChild) {
        return pChild;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14021b720
CView* CSelectSaveDataView::GetDefaultFocusView() {
    return GetFirstFocusView();
}

// FUNCTION: DK4HD 0x14021beb0
BOOL CSelectSaveDataView::OnKey(const DWORD* pKey) {
    if (m_pScrollBar && m_pScrollBar->IsEnable()) {
        if (*pKey & 0x200) {
            WaitInputRelease();
            m_pScrollBar->PageDown();
            return TRUE;
        }
        if (*pKey & 0x100) {
            WaitInputRelease();
            m_pScrollBar->PageUp();
            return TRUE;
        }
    }
    return CView::OnKey(pKey);
}

// ============================================================================
// Public selection dialogs
// ============================================================================

// FUNCTION: DK4HD 0x14021c090
int SelectFleet(const int* paeFleet, int nCount, int nPriority) {
    int nRet = -1;
    CSelectFleetDrawLine sSelectFleetDrawLine;
    CSelectFleetView cView;
    if (cView.Create(paeFleet, nCount, nPriority, &sSelectFleetDrawLine)) {
        nRet = cView.Exec();
        cView.Release();
    }
    return nRet;
}

// FUNCTION: DK4HD 0x14021c1e0
int SelectForce(const int* paeForce, int nCount, int nPriority) {
    int nRet = -1;
    CSelectForceView cView;
    if (cView.Create(paeForce, nCount, nPriority)) {
        nRet = cView.Exec();
        cView.Release();
    }
    return nRet;
}

// FUNCTION: DK4HD 0x14021c310
int SelectSaveData(const SSaveDataHeader* pSaveData, const BOOL* pbValid,
                   int nCount, BOOL bLoadMode, int nPriority, int nInitIndex) {
    int nRet = -1;
    CSelectSaveDataView cView;
    if (cView.Create(pSaveData, pbValid, nCount, bLoadMode, nPriority, nInitIndex)) {
        cView.Open();
        cView.Modal(-1);
        nRet = static_cast<int>(cView.GetModalResult());
        cView.Close();
        cView.Release();
    }
    return nRet;
}

// FUNCTION: DK4HD 0x14021c500
int SelectTown(const int* paeTown, int nCount, int nPriority) {
    int nRet = -1;
    CSelectTownView cView;
    if (cView.Create(paeTown, nCount, nPriority)) {
        nRet = cView.Exec();
        cView.Release();
    }
    return nRet;
}
