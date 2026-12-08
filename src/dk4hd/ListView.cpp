#include "Base/UiLayout.h"

// This translation unit contains two of the original object files.
namespace SecondaryUiLayout {
static const POINT baseInset = { 8, 8 };
static const POINT inset = ScalePoint(baseInset, TRUE);
static const int rowHeight = static_cast<int>(68.0f * (1.0f * g_Config.m_nScreenHeight / 1080.0f));
}
// GLOBAL: DK4HD 0x144299cc0
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "ListView.h"
#include "ViewManager.h"
#include "Base/Config.h"
#include "Base/InputManager.h"
#include "Base/DDrawManager.h"
#include "Base/MainWindow.h"
#include "Base/App.h"
#include <cstdlib>
#include <ctime>
#include <imm.h>
int AbsCrt(int nVal);  // 0x14005cf10 (Base/MainWindow.cpp)

// ============================================================================
// External helpers & globals
// ============================================================================

extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor); // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern POINT ScalePoint(POINT pt, BOOL bScale); // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);    // 0x14002f050

extern int DeckMinInt(int a, int b); // 0x140094060
#define MinInt DeckMinInt

class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
};
extern CSound g_Sound; // 0x14429f990

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};
class CDisplayManager;
extern CInputManager g_DInputManager;       // 0x1442968f0
extern CDisplayManager g_DisplayManager;     // 0x1442967d0
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0
extern CConfig g_Config;                     // 0x144296780

#define g_DDrawManager (*reinterpret_cast<CDDrawManager*>(&g_DisplayManager))
#define g_RingStrBuf g_RingStringBuffer
#define g_nScreenWidth (g_Config.m_nScreenWidth)
#define g_nScreenHeight (g_Config.m_nScreenHeight)

extern const char* ConvertFileName(const char* pszFileName); // 0x140047b30
extern BOOL ConfirmQuitGame(HWND hWnd);                      // 0x140115a30

class CObject {
public:
    virtual int GetObjectType() const = 0;  // +0x00
    virtual int GetObjectID() const = 0;    // +0x08
    virtual const char* GetName() const = 0;// +0x10
};

extern CObject* GetObjectByID(int nObjectKey); // 0x1400bbfd0
#define GetObjectByKey(k) (GetObjectByID(k))

// ============================================================================
// Geometry / World / Location / Math types for sub-blocks 2 & 4
// ============================================================================

enum EForce;
enum EForceRelation;
enum ESeaArea;
enum ESpecialProduct;
enum ETradingItem;

struct SPoint2D {
    int x;
    int y;
};

class CLocator {
public:
    virtual SPoint2D GetPos() const;          // slot 0 (vtable 0x14055b130)
    virtual SPoint2D GetHarbourPos() const;   // slot 1
    virtual SPoint2D GetLocatePos() const;    // slot 2
    virtual int GetLocatorObject() const;     // slot 3
};

class CTown : public CObject, public CLocator {
public:
    ESeaArea GetSeaArea() const;                             // 0x140261390
    int GetPlayerShare() const;                              // 0x140261090
    ESpecialProduct FindSpecialProduct(ETradingItem eItem) const; // 0x140261d80
    int GetSpecialProductRank(ESpecialProduct eSlot) const;  // 0x140261c60
};

class CFleet : public CObject, public CLocator {
public:
    int GetLoadList(void* pasShipLoad);                 // 0x1400f2450 (Fleet.cpp)
};

struct SItemOwner {
    virtual ~SItemOwner(); // 0x1401271b0
    int m_eType;  // +0x08
    int m_nID;    // +0x0C
};

class CItem : public CObject, public CLocator {
public:
    int IsFlag3() const;         // 0x1401283b0
    int CanDiscover() const;     // 0x140127260
    int IsDiscovered() const;    // 0x1401282d0
    ESeaArea GetSeaArea() const; // 0x1401280f0
    int GetKind() const;         // 0x140127bc0
    SItemOwner GetOwner() const; // 0x140127d80
};

class CMobileShip : public CObject, public CLocator {
public:
};

class CForce {
public:
    int IsKnown() const;                             // 0x14010ae50
    EForceRelation GetRelation(EForce eForce) const; // 0x14010a440
};

class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

class CForceElement {
public:
    int GetSeaAreaForces(EForce* aeOut, ESeaArea eSeaArea) const; // 0x14010b0d0
};

template <typename T>
struct TByteEnum {
    uint8_t m_byValue;
    T Get() const;
};

template <typename T>
struct TByteEnumC : TByteEnum<T> { T Get() const; };

class CTradingItemElement {
public:
    uint8_t m_pad00[0x1A48];
    TByteEnumC<int> m_ePresentItem; // +0x1A48

    int GetBoomItem() const; // 0x140141790
};

struct SShipLoad {
    int m_nUnk00;
    int m_nUnk04;

    int GetTradingItem() const; // 0x1400f5010 (Fleet.cpp)
    int GetRank()  const;       // 0x1400f4f80 (Fleet.cpp)
};
static_assert(sizeof(SShipLoad) == 8, "SShipLoad size");

class CDk4Game {
public:
    int GetCurSceneType() const; // 0x140093ea0
};

struct SJunction;
extern CTown* GetTownByID(int eTown);                     // 0x1400a8330
extern CFleet* GetFleet(int eFleet);                      // 0x1400bbb60
extern CItem* GetItem(int eItem);                         // 0x14006fe40
extern CMobileShip* GetMobileShip(int eMobileShip);       // 0x1400bbc40
extern SJunction* GetJunction(int eJunction);             // 0x1401381d0
extern CForce* GetForce(int eForce);                      // 0x14008c7a0
extern CFleetElement* GetFleetElement();                  // 0x1402a7c30
extern CForceElement* GetForceElement();                  // 0x1402a7c90
extern CTradingItemElement* GetTradingItemElement();      // 0x1402a8c90
extern CTown* GetCurrentTown();                           // 0x14026dc80
extern int GetPlayerForceIdHelper();                      // 0x1400c6090
extern CDk4Game* GetDk4Game();                            // 0x140112350
extern void ShowPostMessageTable(int nPost, const int* panMsgTable, ...); // 0x140147a10
extern int SelectForce(const int* paForces, int nCount, int nPriority);   // 0x14021c1e0

#define GetTown GetTownByID
#define GetPlayerForceId GetPlayerForceIdHelper
#define SelectForceDialog SelectForce

class CAngle {
public:
    CAngle(int nAngle); // 0x140078660
    void Set(int nAngle); // 0x1400786e0
    int Get() const; // 0x1400b2b70

    int Cos256() const; // 0x1401409c0
    int Sin256() const; // 0x140140c90

    uint8_t m_byAngle;
};
static_assert(sizeof(CAngle) == 1, "CAngle size");

static const RECT RECT_ZERO = { 0, 0, 0, 0 };

// Forward declarations for local helpers
void DrawObjectListItemDefault(CObject* pObj, CSurfaceTextArea* pWriter, CSurface* pSurf,
                               const RECT& rcLine, BOOL bFocus, BOOL bSelect); // 0x14013f4d0
unsigned int IntSqrtScaled(unsigned int nVal, unsigned int nScale);            // 0x140140e10
int VecLengthSq(const SPoint2D& vec);                                          // 0x140140390
CAngle VectorToAngleExact(const SPoint2D& vec);                                // 0x140140630

