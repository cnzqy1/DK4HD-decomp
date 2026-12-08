#include "Base/UiLayout.h"

#include "ShipArrange.h"
#include "DivideCrew.h"
#include "ViewManager.h"
#include "Base/DisplayManager.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

// External globals
extern CConfig g_Config; // 0x144296780

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0

class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
};
extern CSound g_Sound; // 0x14429f990

class CDk4Game;
extern CDk4Game g_Dk4Game; // 0x1442988f0

class CDk4Game {
public:
    BOOL IsPlaying() const; // 0x140084cb0
};

// External helpers
extern void ShowNarrationMessageId(int nMsgId, ...);                        // 0x1401472a0
extern BOOL ShowYesNoNarration(const char* pszFmt, ...);                    // 0x1401483f0
extern BOOL ShowYesNoNarrationId(int nMsgId, ...);                          // 0x1401484c0
extern POINT ScalePoint(POINT pt, BOOL bScale);                             // 0x14002efa0
extern SIZE MakeSize(int cx, int cy);                                       // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);                         // 0x140036210
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect,
                                   DWORD dwColor);                          // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis,
                                          const POINT* pPt, int nVal);      // 0x140036de0
extern CShip* GetShipByID(int eShip);                                       // 0x1400a8110
extern CShipElement* GetShipElement();                                      // 0x1402a8a80
extern CPerson* GetPlayerPersonLocal();                                     // 0x14009bde0
extern int GetPlayerPersonIDLocal();                                        // 0x14009be20


class SShipObj {
public:
    void SetCaptainId(int nPersonId); // 0x1400e7b20
};

class CPerson {
public:
    virtual ~CPerson();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual const char* GetName(); // +0x40
};

enum EFleetShip;

class CFleet {
public:
    int CompactShips();                                 // 0x1400ee370 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    void DetachShip(int eFleetShip, int eTown);         // 0x1400ef9c0 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    int GetFlagshipId() const;                         // 0x1400beb20
    CShip* GetShip(EFleetShip eFleetShip);      // 0x1400a7f00
    CShip* GetFlagShip();                              // 0x14009bc20
};

class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw();                       // 0x14009bd40
};
extern CFleetElement* GetFleetElement();               // 0x1402a7c30

#define MakePoint(x, y) (*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize((x), (y)))))
#define GetShipById GetShipByID
#define GetPlayerPerson GetPlayerPersonLocal
#define GetPlayerPersonID GetPlayerPersonIDLocal
#define Ship_SetCaptainId(pShip, nId) ((pShip)->SetCaptainId(nId))

