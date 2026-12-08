#include "Base/UiLayout.h"

#include "FleetInformationView.h"
#include "ViewManager.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

// External helpers and game classes (avoiding cross-header clashes)
enum EPerson;
POINT ScalePoint(POINT pt, int bScale);
RECT MakeRectSize(const POINT& pos, const POINT& size);

#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define MakeRectSize(pt, sz) MakeRectSize((pt), *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))
#define SetTextAreaCursorPos(pArea, pt) ((pArea)->SetPos(pt))

extern char* LongToString(int32_t nValue);
extern void CommandFleetOnRouteMap(int eFleet, BOOL bCancelable);
extern void DoPersonInformation(EPerson ePerson, int nMode, int nPriority);


class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...);
};
extern CRingStringBuffer g_RingStringBuffer;

struct SLocalFleet {
    // FUNCTION: DK4HD 0x140105a10
    int GetExpense() const { return m_nVal0C; }
    // FUNCTION: DK4HD 0x140105a50
    int GetIncome() const { return m_nVal10; }
    // FUNCTION: DK4HD 0x140105a30
    int GetInvest() const { return m_nVal14; }

    int32_t m_nVal00; // +0x00
    int32_t m_nVal04; // +0x04
    int32_t m_nVal08; // +0x08
    int32_t m_nVal0C; // +0x0C
    int32_t m_nVal10; // +0x10
    int32_t m_nVal14; // +0x14
};

class CPerson {
public:
    const char* GetFirstAndLastName() const;
};

class CShip {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual const char* GetName() const;
};

class CTown {
public:
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual const char* GetName() const;
};

class CFleet {
public:
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    const char* GetOrderName() const;                   // 0x1400f0b70 (Fleet.cpp)
    int GetDestTown() const;                            // 0x1400f0be0 (Fleet.cpp)
    int GetShipIDs(void* paeShip, int bSkipFlagship, int bSkipBusy); // 0x1400f2310 (Fleet.cpp)
    struct SLocalFleet* GetLocalFleet();                // 0x1400f3fc0 (Fleet.cpp)
    int IsPlayerVassalForce() const;                    // 0x1400f9210 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
    int IsPlayerForce() const;                          // 0x1400f92e0 (Fleet.cpp)
    virtual void vfunc_00();
    virtual void vfunc_08();
    virtual const char* GetName() const;

    int GetLeaderPersonId() const;

    // FUNCTION: DK4HD 0x140105ad0
    int IsPlayerOrVassalFleet() {
        return (IsPlayerForce() || IsPlayerVassalForce()) ? 1 : 0;
    }
};

CFleet* GetFleet(int eFleet);
CShip* GetShipByID(int eShip);
CTown* GetTownByID(int eTown);

class CSelectShipPalam {
public:
    // FUNCTION: DK4HD 0x1401027c0
    CSelectShipPalam(const int* paeShip, int nCount, CFleet* pFleet) {
        m_paeShip = paeShip;
        m_nShipCount = nCount;
        m_pFleet = pFleet;
        m_pTown = NULL;
        m_nMode = 0;
        m_nTag = 0;
    }

    const int* m_paeShip; // +0x00
    int m_nShipCount;     // +0x08
    CFleet* m_pFleet;     // +0x10
    void* m_pTown;       // +0x18
    int m_nMode;          // +0x20
    int m_nTag;           // +0x24
};
static_assert(sizeof(CSelectShipPalam) == 0x28, "CSelectShipPalam size");

extern void ShowShipList(CSelectShipPalam* pParam);

#define ShowPersonInformationView(p, m, pr) DoPersonInformation(static_cast<EPerson>(p), (m), (pr))
#define ShowSelectShipView(p) ShowShipList(p)
#define GetShip GetShipByID
#define GetTown GetTownByID

#pragma warning(pop)

// FUNCTION: DK4HD 0x140101db0
CFleetInformationView::CFleetInformationView()
    : m_eFleet(0x46)
    , m_pProxyReport(NULL) {
}

// FUNCTION: DK4HD 0x140102440
CProxyFleetReportSurfaceSprite::CProxyFleetReportSurfaceSprite() {
}

// FUNCTION: DK4HD 0x140102850
CFleetInformationView::~CFleetInformationView() {
}

// FUNCTION: DK4HD 0x1401029a0
CProxyFleetReportSurfaceSprite::~CProxyFleetReportSurfaceSprite() {
}

