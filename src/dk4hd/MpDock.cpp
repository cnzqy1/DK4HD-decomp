#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429c9f8
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "MpDock.h"

#include "Base/BaseTypes.h"
#include "Town.h"

enum EFleet {
    FLEET_PROXY_MIN = 0x3F,
    NUM_FLEET       = 0x45,
    INVALID_FLEET   = 0x46,
};

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};

enum EPerson {
    PERSON_MIN     = 0,
    NUM_PERSON     = 0xEB,
    INVALID_PERSON = 0xEC,
};

enum EShip {
    NUM_SHIP     = 0xCF,
    INVALID_SHIP = 0xD0,
};

enum ECabinKind {
    INVALID_CABINKIND = 0x18,
};
enum EShipCabin { SHIPCABIN_MIN = 0 };
enum ESkill { SKILL_MIN = 0 };
enum EMemberFlag { MEMBERFLAG_0 = 0 };

template <typename E, typename T>
struct TBitFlag {
    T m_val;
};

struct SElementalMenuItem {
    const char* m_pszText;
    int m_bVisible;
    int m_bEnabled;
    int m_nFlags;
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size must be 0x18");

struct SMenuOption;

struct SDockByteValA {
    uint8_t m_byVal;
    int Get() const;
};

struct SDockByteValB {
    uint8_t m_byVal;
    int Get() const;
};

struct SDockByteValC {
    uint8_t m_byVal;
    int Get() const;
};

struct SDockByteValD {
    uint8_t m_byVal;
    int Get() const;
};

class CDk4Game {
public:
    int GetScenario() const; // 0x14002ff40
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
class CPerson {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;     // slot 2 (+0x10)
    virtual int GetNameLength() const;
    virtual int IsValid() const;             // slot 4 (+0x20)
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual const char* GetShortName() const; // slot 8 (+0x40)
    virtual const char* GetFullName() const;  // slot 9 (+0x48)

    EForce GetForce() const;                 // 0x1401c8ef0
    int GetSkillWithCabin(ESkill eSkill, ECabinKind eCabin) const; // 0x1401ca2c0
};

class CForce {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;             // slot 4 (+0x20)

    void AddMoney(int nDelta);               // 0x1401064d0
    uint32_t GetMoney() const;               // 0x14010a5a0
    void SubMoney(uint32_t ulAmount);        // 0x1400aa8d0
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
    virtual void vfunc_50();
    virtual void vfunc_58();
    virtual void vfunc_60();
    virtual void vfunc_68();
    virtual void vfunc_70();
    virtual void vfunc_78();
    virtual void vfunc_80();
    virtual EShip GetShipID() const;         // slot 17 (+0x88)

    int GetCaptainID() const;                // 0x14022fb30
    void SetCaptainId(int nPersonId);        // 0x1400e7b20
};

struct SLocalFleet {
    int GetExpense() const;                  // 0x140105a10
    int GetInvest() const;                   // 0x140105a30
    int GetIncome() const;                   // 0x140105a50
};

class CFleet {
public:
    int CompactShips();                                 // 0x1400ee370 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    void DetachShip(int eFleetShip, int eTown);         // 0x1400ef9c0 (Fleet.cpp)
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetShipIDs(void* paeShip, int bSkipFlagship, int bSkipBusy); // 0x1400f2310 (Fleet.cpp)
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;             // slot 4 (+0x20)

