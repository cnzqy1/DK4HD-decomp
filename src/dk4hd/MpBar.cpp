#include "Base/UiLayout.h"
#include "RequestPersonName.h"

// GLOBAL: DK4HD 0x14429c9c8
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "MpBar.h"

#include <windows.h>
#include <stddef.h>

class CTradingItem {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
};

struct SPoint2D {
    int x;
    int y;
};

struct SMpBarByteVal8 {
    uint8_t m_by;
    int Get() const;
};
struct SMpBarByteVal8_B {
    uint8_t m_by;
    int Get() const;
};
struct SMpBarByteVal8_C {
    uint8_t m_by;
    int Get() const;
};
struct SMpBarByteVal8_D {
    uint8_t m_by;
    int Get() const;
};
struct SMpBarByteVal8_E {
    uint8_t m_by;
    int Get() const;
};
struct SMpBarByteVal8_F {
    uint8_t m_by;
    int Get() const;
};
struct SMpBarByteVal8_G {
    uint8_t m_by;
    int Get() const;
};
struct SMpBarByteVal8_H {
    uint8_t m_by;
    int Get() const;
};

struct SMpBarBitField8 {
    uint8_t m_by;
    int TestBit(int nBit) const;
};

struct SMpBarBitField32 {
    uint32_t m_dw;
    int TestBit(int nBit) const;
    void SetBit(int nBit, int bFlag);
};

enum EFleet {
    FLEET_MIN       = 0,
    FLEET_PROXY_MIN = 0x3F,
    NUM_FLEET       = 0x45,
};

enum EItem {
    ITEM_MIN     = 0,
    NUM_ITEM     = 0xE7,
    INVALID_ITEM = 0xE8,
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

enum EItemOwnerType {
    ITEMOWNER_PLAYER = 0,
};

enum ESkill {
    SKILL_MIN = 0,
};

enum ECabinKind {
    CABINKIND_MAST = 0,
};

enum EPost {
    POST_MIN = 0,
};

enum ESex {
    SEX_MALE = 0,
};

enum EInfoLevel {
    INFO_LEVEL_NONE = 0,
};

enum EScheme {
    SCHEME_MIN = 0,
};

enum ERequestPerson {
    REQUESTPERSON_MIN = 0,
};

enum ERequestKind {
    REQUEST_KIND_LETTER = 0,
};

struct SItemOwner {
    SItemOwner(EItemOwnerType eType);
    virtual ~SItemOwner();

    int   m_eType;  // +0x08
    int   m_nID;    // +0x0C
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
    int GetKind() const;
    void SetFlag5(int bFlag);
    SItemOwner GetOwner() const;
    int GetBonus() const;
    int IsFlag3() const;
    uint32_t GetPrice() const;
    void SetDiscoverable(int bFlag);
    int IsOwnedByPlayer() const;
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip);
};

class CFleet {
public:
    int GetDestTown() const;                            // 0x1400f0be0 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetCrew();                                      // 0x1400f0fd0 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    int GetOrder() const;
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

extern int  fn_1400f31e0(void* a1);
extern int  fn_1400f35c0(void* a1);
extern int  fn_1400f5480(void* a1);
extern int  fn_1400f9350(void* a1);
extern void fn_1400fea80(void* a1, int a2);

class CPlayerPerson {
public:
    BOOL IsTreasureMapFlag() const;
    void SetTreasureMapFlag(int bFlag); // 0x140153f90

    uint8_t          m_pad00[0x78];  // +0x00..+0x77
    SMpBarBitField32 m_PersonFlags;  // +0x78
};
static_assert(offsetof(CPlayerPerson, m_PersonFlags) == 0x78, "CPlayerPerson::m_PersonFlags");

class CPerson {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual const char* GetShortName() const; // +0x40
    virtual const char* GetFullName() const;  // +0x48
    virtual void vfunc_50();
    virtual void vfunc_58();
    virtual int IsKnown() const;              // +0x60

    EInfoLevel GetInfoLevel() const;
    EPerson GetID() const;
    ESex GetSex() const;
    int GetSkill(ESkill eSkill) const;
    int GetSkillWithCabin(ESkill eSkill, ECabinKind eCabin) const;
    void SetInfoLevel(EInfoLevel eLevel, BOOL bOnlyUpgrade);
    void AddMentalExp(uint32_t dwMentalExp, BOOL bShowEffect);
    int GetTotalLevel() const;
    uint32_t GetMentalExp() const;
    uint32_t GetPhysicalExp() const;
};

class CForce {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    CPerson* GetLeader() const;
    EForce GetID() const;
    uint32_t GetMoney() const;
    void AddMoney(int nDelta);
    void AddSeaPower(ESeaArea eSeaArea, int nDelta);
    int GetSeaPower(ESeaArea eSeaArea) const;
    int GetTotalSeaPower() const;
    EPerson GetLeaderID() const;
    ETown GetHomeTownID() const;
    const char* GetKindName() const;
    int IsPlayerOverlord() const;
    void SubMoney(uint32_t ulAmount);
};

struct SBarmaid {
    SMpBarByteVal8_D m_byPerson; // +0x00
    uint8_t     m_pad01;    // +0x01
    SMpBarByteVal8_C m_byItem;   // +0x02

    EPerson GetPersonID() const;
    EItem GetItemID() const;
};

class CRequest {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    ERequestKind GetKind() const;
    EItem GetItem() const;
    ETown GetTownID() const;
    int GetSubID() const;

    uint8_t     m_pad08[0x07]; // +0x08..+0x0E
    SMpBarByteVal8_G m_byTargetTown;     // +0x0F
    uint8_t     m_pad10;       // +0x10
    SMpBarByteVal8_F m_byPersonOrPirate; // +0x11
};
static_assert(offsetof(CRequest, m_byTargetTown) == 0x0F, "CRequest::m_byTargetTown");
static_assert(offsetof(CRequest, m_byPersonOrPirate) == 0x11, "CRequest::m_byPersonOrPirate");

struct SExtraSpeaker : SRequestPersonName {};

struct SRequestPerson {
    int GetReward() const;
};

class CScheme {
public:
    int CreateBuyShare(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays);
    int CreateLureFleet(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays);
    int CreateForgeDocument(int nActorForce, int nActorPerson, int nTargetForce, int nTargetForce2, int nDays);
    int CreateSpreadRumor(int nActorForce, int nActorPerson, int nTargetForce, int nTown, int nDays);
};

class CSchemeElement {
public:
    CScheme* GetFreeScheme(EScheme eMin, EScheme eMax);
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
    int CheckHostile();
    void UpdateView();
    void RefreshView();
    void PassDays(int nDays);
};

class CDk4Game;

class CDk4Game {
public:
    int GetCurrentFacility() const;
    BOOL IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};

class CSound {
public:
    BOOL IsSePlaying(int nSeId);
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos);
    void StopSe(int nSeId, int nFadeMs);
    void PlayBgm(int nBgmId, int bForce, int bLoop, float fStartPos);
    void StopBgm(int nFadeMs);
};

struct SElementalMenuItem {
    const char* pszText;
    int         bVisible;
    int         bEnabled;
    int         nFlags;
};

struct SMenuOption {
    SMenuOption(int nArg1, int nArg2);
    int m_bDisableCancel;
    int m_nDefaultIndex;
};

extern CDk4Game g_Dk4Game;
extern CSound g_Sound;

extern CTown* GetCurrentTown();
extern ETown GetCurrentTownID();
extern CTown* GetTownByID(int eTown);
extern CTradingItem* GetTradingItem(int nId);
extern CFleet* GetFleet(int nId);
extern CItem* GetItem(int nItemID);
extern CVillage* GetVillage(EVillage eVillage);
extern CPerson* GetPerson(int nId);
extern CPerson* GetPlayerPersonLocal();
extern CForce* GetForce(int eForce);
extern CForce* GetPlayerForce();
extern int GetPlayerForceIdHelper();
extern CRequest* GetRequest(int nId);
extern const SRequestPerson* GetRequestPerson(ERequestPerson ePerson);
extern const SBarmaid* FindBarmaidByTown(int nTown);
extern CFleetElement* GetFleetElement();
extern CSchemeElement* GetSchemeElement();
extern CWorldData* GetWorldData();
extern const SSeaAreaData* GetSeaAreaData(int nSeaArea);
extern const char* GetSchemeKindName(ESchemeKind eKind);
extern int GetTownBgm(ETown eTown);
extern int GetCrtRandMod(int nMod);
extern char* LongToString(int32_t nValue);
extern const char* FormatLatLonString(const SPoint2D& rPos);
extern int GetKnownEnemyForcesInCurSeaArea(int* aeOut);
extern int SelectTargetForce(int eExcludeForce, int nMode, BOOL bAllForces);
extern int SelectForce(const int* paeForce, int nCount, int nPriority);
extern int SelectTown(const int* paeTown, int nCount, int nPriority);
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOption);
extern BOOL DivideCrew(int nExtraCrew, int nPriority);

extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);
extern void ShowExtraMessageId(const SExtraSpeaker* pSpeaker, int nMsgId, ...);
extern void ShowHeroMessageTable(const int* panMsgTable, ...);
extern void ShowHeroMessageId(int nMsgId, ...);
extern void ShowPostMessageTable(int nPost, const int* panMsgTable, ...);
extern void ShowPostMessageId(int nPost, int nMsgId, ...);
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);
extern BOOL ShowYesNoPostTable(int nPost, const int* panMsgTable, ...);
extern void ShowNarrationMessageId(int nMsgId, ...);

extern const int g_anMsgBarmaidGift1[];     // 0x14055f180
extern const int g_anMsgBarmaidGift2[];     // 0x14055f1a0
extern const int g_anMsgTreatConfirm[];     // 0x14055f1c0
extern const int g_anMsgTreatHigh[];        // 0x14055f1e8
extern const int g_anMsgTreatLow[];         // 0x14055f208
extern const int g_anMsgHireNoMoney[];      // 0x14055f228
extern const int g_anMsgHireConfirm[];      // 0x14055f250
extern const int g_anMsgHireStart[];        // 0x14055f278
extern const int g_anMsgSchemeStart[];      // 0x14055f2a0
extern const int g_anMsgSchemeIntro[];      // 0x14055f2c8
extern const int g_anMsgSchemeSelectLure[]; // 0x14055f2f0
extern const int g_anMsgSchemeSelectRumor[];// 0x14055f318
extern const int g_anMsgSchemeLureHigh[];   // 0x14055f368
extern const int g_anMsgSchemeForgeHigh[];  // 0x14055f390
extern const int g_anMsgSchemeRumorHigh[];  // 0x14055f3b8
extern const int g_anMsgSchemeDone[];       // 0x14055f3e0
extern const int g_anMsgSchemeSelectBribe[];// 0x14055f410
extern const int g_anMsgSchemeBribeHigh[];  // 0x14055f438
extern const int g_anMsgSchemeNoSlot[];     // 0x14055f460
extern const int g_anMsgSchemeLowChance[];  // 0x14055f488
extern const int g_anMsgHireNeedMin[];      // 0x14055f4b0
extern const int g_anMsgHireNeedMax[];      // 0x14055f4d8
extern const int g_anMsgSchemeOverlord[];   // 0x14055f500
extern const int g_anMsgHireFull[];         // 0x14055f528

static int s_nBarMenuCursor;

static uint8_t BitMask8(int nBit);
static uint32_t BitMask32(int nBit);
static CFleet* GetPlayerFleet();
static CPlayerFleetData* GetPlayerFleetData();
static int CollectForceTownsInSeaArea(EForce eForce, ETown* paeTown);
static EForce SelectSchemeTargetForce();
static ETown SelectSchemeTargetTown(ESchemeKind eKind, ETown* paeTown, int nCount);
static void CheckBarRequestEvent();

static EFleet& operator++(EFleet& e);
static EForce& operator++(EForce& e);
static EItem& operator++(EItem& e);
static ETown& operator++(ETown& e);
static ETownFashion& operator++(ETownFashion& e);
static EVillage& operator++(EVillage& e);

// FUNCTION: DK4HD 0x14014cc80
CBar::CBar() {
    m_bTreatedDrinks = 0;
    m_nTalkGuard = 5;
}

// FUNCTION: DK4HD 0x14014ccd0
CBar::~CBar() {
}

// 0x14014ccf0: compiler-generated CBar::'scalar deleting destructor'

// FUNCTION: DK4HD 0x14014cd60
inline int SMpBarByteVal8::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14014cd80
int CBar::TalkOtherTownFashion(CPerson* pPerson) {
    if (m_nTalkGuard == 2) {
        return FALSE;
    }
    if (m_nTalkGuard == 5) {
        m_nTalkGuard = 2;
    }
    CTown* pCurTown = GetCurrentTown();
    ETown aeTownTable[NUM_TOWN];
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        if (pCurTown->GetID() != eTown) {
            CTown* pTown = GetTownByID(eTown);
            if (pTown->IsValid() && pTown->GetSeaArea() == pCurTown->GetSeaArea()) {
                for (ETownFashion eTownFashion = TOWNFASHION_MIN; eTownFashion < NUM_TOWNFASHION; ++eTownFashion) {
                    STownFashion* pFashion = reinterpret_cast<STownFashion*>(pTown->GetFashion(eTownFashion));
                    if (pFashion->IsValid() && pFashion->GetProgress() < 150) {
                        aeTownTable[nCount] = eTown;
                        ++nCount;
                        break;
                    }
                }
            }
        }
    }
    if (nCount > 0) {
        CTown* pTown = GetTownByID(aeTownTable[GetCrtRandMod(nCount)]);
        if (pTown != NULL) {
            STownFashion* pFashion = static_cast<CTown*>(pTown)->GetLatestFashion();
            int nProgress = pFashion->GetProgress();
            if (pFashion->IsValid() && nProgress > 0) {
                CTradingItem* pItem = GetTradingItem(pFashion->GetGoods());
                if (pItem != NULL) {
                    ShowPersonMessageId(pPerson, (nProgress < 50) ? 0x3EF : 0x3F0, pTown->GetName(), pItem->GetName());
                    return TRUE;
                }
            }
        }
    }
    return TalkFleetInfo(pPerson);
}

// FUNCTION: DK4HD 0x14014d190
int CBar::TalkFleetInfo(CPerson* pPerson) {
    if (m_nTalkGuard == 3) {
        return FALSE;
    }
    if (m_nTalkGuard == 5) {
        m_nTalkGuard = 3;
    }
    EFleet aeFleetTable[NUM_FLEET];
    CTown* pCurTown = GetCurrentTown();
    int nCount = 0;
    for (EFleet eFleet = FLEET_MIN; eFleet < FLEET_PROXY_MIN; ++eFleet) {
        CFleet* pFleet = GetFleet(eFleet);
        if (pFleet != NULL && pFleet->IsValid() && !fn_1400f9350(pFleet) && GetPlayerForceIdHelper() != pFleet->GetForceID()) {
            ETown eTown = (ETown)pFleet->GetTownID();
            if (eTown != INVALID_TOWN) {
                CTown* pTown = GetTownByID(eTown);
                if (pTown != NULL && pTown->GetCultureID() == pCurTown->GetCultureID()) {
                    aeFleetTable[nCount] = eFleet;
                    ++nCount;
                }
            }
        }
    }
    if (nCount > 0) {
        CFleet* pFleet = GetFleet(aeFleetTable[GetCrtRandMod(nCount)]);
        if (pFleet != NULL) {
            fn_1400fea80(pFleet, 1);
            CTown* pTown = GetTownByID(pFleet->GetTownID());
            EForce eForce = (EForce)pFleet->GetForceID();
            if (eForce != INVALID_FORCE) {
                CForce* pForce = GetForce(eForce);
                ShowPersonMessageId(pPerson, 0x3F1, pForce->GetName(), pTown->GetName());
            } else {
                ShowPersonMessageId(pPerson, 0x4B4, pTown->GetName());
            }
            return TRUE;
        }
    }
    return TalkItemHint(pPerson);
}

