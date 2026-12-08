#include "Base/UiLayout.h"

#include "SeaAreaScene.h"
#include "ViewManager.h"
#include "Base/DisplayManager.h"
#include "Base/SurfaceSprite.h"
#include "SurfaceSpriteView.h"
#include "Sound.h"

enum ERmoGeneral {
    RMO_GENERAL_0 = 0,
    RMO_GENERAL_COUNT = 6,
};

enum ESeaArea { NUM_SEAAREA = 7 };
enum ETown { INVALID_TOWN = 0x62 };
enum EForce { INVALID_FORCE = 0x1A };
enum ECabinKind { INVALID_CABINKIND = 24 };
enum EPerson { INVALID_PERSON = 0xEC };

struct SMesId {
    uint16_t m_wId;
};

// External message IDs (Message.cpp .rdata)
extern const SMesId g_Mes_14055e9a0;
extern const SMesId g_Mes_14055ef28;
extern const SMesId g_Mes_14055ef50;
extern const SMesId g_Mes_14055ef78;
extern const SMesId g_Mes_14055eff0;
extern const SMesId g_Mes_14055f018;
extern const SMesId g_Mes_14055f040;

// External global singletons
class CDk4Game;
class CDk4Game {
public:
    BOOL IsRunning() const; // 0x1400a8ba0
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
extern CDk4Game g_Dk4Game;

// External world / fleet / town / navigator helpers
class CTown {
public:
    virtual ~CTown();
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    int GetPlayerShare() const; // 0x140261090
};

class CFleet {
public:
    int GetSupplies(void* panSupply);                   // 0x1400f4b60 (Fleet.cpp)
};

class CPlayerFleetData {
public:
    int GetCabinPersons(ECabinKind eKind, EPerson* paePerson); // 0x1401dd690
    ESeaArea GetSeaArea();                                 // 0x1401dda80
    uint32_t GetSeaAreaElapsedPeriods();                   // 0x1401df080
};

class CWorldData {
public:
    void GetMonthDayTick(int* pnMonth, int* pnDay, int* pnTick) const; // 0x1402aba20
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

class CTownNavigator {
public:
    CTownNavigator();                                              // 0x1401f3530
    virtual ~CTownNavigator();                                     // 0x1401f36a0
    BOOL Search(ETown eStart, ETown eDest, EForce eForce);         // 0x1401f4200
    uint8_t m_pad[0x38];
};
static_assert(sizeof(CTownNavigator) == 0x40, "CTownNavigator size must be 0x40");

// External UI classes for OnSelectTown (0x140214890)
#pragma warning(push)
#pragma warning(disable: 4250)
class CTownInformationView : public CSurfaceSpriteView {
public:
    CTownInformationView();                       // 0x140268400
    virtual ~CTownInformationView();
    BOOL Create(ETown eTown, int nPriority, const POINT& ptPos, intptr_t nId, CView* pParent); // 0x140268cb0

