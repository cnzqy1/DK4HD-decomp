#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x1442a9510
static const RECT g_rcTownBg = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);
static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x1442a9520
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);
// This translation unit contains two of the original object files.
namespace SecondaryUiLayout {
static const POINT baseInset = { 8, 8 };
static const POINT inset = ScalePoint(baseInset, TRUE);
static const int rowHeight = static_cast<int>(68.0f * (1.0f * g_Config.m_nScreenHeight / 1080.0f));
}
// GLOBAL: DK4HD 0x1442a9540
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "TownScene.h"
#include "TownInformationView.h"
#include "MpPort.h"
#include "MpPalace.h"
#include "MpInn.h"
#include "MpRemains.h"
#include "MpShipyard.h"
#include "ViewManager.h"
#include "Sound.h"
#include "Base/Config.h"
#include "Base/DisplayManager.h"

#define MAKE_CSIZE_PTR(w, h) reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(SIZE{ (w), (h) }))
#define ZERO_CPOINT reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 }))
#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))

enum EPerson { PERSON_MIN = 0 };
enum ERequestKind { REQUEST_KIND_LETTER = 0 };
enum ERequestPerson { REQUESTPERSON_MIN = 0 };

// Local enum for MapPoint iteration (emits operator++ at 0x140270340)
enum EMapPointKind {
    MAPPOINTKIND_MIN   = 0,
    MAPPOINTKIND_COUNT = 12,
};

// Local flag & byte-getter helpers matching original template instantiations
struct STownSceneDwordFlag {
    uint32_t m_dwFlags;

    static uint32_t BitMask(int nBit); // 0x14026f100
    int Get(int nBit) const;           // 0x14026dd70
    void Set(int nBit, int bFlag);     // 0x14026f3d0
};

struct STownSceneByteVal8 {
    uint8_t m_byVal;

    int GetA() const; // 0x14026f1d0
    int GetB() const; // 0x14026f1f0
    int GetC() const; // 0x14026f210
    int GetD() const; // 0x14026f460
    int GetE() const; // 0x14026f480
};

// Minimal local declarations for facility classes
class CPlazaView {
public:
    CPlazaView();                       // 0x140163740
    virtual ~CPlazaView();              // 0x140163d50
    void Enter(CTownScene* pTownScene); // 0x14016b1c0

    uint8_t m_pad[0x140];
};
static_assert(sizeof(CPlazaView) == 0x148, "CPlazaView size must be 0x148");

class CTrade {
public:
    CTrade();                           // 0x140274740
    virtual ~CTrade();                  // 0x140274780
    void Enter(CTownScene* pTownScene); // 0x140276500
    int HasGoldRoadEvent() const;       // 0x14026dc60

    uint8_t m_pad[0x324];
    int m_bGoldRoadStarted;               // +0x32C
};
static_assert(sizeof(CTrade) == 0x330, "CTrade size must be 0x330");

class CBar {
public:
    CBar();                             // 0x14014cc80
    virtual ~CBar();                    // 0x14014ccd0
    void Enter(CTownScene* pTownScene); // 0x140152a20

    uint8_t m_pad[0x18];
};
static_assert(sizeof(CBar) == 0x20, "CBar size must be 0x20");

class CGuild {
public:
    CGuild();                           // 0x1401561f0
    virtual ~CGuild();                  // 0x140156230
    void Enter(CTownScene* pTownScene); // 0x14015a430

    uint8_t m_pad[0x18];
};
static_assert(sizeof(CGuild) == 0x20, "CGuild size must be 0x20");

// External game classes (canonical interfaces)
class CDk4Game {
public:
    int GetCurrentFacility() const; // 0x1400a7e40
    BOOL IsPkScenario() const;      // 0x140112440
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
class COldMapManager {
public:
    void EventGetOldMap(); // 0x14017c150
};

class CEventData {
public:
    BOOL GetEventFlag(int nFlag) const; // 0x14009bbd0 (DeckPersonnel.cpp)
};

class CEventSeeker {
public:
    void SetEventFlag(int nFlagId, BOOL bOn); // 0x1400e7b70
};

class CTradingItem : public CSaveObject {
public:
    int GetGoldRoadState() const;           // 0x14011bcd0
    int GetBuyTown() const;                 // 0x14022cbb0
    int GetSellTown() const;                // 0x14022d1d0
    uint32_t GetGoldRoadReward() const;     // 0x14022d190
    void SetGoldRoadState(int nState);      // 0x140274330

    uint8_t m_pad08[0x10];
    int m_nGoldRoadState;                   // +0x18
};

class CWorldBasePad {
public:
    uint8_t m_pad00[0x184E8];
};

class CTradingItemElement {
public:
    CTradingItem* Get(int nId);                  // 0x1400bc550
    const char* GetDiscoveringGoldRoadName();    // 0x140290280
    void PromotePendingGoldRoads();              // 0x1402910e0
};

class CWorld : public CWorldBasePad, public CTradingItemElement {
};

class CWorldData {
public:
    ESeaArea GetCurSeaArea() const; // 0x14011c100
};

class CRequest : public CSaveObject {
public:
    ERequestKind GetKind() const; // 0x140135170
    ETown GetTownID() const; // 0x1401520c0
    int GetSubID() const;    // 0x140151c40
};

class CPlayerPerson {
public:
    BOOL IsTreasureMapFlag() const;     // 0x140135320
    void SetTreasureMapFlag(int bFlag); // 0x140153f90
    int HasAdmanFlag() const;           // 0x14016a260
    void SetAdmanFlag(BOOL bOn);        // 0x14016b860
};

class CPerson : public CSaveObject {
public:
    EPerson GetID() const;          // 0x1401c9010
};

class CFleet {
public:
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
};

class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};


class CShipElement {
public:
    BOOL ReleaseCapturedShipsToTown(int eTown); // 0x140231070
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};

struct SRequestPerson;
struct SExtraSpeaker;

// External globals
extern CDk4Game g_Dk4Game;                   // 0x1442988f0
extern CConfig g_Config;                     // 0x144296780
extern CDisplayManager g_DisplayManager;     // 0x1442967d0
extern CViewManager g_ViewManager;           // 0x1442a9650
extern CSound g_Sound;                       // 0x14429f990
extern COldMapManager g_OldMap;              // 0x14429cc10
extern CEvent g_Event;                       // 0x144297880
extern CWorld g_World;                       // 0x1442a9f80
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0
extern const int g_anFashionTalkTable[10];    // 0x14055e8b0

// External helper functions
extern int AdvanceWorld();                                                              // 0x1402a77b0
extern CRequest* GetRequest(int nId);                                                   // 0x1400bc3c0
extern CPerson* GetPlayerPersonLocal();                                                 // 0x14009bde0
extern CPerson* GetPerson(int nPersonId);                                               // 0x14002fdc0
extern const SRequestPerson* GetRequestPerson(ERequestPerson ePerson);                  // 0x1401f34b0
extern void ShowExtraMessageId(const SExtraSpeaker* pSpeaker, int nMsgId, ...);         // 0x1401478b0
extern void ShowNarrationMessageId(int nMsgId, ...);                                    // 0x1401472a0
extern void ShowPostMessageTable(int nPost, const int* panMsgTable, ...);               // 0x140147a10
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);                     // 0x140147810
extern void ShowPersonMessage(CPerson* pPerson, const char* pszFmt, ...);               // 0x140147620
extern CTown* GetTownByID(int eTown);                                                   // 0x1400a8330
extern CShipElement* GetShipElement();                                                  // 0x1402a8a80
extern CFleetElement* GetFleetElement();                                                // 0x1402a7c30
extern CWorldData* GetWorldData();                                                      // 0x1402a8d50
extern CAdman* GetAdman();                                                    // 0x1400bba20
extern void ShowRouteMap();                                                             // 0x1401fb660
extern void ExecDeckPersonnel();                                                        // 0x140096640
extern void ShowInfoMenu();                                                             // 0x14011aaa0
extern BOOL DivideCrew(int nExtraCrew, int nPriority);                                  // 0x1400b9470
extern void ShowSystemMenu(int nUnk);                                                   // 0x14011a7a0
extern int GetTownBgm(ETown eTown);                                                     // 0x14011c3f0
extern const char* GetMapPointName(int eMapPoint);                                      // 0x1401417e0
extern char* LongToString(int32_t nValue);                                              // 0x140246370
extern CBalloon* GetBalloon();                                                          // 0x14002f9a0
extern void WaitTrigger();                                                              // 0x14029ffb0
extern void WaitInputRelease();                                                         // 0x14029ff20
extern SIZE MakeSize(int cx, int cy);                                                   // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);                                     // 0x140036210
extern RECT ScaleRect(RECT rc, BOOL bScale);                                            // 0x14002f050
extern POINT ScalePoint(POINT pt, BOOL bScale);                                         // 0x14002efa0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);  // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0

#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())
#define DK4GAME_CUR_FACILITY() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())

// Local constants
static const SIZE c_sizeInfoWindow = { 708, 936 }; // 0x1405a2820
static const POINT c_ptZero1 = { 0, 0 };           // 0x1405a2828
static const POINT c_ptZero2 = { 0, 0 };           // 0x1405a3fc0
static const int c_anButtonIconIdx[5] = { 0, 3, 6, 9, 12 }; // 0x1405a4978
static int s_anFuncKeyId[5] = { 12, 13, 14, 15, 16 };       // 0x140689e90

// Forward declarations of internal static helpers
static void CheckSpecialRequestArrival();          // 0x14026bb30
static CFleet* GetPlayerFleetPtr();                // 0x14026dd30
static int GetTownBgIndex(ETown eTown, int nMapPoint); // 0x14026ddd0
static int GetTownBaseBgIndex(ETown eTown);        // 0x14026de60
static BOOL IsTownDeveloped(ETown eTown);          // 0x14026ee30
static BOOL HasTownFashion(ETown eTown);           // 0x14026ef10
static EMapPointKind& operator++(EMapPointKind& e); // 0x140270340

// ============================================================================
// CTownScene & Free Helpers (0x14026b750..0x14026f48f)
// ============================================================================

