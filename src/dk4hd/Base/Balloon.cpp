#include "UiLayout.h"

#include "Balloon.h"
#include "Config.h"
#include "DisplayManager.h"

// Minimal local CFont definition (written when Font.h and Surface.h each defined SFloatRect, now SKtglFloatRect)
class CFont {
public:
    CFont(); // 0x1400485c0
    SIZE GetTextSize(const char* pszText, CSize szFont, int nLineSpace, char bVertical); // 0x140049500

    uint8_t m_pad[0x20];
};
static_assert(sizeof(CFont) == 0x20, "CFont size");

// Minimal local CScreenEffect forward layout for 0x140035ad0 (avoids editing ScreenEffect.h)
class CScreenEffect {
public:
    CSmokeManager* GetSmokeManager(); // 0x140035ad0

    uint8_t m_pad[0x258];
    CSmokeManager m_SmokeManager; // +0x258
};
extern CScreenEffect g_ScreenEffect; // 0x14429f040

// Local external globals
extern CConfig g_Config; // 0x144296780

// External helpers defined in other Base/ or game TUs
extern POINT operator*(const POINT& pt, int n);                         // 0x14002c510
extern POINT operator-(const POINT& a, const POINT& b);                 // 0x14002c590
extern POINT operator+(const POINT& a, const POINT& b);                 // 0x14002c620
extern POINT ScalePoint(POINT pt, BOOL bScale);                         // 0x14002efa0
extern POINT GetRectTopLeft(const RECT& rc);                            // 0x14002fca0
extern RECT MakeRectLTRB(int l, int t, int r, int b);                   // 0x1400307c0
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);             // 0x1400308a0
extern BOOL IntersectRectEx(const RECT* pA, const RECT* pB, RECT* pOut); // 0x14003b930
extern int GetCrtRandMod(int nMax);                                     // 0x140140ab0

#define AS_PT(x) (reinterpret_cast<const POINT&>(static_cast<const SIZE&>(x)))
#define AS_SZ(x) (reinterpret_cast<const SIZE&>(static_cast<const POINT&>(x)))

// File-local constants
static const POINT c_ptZero = { 0, 0 };            // 0x140525628
static const SIZE c_sizeBalloonFont = { 9, 18 };   // 0x140525638
static const SIZE c_sizeBalloonPitch = { 0, 2 };   // 0x140525640
static const SIZE c_sizeBalloonMargin = { 8, 8 };  // 0x140525648

static const DWORD c_adwMarkerColor[7] = {         // 0x140527808
    0x00B8E5FF,
    0x0007BCFF,
    0x0065D2FF,
    0x00FFE640,
    0x00B8E5FF,
    0x0007BCFF,
    0x0065D2FF,
};

// GLOBAL: DK4HD 0x140684028 (Barmaid.cpp table adjacent to Balloon.cpp in inventory.json)
extern SBarmaid g_aBarmaid[BARMAID_MAX];

// Forward declarations of internal helpers
static ESmoke& operator++(ESmoke& e);
static int GetNextSmokeQueueIndex(int nIdx);
static POINT CalcBalloonPos(int nDir, const RECT& rcTarget, const SIZE& sizeBalloon);
static int InvertBalloonDir(int nDir);
static EBarmaid& operator++(EBarmaid& e);
BOOL CSurface_DrawBoxColor(CSurface* pThis, const RECT* pRect, DWORD dwColor, int nWidth);
BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);
void CSurfaceBase_SetAlpha(CSurfaceBase* pThis, int nAlpha);
BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback);
static void CSurfaceBase_SetFlag64(CSurfaceBase* pThis, int nFlag);

// FUNCTION: DK4HD 0x140033930
CBalloon::CBalloon() {
    m_pSurface = NULL;
    m_nHideCount = 0;
}

// FUNCTION: DK4HD 0x1400339b0
CIndicateMarker::CIndicateMarker() {
    m_pOwner = NULL;
    m_pSurface = NULL;
    m_nType = 0;
}

// FUNCTION: DK4HD 0x140033a40
CMesBalloon::CMesBalloon() {
    m_pSurface = NULL;
    m_pFrameSurface = NULL;
    m_sizeFont = c_sizeBalloonFont;
}

// FUNCTION: DK4HD 0x140033ad0
CSmokeManager::CSmokeManager() {
    m_nWriteIdx = 0;
    m_nReadIdx = 0;
    for (ESmoke eSmoke = SMOKE_0; eSmoke < SMOKE_MAX; ++eSmoke) {
        m_apSmoke[eSmoke] = NULL;
    }
}

// FUNCTION: DK4HD 0x140033ba0
CSmokeSprite::CSmokeSprite() {
    m_nElapsed = 0;
    m_nLife = 0;
}

// FUNCTION: DK4HD 0x140033cf0
CBalloon::~CBalloon() {
}

