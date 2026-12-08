#pragma once

#include "MenuBase.h"
#include "Base/DInputManager.h"
#include "Base/SimpleList.h"
#include "Base/Surface.h"
#include "Base/SurfaceSprite.h"
#include "Junction.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CObject;
class CLocator;
class CTown;
class CFleet;
class CVillage;
class CRouteMap;
struct SRoute;

enum ESeaAreaMap {
    SEAAREAMAP_NORTH_SEA     = 0,
    SEAAREAMAP_MEDITERRANEAN = 1,
    SEAAREAMAP_AFRICA        = 2,
    SEAAREAMAP_INDIAN_OCEAN  = 3,
    SEAAREAMAP_SE_ASIA       = 4,
    SEAAREAMAP_EAST_ASIA     = 5,
    SEAAREAMAP_NEW_WORLD     = 6,
    SEAAREAMAP_WORLD         = 7,
    NUM_SEAAREAMAP           = 8,
    SEAAREAMAP_INVALID       = 9,
};

enum ESeaArea {
    SEAAREA_NORTH_EUROPE = 0,
    NUM_SEAAREA = 7,
    SEAAREA_ALL = 8,
};

enum EForce {
    FORCE_MIN     = 0,
    NUM_FORCE     = 0x19,
    INVALID_FORCE = 0x1A,
};

enum EForceColor {
    FORCECOLOR_MIN = 0,
    NUM_FORCECOLOR = 8,
};

enum ETownKind {
    TOWNKIND_NORMAL  = 0,
    TOWNKIND_CAPITAL = 1,
    NUM_TOWNKIND     = 2,
};

enum ETown {
    TOWN_MIN     = 0,
    NUM_TOWN     = 0x61,
    INVALID_TOWN = 0x62,
};

enum EFleet {
    FLEET_MIN = 0,
    NUM_FLEET = 0x45,
};

enum EVillage {
    VILLAGE_MIN = 0,
    NUM_VILLAGE = 0x18,
};

enum EVillageBlindArea {
    VILLAGEBLINDAREA_MIN = 0,
    VILLAGEBLINDAREA_1 = 1,
    NUM_VILLAGEBLINDAREA = 2,
};

enum ERoute {
    ROUTE_MIN = 0,
    NUM_ROUTE = 0xC8,
};

struct SSeaAreaData {
    const char* GetName() const;        // 0x1401114f0 (ForceInformationView.cpp)
    CRect GetRect() const;              // 0x1400b5020
    BOOL Contains(const POINT& pt) const; // 0x1401fca00

    const char* m_pszName;              // +0x00
    SPoint      m_posMin;               // +0x08
    SPoint      m_posMax;               // +0x10
    int         m_anNeighbor[8];        // +0x18..+0x37
};
static_assert(sizeof(SSeaAreaData) == 0x38, "SSeaAreaData size");

class CSeaAreaMapObject;
class CSeaAreaMapView;

class CPileData : public CSimpleLink {
public:
    CPileData(CSeaAreaMapObject* pObject); // 0x14020c520
    // Implicit virtual ~CPileData() (0x14020d470, SDD: 0x14020e290)

    const char* GetName();                 // 0x140211230
    CSeaAreaMapObject* GetView();          // 0x140211c00

    CSeaAreaMapObject* m_pObject;          // +0x18
};
static_assert(sizeof(CPileData) == 0x20, "CPileData size");

class CPileMaster : public CSimpleList {
public:
    CPileMaster();                         // 0x14020c590
    virtual ~CPileMaster();                // 0x14020d4b0 (SDD: 0x14020e300)

    BOOL Add(CPileData* pData);            // 0x14020e930
    void Clear();                          // 0x140210460
    CPileData* GetNext(CPileData* pData);  // 0x1402113a0
    CPileData* GetAt(int nIndex);          // 0x140211560
    int GetCount();                        // 0x140211600
    CPileData* GetHead();                  // 0x140211b60
};
static_assert(sizeof(CPileMaster) == 0x18, "CPileMaster size");

class CPileMenuData : public CPileMaster, public CMenuData {
public:
    CPileMenuData(const POINT& ptPos);     // 0x14020c5f0
    // Implicit virtual ~CPileMenuData() (0x14020d520, SDD: 0x14020e370)