// FUNCTION: DK4HD 0x14023abd0
static CFleet* GetPlayerFleetLocal() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x14023ad10
static EFleetShip& operator++(EFleetShip& rVal) {
    rVal = static_cast<EFleetShip>(static_cast<int>(rVal) + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14023ad40
static EShip& operator++(EShip& rVal) {
    rVal = static_cast<EShip>(static_cast<int>(rVal) + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14023c6a0
unsigned char ShipArrange_ReadByte(const unsigned char* pVal) {
    return *pVal;
}

namespace {
// Reconstructed name for the zero-extended byte load in ship arrangement.
// FUNCTION: DK4HD 0x14023de10
uint32_t ReadShipArrangeByte(const uint8_t* value) {
    return *value;
}
}

// ============================================================================
// Global entry points
// ============================================================================

// FUNCTION: DK4HD 0x140234300
BOOL ShipChange() {
    CShipChangeView cView;
    return cView.Exec();
}

// FUNCTION: DK4HD 0x1402343c0
BOOL ChangeFormation() {
    CChangeFormationView cView;
    return cView.Exec();
}

// FUNCTION: DK4HD 0x140234480
BOOL ChangeProxyFleet(CPerson* pPerson, int* paShip, int nArg) {
    CChangeProxyFleetView cView(nArg);
    return cView.Exec(pPerson, paShip);
}

// ============================================================================
// CShipMoveButton
// ============================================================================

// FUNCTION: DK4HD 0x140233220
CShipMoveButton::CShipMoveButton()
    : m_aPos{
          { 0x1E, 0x11 },
          { 0xD8, 0x5A },
          { 0xD8, 0x1F },
      }
    , m_aSize{
          { 0x70, 0x70 },
          { 0x1AE, 0x1A },
          { 0x1AE, 0x1A },
      }
{
    m_nIndex = -1;
    m_pShip = NULL;
    m_pTextSprite = NULL;
}

// FUNCTION: DK4HD 0x140233b20
CShipMoveButton::~CShipMoveButton() {
}

// FUNCTION: DK4HD 0x140238370
BOOL CShipMoveButton::Create(int nIndex, const RECT& rc, int nPriority,
                             intptr_t nId, CView* pParent) {
    m_nIndex = nIndex;
    BOOL bRet = CRectView::Create(rc, nId, pParent);
    if (bRet) {
        LoadFromFile("InfoBox2.dk4", 0xD, 0, 0);
        Attach(rc, nPriority, NULL);
        SetVisible(FALSE);
        m_pTextSprite = new CSurfaceSprite();
        m_pTextSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
        CSurface_FillRectColor(m_pTextSprite, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(m_pTextSprite, &POS_ZERO, -1);
        m_pTextSprite->Attach(rc, nPriority, NULL);
        m_pTextSprite->SetVisible(FALSE);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140238880
void CShipMoveButton::Release() {
    if (m_pTextSprite) {
        m_pTextSprite->Release();
        m_pTextSprite->Detach();
        delete m_pTextSprite;
        m_pTextSprite = NULL;
    }
    CSurface::Release();
    Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x140239b20
void CShipMoveButton::DrawShip() {
    if (m_pShip) {
        CSurface_FillRectColor(m_pTextSprite, NULL, 0xFF00FF);
        CSurface* pShipSurf = m_pShip->MakeStillSurface();
        POINT pos = ScalePoint(m_aPos[0], TRUE);
        POINT size = ScalePoint(m_aSize[0], TRUE);
        RECT rc = MakeRectSize(pos, size);
        m_pTextSprite->CopyFrom(pShipSurf, &rc, NULL);
        if (pShipSurf) {
            pShipSurf->Release();
            delete pShipSurf;
            pShipSurf = NULL;
        }
        CSurface* pFrameSurf = new CSurface();
        pFrameSurf->LoadFromFile("InfoBox2.dk4", 0x10, 0, 0);
        m_pTextSprite->CopyFrom(pFrameSurf, &rc, NULL);
        if (pFrameSurf) {
            pFrameSurf->Release();
            delete pFrameSurf;
            pFrameSurf = NULL;
        }
        CSurfaceTextArea cWriter(m_pTextSprite);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 0xD, 0x1A }, TRUE))));
        cWriter.SetTextColor(0xFFB0E2F5);
        pos = ScalePoint(m_aPos[2], TRUE);
        size = ScalePoint(m_aSize[2], TRUE);
        rc = MakeRectSize(pos, size);
        cWriter.SetPos(pos);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter(
            m_pShip->GetName(), FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
        pos = ScalePoint(m_aPos[1], TRUE);
        size = ScalePoint(m_aSize[1], TRUE);
        rc = MakeRectSize(pos, size);
        cWriter.SetPos(pos);
        cWriter.SetRect(rc);
        const char* pszType = g_RingStringBuffer.Format(
            "%s\x8b\x89", m_pShip->GetShipType()->GetName());
        cWriter.DrawTextCenter(
            pszType, FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
        cWriter.InitArea();
    }
}

// FUNCTION: DK4HD 0x14023aa50
int CShipMoveButton::GetIndex() const {
    return m_nIndex;
}

// FUNCTION: DK4HD 0x14023ac90
CShip* CShipMoveButton::GetShip() const {
    return m_pShip;
}

// FUNCTION: DK4HD 0x14023c790
void CShipMoveButton::ClearShip() {
    m_pShip = NULL;
    SetVisible(FALSE);
    m_pTextSprite->SetVisible(FALSE);
    Close();
}

// FUNCTION: DK4HD 0x14023d540
void CShipMoveButton::Move(const POINT& pos) {
    CRectView::Move(pos);
    SetPos(pos);
    m_pTextSprite->SetPos(pos);
}

// FUNCTION: DK4HD 0x14023dc60
void CShipMoveButton::SetShip(int eShip) {
    m_pShip = GetShipById(eShip);
    DrawShip();
    SetVisible(TRUE);
    m_pTextSprite->SetVisible(TRUE);
    Open();
}

// FUNCTION: DK4HD 0x14023dd50
void CShipMoveButton::SetVisible(BOOL bVisible) {
    CSprite::SetVisible(bVisible);
    if (m_pTextSprite) {
        m_pTextSprite->SetVisible(bVisible);
    }
}

// ============================================================================
// CShipArrangeView
// ============================================================================

// FUNCTION: DK4HD 0x1402322f0
CShipArrangeView::CShipArrangeView()
    : m_aPos{
          { 0x68D, 0x3A5 }, { 0x68D, 0x3EA }, { 0xA3,  0xA5  }, { 0xEE,  0xA5  }, { 0xA3,  0x13C },
          { 0xEE,  0x13C }, { 0x403, 0xA5  }, { 0x44E, 0xA5  }, { 0xC0,  0x16  }, { 0x477, 0x16  },
          { 0x37F, 0x1EA }, { 0x5A7, 0x3C2 }, { 0x6ED, 0xA5  }, { 0x6ED, 0x34F }, { 0x129, 0x3E  },
          { 0x4DB, 0x3E  }, { 0x5D,  0xD9  }, { 0x5D,  0x171 }, { 0x5D,  0x1FF }, { 0x5D,  0x28F },
          { 0x5D,  0x31E }, { 0x4E,  0x7A  }, { 0x10C, 0x16  }, { 0x175, 0x3E  }, { 0x3CA, 0x1EA },
      }
    , m_aSize{
          { 0xC0,  0x40  }, { 0xC0,  0x40  }, { 0x2DA, 0x92  }, { 0x2DA, 0x92  }, { 0x2DA, 0x92  },
          { 0x2DA, 0x92  }, { 0x2DA, 0x92  }, { 0x2DA, 0x92  }, { 0x2A0, 0x7E  }, { 0x1F2, 0x7E  },
          { 0x82,  0x64  }, { 0xC0,  0x40  }, { 0x2E,  0x44  }, { 0x2E,  0x44  }, { 0x1CE, 0x2E  },
          { 0x12C, 0x2E  }, { 0x80,  0x2A  }, { 0x80,  0x2A  }, { 0x80,  0x2B  }, { 0x80,  0x2A  },
          { 0x80,  0x2A  }, { 0x87,  0x87  }, { 0x2A0, 0x7E  }, { 0x1CE, 0x2E  }, { 0x82,  0x64  },
      }
{
    m_nFleetCount = 0;
    m_nDockCount = 0;
    m_nDockTopIndex = 0;
    m_pOkButton = NULL;
    m_pCancelButton = NULL;

    int i;
    for (i = 0; i < 5; i++) {
        m_anFleetBtnId[i] = i;
        m_anDockBtnId[i] = i + 5;
    }
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        m_aeFleetShip[eFleetShip] = INVALID_SHIP;
    }
    for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; ++eShip) {
        m_aeDockShip[eShip] = INVALID_SHIP;
    }
    for (i = 0; i < 10; i++) {
        m_apMoveButton[i] = NULL;
    }
    for (i = 0; i < 2; i++) {
        m_apArrowButton[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x140233880
CShipArrangeView::~CShipArrangeView() {
}

// FUNCTION: DK4HD 0x140234240
void CShipArrangeView::InsertDockShip(int eShip) {
    for (int i = m_nDockCount; i > m_nDockTopIndex; i--) {
        m_aeDockShip[i] = m_aeDockShip[i - 1];
    }
    m_aeDockShip[m_nDockTopIndex] = eShip;
}

// FUNCTION: DK4HD 0x140234a30
void CShipArrangeView::ClickShipMoveButton(CShipMoveButton* pButton) {
    int nFleetSlot = FindFleetSlotByButton(pButton);
    if (nFleetSlot < 5) {
        MoveFleetShipToDock(pButton);
        int eShip = m_aeFleetShip[nFleetSlot];
        m_aeFleetShip[nFleetSlot] = INVALID_SHIP;
        m_nFleetCount--;
        InsertDockShip(eShip);
        m_nDockCount++;
    } else if (m_nFleetCount < 5) {
        int nDockSlot = FindDockSlotByIndex(pButton->GetIndex());
        int nEmptyFleet = FindEmptyFleetSlot();
        int nTop = m_nDockTopIndex;
        MoveDockShipToFleet(pButton);
        m_aeFleetShip[nEmptyFleet] = m_aeDockShip[nTop + nDockSlot];
        m_nFleetCount++;
        RemoveDockShip(nTop + nDockSlot);
        m_nDockCount--;
    }
}

// FUNCTION: DK4HD 0x140234cf0
void CShipArrangeView::UpdateArrowButtons() {
    if (m_nDockTopIndex > 0) {
        m_apArrowButton[0]->Open();
    } else {
        if (m_apArrowButton[0]->IsFocusDirect()) {
            ChangeFocusById(5, TRUE);
        }
        m_apArrowButton[0]->Close();
    }
    if (m_nDockCount > m_nDockTopIndex + 5) {
        m_apArrowButton[1]->Open();
    } else {
        if (m_apArrowButton[1]->IsFocusDirect()) {
            ChangeFocusById(4, TRUE);
        }
        m_apArrowButton[1]->Close();
    }
}

// FUNCTION: DK4HD 0x1402363d0
BOOL CShipArrangeView::Create(int nMode, int nPriority) {
    m_nMode = nMode;
    m_nPriority = nPriority;
    BOOL bRet = CSurfaceSpriteView::Create(
        nPriority,
        MakeRectWH(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight),
        0, NULL);
    if (bRet) {
        LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);
        m_nButtonWidth = (int)(m_aSize[m_nMode + 2].x * (1.0f * g_Config.m_nScreenWidth / 1920.0f));
        m_nButtonStepY = (int)((m_aPos[m_nMode + 4].y - m_aPos[m_nMode + 2].y) * (1.0f * g_Config.m_nScreenHeight / 1080.0f));
        m_nFleetPosX = (int)(m_aPos[m_nMode + 2].x * (1.0f * g_Config.m_nScreenWidth / 1920.0f));
        m_nDockPosX = (int)(m_aPos[m_nMode + 6].x * (1.0f * g_Config.m_nScreenWidth / 1920.0f));
        m_nDockTopOutY = -m_nButtonStepY;
        m_nDockBottomOutY = g_Config.m_nScreenHeight;
        m_nTopPosY = (int)(m_aPos[m_nMode + 2].y * (1.0f * g_Config.m_nScreenHeight / 1080.0f));
        m_nBottomPosY = m_nTopPosY + m_nButtonStepY * 4;

        int i;
        RECT rc;
        POINT size = ScalePoint(m_aSize[nMode + 2], TRUE);
        for (i = 0; i < 10; i++) {
            m_apMoveButton[i] = new CShipMoveButton();
            m_apMoveButton[i]->Create(i, MakeRectSize(POS_ZERO, size), nPriority + 1, i + 6, this);
        }

        POINT pos;
        pos.x = m_nFleetPosX;
        pos.y = m_nTopPosY;
        for (i = 0; i < 5; i++) {
            m_apMoveButton[i]->Move(pos);
            pos.y += m_nButtonStepY;
        }

        pos = MakePoint(m_nDockPosX, m_nTopPosY);
        for (i = 5; i < 10; i++) {
            m_apMoveButton[i]->Move(pos);
            pos.y += m_nButtonStepY;
        }

        int nArrowButtonIndex[2] = { 0x5F, 0x62 };
        for (i = 0; i < 2; i++) {
            m_apArrowButton[i] = new CStandardGraphicalButton();
            pos = ScalePoint(m_aPos[i + 12], TRUE);
            size = ScalePoint(m_aSize[i + 12], TRUE);
            rc = MakeRectSize(pos, size);
            m_apArrowButton[i]->Create(nPriority, rc, i + 4, this, "InfoBox.dk4",
                                       nArrowButtonIndex[i], NULL, TRUE, NULL, FALSE);
            m_apArrowButton[i]->Open();
        }

        m_pOkButton = new CStandardGraphicalButton();
        pos = ScalePoint(m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[0], TRUE);
        rc = MakeRectSize(pos, size);
        m_pOkButton->Create(nPriority, rc, 1, this, "InfoBox.dk4",
                            0x35, "\x8c\x88\x92\xe8", TRUE, NULL, FALSE);
        m_pOkButton->Open();

        m_pCancelButton = new CStandardGraphicalButton();
        pos = ScalePoint(m_aPos[1], TRUE);
        size = ScalePoint(m_aSize[1], TRUE);
        rc = MakeRectSize(pos, size);
        m_pCancelButton->Create(nPriority, rc, 2, this, "InfoBox.dk4",
                                0x20, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE);
        m_pCancelButton->Open();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140238680
void CShipArrangeView::RemoveDockShip(int nDockIndex) {
    for (int i = nDockIndex; i < m_nDockCount - 1; i++) {
        m_aeDockShip[i] = m_aeDockShip[i + 1];
    }
    m_aeDockShip[m_nDockCount - 1] = INVALID_SHIP;
}

// FUNCTION: DK4HD 0x140238780
void CShipArrangeView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140238bf0
void CShipArrangeView::ClickCancelButton() {
    g_Sound.PlaySe(0x10, 2, 1, 0.0f);
    EndModal(2, TRUE);
}

// FUNCTION: DK4HD 0x1402391d0
void CShipArrangeView::ClickDivideCrewButton() {
}

// FUNCTION: DK4HD 0x14023a4b0
void CShipArrangeView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 6 && nId < 16) {
        int nIndex = (int)(nId - 6);
        if (m_apMoveButton[nIndex]->IsActive()) {
            ClickShipMoveButton(m_apMoveButton[nIndex]);
            UpdateArrowButtons();
        }
    } else {
        switch (nId) {
        case 1:
            ClickOkButton();
            break;
        case 2:
            ClickCancelButton();
            break;
        case 3:
            ClickDivideCrewButton();
            break;
        case 4:
            ScrollDock(TRUE);
            break;
        case 5:
            ScrollDock(FALSE);
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14023a760
CView* CShipArrangeView::GetCancelView() {
    return m_pCancelButton;
}

// FUNCTION: DK4HD 0x14023a840
CView* CShipArrangeView::GetFirstFocusView() {
    return m_pCancelButton;
}

// FUNCTION: DK4HD 0x14023a8d0
CShipMoveButton* CShipArrangeView::GetFocusMoveButton() {
    for (int i = 0; i < 10; i++) {
        if (m_apMoveButton[i]->IsActive()) {
            if (IsFocusChild(m_apMoveButton[i])) {
                return m_apMoveButton[i];
            }
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14023aa70
int CShipArrangeView::FindFleetSlotByButton(CShipMoveButton* pButton) {
    int nIndex = pButton->GetIndex();
    for (int i = 0; i < 5; i++) {
        if (m_anFleetBtnId[i] == nIndex) {
            return i;
        }
    }
    return 5;
}

// FUNCTION: DK4HD 0x14023ab10
int CShipArrangeView::FindEmptyFleetSlot() {
    for (int i = 0; i < 5; i++) {
        if (!m_apMoveButton[m_anFleetBtnId[i]]->IsDrawable()) {
            return i;
        }
    }
    return 5;
}

// FUNCTION: DK4HD 0x14023ac10
int CShipArrangeView::FindDockSlotByIndex(int nBtnIndex) {
    for (int i = 0; i < 5; i++) {
        if (m_anDockBtnId[i] == nBtnIndex) {
            return i;
        }
    }
    return 5;
}

// FUNCTION: DK4HD 0x14023ae20
BOOL CShipArrangeView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x14023b330
void CShipArrangeView::MoveFleetShipToDock(CShipMoveButton* pButton) {
    POINT aposStart[10];
    POINT aposEnd[10];
    CShipMoveButton* apMoveButton[10];
    CPoint posTarget = pButton->GetPos();
    int nCount = 0;

    SetMoveFleetToDockTop(&aposStart[nCount], &aposEnd[nCount], pButton);
    apMoveButton[nCount] = pButton;
    nCount++;

    int i;
    for (i = 0; i < 4; i++) {
        apMoveButton[nCount] = m_apMoveButton[m_anDockBtnId[i]];
        SetMoveDownOne(&aposStart[nCount], &aposEnd[nCount], apMoveButton[nCount]);
        nCount++;
    }

    apMoveButton[nCount] = m_apMoveButton[m_anDockBtnId[4]];
    SetMoveToDockBottomOut(&aposStart[nCount], &aposEnd[nCount], apMoveButton[nCount]);
    nCount++;

    AnimateMoveButtons(nCount, aposStart, aposEnd, apMoveButton);

    m_apMoveButton[m_anDockBtnId[4]]->Move(posTarget);
    m_apMoveButton[m_anDockBtnId[4]]->ClearShip();
    m_anFleetBtnId[FindFleetSlotByButton(pButton)] = m_anDockBtnId[4];
    for (i = 3; i >= 0; i--) {
        m_anDockBtnId[i + 1] = m_anDockBtnId[i];
    }
    m_anDockBtnId[0] = pButton->GetIndex();
}

// FUNCTION: DK4HD 0x14023b860
void CShipArrangeView::MoveDockShipToFleetFromTop(CShipMoveButton* pButton, int nSlot) {
    POINT aposStart[10];
    POINT aposEnd[10];
    CShipMoveButton* apMoveButton[10];
    int nCount = 0;

    SetMoveDockToFleet(&aposStart[nCount], &aposEnd[nCount], pButton);
    apMoveButton[nCount] = pButton;
    nCount++;

    int i;
    for (i = nSlot - 1; i >= 0; i--) {
        apMoveButton[nCount] = m_apMoveButton[m_anDockBtnId[i]];
        SetMoveDownOne(&aposStart[nCount], &aposEnd[nCount], apMoveButton[nCount]);
        nCount++;
    }

    int nEmptyFleet = FindEmptyFleetSlot();
    if (m_nDockTopIndex > 0 && m_aeDockShip[m_nDockTopIndex - 1] != INVALID_SHIP) {
        apMoveButton[nCount] = m_apMoveButton[m_anFleetBtnId[nEmptyFleet]];
        apMoveButton[nCount]->Move(MakePoint(m_nDockPosX, m_nTopPosY));
        apMoveButton[nCount]->SetShip(m_aeDockShip[m_nDockTopIndex - 1]);
        SetMoveFromDockTopOut(&aposStart[nCount], &aposEnd[nCount], apMoveButton[nCount]);
        nCount++;
    }

    AnimateMoveButtons(nCount, aposStart, aposEnd, apMoveButton);

    for (i = nSlot - 1; i >= 0; i--) {
        m_anDockBtnId[i + 1] = m_anDockBtnId[i];
    }
    m_anDockBtnId[0] = m_anFleetBtnId[nEmptyFleet];
    m_anFleetBtnId[nEmptyFleet] = pButton->GetIndex();
}

// FUNCTION: DK4HD 0x14023bd90
void CShipArrangeView::MoveDockShipToFleet(CShipMoveButton* pButton) {
    int nBtnIndex = pButton->GetIndex();
    int nDockSlot = FindDockSlotByIndex(nBtnIndex);
    if (m_nDockCount <= 5) {
        MoveDockShipToFleetFromBottom(pButton, nDockSlot);
    } else if (m_nDockCount - m_nDockTopIndex <= 5) {
        MoveDockShipToFleetFromTop(pButton, nDockSlot);
        m_nDockTopIndex--;
    } else {
        MoveDockShipToFleetFromBottom(pButton, nDockSlot);
    }
}

// FUNCTION: DK4HD 0x14023be90
void CShipArrangeView::MoveDockShipToFleetFromBottom(CShipMoveButton* pButton, int nSlot) {
    POINT aposStart[10];
    POINT aposEnd[10];
    CShipMoveButton* apMoveButton[10];
    int nCount = 0;

    SetMoveDockToFleet(&aposStart[nCount], &aposEnd[nCount], pButton);
    apMoveButton[nCount] = pButton;
    nCount++;

    int i;
    for (i = nSlot + 1; i < 5; i++) {
        apMoveButton[nCount] = m_apMoveButton[m_anDockBtnId[i]];
        SetMoveUpOne(&aposStart[nCount], &aposEnd[nCount], apMoveButton[nCount]);
        nCount++;
    }

    int nEmptyFleet = FindEmptyFleetSlot();
    if (m_aeDockShip[m_nDockTopIndex + 5] != INVALID_SHIP) {
        apMoveButton[nCount] = m_apMoveButton[m_anFleetBtnId[nEmptyFleet]];
        apMoveButton[nCount]->Move(MakePoint(m_nDockPosX, m_nTopPosY + m_nButtonStepY * 4));
        apMoveButton[nCount]->SetShip(m_aeDockShip[m_nDockTopIndex + 5]);
        SetMoveFromDockBottomOut(&aposStart[nCount], &aposEnd[nCount], apMoveButton[nCount]);
        nCount++;
    }

    AnimateMoveButtons(nCount, aposStart, aposEnd, apMoveButton);

    for (i = nSlot; i < 4; i++) {
        m_anDockBtnId[i] = m_anDockBtnId[i + 1];
    }
    m_anDockBtnId[4] = m_anFleetBtnId[nEmptyFleet];
    m_anFleetBtnId[nEmptyFleet] = pButton->GetIndex();
}

// FUNCTION: DK4HD 0x14023c3c0
void CShipArrangeView::AnimateMoveButtons(int nCount, const POINT* aposStart,
                                          const POINT* aposEnd,
                                          CShipMoveButton** apMoveButton) {
    g_ViewManager.SetLocked(TRUE);
    for (int nStep = 0; nStep <= 7; nStep++) {
        for (int i = 0; i < nCount; i++) {
            POINT pos = LerpPoint(aposStart[i], aposEnd[i], nStep, 7);
            apMoveButton[i]->Move(pos);
        }
        g_ViewManager.PumpMessage();
    }
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x14023c860
void CShipArrangeView::ScrollDockDown() {
    int nTopBtn = m_anDockBtnId[0];
    m_apMoveButton[nTopBtn]->ClearShip();
    if (m_nDockTopIndex + 5 < m_nDockCount && m_aeDockShip[m_nDockTopIndex + 5] != INVALID_SHIP) {
        m_apMoveButton[nTopBtn]->SetShip(m_aeDockShip[m_nDockTopIndex + 5]);
        m_apMoveButton[nTopBtn]->Move(m_apMoveButton[m_anDockBtnId[4]]->GetPos());
        ChangeFocus(m_apMoveButton[nTopBtn], TRUE);
    }
    int i;
    for (i = 1; i < 5; i++) {
        POINT pos = m_apMoveButton[m_anDockBtnId[i]]->GetPos();
        m_apMoveButton[m_anDockBtnId[i]]->Move(MakePoint(pos.x, pos.y - m_nButtonStepY));
    }
    m_nDockTopIndex++;
    for (i = 0; i < 4; i++) {
        m_anDockBtnId[i] = m_anDockBtnId[i + 1];
    }
    m_anDockBtnId[4] = nTopBtn;
}

// FUNCTION: DK4HD 0x14023ce00
void CShipArrangeView::ScrollDock(BOOL bUp) {
    if (bUp) {
        ScrollDockUp();
    } else {
        ScrollDockDown();
    }
    UpdateArrowButtons();
}

// FUNCTION: DK4HD 0x14023ce70
void CShipArrangeView::ScrollDockUp() {
    int nBottomBtn = m_anDockBtnId[4];
    m_apMoveButton[nBottomBtn]->ClearShip();
    if (m_nDockTopIndex > 0 && m_aeDockShip[m_nDockTopIndex - 1] != INVALID_SHIP) {
        m_apMoveButton[nBottomBtn]->SetShip(m_aeDockShip[m_nDockTopIndex - 1]);
        m_apMoveButton[nBottomBtn]->Move(m_apMoveButton[m_anDockBtnId[0]]->GetPos());
        ChangeFocus(m_apMoveButton[nBottomBtn], TRUE);
    }
    int i;
    for (i = 0; i < 4; i++) {
        POINT pos = m_apMoveButton[m_anDockBtnId[i]]->GetPos();
        m_apMoveButton[m_anDockBtnId[i]]->Move(MakePoint(pos.x, pos.y + m_nButtonStepY));
    }
    m_nDockTopIndex--;
    for (i = 4; i > 0; i--) {
        m_anDockBtnId[i] = m_anDockBtnId[i - 1];
    }
    m_anDockBtnId[0] = nBottomBtn;
}

// FUNCTION: DK4HD 0x14023d670
void CShipArrangeView::SetMoveDockToFleet(POINT* pStart, POINT* pEnd, CShipMoveButton* pButton) {
    int nEmptyFleet = FindEmptyFleetSlot();
    *pStart = pButton->GetPos();
    *pEnd = MakePoint(m_nFleetPosX, m_nButtonStepY * nEmptyFleet + m_nTopPosY);
}

// FUNCTION: DK4HD 0x14023d770
void CShipArrangeView::SetMoveFleetToDockTop(POINT* pStart, POINT* pEnd, CShipMoveButton* pButton) {
    *pStart = pButton->GetPos();
    *pEnd = MakePoint(m_nDockPosX, m_nTopPosY);
}

// FUNCTION: DK4HD 0x14023d850
void CShipArrangeView::SetMoveDownOne(POINT* pStart, POINT* pEnd, CShipMoveButton* pButton) {
    *pStart = pButton->GetPos();
    *pEnd = MakePoint(pStart->x, pStart->y + m_nButtonStepY);
}

// FUNCTION: DK4HD 0x14023d930
void CShipArrangeView::SetMoveFromDockBottomOut(POINT* pStart, POINT* pEnd, CShipMoveButton* pButton) {
    (void)pButton;
    *pStart = MakePoint(m_nDockPosX, m_nDockBottomOutY);
    *pEnd = MakePoint(m_nDockPosX, m_nBottomPosY);
}

// FUNCTION: DK4HD 0x14023d9e0
void CShipArrangeView::SetMoveToDockBottomOut(POINT* pStart, POINT* pEnd, CShipMoveButton* pButton) {
    *pStart = pButton->GetPos();
    *pEnd = MakePoint(pStart->x, m_nDockBottomOutY);
}

// FUNCTION: DK4HD 0x14023dac0
void CShipArrangeView::SetMoveFromDockTopOut(POINT* pStart, POINT* pEnd, CShipMoveButton* pButton) {
    (void)pButton;
    *pStart = MakePoint(m_nDockPosX, m_nDockTopOutY);
    *pEnd = MakePoint(m_nDockPosX, m_nTopPosY);
}

// FUNCTION: DK4HD 0x14023db70
void CShipArrangeView::SetMoveUpOne(POINT* pStart, POINT* pEnd, CShipMoveButton* pButton) {
    *pStart = pButton->GetPos();
    *pEnd = MakePoint(pStart->x, pStart->y - m_nButtonStepY);
}

// ============================================================================
// CChangeFormationView
// ============================================================================

// FUNCTION: DK4HD 0x140231e60
CChangeFormationView::CChangeFormationView() {
    m_eOrigFlagship = INVALID_SHIP;
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        m_aeOrigFleetShip[eFleetShip] = INVALID_SHIP;
    }
}

// FUNCTION: DK4HD 0x1402335e0
CChangeFormationView::~CChangeFormationView() {
}

// FUNCTION: DK4HD 0x140234580
void CChangeFormationView::ClickShipMoveButton(CShipMoveButton* pButton) {
    int nFleetSlot = FindFleetSlotByButton(pButton);
    if (nFleetSlot < 5) {
        MoveFormationShipBack(pButton, nFleetSlot);
        m_nFleetCount--;
        m_nDockCount++;
    } else if (m_nFleetCount < 5) {
        CPoint posStart = pButton->GetPos();
        POINT posEnd = MakePoint(m_nFleetPosX, m_nButtonStepY * m_nFleetCount + m_nTopPosY);
        g_ViewManager.SetLocked(TRUE);
        for (int nStep = 0; nStep <= 7; nStep++) {
            POINT pos = LerpPoint(posStart, posEnd, nStep, 7);
            pButton->Move(pos);
            g_ViewManager.PumpMessage();
        }
        g_ViewManager.SetLocked(FALSE);
        int nDockSlot = FindDockSlotByIndex(pButton->GetIndex());
        m_anDockBtnId[nDockSlot] = m_anFleetBtnId[m_nFleetCount];
        m_anFleetBtnId[m_nFleetCount] = pButton->GetIndex();
        m_nFleetCount++;
        m_nDockCount--;
    }
    m_pOkButton->SetEnabled(m_nDockCount == 0);
}

// FUNCTION: DK4HD 0x140234fc0
BOOL CChangeFormationView::Create() {
    int nPriority = 1;
    BOOL bRet = CShipArrangeView::Create(1, nPriority);
    if (bRet) {
        m_eOrigFlagship = GetPlayerFleetLocal()->GetShipID(0);
        m_apMoveButton[0]->SetShip(m_eOrigFlagship);
        m_aeOrigFleetShip[0] = m_eOrigFlagship;
        m_nFleetCount = 1;
        for (EFleetShip eFleetShip = (EFleetShip)1; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            int eShip = GetPlayerFleetLocal()->GetShipID(eFleetShip);
            if (eShip != INVALID_SHIP) {
                m_apMoveButton[eFleetShip + 5]->SetShip(eShip);
                m_aeOrigFleetShip[eFleetShip] = eShip;
                m_nDockCount++;
            }
        }
        UpdateArrowButtons();

        POINT pos = ScalePoint(m_aPos[24], TRUE);
        POINT size = ScalePoint(m_aSize[24], TRUE);
        RECT rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x39, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[21], TRUE);
        size = ScalePoint(m_aSize[21], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x3C, &rc, NULL, 0, 0);

        {
            CSurfaceTextArea cWriter(this);
            for (int i = 0; i < 5; i++) {
                pos = ScalePoint(m_aPos[i + 16], TRUE);
                size = ScalePoint(m_aSize[i + 16], TRUE);
                rc = MakeRectSize(pos, size);
                LoadG1TEx("IconJP.dk4", i + 0x11, &rc, NULL, 0, 0);
            }

            pos = ScalePoint(m_aPos[22], TRUE);
            size = ScalePoint(m_aSize[22], TRUE);
            rc = MakeRectSize(pos, size);
            LoadG1TEx("InfoBox2.dk4", 0x3A, &rc, NULL, 0, 0);

            pos = ScalePoint(m_aPos[23], TRUE);
            size = ScalePoint(m_aSize[23], TRUE);
            rc = MakeRectSize(pos, size);
            cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 0x17, 0x2E }, TRUE))));
            cWriter.SetTextColor(0xFFB0E2F5);
            cWriter.SetPos(pos);
            cWriter.SetRect(rc);
            const char* pszTitle = g_RingStringBuffer.Format(
                "%s\x8a\xcd\x91\xe0", GetPlayerPerson()->GetName());
            cWriter.DrawTextCenter(
                pszTitle, FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
            cWriter.InitArea();
        }
        m_pOkButton->SetEnabled(FALSE);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140238dd0
BOOL CChangeFormationView::Exec() {
    g_DisplayManager.PushSpriteScreen(NULL);
    if (Create()) {
        Open();
        EndModal(-1, TRUE);
        SetModal(TRUE);
        while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying() && CView::IsModal()) {
            g_ViewManager.PumpMessage();
        }
        Close();
    }
    Release();
    g_DisplayManager.PopSpriteScreen();
    return m_eOrigFlagship != GetPlayerFleetLocal()->GetFlagshipId();
}

// FUNCTION: DK4HD 0x140239250
void CChangeFormationView::ClickOkButton() {
    EFleetShip eFleetShip;
    CShipMoveButton* pButton = m_apMoveButton[m_anFleetBtnId[0]];
    if (m_eOrigFlagship != pButton->GetShip()->GetID()) {
        ShowNarrationMessageId(0x108);
        if (!ShowYesNoNarrationId(0x109)) {
            return;
        }
    }
    CFleet* pFleet = GetPlayerFleetLocal();
    CShip* pFlagShip = reinterpret_cast<CFleet*>(pFleet)->GetShip(static_cast<EFleetShip>(0));
    Ship_SetCaptainId(pFlagShip, 0xEC);
    int eTown = pFleet->GetTownID();
    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        if (reinterpret_cast<CFleet*>(pFleet)->GetShip(static_cast<EFleetShip>(eFleetShip))) {
            pFleet->DetachShip(eFleetShip, eTown);
        }
    }
    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        pButton = m_apMoveButton[m_anFleetBtnId[eFleetShip]];
        if (pButton->IsDrawable()) {
            pFleet->AddShip(pButton->GetShip()->GetID(), eFleetShip);
        }
    }
    pFleet->CompactShips();
    pFlagShip = reinterpret_cast<CFleet*>(pFleet)->GetShip(static_cast<EFleetShip>(0));
    Ship_SetCaptainId(pFlagShip, GetPlayerPersonID());
    EndModal(1, TRUE);
}

// FUNCTION: DK4HD 0x14023ae30
void CChangeFormationView::MoveFormationShipBack(CShipMoveButton* pButton, int nSlot) {
    int eShip = pButton->GetShip()->GetID();
    int nOrigSlot;
    for (nOrigSlot = 0; nOrigSlot < 5; nOrigSlot++) {
        if (m_aeOrigFleetShip[nOrigSlot] == eShip) {
            break;
        }
    }
    POINT aposStart[10];
    POINT aposEnd[10];
    CShipMoveButton* apMoveButton[10];
    int nCount = 0;

    apMoveButton[nCount] = pButton;
    aposStart[nCount] = apMoveButton[nCount]->GetPos();
    aposEnd[nCount] = MakePoint(m_nDockPosX, m_nButtonStepY * nOrigSlot + m_nTopPosY);
    nCount++;

    int i;
    for (i = nSlot + 1; i < 5; i++) {
        apMoveButton[nCount] = m_apMoveButton[m_anFleetBtnId[i]];
        aposStart[nCount] = apMoveButton[nCount]->GetPos();
        aposEnd[nCount] = aposStart[nCount];
        aposEnd[nCount].y -= m_nButtonStepY;
        nCount++;
    }

    AnimateMoveButtons(nCount, aposStart, aposEnd, apMoveButton);

    for (i = nSlot; i < 4; i++) {
        m_anFleetBtnId[i] = m_anFleetBtnId[i + 1];
    }
    m_anFleetBtnId[4] = m_anDockBtnId[nOrigSlot];
    m_anDockBtnId[nOrigSlot] = pButton->GetIndex();
}

// ============================================================================
// CChangeProxyFleetView
// ============================================================================

// FUNCTION: DK4HD 0x1402320d0
CChangeProxyFleetView::CChangeProxyFleetView(int nArg) {
    m_nArg = nArg;
}

// FUNCTION: DK4HD 0x140233730
CChangeProxyFleetView::~CChangeProxyFleetView() {
}

// FUNCTION: DK4HD 0x1402349a0
void CChangeProxyFleetView::ClickShipMoveButton(CShipMoveButton* pButton) {
    CShipArrangeView::ClickShipMoveButton(pButton);
    m_pOkButton->SetEnabled(m_nFleetCount > 0);
}

// FUNCTION: DK4HD 0x1402359b0
BOOL CChangeProxyFleetView::Create(CPerson* pPerson, int* paShip) {
    m_paShip = paShip;
    int nPriority = 1;
    BOOL bRet = CShipArrangeView::Create(0, nPriority);
    if (bRet) {
        for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            int eShip = paShip[eFleetShip];
            if (eShip != INVALID_SHIP) {
                m_apMoveButton[eFleetShip]->SetShip(eShip);
                m_aeFleetShip[eFleetShip] = eShip;
                m_nFleetCount++;
            }
        }
        m_nDockCount = GetShipElement()->GetDockedShipsByTown(
            m_aeDockShip, GetPlayerFleetLocal()->GetTownID());
        for (int i = 0; i < m_nDockCount; i++) {
            if (i < 5) {
                int eShip = m_aeDockShip[i];
                m_apMoveButton[i + 5]->SetShip(eShip);
            }
        }
        UpdateArrowButtons();

        POINT pos = ScalePoint(m_aPos[10], TRUE);
        POINT size = ScalePoint(m_aSize[10], TRUE);
        RECT rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x39, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[8], TRUE);
        size = ScalePoint(m_aSize[8], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x3A, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[9], TRUE);
        size = ScalePoint(m_aSize[9], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x3B, &rc, NULL, 0, 0);

        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 0x17, 0x2E }, TRUE))));
        cWriter.SetTextColor(0xFFB0E2F5);

        pos = ScalePoint(m_aPos[14], TRUE);
        size = ScalePoint(m_aSize[14], TRUE);
        rc = MakeRectSize(pos, size);
        cWriter.SetPos(pos);
        cWriter.SetRect(rc);
        const char* pszTitle = g_RingStringBuffer.Format(
            "%s\x8a\xcd\x91\xe0", pPerson->GetName());
        cWriter.DrawTextCenter(
            pszTitle, FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);

        pos = ScalePoint(m_aPos[15], TRUE);
        size = ScalePoint(m_aSize[15], TRUE);
        rc = MakeRectSize(pos, size);
        cWriter.SetPos(pos);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter(
            "\x83h\x83" "b\x83N", FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
        cWriter.InitArea();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140238fb0
BOOL CChangeProxyFleetView::Exec(CPerson* pPerson, int* paShip) {
    g_DisplayManager.PushSpriteScreen(NULL);
    if (Create(pPerson, paShip)) {
        Open();
        EndModal(-1, TRUE);
        SetModal(TRUE);
        while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying() && CView::IsModal()) {
            g_ViewManager.PumpMessage();
        }
        Close();
    }
    BOOL bRet = (GetModalResult() == 1);
    Release();
    g_DisplayManager.PopSpriteScreen();
    return bRet;
}

