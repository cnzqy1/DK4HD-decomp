#include "Base/UiLayout.h"

#include "SeaAreaMap.h"
#include "Base/InputManager.h"

#include "Base/Config.h"
#include "Base/DisplayManager.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

// ============================================================================
// External engine / game declarations (owned by other TUs)
// ============================================================================

struct SRenderCmdBase {
    int   nType;   // +0x00
    void* pTarget; // +0x08
};
static_assert(sizeof(SRenderCmdBase) == 0x10, "SRenderCmdBase size");

struct SRenderCmdLine : public SRenderCmdBase {
    SRenderCmdLine(); // 0x14020d420

    POINT  aPoints[6];  // +0x10
    int    nPointCount; // +0x40
    SKtglColor color;       // +0x44
};
static_assert(sizeof(SRenderCmdLine) == 0x48, "SRenderCmdLine size");

class CRenderQueue {
public:
    void PushCommand(SRenderCmdBase* pCmd); // 0x140059ac0
};

extern CRenderQueue* GetRenderQueue(); // 0x14003e890

#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))
#define AS_SZ(x) (*reinterpret_cast<const SIZE*>(&(x)))


struct CCrustPos : public SPoint {
    operator POINT() const; // 0x1400ea610 (Fleet.cpp: CCrustPos::ToPos; /Od requires conversion operator for lea rdx)
};
static_assert(sizeof(CCrustPos) == 8, "CCrustPos size");

struct SRoute {
    BOOL IsPlayerShareBoth() const;                         // 0x1401f3fe0
    BOOL HasForceShareBoth(EForce eForce) const;            // 0x1401f4080
    int  GetPoints(SPoint* pOut) const;                     // 0x1401f4a10
    BOOL IsValidBoth() const;                               // 0x1401f5770
    BOOL IsInSeaArea(ESeaArea eArea, BOOL bBoth) const;     // 0x1401f58c0
};

class CObject {
public:
    virtual int         GetObjectType() const = 0; // slot 0 (+0x00)
    virtual int         GetObjectID() const = 0;   // slot 1 (+0x08)
    virtual const char* GetName() const = 0;       // slot 2 (+0x10)
    virtual int         GetNameLength() const = 0; // slot 3 (+0x18)
    virtual int         IsValid() const = 0;       // slot 4 (+0x20)

    int GetObjectKey() const; // 0x1402114e0
};
static_assert(sizeof(CObject) == 8, "CObject size");

struct SGameSeed;
class CSaveDataFile;

class CSaveObject : public CObject {
public:
    virtual void Init(SGameSeed* pInfo) = 0;
    virtual int  Save(CSaveDataFile* pFile) const = 0;
    virtual int  Load(CSaveDataFile* pFile) = 0;
};
static_assert(sizeof(CSaveObject) == 8, "CSaveObject size");

class CTown : public CSaveObject, public CLocator {
public:
    int IsCapital() const;            // 0x140262730
    int GetShare(EForce eForce) const; // 0x1402629a0
};

class CVillage : public CObject, public CLocator {
public:
    int GetAreaRect(int nIndex, SPoint* pPos, SPoint* pSize) const; // 0x1402a0220
    int IsDiscovered() const;                                       // 0x1402a06d0
};

class CFleet : public CSaveObject, public CLocator {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
    int IsPlayerOrVassalFleet(); // 0x140105ad0
    int GetOrder() const; // 0x1400c4dc0
};

class CFleetElement;
class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

extern void* fn_1400f21a0(void* a1, int a2);  // 0x1400f21a0
extern int   fn_1400f1f80(void* a1);          // 0x1400f1f80
extern int   fn_1400f8fc0(void* a1);          // 0x1400f8fc0
extern int   fn_1400f9350(void* a1);          // 0x1400f9350
extern BOOL  fn_1401ae800(const void* self);  // 0x1401ae800

class CRouteMap : public CView {
public:
    virtual void vfunc_F0();
    virtual void vfunc_F8();
    virtual void vfunc_100();
    virtual void vfunc_108();
    virtual void vfunc_110();
    virtual void vfunc_118();
    virtual void vfunc_120();
    virtual void vfunc_128();
    virtual void vfunc_130();
    virtual void vfunc_138();
    virtual void vfunc_140();
    virtual void vfunc_148();
    virtual BOOL IsTownVisible(ETown eTown, ESeaArea eArea); // slot 42 (+0x150)
    virtual BOOL IsFleetVisible(EFleet eFleet);                // slot 43 (+0x158)
    virtual BOOL IsFleetSelectable(EFleet eFleet);             // slot 44 (+0x160)
    virtual const char* GetObjectBalloonText(CObject* pObj, CLocator* pLoc, BOOL bPiled); // slot 45 (+0x168)
    virtual void OnCreateTownView(CSeaAreaTownView* pTownView);  // slot 46 (+0x170)

    CSurface* GetMapSurface(); // 0x140211000

    uint8_t   m_pad80[0x68];   // +0x80..+0xE7
    CSurface* m_pBgSprite;   // +0xE8
};
static_assert(offsetof(CRouteMap, m_pBgSprite) == 0xE8, "CRouteMap::m_pBgSprite");


POINT operator/(const SIZE& a, int n);         // 0x140033f30
RECT& OffsetRectY(RECT& rc, int dy);           // 0x140034390
SIZE  MakeSize(int cx, int cy);                // 0x1400360c0
RECT  MakeRectFromSize(const SIZE& sz);        // 0x140036130

struct SSeaAreaByte {
    uint8_t m_byVal;
    int Get() const; // 0x140210f90
};

struct SSeaAreaFlagByte {
    uint8_t m_byFlags;
    static uint8_t GetBit(int nBit);  // 0x140210fb0
    int GetFlag(int nBit) const;      // 0x140211170
};

extern CInputManager g_DInputManager; // 0x1442968f0

