#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x144299010
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#include "ItemInformationView.h"
#include "Base/Config.h"
#include "Message.h"
#include "OceanMapData.h"
#include "ViewManager.h"
#include <string.h>

#define ZERO_CPOINT (*reinterpret_cast<const CPoint*>(&static_cast<const POINT&>(POINT{ 0, 0 })))

class CSaveDataFile;
struct SGameSeed;

class CSaveObject : public CObject {
public:
    virtual void Init(SGameSeed* pInfo) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
};

enum EPersonEquip;
enum ECondition;
enum EWeather;

class CScene {
public:
    virtual ~CScene();
    virtual BOOL IsNotOcean() = 0; // slot 1 (+0x08)
};

class CDk4Game {
public:
    int GetScenario() const;     // 0x14002ff40
    CScene* GetCurScene() const; // 0x1400e6070

    uint8_t m_pad00[0x94];
    BOOL    m_bMuseumMode; // +0x94
};

class CWorldData {
public:
    void SetWeather(int eWeather, int nDuration); // 0x1402ac1a0
};

// Local class stubs matching exact layouts/vtables for external subsystems
class CBitFlags32 {
public:
    static uint32_t BitMask(int nBit); // 0x140136f60
    int Get(int nBit) const;           // 0x140135120

    uint32_t m_dwFlags;
};

class CEventData {
public:
    BOOL GetEventFlag(int nFlag) const; // 0x14009bbd0 (DeckPersonnel.cpp)
};

class CEvent : public CSaveObject, public CEventData {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
};

class CPlayerPerson {
public:
    int GetDiscoverItem(int eSeaArea) const; // 0x1400b4fd0
    EItem GetTreasureMapItem() const;            // 0x1401352d0
    BOOL IsTreasureMapFlag() const;              // 0x140135320

    uint8_t           m_pad00[0x78];
    CBitFlags32       m_PersonFlags;           // +0x78
    uint8_t           m_pad7C;           // +0x7C
    TByteEnum<EItem>  m_eTreasureMapItem;   // +0x7D
};

enum ERequestKind {
    REQUEST_KIND_ITEM_DELIVER = 7,
};

class CRequest {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const; // slot 4 (+0x20)

    ERequestKind GetKind() const; // 0x140135170
    EItem GetItem() const;             // 0x1401351f0

    uint8_t                      m_pad08;
    TByteEnum<ERequestKind> m_eKind; // +0x09
    uint8_t                      m_pad0A[4];
    TByteEnum<EItem>             m_eItem; // +0x0E
};

class CPerson : public CSaveObject {
public:
    virtual const char* GetShortName() const; // slot 8 (+0x40)

    void AddMentalExp(uint32_t nDelta, BOOL bShow);          // 0x1401c82a0
    EPersonEquip FindEquipSlot(EItem eItem, BOOL bAuto) const; // 0x1401c86b0
    CItem* GetEquipItem(EPersonEquip nSlot) const;           // 0x1401c8b70
    EItem GetEquipItemID(EPersonEquip nSlot) const;          // 0x1401c8be0
    ECondition GetCondition() const;                         // 0x1401c9890
    BOOL IsPlayerForce() const;                              // 0x1401ca620
    void SetCondition(ECondition nCond);                     // 0x1401cb9d0
    EPersonEquip FindEquippedItem(EItem eItem) const;        // 0x1401cbaf0
};

class CShip : public CSaveObject {
public:
    int GetFigureHeadItem() const; // 0x14022ff70
    int GetID() const;             // 0x140230040
    BOOL IsPlayerShip() const;     // 0x140135510
};

class CPlayerFleetData {
public:
    EPerson GetFirstCabinPerson(ECabinKind nCabinKind);              // 0x1401dd5c0
    EWeather GetWeather();                                       // 0x1401dd960
    int CollectMemberPersons(uint8_t byMask, EPerson* peOut);    // 0x1401dddb0
    void ResetWeather();                                         // 0x1401dfd50
};

class CFleet;
class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870 (CombatCrew.cpp)
};

struct SPostInfo {
    const char* GetName() const; // 0x14009bcd0 (DeckPersonnel.cpp)
};

struct SCabinKind {
    int GetSkill() const; // 0x14009bea0 (DeckPersonnel.cpp)
};

struct CCrustPos {
    operator POINT() const; // 0x1400ea610
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFmt, ...); // 0x140246230
};

// External globals
extern CEvent g_Event;                       // 0x144297880
extern CDk4Game g_Dk4Game;                   // 0x1442988f0
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0
extern CConfig g_Config;                     // 0x144296780
#define g_Game g_Dk4Game

// Message tables in .rdata (defined in another TU)
extern const int g_anMsgCantUseItem[];   // 0x140560b48
extern const int g_anMsgUseItem21_23[];  // 0x140560b70
extern const int g_anMsgNoTarget[];      // 0x140560b98
extern const int g_anMsgUseItem22[];     // 0x140560bc0
extern const int g_anMsgUseItem20[];     // 0x140560be8

// External functions
extern POINT operator/(const SIZE& a, int n);                             // 0x140033f30
extern int ScaleInt(int nVal, BOOL bScale);                               // 0x140035190
extern SIZE MakeSize(int cx, int cy);                                     // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);                       // 0x140036210
extern POINT ScalePoint(POINT pt, BOOL bScale);                           // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                              // 0x14002f050
extern CPerson* GetPerson(int ePerson);                                   // 0x14002fdc0
extern BOOL CSurface_FillRectColor(CSurface* pSurf, const RECT* pRc, DWORD rgb); // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pSurf, const POINT* pPt, int nFlag); // 0x140036de0
extern CItem* GetItem(int eItem);                                         // 0x14006fe40
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
class CMesBalloon;
extern CMesBalloon* GetMesBalloon();                                      // 0x1400847e0
extern CPerson* GetPlayerPersonLocal();                                   // 0x14009bde0
extern CShip* GetShipByID(int eShip);                                     // 0x1400a8110
extern CRequest* GetRequest(int nReq);                                    // 0x1400bc3c0
extern CDk4Game* GetDk4Game();                                            // 0x140112350
extern BOOL CheckUnequipCabinQualify(EPerson ePerson, EPersonEquip nSlot);// 0x140115c70
extern BOOL UnequipFigureHead(EShip eShip, BOOL* pbBroken);               // 0x140120ce0
extern void UnequipItem(EItem eItem);                                     // 0x140120ec0
extern void ShowNarrationMessageId(int nMsgId, ...);                      // 0x1401472a0
extern void ShowPersonMessageTable(CPerson* pPerson, const int* panTable, ...); // 0x1401476c0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);       // 0x140147810
extern void ShowPostMessageTable(int nSlot, const int* panTable, ...);    // 0x140147a10
extern SCabinKind* GetCabinKind(int eCabin);                              // 0x140069140
extern int GetCabinPost(int eCabin);                                      // 0x140069320
extern const SPostInfo* GetPostInfo(int nRole);                           // 0x1401ecb10
extern EPerson SelectPerson(EPerson* peList, int nCount, int nSortMode,
                            int nArg4, int nPriority);                    // 0x1401dba40
extern int SelectFleetShip(BOOL bFlag1, BOOL bFlag2);                     // 0x14022eaa0
extern char* LongToString(int32_t nValue);                                // 0x140246370
extern CFleetElement* GetFleetElement();                                  // 0x1402a7c30
extern CItemElement* GetItemElement();                                    // 0x1402a7e30
extern CWorldData* GetWorldData();                                        // 0x1402a8d50

#define FillSurfaceColor CSurface_FillRectColor
#define SetSurfaceColorKeyPoint CSurfaceBase_SetColorKeyPoint
#define CheckSpecialMode(p) ((p)->GetScenario())
#define GetCurrentScene(p) ((p)->GetCurScene())
#define IsViewFocused(p) (reinterpret_cast<CView*>(p)->IsFocusDirect())
#define GetWorldSub() (reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal()))
#define GetShip GetShipByID
#define SetTextAreaPosXY(p, x, y) (reinterpret_cast<CTextArea*>(p)->SetPosXY((x), (y)))
#define MesBalloonHide(p) (reinterpret_cast<CMesBalloon*>(p)->Hide())
#define MesBalloonShow(p, t, r, d, c, a, pr) (reinterpret_cast<CMesBalloon*>(p)->Show((t), (r), (d), (c), (a), (pr)))
#define ConfirmUnequipPerson(p, s) CheckUnequipCabinQualify((p), static_cast<EPersonEquip>(s))
#define ConfirmUnequipShip UnequipFigureHead
#define UnequipItemToPlayer UnequipItem
#define ShowNarrationMessage ShowNarrationMessageId
#define ShowHeroMessageTable ShowPostMessageTable
#define GetCabinInfo(c) (GetCabinKind(c))
#define GetCabinRole GetCabinPost
#define GetRoleInfo(r) (GetPostInfo(r))
#define SelectPersonFromList(l, c, s, a, p) SelectPerson(const_cast<EPerson*>(l), (c), (s), (a), (p))
#define SelectPlayerShip(a, b) (static_cast<EShip>(SelectFleetShip((a), (b))))
#define FindEquippedSlot FindEquippedItem
#define IsPlayerMember IsPlayerForce
#define GetAbilityType GetSkill
#define FindPersonByCabin(c) GetFirstCabinPerson(static_cast<ECabinKind>(c))
#define GetCurrentWeatherOrStatus GetWeather
#define GetMemberList CollectMemberPersons
#define OnUseSpecialItem ResetWeather

