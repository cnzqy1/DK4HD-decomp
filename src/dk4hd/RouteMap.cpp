#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429ef10
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "RouteMap.h"
#include "SurfaceSpriteView.h"
#include "MenuBase.h"
#include "Base/Config.h"
#include "Base/DisplayManager.h"
#include "Base/Surface.h"
#include "Base/SurfaceSprite.h"

#pragma warning(push)
#pragma warning(disable: 4250)

// =========================================================================
// External game singletons, classes & helpers
// =========================================================================

enum ETown { INVALID_TOWN = 0x62 };
enum EForce { INVALID_FORCE = 0x1A };
enum EForceRelation { FORCERELATION_WAR = 2 };
enum ESeaArea { INVALID_SEAAREA = 8 };
enum ESeaAreaMap { SEAAREAMAP_INVALID = 9 };
enum EPost { INVALID_POST = 0x11 };
enum ESkill { INVALID_SKILL = 0xB };

POINT operator/(const SIZE& a, int n);       // 0x140033f30
SIZE MakeSize(int cx, int cy);               // 0x1400360c0
RECT MakeRectWH(int x, int y, int w, int h); // 0x140036210

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0
char* LongToString(int32_t nValue);          // 0x140246370

class CDk4Game;
class CDk4Game {
public:
    BOOL IsPlaying() const; // 0x140084cb0
};
extern CDk4Game g_Dk4Game; // 0x1442988f0

#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))
#define AS_SZ(x) (*reinterpret_cast<const SIZE*>(&(x)))
#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())

// Base object hierarchy for RTTI dynamic_cast<CTown*>(CObject*)
class CObject {
public:
    virtual int GetObjectType() const = 0;  // slot 0 (+0x00)
    virtual int GetObjectID() const = 0;    // slot 1 (+0x08)
    virtual const char* GetName() const = 0;// slot 2 (+0x10)
};

class CLocator {
public:
    virtual CPoint GetPos() const = 0;         // slot 0 (+0x00)
    virtual CPoint GetHarbourPos() const = 0;  // slot 1 (+0x08)
    virtual CPoint GetCrustPos() const = 0;    // slot 2 (+0x10)

    const char* GetCoordString() const; // 0x140150e10
};

struct FixTownShare {
    uint8_t force;
    uint8_t share;
    EForce GetForce() const; // 0x14010a2f0
};

class CTown : public CObject {
public:
    int GetFashionCount() const;           // 0x14025fb50
    ETown GetID() const;                   // 0x140260a10
    int GetPlayerShare() const;            // 0x140261090
    ESeaArea GetSeaArea() const;           // 0x140261390
    int IsCapital() const;                 // 0x140262730
    FixTownShare* GetShareSlot(int nShare);  // 0x140262920
    int GetShare(EForce eForce) const;     // 0x1402629a0
    BOOL IsDiscovered() const;             // 0x140264660
};

class CForce {
public:
    EForceRelation GetRelation(EForce eForce) const; // 0x14010a440
    int GetSeaPower(ESeaArea eSeaArea) const;        // 0x14010a6b0
    const char* GetDisplayName() const;              // 0x14010aba0
};

class CForceElement {
public:
    int GetSeaAreaForces(EForce* paeForces, ESeaArea eSeaArea) const; // 0x14010b0d0
};

class CFleet : public CObject, public CLocator {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int GetLastTown() const; // 0x1400e3880
};

class CPlayerFleetData {
public:
    int GetPostSkill(EPost ePost, ESkill eSkill, int nDefault); // 0x1401dedd0
};

class CFleetElement {
public:
    int GetPlayerFleetID() const;           // 0x1400f3e00 (Fleet.cpp)
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

class CSeaAreaMapView : public CRectView {
public:
    CSeaAreaMapView();                     // 0x14020cc80
    virtual ~CSeaAreaMapView();

    void ChangeRouteForce(EForce eForce);     // 0x14020ed50
    void ChangeTownShareForce(EForce eForce); // 0x14020ef20
    BOOL Create(ESeaAreaMap eSeaArea, int nPriority, intptr_t nId, CRouteMap* pParent); // 0x14020f090
    void UpdateFleets();                        // 0x140213000

    uint8_t m_padSeaAreaMap[0x2A8];
};
static_assert(sizeof(CSeaAreaMapView) == 0x340, "CSeaAreaMapView size must be 0x340");

class CSeaAreaTownView : public CSimpleFlatSpriteView, public CPushButton {
public:
    ETown GetTown(); // 0x140211ba0
    void AttachSubSprite(CModelFlatSprite* pSprite, const POINT& posOffset, const SIZE& size); // 0x14020e7b0
};

class CTownInformationView : public CSurfaceSpriteView {
public:
    CTownInformationView();                // 0x140268400
    virtual ~CTownInformationView();

    BOOL Create(ETown eTown, int nPriority, const POINT& ptPos, intptr_t nId, CView* pParent); // 0x140268cb0

    uint8_t m_padTownInfo[0x20];
};
static_assert(sizeof(CTownInformationView) == 0x1C8, "CTownInformationView size must be 0x1C8");

struct SSeaAreaData {
    const char* GetName() const;           // 0x1401114f0 (ForceInformationView.cpp)
    int GetNextArea(int eDir) const;       // 0x1401fc3d0
    BOOL Contains(const POINT& pt) const;  // 0x1401fca00

    const char* m_pszName;  // +0x00
    RECT m_rcArea;          // +0x08..+0x17
    int m_anNeighbor[8];    // +0x18..+0x37
};
static_assert(sizeof(SSeaAreaData) == 0x38, "SSeaAreaData size must be 0x38");

// Local byte-wrapper getters emitted as COMDATs in RouteMap.obj
struct SRouteByteA {
    uint8_t m_byVal;
    int Get() const; // 0x1401fbe20
};

struct SRouteByteB {
    uint8_t m_byVal;
    int Get() const; // 0x1401fe810
};

// Local enums with prefix operator++
enum EAreaDir {
    AREADIR_0 = 0,
    NUM_AREADIR = 8,
};

enum ETownShare {
    TOWNSHARE_MIN = 0,
    NUM_TOWNSHARE = 3,
};

static EAreaDir& operator++(EAreaDir& rVal);            // 0x1401f6b20
static ETownShare& operator++(ETownShare& rVal);  // 0x1401f6b50

// External free functions
RECT ScaleRect(RECT rc, BOOL bScale);                   // 0x14002f050
POINT ScalePoint(POINT pt, BOOL bScale);                // 0x14002efa0
BOOL CSurface_FillRectColor(CSurface* pSurf, const RECT* pRc, DWORD dwRgb); // 0x140034dc0
BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pSurf, const POINT* pt, int nFlag); // 0x140036de0
CForce* GetForce(int eForce);                           // 0x14008c7a0
int MaxInt(int a, int b);                               // 0x14008d870
int DeckMinInt(int a, int b);                           // 0x140094060
void ExecDeckPersonnel();                               // 0x140096640
CTown* GetTownByID(int eTown);                          // 0x1400a8330
BOOL DivideCrew(int nType, int nArg);                   // 0x1400b9470
CFleet* GetFleet(int eFleet);                           // 0x1400bbb60
int GetPlayerForceIdHelper();                           // 0x1400c6090
void fn_1400ed120(void* a1, int a2, int a3);            // 0x1400ed120
void ShowFleetInformationView(int eFleet, BOOL bFlag, const POINT* pPos, int nPriority); // 0x140104970
void ShowForceInformation(EForce eForce, const POINT* pPos, int nPriority, ESeaArea eSeaArea); // 0x140111180
void ShowSystemMenu(int nArg);                          // 0x14011a7a0
void ShowInfoMenu();                                    // 0x14011aaa0
BOOL IsPointInRect(const POINT& pt, const RECT& rc);    // 0x14013d640
int GetCrtRandMod(int nMax);                            // 0x140140ab0
void ShowNarrationMessageId(int nId, ...);              // 0x1401472a0
const SSeaAreaData* GetSeaAreaData(int eSeaArea);       // 0x14020c3f0
const SSeaAreaData* GetSeaAreaMapData(int eSeaArea);    // 0x14020c430
int GetSeaAreaFromPos(const POINT& pos);                // 0x14020c470
int GetMarketPriceInfoFee(ETown eTown, ETown eCurTown); // 0x1402752b0
CFleetElement* GetFleetElement();                       // 0x1402a7c30
CForceElement* GetForceElement();                       // 0x1402a7c90