// ============================================================================
// Sub-block 1: ListView / ListBox / SelectObjectView UI classes
// ============================================================================

// FUNCTION: DK4HD 0x140138360
CListBox::CListBox() {
    m_nFocusIndex = -1;
    m_nSelectedIndex = -1;
}

// FUNCTION: DK4HD 0x140138920
CListView::CListView() {
    m_rcFirstLine = RECT_ZERO;
    m_nLineHeight = 1;
    m_nLineCount = 1;
    m_nSelectLine = -1;
    m_nOverLine = -1;
}

// FUNCTION: DK4HD 0x140138a30
CObjectListBox::CObjectListBox() {
    m_panObjectKey = NULL;
    m_pDrawer = NULL;
}

// FUNCTION: DK4HD 0x140138c80
CSelectObjectView::CSelectObjectView() {
}

// FUNCTION: DK4HD 0x1401390e0
CSurfaceSpriteListView::CSurfaceSpriteListView() {
}

// FUNCTION: DK4HD 0x140139280
CListBox::~CListBox() {
}

// FUNCTION: DK4HD 0x140139430
CListView::~CListView() {
}

// FUNCTION: DK4HD 0x1401394d0
CObjectListBox::~CObjectListBox() {
}

// FUNCTION: DK4HD 0x140139640
CSelectObjectView::~CSelectObjectView() {
}

// FUNCTION: DK4HD 0x140139790
CSurfaceSpriteListView::~CSurfaceSpriteListView() {
}

// FUNCTION: DK4HD 0x140139910
RECT operator+(const RECT& rc, const POINT& pt) {
    RECT rect;
    rect.left = rc.left + pt.x;
    rect.top = rc.top + pt.y;
    rect.right = rc.right + pt.x;
    rect.bottom = rc.bottom + pt.y;
    return rect;
}

// FUNCTION: DK4HD 0x14013a080
void CSurfaceSpriteListView::ClearSurface() {
    CSurface_FillRectColor(this, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(this, &POS_ZERO, -1);
}

// FUNCTION: DK4HD 0x14013a0e0
BOOL CListBox::Create(int nLineHeight, int nScrollWidth, int nTotal, int nPos,
                      int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    SIZE size = GetRectSize(rc);
    RECT rcLine;
    rcLine.left = 0;
    rcLine.top = 0;
    rcLine.right = GetRectWidth(rc) - nScrollWidth;
    rcLine.bottom = nLineHeight;
    int nLines = GetRectHeight(rc) / nLineHeight;
    int nPage = (nLineHeight > 0) ? nLines : 1;
    BOOL bResult = CSurfaceSpriteListView::Create(nPriority, rc, nId, pParent, rcLine, nLineHeight, nPage);
    if (bResult) {
        bResult = FALSE;
        m_pScrollBar = new CScrollBarView();
        RECT rcScrollBar;
        rcScrollBar.left = size.cx - nScrollWidth;
        rcScrollBar.top = 0;
        rcScrollBar.right = size.cx;
        rcScrollBar.bottom = size.cy;
        bResult = m_pScrollBar->Create(0, nTotal, nPage, nPos, nPriority + 1, rcScrollBar, 0, this);
        m_pScrollBar->Open();
    }
    if (bResult) {
        m_nFocusIndex = nPos - GetPos();
        Redraw();
    }
    return bResult;
}

// FUNCTION: DK4HD 0x14013a520
BOOL CListBox::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                      const RECT& rcLine, int nLineHeight, int nPage, int nTotal,
                      int nPos, CScrollBarView* pScrollBar) {
    m_pScrollBar = pScrollBar;
    SIZE size = GetRectSize(rc);
    BOOL bResult = CSurfaceSpriteListView::Create(nPriority, rc, nId, pParent, rcLine, nLineHeight, nPage);
    if (bResult) {
        m_nFocusIndex = 0;
        if (!m_pScrollBar) {
            bResult = FALSE;
            m_pScrollBar = new CScrollBarView();
            RECT rcScrollBar;
            rcScrollBar.left = size.cx - 16;
            rcScrollBar.top = 0;
            rcScrollBar.right = size.cx;
            rcScrollBar.bottom = size.cy;
            bResult = m_pScrollBar->Create(0, nTotal, nPage, nPos, nPriority + 1, rcScrollBar, 0, this);
            m_pScrollBar->Open();
            if (bResult) {
                m_nFocusIndex = nPos - GetPos();
                Redraw();
            }
        }
    }
    return bResult;
}

// FUNCTION: DK4HD 0x14013a8e0
BOOL CObjectListBox::Create(const int* panObjectKey, COLBDrawLine* pDrawer,
                            const RECT& rcLine, int nLineHeight, int nPage, int nTotal,
                            int nPos, int nPriority, const RECT& rc, intptr_t nId,
                            CView* pParent, CScrollBarView* pScrollBar) {
    m_panObjectKey = panObjectKey;
    m_pDrawer = pDrawer;
    return CListBox::Create(nPriority, rc, nId, pParent, rcLine, nLineHeight, nPage, nTotal, nPos, pScrollBar);
}