    int GetLeaderPersonId() const;           // 0x1400be480
    CShip* GetShip(EFleetShip eShip); // 0x1400a7f00
    int GetOrder() const;                    // 0x1400c4dc0
};

class CPlayerFleetData {
public:
    EShipCabin FindEmptyCabin(ECabinKind eKind);                                          // 0x1401dd7f0
    int CollectMembers(uint8_t cFlags, EPerson* paPerson, ECabinKind* paCabin);           // 0x1401dde70 (PersonInformationView.cpp)
    EShipCabin FindPersonCabin(EPerson ePerson);                                      // 0x1401defe0
    void ResetCabins();                                                               // 0x1401dfc60
    void ClearCabin(EShipCabin eCabin);                                               // 0x1401dfd20
    void SetCabinPerson(EShipCabin eCabin, EPerson ePerson);                          // 0x1401e0280
};

class CFleetElement {
public:
    struct SLocalFleet* GetLocalFleet(int);        // 0x1400f4020 (Fleet.cpp)
    CPlayerFleetData* GetPlayerFleet();                                 // 0x140084870
    CFleet* GetPlayerFleetRaw();                                   // 0x14009bd40
};

extern int   fn_1400ee5a0(void* a1, int a2, int a3);                    // 0x1400ee5a0
extern int   fn_1400ef490(void* a1, int a2);                            // 0x1400ef490
extern int   fn_1400f19b0(void* a1);                                    // 0x1400f19b0
extern int   fn_1400f3f50(int a1);                                      // 0x1400f3f50

class CTownScene {
public:
    void UpdateView();                                                  // 0x14026ce60
    void RefreshView();                                                 // 0x14026d030
    int CheckHostile();                                                 // 0x14026eeb0
};

// External globals
extern CDk4Game g_Dk4Game;                                              // 0x1442988f0

// External helpers
extern ETown GetCurrentTownID();                                        // 0x14026dce0
extern CFleetElement* GetFleetElement();                                // 0x1402a7c30
extern CForce* GetPlayerForce();                                        // 0x14008c850
extern int GetPlayerForceIdHelper();                                    // 0x1400c6090
extern CPerson* GetPlayerPersonLocal();                                 // 0x14009bde0
extern int GetPlayerPersonIDLocal();                                    // 0x14009be20
extern CPerson* GetPerson(int nId);                                     // 0x14002fdc0
extern CShip* GetShipByID(int eShip);                                   // 0x1400a8110
extern CFleet* GetFleet(int nId);                                       // 0x1400bbb60
extern EFleet GetPersonFleet(EPerson ePerson);                          // 0x1401c89c0
extern void ShowNarrationMessageId(int nMsgId, ...);                    // 0x1401472a0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);     // 0x140147810
extern BOOL ShowYesNoNarrationId(int nMsgId, ...);                      // 0x1401484c0
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOpt); // 0x1401443f0
extern BOOL ShipChange();                                               // 0x140234300
extern BOOL ChangeFormation();                                          // 0x1402343c0
extern BOOL ChangeProxyFleet(CPerson* pPerson, int* paShip, int nArg);  // 0x140234480
extern int SelectFleetShip(int nTag, int nFilter);                      // 0x14022eaa0
extern EPerson SelectPerson(EPerson* pePerson, int nPersonNum, int nSortType, BOOL bEnableEquip, int nPriority); // 0x1401dba40
extern int SelectFleet(const int* paeFleet, int nCount, int nPriority); // 0x14021c090
extern int GetDockedShips(EShip* aeShip, ETown eTown);                  // 0x14011b510
extern void CommandFleetOnRouteMap(int eFleet, BOOL bCancelable);       // 0x1401f7360
extern void ShowFleetInformationView(int eFleet, BOOL bAllowCommand, const POINT* pPos, int nPriority); // 0x140104970

#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())

int IsGenericCaptain(EPerson ePerson);                                  // 0x140154ca0

static int CanBeCaptain(EPerson ePerson, int bAllowPlayer, int nMinAbility);
static int CheckPersonCanBeCaptain(EPerson ePerson);
static void RestorePosts(EPerson* aePerson, ECabinKind* aeCabinKind, int nCount);
static int CollectCaptainCandidates(EPerson* aePerson, int bAllowPlayer, int nMinAbility);
static int CollectTownProxyFleets(ETown eTown, EFleet* aeFleet);
static CFleet* GetPlayerFleet();
static CPlayerFleetData* GetPlayerFleetData();
static int GetSpecialRefusalType(EPerson ePerson);
static EFleet& operator++(EFleet& e);
static EFleetShip& operator++(EFleetShip& e);
static EPerson& operator++(EPerson& e);
static EFleet SelectTownProxyFleet(ETown eTown, int nMode);
static void SelectCaptainForShip(EPerson* aeCandidates, int nCount, CShip* pShip);

// FUNCTION: DK4HD 0x140154160
CMpDock::CMpDock() {
}

// FUNCTION: DK4HD 0x140154190
CMpDock::~CMpDock() {
}

// FUNCTION: DK4HD 0x140154220
void CMpDock::AppointCaptain() {
    EPerson aeCaptainCandidatePerson[NUM_PERSON];
    int nCount = CollectCaptainCandidates(aeCaptainCandidatePerson, 1, 80);
    while (DK4GAME_IS_PLAYING() && nCount > 0) {
        ShowNarrationMessageId(0x105);
        EShip eShip = (EShip)SelectFleetShip(1, 1);
        if (eShip != INVALID_SHIP) {
            CShip* pShip = GetShipByID(eShip);
            if (pShip != NULL) {
                SelectCaptainForShip(aeCaptainCandidatePerson, nCount, pShip);
            }
        } else {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140154370
static int CanBeCaptain(EPerson ePerson, int bAllowPlayer, int nMinAbility) {
    if (ePerson == (EPerson)GetPlayerPersonIDLocal()) {
        return bAllowPlayer;
    } else {
        CPerson* pPerson = GetPerson(ePerson);
        if (pPerson != NULL &&
            pPerson->GetSkillWithCabin((ESkill)1, (ECabinKind)5) >= nMinAbility &&
            GetPersonFleet(ePerson) == INVALID_FLEET) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140154420
static int CheckPersonCanBeCaptain(EPerson ePerson) {
    EPerson ePlayer = (EPerson)GetPlayerPersonIDLocal();
    if (ePerson == ePlayer) {
        ShowNarrationMessageId(0x108);
        if (!ShowYesNoNarrationId(0x109)) {
            return 0;
        }
    } else {
        switch (GetSpecialRefusalType(ePerson)) {
        case 0:
            ShowPersonMessageId(GetPerson(ePerson), 0x3B8);
            break;
        case 1:
            ShowPersonMessageId(GetPerson(ePerson), 0x3BA);
            break;
        case 2:
            ShowPersonMessageId(GetPerson(ePerson), 0x3BB);
            break;
        case 3:
            ShowPersonMessageId(GetPerson(ePerson), 0x3B9, GetPlayerPersonLocal()->GetShortName());
            break;
        case 4:
            ShowPersonMessageId(GetPerson(ePerson), 0x3BC);
            break;
        case 5:
            ShowPersonMessageId(GetPerson(ePerson), 0x3C3);
            break;
        case 6:
            ShowPersonMessageId(GetPerson(ePerson), 0x3C9);
            break;
        case 7:
            ShowPersonMessageId(GetPerson(ePerson), 0x3C5);
            break;
        case 8:
            ShowPersonMessageId(GetPerson(ePerson), 0x3C6);
            break;
        case 9:
            ShowPersonMessageId(GetPerson(ePerson), 0x3C7);
            break;
        case 10:
            ShowPersonMessageId(GetPerson(ePerson), 0x3C8);
            break;
        case 11:
            ShowPersonMessageId(GetPerson(ePerson), 0x3C4);
            break;
        default:
            return 1;
        }
        return 0;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1401546d0
static void RestorePosts(EPerson* aePerson, ECabinKind* aeCabinKind, int nCount) {
    CPlayerFleetData* pData = GetPlayerFleetData();
    pData->ResetCabins();
    for (int i = 0; i < nCount; i++) {
        if (aeCabinKind[i] != INVALID_CABINKIND) {
            EShipCabin nPost = pData->FindEmptyCabin(aeCabinKind[i]);
            if (nPost != 0x20 && (EPerson)GetPlayerPersonIDLocal() != aePerson[i]) {
                pData->SetCabinPerson(nPost, aePerson[i]);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401547d0
int SDockByteValA::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1401547f0
static int CollectCaptainCandidates(EPerson* aePerson, int bAllowPlayer, int nMinAbility) {
    int nCount = 0;
    for (EPerson ePerson = PERSON_MIN; ePerson < NUM_PERSON; ++ePerson) {
        CPerson* pPerson = GetPerson(ePerson);
        if (pPerson->IsValid() &&
            pPerson->GetForce() == (EForce)GetPlayerForceIdHelper() &&
            CanBeCaptain(ePerson, bAllowPlayer, nMinAbility)) {
            aePerson[nCount] = ePerson;
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140154910
static int CollectTownProxyFleets(ETown eTown, EFleet* aeFleet) {
    int nCount = 0;
    for (EFleet eFleet = FLEET_PROXY_MIN; eFleet < NUM_FLEET; ++eFleet) {
        CFleet* pFleet = GetFleet(eFleet);
        if (pFleet != NULL &&
            pFleet->IsValid() &&
            (ETown)pFleet->GetTownID() == eTown &&
            pFleet->GetLeaderPersonId() < 0x27) {
            aeFleet[nCount] = eFleet;
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140154a10
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140154a50
static CPlayerFleetData* GetPlayerFleetData() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140154a90
static int GetSpecialRefusalType(EPerson ePerson) {
    switch (ePerson) {
    case 8:
        return 0;
    case 19:
        if (g_Dk4Game.GetScenario() == 1) {
            return 1;
        }
        break;
    case 27:
        return 2;
    case 12:
        return 3;
    case 13:
        if (g_Dk4Game.GetScenario() == 3) {
            return 4;
        }
        break;
    case 31:
        return 5;
    case 38:
        return 6;
    case 32:
        return 7;
    case 33:
        return 8;
    case 34:
        return 9;
    case 35:
        return 10;
    case 36:
        return 11;
    }
    return 12;
}

// FUNCTION: DK4HD 0x140154c10
static EFleet& operator++(EFleet& e) {
    e = static_cast<EFleet>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140154c40
static EFleetShip& operator++(EFleetShip& e) {
    e = static_cast<EFleetShip>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140154c70
static EPerson& operator++(EPerson& e) {
    e = static_cast<EPerson>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140154ca0
int IsGenericCaptain(EPerson ePerson) {
    return (ePerson >= 0xA7 && ePerson <= 0xAF) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140154d00
void CMpDock::CreateProxyFleet() {
    EPerson aePersonTable[NUM_PERSON];
    int nCount = CollectCaptainCandidates(aePersonTable, 0, 150);
    if (GetPlayerForce()->GetMoney() < 100000) {
        ShowNarrationMessageId(0x10C);
        return;
    }
    EFleet eProxyFleet = (EFleet)fn_1400f19b0(GetFleetElement());
    if (eProxyFleet == INVALID_FLEET) {
        ShowNarrationMessageId(0x10D);
        return;
    }

    EShip aeProxyShip[NUM_FLEETSHIP];
    EFleetShip eFleetShip;
    while (DK4GAME_IS_PLAYING()) {
        ShowNarrationMessageId(0x10F);
        EPerson eCommander = SelectPerson(aePersonTable, nCount, 3, 0, 0x191);
        if (eCommander == INVALID_PERSON) {
            return;
        }
        if (CheckPersonCanBeCaptain(eCommander)) {
            CPerson* pPerson = GetPerson(eCommander);
            if (ShowYesNoNarrationId(0x110, pPerson->GetShortName(), pPerson->GetFullName())) {
                while (DK4GAME_IS_PLAYING()) {
                    ShowNarrationMessageId(0x10E);
                    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                        aeProxyShip[eFleetShip] = INVALID_SHIP;
                    }
                    if (ChangeProxyFleet(pPerson, reinterpret_cast<int*>(aeProxyShip), 1)) {
                        EShipCabin nPost = GetPlayerFleetData()->FindPersonCabin(eCommander);
                        if (nPost != 0x20) {
                            GetPlayerFleetData()->ClearCabin(nPost);
                        } else {
                            for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                                CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerFleet())->GetShip((EFleetShip)eFleetShip);
                                if (pShip != NULL && (EPerson)pShip->GetCaptainID() == eCommander) {
                                    pShip->SetCaptainId(INVALID_PERSON);
                                    break;
                                }
                            }
                        }

                        CFleet* pProxyFleet = GetFleet(eProxyFleet);
                        fn_1400ee5a0(pProxyFleet, eCommander, GetCurrentTownID());
                        for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                            if (aeProxyShip[eFleetShip] != INVALID_SHIP) {
                                pProxyFleet->AddShip(aeProxyShip[eFleetShip], eFleetShip);
                            }
                        }
                        pProxyFleet->CompactShips();

                        while (DK4GAME_IS_PLAYING()) {
                            CommandFleetOnRouteMap(eProxyFleet, 0);
                            if (reinterpret_cast<const CFleet*>(pProxyFleet)->GetOrder() != 11) {
                                break;
                            }
                            ShowNarrationMessageId(0x113);
                        }
                        GetPlayerForce()->SubMoney(100000);
                        m_pTownScene->UpdateView();
                        return;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401551e0
void CMpDock::Enter(CTownScene* pTownScene) {
    m_pTownScene = pTownScene;
    if (m_pTownScene->CheckHostile()) {
        return;
    }

    while (DK4GAME_IS_PLAYING()) {
        switch (SelectMenu()) {
        case 0: {
            EPerson aePerson[NUM_PERSON];
            ECabinKind aeCabinKind[NUM_PERSON];
            int nCount = GetPlayerFleetData()->CollectMembers(0x0F, aePerson, aeCabinKind);
            if (ShipChange()) {
                RestorePosts(aePerson, aeCabinKind, nCount);
            }
            break;
        }
        case 1:
            AppointCaptain();
            break;
        case 2: {
            EPerson aePerson[NUM_PERSON];
            ECabinKind aeCabinKind[NUM_PERSON];
            int nCount = GetPlayerFleetData()->CollectMembers(0x0F, aePerson, aeCabinKind);
            if (ChangeFormation()) {
                RestorePosts(aePerson, aeCabinKind, nCount);
            }
            break;
        }
        case 3:
            CreateProxyFleet();
            break;
        case 4:
            OrganizeProxyFleet();
            break;
        case 5:
            DisbandProxyFleet();
            break;
        case 6:
            return;
        }
    }
}

// FUNCTION: DK4HD 0x140155440
void CMpDock::OrganizeProxyFleet() {
    EFleet eProxyFleet = SelectTownProxyFleet(GetCurrentTownID(), 0);
    if (eProxyFleet == INVALID_FLEET) {
        return;
    }
    CFleet* pProxyFleet = GetFleet(eProxyFleet);
    pProxyFleet->CompactShips();

    EFleetShip eFleetShip;
    EShip aeProxyShip[NUM_FLEETSHIP];
    for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
        aeProxyShip[eFleetShip] = (EShip)pProxyFleet->GetShipID(eFleetShip);
    }

    if (ChangeProxyFleet(reinterpret_cast<CPerson*>(pProxyFleet->GetLeaderPerson()), reinterpret_cast<int*>(aeProxyShip), 0)) {
        ETown eTown = GetCurrentTownID();
        for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            EShip eCurShip = (EShip)pProxyFleet->GetShipID(eFleetShip);
            if (eCurShip != INVALID_SHIP) {
                pProxyFleet->DetachShip(eFleetShip, eTown);
            }
        }
        for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            if (aeProxyShip[eFleetShip] != INVALID_SHIP) {
                pProxyFleet->AddShip(aeProxyShip[eFleetShip], eFleetShip);
            }
        }
        pProxyFleet->CompactShips();
        if (ShowYesNoNarrationId(0x114)) {
            CommandFleetOnRouteMap(eProxyFleet, 1);
        }
    }
}

// FUNCTION: DK4HD 0x140155660
int SDockByteValB::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140155680
int SDockByteValC::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1401556a0
void CMpDock::DisbandProxyFleet() {
    EFleet eProxyFleet = SelectTownProxyFleet(GetCurrentTownID(), 1);
    if (eProxyFleet == INVALID_FLEET) {
        return;
    }
    CFleet* pProxyFleet = GetFleet(eProxyFleet);
    if (pProxyFleet != NULL) {
        SLocalFleet* pReport = reinterpret_cast<SLocalFleet*>(GetFleetElement()->GetLocalFleet(fn_1400f3f50(eProxyFleet)));
        int nDiff = pReport->GetIncome() - pReport->GetExpense() - pReport->GetInvest() + 100000;
#pragma warning(push)
#pragma warning(disable: 4296)
        if (GetPlayerForce()->GetMoney() + nDiff < 0) {
#pragma warning(pop)
            ShowNarrationMessageId(0x115);
            return;
        }
        ShowFleetInformationView(eProxyFleet, 0, NULL, 0x191);
        if (ShowYesNoNarrationId(0x116)) {
            ShowNarrationMessageId(0x117);
            fn_1400ef490(pProxyFleet, GetCurrentTownID());
            GetPlayerForce()->AddMoney(nDiff);
            m_pTownScene->RefreshView();
        }
    }
}

// FUNCTION: DK4HD 0x140155830
CMpDock::EDockMenu CMpDock::SelectMenu() {
    SElementalMenuItem me[7] = {
        { "\x91""D\x82\xcc\x93\xfc\x82\xea\x91\xd6\x82\xa6", 1, 1, 0 },
        { "\x8a\xcd\x92\xb7\x94""C\x96\xbd", 1, 1, 0 },
        { "\x91\xe0\x97\xf1\x95\xcf\x8dX", 1, 1, 0 },
        { "\x92n\x95\xfb\x8a\xcd\x91\xe0\x8d\xec\x90\xac", 1, 1, 0 },
        { "\x92n\x95\xfb\x8a\xcd\x91\xe0\x95\xd2\x90\xac", 1, 1, 0 },
        { "\x92n\x95\xfb\x8a\xcd\x91\xe0\x89\xf0\x8eU", 1, 1, 0 },
        { "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", 1, 1, 0 },
    };

    EShip aeShipDummy[NUM_SHIP];
    int nFleetShips = GetPlayerFleet()->GetShipIDs(aeShipDummy, 0, 1);
    if (nFleetShips <= 1) {
        me[1].m_bVisible = 0;
        me[2].m_bVisible = 0;
    }

    EPerson aePersonDummy[NUM_PERSON];
    int nCandidates = CollectCaptainCandidates(aePersonDummy, 0, 150);
    int nDockedShips = GetDockedShips(aeShipDummy, GetCurrentTownID());
    me[3].m_bVisible = (nCandidates > 0 && nDockedShips > 0) ? 1 : 0;
    if (!GetPlayerForce()->IsValid()) {
        me[3].m_bVisible = 0;
    }

    EFleet aeFleetDummy[6];
    int nProxyCount = CollectTownProxyFleets(GetCurrentTownID(), aeFleetDummy);
    if (nProxyCount == 0) {
        me[4].m_bVisible = 0;
        me[5].m_bVisible = 0;
    }

    return static_cast<EDockMenu>(ShowElementalMenu(me, 7, NULL));
}

// FUNCTION: DK4HD 0x140155bd0
static EFleet SelectTownProxyFleet(ETown eTown, int nMode) {
    EFleet aeProxyFleetIndex[6];
    int nCount = 0;
    nCount = CollectTownProxyFleets(eTown, aeProxyFleetIndex);
    if (nCount > 0) {
        int nMsgId = 0x111;
        switch (nMode) {
        case 0:
            nMsgId = 0x111;
            break;
        case 1:
            nMsgId = 0x112;
            break;
        }
        ShowNarrationMessageId(nMsgId);
        int nSel = SelectFleet(reinterpret_cast<const int*>(aeProxyFleetIndex), nCount, 0x191);
        if (nSel != -1) {
            return aeProxyFleetIndex[nSel];
        }
    }
    return INVALID_FLEET;
}

// FUNCTION: DK4HD 0x140155d00
static void SelectCaptainForShip(EPerson* aeCandidates, int nCount, CShip* pShip) {
    CFleet* pFleet = GetPlayerFleet();
    EFleetShip eFleetShip;
    EPerson aePerson[NUM_PERSON];
    ECabinKind aeCabinKind[NUM_PERSON];
    int nPostCount = GetPlayerFleetData()->CollectMembers(0x0F, aePerson, aeCabinKind);
    POINT posSelect = UiLayout::inset;
    (void)posSelect;

    while (DK4GAME_IS_PLAYING()) {
        ShowNarrationMessageId(0x107);
        EPerson eCaptain = SelectPerson(aeCandidates, nCount, 3, 0, 0x191);
        if (eCaptain == INVALID_PERSON) {
            if (!IsGenericCaptain((EPerson)pShip->GetCaptainID())) {
                if (!ShowYesNoNarrationId(0x10A)) {
                    return;
                }
            } else {
                ShowNarrationMessageId(0x106);
            }
            pShip->SetCaptainId(INVALID_PERSON);
            return;
        } else if (CheckPersonCanBeCaptain(eCaptain)) {
            for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                CShip* pCurShip = reinterpret_cast<CFleet*>(pFleet)->GetShip((EFleetShip)eFleetShip);
                if (pCurShip != NULL && (EPerson)pCurShip->GetCaptainID() == eCaptain) {
                    pCurShip->SetCaptainId(INVALID_PERSON);
                    break;
                }
            }

            int bIsPlayer = 0;
            if ((EPerson)GetPlayerPersonIDLocal() == eCaptain) {
                bIsPlayer = 1;
            }
            CPlayerFleetData* pData = GetPlayerFleetData();
            EShipCabin nPost = pData->FindPersonCabin(eCaptain);
            if (nPost != 0x20) {
                pData->ClearCabin(nPost);
            }

            if ((EPerson)GetPlayerPersonIDLocal() == eCaptain) {
                EShip aeShip[NUM_FLEETSHIP];
                for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                    EShip eShipId = (EShip)pFleet->GetShipID(eFleetShip);
                    if (eShipId != INVALID_SHIP) {
                        pFleet->DetachShip(eFleetShip, GetCurrentTownID());
                    }
                    aeShip[eFleetShip] = eShipId;
                }

                EShip eNewFlag = pShip->GetShipID();
                pFleet->AddShip(eNewFlag, FLEETSHIP_MIN);
                int nSlot = 1;
                for (eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
                    if (aeShip[eFleetShip] != INVALID_SHIP && aeShip[eFleetShip] != eNewFlag) {
                        pFleet->AddShip(aeShip[eFleetShip], static_cast<EFleetShip>(nSlot));
                        nSlot++;
                    }
                }
                CPlayerFleetData* pData2 = GetPlayerFleetData();
                pData2->ResetCabins();
            }

            pShip->SetCaptainId(eCaptain);
            if (bIsPlayer) {
                RestorePosts(aePerson, aeCabinKind, nPostCount);
                pData->SetCabinPerson((EShipCabin)14, eCaptain);
            }
            break;
        }
    }
}

// FUNCTION: DK4HD 0x1401561d0
int SDockByteValD::Get() const {
    return m_byVal;
}