// FUNCTION: DK4HD 0x14026b750
CTownScene::CTownScene() {
    m_pView = NULL;
    m_pBgSprite = NULL;
    m_pSprite18 = NULL;
    m_pInfoBgSprite = NULL;
    m_pInfoSprite = NULL;
    m_pBottomBarSprite = NULL;
    m_pStatusBarSprite = NULL;
    m_pGoldRoadSprite = NULL;
    m_nCurMapPoint = TOWN_MAPPOINT_PORT;
}

// FUNCTION: DK4HD 0x14026b840
CTownScene::~CTownScene() {
}

// FUNCTION: DK4HD 0x14026b900
void CTownScene::PassDays(int nDays) {
    for (int i = 0; i < nDays; ++i) {
        for (int j = 0; j < 0x30; ++j) {
            AdvanceWorld();
        }
        RefreshView();
        g_DisplayManager.Update();
    }
    RefreshView();
    g_DisplayManager.Update();
}

// FUNCTION: DK4HD 0x14026b9c0
void CTownScene::ChangeBackground(int nMapPoint) {
    RECT rcSrc = MakeRectWH(0, 0, 1920, 1080);
    LoadBackground(nMapPoint, &g_rcTownBg, &rcSrc);
    m_pBgSprite->Invalidate();
}

// FUNCTION: DK4HD 0x14026bb30
static void CheckSpecialRequestArrival() {
    CRequest* pReq = GetRequest(0x45);
    if (pReq->IsValid() &&
        reinterpret_cast<const CRequest*>(pReq)->GetKind() == 4 &&
        reinterpret_cast<const CRequest*>(pReq)->GetTownID() == GetCurrentTownID() &&
        !reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->IsTreasureMapFlag()) {
        reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapFlag(1);
        ShowExtraMessageId(reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)reinterpret_cast<const CRequest*>(pReq)->GetSubID())), 0xB48);
    }
}

// FUNCTION: DK4HD 0x14026bc10
void CTownScene::CloseView() {
    if (m_pView != NULL) {
        m_pView->Close();
    }
    if (m_pBottomBarSprite != NULL) {
        m_pBottomBarSprite->SetVisible(FALSE);
    }
}

// FUNCTION: DK4HD 0x14026bcb0
void CTownScene::CreateView() {
    m_nCurBgIndex = 0x3F;
    m_pView = new CTownSceneView();
    m_pView->Create(this);
    m_pView->Open();

    RECT rc = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);
    m_pBgSprite = new CSurfaceSprite();
    m_pBgSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
    m_pBgSprite->Attach(rc, 0, NULL);
    ChangeBackground(m_nCurMapPoint);

    RECT rcSrc = ScaleRect(MakeRectSize(AS_PT(static_cast<const SIZE&>(MakeSize(0x4B4, 0x5D))), AS_PT(c_sizeInfoWindow)), TRUE);
    m_pInfoBgSprite = new CSurfaceSprite();
    m_pInfoBgSprite->LoadFromFile("TownGrp.DK4", 0, 0, 0);
    m_pInfoBgSprite->Attach(rcSrc, 0x13, NULL);

    m_pInfoSprite = new CSurfaceSprite();
    m_pInfoSprite->Create(reinterpret_cast<const CSize*>(&c_sizeInfoWindow));
    m_pInfoSprite->Attach(ScaleRect(MakeRectSize(AS_PT(static_cast<const SIZE&>(MakeSize(0x4B4, 0x5D))), AS_PT(c_sizeInfoWindow)), TRUE), 0x14, NULL);
    CSurface_FillRectColor(m_pInfoSprite, NULL, 0x00FF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pInfoSprite, &c_ptZero1, -1);

    m_pBottomBarSprite = new CSurfaceSprite();
    m_pBottomBarSprite->LoadFromFile("TownGrp.DK4", 1, 0, 0);
    m_pBottomBarSprite->Attach(ScaleRect(MakeRectWH(0x55, 0x3C4, 0x428, 0x70), TRUE), 0x15, NULL);

    RefreshView();
}

