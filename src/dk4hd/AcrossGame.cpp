#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x1406966a0
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "AcrossGame.h"
#include "Base/DisplayManager.h"
#include "Dk4Game.h"
// KtRefObject's class-specific delete makes MSVC emit the shared unsized and sized fallbacks.
#include "../ktgl/ktgl_internal.h"

#pragma warning(disable: 4250) // inherits via dominance

// Local minimal declarations to avoid RingStringBuffer.h conflicts
CBalloon* GetBalloon();              // 0x14002f9a0

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0

enum EPerson {
    INVALID_PERSON = 0xEC,
};

class CPerson {
public:
    virtual int vfunc_00() const;
    virtual int vfunc_08() const;
    virtual const char* vfunc_10() const;
    virtual int vfunc_18() const;
    virtual int vfunc_20() const;
    virtual void vfunc_28();
    virtual int vfunc_30();
    virtual int vfunc_38();
    virtual const char* GetShortName() const; // +0x40

    uint8_t m_abPad08[0x28];
};
static_assert(sizeof(CPerson) == 0x30, "CPerson size");

class CPersonElement {
public:
    EPerson GetPlayerPersonID() const; // 0x1401cc130
    CPerson* GetPersonAt(int nId);     // 0x14002fd50
    CPerson* GetPerson(int nId);       // 0x14002fe00
    CPerson* GetPlayerPerson();        // 0x14002fe70

    uint8_t m_abPad00[0x08];
    CPerson m_aPerson[0xEC];           // +0x08 .. +0x2C47 (m_PlayerPerson at +0x2C18)
};
extern CPersonElement* GetPersonElement(); // 0x1402a87d0
CPerson* GetPerson(int nId);               // 0x14002fdc0

class CSaveObject {
public:
    virtual ~CSaveObject();
};
static_assert(sizeof(CSaveObject) == 0x08, "CSaveObject size");

struct SEventCounterArray {
    void SetWord(int nIndex, WORD wValue); // 0x1400319b0
    WORD m_awValues[16];
};

class CEventSeeker {
public:
    void SetCounterValue(int nIndex, WORD wValue); // 0x1400319e0

    uint8_t m_abPad00[0x30];
    SEventCounterArray m_Counters; // +0x30
};
static_assert(offsetof(CEventSeeker, m_Counters) == 0x30, "CEventSeeker::m_Counters");

class CEvent : public CSaveObject, public CEventSeeker {
};

extern CConfig g_Config;                 // 0x144296780
extern CDisplayManager g_DisplayManager; // 0x1442967d0
extern CEvent g_Event;                   // 0x144297880
extern CDk4Game g_Dk4Game;               // 0x1442988f0

extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...); // 0x140147810

// GLOBAL: DK4HD 0x140684000
static const char* g_apszAcrossCharType[] = {
    "\x92j\x90\xab",
    "\x8f\x97\x90\xab",
    "\x98V\x90l"
};

// ============================================================================
// Shared Geometry, Base Sprite/Surface, Person, Event & Game Helpers (COMDATs)
// ============================================================================

// FUNCTION: DK4HD 0x14002c510
POINT operator*(const POINT& ptIn, int nScale) {
    POINT pt;
    pt.x = ptIn.x * nScale;
    pt.y = ptIn.y * nScale;
    return pt;
}

// FUNCTION: DK4HD 0x14002c590
POINT operator-(const POINT& a, const POINT& b) {
    POINT pt;
    pt.x = a.x - b.x;
    pt.y = a.y - b.y;
    return pt;
}

// FUNCTION: DK4HD 0x14002c620
POINT operator+(const POINT& a, const POINT& b) {
    POINT pt;
    pt.x = a.x + b.x;
    pt.y = a.y + b.y;
    return pt;
}

// Compiler-generated inline COMDAT:
// 0x14002cda0: CAnimeSprite::ForceNextFrame (Character.h)