// FUNCTION: DK4HD 0x14014d590
int CBar::TalkItemHint(CPerson* pPerson) {
    EItem aeItemTable[NUM_ITEM];
    const char* as_szDegreeName[3] = {
        "\x82\xbf\x82\xe5\x82\xc1",
        "\x82\xb8\x82\xc1",
        "\x82\xb8\x81[\x82\xc1",
    };
    const char* as_szNorthSouthName[2] = {
        "\x96k",
        "\x93\xec",
    };
    const char* as_szEastWestName[2] = {
        "\x93\x8c",
        "\x90\xbc",
    };
    ESeaArea eSeaArea = GetCurrentTown()->GetSeaArea();
    if (m_nTalkGuard == 0) {
        return FALSE;
    }
    if (m_nTalkGuard == 5) {
        m_nTalkGuard = 0;
    }
    int nCount = 0;
    for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
        aeItemTable[eItem] = INVALID_ITEM;
        CItem* pItem = GetItem(eItem);
        if (pItem != NULL && pItem->GetSeaArea() == eSeaArea && !pItem->IsDiscovered() && pItem->CanDiscover() && pItem->GetKind() != 8) {
            aeItemTable[nCount] = eItem;
            ++nCount;
        }
    }
    if (nCount > 0) {
        SPoint sTownPos = reinterpret_cast<CLocator*>(reinterpret_cast<char*>(GetCurrentTown()) + 8)->GetPos();
        SPoint posOld;
        posOld.x = 40000;
        posOld.y = 20000;
        SPoint pos;
        pos.x = 40000;
        pos.y = 20000;
        EItem eBestItem = INVALID_ITEM;
        int nBestNS, nBestEW, nCurNS, nCurEW;
        nBestNS = nBestEW = nCurNS = nCurEW = 0;
        for (int i = 0; nCount > i; ++i) {
            CItem* pItem = GetItem(aeItemTable[i]);
            SPoint sItemPos = pItem->GetPos();
            if (sTownPos.x > sItemPos.x) {
                pos.x = sTownPos.x - sItemPos.x;
                nCurEW = 1;
            } else {
                pos.x = sItemPos.x - sTownPos.x;
                nCurEW = 0;
            }
            if (sTownPos.y > sItemPos.y) {
                pos.y = sTownPos.y - sItemPos.y;
                nCurNS = 0;
            } else {
                pos.y = sItemPos.y - sTownPos.y;
                nCurNS = 1;
            }
            if (posOld.x > pos.x && posOld.y > pos.y) {
                eBestItem = aeItemTable[i];
                posOld = pos;
                nBestNS = nCurNS;
                nBestEW = nCurEW;
            }
        }
        if (eBestItem != INVALID_ITEM) {
            CItem* pItem = GetItem(eBestItem);
            if (pItem != NULL) {
                int nDegY = 0;
                int nDegX = 0;
                if (posOld.x >= 2000) {
                    nDegX = 2;
                } else if (posOld.x >= 500) {
                    nDegX = 1;
                }
                if (posOld.y >= 2000) {
                    nDegY = 2;
                } else if (posOld.y >= 500) {
                    nDegY = 1;
                }
                if (posOld.x >= 150 && posOld.y >= 150) {
                    ShowPersonMessageId(pPerson, 0x3E9, pItem->GetName(), as_szDegreeName[nDegY], as_szNorthSouthName[nBestNS], as_szDegreeName[nDegX], as_szEastWestName[nBestEW]);
                } else if (posOld.x >= 150 && posOld.y < 150) {
                    ShowPersonMessageId(pPerson, 0x3EA, pItem->GetName(), as_szDegreeName[nDegX], as_szEastWestName[nBestEW]);
                } else if (posOld.x < 150 && posOld.y >= 150) {
                    ShowPersonMessageId(pPerson, 0x3EB, pItem->GetName(), as_szDegreeName[nDegY], as_szNorthSouthName[nBestNS]);
                } else {
                    ShowPersonMessageId(pPerson, 0x3EC, pItem->GetName());
                }
                int nStage = pPerson->GetInfoLevel();
                if (nStage == 2) {
                    ShowPersonMessageId(pPerson, 0x3E8, reinterpret_cast<CLocator*>(reinterpret_cast<char*>(pItem) + 8)->GetCoordString());
                    pItem->SetFlag5(1);
                }
                return TRUE;
            }
        }
    }
    return TalkTownFashion(pPerson);
}

// FUNCTION: DK4HD 0x14014def0
int CBar::TalkTownFashion(CPerson* pPerson) {
    if (m_nTalkGuard == 1) {
        return FALSE;
    }
    if (m_nTalkGuard == 5) {
        m_nTalkGuard = 1;
    }
    STownFashion* pFashion = static_cast<CTown*>(GetCurrentTown())->GetLatestFashion();
    int nProgress = pFashion->GetProgress();
    if (pFashion->IsValid() && nProgress > 0 && nProgress < 150) {
        CTradingItem* pItem = GetTradingItem(pFashion->GetGoods());
        if (pItem != NULL) {
            ShowPersonMessageId(pPerson, (nProgress < 50) ? 0x3ED : 0x3EE, pItem->GetName());
            return TRUE;
        }
    }
    return TalkOtherTownFashion(pPerson);
}

// FUNCTION: DK4HD 0x14014e030
static void CheckBarRequestEvent() {
    CRequest* pReq = reinterpret_cast<CRequest*>(GetRequest(0x45));
    if (pReq->IsValid() && !reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->IsTreasureMapFlag()) {
        if (pReq->GetTownID() == GetCurrentTownID()) {
            if (reinterpret_cast<const CRequest*>(pReq)->GetKind() == 6) {
                reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapFlag(1);
                ShowExtraMessageId(reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)pReq->GetSubID())), 0xB4B);
            } else if (reinterpret_cast<const CRequest*>(pReq)->GetKind() == 5) {
                reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapFlag(1);
                const SRequestPerson* pSub = GetRequestPerson((ERequestPerson)pReq->GetSubID());
                ShowExtraMessageId(reinterpret_cast<const SExtraSpeaker*>(pSub), 0xB4C);
                int nReward = pSub->GetReward();
                ShowNarrationMessageId(0x14A, LongToString(nReward));
                g_Sound.PlaySe(0x0A, 2, 1, 0.0f);
                GetPlayerForce()->AddMoney(nReward);
            }
        } else {
            CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
            switch (reinterpret_cast<const CRequest*>(pReq)->GetKind()) {
            case 3:
                if (GetCurrentTown()->GetCultureID() == GetTownByID(pReq->GetTownID())->GetCultureID()) {
                    ShowPersonMessageId(pMaster, 0xB4D, reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)pReq->GetSubID()))->GetName(), GetTownByID(pReq->GetTownID())->GetName());
                }
                break;
            case 5:
            case 6:
                if (GetCurrentTown()->GetSeaArea() == GetTownByID(pReq->GetTownID())->GetSeaArea()) {
                    ShowPersonMessageId(pMaster, 0xB4E, reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)pReq->GetSubID()))->GetName(), GetTownByID(pReq->GetTownID())->GetName());
                }
                break;
            case 8: {
                CItem* pItem = GetItem(reinterpret_cast<const CRequest*>(pReq)->GetItem());
                SItemOwner sItemOwner = pItem->GetOwner();
                if (sItemOwner.m_eType == 4 && GetTownByID((ETown)sItemOwner.m_nID)->GetSeaArea() == GetCurrentTown()->GetSeaArea()) {
                    ShowPersonMessageId(pMaster, 0xB4F, pItem->GetName(), GetTownByID(pReq->GetTownID())->GetName());
                }
                break;
            }
            }
        }
    }
}

// FUNCTION: DK4HD 0x14014e590
int CBar::ExecBribeScheme(CScheme* pScheme, CForce* pTargetForce, ETown eTown) {
    EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)2);
    CPerson* pMate = GetPerson(eMate);
    int nMateAbility = pMate->GetSkill((ESkill)8);
    int nLeaderAbility = pTargetForce->GetLeader()->GetSkill((ESkill)8);
    if (nMateAbility - nLeaderAbility / 2 > 50) {
        CTown* pTown = GetTownByID(eTown);
        if (!ShowYesNoPostTable(2, g_anMsgSchemeBribeHigh, pTown->GetName(), pTargetForce->GetName())) {
            return FALSE;
        }
    } else {
        if (!ShowYesNoPostTable(2, g_anMsgSchemeLowChance)) {
            return FALSE;
        }
    }
    pScheme->CreateBuyShare(GetPlayerForceIdHelper(), eMate, pTargetForce->GetID(), eTown, GetCrtRandMod(5) + 8);
    return TRUE;
}

// FUNCTION: DK4HD 0x14014e770
int CBar::ExecLureScheme(CScheme* pScheme, CForce* pTargetForce, ETown eTown) {
    EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)2);
    CPerson* pMate = GetPerson(eMate);
    int nMateAbility = pMate->GetSkill((ESkill)8);
    int nLeaderAbility = pTargetForce->GetLeader()->GetSkill((ESkill)8);
    if (nMateAbility - nLeaderAbility / 2 > 20) {
        CTown* pTown = GetTownByID(eTown);
        if (!ShowYesNoPostTable(2, g_anMsgSchemeLureHigh, pTargetForce->GetName(), pTown->GetName())) {
            return FALSE;
        }
    } else {
        if (!ShowYesNoPostTable(2, g_anMsgSchemeLowChance)) {
            return FALSE;
        }
    }
    pScheme->CreateLureFleet(GetPlayerForceIdHelper(), eMate, pTargetForce->GetID(), eTown, GetCrtRandMod(5) + 8);
    return TRUE;
}

