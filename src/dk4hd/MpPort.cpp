#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429cb78
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "MpPort.h"

#include "Town.h"

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};

struct SMenuOption {
    SMenuOption(int nArg1, int nArg2); // 0x140111910
    int m_bDisableCancel;
    int m_nDefaultIndex;
};
static_assert(sizeof(SMenuOption) == 8, "SMenuOption size must be 8");

struct SElementalMenuItem {
    const char* m_pszText;
    int m_bVisible;
    int m_bEnabled;
    int m_nFlags;
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size must be 0x18");

struct SShipLoad;

struct SPortByteVal {
    uint8_t m_byVal;
    int Get() const;
};

struct SPortWordValA {
    uint16_t m_wVal;
    int Get() const;
};

struct SPortWordValB {
    uint16_t m_wVal;
    int Get() const;
};

struct SPortMenuCursor {
    int m_nIndex;
    int Select();
};

class CDk4Game;
class CDk4Game {
public:
    int GetCurrentFacility() const; // 0x1400a7e40
    int IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
class CPerson;
class CPlayerPerson {
public:
    uint8_t m_pad00[0x7C];
    uint8_t m_byWaterRate; // +0x7C

    int GetFoodRate() const;  // 0x140172e10
    int GetWaterRate() const; // 0x1400f53f0 (Fleet.cpp)
};

class CForce {
public:
    uint32_t GetMoney() const;         // 0x14010a5a0
    void SubMoney(uint32_t ulAmount);  // 0x1400aa8d0
};

class CShipBase {
public:
    int GetMinCrew() const;                        // 0x14023f3e0
    int GetMaxDurability() const;                  // 0x14023f2e0
    int GetCabinCount(int eCabinKind) const;       // 0x14023e530
};

class CShip {
public:
    virtual ~CShip();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual void vfunc_40();
    virtual void vfunc_48();
    virtual int GetDurability() const; // slot 10 (+0x50)
    virtual int GetCrew() const;       // slot 11 (+0x58)

    int GetSupply(int nType) const;                // 0x1400a82c0
    void SetSupply(int nType, int nAmount);        // 0x1400aa7b0
};

class CFleet {
public:
    int GetLoadList(void* pasShipLoad);                 // 0x1400f2450 (Fleet.cpp)
    int GetSupplies(void* panSupply);                   // 0x1400f4b60 (Fleet.cpp)
    int GetSupplyCapacity();                            // 0x1400f4d20 (Fleet.cpp)
    CShip* GetShip(EFleetShip eShip);       // 0x1400a7f00
    int GetFatigue() const; // 0x1400c54f0
};

class CFleetElement;
class CFleetElement {
public:
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

extern int fn_1400f0ca0(void* a1, int a2);  // 0x1400f0ca0

class CTownScene {
public:
    void UpdateView();                             // 0x14026ce60
    void RefreshView();                            // 0x14026d030
};

class CMpDock {
public:
    CMpDock();                                     // 0x140154160
    virtual ~CMpDock();                            // 0x140154190
    void Enter(CTownScene* pTownScene);            // 0x1401551e0

