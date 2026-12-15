#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x144297e80
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#include "EventAnimation.h"
#include "Base/InputManager.h"
#include "Base/MainWindow.h"
#include "Base/Config.h"
extern CConfig g_Config; // 0x144296780
#include "Sound.h"
#include <cmath>
#include <string.h>

#pragma warning(disable: 4250) // inherits via dominance

// =========================================================================
// External declarations and helper proxies
// =========================================================================

extern HACCEL g_hAccel;     // 0x140696708
extern CSound g_Sound;      // 0x14429f990

class CPerson {
public:
    // FUNCTION: DK4HD 0x1400d6170
    BYTE GetBustupId() const {
        return m_byBustup;
    }

    uint8_t m_abPad00[0x28]; // +0x00
    BYTE    m_byBustup;        // +0x28
};
extern CPerson* GetPerson(int nId); // 0x14002fdc0

class CViewManager {
public:
    BOOL DispatchInput(); // 0x14029ec70

    // FUNCTION: DK4HD 0x1400d6330
    DWORD GetTick() {
        return (DWORD)(GetTickCount64() % 0x100000000ULL);
    }
};
extern CViewManager g_ViewManager; // 0x1442a9650

enum EItem : int;
enum ETown : int;

// FUNCTION: DK4HD 0x1400d6b10
BOOL CDInputManager::IsRButtonDown() const {
    return m_bRButton;
}

extern CInputManager g_DInputManager; // 0x1442968f0

class CDk4Game {
public:
    BOOL IsRunning() const; // 0x1400a8ba0
    // FUNCTION: DK4HD 0x1400d6b80
    void RequestQuit() {
        m_nState = 5;
    }

    uint8_t m_abPad00[0x88]; // +0x00
    int32_t m_nState;        // +0x88
};
extern CDk4Game g_Dk4Game; // 0x1442988f0

class CDk4Mouse {
public:
    void* GetMouseTexture(); // 0x14003e810
};

// FUNCTION: DK4HD 0x1400d87a0
inline void CTextArea::SetAlign(int nAlign) {
    m_nAlign = nAlign;
}

// FUNCTION: DK4HD 0x1400d87c0
inline void CTextArea::SetPosXY(int nX, int nY) {
    m_ptPos.x = nX;
    m_ptPos.y = nY;
}

// External game / Base helpers
extern POINT ScalePoint(POINT pt, BOOL bScale);                                                     // 0x14002efa0
extern RECT  ScaleRect(RECT rc, BOOL bScale);                                                       // 0x14002f050
extern RECT  MakeRectLTRB(int nLeft, int nTop, int nRight, int nBottom);                            // 0x1400307c0
extern BOOL  CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);             // 0x140034dc0
extern SIZE  MakeSize(int nCx, int nCy);                                                            // 0x1400360c0
extern RECT  MakeRectFromSize(const SIZE& rSize);                                                   // 0x140036130
extern void  CSurfaceBase_SetAlpha(CSurfaceBase* pThis, int nAlpha);                                // 0x140036d60
extern BOOL  CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback);   // 0x140036de0
extern RECT  CalcAspectFitRect(const SIZE& rSizeSrc, const RECT& rArea, DWORD dwScale);             // 0x14003bac0
extern void* KtglLoadLinkBinEntry(const char* pszPath, int nEntryIdx, void* pBuf, int nMaxSize);    // 0x140053b60
extern BOOL  operator==(const SIZE& a, const SIZE& b);                                              // 0x14005ff30
extern void  DrawItemInformation(CSurface* pSurface, EItem nItem, BOOL bScale, int nOffsetX);       // 0x140131b20
extern int   GetCrtRandMod(int nMod);                                                               // 0x140140ab0
extern void  ExpandMessageText(char* pszDst, const char* pszSrc, CPerson* pSpeaker);                // 0x140145190
extern void  DrawRemainsImage(CSurface* pSurface, int nRemainsIdx, int bDrawFrame);                 // 0x1401ef1c0
extern void  LoadTownBackground(CSurfaceBase* pSurface, ETown nTown, int nMapPoint,
                                const RECT* pDstRect, const RECT* pSrcRect);                        // 0x14026dbc0

// Minimal CEvent layout for CEvent methods defined in EventAnimation.cpp
class CSaveObject {
public:
    virtual ~CSaveObject();
};
static_assert(sizeof(CSaveObject) == 0x08, "CSaveObject size");

class CEventSeeker {
public:
    virtual ~CEventSeeker();
    uint8_t m_pad08[0x38];
};
static_assert(sizeof(CEventSeeker) == 0x40, "CEventSeeker size");

class CEvent : public CSaveObject, public CEventSeeker, public CEventStillManager {
public:
    void PlayEventAnimation(int nAnimId);                                          // 0x1400c9bd0
    void SetBgColor(COLORREF cr, const SDispState* pDisp, BOOL bClearStills);      // 0x1400cae80
    void ClearBack(const SDispState* pDisp);                                       // 0x1400cb170
    void ShowBackVillage(int nCgId, const SDispState* pDisp);                      // 0x1400d3770
    void ShowBackSeaArea(int nRemainId, const SDispState* pDisp);                  // 0x1400d3a40
    void ShowBackTown(int nTown, int nMapPoint, const SDispState* pDisp);          // 0x1400d3d10
    void ShowStill(const SStillInformation* pInfo, const SDispState* pDisp);       // 0x1400d4430
    void ShowStripe(const SStripeState* pStripe);                                  // 0x1400dccd0

    uint8_t         m_abPad60[0x78]; // +0x60..+0xD7
    CSurfaceSprite* m_pBackSprite;   // +0xD8
    uint8_t         m_abPadE0[0x08]; // +0xE0..+0xE7
};
static_assert(sizeof(CEvent) == 0xE8, "CEvent size");
static_assert(offsetof(CEvent, m_pBackSprite) == 0xD8, "CEvent::m_pBackSprite offset");

// =========================================================================
// Static constants and data tables
// =========================================================================

// GLOBAL: DK4HD 0x140544f98
static const SIZE s_szBustup = { 320, 416 };

// GLOBAL: DK4HD 0x140544fa0
// The original shares the two Win32 views of the same zero coordinates.
static const union {
    POINT point;
    SIZE size;
} s_zero = { { 0, 0 } };

// GLOBAL: DK4HD 0x140544fb0
static const SIZE s_szItemInfo = { 652, 656 };

// GLOBAL: DK4HD 0x140684c20
static const char* s_apszEventBgFile[8] = {
    "EventBG1.dk4",
    "EventBG2.dk4",
    "EventBG3.dk4",
    "EventBG4.dk4",
    "EventBG5.dk4",
    "EventBG6.dk4",
    "EventBG7.dk4",
    "EventBG8.dk4",
};

// =========================================================================
// Static helper functions
// =========================================================================

// FUNCTION: DK4HD 0x1400d6190
int GetBustupIndex(BYTE byFace) {
    if (byFace >= 0 && byFace < 0xD3) {
        return byFace;
    }
    return 0xAA;
}