// FUNCTION: DK4HD 0x14013a9e0
BOOL CSelectObjectView::Create(const int* panObjectKey, int nCount, COLBDrawLine* pDrawer,
                               int nPos, const POINT* pPos, int nPriority, BOOL bCancel) {
    int nPage = MinInt(nCount, 5);
    POINT sizeWindow = ScalePoint(m_aptSize[0], TRUE);
    POINT pos = ScalePoint(m_aptPos[0], TRUE);
    if (pPos) {
        pos = *pPos;
    }
    BOOL bRet = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, sizeWindow), -1, NULL);
    if (bRet) {
        LoadG1TEx("InfoBox2.dk4", 29, NULL, NULL, 0, 0);
        POINT size = ScalePoint(m_aptSize[2], TRUE);
        for (int i = 0; i < nPage; i++) {
            pos = ScalePoint(m_aptPos[i + 2] - m_aptPos[0], TRUE);
            RECT rcDst = MakeRectSize(pos, size);
            LoadG1TEx("InfoBox.dk4", 65, &rcDst, NULL, 0, 0);
        }
        m_pScrollBar = new CListBoxScrollView;
        RECT rcLine = ScaleRect(MakeRectSize(m_aptPos[2] - m_aptPos[0], m_aptSize[2]), TRUE);
        POINT distLine = ScalePoint(m_aptPos[3] - m_aptPos[2], TRUE);
        CObjectListBox* pListBox = new CObjectListBox();
        RECT rcArea = ScaleRect(MakeRectSize(POS_ZERO, m_aptSize[0]), TRUE);
        pListBox->Create(panObjectKey, pDrawer, rcLine, distLine.y, nPage, nCount, nPos, nPriority, rcArea, 0, this, m_pScrollBar);
        pListBox->Open();
        POINT posScroll = ScalePoint(m_aptPos[7] - m_aptPos[0], TRUE);
        POINT sizeScroll = ScalePoint(m_aptSize[7], TRUE);
        m_pScrollBar->Create(0, nCount, nPage, 0, nPriority, MakeRectSize(posScroll, sizeScroll), 0, pListBox);
        m_pScrollBar->Open();
        pListBox->Redraw();
        if (bCancel) {
            CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
            RECT rcCloseButton = ScaleRect(MakeRectSize(m_aptPos[1] - m_aptPos[0], m_aptSize[1]), TRUE);
            pBtn->Create(nPriority, rcCloseButton, 1, this, "InfoBox.dk4", 17, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, 0);
            pBtn->Open();
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14013b7d0
BOOL CSurfaceSpriteListView::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                                    const RECT& rcLine, int nLineHeight, int nLineCount) {
    SetLineParam(rcLine, nLineHeight, nLineCount);
    return CSurfaceSpriteView::Create(nPriority, rc, nId, pParent);
}

// FUNCTION: DK4HD 0x14013b8c0
void CListBox::Release() {
    if (m_pScrollBar) {
        m_pScrollBar->Close();
        m_pScrollBar->Release();
        delete m_pScrollBar;
        m_pScrollBar = NULL;
    }
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x14013ba40
void CSelectObjectView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
    WaitInputRelease();
}

// FUNCTION: DK4HD 0x14013bad0
int CSelectObjectView::Exec() {
    Open();
    Modal(-1);
    Close();
    return (GetModalResult() == 0) ? GetSelectedIndex() : -1;
}

// FUNCTION: DK4HD 0x14013bbf0
void CListBox::DrawItem(int nIndex, CSurfaceTextArea* pWriter, CSurface* pSurf,
                        const RECT& rcLine, BOOL bFocus, BOOL bSelect) {
    (void)nIndex;
    (void)pWriter;
    (void)pSurf;
    (void)rcLine;
    (void)bFocus;
    (void)bSelect;
}

// FUNCTION: DK4HD 0x14013bc10
void CObjectListBox::DrawItem(int nIndex, CSurfaceTextArea* pWriter, CSurface* pSurf,
                              const RECT& rcLine, BOOL bFocus, BOOL bSelect) {
    CObject* pObj = GetObject(nIndex);
    if (pObj) {
        if (m_pDrawer) {
            m_pDrawer->Draw(pObj, pWriter, pSurf, rcLine, bFocus, bSelect);
        } else {
            DrawObjectListItemDefault(pObj, pWriter, pSurf, rcLine, bFocus, bSelect);
        }
    }
}

// FUNCTION: DK4HD 0x14013bd30
void CListBox::DrawLines(int nStart, int nCount) {
    CSurfaceTextArea cWriter(this);
    GetFocusMarker()->Release();
    if (IsMouseOver() && m_nOverLine != -1) {
        RECT rcLine = GetLineRect(m_nOverLine);
        CRect rcRender = GetDestRect();
        rcLine.left += rcRender.left;
        rcLine.right += rcRender.left;
        rcLine.top += rcRender.top;
        rcLine.bottom += rcRender.top;
        GetOverMarker()->ShowType(rcLine, 5, NULL, 601);
    }
    for (int i = 0; i < nCount; i++) {
        int nIndex = nStart + i;
        BOOL bFocus = (GetFocusIndex() == nIndex);
        BOOL bSelect = (GetSelectLine() == i);
        if (bFocus || bSelect) {
            continue;
        }
        RECT rcLine = GetLineRect(i);
        cWriter.SetRect(rcLine);
        DrawItem(nIndex, &cWriter, this, rcLine, FALSE, FALSE);
    }
    for (int i = 0; i < nCount; i++) {
        int nIndex = nStart + i;
        BOOL bFocus = (GetFocusIndex() == nIndex);
        BOOL bSelect = (GetSelectLine() == i);
        if (!bFocus && !bSelect) {
            continue;
        }
        RECT rcLine = GetLineRect(i);
        cWriter.SetRect(rcLine);
        DrawItem(nIndex, &cWriter, this, rcLine, bFocus, bSelect);
        CRect rcRender = GetDestRect();
        rcLine.left += rcRender.left;
        rcLine.right += rcRender.left;
        rcLine.top += rcRender.top;
        rcLine.bottom += rcRender.top;
        if (IsMouseOver()) {
            if (m_nOverLine == i) {
                GetFocusMarker()->ShowType(rcLine, 6, NULL, 601);
                GetOverMarker()->Release();
            } else {
                GetFocusMarker()->ShowType(rcLine, 4, NULL, 601);
            }
        } else {
            GetFocusMarker()->ShowType(rcLine, 4, NULL, 601);
        }
    }
}

// FUNCTION: DK4HD 0x14013c5c0
void CListBox::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
        Redraw();
        break;
    }
}

// FUNCTION: DK4HD 0x14013c670
DWORD CListBox::GetRepeatInterval(BOOL bRepeat) {
    return bRepeat ? 100 : 450;
}

// FUNCTION: DK4HD 0x14013c720
int CListBox::GetTotal() const {
    return m_pScrollBar->GetTotal();
}

// FUNCTION: DK4HD 0x14013d640
BOOL IsPointInRect(const POINT& pt, const RECT& rc) {
    return (rc.left <= pt.x && pt.x < rc.right && rc.top <= pt.y && pt.y < rc.bottom);
}

// FUNCTION: DK4HD 0x14013c7d0
int CListView::GetLineFromPos(const POINT& pos) {
    if (HitTest(pos) && IsPointInRect(pos, m_rcListArea)) {
        int nLine = (pos.y - (m_rcFirstLine.top - (m_nLineHeight - GetRectHeight(m_rcFirstLine)) / 2)) / m_nLineHeight;
        if (nLine >= 0 && nLine < GetLineCount()) {
            return nLine;
        }
    }
    return -1;
}

// FUNCTION: DK4HD 0x14013c8f0
int CListBox::GetLineFromIndex(int nIndex) const {
    int nPos = GetPos();
    if (nPos <= nIndex && nIndex < nPos + GetPage()) {
        return nIndex - nPos;
    }
    return -1;
}

// FUNCTION: DK4HD 0x14013c9a0
RECT CListBox::GetLineRect(int nLine) {
    RECT rc = CListView::GetLineRect(nLine);
    return rc;
}

// FUNCTION: DK4HD 0x14013ca70
RECT CListView::GetLineRect(int nLine) {
    POINT pos = GetRectTopLeft(m_rcFirstLine);
    pos.y += m_nLineHeight * nLine;
    RECT rc = MakeRectSize(pos, reinterpret_cast<const POINT&>(static_cast<const SIZE&>(GetRectSize(m_rcFirstLine))));
    return rc;
}

// FUNCTION: DK4HD 0x14013cc00
CObjectListBox* CSelectObjectView::GetListBox() {
    return dynamic_cast<CObjectListBox*>(GetChild(0));
}

// FUNCTION: DK4HD 0x14013cc90
int CSelectObjectView::GetSelectedIndex() {
    CObjectListBox* pListBox = GetListBox();
    if (pListBox) {
        return pListBox->GetSelectedIndex();
    }
    return -1;
}

// FUNCTION: DK4HD 0x14013ccf0
CObject* CObjectListBox::GetObject(int nIndex) {
    return GetObjectByKey(m_panObjectKey[nIndex]);
}

// FUNCTION: DK4HD 0x14013cd50
int CListBox::GetPage() const {
    return m_pScrollBar->GetPage();
}

// FUNCTION: DK4HD 0x14013cdc0
int CListBox::GetPos() const {
    return m_pScrollBar->CScrollBar::GetPos();
}