// FUNCTION: DK4HD 0x140033d40
CIndicateMarker::~CIndicateMarker() {
}

// FUNCTION: DK4HD 0x140033d90
CMesBalloon::~CMesBalloon() {
}

// FUNCTION: DK4HD 0x140033de0
CSmokeManager::~CSmokeManager() {
    Release();
}

// FUNCTION: DK4HD 0x140033e40
CSmokeSprite::~CSmokeSprite() {
}

// FUNCTION: DK4HD 0x140033f00
static ESmoke& operator++(ESmoke& e) {
    e = (ESmoke)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140033f30
POINT operator/(const SIZE& a, int n) {
    POINT pt;
    pt.x = a.cx / n;
    pt.y = a.cy / n;
    return pt;
}

// FUNCTION: DK4HD 0x140034250
void CSmokeManager::Add(const char* pszText, const POINT& ptPos, int nLife, int nPriority) {
    if (GetNextSmokeQueueIndex(m_nWriteIdx) == m_nReadIdx) {
        StartNext();
    }
    m_aQueue[m_nWriteIdx].Set(pszText, ptPos, nLife, nPriority);
    m_nWriteIdx = GetNextSmokeQueueIndex(m_nWriteIdx);
    CheckStart();
}

// FUNCTION: DK4HD 0x140034340
RECT& OffsetRectX(RECT& rc, int dx) {
    rc.left += dx;
    rc.right += dx;
    return rc;
}

// FUNCTION: DK4HD 0x140034390
RECT& OffsetRectY(RECT& rc, int dy) {
    rc.top += dy;
    rc.bottom += dy;
    return rc;
}

// FUNCTION: DK4HD 0x1400343e0
void CBalloon::Create() {
    m_pSurface = new CSurface();
    SIZE sizeBalloonFont_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonFont), TRUE));
    SIZE sizeBalloonPitch_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonPitch), TRUE));
    SIZE sizeBalloonMargin_ = c_sizeBalloonMargin;
    int nMaxWidth = ScaleInt(480, TRUE);
    SIZE size;
    size.cx = nMaxWidth;
    size.cy = sizeBalloonPitch_.cy + sizeBalloonFont_.cy * 2 + sizeBalloonMargin_.cy;
    m_pSurface->Create(reinterpret_cast<const CSize*>(&size));
}

// FUNCTION: DK4HD 0x1400345a0
void CMesBalloon::Create() {
    m_pSurface = new CSurface();
    SIZE sizeBalloonFont_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonFont), TRUE));
    SIZE sizeBalloonPitch_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonPitch), TRUE));
    SIZE sizeBalloonMargin_ = c_sizeBalloonMargin;
    int nMaxWidth = ScaleInt(480, TRUE);
    SIZE size;
    size.cx = nMaxWidth + sizeBalloonFont_.cy + 4;
    size.cy = sizeBalloonMargin_.cy + (sizeBalloonFont_.cy + 4) * 3 + sizeBalloonPitch_.cy * 2 + 16;
    m_pSurface->Create(reinterpret_cast<const CSize*>(&size));
    m_pFrameSurface = new CSurface();
    m_pFrameSurface->LoadFromFile("ScEffect.dk4", 2, 0, 0);
}