// FUNCTION: DK4HD 0x140102c70
void CFleetInformationView::Close() {
    if (m_pProxyReport != NULL) {
        m_pProxyReport->SlideOut();
    }
    CView::Close();
}

// FUNCTION: DK4HD 0x140102d00
BOOL CFleetInformationView::Create(int eFleet, BOOL bAllowCommand, int nPriority, const POINT* pPos, intptr_t nId, CView* pParent) {
    m_eFleet = eFleet;

    POINT pos = ScalePoint(m_aPos[0], 1);
    SIZE size = ScaleSize(m_aSize[0], 1);
    if (pPos != NULL) {
        pos = *pPos;
    }

    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), nId, pParent);
    if (bRet) {
        DrawInfo();
        CFleet* pFleet = GetFleet(m_eFleet);
        if (pFleet != NULL) {
            CPerson* pLeader = reinterpret_cast<CPerson*>(pFleet->GetLeaderPerson());
            if (pLeader != NULL) {
                pos = ScalePoint(m_aPos[1] - m_aPos[0], 1);
                size = ScaleSize(m_aSize[1], 1);
                RECT rcAdmiralButton = MakeRectSize(pos, size);
                CStandardGraphicalButton* pButton = new CStandardGraphicalButton();
                pButton->Create(nPriority, rcAdmiralButton, 0, this, "InfoBox.dk4", 0x2F,
                                "\x92\xf1\x93\xc2\x8f\xee\x95\xf1", TRUE, NULL, FALSE);
                pButton->Open();
            }

            if (bAllowCommand && pFleet->IsPlayerOrVassalFleet()) {
                if (!pFleet->IsPlayerFleet()) {
                    pos = ScalePoint(m_aPos[2] - m_aPos[0], 1);
                    size = ScaleSize(m_aSize[2], 1);
                    RECT rcCommandButton = MakeRectSize(pos, size);
                    CStandardGraphicalButton* pButton = new CStandardGraphicalButton();
                    pButton->Create(nPriority, rcCommandButton, 3, this, "InfoBox.dk4", 0x2F,
                                    "\x96\xbd\x97\xdf\x95\xcf\x8dX", TRUE, NULL, FALSE);
                    pButton->Open();
                }

                if (pFleet->IsPlayerForce()) {
                    pos = ScalePoint(m_aPos[4] - m_aPos[0], 1);
                    size = ScaleSize(m_aSize[4], 1);
                    RECT rcFriendButton = MakeRectSize(pos, size);
                    CStandardGraphicalButton* pButton = new CStandardGraphicalButton();
                    pButton->Create(nPriority, rcFriendButton, 2, this, "InfoBox.dk4", 0x3B,
                                    "\x91""D\x8f\xee\x95\xf1", TRUE, NULL, FALSE);
                    pButton->Open();
                }
            }

            CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
            pos = ScalePoint(m_aPos[3] - m_aPos[0], 1);
            size = ScaleSize(m_aSize[3], 1);
            RECT rcCloseButton = MakeRectSize(pos, size);
            pCloseBtn->Create(nPriority, rcCloseButton, 4, this, "InfoBox.dk4", 0x3B,
                              "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, FALSE);
            pCloseBtn->Open();

            SLocalFleet* pLocal = reinterpret_cast<SLocalFleet*>(pFleet->GetLocalFleet());
            if (pLocal != NULL) {
                m_pProxyReport = new CProxyFleetReportSurfaceSprite();
                POINT posProxy = ScalePoint(m_aPos[0], 1);
                m_pProxyReport->Create(posProxy, nPriority - 1, pLocal);
            }
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140103bf0
BOOL CProxyFleetReportSurfaceSprite::Create(POINT posBase, int nPriority, SLocalFleet* pLocalFleet) {
    SIZE sizeProxy = ScaleSize(m_aSize[0], 1);
    if (CSurface::Create((const CSize*)&sizeProxy)) {
        RECT rc = MakeRectSize(POS_ZERO, sizeProxy);
        if (!LoadG1TEx("InfoBox2.dk4", 0x1B, &rc, NULL, 0, 0)) {
            return FALSE;
        }
    } else {
        return FALSE;
    }

    m_posOpen = posBase + ScalePoint(m_aPos[0] - m_aPos[7], 1);
    m_posClose = m_posOpen;
    m_posClose.y += sizeProxy.cy;

    RECT rc = MakeRectSize(m_posClose, sizeProxy);
    Attach(rc, nPriority, NULL);

    {
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(&static_cast<const CSize&>(ScaleSize((SIZE{ 0x10, 0x20 }), 1)));
        cWriter.SetTextColor(0xFFEAEAEA);

        POINT pos1 = ScalePoint(m_aPos[1] - m_aPos[0], 1);
        SIZE size1 = ScaleSize(m_aSize[1], 1);
        rc = MakeRectSize(pos1, size1);
        SetTextAreaCursorPos(&cWriter, pos1);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter("\x8e\xfb\x93\xfc\x8az", FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);

        pos1 = ScalePoint(m_aPos[2] - m_aPos[0], 1);
        size1 = ScaleSize(m_aSize[2], 1);
        rc = MakeRectSize(pos1, size1);
        SetTextAreaCursorPos(&cWriter, pos1);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter("\x8ex\x8fo\x8az", FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);

        pos1 = ScalePoint(m_aPos[3] - m_aPos[0], 1);
        size1 = ScaleSize(m_aSize[3], 1);
        rc = MakeRectSize(pos1, size1);
        SetTextAreaCursorPos(&cWriter, pos1);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter("\x93\x8a\x8e\x91\x8az", FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);

        cWriter.InitArea();
        cWriter.SetTextColor(0xFFB0E2F5);

        pos1 = ScalePoint(m_aPos[6] - m_aPos[0], 1);
        SetTextAreaCursorPos(&cWriter, pos1);
        cWriter.Printf("%8s", LongToString(pLocalFleet->GetIncome()));

        pos1 = ScalePoint(m_aPos[5] - m_aPos[0], 1);
        SetTextAreaCursorPos(&cWriter, pos1);
        cWriter.Printf("%8s", LongToString(pLocalFleet->GetExpense()));

        pos1 = ScalePoint(m_aPos[4] - m_aPos[0], 1);
        SetTextAreaCursorPos(&cWriter, pos1);
        cWriter.Printf("%8s", LongToString(pLocalFleet->GetInvest()));
    }

    return TRUE;
}

// FUNCTION: DK4HD 0x1401047f0
void CFleetInformationView::Release() {
    DestroyChildren();
    if (m_pProxyReport != NULL) {
        m_pProxyReport->Release();
        delete m_pProxyReport;
        m_pProxyReport = NULL;
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140104900
void CProxyFleetReportSurfaceSprite::Release() {
    CSurface::Release();
    Detach();
}

// FUNCTION: DK4HD 0x140104970
void ShowFleetInformationView(int eFleet, BOOL bAllowCommand, const POINT* pPos, int nPriority) {
    CFleetInformationView* pView = new CFleetInformationView();
    if (pView->Create(eFleet, bAllowCommand, nPriority, pPos, -1, NULL)) {
        pView->Open();
        pView->Modal(-1);
        pView->Close();
    }
    pView->Release();
    delete pView;
}

// FUNCTION: DK4HD 0x140104b60
void CFleetInformationView::DrawInfo() {
    CFleet* pFleet = GetFleet(m_eFleet);
    if (pFleet != NULL) {
        LoadG1TEx("InfoBox2.dk4", 0x1A, NULL, NULL, 0, 0);

        POINT pos;
        SIZE size;
        RECT rc;
        const char* pszTitle;
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(&static_cast<const CSize&>(ScaleSize((SIZE{ 0x10, 0x20 }), 1)));

        pos = ScalePoint(m_aPos[8] - m_aPos[0], 1);
        size = ScaleSize(m_aSize[8], 1);
        rc = MakeRectSize(pos, size);
        cWriter.SetTextColor(0xFFB0E2F5);
        SetTextAreaCursorPos(&cWriter, pos);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter(pFleet->GetName(), FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);

        pos = ScalePoint(m_aPos[9] - m_aPos[0], 1);
        size = ScaleSize(m_aSize[9], 1);
        rc = MakeRectSize(pos, size);
        CPerson* pLeader = reinterpret_cast<CPerson*>(pFleet->GetLeaderPerson());
        if (pLeader != NULL) {
            cWriter.SetTextColor(0xFFEAEAEA);
            SetTextAreaCursorPos(&cWriter, pos);
            cWriter.SetRect(rc);
            pszTitle = g_RingStringBuffer.Format("%s\x92\xf1\x93\xc2", pLeader->GetFirstAndLastName());
            cWriter.DrawTextCenter(pszTitle, FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);
        }

        cWriter.SetTextColor(0xFFB0E2F5);
        int aeShip[5];
        int nShips = pFleet->GetShipIDs(aeShip, 0, 1);
        for (int i = 0; i < nShips; ++i) {
            CShip* pShip = GetShip(aeShip[i]);
            pos = ScalePoint(m_aPos[i + 10] - m_aPos[0], 1);
            SetTextAreaCursorPos(&cWriter, pos);
            cWriter.DrawText(pShip->GetName(), FALSE, NULL);
        }

        pos = ScalePoint(m_aPos[5] - m_aPos[0], 1);
        size = ScaleSize(m_aSize[5], 1);
        rc = MakeRectSize(pos, size);
        SetTextAreaCursorPos(&cWriter, pos);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter("\x96\xda\x93I", FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);
        cWriter.InitArea();

        if (!pFleet->IsPlayerFleet()) {
            pos = ScalePoint(m_aPos[7] - m_aPos[0], 1);
            size = ScaleSize(m_aSize[7], 1);
            rc = MakeRectSize(pos, size);
            cWriter.SetTextColor(0xFFEAEAEA);
            SetTextAreaCursorPos(&cWriter, pos);
            cWriter.SetRect(rc);
            cWriter.DrawTextCenter(reinterpret_cast<const char*>(pFleet->GetOrderName()), FALSE, static_cast<const CPoint&>(POINT{ 0, 0 }), NULL);
            cWriter.InitArea();
        }

        pos = ScalePoint(m_aPos[6] - m_aPos[0], 1);
        cWriter.SetTextColor(0xFFB0E2F5);
        SetTextAreaCursorPos(&cWriter, pos);
        int eTown = pFleet->GetDestTown();
        cWriter.DrawText((eTown != 0x62) ? GetTown(eTown)->GetName() : "", FALSE, NULL);
    }
}

// FUNCTION: DK4HD 0x140105750
void CFleetInformationView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0: {
        int ePerson = GetFleet(m_eFleet)->GetLeaderPersonId();
        if (ePerson != 0xEC) {
            ShowPersonInformationView(ePerson, 0, GetPriority());
        }
        break;
    }
    case 1:
        break;
    case 2: {
        int aeShip[5];
        CFleet* pFleet = GetFleet(m_eFleet);
        int nCount = pFleet->GetShipIDs(aeShip, 0, 1);
        if (nCount > 0) {
            CSelectShipPalam cSelectShipPalam(aeShip, nCount, pFleet);
            ShowSelectShipView(&cSelectShipPalam);
        }
        break;
    }
    case 3:
        CommandFleetOnRouteMap(m_eFleet, 1);
        DrawInfo();
        Invalidate();
        break;
    default:
        EndModal(nId, TRUE);
        break;
    }
}

// FUNCTION: DK4HD 0x140105b90
void CFleetInformationView::Open() {
    CView::Open();
    if (m_pProxyReport != NULL) {
        m_pProxyReport->SlideIn();
    }
}

// FUNCTION: DK4HD 0x140105c20
int FleetInfoReadByteA(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x140105c40
void CProxyFleetReportSurfaceSprite::SlideOut() {
    g_ViewManager.SetLocked(TRUE);
    POINT pt = GetPos();
    int nTargetY = m_posClose.y;
    for (;;) {
        Invalidate();
        pt.y += 40;
        if (pt.y >= nTargetY) {
            break;
        }
        SetPos(pt);
        g_ViewManager.PumpMessage();
    }
    pt.y = nTargetY;
    SetPos(pt);
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x140105e20
void CProxyFleetReportSurfaceSprite::SlideIn() {
    g_ViewManager.SetLocked(TRUE);
    POINT pt = GetPos();
    int nTargetY = m_posOpen.y;
    for (;;) {
        pt.y -= 40;
        if (pt.y <= nTargetY) {
            break;
        }
        SetPos(pt);
        Invalidate();
        g_ViewManager.PumpMessage();
    }
    pt.y = nTargetY;
    SetPos(pt);
    Invalidate();
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x140106050
int FleetInfoReadByteB(const uint8_t* p) {
    return *p;
}
