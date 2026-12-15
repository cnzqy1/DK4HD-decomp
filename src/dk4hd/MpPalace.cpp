#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x14429ca88
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);
// GLOBAL: DK4HD 0x14429ca90
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);

#include "MpPalace.h"

#include "Town.h"

enum EItem {
    ITEM_MIN     = 0,
    NUM_ITEM     = 0xE7,
    INVALID_ITEM = 0xE8,
};

enum EPerson {
    INVALID_PERSON = 0xEC,
};

enum EItemOwnerType { ITEMOWNER_PLAYER = 0 };
enum ESkill { SKILL_MIN = 0 };
enum EPost { POST_MIN = 0 };

struct SElementalMenuItem {
    const char* m_pszText;
    int m_bVisible;
    int m_bEnabled;
    int m_nFlags;
};
static_assert(sizeof(SElementalMenuItem) == 0x18, "SElementalMenuItem size must be 0x18");

struct SMenuOption;

struct SItemOwner {
    SItemOwner(EItemOwnerType eType); // 0x140127080
    virtual ~SItemOwner();            // 0x1401271b0

    int m_eType;           // +0x08
    int m_nID;             // +0x0C
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size must be 0x10");

struct SPalaceByteValA {
    uint8_t m_byVal;
    int Get() const;
};

struct SPalaceByteValB {
    uint8_t m_byVal;
    int Get() const;
};

struct SPalaceByteValC {
    uint8_t m_byVal;
    int Get() const;
};

class CDk4Game {
public:
    int GetCurrentFacility() const; // 0x1400a7e40
    int GetScenario() const; // 0x14002ff40
    int IsPlaying() const; // 0x140084cb0 (CombatCrew.cpp)
};
class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
};

class CPerson {
public:
    virtual ~CPerson();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void vfunc_38();
    virtual const char* GetName() const;     // slot 8 (+0x40)
    virtual const char* GetFullName() const; // slot 9 (+0x48)

    int GetSkill(ESkill eSkill) const;       // 0x1401c9fd0
};

class CPlayerPerson : public CPerson {
public:
    int GetSex() const;                      // 0x1401e0910
    void SetSex(int nSex);                   // 0x1401e11a0
};

class CForce {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;     // slot 2 (+0x10)

    void AddAttitude(EForce eForce, int nDelta); // 0x1401063c0
    CTown* GetHomeTown() const;                  // 0x140109ea0
    ETown GetHomeTownID() const;                 // 0x140109f00
    uint32_t GetMoney() const;                   // 0x14010a5a0
    CPerson* GetLeader() const;                  // 0x14010a840
    void SetHomeTown(ETown eTown);               // 0x14010d840
    void SubMoney(uint32_t ulAmount);            // 0x1400aa8d0
};

class CTradingItem {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;     // slot 2 (+0x10)
    ETradingItemKind GetKind() const;        // 0x1400f5050 (Fleet.cpp)
};

class CTradingItemElement {
public:
    int GetBoomItem() const; // 0x140141790 (ListView.cpp)
};

class CPlayerFleetData {
public:
    CPerson* GetPostPersonPtr(EPost ePost);  // 0x1401de860
    EPerson GetPostPerson(EPost ePost);      // 0x1401de9d0
};

class CFleet;

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet();      // 0x140084870
    CFleet* GetPlayerFleetRaw();        // 0x14009bd40
};

extern void fn_1400edc80(void* a1, int a2, int a3, int a4, int a5, int a6); // 0x1400edc80

class CItem {
public:
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip); // 0x1401272d0
    int GetKind() const;                     // 0x140127bc0
    uint32_t GetPrice() const;               // 0x140128080
    int IsDeposited() const;                 // 0x140128340
    int IsOwnedByPlayer() const;             // 0x140128600
};

class CTownScene {
public:
    void PassDays(int nDays);                // 0x14026b900
    void UpdateHomeTownView();               // 0x14026cdb0
};

// External globals
extern CDk4Game g_Dk4Game;                   // 0x1442988f0
extern CSound g_Sound;                       // 0x14429f990