    CTownScene* m_pTownScene;                      // +0x08
};
static_assert(sizeof(CMpDock) == 0x10, "CMpDock size must be 0x10");

// External globals
extern CDk4Game g_Dk4Game;                         // 0x1442988f0

// External helpers
extern CTown* GetCurrentTown();                                        // 0x14026dc80
extern CFleetElement* GetFleetElement();                               // 0x1402a7c30
extern CForce* GetPlayerForce();                                       // 0x14008c850
extern CPerson* GetPlayerPersonLocal();                                // 0x14009bde0
extern int DeckMinInt(int a, int b);                                   // 0x140094060
extern char* LongToString(int32_t nValue);                             // 0x140246370
extern void ShowNarrationMessageId(int nMsgId, ...);                   // 0x1401472a0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);    // 0x140147810
extern void ShowPostMessageTable(int nPost, const int* panMsg, ...);   // 0x140147a10
extern int ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);       // 0x1401487a0
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOpt); // 0x1401443f0
extern void ShowOrganizeLoadView(const SShipLoad* pasInitLoad, int nInitCount, int bInPort); // 0x1401eb160
extern void ShowSupplyRateView(int nPriority);                         // 0x1401eb610

#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())
#define DK4GAME_CUR_FACILITY() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())

static CFleet* GetPlayerFleet();
static EFleetShip& operator++(EFleetShip& e);
static uint32_t SelectSailMode();

// GLOBAL: DK4HD 0x1406881d0
static SElementalMenuItem s_aPortMenu[4] = {
    { "\x8f""o\x8d""`", 1, 1, 0 },
    { "\x83""h\x83""b\x83N", 1, 1, 0 },
    { "\x90\xcf\x82\xdd\x89\xd7\x95\xd2\x90\xac", 1, 1, 0 },
    { "\x8f""o\x8d""`\x8f\x8a\x82\xf0\x8f""o\x82\xe9", 1, 1, 0 },
};

// GLOBAL: DK4HD 0x14429cb90
static SPortMenuCursor g_PortMenuCursor;

static const int s_anMsg1F[10] = { 0x1F, 0x20, 0x21, -1, 0x22, 0x23, 0x24, 0x25, 0x26, 0 };
static const int s_anMsg27[10] = { 0x27, -1, 0x28, -1, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0 };
static const int s_anMsg2E[10] = { 0x2E, -1, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0 };

// FUNCTION: DK4HD 0x140172930
CPort::CPort() {
}

// FUNCTION: DK4HD 0x140172960
CPort::~CPort() {
}

// FUNCTION: DK4HD 0x1401729f0
int CPort::AskChangeRate() {
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(3));
    if (ShowYesNoPersonId(pPerson, 0x3C2)) {
        ShowSupplyRateView(0x191);
        return 0;
    }
    return 1;
}

// FUNCTION: DK4HD 0x140172a70
uint32_t CPort::CheckSail() {
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    int bLowCrew = 0;
    int bLowDurability = 0;
    CFleet* pFleet = GetPlayerFleet();
    int nTotalCrew = 0;
    int nTotalWater = 0;
    int nTotalFood = 0;

    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(pFleet)->GetShip((EFleetShip)eFleetShip);
        if (pShip != NULL) {
            int nCrew = pShip->GetCrew();
            if (nCrew == 0) {
                ShowPersonMessageId(pPerson, 0x1D);
                return 2;
            }
            if (reinterpret_cast<const CShipBase*>(pShip)->GetMinCrew() > nCrew) {
                bLowCrew = 1;
            }
            if (pShip->GetDurability() <= reinterpret_cast<const CShipBase*>(pShip)->GetMaxDurability() * 7 / 10) {
                bLowDurability = 1;
            }
            nTotalWater += pShip->GetSupply(0);
            nTotalFood += pShip->GetSupply(1);
            nTotalCrew += nCrew;
        }
    }

    if (bLowCrew) {
        ShowPersonMessageId(pPerson, 0x1E);
    }
    if (bLowDurability) {
        ShowPostMessageTable(1, s_anMsg1F);
    }
    if (reinterpret_cast<const CFleet*>(pFleet)->GetFatigue() >= 30) {
        ShowPersonMessageId(pPerson, 0x3BF);
    }

    int nDays = ((nTotalWater < nTotalFood) ? nTotalWater : nTotalFood) * 10 / nTotalCrew;
    ShowNarrationMessageId(0x5C, LongToString(nDays));
    if (nDays <= 5) {
        ShowPostMessageTable(1, s_anMsg27);
    } else if (nDays <= 15) {
        ShowPostMessageTable(1, s_anMsg2E);
    }

    while (DK4GAME_IS_PLAYING()) {
        switch (SelectSailMode()) {
        case 0:
            return 0;
        case 1:
            return 1;
            break;
        case 2:
            return 2;
        }
    }
    return 2;
}

// FUNCTION: DK4HD 0x140172df0
int SPortByteVal::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140172e10
int CPlayerPerson::GetFoodRate() const {
    return 100 - m_byWaterRate;
}

// FUNCTION: DK4HD 0x140172e30
int CPort::GetFoodPrice() {
    int nPrice = 2;
    if (GetCurrentTown()->GetState() == TOWNSTATE_FAMINE) {
        nPrice = 5;
    }
    return nPrice;
}