// FUNCTION: DK4HD 0x14014e950
int CBar::ExecForgeDocScheme(CScheme* pScheme, CForce* pTargetForce) {
    EForce eTarget2 = (EForce)SelectTargetForce(pTargetForce->GetID(), 4, 0);
    if (eTarget2 != INVALID_FORCE) {
        CForce* pTargetForce2 = GetForce(eTarget2);
        EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)2);
        CPerson* pMate = GetPerson(eMate);
        int nMateAbility = pMate->GetSkill((ESkill)8);
        int nLeaderAbility = pTargetForce->GetLeader()->GetSkill((ESkill)8);
        if (nMateAbility - nLeaderAbility / 2 > 30) {
            if (!ShowYesNoPostTable(2, g_anMsgSchemeForgeHigh, pTargetForce->GetName(), pTargetForce2->GetName())) {
                return FALSE;
            }
        } else {
            if (!ShowYesNoPostTable(2, g_anMsgSchemeLowChance)) {
                return FALSE;
            }
        }
        pScheme->CreateForgeDocument(GetPlayerForceIdHelper(), eMate, pTargetForce->GetID(), pTargetForce2->GetID(), GetCrtRandMod(5) + 8);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14014eb80
int CBar::ExecRumorScheme(CScheme* pScheme, CForce* pTargetForce, ETown eTown) {
    EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)2);
    CPerson* pMate = GetPerson(eMate);
    int nMateAbility = pMate->GetSkill((ESkill)8);
    int nLeaderAbility = pTargetForce->GetLeader()->GetSkill((ESkill)8);
    if (nMateAbility - nLeaderAbility / 2 > 40) {
        CTown* pTown = GetTownByID(eTown);
        if (!ShowYesNoPostTable(2, g_anMsgSchemeRumorHigh, pTown->GetName(), pTargetForce->GetName())) {
            return FALSE;
        }
    } else {
        if (!ShowYesNoPostTable(2, g_anMsgSchemeLowChance)) {
            return FALSE;
        }
    }
    pScheme->CreateSpreadRumor(GetPlayerForceIdHelper(), eMate, pTargetForce->GetID(), eTown, GetCrtRandMod(5) + 8);
    return TRUE;
}

// FUNCTION: DK4HD 0x14014ed60
void CBar::HaveDrink() {
    m_nTalkGuard = 5;
    CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
    CForce* pForce = GetPlayerForce();
    int nCost = m_bHighClass ? 10 : 5;
    if (pForce->GetMoney() < (uint32_t)nCost) {
        ShowPersonMessageId(pMaster, m_bHighClass ? 0x3CA : 0x3CB);
        return;
    } else {
        ShowPersonMessageId(pMaster, m_bHighClass ? 0x39 : 0x3A);
        pForce->SubMoney(nCost);
    }
    m_pTownScene->UpdateView();
    if (!g_Sound.IsSePlaying(0x40)) {
        g_Sound.StopBgm(0);
        g_Sound.PlaySe(0x40, 1, 0, 0.0f);
    }
    if (!TellForceInfo() && !TellUndiscoveredTown()) {
        CheckDiscoverableItem();
    }
    const SBarmaid* pBarmaidInfo = FindBarmaidByTown(GetCurrentTownID());
    if (pBarmaidInfo != NULL && pForce->GetMoney() >= 20) {
        CPerson* pBarmaid = GetPerson(pBarmaidInfo->GetPersonID());
        ShowPersonMessageId(pMaster, m_bHighClass ? 0x3B : 0x3C, pBarmaid->GetShortName());
        switch (pBarmaid->GetInfoLevel()) {
        case 0:
            ShowPersonMessageId(pBarmaid, 0x3D);
            break;
        case 1:
            ShowPersonMessageId(pBarmaid, 0x3E);
            break;
        case 2:
            ShowPersonMessageId(pBarmaid, 0x3F, GetPlayerPersonLocal()->GetShortName());
            break;
        }
        if (ShowYesNoPersonId(pBarmaid, 0x40)) {
            ShowPersonMessageId(pMaster, m_bHighClass ? 0x41 : 0x42);
            pForce->SubMoney(m_bHighClass ? 20 : 10);
        } else {
            ShowPersonMessageId(pBarmaid, 0x3D2);
            return;
        }
        ETown eCurTown = GetCurrentTownID();
        int bCanGiveItem = TRUE;
        CRequest* pReq = reinterpret_cast<CRequest*>(GetRequest(0x45));
        if (pReq->IsValid() && !reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->IsTreasureMapFlag()) {
            switch (reinterpret_cast<const CRequest*>(pReq)->GetKind()) {
            case 7:
            case 8:
            case 9:
                if (FindBarmaidByTown(eCurTown)->GetItemID() == reinterpret_cast<const CRequest*>(pReq)->GetItem()) {
                    bCanGiveItem = FALSE;
                }
                break;
            }
        }
        switch (pBarmaid->GetInfoLevel()) {
        case 0:
            TalkBarmaidFirstMeet(eCurTown, pBarmaid);
            break;
        case 1:
            if (bCanGiveItem) {
                TalkBarmaidStage1(eCurTown, pBarmaid);
            }
            break;
        case 2:
            TalkBarmaidStage2(eCurTown, pBarmaid);
            break;
        }
    }
}

// FUNCTION: DK4HD 0x14014f2d0
void CBar::TreatDrinks() {
    CTown* pTown = GetCurrentTown();
    int nDev = pTown->GetDevelop(TOWNDEVELOP_DEVELOP);
    int nCost = nDev / 25 + 100;
    if (!ShowYesNoPostTable(3, g_anMsgTreatConfirm, LongToString(nCost))) {
        return;
    }
    CForce* pForce = GetPlayerForce();
    CPerson* pMaster = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
    CPerson* pSailor = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(0x0D));
    const char* pszHeroName = GetPlayerPersonLocal()->GetFullName();
    int nGender = GetPlayerPersonLocal()->GetSex();
    if (m_bHighClass) {
        ShowHeroMessageTable(g_anMsgTreatHigh);
        if (pForce->GetMoney() >= (uint32_t)nCost) {
            ShowPersonMessageId(pMaster, 0x40A, pszHeroName);
            g_Sound.PlaySe(7, 2, 1, 0.0f);
            ShowPersonMessageId(pSailor, 0x40C, pszHeroName, (nGender == 0) ? "\x92U\x93\xdf" : "\x8eo\x82\xb3\x82\xf1");
        } else {
            ShowPersonMessageId(pMaster, 0x3CA);
            return;
        }
    } else {
        ShowHeroMessageTable(g_anMsgTreatLow);
        if (pForce->GetMoney() >= (uint32_t)nCost) {
            ShowPersonMessageId(pMaster, 0x40D, pszHeroName, (nGender == 0) ? "\x92U\x93\xdf" : "\x8eo\x82\xb3\x82\xf1");
            g_Sound.PlaySe(7, 2, 1, 0.0f);
            ShowPersonMessageId(pSailor, 0x40F);
        } else {
            ShowPersonMessageId(pMaster, 0x3CB);
            return;
        }
    }
    m_bTreatedDrinks = 1;
    pForce->SubMoney(nCost);
    m_pTownScene->UpdateView();
    if (GetCrtRandMod(30) == 0) {
        pForce->AddSeaPower(pTown->GetSeaArea(), 1);
    }
    ETown eCurTown = GetCurrentTownID();
    if (!TellBonusItem(eCurTown) && !TellEnemyFleet() && !TellPirateFleet(eCurTown) && !TellActiveFleet(eCurTown) && !TellTownState(eCurTown)) {
        TellVillageCoord(eCurTown);
    }
}

// FUNCTION: DK4HD 0x14014f6c0
int SMpBarByteVal8_B::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x14014f6e0
static uint8_t BitMask8(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x14014f730
void CBar::HireSailors() {
    if (GetPlayerFleet()->GetCrew() == fn_1400f31e0(GetPlayerFleet())) {
        ShowPostMessageTable(1, g_anMsgHireFull);
        return;
    }
    int nCost = GetCurrentTown()->GetDevelop(TOWNDEVELOP_DEVELOP) / 5 + 500;
    if (GetPlayerForce()->GetMoney() < (uint32_t)nCost) {
        ShowPostMessageTable(1, g_anMsgHireNoMoney);
        return;
    }
    if (!ShowYesNoPostTable(1, g_anMsgHireConfirm, LongToString(nCost))) {
        return;
    }
    CFleet* pFleet = GetPlayerFleet();
    int nCurSailors = pFleet->GetCrew();
    int nMinSailors = fn_1400f35c0(pFleet);
    int nMaxSailors = fn_1400f31e0(pFleet);
    int nTotalHired = 0;
    int bFirst = TRUE;
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
        GetPlayerForce()->SubMoney(nCost);
        m_pTownScene->UpdateView();
        int nHired = (uint32_t)nCost / (uint32_t)((m_bTreatedDrinks ? 20 : 50) - GetCrtRandMod(5)) + GetCrtRandMod(5);
        if (bFirst) {
            ShowPostMessageTable(1, g_anMsgHireStart);
            ShowPersonMessageId(reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(0x0D)), 0x433);
            bFirst = FALSE;
        }
        ShowPostMessageId(1, 0x430, LongToString(nHired));
        m_pTownScene->PassDays(1);
        nTotalHired += nHired;
        int nNowSailors = nCurSailors + nTotalHired;
        if (GetPlayerForce()->GetMoney() >= (uint32_t)nCost && nNowSailors < nMaxSailors) {
            if (nNowSailors < nMinSailors) {
                if (!ShowYesNoPostTable(1, g_anMsgHireNeedMin, LongToString(nMinSailors - nNowSailors))) {
                    break;
                }
            } else {
                if (!ShowYesNoPostTable(1, g_anMsgHireNeedMax, LongToString(nMaxSailors - nNowSailors))) {
                    break;
                }
            }
        } else {
            break;
        }
    }
    DivideCrew(nTotalHired, 0x191);
}