// External helpers
extern CTown* GetCurrentTown();                                       // 0x14026dc80
extern ETown GetCurrentTownID();                                      // 0x14026dce0
extern CTradingItemElement* GetTradingItemElement();                  // 0x1402a8c90
extern CFleetElement* GetFleetElement();                              // 0x1402a7c30
extern CTradingItem* GetTradingItem(int nId);                         // 0x1400bc510
extern CForce* GetForce(int nForceID);                                // 0x14008c7a0
extern CForce* GetPlayerForce();                                      // 0x14008c850
extern int GetPlayerForceIdHelper();                                  // 0x1400c6090
extern CPerson* GetPlayerPersonLocal();                               // 0x14009bde0
extern CPerson* GetPerson(int nId);                                   // 0x14002fdc0
extern CItem* GetItem(int nItemID);                                   // 0x14006fe40
extern uint32_t MaxUint32(uint32_t dwA, uint32_t dwB);                // 0x1400ea3c0
extern int DeckMinInt(int a, int b);                                  // 0x140094060
extern int GetCrtRandMod(int nMod);                                   // 0x140140ab0
extern char* LongToString(int32_t nValue);                            // 0x140246370
extern void ShowNarrationMessageId(int nMsgId, ...);                  // 0x1401472a0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);   // 0x140147810
extern void ShowPostMessageTable(int nPost, const int* panMsg, ...);  // 0x140147a10
extern int ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);      // 0x1401487a0
extern int ShowYesNoPostTable(int nPost, const int* panMsg, ...);     // 0x1401489b0
extern int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOpt); // 0x1401443f0
extern uint32_t ShowInvestmentPad(uint32_t nUnit, uint32_t nMaxAmount, int nPriority); // 0x1402972a0
extern int HasBoomItemInPlayerFleet();                                // 0x140141e00
extern int GetItemsByOwner(int* aeOut, int eOwnerType, int nOwnerId); // 0x140141bb0
extern void DeleteDeliverItem(EItem* peItem, int* pnCount);           // 0x140130430
extern void DeleteSpecialItem(EItem* peItem, int* pnCount);           // 0x140130590
extern EItem SelectItem(const EItem* peItem, int nItemNum, int* pnTag, int nMode, int nPriority, int bRemoveButton); // 0x140137090

#define DK4GAME_IS_PLAYING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsPlaying())
#define DK4GAME_CUR_FACILITY() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())

static int CanPresent();
static ETradingItem GetPresentItem();
static CFleet* GetPlayerFleet();
static CPlayerFleetData* GetPlayerFleetData();
static EItem& operator++(EItem& e);
static ETownShare& operator++(ETownShare& e);

static const int s_anMsg562[10] = { 0x562, -1, 0x563, 0x564, 0x565, 0x566, 0x567, 0x568, -1, 0 };
static const int s_anMsg569[10] = { 0x569, 0x56A, -1, -1, -1, 0x56B, -1, 0x56C, 0x56D, 0 };

// FUNCTION: DK4HD 0x1401611f0
CPalace::CPalace() {
}

// FUNCTION: DK4HD 0x140161220
CPalace::~CPalace() {
}

// FUNCTION: DK4HD 0x1401612b0
static int CanPresent() {
    ETradingItem eItem = GetPresentItem();
    if (eItem == INVALID_TRADINGITEM) {
        return 0;
    }
    EPerson ePerson = GetPlayerFleetData()->GetPostPerson((EPost)3);
    if (ePerson == INVALID_PERSON || GetPerson(ePerson)->GetSkill((ESkill)4) < 150) {
        return 0;
    }
    if (!HasBoomItemInPlayerFleet()) {
        return 0;
    }
    CTown* pTown = GetCurrentTown();
    if (pTown->FindSpecialProduct(eItem) == INVALID_SPECIALPRODUCT &&
        pTown->GetMarketPrice(GetTradingItem(eItem)->GetKind()) >= 100 &&
        pTown->GetPlayerShare() < 100) {
        return 1;
    }
    return 0;
}

