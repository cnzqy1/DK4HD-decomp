#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429cbd0
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "MpShipyard.h"
#include "MpDock.h"
#include "Town.h"
#include <windows.h>

enum EAddParts {
    ADDPARTS_MIN = 0,
    NUM_ADDPARTS = 9,
};

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};

enum EShipCabin {
    SHIPCABIN_MIN = 0,
    NUM_SHIPCABIN = 0x1F,
};

enum EShipLoad {
    SHIPLOAD_MIN = 0,
    NUM_SHIPLOAD = 5,
};

enum EShipMast {
    SHIPMAST_MIN = 0,
    NUM_SHIPMAST = 3,
};

enum EPerson {
    INVALID_PERSON = 0xEC,
};
enum ECabinKind { CABINKIND_MAST = 0 };

struct SElementalMenuItem {
    const char* pszText; // +0x00
    int bVisible;         // +0x08
    int bEnabled;         // +0x0C
    int nFlags;           // +0x10
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size");

struct SMenuOption {
    SMenuOption(int nArg1, int nArg2); // 0x140111910
    int m_bDisableCancel;
    int m_nDefaultIndex;
};
static_assert(sizeof(SMenuOption) == 0x08, "SMenuOption size");

struct SShipLoad {
    uint64_t m_qwUnk00;

    int IsValid() const; // 0x1400f89b0 (Fleet.cpp)
};
static_assert(sizeof(SShipLoad) == 8, "SShipLoad size");

class CSelectShipPalam {
public:
    CSelectShipPalam(const EShip* paShip, int nCount, CTown* pTown, int nMode); // 0x140113f30

    int GetTag() const { return m_nTag; }         // 0x140176a70
    void SetTag(int nTag) { m_nTag = nTag; }      // 0x140178290

    const void* m_pShips;  // +0x00
    int m_nShipCount;      // +0x08
    int m_pad0C;           // +0x0C
    void* m_pFleet;        // +0x10
    CTown* m_pTown;        // +0x18
    int m_nMode;           // +0x20
    int m_nTag;            // +0x24
};
static_assert(sizeof(CSelectShipPalam) == 0x28, "CSelectShipPalam size");

class CPerson {
public:
    int GetTotalLevel() const;                       // 0x1401c92a0
    void AddPhysicalExp(uint32_t dwPhysicalExp, BOOL bShowEffect); // 0x1401c8470
};

class CForce {
public:
    uint32_t GetMoney() const;                     // 0x14010a5a0
    void AddMoney(int nDelta);                     // 0x1401064d0
    void SubMoney(uint32_t ulAmount);              // 0x1400aa8d0
};

class CShipBase {
public:
    virtual ~CShipBase();                          // +0x00
    virtual int IsValid() const;                   // +0x08
    virtual const char* GetName() const;           // +0x10
    virtual EShipType GetShipTypeID() const;       // +0x18
    virtual uint32_t GetPrice() const;             // +0x20
    virtual uint8_t GetMastFlags(EShipMast eMast) const; // +0x28
    virtual uint16_t GetEquipFlags() const;        // +0x30
    virtual int GetCabinKind(EShipCabin eCabin) const;  // +0x38
    virtual int GetGunType() const;                // +0x40
    virtual int GetFigureHead() const;             // +0x48
    virtual int GetDurability() const;             // +0x50
    virtual int GetCrew() const;                   // +0x58
    virtual int GetV12() const;                    // +0x60
    virtual int GetV13() const;                    // +0x68
    virtual void SetDurability(int nVal);          // +0x70