// FUNCTION: DK4HD 0x14013ceb0
void CListBoxScrollView::LoadSurfaces(const RECT& rcFrame) {
    POINT pos = ScalePoint(m_aptPos[1] - m_aptPos[2], TRUE);
    POINT size = ScalePoint(m_aptSize[1], TRUE);
    m_rcBar = MakeRectSize(pos, size);
    m_sizeArrow = *(const SIZE*)&POS_ZERO;
    m_nBoxCapHeight = 0;
    m_nBoxMidHeight = ScalePoint(m_aptSize[0], TRUE).y;
    m_apSurf[7] = new CSurface();
    m_apSurf[7]->LoadFromFile("FirstGrp.dk4", 40, 0, 0);
    m_pBackSprite->LoadG1TEx("FirstGrp.dk4", 39, &m_rcBar, NULL, 0, 0);
    SIZE sizeFrame = GetRectSize(rcFrame);
    int nCapHeight = ScalePoint(m_aptSize[3], TRUE).y;
    int nMidHeight = ScalePoint(m_aptSize[4], TRUE).y;
    if (nMidHeight <= sizeFrame.cy) {
        RECT rcUpper;
        rcUpper.left = 0;
        rcUpper.top = 0;
        rcUpper.right = sizeFrame.cx;
        rcUpper.bottom = nCapHeight;
        RECT rcLower;
        rcLower.left = 0;
        rcLower.top = sizeFrame.cy - nCapHeight;
        rcLower.right = sizeFrame.cx;
        rcLower.bottom = sizeFrame.cy;
        for (int y = nCapHeight; y < sizeFrame.cy - nCapHeight; y += nMidHeight) {
            RECT rc;
            rc.left = 0;
            rc.top = y;
            rc.right = sizeFrame.cx;
            rc.bottom = y + nMidHeight;
            m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 37, &rc, NULL, 0, 0);
        }
        m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 36, &rcUpper, NULL, 0, 0);
        m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 38, &rcLower, NULL, 0, 0);
    } else {
        m_pFrontSprite->LoadG1TEx("FirstGrp.dk4", 37, NULL, NULL, 0, 0);
    }
}

// FUNCTION: DK4HD 0x14013d750
BOOL CSelectObjectView::OnDirKey(const DWORD* pKey) {
    return MoveFocusByOrderKey(pKey);
}

// FUNCTION: DK4HD 0x14013d7d0
void CListBox::OnDecide(int nIndex) {
    if (nIndex >= 0 && nIndex < GetTotal()) {
        m_nSelectedIndex = nIndex;
        if (m_nFocusIndex != nIndex) {
            m_nFocusIndex = nIndex;
            Redraw();
        }
        g_Sound.PlaySe(15, 2, 1, 0.0f);
        EndModal(nIndex, TRUE);
        NotifyParent(GetId(), NULL);
    }
}

// FUNCTION: DK4HD 0x14013d980
BOOL CListBox::OnFocus(BOOL bFocus) {
    m_nSelectedIndex = bFocus ? -1 : m_nFocusIndex;
    m_nFocusIndex = bFocus ? 0 : -1;
    Redraw();
    return TRUE;
}