// File-scope static layout constants
static const SIZE SIZE_ITEM_WINDOW_CONST = { 0x28C, 0x290 };              // 0x140557e40
static const POINT POS_ZERO_LOCAL = { 0, 0 };                             // 0x140557e48
static POINT g_ptItemWindowPos = { 0x140, 0x0E2 };                        // 0x140685230
static POINT g_ptItemWindowSize = { 0x28C, 0x290 };                       // 0x140685238
static POINT g_ptItemIconPos = { 0x2F7, 0x1B3 };                          // 0x140685240
static POINT g_ptItemIconSize = { 0x070, 0x070 };                         // 0x140685248
static RECT g_rcItemIcon = {
    g_ptItemIconPos.x - g_ptItemWindowPos.x,
    g_ptItemIconPos.y - g_ptItemWindowPos.y,
    (g_ptItemIconPos.x - g_ptItemWindowPos.x) + g_ptItemIconSize.x,
    (g_ptItemIconPos.y - g_ptItemWindowPos.y) + g_ptItemIconSize.y,
};                                                                        // 0x144299028
static RECT g_rcItemIconScaled = ScaleRect(g_rcItemIcon, TRUE);           // 0x144299018

// Local helpers forward declarations
static ESelectItemTag& operator++(ESelectItemTag& eVal);                  // 0x14012aea0
static BOOL EquipFigureHead(EItem eItem, BOOL* pbBroken, const POINT* pPos); // 0x140133c30
static BOOL EquipPersonItem(EItem eItem, const POINT* pPos, int nPriority);  // 0x140133e30
static CPlayerFleetData* GetPlayerFleetDataLocal();                       // 0x1401350e0
static BOOL IsEquipableItemKind(int nKind);                               // 0x140135450
static BOOL IsPlayerShipID(EShip eShip);                                  // 0x1401354b0
static BOOL IsUsableItemKind(int nKind);                                  // 0x1401355b0
static BOOL UseItem_20();                                                 // 0x140135650
static BOOL UseItem_22();                                                 // 0x1401357c0
static BOOL UseItem_23();                                                 // 0x1401358e0
static BOOL UseItem_21();                                                 // 0x140135a20
static void ShowTreasureMap(const SPoint& rCenter, const POINT* pPos);    // 0x140136540
static BOOL CurePersonCondition(int nCond);                               // 0x140137ce0
static BOOL UseItem(EItem eItem, const POINT* pPos);                      // 0x140137e30

// Inline/helper methods emitted in this TU
int GetTagManagerActiveTag(const CTagButtonManager* pMgr);                // 0x140134ce0
static BOOL IsGameMuseumMode(const CDk4Game* pGame);                      // 0x1401353d0
static BOOL IsTagManagerButtonEnabled(const CTagButtonManager* pMgr, int nIdx); // 0x140135560
static BOOL IsTagButtonEnabled(const CSurfaceSpriteTagButton* pBtn);      // 0x140135610
static void SetTagManagerButtonEnabled(CTagButtonManager* pMgr, int nIdx,
                                       BOOL bEnable, const SIZE* pFontSize); // 0x140137c50

// FUNCTION: DK4HD 0x1401292d0
CItemInformationView::CItemInformationView(BOOL bEnableAction)
    : m_aPos{
          { 0x140, 0x0E2 }, { 0x2E8, 0x2F7 }, { 0x2F7, 0x1B2 },
          { 0x17E, 0x2F7 }, { 0x1CE, 0x2F7 }, { 0x25C, 0x2F7 },
      }
    , m_aSize{
          { 0x28C, 0x290 }, { 0x08C, 0x02E }, { 0x070, 0x070 },
          { 0x044, 0x02E }, { 0x044, 0x02E }, { 0x07A, 0x02E },
      }
    , m_peItem(NULL)
    , m_nItemNum(0)
    , m_nCurIndex(0)
    , m_bEnableAction(bEnableAction) {
}

// FUNCTION: DK4HD 0x1401296e0
CItemMysteryHunting::CItemMysteryHunting(BOOL bEnableAction)
    : m_aPos{
          { 0x0BF, 0x0AE }, { 0x0BF, 0x1CC }, { 0x1F2, 0x1F6 }, { 0x2DD, 0x2FE },
          { 0x3F1, 0x2FE }, { 0x45B, 0x2FE }, { 0x13B, 0x2FE }, { 0x187, 0x2C8 },
          { 0x18D, 0x152 }, { 0x18D, 0x120 }, { 0x18D, 0x0DC }, { 0x1BB, 0x23E },
          { 0x3AB, 0x23E }, { 0x32F, 0x23E }, { 0x2B3, 0x23E }, { 0x237, 0x23E },
          { 0x420, 0x336 }, { 0x28F, 0x0DB }, { 0x12C, 0x120 }, { 0x12C, 0x153 },
      }
    , m_aSize{
          { 0x45C, 0x106 }, { 0x45C, 0x1C2 }, { 0x1F8, 0x032 }, { 0x0E8, 0x024 },
          { 0x048, 0x024 }, { 0x048, 0x024 }, { 0x17A, 0x024 }, { 0x2CC, 0x024 },
          { 0x2C0, 0x024 }, { 0x2C0, 0x024 }, { 0x2C0, 0x024 }, { 0x074, 0x074 },
          { 0x074, 0x074 }, { 0x074, 0x074 }, { 0x074, 0x074 }, { 0x074, 0x074 },
          { 0x0C0, 0x041 }, { 0x0CE, 0x024 }, { 0x384, 0x024 }, { 0x384, 0x024 },
      }
    , m_peItem(NULL)
    , m_nItemNum(0)
    , m_nCurIndex(0)
    , m_bEnableAction(bEnableAction)
    , m_pBgSurface(NULL) {
}

// FUNCTION: DK4HD 0x140129f20
CMenuPersonEquipOther::CMenuPersonEquipOther(CPerson* pPerson)
    : CMenuData(NULL)
    , m_pPerson(pPerson) {
}

// FUNCTION: DK4HD 0x140129f90
CSelectItemButton::CSelectItemButton()
    : m_pItem(NULL) {
}

// FUNCTION: DK4HD 0x14012a240
CSelectItemView::CSelectItemView()
    : m_pInfoSprite(NULL)
    , m_pTagMgr(NULL)
    , m_aPos{
          { 0x039, 0x09F }, { 0x079, 0x112 }, { 0x1D1, 0x0C4 }, { 0x34B, 0x0C4 },
          { 0x660, 0x39C }, { 0x04D, 0x058 }, { 0x039, 0x081 }, { 0x6A4, 0x3E3 },
      }
    , m_aSize{
          { 0x6E6, 0x344 }, { 0x073, 0x073 }, { 0x175, 0x02F }, { 0x23B, 0x02F },
          { 0x08C, 0x02E }, { 0x0DA, 0x060 }, { 0x6E5, 0x342 }, { 0x08C, 0x02E },
      }
    , m_aTextPos{
          { 0x062, 0x07E }, { 0x1E1, 0x0CD }, { 0x384, 0x0CD }, { 0x4AD, 0x0CD },
      }
    , m_aTextSize{
          { 0x0B0, 0x01C }, { 0x154, 0x01D }, { 0x0FC, 0x01D }, { 0x09C, 0x01D },
      } {
    for (int i = 0; i < 0x41; ++i) {
        m_apItemBtn[i] = NULL;
    }
    for (ESelectItemTag eSelectItemTag = SELECTITEMTAG_WEAPON; eSelectItemTag < NUM_SELECTITEMTAG; ++eSelectItemTag) {
        m_anItemCount[eSelectItemTag] = 0;
        for (int i = 0; i < 0x41; ++i) {
            m_aeItems[eSelectItemTag][i] = INVALID_ITEM;
        }
    }
    m_bMouseOver = FALSE;
    m_pFocusBtn = NULL;
}

// FUNCTION: DK4HD 0x14012a900
CItemInformationView::~CItemInformationView() {
}

// FUNCTION: DK4HD 0x14012aa50
CItemMysteryHunting::~CItemMysteryHunting() {
}

// FUNCTION: DK4HD 0x14012aba0
CSelectItemButton::~CSelectItemButton() {
}

// FUNCTION: DK4HD 0x14012ad50
CSelectItemView::~CSelectItemView() {
}

// FUNCTION: DK4HD 0x14012aea0
static ESelectItemTag& operator++(ESelectItemTag& eVal) {
    eVal = (ESelectItemTag)((int)eVal + 1);
    return eVal;
}

// FUNCTION: DK4HD 0x14012b380
void CItemInformationView::ChangeIndex(int nIndex) {
    nIndex = Clamp<int>(0, nIndex, m_nItemNum - 1);
    if (nIndex != m_nCurIndex) {
        m_nCurIndex = nIndex;
        ChangePage();
    }
}

// FUNCTION: DK4HD 0x14012b410
void CItemInformationView::ChangePage() {
    CView* pPrevBtn = GetChild(4);
    CView* pNextBtn = GetChild(5);
    if (pPrevBtn && pNextBtn) {
        if (m_nCurIndex > 0) {
            pPrevBtn->Open();
        } else {
            if (IsViewFocused(pPrevBtn)) {
                ChangeFocusById(5, TRUE);
            }
            pPrevBtn->Close();
        }
        if (m_nCurIndex < m_nItemNum - 1) {
            pNextBtn->Open();
        } else {
            if (IsViewFocused(pNextBtn)) {
                ChangeFocusById(4, TRUE);
            }
            pNextBtn->Close();
        }
    }

    if (m_bEnableAction) {
        CItem* pItem = GetCurItem();
        if (pItem) {
            CView* pUseBtn = GetChild(1);
            CView* pEquipBtn = GetChild(2);
            CView* pRemoveBtn = GetChild(3);
            if (pUseBtn && pEquipBtn && pRemoveBtn) {
                int nKind = pItem->GetKind();
                pUseBtn->Close();
                pEquipBtn->Close();
                pRemoveBtn->Close();

                SItemOwner sItemOwner = pItem->GetOwner();
                switch (sItemOwner.m_eType) {
                case ITEMOWNER_PLAYER:
                    if (IsUsableItemKind(nKind) || pItem->GetID() == 0xBF) {
                        pUseBtn->Open();
                    } else if (IsEquipableItemKind(nKind) || nKind == 5) {
                        pEquipBtn->Open();
                    }
                    break;
                case ITEMOWNER_PERSON:
                    if (GetPerson((EPerson)sItemOwner.m_nID)->IsPlayerMember()) {
                        pRemoveBtn->Open();
                    }
                    break;
                case ITEMOWNER_SHIP:
                    if (GetShip((EShip)sItemOwner.m_nID)->IsPlayerShip()) {
                        pRemoveBtn->Open();
                    }
                    break;
                }
            }
        }
    }

    DrawContents();
    Invalidate();
}