// FUNCTION: DK4HD 0x140034830
BOOL CSmokeManager::Create() {
    for (ESmoke eSmoke = SMOKE_0; eSmoke < SMOKE_MAX; ++eSmoke) {
        m_apSmoke[eSmoke] = new CSmokeSprite();
        SIZE size;
        size.cx = 480;
        size.cy = c_sizeBalloonFont.cy + c_sizeBalloonMargin.cy;
        m_apSmoke[eSmoke]->Create(reinterpret_cast<const CSize*>(&size));
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140034990
void CBalloon::Release() {
    Detach();
    if (m_pSurface != NULL) {
        m_pSurface->Release();
        delete m_pSurface;
        m_pSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x140034a60
void CMesBalloon::Release() {
    Detach();
    if (m_pSurface != NULL) {
        m_pSurface->Release();
        delete m_pSurface;
        m_pSurface = NULL;
    }
    if (m_pFrameSurface != NULL) {
        m_pFrameSurface->Release();
        delete m_pFrameSurface;
        m_pFrameSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x140034bc0
void CSmokeManager::Release() {
    HideAll();
    for (ESmoke eSmoke = SMOKE_0; eSmoke < SMOKE_MAX; ++eSmoke) {
        if (m_apSmoke[eSmoke] != NULL) {
            m_apSmoke[eSmoke]->Detach();
            m_apSmoke[eSmoke]->Release();
            delete m_apSmoke[eSmoke];
            m_apSmoke[eSmoke] = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x140034d40
BOOL CSurface_DrawBoxColor(CSurface* pThis, const RECT* pRect, DWORD dwColor, int nWidth) {
    return pThis->DrawBox(pRect, pThis->ConvertColor(dwColor), nWidth);
}

// FUNCTION: DK4HD 0x140034dc0
BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor) {
    return pThis->FillRect(pRect, pThis->ConvertColor(dwColor));
}

// FUNCTION: DK4HD 0x140034e30
BOOL CIndicateMarker::Draw(CRenderTarget* pTarget) {
    CRect rc = GetDestRect();
    RECT rcDest;
    if (pTarget->IntersectClipRect(rc, &rcDest)) {
        if (IsFlashable()) {
            const int nStep = 17;
            const int nMin = 0;
            const int nMax = 255;
            if (m_bFlash && m_pSurface != NULL) {
                if (m_bFadeOut) {
                    m_nAlpha -= nStep;
                    if (m_nAlpha <= nMin) {
                        m_bFadeOut = FALSE;
                        m_nAlpha = nMin;
                    }
                } else {
                    m_nAlpha += nStep;
                    if (m_nAlpha >= nMax) {
                        m_bFadeOut = TRUE;
                        m_nAlpha = nMax;
                    }
                }
                CSurfaceBase_SetAlpha(m_pSurface, m_nAlpha);
                CRect rcRender = GetDestRect();
                pTarget->Blt(m_pSurface, &rcRender, NULL, 0x1000000, &m_dwColor);
            }
        } else {
            CRect rcRender = GetDestRect();
            pTarget->Blt(m_pSurface, &rcRender, NULL, 0x1000000, &m_dwColor);
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140035190
int ScaleInt(int nVal, BOOL bScale) {
    if (!bScale) {
        return nVal;
    }
    return (int)((float)nVal * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
}

// FUNCTION: DK4HD 0x140035200
void CSmokeSprite::Update() {
    m_nElapsed += 2;
    if (m_nLife < m_nElapsed) {
        Detach();
        GetSmokeManager()->CheckStart();
    } else {
        POINT pos = GetPos();
        pos.y -= 2;
        pos.x += GetCrtRandMod(3) - 1;
        SetPos(pos);
        GetSmokeManager()->CheckStart();
    }
}

// FUNCTION: DK4HD 0x140035360
inline CRect CModelFlatSprite::GetRect() {
    return m_rcDest;
}

// FUNCTION: DK4HD 0x1400353a0
int GetRectHeight(const RECT& rc) {
    return rc.bottom - rc.top;
}

// FUNCTION: DK4HD 0x1400353c0
POINT ClampPointToRect(const POINT& pt, const RECT& rc) {
    POINT pos = pt;
    pos.x = (pos.x <= rc.left) ? rc.left : ((rc.right <= pos.x) ? rc.right : pos.x);
    pos.y = (pos.y <= rc.top) ? rc.top : ((rc.bottom <= pos.y) ? rc.bottom : pos.y);
    return pos;
}

// FUNCTION: DK4HD 0x1400354f0
RECT ClampRectToArea(const RECT& rc, const RECT& rcArea) {
    SIZE size = GetRectSize(rc);
    RECT rcLeftTop;
    rcLeftTop.left = rcArea.left;
    rcLeftTop.top = rcArea.top;
    rcLeftTop.right = rcArea.right - size.cx;
    rcLeftTop.bottom = rcArea.bottom - size.cy;
    POINT pos = ClampPointToRect(GetRectTopLeft(rc), rcLeftTop);
    return MakeRectSize(pos, AS_PT(size));
}

// FUNCTION: DK4HD 0x1400356b0
int CSmokeSprite::GetRemainLife() {
    return (m_nElapsed < m_nLife) ? (m_nLife - m_nElapsed) : 0;
}

// FUNCTION: DK4HD 0x140035730
static int GetNextSmokeQueueIndex(int nIdx) {
    if (nIdx == 17) {
        return 0;
    } else if (nIdx + 1 < 16) {
        return nIdx + 1;
    } else {
        return 0;
    }
}

// FUNCTION: DK4HD 0x140035770
inline CRect CDisplayManager::GetPrimaryRect() {
    return static_cast<const CRect&>(MakeRectLTRB(0, 0, m_nWidth, m_nHeight));
}

// FUNCTION: DK4HD 0x140035840
RECT CBalloon::CalcDestRect(const POINT& ptBase, int nDir, const SIZE& sizeBalloon, const RECT& rcArea) {
    POINT pos = ptBase;
    switch (nDir) {
    case 0:
        pos.y -= sizeBalloon.cy;
        break;
    case 1:
        pos = pos - AS_PT(sizeBalloon);
        break;
    case 3:
        pos.x -= sizeBalloon.cx;
        break;
    }
    return ClampRectToArea(MakeRectSize(pos, AS_PT(sizeBalloon)), rcArea);
}

// FUNCTION: DK4HD 0x140035a20
SIZE SSmokeData::GetBalloonSize() const {
    return AS_SZ(AS_PT(GetTextSize()) + AS_PT(c_sizeBalloonMargin));
}

// FUNCTION: DK4HD 0x140035aa0
CSmokeManager* GetSmokeManager() {
    return g_ScreenEffect.GetSmokeManager();
}

// FUNCTION: DK4HD 0x140035ad0
CSmokeManager* CScreenEffect::GetSmokeManager() {
    return &m_SmokeManager;
}

// FUNCTION: DK4HD 0x140035af0
CSurfaceBase* CBalloon::GetSurface() {
    return m_pSurface;
}

// FUNCTION: DK4HD 0x140035b10
CSurfaceBase* CIndicateMarker::GetSurface() {
    return NULL;
}

// FUNCTION: DK4HD 0x140035b20
CSurfaceBase* CMesBalloon::GetSurface() {
    return m_pSurface;
}

// FUNCTION: DK4HD 0x140035b70
SIZE SSmokeData::GetTextSize() const {
    return GetFont()->GetTextSize(m_szText, *(const CSize*)&c_sizeBalloonFont, c_sizeBalloonPitch.cy, 0);
}

// FUNCTION: DK4HD 0x140035c00
int GetRectWidth(const RECT& rc) {
    return rc.right - rc.left;
}

// FUNCTION: DK4HD 0x140035c20
SIZE GetRectSize(const RECT& rc) {
    return MakeSize(GetRectWidth(rc), GetRectHeight(rc));
}

// FUNCTION: DK4HD 0x140035cc0
void CBalloon::Hide() {
    Detach();
}

// FUNCTION: DK4HD 0x140035d00
void CIndicateMarker::Release() {
    Detach();
    m_pOwner = NULL;
    m_bFlash = FALSE;
    if (m_pSurface != NULL) {
        m_pSurface->Release();
        delete m_pSurface;
        m_pSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x140035df0
void CMesBalloon::Hide() {
    Detach();
}

// FUNCTION: DK4HD 0x140035e30
void CSmokeManager::HideAll() {
    for (ESmoke eSmoke = SMOKE_0; eSmoke < SMOKE_MAX; ++eSmoke) {
        if (m_apSmoke[eSmoke] != NULL) {
            m_apSmoke[eSmoke]->Detach();
        }
    }
    m_nReadIdx = 0;
    m_nWriteIdx = 0;
}

// FUNCTION: DK4HD 0x140035f20
CFont* GetFont() {
    return GetFontInstance();
}

// FUNCTION: DK4HD 0x140035f50
BOOL CIndicateMarker::IsFlashable() {
    return m_nType != 3;
}

// FUNCTION: DK4HD 0x140036010
BOOL CBalloon::IsShowing() {
    return IsDrawable();
}

// FUNCTION: DK4HD 0x1400360c0
SIZE MakeSize(int cx, int cy) {
    SIZE pt;
    pt.cx = cx;
    pt.cy = cy;
    return pt;
}

// FUNCTION: DK4HD 0x140036130
RECT MakeRectFromSize(const SIZE& size) {
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = size.cx;
    rc.bottom = size.cy;
    return rc;
}

// FUNCTION: DK4HD 0x140036210
RECT MakeRectWH(int x, int y, int w, int h) {
    RECT rc;
    rc.left = x;
    rc.top = y;
    rc.right = x + w;
    rc.bottom = y + h;
    return rc;
}

// FUNCTION: DK4HD 0x140036310
void CIndicateMarker::Move(const POINT& ptPos) {
    Invalidate();
    RECT rc = MakeRectSize(ptPos, AS_PT(GetRectSize(GetRect())));
    SetDestRect(rc);
}

// FUNCTION: DK4HD 0x140036440
void CSmokeManager::CheckStart() {
    if (m_nReadIdx != m_nWriteIdx) {
        BOOL bCanStart = TRUE;
        RECT rcNew = MakeRectSize(m_aQueue[m_nReadIdx].m_ptPos, AS_PT(m_aQueue[m_nReadIdx].GetBalloonSize()));
        for (ESmoke eSmoke = SMOKE_0; eSmoke < SMOKE_MAX; ++eSmoke) {
            if (m_apSmoke[eSmoke]->IsAttached()) {
                CRect rc = m_apSmoke[eSmoke]->CModelFlatSprite::GetRect();
                RECT rcTmp;
                if (IntersectRectEx(&rcNew, &rc, &rcTmp)) {
                    bCanStart = FALSE;
                    break;
                }
            }
        }
        if (bCanStart) {
            StartNext();
        }
    }
}

// FUNCTION: DK4HD 0x1400366d0
void CSmokeSprite::Show(const SSmokeData& rData) {
    if (CSurfaceBase::IsValid()) {
        SIZE size = AS_SZ(ScalePoint(AS_PT(GetSize()), TRUE));
        SIZE sizeText = AS_SZ(ScalePoint(AS_PT(rData.GetTextSize()), TRUE));
        SIZE sizeSmoke = AS_SZ(ScalePoint(AS_PT(rData.GetBalloonSize()), TRUE));
        SIZE sizeBalloonFont_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonFont), TRUE));
        SIZE sizeBalloonPitch_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonPitch), TRUE));
        SIZE sizeBalloonMargin_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonMargin), TRUE));
        RECT rcVisible = MakeRectFromSize(sizeSmoke);
        CSurface_FillRectColor(this, &rcVisible, 0x00FFFFFF);
        CSurface_DrawBoxColor(this, &rcVisible, 0x00000000, 1);
        CSurfaceTextArea cWriter(this);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&sizeBalloonFont_));
        cWriter.SetTextColor(0xFF191919);
        cWriter.SetMargin(reinterpret_cast<const CSize*>(&sizeBalloonPitch_));
        cWriter.SetRect(MakeRectSize(sizeBalloonMargin_ / 2, AS_PT(sizeText)));
        cWriter.DrawText(rData.m_szText, FALSE, NULL);
        RECT rcDst = ClampRectToArea(MakeRectSize(rData.m_ptPos, AS_PT(sizeSmoke)), g_DisplayManager.GetPrimaryRect());
        Attach(rcDst, rData.m_nPriority, &rcVisible);
        SetVisible(TRUE);
        m_nElapsed = 0;
        m_nLife = rData.m_nLife;
    }
}

// FUNCTION: DK4HD 0x140036c20
ESmoke CSmokeManager::FindFreeSmoke(ESmoke* pShortLifeSmoke) {
    *pShortLifeSmoke = SMOKE_NONE;
    ESmoke eFree = SMOKE_NONE;
    int nMinLife = 0x7FFFFFFF;
    for (ESmoke eSmoke = SMOKE_0; eSmoke < SMOKE_MAX; ++eSmoke) {
        if (m_apSmoke[eSmoke]->IsAttached()) {
            int nLife = m_apSmoke[eSmoke]->GetRemainLife();
            if (nLife < nMinLife) {
                nMinLife = nLife;
                *pShortLifeSmoke = eSmoke;
            }
        } else {
            eFree = eSmoke;
            break;
        }
    }
    return eFree;
}

// FUNCTION: DK4HD 0x140036d60
void CSurfaceBase_SetAlpha(CSurfaceBase* pThis, int nAlpha) {
    pThis->m_nAlpha = (nAlpha <= 0) ? 0 : ((nAlpha >= 0xFF) ? 0xFF : nAlpha);
}

// FUNCTION: DK4HD 0x140036de0
BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback) {
    return pThis->SetColorKey(pThis->vfunc_28((void*)pPt, nFallback));
}

// FUNCTION: DK4HD 0x140036e60
BOOL SSmokeData::Set(const char* pszText, const POINT& ptPos, int nLife, int nPriority) {
    if (lstrlenA(pszText) <= 40) {
        lstrcpyA(m_szText, pszText);
        m_ptPos = ptPos;
        m_nLife = nLife;
        m_nPriority = nPriority;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140036f10
static void CSurfaceBase_SetFlag64(CSurfaceBase* pThis, int nFlag) {
    pThis->m_nFlag64 = nFlag;
}

// FUNCTION: DK4HD 0x140036f30
void CBalloon::Show(const char* pszText, const POINT& ptPos, int nDir, DWORD dwColor, int nPriority, const RECT* pRcArea) {
    m_ptPos = ptPos;
    if (m_pSurface != NULL && m_pSurface->IsValid()) {
        Detach();
        CRect rcArea = g_DisplayManager.GetPrimaryRect();
        if (pRcArea != NULL) {
            rcArea = *(const CRect*)pRcArea;
        }
        SIZE sizeBalloonFont_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonFont), TRUE));
        SIZE sizeBalloonPitch_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonPitch), TRUE));
        SIZE sizeBalloonMargin_ = c_sizeBalloonMargin;
        int nMaxWidth = ScaleInt(480, TRUE);
        (void)nMaxWidth;
        SIZE sizeText = GetFont()->GetTextSize(pszText, *(const CSize*)&sizeBalloonFont_, sizeBalloonPitch_.cy, 0);
        SIZE sizeBalloon = AS_SZ(AS_PT(sizeText) + AS_PT(sizeBalloonMargin_));
        RECT rcVisible = MakeRectFromSize(sizeBalloon);
        CSurface_FillRectColor(m_pSurface, &rcVisible, 0x00FFFFFF);
        CSurface_DrawBoxColor(m_pSurface, &rcVisible, 0x00000000, 1);
        CSurfaceTextArea cWriter(m_pSurface);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&sizeBalloonFont_));
        cWriter.SetTextColor(dwColor);
        cWriter.SetMargin(reinterpret_cast<const CSize*>(&sizeBalloonPitch_));
        cWriter.SetRect(MakeRectSize(sizeBalloonMargin_ / 2, AS_PT(sizeText)));
        cWriter.DrawText(pszText, FALSE, NULL);
        Attach(CalcDestRect(ptPos, nDir, sizeBalloon, rcArea), nPriority, &rcVisible);
        SetVisible(TRUE);
    }
}