// FUNCTION: DK4HD 0x1401613c0
void CPalace::Contract() {
    CTown* pTown = GetCurrentTown();
    int nShareCount = 0;
    int nTotalShare = 0;
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        FixTownShare* pShare = pTown->GetShareSlot(eTownShare);
        if (pShare != NULL) {
            nTotalShare += pShare->share;
            nShareCount++;
        }
    }

    CPerson* pGov = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(11));
    if (nShareCount >= 3) {
        ShowPersonMessageId(pGov, 0x543);
        return;
    }
    if (nShareCount == 1 && nTotalShare == 100) {
        FixTownShare* pShare = pTown->GetShareSlot(0);
        if (pShare != NULL) {
            CForce* pForce = GetForce(pShare->GetForce());
            ShowPersonMessageId(pGov, 0x544, pForce->GetLeader()->GetFullName());
        }
        return;
    }
    if (nShareCount == 2 && nTotalShare == 100) {
        ShowPersonMessageId(pGov, 0x545);
        return;
    }

    uint32_t dwMinInvest = (pTown->GetDevelop(TOWNDEVELOP_DEVELOP) + pTown->GetDevelop(TOWNDEVELOP_ARMAMENT)) / 4;
    CPerson* pOfficial = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    if (GetPlayerForce()->GetMoney() < dwMinInvest) {
        ShowPersonMessageId(pOfficial, 0x546, LongToString(dwMinInvest));
        ShowPersonMessageId(pGov, 0x553);
        return;
    }

    ShowPersonMessageId(pOfficial, 0x54D, LongToString(dwMinInvest));
    ShowPersonMessageId(pOfficial, 0x54E);
    uint32_t dwAmount = ShowInvestmentPad(dwMinInvest, GetPlayerForce()->GetMoney(), 0x191);
    if (dwAmount == 0) {
        ShowPersonMessageId(pOfficial, 0x54F);
        return;
    }

    ShowPersonMessageId(pOfficial, pTown->IsHostile() ? 0x554 : 0x550);
    GetPlayerForce()->SubMoney(dwAmount);
    pTown->AddInvest(TOWNDEVELOP_DEVELOP, (EForce)GetPlayerForceIdHelper(), dwAmount / 2);
    pTown->AddInvest(TOWNDEVELOP_ARMAMENT, (EForce)GetPlayerForceIdHelper(), dwAmount / 2);
    pTown->ChangeShare((EForce)GetPlayerForceIdHelper(), dwAmount / dwMinInvest, 0, 1);

    if (GetPlayerForce()->GetHomeTownID() == INVALID_TOWN) {
        GetPlayerForce()->SetHomeTown(GetCurrentTownID());
        g_Sound.PlaySe(0x2F, 2, 1, 0.0f);
        m_pTownScene->UpdateHomeTownView();
    }
    m_pTownScene->PassDays(1);
}

// FUNCTION: DK4HD 0x1401618d0
int SPalaceByteValA::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x1401618f0
static ETradingItem GetPresentItem() {
    return (ETradingItem)GetTradingItemElement()->GetBoomItem();
}