// FUNCTION: DK4HD 0x14012b910
void CItemMysteryHunting::ChangeIndex(int nIndex) {
    nIndex = Clamp<int>(0, nIndex, m_nItemNum - 1);
    if (nIndex != m_nCurIndex) {
        m_nCurIndex = nIndex;
        ChangePage();
    }
}

// FUNCTION: DK4HD 0x14012b9a0
void CItemMysteryHunting::ChangePage() {
    DrawItemInfo(this, GetCurItemID());
    Invalidate();
}

// FUNCTION: DK4HD 0x14012ba40
BOOL CItemInformationView::Create(const EItem* peItem, int nItemNum, int nInitIdx, int nPriority,
                                  const POINT* pPos, intptr_t nId, CView* pParent) {
    m_nItemNum = nItemNum;
    m_peItem = peItem;

    POINT pos = ScalePoint(m_aPos[0], TRUE);
    POINT size = ScalePoint(m_aSize[0], TRUE);
    if (pPos) {
        pos = *pPos;
    }

    BOOL bResult = CSurfaceSpriteView::Create(nPriority, MakeRectSize(pos, size), nId, pParent);
    if (bResult) {
        pos = ScalePoint(m_aPos[2], TRUE);
        size = ScalePoint(m_aSize[2], TRUE);

        if (g_Event.GetEventFlag(4)) {
            CPushButton* pIconBtn = new CPushButton();
            pIconBtn->Create(g_rcItemIconScaled, 0, this);
            pIconBtn->Open();
        }

        pos = ScalePoint(m_aPos[3] - m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[3], TRUE);
        CStandardGraphicalButton* pPrevBtn = new CStandardGraphicalButton();
        pPrevBtn->Create(nPriority, MakeRectSize(pos, size), 4, this, "InfoBox.dk4", 0x59, NULL, TRUE, NULL, FALSE);

        pos = ScalePoint(m_aPos[4] - m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[4], TRUE);
        CStandardGraphicalButton* pNextBtn = new CStandardGraphicalButton();
        pNextBtn->Create(nPriority, MakeRectSize(pos, size), 5, this, "InfoBox.dk4", 0x5C, NULL, TRUE, NULL, FALSE);

        if (m_bEnableAction) {
            pos = ScalePoint(m_aPos[5] - m_aPos[0], TRUE);
            size = ScalePoint(m_aSize[5], TRUE);
            CStandardGraphicalButton* pUseBtn = new CStandardGraphicalButton();
            pUseBtn->Create(nPriority, MakeRectSize(pos, size), 1, this, "InfoBox.dk4", 0x29, "\x8eg\x82\xa4", TRUE, NULL, FALSE);

            CStandardGraphicalButton* pEquipBtn = new CStandardGraphicalButton();
            pEquipBtn->Create(nPriority, MakeRectSize(pos, size), 2, this, "InfoBox.dk4", 0x29, "\x91\x95\x94\xf5", TRUE, NULL, FALSE);

            CStandardGraphicalButton* pRemoveBtn = new CStandardGraphicalButton();
            pRemoveBtn->Create(nPriority, MakeRectSize(pos, size), 3, this, "InfoBox.dk4", 0x29, "\x82\xcd\x82\xb8\x82\xb7", TRUE, NULL, FALSE);
        }

        pos = ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
        size = ScalePoint(m_aSize[1], TRUE);
        CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
        pCloseBtn->Create(nPriority, MakeRectSize(pos, size), 6, this, "InfoBox.dk4", 0x11, "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, FALSE);
        pCloseBtn->Open();

        m_nCurIndex = -1;
        ChangeIndex(nInitIdx);
    }

    return bResult;
}

// FUNCTION: DK4HD 0x14012cb70
BOOL CItemMysteryHunting::Create(const EItem* peItem, int nItemNum, int nInitIdx, int nPriority,
                                 const POINT* pPos, intptr_t nId, CView* pParent) {
    (void)pPos;
    m_nItemNum = nItemNum;
    m_peItem = peItem;

    RECT rcWindow = ScaleRect(MakeRect(m_aPos[0], m_aPos[1] + m_aSize[1]), TRUE);
    BOOL bResult = CSurfaceSpriteView::Create(nPriority, rcWindow, nId, pParent);
    if (bResult) {
        RECT rcWin1Dst = ScaleRect(MakeRectSize(POS_ZERO_LOCAL, m_aSize[0]), TRUE);
        CSurfaceTextArea cWriter(this);
        POINT sizeFont = ScalePoint(POINT{ 0x10, 0x20 }, TRUE);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&sizeFont));
        LoadG1TEx("OldMap.dk4", 2, &rcWin1Dst, NULL, 0, 0);

        const char* pszSearchEnd = "\x92T\x8d\xf5\x8fI\x97\xb9\x81I";
        RECT rcSearchEnd = ScaleRect(MakeRectSize(m_aPos[10] - m_aPos[0], m_aSize[10]), TRUE);
        RECT rcSearchEndCenter = CalcTextCenterRect(rcSearchEnd, pszSearchEnd, cWriter.GetFontSize(), FALSE);
        POINT posSearchEnd = { rcSearchEndCenter.left, rcSearchEndCenter.top };
        cWriter.SetPos(posSearchEnd);
        cWriter.DrawText(pszSearchEnd, FALSE, NULL);

        const char* pszSearchEx1 = "\x82\xa0\x82\xc8\x82\xbd\x82\xcd\x82\xc2\x82\xa2\x82\xc9\x81""A\x93`\x90\xe0\x82\xcc\x93\xe4\x82\xf0\x89\xf0\x82\xab\x96\xbe\x82\xa9\x82\xb5\x81""A";
        RECT rcSearchEx1 = ScaleRect(MakeRectSize(m_aPos[9] - m_aPos[0], m_aSize[9]), TRUE);
        RECT rcSearchEx1Center = CalcTextCenterRect(rcSearchEx1, pszSearchEx1, cWriter.GetFontSize(), FALSE);
        POINT posSearchEx1 = { rcSearchEx1Center.left, rcSearchEx1Center.top };
        cWriter.SetPos(posSearchEx1);
        cWriter.DrawText(pszSearchEx1, FALSE, NULL);

        const char* pszSearchEx2 = "\x8c\xc3\x82\xcc\x8d\xe0\x95\xf3\x82\xf0\x8e\xe8\x82\xc9\x93\xfc\x82\xea\x82\xe9\x82\xb1\x82\xc6\x82\xaa\x82\xc5\x82\xab\x82\xdc\x82\xb5\x82\xbd\x81I";
        RECT rcSearchEx2 = ScaleRect(MakeRectSize(m_aPos[8] - m_aPos[0], m_aSize[8]), TRUE);
        RECT rcSearchEx2Center = CalcTextCenterRect(rcSearchEx2, pszSearchEx2, cWriter.GetFontSize(), FALSE);
        POINT posSearchEx2 = { rcSearchEx2Center.left, rcSearchEx2Center.top };
        cWriter.SetPos(posSearchEx2);
        cWriter.DrawText(pszSearchEx2, FALSE, NULL);

        RECT rcWin2Dst = ScaleRect(MakeRectSize(m_aPos[1] - m_aPos[0], m_aSize[1]), TRUE);
        m_pBgSurface = new CSurface();
        m_pBgSurface->LoadFromFile("OldMap.dk4", 3, 0, 0);
        CopyFrom(m_pBgSurface, &rcWin2Dst, NULL);

        const char* pszSubTitle = "\x93\xfc\x8e\xe8\x8d\xe0\x95\xf3";
        RECT rcSubTitle = ScaleRect(MakeRectSize(m_aPos[2] - m_aPos[0], m_aSize[2]), TRUE);
        RECT rcSubTitleCenter = CalcTextCenterRect(rcSubTitle, pszSubTitle, cWriter.GetFontSize(), FALSE);
        POINT posSubTitle = { rcSubTitleCenter.left, rcSubTitleCenter.top };
        cWriter.SetPos(posSubTitle);
        cWriter.DrawText(pszSubTitle, FALSE, NULL);

        for (int i = 0; i < 3; ++i) {
            m_apItemBtn[i] = new CPushButton();
        }

        switch (nItemNum) {
        case 1: {
            RECT rcItem = ScaleRect(MakeRectSize(m_aPos[14] - m_aPos[0], m_aSize[14]), TRUE);
            EItem eItem = m_peItem[0];
            CSurface* pSurf = GetItem(eItem)->CreateSurface56();
            CopyFrom(pSurf, &rcItem, NULL);
            pSurf->Release();
            delete pSurf;
            break;
        }
        case 2: {
            RECT rc[2] = {
                ScaleRect(MakeRectSize((*(const SIZE*)&(m_aPos[15] + m_aPos[14]) / 2) - m_aPos[0], m_aSize[14]), TRUE),
                ScaleRect(MakeRectSize((*(const SIZE*)&(m_aPos[14] + m_aPos[13]) / 2) - m_aPos[0], m_aSize[14]), TRUE),
            };
            for (int i = 0; i < nItemNum; ++i) {
                m_apItemBtn[i]->Create(rc[i], i, this);
                m_apItemBtn[i]->Open();
                EItem eItem = m_peItem[i];
                CSurface* pSurf = GetItem(eItem)->CreateSurface56();
                CopyFrom(pSurf, &rc[i], NULL);
                pSurf->Release();
                delete pSurf;
            }
            break;
        }
        case 3: {
            RECT rc[3] = {
                ScaleRect(MakeRectSize(m_aPos[15] - m_aPos[0], m_aSize[15]), TRUE),
                ScaleRect(MakeRectSize(m_aPos[14] - m_aPos[0], m_aSize[14]), TRUE),
                ScaleRect(MakeRectSize(m_aPos[13] - m_aPos[0], m_aSize[13]), TRUE),
            };
            for (int i = 0; i < nItemNum; ++i) {
                m_apItemBtn[i]->Create(rc[i], i, this);
                m_apItemBtn[i]->Open();
                EItem eItem = m_peItem[i];
                CSurface* pSurf = GetItem(eItem)->CreateSurface56();
                CopyFrom(pSurf, &rc[i], NULL);
                pSurf->Release();
                delete pSurf;
            }
            break;
        }
        }

        RECT rcCloseButton = ScaleRect(MakeRectSize(m_aPos[16] - m_aPos[0], m_aSize[16]), TRUE);
        CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
        pCloseBtn->Create(nPriority, rcCloseButton, 3, this, "InfoBox.dk4", 0x20, "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, FALSE);
        pCloseBtn->Open();

        m_nCurIndex = -1;
        ChangeIndex(nInitIdx);
    }

    return bResult;
}