// FUNCTION: DK4HD 0x14014fab0
int STownFashion::GetProgress() const {
    return reinterpret_cast<const SMpBarByteVal8&>(progress).Get();
}

// FUNCTION: DK4HD 0x14014fb00
int CBar::TellForceInfo() {
    ESeaArea eSeaArea = GetCurrentTown()->GetSeaArea();
    int nCount = 0;
    EForce aeForceTable[NUM_FORCE];
    for (EForce eForce = FORCE_MIN; eForce < NUM_FORCE; ++eForce) {
        CForce* pForce = GetForce(eForce);
        if (pForce != NULL && pForce->IsValid() && pForce->GetSeaPower(eSeaArea) > 0) {
            CPerson* pLeader = GetPerson(pForce->GetLeaderID());
            if (pLeader != NULL && pLeader->GetInfoLevel() == 0 && !pLeader->IsKnown()) {
                aeForceTable[nCount] = eForce;
                ++nCount;
            }
        }
    }
    if (nCount > 0) {
        CForce* pForce = GetForce(aeForceTable[GetCrtRandMod(nCount)]);
        if (pForce != NULL) {
            CPerson* pLeader = GetPerson(pForce->GetLeaderID());
            if (pLeader != NULL) {
                pLeader->SetInfoLevel((EInfoLevel)1, 1);
                ShowPersonMessageId(
                    reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())),
                    m_bHighClass ? 0x3CC : 0x3CD,
                    pLeader->GetFullName(),
                    GetTownByID(pForce->GetHomeTownID())->GetName(),
                    pForce->GetKindName());
                if (GetCurrentTown()->GetShare(pForce->GetID()) > 0) {
                    m_pTownScene->RefreshView();
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14014ff10
void CBar::CheckDiscoverableItem() {
    int nCount = 0;
    EItem aeItemTable[NUM_ITEM];
    ESeaArea eSeaArea = GetCurrentTown()->GetSeaArea();
    if (m_bHighClass) {
        EItem eItem;
        for (eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
            CItem* pItem = GetItem(eItem);
            if (pItem != NULL && pItem->CanDiscover() && !pItem->IsDiscovered() && eSeaArea == pItem->GetSeaArea()) {
                return;
            }
        }
        for (eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
            CItem* pItem = GetItem(eItem);
            if (pItem->GetBonus() == 0 && !pItem->IsFlag3() && !pItem->IsDiscovered() && !pItem->CanDiscover() && eSeaArea == pItem->GetSeaArea()) {
                aeItemTable[nCount] = eItem;
                ++nCount;
            }
        }
        if (nCount > 0) {
            EItem eBestItem = aeItemTable[0];
            uint32_t dwMinPrice = GetItem(eBestItem)->GetPrice();
            for (int i = 1; i < nCount; ++i) {
                uint32_t dwPrice = GetItem(aeItemTable[i])->GetPrice();
                if (dwPrice < dwMinPrice) {
                    eBestItem = aeItemTable[i];
                    dwMinPrice = dwPrice;
                }
            }
            CItem* pItem = GetItem(eBestItem);
            ESeaArea eItemSea = pItem->GetSeaArea();
            if (GetPlayerForce()->GetSeaPower(eItemSea) > (int)(dwMinPrice / 20)) {
                CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
                ShowPersonMessageId(pMaster, 0x401, pItem->GetName(), GetSeaAreaData(eItemSea)->GetName());
                if (GetPlayerForce()->GetTotalSeaPower() >= 20000) {
                    ShowPersonMessageId(pMaster, 0x409);
                }
                pItem->SetDiscoverable(1);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401503b0
int CBar::TellUndiscoveredTown() {
    int nCulture = GetCurrentTown()->GetCultureID();
    int nCount = 0;
    ETown aeTownTable[NUM_TOWN];
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = GetTownByID(eTown);
        if (pTown->IsValid() && pTown->GetCultureID() == nCulture && !pTown->IsDiscovered()) {
            aeTownTable[nCount] = eTown;
            ++nCount;
        }
    }
    if (nCount > 0) {
        CTown* pTown = GetTownByID(aeTownTable[GetCrtRandMod(nCount)]);
        ShowPersonMessageId(
            reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())),
            m_bHighClass ? 0x3CE : 0x3CF,
            pTown->GetName());
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401505f0
void CBar::TalkRandomBarmaid(CPerson* pPerson) {
    int bTalked = FALSE;
    switch (GetCrtRandMod(4)) {
    case 0:
        bTalked = TalkItemHint(pPerson);
        break;
    case 1:
        bTalked = TalkTownFashion(pPerson);
        break;
    case 2:
        bTalked = TalkOtherTownFashion(pPerson);
        break;
    case 3:
        bTalked = TalkFleetInfo(pPerson);
        break;
    }
    if (!bTalked) {
        ShowPersonMessageId(pPerson, 0x3D0);
    }
}

// FUNCTION: DK4HD 0x1401506f0
static int CollectForceTownsInSeaArea(EForce eForce, ETown* paeTown) {
    ESeaArea eSeaArea = GetCurrentTown()->GetSeaArea();
    int nCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = GetTownByID(eTown);
        if (pTown->IsValid() && pTown->IsDiscovered() && pTown->GetSeaArea() == eSeaArea && pTown->GetShare(eForce) > 0) {
            paeTown[nCount] = eTown;
            ++nCount;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x140150810
CScheme* CSchemeElement::GetFreePlayerScheme() {
    return GetFreeScheme((EScheme)4, (EScheme)0x0E);
}

// FUNCTION: DK4HD 0x140150860
EItem SBarmaid::GetItemID() const {
    return (EItem)m_byItem.Get();
}

// FUNCTION: DK4HD 0x1401508b0
int SMpBarBitField8::TestBit(int nBit) const {
    return m_by & BitMask8(nBit);
}

// FUNCTION: DK4HD 0x140150910
int CBar::TellBonusItem(ETown eTown) {
    int nCount = 0;
    EItem aeItemTable[NUM_ITEM];
    ESeaArea eSeaArea = GetTownByID(eTown)->GetSeaArea();
    EItem eItem;
    for (eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
        CItem* pItem = GetItem(eItem);
        if (pItem != NULL && pItem->CanDiscover() && !pItem->IsDiscovered() && eSeaArea == pItem->GetSeaArea()) {
            return FALSE;
        }
    }
    for (eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
        CItem* pItem = GetItem(eItem);
        if (pItem->GetSeaArea() == eSeaArea && !pItem->IsFlag3() && !pItem->IsDiscovered() && !pItem->CanDiscover()) {
            switch (pItem->GetKind()) {
            case 2:
            case 3:
            case 4:
                aeItemTable[nCount] = eItem;
                ++nCount;
                break;
            }
        }
    }
    if (nCount > 0) {
        EItem eBestItem = aeItemTable[0];
        int nMinBonus = GetItem(eBestItem)->GetBonus();
        for (int i = 1; i < nCount; ++i) {
            int nBonus = GetItem(aeItemTable[i])->GetBonus();
            if (nBonus < nMinBonus) {
                eBestItem = aeItemTable[i];
                nMinBonus = nBonus;
            }
        }
        CItem* pItem = GetItem(eBestItem);
        if ((uint32_t)(GetPlayerPersonLocal()->GetPhysicalExp() + GetPlayerPersonLocal()->GetMentalExp()) >= (uint32_t)(nMinBonus * 250)) {
            CPerson* pSailor = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(0x0D));
            const char* pszTitle = (GetPlayerPersonLocal()->GetSex() == 0) ? "\x92U\x93\xdf" : "\x88\xb7\x82\xb3\x82\xf1";
            ShowPersonMessageId(pSailor, 0x40B, pszTitle, pItem->GetName(), GetSeaAreaData(eSeaArea)->GetName());
            if (GetPlayerPersonLocal()->GetTotalLevel() >= 50) {
                ShowPersonMessageId(pSailor, 0x40E, pszTitle);
            }
            pItem->SetDiscoverable(1);
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140150e10
const char* CLocator::GetCoordString() const {
    return FormatLatLonString(reinterpret_cast<const SPoint2D&>(GetPos()));
}

// FUNCTION: DK4HD 0x140150e60
int CBar::TellPirateFleet(ETown eTown) {
    int nCount = 0;
    EFleet aeFleetTable[NUM_FLEET];
    ESeaArea eSeaArea = GetTownByID(eTown)->GetSeaArea();
    EForce ePlayerForce = GetPlayerForce()->GetID();
    for (EFleet eFleet = FLEET_MIN; eFleet < FLEET_PROXY_MIN; ++eFleet) {
        CFleet* pFleet = GetFleet(eFleet);
        if (pFleet != NULL && pFleet->IsValid() && !fn_1400f9350(pFleet) && pFleet->GetForceID() != ePlayerForce && reinterpret_cast<const CFleet*>(pFleet)->GetOrder() != 6) {
            ETown eDestTown = (ETown)pFleet->GetDestTown();
            if (eDestTown != INVALID_TOWN) {
                CTown* pTown = GetTownByID(eDestTown);
                if (pTown->GetSeaArea() == eSeaArea) {
                    aeFleetTable[nCount] = eFleet;
                    ++nCount;
                }
            }
        }
    }
    if (nCount > 0) {
        CFleet* pFleet = GetFleet(aeFleetTable[GetCrtRandMod(nCount)]);
        if (pFleet != NULL) {
            fn_1400fea80(pFleet, 1);
            EForce eForce = (EForce)pFleet->GetForceID();
            CPerson* pSailor = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(0x0D));
            if (eForce != INVALID_FORCE) {
                CForce* pForce = GetForce(eForce);
                ShowPersonMessageId(pSailor, m_bHighClass ? 0x414 : 0x415, pForce->GetName(), GetTownByID(pFleet->GetDestTown())->GetName());
            } else {
                ShowPersonMessageId(pSailor, m_bHighClass ? 0x4B5 : 0x4B6, GetTownByID(pFleet->GetDestTown())->GetName());
            }
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401512a0
void CBar::TellVillageCoord(ETown eTown) {
    if (GetTownByID(eTown)->GetPlayerShare() <= 30) {
        return;
    }
    int nCount = 0;
    EVillage aeVillageTable[NUM_VILLAGE];
    for (EVillage eVillage = VILLAGE_MIN; eVillage < NUM_VILLAGE; ++eVillage) {
        CVillage* pVillage = GetVillage(eVillage);
        if (pVillage != NULL && !pVillage->IsDiscovered()) {
            aeVillageTable[nCount] = eVillage;
            ++nCount;
        }
    }
    if (nCount > 0) {
        SPoint sTownPos = reinterpret_cast<CLocator*>(reinterpret_cast<char*>(GetTownByID(eTown)) + 8)->GetPos();
        EVillage eBestVillage = INVALID_VILLAGE;
        int nDx, nDy;
        int nBestDx, nBestDy;
        nDx = nBestDx = 40000;
        nDy = nBestDy = 20000;
        for (int i = 0; i < nCount; ++i) {
            EVillage eCurVillage = aeVillageTable[i];
            if (eCurVillage != INVALID_VILLAGE) {
                SPoint sVillagePos = reinterpret_cast<CLocator*>(reinterpret_cast<char*>(GetVillage(eCurVillage)) + 8)->GetPos();
                if (sTownPos.x > sVillagePos.x) {
                    nDx = sTownPos.x - sVillagePos.x;
                } else {
                    nDx = sVillagePos.x - sTownPos.x;
                }
                if (sTownPos.y > sVillagePos.y) {
                    nDy = sTownPos.y - sVillagePos.y;
                } else {
                    nDy = sVillagePos.y - sTownPos.y;
                }
                if ((nBestDx > nDx && nBestDy > nDy) ||
                    (nBestDx > nDx && nBestDy < nDy && nBestDx - nDx > nDy - nBestDy) ||
                    (nBestDx < nDx && nBestDy > nDy && nDx - nBestDx < nBestDy - nDy)) {
                    nBestDx = nDx;
                    nBestDy = nDy;
                    eBestVillage = eCurVillage;
                }
            }
        }
        if (eBestVillage != INVALID_VILLAGE) {
            ShowPersonMessageId(
                reinterpret_cast<CPerson*>(GetTownByID(eTown)->GetGuildPerson(0x0D)),
                m_bHighClass ? 0x4B2 : 0x4B3,
                reinterpret_cast<CLocator*>(reinterpret_cast<char*>(GetVillage(eBestVillage)) + 8)->GetCoordString());
        }
    }
}

// FUNCTION: DK4HD 0x140151780
EPerson SBarmaid::GetPersonID() const {
    return (EPerson)m_byPerson.Get();
}

// FUNCTION: DK4HD 0x1401517c0
int CBar::TellEnemyFleet() {
    int nCount = 0;
    EFleet aeFleetTable[NUM_FLEET];
    EForce ePlayerForce = GetPlayerForce()->GetID();
    for (EFleet eFleet = FLEET_MIN; eFleet < FLEET_PROXY_MIN; ++eFleet) {
        CFleet* pFleet = GetFleet(eFleet);
        if (pFleet != NULL && pFleet->IsValid() && reinterpret_cast<const CFleet*>(pFleet)->GetOrder() == 0 && !fn_1400f9350(pFleet) && pFleet->GetForceID() != ePlayerForce) {
            aeFleetTable[nCount] = eFleet;
            ++nCount;
        }
    }
    if (nCount > 0) {
        CFleet* pFleet = GetFleet(aeFleetTable[GetCrtRandMod(nCount)]);
        if (pFleet != NULL) {
            EForce eForce = (EForce)pFleet->GetForceID();
            if (eForce != INVALID_FORCE) {
                fn_1400fea80(pFleet, 1);
                CForce* pForce = GetForce(eForce);
                CPerson* pSailor = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(0x0D));
                if (m_bHighClass) {
                    ShowPersonMessageId(pSailor, 0x410, GetPlayerPersonLocal()->GetFullName());
                    ShowHeroMessageId(0x3D1);
                    ShowPersonMessageId(pSailor, 0x411, pForce->GetName());
                } else {
                    const char* pszTitle = (GetPlayerPersonLocal()->GetSex() == 0) ? "\x92U\x93\xdf" : "\x88\xb7\x82\xb3\x82\xf1";
                    ShowPersonMessageId(pSailor, 0x412, pszTitle);
                    ShowHeroMessageId(0x3D1);
                    ShowPersonMessageId(pSailor, 0x413, pForce->GetName(), pszTitle);
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140151b70
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140151bb0
static CPlayerFleetData* GetPlayerFleetData() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140151bf0
int SMpBarBitField32::TestBit(int nBit) const {
    return m_dw & BitMask32(nBit);
}

// FUNCTION: DK4HD 0x140151c40
int CRequest::GetSubID() const {
    return m_byPersonOrPirate.Get();
}

// FUNCTION: DK4HD 0x140151c90
int CBar::TellActiveFleet(ETown eTown) {
    int nCount = 0;
    EFleet aeFleetTable[NUM_FLEET];
    ESeaArea eSeaArea = GetTownByID(eTown)->GetSeaArea();
    EForce ePlayerForce = GetPlayerForce()->GetID();
    for (EFleet eFleet = FLEET_MIN; eFleet < FLEET_PROXY_MIN; ++eFleet) {
        CFleet* pFleet = GetFleet(eFleet);
        if (pFleet != NULL && pFleet->IsValid() && !fn_1400f9350(pFleet) && pFleet->GetForceID() != ePlayerForce) {
            ETown eCurTown = (ETown)pFleet->GetTownID();
            if (eCurTown != INVALID_TOWN) {
                CTown* pTown = GetTownByID(eCurTown);
                if (pTown->GetSeaArea() == eSeaArea) {
                    aeFleetTable[nCount] = eFleet;
                    ++nCount;
                }
            }
        }
    }
    if (nCount > 0) {
        CFleet* pFleet = GetFleet(aeFleetTable[GetCrtRandMod(nCount)]);
        if (pFleet != NULL) {
            fn_1400fea80(pFleet, 1);
            EForce eForce = (EForce)pFleet->GetForceID();
            CPerson* pSailor = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(0x0D));
            if (eForce != INVALID_FORCE) {
                ShowPersonMessageId(pSailor, m_bHighClass ? 0x416 : 0x417, GetForce(eForce)->GetName(), GetTownByID(pFleet->GetTownID())->GetName());
            } else {
                ShowPersonMessageId(pSailor, m_bHighClass ? 0x4B7 : 0x4B8, GetTownByID(pFleet->GetTownID())->GetName());
            }
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401520c0
ETown CRequest::GetTownID() const {
    return (ETown)m_byTargetTown.Get();
}

// FUNCTION: DK4HD 0x140152110
STownFashion* CTown::GetLatestFashion() {
    STownFashion* pF0 = reinterpret_cast<STownFashion*>(GetFashion((ETownFashion)0));
    STownFashion* pF1 = reinterpret_cast<STownFashion*>(GetFashion((ETownFashion)1));
    if (pF1->IsValid() && (!pF0->IsValid() || pF0->GetProgress() > pF1->GetProgress())) {
        return pF1;
    }
    return pF0;
}

// FUNCTION: DK4HD 0x1401521d0
int CBar::TellTownState(ETown eCurrentTown) {
    int nCount = 0;
    ETown aeTownTable[NUM_TOWN];
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        if (eTown != eCurrentTown) {
            CTown* pTown = GetTownByID(eTown);
            if (pTown->IsValid() && pTown->GetSeaArea() == GetTownByID(eCurrentTown)->GetSeaArea() && pTown->GetState() < TOWNSTATE_NORMAL) {
                aeTownTable[nCount] = eTown;
                ++nCount;
            }
        }
    }
    if (nCount > 0) {
        CTown* pTown = GetTownByID(aeTownTable[GetCrtRandMod(nCount)]);
        if (pTown != NULL) {
            CPerson* pSailor = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(0x0D));
            ShowPersonMessageId(pSailor, m_bHighClass ? 0x431 : 0x432, pTown->GetName(), pTown->GetStateName());
            ETownState eState = pTown->GetState();
            if (eState >= 5 && eState < TOWNSTATE_NORMAL) {
                ShowPersonMessageId(pSailor, 0x478);
            }
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401524c0
void CBar::TalkBarmaidStage1(ETown eTown, CPerson* pBarmaid) {
    const SBarmaid* pBarmaidInfo = FindBarmaidByTown(eTown);
    CItem* pItem = GetItem(pBarmaidInfo->GetItemID());
    if (pItem != NULL) {
        if (pItem->IsOwnedByPlayer()) {
            ShowPersonMessageId(pBarmaid, 0x3D5);
            ShowHeroMessageTable(g_anMsgBarmaidGift1, pItem->GetName());
            ShowPersonMessageId(pBarmaid, 0x3DD);
            ShowHeroMessageTable(g_anMsgBarmaidGift2);
            if (ShowYesNoPersonId(pBarmaid, 0x3E5)) {
                GiveBarmaidItem(eTown, pBarmaid, pItem);
            } else {
                ShowPersonMessageId(pBarmaid, 0x3E7);
            }
        } else {
            if (TalkBarmaidHint(eTown, pBarmaid, pItem)) {
                TalkRandomBarmaid(pBarmaid);
            }
        }
    }
}

// FUNCTION: DK4HD 0x140152630
static EFleet& operator++(EFleet& e) {
    e = (EFleet)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140152660
static EForce& operator++(EForce& e) {
    e = (EForce)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140152690
static EItem& operator++(EItem& e) {
    e = (EItem)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401526c0
static ETown& operator++(ETown& e) {
    e = (ETown)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401526f0
static ETownFashion& operator++(ETownFashion& e) {
    e = (ETownFashion)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140152720
static EVillage& operator++(EVillage& e) {
    e = (EVillage)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140152750
int SMpBarByteVal8_C::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x140152770
int CBar::SelectSchemeTargetAndExec(CScheme* pScheme, ESchemeKind eKind) {
    ShowPostMessageTable(2, g_anMsgSchemeIntro, GetSchemeKindName(eKind));
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
        EForce eForce = SelectSchemeTargetForce();
        if (eForce == INVALID_FORCE) {
            break;
        }
        CForce* pForce = GetForce(eForce);
        if (pForce->IsPlayerOverlord()) {
            ShowPostMessageTable(2, g_anMsgSchemeOverlord);
            return FALSE;
        }
        if (eKind == 7) {
            return ExecForgeDocScheme(pScheme, pForce);
        } else {
            ETown aeTown[NUM_TOWN];
            int nCount = CollectForceTownsInSeaArea(pForce->GetID(), aeTown);
            if (nCount == 0) {
                ShowPostMessageId(2, 0x4A9);
                return FALSE;
            }
            ETown eTown = SelectSchemeTargetTown(eKind, aeTown, nCount);
            if (eTown != INVALID_TOWN) {
                switch (eKind) {
                case 6:
                    return ExecLureScheme(pScheme, pForce, eTown);
                case 8:
                    return ExecRumorScheme(pScheme, pForce, eTown);
                case 9:
                    return ExecBribeScheme(pScheme, pForce, eTown);
                }
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140152a20
void CBar::Enter(CTownScene* pTownScene) {
    m_pTownScene = pTownScene;
    if (m_pTownScene->CheckHostile()) {
        return;
    }
    CheckBarRequestEvent();
    m_pTownScene->UpdateView();
    g_Sound.StopSe(0x40, 0);
    CPerson* pMaster = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
    int nSeaPower = GetPlayerForce()->GetSeaPower(GetCurrentTown()->GetSeaArea());
    int nDev = GetCurrentTown()->GetDevelop(TOWNDEVELOP_DEVELOP);
    if (nSeaPower >= 3000 && nDev >= 3000) {
        ShowPersonMessageId(pMaster, 0x37);
        m_bHighClass = 1;
    } else {
        ShowPersonMessageId(pMaster, 0x38);
        m_bHighClass = 0;
    }
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
        switch (ShowMainMenu(&s_nBarMenuCursor)) {
        case 0:
            HaveDrink();
            break;
        case 1:
            TreatDrinks();
            break;
        case 2:
            HireSailors();
            break;
        case 3:
            PlanScheme();
            break;
        case 4:
            if (g_Sound.IsSePlaying(0x40)) {
                g_Sound.StopSe(0x40, 0);
                g_Sound.PlayBgm(GetTownBgm(GetCurrentTownID()), 0, 1, 0.0f);
            }
            s_nBarMenuCursor = 0;
            return;
        }
    }
}

// FUNCTION: DK4HD 0x140152cc0
int SMpBarByteVal8_D::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x140152ce0
void CBar::PlanScheme() {
    CScheme* pScheme = GetSchemeElement()->GetFreePlayerScheme();
    if (pScheme == NULL) {
        ShowPostMessageTable(2, g_anMsgSchemeNoSlot);
        return;
    }
    CPerson* pMate = GetPerson(GetPlayerFleetData()->GetPostPerson((EPost)2));
    ShowPostMessageTable(2, g_anMsgSchemeStart);
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying()) {
        int nSel = ShowSchemeMenu();
        switch (nSel) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (SelectSchemeTargetAndExec(pScheme, (ESchemeKind)(nSel + 6))) {
                ShowPostMessageTable(2, g_anMsgSchemeDone);
                pMate->AddMentalExp(30, 1);
                GetPlayerForce()->SubMoney(1000);
                m_pTownScene->PassDays(1);
                return;
            }
            break;
        default:
            return;
        }
    }
}

// FUNCTION: DK4HD 0x140152e60
static uint32_t BitMask32(int nBit) {
    return (uint32_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x140152eb0
void CBar::TalkBarmaidFirstMeet(ETown eTown, CPerson* pBarmaid) {
    switch (eTown) {
    case 0x05:
    case 0x0D:
    case 0x19:
        ShowPersonMessageId(pBarmaid, 0x48A, pBarmaid->GetName(), GetPlayerPersonLocal()->GetShortName());
        break;
    case 0x22:
    case 0x26:
    case 0x2F:
        ShowPersonMessageId(pBarmaid, 0x48B, GetPlayerPersonLocal()->GetShortName(), pBarmaid->GetName());
        break;
    default:
        ShowPersonMessageId(pBarmaid, 0x3D3, GetPlayerPersonLocal()->GetShortName());
        break;
    }
    pBarmaid->SetInfoLevel((EInfoLevel)1, 1);
}

// FUNCTION: DK4HD 0x1401530d0
int CBar::TalkBarmaidHint(ETown eTown, CPerson* pBarmaid, CItem* pItem) {
    int nMsgId;
    int nRand = GetCrtRandMod(3);
    if (nRand == 0) {
        switch (eTown) {
        case 0x05:
        case 0x16:
        case 0x39:
            nMsgId = 0x48C;
            break;
        case 0x0B:
            nMsgId = 0x48D;
            break;
        case 0x0F:
        case 0x2F:
            nMsgId = 0x48E;
            break;
        case 0x26:
            nMsgId = 0x48F;
            break;
        case 0x00:
        case 0x36:
            nMsgId = 0x490;
            break;
        case 0x3A:
            nMsgId = 0x491;
            break;
        case 0x07:
        case 0x1D:
            nMsgId = 0x492;
            break;
        default:
            nMsgId = 0x493;
            break;
        }
        ShowPersonMessageId(pBarmaid, nMsgId, GetPlayerPersonLocal()->GetShortName());
    } else if (nRand == 1) {
        if (pItem->CanDiscover()) {
            return TRUE;
        } else {
            ShowPersonMessageId(pBarmaid, 0x3D4, pItem->GetName());
            pItem->SetDiscoverable(1);
        }
    } else {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401532f0
void CBar::GiveBarmaidItem(ETown eTown, CPerson* pBarmaid, CItem* pItem) {
    switch (eTown) {
    case 0x0B:
    case 0x0D:
    case 0x39:
    case 0x3D:
        ShowPersonMessageId(pBarmaid, 0x494, GetPlayerPersonLocal()->GetShortName());
        break;
    case 0x22:
    case 0x3A:
        ShowPersonMessageId(pBarmaid, 0x495);
        break;
    case 0x0F:
    case 0x32:
        ShowPersonMessageId(pBarmaid, 0x496);
        break;
    case 0x16:
        ShowPersonMessageId(pBarmaid, 0x497);
        break;
    default:
        ShowPersonMessageId(pBarmaid, 0x3E6);
        break;
    }
    pItem->ChangeOwner((EItemOwnerType)6, 6, 0);
    pBarmaid->SetInfoLevel((EInfoLevel)2, 1);
}

// FUNCTION: DK4HD 0x1401534d0
void CBar::TalkBarmaidByHero(CPerson* pBarmaid) {
    int nMsgId = pBarmaid->GetID() + 0x3F3;
    ShowPersonMessageId(pBarmaid, nMsgId);
}

// FUNCTION: DK4HD 0x140153530
void CBar::TalkBarmaidByTown(ETown eTown, CPerson* pBarmaid) {
    int nMsgId;
    switch (eTown) {
    case 0x00:
        nMsgId = 0x498;
        break;
    case 0x07:
        nMsgId = 0x499;
        break;
    case 0x02:
        nMsgId = 0x49A;
        break;
    case 0x05:
        nMsgId = 0x49B;
        break;
    case 0x0B:
        nMsgId = 0x49C;
        break;
    case 0x0D:
    case 0x3A:
        nMsgId = 0x49D;
        break;
    case 0x0F:
    case 0x26:
        nMsgId = 0x49E;
        break;
    case 0x13:
        nMsgId = 0x49F;
        break;
    case 0x16:
    case 0x39:
        nMsgId = 0x4A0;
        break;
    case 0x19:
    case 0x2F:
        nMsgId = 0x4A1;
        break;
    case 0x1D:
        nMsgId = 0x4A2;
        break;
    case 0x22:
        nMsgId = 0x4A3;
        break;
    case 0x2A:
        nMsgId = 0x4A4;
        break;
    case 0x32:
        nMsgId = 0x4A5;
        break;
    case 0x36:
        nMsgId = 0x4A6;
        break;
    case 0x41:
        nMsgId = 0x4A7;
        break;
    case 0x3D:
        nMsgId = 0x4A8;
        break;
    default:
        nMsgId = 0x493;
        break;
    }
    ShowPersonMessageId(pBarmaid, nMsgId);
}

// FUNCTION: DK4HD 0x140153760
int SMpBarByteVal8_E::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x140153780
int SMpBarByteVal8_F::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x1401537a0
int CBar::ShowMainMenu(int* pnSelected) {
    SElementalMenuItem me[5] = {
        { "\x88\xea\x94t\x88\xf9\x82\xde", 1, 1, 0 },
        { "\x8e\xf0\x82\xf0\x82\xd3\x82\xe9\x82\xdc\x82\xa4", 1, 1, 0 },
        { "\x90\x85\x95v\x82\xf0\x8fW\x82\xdf\x82\xe9", 1, 1, 0 },
        { "\x8d\xf4\x96" "d\x82\xcc\x97\xa7\x88\xc4", 0, 1, 0 },
        { "\x8e\xf0\x8f\xea\x82\xf0\x8fo\x82\xe9", 1, 1, 0 },
    };
    SMenuOption sMenuOption(0, 0);
    EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)2);
    if (eMate != INVALID_PERSON && GetPlayerForce()->GetMoney() >= 1000) {
        EForce aeDummyForce[NUM_FORCE];
        if (GetKnownEnemyForcesInCurSeaArea(reinterpret_cast<int*>(aeDummyForce)) >= 1) {
            CWorldData* pWorld = GetWorldData();
            int nMonth, nDay, nDummyTime;
            pWorld->GetMonthDayTick(&nMonth, &nDay, &nDummyTime);
            CTown* pTown = GetCurrentTown();
            int nAbility = GetPerson(eMate)->GetSkill((ESkill)8);
            int nVal = ((fn_1400f5480(pWorld) + nMonth + nDay) * 0x2F +
                pTown->GetDevelop(TOWNDEVELOP_DEVELOP) +
                pTown->GetDevelop(TOWNDEVELOP_ARMAMENT) +
                pTown->GetID() * 7) % 600;
            if (nAbility > nVal) {
                me[3].bVisible = 1;
            }
        }
    }
    *pnSelected = ShowElementalMenu(me, 5, &sMenuOption);
    return *pnSelected;
}

// FUNCTION: DK4HD 0x140153b40
static EForce SelectSchemeTargetForce() {
    EForce aeForce[NUM_FORCE];
    int nCount = GetKnownEnemyForcesInCurSeaArea(reinterpret_cast<int*>(aeForce));
    if (nCount != 0) {
        int nSel = SelectForce(reinterpret_cast<const int*>(aeForce), nCount, 0x191);
        if (nSel != -1) {
            return aeForce[nSel];
        }
    }
    return INVALID_FORCE;
}

// FUNCTION: DK4HD 0x140153c20
int CBar::ShowSchemeMenu() {
    SElementalMenuItem me[5] = {
        { "\x8a\xcd\x91\xe0\x97U\x93\xb1", 1, 1, 0 },
        { "\x8bU\x95\xb6\x8f\x91\x90\xa7\x8d\xec", 0, 1, 0 },
        { "\x88\xab\x82\xa2\x89\\", 0, 1, 0 },
        { "\x94\x83\x8e\xfb", 0, 1, 0 },
        { "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", 1, 1, 0 },
    };
    EForce aeDummyForce[NUM_FORCE];
    if (GetKnownEnemyForcesInCurSeaArea(reinterpret_cast<int*>(aeDummyForce)) >= 2) {
        me[1].bVisible = 1;
    }
    EPerson eMate = GetPlayerFleetData()->GetPostPerson((EPost)2);
    if (eMate != INVALID_PERSON) {
        CPerson* pMate = GetPerson(eMate);
        int nAbility = pMate->GetSkillWithCabin((ESkill)8, (ECabinKind)0x13);
        if (nAbility >= 150) {
            me[2].bVisible = 1;
        }
        if (nAbility >= 200) {
            me[3].bVisible = 1;
        }
    }
    return ShowElementalMenu(me, 5, NULL);
}

// FUNCTION: DK4HD 0x140153ea0
static ETown SelectSchemeTargetTown(ESchemeKind eKind, ETown* paeTown, int nCount) {
    switch (eKind) {
    case 6:
        ShowPostMessageTable(2, g_anMsgSchemeSelectLure);
        break;
    case 8:
        ShowPostMessageTable(2, g_anMsgSchemeSelectRumor);
        break;
    case 9:
        ShowPostMessageTable(2, g_anMsgSchemeSelectBribe);
        break;
    }
    int nSel = SelectTown(reinterpret_cast<const int*>(paeTown), nCount, 0x191);
    if (nSel != -1) {
        return paeTown[nSel];
    }
    return INVALID_TOWN;
}

// FUNCTION: DK4HD 0x140153f90
void CPlayerPerson::SetTreasureMapFlag(int bFlag) {
    m_PersonFlags.SetBit(3, bFlag);
}

// FUNCTION: DK4HD 0x140153ff0
void SMpBarBitField32::SetBit(int nBit, int bFlag) {
    if (bFlag) {
        m_dw |= BitMask32(nBit);
    } else {
        m_dw &= ~BitMask32(nBit);
    }
}

// FUNCTION: DK4HD 0x140154080
void CBar::TalkBarmaidStage2(ETown eTown, CPerson* pBarmaid) {
    if (GetCrtRandMod(6) == 0) {
        TalkBarmaidByTown(eTown, pBarmaid);
    } else if (GetCrtRandMod(5) == 0) {
        TalkBarmaidByHero(pBarmaid);
    } else {
        TalkRandomBarmaid(pBarmaid);
    }
}

// FUNCTION: DK4HD 0x140154120
int SMpBarByteVal8_G::Get() const {
    return m_by;
}

// FUNCTION: DK4HD 0x140154140
int SMpBarByteVal8_H::Get() const {
    return m_by;
}
