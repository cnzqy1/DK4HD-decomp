#include "Base/UiLayout.h"
#include "RequestPersonName.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x14429ca20
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);
// GLOBAL: DK4HD 0x14429ca28
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "MpGuild.h"

#include <windows.h>
#include <stddef.h>
#include <string.h>

struct SMpGuildByteVal8_A {
    uint8_t m_by;
    int Get() const;
};
struct SMpGuildByteVal8_B {
    uint8_t m_by;
    int Get() const;
};
struct SMpGuildByteVal8_C {
    uint8_t m_by;
    int Get() const;
};
struct SMpGuildByteVal8_D {
    uint8_t m_by;
    int Get() const;
};
struct SMpGuildByteVal8_E {
    uint8_t m_by;
    int Get() const;
};
struct SMpGuildByteVal8_F {
    uint8_t m_by;
    int Get() const;
};
struct SMpGuildByteVal8_G {
    uint8_t m_by;
    int Get() const;
};
struct SMpGuildByteVal8_H {
    uint8_t m_by;
    int Get() const;
};
struct SMpGuildByteVal8_I {
    uint8_t m_by;
    int Get() const;
};

struct SMpGuildBitField8 {
    uint8_t m_by;
    int TestBit(int nBit) const;
    void SetBit(int nBit, int bFlag);
};

struct SMpGuildBitField32 {
    uint32_t m_dw;
    int TestBit(int nBit) const;
    void SetBit(int nBit, int bFlag);
};

enum EFleet {
    FLEET_MIN       = 0,
    FLEET_PROXY_MIN = 0x3F,
    NUM_FLEET       = 0x45,
};

enum EVillage {
    VILLAGE_MIN     = 0,
    NUM_VILLAGE     = 0x18,
    INVALID_VILLAGE = 0x19,
};

enum EPerson {
    PERSON_MIN     = 0,
    INVALID_PERSON = 0xEC,
};
enum EItemOwnerType { ITEMOWNER_PLAYER = 0 };
enum ESkill { SKILL_MIN = 0 };
enum EPost { POST_MIN = 0 };
enum EForceRelation { FORCERELATION_NORMAL = 0 };
enum ERequestKind { REQUEST_KIND_LETTER = 0 };
enum ERequestPerson { REQUESTPERSON_MIN = 0 };
enum ESchemeKind { SCHEMEKIND_GOODWILL = 0 };

struct SItemOwner {
    SItemOwner(EItemOwnerType eType);
    SItemOwner(ETown eTown);
    virtual ~SItemOwner();

    int m_eType; // +0x08
    int m_nID;   // +0x0C
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size");

class CItem : public CObject, public CLocator {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual SPoint GetPos() const;
    virtual int GetLocatorObject() const;

    ESeaArea GetSeaArea() const;
    int IsDiscovered() const;
    int CanDiscover() const;
    SItemOwner GetOwner() const;
    int IsFlag3() const;
    uint32_t GetPrice() const;
    void SetDiscoverable(int bFlag);
    int IsOwnedByPlayer() const;
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip);
};


class CTradingItem {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    ETradingItemKind GetKind() const; // 0x1400f5050 (Fleet.cpp)
};

class CWorldBasePad {
public:
    uint8_t m_pad00[0x184E8];
};

class CTradingItemElement {
public:
    int GetActiveGoldRoadCount();
    int FindNextGoldRoad(int nStart);
    CTradingItem* Get(int nId);
    void ActivateEstablishedGoldRoads();
};

class CWorld : public CWorldBasePad, public CTradingItemElement {
};

class CFleet {
public:
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    int GetDestTown() const;                            // 0x1400f0be0 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    int GetLeaderPersonId() const;
    int GetFlag(int nBit) const;
    BOOL IsNotSailing() const;
    BOOL IsSailing() const;
    void SetFlag(int nBit, BOOL bVal);
};

class CPlayerFleetData {
public:
    EPerson GetPostPerson(EPost ePost);
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();
    CFleet* GetPlayerFleetRaw();
};

extern void  fn_1400ed120(void* a1, int a2, int a3);
extern void  fn_1400edc80(void* a1, int a2, int a3, int a4, int a5, int a6);
extern int   fn_1400f1ed0(void* a1, int a2);
extern int   fn_1400f50a0(void* a1, int a2);
extern int   fn_1400f8780(void* a1);

class CPlayerPerson {
public:
    BOOL IsTreasureMapFlag() const;      // 0x140135320 (ItemInformationView.cpp)
    void SetTreasureMapFlag(int bFlag);  // 0x140153f90 (MpBar.cpp)
    void SetTreasureMapItem(EItem eItem);
    int GetSex() const;
    void SetSex(int nSex);
    BOOL HasProofItem(int nIndex) const;

    uint8_t m_pad00[0x7D];         // +0x00..+0x7C
    uint8_t m_byTreasureMapItem;   // +0x7D
};
static_assert(offsetof(CPlayerPerson, m_byTreasureMapItem) == 0x7D, "CPlayerPerson::m_byTreasureMapItem");

class CPerson {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    EPerson GetID() const;
    int GetTotalLevel() const;
    int GetSkill(ESkill eSkill) const;
    void AddMentalExp(uint32_t dwMentalExp, BOOL bShowEffect);
};

class CForce {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    EForce GetID() const;
    uint32_t GetMoney() const;
    void AddMoney(int nDelta);
    void AddSeaPower(ESeaArea eSeaArea, int nDelta);
    int GetSeaPower(ESeaArea eSeaArea) const;
    int GetTotalSeaPower() const;
    int GetAttitude(EForce eForce) const;
    EForceRelation GetRelation(EForce eForce) const;
    EForce GetOverlord() const;
    CTown* GetHomeTown() const;
    int IsKnown() const;
    void SubMoney(uint32_t ulAmount);
};

class CForceElement {
public:
    int GetSeaAreaForces(EForce* paeOut, ESeaArea eSeaArea) const;
};

class CRequest {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    ERequest GetID() const;
    ERequestKind GetKind() const;        // 0x140135170 (ItemInformationView.cpp)
    EItem GetItem() const;               // 0x1401351f0 (ItemInformationView.cpp)
    int GetSubID() const;                // 0x140151c40 (MpBar.cpp)
    ETown GetTownID() const;             // 0x1401520c0 (MpBar.cpp)

    void CreateItemDeliver(ETown eTargetTown, EItem eItem);
    void CreateTradeDeliver(ETown eTargetTown, ETradingItem eTradingItem, uint16_t wCount);
    void CreateDebtCollect(ETown eTargetTown);
    void CreateLetter(ETown eTargetTown);
    void CreateRecommend();
    void CreateItemBuy(EItem eItem);
    void CreateIntro();
    void CreateTradeBuy(ETradingItem eTradingItem, uint16_t wCount);
    void CreateEscort(ETown eTargetTown);
    void CreateFindPerson(ETown eTargetTown);
    void CreateVillage(EVillage eVillage);
    void CreateFindCriminal(ETown eTargetTown);
    void CreatePirate(EPerson ePirate);
    void CreateTreasure(EItem eItem);

    int GetDebtReward() const;
    uint32_t CalcReward() const;
    uint16_t GetCount() const;
    ETown GetOriginTownID() const;
    EPerson GetPirateID() const;
    ETradingItem GetTradingItem() const;
    EVillage GetVillageID() const;
    void Clear();

    SMpGuildByteVal8_A m_byOriginTown;  // +0x08
    uint8_t     m_byKind;        // +0x09
    SMpGuildByteVal8_B m_byTradingItem; // +0x0A
    uint8_t     m_pad0B;         // +0x0B
    uint16_t    m_wCount;        // +0x0C
    uint8_t     m_pad0E[0x02];   // +0x0E..+0x0F
    SMpGuildByteVal8_C m_byVillage;     // +0x10
    SMpGuildByteVal8_E m_byPersonOrPirate;      // +0x11
    uint8_t     m_pad12[0x06];   // +0x12..+0x17
};
static_assert(sizeof(CRequest) == 0x18, "CRequest size");
static_assert(offsetof(CRequest, m_byOriginTown) == 0x08, "CRequest::m_byOriginTown");
static_assert(offsetof(CRequest, m_byKind) == 0x09, "CRequest::m_byKind");
static_assert(offsetof(CRequest, m_byTradingItem) == 0x0A, "CRequest::m_byTradingItem");
static_assert(offsetof(CRequest, m_wCount) == 0x0C, "CRequest::m_wCount");
static_assert(offsetof(CRequest, m_byVillage) == 0x10, "CRequest::m_byVillage");
static_assert(offsetof(CRequest, m_byPersonOrPirate) == 0x11, "CRequest::m_byPersonOrPirate");

class CRequestElement {
public:
    CRequest* GetFreeRequest();
};

struct SExtraSpeaker : SRequestPersonName {};

struct SRequestPerson {
    int GetReward() const;
};

class CScheme {
public:
    int CreateBreakAlliance(int nActorForce, int nActorPerson, int nTargetForce, int nDays);
    int CreateCeasefire(int nActorForce, int nActorPerson, int nTargetForce, int nDays);
    int CreateDeclareWar(int nActorForce, int nActorPerson, int nTargetForce, int nDays);
    int CreateGoodwill(int nActorForce, int nActorPerson, int nTargetForce, int nDays);
    int CreateIntimidate(int nActorForce, int nActorPerson, int nTargetForce, int nDays);
    int CreateMakeAlliance(int nActorForce, int nActorPerson, int nTargetForce, int nTargetForce2, int nDays);
};

class CSchemeElement {
public:
    CScheme* GetFreePlayerScheme();
};

struct SSeaAreaData {
    const char* GetName() const; // 0x1401114f0 (ForceInformationView.cpp)
};

class CWorldData {
public:
    void GetMonthDayTick(int* pnMonth, int* pnDay, int* pnTick) const;
};