    int GetMaxDurability() const;                  // 0x14023f2e0
    int GetMaxCrew() const;                        // 0x14023f260
    BOOL HasEquip(int eEquip) const;               // 0x14023fd30
    BOOL HasMast(int nMast) const;                 // 0x14023fdb0
};

class CShipType : public CShipBase {
};

class CShipObject {
public:
    void AddCrew(int nDelta);                      // 0x14023de30
};

class CShip : public CShipBase {
public:
    struct SShipLoad* GetLoad(int);                // 0x1400f2fc0 (Fleet.cpp)
    void ClearLoad(int);                    // 0x1400fce10 (Fleet.cpp)
    int GetSupply(int nType) const;                // 0x1400a82c0
    void SetSupply(int nType, int nVal);           // 0x1400aa7b0
    void SetCaptainId(int nPersonId);              // 0x1400e7b20
    int GetLoadCount() const;                      // 0x140230090
    void Destroy();                                // 0x140230670
    int GetID() const;                             // 0x140230040
    int GetCaptainID() const;                      // 0x14022fb30
    int GetTownID() const;                         // 0x1400a7a80
    int GetFigureHeadItem() const;                 // 0x14022ff70
    BOOL BuildCopy(int eSrcShip, int eTown);       // 0x14022f880
    void SetName(const char* pszName);             // 0x140231b30
};

class CShipElement {
public:
    CShip* FindFreeShip();                         // 0x14022fca0
};

class CFleet {
public:
    int CompactShips();                                 // 0x1400ee370 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    void DetachShip(int eFleetShip, int eTown);         // 0x1400ef9c0 (Fleet.cpp)
    int GetShipIDs(void* paeShip, int bSkipFlagship, int bSkipBusy); // 0x1400f2310 (Fleet.cpp)
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    int GetSupplies(void* panSupply);                   // 0x1400f4b60 (Fleet.cpp)
    void SetSupplies(int nFood, int nWater, int bAddCurrent); // 0x1400fed90 (Fleet.cpp)
    CShip* GetShip(EFleetShip eShip);       // 0x1400a7f00
};

class CPlayerFleetData {
public:
    EPerson GetFirstCabinPerson(ECabinKind eKind);     // 0x1401dd5c0
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();            // 0x140084870
    CFleet* GetPlayerFleetRaw();              // 0x14009bd40
};

extern int   fn_1400f4de0(void* a1);                              // 0x1400f4de0

class CTownScene {
public:
    int CheckHostile();                            // 0x14026eeb0
    void RefreshView();                            // 0x14026d030
    void PassDays(int nDays);                      // 0x14026b900
    void UpdateView();                             // 0x14026ce60
};

class CDk4Game;
class CDk4Game {
public:
    int GetCurrentFacility() const;                // 0x1400a7e40
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
class CFile {
public:
    virtual ~CFile();
    UINT_PTR Read(void* pBuf, DWORD dwSize, DWORD* pdwResult);        // 0x140048070
    UINT_PTR Write(const void* pBuf, DWORD dwSize, DWORD* pdwResult); // 0x140048430
};

class CSaveDataFile : public CFile {
public:
    uint32_t ReadDword(uint32_t* pVal, DWORD dwVersion);              // 0x140178d10
    uint32_t WriteDword(const uint32_t* pVal, DWORD dwVersion);       // 0x140178de0

    uint32_t m_pad08[2];   // +0x08
    DWORD m_dwDataSize;   // +0x10
    DWORD m_dwChecksum;    // +0x14
    uint32_t m_pad18[4];   // +0x18
    DWORD m_dwVersion;     // +0x28
};

extern CDk4Game g_Dk4Game;                         // 0x1442988f0

extern CFleetElement* GetFleetElement();           // 0x1402a7c30
extern CShipElement* GetShipElement();             // 0x1402a8a80
extern CPerson* GetPerson(int nId);                // 0x14002fdc0
extern CForce* GetPlayerForce();                   // 0x14008c850
extern int GetPlayerPersonIDLocal();               // 0x14009be20
extern CTown* GetCurrentTown();                    // 0x14026dc80
extern ETown GetCurrentTownID();                   // 0x14026dce0
extern CShip* GetShipByID(int eShip);              // 0x1400a8110
extern CShipType* GetShipType(int nId);            // 0x1400bc4a0
extern char* LongToString(int32_t nValue);         // 0x140246370
extern void ShowPostMessageTable(int nPost, const int* panMsg, ...); // 0x140147a10
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);  // 0x140147810
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);    // 0x1401487a0
extern void ShowNarrationMessageId(int nMsgId, ...);                 // 0x1401472a0
extern BOOL ShowYesNoNarrationId(int nMsgId, ...);                   // 0x1401484c0
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOption); // 0x1401443f0
extern int SelectShip(CSelectShipPalam* pParam);                     // 0x14022ebd0
extern int GetDockedShips(EShip* aeDockShip, ETown eTown);           // 0x14011b510
extern void ShowOrganizeLoadView(const SShipLoad* pasInitLoad, int nInitCount, BOOL bInPort); // 0x1401eb160
extern void OpenShipRemodelView(int eShip);                          // 0x1400a8c90
extern int DeckMinInt(int a, int b);                                 // 0x140094060
extern BOOL ShowTextPad(char* pszBuf, int nMaxLen, int nPriority, const POINT* pPos); // 0x14025c6a0