// FUNCTION: DK4HD 0x14002efa0
POINT ScalePoint(POINT pt, BOOL bScale) {
    if (!bScale) {
        return pt;
    }
    pt.x = (int)((float)pt.x * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
    pt.y = (int)((float)pt.y * (1.0f * (float)g_Config.m_nScreenHeight / 1080.0f));
    return pt;
}

// FUNCTION: DK4HD 0x14002f050
RECT ScaleRect(RECT rc, BOOL bScale) {
    if (!bScale) {
        return rc;
    }
    rc.left = (int)((float)rc.left * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
    rc.top = (int)((float)rc.top * (1.0f * (float)g_Config.m_nScreenHeight / 1080.0f));
    rc.right = (int)((float)rc.right * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
    rc.bottom = (int)((float)rc.bottom * (1.0f * (float)g_Config.m_nScreenHeight / 1080.0f));
    return rc;
}

// FUNCTION: DK4HD 0x14002f950
void CSprite::Update() {
}

// FUNCTION: DK4HD 0x14002f9a0
CBalloon* GetBalloon() {
    return g_ScreenEffect.GetBalloon();
}

// FUNCTION: DK4HD 0x14002f9d0
CBalloon* CScreenEffect::GetBalloon() {
    return &m_Balloon;
}

// FUNCTION: DK4HD 0x14002faf0
POINT CModelFlatSprite::GetPos() {
    return GetRectTopLeft(m_rcDest);
}

// FUNCTION: DK4HD 0x14002fca0
POINT GetRectTopLeft(const RECT& rc) {
    POINT pt;
    pt.x = rc.left;
    pt.y = rc.top;
    return pt;
}

// FUNCTION: DK4HD 0x14002fd50
CPerson* CPersonElement::GetPersonAt(int nId) {
    return &m_aPerson[nId];
}

// FUNCTION: DK4HD 0x14002fdc0
CPerson* GetPerson(int nId) {
    return GetPersonElement()->GetPerson(nId);
}

// FUNCTION: DK4HD 0x14002fe00
CPerson* CPersonElement::GetPerson(int nId) {
    if (nId == GetPlayerPersonID()) {
        return GetPlayerPerson();
    } else {
        return GetPersonAt(nId);
    }
}

// FUNCTION: DK4HD 0x14002fe70
CPerson* CPersonElement::GetPlayerPerson() {
    return reinterpret_cast<CPerson*>(reinterpret_cast<uint8_t*>(this) + 0x2C18);
}

// FUNCTION: DK4HD 0x14002ff00
CRect CModelFlatSprite::GetDestRect() {
    return m_rcDest;
}

// FUNCTION: DK4HD 0x14002ff40
int CDk4Game::GetScenario() const {
    return m_eScenario;
}

// FUNCTION: DK4HD 0x14002ff60
BOOL CFlatSprite::IsSolid() {
    return FALSE;
}

// FUNCTION: DK4HD 0x140030410
BOOL CModelFlatSprite::IsVisible() {
    return m_bAttached;
}

// FUNCTION: DK4HD 0x140030430
BOOL CSurfaceBase::IsValid() {
    return (m_pTexture != NULL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1400306d0
RECT MakeRect(const POINT& p1, const POINT& p2) {
    RECT rc;
    rc.left = p1.x;
    rc.top = p1.y;
    rc.right = p2.x;
    rc.bottom = p2.y;
    return rc;
}

// FUNCTION: DK4HD 0x1400307c0
RECT MakeRectLTRB(int l, int t, int r, int b) {
    RECT rc;
    rc.left = l;
    rc.top = t;
    rc.right = r;
    rc.bottom = b;
    return rc;
}

// FUNCTION: DK4HD 0x1400308a0
RECT MakeRectSize(const POINT& pos, const POINT& size) {
    RECT rc;
    rc.left = pos.x;
    rc.top = pos.y;
    rc.right = pos.x + size.x;
    rc.bottom = pos.y + size.y;
    return rc;
}

// FUNCTION: DK4HD 0x1400319b0
void SEventCounterArray::SetWord(int nIndex, WORD wValue) {
    m_awValues[nIndex] = wValue;
}

// FUNCTION: DK4HD 0x1400319e0
void CEventSeeker::SetCounterValue(int nIndex, WORD wValue) {
    m_Counters.SetWord(nIndex, wValue);
}

// ============================================================================
// CAcrossGameCharacterPushButton
// ============================================================================

// FUNCTION: DK4HD 0x14002b8f0
CAcrossGameCharacterPushButton::CAcrossGameCharacterPushButton()
    : m_aPos{
        { 0x4CE, 0x1C5 },
        { 0x520, 0x1C5 },
        { 0x540, 0x187 },
        { 0x232, 0x1C5 },
        { 0x284, 0x1C5 },
        { 0x1F8, 0x187 }
    }
    , m_size{ 0x42, 0x5E }
    , m_ptStep{ 0x22, 0 }
    , m_nSide(0)
    , m_nSeat(-1)
    , m_bSailing(FALSE)
    , m_nMoveFrame(-1)
    , m_nType(4)
    , m_pszName(NULL) {
}

// FUNCTION: DK4HD 0x14002c1f0
CAcrossGameCharacterPushButton::~CAcrossGameCharacterPushButton() {
}

// FUNCTION: DK4HD 0x14002cdc0
void CAcrossGameCharacterPushButton::Create(const SAcrossCharacterData& rData, intptr_t nId, CView* pParent) {
    m_ptTarget = ScalePoint(m_aPos[2], TRUE) - (ScalePoint(m_ptStep, TRUE) * (GetMaxCharIndex() - (int)nId));
    RECT rc = MakeRectSize(m_ptTarget, ScalePoint(m_size, TRUE));
    CCharacterPushButton::Create(rc, rData.m_nCharaID, 3, nId, pParent);
    m_nType = rData.m_nType;
    m_pszName = rData.m_pszName;
}

// FUNCTION: DK4HD 0x14002e490
void CAcrossGameCharacterPushButton::ShiftSeat() {
    m_nSeat--;
    SetMoveTarget(FALSE);
}

// FUNCTION: DK4HD 0x14002f1d0
void CAcrossGameCharacterPushButton::Update() {
    if (m_nMoveFrame > 0) {
        CPoint pt = GetScreenPos();
        pt.x = (pt.x * m_nMoveFrame + m_ptTarget.x) / (m_nMoveFrame + 1);
        pt.y = (pt.y * m_nMoveFrame + m_ptTarget.y) / (m_nMoveFrame + 1);
        CCharacterPushButton::Move(pt);
        m_nMoveFrame--;
        ForceNextFrame();
    } else if (m_nMoveFrame == 0) {
        if (m_bSailing) {
            CCharacterPushButton::Move(m_ptTarget);
            m_bSailing = FALSE;
            m_nSeat = -1;
            SetMoveTarget(FALSE);
        } else {
            CCharacterPushButton::Move(m_ptTarget);
            m_nMoveFrame = -1;
            SetFlip(m_nSide ? 1 : 0);
        }
    }
    CAnimeSprite::Update();
}

// FUNCTION: DK4HD 0x14002f9f0
int CAcrossGameCharacterPushButton::GetMaxCharIndex() const {
    int nMax = 5;
    switch (g_Dk4Game.GetScenario()) {
    case 4:
    case 6:
        nMax = 3;
        break;
    }
    return nMax;
}

// FUNCTION: DK4HD 0x14002fa80
const char* CAcrossGameCharacterPushButton::GetTypeName() const {
    return g_apszAcrossCharType[m_nType];
}

// FUNCTION: DK4HD 0x140030a00
void CAcrossGameCharacterPushButton::SetMoveTarget(BOOL bSail) {
    if (bSail) {
        m_bSailing = TRUE;
        m_ptTarget = ScalePoint(m_aPos[m_nSide ? (m_nSeat + 3) : (1 - m_nSeat)], TRUE);
        m_nMoveFrame = 40;
    } else {
        if (m_nSeat != -1) {
            m_ptTarget = ScalePoint(m_aPos[m_nSide ? (1 - m_nSeat + 3) : m_nSeat], TRUE);
            CSprite::SetPriority(5 - m_nSeat);
        } else {
            if (m_nSide) {
                m_ptTarget = ScalePoint(m_aPos[5], TRUE) + (ScalePoint(m_ptStep, TRUE) * (int)GetId());
            } else {
                m_ptTarget = ScalePoint(m_aPos[2], TRUE) - (ScalePoint(m_ptStep, TRUE) * (GetMaxCharIndex() - (int)GetId()));
            }
            CSprite::SetPriority(3);
        }
        m_nMoveFrame = 8;
        int nCurX = GetScreenPos().x;
        if (nCurX != m_ptTarget.x) {
            SetFlip((nCurX < m_ptTarget.x) ? 1 : 0);
        }
    }
}

// FUNCTION: DK4HD 0x140031010
void CAcrossGameCharacterPushButton::OnMouseOver(BOOL bOver) {
    if (bOver) {
        const char* pszText = g_RingStringBuffer.Format("%s\n%s", m_pszName, GetTypeName());
        GetBalloon()->Show(pszText, GetScreenPos(), 0, 0, -4, NULL);
    } else {
        GetBalloon()->Hide();
    }
    CButton::OnMouseOver(bOver);
}

// FUNCTION: DK4HD 0x1400311f0
void CAcrossGameCharacterPushButton::Reset() {
    m_nSide = 0;
    SetFlip(0);
    m_nSeat = -1;
    m_bSailing = FALSE;
    m_nMoveFrame = -1;
    m_ptTarget = ScalePoint(m_aPos[2], TRUE) - (ScalePoint(m_ptStep, TRUE) * (GetMaxCharIndex() - (int)GetId()));
    CCharacterPushButton::Move(m_ptTarget);
}

// FUNCTION: DK4HD 0x140031710
void CAcrossGameCharacterPushButton::Sail() {
    m_nSide = m_nSide ? 0 : 1;
    SetMoveTarget(TRUE);
}

// FUNCTION: DK4HD 0x140031890
int CAcrossGameCharacterPushButton::ToggleBoard(int* pnRiderCount) {
    if (m_nSeat >= 0) {
        if (*pnRiderCount > 0) {
            int nOldSeat = m_nSeat;
            m_nSeat = -1;
            SetMoveTarget(FALSE);
            (*pnRiderCount)--;
            return (*pnRiderCount != nOldSeat) ? nOldSeat : -1;
        }
    } else {
        if (*pnRiderCount < 2) {
            m_nSeat = *pnRiderCount;
            SetMoveTarget(FALSE);
            (*pnRiderCount)++;
        }
    }
    return -1;
}

// ============================================================================
// CShipSurfaceSprite
// ============================================================================

// FUNCTION: DK4HD 0x14002c000
CShipSurfaceSprite::CShipSurfaceSprite()
    : m_aPos{
        { 0x4B6, 0x1EE },
        { 0x21A, 0x1EE }
    }
    , m_aSize{
        { 0xC2, 0x4C },
        { 0xC2, 0x4C }
    }
    , m_nRiderCount(0)
    , m_nSide(0)
    , m_nMoveFrame(-1) {
}

// FUNCTION: DK4HD 0x14002c450
CShipSurfaceSprite::~CShipSurfaceSprite() {
}

// FUNCTION: DK4HD 0x14002e130
BOOL CShipSurfaceSprite::Create() {
    LoadFromFile("EvItem.dk4", 0x0F, 0, 0);
    RECT rc = ScaleRect(MakeRectSize(m_aPos[0], m_aSize[0]), TRUE);
    CModelFlatSprite::Attach(rc, 10, NULL);
    return TRUE;
}

// FUNCTION: DK4HD 0x14002f7a0
void CShipSurfaceSprite::Update() {
    if (m_nMoveFrame >= 0) {
        if (m_nMoveFrame == 0) {
            CModelFlatSprite::SetPos(m_ptTarget);
            m_nMoveFrame = -1;
        } else {
            POINT pt = CModelFlatSprite::GetPos();
            pt.x = (pt.x * m_nMoveFrame + m_ptTarget.x) / (m_nMoveFrame + 1);
            pt.y = (pt.y * m_nMoveFrame + m_ptTarget.y) / (m_nMoveFrame + 1);
            CModelFlatSprite::SetPos(pt);
            m_nMoveFrame--;
        }
    }
    CSprite::Update();
}

// FUNCTION: DK4HD 0x140030ed0
void CShipSurfaceSprite::StartMove(const POINT& ptTarget) {
    m_nMoveFrame = 40;
    m_ptTarget = ptTarget;
}

// FUNCTION: DK4HD 0x140031380
void CShipSurfaceSprite::Reset() {
    m_nRiderCount = 0;
    m_nSide = 0;
    m_nMoveFrame = -1;
    m_ptTarget = ScalePoint(m_aPos[0], TRUE);
    CModelFlatSprite::SetPos(m_ptTarget);
}

// FUNCTION: DK4HD 0x140031790
void CShipSurfaceSprite::Sail() {
    m_nRiderCount = 0;
    m_nSide = m_nSide ? 0 : 1;
    m_ptTarget = ScalePoint(m_aPos[m_nSide ? 1 : 0], TRUE);
    StartMove(m_ptTarget);
}

// ============================================================================
// CAcrossGameView & RunAcrossGame
// ============================================================================

// FUNCTION: DK4HD 0x14002bc40
CAcrossGameView::CAcrossGameView()
    : m_aPos{
        { 0x13E, 0x038 },
        { 0x11A, 0x011 },
        { 0x2F1, 0x3A3 },
        { 0x3CA, 0x3A3 },
        { 0x37A, 0x21E }
    }
    , m_aSize{
        { 0x504, 0x3C4 },
        { 0x54C, 0x414 },
        { 0x0C3, 0x043 },
        { 0x0C3, 0x043 },
        { 0x08C, 0x02E }
    }
    , m_pShip(NULL)
    , m_nWaitAfterSail(-1)
    , m_nWaitAfterBoard(-1)
    , m_nTurnCount(0) {
}

// FUNCTION: DK4HD 0x14002c300
CAcrossGameView::~CAcrossGameView() {
}

// FUNCTION: DK4HD 0x14002c9d0
BOOL RunAcrossGame() {
    BOOL bResult = FALSE;
    g_DisplayManager.PushSpriteScreen(NULL);
    CAcrossGameView* pView = new CAcrossGameView();
    if (pView->Create()) {
        pView->Open();
        pView->Modal(-1);
        pView->Close();
        bResult = (BOOL)pView->GetModalResult();
        g_Event.SetCounterValue(3, (WORD)pView->GetTurnCount());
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

// FUNCTION: DK4HD 0x14002cc80
BOOL CAcrossGameView::CanSail() {
    if (g_Dk4Game.GetScenario() == 6) {
        CAcrossGameCharacterPushButton* pBtn;
        for (int i = 0; (pBtn = dynamic_cast<CAcrossGameCharacterPushButton*>(GetChild(i))) != NULL; i++) {
            if (pBtn->IsOnShip() && pBtn->GetType() == 2) {
                return TRUE;
            }
        }
        return FALSE;
    }
    return m_pShip->HasRider();
}

// FUNCTION: DK4HD 0x14002d030
BOOL CAcrossGameView::Create() {
    if (!CSurfaceSpriteView::Create(1, MakeRectLTRB(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight), 0, NULL)) {
        return FALSE;
    }
    LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);

    {
        POINT pos = ScalePoint(m_aPos[0], TRUE);
        POINT size = ScalePoint(m_aSize[0], TRUE);
        RECT rc = MakeRectSize(pos, size);
        LoadG1TEx("EvItem.dk4", 0x10, &rc, NULL, 0, 0);

        pos = ScalePoint(m_aPos[1], TRUE);
        size = ScalePoint(m_aSize[1], TRUE);
        rc = MakeRectSize(pos, size);
        LoadG1TEx("InfoBox2.dk4", 0x41, &rc, NULL, 0, 0);
    }

    m_pShip = new CShipSurfaceSprite();
    m_pShip->Create();

    switch (g_Dk4Game.GetScenario()) {
    case 4: {
        SAcrossCharacterData asCharacterData[] = {
            { 0x35, 2, GetPerson(0xBA)->GetShortName() },
            { 0x35, 2, GetPerson(0xBA)->GetShortName() },
            { 0x04, 0, GetPerson(0x04)->GetShortName() },
            { 0x1F, 0, GetPerson(0x1F)->GetShortName() }
        };
        CreateCharacters(asCharacterData, sizeof(asCharacterData) / sizeof(asCharacterData[0]));
        break;
    }
    case 6: {
        SAcrossCharacterData asCharacterData[] = {
            { 0x35, 2, GetPerson(0xBA)->GetShortName() },
            { 0x31, 0, "\x92\xed\x8eq" },
            { 0x06, 1, GetPerson(0x06)->GetShortName() },
            { 0x24, 0, GetPerson(0x24)->GetShortName() }
        };
        CreateCharacters(asCharacterData, sizeof(asCharacterData) / sizeof(asCharacterData[0]));
        break;
    }
    default: {
        SAcrossCharacterData asCharacterData[] = {
            { 0x35, 0, GetPerson(0xBA)->GetShortName() },
            { 0x05, 0, GetPerson(0x05)->GetShortName() },
            { 0x20, 1, GetPerson(0x20)->GetShortName() },
            { 0x21, 1, GetPerson(0x21)->GetShortName() },
            { 0x22, 1, GetPerson(0x22)->GetShortName() },
            { 0x23, 0, GetPerson(0x23)->GetShortName() }
        };
        CreateCharacters(asCharacterData, sizeof(asCharacterData) / sizeof(asCharacterData[0]));
        break;
    }
    }

    CStandardGraphicalButton* pBtnRetry = new CStandardGraphicalButton();
    RECT rc = ScaleRect(MakeRectSize(m_aPos[2], m_aSize[2]), TRUE);
    pBtnRetry->Create(0x191, rc, 0x14, this, "InfoBox.dk4", 0x20, "\x82\xe2\x82\xe8\x82\xc8\x82\xa8\x82\xb5", TRUE, NULL, FALSE);
    pBtnRetry->Open();

    CStandardGraphicalButton* pBtnGiveUp = new CStandardGraphicalButton();
    rc = ScaleRect(MakeRectSize(m_aPos[3], m_aSize[3]), TRUE);
    pBtnGiveUp->Create(0x191, rc, 0x15, this, "InfoBox.dk4", 0x20, "\x82\xa0\x82\xab\x82\xe7\x82\xdf\x82\xe9", TRUE, NULL, FALSE);
    pBtnGiveUp->Open();

    CStandardGraphicalButton* pBtnGo = new CStandardGraphicalButton();
    rc = ScaleRect(MakeRectSize(m_aPos[4], m_aSize[4]), TRUE);
    pBtnGo->Create(0x191, rc, 0x16, this, "InfoBox.dk4", 0x11, "\x82""f\x82n", TRUE, NULL, FALSE);

    return TRUE;
}

// FUNCTION: DK4HD 0x14002e310
void CAcrossGameView::CreateCharacters(const SAcrossCharacterData* pData, int nCount) {
    CAcrossGameCharacterPushButton* pBtn;
    for (int i = 0; i < nCount; i++, pData++) {
        pBtn = new CAcrossGameCharacterPushButton();
        pBtn->Create(*pData, i, this);
        pBtn->Open();
    }
}

// FUNCTION: DK4HD 0x14002e510
void CAcrossGameView::Release() {
    DestroyChildren();
    if (m_pShip) {
        m_pShip->Release();
        m_pShip->Detach();
        delete m_pShip;
        m_pShip = NULL;
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x14002e6a0
void CAcrossGameView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pParam;
    switch (nId) {
    case 0x14:
        Reset();
        break;
    case 0x15:
        EndModal(0, TRUE);
        break;
    case 0x16: {
        m_nWaitAfterSail = 50;
        m_nTurnCount++;
        CAcrossGameCharacterPushButton* pBtn;
        for (int i = 0; (pBtn = dynamic_cast<CAcrossGameCharacterPushButton*>(GetChild(i))) != NULL; i++) {
            if (pBtn->IsOnShip()) {
                pBtn->Sail();
            }
            pBtn->Close();
        }
        m_pShip->Sail();
        CView* pGo = GetChild(0x16);
        CView* pRetry = GetChild(0x14);
        if (pRetry && IsFocusChild(pGo)) {
            ChangeFocus(pRetry, TRUE);
        }
        CStandardGraphicalButton* pGoBtn = dynamic_cast<CStandardGraphicalButton*>(pGo);
        if (pGoBtn) {
            pGoBtn->Close();
        }
        break;
    }
    default: {
        CAcrossGameCharacterPushButton* pBtn = dynamic_cast<CAcrossGameCharacterPushButton*>(pSender);
        if (pBtn) {
            int nRemovedSeat = pBtn->ToggleBoard(m_pShip->GetRiderCountPtr());
            int nType = pBtn->GetType();
            for (int i = 0; (pBtn = dynamic_cast<CAcrossGameCharacterPushButton*>(GetChild(i))) != NULL; i++) {
                if (nRemovedSeat != -1 && pBtn->GetSeat() >= nRemovedSeat) {
                    pBtn->ShiftSeat();
                }
                switch (*m_pShip->GetRiderCountPtr()) {
                case 2:
                    if (m_pShip->GetSide() == pBtn->GetSide() && !pBtn->IsOnShip()) {
                        pBtn->Close();
                    }
                    break;
                case 0:
                    if (m_pShip->GetSide() == pBtn->GetSide() && !pBtn->IsOnShip()) {
                        pBtn->Open();
                    }
                    break;
                default:
                    if (m_pShip->GetSide() == pBtn->GetSide() && !pBtn->IsOnShip()) {
                        if (g_Dk4Game.GetScenario() == 4) {
                            if (nType == 2 && pBtn->GetType() == 2) {
                                pBtn->Open();
                            } else {
                                pBtn->Close();
                            }
                        } else {
                            pBtn->Open();
                        }
                    }
                    break;
                }
            }
        }
        m_nWaitAfterBoard = 9;
        CView* pGo = GetChild(0x16);
        CView* pRetry = GetChild(0x14);
        if (pRetry && IsFocusChild(pGo)) {
            ChangeFocus(pRetry, TRUE);
        }
        CStandardGraphicalButton* pGoBtn = dynamic_cast<CStandardGraphicalButton*>(pGo);
        if (pGoBtn) {
            pGoBtn->Close();
        }
        break;
    }
    }
}

// FUNCTION: DK4HD 0x14002f450
void CAcrossGameView::Update() {
    if (m_nWaitAfterSail >= 0 && m_nWaitAfterSail-- == 0) {
        if (IsCleared()) {
            EndModal(1, TRUE);
        } else if (IsFailed()) {
            ShowPersonMessageId(GetPerson(0xBA), 0xDAB);
            Reset();
        } else {
            CAcrossGameCharacterPushButton* pBtn;
            for (int i = 0; (pBtn = dynamic_cast<CAcrossGameCharacterPushButton*>(GetChild(i))) != NULL; i++) {
                if (m_pShip->GetSide() == pBtn->GetSide()) {
                    pBtn->Open();
                }
            }
        }
    }
    if (m_nWaitAfterBoard >= 0 && m_nWaitAfterBoard-- == 0) {
        if (CanSail()) {
            CStandardGraphicalButton* pBtn = dynamic_cast<CStandardGraphicalButton*>(GetChild(0x16));
            if (pBtn) {
                pBtn->Open();
            }
        }
    }
    CSprite::Update();
}

// FUNCTION: DK4HD 0x14002fff0
BOOL CAcrossGameView::IsFailed() {
    switch (g_Dk4Game.GetScenario()) {
    case 5:
    case 6: {
        int aiTypeNum[2][3];
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 3; j++) {
                aiTypeNum[i][j] = 0;
            }
        }
        CAcrossGameCharacterPushButton* pBtn;
        for (int i = 0; (pBtn = dynamic_cast<CAcrossGameCharacterPushButton*>(GetChild(i))) != NULL; i++) {
            aiTypeNum[pBtn->GetSide()][pBtn->GetType()]++;
        }
        if (g_Dk4Game.GetScenario() == 6) {
            if ((aiTypeNum[0][0] == 1 && aiTypeNum[0][1] == 1 && aiTypeNum[0][2] == 0) ||
                (aiTypeNum[1][0] == 1 && aiTypeNum[1][1] == 1 && aiTypeNum[1][2] == 0)) {
                return TRUE;
            }
        } else {
            if ((aiTypeNum[0][1] != 0 && aiTypeNum[0][1] < aiTypeNum[0][0]) ||
                (aiTypeNum[1][1] != 0 && aiTypeNum[1][1] < aiTypeNum[1][0])) {
                return TRUE;
            }
        }
        break;
    }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400305f0
BOOL CAcrossGameView::IsCleared() {
    CAcrossGameCharacterPushButton* pBtn;
    for (int i = 0; (pBtn = dynamic_cast<CAcrossGameCharacterPushButton*>(GetChild(i))) != NULL; i++) {
        if (!pBtn->GetSide()) {
            return FALSE;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140031470
void CAcrossGameView::Reset() {
    m_nWaitAfterSail = 0;
    m_nWaitAfterBoard = 0;
    m_nTurnCount = 0;
    CAcrossGameCharacterPushButton* pBtn;
    for (int i = 0; (pBtn = dynamic_cast<CAcrossGameCharacterPushButton*>(GetChild(i))) != NULL; i++) {
        pBtn->Reset();
        pBtn->Open();
    }
    m_pShip->Reset();
    CView* pGo = GetChild(0x16);
    CView* pRetry = GetChild(0x14);
    if (pRetry && IsFocusChild(pGo)) {
        ChangeFocus(pRetry, TRUE);
    }
    CStandardGraphicalButton* pGoBtn = dynamic_cast<CStandardGraphicalButton*>(pGo);
    if (pGoBtn) {
        pGoBtn->Close();
    }
}