class CTownScene {
public:
    void PassDays(int nDays);
    void UpdateView();
    void RefreshView();
    int CheckHostile();
};

class CDk4Game {
public:
    int GetCurrentFacility() const;
    int GetScenario() const;
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...);
};

class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos);
};

struct SElementalMenuItem {
    const char* pszText;
    int         bVisible;
    int         bEnabled;
    int         nFlags;
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size");

struct SMenuOption {
    SMenuOption(int nArg1, int nArg2);
    int m_bDisableCancel;
    int m_nDefaultIndex;
};
static_assert(sizeof(SMenuOption) == 0x08, "SMenuOption size");

extern CDk4Game g_Dk4Game;
extern CSound g_Sound;
extern CRingStringBuffer g_RingStringBuffer;
extern CWorld g_World;

extern const int g_anMsgBuyDiscount[];
extern const int g_anMsgSellBonus[];
extern const int g_anMsgSelectForce[];
extern const int g_anMsgTreatyConfirm[];
extern const int g_anMsgConfirmDoc[];
extern const int g_anMsgSelectDoc[];
extern const int g_anMsgNoTargetForce[];
extern const int g_anMsgIntimidateWarn[];

extern CPerson* GetPerson(int nId);
extern CPerson* GetPlayerPersonLocal();
extern CForce* GetForce(int nForceID);
extern CForce* GetPlayerForce();
extern int GetPlayerForceIdHelper();
extern CTown* GetTownByID(int eTown);
extern CCulture* GetCulture(int nCultureID);
extern CFleet* GetFleet(int nId);
extern CRequest* GetRequest(int nId);
extern CTradingItem* GetTradingItem(int nId);
extern CItem* GetItem(int nItemID);
extern CVillage* GetVillage(EVillage eVillage);
extern CTown* GetCurrentTown();
extern ETown GetCurrentTownID();
extern int GetCapitalTowns(ETown* paeTown, ESeaArea eSeaArea);
extern CFleetElement* GetFleetElement();
extern CForceElement* GetForceElement();
extern CRequestElement* GetRequestElement();
extern CSchemeElement* GetSchemeElement();
extern CWorldData* GetWorldData();
extern const SRequestPerson* GetRequestPerson(ERequestPerson ePerson);
extern const SSeaAreaData* GetSeaAreaData(int nSeaArea);
extern const char* GetSchemeKindName(ESchemeKind eKind);
extern const char* GetTradingItemKindName(ETradingItemKind eKind);
extern int GetTradingItemKindArrivalType(ETradingItemKind eKind);
extern int GetTownRouteStepCount(ETown eStart, ETown eDest);
extern int GetCrtRandMod(int nMod);
extern uint32_t MaxUint32(uint32_t dwA, uint32_t dwB); // 0x1400ea3c0
extern int MaxInt(int a, int b);
extern int GetKnownEnemyForcesInCurSeaArea(int* aeOut);
extern int GetUndiscoveredItemsInSeaArea(int* aeOut, int eSeaArea);
extern int GetItemsByOwner(int* aeOut, int eOwnerType, int nOwnerId);
extern void DeleteDeliverItem(EItem* paeItem, int* pnCount);
extern void DeleteSpecialItem(EItem* paeItem, int* pnCount);
extern EItem SelectItem(const EItem* paeItem, int nItemNum, int* pnTag, int nMode, int nPriority, int nArg6);
extern void DoItemInformation(EItem eItem, const POINT* pPos, int nPriority);
extern int SelectTargetForce(int eExcludeForce, int nMode, BOOL bAllForces);
extern int SelectForce(const int* paeForce, int nCount, int nPriority);
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOption);
extern int ShowRequestView(int bConfirm, ERequest eRequest, const POINT* pPos, int nPriority);
extern void ShowNarrationMessageId(int nMsgID, ...);
extern void ShowPersonMessage(CPerson* pPerson, const char* pszFmt, ...);
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgID, ...);
extern void ShowPostMessageTable(int nPost, const int* panMsg, ...);
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgID, ...);
extern BOOL ShowYesNoPostTable(int nPost, const int* panMsg, ...);
extern char* LongToString(int32_t nValue);

#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())
#define DK4GAME_CUR_FACILITY() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())
#define REQ_KIND(p) (reinterpret_cast<const CRequest*>(p)->GetKind())
#define REQ_ITEM(p) (reinterpret_cast<const CRequest*>(p)->GetItem())
#define REQ_SUBID(p) (reinterpret_cast<const CRequest*>(p)->GetSubID())
#define REQ_TOWNID(p) (reinterpret_cast<const CRequest*>(p)->GetTownID())

static int s_nRequestCursor;
static int s_nGuildMenuCursor;

static EFleet& operator++(EFleet& r);
static EItem& operator++(EItem& r);
static ERequest& operator++(ERequest& r);
static ETown& operator++(ETown& r);
static EVillage& operator++(EVillage& r);
static EForce& operator++(EForce& r);
static ESpecialProduct& operator++(ESpecialProduct& r);

static uint8_t BitMask8(int nBit);
static uint32_t BitMask32(int nBit);
static CFleet* GetPlayerFleet();
static CPlayerFleetData* GetPlayerFleetData();
static uint8_t ItemToByte(const EItem& r);

static void CheckRequestProgress(CRequest* pReq);
static int GetTradeDeliverTowns(ETown* paeTown);
static void GiveTreasureMap(const EItem* paeItem, int nCount);
static void GiveRequestReward(uint32_t dwReward);
static void AdjustRewardForMap(uint32_t* pdwReward);
static int GetOtherSeaAreaCapitals(ETown* paeTown, ESeaArea eSeaArea);
static int GetSeaAreaCoeff(ETown eStart, ETown eDest);
static int GetSeaAreaOtherTowns(ETown* paeTown, ESeaArea eSeaArea, ETown eExcludeTown);
static void ReportRequestComplete(CRequest* pReq);
static int TryCreateCriminalOrDebt(CRequest* pReq, int nKind);
static int TryCreateItemDeliver(CRequest* pReq);
static int TryCreateTradeDeliver(CRequest* pReq);
static int TryCreateLetter(CRequest* pReq);
static int TryCreateItemBuy(CRequest* pReq);
static int TryCreateTradeBuy(CRequest* pReq);
static int TryCreateRecommendOrIntro(CRequest* pReq);
static int TryCreateEscort(CRequest* pReq);
static int TryCreateFindPerson(CRequest* pReq);
static int TryCreateVillage(CRequest* pReq);
static int TryCreatePirate(CRequest* pReq);
static int TryCreateTreasure(CRequest* pReq);

// FUNCTION: DK4HD 0x1401561f0
CGuild::CGuild() {
    m_nRequestCount = 0;
}

// FUNCTION: DK4HD 0x140156230
CGuild::~CGuild() {
}