// FUNCTION: DK4HD 0x1402394d0
void CChangeProxyFleetView::ClickOkButton() {
    if (m_nFleetCount == 0) {
        return;
    }
    int nCount = 0;
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShipMoveButton* pButton = m_apMoveButton[m_anFleetBtnId[eFleetShip]];
        if (pButton->IsDrawable()) {
            m_paShip[nCount] = pButton->GetShip()->GetID();
            nCount++;
        }
    }
    int i;
    for (i = nCount; i < 5; i++) {
        m_paShip[i] = INVALID_SHIP;
    }
    for (i = 0; i < 5; i++) {
        CShipMoveButton* pButton = m_apMoveButton[m_anFleetBtnId[i]];
        if (m_paShip[i] != INVALID_SHIP) {
            pButton->SetShip(m_paShip[i]);
        } else {
            pButton->ClearShip();
        }
        pButton = m_apMoveButton[m_anDockBtnId[i]];
        pButton->SetVisible(FALSE);
    }
    if (ShowYesNoNarration("\x82\xb1\x82\xea\x82\xc5\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81H")) {
        EndModal(1, TRUE);
    } else {
        for (i = 0; i < 5; i++) {
            if (m_apMoveButton[m_anDockBtnId[i]]->GetShip()) {
                m_apMoveButton[m_anDockBtnId[i]]->SetVisible(TRUE);
            }
        }
    }
}