extern POINT    ScalePoint(POINT pt, BOOL bScale);                       // 0x14002efa0
extern RECT     ScaleRect(RECT rc, BOOL bScale);                         // 0x14002f050
extern CBalloon* GetBalloon();                                           // 0x14002f9a0
extern BOOL     CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor); // 0x140034dc0
extern BOOL     CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern BOOL     IsSameMemoryType(int a, int b);                          // 0x140063e20
extern CTown*   GetTownByID(int eTown);                                  // 0x1400a8330
extern CVillage* GetVillage(EVillage eVillage);                          // 0x1400b5110
extern CFleet*  GetFleet(int nId);                                       // 0x1400bbb60
extern int      MakeObjectID(int eType, int nIndex);                     // 0x1400bbc80
extern CObject* GetObjectByID(int nObjId);                               // 0x1400bbfd0
extern int      GetPlayerForceIdHelper();                                // 0x1400c6090
extern SRoute*  GetRoute(ERoute eRoute);                                 // 0x1401f4e90
extern const SSeaAreaData* GetSeaAreaData(int nSeaArea);                 // 0x14020c3f0
extern const SSeaAreaData* GetSeaAreaMapData(int nSeaAreaMap);           // 0x14020c430
extern CFleetElement* GetFleetElement();                                 // 0x1402a7c30

// ============================================================================
// File-scope constants (dynamically initialized via ScalePoint/ScaleRect)
// ============================================================================

static const POINT SIZE_FLEET_MARKER = ScalePoint({ 0x20, 0x20 }, TRUE);           // 0x14429f8f8
static const POINT POS_SEAAREAMAP    = ScalePoint({ 0x160, 0x7C }, TRUE);          // 0x14429f900
static const RECT  RC_SEAAREAMAP     = ScaleRect({ 0x160, 0x7C, 0x620, 0x39C }, TRUE); // 0x14429f908

static const POINT POS_SEAAREAMAP_ZERO = { 0, 0 }; // 0x14058c810

// ============================================================================
// Static enum pre-increment operators & local helpers
// ============================================================================