// FUNCTION: DK4HD 0x14012ec70
BOOL CSelectItemButton::Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent) {
    BOOL bResult = CRectView::Create(rc, nId, pParent);
    if (bResult) {
        CSurface::Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
        CModelFlatSprite::Attach(GetScreenRect(), nPriority, NULL);
        CFlatSprite::SetVisible(FALSE);
    }
    return bResult;
}

// FUNCTION: DK4HD 0x14012ee00
BOOL CSelectItemView::Create(const EItem* peItem, int nItemNum, int nPriority, BOOL bRemoveButton) {
    SIZE topPos = MakeSize(m_aPos[0].x, m_aPos[0].y - m_aSize[1].y);
    SIZE topSize = MakeSize(m_aSize[0].x, m_aSize[0].y + m_aSize[1].y);

    POINT viewPos = *(const POINT*)&topPos;
    POINT viewSize = *(const POINT*)&topSize;
    if (m_nMode == SELECTITEMMODE_MUSEUM) {
        viewPos += m_aPos[6] - m_aPos[0];
        viewSize.y = (m_aPos[7].y + m_aSize[7].y) - viewPos.y;
    }

    BOOL bResult = CSurface::Create(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(viewSize, TRUE))));
    if (!bResult) {
        return bResult;
    }

    bResult = CModelFlatSpriteView::Create(nPriority, ScaleRect(MakeRectSize(viewPos, viewSize), TRUE), 0, NULL);

    POINT mainPos = m_aPos[0] - *(const POINT*)&topPos;
    POINT mainSize = m_aSize[0];
    RECT fitRec = ScaleRect(MakeRectSize(mainPos, mainSize), TRUE);
    SetSurfaceColorKeyPoint(this, &POS_ZERO_LOCAL, -1);

    int nG1tIdx = 6;
    if (m_nMode == SELECTITEMMODE_MUSEUM) {
        nG1tIdx = 7;
    }
    bResult = LoadG1TEx("InfoBox2.dk4", nG1tIdx, &fitRec, NULL, 0, 0);

    SetupItemTable(peItem, nItemNum);

    POINT fontsize = ScalePoint(POINT{ 0x0D, 0x1A }, TRUE);
    SIZE _size = MakeSize((m_aPos[3].x + m_aSize[3].x) - m_aPos[2].x, m_aSize[3].y);

    m_pInfoSprite = new CSurfaceSprite();
    m_pInfoSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(*(const POINT*)&_size, TRUE))));
    FillSurfaceColor(m_pInfoSprite, NULL, 0x00FF00FF);
    SetSurfaceColorKeyPoint(m_pInfoSprite, &POS_ZERO_LOCAL, -1);
    m_pInfoSprite->Attach(ScaleRect(MakeRectSize(m_aPos[2], *(const POINT*)&_size), TRUE), nPriority, NULL);

    int i;
    POINT initItemPos = m_aPos[1] - *(const POINT*)&topPos;
    for (i = 0; i < 0x41; ++i) {
        SIZE posItem = MakeSize(
            initItemPos.x + (m_aSize[1].x + 0x0C) * (i % 0x0D),
            initItemPos.y + (m_aSize[1].y + 0x0C) * (i / 0x0D));
        m_apItemBtn[i] = new CSelectItemButton();
        m_apItemBtn[i]->Create(nPriority, ScaleRect(MakeRectSize(*(const POINT*)&posItem, m_aSize[1]), TRUE), i + 2, this);
    }

    const char* szTagTitle[6] = {
        "\x95\x90\x8a\xed",
        "\x96""h\x8b\xef",
        "\x91\x95\x94\xf5\x95i",
        "\x8dq\x8a""C\x97p\x8b\xef",
        "\x82\xbb\x82\xcc\x91\xbc",
        "\x92n\x90}\x82\xc6\x8f\xd8",
    };

    POINT initTagPos = m_aPos[5] - *(const POINT*)&topPos;
    RECT rcTagArea = MakeRectSize(initTagPos, m_aSize[5]);
    int nStepX = (int)(-1.0f * (1.0f * g_Config.m_nScreenWidth / 1920.0f));

    POINT initTextPos = m_aTextPos[0] - *(const POINT*)&topPos;
    RECT rcTextArea = MakeRectSize(initTextPos, m_aTextSize[0]);
    int nTextStepX = (int)(42.0f * (1.0f * g_Config.m_nScreenWidth / 1920.0f));

    m_pTagMgr = new CTagButtonManager();
    m_pTagMgr->Create(6, szTagTitle, 1, nPriority, ScaleRect(rcTagArea, TRUE), 0x44, this,
                      nStepX, ScaleRect(rcTextArea, TRUE), nTextStepX,
                      reinterpret_cast<const SIZE*>(&fontsize));

    BOOL bSelectedFirst = FALSE;
    for (ESelectItemTag eSelectItemTag = SELECTITEMTAG_WEAPON; eSelectItemTag < NUM_SELECTITEMTAG; ++eSelectItemTag) {
        if (m_anItemCount[eSelectItemTag] > 0) {
            if (!bSelectedFirst) {
                m_pTagMgr->SetActiveTag(eSelectItemTag);
                bSelectedFirst = TRUE;
            }
            SetTagManagerButtonEnabled(m_pTagMgr, eSelectItemTag, TRUE, reinterpret_cast<const SIZE*>(&fontsize));
        } else {
            SetTagManagerButtonEnabled(m_pTagMgr, eSelectItemTag, FALSE, reinterpret_cast<const SIZE*>(&fontsize));
        }
    }

    SetupTagButtons();

    CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton();
    POINT pos = m_aPos[4] - *(const POINT*)&topPos;
    POINT size = m_aSize[4];
    if (m_nMode == SELECTITEMMODE_MUSEUM) {
        pos = m_aPos[7] - ((*(const POINT*)&topPos + m_aPos[6]) - m_aPos[0]);
    }
    pCloseBtn->Create(nPriority, ScaleRect(MakeRectSize(pos, size), TRUE), 1, this,
                      "InfoBox.dk4", 0x11,
                      bRemoveButton ? "\x82\xcd\x82\xb8\x82\xb7" : "\x95\xc2\x82\xb6\x82\xe9",
                      TRUE, NULL, FALSE);
    pCloseBtn->Open();

    return bResult;
}