// FUNCTION: DK4HD 0x140172e90
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140172ed0
int CPort::GetWaterPrice() {
    CTown* pTown = GetCurrentTown();
    int nCulture = pTown->GetCultureID();
    int nPrice = 0;
    if (nCulture >= 9 && nCulture <= 12) {
        if (pTown->IsCapital() == 1) {
            nPrice = 1;
        } else {
            nPrice = 2;
        }
    }
    return nPrice;
}

// FUNCTION: DK4HD 0x140172f70
static EFleetShip& operator++(EFleetShip& e) {
    e = static_cast<EFleetShip>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140172fa0
uint32_t CPort::Enter(CTownScene* pTownScene) {
    uint32_t nRet;
    int bSupplied;
    m_pTownScene = pTownScene;

    bSupplied = 0;
    while (DK4GAME_IS_PLAYING() && !bSupplied) {
        bSupplied = AutoSupply();
    }
    m_pTownScene->RefreshView();

    while (DK4GAME_IS_PLAYING()) {
        switch (g_PortMenuCursor.Select()) {
        case 0:
            nRet = CheckSail();
            if (static_cast<int>(nRet) < 2) {
                pTownScene->RefreshView();
                return nRet;
            }
            break;
        case 2: {
            int asShipLoad[50];
            if (GetPlayerFleet()->GetLoadList(asShipLoad) > 0) {
                ShowOrganizeLoadView(NULL, 0, 1);
            } else {
                ShowPersonMessageId(reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(3)), 0x3C0);
            }
            break;
        }
        case 1: {
            CMpDock cDock;
            cDock.Enter(m_pTownScene);
            break;
        }
        case 3:
            pTownScene->RefreshView();
            g_PortMenuCursor.m_nIndex = 0;
            return 2;
        }
    }
    pTownScene->RefreshView();
    return 2;
}

