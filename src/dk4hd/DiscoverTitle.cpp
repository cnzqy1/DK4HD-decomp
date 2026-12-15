#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x144297848
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#include "DiscoverTitle.h"
#include "Base/DisplayManager.h"

enum EVillage {
    VILLAGE_MIN = 0,
    NUM_VILLAGE = 0x18,
};

enum EVillageBlindArea {
    VILLAGEBLINDAREA_MIN = 0,
    NUM_VILLAGEBLINDAREA = 2,
};

enum EItem {
    INVALID_ITEM = 0xE8,
};

struct SPoint {
    int32_t x;
    int32_t y;
};

class CVillage {
public:
    int IsDiscovered() const;
    int GetAreaRect(int nIndex, SPoint* pMin, SPoint* pMax) const; // 0x1402a0220
};

class CVillageElement {
public:
    CVillage* GetAt(int eVillage);
};

class CPerson;
class CPlayerPerson {
public:
    EItem GetBaseProofItem() const; // 0x1401e08b0
    int GetDiscoverItem(int eSeaArea) const; // 0x1400b4fd0
};

struct SSeaAreaData {
    CRect GetRect() const; // 0x1400b5020

    uint8_t m_pad00[8];
    int32_t m_nLeft;   // +0x08
    int32_t m_nTop;    // +0x0C
    int32_t m_nRight;  // +0x10
    int32_t m_nBottom; // +0x14
};

class CSound {
public:
    int PauseBgm();                                           // 0x140241a70
    void PauseEnv();                                          // 0x140241c00
    void PlaySe(int nId, int nArg2, int nArg3, float fArg4);  // 0x140241d80
    void StopSe(int nId, int nArg2);                          // 0x140243100
    int ResumeBgm();                                          // 0x140242b50
    void ResumeEnv();                                         // 0x140242ce0
};

extern CSound g_Sound;

extern RECT ScaleRect(RECT rc, int bScale);
extern POINT ScalePoint(POINT pt, int bScale);
extern POINT operator/(const SIZE& a, int d);                 // 0x140033f30
extern BOOL CalcClippedSubRect(const RECT& rc1, const RECT& rcSub1, const RECT& rc2, RECT* pOut); // 0x14003bed0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);            // 0x140034dc0
extern CPerson* GetPlayerPersonLocal();                       // 0x14009bde0
extern const SSeaAreaData* GetSeaAreaMapData(int eSeaArea);   // 0x14020c430
extern CVillageElement* GetVillageElement();
extern EItem DoItemInformation(const EItem* peItem, int nCount, int nArg3, const POINT* pPos, int nPriority); // 0x140130bd0

int ShowItemInfo(int eItem, const POINT* pPos, int nPriority);
CVillage* GetVillage(EVillage eVillage);
static EVillage& operator++(EVillage& e);
static EVillageBlindArea& operator++(EVillageBlindArea& e);

// FUNCTION: DK4HD 0x1400b28b0
CDiscoverTitleMiniMap::CDiscoverTitleMiniMap() {
    m_pSurfFront = 0;
    m_pSurfBack = 0;
    m_pSurfFull = 0;
    m_nStep = 0;
}

// FUNCTION: DK4HD 0x1400b2950
CDiscoverTitleView::CDiscoverTitleView() {
    m_pMapSurf = 0;
    m_pBgSurf = 0;
    m_pMiniMap = 0;
    m_cAngle.Set(0);
    m_nAngleSpeed = 0x40;
    m_nZoomStep = 1;
}

// FUNCTION: DK4HD 0x1400b2a90
CDiscoverTitleMiniMap::~CDiscoverTitleMiniMap() {
}

// FUNCTION: DK4HD 0x1400b2ae0
CDiscoverTitleView::~CDiscoverTitleView() {
}

// FUNCTION: DK4HD 0x1400b2b70
int CAngle::Get() const {
    return m_byAngle;
}