// FUNCTION: DK4HD 0x1400d6b30
static BOOL IsTransparentStillType(int nType) {
    switch (nType) {
    case 2:
        return TRUE;
    default:
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x1400df880
static POINT CalcStillPos(const SIZE* pSize, const SStillInformation* pInfo) {
    POINT pos = s_zero.point;
    if (pInfo->IsPresetPos()) {
        int nAlignX = 1;
        int nAlignY = 1;
        switch (pInfo->GetPosCode()) {
        case 5:
            break;
        case 1:
            nAlignX = 0;
            nAlignY = 2;
            break;
        case 2:
            nAlignY = 2;
            break;
        case 3:
            nAlignX = 2;
            nAlignY = 2;
            break;
        case 4:
            nAlignX = 0;
            break;
        case 6:
            nAlignX = 2;
            break;
        case 7:
            nAlignX = 0;
            nAlignY = 0;
            break;
        case 8:
            nAlignY = 0;
            break;
        case 9:
            nAlignX = 2;
            nAlignY = 0;
            break;
        }
        CSize sizePrimary = g_DisplayManager.GetPrimarySize();
        int nUnused54 = 0;
        int nUnused58 = 0;
        (void)nUnused54;
        (void)nUnused58;
        POINT disPoint = s_zero.point;
        switch (pInfo->GetType()) {
        case 0:
            disPoint.y = 0x92;
            break;
        case 1:
            disPoint.y = 0xD2;
            break;
        case 3:
            disPoint.y = 0x8C;
            break;
        }
        disPoint = ScalePoint(disPoint, TRUE);
        if (nAlignX == 0) {
            pos.x = 0;
        } else if (nAlignX == 2) {
            pos.x = sizePrimary.cx - pSize->cx;
        } else {
            pos.x = (sizePrimary.cx - pSize->cx) / 2 - disPoint.x;
        }
        if (nAlignY == 0) {
            pos.y = 0;
        } else if (nAlignY == 2) {
            pos.y = sizePrimary.cy - pSize->cy;
        } else {
            pos.y = (sizePrimary.cy - pSize->cy) / 2 - disPoint.y;
        }
    } else {
        pos = *pInfo->GetPos();
    }
    return pos;
}

// =========================================================================
// SStillKey / SStillInformation / SEventBgFile
// =========================================================================

// FUNCTION: DK4HD 0x1400c90c0
SStillKey::SStillKey(int nType, int nId) {
    m_nType = nType;
    m_nId = nId;
}

// FUNCTION: DK4HD 0x1400c9690
BOOL SStillKey::operator==(const SStillKey& rOther) const {
    return (rOther.m_nType == m_nType && rOther.m_nId == m_nId);
}

// FUNCTION: DK4HD 0x1400dfbd0
SStillInformation::SStillInformation(int nType, int nId, int nX, int nY)
    : SStillKey(nType, nId) {
    m_bUsePresetPos = FALSE;
    m_ptPos.x = nX;
    m_ptPos.y = nY;
}

// FUNCTION: DK4HD 0x1400dfc60
SStillInformation::SStillInformation(int nType, int nId, int nPosCode)
    : SStillKey(nType, nId) {
    m_bUsePresetPos = TRUE;
    m_nPosCode = nPosCode;
}

// FUNCTION: DK4HD 0x1400c9360
SEventBgFile::SEventBgFile(int nCgId) {
    const int nPerFile = 50;
    const int nMaxFiles = 8;
    (void)nMaxFiles;
    int nFile = nCgId / nPerFile;
    m_pszFile = s_apszEventBgFile[nFile];
    m_nIndex = nCgId % nPerFile;
}

// =========================================================================
// LoadEventCgSurface
// =========================================================================

// FUNCTION: DK4HD 0x1400d4000
void LoadEventCgSurface(CSurfaceBase* pSurf, int nCgId) {
    SEventBgFile sEventBG(nCgId);
    CSurface* pTemp = new CSurface();
    pTemp->LoadFromFile(sEventBG.m_pszFile, sEventBG.m_nIndex, 0, 0);
    SIZE sizeBitmap = pTemp->GetSize();
    SIZE sizeSurface = pSurf->GetSize();
    if (pTemp != NULL) {
        pTemp->Release();
        delete pTemp;
        pTemp = NULL;
    }
    if (sizeBitmap == sizeSurface) {
        pSurf->LoadG1TEx(sEventBG.m_pszFile, sEventBG.m_nIndex, NULL, NULL, 0, 0);
    } else if (sizeSurface.cx <= sizeBitmap.cx && sizeSurface.cy <= sizeBitmap.cy) {
        RECT rcBitmap = MakeRectFromSize(sizeSurface);
        pSurf->LoadG1TEx(sEventBG.m_pszFile, sEventBG.m_nIndex, NULL, &rcBitmap, 0, 0);
    } else {
        CSurface_FillRectColor((CSurface*)pSurf, NULL, 0);
        RECT rcDst = CalcAspectFitRect(sizeBitmap, MakeRectFromSize(sizeSurface), 100);
        pSurf->LoadG1TEx(sEventBG.m_pszFile, sEventBG.m_nIndex, &rcDst, NULL, 0, 0);
    }
}

// =========================================================================
// CEventStill & CEventStillManager
// =========================================================================

// FUNCTION: DK4HD 0x1400c9010
CEventStill::CEventStill()
    : m_sKey(5, -1) {
    m_pSprite = NULL;
    m_pSrcSurface = NULL;
}

// FUNCTION: DK4HD 0x1400c9490
CEventStill::~CEventStill() {
    Detach();
    Release();
}

// FUNCTION: DK4HD 0x1400cc1c0
BOOL CEventStill::Create(const SStillInformation* pInfo) {
    m_sKey = *pInfo;
    BOOL bOk = FALSE;
    m_pSrcSurface = new CSurface();
    switch (m_sKey.GetType()) {
    case 0: {
        int nItemId = pInfo->GetId();
        if (nItemId >= 0 && nItemId < 0xE7) {
            SIZE size = s_szItemInfo;
            size.cx += 8;
            size.cy += 4;
            m_pSrcSurface->Create((const CSize*)&size);
            CSurface_FillRectColor(m_pSrcSurface, NULL, 0xFF00FF);
            DrawItemInformation(m_pSrcSurface, (EItem)nItemId, FALSE, 4);
            bOk = TRUE;
        }
        break;
    }
    case 1: {
        int nPersonId = pInfo->GetId();
        if (nPersonId >= 0 && nPersonId < 0xEB) {
            CPerson* pPerson = GetPerson(nPersonId);
            SIZE size = s_szBustup;
            RECT rc = MakeRectSize(s_zero.point, *(const POINT*)&size);
            size.cy += 4;
            m_pSrcSurface->Create((const CSize*)&size);
            CSurface_FillRectColor(m_pSrcSurface, NULL, 0xFF00FF);
            m_pSrcSurface->LoadG1TEx("mainbox.dk4", 7, &rc, NULL, 0, 0);
            m_pSrcSurface->LoadG1TEx("bustup.dk4", GetBustupIndex(pPerson->GetBustupId()), &rc, NULL, 0, 0);
            m_pSrcSurface->LoadG1TEx("mainbox.dk4", 0, &rc, NULL, 0, 0);
            bOk = TRUE;
        }
        break;
    }
    case 2: {
        m_pSrcSurface->Create((const CSize*)&MakeSize(20, 20));
        CSurface_FillRectColor(m_pSrcSurface, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(m_pSrcSurface, &s_zero.point, -1);
        bOk = TRUE;
        break;
    }
    case 3: {
        SIZE size = MakeSize(0x200, 0x280);
        RECT rc = MakeRectSize(s_zero.point, *(const POINT*)&size);
        size.cx += 8;
        m_pSrcSurface->Create((const CSize*)&size);
        CSurface_FillRectColor(m_pSrcSurface, NULL, 0xFF00FF);
        m_pSrcSurface->LoadG1TEx("EvItem.dk4", pInfo->GetId(), &rc, NULL, 0, 0);
        bOk = TRUE;
        break;
    }
    }
    m_pSprite = new CSurfaceSprite();
    m_pSprite->Create((const CSize*)&m_pSrcSurface->GetSize());
    m_pSprite->FillRect(NULL, 0xFF00FF);
    return bOk;
}

// FUNCTION: DK4HD 0x1400ce920
void CEventStill::Release() {
    if (m_pSrcSurface != NULL) {
        m_pSrcSurface->Release();
        delete m_pSrcSurface;
        m_pSrcSurface = NULL;
    }
    if (m_pSprite != NULL) {
        m_pSprite->Release();
        delete m_pSprite;
        m_pSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x1400d6380
SIZE CEventStill::GetSize() const {
    if (m_pSprite != NULL) {
        return m_pSprite->GetSize();
    }
    return s_zero.size;
}

// FUNCTION: DK4HD 0x1400d68b0
void CEventStill::Attach(const POINT* pPos, int nPriority) {
    if (m_pSprite != NULL) {
        SIZE size = *(const SIZE*)&ScalePoint(*(const POINT*)&m_pSprite->GetSize(), TRUE);
        RECT rcDest = MakeRectSize(*pPos, *(const POINT*)&size);
        m_pSprite->Attach(rcDest, nPriority, NULL);
    }
}

// FUNCTION: DK4HD 0x1400d90f0
void CEventStill::Show(const SDispState* pDisp) {
    if (pDisp->m_nParam2 == 4) {
        m_pSprite->CopyFrom(m_pSrcSurface, NULL, NULL);
    } else {
        CEventBackEffect cEventEffect;
        cEventEffect.SetDestSprite(m_pSprite);
        cEventEffect.SetSrcSurface(m_pSrcSurface);
        cEventEffect.DoEffect(pDisp);
    }
    if (!IsTransparentStillType(m_sKey.GetType())) {
        m_pSprite->ClearColorKey();
    }
}

// FUNCTION: DK4HD 0x1400de810
void CEventStill::Detach() {
    if (m_pSprite != NULL) {
        m_pSprite->Detach();
    }
}

// FUNCTION: DK4HD 0x1400c9100
CEventStillManager::CEventStillManager() {
}

// FUNCTION: DK4HD 0x1400c9510
CEventStillManager::~CEventStillManager() {
    ClearAll();
}

// FUNCTION: DK4HD 0x1400c9a20
CEventStill* CEventStillManager::AddStill(const SStillInformation* pInfo, const SDispState* pDisp, int nPriority) {
    CEventStill* pStill = new CEventStill();
    pStill->Create(pInfo);
    SIZE tempPoint = *(const SIZE*)&ScalePoint(*(const POINT*)&pStill->GetSize(), TRUE);
    POINT pos = CalcStillPos(&tempPoint, pInfo);
    pStill->Attach(&pos, nPriority);
    pStill->Show(pDisp);
    AddHead(pStill);
    return pStill;
}

// FUNCTION: DK4HD 0x1400cac10
void CEventStillManager::ClearAll() {
    CEventStill* p = (CEventStill*)GetHead();
    while (p != NULL) {
        RemoveLink(p);
        p->Detach();
        p->Release();
        delete p;
        p = (CEventStill*)GetHead();
    }
}

// FUNCTION: DK4HD 0x1400d6230
CEventStill* CEventStillManager::FindStill(const SStillKey* pKey) const {
    CEventStill* p = (CEventStill*)GetHead();
    while (p != NULL) {
        if (*p->GetKey() == *pKey) {
            return p;
        }
        p = (CEventStill*)((CSimpleList*)this)->GetNext(p);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1400d6f60
BOOL CEventStillManager::RemoveStillByKey(const SStillKey* pKey) {
    CEventStill* pStill = FindStill(pKey);
    if (pStill != NULL) {
        return RemoveLink(pStill);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400d6fd0
BOOL CEventStillManager::RemoveLink(CEventStill* pStill) {
    return CSimpleList::Remove(pStill);
}

// =========================================================================
// CSlantSprite
// =========================================================================

// FUNCTION: DK4HD 0x1400c9160
CSlantSprite::CSlantSprite() {
    m_pt0 = m_pt1 = m_pt2 = m_pt3 = s_zero.point;
}

// FUNCTION: DK4HD 0x1400c9580
CSlantSprite::~CSlantSprite() {
}

// FUNCTION: DK4HD 0x1400cc970
BOOL CSlantSprite::Create(int nWidth, int nPriority) {
    POINT size = { 1920, 1080 };
    size = ScalePoint(size, TRUE);
    ((CFlatSimpleSprite*)this)->SetRect(MakeRect(s_zero.point, size));
    Attach(nPriority);
    m_nWidth = (int)((float)nWidth * (1.0f * (float)g_Config.m_nScreenWidth / 1920.0f));
    return TRUE;
}

// FUNCTION: DK4HD 0x1400cea80
void CSlantSprite::Release() {
    Detach();
}

// FUNCTION: DK4HD 0x1400d44a0
void CSlantSprite::SetSlantDR(int nPos) {
    m_pt0.x = g_Config.m_nScreenWidth + g_Config.m_nScreenHeight - nPos;
    m_pt0.y = g_Config.m_nScreenHeight;
    m_pt1.x = 0;
    m_pt1.y = -g_Config.m_nScreenWidth + nPos;
    SetVertex(&m_aVert1[0], &m_pt0);
    SetVertex(&m_aVert1[1], (const POINT*)&MakeSize(0, g_Config.m_nScreenHeight));
    SetVertex(&m_aVert1[2], &m_pt1);

    m_pt2.x = g_Config.m_nScreenWidth - ((nPos - m_nWidth > 0) ? (nPos - m_nWidth) : 0);
    m_pt2.y = 0;
    m_pt3.x = g_Config.m_nScreenWidth;
    m_pt3.y = (nPos - m_nWidth > 0) ? (nPos - m_nWidth) : 0;
    SetVertex(&m_aVert2[0], &m_pt2);
    SetVertex(&m_aVert2[1], (const POINT*)&MakeSize(g_Config.m_nScreenWidth, 0));
    SetVertex(&m_aVert2[2], &m_pt3);
    Invalidate();
}

// FUNCTION: DK4HD 0x1400d4760
void CSlantSprite::SetSlantUL(int nPos) {
    m_pt0.x = -g_Config.m_nScreenHeight + nPos;
    m_pt0.y = 0;
    m_pt1.x = g_Config.m_nScreenWidth;
    m_pt1.y = g_Config.m_nScreenWidth + g_Config.m_nScreenHeight - nPos;
    SetVertex(&m_aVert1[0], &m_pt0);
    SetVertex(&m_aVert1[1], (const POINT*)&MakeSize(g_Config.m_nScreenWidth, 0));
    SetVertex(&m_aVert1[2], &m_pt1);

    m_pt2.x = (nPos - m_nWidth > 0) ? (nPos - m_nWidth) : 0;
    m_pt2.y = g_Config.m_nScreenHeight;
    m_pt3.x = 0;
    m_pt3.y = g_Config.m_nScreenHeight - ((nPos - m_nWidth > 0) ? (nPos - m_nWidth) : 0);
    SetVertex(&m_aVert2[0], &m_pt2);
    SetVertex(&m_aVert2[1], (const POINT*)&MakeSize(0, g_Config.m_nScreenHeight));
    SetVertex(&m_aVert2[2], &m_pt3);
    Invalidate();
}

// FUNCTION: DK4HD 0x1400d4a20
void CSlantSprite::SetSlantDL(int nPos) {
    m_pt0.x = g_Config.m_nScreenWidth + g_Config.m_nScreenHeight - nPos;
    m_pt0.y = 0;
    m_pt1.x = 0;
    m_pt1.y = g_Config.m_nScreenWidth + g_Config.m_nScreenHeight - nPos;
    SetVertex(&m_aVert1[0], &m_pt0);
    SetVertex(&m_aVert1[1], &m_pt1);
    SetVertex(&m_aVert1[2], &s_zero.point);

    m_pt2.x = g_Config.m_nScreenWidth;
    m_pt2.y = g_Config.m_nScreenHeight - ((nPos - m_nWidth > 0) ? (nPos - m_nWidth) : 0);
    m_pt3.x = g_Config.m_nScreenWidth - ((nPos - m_nWidth > 0) ? (nPos - m_nWidth) : 0);
    m_pt3.y = g_Config.m_nScreenHeight;
    SetVertex(&m_aVert2[0], &m_pt2);
    SetVertex(&m_aVert2[1], (const POINT*)&MakeSize(g_Config.m_nScreenWidth, g_Config.m_nScreenHeight));
    SetVertex(&m_aVert2[2], &m_pt3);
    Invalidate();
}

// FUNCTION: DK4HD 0x1400d4ce0
void CSlantSprite::SetSlantUR(int nPos) {
    m_pt0.x = g_Config.m_nScreenWidth;
    m_pt0.y = -g_Config.m_nScreenWidth + nPos;
    m_pt1.x = -g_Config.m_nScreenHeight + nPos;
    m_pt1.y = g_Config.m_nScreenHeight;
    SetVertex(&m_aVert1[0], &m_pt0);
    SetVertex(&m_aVert1[1], (const POINT*)&MakeSize(g_Config.m_nScreenWidth, g_Config.m_nScreenHeight));
    SetVertex(&m_aVert1[2], &m_pt1);

    m_pt2.x = (nPos - m_nWidth > 0) ? (nPos - m_nWidth) : 0;
    m_pt2.y = 0;
    m_pt3.x = 0;
    m_pt3.y = (nPos - m_nWidth > 0) ? (nPos - m_nWidth) : 0;
    SetVertex(&m_aVert2[0], &m_pt2);
    SetVertex(&m_aVert2[1], &m_pt3);
    SetVertex(&m_aVert2[2], &s_zero.point);
    Invalidate();
}

// FUNCTION: DK4HD 0x1400d4f70
BOOL CSlantSprite::DrawSolid(CRenderTarget* pTgt) {
    if (m_pt0 != m_pt1) {
        pTgt->DrawPrimitive(5, 0, &m_aVert1[0], 3);
    }
    if (m_pt2 != m_pt3) {
        pTgt->DrawPrimitive(5, 0, &m_aVert2[0], 3);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400d9010
void CSlantSprite::SetVertex(SSimpleVertex* pVert, const POINT* pPt) {
    pVert->fX = (float)pPt->x;
    pVert->fY = (float)pPt->y;
    pVert->fZ = 1.0f;
    SKtglColor color = { 0, 0, 0, 0xFF };
    pVert->color = color;
    pVert->fU = 0.0f;
    pVert->fV = 0.0f;
}

// =========================================================================
// CTextAnimeSprite
// =========================================================================

// FUNCTION: DK4HD 0x1400c9210
CTextAnimeSprite::CTextAnimeSprite() {
    m_pTextSurf = NULL;
    m_pFadeSurf = NULL;
}

// FUNCTION: DK4HD 0x1400c95d0
CTextAnimeSprite::~CTextAnimeSprite() {
}

// FUNCTION: DK4HD 0x1400cb1c0
void CTextAnimeSprite::ClearText() {
    CSurface_FillRectColor(m_pTextSurf, NULL, 0xFF00FF);
}

// FUNCTION: DK4HD 0x1400ccae0
BOOL CTextAnimeSprite::Create(int nPriority) {
    CSize size = *(const CSize*)&MakeSize(1920, 1080);
    CSurface::Create(&size);
    CSurface_FillRectColor(this, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(this, &s_zero.point, -1);
    POINT tempSize = ScalePoint(*(const POINT*)&size, TRUE);
    Attach(MakeRect(s_zero.point, tempSize), nPriority, NULL);
    SetVisible(FALSE);
    m_pTextSurf = new CSurface();
    m_pTextSurf->Create(&size);
    CSurface_FillRectColor(m_pTextSurf, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pTextSurf, &s_zero.point, -1);
    return TRUE;
}

// FUNCTION: DK4HD 0x1400cddf0
void CTextAnimeSprite::UpdateWipe(int nMode, int nFrame, int nTotal, BOOL bIn) {
    CSurface_FillRectColor(this, NULL, 0xFF00FF);
    RECT rcSrc = CSurfaceBase::GetRect();
    int nX = g_Config.m_nScreenWidth * nFrame / nTotal;
    int nY = g_Config.m_nScreenHeight * nFrame / nTotal;
    switch (nMode) {
    case 13:
        rcSrc.bottom = bIn ? nY : (g_Config.m_nScreenHeight - nY);
        break;
    case 14:
        rcSrc.top = bIn ? (g_Config.m_nScreenHeight - nY) : nY;
        break;
    case 15:
        rcSrc.right = bIn ? nX : (g_Config.m_nScreenWidth - nX);
        break;
    case 16:
        rcSrc.left = bIn ? (g_Config.m_nScreenWidth - nX) : nX;
        break;
    }
    RECT rcDst = rcSrc;
    CopyFrom(m_pTextSurf, &rcDst, &rcSrc);
    Invalidate();
}

// FUNCTION: DK4HD 0x1400ceac0
void CTextAnimeSprite::Release() {
    if (m_pTextSurf != NULL) {
        m_pTextSurf->Release();
        delete m_pTextSurf;
        m_pTextSurf = NULL;
    }
    if (m_pFadeSurf != NULL) {
        m_pFadeSurf->Release();
        delete m_pFadeSurf;
        m_pFadeSurf = NULL;
    }
    CSurface::Release();
    Detach();
}

// FUNCTION: DK4HD 0x1400d50a0
void CTextAnimeSprite::DrawTextToSurface(const char* pszText, const POINT* pPos, int nFontSize, BOOL bCenter) {
    CSurface_FillRectColor(this, NULL, 0xFF00FF);
    CSurface_FillRectColor(m_pTextSurf, NULL, 0xFF00FF);
    CSurfaceTextArea cWriter(m_pTextSurf);
    if (bCenter) {
        ((CTextArea*)&cWriter)->SetAlign(1);
    }
    ((CTextArea*)&cWriter)->SetPosXY(pPos->x, pPos->y);
    cWriter.SetFontSize((const CSize*)&MakeSize(nFontSize / 2, nFontSize));
    cWriter.SetRect(MakeRect(*pPos, *(const POINT*)&MakeSize(1920, 1080)));
    cWriter.SetMargin((const CSize*)&MakeSize(0, (int)((float)nFontSize / 4.8f)));
    cWriter.DrawText(pszText, FALSE, NULL);
    CopyFrom(m_pTextSurf, NULL, NULL);
}

// FUNCTION: DK4HD 0x1400d5330
void CTextAnimeSprite::UpdateFade(int nFrame, int nTotal, BOOL bIn) {
    if (bIn) {
        CSurface_FillRectColor(this, NULL, 0xFF00FF);
    }
    if (m_pFadeSurf == NULL) {
        m_pFadeSurf = new CSurface();
        m_pFadeSurf->Create((const CSize*)&GetSize());
        m_pFadeSurf->CopyFrom(this, NULL, NULL);
    }
    bool bDone = (nFrame < nTotal) ? FALSE : TRUE;
    if (bIn) {
        CSurfaceBase_SetAlpha(m_pTextSurf, bDone ? 255 : (nFrame * 255 / nTotal));
        CSurface_FillRectColor(this, NULL, 0xFF00FF);
        CopyFrom(m_pTextSurf, NULL, NULL);
    } else {
        CSurfaceBase_SetAlpha(m_pFadeSurf, bDone ? 0 : (255 - nFrame * 255 / nTotal));
        CSurface_FillRectColor(this, NULL, 0xFF00FF);
        CopyFrom(m_pFadeSurf, NULL, NULL);
    }
    if (bDone && m_pFadeSurf != NULL) {
        m_pFadeSurf->Release();
        delete m_pFadeSurf;
        m_pFadeSurf = NULL;
    }
    Invalidate();
}

// FUNCTION: DK4HD 0x1400d7fb0
void CTextAnimeSprite::UpdateSlide(int nMode, int nFrame, int nTotal, BOOL bIn) {
    int nX = g_Config.m_nScreenWidth * nFrame / nTotal;
    int nY = g_Config.m_nScreenHeight * nFrame / nTotal;
    POINT pos = s_zero.point;
    switch (nMode) {
    case 1:
        pos.y = bIn ? (-g_Config.m_nScreenHeight + nY) : (-nY);
        break;
    case 2:
        pos.y = bIn ? (g_Config.m_nScreenHeight - nY) : nY;
        break;
    case 3:
        pos.x = bIn ? (-g_Config.m_nScreenWidth + nX) : nX;
        break;
    case 4:
        pos.x = bIn ? (g_Config.m_nScreenWidth - nX) : (-nX);
        break;
    }
    SetPos(pos);
    Invalidate();
}

// =========================================================================
// CEvent methods
// =========================================================================

// FUNCTION: DK4HD 0x1400c9bd0
void CEvent::PlayEventAnimation(int nAnimId) {
    CEventAnimation cEventAnim;
    if (!cEventAnim.Create(m_pBackSprite, nAnimId)) {
        return;
    }
    cEventAnim.Play();
    cEventAnim.Release();
}

// FUNCTION: DK4HD 0x1400cae80
void CEvent::SetBgColor(COLORREF cr, const SDispState* pDisp, BOOL bClearStills) {
    if (bClearStills) {
        ClearBack(pDisp);
    }
    if (pDisp->m_nType == 0 || pDisp->m_nParam2 >= 4) {
        CSurface_FillRectColor(m_pBackSprite, NULL, cr);
        m_pBackSprite->Invalidate();
    } else {
        CSurface cNewSurfaceSrc;
        cNewSurfaceSrc.Create((const CSize*)&m_pBackSprite->GetSize());
        CSurface_FillRectColor(&cNewSurfaceSrc, NULL, cr);
        CEventBackEffect cEventEffect;
        cEventEffect.SetDestSprite(m_pBackSprite);
        cEventEffect.SetSrcSurface(&cNewSurfaceSrc);
        cEventEffect.DoEffect(pDisp);
        cNewSurfaceSrc.Release();
        m_pBackSprite->Invalidate();
    }
}

// FUNCTION: DK4HD 0x1400cb170
void CEvent::ClearBack(const SDispState* pDisp) {
    (void)pDisp;
    CEventStillManager::ClearAll();
}

// FUNCTION: DK4HD 0x1400d3770
void CEvent::ShowBackVillage(int nCgId, const SDispState* pDisp) {
    if (pDisp->m_nType == 0 || pDisp->m_nParam2 >= 4) {
        LoadEventCgSurface(m_pBackSprite, nCgId);
        m_pBackSprite->Invalidate();
        g_DisplayManager.Update();
    } else {
        CSurface cNewSurfaceSrc;
        cNewSurfaceSrc.Create((const CSize*)&m_pBackSprite->GetSize());
        LoadEventCgSurface(&cNewSurfaceSrc, nCgId);
        CEventBackEffect cEventEffect;
        cEventEffect.SetDestSprite(m_pBackSprite);
        cEventEffect.SetSrcSurface(&cNewSurfaceSrc);
        cEventEffect.DoEffect(pDisp);
        cNewSurfaceSrc.Release();
        m_pBackSprite->Invalidate();
    }
}

// FUNCTION: DK4HD 0x1400d3a40
void CEvent::ShowBackSeaArea(int nRemainId, const SDispState* pDisp) {
    if (pDisp->m_nType == 0 || pDisp->m_nParam2 >= 4) {
        DrawRemainsImage(m_pBackSprite, nRemainId, 1);
        m_pBackSprite->Invalidate();
    } else {
        CSurface cNewSurfaceSrc;
        cNewSurfaceSrc.Create((const CSize*)&m_pBackSprite->GetSize());
        DrawRemainsImage(&cNewSurfaceSrc, nRemainId, 1);
        CEventBackEffect cEventEffect;
        cEventEffect.SetDestSprite(m_pBackSprite);
        cEventEffect.SetSrcSurface(&cNewSurfaceSrc);
        cEventEffect.DoEffect(pDisp);
        cNewSurfaceSrc.Release();
        m_pBackSprite->Invalidate();
    }
}

// FUNCTION: DK4HD 0x1400d3d10
void CEvent::ShowBackTown(int nTown, int nMapPoint, const SDispState* pDisp) {
    if (pDisp->m_nType == 0 || pDisp->m_nParam2 >= 4) {
        LoadTownBackground(m_pBackSprite, (ETown)nTown, nMapPoint, NULL, NULL);
        m_pBackSprite->Invalidate();
    } else {
        CSurface cNewSurfaceSrc;
        cNewSurfaceSrc.Create((const CSize*)&m_pBackSprite->GetSize());
        LoadTownBackground(&cNewSurfaceSrc, (ETown)nTown, nMapPoint, NULL, NULL);
        CEventBackEffect cEventEffect;
        cEventEffect.SetDestSprite(m_pBackSprite);
        cEventEffect.SetSrcSurface(&cNewSurfaceSrc);
        cEventEffect.DoEffect(pDisp);
        cNewSurfaceSrc.Release();
        m_pBackSprite->Invalidate();
    }
}

// FUNCTION: DK4HD 0x1400d4430
void CEvent::ShowStill(const SStillInformation* pInfo, const SDispState* pDisp) {
    CEventStillManager::AddStill(pInfo, pDisp, 0x65);
}

// FUNCTION: DK4HD 0x1400dccd0
void CEvent::ShowStripe(const SStripeState* pStripe) {
    CEventBackEffect cEventEffect;
    cEventEffect.SetDestSprite(m_pBackSprite);
    cEventEffect.DoStripe(pStripe, 0x10 << pStripe->m_n3);
}

// =========================================================================
// CEventBackEffect core & dispatchers
// =========================================================================

// FUNCTION: DK4HD 0x1400c8f80
CEventBackEffect::CEventBackEffect() {
    m_pDestSprite = NULL;
    m_pBackupSurface = NULL;
    m_pSrcSurface = NULL;
    m_pFadeSurface = NULL;
    m_dwStartTime = 0;
    m_dwPauseTime = 0;
}

// FUNCTION: DK4HD 0x1400c9470
CEventBackEffect::~CEventBackEffect() {
}

// FUNCTION: DK4HD 0x1400cec80
void CEventBackEffect::ReleaseBackup() {
    if (m_pBackupSurface != NULL) {
        delete m_pBackupSurface;
        m_pBackupSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x1400d62f0
DWORD CEventBackEffect::GetTime() {
    return g_ViewManager.GetTick();
}

// FUNCTION: DK4HD 0x1400d6ad0
BOOL CEventBackEffect::IsContinue() {
    return ((const CDk4Game*)&g_Dk4Game)->IsRunning();
}

// FUNCTION: DK4HD 0x1400d6ba0
BOOL CEventBackEffect::CreateBackup(const RECT* pDst) {
    CSize sWH;
    RECT sDstRect;
    BOOL bHasKey;
    DWORD dwColorKey = 0xFFFFFFFF;
    ReleaseBackup();
    m_pBackupSurface = new CSurface();
    sWH.cx = pDst->right - pDst->left;
    sWH.cy = pDst->bottom - pDst->top;
    if (!m_pBackupSurface->Create(&sWH)) {
        return FALSE;
    }
    SetRect(&sDstRect, 0, 0, sWH.cx, sWH.cy);
    bHasKey = m_pDestSprite->IsColorKeyValid();
    if (bHasKey) {
        m_pDestSprite->GetColorKey(&dwColorKey);
        m_pDestSprite->ClearColorKey();
    }
    m_pBackupSurface->CopyFrom(m_pDestSprite, &sDstRect, pDst);
    if (bHasKey) {
        m_pDestSprite->SetColorKey(dwColorKey);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400d8800
void CEventBackEffect::SetSrcSurface(CSurface* pSurf) {
    m_pSrcSurface = pSurf;
    m_rcSrc = pSurf->GetRect();
}

// FUNCTION: DK4HD 0x1400d8fb0
BOOL CEventBackEffect::OnStartEffect() {
    m_dwStartTime = GetTime();
    m_dwPauseTime = 0;
    return TRUE;
}

// FUNCTION: DK4HD 0x1400d5eb0
BOOL CEventBackEffect::OnStepFrame(int nFrame) {
    MSG msg;
    DWORD dwTarget = (DWORD)(nFrame * 33);
    while (IsContinue()) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_Dk4Game.RequestQuit();
                g_MainWindow.Release();
                break;
            }
            if (g_hAccel == NULL || !TranslateAcceleratorA(g_MainWindow.GetHwnd(), g_hAccel, &msg)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        if (!g_DisplayManager.IsReady()) {
            if (m_dwPauseTime == 0) {
                m_dwPauseTime = GetTime();
            }
            continue;
        }
        if (m_dwPauseTime != 0) {
            m_dwPauseTime = GetTime() - m_dwPauseTime;
            m_dwStartTime += m_dwPauseTime;
            dwTarget += m_dwPauseTime;
            m_dwPauseTime = 0;
            continue;
        }
        if (dwTarget <= GetTime() - m_dwStartTime) {
            break;
        }
    }
    if (IsContinue()) {
        g_DisplayManager.Update();
        g_ViewManager.DispatchInput();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400cf110
void CEventBackEffect::DoEffect(const SDispState* pState) {
    switch (pState->m_nType) {
    case 1:
        switch (pState->m_nParam1) {
        case 0:
            EffectSlideUp(&m_rcSrc, 16 << pState->m_nParam2);
            break;
        case 1:
            EffectSlideDown(&m_rcSrc, 16 << pState->m_nParam2);
            break;
        case 2:
            EffectSlideLeft(&m_rcSrc, 16 << pState->m_nParam2);
            break;
        case 3:
            EffectSlideRight(&m_rcSrc, 16 << pState->m_nParam2);
            break;
        }
        break;
    case 2:
        EffectCrossFade(&m_rcSrc, 16 << pState->m_nParam2);
        break;
    case 3:
        switch (pState->m_nParam1) {
        case 0:
            EffectBlindsH(&m_rcSrc, 2 << pState->m_nParam2);
            break;
        case 1:
            EffectBlindsV(&m_rcSrc, 2 << pState->m_nParam2);
            break;
        }
        break;
    case 4:
        EffectDiagBlocks(&m_rcSrc, 8 << pState->m_nParam2);
        break;
    case 5:
        switch (pState->m_nParam1) {
        case 0:
            EffectGrid(&m_rcSrc, 4 << pState->m_nParam2);
            break;
        case 1:
            EffectCross(&m_rcSrc, 4 << pState->m_nParam2);
            break;
        }
        break;
    case 6:
        switch (pState->m_nParam1) {
        case 0:
            EffectMosaicOut(&m_rcSrc, 8 << pState->m_nParam2);
            break;
        case 1:
            EffectMosaicIn(&m_rcSrc, 8 << pState->m_nParam2);
            break;
        }
        break;
    case 7:
        switch (pState->m_nParam1) {
        case 0:
            EffectRippleUp(&m_rcSrc, 32 << pState->m_nParam2);
            break;
        case 1:
            EffectRippleDown(&m_rcSrc, 32 << pState->m_nParam2);
            break;
        case 2:
            EffectRippleLeft(&m_rcSrc, 32 << pState->m_nParam2);
            break;
        case 3:
            EffectRippleRight(&m_rcSrc, 32 << pState->m_nParam2);
            break;
        }
        break;
    case 8:
        switch (pState->m_nParam1) {
        case 0:
            EffectSpiralIn(&m_rcSrc, 20 << pState->m_nParam2);
            break;
        case 1:
            EffectSpiralOut(&m_rcSrc, 20 << pState->m_nParam2);
            break;
        }
        break;
    case 9:
        switch (pState->m_nParam1) {
        case 0:
            EffectCircleIn(&m_rcSrc, 8 << pState->m_nParam2);
            break;
        case 1:
            EffectCircleOut(&m_rcSrc, 8 << pState->m_nParam2);
            break;
        }
        break;
    default:
        m_pDestSprite->CopyFrom(m_pSrcSurface, &m_rcSrc, &m_rcSrc);
        m_pDestSprite->Invalidate();
        break;
    }
}

// FUNCTION: DK4HD 0x1400cfa40
void CEventBackEffect::DoEffectById(int nId, const RECT* pDst, int nFrames) {
    switch (nId) {
    case 1:
        EffectSlideUp(pDst, nFrames);
        break;
    case 2:
        EffectSlideDown(pDst, nFrames);
        break;
    case 3:
        EffectSlideLeft(pDst, nFrames);
        break;
    case 4:
        EffectSlideRight(pDst, nFrames);
        break;
    case 5:
    case 21:
        EffectCrossFade(pDst, nFrames);
        break;
    case 6:
        EffectBlindsH(pDst, nFrames);
        break;
    case 7:
        EffectBlindsV(pDst, nFrames);
        break;
    case 8:
        EffectDiagBlocks(pDst, nFrames);
        break;
    case 9:
        EffectGrid(pDst, nFrames);
        break;
    case 10:
        EffectCross(pDst, nFrames);
        break;
    case 12:
        EffectMosaicOut(pDst, nFrames);
        break;
    case 11:
        EffectMosaicIn(pDst, nFrames);
        break;
    case 13:
        EffectRippleUp(pDst, nFrames);
        break;
    case 14:
        EffectRippleDown(pDst, nFrames);
        break;
    case 15:
        EffectRippleLeft(pDst, nFrames);
        break;
    case 16:
        EffectRippleRight(pDst, nFrames);
        break;
    case 17:
        EffectSpiralIn(pDst, nFrames);
        break;
    case 18:
        EffectSpiralOut(pDst, nFrames);
        break;
    case 19:
        EffectCircleIn(pDst, nFrames);
        break;
    case 20:
        EffectCircleOut(pDst, nFrames);
        break;
    default:
        m_pDestSprite->CopyFrom(m_pSrcSurface, pDst, &m_rcSrc);
        break;
    }
    m_pDestSprite->Invalidate();
}

// FUNCTION: DK4HD 0x1400dca30
void CEventBackEffect::DoStripe(const SStripeState* pState, int nFrames) {
    LoadEventCgSurface(m_pDestSprite, pState->m_n0);
    m_pDestSprite->Invalidate();
    if (!OnStartEffect()) {
        return;
    }
    switch (pState->m_n1) {
    case 0:
        StripeH(pState->m_n2, pState->m_n4, nFrames);
        break;
    case 1:
        StripeV(pState->m_n2, pState->m_n4, nFrames);
        break;
    case 2:
        StripeSlant2(pState->m_n2, pState->m_n4, nFrames);
        break;
    case 3:
        StripeSlant1(pState->m_n2, pState->m_n4, nFrames);
        break;
    }
    g_DisplayManager.AddRect(MakeRectLTRB(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight));
}

// =========================================================================
// CEventAnimation & CEventAnimOP
// =========================================================================

// FUNCTION: DK4HD 0x1400c8eb0
CEventAnimation::CEventAnimation() {
    m_pCgSurface0 = NULL;
    m_pCgSurface1 = NULL;
    m_pTextSprite = NULL;
    m_pEvaData = NULL;
    m_dwBgColor = 0;
    m_bTextIn = FALSE;
    m_bTextOut = FALSE;
}

// FUNCTION: DK4HD 0x1400c9400
CEventAnimation::~CEventAnimation() {
    Release();
}

// FUNCTION: DK4HD 0x1400cacf0
void CEventAnimation::DoFillEffect(int nId, const RECT* pDst, int nFrames) {
    CSurface cNewSurfaceSrc;
    CSize sSize;
    sSize.cx = pDst->right - pDst->left;
    sSize.cy = pDst->bottom - pDst->top;
    cNewSurfaceSrc.Create(&sSize);
    CSurface_FillRectColor(&cNewSurfaceSrc, NULL, m_dwBgColor);
    SetSrcSurface(&cNewSurfaceSrc);
    DoEffectById(nId, pDst, nFrames);
    cNewSurfaceSrc.Release();
}

// FUNCTION: DK4HD 0x1400ce670
void CEventAnimation::Release() {
    if (m_pCgSurface0 != NULL) {
        m_pCgSurface0->Release();
        delete m_pCgSurface0;
        m_pCgSurface0 = NULL;
    }
    if (m_pCgSurface1 != NULL) {
        m_pCgSurface1->Release();
        delete m_pCgSurface1;
        m_pCgSurface1 = NULL;
    }
    if (m_pEvaData != NULL) {
        delete[] m_pEvaData;
        m_pEvaData = NULL;
    }
    if (m_pTextSprite != NULL) {
        m_pTextSprite->Release();
        delete m_pTextSprite;
        m_pTextSprite = NULL;
    }
    m_pDestSprite = NULL;
}

// FUNCTION: DK4HD 0x1400ced30
BOOL CEventAnimation::Play() {
    if (m_pDestSprite == NULL || m_pEvaData == NULL) {
        return TRUE;
    }
    m_dwAnimStartTime = GetTime();
    while (m_sTracks.m_awCmdCount[0] > 0) {
        if (!ExecVideoCmd()) {
            return TRUE;
        }
        m_sTracks.m_awCmdCount[0]--;
        m_sTracks.m_apCmdPtr[0] += *(const uint16_t*)m_sTracks.m_apCmdPtr[0];
    }
    return OnPlayFinish();
}

// FUNCTION: DK4HD 0x1400cef40
BOOL CEventAnimation::OnPlayFinish() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400cef50
void CEventAnimation::ExecBgmCmd(int nTime) {
    if (m_sTracks.m_awCmdCount[2] > 0 &&
        *(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[2] + 4) <= nTime) {
        switch (*(const uint16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[2] + 2)) {
        case 0x30:
            g_Sound.StopBgm(*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[2] + 6) * 33);
            break;
        case 0x31:
            PlayTrackBgm();
            break;
        case 0x32:
            g_Sound.PauseBgm();
            break;
        case 0x33:
            g_Sound.ResumeBgm();
            break;
        }
        m_sTracks.m_awCmdCount[2]--;
        m_sTracks.m_apCmdPtr[2] += *(const uint16_t*)m_sTracks.m_apCmdPtr[2];
    }
}

// FUNCTION: DK4HD 0x1400d2910
void CEventAnimation::ExecSeCmd(int nTime) {
    if (m_sTracks.m_awCmdCount[3] > 0 &&
        *(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[3] + 4) <= nTime) {
        switch (*(const uint16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[3] + 2)) {
        case 0x40:
            g_Sound.StopAllSe();
            break;
        case 0x41:
            g_Sound.StopSe(*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[3] + 8),
                           *(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[3] + 6) * 33);
            break;
        case 0x42:
            g_Sound.PlaySe(*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[3] + 6), 2, 1, 0.0f);
            break;
        }
        m_sTracks.m_awCmdCount[3]--;
        m_sTracks.m_apCmdPtr[3] += *(const uint16_t*)m_sTracks.m_apCmdPtr[3];
    }
}

// FUNCTION: DK4HD 0x1400d2f20
void CEventAnimation::ExecTextCmd(int nTime) {
    static char s_szTextBuf[0x400]; // 0x144297e90
    if (m_sTracks.m_awCmdCount[1] > 0) {
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[1];
        if (nTime > *(const int16_t*)(pCmd + 6)) {
            m_pTextSprite->SetVisible(FALSE);
            m_bTextIn = FALSE;
            m_bTextOut = FALSE;
            m_sTracks.m_awCmdCount[1]--;
            m_sTracks.m_apCmdPtr[1] += *(const uint16_t*)m_sTracks.m_apCmdPtr[1];
        } else if (nTime > *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 0x14)) {
            if (!m_bTextOut) {
                m_bTextIn = FALSE;
                m_bTextOut = TRUE;
                m_pTextSprite->ClearText();
                m_dwTextStartTime = m_dwAnimStartTime + (*(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 0x14)) * 33;
            }
        } else if (nTime >= *(const int16_t*)(pCmd + 4) && !m_bTextIn) {
            memset(s_szTextBuf, 0, sizeof(s_szTextBuf));
            ExpandMessageText(s_szTextBuf, (const char*)(pCmd + 0x18), NULL);
            m_pTextSprite->DrawTextToSurface(s_szTextBuf,
                                             (const POINT*)&MakeSize(*(const uint16_t*)(pCmd + 8), *(const uint16_t*)(pCmd + 0x0A)),
                                             *(const uint16_t*)(pCmd + 0x0C),
                                             FALSE);
            m_pTextSprite->SetVisible(TRUE);
            m_pTextSprite->SetPos(s_zero.point);
            m_bTextIn = TRUE;
            m_bTextInDone = FALSE;
            m_dwTextStartTime = m_dwAnimStartTime + *(const int16_t*)(pCmd + 4) * 33;
        }
    }
}

// FUNCTION: DK4HD 0x1400d3330
void CEventAnimation::UpdateTextAnim() {
    if (!m_bTextIn && !m_bTextOut) {
        return;
    }
    if (!m_pTextSprite->IsDrawable()) {
        return;
    }
    if (m_sTracks.m_awCmdCount[1] > 0) {
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[1];
        int nFrame = (int)((GetTime() - m_dwTextStartTime) / 33);
        int nMode = 0;
        int nTotal = 0;
        if (m_bTextIn) {
            if (nFrame >= *(const int16_t*)(pCmd + 0x10)) {
                if (m_bTextInDone) {
                    return;
                } else {
                    nFrame = *(const int16_t*)(pCmd + 0x10);
                    m_bTextInDone = TRUE;
                }
            }
            nMode = *(const uint16_t*)(pCmd + 0x0E);
            nTotal = *(const int16_t*)(pCmd + 0x10);
        }
        if (m_bTextOut) {
            if (nFrame >= *(const int16_t*)(pCmd + 0x14)) {
                m_bTextOut = FALSE;
                m_pTextSprite->SetVisible(FALSE);
                m_pTextSprite->SetPos(s_zero.point);
                return;
            }
            nMode = *(const uint16_t*)(pCmd + 0x12);
            nTotal = *(const int16_t*)(pCmd + 0x14);
        }
        switch (nMode) {
        case 1:
        case 2:
        case 3:
        case 4:
            m_pTextSprite->UpdateSlide(nMode, nFrame, nTotal, m_bTextIn);
            break;
        case 5:
        case 21:
            m_pTextSprite->UpdateFade(nFrame, nTotal, m_bTextIn);
            break;
        case 13:
        case 14:
        case 15:
        case 16:
            m_pTextSprite->UpdateWipe(nMode, nFrame, nTotal, m_bTextIn);
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400d5b60
BOOL CEventAnimation::OnStepFrame(int nFrame) {
    MSG msg;
    int nCurFrame;
    DWORD dwTarget = m_dwStartTime + (DWORD)(nFrame * 33);
    while (IsContinue()) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_Dk4Game.RequestQuit();
                g_MainWindow.Release();
                break;
            }
            if (g_hAccel == NULL || !TranslateAcceleratorA(g_MainWindow.GetHwnd(), g_hAccel, &msg)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        if (!g_DisplayManager.IsReady()) {
            if (m_dwPauseTime == 0) {
                m_dwPauseTime = GetTime();
            }
            continue;
        }
        if (m_dwPauseTime != 0) {
            m_dwPauseTime = GetTime() - m_dwPauseTime;
            m_dwAnimStartTime += m_dwPauseTime;
            m_dwStartTime += m_dwPauseTime;
            dwTarget += m_dwPauseTime;
            m_dwPauseTime = 0;
            continue;
        }
        nCurFrame = (int)((GetTime() - m_dwAnimStartTime) / 33);
        ExecTextCmd(nCurFrame);
        ExecBgmCmd(nCurFrame);
        ExecSeCmd(nCurFrame);
        if (dwTarget <= GetTime()) {
            break;
        }
    }
    if (IsContinue()) {
        UpdateTextAnim();
        g_DisplayManager.Update();
        g_ViewManager.DispatchInput();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400d6400
void CEventAnimation::PrepCgSurface(CSurface* pOut, const RECT* pDst, const RECT* pSrc, int nBaseCmd) {
    CSize sSize;
    sSize.cx = pDst->right - pDst->left;
    sSize.cy = pDst->bottom - pDst->top;
    pOut->Create(&sSize);
    CSurface* pSrcCg = NULL;
    switch (*(const uint16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 2) - nBaseCmd) {
    case 0:
        pSrcCg = m_pCgSurface0;
        break;
    case 1:
        pSrcCg = m_pCgSurface1;
        break;
    }
    BltSurfaceEx(((CDk4Mouse*)pOut)->GetMouseTexture(), pDst, ((CDk4Mouse*)pSrcCg)->GetMouseTexture(), pSrc, 0, NULL, 0, 255, 0);
    SetSrcSurface(pOut);
}

// FUNCTION: DK4HD 0x1400d65e0
BOOL CEventAnimation::Create(CSurfaceSprite* pSprite, int nAnimId) {
    SetDestSprite(pSprite);
    m_pTextSprite = new CTextAnimeSprite();
    m_pTextSprite->Create(701);
    m_pEvaData = (uint8_t*)KtglLoadLinkBinEntry("JP/EVA.DK4", nAnimId, m_pEvaData, 0);
    if (m_pEvaData == NULL) {
        return FALSE;
    }
    if (m_pEvaData == NULL) {
        return FALSE;
    }
    if (*(const uint32_t*)m_pEvaData != 0x01004145) {
        return FALSE;
    }
    m_sTracks = *(const SEvaTrackInfo*)(m_pEvaData + 8);
    for (int i = 0; i < 4; i++) {
        uint32_t dwOff = ((const uint32_t*)(m_pEvaData + 0x10))[i];
        m_sTracks.m_apCmdPtr[i] = (uint32_t*)(m_pEvaData + dwOff);
    }
    while (*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 4) < 0) {
        ExecVideoCmd();
        m_sTracks.m_awCmdCount[0]--;
        if (m_sTracks.m_awCmdCount[0] <= 0) {
            break;
        }
        m_sTracks.m_apCmdPtr[0] += *(const uint16_t*)m_sTracks.m_apCmdPtr[0];
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400d6ee0
void CEventAnimation::PlayTrackBgm() {
    g_Sound.PlayBgm(*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[2] + 6), 0, 1, 0.0f);
}

// FUNCTION: DK4HD 0x1400d8c70
BOOL CEventAnimation::OnStartEffect() {
    m_dwStartTime = m_dwAnimStartTime + *(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 4) * 33;
    m_dwPauseTime = 0;
    while (IsContinue()) {
        MSG msg;
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_Dk4Game.RequestQuit();
                g_MainWindow.Release();
                break;
            }
            if (g_hAccel == NULL || !TranslateAcceleratorA(g_MainWindow.GetHwnd(), g_hAccel, &msg)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        if (!g_DisplayManager.IsReady()) {
            if (m_dwPauseTime == 0) {
                m_dwPauseTime = GetTime();
            }
            continue;
        }
        if (m_dwPauseTime != 0) {
            m_dwPauseTime = GetTime() - m_dwPauseTime;
            m_dwAnimStartTime += m_dwPauseTime;
            m_dwStartTime += m_dwPauseTime;
            m_dwPauseTime = 0;
            continue;
        }
        int nCurFrame = (int)((GetTime() - m_dwAnimStartTime) / 33);
        ExecTextCmd(nCurFrame);
        ExecBgmCmd(nCurFrame);
        ExecSeCmd(nCurFrame);
        if (*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 4) <= nCurFrame) {
            break;
        }
    }
    return IsContinue();
}

// FUNCTION: DK4HD 0x1400d9270
void CEventAnimation::DoCgEffect(int nId, const RECT* pDst, const RECT* pSrc, int nFrames, int nBaseCmd) {
    CSurface cNewSurfaceSrc;
    PrepCgSurface(&cNewSurfaceSrc, pDst, pSrc, nBaseCmd);
    DoEffectById(nId, pDst, nFrames);
    cNewSurfaceSrc.Release();
}

// =========================================================================
// CEventAnimOP overrides & helper
// =========================================================================

// FUNCTION: DK4HD 0x1400cee80
BOOL CEventAnimOP::OnPlayFinish() {
    m_dwStartTime = m_dwAnimStartTime;
    while (m_sTracks.m_awCmdCount[2] > 0) {
        if (!OnStepFrame(*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[2] + 4))) {
            return TRUE;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1400d2b10
void CEventAnimOP::ExecTextCmdOP(int nTime) {
    static char s_szTextBufOP[0x400]; // 0x144298360
    if (m_sTracks.m_awCmdCount[1] > 0) {
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[1];
        if (nTime > *(const int16_t*)(pCmd + 6)) {
            m_pTextSprite->SetVisible(FALSE);
            m_bTextIn = FALSE;
            m_bTextOut = FALSE;
            m_sTracks.m_awCmdCount[1]--;
            m_sTracks.m_apCmdPtr[1] += *(const uint16_t*)m_sTracks.m_apCmdPtr[1];
        } else if (nTime > *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 0x14)) {
            if (!m_bTextOut) {
                m_bTextIn = FALSE;
                m_bTextOut = TRUE;
                m_pTextSprite->ClearText();
                m_dwTextStartTime = m_dwAnimStartTime + (*(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 0x14)) * 33;
            }
        } else if (nTime >= *(const int16_t*)(pCmd + 4) && !m_bTextIn) {
            memset(s_szTextBufOP, 0, sizeof(s_szTextBufOP));
            ExpandMessageText(s_szTextBufOP, (const char*)(pCmd + 0x18), NULL);
            m_pTextSprite->DrawTextToSurface(s_szTextBufOP,
                                             (const POINT*)&MakeSize(*(const uint16_t*)(pCmd + 8), *(const uint16_t*)(pCmd + 0x0A)),
                                             *(const uint16_t*)(pCmd + 0x0C),
                                             TRUE);
            m_pTextSprite->SetVisible(TRUE);
            m_pTextSprite->SetPos(s_zero.point);
            m_bTextIn = TRUE;
            m_bTextInDone = FALSE;
            m_dwTextStartTime = m_dwAnimStartTime + *(const int16_t*)(pCmd + 4) * 33;
        }
    }
}

// FUNCTION: DK4HD 0x1400d5770
BOOL CEventAnimOP::OnStepFrame(int nFrame) {
    MSG msg;
    int nCurFrame;
    DWORD dwTarget = m_dwStartTime + (DWORD)(nFrame * 33);
    while (IsContinue()) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_Dk4Game.RequestQuit();
                g_MainWindow.Release();
                break;
            }
            if (g_hAccel == NULL || !TranslateAcceleratorA(g_MainWindow.GetHwnd(), g_hAccel, &msg)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        if (!g_DisplayManager.IsReady()) {
            if (m_dwPauseTime == 0) {
                m_dwPauseTime = GetTime();
            }
            continue;
        }
        if (m_dwPauseTime != 0) {
            m_dwPauseTime = GetTime() - m_dwPauseTime;
            m_dwAnimStartTime += m_dwPauseTime;
            m_dwStartTime += m_dwPauseTime;
            dwTarget += m_dwPauseTime;
            m_dwPauseTime = 0;
            continue;
        }
        nCurFrame = (int)((GetTime() - m_dwAnimStartTime) / 33);
        ExecTextCmdOP(nCurFrame);
        ExecBgmCmd(nCurFrame);
        ExecSeCmd(nCurFrame);
        if (m_bCanSkip && (g_DInputManager.IsLButtonDown() || g_DInputManager.IsRButtonDown() ||
                           g_DInputManager.IsAnyKeyPressed(FALSE) || g_DInputManager.IsAnyKeyPressed(TRUE))) {
            m_bRunning = FALSE;
            g_Sound.StopBgm(33);
            break;
        }
        if (dwTarget <= GetTime()) {
            break;
        }
    }
    if (IsContinue()) {
        UpdateTextAnim();
        g_DisplayManager.Update();
        g_ViewManager.DispatchInput();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400d6a70
BOOL CEventAnimOP::IsContinue() {
    if (m_bRunning) {
        return g_MainWindow.IsRunning();
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400d6e60
void CEventAnimOP::PlayTrackBgm() {
    g_Sound.PlayBgm(*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[2] + 6), 1, 0, 0.0f);
}

// FUNCTION: DK4HD 0x1400d88a0
BOOL CEventAnimOP::OnStartEffect() {
    m_dwStartTime = m_dwAnimStartTime + *(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 4) * 33;
    m_dwPauseTime = 0;
    while (IsContinue()) {
        MSG msg;
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                g_Dk4Game.RequestQuit();
                g_MainWindow.Release();
                break;
            }
            if (g_hAccel == NULL || !TranslateAcceleratorA(g_MainWindow.GetHwnd(), g_hAccel, &msg)) {
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        if (!g_DisplayManager.IsReady()) {
            if (m_dwPauseTime == 0) {
                m_dwPauseTime = GetTime();
            }
            continue;
        }
        if (m_dwPauseTime != 0) {
            m_dwPauseTime = GetTime() - m_dwPauseTime;
            m_dwAnimStartTime += m_dwPauseTime;
            m_dwStartTime += m_dwPauseTime;
            m_dwPauseTime = 0;
            continue;
        }
        int nCurFrame = (int)((GetTime() - m_dwAnimStartTime) / 33);
        ExecTextCmdOP(nCurFrame);
        ExecBgmCmd(nCurFrame);
        ExecSeCmd(nCurFrame);
        if (m_bCanSkip && (g_DInputManager.IsLButtonDown() || g_DInputManager.IsRButtonDown() ||
                           g_DInputManager.IsAnyKeyPressed(FALSE) || g_DInputManager.IsAnyKeyPressed(TRUE))) {
            m_bRunning = FALSE;
            g_Sound.StopBgm(33);
            break;
        }
        if (*(const int16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 4) <= nCurFrame) {
            break;
        }
    }
    return IsContinue();
}

// =========================================================================
// CEventBackEffect transitions - Batch 1
// =========================================================================

// FUNCTION: DK4HD 0x1400c9cd0
void CEventBackEffect::EffectCross(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int nPrev, nCur;
    int nFrame = 0;
    nPrev = 0;
    while (nPrev < 20) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nFrames) ? nFrame : nFrames;
        nCur = nFrame * 20 / nFrames;
        if (nCur > nPrev) {
            RECT sSrcRect;
            sSrcRect.left = m_rcSrc.left + 20 - nCur;
            sSrcRect.right = sSrcRect.left + nCur * 2;
            sSrcRect.top = m_rcSrc.top + 20 - nCur;
            sSrcRect.bottom = sSrcRect.top + nCur * 2;
            RECT sDstRect;
            sDstRect.left = pDst->left + 20 - nCur;
            sDstRect.right = sDstRect.left + nCur * 2;
            sDstRect.top = pDst->top + 20 - nCur;
            sDstRect.bottom = sDstRect.top + nCur * 2;
            while (sSrcRect.left < m_rcSrc.right) {
                RECT sSrcRectWork = sSrcRect;
                RECT sDstRectWork = sDstRect;
                while (sSrcRectWork.top < m_rcSrc.bottom) {
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRectWork, &sSrcRectWork);
                    sSrcRectWork.top += 40;
                    sSrcRectWork.bottom += 40;
                    sDstRectWork.top += 40;
                    sDstRectWork.bottom += 40;
                }
                sSrcRect.left += 40;
                sSrcRect.right += 40;
                sDstRect.left += 40;
                sDstRect.right += 40;
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
            nPrev = nCur;
        }
    }
}

// FUNCTION: DK4HD 0x1400ca140
void CEventBackEffect::EffectGrid(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int nPrev, nCur;
    int nFrame = 0;
    nPrev = 0;
    while (nPrev < 20) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nFrames) ? nFrame : nFrames;
        nCur = nFrame * 20 / nFrames;
        if (nCur > nPrev) {
            RECT sSrcRect = m_rcSrc;
            sSrcRect.right = sSrcRect.left + nCur;
            RECT sDstRect = *pDst;
            sDstRect.right = sDstRect.left + nCur;
            while (sSrcRect.left < m_rcSrc.right) {
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                if (sSrcRect.left == m_rcSrc.left) {
                    sSrcRect.left += 40 - nCur;
                    sDstRect.left += 40 - nCur;
                } else {
                    sSrcRect.left += 40;
                    sDstRect.left += 40;
                }
                sSrcRect.right += 40;
                sDstRect.right += 40;
                if (sSrcRect.right > m_rcSrc.right) {
                    sSrcRect.right -= nCur;
                    sDstRect.right -= nCur;
                }
            }
            sSrcRect = m_rcSrc;
            sSrcRect.bottom = sSrcRect.top + nCur;
            sDstRect = *pDst;
            sDstRect.bottom = sDstRect.top + nCur;
            while (sSrcRect.top < m_rcSrc.bottom) {
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                if (sSrcRect.top == m_rcSrc.top) {
                    sSrcRect.top += 40 - nCur;
                    sDstRect.top += 40 - nCur;
                } else {
                    sSrcRect.top += 40;
                    sDstRect.top += 40;
                }
                sSrcRect.bottom += 40;
                sDstRect.bottom += 40;
                if (sSrcRect.bottom > m_rcSrc.bottom) {
                    sSrcRect.bottom -= nCur;
                    sDstRect.bottom -= nCur;
                }
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
            nPrev = nCur;
        }
    }
}

// FUNCTION: DK4HD 0x1400ca6a0
void CEventBackEffect::EffectCircleOut(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int nMaxR = (int)(std::sqrt((double)(m_rcSrc.right * m_rcSrc.right + m_rcSrc.bottom * m_rcSrc.bottom)) / 2.0);
    int nCx = (pDst->left + pDst->right) / 2;
    int nCy = (pDst->top + pDst->bottom) / 2;
    int nRadius;
    int nFrame = 0;
    while (nFrame < nFrames) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nFrames) ? nFrame : nFrames;
        nRadius = nFrame * nMaxR / nFrames;
        int nMode = 0;
        BltCircleEx(((CDk4Mouse*)m_pDestSprite)->GetMouseTexture(), ((CDk4Mouse*)m_pSrcSurface)->GetMouseTexture(), nCx, nCy, nRadius, nMode);
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400ca950
void CEventBackEffect::EffectCircleIn(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int nMaxR = (int)(std::sqrt((double)(m_rcSrc.right * m_rcSrc.right + m_rcSrc.bottom * m_rcSrc.bottom)) / 2.0);
    int nCx = (pDst->left + pDst->right) / 2;
    int nCy = (pDst->top + pDst->bottom) / 2;
    int nRadius;
    int nFrame = 0;
    while (nFrame < nFrames) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nFrames) ? nFrame : nFrames;
        nRadius = nMaxR - nFrame * nMaxR / nFrames;
        int nMode = 1;
        BltCircleEx(((CDk4Mouse*)m_pDestSprite)->GetMouseTexture(), ((CDk4Mouse*)m_pSrcSurface)->GetMouseTexture(), nCx, nCy, nRadius, nMode);
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400cb210
void CEventBackEffect::EffectMosaicIn(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nMaxDist, nDist, nDx, nDy, nTargetDist, nFrame, nPrevFrame, x, y;
    RECT arsSrcRect[27][48];
    RECT arsDstRect[27][48];
    POINT arsAdd[27][48];
    RECT* pSrcRow;
    RECT* pDstRow;
    nMaxDist = (int)(std::sqrt((m_rcSrc.right + 40) * (m_rcSrc.right + 40) +
                               (m_rcSrc.bottom + 40) * (m_rcSrc.bottom + 40)) / 2.0);
    for (y = 0; y < m_rcSrc.bottom; y += 40) {
        pSrcRow = &arsSrcRect[y / 40][0];
        pDstRow = &arsDstRect[y / 40][0];
        for (x = 0; x < m_rcSrc.right; x += 40) {
            nDx = m_rcSrc.right / 2 - 20 - x;
            nDy = m_rcSrc.bottom / 2 - 20 - y;
            nDist = (int)std::sqrt(nDx * nDx + nDy * nDy);
            nTargetDist = nMaxDist + GetCrtRandMod(nMaxDist);
            arsAdd[y / 40][x / 40].x = nDx * (nTargetDist - nDist) / (nDist * nFrames);
            arsAdd[y / 40][x / 40].y = nDy * (nTargetDist - nDist) / (nDist * nFrames);
            nTargetDist = nFrames / 2 + GetCrtRandMod(nFrames / 2) + 1;
            pSrcRow->left = x - arsAdd[y / 40][x / 40].x * nTargetDist;
            pSrcRow->top = y - arsAdd[y / 40][x / 40].y * nTargetDist;
            pSrcRow->right = pSrcRow->left + 40;
            pSrcRow->bottom = pSrcRow->top + 40;
            pDstRow->left = pDst->left + pSrcRow->left;
            pDstRow->top = pDst->top + pSrcRow->top;
            pDstRow->right = pDst->left + pSrcRow->right;
            pDstRow->bottom = pDst->top + pSrcRow->bottom;
            pSrcRow++;
            pDstRow++;
        }
    }
    nPrevFrame = 0;
    nFrame = 0;
    while (nFrame < nFrames - 1) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        if (nFrame >= nFrames - 1) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, pDst, &m_rcSrc);
            m_pDestSprite->Invalidate();
            break;
        }
        m_pDestSprite->CopyFrom(m_pBackupSurface, pDst, &m_rcSrc);
        for (y = 0; y < m_rcSrc.bottom / 40; y++) {
            pSrcRow = &arsSrcRect[y][0];
            pDstRow = &arsDstRect[y][0];
            for (x = 0; x < m_rcSrc.right / 40; x++, pSrcRow++, pDstRow++) {
                if (pSrcRow->left == x * 40 && pSrcRow->top == y * 40) {
                    m_pDestSprite->CopyFrom(m_pSrcSurface, pDstRow, pSrcRow);
                    continue;
                }
                nDx = arsAdd[y][x].x * (nFrame - nPrevFrame);
                nDy = arsAdd[y][x].y * (nFrame - nPrevFrame);
                pSrcRow->left += nDx;
                pSrcRow->right += nDx;
                pDstRow->left += nDx;
                pDstRow->right += nDx;
                pSrcRow->top += nDy;
                pSrcRow->bottom += nDy;
                pDstRow->top += nDy;
                pDstRow->bottom += nDy;
                if (pSrcRow->right <= 0 || pSrcRow->left >= m_rcSrc.right ||
                    pSrcRow->bottom <= 0 || pSrcRow->top >= m_rcSrc.bottom) {
                    continue;
                }
                if ((DWORD)Abs(pSrcRow->left + arsAdd[y][x].x - x * 40) > (DWORD)Abs(pSrcRow->left - x * 40) &&
                    (DWORD)Abs(pSrcRow->top + arsAdd[y][x].y - y * 40) > (DWORD)Abs(pSrcRow->top - y * 40)) {
                    pSrcRow->left = x * 40;
                    pSrcRow->top = y * 40;
                    pSrcRow->right = pSrcRow->left + 40;
                    pSrcRow->bottom = pSrcRow->top + 40;
                    pDstRow->left = pDst->left + pSrcRow->left;
                    pDstRow->top = pDst->top + pSrcRow->top;
                    pDstRow->right = pDst->left + pSrcRow->right;
                    pDstRow->bottom = pDst->top + pSrcRow->bottom;
                }
                RECT sAdjSrc = *pSrcRow;
                RECT sAdjDst = *pDstRow;
                if (sAdjSrc.left < 0) {
                    sAdjDst.left -= sAdjSrc.left;
                    sAdjSrc.left = 0;
                } else if (sAdjSrc.right >= m_rcSrc.right) {
                    sAdjDst.right -= sAdjSrc.right - m_rcSrc.right;
                    sAdjSrc.right = m_rcSrc.right;
                }
                if (sAdjSrc.top < 0) {
                    sAdjDst.top -= sAdjSrc.top;
                    sAdjSrc.top = 0;
                } else if (sAdjSrc.bottom >= m_rcSrc.bottom) {
                    sAdjDst.bottom -= sAdjSrc.bottom - m_rcSrc.bottom;
                    sAdjSrc.bottom = m_rcSrc.bottom;
                }
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sAdjDst, &sAdjSrc);
            }
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
        nPrevFrame = nFrame;
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400ccdd0
void CEventBackEffect::EffectRippleDown(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nFrame = -1;
    int nHeight;
    int nPrev;
    int nCur;
    int nBand;
    RECT sSrcRect = m_rcSrc;
    RECT sDstRect = *pDst;
    nHeight = m_rcSrc.bottom;
    nPrev = nHeight;
    nCur = nHeight;
    while (nCur > 0) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nCur = nHeight - ((nFrame * nHeight / nFrames < nHeight) ? (nFrame * nHeight / nFrames) : nHeight);
        if (nCur < nPrev) {
            sSrcRect.top = nCur;
            sSrcRect.bottom = nPrev;
            sDstRect.top = pDst->top + nCur;
            sDstRect.bottom = pDst->top + nPrev;
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            CSurface* pUse;
            BOOL bLastOne = TRUE;
            nBand = 10;
            while (nBand > 0) {
                pUse = m_pBackupSurface;
                for (;;) {
                    sSrcRect.bottom = sSrcRect.top;
                    if (sSrcRect.bottom <= 0) {
                        break;
                    }
                    sSrcRect.top = (sSrcRect.bottom - nBand > 0) ? (sSrcRect.bottom - nBand) : 0;
                    sDstRect.bottom = sDstRect.top;
                    sDstRect.top = (sDstRect.bottom - nBand > pDst->top) ? (sDstRect.bottom - nBand) : pDst->top;
                    m_pDestSprite->CopyFrom(pUse, &sDstRect, &sSrcRect);
                    if (pUse == m_pSrcSurface) {
                        break;
                    }
                    pUse = m_pSrcSurface;
                }
                if (sSrcRect.bottom <= 0) {
                    break;
                }
                nBand /= 2;
                if (nBand == 0 && bLastOne) {
                    nBand = 1;
                    bLastOne = FALSE;
                }
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
            nPrev = nCur;
        }
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400cd330
void CEventBackEffect::EffectRippleLeft(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nFrame = -1;
    int nWidth = m_rcSrc.right;
    int nPrev;
    int nCur;
    int nBand;
    RECT sSrcRect = m_rcSrc;
    RECT sDstRect = *pDst;
    nPrev = 0;
    nCur = 0;
    while (nCur < nWidth) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nCur = (nFrame * nWidth / nFrames < nWidth) ? (nFrame * nWidth / nFrames) : nWidth;
        if (nCur > nPrev) {
            sSrcRect.left = nPrev;
            sSrcRect.right = nCur;
            sDstRect.left = pDst->left + nPrev;
            sDstRect.right = pDst->left + nCur;
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            CSurface* pUse;
            BOOL bLastOne = TRUE;
            nBand = 10;
            while (nBand > 0) {
                pUse = m_pBackupSurface;
                for (;;) {
                    sSrcRect.left = sSrcRect.right;
                    if (sSrcRect.left >= nWidth) {
                        break;
                    }
                    sSrcRect.right = (sSrcRect.left + nBand < nWidth) ? (sSrcRect.left + nBand) : nWidth;
                    sDstRect.left = sDstRect.right;
                    sDstRect.right = (sDstRect.left + nBand < pDst->right) ? (sDstRect.left + nBand) : pDst->right;
                    m_pDestSprite->CopyFrom(pUse, &sDstRect, &sSrcRect);
                    if (pUse == m_pSrcSurface) {
                        break;
                    }
                    pUse = m_pSrcSurface;
                }
                if (sSrcRect.left >= nWidth) {
                    break;
                }
                nBand /= 2;
                if (nBand == 0 && bLastOne) {
                    nBand = 1;
                    bLastOne = FALSE;
                }
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
            nPrev = nCur;
        }
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400cd890
void CEventBackEffect::EffectRippleRight(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nFrame = -1;
    int nWidth;
    int nPrev;
    int nCur;
    int nBand;
    RECT sSrcRect = m_rcSrc;
    RECT sDstRect = *pDst;
    nWidth = m_rcSrc.right;
    nPrev = nWidth;
    nCur = nWidth;
    while (nCur > 0) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nCur = nWidth - ((nFrame * nWidth / nFrames < nWidth) ? (nFrame * nWidth / nFrames) : nWidth);
        if (nCur < nPrev) {
            sSrcRect.left = nCur;
            sSrcRect.right = nPrev;
            sDstRect.left = pDst->left + nCur;
            sDstRect.right = pDst->left + nPrev;
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            CSurface* pUse;
            BOOL bLastOne = TRUE;
            nBand = 10;
            while (nBand > 0) {
                pUse = m_pBackupSurface;
                for (;;) {
                    sSrcRect.right = sSrcRect.left;
                    if (sSrcRect.right <= 0) {
                        break;
                    }
                    sSrcRect.left = (sSrcRect.right - nBand > 0) ? (sSrcRect.right - nBand) : 0;
                    sDstRect.right = sDstRect.left;
                    sDstRect.left = (sDstRect.right - nBand > pDst->left) ? (sDstRect.right - nBand) : pDst->left;
                    m_pDestSprite->CopyFrom(pUse, &sDstRect, &sSrcRect);
                    if (pUse == m_pSrcSurface) {
                        break;
                    }
                    pUse = m_pSrcSurface;
                }
                if (sSrcRect.right <= 0) {
                    break;
                }
                nBand /= 2;
                if (nBand == 0 && bLastOne) {
                    nBand = 1;
                    bLastOne = FALSE;
                }
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
            nPrev = nCur;
        }
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400ce110
void CEventBackEffect::EffectRippleUp(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nFrame = -1;
    int nHeight = m_rcSrc.bottom;
    int nPrev;
    int nCur;
    int nBand;
    RECT sSrcRect = m_rcSrc;
    RECT sDstRect = *pDst;
    nPrev = 0;
    nCur = 0;
    while (nCur < nHeight) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nCur = (nFrame * nHeight / nFrames < nHeight) ? (nFrame * nHeight / nFrames) : nHeight;
        if (nCur > nPrev) {
            sSrcRect.top = nPrev;
            sSrcRect.bottom = nCur;
            sDstRect.top = pDst->top + nPrev;
            sDstRect.bottom = pDst->top + nCur;
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            CSurface* pUse;
            BOOL bLastOne = TRUE;
            nBand = 10;
            while (nBand > 0) {
                pUse = m_pBackupSurface;
                for (;;) {
                    sSrcRect.top = sSrcRect.bottom;
                    if (sSrcRect.top >= nHeight) {
                        break;
                    }
                    sSrcRect.bottom = (sSrcRect.top + nBand < nHeight) ? (sSrcRect.top + nBand) : nHeight;
                    sDstRect.top = sDstRect.bottom;
                    sDstRect.bottom = (sDstRect.top + nBand < pDst->bottom) ? (sDstRect.top + nBand) : pDst->bottom;
                    m_pDestSprite->CopyFrom(pUse, &sDstRect, &sSrcRect);
                    if (pUse == m_pSrcSurface) {
                        break;
                    }
                    pUse = m_pSrcSurface;
                }
                if (sSrcRect.top >= nHeight) {
                    break;
                }
                nBand /= 2;
                if (nBand == 0 && bLastOne) {
                    nBand = 1;
                    bLastOne = FALSE;
                }
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
            nPrev = nCur;
        }
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400d7020
void CEventBackEffect::EffectSlideDown(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nPos, nStep, nHeight, nFrame;
    nHeight = m_rcSrc.bottom - m_rcSrc.top;
    nStep = (nHeight / ((nFrames > 1) ? nFrames : 1) > 1)
        ? (nHeight / ((nFrames > 1) ? nFrames : 1))
        : 1;
    RECT sDstNew;
    RECT sSrcNew = m_rcSrc;
    sDstNew = *pDst;
    RECT sDstOld;
    RECT sSrcOld;
    SetRect(&sSrcOld, 0, 0, pDst->right - pDst->left, pDst->bottom - pDst->top);
    sDstOld = *pDst;
    nFrame = 0;
    for (nPos = 0; nPos <= nHeight; nPos++) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nPos = (nFrame * nStep < nHeight) ? (nFrame * nStep) : nHeight;
        sDstNew.top = sDstOld.bottom = pDst->bottom - nPos;
        sSrcNew.bottom = sSrcOld.top = m_rcSrc.top + nPos;
        m_pDestSprite->FillRect(NULL, 0xFF00FF);
        if (sDstNew.bottom != sDstNew.top) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstNew, &sSrcNew);
        }
        if (sDstOld.bottom != sDstOld.top) {
            m_pDestSprite->CopyFrom(m_pBackupSurface, &sDstOld, &sSrcOld);
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400d7540
void CEventBackEffect::EffectSlideLeft(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nPos, nStep, nWidth, nDstW, nFrame;
    nDstW = pDst->right - pDst->left;
    nWidth = m_rcSrc.right - m_rcSrc.left;
    nStep = (nWidth / ((nFrames > 1) ? nFrames : 1) > 1)
        ? (nWidth / ((nFrames > 1) ? nFrames : 1))
        : 1;
    RECT sDstNew;
    RECT sSrcNew = m_rcSrc;
    sDstNew = *pDst;
    RECT sDstOld;
    RECT sSrcOld;
    SetRect(&sSrcOld, 0, 0, pDst->right - pDst->left, pDst->bottom - pDst->top);
    sDstOld = *pDst;
    nFrame = 0;
    for (nPos = 0; nPos <= nWidth; nPos++) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nPos = (nFrame * nStep < nWidth) ? (nFrame * nStep) : nWidth;
        sDstNew.right = sDstOld.left = pDst->left + nPos;
        sSrcOld.right = nDstW - nPos;
        sSrcNew.left = nWidth - nPos;
        m_pDestSprite->FillRect(NULL, 0xFF00FF);
        if (sDstNew.right != sDstNew.left) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstNew, &sSrcNew);
        }
        if (sDstOld.right != sDstOld.left) {
            m_pDestSprite->CopyFrom(m_pBackupSurface, &sDstOld, &sSrcOld);
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400d7a90
void CEventBackEffect::EffectSlideRight(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nPos, nStep, nWidth, nFrame;
    nWidth = m_rcSrc.right - m_rcSrc.left;
    nStep = (nWidth / ((nFrames > 1) ? nFrames : 1) > 1)
        ? (nWidth / ((nFrames > 1) ? nFrames : 1))
        : 1;
    RECT sDstNew;
    RECT sSrcNew = m_rcSrc;
    sDstNew = *pDst;
    RECT sDstOld;
    RECT sSrcOld;
    SetRect(&sSrcOld, 0, 0, pDst->right - pDst->left, pDst->bottom - pDst->top);
    sDstOld = *pDst;
    nFrame = 0;
    for (nPos = 0; nPos <= nWidth; nPos++) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nPos = (nFrame * nStep < nWidth) ? (nFrame * nStep) : nWidth;
        sDstNew.left = sDstOld.right = pDst->right - nPos;
        sSrcNew.right = sSrcOld.left = m_rcSrc.left + nPos;
        m_pDestSprite->FillRect(NULL, 0xFF00FF);
        if (sDstNew.right != sDstNew.left) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstNew, &sSrcNew);
        }
        if (sDstOld.right != sDstOld.left) {
            m_pDestSprite->CopyFrom(m_pBackupSurface, &sDstOld, &sSrcOld);
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400d8220
void CEventBackEffect::EffectSlideUp(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nPos, nStep, nHeight, nDstH, nFrame;
    nDstH = pDst->bottom - pDst->top;
    nHeight = m_rcSrc.bottom - m_rcSrc.top;
    nStep = (nHeight / ((nFrames > 1) ? nFrames : 1) > 1)
        ? (nHeight / ((nFrames > 1) ? nFrames : 1))
        : 1;
    RECT sDstNew;
    RECT sSrcNew = m_rcSrc;
    sDstNew = *pDst;
    RECT sDstOld;
    RECT sSrcOld;
    SetRect(&sSrcOld, 0, 0, pDst->right - pDst->left, pDst->bottom - pDst->top);
    sDstOld = *pDst;
    nFrame = 0;
    for (nPos = 0; nPos <= nHeight; nPos++) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nPos = (nFrame * nStep < nHeight) ? (nFrame * nStep) : nHeight;
        sDstNew.bottom = sDstOld.top = pDst->top + nPos;
        sSrcOld.bottom = nDstH - nPos;
        sSrcNew.top = nHeight - nPos;
        m_pDestSprite->FillRect(NULL, 0xFF00FF);
        if (sDstNew.bottom != sDstNew.top) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstNew, &sSrcNew);
        }
        if (sDstOld.bottom != sDstOld.top) {
            m_pDestSprite->CopyFrom(m_pBackupSurface, &sDstOld, &sSrcOld);
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400d93a0
void CEventBackEffect::EffectCrossFade(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int nFrame;
    if (m_pFadeSurface != NULL) {
        m_pFadeSurface->Release();
        delete m_pFadeSurface;
        m_pFadeSurface = NULL;
    }
    m_pFadeSurface = new CSurface();
    m_pFadeSurface->Create((const CSize*)&m_pDestSprite->GetSize());
    m_pFadeSurface->CopyFrom(m_pDestSprite, NULL, NULL);
    nFrame = 0;
    while (nFrame < nFrames) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nFrames) ? nFrame : nFrames;
        m_pDestSprite->CopyFrom(m_pFadeSurface, NULL, NULL);
        CSurfaceBase_SetAlpha(m_pSrcSurface, nFrame * 255 / nFrames);
        m_pDestSprite->CopyFrom(m_pSrcSurface, pDst, NULL);
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    m_pDestSprite->CopyFrom(m_pFadeSurface, NULL, NULL);
    CSurfaceBase_SetAlpha(m_pSrcSurface, 255);
    m_pDestSprite->CopyFrom(m_pSrcSurface, pDst, NULL);
    if (m_pFadeSurface != NULL) {
        m_pFadeSurface->Release();
        delete m_pFadeSurface;
        m_pFadeSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x1400d98f0
void CEventBackEffect::EffectDiagBlocks(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int nFrame, nTotal, nLimitX, nRow;
    RECT sSrcRect;
    RECT sDstRect;
    int arnDrawX[54];
    nTotal = m_rcSrc.right / 20 + m_rcSrc.bottom / 20 - 1;
    memset(&arnDrawX[0], 0, sizeof(arnDrawX));
    nFrame = 0;
    while (nFrame < nFrames) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nFrames) ? nFrame : nFrames;
        nLimitX = (nFrame * nTotal / nFrames) * 20;
        sSrcRect = m_rcSrc;
        sDstRect = *pDst;
        for (nRow = 0; nRow < m_rcSrc.bottom / 20; nRow++) {
            sSrcRect.left = arnDrawX[nRow];
            sSrcRect.bottom = sSrcRect.top + 20;
            sDstRect.left = pDst->left + arnDrawX[nRow];
            sDstRect.bottom = sDstRect.top + 20;
            if (sSrcRect.left < m_rcSrc.right) {
                if (nLimitX >= m_rcSrc.right) {
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                } else {
                    sSrcRect.right = nLimitX;
                    sDstRect.right = sDstRect.left + (nLimitX - sSrcRect.left);
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                }
            }
            arnDrawX[nRow] = nLimitX;
            nLimitX -= 20;
            if (nLimitX <= 0) {
                break;
            }
            sSrcRect.top += 20;
            sDstRect.top += 20;
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1400d9d90
void CEventBackEffect::EffectBlindsH(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int nCur, nFrame, nPrev;
    RECT sSrcRect;
    RECT sDstRect;
    sDstRect = *pDst;
    sSrcRect = m_rcSrc;
    nPrev = 0;
    nFrame = -1;
    nCur = 0;
    while (nCur < 20) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nFrames) ? nFrame : nFrames;
        nCur = nFrame * 20 / nFrames;
        if (nCur > nPrev) {
            sSrcRect.top = nPrev;
            sSrcRect.bottom = nCur;
            sDstRect.top = pDst->top + nPrev;
            sDstRect.bottom = pDst->top + nCur;
            while (sSrcRect.top < m_rcSrc.bottom) {
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                sSrcRect.top += 20;
                sDstRect.top += 20;
                sSrcRect.bottom += 20;
                sDstRect.bottom += 20;
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400da100
void CEventBackEffect::EffectBlindsV(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int nCur, nFrame, nPrev;
    RECT sSrcRect;
    RECT sDstRect;
    sDstRect = *pDst;
    sSrcRect = m_rcSrc;
    nPrev = 0;
    nFrame = -1;
    nCur = 0;
    while (nCur < 20) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nFrames) ? nFrame : nFrames;
        nCur = nFrame * 20 / nFrames;
        if (nCur > nPrev) {
            sSrcRect.left = nPrev;
            sSrcRect.right = nCur;
            sDstRect.left = pDst->left + nPrev;
            sDstRect.right = pDst->left + nCur;
            while (sSrcRect.left < m_rcSrc.right) {
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                sSrcRect.left += 20;
                sDstRect.left += 20;
                sSrcRect.right += 20;
                sDstRect.right += 20;
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1400da470
void CEventBackEffect::EffectSpiralOut(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int i, j, nStep, nBlockW, nBlockH, nDrawn, nTarget, nFrame;
    RECT sSrcRect;
    RECT sDstRect;
    nDrawn = 0;
    nBlockW = (int)std::ceil((float)m_rcSrc.right / 16.0f);
    nBlockH = (int)std::ceil((float)m_rcSrc.bottom / 16.0f);
    sSrcRect = m_rcSrc;
    sDstRect = *pDst;
    nStep = 1;
    sSrcRect.left = nBlockW * 8;
    sSrcRect.top = nBlockH * 8;
    sDstRect.left += nBlockW * 8;
    sDstRect.top += nBlockH * 8;
    nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > 1)
        ? (int)((GetTime() - m_dwStartTime) / 33)
        : 1;
    nFrame = (nFrame < nFrames) ? nFrame : nFrames;
    nTarget = nFrame * 40 / nFrames;
    for (i = 0; i < 4; i++) {
        sSrcRect.left -= nBlockW;
        sSrcRect.top -= nBlockH;
        sDstRect.left -= nBlockW;
        sDstRect.top -= nBlockH;
        sSrcRect.right = sSrcRect.left + nBlockW;
        sDstRect.right = sDstRect.left + nBlockW;
        sSrcRect.bottom = sSrcRect.top + nBlockH;
        sDstRect.bottom = sDstRect.top + nBlockH;
        for (j = 0; j < nStep; j++) {
            sSrcRect.top += nBlockH;
            sSrcRect.bottom += nBlockH;
            sDstRect.top += nBlockH;
            sDstRect.bottom += nBlockH;
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            nDrawn++;
            if (nTarget <= nDrawn) {
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    return;
                }
                nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                    ? (int)((GetTime() - m_dwStartTime) / 33)
                    : (nFrame + 1);
                nFrame = (nFrame < nFrames) ? nFrame : nFrames;
                nTarget = nFrame * 40 / nFrames;
            }
        }
        for (j = 0; j < nStep; j++) {
            sSrcRect.left += nBlockW;
            sSrcRect.right += nBlockW;
            sDstRect.left += nBlockW;
            sDstRect.right += nBlockW;
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            nDrawn++;
            if (nTarget <= nDrawn) {
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    return;
                }
                nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                    ? (int)((GetTime() - m_dwStartTime) / 33)
                    : (nFrame + 1);
                nFrame = (nFrame < nFrames) ? nFrame : nFrames;
                nTarget = nFrame * 40 / nFrames;
            }
        }
        for (j = 0; j < nStep; j++) {
            sSrcRect.top -= nBlockH;
            sSrcRect.bottom -= nBlockH;
            sDstRect.top -= nBlockH;
            sDstRect.bottom -= nBlockH;
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            nDrawn++;
            if (nTarget <= nDrawn) {
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    return;
                }
                nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                    ? (int)((GetTime() - m_dwStartTime) / 33)
                    : (nFrame + 1);
                nFrame = (nFrame < nFrames) ? nFrame : nFrames;
                nTarget = nFrame * 40 / nFrames;
            }
        }
        for (j = 0; j < nStep; j++) {
            sSrcRect.left -= nBlockW;
            sSrcRect.right -= nBlockW;
            sDstRect.left -= nBlockW;
            sDstRect.right -= nBlockW;
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            nDrawn++;
            if (nTarget <= nDrawn) {
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    return;
                }
                nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                    ? (int)((GetTime() - m_dwStartTime) / 33)
                    : (nFrame + 1);
                nFrame = (nFrame < nFrames) ? nFrame : nFrames;
                nTarget = nFrame * 40 / nFrames;
            }
        }
        if (i == 0) {
            nStep = 3;
        } else {
            nBlockW *= 2;
            nBlockH *= 2;
        }
    }
}

// FUNCTION: DK4HD 0x1400db130
void CEventBackEffect::EffectSpiralIn(const RECT* pDst, int nFrames) {
    if (!OnStartEffect()) {
        return;
    }
    int i, j, nStep, nBlockW, nBlockH, nDrawn, nTarget, nFrame;
    RECT sSrcRect;
    RECT sDstRect;
    nDrawn = 0;
    nBlockW = m_rcSrc.right / 4;
    nBlockH = m_rcSrc.bottom / 4;
    sSrcRect = m_rcSrc;
    sDstRect = *pDst;
    nStep = 3;
    nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > 1)
        ? (int)((GetTime() - m_dwStartTime) / 33)
        : 1;
    nFrame = (nFrame < nFrames) ? nFrame : nFrames;
    nTarget = nFrame * 40 / nFrames;
    for (i = 0; i < 4; i++) {
        sSrcRect.right = sSrcRect.left + nBlockW;
        sDstRect.right = sDstRect.left + nBlockW;
        sSrcRect.bottom = sSrcRect.top + nBlockH;
        sDstRect.bottom = sDstRect.top + nBlockH;
        for (j = 0; j < nStep; j++) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            sSrcRect.left = sSrcRect.right;
            sDstRect.left = sDstRect.right;
            sSrcRect.right = sSrcRect.left + nBlockW;
            sDstRect.right = sDstRect.left + nBlockW;
            nDrawn++;
            if (nTarget <= nDrawn) {
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    return;
                }
                nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                    ? (int)((GetTime() - m_dwStartTime) / 33)
                    : (nFrame + 1);
                nFrame = (nFrame < nFrames) ? nFrame : nFrames;
                nTarget = nFrame * 40 / nFrames;
            }
        }
        for (j = 0; j < nStep; j++) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            sSrcRect.top = sSrcRect.bottom;
            sDstRect.top = sDstRect.bottom;
            sSrcRect.bottom = sSrcRect.top + nBlockH;
            sDstRect.bottom = sDstRect.top + nBlockH;
            nDrawn++;
            if (nTarget <= nDrawn) {
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    return;
                }
                nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                    ? (int)((GetTime() - m_dwStartTime) / 33)
                    : (nFrame + 1);
                nFrame = (nFrame < nFrames) ? nFrame : nFrames;
                nTarget = nFrame * 40 / nFrames;
            }
        }
        for (j = 0; j < nStep; j++) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            sSrcRect.right = sSrcRect.left;
            sDstRect.right = sDstRect.left;
            sSrcRect.left -= nBlockW;
            sDstRect.left -= nBlockW;
            nDrawn++;
            if (nTarget <= nDrawn) {
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    return;
                }
                nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                    ? (int)((GetTime() - m_dwStartTime) / 33)
                    : (nFrame + 1);
                nFrame = (nFrame < nFrames) ? nFrame : nFrames;
                nTarget = nFrame * 40 / nFrames;
            }
        }
        for (j = 0; j < nStep; j++) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            sSrcRect.bottom = sSrcRect.top;
            sDstRect.bottom = sDstRect.top;
            sSrcRect.top -= nBlockH;
            sDstRect.top -= nBlockH;
            nDrawn++;
            if (nTarget <= nDrawn) {
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    return;
                }
                nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                    ? (int)((GetTime() - m_dwStartTime) / 33)
                    : (nFrame + 1);
                nFrame = (nFrame < nFrames) ? nFrame : nFrames;
                nTarget = nFrame * 40 / nFrames;
            }
        }
        sSrcRect.left += nBlockW;
        sDstRect.left += nBlockW;
        sSrcRect.top += nBlockH;
        sDstRect.top += nBlockH;
        if (i < 2) {
            nBlockW = (int)std::ceil((float)nBlockW / 2.0f);
            nBlockH = (int)std::ceil((float)nBlockH / 2.0f);
        } else if (i == 2) {
            nStep = 1;
        }
    }
}

// FUNCTION: DK4HD 0x1400dbd70
void CEventBackEffect::EffectMosaicOut(const RECT* pDst, int nFrames) {
    if (!CreateBackup(pDst)) {
        return;
    }
    if (!OnStartEffect()) {
        ReleaseBackup();
        return;
    }
    int nMaxDist, nDist, nDx, nDy, nTargetDist, nFrame, nPrevFrame, x, y;
    RECT arsSrcRect[27][48];
    RECT arsDstRect[27][48];
    POINT arsAdd[27][48];
    RECT* pSrcRow;
    RECT* pDstRow;
    nMaxDist = (int)(std::sqrt((m_rcSrc.right + 40) * (m_rcSrc.right + 40) +
                               (m_rcSrc.bottom + 40) * (m_rcSrc.bottom + 40)) / 2.0);
    for (y = 0; y < m_rcSrc.bottom; y += 40) {
        pSrcRow = &arsSrcRect[y / 40][0];
        pDstRow = &arsDstRect[y / 40][0];
        for (x = 0; x < m_rcSrc.right; x += 40) {
            SetRect(pSrcRow, x, y, x + 40, y + 40);
            SetRect(pDstRow, pDst->left + x, pDst->top + y, pDst->left + x + 40, pDst->top + y + 40);
            nDx = x - (m_rcSrc.right / 2 - 20);
            nDy = y - (m_rcSrc.bottom / 2 - 20);
            nDist = (int)std::sqrt(nDx * nDx + nDy * nDy);
            nTargetDist = nMaxDist + GetCrtRandMod(nMaxDist);
            arsAdd[y / 40][x / 40].x = nDx * (nTargetDist - nDist) / (nDist * nFrames);
            arsAdd[y / 40][x / 40].y = nDy * (nTargetDist - nDist) / (nDist * nFrames);
            pSrcRow++;
            pDstRow++;
        }
    }
    nPrevFrame = 0;
    nFrame = 0;
    while (nFrame < nFrames) {
        m_pDestSprite->CopyFrom(m_pSrcSurface, pDst, &m_rcSrc);
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        if (nFrame >= nFrames - 1) {
            m_pDestSprite->Invalidate();
            OnStepFrame(nFrames - 1);
            break;
        }
        for (y = 0; y < m_rcSrc.bottom / 40; y++) {
            pSrcRow = &arsSrcRect[y][0];
            pDstRow = &arsDstRect[y][0];
            for (x = 0; x < m_rcSrc.right / 40; x++, pSrcRow++, pDstRow++) {
                if (arsAdd[y][x].x == 0 && arsAdd[y][x].y == 0) {
                    continue;
                }
                nDx = arsAdd[y][x].x * (nFrame - nPrevFrame);
                nDy = arsAdd[y][x].y * (nFrame - nPrevFrame);
                pSrcRow->left += nDx;
                pSrcRow->right += nDx;
                pDstRow->left += nDx;
                pDstRow->right += nDx;
                pSrcRow->top += nDy;
                pSrcRow->bottom += nDy;
                pDstRow->top += nDy;
                pDstRow->bottom += nDy;
                if (pSrcRow->left < 0) {
                    pDstRow->left -= pSrcRow->left;
                    pSrcRow->left = 0;
                } else if (pSrcRow->right >= m_rcSrc.right) {
                    pDstRow->right -= pSrcRow->right - m_rcSrc.right;
                    pSrcRow->right = m_rcSrc.right;
                }
                if (pSrcRow->top < 0) {
                    pDstRow->top -= pSrcRow->top;
                    pSrcRow->top = 0;
                } else if (pSrcRow->bottom >= m_rcSrc.bottom) {
                    pDstRow->bottom -= pSrcRow->bottom - m_rcSrc.bottom;
                    pSrcRow->bottom = m_rcSrc.bottom;
                }
                if (pSrcRow->right <= 0 || pSrcRow->left >= m_rcSrc.right ||
                    pSrcRow->bottom <= 0 || pSrcRow->top >= m_rcSrc.bottom) {
                    arsAdd[y][x].y = 0;
                    arsAdd[y][x].x = 0;
                } else {
                    m_pDestSprite->CopyFrom(m_pBackupSurface, pDstRow, pSrcRow);
                }
            }
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
        nPrevFrame = nFrame;
    }
    ReleaseBackup();
}

// FUNCTION: DK4HD 0x1400dcde0
void CEventBackEffect::StripeV(int nDir, int nWidth, int nFrames) {
    CSurfaceSprite* pSprite[2];
    int i;
    for (i = 0; i < 2; i++) {
        pSprite[i] = new CSurfaceSprite();
        pSprite[i]->Create((const CSize*)&MakeSize(1920, 1080));
        RECT rc = ScaleRect(MakeRectLTRB(0, 0, 1920, 1080), TRUE);
        pSprite[i]->Attach(rc, 1, NULL);
        CSurface_FillRectColor(pSprite[i], NULL, 0);
    }
    int nDist = g_Config.m_nScreenHeight + nWidth;
    int nStep = (nDist / nFrames > 1) ? (nDist / nFrames) : 1;
    int nBase0 = 0;
    int nBase1 = (nDir == 1) ? (-g_Config.m_nScreenHeight - nWidth) : (g_Config.m_nScreenHeight + nWidth);
    int nFrame = 0;
    for (int nPos = 0; nPos < nDist; nPos++) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nPos = (nFrame * nStep < nDist) ? (nFrame * nStep) : nDist;
        if (nDir == 1) {
            pSprite[0]->SetPos(*(const POINT*)&MakeSize(0, nBase0 + nPos));
            pSprite[1]->SetPos(*(const POINT*)&MakeSize(0, nBase1 + nPos));
        } else {
            pSprite[0]->SetPos(*(const POINT*)&MakeSize(0, nBase0 - nPos));
            pSprite[1]->SetPos(*(const POINT*)&MakeSize(0, nBase1 - nPos));
        }
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    for (i = 0; i < 2; i++) {
        if (pSprite[i] != NULL) {
            pSprite[i]->Release();
            pSprite[i]->Detach();
            delete pSprite[i];
            pSprite[i] = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x1400dd750
void CEventBackEffect::StripeSlant1(int nDir, int nWidth, int nFrames) {
    int nDist = g_Config.m_nScreenWidth + g_Config.m_nScreenHeight + nWidth;
    int nStep = (nDist / nFrames > 1) ? (nDist / nFrames) : 1;
    CSlantSprite* pSlant = new CSlantSprite();
    pSlant->Create(nWidth, 1);
    int nFrame = 0;
    for (int nPos = 0; nPos < nDist; nPos++) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nPos = (nFrame * nStep < nDist) ? (nFrame * nStep) : nDist;
        if (nDir == 0) {
            pSlant->SetSlantUL(nPos);
        } else {
            pSlant->SetSlantDR(nPos);
        }
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    if (pSlant != NULL) {
        pSlant->Release();
        delete pSlant;
        pSlant = NULL;
    }
}

// FUNCTION: DK4HD 0x1400dda40
void CEventBackEffect::StripeSlant2(int nDir, int nWidth, int nFrames) {
    int nDist = g_Config.m_nScreenWidth + g_Config.m_nScreenHeight + nWidth;
    int nStep = (nDist / nFrames > 1) ? (nDist / nFrames) : 1;
    CSlantSprite* pSlant = new CSlantSprite();
    pSlant->Create(nWidth, 1);
    int nFrame = 0;
    for (int nPos = 0; nPos < nDist; nPos++) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nPos = (nFrame * nStep < nDist) ? (nFrame * nStep) : nDist;
        if (nDir == 0) {
            pSlant->SetSlantUR(nPos);
        } else {
            pSlant->SetSlantDL(nPos);
        }
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    if (pSlant != NULL) {
        pSlant->Release();
        delete pSlant;
        pSlant = NULL;
    }
}

// FUNCTION: DK4HD 0x1400ddd30
void CEventBackEffect::StripeH(int nDir, int nWidth, int nFrames) {
    CSurfaceSprite* pSprite[2];
    int i;
    for (i = 0; i < 2; i++) {
        pSprite[i] = new CSurfaceSprite();
        pSprite[i]->Create((const CSize*)&MakeSize(1920, 1080));
        RECT rc = ScaleRect(MakeRectLTRB(0, 0, 1920, 1080), TRUE);
        pSprite[i]->Attach(rc, 1, NULL);
        CSurface_FillRectColor(pSprite[i], NULL, 0);
    }
    int nDist = g_Config.m_nScreenWidth + nWidth;
    int nStep = (nDist / nFrames > 1) ? (nDist / nFrames) : 1;
    int nBase0 = 0;
    int nBase1 = (nDir == 0) ? (-g_Config.m_nScreenWidth - nWidth) : (g_Config.m_nScreenWidth + nWidth);
    pSprite[0]->SetPos(*(const POINT*)&MakeSize(nBase0, 0));
    pSprite[1]->SetPos(*(const POINT*)&MakeSize(nBase1, 0));
    int nFrame = 0;
    for (int nPos = 0; nPos < nDist; nPos++) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nPos = (nFrame * nStep < nDist) ? (nFrame * nStep) : nDist;
        if (nDir == 0) {
            pSprite[0]->SetPos(*(const POINT*)&MakeSize(nBase0 + nPos, 0));
            pSprite[1]->SetPos(*(const POINT*)&MakeSize(nBase1 + nPos, 0));
        } else {
            pSprite[0]->SetPos(*(const POINT*)&MakeSize(nBase0 - nPos, 0));
            pSprite[1]->SetPos(*(const POINT*)&MakeSize(nBase1 - nPos, 0));
        }
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    for (i = 0; i < 2; i++) {
        if (pSprite[i] != NULL) {
            pSprite[i]->Release();
            pSprite[i]->Detach();
            delete pSprite[i];
            pSprite[i] = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x1400de890
void CEventBackEffect::DoWave(const SWaveState* pState) {
    CSurface cNewSurfaceSrc;
    cNewSurfaceSrc.Create((const CSize*)&MakeSize(1920, 1080));
    cNewSurfaceSrc.CopyFrom(m_pDestSprite, NULL, NULL);
    SetSrcSurface(&cNewSurfaceSrc);
    RECT sSrcRect;
    RECT sDstRect;
    int nAmp, nPeriod, nWidth, nHeight, nFrame, nPhase, nDecaySq, nHoldFrames, nTotalFrames, nShift, y, nCurAmp;
    RECT rcFullScreen = { 0, 0, 1920, 1080 };
    sSrcRect = rcFullScreen;
    sSrcRect.bottom = 1;
    sDstRect = rcFullScreen;
    sDstRect.bottom = sDstRect.top + 1;
    nWidth = rcFullScreen.right - rcFullScreen.left;
    nHeight = rcFullScreen.bottom - rcFullScreen.top;
    nAmp = pState->m_w0 % nWidth;
    nPeriod = pState->m_w1;
    nHoldFrames = pState->m_w2;
    if (!OnStartEffect()) {
        return;
    }
    nFrame = -1;
    while (nFrame < nHoldFrames) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nHoldFrames) ? nFrame : nHoldFrames;
        nPhase = nFrame % nPeriod;
        for (y = 0; y < nHeight; y++) {
            nShift = (int)(std::cos(6.283185307 * nPhase / nPeriod) * nAmp);
            sSrcRect.top = y;
            sSrcRect.bottom = y + 1;
            sDstRect.top = rcFullScreen.top + y;
            sDstRect.bottom = sDstRect.top + 1;
            if (nShift >= 0) {
                sSrcRect.left = 0;
                sSrcRect.right = nWidth - nShift;
                sDstRect.left = rcFullScreen.left + nShift;
                sDstRect.right = rcFullScreen.right;
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                if (nShift > 0) {
                    sSrcRect.left = sSrcRect.right;
                    sSrcRect.right = nWidth;
                    sDstRect.left = rcFullScreen.left;
                    sDstRect.right = sDstRect.left + nWidth - sSrcRect.left;
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                }
            } else {
                sSrcRect.left = -nShift;
                sSrcRect.right = nWidth;
                sDstRect.left = rcFullScreen.left;
                sDstRect.right = sDstRect.left + nWidth + nShift;
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                sSrcRect.left = 0;
                sSrcRect.right = -nShift;
                sDstRect.left = nWidth + nShift;
                sDstRect.right = sDstRect.left - nShift;
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            }
            nPhase = (nPhase + 1) % nPeriod;
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            cNewSurfaceSrc.Release();
            return;
        }
    }
    nDecaySq = pState->m_w3 * pState->m_w3;
    nTotalFrames = pState->m_w3 + pState->m_w2;
    nFrame = nHoldFrames - 1;
    while (nFrame < nTotalFrames) {
        nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
            ? (int)((GetTime() - m_dwStartTime) / 33)
            : (nFrame + 1);
        nFrame = (nFrame < nTotalFrames) ? nFrame : nTotalFrames;
        if (nFrame >= nTotalFrames) {
            m_pDestSprite->CopyFrom(m_pSrcSurface, &rcFullScreen, &rcFullScreen);
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
        }
        nPhase = nFrame % nPeriod;
        switch (pState->m_w4) {
        case 2:
            nCurAmp = nAmp * (nTotalFrames - nFrame) * (nTotalFrames - nFrame) / nDecaySq;
            break;
        case 1:
            nCurAmp = nAmp - nAmp * (nFrame - nHoldFrames) * (nFrame - nHoldFrames) / nDecaySq;
            break;
        default:
            nCurAmp = -nAmp * (nFrame - nHoldFrames) / (nTotalFrames - nHoldFrames) + nAmp;
            break;
        }
        for (y = 0; y < nHeight; y++) {
            nShift = (int)(std::cos(6.283185307 * nPhase / nPeriod) * nCurAmp);
            sSrcRect.top = y;
            sSrcRect.bottom = y + 1;
            sDstRect.top = rcFullScreen.top + y;
            sDstRect.bottom = sDstRect.top + 1;
            if (nShift >= 0) {
                sSrcRect.left = 0;
                sSrcRect.right = nWidth - nShift;
                sDstRect.left = rcFullScreen.left + nShift;
                sDstRect.right = rcFullScreen.right;
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                if (nShift > 0) {
                    sSrcRect.left = sSrcRect.right;
                    sSrcRect.right = nWidth;
                    sDstRect.left = rcFullScreen.left;
                    sDstRect.right = sDstRect.left + nWidth - sSrcRect.left;
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                }
            } else {
                sSrcRect.left = -nShift;
                sSrcRect.right = nWidth;
                sDstRect.left = rcFullScreen.left;
                sDstRect.right = sDstRect.left + nWidth + nShift;
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                sSrcRect.left = 0;
                sSrcRect.right = -nShift;
                sDstRect.left = nWidth + nShift;
                sDstRect.right = sDstRect.left - nShift;
                m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
            }
            nPhase = (nPhase + 1) % nPeriod;
        }
        m_pDestSprite->Invalidate();
        if (!OnStepFrame(nFrame)) {
            break;
        }
    }
    cNewSurfaceSrc.Release();
}

// FUNCTION: DK4HD 0x1400cfe20
BOOL CEventAnimation::ExecVideoCmd() {
    switch (*(const uint16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 2)) {
    case 0:
        break;
    case 1:
        m_dwBgColor = *(const DWORD*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 8);
        break;
    case 2: {
        if (m_pCgSurface0 != NULL) {
            m_pCgSurface0->Release();
            delete m_pCgSurface0;
            m_pCgSurface0 = NULL;
        }
        int nCgId = *(const uint16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 6);
        SEventBgFile sEventBG(nCgId);
        m_pCgSurface0 = new CSurface();
        m_pCgSurface0->LoadFromFile(sEventBG.m_pszFile, sEventBG.m_nIndex, 0, 0);
        break;
    }
    case 3: {
        if (m_pCgSurface1 != NULL) {
            m_pCgSurface1->Release();
            delete m_pCgSurface1;
            m_pCgSurface1 = NULL;
        }
        int nCgId = *(const uint16_t*)((const uint8_t*)m_sTracks.m_apCmdPtr[0] + 6);
        SEventBgFile sEventBG(nCgId);
        m_pCgSurface1 = new CSurface();
        m_pCgSurface1->LoadFromFile(sEventBG.m_pszFile, sEventBG.m_nIndex, 0, 0);
        break;
    }
    case 4: {
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[0];
        DoFillEffect(*(const int32_t*)(pCmd + 8),
                     (const RECT*)(pCmd + 0x0C),
                     *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1);
        break;
    }
    case 5:
    case 6: {
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[0];
        DoCgEffect(*(const int32_t*)(pCmd + 8),
                   (const RECT*)(pCmd + 0x1C),
                   (const RECT*)(pCmd + 0x0C),
                   *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1,
                   5);
        break;
    }
    case 7: {
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[0];
        int nFrames = *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1;
        if (*(const int16_t*)(pCmd + 4) >= *(const int16_t*)(pCmd + 6) ||
            GetTime() >= (DWORD)(*(const int16_t*)(pCmd + 6) * 33) + m_dwAnimStartTime) {
            CSurface_FillRectColor(m_pDestSprite, (const RECT*)(pCmd + 0x18), m_dwBgColor);
            DoCgEffect(0, (const RECT*)(pCmd + 0x38), (const RECT*)(pCmd + 0x28), 1, 7);
            break;
        }
        int nDSrcL = *(const int32_t*)(pCmd + 0x28) - *(const int32_t*)(pCmd + 0x08);
        int nDSrcT = *(const int32_t*)(pCmd + 0x2C) - *(const int32_t*)(pCmd + 0x0C);
        int nDSrcW = *(const int32_t*)(pCmd + 0x30) - *(const int32_t*)(pCmd + 0x10);
        int nDSrcH = *(const int32_t*)(pCmd + 0x34) - *(const int32_t*)(pCmd + 0x14);
        int nDDstL = *(const int32_t*)(pCmd + 0x38) - *(const int32_t*)(pCmd + 0x18);
        int nDDstT = *(const int32_t*)(pCmd + 0x3C) - *(const int32_t*)(pCmd + 0x1C);
        int nDDstW = *(const int32_t*)(pCmd + 0x40) - *(const int32_t*)(pCmd + 0x20);
        int nDDstH = *(const int32_t*)(pCmd + 0x44) - *(const int32_t*)(pCmd + 0x24);
        RECT sClrRect = *(const RECT*)(pCmd + 0x18);
        if (!OnStartEffect()) {
            break;
        }
        int nFrame = 0;
        while (nFrame < nFrames) {
            nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                ? (int)((GetTime() - m_dwStartTime) / 33)
                : (nFrame + 1);
            nFrame = (nFrame < nFrames) ? nFrame : nFrames;
            RECT sSrcRect;
            sSrcRect.left = nDSrcL * nFrame / nFrames + *(const int32_t*)(pCmd + 0x08);
            sSrcRect.top = nDSrcT * nFrame / nFrames + *(const int32_t*)(pCmd + 0x0C);
            sSrcRect.right = sSrcRect.left + *(const int32_t*)(pCmd + 0x10) + nDSrcW * nFrame / nFrames;
            sSrcRect.bottom = sSrcRect.top + *(const int32_t*)(pCmd + 0x14) + nDSrcH * nFrame / nFrames;
            RECT sDstRect;
            sDstRect.left = nDDstL * nFrame / nFrames + *(const int32_t*)(pCmd + 0x18);
            sDstRect.top = nDDstT * nFrame / nFrames + *(const int32_t*)(pCmd + 0x1C);
            sDstRect.right = sDstRect.left + *(const int32_t*)(pCmd + 0x20) + nDDstW * nFrame / nFrames;
            sDstRect.bottom = sDstRect.top + *(const int32_t*)(pCmd + 0x24) + nDDstH * nFrame / nFrames;
            CSurface_FillRectColor(m_pDestSprite, &sClrRect, m_dwBgColor);
            SetRect(&sClrRect, sDstRect.left, sDstRect.top, sDstRect.right, sDstRect.bottom);
            BltSurfaceEx(((CDk4Mouse*)m_pDestSprite)->GetMouseTexture(), &sClrRect, ((CDk4Mouse*)m_pCgSurface0)->GetMouseTexture(), &sSrcRect, 0, NULL, 0, 255, 0);
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
        }
        break;
    }
    case 8: {
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[0];
        int nFrames = *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1;
        if (*(const int16_t*)(pCmd + 4) >= *(const int16_t*)(pCmd + 6) ||
            GetTime() >= (DWORD)(*(const int16_t*)(pCmd + 6) * 33) + m_dwAnimStartTime) {
            CSurface_FillRectColor(m_pDestSprite, (const RECT*)(pCmd + 0x18), m_dwBgColor);
            DoCgEffect(0, (const RECT*)(pCmd + 0x38), (const RECT*)(pCmd + 0x28), 1, 7);
            break;
        }
        int nDSrcL = *(const int32_t*)(pCmd + 0x28) - *(const int32_t*)(pCmd + 0x08);
        int nDSrcT = *(const int32_t*)(pCmd + 0x2C) - *(const int32_t*)(pCmd + 0x0C);
        int nDSrcW = *(const int32_t*)(pCmd + 0x30) - *(const int32_t*)(pCmd + 0x10);
        int nDSrcH = *(const int32_t*)(pCmd + 0x34) - *(const int32_t*)(pCmd + 0x14);
        int nDDstL = *(const int32_t*)(pCmd + 0x38) - *(const int32_t*)(pCmd + 0x18);
        int nDDstT = *(const int32_t*)(pCmd + 0x3C) - *(const int32_t*)(pCmd + 0x1C);
        int nDDstW = *(const int32_t*)(pCmd + 0x40) - *(const int32_t*)(pCmd + 0x20);
        int nDDstH = *(const int32_t*)(pCmd + 0x44) - *(const int32_t*)(pCmd + 0x24);
        RECT sClrRect = *(const RECT*)(pCmd + 0x18);
        if (!OnStartEffect()) {
            break;
        }
        int nFrame = 0;
        while (nFrame < nFrames) {
            nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                ? (int)((GetTime() - m_dwStartTime) / 33)
                : (nFrame + 1);
            nFrame = (nFrame < nFrames) ? nFrame : nFrames;
            RECT sSrcRect;
            sSrcRect.left = nDSrcL * nFrame / nFrames + *(const int32_t*)(pCmd + 0x08);
            sSrcRect.top = nDSrcT * nFrame / nFrames + *(const int32_t*)(pCmd + 0x0C);
            sSrcRect.right = sSrcRect.left + *(const int32_t*)(pCmd + 0x10) + nDSrcW * nFrame / nFrames;
            sSrcRect.bottom = sSrcRect.top + *(const int32_t*)(pCmd + 0x14) + nDSrcH * nFrame / nFrames;
            RECT sDstRect;
            sDstRect.left = nDDstL * nFrame / nFrames + *(const int32_t*)(pCmd + 0x18);
            sDstRect.top = nDDstT * nFrame / nFrames + *(const int32_t*)(pCmd + 0x1C);
            sDstRect.right = sDstRect.left + *(const int32_t*)(pCmd + 0x20) + nDDstW * nFrame / nFrames;
            sDstRect.bottom = sDstRect.top + *(const int32_t*)(pCmd + 0x24) + nDDstH * nFrame / nFrames;
            CSurface_FillRectColor(m_pDestSprite, &sClrRect, m_dwBgColor);
            SetRect(&sClrRect, sDstRect.left, sDstRect.top, sDstRect.right, sDstRect.bottom);
            BltSurfaceEx(((CDk4Mouse*)m_pDestSprite)->GetMouseTexture(), &sClrRect, ((CDk4Mouse*)m_pCgSurface1)->GetMouseTexture(), &sSrcRect, 0, NULL, 0, 255, 0);
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
        }
        break;
    }
    case 9:
    case 10: {
        CSurface cNewSurfaceSrc;
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[0];
        PrepCgSurface(&cNewSurfaceSrc, (const RECT*)(pCmd + 0x20), (const RECT*)(pCmd + 0x10), 9);
        RECT sSrcRect = *(const RECT*)(pCmd + 0x10);
        sSrcRect.bottom = 1;
        RECT sDstRect = *(const RECT*)(pCmd + 0x20);
        sDstRect.bottom = sDstRect.top + 1;
        int nAmp, nPeriod, nWidth, nHeight, nFrame, nPhase, nDecaySq, nHoldFrames, nTotalFrames, nShift, y, nCurAmp;
        nWidth = *(const int32_t*)(pCmd + 0x28) - *(const int32_t*)(pCmd + 0x20);
        nHeight = *(const int32_t*)(pCmd + 0x2C) - *(const int32_t*)(pCmd + 0x24);
        nAmp = *(const int16_t*)(pCmd + 0x0C) % nWidth;
        nPeriod = *(const int16_t*)(pCmd + 0x0E);
        nHoldFrames = *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4);
        if (!OnStartEffect()) {
            break;
        }
        nFrame = -1;
        while (nFrame < nHoldFrames) {
            nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                ? (int)((GetTime() - m_dwStartTime) / 33)
                : (nFrame + 1);
            nFrame = (nFrame < nHoldFrames) ? nFrame : nHoldFrames;
            nPhase = nFrame % nPeriod;
            for (y = 0; y < nHeight; y++) {
                nShift = (int)(std::cos(6.283185307 * nPhase / nPeriod) * nAmp);
                sSrcRect.top = y;
                sSrcRect.bottom = y + 1;
                sDstRect.top = *(const int32_t*)(pCmd + 0x24) + y;
                sDstRect.bottom = sDstRect.top + 1;
                if (nShift >= 0) {
                    sSrcRect.left = 0;
                    sSrcRect.right = nWidth - nShift;
                    sDstRect.left = *(const int32_t*)(pCmd + 0x20) + nShift;
                    sDstRect.right = *(const int32_t*)(pCmd + 0x28);
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                    if (nShift > 0) {
                        sSrcRect.left = sSrcRect.right;
                        sSrcRect.right = nWidth;
                        sDstRect.left = *(const int32_t*)(pCmd + 0x20);
                        sDstRect.right = sDstRect.left + nWidth - sSrcRect.left;
                        m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                    }
                } else {
                    sSrcRect.left = -nShift;
                    sSrcRect.right = nWidth;
                    sDstRect.left = *(const int32_t*)(pCmd + 0x20);
                    sDstRect.right = sDstRect.left + nWidth + nShift;
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                    sSrcRect.left = 0;
                    sSrcRect.right = -nShift;
                    sDstRect.left = nWidth + nShift;
                    sDstRect.right = sDstRect.left - nShift;
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                }
                nPhase = (nPhase + 1) % nPeriod;
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                cNewSurfaceSrc.Release();
                return IsContinue();
            }
        }
        nDecaySq = (*(const int16_t*)(pCmd + 8) - *(const int16_t*)(pCmd + 6)) *
                   (*(const int16_t*)(pCmd + 8) - *(const int16_t*)(pCmd + 6));
        nTotalFrames = *(const int16_t*)(pCmd + 8) - *(const int16_t*)(pCmd + 4);
        nFrame = nHoldFrames - 1;
        while (nFrame < nTotalFrames) {
            nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                ? (int)((GetTime() - m_dwStartTime) / 33)
                : (nFrame + 1);
            nFrame = (nFrame < nTotalFrames) ? nFrame : nTotalFrames;
            if (nFrame >= nTotalFrames) {
                m_pDestSprite->CopyFrom(m_pSrcSurface, (const RECT*)(pCmd + 0x20), (const RECT*)(pCmd + 0x10));
                m_pDestSprite->Invalidate();
                if (!OnStepFrame(nFrame)) {
                    break;
                }
            }
            nPhase = nFrame % nPeriod;
            switch (*(const uint16_t*)(pCmd + 0x0A)) {
            case 2:
                nCurAmp = nAmp * (nTotalFrames - nFrame) * (nTotalFrames - nFrame) / nDecaySq;
                break;
            case 1:
                nCurAmp = nAmp - nAmp * (nFrame - nHoldFrames) * (nFrame - nHoldFrames) / nDecaySq;
                break;
            default:
                nCurAmp = -nAmp * (nFrame - nHoldFrames) / (nTotalFrames - nHoldFrames) + nAmp;
                break;
            }
            for (y = 0; y < nHeight; y++) {
                nShift = (int)(std::cos(6.283185307 * nPhase / nPeriod) * nCurAmp);
                sSrcRect.top = y;
                sSrcRect.bottom = y + 1;
                sDstRect.top = *(const int32_t*)(pCmd + 0x24) + y;
                sDstRect.bottom = sDstRect.top + 1;
                if (nShift >= 0) {
                    sSrcRect.left = 0;
                    sSrcRect.right = nWidth - nShift;
                    sDstRect.left = *(const int32_t*)(pCmd + 0x20) + nShift;
                    sDstRect.right = *(const int32_t*)(pCmd + 0x28);
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                    if (nShift > 0) {
                        sSrcRect.left = sSrcRect.right;
                        sSrcRect.right = nWidth;
                        sDstRect.left = *(const int32_t*)(pCmd + 0x20);
                        sDstRect.right = sDstRect.left + nWidth - sSrcRect.left;
                        m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                    }
                } else {
                    sSrcRect.left = -nShift;
                    sSrcRect.right = nWidth;
                    sDstRect.left = *(const int32_t*)(pCmd + 0x20);
                    sDstRect.right = sDstRect.left + nWidth + nShift;
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                    sSrcRect.left = 0;
                    sSrcRect.right = -nShift;
                    sDstRect.left = nWidth + nShift;
                    sDstRect.right = sDstRect.left - nShift;
                    m_pDestSprite->CopyFrom(m_pSrcSurface, &sDstRect, &sSrcRect);
                }
                nPhase = (nPhase + 1) % nPeriod;
            }
            m_pDestSprite->Invalidate();
            if (!OnStepFrame(nFrame)) {
                break;
            }
        }
        cNewSurfaceSrc.Release();
    }
        break;
    case 11:
    case 12: {
        CSurface cNewSurfaceSrc;
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[0];
        RECT sRect;
        if (*(const uint16_t*)(pCmd + 8) < 2) {
            SetRect(&sRect, 0, 0,
                    *(const int32_t*)(pCmd + 0x24) - *(const int32_t*)(pCmd + 0x1C),
                    *(const int16_t*)(pCmd + 0x0A));
        } else {
            SetRect(&sRect, 0, 0,
                    *(const int16_t*)(pCmd + 0x0A),
                    *(const int32_t*)(pCmd + 0x28) - *(const int32_t*)(pCmd + 0x20));
        }
        PrepCgSurface(&cNewSurfaceSrc, &sRect, (const RECT*)(pCmd + 0x0C), 11);
        switch (*(const uint16_t*)(pCmd + 8)) {
        case 0:
            EffectSlideUp((const RECT*)(pCmd + 0x1C),
                          *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1);
            break;
        case 1:
            EffectSlideDown((const RECT*)(pCmd + 0x1C),
                            *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1);
            break;
        case 2:
            EffectSlideLeft((const RECT*)(pCmd + 0x1C),
                            *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1);
            break;
        case 3:
            EffectSlideRight((const RECT*)(pCmd + 0x1C),
                             *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1);
            break;
        }
        cNewSurfaceSrc.Release();
    }
        break;
    case 13: {
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[0];
        SStripeState sStripeState;
        sStripeState.m_n0 = *(const uint16_t*)(pCmd + 0x0E);
        sStripeState.m_n1 = *(const uint16_t*)(pCmd + 0x08);
        sStripeState.m_n2 = *(const uint16_t*)(pCmd + 0x0A);
        sStripeState.m_n4 = *(const uint16_t*)(pCmd + 0x0C);
        DoStripe(&sStripeState, *(const int16_t*)(pCmd + 6) - *(const int16_t*)(pCmd + 4) + 1);
        break;
    }
    case 14: {
        if (!OnStartEffect()) {
            break;
        }
        const uint8_t* pCmd = (const uint8_t*)m_sTracks.m_apCmdPtr[0];
        int nFrame = *(const int16_t*)(pCmd + 4) - 1;
        while (nFrame < *(const int16_t*)(pCmd + 6)) {
            nFrame = ((int)((GetTime() - m_dwStartTime) / 33) > nFrame + 1)
                ? (int)((GetTime() - m_dwStartTime) / 33)
                : (nFrame + 1);
            nFrame = (nFrame < *(const int16_t*)(pCmd + 6)) ? nFrame : *(const int16_t*)(pCmd + 6);
            if (!OnStepFrame(nFrame - *(const int16_t*)(pCmd + 4))) {
                break;
            }
        }
        break;
    }
    }
    return IsContinue();
}