// ============================================================================
// CShipChangeView
// ============================================================================

// FUNCTION: DK4HD 0x140232f60
CShipChangeView::CShipChangeView() {
    m_pDivideCrewButton = NULL;
    m_eOrigFlagship = INVALID_SHIP;
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        m_aeOrigFleetShip[eFleetShip] = INVALID_SHIP;
    }
    for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; ++eShip) {
        m_anOrigCrew[eShip] = 0;
    }
}

// FUNCTION: DK4HD 0x1402339d0
CShipChangeView::~CShipChangeView() {
}

// FUNCTION: DK4HD 0x140234c20
void CShipChangeView::ClickShipMoveButton(CShipMoveButton* pButton) {
    CShipArrangeView::ClickShipMoveButton(pButton);
    m_pOkButton->SetEnabled(m_nFleetCount > 0);
    m_pDivideCrewButton->SetEnabled(m_nFleetCount > 0);
}

// FUNCTION: DK4HD 0x140237550
BOOL CShipChangeView::Create() {
    int nPriority = 1;
    BOOL bRet = CShipArrangeView::Create(0, nPriority);
    if (bRet) {
        for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; ++eShip) {
            CShip* pShip = GetShipById(eShip);
            if (pShip->IsValid()) {
                m_anOrigCrew[eShip] = pShip->GetCrew();
            }
        }
        CFleet* pFleet = GetPlayerFleetLocal();
        m_eOrigFlagship = pFleet->GetShipID(0);
        for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            int eShip = pFleet->GetShipID(eFleetShip);
            if (eShip != INVALID_SHIP) {
                m_apMoveButton[eFleetShip]->SetShip(eShip);
                m_aeFleetShip[eFleetShip] = eShip;
                m_aeOrigFleetShip[eFleetShip] = eShip;
                m_nFleetCount++;
            }
        }
        m_nDockCount = GetShipElement()->GetDockedShipsByTown(
            m_aeDockShip, pFleet->GetTownID());
        for (int i = 0; i < m_nDockCount; i++) {
            if (i < 5) {
                int eShip = m_aeDockShip[i];
                m_apMoveButton[i + 5]->SetShip(eShip);
            }
        }
        UpdateArrowButtons();

        POINT pos = ScalePoint(m_aPos[11], TRUE);
        POINT size = ScalePoint(m_aSize[11], TRUE);
        RECT rc = MakeRectSize(pos, size);
        m_pDivideCrewButton = new CStandardGraphicalButton();
        m_pDivideCrewButton->Create(nPriority, rc, 3, this, "InfoBox.dk4",
                                    0x23, "\x90\x85\x95v\x95\xd2\x90\xac", TRUE, NULL, FALSE);
        m_pDivideCrewButton->Open();

        pos = ScalePoint(m_aPos[10], TRUE);
        size = ScalePoint(m_aSize[10], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x39, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[8], TRUE);
        size = ScalePoint(m_aSize[8], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x3A, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[9], TRUE);
        size = ScalePoint(m_aSize[9], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x3B, &rc, NULL, 0, 0);

        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 0x17, 0x2E }, TRUE))));
        cWriter.SetTextColor(0xFFB0E2F5);

        pos = ScalePoint(m_aPos[14], TRUE);
        size = ScalePoint(m_aSize[14], TRUE);
        rc = MakeRectSize(pos, size);
        cWriter.SetPos(pos);
        cWriter.SetRect(rc);
        const char* pszTitle = g_RingStringBuffer.Format(
            "%s\x8a\xcd\x91\xe0", GetPlayerPerson()->GetName());
        cWriter.DrawTextCenter(
            pszTitle, FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);

        pos = ScalePoint(m_aPos[15], TRUE);
        size = ScalePoint(m_aSize[15], TRUE);
        rc = MakeRectSize(pos, size);
        cWriter.SetPos(pos);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter(
            "\x83h\x83" "b\x83N", FALSE, *reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
        cWriter.InitArea();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140238800
void CShipChangeView::Release() {
    DestroyChildren();
    CShipArrangeView::Release();
}

// FUNCTION: DK4HD 0x140238a10
BOOL CShipChangeView::Exec() {
    g_DisplayManager.PushSpriteScreen(NULL);
    if (Create()) {
        Open();
        EndModal(-1, TRUE);
        SetModal(TRUE);
        while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying() && CView::IsModal()) {
            g_ViewManager.PumpMessage();
        }
        Close();
    }
    Release();
    g_DisplayManager.PopSpriteScreen();
    return m_eOrigFlagship != GetPlayerFleetLocal()->GetFlagshipId();
}