    virtual int GetCount();                // 0x140211120
    virtual const char* GetText(int nIndex); // 0x140211a90
    virtual BOOL IsEnabled(int nIndex);    // 0x140212560
    virtual int GetCancelIndex();          // 0x1402110d0
    virtual POINT GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize); // 0x140211050

    POINT m_ptPos;                         // +0x28
};
static_assert(sizeof(CPileMenuData) == 0x30, "CPileMenuData size");

class CSeaAreaAreaView : public CPushButton {
public:
    CSeaAreaAreaView();                    // 0x14020c6a0
    virtual ~CSeaAreaAreaView();           // 0x14020d560

    virtual void OnMouseOver(BOOL bOver);  // 0x140212980

    CSeaAreaMapView* GetSeaAreaMapView();  // 0x140211920
};
static_assert(sizeof(CSeaAreaAreaView) == 0xC8, "CSeaAreaAreaView size");

class CSeaAreaMapObject : public CSimpleFlatSpriteView, public CPushButton {
public:
    CSeaAreaMapObject();                   // 0x14020caf0
    virtual ~CSeaAreaMapObject();          // 0x14020d810

    virtual CObject* GetObject() = 0;      // own slot 1 (+0x08) _purecall

    virtual void OnMouseOver(BOOL bOver);       // 0x140212ad0
    virtual void OnMouseMove(const POINT& pos); // 0x140212720

    CSeaAreaMapView* GetSeaAreaMapView();       // 0x1402119a0
    BOOL IsSelectable() const;                  // 0x140212430
    void SetSelectable(BOOL bSelectable);       // 0x140213af0

    BOOL m_bSelectable;                         // +0x38
};
static_assert(sizeof(CSeaAreaMapObject) == 0x150, "CSeaAreaMapObject size");

class CSeaAreaFleetView : public CSeaAreaMapObject {
public:
    CSeaAreaFleetView();                   // 0x14020c840
    virtual ~CSeaAreaFleetView();          // 0x14020d660

    virtual CObject* GetObject();          // 0x1402113f0

    EFleet GetFleet();                   // 0x1402111d0
};
static_assert(sizeof(CSeaAreaFleetView) == 0x150, "CSeaAreaFleetView size");

class CSeaAreaTownView : public CSeaAreaMapObject {
public:
    CSeaAreaTownView();                    // 0x14020cf90
    virtual ~CSeaAreaTownView();           // 0x14020dac0

    virtual BOOL IsPushOnReleaseOutside(); // 0x140212550
    virtual CObject* GetObject();          // 0x140211440

    virtual void OnOpen();                 // 0x140212bc0
    virtual void OnClose();                // 0x140212690
    virtual void Release();                // 0x140210aa0

    void AttachSubSprite(CModelFlatSprite* pSprite, const POINT& ptOffset, const SIZE& size); // 0x14020e7b0
    void DeleteSubSprite();                // 0x140210b00
    ETown GetTown();                     // 0x140211ba0
    void SetHighlight(BOOL bHighlight);    // 0x140213a60

    CModelFlatSprite* m_pSubSprite;        // +0x40
};
static_assert(sizeof(CSeaAreaTownView) == 0x158, "CSeaAreaTownView size");

class CSeaAreaVillageView : public CSeaAreaMapObject {
public:
    CSeaAreaVillageView();                 // 0x14020d1e0
    virtual ~CSeaAreaVillageView();        // 0x14020dc40

    virtual CObject* GetObject();          // 0x140211490

    EVillage GetVillage();               // 0x140211c20
};
static_assert(sizeof(CSeaAreaVillageView) == 0x150, "CSeaAreaVillageView size");

class CSeaAreaForceView : public CRectView {
public:
    CSeaAreaForceView();                   // 0x14020ca80
    virtual ~CSeaAreaForceView();          // 0x14020d7b0

    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x140210be0
};
static_assert(sizeof(CSeaAreaForceView) == 0x98, "CSeaAreaForceView size");

class CSeaAreaRouteSprite : public CSurfaceSprite {
public:
    CSeaAreaRouteSprite();                 // 0x14020ce70
    virtual ~CSeaAreaRouteSprite();        // 0x14020da00

    virtual void Release();                // 0x140210a50

    BOOL AddRoute(const SRoute* pRoute, const RECT& rcCrustSeaArea, DWORD dwColor); // 0x14020e980
    BOOL Create(const RECT& rcDest);                                                // 0x1402103a0
    DWORD GetRouteColor(BOOL bHighlight, EForce eForce);                          // 0x140211840
    int DrawRoutes(ESeaArea eSeaArea, EForce eForce, int nPriority, const RECT& rcCrustSeaArea); // 0x140211c80