// FUNCTION: DK4HD 0x1400373d0
void CBalloon::Show(CObject* pObj, const POINT& ptPos, int nDir, DWORD dwColor, int nPriority, const RECT* pRcArea) {
    Show(pObj->GetName(), ptPos, nDir, dwColor, nPriority, pRcArea);
}

// FUNCTION: DK4HD 0x140037470
void CIndicateMarker::Show(const RECT& rcRect, DWORD dwColor, void* pOwner, int nPriority) {
    m_pOwner = pOwner;
    Detach();
    m_dwColor = g_DisplayManager.CDDrawManager::ConvertColor(dwColor);
    Attach(rcRect, nPriority, NULL);

    const int nDiv = 3;
    const int nMaxCorner = 10;
    m_bFlash = TRUE;
    m_bFadeOut = TRUE;

    RECT rcDest;
    RECT rcSrc;
    int nFlag = 1;
    int nTile = 24;

    if (m_pSurface != NULL) {
        m_pSurface->Release();
        delete m_pSurface;
        m_pSurface = NULL;
    }

    m_pSurface = new CSurface();
    SIZE size = GetRectSize(rcRect);
    CSurfaceBase_SetFlag64(m_pSurface, nFlag);
    m_pSurface->Create(reinterpret_cast<const CSize*>(&size));

    int nW = size.cx / nDiv;
    int nH = size.cy / nDiv;
    if (nW < nH) {
        nH = nW;
    } else {
        nW = nH;
    }
    if (nW > nMaxCorner) {
        nW = nMaxCorner;
        nH = nMaxCorner;
    }

    rcDest = MakeRectWH(0, 0, nW, nH);
    rcSrc = MakeRectWH(0, 0, nTile, nTile);
    m_pSurface->LoadG1TEx("ScEffect.dk4", 3, &rcDest, &rcSrc, 0, nFlag);

    rcDest = MakeRectWH(size.cx - nW, 0, nW, nH);
    rcSrc = MakeRectWH(nTile * 2, 0, nTile, nTile);
    m_pSurface->LoadG1TEx("ScEffect.dk4", 3, &rcDest, &rcSrc, 0, nFlag);

    rcDest = MakeRectWH(0, size.cy - nH, nW, nH);
    rcSrc = MakeRectWH(0, nTile * 2, nTile, nTile);
    m_pSurface->LoadG1TEx("ScEffect.dk4", 3, &rcDest, &rcSrc, 0, nFlag);

    rcDest = MakeRectWH(size.cx - nW, size.cy - nH, nW, nH);
    rcSrc = MakeRectWH(nTile * 2, nTile * 2, nTile, nTile);
    m_pSurface->LoadG1TEx("ScEffect.dk4", 3, &rcDest, &rcSrc, 0, nFlag);

    rcDest = MakeRectWH(nW, 0, size.cx - nW * 2, nH);
    rcSrc = MakeRectWH(nTile, 0, nTile, nTile);
    m_pSurface->LoadG1TEx("ScEffect.dk4", 3, &rcDest, &rcSrc, 0, nFlag);

    rcDest = MakeRectWH(nW, size.cy - nH, size.cx - nW * 2, nH);
    rcSrc = MakeRectWH(nTile, nTile * 2, nTile, nTile);
    m_pSurface->LoadG1TEx("ScEffect.dk4", 3, &rcDest, &rcSrc, 0, nFlag);

    rcDest = MakeRectWH(0, nH, nW, size.cy - nH * 2);
    rcSrc = MakeRectWH(0, nTile, nTile, nTile);
    m_pSurface->LoadG1TEx("ScEffect.dk4", 3, &rcDest, &rcSrc, 0, nFlag);

    rcDest = MakeRectWH(size.cx - nW, nH, nW, size.cy - nH * 2);
    rcSrc = MakeRectWH(nTile * 2, nTile, nTile, nTile);
    m_pSurface->LoadG1TEx("ScEffect.dk4", 3, &rcDest, &rcSrc, 0, nFlag);
}