// FUNCTION: DK4HD 0x140238c90
void CShipChangeView::ClickCancelButton() {
    RestoreOriginalShips();
    for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; ++eShip) {
        CShip* pShip = GetShipById(eShip);
        if (pShip->IsValid()) {
            pShip->SetCrew(m_anOrigCrew[eShip]);
        }
    }
    g_Sound.PlaySe(0x10, 2, 1, 0.0f);
    EndModal(2, TRUE);
}

// FUNCTION: DK4HD 0x1402391e0
void CShipChangeView::ClickDivideCrewButton() {
    if (m_pDivideCrewButton->IsEnabled() > 0) {
        ApplyCurrentFleetShips();
        DivideCrew(0, 0x191);
    }
}

// FUNCTION: DK4HD 0x140239810
void CShipChangeView::ClickOkButton() {
    CShipMoveButton* pButton = m_apMoveButton[m_anFleetBtnId[0]];
    CShip* pShip = pButton->GetShip();
    if (!pShip || m_eOrigFlagship != pShip->GetID()) {
        ShowNarrationMessageId(0x108);
        if (!ShowYesNoNarrationId(0x109)) {
            return;
        }
    }
    EFleetShip eFleetShip;
    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        if (m_aeOrigFleetShip[eFleetShip] != INVALID_SHIP) {
            BOOL bRemoved = TRUE;
            for (int i = 0; i < 5; i++) {
                pButton = m_apMoveButton[m_anFleetBtnId[i]];
                if (pButton->IsDrawable() && pButton->GetShip()->GetID() == m_aeOrigFleetShip[eFleetShip]) {
                    bRemoved = FALSE;
                    break;
                }
            }
            if (bRemoved) {
                Ship_SetCaptainId(GetShipById(m_aeOrigFleetShip[eFleetShip]), 0xEC);
            }
        }
    }
    ApplyCurrentFleetShips();
    int nPlayerId = GetPlayerPersonID();
    CFleet* pFleet = GetPlayerFleetLocal();
    Ship_SetCaptainId(pFleet->GetFlagShip(), nPlayerId);
    for (eFleetShip = (EFleetShip)1; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        pShip = reinterpret_cast<CFleet*>(pFleet)->GetShip(static_cast<EFleetShip>(eFleetShip));
        if (pShip && pShip->GetCaptainID() == nPlayerId) {
            Ship_SetCaptainId(pShip, 0xEC);
        }
    }
    EndModal(1, TRUE);
}