// =========================================================================
// CFashionSprite (local animated marker sprite for CMarketPriceRouteMap)
// =========================================================================
class CFashionSprite : public CSimpleFlatSprite {
public:
    CFashionSprite(CSurfaceBase* pSurf);    // 0x1401f6090

    virtual void Update();                  // 0x1401fbe50

    void SaveOriginalRect();                // 0x1401fe1e0

    int m_nPhase;       // +0x10
    int m_nTick;        // +0x14
    RECT m_rcOriginal;  // +0x18..+0x27
};
static_assert(sizeof(CFashionSprite) == 0x80, "CFashionSprite size must be 0x80");
static_assert(offsetof(CFashionSprite, m_nPhase) == 0x10, "CFashionSprite::m_nPhase");
static_assert(offsetof(CFashionSprite, m_nTick) == 0x14, "CFashionSprite::m_nTick");
static_assert(offsetof(CFashionSprite, m_rcOriginal) == 0x18, "CFashionSprite::m_rcOriginal");

#pragma warning(pop)

// =========================================================================
// Static / file-local helper declarations
// =========================================================================
static BOOL ExecuteFleetCommand(int eFleet, int eCmd, int eTown);   // 0x1401f70c0
static void ShowCommandPrompt(int eCmd);                            // 0x1401f7680
static CFleet* GetPlayerFleet();                                    // 0x1401fc3f0
static CPlayerFleetData* GetPlayerFleetData();                      // 0x1401fc430
static int GetPlayerFleetId();                                      // 0x1401fc470
static int MapAreaToSeaArea(int eMapArea);                          // 0x1401fc4d0
static int SeaAreaToMapArea(int eSeaArea);                          // 0x1401fc550
static int FindMapAreaByPos(const POINT& pos);                      // 0x1401fe830
static const char* GetForceDisplayName(int eForce);                 // 0x1401fe880
static int GetFleetMapArea(int eFleet);                             // 0x1401fe8e0
static int GetTownOrPosMapArea(int eTown, const POINT& pos);        // 0x1401fe990

// =========================================================================
// Constructors & Destructors
// =========================================================================

// FUNCTION: DK4HD 0x1401f6090
CFashionSprite::CFashionSprite(CSurfaceBase* pSurf)
{
    m_nPhase = 0;
    m_nTick = GetCrtRandMod(5);
    static_cast<CSimpleFlatSprite*>(this)->SetSurface(pSurf);
}

