#include "Base/UiLayout.h"

#include "WaterGame.h"
#include "ViewManager.h"
#include "Base/DisplayManager.h"
#include "Base/InputManager.h"

#include <stdlib.h>

extern DWORD MakeColor(BYTE r, BYTE g, BYTE b, BYTE a); // 0x14004be10

// External helpers and globals
extern CConfig g_Config;                   // 0x144296780
extern CDisplayManager g_DisplayManager;   // 0x1442967d0
extern CInputManager g_DInputManager;     // 0x1442968f0
extern CViewManager g_ViewManager;         // 0x1442a9650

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
extern CEvent g_Event; // 0x144297880

class CPerson {
public:
    BOOL IsInPlayerMainFleet() const; // 0x1401ca500
};

extern CPerson* GetPerson(int nPersonID);                     // 0x14002fdc0
extern RECT MakeRectLTRB(int l, int t, int r, int b);         // 0x1400307c0
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);   // 0x1400308a0
extern POINT ScalePoint(POINT pt, BOOL bFlag);                // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bFlag);                   // 0x14002f050
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern int DeckMinInt(int a, int b);                          // 0x140094060
extern char* LongToString(int32_t nValue);                    // 0x140246370
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgID, ...); // 0x140147810
extern void ShowHeroMessageTable(const int* pMsgTable, ...);  // 0x140147f80
extern const int g_anMsgWaterClear[8];                       // 0x140561df8

#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))
#define AS_SZ(x) (*reinterpret_cast<const SIZE*>(&(x)))

struct SSimpleVertex {
    float x;
    float y;
    float z;
    DWORD color;
    float u;
    float v;

    void Set(float fx, float fy, DWORD dwColor);
};
static_assert(sizeof(SSimpleVertex) == 0x18, "SSimpleVertex size must be 0x18");

static const POINT g_ptColorKeyOrigin = { 0, 0 }; // 0x1405add60

// FUNCTION: DK4HD 0x1402a0970
CBacketSpritePushButton::CBacketSpritePushButton(int nInitVolume, int nMaxVolume) {
    m_nAnimCount = -1;
    m_nInitVolume = nInitVolume;
    m_nVolume = nInitVolume;
    m_nDisplayVolume = nInitVolume;
    m_nMaxVolume = nMaxVolume;
}

// FUNCTION: DK4HD 0x1402a0b90
CMouseSurfaceSprite::CMouseSurfaceSprite() {
}

// FUNCTION: DK4HD 0x1402a0cb0
CVolumeDisplay::CVolumeDisplay() {
    m_pBackSurface = NULL;
}