    RECT m_rcDest;                         // +0x98
};
static_assert(sizeof(CSeaAreaRouteSprite) == 0x100, "CSeaAreaRouteSprite size");

struct SObjectBalloonState {
    SObjectBalloonState();                 // 0x14020d440

    BOOL IsValid() const;                  // 0x1402123d0
    BOOL IsSame(int nObjectKey, BOOL bPiled) const; // 0x140212450
    void Set(int nObjectKey, BOOL bPiled); // 0x140213840

    int  m_nObjectKey;                     // +0x00
    BOOL m_bPiled;                         // +0x04
};
static_assert(sizeof(SObjectBalloonState) == 0x08, "SObjectBalloonState size");

class CSeaAreaMapView : public CRectView {
public:
    CSeaAreaMapView();                     // 0x14020cc80
    virtual ~CSeaAreaMapView();            // 0x14020d980

    virtual void OnOpen();                 // 0x140212b60
    virtual void OnClose();                // 0x140212630
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam); // 0x140210c50
    virtual void Release();                // 0x140210530

    void ChangeRouteForce(EForce eForce);           // 0x14020ed50
    void ChangeTownShareForce(EForce eForce);       // 0x14020ef20
    BOOL Create(ESeaAreaMap eSeaAreaMap, int nPriority, intptr_t nId, CRouteMap* pParent); // 0x14020f090
    POINT CrustToMapPos(const SPoint& posCrust);      // 0x1402116c0
    int GetPriority() const;                          // 0x140211820
    CRouteMap* GetRouteMap();                         // 0x140211880
    const SSeaAreaData* GetSeaAreaData() const;       // 0x140211a20
    void MakePileList(CPileMaster* pMaster, const POINT& ptPos); // 0x1402121a0
    void UpdateObjectBalloon(CObject* pObj, const POINT* pPos);  // 0x140212c30
    void UpdateFleets();                              // 0x140213000
    void SetAreaBalloon(ESeaArea eArea, const POINT& ptPos);   // 0x140213880
    void SetObjectBalloon(CObject* pObj, const POINT& ptPos);    // 0x1402139c0

    ESeaAreaMap          m_eSeaAreaMap;               // +0x98
    int                  m_nPad9C;                    // +0x9C
    int                  m_nPriority;                 // +0xA0
    CSeaAreaRouteSprite* m_pRouteSprite;              // +0xA8
    EForce             m_eRouteForce;               // +0xB0
    CSurface*            m_apFleetSurface[NUM_FORCECOLOR]; // +0xB8..+0xF7
    CSurface*            m_apTownSurface[NUM_TOWNKIND];    // +0xF8..+0x107
    CSurface*            m_pVillageSurface;           // +0x108
    CSeaAreaFleetView*   m_apFleetView[NUM_FLEET]; // +0x110..+0x337
    SObjectBalloonState  m_BalloonState;              // +0x338..+0x33F
};
static_assert(sizeof(CSeaAreaMapView) == 0x340, "CSeaAreaMapView size");
static_assert(offsetof(CSeaAreaMapView, m_eSeaAreaMap) == 0x98, "CSeaAreaMapView::m_eSeaAreaMap");
static_assert(offsetof(CSeaAreaMapView, m_nPriority) == 0xA0, "CSeaAreaMapView::m_nPriority");
static_assert(offsetof(CSeaAreaMapView, m_pRouteSprite) == 0xA8, "CSeaAreaMapView::m_pRouteSprite");
static_assert(offsetof(CSeaAreaMapView, m_eRouteForce) == 0xB0, "CSeaAreaMapView::m_eRouteForce");
static_assert(offsetof(CSeaAreaMapView, m_apFleetSurface) == 0xB8, "CSeaAreaMapView::m_apFleetSurface");
static_assert(offsetof(CSeaAreaMapView, m_apTownSurface) == 0xF8, "CSeaAreaMapView::m_apTownSurface");
static_assert(offsetof(CSeaAreaMapView, m_pVillageSurface) == 0x108, "CSeaAreaMapView::m_pVillageSurface");
static_assert(offsetof(CSeaAreaMapView, m_apFleetView) == 0x110, "CSeaAreaMapView::m_apFleetView");
static_assert(offsetof(CSeaAreaMapView, m_BalloonState) == 0x338, "CSeaAreaMapView::m_BalloonState");

#pragma warning(pop)