// FUNCTION: DK4HD 0x1400b2b90
static EVillage& operator++(EVillage& e) {
    e = (EVillage)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400b2bc0
static EVillageBlindArea& operator++(EVillageBlindArea& e) {
    e = (EVillageBlindArea)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1400b2bf0
void CAngle::operator+=(int nDelta) {
    m_byAngle = (uint8_t)(m_byAngle + nDelta);
}

// FUNCTION: DK4HD 0x1400b2d20
BOOL CDiscoverTitleMiniMap::Create(int eSeaArea, const CRect& rc) {
    m_rcDest = rc;
    SIZE ptMiniMapSize = GetRectSize(rc);

    m_pSurfFront = new CSurface();
    m_pSurfFront->Create((const CSize*)&ptMiniMapSize);

    m_pSurfBack = new CSurface();
    m_pSurfBack->Create((const CSize*)&ptMiniMapSize);

    m_pSurfFull = new CSurface();
    m_pSurfFull->LoadFromFile("RouteMap.dk4", eSeaArea, 0, 0);

    CSurface* pFlipSurf = new CSurface();
    pFlipSurf->LoadFromFile("RouteMap.dk4", eSeaArea, 1, 0);

    m_pSurfFront->CopyFrom(m_pSurfFull, 0, 0);
    m_pSurfBack->CopyFrom(pFlipSurf, 0, 0);

    if (pFlipSurf) {
        pFlipSurf->Release();
        delete pFlipSurf;
        pFlipSurf = 0;
    }

    Attach(0x190);
    return 1;
}

// FUNCTION: DK4HD 0x1400b3150
BOOL CDiscoverTitleView::Create(int eSeaArea) {
    if (!CView::Create(0, NULL)) {
        return 0;
    }

    static_cast<RECT&>(m_rcDest) = ScaleRect(RECT{ 0, 0, 0x780, 0x438 }, 1);
    static_cast<RECT&>(m_rcMap) = ScaleRect(RECT{ 0x160, 0x7C, 0x620, 0x39C }, 1);

    SIZE ptSize = GetRectSize(m_rcMap);

    RECT rcFrame = ScaleRect(RECT{ 0x13A, 0x58, 0x648, 0x3C8 }, 1);

    SIZE ptBGSize = GetRectSize(m_rcDest);

    m_pBgSurf = new CSurface();
    m_pBgSurf->Create((const CSize*)&ptBGSize);
    m_pBgSurf->LoadG1TEx("InfoBox2.dk4", 8, 0, 0, 0, 0);
    m_pBgSurf->LoadG1TEx("RouteFrm.dk4", 0, &rcFrame, 0, 0, 0);

    m_pMapSurf = new CSurface();
    m_pMapSurf->Create((const CSize*)&ptSize);

    CSurface* pWorldMap = new CSurface();
    pWorldMap->LoadFromFile("RouteMap.dk4", 7, 0, 0);
    ptSize = pWorldMap->GetSize();

    for (EVillage eVillage = VILLAGE_MIN; eVillage < NUM_VILLAGE; ++eVillage) {
        CVillage* pVillage = GetVillage(eVillage);
        SPoint sCrustPoint;
        SPoint sCrustSize;
        for (EVillageBlindArea eBlindArea = VILLAGEBLINDAREA_MIN; eBlindArea < NUM_VILLAGEBLINDAREA; ++eBlindArea) {
            if (!pVillage->IsDiscovered() && pVillage->GetAreaRect(eBlindArea, &sCrustPoint, &sCrustSize)) {
                CRect rc;
                rc.left   = MulDiv(sCrustPoint.x, ptSize.cx, 0x9C40);
                rc.top    = MulDiv(sCrustPoint.y, ptSize.cy, 0x4E20);
                rc.right  = MulDiv(sCrustPoint.x + sCrustSize.x, ptSize.cx, 0x9C40);
                rc.bottom = MulDiv(sCrustPoint.y + sCrustSize.y, ptSize.cy, 0x4E20);
                CSurface_FillRectColor(pWorldMap, &rc, 0);
            }
        }
    }

    m_pMapSurf->CopyFrom(pWorldMap, 0, 0);
    if (pWorldMap) {
        pWorldMap->Release();
        delete pWorldMap;
        pWorldMap = 0;
    }

    m_rcArea = GetSeaAreaMapData(eSeaArea)->GetRect();
    m_rcArea.left   = MulDiv(m_rcArea.left,   GetRectWidth(m_rcMap),  0x9C40);
    m_rcArea.top    = MulDiv(m_rcArea.top,    GetRectHeight(m_rcMap), 0x4E20);
    m_rcArea.right  = MulDiv(m_rcArea.right,  GetRectWidth(m_rcMap),  0x9C40);
    m_rcArea.bottom = MulDiv(m_rcArea.bottom, GetRectHeight(m_rcMap), 0x4E20);

    m_rcArea.left   += m_rcMap.left;
    m_rcArea.right  += m_rcMap.left;
    m_rcArea.top    += m_rcMap.top;
    m_rcArea.bottom += m_rcMap.top;

    m_pMiniMap = new CDiscoverTitleMiniMap();
    m_pMiniMap->Create(eSeaArea, m_rcArea);

    Attach(0x18F);
    Open();
    Invalidate();
    return 1;
}

// FUNCTION: DK4HD 0x1400b3d80
void CDiscoverTitleMiniMap::Destroy() {
    CFlatSimpleSprite::Invalidate();
    Detach();
    if (m_pSurfFront) {
        m_pSurfFront->Release();
        delete m_pSurfFront;
        m_pSurfFront = 0;
    }
    if (m_pSurfBack) {
        m_pSurfBack->Release();
        delete m_pSurfBack;
        m_pSurfBack = 0;
    }
    if (m_pSurfFull) {
        m_pSurfFull->Release();
        delete m_pSurfFull;
        m_pSurfFull = 0;
    }
}

// FUNCTION: DK4HD 0x1400b3fc0
void CDiscoverTitleView::Release() {
    CFlatSimpleSprite::Invalidate();
    Detach();
    CView::Release();
    if (m_pMapSurf) {
        m_pMapSurf->Release();
        delete m_pMapSurf;
        m_pMapSurf = 0;
    }
    if (m_pMiniMap) {
        m_pMiniMap->Destroy();
        delete m_pMiniMap;
        m_pMiniMap = 0;
    }
    if (m_pBgSurf) {
        m_pBgSurf->Release();
        delete m_pBgSurf;
        m_pBgSurf = 0;
    }
}

// FUNCTION: DK4HD 0x1400b4260
void ShowDiscoverTitle(int eSeaArea) {
    g_DisplayManager.PushSpriteScreen(NULL);
    g_Sound.PauseBgm();
    g_Sound.PauseEnv();
    g_Sound.PlaySe(0x33, 2, 1, 0.0f);

    CDiscoverTitleView* pView = new CDiscoverTitleView();
    if (pView->Create(eSeaArea)) {
        pView->Modal(0);
        POINT size = ScalePoint(POINT{ 0x28C, 0x294 }, 1);
        POINT sizeFullScreen = ScalePoint(POINT{ 0x780, 0x438 }, 1);
        POINT pos = (*reinterpret_cast<const SIZE*>(&(const POINT&)(sizeFullScreen - size))) / 2;
        ShowItemInfo(reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->GetDiscoverItem(eSeaArea), &pos, 0x191);
        pView->Release();
    }
    delete pView;

    g_Sound.StopSe(0x33, 0);
    g_Sound.ResumeBgm();
    g_Sound.ResumeEnv();
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x1400b45b0
int ShowItemInfo(int eItem, const POINT* pPos, int nPriority) {
    return (int)DoItemInformation(reinterpret_cast<const EItem*>(&eItem), 1, 0, pPos, nPriority);
}

// FUNCTION: DK4HD 0x1400b4610
BOOL CDiscoverTitleMiniMap::Draw(CRenderTarget* pTarget) {
    BOOL bRet = 0;
    CRect rcDest;
    CRect rcSrc;
    if (m_bSpinning) {
        if (m_rcDest.left == m_rcDest.right) {
            return 0;
        }
        if (pTarget->IntersectClipRect(m_rcDest, &rcDest)) {
            if (CalcClippedSubRect(m_rcDest, rcDest, m_pSurfFront->GetRect(), &rcSrc)) {
                bRet = pTarget->Blt(m_bFlip ? m_pSurfBack : m_pSurfFront, &rcDest, &rcSrc, 0x1000000, 0);
            }
        }
    } else {
        if (pTarget->IntersectClipRect(m_rcDest, &rcDest)) {
            if (m_nStep < 4) {
                ++m_nStep;
                if (CalcClippedSubRect(m_rcDest, rcDest, m_pSurfFront->GetRect(), &rcSrc)) {
                    bRet = pTarget->Blt(m_pSurfFront, &rcDest, &rcSrc, 0x1000000, 0);
                }
            } else {
                if (CalcClippedSubRect(m_rcDest, rcDest, m_pSurfFull->GetRect(), &rcSrc)) {
                    bRet = pTarget->Blt(m_pSurfFull, &rcDest, &rcSrc, 0x1000000, 0);
                }
            }
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1400b49e0
BOOL CDiscoverTitleView::Draw(CRenderTarget* pTarget) {
    CRect rcDest;
    BOOL bRet = 0;
    if (pTarget->IntersectClipRect(m_rcDest, &rcDest)) {
        CRect rcSrc;
        if (CalcClippedSubRect(m_rcDest, rcDest, m_pBgSurf->GetRect(), &rcSrc)) {
            bRet = pTarget->Blt(m_pBgSurf, &rcDest, &rcSrc, 0x1000000, 0);
        }
    }
    if (pTarget->IntersectClipRect(m_rcMap, &rcDest)) {
        CRect rcSrc;
        if (CalcClippedSubRect(m_rcMap, rcDest, m_pMapSurf->GetRect(), &rcSrc)) {
            bRet = pTarget->Blt(m_pMapSurf, &rcDest, &rcSrc, 0x1000000, 0);
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x1400b4c50
void CDiscoverTitleView::Update() {
    CRect rcMiniMap;
    if (m_nAngleSpeed >= 8) {
        int nCenterX = (m_rcArea.right + m_rcArea.left) / 2;
        int nHalfW   = (m_rcArea.right - m_rcArea.left) / 2;
        rcMiniMap.top = m_rcArea.top;
        rcMiniMap.bottom = m_rcArea.bottom;
        rcMiniMap.left  = nCenterX - (m_cAngle.Cos256() * nHalfW) / 256;
        rcMiniMap.right = nCenterX + (m_cAngle.Cos256() * nHalfW) / 256;
        m_cAngle += m_nAngleSpeed;
        if (m_cAngle.Get() == 0 && m_nAngleSpeed >= 8) {
            m_nAngleSpeed >>= 1;
        }
        m_pMiniMap->SetAnimRect(rcMiniMap, 1);
    } else if (m_nZoomStep <= 20) {
        rcMiniMap.left   = (m_rcMap.left   * m_nZoomStep + m_rcArea.left   * (20 - m_nZoomStep)) / 20;
        rcMiniMap.top    = (m_rcMap.top    * m_nZoomStep + m_rcArea.top    * (20 - m_nZoomStep)) / 20;
        rcMiniMap.right  = (m_rcMap.right  * m_nZoomStep + m_rcArea.right  * (20 - m_nZoomStep)) / 20;
        rcMiniMap.bottom = (m_rcMap.bottom * m_nZoomStep + m_rcArea.bottom * (20 - m_nZoomStep)) / 20;
        if (m_nZoomStep <= 20) {
            ++m_nZoomStep;
        }
        m_pMiniMap->SetAnimRect(rcMiniMap, 0);
    }
    if (m_nZoomStep > 20) {
        EndModal(1, 1);
    }
}

// FUNCTION: DK4HD 0x1400b4fd0
int CPlayerPerson::GetDiscoverItem(int eSeaArea) const {
    return (int)GetBaseProofItem() + eSeaArea;
}

// FUNCTION: DK4HD 0x1400b5020
CRect SSeaAreaData::GetRect() const {
    CRect rc;
    rc.left = m_nLeft;
    rc.top = m_nTop;
    rc.right = m_nRight;
    rc.bottom = m_nBottom;
    return rc;
}

// FUNCTION: DK4HD 0x1400b5110
CVillage* GetVillage(EVillage eVillage) {
    return GetVillageElement()->GetAt(eVillage);
}

// FUNCTION: DK4HD 0x1400b5150
BOOL CDiscoverTitleView::IsModalBarrier() {
    return 1;
}

// FUNCTION: DK4HD 0x1400b5160
void CDiscoverTitleMiniMap::SetAnimRect(const CRect& rc, int bSpinning) {
    Invalidate();
    m_rcDest = rc;
    m_bSpinning = bSpinning;
    if (m_bSpinning) {
        m_bFlip = (m_rcDest.left > m_rcDest.right) ? 1 : 0;
        if (m_bFlip) {
            int nTmp = m_rcDest.left;
            m_rcDest.left = m_rcDest.right;
            m_rcDest.right = nTmp;
        }
    }
    Invalidate();
}

// 0x1400b5280 is CCrewData::CCrewData (DivideCrew.cpp)