// FUNCTION: DK4HD 0x1402a0df0
CWaterGameView::CWaterGameView()
    : m_aPos{
        { 0x11A, 0x11 },
        { 0x13E, 0x38 },
        { 0x567, 0x3A4 },
        { 0x48D, 0x3A4 },
        { 0x24B, 0x265 },
        { 0x360, 0x265 },
        { 0x474, 0x265 },
        { 0x24C, 0x19C },
        { 0x373, 0x1C3 },
        { 0x491, 0x1D6 },
        { 0x38E, 0x1E8 },
    }
    , m_aSize{
        { 0x54C, 0x414 },
        { 0x504, 0x3C4 },
        { 0xC4, 0x44 },
        { 0xC4, 0x44 },
        { 0xC0, 0x30 },
        { 0xC0, 0x30 },
        { 0xC0, 0x30 },
        { 0xC0, 0xC0 },
        { 0x9A, 0x9A },
        { 0x86, 0x86 },
        { 0x64, 0x64 },
    } {
    m_nWaitCount = -1;
    m_pMouseSprite = NULL;
    m_pSelectBacket = NULL;
    m_pHintPerson = NULL;
    m_nHintCount = 0;
    m_nMoveCount = 0;

    for (int i = 0; i < _countof(m_apVolumeDisplay); ++i) {
        m_apVolumeDisplay[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1402a13e0
CBacketSpritePushButton::~CBacketSpritePushButton() {
}

// FUNCTION: DK4HD 0x1402a1500
CMouseSurfaceSprite::~CMouseSurfaceSprite() {
}

// FUNCTION: DK4HD 0x1402a15c0
CVolumeDisplay::~CVolumeDisplay() {
}

// FUNCTION: DK4HD 0x1402a1680
CWaterGameView::~CWaterGameView() {
}

// FUNCTION: DK4HD 0x1402a1bd0
void CBacketSpritePushButton::AddVolume(int nVolume) {
    m_nVolume += nVolume;
    m_nAnimCount = 20;
    m_pVolumeDisplay->SetVolume(m_nVolume, m_nMaxVolume);
}

// FUNCTION: DK4HD 0x1402a1c50
void CWaterGameView::PlayAnswer(int nStep) {
    CBacketSpritePushButton* pBacket0 = dynamic_cast<CBacketSpritePushButton*>(GetChild(0));
    CBacketSpritePushButton* pBacket1 = dynamic_cast<CBacketSpritePushButton*>(GetChild(1));
    CBacketSpritePushButton* pBacket2 = dynamic_cast<CBacketSpritePushButton*>(GetChild(2));

    struct SAnswerStep {
        CBacketSpritePushButton* pSrc;
        CBacketSpritePushButton* pDst;
    };
    SAnswerStep sAnswerTable[9] = {
        { pBacket0, pBacket2 },
        { pBacket2, pBacket1 },
        { pBacket0, pBacket2 },
        { pBacket2, pBacket1 },
        { pBacket0, pBacket2 },
        { pBacket2, pBacket1 },
        { pBacket1, pBacket0 },
        { pBacket2, pBacket1 },
        { pBacket0, pBacket2 },
    };

    g_ViewManager.SetLocked(TRUE);
    for (int i = 0; i < nStep; ++i) {
        sAnswerTable[i].pSrc->PourTo(sAnswerTable[i].pDst);
        ++m_nMoveCount;
        m_nWaitCount = 30;
        while (m_nWaitCount != -1) {
            g_ViewManager.PumpMessage();
        }
    }
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x1402a2020
BOOL CBacketSpritePushButton::Create(const RECT& rc, DWORD dwPriority, intptr_t nId, CView* pParent, CVolumeDisplay* pVolumeDisplay) {
    *(RECT*)&m_rcBound = rc;
    if (!CRectView::Create(rc, nId, pParent)) {
        return FALSE;
    }
    Open();
    Attach(dwPriority);
    m_pVolumeDisplay = pVolumeDisplay;
    m_pVolumeDisplay->SetVolume(m_nVolume, m_nMaxVolume);
    return TRUE;
}

// FUNCTION: DK4HD 0x1402a2140
BOOL CVolumeDisplay::Create() {
    if (!LoadFromFile("EvItem.dk4", 0x1C, 0, 0)) {
        return FALSE;
    }
    CSurfaceBase_SetColorKeyPoint(this, &g_ptColorKeyOrigin, -1);
    m_pBackSurface = new CSurface;
    if (!m_pBackSurface->LoadFromFile("EvItem.dk4", 0x1C, 0, 0)) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1402a2270
BOOL CWaterGameView::Init() {
    if (!CSurfaceSpriteView::Create(1, MakeRectLTRB(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight), 0, NULL)) {
        goto fail;
    }
    LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);

    POINT pos = ScalePoint(m_aPos[1], TRUE);
    SIZE size = AS_SZ(ScalePoint(AS_PT(m_aSize[1]), TRUE));
    RECT rc = MakeRectSize(pos, AS_PT(size));
    LoadG1TEx("EvItem.dk4", 0x1A, &rc, NULL, 0, 0);

    pos = ScalePoint(m_aPos[0], TRUE);
    size = AS_SZ(ScalePoint(AS_PT(m_aSize[0]), TRUE));
    rc = MakeRectSize(pos, AS_PT(size));
    LoadG1TEx("InfoBox2.dk4", 0x41, &rc, NULL, 0, 0);

    m_pMouseSprite = new CMouseSurfaceSprite;
    size = AS_SZ(ScalePoint(AS_PT(m_aSize[10]), TRUE));
    if (!m_pMouseSprite->Create((const CSize*)&size)) {
        goto fail;
    }
    if (!m_pMouseSprite->LoadG1TEx("EvItem.dk4", 0x1B, NULL, NULL, 0, 0)) {
        goto fail;
    }
    CSurfaceBase_SetColorKeyPoint(m_pMouseSprite, &g_ptColorKeyOrigin, -1);

    for (int i = 0; i < _countof(m_apVolumeDisplay); ++i) {
        m_apVolumeDisplay[i] = new CVolumeDisplay;
        m_apVolumeDisplay[i]->Create();
        RECT rcDest = ScaleRect(MakeRectSize(m_aPos[i + 4], AS_PT(m_aSize[i + 4])), TRUE);
        m_apVolumeDisplay[i]->Attach(rcDest, 2, NULL);
    }

    struct SBacketData {
        intptr_t nId;
        int      nInitVolume;
        int      nMaxVolume;
        RECT     rc;
    };
    SBacketData asBacketData[3] = {
        { 0, 100, 100, ScaleRect(MakeRectSize(m_aPos[7], AS_PT(m_aSize[7])), TRUE) },
        { 1,   0,  70, ScaleRect(MakeRectSize(m_aPos[8], AS_PT(m_aSize[8])), TRUE) },
        { 2,   0,  30, ScaleRect(MakeRectSize(m_aPos[9], AS_PT(m_aSize[9])), TRUE) },
    };

    for (const SBacketData* pData = &asBacketData[0]; pData < &asBacketData[_countof(asBacketData)]; ++pData) {
        CBacketSpritePushButton* pButton = new CBacketSpritePushButton(pData->nInitVolume, pData->nMaxVolume);
        if (!pButton->Create(pData->rc, 201, pData->nId, this, m_apVolumeDisplay[pData->nId])) {
            delete pButton;
            goto fail;
        }
    }

    {
        CStandardGraphicalButton* pResetButton = new CStandardGraphicalButton;
        rc = ScaleRect(MakeRectSize(m_aPos[3], AS_PT(m_aSize[3])), TRUE);
        pResetButton->Create(1, rc, 0x0B, this, "InfoBox.dk4", 0x20, "\x82\xE2\x82\xE8\x82\xC8\x82\xA8\x82\xB5", TRUE, NULL, FALSE);
        pResetButton->Open();

        CStandardGraphicalButton* pGiveUpButton = new CStandardGraphicalButton;
        rc = ScaleRect(MakeRectSize(m_aPos[2], AS_PT(m_aSize[2])), TRUE);
        pGiveUpButton->Create(1, rc, 0x0C, this, "InfoBox.dk4", 0x20, "\x82\xA0\x82\xAB\x82\xE7\x82\xDF\x82\xE9", TRUE, NULL, FALSE);
        pGiveUpButton->Open();
    }

    {
        CPerson* pPerson = GetPerson(0x25);
        if (pPerson && pPerson->IsInPlayerMainFleet()) {
            m_pHintPerson = pPerson;
        }
    }
    return TRUE;

fail:
    Release();
    return FALSE;
}

// FUNCTION: DK4HD 0x1402a3560
void CBacketSpritePushButton::Release() {
    Detach();
    Close();
    CView::Release();
}

// FUNCTION: DK4HD 0x1402a35f0
void CVolumeDisplay::Release() {
    if (m_pBackSurface) {
        m_pBackSurface->Release();
        delete m_pBackSurface;
        m_pBackSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x1402a36e0
void CWaterGameView::Release() {
    DestroyChildren();
    if (m_pMouseSprite) {
        m_pMouseSprite->Release();
        m_pMouseSprite->Detach();
        delete m_pMouseSprite;
        m_pMouseSprite = NULL;
    }
    for (int i = 0; i < _countof(m_apVolumeDisplay); ++i) {
        if (m_apVolumeDisplay[i]) {
            m_apVolumeDisplay[i]->Release();
            m_apVolumeDisplay[i]->Detach();
            delete m_apVolumeDisplay[i];
            m_apVolumeDisplay[i] = NULL;
        }
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1402a39c0
BOOL CBacketSpritePushButton::DrawSolid(CRenderTarget* pTarget) {
    SSimpleVertex asTLVertex[4];
    RECT rcDest;
    if (pTarget->IntersectClipRect(m_rcBound, &rcDest)) {
        pTarget->SetClipRect(&rcDest);

        RECT rcBacket;
        rcBacket.left = m_rcBound.left;
        rcBacket.top = m_rcBound.top;
        rcBacket.right = m_rcBound.right;
        rcBacket.bottom = m_rcBound.bottom - MulDiv(m_rcBound.bottom - m_rcBound.top, m_nDisplayVolume, m_nMaxVolume);

        const int nR1 = 0xC5;
        const int nG1 = 0xCB;
        const int nB1 = 0xB7;
        asTLVertex[0].Set((float)rcBacket.left, (float)rcBacket.top, MakeColor(nR1, nG1, nB1, 255));
        asTLVertex[1].Set((float)rcBacket.right, (float)rcBacket.top, MakeColor(nR1 / 2, nG1 / 2, nB1 / 2, 255));
        asTLVertex[2].Set((float)rcBacket.left, (float)rcBacket.bottom, MakeColor(nR1, nG1, nB1, 255));
        asTLVertex[3].Set((float)rcBacket.right, (float)rcBacket.bottom, MakeColor(nR1 / 2, nG1 / 2, nB1 / 2, 255));
        BOOL bRet = pTarget->DrawPrimitive(4, 0, &asTLVertex[0], 4);

        RECT rcWater;
        rcWater.left = m_rcBound.left;
        rcWater.top = m_rcBound.bottom - MulDiv(m_rcBound.bottom - m_rcBound.top, m_nDisplayVolume, m_nMaxVolume);
        rcWater.right = m_rcBound.right;
        rcWater.bottom = m_rcBound.bottom;

        const int nR2 = 0xA2;
        const int nG2 = 0xCE;
        const int nB2 = 0xEA;
        asTLVertex[0].Set((float)rcWater.left, (float)rcWater.top, MakeColor(nR2, nG2, nB2, 255));
        asTLVertex[1].Set((float)rcWater.right, (float)rcWater.top, MakeColor(nR2 / 2, nG2 / 2, nB2 / 2, 255));
        asTLVertex[2].Set((float)rcWater.left, (float)rcWater.bottom, MakeColor(nR2, nG2, nB2, 255));
        asTLVertex[3].Set((float)rcWater.right, (float)rcWater.bottom, MakeColor(nR2 / 2, nG2 / 2, nB2 / 2, 255));
        bRet &= pTarget->DrawPrimitive(4, 0, &asTLVertex[0], 4);

        pTarget->SetClipRect(NULL);
        return bRet;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1402a3fb0
void CWaterGameView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pParam;
    switch (nId) {
    case 0x0A:
        if (m_pMouseSprite && m_pMouseSprite->CSprite::IsVisible()) {
            CBacketSpritePushButton* pBacket = dynamic_cast<CBacketSpritePushButton*>(pSender);
            if (pBacket) {
                m_pMouseSprite->Move(CalcMousePos(pBacket));
            }
        }
        break;
    case 0x0B:
        Reset();
        break;
    case 0x0C:
        if (m_pHintPerson) {
            ShowHint();
        } else {
            EndModal(0, TRUE);
        }
        break;
    default:
        if (!m_pSelectBacket) {
            m_pSelectBacket = dynamic_cast<CBacketSpritePushButton*>(pSender);
            if (m_pSelectBacket) {
                if (m_pSelectBacket->GetVolume() > 0) {
                    m_pMouseSprite->Open(CalcMousePos(m_pSelectBacket));
                } else {
                    m_pSelectBacket = NULL;
                }
            }
        } else {
            CBacketSpritePushButton* pDest = dynamic_cast<CBacketSpritePushButton*>(pSender);
            if (pDest) {
                if (m_pSelectBacket->GetId() != pDest->GetId()) {
                    if (pDest->GetFreeVolume() > 0) {
                        m_pSelectBacket->PourTo(pDest);
                        ++m_nMoveCount;
                        m_nWaitCount = 21;
                        CWaterGameView::OnCancel();
                    }
                } else {
                    CWaterGameView::OnCancel();
                }
            }
        }
        break;
    }
}

// FUNCTION: DK4HD 0x1402a4410
void CBacketSpritePushButton::Update() {
    if (m_nAnimCount >= 0) {
        if (m_nAnimCount == 0) {
            m_nDisplayVolume = m_nVolume;
            m_nAnimCount = -1;
        } else {
            m_nDisplayVolume = (m_nDisplayVolume * m_nAnimCount + m_nVolume) / (m_nAnimCount + 1);
            --m_nAnimCount;
        }
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x1402a4500
void CMouseSurfaceSprite::Update() {
    POINT pos = g_DInputManager.GetMousePos();
    if (m_ptLastMouse.x != pos.x || m_ptLastMouse.y != pos.y) {
        m_ptLastMouse = pos;
        SIZE size = GetSize();
        pos.x -= size.cx / 2;
        Move(pos);
    }
}

// FUNCTION: DK4HD 0x1402a45f0
void CWaterGameView::Update() {
    if (m_nWaitCount >= 0) {
        if (m_nWaitCount == 0) {
            m_nWaitCount = -1;
            if (IsClear()) {
                ShowHeroMessageTable(g_anMsgWaterClear);
                if (m_pHintPerson && m_nMoveCount < 10) {
                    ShowPersonMessageId(m_pHintPerson, 0xDB5);
                    ShowPersonMessageId(m_pHintPerson, 0xDB6);
                }
                EndModal(1, TRUE);
            }
        } else {
            --m_nWaitCount;
        }
    }
}

// FUNCTION: DK4HD 0x1402a4720
CPoint CWaterGameView::CalcMousePos(CBacketSpritePushButton* pBacket) {
    CPoint posBacket = pBacket->GetScreenPos();
    CPoint sizeBacket = pBacket->GetSize();
    SIZE sizeMouse = m_pMouseSprite->GetSize();
    posBacket.x += (sizeBacket.x - sizeMouse.cx) / 2;
    posBacket.y += sizeBacket.y / 2;
    return posBacket;
}

// FUNCTION: DK4HD 0x1402a4870
int CWaterGameView::GetMoveCount() const {
    return m_nMoveCount;
}

// FUNCTION: DK4HD 0x1402a4890
int CBacketSpritePushButton::GetFreeVolume() const {
    return m_nMaxVolume - m_nVolume;
}

// FUNCTION: DK4HD 0x1402a48b0
int CBacketSpritePushButton::GetVolume() const {
    return m_nVolume;
}

// FUNCTION: DK4HD 0x1402a48d0
void CMouseSurfaceSprite::Open(const POINT& pos) {
    m_ptLastMouse = g_DInputManager.GetMousePos();
    SIZE size = GetSize();
    Attach(MakeRectSize(pos, AS_PT(size)), -1, NULL);
}

// FUNCTION: DK4HD 0x1402a4a00
BOOL CWaterGameView::IsClear() {
    CBacketSpritePushButton* pBacket2 = dynamic_cast<CBacketSpritePushButton*>(GetChild(2));
    if (pBacket2 && pBacket2->GetVolume() == 0) {
        CBacketSpritePushButton* pBacket0 = dynamic_cast<CBacketSpritePushButton*>(GetChild(0));
        if (pBacket0) {
            CBacketSpritePushButton* pBacket1 = dynamic_cast<CBacketSpritePushButton*>(GetChild(1));
            if (pBacket1) {
                return pBacket0->GetVolume() == pBacket1->GetVolume();
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1402a4be0
void CBacketSpritePushButton::PourTo(CBacketSpritePushButton* pTarget) {
    int nMove = DeckMinInt(GetVolume(), pTarget->GetFreeVolume());
    if (nMove > 0) {
        SubVolume(nMove);
        pTarget->AddVolume(nMove);
    }
}

// FUNCTION: DK4HD 0x1402a4c90
BOOL CWaterGameView::OnCancel() {
    if (m_pSelectBacket) {
        m_pSelectBacket = NULL;
    }
    if (m_pMouseSprite && m_pMouseSprite->CSprite::IsVisible()) {
        m_pMouseSprite->Detach();
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1402a4da0
BOOL CBacketSpritePushButton::OnFocus(BOOL bFocus) {
    Notify(GetParent(), 0x0A, NULL);
    return CButton::OnFocus(bFocus);
}

// FUNCTION: DK4HD 0x1402a4e70
void CBacketSpritePushButton::Reset() {
    m_nVolume = m_nDisplayVolume = m_nInitVolume;
    Invalidate();
    m_pVolumeDisplay->SetVolume(m_nVolume, m_nMaxVolume);
}

// FUNCTION: DK4HD 0x1402a4f00
void CWaterGameView::Reset() {
    m_nMoveCount = 0;
    m_nWaitCount = -1;
    CBacketSpritePushButton* pBacket;
    for (int i = 0; (pBacket = dynamic_cast<CBacketSpritePushButton*>(GetChild(i))) != NULL; ++i) {
        pBacket->Reset();
    }
    CWaterGameView::OnCancel();
}

// FUNCTION: DK4HD 0x1402a5000
void CMouseSurfaceSprite::Move(const POINT& pos) {
    Invalidate();
    CModelFlatSprite::SetPos(pos);
    Invalidate();
}

// FUNCTION: DK4HD 0x1402a5100
void CVolumeDisplay::SetVolume(int nVolume, int nMaxVolume) {
    if (CopyFrom(m_pBackSurface, NULL, NULL)) {
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize((const CSize*)&(const POINT&)ScalePoint(POINT{ 16, 32 }, TRUE));
        cWriter.SetTextColor(0xFFEAEAEA);

        POINT pos = { 10, 0 };
        SIZE size = GetSize();
        size.cx -= pos.x * 2;
        size.cx /= 2;
        cWriter.SetRect(MakeRectSize(pos, AS_PT(size)));
        cWriter.DrawTextCenter(LongToString(nVolume / 10), FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);

        pos.x += size.cx;
        cWriter.SetRect(MakeRectSize(pos, AS_PT(size)));
        cWriter.DrawTextCenter(LongToString(nMaxVolume / 10), FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);

        cWriter.InitArea();
    }
    Invalidate();
}

// FUNCTION: DK4HD 0x1402a54c0
void SSimpleVertex::Set(float fx, float fy, DWORD dwColor) {
    x = fx;
    y = fy;
    z = 1.0f;
    color = dwColor;
    u = 0.0f;
    v = 0.0f;
}

// FUNCTION: DK4HD 0x1402a5550
void CWaterGameView::ShowHint() {
    Reset();
    switch (m_nHintCount) {
    case 0:
        ShowPersonMessageId(m_pHintPerson, 0xDAC);
        PlayAnswer(5);
        ShowPersonMessageId(m_pHintPerson, 0xDAD);
        ++m_nHintCount;
        break;
    case 1:
        ShowPersonMessageId(m_pHintPerson, 0xDAE);
        PlayAnswer(7);
        ShowPersonMessageId(m_pHintPerson, 0xDAF);
        ++m_nHintCount;
        break;
    default:
        ShowPersonMessageId(m_pHintPerson, 0xDB0);
        PlayAnswer(9);
        ShowPersonMessageId(m_pHintPerson, 0xDB1);
        break;
    }
}

// FUNCTION: DK4HD 0x1402a56e0
void CBacketSpritePushButton::SubVolume(int nVolume) {
    m_nVolume -= nVolume;
    m_nAnimCount = 20;
    m_pVolumeDisplay->SetVolume(m_nVolume, m_nMaxVolume);
}

// FUNCTION: DK4HD 0x1402a5770
BOOL RunWaterGame() {
    BOOL bResult = FALSE;
    g_DisplayManager.PushSpriteScreen(NULL);
    CWaterGameView* pView = new CWaterGameView;
    if (pView->Init()) {
        pView->Open();
        pView->Modal(-1);
        pView->Close();
        bResult = (BOOL)pView->CView::GetModalResult();
        g_Event.CEventSeeker::SetCounterValue(3, (WORD)pView->GetMoveCount());
    }
    if (pView) {
        pView->Release();
        pView->Detach();
        delete pView;
        pView = NULL;
    }
    g_DisplayManager.PopSpriteScreen();
    return bResult;
}