// FUNCTION: DK4HD 0x14023a3a0
void CShipChangeView::DetachAllFleetShips() {
    CFleet* pFleet = GetPlayerFleetLocal();
    int eTown = pFleet->GetTownID();
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        if (reinterpret_cast<CFleet*>(pFleet)->GetShip(static_cast<EFleetShip>(eFleetShip))) {
            pFleet->DetachShip(eFleetShip, eTown);
        }
    }
}

// FUNCTION: DK4HD 0x14023c6c0
void CShipChangeView::RestoreOriginalShips() {
    DetachAllFleetShips();
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        if (m_aeOrigFleetShip[eFleetShip] != INVALID_SHIP) {
            GetPlayerFleetLocal()->AddShip(m_aeOrigFleetShip[eFleetShip], eFleetShip);
        }
    }
}

// FUNCTION: DK4HD 0x14023d400
void CShipChangeView::ApplyCurrentFleetShips() {
    DetachAllFleetShips();
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShipMoveButton* pButton = m_apMoveButton[m_anFleetBtnId[eFleetShip]];
        if (pButton->IsDrawable()) {
            GetPlayerFleetLocal()->AddShip(pButton->GetShip()->GetID(), eFleetShip);
        }
    }
    GetPlayerFleetLocal()->CompactShips();
}

#pragma warning(pop)