// FUNCTION: DK4HD 0x1400382c0
void CIndicateMarker::ShowType(const RECT& rcRect, int nType, void* pOwner, int nPriority) {
    m_nType = nType;
    Show(rcRect, c_adwMarkerColor[nType], pOwner, nPriority);
}

// FUNCTION: DK4HD 0x140038350
void CMesBalloon::Show(const char* pszText, const RECT& rcTarget, int nDir, DWORD dwColor, const RECT* pRcArea, int nPriority) {
    if (pszText != NULL && m_pSurface != NULL && m_pSurface->IsValid()) {
        Detach();
        CSurface_FillRectColor(m_pSurface, NULL, 0x00FF00FF);
        CSurfaceBase_SetColorKeyPoint(m_pSurface, &c_ptZero, -1);

        CRect rcTargetArea = g_DisplayManager.GetPrimaryRect();
        if (pRcArea != NULL) {
            rcTargetArea = *(const CRect*)pRcArea;
        }

        SIZE sizeBalloonFont_ = AS_SZ(ScalePoint(AS_PT(m_sizeFont), TRUE));
        SIZE sizeBalloonPitch_ = AS_SZ(ScalePoint(AS_PT(c_sizeBalloonPitch), TRUE));
        SIZE sizeBalloonMargin_ = c_sizeBalloonMargin;
        int nMaxWidth = ScaleInt(480, TRUE);
        (void)nMaxWidth;

        SIZE sizeText = GetFont()->GetTextSize(pszText, *(const CSize*)&sizeBalloonFont_, sizeBalloonPitch_.cy, 0);
        SIZE sizeBalloon = AS_SZ(AS_PT(sizeText) + (AS_PT(sizeBalloonMargin_) * 2));

        POINT pos = c_ptZero;
        SIZE size = sizeBalloon;
        switch (nDir) {
        case 1:
        case 3:
            size.cy += 8;
            break;
        case 0:
        case 2:
            size.cx += 8;
            break;
        }

        POINT posArea = CalcBalloonPos(nDir, rcTarget, size);
        RECT rcDestArea = ClampRectToArea(MakeRectSize(posArea, AS_PT(size)), rcTargetArea);
        RECT rcVisible = MakeRectFromSize(size);
        RECT rcTmp;
        if (IntersectRectEx(&rcTarget, &rcDestArea, &rcTmp)) {
            nDir = InvertBalloonDir(nDir);
            posArea = CalcBalloonPos(nDir, rcTarget, size);
            rcDestArea = ClampRectToArea(MakeRectSize(posArea, AS_PT(size)), rcTargetArea);
        }

        RECT rcJoinDest;
        RECT rcJoinSrc;
        switch (nDir) {
        case 1:
            rcJoinDest = MakeRectWH(posArea.x - rcDestArea.left + sizeBalloon.cx / 2 - 4, sizeBalloon.cy, 8, 8);
            rcJoinSrc = MakeRectWH(8, 8, 8, 8);
            break;
        case 0:
            rcJoinDest = MakeRectWH(posArea.y - rcDestArea.top + sizeBalloon.cx, sizeBalloon.cy / 2 - 4, 8, 8);
            rcJoinSrc = MakeRectWH(16, 24, 8, 8);
            break;
        case 2:
            pos.x = 8;
            rcJoinDest = MakeRectWH(0, posArea.y - rcDestArea.top + sizeBalloon.cy / 2 - 4, 8, 8);
            rcJoinSrc = MakeRectWH(0, 24, 8, 8);
            break;
        default:
            pos.y = 8;
            rcJoinDest = MakeRectWH(posArea.x - rcDestArea.left + sizeBalloon.cx / 2 - 4, 0, 8, 8);
            rcJoinSrc = MakeRectWH(8, 24, 8, 8);
            break;
        }

        RECT rcDest = MakeRectWH(pos.x, pos.y, 8, 8);
        RECT rcSrc;
        rcSrc.left = 0;
        rcSrc.top = 0;
        rcSrc.right = 8;
        rcSrc.bottom = 8;
        m_pSurface->CopyFrom(m_pFrameSurface, &rcDest, &rcSrc);

        rcDest = MakeRectWH(pos.x + sizeBalloon.cx - 8, pos.y, 8, 8);
        rcSrc = MakeRectWH(16, 0, 8, 8);
        m_pSurface->CopyFrom(m_pFrameSurface, &rcDest, &rcSrc);

        rcDest = MakeRectWH(pos.x, pos.y + sizeBalloon.cy - 8, 8, 8);
        rcSrc = MakeRectWH(0, 16, 8, 8);
        m_pSurface->CopyFrom(m_pFrameSurface, &rcDest, &rcSrc);

        rcDest = MakeRectWH(pos.x + sizeBalloon.cx - 8, pos.y + sizeBalloon.cy - 8, 8, 8);
        rcSrc = MakeRectWH(16, 16, 8, 8);
        m_pSurface->CopyFrom(m_pFrameSurface, &rcDest, &rcSrc);

        rcDest = MakeRectWH(pos.x + 8, pos.y, sizeBalloon.cx - 16, 8);
        rcSrc = MakeRectWH(8, 0, 8, 8);
        m_pSurface->CopyFrom(m_pFrameSurface, &rcDest, &rcSrc);

        OffsetRectY(rcDest, sizeBalloon.cy - 8);
        OffsetRectY(rcSrc, 16);
        m_pSurface->CopyFrom(m_pFrameSurface, &rcDest, &rcSrc);

        rcDest = MakeRectWH(pos.x, pos.y + 8, 8, sizeBalloon.cy - 16);
        rcSrc = MakeRectWH(0, 8, 8, 8);
        m_pSurface->CopyFrom(m_pFrameSurface, &rcDest, &rcSrc);

        OffsetRectX(rcDest, sizeBalloon.cx - 8);
        OffsetRectX(rcSrc, 16);
        m_pSurface->CopyFrom(m_pFrameSurface, &rcDest, &rcSrc);

        rcDest = MakeRectWH(pos.x + 8, pos.y + 8, sizeBalloon.cx - 16, sizeBalloon.cy - 16);
        CSurface_FillRectColor(m_pSurface, &rcDest, 0x00FFFFFF);

        m_pSurface->CopyFrom(m_pFrameSurface, &rcJoinDest, &rcJoinSrc);

        CSurfaceTextArea cWriter(m_pSurface);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&sizeBalloonFont_));
        cWriter.SetTextColor(dwColor);
        cWriter.SetMargin(reinterpret_cast<const CSize*>(&sizeBalloonPitch_));
        cWriter.SetRect(MakeRectSize(pos + AS_PT(MakeSize(4, 4)) + sizeBalloonMargin_ / 2, AS_PT(sizeText)));
        cWriter.DrawText(pszText, FALSE, NULL);
        Attach(rcDestArea, nPriority, &rcVisible);
        SetVisible(TRUE);
    }
}