// FUNCTION: DK4HD 0x140156250
static EFleet& operator++(EFleet& r) {
    r = static_cast<EFleet>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x140156280
static EItem& operator++(EItem& r) {
    r = static_cast<EItem>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x1401562b0
static ERequest& operator++(ERequest& r) {
    r = static_cast<ERequest>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x1401562e0
static ETown& operator++(ETown& r) {
    r = static_cast<ETown>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x140156310
static EVillage& operator++(EVillage& r) {
    r = static_cast<EVillage>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x1401563b0
void CGuild::BuyItem() {
    EItem aeItemTable[NUM_ITEM];
    int nItemTotal = GetItemsByOwner(reinterpret_cast<int*>(aeItemTable), 4, GetCurrentTownID());
    RemoveDeliverItem(aeItemTable, &nItemTotal);
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    if (nItemTotal > 0) {
        int eItemTag = 7;
        while (DK4GAME_IS_PLAYING()) {
            ShowPersonMessageId(pPerson, 0x4F0);
            EItem eItem = SelectItem(aeItemTable, nItemTotal, &eItemTag, 1, 0x191, 0);
            if (eItem != INVALID_ITEM) {
                DoItemInformation(eItem, NULL, 0x191);
                CItem* pItem = GetItem(eItem);
                uint32_t dwPrice = pItem->GetPrice();
                if (GetPlayerForce()->GetMoney() >= dwPrice) {
                    if (ShowYesNoPersonId(pPerson, 0x4F2, LongToString(dwPrice))) {
                        EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)3);
                        if (eMate != INVALID_PERSON) {
                            CPerson* pMate = GetPerson(eMate);
                            dwPrice = dwPrice * (100 - pMate->GetSkill((ESkill)4) / 50) / 100;
                            ShowPostMessageTable(3, g_anMsgBuyDiscount);
                            ShowPersonMessageId(pPerson, 0x4FD, LongToString(dwPrice));
                            pMate->AddMentalExp(10, 1);
                        } else {
                            ShowPersonMessageId(pPerson, 0x4F3);
                        }
                        pItem->ChangeOwner((EItemOwnerType)0, 6, 0);
                        GetPlayerForce()->SubMoney(dwPrice);
                        m_pTownScene->UpdateView();
                        nItemTotal = GetItemsByOwner(reinterpret_cast<int*>(aeItemTable), 4, GetCurrentTownID());
                        RemoveDeliverItem(aeItemTable, &nItemTotal);
                    }
                } else {
                    ShowPersonMessageId(pPerson, 0x4F1, LongToString(dwPrice));
                }
            }
            if (eItem == INVALID_ITEM || nItemTotal == 0) {
                return;
            }
        }
    } else {
        ShowPersonMessageId(pPerson, 0x4EF);
    }
}

// FUNCTION: DK4HD 0x140156840
void CGuild::CancelRequest() {
    uint32_t dwPenalty = (GetPlayerPersonLocal()->GetTotalLevel() + 1) * 200;
    CRequest* pReq = GetRequest(REQUEST_CURRENT);
    if (REQ_KIND(pReq) == 5 && reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->IsTreasureMapFlag()) {
        dwPenalty += pReq->GetDebtReward();
    }
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    if (ShowYesNoPersonId(pPerson, 0xB2C, LongToString(dwPenalty))) {
        if (GetPlayerForce()->GetMoney() >= dwPenalty) {
            GetPlayerForce()->SubMoney(dwPenalty);
            if (REQ_KIND(pReq) == 7 && !reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->IsTreasureMapFlag()) {
                CItem* pItem = GetItem(REQ_ITEM(pReq));
                pItem->ChangeOwner(GetCurrentTownID(), 6, 0);
            }
            reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapFlag(0);
            pReq->Clear();
            m_pTownScene->UpdateView();
        } else {
            ShowPersonMessageId(pPerson, 0xB2D);
        }
    }
}

// FUNCTION: DK4HD 0x140156a50
int CGuild::HasDeclareWarTarget() {
    EForce ePlayerForce = (EForce)GetPlayerForceIdHelper();
    ESeaArea eSeaArea = GetCurrentTown()->GetSeaArea();
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        if (eForce != ePlayerForce) {
            CForce* pForce = GetForce(eForce);
            if (pForce != NULL && pForce->IsValid() && pForce->GetSeaPower(eSeaArea) > 0 && pForce->GetRelation(ePlayerForce) != 2) {
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140156b60
void CGuild::CheckRequest() {
    CRequest* pReq = GetRequest(REQUEST_CURRENT);
    if (pReq->IsValid()) {
        if (reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->IsTreasureMapFlag()) {
            if (REQ_KIND(pReq) == 5) {
                if (pReq->GetOriginTownID() != GetCurrentTownID()) {
                    return;
                }
                uint32_t dwDebt = pReq->GetDebtReward();
                if (dwDebt > GetPlayerForce()->GetMoney()) {
                    return;
                }
                GetPlayerForce()->SubMoney(dwDebt);
            }
            ReportRequestComplete(pReq);
        } else {
            CheckRequestProgress(pReq);
        }
        m_pTownScene->UpdateView();
        m_pTownScene->RefreshView();
    }
    if (!pReq->IsValid()) {
        CreateRequests();
    }
}

// FUNCTION: DK4HD 0x140156cc0
static void CheckRequestProgress(CRequest* pReq) {
    ETown eTown = GetCurrentTownID();
    int bDone = 0;
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    switch (REQ_KIND(pReq)) {
    case 0:
        if (eTown == REQ_TOWNID(pReq)) {
            ShowPersonMessageId(pPerson, 0xB2B, GetTownByID(pReq->GetOriginTownID())->GetName());
            bDone = 1;
        }
        break;
    case 1:
        if (eTown == pReq->GetOriginTownID()) {
            ETradingItem eItem = pReq->GetTradingItem();
            int nHave = fn_1400f50a0(GetPlayerFleet(), eItem);
            if (nHave >= pReq->GetCount()) {
                fn_1400edc80(GetPlayerFleet(), eItem, 3, INVALID_TOWN, 0, -pReq->GetCount());
                ReportRequestComplete(pReq);
            }
        }
        break;
    case 7:
        if (eTown == REQ_TOWNID(pReq)) {
            EItem eItem = REQ_ITEM(pReq);
            if (GetItem(eItem)->IsOwnedByPlayer()) {
                GetItem(eItem)->ChangeOwner(eTown, 6, 0);
                ShowPersonMessageId(pPerson, 0xB2B, GetTownByID(pReq->GetOriginTownID())->GetName());
                bDone = 1;
            }
        }
        break;
    case 8:
    case 9:
        {
            EItem eItem = REQ_ITEM(pReq);
            if (GetItem(eItem)->IsOwnedByPlayer() && eTown == pReq->GetOriginTownID()) {
                ETown aeTown[NUM_TOWN];
                int nCount = GetCapitalTowns(aeTown, SEAAREA_ALL);
                GetItem(eItem)->ChangeOwner(aeTown[GetCrtRandMod(nCount)], 6, 0);
                ReportRequestComplete(pReq);
            }
        }
        break;
    case 12:
        if (eTown == pReq->GetOriginTownID() && reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetSex() != 2) {
            ReportRequestComplete(pReq);
            reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetSex(2);
        }
        break;
    case 13:
        if (eTown == pReq->GetOriginTownID() && reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetSex() == 1) {
            ReportRequestComplete(pReq);
            reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetSex(2);
        }
        break;
    }
    reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapFlag(bDone);
}

// FUNCTION: DK4HD 0x140157230
void CGuild::CreateRequests() {
    UpdateRequestList();
    if (CleanupOwnedItemBuyRequests()) {
        UpdateRequestList();
    }
    if (m_nRequestCount > 0) {
        return;
    }
    CRequest* pReq = NULL;
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateRecommendOrIntro(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateVillage(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreatePirate(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateTreasure(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateItemBuy(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateCriminalOrDebt(pReq, 6)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateCriminalOrDebt(pReq, 5)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateFindPerson(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateEscort(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateItemDeliver(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateTradeDeliver(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateLetter(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
    if (m_nRequestCount < 3) {
        pReq = GetRequestElement()->GetFreeRequest();
        if (pReq == NULL) {
            return;
        }
    } else {
        return;
    }
    if (TryCreateTradeBuy(pReq)) {
        m_aeRequest[m_nRequestCount] = pReq->GetID();
        m_nRequestCount++;
    }
}

// FUNCTION: DK4HD 0x1401579a0
void CGuild::RemoveDeliverItem(EItem* paeItem, int* pnCount) {
    int i;
    EItem eDeliverItem = INVALID_ITEM;
    for (i = 0; i < m_nRequestCount; i++) {
        CRequest* pReq = GetRequest(m_aeRequest[i]);
        if (REQ_KIND(pReq) == 7) {
            eDeliverItem = REQ_ITEM(pReq);
            break;
        }
    }
    if (eDeliverItem != INVALID_ITEM) {
        for (i = 0; i < *pnCount; i++) {
            if (paeItem[i] == eDeliverItem) {
                for (int j = i; j < *pnCount - 1; j++) {
                    paeItem[j] = paeItem[j + 1];
                }
                (*pnCount)--;
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140157b20
int CGuild::CleanupOwnedItemBuyRequests() {
    int bRemoved = 0;
    for (int i = 0; i < m_nRequestCount; i++) {
        CRequest* pReq = GetRequest(m_aeRequest[i]);
        if (pReq != NULL && REQ_KIND(pReq) == 8) {
            CItem* pItem = GetItem(REQ_ITEM(pReq));
            SItemOwner sItemOwner = pItem->GetOwner();
            if (pItem->IsOwnedByPlayer()) {
                pReq->Clear();
                bRemoved = 1;
            }
        }
    }
    return bRemoved;
}

// FUNCTION: DK4HD 0x140157c60
int CGuild::ExecIntimidateScheme(CScheme* pScheme, CForce* pTargetForce, CPerson* pMate) {
    CTown* pHomeTown = pTargetForce->GetHomeTown();
    if (pHomeTown != NULL) {
        CForce* pPlayerForce = GetPlayerForce();
        int nAreaPower = pPlayerForce->GetSeaPower(pHomeTown->GetSeaArea());
        int nPlayerTotal = pPlayerForce->GetTotalSeaPower();
        int nTargetTotal = (pTargetForce->GetTotalSeaPower() > 1) ? pTargetForce->GetTotalSeaPower() : 1;
        int nAttitude = pPlayerForce->GetAttitude(pTargetForce->GetID());
        int nSkill = pMate->GetSkill((ESkill)7);
        if ((nAreaPower * 20 + nPlayerTotal * 5) / nTargetTotal + nSkill / 5 + nAttitude < 250) {
            if (!ShowYesNoPostTable(1, g_anMsgIntimidateWarn, pTargetForce->GetName())) {
                return 0;
            }
        }
        pScheme->CreateIntimidate(GetPlayerForceIdHelper(), pMate->GetID(), pTargetForce->GetID(), GetCrtRandMod(5) + 8);
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140157e90
int CGuild::ExecConcludeTreatyScheme(CScheme* pScheme, CForce* pTargetForce, CPerson* pMate) {
    EForce eOther = (EForce)SelectTargetForce(pTargetForce->GetID(), 5, 0);
    if (eOther != INVALID_FORCE) {
        CForce* pOther = GetForce(eOther);
        if (pOther != NULL && ShowYesNoPostTable(1, g_anMsgTreatyConfirm, pTargetForce->GetName(), pOther->GetName())) {
            pScheme->CreateMakeAlliance(GetPlayerForceIdHelper(), pMate->GetID(), pTargetForce->GetID(), pOther->GetID(), GetCrtRandMod(5) + 8);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140158030
static uint8_t BitMask8(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x140158080
static int GetTradeDeliverTowns(ETown* paeTown) {
    ESeaArea eArea = GetCurrentTown()->GetSeaArea();
    int nCount = 0;
    if (GetPlayerForce()->GetSeaPower(eArea) < 1000) {
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = GetTownByID(eTown);
            if (pTown->IsValid() && pTown->GetSeaArea() == eArea && pTown->IsFacilityOpen(1)) {
                paeTown[nCount++] = eTown;
            }
        }
    } else {
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = GetTownByID(eTown);
            if (pTown->IsValid() && pTown->IsDiscovered() && pTown->GetSeaArea() != eArea && pTown->IsFacilityOpen(1)) {
                paeTown[nCount++] = eTown;
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140158270
int CRequest::GetDebtReward() const {
    int nSubID = REQ_SUBID(this);
    return GetRequestPerson((ERequestPerson)nSubID)->GetReward();
}

// FUNCTION: DK4HD 0x1401582d0
int SMpGuildBitField8::TestBit(int nBit) const {
    return m_by & BitMask8(nBit);
}

// FUNCTION: DK4HD 0x140158330
static void GiveTreasureMap(const EItem* paeItem, int nCount) {
    EItem eBest = paeItem[0];
    int nMinPrice = GetItem(eBest)->GetPrice();
    for (int i = 1; i < nCount; i++) {
        int nPrice = GetItem(paeItem[i])->GetPrice();
        if (nPrice < nMinPrice) {
            eBest = paeItem[i];
            nMinPrice = nPrice;
        }
    }
    GetItem(eBest)->SetDiscoverable(1);
    GetItem((EItem)0xBF)->ChangeOwner((EItemOwnerType)0, 6, 0);
    reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapItem(eBest);
}

// FUNCTION: DK4HD 0x1401584a0
static void GiveRequestReward(uint32_t dwReward) {
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    int bGaveMap = 0;
    if (GetItem((EItem)0xBF)->GetOwner().m_eType == 6) {
        ESeaArea eArea = GetCurrentTown()->GetSeaArea();
        EItem aeItem[NUM_ITEM];
        int nCount = GetUndiscoveredItemsInSeaArea(reinterpret_cast<int*>(aeItem), eArea);
        if (nCount > 0) {
            if (ShowYesNoPersonId(pPerson, 0xB44)) {
                GiveTreasureMap(aeItem, nCount);
                bGaveMap = 1;
                AdjustRewardForMap(&dwReward);
            }
        } else {
            for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
                CItem* pItem = GetItem(eItem);
                if (pItem != NULL && !pItem->IsFlag3() && !pItem->CanDiscover() && !pItem->IsDiscovered() && eArea == pItem->GetSeaArea()) {
                    aeItem[nCount++] = eItem;
                }
            }
            int nMonth;
            int nDay;
            int nTime;
            GetWorldData()->GetMonthDayTick(&nMonth, &nDay, &nTime);
            if (nCount > 0 && (nDay + GetCurrentTown()->GetID()) % 3 == 0 && ShowYesNoPersonId(pPerson, 0xB44)) {
                GiveTreasureMap(aeItem, nCount);
                bGaveMap = 1;
                AdjustRewardForMap(&dwReward);
            }
        }
    }
    if (dwReward > 0) {
        ShowPersonMessageId(pPerson, bGaveMap ? 0xB45 : 0xB46);
        ShowNarrationMessageId(0x14A, LongToString(dwReward));
        g_Sound.PlaySe(10, 2, 1, 0.0f);
        GetPlayerForce()->AddMoney(dwReward);
    }
}

// FUNCTION: DK4HD 0x1401588c0
uint32_t CRequest::CalcReward() const {
    int nSteps = 1;
    if (REQ_TOWNID(this) != INVALID_TOWN) {
        nSteps = GetTownRouteStepCount(GetOriginTownID(), REQ_TOWNID(this));
        if (GetTownByID(REQ_TOWNID(this))->GetSeaArea() == 6) {
            nSteps += 3;
        }
    }
    uint32_t dwReward = 0;
    switch (REQ_KIND(this)) {
    case 0:
        dwReward = nSteps * 1000 * GetSeaAreaCoeff(GetOriginTownID(), REQ_TOWNID(this));
        break;
    case 1:
        dwReward = GetTownByID(GetOriginTownID())->GetRegionalSellPrice(GetTradingItem(), 4) * GetCount() * 2 + 3000;
        break;
    case 2:
        dwReward = (uint32_t)(GetTownByID(REQ_TOWNID(this))->GetRegionalSellPrice(GetTradingItem(), 4) * GetCount() * 5) / 2 + nSteps * 1000;
        dwReward *= GetSeaAreaCoeff(GetOriginTownID(), REQ_TOWNID(this));
        break;
    case 3:
        dwReward = nSteps * 800 * GetSeaAreaCoeff(GetOriginTownID(), REQ_TOWNID(this)) + 20000;
        break;
    case 4:
        dwReward = nSteps * 800 * GetSeaAreaCoeff(GetOriginTownID(), REQ_TOWNID(this)) + 12000;
        break;
    case 5:
        dwReward = nSteps * 800 * GetSeaAreaCoeff(GetOriginTownID(), REQ_TOWNID(this)) + 24000;
        break;
    case 6:
        dwReward = nSteps * 800 * GetSeaAreaCoeff(GetOriginTownID(), REQ_TOWNID(this)) + 27000;
        break;
    case 7:
        dwReward = nSteps * 1200 * GetSeaAreaCoeff(GetOriginTownID(), REQ_TOWNID(this));
        break;
    case 8:
        dwReward = ::GetItem(REQ_ITEM(this))->GetPrice() * 12 / 10 + GetSeaAreaCoeff(GetOriginTownID(), REQ_TOWNID(this)) * 3000;
        break;
    case 9:
        dwReward = ::GetItem(REQ_ITEM(this))->GetPrice() * 12 / 10 + 5000;
        break;
    case 10:
        dwReward = GetPerson(GetPirateID())->GetTotalLevel() * 2000;
        break;
    case 11:
        dwReward = reinterpret_cast<const CVillage*>(GetVillage(GetVillageID()))->GetDifficulty() * 40000;
        break;
    case 12:
        dwReward = (reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetSex() == 0) ? 100000 : 130000;
        break;
    case 13:
        dwReward = 150000;
        break;
    }
    if (g_Dk4Game.GetScenario() == 0) {
        dwReward = dwReward * 3 / 2;
    }
    return dwReward;
}

// FUNCTION: DK4HD 0x140158f60
static void AdjustRewardForMap(uint32_t* pdwReward) {
    if (g_Dk4Game.GetScenario() == 0 || g_Dk4Game.GetScenario() == 5) {
        *pdwReward /= 3;
    } else {
        *pdwReward = 0;
    }
}

// FUNCTION: DK4HD 0x140158ff0
uint8_t CVillage::GetDifficulty() const {
    return m_byDifficulty;
}

// FUNCTION: DK4HD 0x140159010
uint16_t CRequest::GetCount() const {
    return m_wCount;
}

// FUNCTION: DK4HD 0x140159030
static int GetOtherSeaAreaCapitals(ETown* paeTown, ESeaArea eSeaArea) {
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = GetTownByID(eTown);
        if (pTown->IsCapital() == 1 && pTown->IsValid() && pTown->GetSeaArea() != eSeaArea) {
            paeTown[nCount++] = eTown;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140159120
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140159160
static CPlayerFleetData* GetPlayerFleetData() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1401591a0
int SMpGuildBitField32::TestBit(int nBit) const {
    return m_dw & BitMask32(nBit);
}

// FUNCTION: DK4HD 0x1401591f0
ETown CRequest::GetOriginTownID() const {
    return static_cast<ETown>(m_byOriginTown.Get());
}

// FUNCTION: DK4HD 0x140159240
static int GetSeaAreaCoeff(ETown eStart, ETown eDest) {
    ESeaArea eArea1 = GetTownByID(eStart)->GetSeaArea();
    ESeaArea eArea2 = GetTownByID(eDest)->GetSeaArea();
    int anConfficient[NUM_SEAAREA][NUM_SEAAREA] = {
        { 1, 2, 3, 4, 5, 6, 2 },
        { 2, 1, 2, 3, 4, 5, 2 },
        { 3, 2, 1, 2, 3, 4, 2 },
        { 4, 3, 2, 1, 2, 3, 3 },
        { 5, 4, 3, 2, 1, 2, 4 },
        { 6, 5, 4, 3, 2, 1, 5 },
        { 2, 2, 2, 3, 4, 5, 1 },
    };
    return anConfficient[eArea1][eArea2];
}

// FUNCTION: DK4HD 0x140159580
ESeaArea CVillage::GetSeaArea() const {
    return static_cast<ESeaArea>(reinterpret_cast<const SMpGuildByteVal8_D*>(&m_bySeaArea)->Get());
}

// FUNCTION: DK4HD 0x1401595d0
static int GetSeaAreaOtherTowns(ETown* paeTown, ESeaArea eSeaArea, ETown eExcludeTown) {
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = GetTownByID(eTown);
        if (pTown->IsValid() && pTown->GetSeaArea() == eSeaArea && eTown != eExcludeTown) {
            paeTown[nCount++] = eTown;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x1401596c0
int CGuild::GetSchemeTargetForces(int nKind, EForce* paeOut) {
    EForce aeForceTable[NUM_FORCE];
    int nTotal = GetForceElement()->GetSeaAreaForces(aeForceTable, GetCurrentTown()->GetSeaArea());
    EForce ePlayerForce = (EForce)GetPlayerForceIdHelper();
    int nOut = 0;
    for (int i = 0; i < nTotal; i++) {
        EForce eForce = aeForceTable[i];
        if (ePlayerForce != eForce) {
            CForce* pForce = GetForce(eForce);
            if (pForce != NULL && pForce->IsKnown() >= 1) {
                switch (nKind) {
                case 0:
                    paeOut[nOut++] = eForce;
                    break;
                case 2:
                    if (pForce->GetRelation(ePlayerForce) == 1) {
                        paeOut[nOut++] = eForce;
                    }
                    break;
                case 3:
                    if (pForce->GetRelation(ePlayerForce) == 2) {
                        paeOut[nOut++] = eForce;
                    }
                    break;
                case 1:
                case 4:
                    if (pForce->GetRelation(ePlayerForce) != 2 && GetPlayerForce()->GetOverlord() != eForce) {
                        paeOut[nOut++] = eForce;
                    }
                    break;
                case 5:
                    if (pForce->GetOverlord() == INVALID_FORCE) {
                        paeOut[nOut++] = eForce;
                    }
                    break;
                }
            }
        }
    }
    return nOut;
}

// FUNCTION: DK4HD 0x140159a80
EPerson CRequest::GetPirateID() const {
    return static_cast<EPerson>(m_byPersonOrPirate.Get());
}

// FUNCTION: DK4HD 0x140159ad0
ETradingItem CRequest::GetTradingItem() const {
    return static_cast<ETradingItem>(m_byTradingItem.Get());
}

// FUNCTION: DK4HD 0x140159b20
EVillage CRequest::GetVillageID() const {
    return static_cast<EVillage>(m_byVillage.Get());
}

// FUNCTION: DK4HD 0x140159b70
static EForce& operator++(EForce& r) {
    r = static_cast<EForce>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x140159ba0
static ESpecialProduct& operator++(ESpecialProduct& r) {
    r = static_cast<ESpecialProduct>(r + 1);
    return r;
}

// FUNCTION: DK4HD 0x140159bd0
void CRequest::Clear() {
    m_byKind = 0x0F;
}

// FUNCTION: DK4HD 0x140159bf0
int SMpGuildByteVal8_F::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x140159c10
static uint8_t ItemToByte(const EItem& r) {
    return static_cast<uint8_t>(r);
}

// FUNCTION: DK4HD 0x140159c30
void CGuild::SendDocument() {
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    CScheme* pScheme = GetSchemeElement()->GetFreePlayerScheme();
    if (pScheme == NULL) {
        ShowPersonMessageId(pPerson, 0x531);
        return;
    }
    ShowPersonMessageId(pPerson, 0x50C);
    EForce aeDummyForce[NUM_FORCE];
    if (GetKnownEnemyForcesInCurSeaArea(reinterpret_cast<int*>(aeDummyForce)) == 0) {
        ShowPostMessageTable(1, g_anMsgNoTargetForce);
        return;
    }
    ShowPostMessageTable(1, g_anMsgSelectDoc);
    while (DK4GAME_IS_PLAYING()) {
        int nCmd = ShowDocumentMenu();
        switch (nCmd) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            ExecDocumentScheme(pScheme, nCmd);
            break;
        case 6:
            return;
        }
        pScheme = GetSchemeElement()->GetFreePlayerScheme();
        if (pScheme == NULL || GetKnownEnemyForcesInCurSeaArea(reinterpret_cast<int*>(aeDummyForce)) == 0) {
            break;
        }
        if (GetPlayerForce()->GetMoney() < 1000) {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140159e60
void CGuild::ExecDocumentScheme(CScheme* pScheme, int nKind) {
    CPerson* pMate = GetPerson(GetPlayerFleetData()->GetPostPerson((EPost)1));
    EForce aeForceTable[NUM_FORCE];
    int nCount = GetSchemeTargetForces(nKind, aeForceTable);
    if (nCount > 0) {
        ShowPostMessageTable(1, g_anMsgSelectForce, GetSchemeKindName((ESchemeKind)nKind));
        int nSel = SelectForce(reinterpret_cast<const int*>(aeForceTable), nCount, 0x191);
        if (nSel != -1) {
            int bStarted = 0;
            CForce* pTargetForce = GetForce(aeForceTable[nSel]);
            if (pTargetForce != NULL) {
                switch (nKind) {
                case 1:
                    bStarted = ExecConcludeTreatyScheme(pScheme, pTargetForce, pMate);
                    break;
                case 5:
                    bStarted = ExecIntimidateScheme(pScheme, pTargetForce, pMate);
                    break;
                default:
                    if (ShowYesNoPostTable(1, g_anMsgConfirmDoc, pTargetForce->GetName(), GetSchemeKindName((ESchemeKind)nKind))) {
                        switch (nKind) {
                        case 0:
                            pScheme->CreateGoodwill(GetPlayerForceIdHelper(), pMate->GetID(), aeForceTable[nSel], GetCrtRandMod(5) + 8);
                            break;
                        case 2:
                            pScheme->CreateBreakAlliance(GetPlayerForceIdHelper(), pMate->GetID(), aeForceTable[nSel], GetCrtRandMod(5) + 8);
                            break;
                        case 3:
                            pScheme->CreateCeasefire(GetPlayerForceIdHelper(), pMate->GetID(), aeForceTable[nSel], GetCrtRandMod(5) + 8);
                            break;
                        case 4:
                            pScheme->CreateDeclareWar(GetPlayerForceIdHelper(), pMate->GetID(), aeForceTable[nSel], GetCrtRandMod(5) + 8);
                            break;
                        }
                        bStarted = 1;
                    }
                    break;
                }
            }
            if (bStarted) {
                ShowPersonMessageId(reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY())), 0x529);
                pMate->AddMentalExp(30, 1);
                GetPlayerForce()->SubMoney(1000);
                m_pTownScene->PassDays(1);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14015a430
void CGuild::Enter(CTownScene* pTownScene) {
    m_pTownScene = pTownScene;
    if (m_pTownScene->CheckHostile()) {
        return;
    }
    CTown* pTown = GetCurrentTown();
    if (g_World.GetActiveGoldRoadCount() > 1) {
        pTown = GetCurrentTown();
        CPerson* pPerson = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(DK4GAME_CUR_FACILITY()));
        ShowPersonMessage(pPerson, "\x82\xb7\x82\xb0\x82\xa6\x8c\xf0\x88\xd5\x98H\x82\xf0\x82\xa2\x82\xad\x82\xc2\x82\xe0\x94\xad\x8c\xa9\x82\xb5\x82\xbd\x82\xbe\x82\xc6\x81H");
        ShowPersonMessage(pPerson, "\x82\xe6\x82\xa4\x82\xb5\x81""A\x95\xf1\x8f\xa7\x8b\xe0\x82\xe0\x95\xb1\x94\xad\x82\xb3\x82\xb9\x82\xc4\x82\xe0\x82\xe7\x82\xa4\x82\xba\x81I");
        ShowPersonMessage(pPerson, "\x8ex\x95\xa5\x82\xa2\x82\xcd\x8c\xf0\x88\xd5\x95i\x82\xf0\x94\x84\x94\x83\x82\xc5\x82\xab\x82\xe9\x8e\x9e\x81""A\n\x82\xc2\x82\xdc\x82\xe8\x93\xfc\x89\xd7\x8c\x8e\x82\xbe\x81""B");
        ShowPersonMessage(pPerson, "\x8d\xa1\x89\xf1\x82\xcd\x82\xa2\x82\xad\x82\xc2\x82\xa9\x82\xa0\x82\xe9\x82\xa9\x82\xe7\n\x8c\x8e\x82\xcc\x95\xf1\x8fV\x8az\x82\xcd\x82\xce\x82\xe7\x82\xaf\x82\xe9\x82\xaa\x81""A\n\x82\xc8\x82\xa0\x82\xc9\x81""A\x83""C\x83J\x83T\x83}\x82\xcd\x82\xb5\x82\xcb\x82\xa5\x82\xa9\x82\xe7\x88\xc0\x90S\x82\xb5\x82\xeb\x81""B");
        ShowPersonMessage(pPerson, "\x82\xb1\x82\xea\x82\xbe\x82\xaf\x82\xcc\x96\xd7\x82\xaf\x98""b\x82\xf0\x8e\x9d\x82\xc1\x82\xc4\x82\xab\x82\xc4\x82\xad\x82\xea\x82\xe9\x82\xc6\x82\xcd\n\x82\xa0\x82\xe8\x82\xaa\x82\xc4\x82\xa5\x8c\xc0\x82\xe8\x82\xbe\x81""B\x82\xdc\x82\xbd\x97\x8a\x82\xde\x82\xba\x81I");
        g_World.ActivateEstablishedGoldRoads();
    } else if (g_World.GetActiveGoldRoadCount() == 1) {
        const char* sArrivalDayNameList[4] = {
            "\x96\x88\x8c\x8e",
            "\x8a\xef\x90\x94\x8c\x8e",
            "\x8b\xf4\x90\x94\x8c\x8e",
            "\x82R\x81""A\x82U\x81""A\x82X\x81""A\x82P\x82Q\x8c\x8e",
        };
        CTradingItem* pItem = g_World.Get(g_World.FindNextGoldRoad(0));
        ETradingItemKind eKind = pItem->GetKind();
        const char* pszArrival = sArrivalDayNameList[GetTradingItemKindArrivalType(eKind)];
        const char* pszKind = GetTradingItemKindName(eKind);
        CPerson* pPerson = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(DK4GAME_CUR_FACILITY()));
        ShowPersonMessage(pPerson, "\x82\xbb\x82\xf1\x82\xc8\x82\xc9\x96\xd7\x82\xa9\x82\xe9\x8c\xf0\x88\xd5\x98H\x82\xaa\x82\xa0\x82\xe9\x82\xcc\x82\xa9\x81I\n\x82\xa2\x82\xa2\x8f\xee\x95\xf1\x82\xf0\x82\xa0\x82\xe8\x82\xaa\x82\xc6\x82\xe6\x81I");
        ShowPersonMessage(pPerson, "\x95\xf1\x8fV\x82\xc6\x82\xb5\x82\xc4\x81""A\x82\xa0\x82\xf1\x82\xbd\x82\xc9\x82\xcd\x82Q\x94N\x82\xcc\x8a\xd4\n\x95\xf1\x8f\xa7\x8b\xe0\x82\xf0\x8ex\x95\xa5\x82\xa4\x82\xba\x81""B");
        ShowPersonMessage(pPerson, "\x8ex\x95\xa5\x82\xa2\x82\xcd\x8c\xf0\x88\xd5\x95i\x82\xf0\x94\x84\x94\x83\x82\xc5\x82\xab\x82\xe9\x8e\x9e\x81""A\n\x82\xc2\x82\xdc\x82\xe8\x93\xfc\x89\xd7\x8c\x8e\x82\xbe\x81""B");
        ShowPersonMessage(pPerson, "\x8d\xa1\x89\xf1\x82\xcd\x95i\x96\xda%s\x82\xbe\x82\xa9\x82\xe7\n%s\x82\xc9\x82\xc8\x82\xe9\x82\xba\x81""B", pszKind, pszArrival);
        ShowPersonMessage(pPerson, "\x82\xdc\x82\xbd\x96\xd7\x82\xaf\x98""b\x82\xaa\x82\xa0\x82\xc1\x82\xbd\x82\xe7\n\x97\x8a\x82\xde\x82\xba\x81""B");
        g_World.ActivateEstablishedGoldRoads();
    } else {
        CheckRequest();
        ShowPersonMessageId(reinterpret_cast<CPerson*>(pTown->GetGuildPerson(DK4GAME_CUR_FACILITY())), 0x43);
    }
    while (DK4GAME_IS_PLAYING()) {
        switch (ShowMainMenu(&s_nGuildMenuCursor)) {
        case 0:
            BuyItem();
            break;
        case 1:
            SellItem();
            break;
        case 2:
            SendDocument();
            break;
        case 3:
            TakeRequest();
            break;
        case 4:
            CancelRequest();
            break;
        case 5:
            s_nGuildMenuCursor = 0;
            return;
        }
    }
}

// FUNCTION: DK4HD 0x14015a8c0
int SMpGuildByteVal8_E::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14015a8e0
static uint32_t BitMask32(int nBit) {
    return (uint32_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x14015a930
static void ReportRequestComplete(CRequest* pReq) {
    if (pReq->GetOriginTownID() != GetCurrentTownID()) {
        return;
    }
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    ShowPersonMessageId(pPerson, 0xB3D);
    switch (REQ_KIND(pReq)) {
    case 1:
        ShowPersonMessageId(pPerson, 0xB3E, GetTradingItem(pReq->GetTradingItem())->GetName(), LongToString(pReq->GetCount()));
        break;
    case 3:
        ShowPersonMessageId(pPerson, 0xB3F, reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)REQ_SUBID(pReq)))->GetName());
        break;
    case 5:
        ShowPersonMessageId(pPerson, 0xB40, LongToString(pReq->GetDebtReward()));
        break;
    case 6:
        ShowPersonMessageId(pPerson, 0xB41, reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)REQ_SUBID(pReq)))->GetName(), GetTownByID(REQ_TOWNID(pReq))->GetName());
        break;
    case 8:
        ShowPersonMessageId(pPerson, 0xB42, GetItem(REQ_ITEM(pReq))->GetName());
        break;
    case 9:
        ShowPersonMessageId(pPerson, 0xB43, GetItem(REQ_ITEM(pReq))->GetName());
        break;
    }
    uint32_t dwReward = pReq->CalcReward();
    GiveRequestReward(dwReward);
    CForce* pPlayerForce = GetPlayerForce();
    int nPowerDelta = (int)MaxUint32(1, dwReward / 2500);
    ShowNarrationMessageId(0x12A, LongToString(nPowerDelta));
    pPlayerForce->AddSeaPower(GetCurrentTown()->GetSeaArea(), nPowerDelta);
    CTown* pTown = GetCurrentTown();
    int nShare = pTown->GetPlayerShare();
    if ((g_Dk4Game.GetScenario() == 0 || g_Dk4Game.GetScenario() == 5) && nShare < 100) {
        int nTotalPower = pPlayerForce->GetTotalSeaPower();
        int nShareDelta = 0;
        if (nTotalPower > 500 && (uint32_t)nTotalPower < dwReward / 20 && nShare > 0) {
            nShareDelta = 2;
        } else if ((uint32_t)nTotalPower < dwReward / 10) {
            nShareDelta = 1;
        }
        if (nShareDelta > 0) {
            pTown->ChangeShare(pPlayerForce->GetID(), nShareDelta, 1, 0);
            ShowPersonMessageId(pPerson, 0xB50);
            g_Sound.PlaySe(1, 2, 1, 0.0f);
        }
    }
    ShowPersonMessageId(pPerson, 0xB47);
    reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapFlag(0);
    pReq->Clear();
}

// FUNCTION: DK4HD 0x14015aec0
int SMpGuildByteVal8_G::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14015aee0
int SMpGuildByteVal8_H::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14015af00
int SMpGuildByteVal8_D::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14015af20
int CGuild::ShowMainMenu(int* pnSelected) {
    SElementalMenuItem me[6] = {
        { "\x83""A\x83""C\x83""e\x83\x80\x8dw\x93\xfc", 1, 1, 0 },
        { "\x83""A\x83""C\x83""e\x83\x80\x94\x84\x8bp", 1, 1, 0 },
        { "\x8c\xf0\x8f\xc2\x95\xb6\x8f\x91\x82\xcc\x94\xad\x91\x97", 1, 1, 0 },
        { "\x88\xcb\x97\x8a\x82\xcc\x90\xbf\x95\x89", 0, 1, 0 },
        { "\x88\xcb\x97\x8a\x92\x86\x92""f", 0, 1, 0 },
        { "\x83M\x83\x8b\x83h\x82\xf0\x8fo\x82\xe9", 1, 1, 0 },
    };
    SMenuOption sMenuOption(0, 0);
    if (GetPlayerForce()->GetMoney() < 1000 || GetPlayerFleetData()->GetPostPerson((EPost)1) == INVALID_PERSON) {
        me[2].bVisible = 0;
    }
    if (GetRequest(REQUEST_CURRENT)->IsValid()) {
        me[4].bVisible = 1;
    } else {
        UpdateRequestList();
        me[3].bVisible = (m_nRequestCount > 0) ? 1 : 0;
    }
    *pnSelected = ShowElementalMenu(me, 6, &sMenuOption);
    return *pnSelected;
}

// FUNCTION: DK4HD 0x14015b220
int CGuild::ShowDocumentMenu() {
    SElementalMenuItem me[7] = {
        { "\x90""e\x91P\x8c\xf0\x8a\xbd", 1, 1, 0 },
        { "\x8b\xa6\x92\xe8\x92\xf7\x8c\x8b", 0, 1, 0 },
        { "\x8b\xa6\x92\xe8\x94j\x96\xf1", 0, 1, 0 },
        { "\x92\xe2\x90\xed", 0, 1, 0 },
        { "\x90\xe9\x90\xed\x95z\x8d\x90", 0, 1, 0 },
        { "\x88\xd0\x88\xb3", 0, 1, 0 },
        { "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", 1, 1, 0 },
    };
    EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)1);
    if (eMate != INVALID_PERSON) {
        EForce aeDummyForce[NUM_FORCE];
        CPerson* pMate = GetPerson(eMate);
        if (pMate != NULL) {
            int nSkill = pMate->GetSkill((ESkill)7);
            if (nSkill >= 80 && GetSchemeTargetForces(1, aeDummyForce) >= 2) {
                me[1].bVisible = 1;
            }
            if (nSkill >= 100 && GetSchemeTargetForces(2, aeDummyForce) > 0) {
                me[2].bVisible = 1;
            }
            if (nSkill >= 120 && GetSchemeTargetForces(3, aeDummyForce) > 0) {
                me[3].bVisible = 1;
            }
            if (HasDeclareWarTarget() && GetSchemeTargetForces(4, aeDummyForce) > 0) {
                me[4].bVisible = 1;
            }
            if (nSkill >= 200 && reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->HasProofItem(GetCurrentTown()->GetSeaArea()) && GetSchemeTargetForces(5, aeDummyForce) > 0) {
                me[5].bVisible = 1;
            }
        }
    }
    return ShowElementalMenu(me, 7, NULL);
}

// FUNCTION: DK4HD 0x14015b660
void CGuild::TakeRequest() {
    SElementalMenuItem me[4] = {
        { "", 0, 1, 0 },
        { "", 0, 1, 0 },
        { "", 0, 1, 0 },
        { "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", 1, 1, 0 },
    };
    for (int i = 0; i < m_nRequestCount; i++) {
        CRequest* pReq = GetRequest(m_aeRequest[i]);
        me[i].pszText = g_RingStringBuffer.Format("%s  %s", pReq->GetName(), LongToString(pReq->CalcReward()));
        me[i].bVisible = 1;
    }
    SMenuOption sMenuOption(0, 0);
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    while (DK4GAME_IS_PLAYING()) {
        s_nRequestCursor = ShowElementalMenu(me, 4, &sMenuOption);
        if (s_nRequestCursor < m_nRequestCount) {
            s_nRequestCursor = (s_nRequestCursor <= 0) ? 0 : (s_nRequestCursor >= 2 ? 2 : s_nRequestCursor);
            if (!ShowRequestView(1, m_aeRequest[s_nRequestCursor], NULL, 0x191)) {
                continue;
            }
            int bAccept = 0;
            CRequest* pReq = GetRequest(m_aeRequest[s_nRequestCursor]);
            int eKind = REQ_KIND(pReq);
            switch (eKind) {
            case 0:
                bAccept = ShowYesNoPersonId(pPerson, 0xB2E, GetTownByID(REQ_TOWNID(pReq))->GetName());
                break;
            case 1:
                bAccept = ShowYesNoPersonId(pPerson, 0xB2F, GetTradingItem(pReq->GetTradingItem())->GetName(), LongToString(pReq->GetCount()));
                break;
            case 2:
                bAccept = ShowYesNoPersonId(pPerson, 0xB30, GetTradingItem(pReq->GetTradingItem())->GetName(), LongToString(pReq->GetCount()), GetTownByID(REQ_TOWNID(pReq))->GetName());
                break;
            case 3:
                bAccept = ShowYesNoPersonId(pPerson, 0xB31, GetCulture(GetTownByID(REQ_TOWNID(pReq))->GetCultureID())->GetName(), reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)REQ_SUBID(pReq)))->GetName());
                break;
            case 4:
                bAccept = ShowYesNoPersonId(pPerson, 0xB32, reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)REQ_SUBID(pReq)))->GetName(), GetTownByID(REQ_TOWNID(pReq))->GetName());
                break;
            case 5:
            case 6:
                bAccept = ShowYesNoPersonId(pPerson, eKind + 0xB2E, GetSeaAreaData(GetTownByID(REQ_TOWNID(pReq))->GetSeaArea())->GetName(), reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)REQ_SUBID(pReq)))->GetName());
                break;
            case 7:
                bAccept = ShowYesNoPersonId(pPerson, 0xB35, GetItem(REQ_ITEM(pReq))->GetName(), GetTownByID(REQ_TOWNID(pReq))->GetName());
                if (bAccept) {
                    GetItem(REQ_ITEM(pReq))->ChangeOwner((EItemOwnerType)0, 6, 0);
                }
                break;
            case 8:
                {
                    CItem* pItem = GetItem(REQ_ITEM(pReq));
                    SItemOwner sItemOwner = pItem->GetOwner();
                    ESeaArea eArea = GetTownByID((ETown)sItemOwner.m_nID)->GetSeaArea();
                    bAccept = ShowYesNoPersonId(pPerson, 0xB36, pItem->GetName(), GetSeaAreaData(eArea)->GetName());
                    break;
                }
            case 9:
                bAccept = ShowYesNoPersonId(pPerson, 0xB37, GetItem(REQ_ITEM(pReq))->GetName());
                break;
            case 10:
                bAccept = ShowYesNoPersonId(pPerson, 0xB38, GetPerson(pReq->GetPirateID())->GetName());
                break;
            case 11:
                bAccept = ShowYesNoPersonId(pPerson, 0xB39, GetVillage(pReq->GetVillageID())->GetName());
                break;
            case 12:
            case 13:
                bAccept = ShowYesNoPersonId(pPerson, eKind + 0xB2E);
                break;
            }
            if (bAccept) {
                memcpy(GetRequest(REQUEST_CURRENT), pReq, sizeof(CRequest));
                switch (eKind) {
                case 9:
                    {
                        EItem eItem = REQ_ITEM(pReq);
                        GiveTreasureMap(&eItem, 1);
                        ShowPersonMessageId(pPerson, 0xB3C);
                    }
                    break;
                case 10:
                    {
                        ETown aeTown[NUM_TOWN];
                        int nTownCount = GetSeaAreaOtherTowns(aeTown, GetCurrentTown()->GetSeaArea(), GetCurrentTownID());
                        EFleet eFleet = (EFleet)fn_1400f1ed0(GetFleetElement(), pReq->GetPirateID());
                        CFleet* pFleet = GetFleet(eFleet);
                        reinterpret_cast<CFleet*>(pFleet)->SetFlag(0, 0);
                        fn_1400ed120(pFleet, 8, aeTown[GetCrtRandMod(nTownCount)]);
                    }
                    break;
                }
                pReq->Clear();
                s_nRequestCursor = 0;
                break;
            }
        } else {
            s_nRequestCursor = 0;
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14015c4a0
void CGuild::SellItem() {
    EItem aeItemTable[NUM_ITEM];
    int nItemTotal = GetItemsByOwner(reinterpret_cast<int*>(aeItemTable), 0, INVALID_TOWN);
    DeleteDeliverItem(aeItemTable, &nItemTotal);
    DeleteSpecialItem(aeItemTable, &nItemTotal);
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    if (nItemTotal != 0) {
        int eItemTag = 7;
        while (DK4GAME_IS_PLAYING()) {
            ShowPersonMessageId(pPerson, 0x4FF);
            EItem eItem = SelectItem(aeItemTable, nItemTotal, &eItemTag, 2, 0x191, 0);
            if (eItem != INVALID_ITEM) {
                CItem* pItem = GetItem(eItem);
                if (pItem != NULL) {
                    uint32_t dwPrice = pItem->GetPrice() / 10 * 8;
                    if (ShowYesNoPersonId(pPerson, 0x500, LongToString(dwPrice))) {
                        EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)3);
                        if (eMate != INVALID_PERSON) {
                            CPerson* pMate = GetPerson(eMate);
                            dwPrice = pItem->GetPrice() * (pMate->GetSkill((ESkill)4) / 50 + 80) / 100;
                            ShowPostMessageTable(3, g_anMsgSellBonus);
                            ShowPersonMessageId(pPerson, 0x50A, LongToString(dwPrice));
                            pMate->AddMentalExp(15, 1);
                        } else {
                            ShowPersonMessageId(pPerson, 0x50B);
                        }
                        pItem->ChangeOwner(GetCurrentTownID(), 6, 0);
                        GetPlayerForce()->AddMoney(dwPrice);
                        m_pTownScene->UpdateView();
                        nItemTotal = GetItemsByOwner(reinterpret_cast<int*>(aeItemTable), 0, INVALID_TOWN);
                    }
                }
            }
            if (eItem == INVALID_ITEM || nItemTotal == 0) {
                return;
            }
        }
    } else {
        ShowPersonMessageId(pPerson, 0x4FE);
    }
}

// FUNCTION: DK4HD 0x14015c8e0
static int TryCreateCriminalOrDebt(CRequest* pReq, int nKind) {
    if (GetCrtRandMod(6) == 0) {
        ESeaArea eArea = GetCurrentTown()->GetSeaArea();
        ETown eTown;
        ETown aeTown[NUM_TOWN];
        int nCount = 0;
        for (eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = GetTownByID(eTown);
            if (pTown->IsValid() && pTown->IsDiscovered() && pTown->IsFacilityOpen(4) && pTown->GetSeaArea() != eArea) {
                aeTown[nCount++] = eTown;
            }
        }
        if (nCount > 0) {
            eTown = aeTown[GetCrtRandMod(nCount)];
            if (nKind == 6) {
                pReq->CreateFindCriminal(eTown);
            } else {
                pReq->CreateDebtCollect(eTown);
            }
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015cae0
static int TryCreateItemDeliver(CRequest* pReq) {
    if (GetCrtRandMod(3) == 0) {
        ETown eCurTown = GetCurrentTownID();
        EItem aeItem[NUM_ITEM];
        int nItemCount = GetItemsByOwner(reinterpret_cast<int*>(aeItem), 4, eCurTown);
        if (nItemCount > 0) {
            ESeaArea eArea = GetCurrentTown()->GetSeaArea();
            ETown aeTown[NUM_TOWN];
            int nTownCount = 0;
            if (GetPlayerForce()->GetSeaPower(eArea) < 1000) {
                for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
                    CTown* pTown = GetTownByID(eTown);
                    if (eTown != eCurTown && pTown->IsValid() && pTown->IsCapital() == 1) {
                        aeTown[nTownCount++] = eTown;
                    }
                }
            } else {
                nTownCount = GetOtherSeaAreaCapitals(aeTown, eArea);
            }
            if (nTownCount > 0) {
                EItem eItem = aeItem[GetCrtRandMod(nItemCount)];
                pReq->CreateItemDeliver(aeTown[GetCrtRandMod(nTownCount)], eItem);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015cd60
static int TryCreateTradeDeliver(CRequest* pReq) {
    if (GetCrtRandMod(3) == 0) {
        ETown aeTown[NUM_TOWN];
        int nTownCount = GetTradeDeliverTowns(aeTown);
        if (nTownCount == 0) {
            return 0;
        }
        CTown* pTargetTown = GetTownByID(aeTown[GetCrtRandMod(nTownCount)]);
        ETradingItem aeTradingItem[105];
        int nItemCount = 0;
        for (int i = 0; i < nTownCount; i++) {
            CTown* pTown = GetTownByID(aeTown[i]);
            for (ESpecialProduct eSpecialProduct = SPECIALPRODUCT_MIN; eSpecialProduct < NUM_SPECIALPRODUCT; ++eSpecialProduct) {
                ETradingItem eItem = pTown->GetSpecialProductItem(eSpecialProduct, 1);
                if (eItem != INVALID_TRADINGITEM && !pTargetTown->SellsItem(eItem)) {
                    int bDup = 0;
                    for (int j = 0; j < nItemCount; j++) {
                        if (aeTradingItem[j] == eItem) {
                            bDup = 1;
                            break;
                        }
                    }
                    if (!bDup) {
                        aeTradingItem[nItemCount++] = eItem;
                    }
                }
            }
        }
        if (nItemCount == 0) {
            return 0;
        }
        if (nItemCount > 0) {
            int nLevel = GetPlayerPersonLocal()->GetTotalLevel();
            pReq->CreateTradeDeliver(pTargetTown->GetID(), aeTradingItem[GetCrtRandMod(nItemCount)], (uint16_t)((nLevel + GetCrtRandMod(nLevel)) / 15 + 1));
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015d0e0
static int TryCreateLetter(CRequest* pReq) {
    if (GetCrtRandMod(2) == 0) {
        ESeaArea eArea = GetCurrentTown()->GetSeaArea();
        ETown aeTown[NUM_TOWN];
        int nCount = GetCapitalTowns(aeTown, eArea);
        int i;
        int bAllDiscovered = 1;
        for (i = 0; i < nCount; i++) {
            CTown* pTown = GetTownByID(aeTown[i]);
            if (pTown->IsValid() && !pTown->IsDiscovered()) {
                bAllDiscovered = 0;
                break;
            }
        }
        if (!bAllDiscovered) {
            int nOrig = nCount;
            nCount = 0;
            for (i = 0; i < nOrig; i++) {
                if (aeTown[i] != GetCurrentTownID()) {
                    aeTown[nCount++] = aeTown[i];
                }
            }
            if (nCount > 0) {
                pReq->CreateLetter(aeTown[GetCrtRandMod(nCount)]);
                return 1;
            }
        } else {
            nCount = GetOtherSeaAreaCapitals(aeTown, eArea);
            if (nCount > 0) {
                pReq->CreateLetter(aeTown[GetCrtRandMod(nCount)]);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015d3c0
void SMpGuildBitField8::SetBit(int nBit, int bFlag) {
    if (bFlag) {
        m_by |= BitMask8(nBit);
    } else {
        m_by &= ~BitMask8(nBit);
    }
}

// FUNCTION: DK4HD 0x14015d460
static int TryCreateItemBuy(CRequest* pReq) {
    if (GetCrtRandMod(6) == 0) {
        ETown eCurTown = GetCurrentTownID();
        EItem aeItem[NUM_ITEM];
        int nCount = 0;
        for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
            CItem* pItem = GetItem(eItem);
            SItemOwner sItemOwner = pItem->GetOwner();
            if (sItemOwner.m_eType == 4 && sItemOwner.m_nID != eCurTown) {
                CTown* pTown = GetTownByID((ETown)sItemOwner.m_nID);
                if (pTown->IsDiscovered() && pTown->IsCapital() == 1) {
                    aeItem[nCount++] = eItem;
                }
            }
        }
        if (nCount > 0) {
            pReq->CreateItemBuy(aeItem[GetCrtRandMod(nCount)]);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015d670
static int TryCreateTradeBuy(CRequest* pReq) {
    ESpecialProduct eSpecialProduct;
    ETradingItem aeTradingItem[105];
    int nCount = 0;
    ETradingItem aeNowTradingItem[NUM_SPECIALPRODUCT];
    int nNowCount = 0;
    for (eSpecialProduct = SPECIALPRODUCT_MIN; eSpecialProduct < NUM_SPECIALPRODUCT; ++eSpecialProduct) {
        ETradingItem eItem = GetCurrentTown()->GetSpecialProductItem(eSpecialProduct, 1);
        if (eItem >= 0 && eItem < 0x69) {
            aeNowTradingItem[nNowCount++] = eItem;
        }
    }
    int i;
    ESeaArea eArea = GetCurrentTown()->GetSeaArea();
    int bLocalOnly = (GetPlayerForce()->GetSeaPower(eArea) < 10000) ? 1 : 0;
    CFleet* pFleet = GetPlayerFleet();
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = GetTownByID(eTown);
        if (!pTown->IsValid()) {
            continue;
        }
        if (!bLocalOnly || pTown->GetSeaArea() == eArea) {
            for (eSpecialProduct = SPECIALPRODUCT_MIN; eSpecialProduct < NUM_SPECIALPRODUCT; ++eSpecialProduct) {
                ETradingItem eItem = pTown->GetSpecialProductItem(eSpecialProduct, 1);
                if (eItem >= 0 && eItem < 0x69) {
                    int bSkip = 0;
                    for (i = 0; i < nCount; i++) {
                        if (aeTradingItem[i] == eItem) {
                            bSkip = 1;
                            break;
                        }
                    }
                    if (!bSkip) {
                        for (i = 0; i < nNowCount; i++) {
                            if (aeNowTradingItem[i] == eItem) {
                                bSkip = 1;
                                break;
                            }
                        }
                        if (!bSkip && fn_1400f50a0(pFleet, eItem) == 0) {
                            aeTradingItem[nCount++] = eItem;
                        }
                    }
                }
            }
        }
    }
    if (nCount > 0) {
        int nLevel = GetPlayerPersonLocal()->GetTotalLevel();
        pReq->CreateTradeBuy(aeTradingItem[GetCrtRandMod(nCount)], (uint16_t)((nLevel + GetCrtRandMod(nLevel)) / 15 + 1));
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015db10
static int TryCreateRecommendOrIntro(CRequest* pReq) {
    if (GetCrtRandMod(10) == 0 && GetPlayerForce()->GetTotalSeaPower() >= 5000) {
        if (GetPlayerForce()->GetTotalSeaPower() >= 10000 && GetCurrentTown()->GetDevelop(TOWNDEVELOP_DEVELOP) >= 5000) {
            pReq->CreateIntro();
        } else {
            pReq->CreateRecommend();
        }
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015dbd0
static int TryCreateEscort(CRequest* pReq) {
    if (GetCrtRandMod(4) == 0) {
        ESeaArea eArea = GetCurrentTown()->GetSeaArea();
        ETown aeTown[NUM_TOWN];
        int nCount = 0;
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = GetTownByID(eTown);
            if (pTown->IsValid() && pTown->IsDiscovered() && pTown->GetSeaArea() != eArea) {
                aeTown[nCount++] = eTown;
            }
        }
        if (nCount > 0) {
            pReq->CreateEscort(aeTown[GetCrtRandMod(nCount)]);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015dd90
void CGuild::UpdateRequestList() {
    ETown eCurTown = GetCurrentTownID();
    m_nRequestCount = 0;
    for (ERequest eRequest = REQUEST_MIN; eRequest < NUM_REQUEST; ++eRequest) {
        CRequest* pReq = GetRequest(eRequest);
        if (pReq->IsValid() && pReq->GetOriginTownID() == eCurTown) {
            m_aeRequest[m_nRequestCount] = eRequest;
            m_nRequestCount++;
        }
    }
}

// FUNCTION: DK4HD 0x14015de80
void SMpGuildBitField32::SetBit(int nBit, int bFlag) {
    if (bFlag) {
        m_dw |= BitMask32(nBit);
    } else {
        m_dw &= ~BitMask32(nBit);
    }
}

// FUNCTION: DK4HD 0x14015df10
static int TryCreateFindPerson(CRequest* pReq) {
    if (GetCrtRandMod(5) == 0) {
        ESeaArea eArea = GetCurrentTown()->GetSeaArea();
        ETown aeTown[NUM_TOWN];
        int nCount = 0;
        for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
            CTown* pTown = GetTownByID(eTown);
            if (pTown->IsValid() && pTown->IsDiscovered() && pTown->GetSeaArea() != eArea && (pTown->IsFacilityOpen(0) || pTown->IsFacilityOpen(8))) {
                aeTown[nCount++] = eTown;
            }
        }
        if (nCount > 0) {
            pReq->CreateFindPerson(aeTown[GetCrtRandMod(nCount)]);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015e110
static int TryCreateVillage(CRequest* pReq) {
    if (GetCrtRandMod(15) == 0) {
        ESeaArea eArea = GetCurrentTown()->GetSeaArea();
        int nPower = GetPlayerForce()->GetSeaPower(eArea);
        EVillage aeVillage[NUM_VILLAGE];
        int nCount = 0;
        for (EVillage eVillage = VILLAGE_MIN; eVillage < NUM_VILLAGE; ++eVillage) {
            CVillage* pVillage = reinterpret_cast<CVillage*>(GetVillage(eVillage));
            if (pVillage->GetSeaArea() == eArea && !pVillage->IsDiscovered() && nPower >= (pVillage->GetDifficulty() + 2) * 400) {
                aeVillage[nCount++] = eVillage;
            }
        }
        if (nCount > 0) {
            pReq->CreateVillage(aeVillage[GetCrtRandMod(nCount)]);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015e2f0
static int TryCreatePirate(CRequest* pReq) {
    ESeaArea eArea = GetCurrentTown()->GetSeaArea();
    if (GetCrtRandMod(8) == 0 && GetPlayerForce()->GetSeaPower(eArea) >= 1000) {
        EFleet aeFleet[NUM_FLEET];
        int nCount = 0;
        EFleet eFleet;
        for (eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
            CFleet* pFleet = GetFleet(eFleet);
            if (reinterpret_cast<const CFleet*>(pFleet)->IsNotSailing() && (EForce)pFleet->GetForceID() == INVALID_FORCE) {
                ETown eHome = (ETown)pFleet->GetDestTown();
                if (GetTownByID(eHome)->GetSeaArea() == eArea) {
                    void* pUnit = pFleet->GetLeaderPerson();
                    if (pUnit != NULL && fn_1400f8780(pUnit)) {
                        aeFleet[nCount++] = eFleet;
                    }
                }
            }
        }
        if (nCount > 0) {
            eFleet = aeFleet[GetCrtRandMod(nCount)];
            pReq->CreatePirate((EPerson)GetFleet(eFleet)->GetLeaderPersonId());
            return 1;
        }
        nCount = 0;
        for (eFleet = FLEET_MIN; eFleet < FLEET_PROXY_MIN; ++eFleet) {
            CFleet* pFleet = GetFleet(eFleet);
            if (reinterpret_cast<const CFleet*>(pFleet)->IsSailing() && (EForce)pFleet->GetForceID() == INVALID_FORCE && !reinterpret_cast<const CFleet*>(pFleet)->GetFlag(4)) {
                void* pUnit = pFleet->GetLeaderPerson();
                if (pUnit != NULL && fn_1400f8780(pUnit)) {
                    aeFleet[nCount++] = eFleet;
                }
            }
        }
        if (nCount > 0) {
            eFleet = aeFleet[GetCrtRandMod(nCount)];
            CFleet* pFleet = GetFleet(eFleet);
            pReq->CreatePirate((EPerson)pFleet->GetLeaderPersonId());
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015e6e0
void CPlayerPerson::SetTreasureMapItem(EItem eItem) {
    m_byTreasureMapItem = ItemToByte(eItem);
}

// FUNCTION: DK4HD 0x14015e730
static int TryCreateTreasure(CRequest* pReq) {
    SItemOwner sItemOwner = GetItem((EItem)0xBF)->GetOwner();
    if (sItemOwner.m_eType != 6) {
        return 0;
    }
    if (GetCrtRandMod(7) == 0) {
        ESeaArea eArea = GetCurrentTown()->GetSeaArea();
        EItem aeItem[NUM_ITEM];
        int nCount = GetUndiscoveredItemsInSeaArea(reinterpret_cast<int*>(aeItem), eArea);
        if (nCount > 0) {
            pReq->CreateTreasure(aeItem[GetCrtRandMod(nCount)]);
            return 1;
        }
        nCount = 0;
        for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
            CItem* pItem = GetItem(eItem);
            if (pItem != NULL && !pItem->IsFlag3() && !pItem->IsDiscovered() && eArea == pItem->GetSeaArea() && GetPlayerForce()->GetSeaPower(eArea) >= (int)pItem->GetPrice() / 20) {
                aeItem[nCount++] = eItem;
            }
        }
        if (nCount > 0) {
            pReq->CreateTreasure(aeItem[GetCrtRandMod(nCount)]);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14015ea60
int SMpGuildByteVal8_A::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14015ea80
int SMpGuildByteVal8_B::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14015eaa0
int SMpGuildByteVal8_I::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14015eac0
int SMpGuildByteVal8_C::Get() const {
    return m_by;
}