// FUNCTION: DK4HD 0x140130430
void DeleteDeliverItem(EItem* peItem, int* pnCount) {
    if (GetWorldSub()->IsTreasureMapFlag()) {
        return;
    }

    CRequest* pReq = reinterpret_cast<CRequest*>(GetRequest(0x45));
    if (pReq->IsValid() && pReq->GetKind() == REQUEST_KIND_ITEM_DELIVER) {
        EItem eDeliverItem = pReq->GetItem();
        for (int i = 0; i < *pnCount; ++i) {
            if (peItem[i] == eDeliverItem) {
                for (int j = i; j < *pnCount - 1; ++j) {
                    peItem[j] = peItem[j + 1];
                }
                --(*pnCount);
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140130590
void DeleteSpecialItem(EItem* peItem, int* pnCount) {
    EItem aeItemTable[NUM_ITEM];
    memmove(aeItemTable, peItem, sizeof(aeItemTable));

    int nOldCount = *pnCount;
    *pnCount = 0;
    for (int i = 0; i < nOldCount; ++i) {
        if (peItem[i] != 0xBF &&
            GetItem(peItem[i])->GetKind() != 6 &&
            GetItem(peItem[i])->GetKind() != 0x0B) {
            peItem[*pnCount] = aeItemTable[i];
            ++(*pnCount);
        }
    }
}

// FUNCTION: DK4HD 0x140130780
void CItemInformationView::Release() {
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140130800
void CItemMysteryHunting::Release() {
    if (m_pBgSurface) {
        m_pBgSurface->Release();
        delete m_pBgSurface;
        m_pBgSurface = NULL;
    }
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140130930
void CSelectItemButton::Release() {
    CSurface::Release();
    CModelFlatSprite::Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x1401309e0
void CSelectItemView::Release() {
    if (m_pTagMgr) {
        m_pTagMgr->Release();
        delete m_pTagMgr;
        m_pTagMgr = NULL;
    }
    if (m_pInfoSprite) {
        m_pInfoSprite->Release();
        m_pInfoSprite->Detach();
        delete m_pInfoSprite;
        m_pInfoSprite = NULL;
    }
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x140130bd0
EItem DoItemInformation(const EItem* peItem, int nItemNum, int nInitIdx,
                        const POINT* pPos, int nPriority) {
    EItem eResult = peItem[nInitIdx];
    CItemInformationView* pView = new CItemInformationView(TRUE);
    if (pView->Create(peItem, nItemNum, nInitIdx, nPriority, pPos, -1, NULL)) {
        pView->Open();
        pView->Modal(-1);
        eResult = pView->GetCurItemID();
        pView->Close();
    }
    pView->Release();
    delete pView;
    return eResult;
}

// FUNCTION: DK4HD 0x140130e60
void DoItemInformation(EItem eItem, const POINT* pPos, int nPriority) {
    CItemInformationView* pView = new CItemInformationView(FALSE);
    if (pView->Create(&eItem, 1, 0, nPriority, pPos, -1, NULL)) {
        pView->Open();
        pView->Modal(-1);
        pView->Close();
    }
    pView->Release();
    delete pView;
}

// FUNCTION: DK4HD 0x1401310a0
EItem DoItemMysteryHunting(const EItem* peItem, int nItemNum, int nInitIdx,
                           const POINT* pPos, int nPriority) {
    EItem eResult = peItem[nInitIdx];
    CItemMysteryHunting* pView = new CItemMysteryHunting(TRUE);
    if (pView->Create(peItem, nItemNum, nInitIdx, nPriority, pPos, -1, NULL)) {
        pView->Open();
        pView->Modal(-1);
        eResult = pView->GetCurItemID();
        pView->Close();
    }
    pView->Release();
    delete pView;
    return eResult;
}

// FUNCTION: DK4HD 0x140131330
void CItemInformationView::DrawContents() {
    DrawItemInformation(this, GetCurItemID(), TRUE, 0);
}

// FUNCTION: DK4HD 0x140131390
void CSelectItemView::DrawItemInfo(CItem* pItem) {
    if (m_pInfoSprite) {
        FillSurfaceColor(m_pInfoSprite, NULL, 0x00FF00FF);
        if (!pItem) {
            return;
        }
        if (m_nMode == SELECTITEMMODE_MUSEUM) {
            return;
        }

        CSurfaceTextArea cWriter(m_pInfoSprite);
        POINT pos = m_aTextPos[1] - m_aPos[2];
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 0x0D, 0x1A }, TRUE))));
        cWriter.SetRect(ScaleRect(MakeRectSize(pos, m_aTextSize[1]), TRUE));
        cWriter.DrawTextCenter(pItem->GetName(), FALSE, ZERO_CPOINT, NULL);
        cWriter.InitArea();

        ECabinKind eCabin = pItem->GetCabinKind();
        if (eCabin != INVALID_CABINKIND) {
            const SPostInfo* pRole = GetRoleInfo(GetCabinRole(eCabin));
            pos = m_aTextPos[2] - m_aPos[2];
            cWriter.SetRect(ScaleRect(MakeRectSize(pos, m_aTextSize[2]), TRUE));
            const char* pszRole = g_RingStringBuffer.Format("\x8a\xd6\x98""A\x96\xf0\x90""E  %-8s", pRole->GetName());
            cWriter.DrawTextCenter(pszRole, FALSE, ZERO_CPOINT, NULL);
            cWriter.InitArea();
        }

        int nBonus = pItem->GetBonus();
        if (nBonus > 0) {
            pos = m_aTextPos[3] - m_aPos[2];
            cWriter.SetRect(ScaleRect(MakeRectSize(pos, m_aTextSize[3]), TRUE));
            const char* pszBonus = g_RingStringBuffer.Format("\x8c\xf8\x89\xca\x92l%4s", LongToString(nBonus));
            cWriter.DrawTextCenter(pszBonus, FALSE, ZERO_CPOINT, NULL);
            cWriter.InitArea();
        }

        m_pInfoSprite->Invalidate();
    }
}

// FUNCTION: DK4HD 0x140131b20
void DrawItemInformation(CSurface* pSurface, EItem eItem, BOOL bScale, int nOffsetX) {
    CItem* pItem = GetItem(eItem);

    POINT TEXT_POSITION[7] = {
        { 0x197, 0x132 }, { 0x197, 0x16D }, { 0x2E7, 0x23E },
        { 0x2EA, 0x265 }, { 0x2E7, 0x294 }, { 0x2F6, 0x2BA },
        { 0x1AF, 0x1C2 },
    };
    POINT TEXT_SIZE[7] = {
        { 0x13C, 0x018 }, { 0x13C, 0x018 }, { 0x090, 0x018 },
        { 0x088, 0x018 }, { 0x090, 0x018 }, { 0x074, 0x018 },
        { 0x0F0, 0x108 },
    };

    SIZE posOffset = MakeSize(nOffsetX, 0);
    POINT pos = POS_ZERO_LOCAL;
    pos.x += ScaleInt(nOffsetX, bScale);
    POINT size = ScalePoint(g_ptItemWindowSize, bScale);
    POINT fontSize;
    RECT rc = MakeRectSize(pos, size);
    pSurface->LoadG1TEx("InfoBox2.dk4", 0x19, &rc, NULL, 0, 0);

    CSurface* pIconSurf = pItem->CreateSurface56();
    rc = g_rcItemIcon;
    rc.left += posOffset.cx;
    rc.right += posOffset.cx;
    rc = ScaleRect(rc, bScale);
    pSurface->CopyFrom(pIconSurf, &rc, NULL);
    pIconSurf->Release();
    delete pIconSurf;

    CSurfaceTextArea cWriter(pSurface);
    fontSize = ScalePoint(POINT{ 0x0C, 0x18 }, bScale);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&fontSize));
    cWriter.SetTextColor(0xFFEAEAEA);

    pos = ScalePoint((TEXT_POSITION[0] - g_ptItemWindowPos) + *(const POINT*)&posOffset, bScale);
    size = ScalePoint(TEXT_SIZE[0], bScale);
    rc = MakeRectSize(pos, size);
    cWriter.SetRect(rc);
    SetTextAreaPosXY(&cWriter, pos.x, pos.y);
    cWriter.DrawTextCenter(pItem->GetName(), FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    pos = ScalePoint((TEXT_POSITION[1] - g_ptItemWindowPos) + *(const POINT*)&posOffset, bScale);
    size = ScalePoint(TEXT_SIZE[1], bScale);
    rc = MakeRectSize(pos, size);
    cWriter.SetRect(rc);
    SetTextAreaPosXY(&cWriter, pos.x, pos.y);
    cWriter.DrawTextCenter(pItem->GetKindName(), FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    pos = ScalePoint((TEXT_POSITION[2] - g_ptItemWindowPos) + *(const POINT*)&posOffset, bScale);
    size = ScalePoint(TEXT_SIZE[2], bScale);
    rc = MakeRectSize(pos, size);
    cWriter.SetRect(rc);
    SetTextAreaPosXY(&cWriter, pos.x, pos.y);
    cWriter.DrawTextCenter("\x8a\xd6\x98""A\x96\xf0\x90""E", FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    const char* pszRole = "\x81|";
    ECabinKind eCabin = pItem->GetCabinKind();
    if (eCabin != INVALID_CABINKIND) {
        int nRole = GetCabinRole(eCabin);
        const SPostInfo* pRole = GetRoleInfo(nRole);
        pszRole = pRole->GetName();
    }

    pos = ScalePoint((TEXT_POSITION[3] - g_ptItemWindowPos) + *(const POINT*)&posOffset, bScale);
    size = ScalePoint(TEXT_SIZE[3], bScale);
    rc = MakeRectSize(pos, size);
    cWriter.SetRect(rc);
    SetTextAreaPosXY(&cWriter, pos.x, pos.y);
    cWriter.DrawTextCenter(pszRole, FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    pos = ScalePoint((TEXT_POSITION[4] - g_ptItemWindowPos) + *(const POINT*)&posOffset, bScale);
    size = ScalePoint(TEXT_SIZE[4], bScale);
    rc = MakeRectSize(pos, size);
    cWriter.SetRect(rc);
    SetTextAreaPosXY(&cWriter, pos.x, pos.y);
    cWriter.DrawTextCenter("\x8c\xf8\x89\xca\x92l", FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    const char* pszBonus = "\x81|";
    int nBonus = pItem->GetBonus();
    if (nBonus > 0) {
        pszBonus = LongToString(nBonus);
    }

    pos = ScalePoint((TEXT_POSITION[5] - g_ptItemWindowPos) + *(const POINT*)&posOffset, bScale);
    size = ScalePoint(TEXT_SIZE[5], bScale);
    rc = MakeRectSize(pos, size);
    cWriter.SetRect(rc);
    SetTextAreaPosXY(&cWriter, pos.x, pos.y);
    cWriter.DrawTextCenter(pszBonus, FALSE, ZERO_CPOINT, NULL);
    cWriter.InitArea();

    pos = ScalePoint((TEXT_POSITION[6] - g_ptItemWindowPos) + *(const POINT*)&posOffset, bScale);
    size = ScalePoint(TEXT_SIZE[6], bScale);
    rc = MakeRectSize(pos, size);
    cWriter.SetLineHeight(1);
    cWriter.SetRect(rc);

    if (eItem == 0xBF) {
        const char* pszTreasure = "\x95\xf3";
        if (!IsGameMuseumMode(&g_Game)) {
            EItem eTreasure = GetWorldSub()->GetTreasureMapItem();
            pszTreasure = "\x95\xf3";
            if (0 <= eTreasure && eTreasure < NUM_ITEM) {
                pszTreasure = GetItem(eTreasure)->GetName();
            }
        }
        cWriter.Printf(GetMessageText(eItem + 0xDC0), pszTreasure);
    } else {
        cWriter.DrawText(GetMessageText(eItem + 0xDC0), FALSE, NULL);
    }
    cWriter.InitArea();
}

// FUNCTION: DK4HD 0x140132f20
void CItemMysteryHunting::DrawItemInfo(CSurface* pSurface, EItem eItem) {
    CItem* pItem = GetItem(eItem);

    SIZE posBg = MakeSize(m_aPos[6].x, m_aPos[7].y);
    POINT sizeBg = (m_aPos[5] + m_aSize[5]) - *(const POINT*)&posBg;
    RECT rcDest = ScaleRect(MakeRectSize(*(const POINT*)&posBg - m_aPos[0], sizeBg), TRUE);
    RECT rcSrc = MakeRectSize(*(const POINT*)&posBg - m_aPos[1], sizeBg);
    FillSurfaceColor(this, &rcDest, 0x00FF00FF);
    CopyFrom(m_pBgSurface, &rcDest, &rcSrc);

    CSurfaceTextArea cWriter(pSurface);
    POINT sizeFont = ScalePoint(POINT{ 0x12, 0x24 }, TRUE);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&sizeFont));

    RECT rcName = ScaleRect(MakeRectSize(m_aPos[7] - m_aPos[0], m_aSize[7]), TRUE);
    cWriter.SetRect(rcName);
    cWriter.DrawTextCenter(pItem->GetName(), FALSE, ZERO_CPOINT, NULL);

    RECT rcKind = ScaleRect(MakeRectSize(m_aPos[6] - m_aPos[0], m_aSize[6]), TRUE);
    cWriter.SetRect(rcKind);
    cWriter.DrawTextCenter(pItem->GetKindName(), FALSE, ZERO_CPOINT, NULL);

    const char* pszRole = "\x81|";
    ECabinKind eCabin = pItem->GetCabinKind();
    if (eCabin != INVALID_CABINKIND) {
        int nRole = GetCabinRole(eCabin);
        const SPostInfo* pRole = GetRoleInfo(nRole);
        pszRole = pRole->GetName();
    }
    RECT rcCabinName = ScaleRect(MakeRectSize(m_aPos[3] - m_aPos[0], m_aSize[3]), TRUE);
    cWriter.SetRect(rcCabinName);
    cWriter.DrawTextCenter(pszRole, FALSE, ZERO_CPOINT, NULL);

    const char* pszEffectTitle = "\x8c\xf8\x89\xca";
    RECT rcEffectTitle = ScaleRect(MakeRectSize(m_aPos[4] - m_aPos[0], m_aSize[4]), TRUE);
    cWriter.SetRect(rcEffectTitle);
    cWriter.DrawTextCenter(pszEffectTitle, FALSE, ZERO_CPOINT, NULL);

    const char* pszBonus = "\x81|";
    int nBonus = pItem->GetBonus();
    if (nBonus > 0) {
        pszBonus = LongToString(nBonus);
    }
    RECT rcEffectAmount = ScaleRect(MakeRectSize(m_aPos[5] - m_aPos[0], m_aSize[5]), TRUE);
    cWriter.SetRect(rcEffectAmount);
    cWriter.DrawText(pszBonus, FALSE, NULL);
}

// FUNCTION: DK4HD 0x140133c30
static BOOL EquipFigureHead(EItem eItem, BOOL* pbBroken, const POINT* pPos) {
    BOOL bResult = FALSE;
    EFigureHead eFig = GetFigureHeadFromItem(eItem);
    if (eFig != INVALID_FIGUREHEAD) {
        ShowNarrationMessage(0x159);
        POINT posTmp = *pPos;
        EShip eShip = SelectPlayerShip(FALSE, FALSE);
        if (eShip != INVALID_SHIP) {
            BOOL bOk = TRUE;
            CShip* pShip = GetShip(eShip);
            EItem eOldItem = static_cast<EItem>(pShip->GetFigureHeadItem());
            if (eOldItem != INVALID_ITEM) {
                bOk = ConfirmUnequipShip(eShip, pbBroken);
            }
            if (bOk) {
                CItem* pItem = GetItem(eItem);
                ShowNarrationMessage(0x15D, pShip->GetName(), pItem->GetName());
                pItem->ChangeOwner(eShip, 6, 0);
                bResult = TRUE;
            }
        }
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140133e30
static BOOL EquipPersonItem(EItem eItem, const POINT* pPos, int nPriority) {
    (void)pPos;
    BOOL bResult = FALSE;
    CItem* pItem = GetItem(eItem);
    EPerson aePerson[0xEB];
    int nCount = GetPlayerFleetDataLocal()->GetMemberList(0x1F, aePerson);
    if (nCount > 0) {
        ShowNarrationMessage(0x156);
        int nSortMode = 0;
        ECabinKind eCabin = pItem->GetCabinKind();
        if (eCabin != INVALID_CABINKIND) {
            nSortMode = GetCabinInfo(eCabin)->GetAbilityType() + 2;
        }
        EPerson ePerson = SelectPersonFromList(aePerson, nCount, nSortMode, 0, nPriority);
        if (ePerson != INVALID_PERSON) {
            CPerson* pPerson = GetPerson(ePerson);
            if (pPerson) {
                int nSlot = pPerson->FindEquipSlot(eItem, FALSE);
                if (nSlot != 6) {
                    pItem->ChangeOwner(ePerson, 6, 0);
                    ShowNarrationMessage(0x157, pPerson->GetName(), pItem->GetName());
                    bResult = TRUE;
                } else {
                    int nTargetSlot = 6;
                    switch (pItem->GetKind()) {
                    case 2:
                        nTargetSlot = 0;
                        break;
                    case 3:
                        nTargetSlot = 1;
                        break;
                    case 4: {
                        CMenuPersonEquipOther cMenuEquip(pPerson);
                        int nChoice = ShowMenu(&cMenuEquip);
                        if (nChoice < 3) {
                            nTargetSlot = nChoice + 2;
                        }
                        break;
                    }
                    }
                    if (nTargetSlot != 6 && ConfirmUnequipPerson(ePerson, nTargetSlot)) {
                        UnequipItemToPlayer(pPerson->GetEquipItemID(static_cast<EPersonEquip>(nTargetSlot)));
                        pItem->ChangeOwner(ePerson, 6, 0);
                        ShowNarrationMessage(0x157, pPerson->GetName(), pItem->GetName());
                        bResult = TRUE;
                    }
                }
            }
        }
    }
    return bResult;
}

// FUNCTION: DK4HD 0x1401342e0
void CItemInformationView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    EItem eItem = GetCurItemID();
    CItem* pItem = GetCurItem();
    BOOL bRedraw = FALSE;

    switch (nId) {
    case 0:
        if (!CheckSpecialMode(&g_Game)) {
            ShowPersonMessageId(GetPerson((EPerson)0x57), eItem + 0xEA7);
        } else {
            ShowPersonMessageId(GetPerson((EPerson)0x58), eItem + 0xEA7);
        }
        bRedraw = TRUE;
        break;
    case 1:
        bRedraw = UseItem(eItem, &static_cast<const CPoint&>(GetScreenPos()));
        break;
    case 2:
        switch (pItem->GetKind()) {
        case 2:
        case 3:
        case 4:
            bRedraw = EquipPersonItem(eItem, &static_cast<const CPoint&>(GetScreenPos()), GetPriority());
            break;
        case 5: {
            BOOL bBroken = FALSE;
            bRedraw = EquipFigureHead(eItem, &bBroken, &static_cast<const CPoint&>(GetScreenPos()));
            if (bBroken) {
                EndModal(6, TRUE);
            }
            break;
        }
        }
        break;
    case 3: {
        SItemOwner sItemOwner = pItem->GetOwner();
        switch (sItemOwner.m_eType) {
        case ITEMOWNER_PERSON:
            if (ConfirmUnequipPerson((EPerson)sItemOwner.m_nID, GetPerson((EPerson)sItemOwner.m_nID)->FindEquippedSlot(eItem))) {
                UnequipItemToPlayer(eItem);
                bRedraw = TRUE;
            }
            break;
        case ITEMOWNER_SHIP: {
            BOOL bBroken = FALSE;
            bRedraw = ConfirmUnequipShip((EShip)sItemOwner.m_nID, &bBroken);
            if (bBroken) {
                EndModal(6, TRUE);
            }
            break;
        }
        }
        break;
    }
    case 4:
        ChangeIndex(m_nCurIndex - 1);
        break;
    case 5:
        ChangeIndex(m_nCurIndex + 1);
        break;
    default:
        EndModal(nId, TRUE);
        break;
    }

    if (bRedraw) {
        ChangePage();
    }
}

// FUNCTION: DK4HD 0x140134890
void CItemMysteryHunting::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    BOOL bRedraw = FALSE;
    switch (nId) {
    case 0:
        ChangeIndex(0);
        break;
    case 1:
        ChangeIndex(1);
        break;
    case 2:
        ChangeIndex(2);
        break;
    default:
        EndModal(nId, TRUE);
        break;
    }
    if (bRedraw) {
        ChangePage();
    }
}

// FUNCTION: DK4HD 0x1401349e0
void CSelectItemView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (2 <= nId && nId < 0x43) {
        if (m_nMode == SELECTITEMMODE_MUSEUM) {
            EItem eItem = INVALID_ITEM;
            eItem = m_aeItems[GetTagManagerActiveTag(m_pTagMgr)][nId - 2];
            POINT size = ScalePoint(POINT{ 0x28C, 0x294 }, TRUE);
            POINT pos = *(const SIZE*)&(*(const POINT*)&static_cast<const SIZE&>(MakeSize(g_Config.m_nScreenWidth, g_Config.m_nScreenHeight)) - size) / 2;
            DoItemInformation(eItem, &pos, 0x191);
        } else {
            EndModal(nId, TRUE);
        }
    } else if (nId == 1) {
        EndModal(1, TRUE);
    } else if (0x44 <= nId && nId < 0x4A) {
        int nTag = (int)(nId - 0x44);
        if (IsTagManagerButtonEnabled(m_pTagMgr, nTag)) {
            m_pTagMgr->SetActiveTag(nTag);
            ResetButtons();
            SetupTagButtons();
        }
    }
}

// FUNCTION: DK4HD 0x140134ce0
int GetTagManagerActiveTag(const CTagButtonManager* pMgr) {
    return pMgr->m_nActiveIndex;
}

// FUNCTION: DK4HD 0x140134d00
CItem* CItemInformationView::GetCurItem() const {
    EItem eItem = GetCurItemID();
    return GetItem(eItem);
}

// FUNCTION: DK4HD 0x140134d50
CItem* CItemMysteryHunting::GetCurItem() const {
    EItem eItem = GetCurItemID();
    return GetItem(eItem);
}

// FUNCTION: DK4HD 0x140134da0
EItem CItemInformationView::GetCurItemID() const {
    return m_peItem[m_nCurIndex];
}

// FUNCTION: DK4HD 0x140134dd0
EItem CItemMysteryHunting::GetCurItemID() const {
    return m_peItem[m_nCurIndex];
}

// FUNCTION: DK4HD 0x140134e00
int CMenuPersonEquipOther::GetCount() {
    return 4;
}

// FUNCTION: DK4HD 0x140134e10
const char* CSelectItemView::GetBalloonText(EItem eItem, DWORD* pdwColor) {
    CItem* pItem = GetItem(eItem);
    if (m_nMode == SELECTITEMMODE_SELL) {
        return g_RingStringBuffer.Format("%d", (pItem->GetPrice() / 10) * 8);
    }
    if (m_nMode == SELECTITEMMODE_MUSEUM) {
        return pItem->GetName();
    }

    SItemOwner sItemOwner = pItem->GetOwner();
    switch (sItemOwner.m_eType) {
    case ITEMOWNER_PERSON:
        if (!GetItemElement()->CanPersonEquip(eItem, (EPerson)sItemOwner.m_nID)) {
            *pdwColor = 0xFF;
        }
        return GetPerson((EPerson)sItemOwner.m_nID)->GetShortName();
    case ITEMOWNER_PLAYER:
        return NULL;
    case ITEMOWNER_TOWN:
        return g_RingStringBuffer.Format("%d", pItem->GetPrice());
    case ITEMOWNER_SHIP:
        return GetShip((EShip)sItemOwner.m_nID)->GetName();
    }
    return NULL;
}

// FUNCTION: DK4HD 0x1401350e0
static CPlayerFleetData* GetPlayerFleetDataLocal() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140135120
int CBitFlags32::Get(int nBit) const {
    return m_dwFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x140135170
ERequestKind CRequest::GetKind() const {
    return m_eKind.Get();
}

// FUNCTION: DK4HD 0x1401351f0
EItem CRequest::GetItem() const {
    return m_eItem.Get();
}

// FUNCTION: DK4HD 0x140135240
const char* CMenuPersonEquipOther::GetText(int nIndex) {
    if (0 <= nIndex && nIndex < 3) {
        CItem* pItem = m_pPerson->GetEquipItem(static_cast<EPersonEquip>(nIndex + 2));
        if (pItem) {
            return pItem->GetName();
        }
    }
    return "\x83L\x83\x83\x83\x93\x83Z\x83\x8b";
}

// FUNCTION: DK4HD 0x1401352d0
EItem CPlayerPerson::GetTreasureMapItem() const {
    return m_eTreasureMapItem.Get();
}

// FUNCTION: DK4HD 0x140135320
BOOL CPlayerPerson::IsTreasureMapFlag() const {
    return (m_PersonFlags.Get(3) > 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401353d0
static BOOL IsGameMuseumMode(const CDk4Game* pGame) {
    return pGame->m_bMuseumMode;
}

// FUNCTION: DK4HD 0x140135450
static BOOL IsEquipableItemKind(int nKind) {
    return (nKind == 2 || nKind == 3 || nKind == 4) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401354b0
static BOOL IsPlayerShipID(EShip eShip) {
    return (0 <= eShip && eShip < 0x64) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140135510
BOOL CShip::IsPlayerShip() const {
    return IsPlayerShipID(static_cast<EShip>(GetID()));
}

// FUNCTION: DK4HD 0x140135560
static BOOL IsTagManagerButtonEnabled(const CTagButtonManager* pMgr, int nIdx) {
    return IsTagButtonEnabled(pMgr->m_apButtons[nIdx]);
}

// FUNCTION: DK4HD 0x1401355b0
static BOOL IsUsableItemKind(int nKind) {
    return (nKind == 1 || nKind == 9) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140135610
static BOOL IsTagButtonEnabled(const CSurfaceSpriteTagButton* pBtn) {
    return pBtn->m_bEnabled;
}

// FUNCTION: DK4HD 0x140135630
template <>
EItem TByteEnum<EItem>::Get() const {
    return (EItem)m_byValue;
}

// FUNCTION: DK4HD 0x140135650
static BOOL UseItem_20() {
    CPlayerFleetData* pFleet = GetPlayerFleetDataLocal();
    if (pFleet->GetCurrentWeatherOrStatus() == 1) {
        pFleet->OnUseSpecialItem();
        EPerson ePerson = pFleet->FindPersonByCabin(0x0F);
        if (ePerson != INVALID_PERSON) {
            GetPerson(ePerson)->AddMentalExp(0x32, TRUE);
            ShowPersonMessageTable(GetPerson(ePerson), g_anMsgUseItem20);
            return TRUE;
        }
        EPerson ePerson2 = pFleet->FindPersonByCabin(0x11);
        if (ePerson2 != INVALID_PERSON) {
            GetPerson(ePerson2)->AddMentalExp(0x64, TRUE);
            ShowPersonMessageTable(GetPerson(ePerson2), g_anMsgUseItem20);
            return TRUE;
        }
        ShowHeroMessageTable(1, g_anMsgUseItem20);
        return TRUE;
    } else {
        ShowHeroMessageTable(1, g_anMsgCantUseItem);
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x1401357c0
static BOOL UseItem_22() {
    CPlayerFleetData* pFleet = GetPlayerFleetDataLocal();
    if (pFleet->GetCurrentWeatherOrStatus() == 2) {
        EPerson ePerson = pFleet->FindPersonByCabin(0x12);
        if (ePerson != INVALID_PERSON) {
            ShowPersonMessageTable(GetPerson(ePerson), g_anMsgUseItem22);
            pFleet->OnUseSpecialItem();
            GetWorldData()->SetWeather(0, -1);
            GetPerson(ePerson)->AddMentalExp(0x64, TRUE);
            return TRUE;
        } else {
            ShowHeroMessageTable(1, g_anMsgNoTarget);
            return FALSE;
        }
    } else {
        ShowHeroMessageTable(1, g_anMsgCantUseItem);
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x1401358e0
static BOOL UseItem_23() {
    CPlayerFleetData* pFleet = GetPlayerFleetDataLocal();
    if (pFleet->GetCurrentWeatherOrStatus() == 0x17) {
        EPerson ePerson = pFleet->FindPersonByCabin(0x0E);
        if (ePerson != INVALID_PERSON) {
            pFleet->OnUseSpecialItem();
            CurePersonCondition(5);
            GetPerson(ePerson)->AddMentalExp(0x64, TRUE);
            ShowPersonMessageTable(GetPerson(ePerson), g_anMsgUseItem21_23, GetItem((EItem)0x17)->GetName());
            return TRUE;
        } else {
            ShowHeroMessageTable(1, g_anMsgNoTarget);
            return FALSE;
        }
    } else {
        ShowHeroMessageTable(1, g_anMsgCantUseItem);
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x140135a20
static BOOL UseItem_21() {
    CPlayerFleetData* pFleet = GetPlayerFleetDataLocal();
    if (pFleet->GetCurrentWeatherOrStatus() == 0) {
        pFleet->OnUseSpecialItem();
        CurePersonCondition(5);
        EPerson ePerson = pFleet->FindPersonByCabin(0x0E);
        if (ePerson != INVALID_PERSON) {
            GetPerson(ePerson)->AddMentalExp(0x32, TRUE);
            ShowPersonMessageTable(GetPerson(ePerson), g_anMsgUseItem21_23, GetItem((EItem)0x15)->GetName());
            return TRUE;
        }
        EPerson ePerson2 = pFleet->FindPersonByCabin(0x0F);
        if (ePerson2 != INVALID_PERSON) {
            GetPerson(ePerson2)->AddMentalExp(0x64, TRUE);
            ShowPersonMessageTable(GetPerson(ePerson2), g_anMsgUseItem21_23, GetItem((EItem)0x15)->GetName());
            return TRUE;
        }
        ShowHeroMessageTable(1, g_anMsgUseItem21_23, GetItem((EItem)0x15)->GetName());
        return TRUE;
    } else {
        ShowHeroMessageTable(1, g_anMsgCantUseItem);
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x140135c40
BOOL CSelectItemButton::OnFocus(BOOL bFocus) {
    CSelectItemView* pParent = dynamic_cast<CSelectItemView*>(GetParent());
    if (bFocus) {
        if (pParent && m_pItem && !pParent->m_bMouseOver) {
            pParent->DrawItemInfo(m_pItem);
            DWORD rgb = 0;
            const char* pszText = pParent->GetBalloonText(m_pItem->GetID(), &rgb);
            if (pszText) {
                RECT rcTargetArea = ScaleRect(MakeRectWH(0x39, 0x9F, 0x6E6, 0x344), TRUE);
                MesBalloonShow(GetMesBalloon(), pszText, GetScreenRect(), 1, rgb, &rcTargetArea, -4);
            }
            pParent->m_pFocusBtn = this;
        }
    } else {
        if (pParent) {
            pParent->DrawItemInfo(NULL);
            pParent->m_pFocusBtn = NULL;
        }
        MesBalloonHide(GetMesBalloon());
    }
    return CButton::OnFocus(bFocus);
}

// FUNCTION: DK4HD 0x140136020
BOOL CSelectItemView::OnKey(const DWORD* pKey) {
    return CView::OnKey(pKey);
}

// FUNCTION: DK4HD 0x1401360e0
void CSelectItemButton::OnMouseOver(BOOL bOver) {
    CSelectItemView* pParent = dynamic_cast<CSelectItemView*>(GetParent());
    if (bOver) {
        if (pParent && m_pItem) {
            pParent->DrawItemInfo(m_pItem);
            DWORD rgb = 0;
            const char* pszText = pParent->GetBalloonText(m_pItem->GetID(), &rgb);
            if (pszText) {
                RECT rcTargetArea = ScaleRect(MakeRectWH(0x39, 0x9F, 0x6E6, 0x344), TRUE);
                MesBalloonShow(GetMesBalloon(), pszText, GetScreenRect(), 1, rgb, &rcTargetArea, -4);
            }
            pParent->m_bMouseOver = bOver;
        }
    } else {
        if (pParent) {
            pParent->DrawItemInfo(NULL);
            pParent->m_bMouseOver = bOver;
            if (pParent->m_pFocusBtn) {
                pParent->m_pFocusBtn->OnFocus(TRUE);
            }
        }
        MesBalloonHide(GetMesBalloon());
    }
    CButton::OnMouseOver(bOver);
}

// FUNCTION: DK4HD 0x140136540
static void ShowTreasureMap(const SPoint& rCenter, const POINT* pPos) {
    (void)pPos;
    COceanMapData* pMap = NULL;
    COceanMapData* pOwnMap = NULL;

    CScene* pScene = GetCurrentScene(GetDk4Game());
    if (!pScene->IsNotOcean()) {
        pMap = dynamic_cast<COceanMapData*>(pScene);
    }
    if (!pMap) {
        pOwnMap = new COceanMapData();
        pOwnMap->Load();
        pMap = pOwnMap;
    }

    SIZE sizeChipArea = { 0x40, 0x50 };
    CSurface* pMapSurf = new CSurface();
    pMapSurf->Create(reinterpret_cast<const CSize*>(&sizeChipArea));

    POINT posCenter = reinterpret_cast<const CCrustPos&>(rCenter);
    POINT posChipCenter = *(const SIZE*)&posCenter / 0x10;
    POINT pos = posChipCenter - (*(const SIZE*)&sizeChipArea / 2);

    DWORD dwLandColor = 0x006CA8B8;
    DWORD dwSeaColor = 0x004A8EA2;
    pMapSurf->FillRect(NULL, dwSeaColor);

    POINT posChip;
    for (int y = 0; y < sizeChipArea.cy; ++y) {
        for (int x = 0; x < sizeChipArea.cx; ++x) {
            posChip = pos + *(const POINT*)&MakeSize(x, y);
            if (pMap->IsLandChip(posChip)) {
                RECT rcDes = MakeRectWH(x, y, 1, 1);
                pMapSurf->FillRect(&rcDes, dwLandColor);
            }
        }
    }

    CSurfaceSprite* pFrame = new CSurfaceSprite();
    pFrame->Create(reinterpret_cast<const CSize*>(&SIZE_ITEM_WINDOW_CONST));
    DrawInfoBoxFrame(pFrame);

    POINT sizeMap = { 0x200, 0x1E0 };
    POINT posMap = { 0x46, 0x58 };
    RECT rcMap = MakeRectSize(posMap, sizeMap);
    pFrame->CopyFrom(pMapSurf, &rcMap, NULL);
    pMapSurf->Release();
    delete pMapSurf;

    CSurfaceTextArea cWriter(pFrame);
    POINT sizeFont = { 0x0A, 0x14 };
    cWriter.SetTextColor(0xFF0000FF);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&sizeFont));
    cWriter.SetPos((*(const SIZE*)&(sizeMap - sizeFont) / 2) + posMap);
    cWriter.DrawText("\x81~", FALSE, NULL);

    POINT posFrame = { 0x140, 0x0E2 };
    RECT rcFrame = MakeRectSize(posFrame, *(const POINT*)&SIZE_ITEM_WINDOW_CONST);
    pFrame->Attach(ScaleRect(rcFrame, TRUE), 0x191, NULL);

    WaitTrigger();

    pFrame->Detach();
    pFrame->Release();
    delete pFrame;

    if (pOwnMap) {
        pOwnMap->Release();
        delete pOwnMap;
    }
}

// FUNCTION: DK4HD 0x140136f60
uint32_t CBitFlags32::BitMask(int nBit) {
    return 1 << nBit;
}

// FUNCTION: DK4HD 0x140136fb0
template <>
ERequestKind TByteEnum<ERequestKind>::Get() const {
    return (ERequestKind)m_byValue;
}

// FUNCTION: DK4HD 0x140136fd0
void CSelectItemView::ResetButtons() {
    for (int i = 0; i < 0x41; ++i) {
        m_apItemBtn[i]->SetItem(INVALID_ITEM);
        m_apItemBtn[i]->Close();
    }
}

// FUNCTION: DK4HD 0x140137090
EItem SelectItem(const EItem* peItem, int nItemNum, int* pnTag, int nMode,
                 int nPriority, BOOL bRemoveButton) {
    CSelectItemView cView;
    return cView.Select(peItem, nItemNum, pnTag, nMode, nPriority, bRemoveButton);
}

// FUNCTION: DK4HD 0x1401371b0
EItem CSelectItemView::Select(const EItem* peItem, int nItemNum, int* pnTag, int nMode,
                              int nPriority, BOOL bRemoveButton) {
    m_nMode = nMode;
    if (Create(peItem, nItemNum, nPriority, bRemoveButton)) {
        if (0 <= *pnTag && *pnTag < NUM_SELECTITEMTAG && m_anItemCount[*pnTag] > 0) {
            m_pTagMgr->SetActiveTag(*pnTag);
            ResetButtons();
            SetupTagButtons();
        }
        Open();
        Modal(-1);
        Close();
    }

    EItem eResult = INVALID_ITEM;
    int nModalRes = (int)GetModalResult();
    if (2 <= nModalRes && nModalRes < 0x43) {
        eResult = m_aeItems[GetTagManagerActiveTag(m_pTagMgr)][nModalRes - 2];
    }
    *pnTag = GetTagManagerActiveTag(m_pTagMgr);
    Release();
    return eResult;
}

// FUNCTION: DK4HD 0x140137410
void CSelectItemButton::SetItem(EItem eItem) {
    if (0 <= eItem && eItem < NUM_ITEM) {
        m_pItem = GetItem(eItem);
        CSurface* pSurf = m_pItem->CreateSurface32();
        CopyFrom(pSurf, NULL, NULL);
        if (pSurf) {
            pSurf->Release();
            delete pSurf;
            pSurf = NULL;
        }
        Invalidate();
        CFlatSprite::SetVisible(TRUE);
    } else {
        m_pItem = NULL;
        CFlatSprite::SetVisible(FALSE);
    }
}

// FUNCTION: DK4HD 0x140137600
void CSelectItemView::SetupItemTable(const EItem* peItem, int nItemNum) {
    for (int i = 0; i < nItemNum; ++i) {
        CItem* pItem = GetItem(peItem[i]);
        switch (pItem->GetKind()) {
        case 2:
            if (m_anItemCount[0] < 0x41) {
                m_aeItems[0][m_anItemCount[0]] = peItem[i];
                ++m_anItemCount[0];
            }
            break;
        case 3:
            if (m_anItemCount[1] < 0x41) {
                m_aeItems[1][m_anItemCount[1]] = peItem[i];
                ++m_anItemCount[1];
            }
            break;
        case 4:
            if (m_anItemCount[2] < 0x41) {
                m_aeItems[2][m_anItemCount[2]] = peItem[i];
                ++m_anItemCount[2];
            }
            break;
        case 1:
        case 5:
            if (m_anItemCount[3] < 0x41) {
                m_aeItems[3][m_anItemCount[3]] = peItem[i];
                ++m_anItemCount[3];
            }
            break;
        case 0:
        case 7:
            if (m_anItemCount[4] < 0x41) {
                m_aeItems[4][m_anItemCount[4]] = peItem[i];
                ++m_anItemCount[4];
            }
            break;
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            if (m_anItemCount[5] < 0x41) {
                m_aeItems[5][m_anItemCount[5]] = peItem[i];
                ++m_anItemCount[5];
            }
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140137af0
void CSelectItemView::SetupTagButtons() {
    int nTag = GetTagManagerActiveTag(m_pTagMgr);
    if (m_anItemCount[nTag] >= 0x41) {
        m_anItemCount[nTag] = 0x40;
    }
    for (int i = 0; i < m_anItemCount[nTag]; ++i) {
        m_apItemBtn[i]->SetItem(m_aeItems[nTag][i]);
        m_apItemBtn[i]->Open();
    }
}

// FUNCTION: DK4HD 0x140137c50
static void SetTagManagerButtonEnabled(CTagButtonManager* pMgr, int nIdx,
                                       BOOL bEnable, const SIZE* pFontSize) {
    pMgr->m_apButtons[nIdx]->SetEnabled(bEnable, pFontSize);
}

namespace {
// Reconstructed name for the zero-extended byte load in the item information view.
// FUNCTION: DK4HD 0x140137cc0
uint32_t ReadItemInfoByte(const uint8_t* value) {
    return *value;
}
}

// FUNCTION: DK4HD 0x140137ce0
static BOOL CurePersonCondition(int nCond) {
    BOOL bResult = FALSE;
    CPlayerFleetData* pFleet = GetPlayerFleetDataLocal();
    EPerson aePerson[0xEB];
    int nCount = pFleet->GetMemberList(0x1F, aePerson);
    for (int i = 0; i < nCount; ++i) {
        CPerson* pPerson = GetPerson(aePerson[i]);
        if (pPerson->GetCondition() == nCond) {
            pPerson->SetCondition(static_cast<ECondition>(0));
            bResult = TRUE;
        }
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140137e30
static BOOL UseItem(EItem eItem, const POINT* pPos) {
    CItem* pItem = GetItem(eItem);
    if (IsUsableItemKind(pItem->GetKind()) || pItem->GetID() == 0xBF) {
        if (pItem->GetKind() == 9) {
            ESeaArea eSea = pItem->GetSeaArea();
            if (0 <= eSea && eSea < 7) {
                EItem eProof = static_cast<EItem>(reinterpret_cast<CPlayerPerson*>(GetWorldSub())->GetDiscoverItem(eSea));
                CItem* pProof = GetItem(eProof);
                ShowTreasureMap(pProof->GetPos(), pPos);
            }
        } else if (pItem->GetID() == 0xBF) {
            EItem eTreasure = GetWorldSub()->GetTreasureMapItem();
            if (0 <= eTreasure && eTreasure < NUM_ITEM) {
                CItem* pTreasure = GetItem(eTreasure);
                ShowTreasureMap(pTreasure->GetPos(), pPos);
            }
        } else {
            switch (eItem) {
            case 0x15:
                UseItem_21();
                break;
            case 0x17:
                UseItem_23();
                break;
            case 0x16:
                UseItem_22();
                break;
            case 0x14:
                UseItem_20();
                break;
            }
        }
    } else {
        ShowHeroMessageTable(1, g_anMsgCantUseItem);
    }
    return FALSE;
}