// FUNCTION: DK4HD 0x14013da80
BOOL CListBox::OnKey(const DWORD* pKey) {
    if (*pKey & 1) {
        if (m_nFocusIndex != -1) {
            OnDecide(m_nFocusIndex);
        }
    } else if (*pKey & 0xF0) {
        BOOL bOverCount = FALSE;
        int nKey = 4;
        if (*pKey & 0x10) {
            nKey = 4;
        } else if (*pKey & 0x40) {
            nKey = 6;
        } else if (*pKey & 0x80) {
            nKey = 7;
        } else if (*pKey & 0x20) {
            nKey = 5;
        }
        if (CheckKeyRepeat(nKey, &bOverCount)) {
            int nIndex = 0;
            if (m_nFocusIndex != -1) {
                nIndex = m_nFocusIndex;
                switch (nKey) {
                case 4:
                    nIndex--;
                    if (nIndex < 0) {
                        nIndex = GetTotal() - 1;
                    }
                    break;
                case 6:
                    nIndex++;
                    if (GetTotal() <= nIndex) {
                        nIndex = 0;
                    }
                    break;
                }
            }
            if (SetFocusIndex(nIndex)) {
                SetKeyRepeat(nKey, bOverCount);
            }
        }
    } else {
        ResetRepeatKey();
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14013ddb0
BOOL CListView::OnLButtonDown(const POINT& pos) {
    g_ViewManager.SetCapture(this);
    SetSelectLine(GetLineFromPos(pos));
    return TRUE;
}

// FUNCTION: DK4HD 0x14013def0
BOOL CListView::OnLButtonUp(const POINT& pos) {
    (void)pos;
    if (g_ViewManager.IsCaptureView(this)) {
        g_ViewManager.ReleaseCapture();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14013dfa0
void CListBox::OnFocusLine(BOOL bFocus, int nLine) {
    (void)bFocus;
    (void)nLine;
    Redraw();
}

// FUNCTION: DK4HD 0x14013dff0
void CListBox::OnSelectLine(int nLine) {
    OnDecide(nLine + GetPos());
}

// FUNCTION: DK4HD 0x14013e080
void CListView::OnSelectLine(int nLine) {
    NotifyParent(GetId(), &nLine);
}

// FUNCTION: DK4HD 0x14013e160
void CListView::OnLoseCapture() {
    if (m_nSelectLine != -1) {
        OnSelectLineChange(FALSE, m_nSelectLine);
        OnSelectLine(m_nSelectLine);
        SetSelectLine(-1);
    }
}

// FUNCTION: DK4HD 0x14013e240
void CListBox::OnSelectLineChange(BOOL bSelect, int nLine) {
    int nIndex = GetPos() + nLine;
    CSurfaceTextArea cWriter(this);
    RECT rcLine = GetLineRect(nLine);
    cWriter.SetRect(rcLine);
    m_nFocusIndex = nIndex;
    if (bSelect) {
        m_nSelectLine = nLine;
    }
    DrawItem(nIndex, &cWriter, this, rcLine, nIndex == GetFocusIndex(), bSelect);
    Redraw();
}

// FUNCTION: DK4HD 0x14013e4b0
void CListView::OnSelectLineChange(BOOL bSelect, int nLine) {
    (void)bSelect;
    (void)nLine;
}

// FUNCTION: DK4HD 0x14013e520
void CListView::OnMouseMove(const POINT& pos) {
    if (g_ViewManager.IsCaptureView(this)) {
        SetSelectLine(GetLineFromPos(pos));
    } else if (g_ViewManager.IsHoverView(this)) {
        SetOverLine(GetLineFromPos(pos));
    }
}

// FUNCTION: DK4HD 0x14013e6a0
void CListBox::OnOverLine(BOOL bOver, int nLine) {
    if (m_pScrollBar) {
        int nPos = GetPos();
        if (bOver) {
            if (IsFocus() && m_nFocusIndex == nPos + nLine) {
                GetOverMarker()->ShowType(GetLineRect(nLine) + GetScreenPos(), 6, NULL, 601);
                GetFocusMarker()->Release();
            } else {
                GetOverMarker()->ShowType(GetLineRect(nLine) + GetScreenPos(), 5, NULL, 601);
            }
        } else {
            GetOverMarker()->Release();
            if (IsFocus() && m_nFocusIndex == nPos + nLine) {
                GetFocusMarker()->ShowType(GetLineRect(nLine) + GetScreenPos(), 4, NULL, 601);
            }
        }
    } else {
        GetOverMarker()->Release();
    }
}

// FUNCTION: DK4HD 0x14013eb20
void CListView::OnOverLine(BOOL bOver, int nLine) {
    if (bOver) {
        GetOverMarker()->ShowType(GetLineRect(nLine) + GetScreenPos(), 1, NULL, 601);
    } else {
        GetOverMarker()->Release();
    }
}

// FUNCTION: DK4HD 0x14013ed00
void CListView::OnMouseOver(BOOL bOver) {
    if (bOver) {
        POINT posMouse = g_DInputManager.GetMousePos();
        SetOverLine(GetLineFromPos(posMouse - GetScreenPos()));
    } else {
        SetOverLine(-1);
    }
}

// FUNCTION: DK4HD 0x14013ee30
void CListBox::Redraw() {
    ClearSurface();
    int nPos = GetPos();
    int nPage = GetPage();
    DrawLines(nPos, MinInt(nPage, GetTotal() - nPos));
    Invalidate();
}

// FUNCTION: DK4HD 0x14013ef40
void CSelectObjectView::Redraw() {
    CObjectListBox* pListBox = GetListBox();
    if (pListBox) {
        pListBox->Redraw();
    }
}

// FUNCTION: DK4HD 0x14013efc0
int SelectObjectFromList(const int* panObjectKey, int nCount,
                         COLBDrawLine* pDrawer, int nPos,
                         const POINT* pPos, int nPriority) {
    CSelectObjectView cSelectView;
    cSelectView.Create(panObjectKey, nCount, pDrawer, nPos, pPos, nPriority, TRUE);
    int nRes = cSelectView.Exec();
    cSelectView.Release();
    return nRes;
}

// FUNCTION: DK4HD 0x14013f120
BOOL CListBox::SetFocusIndex(int nIndex) {
    if (m_nFocusIndex != nIndex) {
        int nOldLine = GetLineFromIndex(m_nFocusIndex);
        int nNewLine = GetLineFromIndex(nIndex);
        if (nNewLine == -1) {
            if (nIndex < GetPos()) {
                m_pScrollBar->SetPos(nIndex);
            } else {
                m_pScrollBar->SetPos(nIndex - GetPage() + 1);
            }
        }
        nNewLine = GetLineFromIndex(nIndex);
        if (nNewLine != nOldLine) {
            if (nOldLine != -1) {
                OnFocusLine(FALSE, nOldLine);
            }
            if (nNewLine != -1) {
                OnFocusLine(TRUE, nNewLine);
            }
        }
        m_nFocusIndex = nIndex;
        Redraw();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14013f2b0
BOOL CListView::SetSelectLine(int nLine) {
    if (m_nSelectLine != nLine) {
        if (m_nSelectLine != -1) {
            OnSelectLineChange(FALSE, m_nSelectLine);
        }
        if (nLine != -1) {
            OnSelectLineChange(TRUE, nLine);
        }
        m_nSelectLine = nLine;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14013f370
void CListView::SetLineParam(RECT rcFirst, int nHeight, int nCount) {
    m_rcFirstLine = rcFirst;
    m_nLineHeight = nHeight;
    m_nLineCount = nCount;
    m_rcListArea = m_rcFirstLine;
    m_rcListArea.bottom += m_nLineHeight * m_nLineCount;
}

// FUNCTION: DK4HD 0x14013f410
BOOL CListView::SetOverLine(int nLine) {
    if (m_nOverLine != nLine) {
        if (m_nOverLine != -1) {
            OnOverLine(FALSE, m_nOverLine);
        }
        if (nLine != -1) {
            OnOverLine(TRUE, nLine);
        }
        m_nOverLine = nLine;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14013f4d0
void DrawObjectListItemDefault(CObject* pObj, CSurfaceTextArea* pWriter, CSurface* pSurf,
                               const RECT& rcLine, BOOL bFocus, BOOL bSelect) {
    if (bSelect) {
        pSurf->LoadG1TEx("InfoBox.dk4", 67, &rcLine, NULL, 0, 0);
    } else if (bFocus) {
        pSurf->LoadG1TEx("InfoBox.dk4", 66, &rcLine, NULL, 0, 0);
    } else {
        pSurf->LoadG1TEx("InfoBox.dk4", 65, &rcLine, NULL, 0, 0);
    }
    pWriter->SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 16, 32 }, TRUE))));
    pWriter->DrawTextCenter(pObj->GetName(), FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
}

// ============================================================================
// Sub-block 2: Location & Math helpers
// ============================================================================

// FUNCTION: DK4HD 0x14013f6a0
void AddCrustPos(SPoint2D* pPos, const SPoint2D& rDelta) {
    pPos->x += rDelta.x;
    pPos->y += rDelta.y;
    if (pPos->x >= 40000) {
        pPos->x -= 40000;
    } else if (pPos->x < 0) {
        pPos->x += 40000;
    }
}

// FUNCTION: DK4HD 0x14013f740
void AddWorldPos(SPoint2D* pPos, const SPoint2D& rDelta) {
    pPos->x += rDelta.x;
    pPos->y += rDelta.y;
    if (pPos->x >= 5120000) {
        pPos->x -= 5120000;
    } else if (pPos->x < 0) {
        pPos->x += 5120000;
    }
}

// FUNCTION: DK4HD 0x14013f7e0
SPoint2D WrapCrustPos(const SPoint2D& rPos) {
    SPoint2D posCrust;
    posCrust.x = rPos.x;
    posCrust.y = rPos.y;
    if (rPos.x < 0) {
        posCrust.x = rPos.x + 40000;
    } else if (rPos.x >= 40000) {
        posCrust.x = rPos.x - 40000;
    }
    if (rPos.y < 0) {
        posCrust.y = rPos.y + 20000;
    } else if (rPos.y >= 20000) {
        posCrust.y = rPos.y - 20000;
    }
    return posCrust;
}

// FUNCTION: DK4HD 0x14013f8e0
SPoint2D GetCrustAbsDelta(const SPoint2D& rPosA, const SPoint2D& rPosB) {
    int dx = Abs(rPosB.x - rPosA.x);
    if (dx > 20000) {
        dx = 40000 - dx;
    }
    int dy = Abs(rPosB.y - rPosA.y);
    SPoint2D pt;
    pt.x = dx;
    pt.y = dy;
    return pt;
}

// FUNCTION: DK4HD 0x14013f9b0
int GetDistanceRank(const SPoint2D& rPosA, const SPoint2D& rPosB, int* pnDistOut) {
    SPoint2D delta = GetCrustAbsDelta(rPosA, rPosB);
    if (pnDistOut) {
        *pnDistOut = IntSqrtScaled(delta.x * delta.x + delta.y * delta.y, 1);
    }
    if (delta.x < 96 && delta.y < 96) {
        return 0;
    } else if (delta.x < 192 && delta.y < 128) {
        return 1;
    } else if (delta.x < 192 && delta.y < 192) {
        return 2;
    } else {
        return 3;
    }
}

// FUNCTION: DK4HD 0x14013fad0
int GetLocatorDistanceRank(const CLocator* pLocA, const CLocator* pLocB, int* pnDistOut) {
    return GetDistanceRank(pLocA->GetLocatePos(), pLocB->GetLocatePos(), pnDistOut);
}

// FUNCTION: DK4HD 0x14013fb70
int MakeLocatorKey(int nType, int nId) {
    switch (nType) {
    case 0:
        if (nId < 0 || nId >= 97) {
            return -1;
        }
        break;
    case 1:
        if (nId < 0 || nId >= 69) {
            return -1;
        }
        break;
    case 2:
        if (nId < 0 || nId >= 231) {
            return -1;
        }
        break;
    case 3:
        if (nId < 0 || nId >= 20) {
            return -1;
        }
        break;
    case 4:
        if (nId < 0 || nId >= 164) {
            return -1;
        }
        break;
    }
    return (nType << 24) | nId;
}

// FUNCTION: DK4HD 0x14013fc80
static int GetLocatorKeyId(int nKey) {
    return nKey & 0xFFFFFF;
}

// FUNCTION: DK4HD 0x14013fca0
static int GetLocatorKeyType(int nKey) {
    return (unsigned int)nKey >> 24;
}

// FUNCTION: DK4HD 0x14013fcc0
CLocator* GetLocatorByKey(int nKey) {
    switch (GetLocatorKeyType(nKey)) {
    case 0:
        return GetTown(GetLocatorKeyId(nKey));
    case 1:
        return GetFleet(GetLocatorKeyId(nKey));
    case 2:
        return GetItem(GetLocatorKeyId(nKey));
    case 3:
        return GetMobileShip(GetLocatorKeyId(nKey));
    case 4:
        return reinterpret_cast<CLocator*>(GetJunction(GetLocatorKeyId(nKey)));
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14013feb0
void CrustPosToLatLon(const SPoint2D& rPos, int* pnLon, int* pnLat) {
    int x = rPos.x;
    int y = rPos.y;
    int nLat;
    if (y < 10000) {
        nLat = (10000 - y) * 9 / 1000;
    } else {
        nLat = (y - 10000) * 9 / 1000;
    }
    *pnLat = nLat;
    if (y < 10000) {
        *pnLat = -*pnLat;
    }
    int nLon;
    if (x < 20000) {
        nLon = (20000 - x) * 18 / 2000;
    } else {
        nLon = (x - 20000) * 18 / 2000;
    }
    *pnLon = nLon;
    if (x < 20000) {
        *pnLon = -*pnLon;
    }
}

// FUNCTION: DK4HD 0x140140000
const char* FormatLatLonString(const SPoint2D& rPos) {
    int nLongitude = 0;
    int nLatitude = 0;
    CrustPosToLatLon(rPos, &nLongitude, &nLatitude);
    const char* pszOut = g_RingStrBuf.Format(
        "%s\x88\xdc %3d\xdf %s\x8co %3d\xdf ",
        (nLatitude > 0) ? "\x93\xec" : "\x96k",
        Abs(nLatitude),
        (nLongitude > 0) ? "\x93\x8c" : "\x90\xbc",
        Abs(nLongitude));
    return pszOut;
}

// FUNCTION: DK4HD 0x140140140
SPoint2D GetWorldDelta(const SPoint2D& rPosA, const SPoint2D& rPosB) {
    SPoint2D vector;
    vector.x = rPosB.x - rPosA.x;
    vector.y = rPosB.y - rPosA.y;
    if (vector.x < -2560000) {
        vector.x += 5120000;
    }
    if (vector.x > 2560000) {
        vector.x -= 5120000;
    }
    return vector;
}

// FUNCTION: DK4HD 0x140140210
SPoint2D AngleToVectorWorld(const CAngle& rAngle, int nLen) {
    SPoint2D vector;
    vector.x = rAngle.Sin256() * nLen / 256;
    vector.y = -rAngle.Cos256() * nLen / 256;
    return vector;
}

// FUNCTION: DK4HD 0x1401402c0
static CFleet* GetPlayerFleetLoc() {
    return reinterpret_cast<CFleet*>(GetFleetElement()->GetPlayerFleetRaw());
}

// FUNCTION: DK4HD 0x140140300
int VecWorldLengthSq(const SPoint2D& rVec) {
    SPoint2D vec;
    vec.x = rVec.x / 128;
    vec.y = rVec.y / 128;
    return VecLengthSq(vec);
}

// FUNCTION: DK4HD 0x140140390
int VecLengthSq(const SPoint2D& vec) {
    return vec.x * vec.x + vec.y * vec.y;
}

// FUNCTION: DK4HD 0x1401403d0
SPoint2D GetCrustDelta(const SPoint2D& rPosA, const SPoint2D& rPosB) {
    SPoint2D vector;
    vector.x = rPosB.x - rPosA.x;
    vector.y = rPosB.y - rPosA.y;
    if (vector.x < -20000) {
        vector.x += 40000;
    }
    if (vector.x > 20000) {
        vector.x -= 40000;
    }
    return vector;
}

// FUNCTION: DK4HD 0x1401404a0
SPoint2D AngleToVectorCrust(const CAngle& rAngle, int nLen) {
    SPoint2D vector;
    vector.x = rAngle.Sin256() * nLen / 256;
    vector.y = -rAngle.Cos256() * nLen / 256;
    return vector;
}

// FUNCTION: DK4HD 0x140140550
CAngle VectorToAngle(const SPoint2D& rVec) {
    SPoint2D vector;
    vector.x = rVec.x;
    vector.y = rVec.y;
    if (vector.x < -20000 || vector.x > 20000 || vector.y < -20000 || vector.y > 20000) {
        vector.x /= 128;
        vector.y /= 128;
    }
    return VectorToAngleExact(vector);
}

// FUNCTION: DK4HD 0x140140630
CAngle VectorToAngleExact(const SPoint2D& vec) {
    CAngle cAngle(0);
    if (vec.x == 0) {
        if (vec.y <= 0) {
            cAngle.Set(0);
        } else {
            cAngle.Set(128);
        }
    } else {
        int nLen = IntSqrtScaled(VecLengthSq(vec), 1);
        int nTarget = (-vec.y * 256 + nLen / 2) / nLen;
        int nLo = 128;
        int nHi = (vec.x > 0) ? 0 : 256;
        while (nLo != nHi) {
            cAngle.Set((nLo + nHi) / 2);
            int nCos = cAngle.Cos256();
            if (cAngle.Get() == nLo || cAngle.Get() == nHi) {
                CAngle cTempAngle((cAngle.Get() != nLo) ? nLo : nHi);
                int nCosTemp = cAngle.Cos256();
                if (AbsCrt(nCosTemp - nTarget) < AbsCrt(nCos - nTarget)) {
                    cAngle = cTempAngle;
                }
                break;
            }
            if (nCos == nTarget) {
                break;
            } else if (nCos > nTarget) {
                nHi = cAngle.Get();
            } else {
                nLo = cAngle.Get();
            }
        }
    }
    return cAngle;
}

// FUNCTION: DK4HD 0x1401408f0
BOOL IsLocatorNearPlayer(const CLocator* pLoc) {
    if (GetDk4Game()->GetCurSceneType() == 0) {
        if (GetDistanceRank(GetPlayerFleetLoc()->GetLocatePos(), pLoc->GetLocatePos(), NULL) <= 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401409c0
int CAngle::Cos256() const {
    CAngle cAngle(m_byAngle + 64);
    return cAngle.Sin256();
}

static unsigned int g_dwLcgSeed = 1; // 0x140685888
static BOOL g_bRandFirst = TRUE;     // 0x14068588c

static uint16_t g_awSin256[65] = {
    0, 6, 13, 19, 25, 31, 38, 44, 50, 56, 62, 68, 74, 80, 86, 92,
    98, 104, 109, 115, 121, 126, 132, 137, 142, 147, 152, 157, 162, 167, 172, 177,
    181, 185, 190, 194, 198, 202, 206, 209, 213, 216, 220, 223, 226, 229, 231, 234,
    237, 239, 241, 243, 245, 247, 248, 250, 251, 252, 253, 254, 255, 255, 256, 256,
    256
};

// FUNCTION: DK4HD 0x140140a30
unsigned int NextLcgRand() {
    g_dwLcgSeed = g_dwLcgSeed * 1566083941u + 1u;
    return g_dwLcgSeed;
}

// FUNCTION: DK4HD 0x140140a60
unsigned int GetLcgRandMod(unsigned int nMod) {
    if (nMod != 0) {
        return NextLcgRand() % nMod;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140140ed0
static __time64_t GetCurrentTime64(__time64_t* pTime) {
    return _time64(pTime);
}

// FUNCTION: DK4HD 0x140140ab0
int GetCrtRandMod(int nMod) {
    if (g_bRandFirst) {
        srand((unsigned int)GetCurrentTime64(NULL));
        g_bRandFirst = FALSE;
    }
    if (nMod > 0) {
        return rand() % nMod;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140140b20
SPoint2D RotatePoint(const SPoint2D& rPt, const SPoint2D& rCenter, const CAngle& rAngle) {
    int nSin = rAngle.Sin256();
    int nCos = rAngle.Cos256();
    int dx = rPt.x - rCenter.x;
    int dy = rPt.y - rCenter.y;
    SPoint2D pos;
    pos.x = (nCos * dx - nSin * dy) / 256 + rCenter.x;
    pos.y = (nSin * dx + nCos * dy) / 256 + rCenter.y;
    return pos;
}

// FUNCTION: DK4HD 0x140140c40
unsigned int SetLcgSeed(unsigned int dwSeed) {
    unsigned int dwOld = g_dwLcgSeed;
    g_dwLcgSeed = dwSeed;
    return dwOld;
}

// FUNCTION: DK4HD 0x140140c90
int CAngle::Sin256() const {
    if (m_byAngle <= 64u) {
        return g_awSin256[m_byAngle];
    } else if (m_byAngle <= 128u) {
        return g_awSin256[128u - m_byAngle];
    } else if (m_byAngle <= 192u) {
        return -g_awSin256[m_byAngle - 128u];
    } else {
        return -g_awSin256[256u - m_byAngle];
    }
}

// FUNCTION: DK4HD 0x140140d70
unsigned int IntSqrtFixed8(unsigned int nVal) {
    if (nVal <= 1) {
        return nVal;
    }
    unsigned int nScaleSq = 0x10000;
    nVal *= 0x10000;
    unsigned int nNext = nVal;
    unsigned int nCur;
    do {
        nCur = nNext;
        nNext = (nCur + nVal / nCur) / 2;
    } while (nNext < nCur);
    (void)nScaleSq;
    return nCur;
}

// FUNCTION: DK4HD 0x140140e10
unsigned int IntSqrtScaled(unsigned int nVal, unsigned int nScale) {
    if (nVal <= 1) {
        return nVal;
    }
    if (nScale < 1) {
        nScale = 1;
    }
    nScale *= nScale;
    nVal *= nScale;
    unsigned int nNext = nVal;
    unsigned int nCur;
    do {
        nCur = nNext;
        nNext = (nCur + nVal / nCur) / 2;
    } while (nNext < nCur);
    return nCur;
}

// ============================================================================
// Sub-block 3: MainWndProc
// ============================================================================

// FUNCTION: DK4HD 0x140140f10
static BOOL CDInputManager_IsInitialized(const CDInputManager* pThis) {
    return pThis->m_bInitialized;
}

// FUNCTION: DK4HD 0x140140f30
LRESULT CALLBACK MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    HIMC hImc = NULL;
    switch (uMsg) {
    case WM_DISPLAYCHANGE:
        if (g_DDrawManager.IsFullscreenMode() && g_DDrawManager.IsReady()) {
            g_DDrawManager.CDDrawManager::OnDeactivate(hWnd);
        }
        break;
        break;
    case WM_SYSKEYUP:
        if (wParam == VK_TAB || wParam == VK_ESCAPE) {
            g_DDrawManager.CDDrawManager::RestoreSurfaces(hWnd);
        }
        break;
    case WM_MOVE:
        g_MainWindow.UpdateClientRect();
        break;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 40001:
            DestroyWindow(hWnd);
            return 0;
        case 40003:
            OnActivateApp(TRUE);
            DialogBoxParamA(g_hInstance, MAKEINTRESOURCEA(104), hWnd, AboutDlgProc, 0);
            OnActivateApp(FALSE);
            return 0;
        case 40005:
            OnIconicApp(TRUE);
            WinHelpA(g_MainWindow.GetHwnd(), ConvertFileName("Dk4.hlp"), HELP_CONTEXT, 1010);
            OnIconicApp(FALSE);
            return 0;
        }
        break;
    case WM_MOUSEACTIVATE:
        return MA_ACTIVATEANDEAT;
    case WM_ACTIVATE: {
        BOOL bInactive = (LOWORD(wParam) == WA_INACTIVE);
        BOOL bMinimized = HIWORD(wParam);
        OnActivateApp(bInactive || bMinimized);
        break;
    }
    case WM_ENTERMENULOOP:
    case WM_ENTERSIZEMOVE:
        OnActivateApp(TRUE);
        break;
    case WM_EXITMENULOOP:
    case WM_EXITSIZEMOVE:
        OnActivateApp(FALSE);
        break;
    case WM_USER:
        g_DInputManager.OnActivate();
        break;
    case WM_SYSCOMMAND: {
        LRESULT lRes = DefWindowProcA(hWnd, uMsg, wParam, lParam);
        if (wParam == SC_CLOSE && IsWindow(hWnd)) {
            g_DInputManager.OnActivate();
        }
        return lRes;
    }
    case WM_ACTIVATEAPP: {
        BOOL bActive = (BOOL)wParam;
        OnIconicApp(!bActive);
        break;
    }
    case WM_SETCURSOR:
        if (CDInputManager_IsInitialized(&g_DInputManager) && LOWORD(lParam) == HTCLIENT) {
            g_DDrawManager.UpdateCursor();
            return 0;
        }
        break;
    case WM_PAINT:
        if (!g_DDrawManager.IsReady()) {
            PAINTSTRUCT ps;
            BeginPaint(hWnd, &ps);
            SIZE sizeClient;
            sizeClient.cx = g_nScreenWidth;
            sizeClient.cy = g_nScreenHeight;
            FillRect(ps.hdc, &ps.rcPaint, (HBRUSH)GetStockObject(WHITE_BRUSH));
            EndPaint(hWnd, &ps);
            return 0;
        }
        break;
    case WM_HELP:
        return 1;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
        break;
        break;
        break;
        break;
        break;
        break;
    case WM_IME_CHAR:
        return 1;
        break;
        break;
        break;
        break;
    case WM_CREATE:
        hImc = ImmAssociateContext(hWnd, NULL);
        break;
    case WM_CLOSE:
        if (ConfirmQuitGame(hWnd)) {
            ImmAssociateContext(hWnd, hImc);
            DestroyWindow(hWnd);
        }
        return 0;
    }
    return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

// ============================================================================
// Sub-block 4: MapPoint / Boom / Item / Force helpers
// ============================================================================

enum EItem {
    ITEM_MIN = 0,
    NUM_ITEM = 231,
    INVALID_ITEM = 232,
};

enum EForce {
    FORCE_MIN = 0,
    NUM_FORCE = 25,
    INVALID_FORCE = 26,
};

// FUNCTION: DK4HD 0x140141720
static EItem& IncItemEnumA(EItem& e) {
    e = (EItem)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401423a0
template <>
int TByteEnumC<int>::Get() const {
    return m_byValue;
}

// FUNCTION: DK4HD 0x140141790
int CTradingItemElement::GetBoomItem() const {
    return m_ePresentItem.Get();
}

// FUNCTION: DK4HD 0x140141750
static int GetCurrentBoomItem() {
    return reinterpret_cast<const CTradingItemElement*>(GetTradingItemElement())->GetBoomItem();
}

// FUNCTION: DK4HD 0x1401417e0
const char* GetMapPointName(int nMapPoint) {
    const char* aszMapPointName[12] = {
        "\x8dL\x8f\xea",
        "\x8c\xf0\x88\xd5\x8f\x8a",
        "\x91\xa2\x91""D\x8f\x8a",
        "\x8fo\x8d`\x8f\x8a",
        "\x8e\xf0\x8f\xea",
        "\x83M\x83\x8b\x83h",
        "\x89\xa4\x8b{",
        "\x91\x8d\x93\xc2\x95{",
        "\x8fh\x89\xae",
        "\x88\xe2\x90\xd5",
        "\x8b\xb3\x89\xef",
        "\x8f\xe9\x96\xe5",
    };
    if (nMapPoint >= 0 && nMapPoint < 12) {
        return aszMapPointName[nMapPoint];
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140141950
static CFleet* GetPlayerFleetMap() {
    return reinterpret_cast<CFleet*>(GetFleetElement()->GetPlayerFleetRaw());
}

// FUNCTION: DK4HD 0x140141990
int GetKnownEnemyForcesInCurSeaArea(int* aeOut) {
    int nCount = 0;
    int nTotal = GetForceElement()->GetSeaAreaForces(reinterpret_cast<EForce*>(aeOut), GetCurrentTown()->GetSeaArea());
    int nPlayerForce = GetPlayerForceId();
    for (int i = 0; i < nTotal; i++) {
        int eForce = aeOut[i];
        if (eForce != nPlayerForce) {
            CForce* pForce = GetForce(eForce);
            if (pForce->IsKnown() >= 1) {
                aeOut[nCount] = eForce;
                nCount++;
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140141aa0
int GetUndiscoveredItemsInSeaArea(int* aeOut, int eSeaArea) {
    int nCount = 0;
    for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; IncItemEnumA(eItem)) {
        CItem* pItem = GetItem(eItem);
        if (pItem && !pItem->IsFlag3() && pItem->CanDiscover() && !pItem->IsDiscovered() && eSeaArea == pItem->GetSeaArea()) {
            aeOut[nCount] = eItem;
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140141da0
static EForce& operator++(EForce& e) {
    e = (EForce)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140141dd0
static EItem& operator++(EItem& e) {
    e = (EItem)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140141bb0
int GetItemsByOwner(int* aeOut, int eOwnerType, int nOwnerId) {
    int nCount = 0;
    for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
        aeOut[eItem] = INVALID_ITEM;
        CItem* pItem = GetItem(eItem);
        SItemOwner sItemOwner = pItem->GetOwner();
        if (eOwnerType == sItemOwner.m_eType) {
            switch (eOwnerType) {
            case 4:
                if (sItemOwner.m_nID == nOwnerId) {
                    aeOut[nCount] = eItem;
                    nCount++;
                }
                break;
            case 0:
                if (pItem->GetKind() != 8 && pItem->GetKind() != 9) {
                    aeOut[nCount] = eItem;
                    nCount++;
                }
                break;
            case 1:
                aeOut[nCount] = eItem;
                nCount++;
                break;
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140141e00
BOOL HasBoomItemInPlayerFleet() {
    int eBoomItem = GetCurrentBoomItem();
    if (eBoomItem != 106) {
        SShipLoad asShipLoad[25];
        int nCount = GetPlayerFleetMap()->GetLoadList(asShipLoad);
        for (int i = 0; i < nCount; i++) {
            if (eBoomItem == asShipLoad[i].GetTradingItem() && asShipLoad[i].GetRank() == 1) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140141f30
BOOL IsTownSellingBoomItem(int eTown) {
    int eBoomItem = GetCurrentBoomItem();
    if (eBoomItem != 106) {
        CTown* pTown = GetTown(eTown);
        if (pTown->GetPlayerShare() > 0) {
            int eSlot = static_cast<int>(pTown->FindSpecialProduct(static_cast<ETradingItem>(eBoomItem)));
            if (eSlot != 6 && pTown->GetSpecialProductRank(static_cast<ESpecialProduct>(eSlot)) == 1) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

static const int g_anMsgNoForce[10] = { 0x532, 0x533, 0x534, -1, 0x535, 0x536, 0x537, 0x538, 0x539, 0 };
static const int g_anMsgSelect5[10] = { 0x513, -1, 0x514, -1, -1, 0x515, 0x516, 0x517, 0x518, 0 };
static const int g_anMsgSelect4[10] = { 0x450, -1, 0x451, 0x452, 0x453, 0x454, 0x455, 0x456, -1, 0 };

// FUNCTION: DK4HD 0x140141fe0
int SelectTargetForce(int eExcludeForce, int nMode, BOOL bAllForces) {
    int aeForce[25];
    int aeForceIndex[25];
    int nPlayerForce = GetPlayerForceId();
    int nTotal = 25;
    if (bAllForces) {
        for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
            aeForce[eForce] = eForce;
        }
    } else {
        nTotal = GetForceElement()->GetSeaAreaForces(reinterpret_cast<EForce*>(aeForce), GetCurrentTown()->GetSeaArea());
    }
    int nCount = 0;
    for (int i = 0; nTotal > i; i++) {
        int eCurForce = aeForce[i];
        if (nPlayerForce != eCurForce && eExcludeForce != eCurForce) {
            CForce* pForce = GetForce(eCurForce);
            if (pForce) {
                if (bAllForces) {
                    aeForceIndex[nCount] = eCurForce;
                    nCount++;
                } else if (pForce->IsKnown() >= 1) {
                    if (nMode == 4 && pForce->GetRelation(static_cast<EForce>(nPlayerForce)) != 1) {
                        aeForceIndex[nCount] = eCurForce;
                        nCount++;
                    } else {
                        aeForceIndex[nCount] = eCurForce;
                        nCount++;
                    }
                }
            }
        }
    }
    if (nCount == 0) {
        if (nMode == 5) {
            ShowPostMessageTable(1, g_anMsgNoForce);
        }
    } else {
        if (nMode == 5) {
            ShowPostMessageTable(1, g_anMsgSelect5);
        } else if (nMode == 4) {
            ShowPostMessageTable(2, g_anMsgSelect4);
        }
        int nSel = SelectForceDialog(aeForceIndex, nCount, 401);
        if (nSel != -1) {
            return aeForceIndex[nSel];
        }
    }
    return INVALID_FORCE;
}

// FUNCTION: DK4HD 0x1401423c0
int TByteEnum_Get2(const TByteEnumC<int>* pThis) {
    return pThis->m_byValue;
}