#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())
#define DK4GAME_CUR_FACILITY() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())

static int s_nBuyMenuCursor = 0;                   // 0x14429cbe8
static int s_nMainMenuCursor = 0;                  // 0x14429cbec

// FUNCTION: DK4HD 0x140177020
static CFleet* GetPlayerFleetPtr() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140177060
static CPlayerFleetData* GetPlayerCrewPtr() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1401774c0
static EAddParts& operator++(EAddParts& e) {
    e = (EAddParts)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401774f0
static EFleetShip& operator++(EFleetShip& e) {
    e = (EFleetShip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140177520
static EShip& operator++(EShip& e) {
    e = (EShip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140177550
static EShipCabin& operator++(EShipCabin& e) {
    e = (EShipCabin)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140177580
static EShipLoad& operator++(EShipLoad& e) {
    e = (EShipLoad)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401775b0
static EShipMast& operator++(EShipMast& e) {
    e = (EShipMast)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140177a90
uint8_t fn_140177a90(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x1401789f0
uint8_t fn_1401789f0(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x140178a10
uint16_t fn_140178a10(const int& a1) {
    return (uint16_t)a1;
}

// FUNCTION: DK4HD 0x140178a30
uint16_t fn_140178a30(const int& a1) {
    return (uint16_t)a1;
}

// FUNCTION: DK4HD 0x140178a50
uint8_t fn_140178a50(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x140178a70
uint8_t fn_140178a70(const int& a1) {
    return (uint8_t)a1;
}

// FUNCTION: DK4HD 0x140175ab0
CShipyard::CShipyard() {
}

// FUNCTION: DK4HD 0x140175ae0
CShipyard::~CShipyard() {
}

// FUNCTION: DK4HD 0x140175b70
static CPerson* ApplyCarpenterDiscount(uint32_t* pulCost) {
    EPerson ePerson = GetPlayerCrewPtr()->GetFirstCabinPerson((ECabinKind)0x0D);
    if (ePerson != INVALID_PERSON) {
        CPerson* pPerson = GetPerson(ePerson);
        if (pPerson != NULL && pPerson->GetTotalLevel() >= 25) {
            int nRate = pPerson->GetTotalLevel() / 5;
            static const int c_anMsg[10] = { 0x3A7, -1, 0x3A8, 0x3A9, 0x3AA, 0x3AB, 0x3AC, 0x3AD, 0x3AE, 0 };
            ShowPostMessageTable(0x0D, c_anMsg);
            CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
            ShowPersonMessageId(pMaster, 0x3AF, LongToString(nRate));
            *pulCost -= *pulCost * nRate / 100;
            return pPerson;
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140175cd0
void CShipyard::AutoRepair() {
    uint32_t ulRepairTotalCost = 0;
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerFleetPtr())->GetShip((EFleetShip)eFleetShip);
        if (pShip != NULL && pShip->GetMaxDurability() > pShip->GetDurability()) {
            ulRepairTotalCost += (pShip->GetMaxDurability() - pShip->GetDurability()) * 10;
        }
    }

    if (ulRepairTotalCost > 0 && GetPlayerForce()->GetMoney() >= ulRepairTotalCost) {
        CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(2));
        if (ShowYesNoPersonId(pMaster, 0x3B3, LongToString(ulRepairTotalCost))) {
            for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerFleetPtr())->GetShip((EFleetShip)eFleetShip);
                if (pShip != NULL) {
                    pShip->SetDurability(pShip->GetMaxDurability());
                }
            }

            CPerson* pCarpenter = ApplyCarpenterDiscount(&ulRepairTotalCost);
            ShowPersonMessageId(pMaster, 0x3B2);
            GetPlayerForce()->SubMoney(ulRepairTotalCost);
            m_pTownScene->RefreshView();
            if (pCarpenter != NULL) {
                pCarpenter->AddPhysicalExp(50, 1);
            }
            m_pTownScene->PassDays(1);
        }
    }
}

// FUNCTION: DK4HD 0x140175fd0
void CShipyard::BuyOrderShip() {
    CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(2));
    ShowPersonMessageId(pMaster, 0x3A2);

    int nPage = 1;
    while (DK4GAME_IS_PLAYING()) {
        EShip aeShipTable[NUM_SHIP];
        CShip* pNewShip = GetShipElement()->FindFreeShip();
        if (pNewShip == NULL) {
            ShowNarrationMessageId(0xFE);
            break;
        }

        int nCount = GetOrderShipTable(aeShipTable);
        CSelectShipPalam cSelectShipPalam(aeShipTable, nCount, GetCurrentTown(), 2);
        cSelectShipPalam.SetTag(nPage);
        int nSel = SelectShip(&cSelectShipPalam);
        if (nSel == -1) {
            break;
        }

        nPage = cSelectShipPalam.GetTag();
        CShip* pSrcShip = GetShipByID(aeShipTable[nSel]);
        uint32_t ulPrice = pSrcShip->GetPrice() * 2;
        GetCurrentTown()->ApplyStatePriceRate(&ulPrice);
        if (GetPlayerForce()->GetMoney() < ulPrice) {
            ShowPersonMessageId(pMaster, 0x5C0, LongToString(ulPrice));
        } else {
            int nDays = CalcOrderDays(pSrcShip);
            int bConfirm = 0;
            if (nDays == 0) {
                bConfirm = ShowYesNoPersonId(pMaster, 0x3B5, pSrcShip->GetName());
            } else {
                bConfirm = ShowYesNoPersonId(pMaster, 0x3B4, pSrcShip->GetName(), LongToString(nDays));
            }

            if (bConfirm) {
                RegisterNewShip(pNewShip, pSrcShip->GetID());
                GetPlayerForce()->SubMoney(ulPrice);
                m_pTownScene->PassDays(nDays);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140176390
void CShipyard::BuyStandardShip() {
    CTown* pTown = GetCurrentTown();
    CShip* pNewShip = GetShipElement()->FindFreeShip();
    if (pNewShip == NULL) {
        ShowNarrationMessageId(0xFE);
        return;
    }

    EShipType aeShipTable[NUM_SHIP];
    int nCount = pTown->GetShipTypes(aeShipTable, 4);
    if (nCount == 0) {
        ShowNarrationMessageId(0xFF);
        return;
    }

    CPerson* pMaster = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(2));
    EShip aeFleetShip[NUM_FLEETSHIP];
    if (GetPlayerFleetPtr()->GetShipIDs(aeFleetShip, 0, 1) >= NUM_FLEETSHIP) {
        ShowPersonMessageId(pMaster, 0x3A1);
    }

    CSelectShipPalam cSelectShipPalam(reinterpret_cast<const EShip*>(aeShipTable), nCount, pTown, 2);
    cSelectShipPalam.SetTag(1);

    while (DK4GAME_IS_PLAYING()) {
        int nSel = SelectShip(&cSelectShipPalam);
        if (nSel != -1) {
            CShip* pShip = GetShipByID((EShip)aeShipTable[nSel]);
            uint32_t ulPrice = pShip->GetPrice() * 2;
            pTown->ApplyStatePriceRate(&ulPrice);
            if (GetPlayerForce()->GetMoney() >= ulPrice) {
                if (ShowYesNoNarrationId(0x101)) {
                    GetPlayerForce()->SubMoney(ulPrice);
                    RegisterNewShip(pNewShip, aeShipTable[nSel]);
                    break;
                }
            } else {
                ShowNarrationMessageId(0x100);
            }
        } else {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140176660
void CShipyard::BuyShip() {
    SElementalMenuItem me[3] = {
        { "\x95W\x8f\x80\x91""D\x91\xcc", 1, 1, 0 },
        { "\x93\xc1\x95\xca\x92\x8d\x95\xb6", 0, 1, 0 },
        { "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", 1, 1, 0 },
    };

    EShip aeShip[NUM_SHIP];
    if (GetOrderShipTable(aeShip) > 0) {
        me[1].bVisible = 1;
    }

    SMenuOption sMenuOption(0, 0);
    while (DK4GAME_IS_PLAYING()) {
        s_nBuyMenuCursor = ShowElementalMenu(me, 3, &sMenuOption);
        switch (s_nBuyMenuCursor) {
        case 0:
            BuyStandardShip();
            break;
        case 1:
            BuyOrderShip();
            break;
        default:
            s_nBuyMenuCursor = 0;
            return;
        }
    }
}

// FUNCTION: DK4HD 0x140177960
static void UnloadShipCargo(CShip* pShip) {
    SShipLoad asShipLoad[NUM_SHIPLOAD];
    int nCount = 0;
    for (EShipLoad eShipLoad = SHIPLOAD_MIN; eShipLoad < NUM_SHIPLOAD; ++eShipLoad) {
        if (reinterpret_cast<SShipLoad*>(pShip->GetLoad(eShipLoad))->IsValid()) {
            asShipLoad[nCount] = *reinterpret_cast<SShipLoad*>(pShip->GetLoad(eShipLoad));
            nCount++;
        }
        pShip->ClearLoad(eShipLoad);
    }
    ShowOrganizeLoadView(asShipLoad, nCount, 0);
}

// FUNCTION: DK4HD 0x1401782b0
static void RedistributeSailors(EShip* aeDockShip, int nDockCount, int nSailors) {
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerFleetPtr())->GetShip((EFleetShip)eFleetShip);
        if (pShip != NULL) {
            int nAdd = DeckMinInt(pShip->GetMaxCrew() - pShip->GetCrew(), nSailors);
            reinterpret_cast<CShipObject*>(pShip)->AddCrew(nAdd);
            nSailors -= nAdd;
            if (nSailors <= 0) {
                return;
            }
        }
    }

    for (int i = 0; i < nDockCount && nSailors > 0; i++) {
        CShip* pShip = GetShipByID(aeDockShip[i]);
        int nAdd = DeckMinInt(pShip->GetMaxCrew() - pShip->GetCrew(), nSailors);
        reinterpret_cast<CShipObject*>(pShip)->AddCrew(nAdd);
        nSailors -= nAdd;
    }
}

// FUNCTION: DK4HD 0x1401784d0
static void RedistributeSupplies(EShip* aeDockShip, int nDockCount, int nFood, int nWater) {
    int anBeforeSupply[2];
    int anAfterSupply[2];
    GetPlayerFleetPtr()->GetSupplies(anBeforeSupply);

    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerFleetPtr())->GetShip((EFleetShip)eFleetShip);
        if (pShip != NULL) {
            pShip->SetSupply(0, 0);
            pShip->SetSupply(1, 0);
        }
    }

    GetPlayerFleetPtr()->SetSupplies(nFood, nWater, 1);
    GetPlayerFleetPtr()->GetSupplies(anAfterSupply);
    nFood -= anAfterSupply[0] - anBeforeSupply[0];
    nWater -= anAfterSupply[1] - anBeforeSupply[1];

    for (int i = 0; i < nDockCount && nFood > 0 && nWater > 0; i++) {
        CShip* pShip = GetShipByID(aeDockShip[i]);
        int nMaxSpace = fn_1400f4de0(pShip);
        int nHalf = nMaxSpace / 2;
        int nCurFood = pShip->GetSupply(0);
        int nCurWater = pShip->GetSupply(1);
        if (nCurFood > nHalf && nCurWater < nHalf) {
            int nAdd = DeckMinInt(nHalf - nCurWater, nWater);
            pShip->SetSupply(1, nCurWater + nAdd);
            nWater -= nAdd;
        } else if (nCurFood < nHalf && nCurWater > nHalf) {
            int nAdd = DeckMinInt(nHalf - nCurFood, nFood);
            pShip->SetSupply(0, nCurFood + nAdd);
            nFood -= nAdd;
        } else if (nCurFood < nHalf && nCurWater < nHalf) {
            int nAddWater = DeckMinInt(nHalf - nCurWater, nWater);
            pShip->SetSupply(1, nCurWater + nAddWater);
            nWater -= nAddWater;
            int nAddFood = DeckMinInt(nHalf - nCurFood, nFood);
            pShip->SetSupply(0, nCurFood + nAddFood);
            nFood -= nAddFood;
        }
    }
}

// FUNCTION: DK4HD 0x140176850
static void DisposeSoldShip(CShip* pShip) {
    int nFood = pShip->GetSupply(0);
    int nWater = pShip->GetSupply(1);
    int nSailors = pShip->GetCrew();

    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        if (pShip == reinterpret_cast<CFleet*>(GetPlayerFleetPtr())->GetShip((EFleetShip)eFleetShip)) {
            pShip->SetCaptainId(INVALID_PERSON);
            GetPlayerFleetPtr()->DetachShip(eFleetShip, GetCurrentTownID());
            GetPlayerFleetPtr()->CompactShips();
        }
    }

    if (pShip->GetLoadCount() > 0) {
        UnloadShipCargo(pShip);
    }

    pShip->Destroy();

    EShip aeDockShip[NUM_SHIP];
    int nDockCount = GetDockedShips(aeDockShip, GetCurrentTownID());
    if (nFood > 0 || nWater > 0) {
        RedistributeSupplies(aeDockShip, nDockCount, nFood, nWater);
    }
    if (nSailors > 0) {
        RedistributeSailors(aeDockShip, nDockCount, nSailors);
    }
}

// FUNCTION: DK4HD 0x1401770a0
static int CollectPlayerShipsAtTown(EShip* aeShipTable, ETown eTown, int bIncludeFlagship) {
    for (EShip eShip = SHIP_MIN; eShip < NUM_SHIP; ++eShip) {
        aeShipTable[eShip] = INVALID_SHIP;
    }

    EFleetShip eFleetShip;
    int nCount = 0;
    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        EShip eShip = (EShip)GetPlayerFleetPtr()->GetShipID(eFleetShip);
        if (eShip != INVALID_SHIP) {
            CShip* pShip = GetShipByID(eShip);
            if (pShip != NULL) {
                if (bIncludeFlagship || pShip->GetCaptainID() != GetPlayerPersonIDLocal()) {
                    aeShipTable[nCount] = eShip;
                    nCount++;
                }
            }
        }
    }

    int nFleetCount = nCount;
    for (EShip eShip = SHIP_MIN; eShip < (EShip)0x64; ++eShip) {
        CShip* pShip = GetShipByID(eShip);
        if (pShip != NULL && pShip->IsValid() && (ETown)pShip->GetTownID() == eTown) {
            int bDup = 0;
            for (int i = 0; i < nFleetCount; i++) {
                if (aeShipTable[i] == eShip) {
                    bDup = 1;
                    break;
                }
            }
            if (!bDup) {
                aeShipTable[nCount] = eShip;
                nCount++;
            }
        }
    }

    return nCount;
}

// FUNCTION: DK4HD 0x140176a90
int CShipyard::GetOrderShipTable(EShip* aeShipTable) {
    int nOut = 0;
    EShip aeMyShip[NUM_SHIP];
    int nMyCount = CollectPlayerShipsAtTown(aeMyShip, GetCurrentTownID(), 1);
    EShipType aeBuyShip[NUM_SHIP];
    int nBuyCount = GetCurrentTown()->GetShipTypes(aeBuyShip, 4);

    for (int i = 0; i < nMyCount; i++) {
        CShip* pMyShip = GetShipByID(aeMyShip[i]);
        if (pMyShip != NULL) {
            for (int j = 0; j < nBuyCount; j++) {
                if (pMyShip->GetShipTypeID() == GetShipByID((EShip)aeBuyShip[j])->GetShipTypeID()) {
                    aeShipTable[nOut] = aeMyShip[i];
                    nOut++;
                    break;
                }
            }
        }
    }
    return nOut;
}

// FUNCTION: DK4HD 0x140176ce0
int CShipyard::CalcOrderDays(CShip* pShip) {
    int nDays = 0;
    CShipBase* pBase = GetShipType(pShip->GetShipTypeID());

    for (EShipMast eShipMast = SHIPMAST_MIN; eShipMast < NUM_SHIPMAST; ++eShipMast) {
        if (pShip->HasMast(eShipMast) && pShip->GetMastFlags(eShipMast) != pBase->GetMastFlags(eShipMast)) {
            nDays += 2;
            break;
        }
    }

    for (EAddParts eAddParts = ADDPARTS_MIN; eAddParts < NUM_ADDPARTS; ++eAddParts) {
        if (pShip->HasEquip(eAddParts) && !pBase->HasEquip(eAddParts)) {
            nDays++;
        }
    }

    int bCabinDiff1 = 0;
    int bCabinDiff2 = 0;
    for (EShipCabin eShipCabin = SHIPCABIN_MIN; eShipCabin < NUM_SHIPCABIN; ++eShipCabin) {
        int nCur = pShip->GetCabinKind(eShipCabin);
        int nDef = pBase->GetCabinKind(eShipCabin);
        if (nCur >= 7 && nCur < 12) {
            if (nCur != nDef) {
                bCabinDiff1 = 1;
            }
        } else if (nCur >= 12 && nCur < 21) {
            if (nCur != nDef) {
                bCabinDiff2 = 1;
            }
        }
    }
    if (bCabinDiff1) {
        nDays += 2;
    }
    if (bCabinDiff2) {
        nDays += 2;
    }

    if (pShip->GetGunType() != pBase->GetGunType()) {
        nDays++;
    }
    return nDays;
}

// FUNCTION: DK4HD 0x140177370
uint32_t CShipyard::GetDamagedShips(CFleet* pFleet, EShip* aeShip) {
    if (pFleet == NULL) {
        return 0;
    }

    int nCount = 0;
    for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        EShip eShip = (EShip)pFleet->GetShipID(eFleetShip);
        if (eShip != INVALID_SHIP) {
            CShip* pShip = GetShipByID(eShip);
            if (pShip != NULL && pShip->GetMaxDurability() > pShip->GetDurability()) {
                aeShip[nCount] = eShip;
                nCount++;
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401775e0
void CShipyard::Enter(CTownScene* pTownScene) {
    m_pTownScene = pTownScene;
    if (m_pTownScene->CheckHostile()) {
        return;
    }

    AutoRepair();

    SElementalMenuItem me[6] = {
        { "\x8dw\x93\xfc", 1, 1, 0 },
        { "\x94\x84\x8bp", 1, 1, 0 },
        { "\x8f""C\x97\x9d", 1, 1, 0 },
        { "\x89\xfc\x91\xa2", 1, 1, 0 },
        { "\x83h\x83""b\x83N", 1, 1, 0 },
        { "\x91\xa2\x91""D\x8f\x8a\x82\xf0\x8fo\x82\xe9", 1, 1, 0 },
    };

    SMenuOption sMenuOption(0, 0);
    while (DK4GAME_IS_PLAYING()) {
        s_nMainMenuCursor = ShowElementalMenu(me, 6, &sMenuOption);
        switch (s_nMainMenuCursor) {
        case 0:
            BuyShip();
            break;
        case 1:
            SellShip();
            break;
        case 2:
            RepairShip();
            break;
        case 3:
            RemodelShip();
            break;
        case 4: {
            CMpDock cDock;
            cDock.Enter(m_pTownScene);
            break;
        }
        case 5:
            s_nMainMenuCursor = 0;
            return;
        }
    }
}

// FUNCTION: DK4HD 0x140177ab0
void CShipyard::RemodelShip() {
    CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    EShip aeShipTable[NUM_SHIP];
    int nCount = CollectPlayerShipsAtTown(aeShipTable, GetCurrentTownID(), 1);

    while (DK4GAME_IS_PLAYING()) {
        ShowPersonMessageId(pMaster, 0x5D7);
        CSelectShipPalam cSelectShipPalam(aeShipTable, nCount, NULL, 0);
        int nSel = SelectShip(&cSelectShipPalam);
        if (nSel != -1) {
            EShip eShip = aeShipTable[nSel];
            if (eShip != INVALID_SHIP) {
                CShip* pShip = GetShipByID(eShip);
                if (pShip->GetFigureHeadItem() == 0x79) {
                    ShowPersonMessageId(pMaster, 0x5F0);
                    continue;
                }
            }
            OpenShipRemodelView(eShip);
        } else {
            break;
        }
        m_pTownScene->RefreshView();
    }
}

// FUNCTION: DK4HD 0x140177cb0
void CShipyard::RepairShip() {
    CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    EShip aeShipTable[NUM_FLEETSHIP];
    int nCount = GetDamagedShips(GetPlayerFleetPtr(), aeShipTable);
    if (nCount == 0) {
        ShowPersonMessageId(pMaster, 0x3A6);
        return;
    }

    CSelectShipPalam cSelectShipPalam(aeShipTable, nCount, NULL, 0);
    cSelectShipPalam.SetTag(1);
    int nSel = SelectShip(&cSelectShipPalam);
    if (nSel != -1) {
        CShip* pShip = GetShipByID(aeShipTable[nSel]);
        uint32_t ulRepairCost = (pShip->GetMaxDurability() - pShip->GetDurability()) * 10;
        CPerson* pCarpenter = ApplyCarpenterDiscount(&ulRepairCost);
        if (GetPlayerForce()->GetMoney() < ulRepairCost) {
            ShowPersonMessageId(pMaster, 0x3B0, LongToString(ulRepairCost));
        } else if (ShowYesNoPersonId(pMaster, 0x3B1, LongToString(ulRepairCost))) {
            pShip->SetDurability(pShip->GetMaxDurability());
            if (pCarpenter != NULL) {
                pCarpenter->AddPhysicalExp(50, 1);
            }
            ShowPersonMessageId(pMaster, 0x3B2);
            GetPlayerForce()->SubMoney(ulRepairCost);
            m_pTownScene->PassDays(1);
        }
    }
}

// FUNCTION: DK4HD 0x140177fd0
void CShipyard::SellShip() {
    CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(2));
    EShip aeShipTable[NUM_SHIP];
    int nPage = 1;
    while (DK4GAME_IS_PLAYING()) {
        int nCount = CollectPlayerShipsAtTown(aeShipTable, GetCurrentTownID(), 0);
        if (nCount <= 0) {
            ShowNarrationMessageId(0x103);
            break;
        }

        ShowPersonMessageId(pMaster, 0x3A4);
        CSelectShipPalam cSelectShipPalam(aeShipTable, nCount, GetCurrentTown(), 1);
        cSelectShipPalam.SetTag(nPage);
        int nSel = SelectShip(&cSelectShipPalam);
        if (nSel == -1) {
            break;
        }

        nPage = cSelectShipPalam.GetTag();
        CShip* pShip = GetShipByID(aeShipTable[nSel]);
        uint32_t ulPrice = pShip->GetPrice();
        switch (GetCurrentTown()->GetState()) {
        case TOWNSTATE_BOOM:
            ulPrice = ulPrice * 12 / 10;
            break;
        case TOWNSTATE_BUST:
            ulPrice = ulPrice * 8 / 10;
            break;
        }

        if (ShowYesNoPersonId(pMaster, 0x3A5)) {
            GetPlayerForce()->AddMoney(ulPrice);
            DisposeSoldShip(pShip);
            m_pTownScene->UpdateView();
        }
    }
}

// FUNCTION: DK4HD 0x140178a90
void CShipyard::RegisterNewShip(CShip* pShip, int eShipTypeOrShip) {
    pShip->BuildCopy(eShipTypeOrShip, GetCurrentTownID());
    pShip->SetName(GetShipType(pShip->GetShipTypeID())->GetName());

    char szShipName[19];
    lstrcpyA(szShipName, pShip->GetName());
    while (DK4GAME_IS_PLAYING()) {
        ShowTextPad(szShipName, 18, 0x191, NULL);
        if (lstrlenA(szShipName) > 0) {
            if (ShowYesNoNarrationId(0x136, szShipName)) {
                pShip->SetName(szShipName);
                break;
            }
        } else {
            ShowNarrationMessageId(0x102);
        }
    }

    EShip aeDummyShip[NUM_FLEETSHIP];
    if (GetPlayerFleetPtr()->GetShipIDs(aeDummyShip, 0, 1) < NUM_FLEETSHIP) {
        GetPlayerFleetPtr()->AddShip(pShip->GetID(), 6);
    } else {
        CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
        ShowPersonMessageId(pMaster, 0x3A3);
    }
    m_pTownScene->UpdateView();
}

// FUNCTION: DK4HD 0x140178d10
uint32_t CSaveDataFile::ReadDword(uint32_t* pVal, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        BOOL bRet = (BOOL)CFile::Read(pVal, sizeof(uint32_t), &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pVal;
        return bRet;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140178de0
uint32_t CSaveDataFile::WriteDword(const uint32_t* pVal, DWORD dwVersion) {
    if (dwVersion <= m_dwVersion) {
        DWORD dwResultSize;
        BOOL bRet = (BOOL)CFile::Write(pVal, sizeof(uint32_t), &dwResultSize);
        m_dwDataSize += dwResultSize;
        m_dwChecksum += *pVal;
        return bRet;
    }
    return TRUE;
}