// FUNCTION: DK4HD 0x14026c5c0
void CTownScene::DestroyView() {
    if (m_pBgSprite != NULL) {
        m_pBgSprite->Release();
        m_pBgSprite->Detach();
        delete m_pBgSprite;
        m_pBgSprite = NULL;
    }
    if (m_pSprite18 != NULL) {
        m_pSprite18->Release();
        m_pSprite18->Detach();
        delete m_pSprite18;
        m_pSprite18 = NULL;
    }
    if (m_pInfoBgSprite != NULL) {
        m_pInfoBgSprite->Release();
        m_pInfoBgSprite->Detach();
        delete m_pInfoBgSprite;
        m_pInfoBgSprite = NULL;
    }
    if (m_pInfoSprite != NULL) {
        m_pInfoSprite->Release();
        m_pInfoSprite->Detach();
        delete m_pInfoSprite;
        m_pInfoSprite = NULL;
    }
    if (m_pBottomBarSprite != NULL) {
        m_pBottomBarSprite->Release();
        m_pBottomBarSprite->Detach();
        delete m_pBottomBarSprite;
        m_pBottomBarSprite = NULL;
    }
    if (m_pView != NULL) {
        m_pView->Close();
        m_pView->Release();
        delete m_pView;
        m_pView = NULL;
    }
    if (m_pStatusBarSprite != NULL) {
        m_pStatusBarSprite->Release();
        m_pStatusBarSprite->Detach();
        delete m_pStatusBarSprite;
        m_pStatusBarSprite = NULL;
    }
    if (m_pGoldRoadSprite != NULL) {
        m_pGoldRoadSprite->DestroySprites();
        m_pGoldRoadSprite->DetachAndClear();
        delete m_pGoldRoadSprite;
        m_pGoldRoadSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x14026cdb0
void CTownScene::UpdateHomeTownView() {
    DrawTownBaseMarkers(GetCurrentTown(), m_pInfoSprite, 4);
    m_pInfoSprite->Invalidate();
}

// FUNCTION: DK4HD 0x14026ce60
void CTownScene::UpdateView() {
    if (m_pStatusBarSprite != NULL) {
        m_pStatusBarSprite->Release();
        m_pStatusBarSprite->Detach();
        delete m_pStatusBarSprite;
        m_pStatusBarSprite = NULL;
    }
    m_pStatusBarSprite = new CSurfaceSprite();
    DrawTownStatusBar(m_pStatusBarSprite, GetCurrentTownID(), 0, 1, TRUE);
}

// FUNCTION: DK4HD 0x14026d030
void CTownScene::RefreshView() {
    BOOL bDrawFleet = FALSE;
    int eMapPoint = DK4GAME_CUR_FACILITY();
    switch (eMapPoint) {
    case TOWN_MAPPOINT_PORT:
    case TOWN_MAPPOINT_INN:
        bDrawFleet = TRUE;
        break;
    }
    CSurface_FillRectColor(m_pInfoSprite, NULL, 0x00FF00FF);
    DrawTownInformation(m_pInfoSprite, GetCurrentTownID(), FALSE, bDrawFleet);
    UpdateHomeTownView();
    UpdateView();
}

// FUNCTION: DK4HD 0x14026d100
void CTownScene::LoadBackground(int nMapPoint, const RECT* pDstRect, const RECT* pSrcRect) {
    int nIdx = GetTownBgIndex(GetCurrentTownID(), nMapPoint);
    if (m_nCurBgIndex != nIdx) {
        m_nCurBgIndex = nIdx;
    }
    m_pBgSprite->LoadG1TEx("TownGrp.DK4", nIdx, pDstRect, pSrcRect, 0, 0);
}

// FUNCTION: DK4HD 0x14026d1c0
void CTownScene::OnEnter(int bSame, int bArg) {
    ETown eTown = GetCurrentTownID();
    if (!bArg) {
        RestoreBgm();
    }
    CreateView();
    if (bSame || OnSceneStart()) {
        RestoreBgm();
        CheckSpecialRequestArrival();

        if (g_Dk4Game.IsPkScenario() &&
            GetCurrentTown()->IsFacilityOpen(2) &&
            GetShipElement()->ReleaseCapturedShipsToTown(eTown)) {
            ShowNarrationMessageId(0x145);
        }

        if (HasTownFashion(eTown) && GetCurrentTown()->IsFacilityOpen(0)) {
            ShowPostMessageTable(1, g_anFashionTalkTable);
        }

        if (reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->HasAdmanFlag() &&
            (ETown)GetAdman()->GetTown() != (ETown)GetPlayerFleetPtr()->GetTownID()) {
            ShowPersonMessageId(GetPerson(0x59), 0x32E);
            reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetAdmanFlag(0);
            GetAdman()->SetTown((ETown)GetPlayerFleetPtr()->GetTownID());
            GetAdman()->Apply(1);
        }

        g_OldMap.EventGetOldMap();

        int bItemPosInformation = 0;
        while (DK4GAME_IS_PLAYING()) {
            RefreshView();
            if (HasPendingGoldRoad() == 1) {
                ShowGoldRoad();
            }
            if (DK4GAME_CUR_FACILITY() == SCENEMAPPOINT_STREET) {
                int nSelected = SelectMapPoint();
                CloseView();
                if (nSelected == SCENEMAPPOINT_STREET) {
                    switch (m_pView->GetModalResult()) {
                    case 12:
                        ShowRouteMap();
                        if (!DK4GAME_IS_PLAYING()) {
                            DestroyView();
                            return;
                        }
                        break;
                    case 13:
                        ExecDeckPersonnel();
                        break;
                    case 14:
                        ShowInfoMenu();
                        break;
                    case 15:
                        DivideCrew(0, 0x191);
                        break;
                    case 16:
                        ShowSystemMenu(0);
                        if (!DK4GAME_IS_PLAYING()) {
                            DestroyView();
                            return;
                        }
                        break;
                    }
                } else {
                    m_nCurMapPoint = nSelected;
                    ChangeBackground(m_nCurMapPoint);
                    EnterMapPoint((ESceneMapPoint)m_nCurMapPoint);
                }
                OpenView();
            } else {
                CloseView();
                int nPortResult;
                int nMapPoint = DK4GAME_CUR_FACILITY();
                switch (nMapPoint) {
                case TOWN_MAPPOINT_PLAZA:
                    {
                        CPlazaView cPlazaView;
                        cPlazaView.Enter(this);
                        break;
                    }
                case TOWN_MAPPOINT_TRADE:
                    {
                        CTrade cTrade;
                        cTrade.Enter(this);
                        if (cTrade.HasGoldRoadEvent()) {
                            if (reinterpret_cast<const CEventData*>(reinterpret_cast<const uint8_t*>(&g_Event) + 8)->GetEventFlag(0x2D)) {
                                m_bFirstGoldRoad = FALSE;
                            } else {
                                reinterpret_cast<CEventSeeker*>(reinterpret_cast<uint8_t*>(&g_Event) + 8)->SetEventFlag(0x2D, TRUE);
                                m_bFirstGoldRoad = TRUE;
                            }
                        }
                        break;
                    }
                case TOWN_MAPPOINT_PORT:
                    {
                        CPort cPort;
                        nPortResult = (int)cPort.Enter(this);
                        if (nPortResult < 2) {
                            int bChanged = 0;
                            if (nPortResult == 0) {
                                bChanged = ChangeScene(OCEANMODE_NORMAL);
                            } else {
                                bChanged = ChangeScene((ESceneSeaArea)GetWorldData()->GetCurSeaArea());
                            }
                            if (bChanged) {
                                DestroyView();
                                return;
                            }
                        }
                        break;
                    }
                case TOWN_MAPPOINT_BAR:
                    {
                        CBar cBar;
                        cBar.Enter(this);
                        break;
                    }
                case TOWN_MAPPOINT_PALACE:
                case TOWN_MAPPOINT_PALACE2:
                    {
                        CPalace cPalace;
                        cPalace.Enter(this);
                        break;
                    }
                case TOWN_MAPPOINT_INN:
                    {
                        CInn cInn;
                        cInn.Enter(this, &bItemPosInformation);
                        break;
                    }
                case TOWN_MAPPOINT_GUILD:
                    {
                        CGuild cGuild;
                        cGuild.Enter(this);
                        break;
                    }
                case TOWN_MAPPOINT_REMAINS0:
                case TOWN_MAPPOINT_REMAINS1:
                case TOWN_MAPPOINT_REMAINS2:
                    {
                        CMpRemains cRemains;
                        cRemains.Enter(this, nMapPoint);
                        break;
                    }
                case TOWN_MAPPOINT_SHIPYARD:
                    {
                        CShipyard cShipyard;
                        cShipyard.Enter(this);
                        break;
                    }
                }
                EnterMapPoint(SCENEMAPPOINT_STREET);
                RestoreBgm();
                OpenView();
            }
        }
    }
    DestroyView();
}

// FUNCTION: DK4HD 0x14026dbc0
void LoadTownBackground(CSurfaceBase* pSurface, ETown eTown, int nMapPoint,
                        const RECT* pDstRect, const RECT* pSrcRect) {
    int nIdx = GetTownBgIndex(eTown, nMapPoint);
    pSurface->LoadG1TEx("TownGrp.DK4", nIdx, pDstRect, pSrcRect, 0, 0);
}

// FUNCTION: DK4HD 0x14026dc60
int CTrade::HasGoldRoadEvent() const {
    return m_bGoldRoadStarted;
}

// FUNCTION: DK4HD 0x14026dc80
CTown* GetCurrentTown() {
    ETown eTown = (ETown)GetPlayerFleetPtr()->GetTownID();
    if (eTown >= TOWN_MIN && eTown < NUM_TOWN) {
        return GetTownByID(eTown);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14026dce0
ETown GetCurrentTownID() {
    CTown* pTown = GetCurrentTown();
    if (pTown != NULL) {
        return pTown->GetID();
    }
    return INVALID_TOWN;
}

// FUNCTION: DK4HD 0x14026dd30
static CFleet* GetPlayerFleetPtr() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x14026dd70
int STownSceneDwordFlag::Get(int nBit) const {
    return m_dwFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14026ddc0
int CTownScene::GetSceneType() const {
    return 2;
}

// FUNCTION: DK4HD 0x14026ddd0
static int GetTownBgIndex(ETown eTown, int nMapPoint) {
    int nBase = GetTownBaseBgIndex(eTown);
    switch (nMapPoint) {
    case 1:
    case 2:
    case 3:
        return nBase;
    default:
        if (!GetTownByID(eTown)->IsCapital()) {
            return nBase;
        }
        return nBase + 1;
    }
}

// FUNCTION: DK4HD 0x14026de60
static int GetTownBaseBgIndex(ETown eTown) {
    switch (eTown) {
    case 0:
        return 3;
    case 2:
        return 5;
    case 5:
        return 7;
    case 7:
        return 9;
    case 11:
        return 0x0B;
    case 13:
        return 0x0D;
    case 15:
        return 0x0F;
    case 19:
        return 0x11;
    case 22:
        return 0x13;
    case 25:
        return 0x15;
    case 29:
        return 0x17;
    case 34:
        return 0x19;
    case 38:
        return 0x1B;
    case 42:
        return 0x1D;
    case 47:
        return 0x1F;
    case 50:
        return 0x21;
    case 54:
        return 0x23;
    case 57:
        return 0x25;
    case 59:
        return 0x27;
    case 61:
        return 0x29;
    case 65:
        return 0x2B;
    case 86:
    case 96:
        if (IsTownDeveloped(eTown)) {
            return 0x35;
        }
        return 0x34;
    case 87:
    case 92:
        if (IsTownDeveloped(eTown)) {
            return 0x37;
        }
        return 0x36;
    case 88:
    case 90:
        if (IsTownDeveloped(eTown)) {
            return 0x39;
        }
        return 0x38;
    case 89:
    case 94:
        if (IsTownDeveloped(eTown)) {
            return 0x3B;
        }
        return 0x3A;
    case 95:
        return 0x32;
    }

    int nCulture = GetTownByID(eTown)->GetCultureID();
    switch (nCulture) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return 0x2D;
    case 8:
    case 9:
    case 12:
        return 0x2F;
    case 10:
    case 11:
        return 0x2E;
    case 13:
    case 14:
    case 15:
        return 0x30;
    case 16:
        return 0x31;
    case 17:
        break;
    case 18:
        return 0x32;
    case 19:
    case 20:
        return 0x33;
    }
    return 0x2D;
}

// FUNCTION: DK4HD 0x14026e280
int CTownScene::HasPendingGoldRoad() {
    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = g_World.Get(i);
        if (pItem->GetGoldRoadState() == 1) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14026e320
void CTownScene::TalkGoldRoad() {
    const char* pszItemName = g_World.GetDiscoveringGoldRoadName();
    CPerson* pHero = GetPlayerPersonLocal();
    if (m_bFirstGoldRoad) {
        switch (pHero->GetID()) {
        case 0:
            ShowPersonMessage(GetPerson(0x08), "\x8d\xa1\x89\xf1\x82\xcc%s\x82\xcd\x96\xd7\x82\xa9\x82\xc1\x82\xbd\x82\xc8\x81""B\n\x82\xb1\x82\xa2\x82\xc2\x82\xcd\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc9\x82\xc8\x82\xe9\x82\xf1\x82\xb6\x82\xe1\x82\xc8\x82\xa2\x82\xa9\x81H", pszItemName);
            ShowPersonMessage(pHero, "\x89\xa9\x8b\xe0\x8dq\x98H\x81H");
            ShowPersonMessage(GetPerson(0x08), "\x83M\x83\x8b\x83h\x82\xb6\x82\xe1\x81""A\n\x96\xd7\x82\xa9\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcc\x8f\xee\x95\xf1\x82\xf0\x8fW\x82\xdf\x82\xc4\x82\xe9\x82\xf1\x82\xbe\x81""B");
            ShowPersonMessage(GetPerson(0x08), "\x93\xc1\x82\xc9\x91\xe5\x82\xab\x82\xc8\x8e\xfb\x89v\x82\xcc\x8fo\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcd\n\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x8c\xc4\x82\xce\x82\xea\x82\xc4\x81""A\x8f\xee\x95\xf1\x82\xcc\x92\xf1\x8b\x9f\x8e\xd2\x82\xc9\n\x82\xa9\x82\xc8\x82\xe8\x82\xcc\x95\xf1\x8fV\x82\xf0\x8ex\x95\xa5\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x82\xe7\x82\xb5\x82\xa2\x82\xba\x81""B");
            ShowPersonMessage(pHero, "\x82\xbb\x82\xa4\x82\xc8\x82\xf1\x82\xbe\x81""B");
            ShowPersonMessage(GetPerson(0x08), "\x89\xb4\x92""B\x82\xe0\x81""A\x82\xb3\x82\xc1\x82\xbb\x82\xad\x82\xb1\x82\xcc\x8f\xee\x95\xf1\x82\xf0\x8b\xb3\x82\xa6\x82\xc9\n\x8ds\x82\xb1\x82\xa4\x82\xba\x81I");
            ShowPersonMessage(pHero, "\x82\xbb\x82\xa4\x82\xbe\x82\xcb\x81""B\n\x8d`\x82\xc9\x92\x85\x82\xa2\x82\xbd\x82\xe7\x83M\x83\x8b\x83h\x82\xc9\x8ds\x82\xa9\x82\xc8\x82\xa2\x82\xc6\x82\xcb\x81""B");
            break;
        case 1:
            ShowPersonMessage(pHero, "\x82\xd3\x82\xde\x81""B\x82\xb1\x82\xcc%s\n\x82\xc8\x82\xa9\x82\xc8\x82\xa9\x82\xcc\x97\x98\x89v\x82\xf0\x8f\xe3\x82\xb0\x82\xbd\x82\xc8\x81""B", pszItemName);
            ShowPersonMessage(GetPerson(0x13), "\x82\xb1\x82\xea\x82\xcd\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x8c\xc4\x82\xf1\x82\xc5\n\x8d\xb7\x82\xb5\x82\xc2\x82\xa9\x82\xa6\x82\xa0\x82\xe8\x82\xdc\x82\xb7\x82\xdc\x82\xa2\x81""B");
            ShowPersonMessage(pHero, "\x89\xa9\x8b\xe0\x8dq\x98H\x81H\n\x82\xbb\x82\xea\x82\xcd\x82\xc7\x82\xcc\x82\xe6\x82\xa4\x82\xc8\x82\xe0\x82\xcc\x82\xc8\x82\xcc\x82\xbe\x81H");
            ShowPersonMessage(GetPerson(0x13), "\x83M\x83\x8b\x83h\x82\xc5\x82\xcd\x81""A\x8e\xfb\x89v\x82\xcc\x8f\xe3\x82\xaa\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcc\x8f\xee\x95\xf1\x82\xf0\n\x8b\x81\x82\xdf\x82\xc4\x82\xa8\x82\xe8\x82\xdc\x82\xb5\x82\xc4\x81""A");
            ShowPersonMessage(GetPerson(0x13), "\x93\xc1\x82\xc9\x8e\xfb\x89v\x82\xcc\x8d\x82\x82\xa2\x8c\xf0\x88\xd5\x98H\x82\xf0\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x96\xbc\x82\xc3\x82\xaf\n\x8f\xee\x95\xf1\x92\xf1\x8b\x9f\x8e\xd2\x82\xc9\x95\xf1\x8fV\x82\xf0\x8fo\x82\xb5\x82\xc4\x82\xa8\x82\xe8\x82\xdc\x82\xb7\x81""B");
            ShowPersonMessage(GetPerson(0x13), "\x82\xb1\x82\xcc\x8c\xf0\x88\xd5\x98H\x82\xf0\x83M\x83\x8b\x83h\x82\xc9\x95\xf1\x8d\x90\x82\xb7\x82\xea\x82\xce\x81""A\n\x95\xf1\x8f\xa7\x8b\xe0\x82\xf0\x93\xbe\x82\xe7\x82\xea\x82\xe9\x82\xb1\x82\xc6\x82\xc5\x82\xb5\x82\xe5\x82\xa4\x81""B");
            ShowPersonMessage(pHero, "\x82\xbb\x82\xa4\x82\xa9\n\x82\xc5\x82\xcd\x83M\x83\x8b\x83h\x82\xc9\x95\xf1\x8d\x90\x82\xb7\x82\xe9\x82\xc6\x82\xb5\x82\xe6\x82\xa4\x81""B");
            break;
        case 2:
            ShowPersonMessage(GetPerson(0x17), "%s\x82\xa9\n\x82\xb1\x82\xa2\x82\xc2\x82\xcd\x81""A\x82\xda\x82\xeb\x96\xd7\x82\xaf\x82\xbe\x81I", pszItemName);
            ShowPersonMessage(pHero, "\x82\xd3\x82\xd3\x81[\x82\xf1\x81""A\x82\xb1\x82\xea\x82\xcd\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc9\x82\xc8\x82\xe9\x82\xed\x82\xcb");
            ShowPersonMessage(GetPerson(0x17), "\x82\xcd\x81H");
            ShowPersonMessage(pHero, "\x82\xb1\x82\xcc\x8c\xf0\x88\xd5\x98H\x82\xc1\x82\xc4\x81""A\n\x82\xa9\x82\xc8\x82\xe8\x82\xa8\x82\xa2\x82\xb5\x82\xa2\x82\xb6\x82\xe1\x82\xc8\x82\xa2\x81H");
            ShowPersonMessage(pHero, "\x83M\x83\x8b\x83h\x82\xb6\x82\xe1\x81""A\n\x82\xb1\x82\xa4\x82\xa2\x82\xa4\x8f\xee\x95\xf1\x82\xf0\x97~\x82\xb5\x82\xaa\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x82\xcc\x82\xe6\x81""B");
            ShowPersonMessage(pHero, "\x93\xc1\x82\xc9\x96\xd7\x82\xa9\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcc\x82\xb1\x82\xc6\x82\xf0\x81""A\n\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc1\x82\xc4\x82\xa2\x82\xc1\x82\xc4\x81""A\n\x95\xf1\x8d\x90\x82\xb5\x82\xbd\x90l\x82\xc9\x82\xcd\x95\xf1\x8f\xa7\x8b\xe0\x82\xf0\x82\xad\x82\xea\x82\xe9\x82\xc1\x82\xc4\x82\xed\x82\xaf\x81""B");
            ShowPersonMessage(GetPerson(0x17), "\x82\xbb\x82\xe8\x82\xe1\x82\xa2\x82\xa2\x82\xe2\x81""B\n\x82\xc6\x82\xc1\x82\xc6\x82\xc6\x83M\x83\x8b\x83h\x82\xc9\x95\xf1\x8d\x90\x82\xb5\x82\xc4\x81""A\n\x8b\xe0\x82\xf0\x82\xa2\x82\xbd\x82\xbe\x82\xb1\x82\xa4\x82\xba\x81I\x81I");
            break;
        case 3:
            ShowPersonMessage(pHero, "%s\x81""A\n\x82\xc8\x82\xa9\x82\xc8\x82\xa9\x82\xcc\x82\xe0\x82\xcc\x82\xcb\x81""B", pszItemName);
            ShowPersonMessage(GetPerson(0x0D), "\x82\xb1\x82\xcc\x97\x98\x97\xa6\x81""c\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x82\xb5\x82\xc4\n\x94""F\x82\xdf\x82\xe7\x82\xea\x82\xe9\x82\xb6\x82\xe1\x82\xeb\x82\xa4");
            ShowPersonMessage(GetPerson(0x0D), "\x82\xb1\x82\xcc\x8dq\x98H\x82\xf0\x83M\x83\x8b\x83h\x82\xc9\x95\xf1\x8d\x90\x82\xb5\x82\xc4\x82\xdd\x82\xe6\x81""A\n\x95\xf1\x8f\xa7\x8b\xe0\x82\xaa\x8e\xe8\x82\xc9\x93\xfc\x82\xe9\x82\xbc\x81""B");
            ShowPersonMessage(pHero, "\x82\xbb\x82\xa4\x82\xcb\x81""B\n\x82\xb3\x82\xc1\x82\xbb\x82\xad\x83M\x83\x8b\x83h\x82\xc9\x8ds\x82\xab\x82\xdc\x82\xb5\x82\xe5\x82\xa4\x81""B");
            break;
        case 4:
            ShowPersonMessage(GetPerson(0x1F), "%s\x82\xcd\x82\xa2\x82\xa2\x92l\x82\xaa\x82\xc2\x82\xa2\x82\xbd\x82\xc8\x81""B\n\x82\xb1\x82\xea\x82\xcd\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc9\x82\xc8\x82\xe8\x82\xbb\x82\xa4\x82\xbe\x81""B", pszItemName);
            ShowPersonMessage(pHero, "\x89\xa9\x8b\xe0\x8dq\x98H\x81H\x81@\x82\xc8\x82\xf1\x82\xbe\x82\xbb\x82\xea\x82\xcd\x81H");
            ShowPersonMessage(GetPerson(0x1F), "\x83M\x83\x8b\x83h\x82\xaa\x94""F\x92\xe8\x82\xb5\x82\xbd\x81""A\n\x91\xe5\x82\xab\x82\xc8\x97\x98\x89v\x82\xf0\x90\xb6\x82\xdd\x8fo\x82\xb7\x8c\xf0\x88\xd5\x98H\x82\xcc\x82\xb1\x82\xc6\x82\xbe\x81""B");
            ShowPersonMessage(GetPerson(0x1F), "\x83M\x83\x8b\x83h\x82\xcd\x96\xd7\x82\xa9\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcc\x8f\xee\x95\xf1\x82\xf0\x8fW\x82\xdf\x82\xc4\x82\xa2\x82\xc4\x81""A\n\x89\xa9\x8b\xe0\x8dq\x98H\x82\xcc\x8f\xee\x95\xf1\x82\xf0\x92\xf1\x8b\x9f\x82\xb5\x82\xbd\x8e\xd2\x82\xc9\x82\xcd\x81""A\n\x94\x9c\x91\xe5\x82\xc8\x95\xf1\x8fV\x82\xf0\x8ex\x95\xa5\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x82\xe7\x82\xb5\x82\xa2\x81""B");
            ShowPersonMessage(pHero, "\x82\xc8\x82\xe9\x82\xd9\x82\xc7\x81""B\x8c\xf0\x88\xd5\x82\xe0\x89\x9c\x82\xaa\x90[\x82\xa2\x82\xc8\x81""B");
            ShowPersonMessage(GetPerson(0x1F), "\x82\xa0\x82\xa0\x81""A\x82\xbe\x82\xa9\x82\xe7\x82\xb1\x82\xbb\x8ay\x82\xb5\x82\xa2\x82\xc6\x82\xe0\x8c\xbe\x82\xa6\x82\xe9\x81""B\n\x82\xc7\x82\xa4\x82\xbe\x81""A\x82\xb1\x82\xcc\x8c\xf0\x88\xd5\x98H\x82\xcc\x8f\xee\x95\xf1\x82\xf0\n\x83M\x83\x8b\x83h\x82\xc9\x8e\x9d\x82\xbf\x8d\x9e\x82\xf1\x82\xc5\x82\xdd\x82\xc8\x82\xa2\x82\xa9\x81H");
            ShowPersonMessage(pHero, "\x82\xbb\x82\xa4\x82\xbe\x82\xc8\x81""A\x8d`\x82\xc9\x92\x85\x82\xa2\x82\xbd\x82\xe7\x83M\x83\x8b\x83h\x82\xc9\x8a\xf1\x82\xeb\x82\xa4\x81""B\n\x95\xf1\x8fV\x82\xaa\x8d\xa1\x82\xa9\x82\xe7\x8ay\x82\xb5\x82\xdd\x82\xbe\x82\xc8\x81""B");
            break;
        case 5:
            ShowPersonMessage(pHero, "\x82\xb5\x82\xa9\x82\xb5\x81""A%s\x82\xcd\x8d\x82\x92l\x82\xaa\x82\xc2\x82\xa2\x82\xbd\x82\xc8\x81""B\n\x82\xb1\x82\xea\x82\xd9\x82\xc7\x97\x98\x89v\x82\xaa\x8fo\x82\xe9\x82\xc6\x82\xcd\x97\\\x91z\x8aO\x82\xbe\x81""B", pszItemName);
            ShowPersonMessage(GetPerson(0x23), "\x8d\xb6\x97l\x82\xc5\x82\xb2\x82\xb4\x82\xa2\x82\xdc\x82\xb7\x82\xcb\x81""B\n\x82\xb1\x82\xea\x82\xcd\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x8c\xc4\x82\xf1\x82\xc5\x8d\xb7\x82\xb5\x8ex\x82\xa6\x82\xc8\x82\xa2\x82\xa9\x82\xc6\x81""B");
            ShowPersonMessage(pHero, "\x89\xa9\x8b\xe0\x8dq\x98H\x81H\n\x82\xbb\x82\xea\x82\xcd\x88\xea\x91\xcc\x82\xc8\x82\xf1\x82\xbe\x81""A\x83n\x83V\x83\x80\x81""B");
            ShowPersonMessage(GetPerson(0x23), "\x83M\x83\x8b\x83h\x82\xaa\x8e\xfb\x89v\x82\xcc\x8f\xe3\x82\xaa\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcc\x8f\xee\x95\xf1\x82\xf0\n\x8fW\x82\xdf\x82\xc4\x82\xa2\x82\xe9\x82\xb1\x82\xc6\x82\xcd\x81""A\x82\xb2\x91\xb6\x92m\x82\xc5\x82\xb5\x82\xe5\x82\xa4\x82\xa9\x81H");
            ShowPersonMessage(GetPerson(0x23), "\x82\xbb\x82\xcc\x92\x86\x82\xc5\x82\xe0\x93\xc1\x82\xc9\x8e\xfb\x89v\x82\xcc\x8d\x82\x82\xa2\x8c\xf0\x88\xd5\x98H\x82\xf0\n\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x96\xbc\x95t\x82\xaf\x81""A\x8f\xee\x95\xf1\x92\xf1\x8b\x9f\x8e\xd2\x82\xc9\n\x95\xf1\x8f\xa7\x8b\xe0\x82\xf0\x8fo\x82\xb5\x82\xc4\x82\xa2\x82\xe9\x82\xcc\x82\xc5\x82\xb2\x82\xb4\x82\xa2\x82\xdc\x82\xb7\x81""B");
            ShowPersonMessage(GetPerson(0x23), "\x82\xb1\x82\xcc\x8c\xf0\x88\xd5\x98H\x82\xe0\x93\x96\x82\xc4\x82\xcd\x82\xdc\x82\xe9\x82\xcc\x82\xc5\x82\xcd\x82\xc8\x82\xa2\x82\xa9\x82\xc6\x81""B");
            ShowPersonMessage(pHero, "\x82\xc8\x82\xe9\x82\xd9\x82\xc7\x82\xc8\x81""B\n\x82\xc8\x82\xe7\x82\xce\x81""A\x83M\x83\x8b\x83h\x82\xc9\x95\xf1\x8d\x90\x82\xb5\x82\xc4\x82\xa8\x82\xad\x82\xa9\x81""B");
            break;
        case 6:
            ShowPersonMessage(GetPerson(0x24), "\x82\xb1\x82\xcc%s\x82\xc1\x82\xc4\x82\xcc\x82\xcd\x82\xb7\x82\xb0\x82\xa6\x82\xe2\x81I\n\x82\xc7\x82\xf1\x82\xc7\x82\xf1\x96\xd7\x82\xa9\x82\xe9\x82\xbc\x81I", pszItemName);
            ShowPersonMessage(pHero, "\x82\xb1\x82\xea\x82\xcd\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc9\x82\xc8\x82\xe8\x82\xbb\x82\xa4\x82\xcb\x81""B");
            ShowPersonMessage(GetPerson(0x24), "\x82\xc8\x82\xf1\x82\xbe\x82\xbb\x82\xea\x81H");
            ShowPersonMessage(pHero, "\x90\x94\x82\xa0\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcc\x92\x86\x82\xc5\x81""A\n\x93\xc1\x82\xc9\x96\xd7\x82\xa9\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcc\x82\xb1\x82\xc6\x82\xf0\x82\xbb\x82\xa4\x8c\xc4\x82\xd4\x82\xcc\x82\xe6\x81""B");
            ShowPersonMessage(pHero, "\x83M\x83\x8b\x83h\x82\xaa\x97\x98\x89v\x82\xaa\x8fo\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xcc\x8f\xee\x95\xf1\x82\xf0\n\x8fW\x82\xdf\x82\xc4\x82\xa2\x82\xe9\x82\xcc\x82\xcd\x92m\x82\xc1\x82\xc4\x82\xe9\x82\xa9\x82\xb5\x82\xe7\x81H");
            ShowPersonMessage(GetPerson(0x24), "\x82\xc7\x82\xb1\x82\xa9\x82\xc5\x95\xb7\x82\xa2\x82\xbd\x8b""C\x82\xaa\x82\xb7\x82\xe9\x82\xc8\x81""B\n\x82\xbb\x82\xea\x82\xaa\x82\xc7\x82\xa4\x82\xa9\x82\xb5\x82\xbd\x82\xcc\x82\xa9\x81H");
            ShowPersonMessage(pHero, "\x8e\xc0\x82\xcd\x81""A\x89\xa9\x8b\xe0\x8dq\x98H\x82\xcc\x8f\xee\x95\xf1\x82\xcc\x92\xf1\x8b\x9f\x8e\xd2\x82\xc9\x82\xcd\x81""A\n\x83M\x83\x8b\x83h\x82\xaa\x94\x9c\x91\xe5\x82\xc8\x95\xf1\x8f\xa7\x8b\xe0\x82\xf0\n\x8fo\x82\xb5\x82\xc4\x82\xa2\x82\xe9\x82\xbb\x82\xa4\x82\xc8\x82\xcc\x81""B");
            ShowPersonMessage(pHero, "\x8d\xa1\x89\xf1\x8c\xa9\x82\xc2\x82\xaf\x82\xbd\x8c\xf0\x88\xd5\x98H\x82\xcd\x81""A\x97\x98\x89v\x97\xa6\x82\xaa\x8d\x82\x82\xa2\x82\xb5\x81""A\n\x82\xab\x82\xc1\x82\xc6\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x82\xb5\x82\xc4\x94""F\x82\xdf\x82\xe7\x82\xea\x82\xe9\x82\xed\x81""B");
            ShowPersonMessage(GetPerson(0x24), "\x96{\x93\x96\x82\xa9\x81I\x81H\n\x82\xbb\x82\xea\x82\xc8\x82\xe7\x81""A\x91\x81\x82\xad\x83M\x83\x8b\x83h\x82\xc9\x8ds\x82\xc1\x82\xc4\x81""A\n\x82\xbd\x82\xf1\x82\xdc\x82\xe8\x95\xf1\x8f\xa7\x8b\xe0\x82\xf0\x82\xe0\x82\xe7\x82\xa8\x82\xa4\x82\xba\x81I");
            break;
        }
    } else {
        switch (pHero->GetID()) {
        case 0:
            ShowPersonMessage(pHero, "\x8d\xa1\x89\xf1\x82\xcc%s\x82\xe0\n\x8c\x8b\x8d\\\x82\xc8\x8e\xfb\x89v\x82\xc9\x82\xc8\x82\xc1\x82\xbd\x82\xcb\x81""B\n\x82\xb1\x82\xea\x82\xe0\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc9\x82\xc8\x82\xe9\x82\xa9\x82\xc8\x81H", pszItemName);
            ShowPersonMessage(GetPerson(0x08), "\x82\xbb\x82\xa4\x82\xbe\x82\xc8\x81""B\x83M\x83\x8b\x83h\x82\xe0\x94""F\x82\xdf\x82\xc4\x82\xad\x82\xea\x82\xe9\x82\xc6\x8ev\x82\xa4\x82\xba\x81""B");
            ShowPersonMessage(pHero, "\x82\xb6\x82\xe1\x81""A\x83M\x83\x8b\x83h\x82\xcc\x82\xa0\x82\xe9\x8d`\x82\xc9\x8ds\x82\xc1\x82\xbd\x82\xe7\n\x95\xf1\x8d\x90\x82\xc9\x8ds\x82\xa9\x82\xc8\x82\xab\x82\xe1\x82\xcb\x81""B");
            break;
        case 1:
            ShowPersonMessage(pHero, "%s\x82\xe0\n\x82\xc8\x82\xa9\x82\xc8\x82\xa9\x82\xcc\x97\x98\x89v\x82\xc9\x82\xc8\x82\xc1\x82\xbd\x82\xc8\x81""B", pszItemName);
            ShowPersonMessage(GetPerson(0x13), "\x82\xcd\x82\xa2\x81""B\n\x82\xb1\x82\xcc\x8c\xf0\x88\xd5\x98H\x82\xe0\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x82\xb5\x82\xc4\n\x94""F\x82\xdf\x82\xe7\x82\xea\x82\xe9\x82\xb1\x82\xc6\x82\xc6\x8ev\x82\xed\x82\xea\x82\xdc\x82\xb7\x81""B");
            ShowPersonMessage(pHero, "\x82\xa4\x82\xde\x81""A\x83M\x83\x8b\x83h\x82\xc9\x95\xf1\x8d\x90\x82\xb9\x82\xcb\x82\xce\x82\xc8\x81""B");
            break;
        case 2:
            ShowPersonMessage(pHero, "\x8d\xa1\x89\xf1\x82\xcc%s\x82\xe0\n\x82\xa9\x82\xc8\x82\xe8\x82\xcc\x97\x98\x89v\x82\xc9\x82\xc8\x82\xc1\x82\xbd\x82\xed\x82\xcb\x81""B", pszItemName);
            ShowPersonMessage(GetPerson(0x17), "\x82\xb1\x82\xea\x82\xe0\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc9\x82\xc8\x82\xc1\x82\xbd\x82\xe8\x82\xb7\x82\xe9\x82\xcc\x82\xa9\x81H");
            ShowPersonMessage(pHero, "\x82\xbd\x82\xd4\x82\xf1\x82\xcb\x81""B\n\x82\xc8\x82\xf1\x82\xc4\x83\x89\x83""b\x83L\x81[\x82\xc8\x82\xcc\x82\xa9\x82\xb5\x82\xe7\x81""B");
            ShowPersonMessage(GetPerson(0x17), "\x82\xe6\x82\xc1\x82\xb5\x82\xe1\x81I\n\x91\x81\x82\xad\x83M\x83\x8b\x83h\x82\xc9\x95\xf1\x8d\x90\x82\xb5\x82\xe6\x82\xa4\x82\xba\x81I");
            break;
        case 3:
            ShowPersonMessage(GetPerson(0x0D), "\x8d\xa1\x89\xf1\x82\xcc%s\x81""A\n\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x82\xb5\x82\xc4\x94""F\x82\xdf\x82\xe7\x82\xea\x82\xe9\x82\xbe\x82\xaf\x82\xcc\n\x97\x98\x89v\x82\xaa\x8fo\x82\xbd\x82\xe6\x82\xa4\x82\xb6\x82\xe1\x81""B", pszItemName);
            ShowPersonMessage(pHero, "\x82\xbb\x82\xa4\x82\xcb\x81""B\n\x83M\x83\x8b\x83h\x82\xe0\x8f\xee\x95\xf1\x82\xf0\x97~\x82\xb5\x82\xaa\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x82\xe6\x82\xa4\x82\xbe\x82\xb5\n\x8b\xb3\x82\xa6\x82\xc4\x82\xa0\x82\xb0\x82\xdc\x82\xb5\x82\xe5\x82\xa4\x81""B");
            break;
        case 4:
            ShowPersonMessage(pHero, "%s\x82\xe0\x97\\\x91z\x88\xc8\x8f\xe3\x82\xc9\x97\x98\x89v\x82\xaa\x8fo\x82\xbd\x82\xc8\x81""B\n\x82\xb1\x82\xea\x82\xe0\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc9\x82\xc8\x82\xe9\x82\xbe\x82\xeb\x82\xa4\x82\xa9\x81H", pszItemName);
            ShowPersonMessage(GetPerson(0x1F), "\x82\xa0\x82\xa0\x81""A\x83M\x83\x8b\x83h\x82\xe0\x94""F\x82\xdf\x82\xe9\x82\xc6\x8ev\x82\xa4\x82\xbc\x81""B");
            ShowPersonMessage(pHero, "\x82\xe6\x82\xb5\x81""A\x82\xbb\x82\xa4\x82\xc6\x8c\x88\x82\xdc\x82\xea\x82\xce\x83M\x83\x8b\x83h\x82\xf0\x96\xda\x8ew\x82\xb7\x82\xa9\x81""B");
            break;
        case 5:
            ShowPersonMessage(pHero, "%s\x82\xe0\x82\xa2\x82\xa2\x8f\xa4\x94\x84\x82\xc9\x82\xc8\x82\xc1\x82\xbd\x82\xc8\x81""B\n\x96\xd7\x82\xaf\x82\xe0\x82\xa9\x82\xc8\x82\xe8\x82\xcc\x82\xe0\x82\xcc\x82\xbe\x81""B", pszItemName);
            ShowPersonMessage(GetPerson(0x23), "\x8d\xb6\x97l\x82\xc5\x82\xb2\x82\xb4\x82\xa2\x82\xdc\x82\xb7\x82\xcb\x81""B\n\x82\xb1\x82\xcc\x8c\xf0\x88\xd5\x98H\x82\xe0\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc6\x82\xb5\x82\xc4\n\x94""F\x82\xdf\x82\xe7\x82\xea\x82\xe9\x82\xcc\x82\xc5\x82\xcd\x82\xc8\x82\xa2\x82\xc5\x82\xb5\x82\xe5\x82\xa4\x82\xa9\x81H");
            ShowPersonMessage(pHero, "\x82\xbb\x82\xa4\x82\xbe\x82\xc8\x81""B\x82\xb3\x82\xc1\x82\xbb\x82\xad\x83M\x83\x8b\x83h\x82\xc9\x95\xf1\x8d\x90\x82\xb5\x82\xe6\x82\xa4\x81""B");
            break;
        case 6:
            ShowPersonMessage(pHero, "%s\x82\xe0\x81""A\x82\xa9\x82\xc8\x82\xe8\x97\x98\x89v\x82\xaa\x8fo\x82\xbd\x82\xed\x82\xcb\x81""B", pszItemName);
            ShowPersonMessage(GetPerson(0x24), "\x82\xb1\x82\xea\x82\xe0\x89\xa9\x8b\xe0\x8dq\x98H\x82\xc9\x82\xc8\x82\xe9\x82\xf1\x82\xb6\x82\xe1\x82\xcb\x82\xa6\x82\xa9\x81H");
            ShowPersonMessage(pHero, "\x82\xbb\x82\xa4\x82\xcb\x81""A\x8a\xd4\x88\xe1\x82\xa2\x82\xc8\x82\xa2\x82\xed\x81""B\n\x95\xf1\x8d\x90\x82\xb7\x82\xea\x82\xce\x81""A\x82\xab\x82\xc1\x82\xc6\x95\xf1\x8f\xa7\x8b\xe0\x82\xf0\x82\xe0\x82\xe7\x82\xa6\x82\xe9\x82\xed\x82\xe6\x81""B");
            ShowPersonMessage(GetPerson(0x24), "\x82\xbe\x82\xc8\x81I\n\x82\xb6\x82\xe1\x81""A\x91\x81\x82\xa2\x82\xc6\x82\xb1\x83M\x83\x8b\x83h\x82\xc9\x8ds\x82\xb1\x82\xa4\x82\xba\x81I");
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14026ec20
void CTownScene::ShowGoldRoad() {
    CloseView();
    TalkGoldRoad();

    m_pGoldRoadSprite = new CGoldRoadInfoSprite();
    m_pGoldRoadSprite->Create(0x65);

    while (m_pGoldRoadSprite->GetCurIndex() < m_pGoldRoadSprite->GetCount()) {
        if (m_pGoldRoadSprite->IsAnimFinished()) {
            m_pGoldRoadSprite->Next();
            WaitTrigger();
        } else {
            m_pGoldRoadSprite->UpdateAnim();
            g_DisplayManager.Update();
        }
    }

    if (m_pGoldRoadSprite != NULL) {
        m_pGoldRoadSprite->DestroySprites();
        m_pGoldRoadSprite->DetachAndClear();
        delete m_pGoldRoadSprite;
        m_pGoldRoadSprite = NULL;
    }

    g_World.PromotePendingGoldRoads();
    OpenView();
}

// FUNCTION: DK4HD 0x14026ee30
static BOOL IsTownDeveloped(ETown eTown) {
    if (GetTownByID(eTown)->GetDevelop(TOWNDEVELOP_DEVELOP) > 2500 &&
        GetTownByID(eTown)->GetDevelop(TOWNDEVELOP_ARMAMENT) > 2500) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14026eeb0
int CTownScene::CheckHostile() {
    if (GetCurrentTown()->IsHostile()) {
        ShowNarrationMessageId(0x8D);
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14026ef10
static BOOL HasTownFashion(ETown eTown) {
    if (eTown >= TOWN_MIN && eTown < NUM_TOWN) {
        CTown* pTown = GetTownByID(eTown);
        STownFashion* pF1 = pTown->GetFashion((ETownFashion)1);
        STownFashion* pF0 = pTown->GetFashion((ETownFashion)0);
        if (pF1->IsValid() || pF0->IsValid()) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14026efc0
void CTownScene::OpenView() {
    if (m_pView != NULL && !m_pView->IsActive()) {
        m_pView->Open();
    }
    if (m_pBottomBarSprite != NULL) {
        m_pBottomBarSprite->SetVisible(TRUE);
    }
}

// FUNCTION: DK4HD 0x14026f080
void CTownScene::RestoreBgm() {
    ETown eTown = (ETown)GetPlayerFleetPtr()->GetTownID();
    g_Sound.PlayBgm(GetTownBgm(eTown), 0, 1, 0.0f);
}

// FUNCTION: DK4HD 0x14026f100
uint32_t STownSceneDwordFlag::BitMask(int nBit) {
    return (uint32_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x14026f150
void CTownScene::ResetTownView() {
    if (m_pView != NULL) {
        m_pView->Close();
        if (!m_pView->IsActive()) {
            m_pView->Open();
        }
    }
}

// FUNCTION: DK4HD 0x14026f1d0
int STownSceneByteVal8::GetA() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14026f1f0
int STownSceneByteVal8::GetB() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14026f210
int STownSceneByteVal8::GetC() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14026f230
int CTownScene::SelectMapPoint() {
    m_pView->EndModal(-1, TRUE);
    m_pView->SetModal(TRUE);
    while (DK4GAME_IS_PLAYING() && m_pView->CView::IsModal()) {
        g_ViewManager.PumpMessage();
    }

    int nResult = (int)m_pView->GetModalResult();
    switch (nResult) {
    case 0:  return 0;
    case 1:  return 1;
    case 2:  return 2;
    case 3:  return 3;
    case 4:  return 4;
    case 6:  return 6;
    case 7:  return 7;
    case 8:  return 8;
    case 5:  return 5;
    case 9:  return 9;
    case 10: return 10;
    case 11: return 11;
    }
    return SCENEMAPPOINT_STREET;
}

// FUNCTION: DK4HD 0x14026f3d0
void STownSceneDwordFlag::Set(int nBit, int bFlag) {
    if (bFlag) {
        m_dwFlags |= BitMask(nBit);
    } else {
        m_dwFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x14026f460
int STownSceneByteVal8::GetD() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14026f480
int STownSceneByteVal8::GetE() const {
    return m_byVal;
}

// ============================================================================
// CGoldRoadInfoSprite, CMapPointView, CTownSceneView (0x14026f4a0..0x14027471d)
// ============================================================================

// FUNCTION: DK4HD 0x14026f4a0
CGoldRoadInfoSprite::CGoldRoadInfoSprite()
    : m_aFrames{
        { 0x00, 0x0C }, { 0x01, 0x04 }, { 0x02, 0x04 }, { 0x03, 0x04 }, { 0x04, 0x02 },
        { 0x05, 0x02 }, { 0x06, 0x02 }, { 0x07, 0x01 }, { 0x08, 0x0C }, { 0x09, 0x01 },
        { 0x0A, 0x0C }, { 0x0B, 0x03 }, { 0x0C, 0x14 }, { 0x0D, 0x03 }, { 0x0E, 0x03 },
        { 0x0F, 0x03 }, { 0x10, 0x14 }, { 0x11, 0x03 }, { 0x12, 0x03 }, { 0x13, 0x14 },
        { 0x14, 0x03 }, { 0x15, 0x03 }, { 0x16, 0x14 }, { 0x17, 0x04 }, { 0x18, 0x04 },
        { 0x19, 0x1E }, { 0x1A, 0x04 }, { 0x1B, 0x06 }, { 0x1C, 0x08 }, { 0x1D, 0x14 },
      },
      m_aSizes{
        { 0x4F0, 0x267 },
        { 0x2B2, 0x04E },
        { 0x3B4, 0x12A },
        { 0x074, 0x074 },
        { 0x070, 0x070 },
      },
      m_aRects{
        { 0x000, 0x0C8, 0x4F0, 0x32F },
        { 0x112, 0x0A9, 0x3C4, 0x0F7 },
        { 0x091, 0x18D, 0x445, 0x2B7 },
        { 0x0D7, 0x1E8, 0x14B, 0x25C },
        { 0x0D9, 0x1EA, 0x147, 0x258 },
      },
      m_aTextPos{
        { 0x0DE, 0x02E }, { 0x1CD, 0x02E },
        { 0x0DE, 0x068 }, { 0x1CD, 0x068 },
        { 0x0DE, 0x0A3 }, { 0x1CD, 0x0A3 },
        { 0x0DE, 0x0DC }, { 0x1CD, 0x0DC },
      } {
    m_pHeadSprite = NULL;
    m_pBackSprite = NULL;
    m_pFrameSprite = NULL;
    m_pIconSprite = NULL;
    m_pAnimSprite = NULL;
}

// FUNCTION: DK4HD 0x14026fce0
CMapPointView::CMapPointView() {
    m_eMapPoint = SCENEMAPPOINT_STREET;
    m_nIconIndex = 0;
}

// FUNCTION: DK4HD 0x14026ffb0
CTownSceneView::CTownSceneView() {
    for (EMapPointKind eMapPointKind = MAPPOINTKIND_MIN; eMapPointKind < MAPPOINTKIND_COUNT; ++eMapPointKind) {
        m_apMapPoints[eMapPointKind] = NULL;
    }
    for (int i = 0; i < 5; ++i) {
        m_apButtons[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x1402700c0
CGoldRoadInfoSprite::~CGoldRoadInfoSprite() {
    DestroySprites();
}

// FUNCTION: DK4HD 0x140270130
CMapPointView::~CMapPointView() {
}

// FUNCTION: DK4HD 0x1402702e0
CTownSceneView::~CTownSceneView() {
}

// FUNCTION: DK4HD 0x140270340
static EMapPointKind& operator++(EMapPointKind& e) {
    e = (EMapPointKind)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1402705a0
void CGoldRoadInfoSprite::Next() {
    ++m_nCurIndex;
    if (m_nCurIndex >= m_nCount) {
        return;
    }
    DrawCurrent();
}

// FUNCTION: DK4HD 0x140270620
void CTownSceneView::Close() {
    for (EMapPointKind eMapPointKind = MAPPOINTKIND_MIN; eMapPointKind < MAPPOINTKIND_COUNT; ++eMapPointKind) {
        m_apMapPoints[eMapPointKind]->Close();
    }
    for (int i = 0; i < 5; ++i) {
        m_apButtons[i]->Close();
    }
    CView::Close();
}

// FUNCTION: DK4HD 0x140270750
BOOL CMapPointView::Create(int eMapPoint, int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    m_eMapPoint = eMapPoint;
    BOOL bResult = CRectView::Create(rc, nId, pParent);
    if (bResult) {
        m_nIconIndex = eMapPoint + ((GetCurrentTown()->GetCultureID() == 0x12) ? 12 : 0);
        LoadFromFile("mappoint.dk4", m_nIconIndex, 0, 1);
        Attach(rc, nPriority, NULL);
        CSurfaceBase_SetColorKeyPoint(this, &c_ptZero2, -1);
        SetVisible(FALSE);
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140270910
BOOL CTownSceneView::Create(CTownScene* pTownScene) {
    (void)pTownScene;
    SIZE size;
    size.cx = g_Config.m_nScreenWidth;
    size.cy = g_Config.m_nScreenHeight;

    BOOL bResult = CView::Create(-1, NULL);
    if (bResult) {
        RECT arc[12] = {
            ScaleRect(MakeRectWH(0x32A, 0x000, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x000, 0x0C4, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x438, 0x0C4, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x438, 0x1AA, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x10E, 0x000, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x000, 0x1AA, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x21C, 0x000, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x21C, 0x000, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x000, 0x290, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x438, 0x290, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x438, 0x290, 0xB4, 0xB4), TRUE),
            ScaleRect(MakeRectWH(0x438, 0x290, 0xB4, 0xB4), TRUE),
        };

        for (EMapPointKind eMapPointKind = MAPPOINTKIND_MIN; eMapPointKind < MAPPOINTKIND_COUNT; ++eMapPointKind) {
            m_apMapPoints[eMapPointKind] = new CMapPointView();
            m_apMapPoints[eMapPointKind]->Create(eMapPointKind, 0x12, arc[eMapPointKind], eMapPointKind, this);
        }

        RECT rc[5] = {
            ScaleRect(MakeRectWH(0x079, 0x3E1, 0xB6, 0x4A), TRUE),
            ScaleRect(MakeRectWH(0x142, 0x3E1, 0xB6, 0x4A), TRUE),
            ScaleRect(MakeRectWH(0x20B, 0x3E1, 0xB6, 0x4A), TRUE),
            ScaleRect(MakeRectWH(0x2D4, 0x3E1, 0xB6, 0x4A), TRUE),
            ScaleRect(MakeRectWH(0x39D, 0x3E1, 0xB6, 0x4A), TRUE),
        };

        for (int i = 0; i < 5; ++i) {
            m_apButtons[i] = new CStandardGraphicalButton();
            m_apButtons[i]->Create(0x16, rc[i], i + 12, this, "IconJP.dk4", c_anButtonIconIdx[i], NULL, TRUE, NULL, FALSE);
        }

        GetBalloon()->Suspend();
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140271a80
void CGoldRoadInfoSprite::DestroySprites() {
    if (m_pAnimSprite != NULL) {
        m_pAnimSprite->Release();
        m_pAnimSprite->Detach();
        delete m_pAnimSprite;
        m_pAnimSprite = NULL;
    }
    if (m_pHeadSprite != NULL) {
        m_pHeadSprite->Release();
        m_pHeadSprite->Detach();
        delete m_pHeadSprite;
        m_pHeadSprite = NULL;
    }
    if (m_pBackSprite != NULL) {
        m_pBackSprite->Release();
        m_pBackSprite->Detach();
        delete m_pBackSprite;
        m_pBackSprite = NULL;
    }
    if (m_pFrameSprite != NULL) {
        m_pFrameSprite->Release();
        m_pFrameSprite->Detach();
        delete m_pFrameSprite;
        m_pFrameSprite = NULL;
    }
    if (m_pIconSprite != NULL) {
        m_pIconSprite->Release();
        m_pIconSprite->Detach();
        delete m_pIconSprite;
        m_pIconSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x140272030
void CMapPointView::Release() {
    CSurface::Release();
    Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x1402720d0
void CTownSceneView::Release() {
    GetBalloon()->Resume();
    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x140272130
BOOL CGoldRoadInfoSprite::Draw(CRenderTarget* pTarget) {
    (void)pTarget;
    return TRUE;
}

// FUNCTION: DK4HD 0x140272150
void CTownSceneView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 0 && nId < 12) {
        EndModal(nId, TRUE);
    } else if (nId >= 12 && nId < 17) {
        EndModal(nId, TRUE);
    }
}

// FUNCTION: DK4HD 0x1402721f0
BOOL CGoldRoadInfoSprite::IsAnimFinished() const {
    return (m_bAnimating == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140272250
int CGoldRoadInfoSprite::GetCount() const {
    return m_nCount;
}

// FUNCTION: DK4HD 0x140272270
int CGoldRoadInfoSprite::GetCurIndex() const {
    return m_nCurIndex;
}

// FUNCTION: DK4HD 0x140272290
void CGoldRoadInfoSprite::Create(int nPriority) {
    m_nPriority = nPriority;
    m_bAnimating = TRUE;
    m_nAnimFrame = -1;
    m_nAnimNextTick = 0;
    m_nAnimTick = 0;

    m_pAnimSprite = new CSurfaceSprite();
    m_pAnimSprite->Create(reinterpret_cast<const CSize*>(&m_aSizes[0]));
    m_pAnimSprite->Attach(ScaleRect(m_aRects[0], TRUE), m_nPriority, NULL);

    for (int i = 0; i < 0x69; ++i) {
        m_anGoldRoadItem[i] = 0;
    }

    m_nCurIndex = -1;
    m_nCount = 0;

    for (int i = 0; i < 0x69; ++i) {
        CTradingItem* pItem = g_World.Get(i);
        if (pItem->GetGoldRoadState() == 1) {
            m_anGoldRoadItem[m_nCount] = i;
            ++m_nCount;
        }
    }

    Attach(m_nPriority);
}

// FUNCTION: DK4HD 0x140272680
BOOL CTownSceneView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1402726a0
BOOL CMapPointView::OnFocus(BOOL bFocus) {
    CView::OnFocus(bFocus);
    if (IsFocusCursor()) {
        FillRect(NULL, 0x00FF00FF);
        if (bFocus) {
            LoadG1TEx("mappoint.dk4", m_nIconIndex + 0x25, NULL, NULL, 0, 1);
        } else if (IsMouseOver()) {
            LoadG1TEx("mappoint.dk4", m_nIconIndex + 0x25, NULL, NULL, 0, 1);
        } else {
            LoadG1TEx("mappoint.dk4", m_nIconIndex, NULL, NULL, 0, 1);
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1402728a0
BOOL CTownSceneView::OnFunctionKey(EFunctionKey eKey) {
    int nId = s_anFuncKeyId[eKey];
    WaitInputRelease();
    Notify(this, nId, NULL);
    return TRUE;
}

// FUNCTION: DK4HD 0x140272930
void CMapPointView::OnClose() {
    SetVisible(FALSE);
}

// FUNCTION: DK4HD 0x1402729a0
void CMapPointView::OnMouseOver(BOOL bOver) {
    CTownSceneView* pParent = dynamic_cast<CTownSceneView*>(GetParent());
    (void)pParent;
    FillRect(NULL, 0x00FF00FF);
    if (bOver) {
        const char* pszName = g_RingStringBuffer.Format("%s", GetMapPointName(m_eMapPoint));
        GetBalloon()->Show(pszName, GetScreenPos(), 2, 0, -4, NULL);
        LoadG1TEx("mappoint.dk4", m_nIconIndex + 0x25, NULL, NULL, 0, 1);
    } else {
        GetBalloon()->Hide();
        if (IsFocus()) {
            LoadG1TEx("mappoint.dk4", m_nIconIndex + 0x25, NULL, NULL, 0, 1);
        } else {
            LoadG1TEx("mappoint.dk4", m_nIconIndex, NULL, NULL, 0, 1);
        }
    }
}

// FUNCTION: DK4HD 0x140272c50
void CMapPointView::OnOpen() {
    SetVisible(TRUE);
}

// FUNCTION: DK4HD 0x140272cb0
void CTownSceneView::Open() {
    CTown* pTown = GetCurrentTown();
    for (EMapPointKind eMapPointKind = MAPPOINTKIND_MIN; eMapPointKind < MAPPOINTKIND_COUNT; ++eMapPointKind) {
        if (pTown->IsFacilityOpen(eMapPointKind)) {
            m_apMapPoints[eMapPointKind]->Open();
        }
    }
    for (int i = 0; i < 5; ++i) {
        m_apButtons[i]->Open();
    }
    CView::Open();
}

// FUNCTION: DK4HD 0x140272e00
void CGoldRoadInfoSprite::DrawCurrent() {
    if (m_pHeadSprite != NULL) {
        m_pHeadSprite->Release();
        m_pHeadSprite->Detach();
        delete m_pHeadSprite;
        m_pHeadSprite = NULL;
    }
    if (m_pBackSprite != NULL) {
        m_pBackSprite->Release();
        m_pBackSprite->Detach();
        delete m_pBackSprite;
        m_pBackSprite = NULL;
    }
    if (m_pFrameSprite != NULL) {
        m_pFrameSprite->Release();
        m_pFrameSprite->Detach();
        delete m_pFrameSprite;
        m_pFrameSprite = NULL;
    }
    if (m_pIconSprite != NULL) {
        m_pIconSprite->Release();
        m_pIconSprite->Detach();
        delete m_pIconSprite;
        m_pIconSprite = NULL;
    }

    CTradingItem* pItem = g_World.Get(m_anGoldRoadItem[m_nCurIndex]);
    CTown* pBuyTown = GetTownByID(pItem->GetBuyTown());
    CTown* pSellTown = GetTownByID(pItem->GetSellTown());

    m_pHeadSprite = new CSurfaceSprite();
    m_pHeadSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(AS_PT(m_aSizes[1]), TRUE))));
    m_pHeadSprite->LoadG1TEx("GoldRoad.dk4", 0, NULL, NULL, 0, 0);

    CSurfaceTextArea cWriterHead(m_pHeadSprite);
    cWriterHead.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 18, 36 }, TRUE))));
    cWriterHead.SetTextColor(0xFFEAEAEA);
    cWriterHead.DrawTextCenter("\x89\xa9\x8b\xe0\x8dq\x98H\x94\xad\x8c\xa9\x81I", FALSE, ZERO_CPOINT, NULL);
    m_pHeadSprite->Attach(ScaleRect(m_aRects[1], TRUE), m_nPriority, NULL);

    m_pBackSprite = new CSurfaceSprite();
    m_pBackSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(AS_PT(m_aSizes[2]), TRUE))));
    m_pBackSprite->LoadG1TEx("GoldRoad.dk4", 1, NULL, NULL, 0, 0);

    POINT tempPoint;
    CSurfaceTextArea cWriterBack(m_pBackSprite);
    cWriterBack.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 16, 32 }, TRUE))));

    cWriterBack.SetTextColor(0xFFB0E2F5);
    tempPoint = ScalePoint(m_aTextPos[0], TRUE);
    reinterpret_cast<CTextArea*>(&cWriterBack)->SetPosXY(tempPoint.x, tempPoint.y);
    cWriterBack.DrawText("\x8c\xf0\x88\xd5\x95i", FALSE, NULL);

    cWriterBack.SetTextColor(0xFFEAEAEA);
    tempPoint = ScalePoint(m_aTextPos[1], TRUE);
    reinterpret_cast<CTextArea*>(&cWriterBack)->SetPosXY(tempPoint.x, tempPoint.y);
    cWriterBack.DrawText(pItem->GetName(), FALSE, NULL);

    cWriterBack.SetTextColor(0xFFB0E2F5);
    tempPoint = ScalePoint(m_aTextPos[2], TRUE);
    reinterpret_cast<CTextArea*>(&cWriterBack)->SetPosXY(tempPoint.x, tempPoint.y);
    cWriterBack.DrawText("\x94\xad\x8c\xa9\x95\xf1\x8f\xa7\x8b\xe0", FALSE, NULL);

    cWriterBack.SetTextColor(0xFFEAEAEA);
    tempPoint = ScalePoint(m_aTextPos[3], TRUE);
    reinterpret_cast<CTextArea*>(&cWriterBack)->SetPosXY(tempPoint.x, tempPoint.y);
    cWriterBack.DrawText(LongToString(pItem->GetGoldRoadReward()), FALSE, NULL);

    cWriterBack.SetTextColor(0xFFB0E2F5);
    tempPoint = ScalePoint(m_aTextPos[4], TRUE);
    reinterpret_cast<CTextArea*>(&cWriterBack)->SetPosXY(tempPoint.x, tempPoint.y);
    cWriterBack.DrawText("\x8dw\x93\xfc\x93s\x8es", FALSE, NULL);

    cWriterBack.SetTextColor(0xFFEAEAEA);
    tempPoint = ScalePoint(m_aTextPos[5], TRUE);
    reinterpret_cast<CTextArea*>(&cWriterBack)->SetPosXY(tempPoint.x, tempPoint.y);
    cWriterBack.DrawText(pBuyTown->GetName(), FALSE, NULL);

    cWriterBack.SetTextColor(0xFFB0E2F5);
    tempPoint = ScalePoint(m_aTextPos[6], TRUE);
    reinterpret_cast<CTextArea*>(&cWriterBack)->SetPosXY(tempPoint.x, tempPoint.y);
    cWriterBack.DrawText("\x94\x84\x8bp\x93s\x8es", FALSE, NULL);

    cWriterBack.SetTextColor(0xFFEAEAEA);
    tempPoint = ScalePoint(m_aTextPos[7], TRUE);
    reinterpret_cast<CTextArea*>(&cWriterBack)->SetPosXY(tempPoint.x, tempPoint.y);
    cWriterBack.DrawText(pSellTown->GetName(), FALSE, NULL);

    m_pBackSprite->Attach(ScaleRect(m_aRects[2], TRUE), m_nPriority, NULL);

    m_pFrameSprite = new CSurfaceSprite();
    m_pFrameSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(AS_PT(m_aSizes[3]), TRUE))));
    m_pFrameSprite->LoadG1TEx("GoldRoad.dk4", 3, NULL, NULL, 0, 0);
    m_pFrameSprite->Attach(ScaleRect(m_aRects[3], TRUE), m_nPriority, NULL);

    m_pIconSprite = new CSurfaceSprite();
    m_pIconSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(AS_PT(m_aSizes[4]), TRUE))));
    m_pIconSprite->LoadG1TEx("TItem48.dk4", m_anGoldRoadItem[m_nCurIndex], NULL, NULL, 0, 0);
    m_pIconSprite->Attach(ScaleRect(m_aRects[4], TRUE), m_nPriority, NULL);
}

// FUNCTION: DK4HD 0x140274330
void CTradingItem::SetGoldRoadState(int nState) {
    m_nGoldRoadState = nState;
}

// FUNCTION: DK4HD 0x140274350
void CGoldRoadInfoSprite::UpdateAnim() {
    if (m_bAnimating) {
        if (m_nAnimTick >= m_nAnimNextTick) {
            ++m_nAnimFrame;
            if (m_nAnimFrame >= 30) {
                m_bAnimating = FALSE;
                if (m_pAnimSprite != NULL) {
                    m_pAnimSprite->Release();
                    m_pAnimSprite->Detach();
                    delete m_pAnimSprite;
                    m_pAnimSprite = NULL;
                }
                return;
            }
            m_nAnimNextTick += m_aFrames[m_nAnimFrame].nWait;
            m_pAnimSprite->FillRect(NULL, 0x00FF00FF);
            m_pAnimSprite->LoadG1TEx("GoldRoadAnimeJP.dk4", m_aFrames[m_nAnimFrame].nPattern, NULL, NULL, 0, 0);
            m_pAnimSprite->Invalidate();
        }
        ++m_nAnimTick;
    }
}

// FUNCTION: DK4HD 0x140274690
void CGoldRoadInfoSprite::DetachAndClear() {
    for (int i = 0; i < m_nCount; ++i) {
        CTradingItem* pItem = g_World.Get(m_anGoldRoadItem[i]);
        pItem->SetGoldRoadState(2);
    }
    Detach();
}