// FUNCTION: DK4HD 0x1400397f0
void CSmokeManager::StartNext() {
    ESmoke eShortLifeSmoke = SMOKE_NONE;
    ESmoke eSmoke = FindFreeSmoke(&eShortLifeSmoke);
    if (eSmoke == SMOKE_NONE) {
        m_apSmoke[eShortLifeSmoke]->Detach();
        eSmoke = eShortLifeSmoke;
    }
    m_apSmoke[eSmoke]->Show(m_aQueue[m_nReadIdx]);
    m_nReadIdx = GetNextSmokeQueueIndex(m_nReadIdx);
}

// FUNCTION: DK4HD 0x140039910
int CBalloon::Suspend() {
    Detach();
    return m_nHideCount++;
}

// FUNCTION: DK4HD 0x140039980
int CBalloon::Resume() {
    Detach();
    return --m_nHideCount;
}

// FUNCTION: DK4HD 0x1400399e0
static POINT CalcBalloonPos(int nDir, const RECT& rcTarget, const SIZE& sizeBalloon) {
    POINT pos;
    SIZE sizeArea = GetRectSize(rcTarget);
    switch (nDir) {
    case 1:
        pos.x = (sizeArea.cx - sizeBalloon.cx) / 2 + rcTarget.left;
        pos.y = rcTarget.top - sizeBalloon.cy;
        break;
    case 0:
        pos.x = rcTarget.left - sizeBalloon.cx;
        pos.y = (sizeArea.cy - sizeBalloon.cy) / 2 + rcTarget.top;
        break;
    case 2:
        pos.x = rcTarget.left + sizeArea.cx;
        pos.y = (sizeArea.cy - sizeBalloon.cy) / 2 + rcTarget.top;
        break;
    default:
        pos.x = (sizeArea.cx - sizeBalloon.cx) / 2 + rcTarget.left;
        pos.y = rcTarget.top + sizeArea.cy;
        break;
    }
    return pos;
}

// FUNCTION: DK4HD 0x140039bb0
static int InvertBalloonDir(int nDir) {
    switch (nDir) {
    case 1:
        return 3;
    case 3:
        return 1;
    case 0:
        return 2;
    default:
        return 0;
    }
}

// FUNCTION: DK4HD 0x140039c20
CFont* GetFontInstance() {
    static CFont s_Font;
    return &s_Font;
}

// FUNCTION: DK4HD 0x140039cc0
static EBarmaid& operator++(EBarmaid& e) {
    e = (EBarmaid)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140039cf0
const SBarmaid* GetBarmaid(EBarmaid eBarmaid) {
    return &g_aBarmaid[eBarmaid];
}

// FUNCTION: DK4HD 0x140039d20
const SBarmaid* FindBarmaidByTown(int nTown) {
    for (EBarmaid eBarmaid = BARMAID_0; eBarmaid < BARMAID_MAX; ++eBarmaid) {
        if (g_aBarmaid[eBarmaid].m_byTown == nTown) {
            return &g_aBarmaid[eBarmaid];
        }
    }
    return NULL;
}