    uint8_t m_padTownInfo[0x20];
};
static_assert(sizeof(CTownInformationView) == 0x1C8, "CTownInformationView size must be 0x1C8");

#pragma warning(pop)

// External free functions
extern CFleetElement* GetFleetElement();                            // 0x1402a7c30
extern CWorldData* GetWorldData();                                  // 0x1402a8d50
extern int AdvanceWorld();                                          // 0x1402a77b0
extern CTown* GetTownByID(int eTown);                               // 0x1400a8330
extern int GetPlayerForceIdHelper();                                // 0x1400c6090
extern int GetSeaAreaBgm(ESeaArea eSeaArea);                        // 0x14011c150
extern SIZE MakeSize(int cx, int cy);                               // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);                 // 0x140036210
extern RECT ScaleRect(RECT rc, BOOL bScale);                        // 0x14002f050
extern void ShowPostMessageTable(int nType, const int* pMes, ...);  // 0x140147a10
extern BOOL ShowYesNoPostTable(int nType, const int* pMes, ...);    // 0x1401489b0
extern void ShowNarrationMessage(const char* pszText, ...);         // 0x140147210
extern const char* GetSupplyName(int nSupply);                      // 0x140230530
extern BOOL fn_1401aeae0(void* self);                               // 0x1401aeae0
extern BOOL fn_1401aeb40(void* self);                               // 0x1401aeb40
extern void fn_140189aa0(void* pFleet);                             // 0x140189aa0
extern ETown fn_1401ab5d0(void* a1);                                // 0x1401ab5d0
extern void fn_1400fcee0(void* a1);                                 // 0x1400fcee0
extern void fn_1400fe9b0(void* a1, int a2, int a3);                 // 0x1400fe9b0
extern void fn_1400ff1d0(void* a1, int a2);                         // 0x1400ff1d0

#define AS_PT(x) (*reinterpret_cast<const POINT*>(&(x)))

// Local helper declarations
ERmoGeneral& operator++(ERmoGeneral& rVal);                         // 0x140213c60
CFleet* GetSeaAreaPlayerFleet();                                    // 0x1402144c0
CPlayerFleetData* GetSeaAreaPlayerFleetData();                      // 0x140214500
int ClampSeaArea(int eSeaArea);                                     // 0x1402145e0
BOOL IsValidAutoMoveTown(int eTown);                                // 0x140214610
BOOL IsAutoMode(int nMode);                                         // 0x140214620

// GLOBAL: DK4HD 0x140689a18
static int s_anSeaAreaFuncKeyId[5] = { 0xEF, 0, 1, 2, 3 };

// FUNCTION: DK4HD 0x140213b10
CSeaAreaScene::CSeaAreaScene()
    : CRouteMap()
    , CScene()
{
    m_nMode = 0;
}

// FUNCTION: DK4HD 0x140213bd0
CSeaAreaScene::~CSeaAreaScene()
{
}

// FUNCTION: DK4HD 0x140213c60
ERmoGeneral& operator++(ERmoGeneral& rVal)
{
    rVal = (ERmoGeneral)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x140213d10
int CSeaAreaScene::CheckAutoMove(int eStartTown, int eDestTown)
{
    if (m_nMode == 0 && IsValidAutoMoveTown(eStartTown) && IsValidAutoMoveTown(eDestTown)) {
        if (GetTownByID(eStartTown)->GetPlayerShare() > 0 && GetTownByID(eDestTown)->GetPlayerShare() > 0) {
            EPerson aePerson[31];
            if (GetSeaAreaPlayerFleetData()->GetCabinPersons((ECabinKind)3, aePerson) > 0) {
                if (GetSeaAreaPlayerFleetData()->GetCabinPersons((ECabinKind)5, aePerson) > 0) {
                    CTownNavigator cNavigator;
                    if (cNavigator.Search((ETown)eStartTown, (ETown)eDestTown, (EForce)GetPlayerForceIdHelper())) {
                        return 0;
                    } else {
                        return 1;
                    }
                } else {
                    return 2;
                }
            } else {
                return 3;
            }
        } else {
            return 1;
        }
    }
    return 4;
}

// FUNCTION: DK4HD 0x140213f60
void CSeaAreaScene::UpdateOperator(CGeneralCommandView* pOp)
{
    if (pOp != NULL) {
        switch (m_nMode) {
        case 1:
            if (!m_bCancel) {
                pOp->Set(4, GetPriority(), 1);
            }
            break;
        case 2:
            if (!m_bCancel) {
                pOp->Set(4, GetPriority(), 2);
            }
            break;
        default:
            for (ERmoGeneral eRmoGeneral = RMO_GENERAL_0; eRmoGeneral < RMO_GENERAL_COUNT; ++eRmoGeneral) {
                pOp->Set(eRmoGeneral, GetPriority(), 3);
            }
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1402140b0
void CSeaAreaScene::OnEnter(int bSame, int bArg)
{
    (void)bSame;
    (void)bArg;

    int eSeaArea = GetCurSceneDesc().GetSeaArea();
    if (eSeaArea >= 0 && eSeaArea < 7) {
        g_Sound.PlayBgm(GetSeaAreaBgm((ESeaArea)eSeaArea), 0, 1, 0.0f);
    }

    m_nMode = 0;
    g_DisplayManager.PushSpriteScreen(NULL);
    CRouteMap::Create(ClampSeaArea(eSeaArea), TRUE, FALSE);
    Open();
    EndModal(-1, TRUE);
    SetModal(TRUE);
    m_dwLastTick = g_ViewManager.GetTick();

    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsRunning() && reinterpret_cast<const CView*>(this)->IsModal()) {
        g_ViewManager.PumpMessage();
        if (IsAutoModeActive()) {
            const DWORD dwWait = 0;
            if (g_ViewManager.GetElapsedTime(m_dwLastTick) >= dwWait) {
                m_dwLastTick = g_ViewManager.GetTick();
                AdvanceWorld();
                UpdateMap();
                if (!reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
                    break;
                }
                if (m_nMode == 1) {
                    int eTown = UpdateAutoMove();
                    if (eTown != 0x62) {
                        if (ChangeScene((ESceneTown)eTown)) {
                            SetModal(FALSE);
                            break;
                        }
                    }
                } else if (m_nMode == 2) {
                    UpdatePatrol();
                }
            }
        }
    }

    Close();
    CRouteMap::Release();
    g_DisplayManager.PopSpriteScreen();

    DWORD dwStart = g_ViewManager.GetTick();
    while (g_Sound.IsSePlaying(15) && g_ViewManager.GetElapsedTime(dwStart) < 1000) {
    }
}

// FUNCTION: DK4HD 0x1402144c0
CFleet* GetSeaAreaPlayerFleet()
{
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140214500
CPlayerFleetData* GetSeaAreaPlayerFleetData()
{
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140214540
int CSeaAreaScene::GetSceneType() const
{
    return 1;
}

// FUNCTION: DK4HD 0x140214550
const char* CSeaAreaScene::GetModeName()
{
    switch (m_nMode) {
    case 1:
        return "\x8e\xa9\x93\xae\x88\xda\x93\xae";
    case 2:
        return "\x8f\xa3\x89\xfa";
    default:
        return "\x83R\x83}\x83\x93\x83h\x93\xfc\x97\xcd";
    }
}

// FUNCTION: DK4HD 0x1402145c0
int SSceneDesc::GetSeaArea() const
{
    return m_nSubType;
}

// FUNCTION: DK4HD 0x1402145e0
int ClampSeaArea(int eSeaArea)
{
    if (eSeaArea >= 0 && eSeaArea < 7) {
        return eSeaArea;
    }
    return 7;
}

// FUNCTION: DK4HD 0x140214610
BOOL IsValidAutoMoveTown(int eTown)
{
    (void)eTown;
    return TRUE;
}

// FUNCTION: DK4HD 0x140214620
BOOL IsAutoMode(int nMode)
{
    return nMode != 0;
}

// FUNCTION: DK4HD 0x140214670
BOOL CSeaAreaScene::IsAutoModeActive()
{
    return IsAutoMode(m_nMode);
}

// FUNCTION: DK4HD 0x1402146c0
BOOL CSeaAreaScene::OnFunctionKey(EFunctionKey eKey)
{
    int nId = s_anSeaAreaFuncKeyId[eKey];
    if (nId != 0xEF) {
        WaitInputRelease();
        Notify(this, nId, NULL);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140214750
BOOL CSeaAreaScene::OnReturnTown()
{
    switch (m_nMode) {
    case 0:
        return ChangeScene((ESceneTown)GetSeaAreaPlayerFleetData()->GetSeaArea()) ? FALSE : TRUE;
    case 1:
        m_bCancel = TRUE;
        UpdateOperatorView();
        break;
    case 2:
        m_bCancel = TRUE;
        UpdateOperatorView();
        break;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140214890
BOOL CSeaAreaScene::OnSelectTown(int eTown)
{
    CTownInformationView* pTownInfo = new CTownInformationView();
    pTownInfo->Create((ETown)eTown, GetPriority() + 9, AS_PT(MakeSize(0, 0)), -1, NULL);

    int eCurTown = (int)GetSeaAreaPlayerFleetData()->GetSeaArea();
    RECT rc = MakeRectWH(0x556, 0x3B0, 0xC0, 0x40);
    rc = ScaleRect(rc, TRUE);

    CStandardGraphicalButton* pAutoMoveBtn = NULL;
    if (eTown != eCurTown) {
        pAutoMoveBtn = new CStandardGraphicalButton();
        pAutoMoveBtn->Create(
            GetPriority() + 10,
            rc,
            1,
            pTownInfo,
            "InfoBox.dk4",
            0x35,
            "\x8e\xa9\x93\xae\x88\xda\x93\xae",
            1,
            NULL,
            0);
        pAutoMoveBtn->Open();
    }

    rc = MakeRectWH(0x628, 0x3B0, 0xA8, 0x40);
    rc = ScaleRect(rc, TRUE);

    CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
    pCloseBtn->Create(
        GetPriority() + 10,
        rc,
        0,
        pTownInfo,
        "InfoBox.dk4",
        0x3B,
        "\x95\xc2\x82\xb6\x82\xe9",
        1,
        NULL,
        0);
    pCloseBtn->Open();
    pTownInfo->Open();

    int nResult = -1;
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
        nResult = (int)pTownInfo->Modal(-1);
        if (nResult == 1) {
            int nErr = CheckAutoMove(eCurTown, eTown);
            if (nErr == 0) {
                break;
            }
            switch (nErr) {
            case 3:
                ShowPostMessageTable(1, reinterpret_cast<const int*>(&g_Mes_14055eff0));
                break;
            case 1:
                ShowPostMessageTable(4, reinterpret_cast<const int*>(&g_Mes_14055f018));
                break;
            case 2:
                ShowPostMessageTable(4, reinterpret_cast<const int*>(&g_Mes_14055f040));
                break;
            default:
                ShowNarrationMessage("\x8e\xa9\x93\xae\x88\xda\x93\xae\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1");
                break;
            }
            nResult = -1;
            pAutoMoveBtn->Close();
        } else {
            break;
        }
    }

    pTownInfo->Close();
    if (pAutoMoveBtn != NULL) {
        pAutoMoveBtn->Close();
        pAutoMoveBtn->Release();
        delete pAutoMoveBtn;
    }
    pCloseBtn->Close();
    pCloseBtn->Release();
    delete pCloseBtn;
    pTownInfo->Release();
    delete pTownInfo;

    if (nResult == 1) {
        BOOL bGotoOcean = TRUE;
        if (bGotoOcean) {
            BOOL bChanged = FALSE;
            CFleet* pFleet = GetSeaAreaPlayerFleet();
            fn_1400fe9b0(pFleet, eCurTown, eTown);
            bChanged = ChangeScene(OCEANMODE_TOWN);
            return bChanged ? FALSE : TRUE;
        } else {
            CFleet* pFleet = GetSeaAreaPlayerFleet();
            fn_1400fe9b0(pFleet, eCurTown, eTown);
            SetMode(1);
            return TRUE;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140215540
BOOL CSeaAreaScene::OnStartOcean()
{
    return ChangeScene(OCEANMODE_NORMAL) ? FALSE : TRUE;
}

// FUNCTION: DK4HD 0x1402155e0
void CSeaAreaScene::OnTick(int nVal)
{
    switch (nVal) {
    case 1:
        OnTickUpdate();
        break;
    }
}

// FUNCTION: DK4HD 0x140215640
void CSeaAreaScene::SetMode(int nMode)
{
    if (IsAutoMode(nMode)) {
        m_dwLastTick = g_ViewManager.GetTick();
    }
    m_nMode = nMode;
    m_bCancel = FALSE;
    UpdateOperatorView();
}

// FUNCTION: DK4HD 0x1402156e0
int CSeaAreaScene::UpdateAutoMove()
{
    int eRetTown = 0x62;
    CFleet* pFleet = GetSeaAreaPlayerFleet();
    if (fn_1401aeae0(pFleet)) {
        int eTown = (int)fn_1401ab5d0(pFleet);
        BOOL bEnter = ShowYesNoPostTable(1, reinterpret_cast<const int*>(&g_Mes_14055e9a0), GetTownByID(eTown)->GetName());
        if (bEnter) {
            eRetTown = eTown;
        } else {
            SetMode(0);
        }
        fn_1400fcee0(pFleet);
    } else if (fn_1401aeb40(pFleet)) {
        int anSupplyAmount[2];
        int nResult = pFleet->GetSupplies(anSupplyAmount);
        if (m_bCancel || nResult != 3) {
            if (m_bCancel) {
                ShowPostMessageTable(1, reinterpret_cast<const int*>(&g_Mes_14055ef28), GetModeName());
            } else {
                const char* pszSupply = GetSupplyName(nResult);
                if (anSupplyAmount[0] <= 0 && anSupplyAmount[1] <= 0) {
                    pszSupply = "\x90\x85\x82\xc6\x90H\x97\xc6";
                }
                ShowPostMessageTable(1, reinterpret_cast<const int*>(&g_Mes_14055ef50), pszSupply, GetModeName());
            }
            fn_1400fcee0(pFleet);
            SetMode(0);
        } else {
            fn_140189aa0(pFleet);
        }
    }
    return eRetTown;
}

// FUNCTION: DK4HD 0x140215920
void CSeaAreaScene::UpdatePatrol()
{
    int anSupplyAmount[2];
    int nResult = 3;
    int nMonth;
    int nDay;
    int nTime;
    GetWorldData()->GetMonthDayTick(&nMonth, &nDay, &nTime);
    if (nTime == 0) {
        nResult = GetSeaAreaPlayerFleet()->GetSupplies(anSupplyAmount);
    }

    if (m_bCancel || nResult != 3) {
        if (m_bCancel) {
            ShowPostMessageTable(1, reinterpret_cast<const int*>(&g_Mes_14055ef28), GetModeName());
        } else {
            const char* pszSupply = GetSupplyName(nResult);
            if (anSupplyAmount[0] <= 0 && anSupplyAmount[1] <= 0) {
                pszSupply = "\x90\x85\x82\xc6\x90H\x97\xc6";
            }
            ShowPostMessageTable(1, reinterpret_cast<const int*>(&g_Mes_14055ef50), pszSupply, GetModeName());
        }
        fn_1400ff1d0(GetSeaAreaPlayerFleet(), (int)GetSeaAreaPlayerFleetData()->GetSeaArea());
        SetMode(0);
    } else if ((int)GetSeaAreaPlayerFleetData()->GetSeaAreaElapsedPeriods() >= 10) {
        fn_1400ff1d0(GetSeaAreaPlayerFleet(), (int)GetSeaAreaPlayerFleetData()->GetSeaArea());
        BOOL bContinue = ShowYesNoPostTable(1, reinterpret_cast<const int*>(&g_Mes_14055ef78));
        if (!bContinue) {
            SetMode(0);
        }
    }
}