// FUNCTION: DK4HD 0x14020dd90
static EFleet& operator++(EFleet& rVal) {
    rVal = (EFleet)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14020ddc0
static EForceColor& operator++(EForceColor& rVal) {
    rVal = (EForceColor)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14020ddf0
static ERoute& operator++(ERoute& rVal) {
    rVal = (ERoute)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14020de20
static ETown& operator++(ETown& rVal) {
    rVal = (ETown)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14020de50
static ETownKind& operator++(ETownKind& rVal) {
    rVal = (ETownKind)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14020de80
static EVillage& operator++(EVillage& rVal) {
    rVal = (EVillage)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x14020deb0
static EVillageBlindArea& operator++(EVillageBlindArea& rVal) {
    rVal = (EVillageBlindArea)(rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140211680
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1402118f0
static ESeaArea SeaAreaMapToSeaArea(ESeaAreaMap eAreaMap) {
    if (eAreaMap >= SEAAREAMAP_NORTH_SEA && eAreaMap < SEAAREAMAP_WORLD) {
        return (ESeaArea)eAreaMap;
    }
    return SEAAREA_ALL;
}

// FUNCTION: DK4HD 0x1402124d0
static BOOL IsPileableViewId(intptr_t nId) {
    return ((nId >= 0x2F && nId < 0x90) || (nId >= 0xA8 && nId < 0xED)) ? TRUE : FALSE;
}

// ============================================================================
// Inline / COMDAT helper methods emitted in SeaAreaMap.cpp
// ============================================================================

// FUNCTION: DK4HD 0x14020d420
SRenderCmdLine::SRenderCmdLine() {
    nType = 6;
}

// FUNCTION: DK4HD 0x140210f90
int SSeaAreaByte::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140210fb0
uint8_t SSeaAreaFlagByte::GetBit(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x140211170
int SSeaAreaFlagByte::GetFlag(int nBit) const {
    return m_byFlags & GetBit(nBit);
}

// FUNCTION: DK4HD 0x140211000
CSurface* CRouteMap::GetMapSurface() {
    return m_pBgSprite;
}

// FUNCTION: DK4HD 0x140211020
POINT CBalloon::GetPos() const {
    return *(const POINT*)(pad_50 + 0x0C);
}

// FUNCTION: DK4HD 0x1402114e0
int CObject::GetObjectKey() const {
    return MakeObjectID(GetObjectType(), GetObjectID());
}

// ============================================================================
// SObjectBalloonState
// ============================================================================

// FUNCTION: DK4HD 0x14020d440
SObjectBalloonState::SObjectBalloonState() {
    m_nObjectKey = -1;
    m_bPiled = FALSE;
}

// FUNCTION: DK4HD 0x1402123d0
BOOL SObjectBalloonState::IsValid() const {
    return (m_nObjectKey != -1) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140212450
BOOL SObjectBalloonState::IsSame(int nObjectKey, BOOL bPiled) const {
    return (nObjectKey == m_nObjectKey && IsSameMemoryType(bPiled, m_bPiled)) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140213840
void SObjectBalloonState::Set(int nObjectKey, BOOL bPiled) {
    m_nObjectKey = nObjectKey;
    m_bPiled = bPiled;
}

// ============================================================================
// CPileData
// ============================================================================

// FUNCTION: DK4HD 0x14020c520
CPileData::CPileData(CSeaAreaMapObject* pObject) {
    m_pObject = pObject;
}

// FUNCTION: DK4HD 0x140211230
const char* CPileData::GetName() {
    intptr_t nId = m_pObject->GetId();
    if (nId >= 0x2F && nId < 0x90) {
        ETown eTown = (ETown)(nId - 0x2F);
        return GetTownByID(eTown)->GetName();
    } else if (nId >= 0xA8 && nId < 0xED) {
        EFleet eFleet = (EFleet)(nId - 0xA8);
        return GetFleet(eFleet)->GetName();
    }
    return "";
}

// FUNCTION: DK4HD 0x140211c00
CSeaAreaMapObject* CPileData::GetView() {
    return m_pObject;
}

// ============================================================================
// CPileMaster
// ============================================================================

// FUNCTION: DK4HD 0x14020c590
CPileMaster::CPileMaster() {
}

// FUNCTION: DK4HD 0x14020d4b0
CPileMaster::~CPileMaster() {
    Clear();
}

// FUNCTION: DK4HD 0x14020e930
BOOL CPileMaster::Add(CPileData* pData) {
    return CSimpleList::AddTail(pData);
}

// FUNCTION: DK4HD 0x140210460
void CPileMaster::Clear() {
    while (GetHead() != NULL) {
        CPileData* pData = GetHead();
        CSimpleList::Remove(pData);
        delete pData;
    }
}

// FUNCTION: DK4HD 0x1402113a0
CPileData* CPileMaster::GetNext(CPileData* pData) {
    return (CPileData*)CSimpleList::GetNext(pData);
}

// FUNCTION: DK4HD 0x140211560
CPileData* CPileMaster::GetAt(int nIndex) {
    int nCur = 0;
    CPileData* pData = GetHead();
    while (pData != NULL) {
        if (nCur == nIndex) {
            return pData;
        }
        ++nCur;
        pData = GetNext(pData);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140211600
int CPileMaster::GetCount() {
    int nCount = 0;
    CPileData* pData = GetHead();
    while (pData != NULL) {
        ++nCount;
        pData = GetNext(pData);
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140211b60
CPileData* CPileMaster::GetHead() {
    return (CPileData*)CSimpleList::GetHead();
}

// ============================================================================
// CPileMenuData
// ============================================================================

// FUNCTION: DK4HD 0x14020c5f0
CPileMenuData::CPileMenuData(const POINT& ptPos)
    : CPileMaster(), CMenuData(NULL) {
    m_ptPos = ptPos;
}

// FUNCTION: DK4HD 0x140211050
POINT CPileMenuData::GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize) {
    return CMenuData::GetButtonPos(nIndex, nCount, rBtnSize);
}

// FUNCTION: DK4HD 0x1402110d0
int CPileMenuData::GetCancelIndex() {
    return CPileMaster::GetCount();
}

// FUNCTION: DK4HD 0x140211120
int CPileMenuData::GetCount() {
    return CPileMaster::GetCount() + 1;
}

// FUNCTION: DK4HD 0x140211a90
const char* CPileMenuData::GetText(int nIndex) {
    CPileData* pData = GetAt(nIndex);
    if (pData != NULL) {
        return pData->GetName();
    }
    return "\x83L\x83\x83\x83\x93\x83Z\x83\x8b";
}

// FUNCTION: DK4HD 0x140212560
BOOL CPileMenuData::IsEnabled(int nIndex) {
    CPileData* pData = GetAt(nIndex);
    if (pData != NULL) {
        CSeaAreaMapObject* pView = pData->GetView();
        return (pView != NULL && pView->IsSelectable()) ? TRUE : FALSE;
    }
    return TRUE;
}

// ============================================================================
// CSeaAreaAreaView
// ============================================================================

// FUNCTION: DK4HD 0x14020c6a0
CSeaAreaAreaView::CSeaAreaAreaView() {
}

// FUNCTION: DK4HD 0x14020d560
CSeaAreaAreaView::~CSeaAreaAreaView() {
}

// FUNCTION: DK4HD 0x140211920
CSeaAreaMapView* CSeaAreaAreaView::GetSeaAreaMapView() {
    return dynamic_cast<CSeaAreaMapView*>(GetParent());
}

// FUNCTION: DK4HD 0x140212980
void CSeaAreaAreaView::OnMouseOver(BOOL bOver) {
    CButton::OnMouseOver(bOver);
    CSeaAreaMapView* pMapView = GetSeaAreaMapView();
    if (pMapView != NULL) {
        if (bOver) {
            pMapView->SetAreaBalloon((ESeaArea)(GetId() - 0x0F), GetScreenPos());
        } else {
            pMapView->SetAreaBalloon(SEAAREA_ALL, POS_SEAAREAMAP_ZERO);
        }
    }
}

// ============================================================================
// CSeaAreaMapObject
// ============================================================================

// FUNCTION: DK4HD 0x14020caf0
CSeaAreaMapObject::CSeaAreaMapObject() {
    m_bSelectable = TRUE;
}

// FUNCTION: DK4HD 0x14020d810
CSeaAreaMapObject::~CSeaAreaMapObject() {
}

// FUNCTION: DK4HD 0x1402119a0
CSeaAreaMapView* CSeaAreaMapObject::GetSeaAreaMapView() {
    return dynamic_cast<CSeaAreaMapView*>(GetParent());
}

// FUNCTION: DK4HD 0x140212430
BOOL CSeaAreaMapObject::IsSelectable() const {
    return m_bSelectable;
}

// FUNCTION: DK4HD 0x140212720
void CSeaAreaMapObject::OnMouseMove(const POINT& pos) {
    if (HitTest(pos)) {
        CSeaAreaMapView* pMapView = GetSeaAreaMapView();
        CObject* pObj = GetObject();
        if (pMapView != NULL && pObj != NULL) {
            pMapView->SetObjectBalloon(pObj, GetScreenPos() + (GetRectSize(CModelFlatSprite::GetRect()) / 2));
        }
    }
}

// FUNCTION: DK4HD 0x140212ad0
void CSeaAreaMapObject::OnMouseOver(BOOL bOver) {
    CSeaAreaMapView* pMapView = GetSeaAreaMapView();
    if (pMapView != NULL) {
        if (!bOver) {
            pMapView->SetObjectBalloon(NULL, POS_SEAAREAMAP_ZERO);
        }
    }
}

// FUNCTION: DK4HD 0x140213af0
void CSeaAreaMapObject::SetSelectable(BOOL bSelectable) {
    m_bSelectable = bSelectable;
}

// ============================================================================
// CSeaAreaFleetView
// ============================================================================

// FUNCTION: DK4HD 0x14020c840
CSeaAreaFleetView::CSeaAreaFleetView() {
}

// FUNCTION: DK4HD 0x14020d660
CSeaAreaFleetView::~CSeaAreaFleetView() {
}

// FUNCTION: DK4HD 0x1402111d0
EFleet CSeaAreaFleetView::GetFleet() {
    return (EFleet)(GetId() - 0xA8);
}

// FUNCTION: DK4HD 0x1402113f0
CObject* CSeaAreaFleetView::GetObject() {
    EFleet eFleet = GetFleet();
    return ::GetFleet(eFleet);
}

// ============================================================================
// CSeaAreaTownView
// ============================================================================

// FUNCTION: DK4HD 0x14020cf90
CSeaAreaTownView::CSeaAreaTownView() {
    m_pSubSprite = NULL;
}

// FUNCTION: DK4HD 0x14020dac0
CSeaAreaTownView::~CSeaAreaTownView() {
    DeleteSubSprite();
}

// FUNCTION: DK4HD 0x14020e7b0
void CSeaAreaTownView::AttachSubSprite(CModelFlatSprite* pSprite, const POINT& ptOffset, const SIZE& size) {
    DeleteSubSprite();
    m_pSubSprite = pSprite;
    m_pSubSprite->Attach(MakeRectSize(CModelFlatSprite::GetPos() + ptOffset, *(const POINT*)&size), GetPriority(), NULL);
    m_pSubSprite->SetVisible(FALSE);
}

// FUNCTION: DK4HD 0x140210aa0
void CSeaAreaTownView::Release() {
    CModelFlatSpriteView::Release();
    DeleteSubSprite();
}

// FUNCTION: DK4HD 0x140210b00
void CSeaAreaTownView::DeleteSubSprite() {
    if (m_pSubSprite != NULL) {
        m_pSubSprite->Detach();
        delete m_pSubSprite;
        m_pSubSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x140211440
CObject* CSeaAreaTownView::GetObject() {
    ETown eTown = GetTown();
    return ::GetTownByID(eTown);
}

// FUNCTION: DK4HD 0x140211ba0
ETown CSeaAreaTownView::GetTown() {
    return (ETown)(GetId() - 0x2F);
}

// FUNCTION: DK4HD 0x140212550
BOOL CSeaAreaTownView::IsPushOnReleaseOutside() {
    return TRUE;
}

// FUNCTION: DK4HD 0x140212690
void CSeaAreaTownView::OnClose() {
    CModelFlatSpriteView::OnClose();
    if (m_pSubSprite != NULL) {
        m_pSubSprite->SetVisible(FALSE);
    }
}

// FUNCTION: DK4HD 0x140212bc0
void CSeaAreaTownView::OnOpen() {
    CModelFlatSpriteView::OnOpen();
    if (m_pSubSprite != NULL) {
        m_pSubSprite->SetVisible(TRUE);
    }
}

// FUNCTION: DK4HD 0x140213a60
void CSeaAreaTownView::SetHighlight(BOOL bHighlight) {
    SetPattern(bHighlight ? 1 : 0, 2);
}

// ============================================================================
// CSeaAreaVillageView
// ============================================================================

// FUNCTION: DK4HD 0x14020d1e0
CSeaAreaVillageView::CSeaAreaVillageView() {
}

// FUNCTION: DK4HD 0x14020dc40
CSeaAreaVillageView::~CSeaAreaVillageView() {
}

// FUNCTION: DK4HD 0x140211490
CObject* CSeaAreaVillageView::GetObject() {
    EVillage eVillage = GetVillage();
    return ::GetVillage((EVillage)eVillage);
}

// FUNCTION: DK4HD 0x140211c20
EVillage CSeaAreaVillageView::GetVillage() {
    return (EVillage)(GetId() - 0x90);
}

// ============================================================================
// CSeaAreaForceView
// ============================================================================

// FUNCTION: DK4HD 0x14020ca80
CSeaAreaForceView::CSeaAreaForceView() {
}

// FUNCTION: DK4HD 0x14020d7b0
CSeaAreaForceView::~CSeaAreaForceView() {
}

// FUNCTION: DK4HD 0x140210be0
void CSeaAreaForceView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    Notify(GetParent(), nId, pParam);
}

// ============================================================================
// CSeaAreaRouteSprite
// ============================================================================

// FUNCTION: DK4HD 0x14020ce70
CSeaAreaRouteSprite::CSeaAreaRouteSprite() {
}

// FUNCTION: DK4HD 0x14020da00
CSeaAreaRouteSprite::~CSeaAreaRouteSprite() {
}

// FUNCTION: DK4HD 0x14020e980
BOOL CSeaAreaRouteSprite::AddRoute(const SRoute* pRoute, const RECT& rcCrustSeaArea, DWORD dwColor) {
    SPoint asCrustPoint[6];
    int nPointCount = pRoute->GetPoints(asCrustPoint);

    RECT rcSurface = MakeRectFromSize(AS_SZ(GetRectSize(m_rcDest)));
    POINT asPoint[6];
    for (int i = 0; i < nPointCount; ++i) {
        asPoint[i] = MapPointBetweenRects(rcCrustSeaArea, reinterpret_cast<const CCrustPos&>(asCrustPoint[i]), rcSurface);
    }

    BYTE r = (BYTE)(dwColor & 0xFF);
    BYTE g = (BYTE)((dwColor >> 8) & 0xFF);
    BYTE b = (BYTE)((dwColor >> 16) & 0xFF);

    SKtglColor tc;
    tc.r = r;
    tc.g = g;
    tc.b = b;
    tc.a = 0xFF;

    SRenderCmdLine* pCmd = new SRenderCmdLine();
    if (pCmd != NULL) {
        pCmd->pTarget = m_pTexture;
        for (int i = 0; i < nPointCount; ++i) {
            pCmd->aPoints[i] = asPoint[i];
        }
        pCmd->nPointCount = nPointCount;
        pCmd->color = tc;
        GetRenderQueue()->PushCommand(pCmd);
    } else {
        return FALSE;
    }

    return TRUE;
}

// FUNCTION: DK4HD 0x1402103a0
BOOL CSeaAreaRouteSprite::Create(const RECT& rcDest) {
    m_rcDest = rcDest;
#pragma warning(push)
#pragma warning(disable: 4238)
    if (CSurface::Create((const CSize*)&GetRectSize(rcDest))) {
#pragma warning(pop)
        CSurface_FillRectColor(this, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(this, &POS_SEAAREAMAP_ZERO, -1);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140210a50
void CSeaAreaRouteSprite::Release() {
    CSurface::Release();
}

// FUNCTION: DK4HD 0x140211840
DWORD CSeaAreaRouteSprite::GetRouteColor(BOOL bHighlight, EForce eForce) {
    if (bHighlight || eForce != INVALID_FORCE) {
        return 0xFFF000;
    } else {
        return 0x5D5239;
    }
}

// FUNCTION: DK4HD 0x140211c80
int CSeaAreaRouteSprite::DrawRoutes(ESeaArea eSeaArea, EForce eForce, int nPriority, const RECT& rcCrustSeaArea) {
    DWORD dwColorHighlight = GetRouteColor(TRUE, eForce);
    DWORD dwColorNormal = GetRouteColor(FALSE, eForce);

    if (eSeaArea == SEAAREA_ALL) {
        return 0;
    }

    CSurface_FillRectColor(this, NULL, 0xFF00FF);

#pragma warning(push)
#pragma warning(disable: 4238)
    POINT pos = AS_PT(GetSize()) - AS_PT(MakeSize(1, 1));
#pragma warning(pop)
    DWORD dwKey = vfunc_28(&pos, -1);
    if (dwKey == 0) {
        CSurface_FillRectColor(this, NULL, 0xFF00FF);
    }

    int nRouteCount = 0;
    ERoute aeSeaAreaRoute[NUM_ROUTE];
    for (ERoute eRoute = ROUTE_MIN; eRoute < NUM_ROUTE; ++eRoute) {
        SRoute* pRoute = GetRoute((ERoute)eRoute);
        if (pRoute->IsValidBoth() && pRoute->IsInSeaArea((ESeaArea)eSeaArea, FALSE)) {
            aeSeaAreaRoute[nRouteCount] = eRoute;
            ++nRouteCount;
        }
    }

    int nDrawn = 0;
    if (nRouteCount > 0) {
        if (eForce != INVALID_FORCE) {
            for (int i = 0; i < nRouteCount; ++i) {
                SRoute* pRoute = GetRoute((ERoute)aeSeaAreaRoute[i]);
                if (pRoute->HasForceShareBoth((EForce)eForce)) {
                    AddRoute(pRoute, rcCrustSeaArea, dwColorHighlight);
                    ++nDrawn;
                }
            }
        } else {
            for (int i = 0; i < nRouteCount; ++i) {
                SRoute* pRoute = GetRoute((ERoute)aeSeaAreaRoute[i]);
                if (!pRoute->IsPlayerShareBoth()) {
                    AddRoute(pRoute, rcCrustSeaArea, dwColorNormal);
                    ++nDrawn;
                }
            }
            for (int i = 0; i < nRouteCount; ++i) {
                SRoute* pRoute = GetRoute((ERoute)aeSeaAreaRoute[i]);
                if (pRoute->IsPlayerShareBoth()) {
                    AddRoute(pRoute, rcCrustSeaArea, dwColorHighlight);
                    ++nDrawn;
                }
            }
        }
    }

    if (nDrawn > 0) {
        Attach(m_rcDest, nPriority, NULL);
    }

    return nDrawn;
}

// ============================================================================
// CSeaAreaMapView
// ============================================================================

// FUNCTION: DK4HD 0x14020cc80
CSeaAreaMapView::CSeaAreaMapView()
    : m_eSeaAreaMap(SEAAREAMAP_INVALID),
      m_pRouteSprite(NULL),
      m_eRouteForce(INVALID_FORCE),
      m_pVillageSurface(NULL) {
    for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
        m_apFleetView[eFleet] = NULL;
    }
    for (ETownKind eTownKind = TOWNKIND_NORMAL; eTownKind < NUM_TOWNKIND; ++eTownKind) {
        m_apTownSurface[eTownKind] = NULL;
    }
    for (EForceColor eForceColor = FORCECOLOR_MIN; eForceColor < NUM_FORCECOLOR; ++eForceColor) {
        m_apFleetSurface[eForceColor] = NULL;
    }
}

// FUNCTION: DK4HD 0x14020d980
CSeaAreaMapView::~CSeaAreaMapView() {
    Release();
}

// FUNCTION: DK4HD 0x14020ed50
void CSeaAreaMapView::ChangeRouteForce(EForce eForce) {
    if (eForce != m_eRouteForce) {
        m_eRouteForce = eForce;
        int nPriority = m_pRouteSprite->GetPriority();
        CRect rcCrustSeaArea = GetSeaAreaData()->GetRect();
        m_pRouteSprite->Detach();
        m_pRouteSprite->DrawRoutes(SeaAreaMapToSeaArea(m_eSeaAreaMap), m_eRouteForce, nPriority, rcCrustSeaArea);
    }
}

// FUNCTION: DK4HD 0x14020ef20
void CSeaAreaMapView::ChangeTownShareForce(EForce eForce) {
    if (eForce == INVALID_FORCE) {
        eForce = (EForce)GetPlayerForceIdHelper();
    }

    CView* pChild = GetHeadChild();
    while (pChild != NULL) {
        if (pChild->GetId() >= 0x2F && pChild->GetId() < 0x90) {
            CSeaAreaTownView* pTownView = dynamic_cast<CSeaAreaTownView*>(pChild);
            if (pTownView != NULL) {
                BOOL bHighlight = FALSE;
                if (eForce != INVALID_FORCE) {
                    ETown eTown = pTownView->GetTown();
                    if (eTown != INVALID_TOWN) {
                        CTown* pTown = GetTownByID(eTown);
                        if (pTown->GetShare((EForce)eForce) > 0) {
                            bHighlight = TRUE;
                        }
                    }
                }
                pTownView->SetHighlight(bHighlight);
            }
        }
        pChild = GetNextChild(pChild);
    }
}

// FUNCTION: DK4HD 0x14020f090
BOOL CSeaAreaMapView::Create(ESeaAreaMap eSeaAreaMap, int nPriority, intptr_t nId, CRouteMap* pParent) {
    m_nPriority = nPriority;
    m_eSeaAreaMap = eSeaAreaMap;

    BOOL bResult = CRectView::Create(RC_SEAAREAMAP, nId, pParent);
    if (bResult) {
        pParent->GetMapSurface()->LoadG1TEx("RouteMap.dk4", m_eSeaAreaMap, &RC_SEAAREAMAP, NULL, 0, 0);

        const SSeaAreaData* pSeaAreaData = GetSeaAreaData();
        CRect rcCrustSeaArea = pSeaAreaData->GetRect();

        static const POINT s_sizeMarker = ScalePoint({ 0x20, 0x20 }, TRUE);

        m_pVillageSurface = new CSurface();
        m_pVillageSurface->LoadFromFile("RouteMkr.dk4", 0x0D, 0, 0);
        CSurfaceBase_SetColorKeyPoint(m_pVillageSurface, &POS_SEAAREAMAP_ZERO, -1);

        for (EVillage eVillage = VILLAGE_MIN; eVillage < NUM_VILLAGE; ++eVillage) {
            CVillage* pVillage = GetVillage((EVillage)eVillage);
            if (pVillage->IsDiscovered()) {
                SPoint posCrust = pVillage->GetPos();
                if (pSeaAreaData->Contains(AS_PT(posCrust))) {
                    POINT pos = CrustToMapPos(posCrust);
                    RECT rc = MakeRectSize(pos - (AS_SZ(s_sizeMarker) / 2), s_sizeMarker);
                    CSeaAreaVillageView* pVillageView = new CSeaAreaVillageView();
                    pVillageView->CSimpleFlatSpriteView::Create(m_pVillageSurface, nPriority + 1, rc, eVillage + 0x90, this);
                    pVillageView->Open();
                }
            }
        }

        if (m_eSeaAreaMap == SEAAREAMAP_WORLD) {
            for (EVillage eVillage = VILLAGE_MIN; eVillage < NUM_VILLAGE; ++eVillage) {
                CVillage* pVillage = GetVillage((EVillage)eVillage);
                SPoint sCrustPoint;
                SPoint sCrustSize;
                for (EVillageBlindArea eBlindArea = VILLAGEBLINDAREA_MIN; eBlindArea < NUM_VILLAGEBLINDAREA; ++eBlindArea) {
                    if (!pVillage->IsDiscovered() && pVillage->GetAreaRect(eBlindArea, &sCrustPoint, &sCrustSize)) {
                        POINT posLeftTop = CrustToMapPos(sCrustPoint);
                        SPoint posTmp;
                        posTmp.x = sCrustPoint.x + sCrustSize.x;
                        posTmp.y = sCrustPoint.y + sCrustSize.y;
                        POINT posRightBottom = CrustToMapPos(posTmp);
                        if (posLeftTop < posRightBottom) {
                            RECT rc = MakeRect(posLeftTop, posRightBottom) + POS_SEAAREAMAP;
                            CSurface_FillRectColor(pParent->GetMapSurface(), &rc, 0);
                        }
                    }
                }
            }
        }

        if (eSeaAreaMap == SEAAREAMAP_WORLD) {
            for (int i = 6; i >= 0; --i) {
                const SSeaAreaData* pData = ::GetSeaAreaData(i);
                POINT lt = CrustToMapPos(pData->m_posMin);
                POINT rb = CrustToMapPos(pData->m_posMax);
                CSeaAreaAreaView* pAreaView = new CSeaAreaAreaView();
                pAreaView->CRectView::Create(MakeRect(lt, rb), i + 0x0F, this);
                pAreaView->Open();
            }
        }

        m_pRouteSprite = new CSeaAreaRouteSprite();
        m_pRouteSprite->Create(RC_SEAAREAMAP);
        m_pRouteSprite->DrawRoutes(SeaAreaMapToSeaArea(m_eSeaAreaMap), m_eRouteForce, nPriority, rcCrustSeaArea);

        for (EForceColor eForceColor = FORCECOLOR_MIN; eForceColor < NUM_FORCECOLOR; ++eForceColor) {
            m_apFleetSurface[eForceColor] = new CSurface();
            m_apFleetSurface[eForceColor]->LoadFromFile("RouteMkr.dk4", eForceColor + 4, 0, 0);
            CSurfaceBase_SetColorKeyPoint(m_apFleetSurface[eForceColor], &POS_SEAAREAMAP_ZERO, -1);
        }

        UpdateFleets();

        for (ETownKind eTownKind = TOWNKIND_NORMAL; eTownKind < NUM_TOWNKIND; ++eTownKind) {
            m_apTownSurface[eTownKind] = new CSurface();
#pragma warning(push)
#pragma warning(disable: 4238)
            m_apTownSurface[eTownKind]->Create((const CSize*)&MakeSize(s_sizeMarker.x, s_sizeMarker.y * 2));
#pragma warning(pop)
            RECT rc;
            rc.left = 0;
            rc.top = 0;
            rc.right = s_sizeMarker.x;
            rc.bottom = s_sizeMarker.y;
            m_apTownSurface[eTownKind]->LoadG1TEx("RouteMkr.dk4", eTownKind * 2, &rc, NULL, 0, 0);
            OffsetRectY(rc, s_sizeMarker.y);
            m_apTownSurface[eTownKind]->LoadG1TEx("RouteMkr.dk4", eTownKind * 2 + 1, &rc, NULL, 0, 0);
            CSurfaceBase_SetColorKeyPoint(m_apTownSurface[eTownKind], &POS_SEAAREAMAP_ZERO, -1);
        }

        ETown aeSeaAreaTown[NUM_TOWN];
        int nTownCount = 0;
        ESeaArea eSeaArea = SeaAreaMapToSeaArea(m_eSeaAreaMap);
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            if (pParent->IsTownVisible(eTown, eSeaArea)) {
                aeSeaAreaTown[nTownCount] = eTown;
                ++nTownCount;
            }
        }

        for (int i = 0; i < nTownCount; ++i) {
            CTown* pTown = GetTownByID(aeSeaAreaTown[i]);
            POINT pos = CrustToMapPos(pTown->GetPos());
            POINT size = s_sizeMarker;
            CSeaAreaTownView* pTownView = new CSeaAreaTownView();
            pTownView->CSimpleFlatSpriteView::Create(
                m_apTownSurface[pTown->IsCapital()],
                nPriority + 1,
                MakeRectSize(pos - (AS_SZ(size) / 2), size),
                aeSeaAreaTown[i] + 0x2F,
                this);
            pParent->OnCreateTownView(pTownView);
            pTownView->Open();
        }

        ChangeTownShareForce(INVALID_FORCE);

        RECT rc = GetLocalRect();
        (void)rc;
        return TRUE;
    }

    return FALSE;
}

// FUNCTION: DK4HD 0x140210530
void CSeaAreaMapView::Release() {
    if (m_pRouteSprite != NULL) {
        m_pRouteSprite->Detach();
        m_pRouteSprite->Release();
        delete m_pRouteSprite;
        m_pRouteSprite = NULL;
    }

    DestroyChildren();

    for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
        m_apFleetView[eFleet] = NULL;
    }

    if (m_pVillageSurface != NULL) {
        m_pVillageSurface->Release();
        delete m_pVillageSurface;
        m_pVillageSurface = NULL;
    }

    for (ETownKind eTownKind = TOWNKIND_NORMAL; eTownKind < NUM_TOWNKIND; ++eTownKind) {
        if (m_apTownSurface[eTownKind] != NULL) {
            m_apTownSurface[eTownKind]->Release();
            delete m_apTownSurface[eTownKind];
            m_apTownSurface[eTownKind] = NULL;
        }
    }

    for (EForceColor eForceColor = FORCECOLOR_MIN; eForceColor < NUM_FORCECOLOR; ++eForceColor) {
        if (m_apFleetSurface[eForceColor] != NULL) {
            m_apFleetSurface[eForceColor]->Release();
            delete m_apFleetSurface[eForceColor];
            m_apFleetSurface[eForceColor] = NULL;
        }
    }

    CView::Release();
    m_eSeaAreaMap = SEAAREAMAP_INVALID;
}

// FUNCTION: DK4HD 0x140210c50
void CSeaAreaMapView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    if (IsPileableViewId(nId)) {
        CPileMenuData cPileMenuData(pSender->GetScreenPos());
        MakePileList(&cPileMenuData, g_DInputManager.GetMousePos() - GetPos());
        if (cPileMenuData.CPileMaster::GetCount() > 1) {
            int nSelect = ShowMenu(&cPileMenuData);
            if (nSelect >= 0 && nSelect < cPileMenuData.CPileMaster::GetCount()) {
                intptr_t nSelectId = cPileMenuData.GetAt(nSelect)->GetView()->GetId();
                Notify(GetParent(), nSelectId, pParam);
            }
        } else {
            CSeaAreaMapObject* pObj = dynamic_cast<CSeaAreaMapObject*>(pSender);
            if (pObj != NULL && pObj->IsSelectable()) {
                Notify(GetParent(), nId, pParam);
            }
        }
        cPileMenuData.Clear();
    } else {
        Notify(GetParent(), nId, pParam);
    }
}

// FUNCTION: DK4HD 0x1402116c0
POINT CSeaAreaMapView::CrustToMapPos(const SPoint& posCrust) {
    const SSeaAreaData* pData = GetSeaAreaData();
    if (pData != NULL) {
        return MapPointBetweenRects(pData->GetRect(), reinterpret_cast<const CCrustPos&>(posCrust), MakeRectFromSize(AS_SZ(GetSize())));
    }
    return POS_SEAAREAMAP_ZERO;
}

// FUNCTION: DK4HD 0x140211820
int CSeaAreaMapView::GetPriority() const {
    return m_nPriority;
}

// FUNCTION: DK4HD 0x140211880
CRouteMap* CSeaAreaMapView::GetRouteMap() {
    return dynamic_cast<CRouteMap*>(GetParent());
}

// FUNCTION: DK4HD 0x140211a20
const SSeaAreaData* CSeaAreaMapView::GetSeaAreaData() const {
    if (m_eSeaAreaMap != SEAAREAMAP_INVALID) {
        return GetSeaAreaMapData(m_eSeaAreaMap);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1402121a0
void CSeaAreaMapView::MakePileList(CPileMaster* pMaster, const POINT& ptPos) {
    if (pMaster->GetCount() > 0) {
        pMaster->Clear();
    }

    CView* pChild = GetHeadChild();
    while (pChild != NULL) {
        if (pChild->IsActive() && pChild->HitTest(ptPos - pChild->GetPos()) && IsPileableViewId(pChild->GetId())) {
            CSeaAreaMapObject* pObj = dynamic_cast<CSeaAreaMapObject*>(pChild);
            if (pObj != NULL) {
                CPileData* pData = new CPileData(pObj);
                pMaster->Add(pData);
            }
        }
        pChild = GetNextChild(pChild);
    }
}

// FUNCTION: DK4HD 0x140212630
void CSeaAreaMapView::OnClose() {
    CRectView::OnClose();
    GetBalloon()->Resume();
}

// FUNCTION: DK4HD 0x140212b60
void CSeaAreaMapView::OnOpen() {
    CRectView::OnOpen();
    GetBalloon()->Suspend();
}

// FUNCTION: DK4HD 0x140212c30
void CSeaAreaMapView::UpdateObjectBalloon(CObject* pObj, const POINT* pPos) {
    if (pObj != NULL || m_BalloonState.IsValid()) {
        if (pObj == NULL) {
            pObj = GetObjectByID(m_BalloonState.m_nObjectKey);
        }

        CPileMaster cPileMaster;
        MakePileList(&cPileMaster, g_DInputManager.GetMousePos() - GetPos());
        BOOL bPiled = (cPileMaster.GetCount() > 1) ? TRUE : FALSE;
        int nKey = pObj->GetObjectKey();

        if (!m_BalloonState.IsSame(nKey, bPiled)) {
            POINT pos;
            if (pPos != NULL) {
                pos = *pPos;
            } else {
                pos = GetBalloon()->GetPos();
            }

            RECT rc = GetScreenRect();
            CLocator* pLocator = dynamic_cast<CLocator*>(pObj);
            const char* pszText = NULL;
            CRouteMap* pRouteMap = GetRouteMap();
            pszText = pRouteMap->GetObjectBalloonText(pObj, pLocator, bPiled);

            GetBalloon()->Show(pszText, pos, 0, 0, GetPriority() + 5, &rc);
            m_BalloonState.Set(nKey, bPiled);
        }

        cPileMaster.Clear();
    }
}

// FUNCTION: DK4HD 0x140213000
void CSeaAreaMapView::UpdateFleets() {
    ETown ePlayerTown = (ETown)GetPlayerFleet()->GetTownID();
    const SSeaAreaData* pSeaAreaData = GetSeaAreaData();
    CRouteMap* pRouteMap = GetRouteMap();

    for (int i = NUM_FLEET - 1; i >= 0; --i) {
        CFleet* pFleet = reinterpret_cast<CFleet*>(fn_1400f21a0(GetFleetElement(), i));
        if (!pFleet->IsValid() || fn_1400f8fc0(pFleet) || !pRouteMap->IsFleetVisible((EFleet)i)) {
            continue;
        }

        SPoint posCrust = pFleet->GetLocatePos();
        BOOL bPlayer = pFleet->IsPlayerFleet();
        BOOL bInArea = pSeaAreaData->Contains(AS_PT(posCrust));
        BOOL bVisibleNormal = (reinterpret_cast<const CFleet*>(pFleet)->GetOrder() != 6 &&
                               (fn_1400f9350(pFleet) || fn_1401ae800(pFleet) ||
                                (ePlayerTown != INVALID_TOWN && (ETown)pFleet->GetTownID() == ePlayerTown)))
                              ? TRUE : FALSE;
        BOOL bVisible = (pFleet->IsPlayerOrVassalFleet() || bVisibleNormal) ? TRUE : FALSE;

        if (bInArea && (bPlayer || bVisible)) {
            POINT pos;
            pos.x = GetSize().x - ((i % 0x0F) + 1) * SIZE_FLEET_MARKER.x;
            pos.y = -SIZE_FLEET_MARKER.y;
            if (bInArea) {
                pos = CrustToMapPos(posCrust) - (AS_SZ(SIZE_FLEET_MARKER) / 2);
            }

            if (m_apFleetView[i] == NULL) {
                m_apFleetView[i] = new CSeaAreaFleetView();
                EForceColor eColor = (EForceColor)fn_1400f1f80(pFleet);
                m_apFleetView[i]->CSimpleFlatSpriteView::Create(
                    m_apFleetSurface[eColor],
                    GetPriority() + (bPlayer ? 3 : 2),
                    MakeRectSize(pos, SIZE_FLEET_MARKER),
                    i + 0xA8,
                    this);
                m_apFleetView[i]->Open();
            } else {
                m_apFleetView[i]->Move(pos);
            }
        } else {
            if (m_apFleetView[i] != NULL) {
                m_apFleetView[i]->Release();
                delete m_apFleetView[i];
                m_apFleetView[i] = NULL;
            }
        }

        if (m_apFleetView[i] != NULL) {
            m_apFleetView[i]->SetSelectable(pRouteMap->IsFleetSelectable((EFleet)i));
        }
    }
}

// FUNCTION: DK4HD 0x140213880
void CSeaAreaMapView::SetAreaBalloon(ESeaArea eArea, const POINT& ptPos) {
    if (eArea != SEAAREA_ALL) {
        RECT rc = GetScreenRect();
        GetBalloon()->Show(::GetSeaAreaData(eArea)->GetName(), ptPos, 2, 0, GetPriority() + 5, &rc);
    } else {
        GetBalloon()->Hide();
    }
}

// FUNCTION: DK4HD 0x1402139c0
void CSeaAreaMapView::SetObjectBalloon(CObject* pObj, const POINT& ptPos) {
    if (pObj != NULL) {
        UpdateObjectBalloon(pObj, &ptPos);
    } else {
        m_BalloonState.Set(-1, FALSE);
        GetBalloon()->Hide();
    }
}

#pragma warning(pop)