// FUNCTION: DK4HD 0x140161930
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140161970
static CPlayerFleetData* GetPlayerFleetData() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1401619b0
static EItem& operator++(EItem& e) {
    e = static_cast<EItem>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401619e0
static ETownShare& operator++(ETownShare& e) {
    e = static_cast<ETownShare>(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140161a10
void CPalace::MilitaryInvest() {
    CTown* pTown = GetCurrentTown();
    CPerson* pOfficial = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    int nShare = pTown->GetShare((EForce)GetPlayerForceIdHelper());
    ShowPersonMessageId(pOfficial, (nShare > 0) ? 0x54B : 0x548, GetPlayerPersonLocal()->GetFullName());

    uint32_t dwMin = pTown->GetInvestMinimum(TOWNDEVELOP_ARMAMENT);
    if (!g_Dk4Game.GetScenario()) {
        dwMin = MaxUint32(1, dwMin * 8 / 10);
    }
    if (GetPlayerForce()->GetMoney() >= dwMin) {
        uint32_t dwAmount = ShowInvestmentPad(dwMin, GetPlayerForce()->GetMoney(), 0x191);
        if (dwAmount == 0) {
            ShowPersonMessageId(pOfficial, 0x54F);
        } else {
            ShowPersonMessageId(pOfficial, 0x551);
            if (pTown->IsHostile()) {
                if (dwAmount / dwMin >= static_cast<uint32_t>(GetCrtRandMod(100))) {
                    pTown->SetHostile(0);
                    ShowPersonMessageId(pOfficial, 0x55E);
                }
            }
            GetPlayerForce()->SubMoney(dwAmount);
            pTown->AddInvest(TOWNDEVELOP_ARMAMENT, (EForce)GetPlayerForceIdHelper(), dwAmount);
            if (nShare > 0) {
                pTown->ChangeShare((EForce)GetPlayerForceIdHelper(), dwAmount / dwMin, 0, 1);
            }
            m_pTownScene->PassDays(1);
        }
    } else {
        ShowPersonMessageId(pOfficial, 0x552);
    }
}

// FUNCTION: DK4HD 0x140161cc0
void CPalace::Enter(CTownScene* pTownScene) {
    m_pTownScene = pTownScene;
    while (DK4GAME_IS_PLAYING()) {
        switch (SelectMenu()) {
        case 0:
            Contract();
            break;
        case 1:
            MilitaryInvest();
            break;
        case 2:
        case 3:
            UseLetter();
            break;
        case 4:
            DepositItem();
            break;
        case 5:
            WithdrawItem();
            break;
        case 6:
            Present();
            break;
        case 7:
            return;
        }
    }
}

// FUNCTION: DK4HD 0x140161de0
void CPalace::Present() {
    ETradingItem eItem = GetPresentItem();
    const char* pszName = GetTradingItem(eItem)->GetName();
    if (ShowYesNoPostTable(3, s_anMsg562, pszName)) {
        ShowPostMessageTable(3, s_anMsg569, GetPlayerForce()->GetName(), pszName);
        fn_1400edc80(GetPlayerFleet(), eItem, 1, INVALID_TOWN, 0, -1);

        CTown* pTown = GetCurrentTown();
        ETradingItemKind eKind = GetTradingItem(eItem)->GetKind();
        pTown->SubMarketPrice(eKind, 1);
        CPerson* pOfficial = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(DK4GAME_CUR_FACILITY()));

        if (GetCrtRandMod(1000) + pTown->GetDevelop(TOWNDEVELOP_DEVELOP) / 20 <
            GetPlayerFleetData()->GetPostPersonPtr((EPost)3)->GetSkill((ESkill)4) + pTown->GetMarketPrice(eKind) * 2) {
            pTown->ChangeShare((EForce)GetPlayerForceIdHelper(), 2, 1, 0);
            ShowPersonMessageId(pOfficial, 0x56E, pszName);
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ShowNarrationMessageId(0x8F, GetPlayerForce()->GetName());
        } else {
            ShowPersonMessageId(pOfficial, 0x56F);
            EForce aeForce[NUM_TOWNSHARE];
            int nCount = pTown->GetShareForces(aeForce);
            for (int i = 0; i < nCount; i++) {
                if (aeForce[i] == (EForce)GetPlayerForceIdHelper()) {
                    for (int j = i; j < nCount - 1; j++) {
                        aeForce[j] = aeForce[j + 1];
                    }
                    nCount--;
                }
            }
            if (nCount > 0) {
                CForce* pOther = GetForce(aeForce[GetCrtRandMod(nCount)]);
                ShowPersonMessageId(pOfficial, 0x570, pOther->GetName());
                g_Sound.PlaySe(1, 2, 1, 0.0f);
                ShowNarrationMessageId(0x92, pOther->GetName());
                pOther->AddAttitude((EForce)GetPlayerForceIdHelper(), 5);
            }
        }
        m_pTownScene->PassDays(1);
    }
}

// FUNCTION: DK4HD 0x140162320
void CPalace::DepositItem() {
    CPerson* pOfficial = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    ShowPersonMessageId(pOfficial, 0x555);
    EItem aeItemTable[NUM_ITEM];
    int eItemTag = 7;

    while (DK4GAME_IS_PLAYING()) {
        int nTotal = GetItemsByOwner(reinterpret_cast<int*>(aeItemTable), 0, INVALID_TOWN);
        DeleteDeliverItem(aeItemTable, &nTotal);
        DeleteSpecialItem(aeItemTable, &nTotal);
        if (nTotal == 0) {
            ShowNarrationMessageId(0x15C);
            return;
        }
        while (DK4GAME_IS_PLAYING()) {
            EItem eSelected = SelectItem(aeItemTable, nTotal, &eItemTag, 0, 0x191, 0);
            if (eSelected == INVALID_ITEM) {
                return;
            }
            CItem* pItem = GetItem(eSelected);
            if (pItem != NULL) {
                uint32_t dwPrice = pItem->GetPrice();
                if (dwPrice >= 100000) {
                    ShowPersonMessageId(pOfficial, 0x556);
                }
                int nVal = dwPrice / 50;
                if (ShowYesNoPersonId(pOfficial, 0x557, LongToString(nVal))) {
                    ShowPersonMessageId(pOfficial, 0x558);
                    if (dwPrice >= 100000) {
                        ShowPersonMessageId(pOfficial, 0x559);
                    }
                    pItem->ChangeOwner((EItemOwnerType)1, 6, 0);
                    break;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140162640
void CPalace::WithdrawItem() {
    CPerson* pOfficial = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    ShowPersonMessageId(pOfficial, 0x55A);
    EItem aeItemTable[NUM_ITEM];
    int eItemTag = 7;

    while (DK4GAME_IS_PLAYING()) {
        int nTotal = GetItemsByOwner(reinterpret_cast<int*>(aeItemTable), 1, INVALID_TOWN);
        if (nTotal == 0) {
            return;
        }
        while (DK4GAME_IS_PLAYING()) {
            EItem eSelected = SelectItem(aeItemTable, nTotal, &eItemTag, 0, 0x191, 0);
            if (eSelected == INVALID_ITEM) {
                return;
            }
            CItem* pItem = GetItem(eSelected);
            if (pItem != NULL) {
                uint32_t dwPrice = pItem->GetPrice();
                if (dwPrice >= 100000) {
                    ShowPersonMessageId(pOfficial, 0x55B);
                }
                ShowPersonMessageId(pOfficial, 0x55C);
                if (dwPrice >= 100000 && GetCrtRandMod(3) == 0) {
                    ShowPersonMessageId(pOfficial, 0x55D);
                }
                pItem->ChangeOwner((EItemOwnerType)0, 6, 0);
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401628f0
CPalace::EPalaceMenu CPalace::SelectMenu() {
    SElementalMenuItem me[8] = {
        { "\x8c_\x96\xf1", 0, 1, 0 },
        { "\x8cR\x8e\x96\x93\x8a\x8e\x91", 1, 1, 0 },
        { "\x90\x84\x91""E\x8f\xf3\x82\xf0\x8eg\x82\xa4", 0, 1, 0 },
        { "\x8f\xd0\x89\xee\x8f\xf3\x82\xf0\x8eg\x82\xa4", 0, 1, 0 },
        { "\x83""A\x83""C\x83""e\x83\x80\x82\xf0\x91\xdd\x82\xb7", 0, 1, 0 },
        { "\x83""A\x83""C\x83""e\x83\x80\x82\xf0\x88\xf8\x82\xab\x8e\xe6\x82\xe9", 0, 1, 0 },
        { "\x83v\x83\x8c\x83[\x83\x93", 0, 1, 0 },
        { "\x89\xa4\x8b{\x82\xf0\x8f""o\x82\xe9", 1, 1, 0 },
    };

    if (GetCurrentTown()->GetShare((EForce)GetPlayerForceIdHelper()) == 0) {
        me[0].m_bVisible = 1;
    }

    int nLetter = reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetSex();
    switch (nLetter) {
    case 1:
        me[2].m_bVisible = 1;
        break;
    case 0:
        me[3].m_bVisible = 1;
        break;
    }

    me[6].m_bVisible = CanPresent();

    if (GetCurrentTownID() == GetPlayerForce()->GetHomeTownID()) {
        for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
            CItem* pItem = GetItem(eItem);
            if (pItem->IsOwnedByPlayer()) {
                switch (pItem->GetKind()) {
                case 6:
                case 8:
                case 9:
                case 11:
                    break;
                default:
                    me[4].m_bVisible = 1;
                    break;
                }
            } else if (pItem->IsDeposited()) {
                me[5].m_bVisible = 1;
            }
        }
    }

    if (DK4GAME_CUR_FACILITY() == 7) {
        me[7].m_pszText = "\x91\x8d\x93\xc2\x95{\x82\xf0\x8f""o\x82\xe9";
    }

    return static_cast<EPalaceMenu>(ShowElementalMenu(me, 8, NULL));
}

// FUNCTION: DK4HD 0x140162d60
int SPalaceByteValB::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140162d80
int SPalaceByteValC::Get() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x140162da0
void CPalace::UseLetter() {
    int nLetter = reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->GetSex();
    EForce ePlayerForce = (EForce)GetPlayerForceIdHelper();
    CTown* pTown = GetCurrentTown();
    int i;
    int nShareCount = 0;
    int nOtherShare = 0;
    int nRemainShare = 100;
    EForce aeShareForce[NUM_TOWNSHARE];

    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        FixTownShare* pShare = pTown->GetShareSlot(eTownShare);
        if (pShare != NULL) {
            if (pShare->GetForce() != ePlayerForce) {
                nOtherShare += pShare->share;
                aeShareForce[nShareCount] = pShare->GetForce();
                nShareCount++;
            } else {
                nRemainShare -= pShare->share;
            }
        }
    }

    CPerson* pOfficial = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(DK4GAME_CUR_FACILITY()));
    CPerson* pGov = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(11));
    int nPlayerShare = pTown->GetShare(ePlayerForce);
    int bCanTake = 1;

    if (nOtherShare == nRemainShare) {
        for (i = 0; i < nShareCount; i++) {
            if (aeShareForce[i] != ePlayerForce) {
                if (GetForce(aeShareForce[i])->GetHomeTown() == pTown &&
                    pTown->GetHomeBasePoint(aeShareForce[i]) >= pTown->GetShare(aeShareForce[i])) {
                    bCanTake = 0;
                } else {
                    bCanTake = 1;
                }
            }
        }
        if (!bCanTake) {
            ShowPersonMessageId(pOfficial, 0x547);
            return;
        }
    }

    if (nShareCount >= 3) {
        ShowPersonMessageId(pGov, 0x543);
        return;
    }
    if (nPlayerShare >= 100) {
        ShowPersonMessageId(pGov, 0x549);
        return;
    }

    switch (nLetter) {
    case 1:
        ShowPersonMessageId(pOfficial, 0x54A);
        break;
    case 0:
        ShowPersonMessageId(pOfficial, 0x54C);
        if (pTown->IsCapital() == 1) {
            ShowPersonMessageId(pOfficial, 0x55F);
            return;
        }
        break;
    }

    int nGain = 1;
    if (nPlayerShare >= 1) {
        ShowPersonMessageId(pOfficial, 0x560);
        nGain = (nLetter == 1) ? 10 : 5;
        int nAvail = nRemainShare;
        for (i = 0; i < nShareCount; i++) {
            if (aeShareForce[i] != ePlayerForce && GetForce(aeShareForce[i])->GetHomeTown() == pTown) {
                int nForceShare = pTown->GetShare(aeShareForce[i]);
                nAvail -= nForceShare;
                int nBase = pTown->GetHomeBasePoint(aeShareForce[i]);
                if (nForceShare > nBase) {
                    nAvail += nForceShare - nBase;
                }
            }
        }
        nGain = DeckMinInt(nAvail, nGain);
    } else {
        ShowPersonMessageId(pOfficial, 0x561);
    }

    pTown->ChangeShare(ePlayerForce, nGain, 1, 1);
    reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetSex(2);
    m_pTownScene->PassDays(1);
}