// FUNCTION: DK4HD 0x140173250
void CPort::DistributeSupply(int nWater, int nFood) {
    CFleet* pFleet = GetPlayerFleet();
    int nTotalCabins = fn_1400f0ca0(pFleet, 9);
    int nWaterPerCabin = nWater / nTotalCabins;
    int nFoodPerCabin = nFood / nTotalCabins;
    int nRemWater = nWater % nTotalCabins;
    int nRemFood = nFood % nTotalCabins;

    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(pFleet)->GetShip((EFleetShip)eFleetShip);
        if (pShip != NULL) {
            int nCabins = reinterpret_cast<const CShipBase*>(pShip)->GetCabinCount(9);
            pShip->SetSupply(0, nWaterPerCabin * nCabins);
            pShip->SetSupply(1, nFoodPerCabin * nCabins);
            if (nRemWater > 0 || nRemFood > 0) {
                int nCurW = pShip->GetSupply(0);
                int nCurF = pShip->GetSupply(1);
                int nFree = nCabins * 100 - nCurW - nCurF;
                if (nFree > 0 && nRemWater > 0) {
                    int nAdd = DeckMinInt(nFree, nRemWater);
                    pShip->SetSupply(0, nCurW + nAdd);
                    nRemWater -= nAdd;
                    nFree -= nAdd;
                }
                if (nFree > 0 && nRemFood > 0) {
                    int nAdd = DeckMinInt(nFree, nRemFood);
                    pShip->SetSupply(1, nCurF + nAdd);
                    nRemFood -= nAdd;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140173500
uint32_t CPort::AutoSupply() {
    CFleet* pFleet = GetPlayerFleet();
    int nMaxSupply = pFleet->GetSupplyCapacity();
    int nCurWater;
    int nCurFood;
    int anSupply[2];
    pFleet->GetSupplies(anSupply);
    nCurWater = anSupply[0];
    nCurFood = anSupply[1];

    int nWaterRate = reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetWaterRate();
    int nFoodRate = reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetFoodRate();
    int nTargetWater = nMaxSupply * nWaterRate / 100;
    int nTargetFood = nMaxSupply * nFoodRate / 100;
    int nNeedWater = nTargetWater - nCurWater;
    int nNeedFood = nTargetFood - nCurFood;
    int nWaterPrice = GetWaterPrice();
    int nFoodPrice = GetFoodPrice();
    uint32_t dwCost = 0;

    if (nCurWater >= nTargetWater && nCurFood >= nTargetFood) {
        return 1;
    } else if (nCurWater < nTargetWater && nCurFood >= nTargetFood) {
        dwCost = nNeedWater * nWaterPrice;
    } else if (nCurWater >= nTargetWater && nCurFood < nTargetFood) {
        dwCost = nNeedFood * nFoodPrice;
    } else if (nCurWater < nTargetWater && nCurFood < nTargetFood) {
        dwCost = nNeedWater * nWaterPrice + nNeedFood * nFoodPrice;
    }

    CForce* pForce = GetPlayerForce();
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(3));
    if (pForce->GetMoney() >= dwCost) {
        int bYes = 0;
        if (dwCost > 0) {
            bYes = ShowYesNoPersonId(pPerson, 0x36, LongToString(dwCost));
        } else {
            bYes = ShowYesNoPersonId(pPerson, 0x3BE);
        }
        if (bYes) {
            if (nNeedFood < 0) {
                if (!ShowYesNoPersonId(pPerson, 0x3B7)) {
                    return 1;
                }
            } else if (nNeedWater < 0) {
                if (!ShowYesNoPersonId(pPerson, 0x3BD)) {
                    return 1;
                }
            }
            DistributeSupply(nTargetWater, nTargetFood);
            pForce->SubMoney(dwCost);
            m_pTownScene->UpdateView();
            return 1;
        }
    } else {
        int nRate = pForce->GetMoney() * 100 / dwCost;
        if ((nCurWater >= nMaxSupply * nWaterRate * nRate / 10000 ||
             nCurFood >= nMaxSupply * nFoodRate * nRate / 10000) &&
            (nWaterPrice > 0 || nCurWater + nCurFood >= nMaxSupply)) {
            return 1;
        }
        if (ShowYesNoPersonId(pPerson, 0x3C1)) {
            nNeedWater = nCurWater;
            nNeedFood = nCurFood;
            if (nCurWater < nTargetWater) {
                if (nWaterPrice == 0) {
                    nNeedWater = nMaxSupply * nWaterRate / 100;
                } else if (nCurWater < nTargetWater * nRate / 100) {
                    nNeedWater = nMaxSupply * nWaterRate * nRate / 10000;
                    pForce->SubMoney((nNeedWater - nCurWater) * nWaterPrice);
                }
            }
            if (nCurFood < nTargetFood) {
                if (nCurFood < nTargetFood * nRate / 100) {
                    nNeedFood = nMaxSupply * nFoodRate * nRate / 10000;
                    pForce->SubMoney((nNeedFood - nCurFood) * nFoodPrice);
                }
            }
            if (nCurWater >= nTargetWater && nCurWater + nNeedFood > nMaxSupply) {
                nNeedWater = nMaxSupply - nNeedFood;
            }
            if (nCurFood >= nTargetFood && nNeedWater + nCurFood > nMaxSupply) {
                nNeedFood = nMaxSupply - nNeedWater;
            }
            if (nWaterPrice == 0) {
                nNeedWater = nMaxSupply - nNeedFood;
            }
            DistributeSupply(nNeedWater, nNeedFood);
            return 1;
        }
    }
    return AskChangeRate();
}

// FUNCTION: DK4HD 0x140173b40
int SPortWordValA::Get() const {
    return m_wVal;
}

// FUNCTION: DK4HD 0x140173b60
int SPortWordValB::Get() const {
    return m_wVal;
}

// FUNCTION: DK4HD 0x140173b80
static uint32_t SelectSailMode() {
    SElementalMenuItem me[3] = {
        { "\x97m\x8f\xe3\x82\xd6", 1, 1, 0 },
        { "\x8e\xa9\x93\xae\x88\xda\x93\xae", 1, 1, 0 },
        { "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", 1, 1, 0 },
    };
    return static_cast<uint32_t>(ShowElementalMenu(me, 3, NULL));
}

// FUNCTION: DK4HD 0x140173c90
int SPortMenuCursor::Select() {
    SMenuOption sMenuOption(0, 0);
    m_nIndex = ShowElementalMenu(s_aPortMenu, 4, &sMenuOption);
    return m_nIndex;
}