// FUNCTION: DK4HD 0x1401f61c0
CForceSelectView::CForceSelectView()
{
    m_eSeaArea = 8;
    m_nForceCount = 0;
    m_nTopIndex = 0;
    m_pLeftButton = NULL;
    m_pRightButton = NULL;
    for (int i = 0; i < 3; i++) {
        m_apButtons[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1401f62d0
CGeneralCommandView::CGeneralCommandView()
{
}

// FUNCTION: DK4HD 0x1401f6340
CMarketPriceRouteMap::CMarketPriceRouteMap()
{
    m_pMarkerSurface = NULL;
    m_pMarkerSurface = new CSurface();
    m_pMarkerSurface->LoadFromFile("RouteMkr.dk4", 12, 0, 0);
    CSurfaceBase_SetColorKeyPoint(m_pMarkerSurface, &POS_ZERO, -1);
}

// FUNCTION: DK4HD 0x1401f6480
CNextAreaView::CNextAreaView()
{
}

// FUNCTION: DK4HD 0x1401f64f0
CRouteMap::CRouteMap()
    : m_aPos{ { 0x210, 0x19 }, { 0x139, 0x56 }, { 0x15b, 0x54 }, { 0x4d9, 0x398 } }
    , m_aSize{ { 0x369, 0x269 }, { 0x50e, 0x370 }, { 0x14c, 0x2c }, { 0x14c, 0x2c } }
{
    m_eSeaArea = 9;
    m_eUnkC4 = 8;
    m_pCommandView = NULL;
    m_pMapView = NULL;
    m_pNextAreaView = NULL;
    m_pForceSelectView = NULL;
    m_pBgSprite = NULL;
    m_pAreaNameSprite = NULL;
    m_pCurPosSprite = NULL;
    m_pTopBgSprite = NULL;
}

// FUNCTION: DK4HD 0x1401f6750
CSelectTownRouteMap::CSelectTownRouteMap()
{
    m_eSelectedTown = 0x62;
}

// FUNCTION: DK4HD 0x1401f6820
CForceSelectView::~CForceSelectView()
{
}

// FUNCTION: DK4HD 0x1401f6880
CGeneralCommandView::~CGeneralCommandView()
{
}

// FUNCTION: DK4HD 0x1401f68e0
CMarketPriceRouteMap::~CMarketPriceRouteMap()
{
    if (m_pMarkerSurface != NULL) {
        m_pMarkerSurface->Release();
        delete m_pMarkerSurface;
        m_pMarkerSurface = NULL;
    }
}

// FUNCTION: DK4HD 0x1401f6a00
CNextAreaView::~CNextAreaView()
{
}

// FUNCTION: DK4HD 0x1401f6a60
CRouteMap::~CRouteMap()
{
}

// FUNCTION: DK4HD 0x1401f6ac0
CSelectTownRouteMap::~CSelectTownRouteMap()
{
}

// =========================================================================
// Operators
// =========================================================================

// FUNCTION: DK4HD 0x1401f6b20
static EAreaDir& operator++(EAreaDir& rVal)
{
    rVal = (EAreaDir)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1401f6b50
static ETownShare& operator++(ETownShare& rVal)
{
    rVal = (ETownShare)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1401f6b80
BOOL operator<(const POINT& a, const POINT& b)
{
    return (a.x < b.x && a.y < b.y);
}

// FUNCTION: DK4HD 0x1401f6c00
BOOL operator<=(const POINT& a, const POINT& b)
{
    return (a.x <= b.x && a.y <= b.y);
}

// =========================================================================
// Core methods & free functions
// =========================================================================

// FUNCTION: DK4HD 0x1401f7050
void CRouteMap::ChangeSeaArea(int eSeaArea)
{
    ReleaseMap();
    CreateMap(eSeaArea, m_nPriority);
    FocusOperator();
}

// FUNCTION: DK4HD 0x1401f70c0
static BOOL ExecuteFleetCommand(int eFleet, int eCmd, int eTown)
{
    int eOwnerForce = GetPlayerForceIdHelper();
    CFleet* pFleet = GetFleet(eFleet);
    CTown* pTown = GetTownByID(eTown);
    int eForce = pFleet->GetForceID();
    BOOL bHasShare = (pTown->GetShare((EForce)eForce) > 0) ? TRUE : FALSE;
    BOOL bHasAnyShare = (pTown->GetPlayerShare() > 0) ? TRUE : FALSE;

    switch (eCmd) {
    case 1:
    case 3:
    case 4:
        if (!bHasShare) {
            ShowNarrationMessageId(0x86);
            return FALSE;
        }
        break;
    case 5: {
        if (bHasShare) {
            ShowNarrationMessageId(0x8a);
            return FALSE;
        }
        BOOL bExistOther = FALSE;
        BOOL bNotWar = FALSE;
        for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
            FixTownShare* pShareForce = pTown->GetShareSlot(eTownShare);
            if (pShareForce != NULL) {
                bExistOther = TRUE;
                if (GetForce(pShareForce->GetForce())->GetRelation((EForce)eOwnerForce) != 2) {
                    bNotWar = TRUE;
                    break;
                }
            }
        }
        if (bHasAnyShare || bNotWar) {
            ShowNarrationMessageId(0x8b);
            return FALSE;
        }
        if (!bExistOther) {
            ShowNarrationMessageId(0x8c);
            return FALSE;
        }
        break;
    }
    }

    fn_1400ed120(GetFleet(eFleet), eCmd, eTown);
    return TRUE;
}

// FUNCTION: DK4HD 0x1401f7360
void CommandFleetOnRouteMap(int eFleet, BOOL bCancelable)
{
    SElementalMenuItem asMenu[5] = {
        { "\x8a" "C\x88\xe6\x88\xcf\x94" "C", TRUE, TRUE, 0 },
        { "\x8f\xa3\x89\xfa", TRUE, TRUE, 0 },
        { "\x8a\xf1\x8d`", TRUE, TRUE, 0 },
        { "\x8a" "X\x8d" "U\x8c\x82", TRUE, TRUE, 0 },
        { "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, TRUE, 0 },
    };
    asMenu[4].bVisible = bCancelable;

    CSelectTownRouteMap cRouteMap;
    cRouteMap.CreateAndOpen(GetFleetMapArea(eFleet));

    do {
        int nSel = ShowElementalMenu(asMenu, 5, NULL);
        if (nSel >= 0 && nSel < 4) {
            static int aeCmd[4] = { 1, 4, 3, 5 };
            int eCmd = aeCmd[nSel];
            BOOL bDone = FALSE;
            do {
                ShowCommandPrompt(eCmd);
                int eTown = cRouteMap.SelectTown();
                if (eTown != 0x62) {
                    if (ExecuteFleetCommand(eFleet, eCmd, eTown)) {
                        bDone = TRUE;
                        break;
                    }
                } else {
                    break;
                }
            } while (DK4GAME_IS_PLAYING());
            if (bDone) {
                break;
            }
        } else {
            break;
        }
    } while (DK4GAME_IS_PLAYING());

    cRouteMap.CloseAndRelease();
}

// FUNCTION: DK4HD 0x1401f7680
static void ShowCommandPrompt(int eCmd)
{
    switch (eCmd) {
    case 1:
        ShowNarrationMessageId(0x85);
        break;
    case 4:
        ShowNarrationMessageId(0x87);
        break;
    case 3:
        ShowNarrationMessageId(0x88);
        break;
    case 5:
        ShowNarrationMessageId(0x89);
        break;
    }
}

// FUNCTION: DK4HD 0x1401f7720
BOOL CForceSelectView::Create(int eSeaArea, int nPriority, intptr_t nId, CView* pParent)
{
    m_eSeaArea = eSeaArea;
    RECT rcForceSelect = { 0x13a, 0x0e, 0x648, 0x55 };
    BOOL bRet = CRectView::Create(ScaleRect(rcForceSelect, TRUE), nId, pParent);
    if (bRet) {
        for (int i = 0; i < 3; i++) {
            static RECT arcButton[3] = {
                ScaleRect(RECT{ 0x1a2 - rcForceSelect.left, 0, 0x306 - rcForceSelect.left, 0x46 }, TRUE),
                ScaleRect(RECT{ 0x30b - rcForceSelect.left, 0, 0x46f - rcForceSelect.left, 0x46 }, TRUE),
                ScaleRect(RECT{ 0x474 - rcForceSelect.left, 0, 0x5d8 - rcForceSelect.left, 0x46 }, TRUE),
            };
            CSurfaceSpriteStringButton* pBtn = new CSurfaceSpriteStringButton();
            SIZE sizeFont = AS_SZ(ScalePoint(POINT{ 0x10, 0x20 }, TRUE));
            pBtn->Create(nPriority, arcButton[i], i, this, NULL, TRUE, &sizeFont);
            m_apButtons[i] = pBtn;
        }

        RECT rcLeftButton = ScaleRect(RECT{ 0x13a - rcForceSelect.left, 0, 0x1a2 - rcForceSelect.left, 0x46 }, TRUE);
        RECT rcRightButton = ScaleRect(RECT{ 0x5e0 - rcForceSelect.left, 0, 0x648 - rcForceSelect.left, 0x46 }, TRUE);

        m_pLeftButton = new CStandardGraphicalButton();
        m_pLeftButton->Create(nPriority, rcLeftButton, 3, this, "InfoBox.dk4", 0x59, NULL, TRUE, NULL, FALSE);

        m_pRightButton = new CStandardGraphicalButton();
        m_pRightButton->Create(nPriority, rcRightButton, 4, this, "InfoBox.dk4", 0x5c, NULL, TRUE, NULL, FALSE);

        RefreshForces();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401f80e0
BOOL CGeneralCommandView::Create(intptr_t nId, CView* pParent)
{
    static const RECT rc = { 0, 0x398, 0x780, 0x438 };
    return CRectView::Create(ScaleRect(rc, TRUE), nId, pParent);
}

// FUNCTION: DK4HD 0x1401f81c0
BOOL CRouteMap::Create(int eSeaArea, int nPriority, intptr_t nId)
{
    m_nPriority = nPriority;
    BOOL bRet = CView::Create(nId, NULL);
    if (!bRet) {
        return FALSE;
    }

    m_pBgSprite = new CSurfaceSprite();
    RECT rc = ScaleRect(MakeRectSize(m_aPos[1], *(const POINT*)&m_aSize[1]), TRUE);
    RECT rcMap = ScaleRect(RECT{ 0, 0, 0x780, 0x438 }, TRUE);
    m_pBgSprite->Create((const CSize*)&(const POINT&)ScalePoint(POINT{ 0x780, 0x438 }, TRUE));
    m_pBgSprite->LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);
    m_pBgSprite->LoadG1TEx("RouteFrm.dk4", 0, &rc, NULL, 0, 0);
    m_pBgSprite->Attach(rcMap, 0, NULL);

    m_pTopBgSprite = new CSurfaceSprite();
    m_pTopBgSprite->LoadFromFile("TownGrp.DK4", 1, 0, 0);
    m_pTopBgSprite->Attach(ScaleRect(MakeRectWH(0x1b5, 0x3c3, 0x417, 0x70), TRUE), nPriority, NULL);

    m_pCommandView = new CGeneralCommandView();
    m_pCommandView->Create(-1, this);
    UpdateOperator(m_pCommandView);
    m_pCommandView->Open();

    CreateMap(eSeaArea, nPriority);
    return TRUE;
}

// FUNCTION: DK4HD 0x1401f8940
BOOL CGeneralCommandView::Set(int eType, int nPriority, int nMode)
{
    POINT pos = POS_ZERO;
    switch (eType) {
    case 0:
    case 1:
    case 2:
    case 3:
        pos = GetCommandPos(eType + 1);
        break;
    case 5:
        pos = GetSideButtonPos(1);
        break;
    case 4:
        pos = GetSideButtonPos(0);
        break;
    }

    int nBtnPriority = nPriority + 7;
    SIZE sizeButton = AS_SZ(ScalePoint(POINT{ 0xc0, 0x40 }, TRUE));
    SIZE sizeButtonCommand = AS_SZ(ScalePoint(POINT{ 0xb4, 0x48 }, TRUE));
    RECT rcButton = MakeRectSize(pos, *(const POINT*)&sizeButton);
    RECT rcButtonCommand = MakeRectSize(pos, *(const POINT*)&sizeButtonCommand);

    int nIconSlot = 0;
    switch (eType) {
    case 0:
        nIconSlot = 1;
        goto create_icon;
    case 1:
        nIconSlot = 2;
        goto create_icon;
    case 2:
        nIconSlot = 3;
        goto create_icon;
    case 3:
        nIconSlot = 4;
    create_icon: {
        static const int anIconIdx[5] = { 0, 3, 6, 9, 12 };
        CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
        pBtn->Create(nBtnPriority, rcButtonCommand, eType, this, "IconJP.dk4", anIconIdx[nIconSlot], NULL, TRUE, NULL, FALSE);
        pBtn->Open();
        return TRUE;
    }
    case 5: {
        CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
        pBtn->Create(nBtnPriority, rcButton, eType, this, "InfoBox.dk4", 0x20, "\x97m\x8f\xe3\x82\xd6", TRUE, NULL, FALSE);
        pBtn->Open();
        return TRUE;
    }
    case 4: {
        switch (nMode) {
        case 0: {
            CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
            pBtn->Create(nBtnPriority, rcButton, eType, this, "InfoBox.dk4", 0x20, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, FALSE);
            pBtn->Open();
            return TRUE;
        }
        case 3: {
            CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
            pBtn->Create(nBtnPriority, rcButton, eType, this, "InfoBox.dk4", 0x20, "\x93\xfc\x8d`\x82\xb7\x82\xe9", TRUE, NULL, FALSE);
            pBtn->Open();
            return TRUE;
        }
        case 1: {
            CSurfaceSpriteStringButton* pBtn = new CSurfaceSpriteStringButton();
            pBtn->Create(nBtnPriority, rcButton, eType, this, "\x88\xda\x93\xae\x92\x86\x8e~", TRUE, NULL);
            pBtn->Open();
            return TRUE;
        }
        case 2: {
            CSurfaceSpriteStringButton* pBtn = new CSurfaceSpriteStringButton();
            pBtn->Create(nBtnPriority, rcButton, eType, this, "\x8f\xa3\x89\xfa\x92\x86\x8e~", TRUE, NULL);
            pBtn->Open();
            return TRUE;
        }
        }
        return TRUE;
    }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401f9470
void CRouteMap::UpdateOperator(CGeneralCommandView* pOp)
{
    if (pOp != NULL) {
        if (m_pTopBgSprite != NULL) {
            m_pTopBgSprite->Release();
            m_pTopBgSprite->Detach();
            delete m_pTopBgSprite;
            m_pTopBgSprite = NULL;
        }
        pOp->Set(4, m_nPriority, 0);
    }
}

// FUNCTION: DK4HD 0x1401f95d0
void CRouteMap::CreateMap(int eSeaArea, int nPriority)
{
    if (m_eSeaArea != 9) {
        ReleaseMap();
    }
    m_eSeaArea = eSeaArea;
    const SSeaAreaData* pAreaData = GetSeaAreaMapData(m_eSeaArea);
    int eRealSeaArea = MapAreaToSeaArea(m_eSeaArea);

    RECT rc = MakeRectSize(m_aPos[2], *(const POINT*)&m_aSize[2]);
    m_pAreaNameSprite = new CSurfaceSprite();
    m_pAreaNameSprite->Create((const CSize*)&m_aSize[2]);
    m_pAreaNameSprite->LoadG1TEx("RouteFrm.dk4", 1, NULL, NULL, 0, 0);
    {
        CSurfaceTextArea cWriter(m_pAreaNameSprite);
        cWriter.SetTextColor(0xffeaeaea);
        cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0xc, 0x18 });
        cWriter.DrawTextCenter(pAreaData->GetName(), FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
    }
    m_pAreaNameSprite->Attach(ScaleRect(rc, TRUE), nPriority + 8, NULL);

    rc = MakeRectSize(m_aPos[3], *(const POINT*)&m_aSize[3]);
    m_pCurPosSprite = new CSurfaceSprite();
    m_pCurPosSprite->Create((const CSize*)&m_aSize[3]);
    DrawCurPosSprite();
    m_pCurPosSprite->Attach(ScaleRect(rc, TRUE), nPriority + 8, NULL);

    if (eRealSeaArea != 8) {
        RECT rcNextArea = MakeRectSize(m_aPos[1], *(const POINT*)&m_aSize[1]);
        rcNextArea = ScaleRect(rcNextArea, TRUE);

        m_pNextAreaView = new CNextAreaView();
        m_pNextAreaView->Create(rcNextArea, -1, this);

        const int nHorizW = 0xec;
        const int nHorizH = 0x24;
        const int nVertW = 0x24;
        const int nVertH = 0xec;

        for (EAreaDir eAreaNext = AREADIR_0; eAreaNext < NUM_AREADIR; ++eAreaNext) {
            static RECT arcNextArea[8] = {
                ScaleRect(MakeRectWH(0x2bb - m_aPos[1].x, 0, nHorizW, nHorizH), TRUE),
                ScaleRect(MakeRectWH(0x4e8, 0x2a, nVertW, nVertH), TRUE),
                ScaleRect(MakeRectWH(0x4e8, 0x140, nVertW, nVertH), TRUE),
                ScaleRect(MakeRectWH(0x4e8, 0x256, nVertW, nVertH), TRUE),
                ScaleRect(MakeRectWH(0x2bb - m_aPos[1].x, 0x39c - m_aPos[1].y, nHorizW, nHorizH), TRUE),
                ScaleRect(MakeRectWH(0, 0x256, nVertW, nVertH), TRUE),
                ScaleRect(MakeRectWH(0, 0x140, nVertW, nVertH), TRUE),
                ScaleRect(MakeRectWH(0, 0x2a, nVertW, nVertH), TRUE),
            };
            int eNextSeaArea = pAreaData->GetNextArea(eAreaNext);
            if (eNextSeaArea != 8) {
                CStandardGraphicalButton* pBtn = new CStandardGraphicalButton();
                BOOL bVertical = (eAreaNext != 0 && eAreaNext != 4) ? TRUE : FALSE;
                int nUnk = 0;
                if (bVertical) {
                    nUnk = 2;
                }
                const char* pszText = g_RingStringBuffer.Format("%s\x82\xd6", GetSeaAreaData(eNextSeaArea)->m_pszName);
                pBtn->Create(nPriority + 8, arcNextArea[eAreaNext], eAreaNext + 6, m_pNextAreaView, "RouteFrm.dk4", bVertical ? 5 : 2, pszText, TRUE, NULL, bVertical);
                pBtn->Open();
            }
        }

        rc = ScaleRect(MakeRectWH(0x536 - m_aPos[1].x, 0, nHorizW, nHorizH), TRUE);
        CStandardGraphicalButton* pWorldBtn = new CStandardGraphicalButton();
        const char* pszWorldText = g_RingStringBuffer.Format("%s\x82\xd6", GetSeaAreaMapData(7)->m_pszName);
        pWorldBtn->Create(nPriority + 8, rc, 0x0e, m_pNextAreaView, "RouteFrm.dk4", 2, pszWorldText, TRUE, NULL, FALSE);
        pWorldBtn->Open();
        m_pNextAreaView->Open();
    }

    m_pMapView = new CSeaAreaMapView();
    m_pMapView->Create((ESeaAreaMap)m_eSeaArea, nPriority, -1, this);
    m_pMapView->Open();

    if (eRealSeaArea != 8) {
        m_pForceSelectView = new CForceSelectView();
        m_pForceSelectView->Create(eRealSeaArea, nPriority + 7, 0x16, this);
        m_pForceSelectView->Open();
    }
}

// FUNCTION: DK4HD 0x1401fad00
void CForceSelectView::Release()
{
    DestroyChildren();
    for (int i = 0; i < 3; i++) {
        m_apButtons[i] = NULL;
    }
    m_pLeftButton = NULL;
    m_pRightButton = NULL;
    CView::Release();
}

// FUNCTION: DK4HD 0x1401fadb0
void CRouteMap::Release()
{
    ReleaseMap();
    ReleaseOperator();
    if (m_pCommandView != NULL) {
        m_pCommandView->Close();
        m_pCommandView->Release();
        delete m_pCommandView;
        m_pCommandView = NULL;
    }
    DestroyChildren();
    CView::Release();
    if (m_pTopBgSprite != NULL) {
        m_pTopBgSprite->Release();
        m_pTopBgSprite->Detach();
        delete m_pTopBgSprite;
        m_pTopBgSprite = NULL;
    }
    m_pBgSprite->Detach();
    m_pBgSprite->Release();
    delete m_pBgSprite;
    m_pBgSprite = NULL;
}

// FUNCTION: DK4HD 0x1401fb0f0
void CRouteMap::ReleaseOperator()
{
    m_pCommandView->DestroyChildren();
}

// FUNCTION: DK4HD 0x1401fb140
void CRouteMap::ReleaseMap()
{
    if (m_pForceSelectView != NULL) {
        m_pForceSelectView->Close();
        m_pForceSelectView->Release();
        delete m_pForceSelectView;
        m_pForceSelectView = NULL;
    }
    if (m_pMapView != NULL) {
        m_pMapView->Close();
        m_pMapView->Release();
        delete m_pMapView;
        m_pMapView = NULL;
    }
    if (m_pNextAreaView != NULL) {
        m_pNextAreaView->DestroyChildren();
        m_pNextAreaView->Close();
        m_pNextAreaView->Release();
        delete m_pNextAreaView;
        m_pNextAreaView = NULL;
    }
    if (m_pAreaNameSprite != NULL) {
        m_pAreaNameSprite->Release();
        m_pAreaNameSprite->Detach();
        delete m_pAreaNameSprite;
        m_pAreaNameSprite = NULL;
    }
    if (m_pCurPosSprite != NULL) {
        m_pCurPosSprite->Release();
        m_pCurPosSprite->Detach();
        delete m_pCurPosSprite;
        m_pCurPosSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x1401fb660
void ShowRouteMap()
{
    g_DisplayManager.PushSpriteScreen(NULL);
    int eMapArea = GetFleetMapArea(0x46);
    CRouteMap cRouteMap;
    cRouteMap.Create(eMapArea, 1, 0);
    cRouteMap.Open();
    cRouteMap.Modal(-1);
    cRouteMap.Close();
    cRouteMap.Release();
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x1401fb780
void CSelectTownRouteMap::CloseAndRelease()
{
    Close();
    Release();
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x1401fb7e0
void CForceSelectView::OnNotify(CView* pSender, intptr_t nId, const void* pParam)
{
    (void)pSender;
    (void)pParam;
    if (nId >= 0 && nId < 3) {
        NotifyParent(GetId() + m_aeForces[m_nTopIndex + nId], NULL);
    } else if (nId == 3) {
        ChangeFocusById(0, TRUE);
        ScrollTo(m_nTopIndex - 3, FALSE);
    } else if (nId == 4) {
        ChangeFocusById(2, TRUE);
        ScrollTo(m_nTopIndex + 3, FALSE);
    }
}

// FUNCTION: DK4HD 0x1401fb910
void CGeneralCommandView::OnNotify(CView* pSender, intptr_t nId, const void* pParam)
{
    (void)pSender;
    Notify(GetParent(), nId, pParam);
}

// FUNCTION: DK4HD 0x1401fb980
void CNextAreaView::OnNotify(CView* pSender, intptr_t nId, const void* pParam)
{
    (void)pSender;
    Notify(GetParent(), nId, pParam);
}

// FUNCTION: DK4HD 0x1401fb9f0
void CRouteMap::OnNotify(CView* pSender, intptr_t nId, const void* pParam)
{
    (void)pSender;
    (void)pParam;
    BOOL bContinue = TRUE;
    if (nId >= 0 && nId < 6) {
        switch (nId) {
        case 0:
            bContinue = OnCommandDeck();
            break;
        case 1:
            bContinue = OnCommandInfo();
            break;
        case 2:
            bContinue = OnCommandDivide();
            break;
        case 3:
            bContinue = OnCommandSystem();
            break;
        case 5:
            bContinue = OnStartOcean();
            break;
        default:
            bContinue = OnReturnTown();
            break;
        }
    } else if (nId >= 6 && nId < 0x0e) {
        int eDir = (int)(nId - 6);
        int eNextSeaArea = GetSeaAreaData(GetSeaArea())->GetNextArea(eDir);
        bContinue = OnSelectSeaArea(SeaAreaToMapArea(eNextSeaArea));
    } else if (nId == 0x0e) {
        bContinue = OnSelectSeaArea(7);
    } else if (nId >= 0x0f && nId < 0x16) {
        bContinue = OnSelectSeaArea((int)(nId - 0x0f));
    } else if (nId >= 0x16 && nId < 0x2f) {
        int eForce = (int)(nId - 0x16);
        bContinue = OnSelectForce(eForce);
    } else if (nId >= 0x2f && nId < 0x90) {
        int eTown = (int)(nId - 0x2f);
        bContinue = OnSelectTown(eTown);
    } else if (nId >= 0x90 && nId < 0xa8) {
        int eVillage = (int)(nId - 0x90);
        bContinue = OnSelectVillage(eVillage);
    } else if (nId >= 0xa8 && nId < 0xed) {
        int eFleet = (int)(nId - 0xa8);
        bContinue = OnSelectFleet(eFleet);
    }

    if (!bContinue) {
        EndModal(nId, TRUE);
    }
}

// FUNCTION: DK4HD 0x1401fbe20
int SRouteByteA::Get() const
{
    return m_byVal;
}

// FUNCTION: DK4HD 0x1401fbe50
void CFashionSprite::Update()
{
    if (++m_nTick > 5) {
        m_nTick = 0;
        const int nMaxPhase = 4;
        SIZE sizeOriginal = GetRectSize(m_rcOriginal);
        const int nShrink = 6;
        RECT rcSmall = {
            m_rcOriginal.left + nShrink,
            m_rcOriginal.top + nShrink,
            m_rcOriginal.right - nShrink,
            m_rcOriginal.bottom - nShrink,
        };
        RECT rc = LerpRect(rcSmall, m_rcOriginal, m_nPhase, nMaxPhase);
        SetDestRect(rc);
        m_nPhase++;
        if (m_nPhase > nMaxPhase) {
            m_nPhase = 0;
        }
    }
}

// FUNCTION: DK4HD 0x1401fc0c0
CView* CGeneralCommandView::GetCancelView()
{
    CView* pView = GetChild(4);
    if (pView != NULL) {
        return pView;
    }
    return CView::GetCancelView();
}

// FUNCTION: DK4HD 0x1401fc130
CView* CRouteMap::GetCancelView()
{
    return m_pCommandView;
}

// FUNCTION: DK4HD 0x1401fc150
POINT CGeneralCommandView::GetCommandPos(int nIndex) const
{
    POINT pos = ScalePoint(POINT{ nIndex * 0xc8 + 0x177, 0x48 }, TRUE);
    return pos;
}

// FUNCTION: DK4HD 0x1401fc200
CView* CGeneralCommandView::GetFirstFocusView()
{
    CView* pView = GetChild(3);
    if (pView != NULL) {
        return pView;
    }
    return CView::GetFirstFocusView();
}

// FUNCTION: DK4HD 0x1401fc270
CView* CRouteMap::GetFirstFocusView()
{
    return m_pCommandView;
}

// FUNCTION: DK4HD 0x1401fc290
CView* CRouteMap::GetDefaultFocusView()
{
    CView* pView = GetLastFocusView();
    if (pView != NULL) {
        return pView;
    }
    if (m_pMapView != NULL) {
        return m_pMapView;
    }
    return GetFirstFocusView();
}

// FUNCTION: DK4HD 0x1401fc320
POINT CGeneralCommandView::GetSideButtonPos(int nIndex) const
{
    POINT pos = ScalePoint(POINT{ 0x651, 0x51 - nIndex * 0x48 }, TRUE);
    return pos;
}

// FUNCTION: DK4HD 0x1401fc3d0
int SSeaAreaData::GetNextArea(int eDir) const
{
    return m_anNeighbor[eDir];
}

// FUNCTION: DK4HD 0x1401fc3f0
static CFleet* GetPlayerFleet()
{
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1401fc430
static CPlayerFleetData* GetPlayerFleetData()
{
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1401fc470
static int GetPlayerFleetId()
{
    return GetFleetElement()->GetPlayerFleetID();
}

// FUNCTION: DK4HD 0x1401fc4b0
int CRouteMap::GetPriority() const
{
    return m_nPriority;
}

// FUNCTION: DK4HD 0x1401fc4d0
static int MapAreaToSeaArea(int eMapArea)
{
    if (eMapArea >= 0 && eMapArea < 7) {
        return eMapArea;
    }
    return 8;
}

// FUNCTION: DK4HD 0x1401fc500
int CRouteMap::GetSeaArea() const
{
    return MapAreaToSeaArea(m_eSeaArea);
}

// FUNCTION: DK4HD 0x1401fc550
static int SeaAreaToMapArea(int eSeaArea)
{
    if (eSeaArea >= 0 && eSeaArea < 7) {
        return eSeaArea;
    }
    return 7;
}

// FUNCTION: DK4HD 0x1401fc580
int CRouteMap::GetMapArea() const
{
    return m_eSeaArea;
}

// FUNCTION: DK4HD 0x1401fc5b0
const char* CMarketPriceRouteMap::GetTipText(CObject* pObj, CLocator* pPos, BOOL bMulti)
{
    if (!bMulti && pObj != NULL && pObj->GetObjectType() == 5) {
        int nFee = 0;
        CTown* pTown = dynamic_cast<CTown*>(pObj);
        if (pTown != NULL) {
            nFee = GetMarketPriceInfoFee(pTown->GetID(), (ETown)GetPlayerFleet()->GetTownID());
        }
        return g_RingStringBuffer.Format(
            "%s\n\x89{\x97\x97\x97\xbf \x8b\xe0\x89\xdd%s\x96\x87",
            pObj->GetName(),
            LongToString(nFee));
    } else {
        return CRouteMap::GetTipText(pObj, pPos, bMulti);
    }
}

// FUNCTION: DK4HD 0x1401fc730
const char* CRouteMap::GetTipText(CObject* pObj, CLocator* pPos, BOOL bMulti)
{
    char* pszText = g_RingStringBuffer.Format(
        "%s%s",
        pObj->GetName(),
        bMulti ? "\x82\xc8\x82\xc7" : "");
    if (pPos != NULL && (pObj->GetObjectType() == 5 || pObj->GetObjectType() == 0x13)) {
        lstrcatA(pszText, "\n");
        lstrcatA(pszText, pPos->GetCoordString());
    }
    return pszText;
}

// FUNCTION: DK4HD 0x1401fc850
BOOL CGeneralCommandView::HitTest(const POINT& pos)
{
    if (POS_ZERO <= pos && pos < GetSize()) {
        RECT rcIneffective = ScaleRect(RECT{ 0, 0x42e, 0x780, 0x438 }, TRUE);
        if (IsPointInRect(pos, rcIneffective)) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401fca00
BOOL SSeaAreaData::Contains(const POINT& pt) const
{
    return (m_rcArea.left <= pt.x && pt.x < m_rcArea.right &&
            m_rcArea.top <= pt.y && pt.y < m_rcArea.bottom);
}

// FUNCTION: DK4HD 0x1401fcab0
BOOL CRouteMap::IsModalBarrier()
{
    return TRUE;
}

// FUNCTION: DK4HD 0x1401fcac0
BOOL CRouteMap::IsShowVillage(int eVillage)
{
    (void)eVillage;
    return TRUE;
}

// FUNCTION: DK4HD 0x1401fcae0
BOOL CSelectTownRouteMap::IsShowVillage(int eVillage)
{
    (void)eVillage;
    return FALSE;
}

// FUNCTION: DK4HD 0x1401fcb00
BOOL CMarketPriceRouteMap::IsShowFleet(int eFleet)
{
    return (eFleet == GetPlayerFleetId());
}

// FUNCTION: DK4HD 0x1401fcb60
BOOL CRouteMap::IsShowFleet(int eFleet)
{
    (void)eFleet;
    return TRUE;
}

// FUNCTION: DK4HD 0x1401fcb80
BOOL CMarketPriceRouteMap::IsShowTown(int eTown, int eSeaArea)
{
    if (GetTownByID(eTown)->IsDiscovered()) {
        return CRouteMap::IsShowTown(eTown, eSeaArea);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401fcbf0
BOOL CRouteMap::IsShowTown(int eTown, int eSeaArea)
{
    CTown* pTown = GetTownByID(eTown);
    if ((pTown->IsCapital() == 1 || pTown->IsDiscovered()) && (int)pTown->GetSeaArea() == eSeaArea) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401fcc80
void CMarketPriceRouteMap::OnCreateTownView(CSeaAreaTownView* pView)
{
    int eTown = (int)pView->GetTown();
    if (GetTownByID(eTown)->GetFashionCount() > 0) {
        CFashionSprite* pSprite = new CFashionSprite(m_pMarkerSurface);
        SIZE size = m_pMarkerSurface->GetSize();
        POINT posOffset = AS_SZ((const POINT&)(pView->GetSize() - AS_PT(size))) / 2;
        pView->AttachSubSprite(pSprite, posOffset, size);
        pSprite->SaveOriginalRect();
    }
}

// FUNCTION: DK4HD 0x1401fceb0
void CRouteMap::OnCreateTownView(CSeaAreaTownView* pView)
{
    (void)pView;
}

// FUNCTION: DK4HD 0x1401fcec0
BOOL CRouteMap::OnDirKey(const DWORD* pKey)
{
    return MoveFocusByOrderKey(pKey);
}

// FUNCTION: DK4HD 0x1401fcf10
BOOL CRouteMap::OnCancel()
{
    CView* pCancel = m_pCommandView->GetCancelView();
    return pCancel->OnCancel();
}

// FUNCTION: DK4HD 0x1401fcf90
BOOL CRouteMap::OnCommandDeck()
{
    ExecDeckPersonnel();
    return DK4GAME_IS_PLAYING();
}

// FUNCTION: DK4HD 0x1401fcfe0
BOOL CRouteMap::OnCommandDivide()
{
    DivideCrew(0, 0x191);
    return DK4GAME_IS_PLAYING();
}

// FUNCTION: DK4HD 0x1401fd030
BOOL CRouteMap::OnReturnTown()
{
    return FALSE;
}

// FUNCTION: DK4HD 0x1401fd040
BOOL CRouteMap::OnSelectFleet(int eFleet)
{
    ShowFleetInformationView(eFleet, TRUE, NULL, m_nPriority + 9);
    return DK4GAME_IS_PLAYING();
}

// FUNCTION: DK4HD 0x1401fd0b0
BOOL CSelectTownRouteMap::OnSelectFleet(int eFleet)
{
    POINT pos = { 0xa0, 0xd0 };
    ShowFleetInformationView(eFleet, FALSE, &pos, GetPriority() + 9);
    return DK4GAME_IS_PLAYING();
}

// FUNCTION: DK4HD 0x1401fd150
BOOL CRouteMap::OnSelectForce(int eForce)
{
    m_pMapView->ChangeRouteForce((EForce)eForce);
    m_pMapView->ChangeTownShareForce((EForce)eForce);
    POINT pos = ScalePoint(m_aPos[0], TRUE);
    ShowForceInformation((EForce)eForce, &pos, m_nPriority + 9, (ESeaArea)GetSeaArea());
    m_pMapView->ChangeTownShareForce((EForce)0x1a);
    m_pMapView->ChangeRouteForce((EForce)0x1a);
    return DK4GAME_IS_PLAYING();
}

// FUNCTION: DK4HD 0x1401fd290
BOOL CRouteMap::OnCommandSystem()
{
    ShowSystemMenu(0);
    return DK4GAME_IS_PLAYING();
}

// FUNCTION: DK4HD 0x1401fd2e0
BOOL CRouteMap::OnCommandInfo()
{
    ShowInfoMenu();
    return DK4GAME_IS_PLAYING();
}

// FUNCTION: DK4HD 0x1401fd330
BOOL CRouteMap::OnSelectSeaArea(int eSeaArea)
{
    if (GetMapArea() != eSeaArea) {
        ChangeSeaArea(eSeaArea);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1401fd390
BOOL CRouteMap::OnSelectTown(int eTown)
{
    CTownInformationView* pInfo = new CTownInformationView();
    pInfo->Create((ETown)eTown, GetPriority() + 9, AS_PT(MakeSize(0, 0)), -1, NULL);

    RECT rc = MakeRectWH(0x628, 0x3b0, 0xa8, 0x40);
    rc = ScaleRect(rc, TRUE);
    CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
    pCloseBtn->Create(GetPriority() + 10, rc, 0, pInfo, "InfoBox.dk4", 0x3b, "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, FALSE);
    pCloseBtn->Open();
    pInfo->Open();
    int nRet = (int)pInfo->Modal(-1);
    (void)nRet;
    pInfo->Close();
    pCloseBtn->Close();
    pCloseBtn->Release();
    delete pCloseBtn;
    pInfo->Release();
    delete pInfo;
    return TRUE;
}

// FUNCTION: DK4HD 0x1401fd9e0
BOOL CSelectTownRouteMap::OnSelectTown(int eTown)
{
    (void)eTown;
    return FALSE;
}

// FUNCTION: DK4HD 0x1401fda00
BOOL CRouteMap::OnSelectVillage(int eVillage)
{
    (void)eVillage;
    return TRUE;
}

// FUNCTION: DK4HD 0x1401fda20
BOOL CRouteMap::OnStartOcean()
{
    return TRUE;
}

// FUNCTION: DK4HD 0x1401fda30
void CRouteMap::UpdateOperatorView()
{
    ReleaseOperator();
    UpdateOperator(m_pCommandView);
    FocusOperator();
}

// FUNCTION: DK4HD 0x1401fdaa0
void CForceSelectView::UpdateButtons()
{
    ScrollTo(m_nTopIndex, TRUE);
}

// FUNCTION: DK4HD 0x1401fdaf0
void CRouteMap::UpdateMap()
{
    RefreshCurPos();
    BOOL bNeedUpdate = TRUE;
    const SSeaAreaData* pAreaData = GetSeaAreaMapData(m_eSeaArea);
    CPoint posCrust = GetPlayerFleet()->GetPos();
    if (!pAreaData->Contains(posCrust)) {
        int eNextArea = FindMapAreaByPos(posCrust);
        ChangeSeaArea(eNextArea);
        bNeedUpdate = FALSE;
    }
    if (bNeedUpdate && m_pMapView != NULL) {
        m_pMapView->UpdateFleets();
    }
}

// FUNCTION: DK4HD 0x1401fdc00
void CRouteMap::OnTickUpdate()
{
    m_pForceSelectView->UpdateButtons();
}

// FUNCTION: DK4HD 0x1401fdc50
void CRouteMap::RefreshCurPos()
{
    DrawCurPosSprite();
}

// FUNCTION: DK4HD 0x1401fdc90
void CRouteMap::DrawCurPosSprite()
{
    if (m_pCurPosSprite != NULL) {
        CSurface_FillRectColor(m_pCurPosSprite, NULL, 0xff00ff);
        m_pCurPosSprite->LoadG1TEx("RouteFrm.dk4", 1, NULL, NULL, 0, 0);
        CFleet* pFleet = GetPlayerFleet();
        const char* pszPos = NULL;
        if (pFleet->GetTownID() != 0x62) {
            pszPos = GetTownByID(pFleet->GetTownID())->GetName();
        } else {
            int nAbility = GetPlayerFleetData()->GetPostSkill((EPost)4, (ESkill)3, FALSE);
            if (nAbility > 0) {
                if (GetSeaAreaFromPos(pFleet->GetCrustPos()) != 8 || nAbility > 200) {
                    pszPos = pFleet->GetCoordString();
                }
            }
        }
        if (pszPos != NULL) {
            CSurfaceTextArea cWriter(m_pCurPosSprite);
            cWriter.SetTextColor(0xffeaeaea);
            cWriter.SetFontSize((const CSize*)&(const SIZE&)SIZE{ 0xc, 0x18 });
            cWriter.DrawTextCenter(pszPos, FALSE, *(const CPoint*)&(const POINT&)POINT{ 0, 0 }, NULL);
        }
        m_pCurPosSprite->Invalidate();
    }
}

// FUNCTION: DK4HD 0x1401fe000
void CRouteMap::FocusOperator()
{
    ChangeFocus(m_pCommandView, TRUE);
    m_pCommandView->ResetFocus(TRUE);
}

// FUNCTION: DK4HD 0x1401fe070
int CSelectTownRouteMap::SelectTown()
{
    int nRes = (int)Modal(-1);
    if (nRes >= 0x2f && nRes < 0x90) {
        return nRes - 0x2f;
    }
    return 0x62;
}

// FUNCTION: DK4HD 0x1401fe0e0
int SelectTownOnRouteMap(int eSeaArea)
{
    CSelectTownRouteMap cRouteMap;
    cRouteMap.CreateAndOpen(eSeaArea);
    int eTown = cRouteMap.SelectTown();
    cRouteMap.CloseAndRelease();
    return eTown;
}

// FUNCTION: DK4HD 0x1401fe1e0
void CFashionSprite::SaveOriginalRect()
{
    m_rcOriginal = GetRect();
}

// FUNCTION: DK4HD 0x1401fe280
void CForceSelectView::ScrollTo(int nTopIndex, BOOL bForce)
{
    int nMaxTop = MaxInt(0, m_nForceCount - 3);
    if (nTopIndex < 0) {
        nTopIndex = 0;
    } else if (nMaxTop < nTopIndex) {
        nTopIndex = nMaxTop;
    }

    if (bForce || m_nTopIndex != nTopIndex) {
        m_nTopIndex = nTopIndex;
        if (m_nTopIndex + 3 < m_nForceCount) {
            m_pRightButton->Open();
        } else {
            m_pRightButton->Close();
        }
        if (m_nTopIndex > 0) {
            m_pLeftButton->Open();
        } else {
            m_pLeftButton->Close();
        }
        int nVisible = DeckMinInt(3, m_nForceCount - m_nTopIndex);
        for (int i = 0; i < 3; i++) {
            if (i < nVisible) {
                m_apButtons[i - 0]->ChangeText(GetForceDisplayName(m_aeForces[m_nTopIndex + i]));
                m_apButtons[i - 0]->Open();
            } else {
                m_apButtons[i - 0]->Close();
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401fe580
void CForceSelectView::RefreshForces()
{
    m_nForceCount = GetForceElement()->GetSeaAreaForces(reinterpret_cast<EForce*>(m_aeForces), (ESeaArea)m_eSeaArea);
    if (m_nForceCount > 1) {
        for (int i = 0; i < m_nForceCount - 1; i++) {
            for (int j = i + 1; j < m_nForceCount; j++) {
                if (GetForce(m_aeForces[i])->GetSeaPower((ESeaArea)m_eSeaArea) <
                    GetForce(m_aeForces[j])->GetSeaPower((ESeaArea)m_eSeaArea)) {
                    int nTmp = m_aeForces[i];
                    m_aeForces[i] = m_aeForces[j];
                    m_aeForces[j] = nTmp;
                }
            }
        }
    }
    ScrollTo(0, TRUE);
}

// FUNCTION: DK4HD 0x1401fe780
BOOL CSelectTownRouteMap::CreateAndOpen(int eSeaArea)
{
    if (eSeaArea == 9) {
        eSeaArea = GetFleetMapArea(0x46);
    }
    g_DisplayManager.PushSpriteScreen(NULL);
    Create(eSeaArea, 1, 0);
    Open();
    return TRUE;
}

// FUNCTION: DK4HD 0x1401fe810
int SRouteByteB::Get() const
{
    return m_byVal;
}

// FUNCTION: DK4HD 0x1401fe830
static int FindMapAreaByPos(const POINT& pos)
{
    return SeaAreaToMapArea(GetSeaAreaFromPos(pos));
}

// FUNCTION: DK4HD 0x1401fe880
static const char* GetForceDisplayName(int eForce)
{
    if (eForce != 0x1a) {
        return GetForce(eForce)->GetDisplayName();
    }
    return "";
}

// FUNCTION: DK4HD 0x1401fe8e0
static int GetFleetMapArea(int eFleet)
{
    if (eFleet == 0x46) {
        eFleet = GetPlayerFleetId();
    }
    CFleet* pFleet = GetFleet(eFleet);
    return GetTownOrPosMapArea(reinterpret_cast<const CFleet*>(pFleet)->GetLastTown(), pFleet->GetCrustPos());
}

// FUNCTION: DK4HD 0x1401fe990
static int GetTownOrPosMapArea(int eTown, const POINT& pos)
{
    int eSeaArea = 8;
    if (eTown >= 0 && eTown < 0x61) {
        eSeaArea = (int)GetTownByID(eTown)->GetSeaArea();
        if (!GetSeaAreaData(eSeaArea)->Contains(pos)) {
            eSeaArea = GetSeaAreaFromPos(pos);
        }
    } else {
        eSeaArea = GetSeaAreaFromPos(pos);
    }
    return SeaAreaToMapArea(eSeaArea);
}
