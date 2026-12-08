#include "Base/UiLayout.h"

// GLOBAL: DK4HD 0x14429cab8
static const RECT s_layoutScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE);
// This translation unit contains two of the original object files.
namespace SecondaryUiLayout {
static const POINT baseInset = { 8, 8 };
static const POINT inset = ScalePoint(baseInset, TRUE);
static const int rowHeight = static_cast<int>(68.0f * (1.0f * g_Config.m_nScreenHeight / 1080.0f));
}

#include "MpPlaza.h"
#include "Base/Config.h"
#include "MenuBase.h"
#include "ScreenEffect.h"
#include "ViewManager.h"

#pragma warning(push)
#pragma warning(disable: 4250)
#pragma warning(disable: 4238)

#define AS_PT(expr) (*reinterpret_cast<const POINT*>(&(expr)))

enum EPerson {
    PERSON_MIN     = 0,
    NUM_PERSON     = 0xEB,
    INVALID_PERSON = 0xEC,
};

enum EForcePolicy {
    FORCEPOLICY_EXPAND = 0,
    FORCEPOLICY_NORMAL = 1,
    FORCEPOLICY_WAR = 2,
};

enum EForceRelation {
    FORCERELATION_NORMAL = 0,
    FORCERELATION_ALLIANCE = 1,
    FORCERELATION_WAR = 2,
};

enum EItemOwnerType {
    ITEMOWNER_PLAYER = 0,
};

enum ESkill {
    SKILL_MIN = 0,
};

enum EPost {
    POST_MIN = 0,
};

enum ESex {
    SEX_MALE = 0,
};

enum ECondition {
    CONDITION_HEALTHY = 0,
};

enum EInfoLevel {
    INFO_LEVEL_NONE = 0,
};

enum EPersonKind {
    PERSON_KIND_0 = 0,
};

enum ERequestPerson {
    REQUESTPERSON_MIN = 0,
};

enum ERequestKind {
    REQUEST_KIND_LETTER = 0,
};

struct SBarmaid {
    uint8_t m_byPerson;
    uint8_t m_byTown;
    uint8_t m_byItem;

    EPerson GetPersonID() const; // 0x140151780
};

extern int ScaleInt(int nVal, BOOL bScale);                    // 0x140035190
extern SIZE MakeSize(int cx, int cy);                          // 0x1400360c0
extern RECT MakeRectWH(int x, int y, int w, int h);            // 0x140036210
extern const SBarmaid* FindBarmaidByTown(int nTown);           // 0x140039d20

struct SDwordFlag {
    uint32_t m_dwFlags;

    static uint32_t BitMask(int nBit); // 0x14016b170
    int Get(int nBit) const;           // 0x140169420
    void Set(int nBit, int bFlag);     // 0x14016bc70
};

struct SByteVal8 {
    uint8_t m_byVal;
    int GetB() const;     // 0x14016bfc0
    int GetC() const;     // 0x14016bfe0
};

struct SWordVal16 {
    uint16_t m_wVal;
    uint16_t GetRaw() const; // 0x14016ccd0
    int GetInt() const;      // 0x14016ccf0
};

struct SShipLoad {
    uint8_t m_abyUnk00[8];

    int GetTradingItem() const; // 0x1400f5010 (Fleet.cpp)
    int GetRank()  const;       // 0x1400f4f80 (Fleet.cpp)
};
static_assert(sizeof(SShipLoad) == 8, "SShipLoad size");

struct SDistributeData {
    ETradingItem m_eItem; // +0x00
    int m_nRank;          // +0x04
    int m_nCount;         // +0x08
};
static_assert(sizeof(SDistributeData) == 0x0C, "SDistributeData size");

struct STradingItemCount {
    ETradingItem m_eItem; // +0x00
    int m_nCount;         // +0x04
};
static_assert(sizeof(STradingItemCount) == 8, "STradingItemCount size");

struct SExtraSpeaker;

struct SRequestPerson {
    uint8_t m_pad00[0x11]; // +0x00..+0x10
    SByteVal8 m_byFemale;  // +0x11

    int IsFemale() const;  // 0x140169630
};

struct SItemOwner {
    SItemOwner(EItemOwnerType eType); // 0x140127080
    virtual ~SItemOwner();            // 0x1401271b0

    int m_eType;
    int m_nID;
};

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};

class CSound {
public:
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos); // 0x140241d80
};

class CDk4Game;

class CDk4Game {
public:
    int GetCurrentFacility() const; // 0x1400a7e40
};

class CEventData {
public:
    BOOL GetEventFlag(int nFlag) const; // 0x14009bbd0 (DeckPersonnel.cpp)
};

class CEventSeeker {
public:
    void SetEventFlag(int nFlagId, BOOL bOn); // 0x1400e7b70
};

class CWorldData {
public:
    void GetMonthDayTick(int* pnMonth, int* pnDay, int* pnTick) const; // 0x1402aba20
};

class CTradingItemElement {
public:
    int GetBoomItem() const; // 0x140141790 (ListView.cpp)
};

class CTradingItem : public CSaveObject {
public:
    int GetBasePrice() const;                   // 0x140126760 (Gun.cpp)
    int GetID() const;                          // 0x1402903c0
    CSurface* CreateSmallIconSurface() const;   // 0x140290c80
    ETradingItemKind GetKind() const;           // 0x1400f5050 (Fleet.cpp)
};

class CItem : public CSaveObject {
public:
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip); // 0x1401272d0
};

class CPlayerPerson {
public:
    BOOL IsTreasureMapFlag() const;     // 0x140135320
    void SetTreasureMapFlag(int bFlag); // 0x140153f90
    int HasAdmanFlag() const;           // 0x14016a260
    void SetAdmanFlag(BOOL bOn);        // 0x14016b860

    uint8_t    m_pad00[0x78];   // +0x00..+0x77
    SDwordFlag m_PersonFlags;   // +0x78
};

class CPerson : public CSaveObject {
public:
    EPerson GetID() const;                                  // 0x1401c9010
    int GetSkill(ESkill eSkill) const;                      // 0x1401c9fd0
    ECondition GetCondition() const;                        // 0x1401c9890
    void SetCondition(ECondition eCondition);               // 0x1401cb9d0
    void AddHP(int nDelta);                                 // 0x1401c8230
    void AddPhysicalExp(uint32_t dwPhysicalExp, BOOL bShowEffect);    // 0x1401c8470
    BOOL CanCommandSubFleet() const;                        // 0x1401c8640
    EInfoLevel GetInfoLevel() const;                        // 0x1401c9a10
    ESex GetSex() const;                                    // 0x1401c9f10
};

class CForce : public CSaveObject {
public:
    EForce GetID() const;                               // 0x14010a610
    ETown GetHomeTownID() const;                        // 0x140109f00
    uint32_t GetMoney() const;                          // 0x14010a5a0
    int GetSeaPower(ESeaArea eSeaArea) const;           // 0x14010a6b0
    void AddMoney(int nDelta);                          // 0x1401064d0
    EForcePolicy GetPolicy() const;                     // 0x140109da0
    EForce GetPolicyTarget() const;                     // 0x140109d50
    EForceRelation GetRelation(EForce eForce) const;    // 0x14010a440
    int GetAttitude(EForce eForce) const;               // 0x14010a120
    void SubMoney(uint32_t ulAmount);                   // 0x1400aa8d0
};

class CForceElement {
public:
    int GetSeaAreaForces(EForce* aeOut, ESeaArea eSeaArea) const; // 0x14010b0d0
};

class CRequest : public CSaveObject {
public:
    ERequestKind GetKind() const;  // 0x140135170
    ETown GetTownID() const;       // 0x1401520c0
    int GetSubID() const;          // 0x140151c40
    ETown GetOriginTownID() const; // 0x1401591f0
};

class CFleet {
public:
    int GetCrew();                                      // 0x1400f0fd0 (Fleet.cpp)
    int GetLoadList(void* pasShipLoad);                 // 0x1400f2450 (Fleet.cpp)
};

class CPlayerFleetData {
public:
    CPerson* GetPostPersonPtr(EPost ePost); // 0x1401de860
    EPerson GetPostPerson(EPost ePost);     // 0x1401de9d0
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

class CTownScene {
public:
    void PassDays(int nDays); // 0x14026b900
    int CheckHostile();       // 0x14026eeb0
};

class CMesBalloon;

extern CDk4Game g_Dk4Game;                   // 0x1442988f0
extern CSound g_Sound;                       // 0x14429f990
extern CEvent g_Event;                       // 0x144297880
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0
extern CDisplayManager g_DisplayManager;     // 0x1442967d0

extern void fn_1400edc80(void* a1, int a2, int a3, int a4, int a5, int a6);
extern int  fn_1400f0ed0(void* a1);
extern int  fn_1400f31e0(void* a1);
extern int  fn_1400f35c0(void* a1);
extern int  fn_1400f5480(void* a1);

extern int GetCharacterCharaID(const CCharacter* pChara);      // 0x14009bc90
extern POINT ScalePoint(POINT pt, BOOL bScale);                // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                   // 0x14002f050
extern RECT MakeRectLTRB(int l, int t, int r, int b);          // 0x1400307c0
extern RECT MakeRectSize(const POINT& pos, const POINT& size); // 0x1400308a0
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);           // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern CBalloon* GetBalloon();                                 // 0x14002f9a0
extern CMesBalloon* GetMesBalloon();                           // 0x1400847e0
extern CPerson* GetPerson(int nPersonId);                      // 0x14002fdc0
extern CPerson* GetPlayerPersonLocal();                        // 0x14009bde0
extern int GetPlayerPersonIDLocal();                           // 0x14009be20
extern CItem* GetItem(int nItemId);                            // 0x14006fe40
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
extern int MaxInt(int a, int b);                               // 0x14008d870
extern int DeckMinInt(int a, int b);                           // 0x140094060
extern uint32_t MinUInt(uint32_t a, uint32_t b);               // 0x140106070
extern CForce* GetForce(int eForce);                           // 0x14008c7a0
extern CForce* GetPlayerForce();                               // 0x14008c850
extern int GetPlayerForceIdHelper();                           // 0x1400c6090
extern CTown* GetTownByID(int eTown);                          // 0x1400a8330
extern CTown* GetCurrentTown();                                // 0x14026dc80
extern ETown GetCurrentTownID();                               // 0x14026dce0
extern BOOL DivideCrew(int nExtraCrew, int nPriority);         // 0x1400b9470
extern CAdman* GetAdman();                           // 0x1400bba20
extern CCulture* GetCulture(int nCultureId);                   // 0x1400bbaf0
extern CRequest* GetRequest(int nReqId);                       // 0x1400bc3c0
extern CTradingItem* GetTradingItem(int nId);                  // 0x1400bc510
extern int GetCrtRandMod(int nMod);                            // 0x140140ab0
extern int GetItemsByOwner(int* aeOut, int eOwnerType, int nOwnerId); // 0x140141bb0
extern BOOL HasBoomItemInPlayerFleet();                        // 0x140141e00
extern int ShowStringMenu(const char** ppszItems, int nCount, const SMenuOption* pOption); // 0x140144340
extern void ShowNarrationMessageId(int nMsgId, ...);           // 0x1401472a0
extern void ShowPersonMessage(CPerson* pPerson, const char* pszFmt, ...);           // 0x140147620
extern void ShowPersonMessageTable(CPerson* pPerson, const int* panMsgTable, ...);  // 0x1401476c0
extern void ShowPersonMessageId(CPerson* pPerson, int nMsgId, ...);                 // 0x140147810
extern void ShowExtraMessageId(const SExtraSpeaker* pSpeaker, int nMsgId, ...);     // 0x1401478b0
extern void ShowPostMessageTable(int nPost, const int* panMsgTable, ...);           // 0x140147a10
extern BOOL ShowYesNoPersonId(CPerson* pPerson, int nMsgId, ...);                   // 0x1401487a0
extern BOOL ShowYesNoPostTable(int nPost, const int* panMsgTable, ...);             // 0x1401489b0
extern int GetCabinTitleMsgId(int nIdx);                       // 0x1401c8ae0
extern EPersonKind GetPersonKindByID(EPerson ePerson);         // 0x1401c9660
extern void DistributeFleetLoad(SShipLoad* pasOutLoad, int* pnOutCount);            // 0x1401e7390
extern const SRequestPerson* GetRequestPerson(ERequestPerson ePerson);              // 0x1401f34b0
extern char* LongToString(int32_t nValue);                     // 0x140246370
extern void DrawTownStatusBar(CSurfaceSprite* pSprite, ETown eTown, int nOffsetY, int nPriority, BOOL bAttach); // 0x140269180
extern void DrawTownInformation(CSurface* pSurface, ETown eTown, BOOL bDrawBaseMarkers, BOOL bDrawFleet);       // 0x140269870
extern const char* GetTradingItemKindName(ETradingItemKind eKind); // 0x140290650
extern CFleetElement* GetFleetElement();                       // 0x1402a7c30
extern CForceElement* GetForceElement();                       // 0x1402a7c90
extern CTradingItemElement* GetTradingItemElement();           // 0x1402a8c90
extern CWorldData* GetWorldData();                             // 0x1402a8d50

// Static data tables
static const POINT c_ptZero = { 0, 0 };            // 0x140569768
static const SIZE c_sizeTownInfo = { 708, 936 };   // 0x140569770
static const POINT c_ptZero2 = { 0, 0 };           // 0x14056b2b8

static const int c_anDistributeConfirmMsg[9] = {   // 0x14055f068
    733, 734, 735, -1, 736, 737, 738, 739, 740
};
static const int c_anDistributeSpeechMsg[9] = {    // 0x14055f090
    741, 742, 743, 744, 745, 746, 747, 748, 749
};
static const int c_anAppealConfirmMsg[9] = {       // 0x14055f0b8
    818, -1, 819, 820, 821, 822, 823, -1, 824
};
static const int c_anAppealSpeechMsg[9] = {        // 0x14055f0e0
    825, 826, 827, 828, 829, 830, 831, -1, 832
};
static const int c_anDuelChampionMsg[9] = {        // 0x14055f108
    846, 847, 848, 849, 850, 851, 852, 853, 854
};
static const char* const c_apszJanken[3] = {       // 0x14056b120
    "\x82\xae\x81[",
    "\x82\xbf\x82\xe5\x82\xab",
    "\x82\xcf\x81[",
};

static const RECT s_rcFullScreen = ScaleRect(RECT{ 0, 0, 1920, 1080 }, TRUE); // 0x14429cae0

// Forward declarations of internal static helpers
static ETownShare& operator++(ETownShare& e);                                         // 0x140163f90
static EForce& operator++(EForce& e);                                                 // 0x14016a090
static ETown& operator++(ETown& e);                                                   // 0x14016a0c0
static ETradingItemKind& operator++(ETradingItemKind& e);                             // 0x14016a0f0
static BOOL CanAppeal();                                                              // 0x1401665f0
static BOOL CanDistribute();                                                          // 0x140166820
static void RunDuelBattle(CCharacter* pChara1, CPerson* pPerson1, CCharacter* pChara2, CPerson* pPerson2); // 0x140166c80
static void PlayJanken(int nPersonId);                                                // 0x140168320
static void TalkAdmanRumor(int nPersonId);                                            // 0x1401687e0
static CPerson* SelectDuelFighter();                                                  // 0x1401689a0
static ETradingItem GetAppealItem();                                                  // 0x140168ac0
static void TalkForceRumor(int nPersonId);                                            // 0x140168c20
static int JudgeJanken(int nPlayerHand, int nNpcHand);                                // 0x140169130
static const char* GetJankenName(int nHand);                                          // 0x140169220
static EForce FindHostileForce(const EForce* aeForce, int nCount);                    // 0x140169240
static CFleet* GetPlayerFleet();                                                      // 0x1401693a0
static CPlayerFleetData* GetPlayerCrew();                                             // 0x1401693e0
static int GetCultureStyle();                                                         // 0x140169470
static int GetNpcSpeechGroup(int nPersonId);                                          // 0x140169560
int Culture_GetItemPrice(CCulture* pCulture, ETradingItem eItem);                     // 0x1401695e0
static POINT GetShopBasePos(int nShopIdx);                                            // 0x140169680
static ETradingItem CalcShopTradingItem(int nShopIdx, int nDevelop);                  // 0x140169750
static int Culture_GetItemPriceRaw(CCulture* pCulture, ETradingItem eItem);           // 0x140169f70
static EForce FindWarForce(const EForce* aeForce, int nCount);                        // 0x140169fc0
static BOOL CheckAdmanPresent();                                                      // 0x14016a1a0
static int SelectJankenHand();                                                        // 0x14016b7a0
static int GroupDistributeLoads(SDistributeData* pOut, const SShipLoad* pLoads, int nCount); // 0x14016b8c0
static int GroupTradingItemCounts(STradingItemCount* pOut, const SShipLoad* pLoads, int nCount); // 0x14016baf0
void Culture_SetItemPrice(CCulture* pCulture, ETradingItem eItem, int nPrice);        // 0x14016bd10
static void Culture_SetItemPriceRaw(CCulture* pCulture, ETradingItem eItem, int nPrice); // 0x14016bf60
static void TalkInfoNpc(int nPersonId);                                               // 0x14016c610
static void TalkSailorNpc(int nPersonId);                                             // 0x14016c6d0
static void TalkFemaleNpc(int nPersonId);                                             // 0x14016cc20
static int AnimeSprite_GetFrameInterval(const CAnimeSprite* pSprite);                 // 0x140170b80
static int GetNpcPersonId(int nCharaId);                                              // 0x140170f60
static CFleet* GetPlayerFleet2();                                                     // 0x1401710e0

// ============================================================================
// COMDAT byte/word accessors & bitmask helpers
// ============================================================================

// FUNCTION: DK4HD 0x140164340
uint8_t fn_140164340(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x1401687b0
uint8_t fn_1401687b0(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14016b6b0
uint8_t fn_14016b6b0(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14016b6d0
uint8_t fn_14016b6d0(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14016bfc0
inline int SByteVal8::GetB() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14016bfe0
inline int SByteVal8::GetC() const {
    return m_byVal;
}

// FUNCTION: DK4HD 0x14016cc90
uint8_t fn_14016cc90(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14016ccb0
uint8_t fn_14016ccb0(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14016ccd0
uint16_t SWordVal16::GetRaw() const {
    return m_wVal;
}

// FUNCTION: DK4HD 0x14016ccf0
int SWordVal16::GetInt() const {
    return m_wVal;
}

// FUNCTION: DK4HD 0x14016cd10
uint8_t fn_14016cd10(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14016cd30
uint8_t fn_14016cd30(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x140172500
uint8_t fn_140172500(const uint8_t* p) {
    return *p;
}

// FUNCTION: DK4HD 0x14016b170
inline uint32_t SDwordFlag::BitMask(int nBit) {
    return (uint32_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x140169420
inline int SDwordFlag::Get(int nBit) const {
    return m_dwFlags & BitMask(nBit);
}

// FUNCTION: DK4HD 0x14016bc70
inline void SDwordFlag::Set(int nBit, int bFlag) {
    if (bFlag) {
        m_dwFlags |= BitMask(nBit);
    } else {
        m_dwFlags &= ~BitMask(nBit);
    }
}

// FUNCTION: DK4HD 0x14016a260
int CPlayerPerson::HasAdmanFlag() const {
    return (m_PersonFlags.Get(2) > 0) ? 1 : 0;
}

// FUNCTION: DK4HD 0x14016b860
void CPlayerPerson::SetAdmanFlag(BOOL bOn) {
    m_PersonFlags.Set(2, bOn);
}

// FUNCTION: DK4HD 0x140169350
int FixTownShare::GetShare() const {
    return reinterpret_cast<const SByteVal8*>(&share)->GetC();
}

// FUNCTION: DK4HD 0x140169630
int SRequestPerson::IsFemale() const {
    return m_byFemale.GetB();
}

// FUNCTION: DK4HD 0x140169f70
static int Culture_GetItemPriceRaw(CCulture* pCulture, ETradingItem eItem) {
    return reinterpret_cast<const SWordVal16*>(&pCulture->m_awPrice[eItem])->GetInt();
}

// FUNCTION: DK4HD 0x1401695e0
int Culture_GetItemPrice(CCulture* pCulture, ETradingItem eItem) {
    return Culture_GetItemPriceRaw(pCulture, eItem);
}

// FUNCTION: DK4HD 0x14016bf60
static void Culture_SetItemPriceRaw(CCulture* pCulture, ETradingItem eItem, int nPrice) {
    pCulture->m_awPrice[eItem] = reinterpret_cast<const SWordVal16*>(&nPrice)->GetRaw();
}

// FUNCTION: DK4HD 0x14016bd10
void Culture_SetItemPrice(CCulture* pCulture, ETradingItem eItem, int nPrice) {
    Culture_SetItemPriceRaw(pCulture, eItem, nPrice);
}

// FUNCTION: DK4HD 0x14016a300
int CCharacter::GetFlip() const {
    return m_nFlip;
}

// FUNCTION: DK4HD 0x140170b80
static int AnimeSprite_GetFrameInterval(const CAnimeSprite* pSprite) {
    return pSprite->m_nFrameInterval;
}

// FUNCTION: DK4HD 0x140163f90
static ETownShare& operator++(ETownShare& e) {
    e = (ETownShare)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14016a090
static EForce& operator++(EForce& e) {
    e = (EForce)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14016a0c0
static ETown& operator++(ETown& e) {
    e = (ETown)(e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14016a0f0
static ETradingItemKind& operator++(ETradingItemKind& e) {
    e = (ETradingItemKind)(e + 1);
    return e;
}

// ============================================================================
// Part 1: CDummyTopView, CPlazaButton, CShopButton, CPlazaView & helpers
// ============================================================================

// FUNCTION: DK4HD 0x14016a2e0
BOOL CDummyTopView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x140163430
CPlazaButton::CPlazaButton(const char* pszName) {
    lstrcpyA(m_szName, pszName);
}

// FUNCTION: DK4HD 0x140163b70
CPlazaButton::~CPlazaButton() {
}

// FUNCTION: DK4HD 0x14016a8a0
void CPlazaButton::OnMouseOver(BOOL bOver) {
    CSurfaceSpritePushButton::OnMouseOver(bOver);
    if (bOver) {
        reinterpret_cast<CMesBalloon*>(GetMesBalloon())->Show(m_szName, GetScreenRect(), 1, 0, NULL, -4);
    } else {
        reinterpret_cast<CMesBalloon*>(GetMesBalloon())->Hide();
    }
}

// FUNCTION: DK4HD 0x140163880
CShopButton::CShopButton() {
    m_eTradingItem = INVALID_TRADINGITEM;
}

// FUNCTION: DK4HD 0x140163de0
CShopButton::~CShopButton() {
}

// FUNCTION: DK4HD 0x140167e00
BOOL CShopButton::Create(int nCultureStyle, ETradingItem eItem, const RECT& rc, int nPriority, intptr_t nId, CView* pParent) {
    if (eItem != INVALID_TRADINGITEM) {
        CRectView::Create(rc, nId, pParent);
        LoadFromFile("Plaza.dk4", nCultureStyle + 14, 0, 0);
        RECT rcSprite = rc;
        Attach(rcSprite, nPriority, NULL);
        SetVisible(FALSE);
        SetTradingItem(eItem);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140168070
void CShopButton::Release() {
    CSurface::Release();
    Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x14016a800
void CShopButton::OnClose() {
    SetVisible(FALSE);
}

// FUNCTION: DK4HD 0x14016aa00
void CShopButton::OnMouseOver(BOOL bOver) {
    CButton::OnMouseOver(bOver);
    if (bOver) {
        char* pszText = g_RingStringBuffer.Format(
            "%s\x93X",
            GetTradingItemKindName(GetTradingItem(m_eTradingItem)->GetKind()));
        GetBalloon()->Show(pszText, GetScreenPos(), 0, 0, -4, NULL);
    } else {
        GetBalloon()->Hide();
    }
}

// FUNCTION: DK4HD 0x14016ab70
void CShopButton::OnOpen() {
    SetVisible(TRUE);
}

// FUNCTION: DK4HD 0x14016bd60
void CShopButton::SetTradingItem(ETradingItem eItem) {
    m_eTradingItem = eItem;
    if (m_eTradingItem != INVALID_TRADINGITEM) {
        CTradingItem* pItem = GetTradingItem(m_eTradingItem);
        CSurface* pIcon = pItem->CreateSmallIconSurface();
        RECT rc = MakeRectWH(96, 32, 48, 48);
        CopyFrom(pIcon, &rc, NULL);
        if (pIcon) {
            pIcon->Release();
            delete pIcon;
            pIcon = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x140168b40
int CShopButton::GetCultureMessageId(CTown* pTown) {
    int nBase = (pTown->GetPlayerShare() == 0) ? 0x311 : 0x2FC;
    return nBase + pTown->GetCultureID();
}

// FUNCTION: DK4HD 0x140169e80
int CShopButton::GetTownStateMessageId(CTown* pTown) {
    switch (pTown->GetState()) {
    case TOWNSTATE_WAR:
        return 0x2F6;
    case TOWNSTATE_PLAGUE:
        return 0x2F7;
    case TOWNSTATE_FAMINE:
        return 0x2F8;
    case TOWNSTATE_BOOM:
        return 0x2F9;
    case TOWNSTATE_BUST:
        return 0x2FA;
    case TOWNSTATE_NORMAL:
        return 0x2DC;
    default:
        return 0x2FB;
    }
}

// FUNCTION: DK4HD 0x14016c000
void CShopButton::TalkFashion(CTradingItem* pItem) {
    CPerson* pPerson = reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
    int nProgress = GetCurrentTown()->GetFashionProgress((ETradingItem)pItem->GetID());
    if (nProgress >= 75) {
        if (GetCrtRandMod(2) == 0) {
            ShowPersonMessageId(pPerson, (nProgress >= 135) ? 0x328 : 0x32A);
        } else {
            ShowPersonMessageId(pPerson, (nProgress >= 135) ? 0x2D8 : 0x329, pItem->GetName());
        }
    } else if (nProgress >= 25) {
        ShowPersonMessageId(pPerson, (GetCrtRandMod(2) == 0) ? 0x2D7 : 0x2D9, pItem->GetName());
    } else {
        if (GetCrtRandMod(2) == 0) {
            ShowPersonMessageId(pPerson, 0x326, GetTradingItemKindName(pItem->GetKind()));
        } else {
            ShowPersonMessageId(pPerson, 0x327, pItem->GetName());
        }
    }
}

// FUNCTION: DK4HD 0x14016c200
void CShopButton::Talk() {
    if (m_eTradingItem == INVALID_TRADINGITEM) {
        return;
    }
    CTradingItem* pItem = GetTradingItem(m_eTradingItem);
    CTown* pTown = GetCurrentTown();
    STownFashion* pFashion0 = pTown->GetFashion((ETownFashion)0);
    STownFashion* pFashion1 = pTown->GetFashion((ETownFashion)1);
    ETradingItemKind eKind = pItem->GetKind();

    if (pFashion1->IsValid() && GetTradingItem(pFashion1->GetGoods())->GetKind() == eKind) {
        TalkFashion(pItem);
        return;
    }
    if (pFashion0->IsValid() && GetTradingItem(pFashion0->GetGoods())->GetKind() == eKind) {
        TalkFashion(pItem);
        return;
    }

    CPerson* pPerson = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
    if (GetCrtRandMod(10000) == 0) {
        int aeItemTable[231];
        int nCount = GetItemsByOwner(aeItemTable, 4, GetCurrentTownID());
        if (nCount > 0) {
            int nItemId = aeItemTable[GetCrtRandMod(nCount)];
            CItem* pGift = GetItem(nItemId);
            pGift->ChangeOwner((EItemOwnerType)0, 6, 0);
            ShowPersonMessage(
                pPerson,
                "\x82\xa0\x82\xf1\x82\xbd\x82\xaa\x92\x9a\x93x\x81""A%s\x96\x9c\x90l\x96\xda\x82\xcc\x82\xa8\x8bq\x82\xb3\x82\xf1\x82\xbe\x82\xe6\x81""B\n"
                "\x8bL\x94O\x82\xc6\x82\xb5\x82\xc4%s\x82\xf0\x82\xa0\x82\xb0\x82\xe9\x82\xe6\x81""B\n"
                "\x82\xdc\x82\xbd\x81""A\x97\x88\x82\xc4\x82\xa8\x82\xad\x82\xea\x82\xe6\x81""B",
                LongToString(GetCrtRandMod(10) + 1),
                pGift->GetName());
            ShowNarrationMessageId(0x16E, pGift->GetName());
            return;
        }
    }

    switch (GetCrtRandMod(4)) {
    case 0:
        ShowPersonMessageId(pPerson, 0x2DA);
        break;
    case 1:
        ShowPersonMessageId(pPerson, 0x2DB);
        break;
    case 2:
        ShowPersonMessageId(pPerson, GetTownStateMessageId(pTown));
        break;
    case 3:
        ShowPersonMessageId(pPerson, GetCultureMessageId(pTown));
        break;
    }
}

// FUNCTION: DK4HD 0x140163740
CPlazaView::CPlazaView() {
    m_pTownScene = NULL;
    m_nShopCount = 1;
    m_pAppealButton = NULL;
    m_pDistributeButton = NULL;
    for (int i = 0; i < 5; i++) {
        m_apShopButton[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x140163d50
CPlazaView::~CPlazaView() {
}

// FUNCTION: DK4HD 0x140168be0
CView* CPlazaView::GetFirstFocusView() {
    return GetChild(1);
}

// FUNCTION: DK4HD 0x14016a2f0
BOOL CPlazaView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x140168b00
CView* CPlazaView::GetCancelView() {
    return GetChild(1);
}

// FUNCTION: DK4HD 0x140167fe0
void CPlazaView::Release() {
    DestroyTownInfo();
    CPlazaScreen::Release();
    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x140171120
int CPlazaView::GetShopCount() const {
    return m_nShopCount;
}

// FUNCTION: DK4HD 0x1401693a0
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1401693e0
static CPlayerFleetData* GetPlayerCrew() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x140168ac0
static ETradingItem GetAppealItem() {
    return (ETradingItem)GetTradingItemElement()->GetBoomItem();
}

// FUNCTION: DK4HD 0x140169470
static int GetCultureStyle() {
    int nStyle = 0;
    switch (GetCurrentTown()->GetCultureID()) {
    case 8:
    case 9:
    case 12:
        nStyle = 1;
        break;
    case 14:
    case 15:
        nStyle = 2;
        break;
    case 16:
        nStyle = 3;
        break;
    case 18:
        nStyle = 4;
        break;
    }
    return nStyle;
}

// FUNCTION: DK4HD 0x140169680
static POINT GetShopBasePos(int nShopIdx) {
    const int anShopX[5] = { 0x21A, 0x0DA, 0x2BA, 0x35A, 0x17A };
    const int nShopY = 0x1B1;
    return AS_PT(MakeSize(anShopX[nShopIdx], nShopY));
}

// FUNCTION: DK4HD 0x140169750
static ETradingItem CalcShopTradingItem(int nShopIdx, int nDevelop) {
    CTown* pTown = GetCurrentTown();
    STownFashion* pFashion0 = pTown->GetFashion((ETownFashion)0);
    STownFashion* pFashion1 = pTown->GetFashion((ETownFashion)1);
    ETradingItem eItem0 = pFashion0->GetGoods();
    ETradingItem eItem1 = pFashion1->GetGoods();
    ETradingItem eCandidate;
    int nArmament = pTown->GetDevelop(TOWNDEVELOP_ARMAMENT);
    int nMonth;
    int nDay;
    int nTime;
    GetWorldData()->GetMonthDayTick(&nMonth, &nDay, &nTime);
    nMonth++;
    nDay++;

    ETradingItem eResult;
    switch (nShopIdx) {
    case 0:
        eResult = (ETradingItem)((nDevelop + GetCurrentTown()->GetID() + 1) % 21);
        break;
    case 1:
        eResult = (ETradingItem)((nDevelop + nArmament) % 17 + 21);
        break;
    case 2:
        eResult = (ETradingItem)((nDevelop + GetCurrentTown()->GetCultureID() + 2) % 26 + 49);
        break;
    case 3:
        eResult = (ETradingItem)((nDevelop + GetCurrentTown()->GetID() + 3) % 20 + 38);
        break;
    default:
        eResult = (ETradingItem)(nDevelop % 25 + 75);
        break;
    }

    if (pFashion0->IsValid() && pFashion1->IsValid()) {
        eCandidate = (ETradingItem)((nDevelop + nArmament + nShopIdx * (nDay % 4 + 2)) % 11 + eItem1 - 5);
        if (eCandidate >= TRADINGITEM_MIN && eCandidate < NUM_TRADINGITEM &&
            GetTradingItem(eCandidate)->GetKind() == GetTradingItem(eItem1)->GetKind()) {
            eResult = eCandidate;
        } else {
            eCandidate = (ETradingItem)((nDevelop + fn_1400f5480(GetWorldData()) + nShopIdx * (nMonth % 4 + 2)) % 11 + eItem0 - 5);
            if (eCandidate >= TRADINGITEM_MIN && eCandidate < NUM_TRADINGITEM &&
                GetTradingItem(eCandidate)->GetKind() == GetTradingItem(eItem0)->GetKind()) {
                eResult = eCandidate;
            }
        }

        if ((nDevelop + nMonth + GetCurrentTownID() + nShopIdx * 11) % 100 < reinterpret_cast<const STownFashion*>(pFashion1)->GetProgress() * 4 + 10) {
            eResult = eItem1;
        } else if ((nDevelop + nMonth + nDay + nShopIdx * 11) % 100 < reinterpret_cast<const STownFashion*>(pFashion0)->GetProgress() * 4 + 10) {
            eResult = eItem0;
        }
    } else if (pFashion0->IsValid() || pFashion1->IsValid()) {
        ETradingItem eActive = INVALID_TRADINGITEM;
        int nProgress = 0;
        if (pFashion0->IsValid()) {
            eActive = eItem0;
            nProgress = reinterpret_cast<const STownFashion*>(pFashion0)->GetProgress();
        } else {
            eActive = eItem1;
            nProgress = reinterpret_cast<const STownFashion*>(pFashion1)->GetProgress();
        }

        eCandidate = (ETradingItem)((nDevelop + nArmament + nShopIdx * (nDay % 4 + 2)) % 11 + eActive - 5);
        if (eCandidate >= TRADINGITEM_MIN && eCandidate < NUM_TRADINGITEM &&
            GetTradingItem(eCandidate)->GetKind() == GetTradingItem(eActive)->GetKind()) {
            eResult = eCandidate;
        }

        if ((nDevelop + nArmament + GetCurrentTown()->GetID() + nShopIdx * 11) % 100 < nProgress * 4 + 10) {
            eResult = eActive;
        }
    }

    return eResult;
}

// FUNCTION: DK4HD 0x1401665f0
static BOOL CanAppeal() {
    ETradingItem eItem = GetAppealItem();
    if (eItem == INVALID_TRADINGITEM) {
        return FALSE;
    }
    CTown* pTown = GetCurrentTown();
    EPerson ePerson = GetPlayerCrew()->GetPostPerson((EPost)3);
    if (ePerson == INVALID_PERSON || GetPerson(ePerson)->GetSkill((ESkill)4) < 100) {
        return FALSE;
    }
    if (!HasBoomItemInPlayerFleet()) {
        return FALSE;
    }

    int nTotalShare = 0;
    BOOL bOnlyHomeOrPlayer = TRUE;
    for (ETownShare eTownShare = TOWNSHARE_MIN; eTownShare < NUM_TOWNSHARE; ++eTownShare) {
        FixTownShare* pShare = pTown->GetShareSlot(eTownShare);
        if (pShare) {
            if (pShare->GetForce() != GetPlayerForceIdHelper()) {
                if (pShare->GetShare() > pTown->GetHomeBasePoint(pShare->GetForce())) {
                    bOnlyHomeOrPlayer = FALSE;
                }
            }
            nTotalShare += pShare->GetShare();
        }
    }
    if (bOnlyHomeOrPlayer && nTotalShare == 100) {
        return FALSE;
    }

    CTown* pCurTown = GetCurrentTown();
    if (pCurTown->FindSpecialProduct(eItem) == INVALID_SPECIALPRODUCT &&
        pCurTown->GetMarketPrice(GetTradingItem(eItem)->GetKind()) >= 100 &&
        pCurTown->GetPlayerShare() < 100) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140166820
static BOOL CanDistribute() {
    SShipLoad asShipLoad[25];
    if (!GetPlayerFleet()->GetLoadList(asShipLoad) ||
        GetPlayerCrew()->GetPostPerson((EPost)10) == INVALID_PERSON) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14016a1a0
static BOOL CheckAdmanPresent() {
    ETradingItem eItem = (ETradingItem)GetAdman()->GetGoods();
    if (!reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->HasAdmanFlag() &&
        GetAdman()->GetTown() == GetCurrentTownID() &&
        eItem != INVALID_TRADINGITEM) {
        STownFashion* pFashion = GetCurrentTown()->GetFashion((ETownFashion)1);
        if (pFashion->GetGoods() == eItem) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14016a120
void CPlazaView::CheckAllowNpc() {
    if (!CanAppeal() && !CanDistribute()) {
        m_pSylphid->SetAllowNpc(TRUE);
    }
}

// FUNCTION: DK4HD 0x14016b6f0
void CPlazaView::UpdateShops() {
    int nDevelop = GetCurrentTown()->GetDevelop(TOWNDEVELOP_DEVELOP);
    for (int i = 0; i < m_nShopCount; i++) {
        m_apShopButton[i]->SetTradingItem(CalcShopTradingItem(i, nDevelop));
    }
}

// FUNCTION: DK4HD 0x1401668e0
void CPlazaView::DestroyTownInfo() {
    if (m_pTownBgSprite) {
        if (m_pTownBgSprite) {
            m_pTownBgSprite->Release();
            m_pTownBgSprite->Detach();
            delete m_pTownBgSprite;
            m_pTownBgSprite = NULL;
        }
    }
    if (m_pTownInfoSprite) {
        if (m_pTownInfoSprite) {
            m_pTownInfoSprite->Release();
            m_pTownInfoSprite->Detach();
            delete m_pTownInfoSprite;
            m_pTownInfoSprite = NULL;
        }
    }
    if (m_pTownStatusSprite) {
        if (m_pTownStatusSprite) {
            m_pTownStatusSprite->Release();
            m_pTownStatusSprite->Detach();
            delete m_pTownStatusSprite;
            m_pTownStatusSprite = NULL;
        }
    }
}

// FUNCTION: DK4HD 0x14016abe0
void CPlazaView::CreateTownInfo(int nPriority) {
    RECT rcSrc = ScaleRect(MakeRectSize(AS_PT(MakeSize(1204, 93)), reinterpret_cast<const POINT&>(c_sizeTownInfo)), TRUE);
    m_pTownBgSprite = new CSurfaceSprite;
    m_pTownBgSprite->LoadFromFile("TownGrp.DK4", 0, 0, 0);
    m_pTownBgSprite->Attach(rcSrc, nPriority, NULL);

    m_pTownInfoSprite = new CSurfaceSprite;
    m_pTownInfoSprite->Create((const CSize*)&c_sizeTownInfo);
    CSurface_FillRectColor(m_pTownInfoSprite, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pTownInfoSprite, &c_ptZero, -1);
    DrawTownInformation(m_pTownInfoSprite, GetCurrentTownID(), TRUE, FALSE);
    m_pTownInfoSprite->Attach(ScaleRect(MakeRectSize(AS_PT(MakeSize(1204, 93)), reinterpret_cast<const POINT&>(c_sizeTownInfo)), TRUE), nPriority, NULL);

    m_pTownStatusSprite = new CSurfaceSprite;
    DrawTownStatusBar(m_pTownStatusSprite, GetCurrentTownID(), 0, nPriority, TRUE);
}

// FUNCTION: DK4HD 0x1401671c0
BOOL CPlazaView::Create(int nPriority) {
    CView::Create(0, NULL);

    int i;
    int nDevelop = GetCurrentTown()->GetDevelop(TOWNDEVELOP_DEVELOP);
    const int anDevelopment[4] = { 2000, 3000, 5000, 7000 };
    for (i = 0; i < 4; i++) {
        if (nDevelop < anDevelopment[i]) {
            break;
        }
    }
    m_nShopCount = i + 1;

    for (i = 0; i < m_nShopCount; i++) {
        RECT rcArea = ScaleRect(MakeRectSize(GetShopBasePos(i), AS_PT(MakeSize(160, 96))), TRUE);
        m_apShopButton[i] = new CShopButton;
        m_apShopButton[i]->Create(GetCultureStyle(), CalcShopTradingItem(i, nDevelop), rcArea, nPriority + 3, i + 4, this);
        m_apShopButton[i]->Open();
    }

    RECT rc;
    if (CanAppeal()) {
        m_pAppealButton = new CPlazaButton("\x83""A\x83s\x81[\x83\x8b");
        rc = ScaleRect(MakeRectWH(175, 940, 118, 130), TRUE);
        m_pAppealButton->Create(nPriority + 18, rc, 2, this, "Plaza.dk4", 2, 3, TRUE);
        m_pAppealButton->Open();
    }

    if (CanDistribute()) {
        m_pDistributeButton = new CPlazaButton("\x8c\xf0\x88\xd5\x95i\x94z\x95z");
        rc = ScaleRect(MakeRectWH(1061, 940, 118, 130), TRUE);
        m_pDistributeButton->Create(nPriority + 18, rc, 3, this, "Plaza.dk4", 4, 5, TRUE);
        m_pDistributeButton->Open();
    }

    CPlazaButton* pExitButton = new CPlazaButton("\x8dL\x8f\xea\x82\xf0\x8fo\x82\xe9");
    rc = ScaleRect(MakeRectWH(22, 940, 118, 130), TRUE);
    pExitButton->Create(nPriority + 18, rc, 1, this, "Plaza.dk4", 0, 1, TRUE);
    pExitButton->Open();

    CPlazaScreen::Create(this, nPriority);
    CreateTownInfo(nPriority + 19);

    if (CheckAdmanPresent() && !reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->HasAdmanFlag()) {
        POINT pos = m_pHeroChara->GetPos();
        m_pAdmanChara = new CCharacter;
        m_pAdmanChara->Create(0x35, nPriority + 4);
        m_pAdmanChara->ShowAt(ScaleInt(300, TRUE), pos.y);
        m_pAdmanChara->SetFlip(1);
    }

    SortPriority();
    return TRUE;
}

// FUNCTION: DK4HD 0x14016b1c0
void CPlazaView::Enter(CTownScene* pTownScene) {
    m_pTownScene = pTownScene;
    if (m_pTownScene->CheckHostile()) {
        return;
    }

    BOOL bAdman = CheckAdmanPresent();
    if (Create(2)) {
        Open();
        if (bAdman) {
            m_pSylphid->GatherForAdman();
            SortPriority();
        }
        MoveHeroToCenter();
        if (!reinterpret_cast<const CEventData*>(reinterpret_cast<const uint8_t*>(&g_Event) + 8)->GetEventFlag(0x2E)) {
            reinterpret_cast<CEventSeeker*>(reinterpret_cast<uint8_t*>(&g_Event) + 8)->SetEventFlag(0x2E, TRUE);
            ShowNarrationMessageId(0x8E);
        }
        if (bAdman) {
            RunAdmanEvent();
        }
        CheckRequestNpc();
        CheckAllowNpc();
        Modal(-1);
        MoveHeroOut();
        Close();
    }
    Release();
}

// FUNCTION: DK4HD 0x1401685d0
void CPlazaView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 4 && nId < 9) {
        int nShopIdx = (int)(nId - 4);
        MoveHeroToShop(nShopIdx);
        m_apShopButton[nShopIdx]->Talk();
    } else if (nId == 1) {
        EndModal(nId, TRUE);
    } else if (nId == 2) {
        if (DoAppeal()) {
            UpdateShops();
        }
        if (!CanAppeal()) {
            m_pAppealButton->Close();
        }
    } else if (nId == 3) {
        if (DoDistribute()) {
            UpdateShops();
            if (!CanDistribute()) {
                m_pDistributeButton->Close();
            }
        }
    } else if (nId == 10) {
        OnClickNpc();
    }
}

// FUNCTION: DK4HD 0x140164360
void CPlazaView::RunAdmanEvent() {
    ETradingItem eItem = (ETradingItem)GetAdman()->GetGoods();
    STownFashion* pFashion = GetCurrentTown()->GetFashion((ETownFashion)1);
    CTradingItem* pItem = GetTradingItem(eItem);
    CPerson* pAdman = GetPerson(0x59);

    ShowPersonMessageId(pAdman, 0x2EF, pItem->GetName());

    int nMsgId;
    switch (pItem->GetKind()) {
    case 0:
    case 1:
    case 2:
    case 3:
        nMsgId = 0x2F0;
        break;
    case 4:
    case 5:
        nMsgId = 0x2F2;
        break;
    case 16:
    case 17:
    case 18:
        nMsgId = 0x2F3;
        break;
    case 14:
        nMsgId = 0x2F4;
        break;
    default:
        nMsgId = 0x2F1;
        break;
    }
    ShowPersonMessageId(pAdman, nMsgId);

    POINT end = AS_PT(MakeSize(0x4BC, 0x1F4));
    if (reinterpret_cast<const STownFashion*>(pFashion)->GetProgress() >= 10) {
        if (ShowYesNoPersonId(pAdman, 0x32F)) {
            ShowPersonMessageId(pAdman, 0x330);
            reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetAdmanFlag(TRUE);
            end.x = -112;
        } else {
            ShowPersonMessageId(pAdman, 0x331);
        }
    }
    end = ScalePoint(end, TRUE);
    m_pSylphid->DisperseCitizens();
    POINT start = m_pAdmanChara->GetPos();
    m_pAdmanChara->SetFlip((start.x < end.x) ? 1 : 0);
    MoveCharacter(m_pAdmanChara, start, end, 30);
    if (m_pAdmanChara) {
        m_pAdmanChara->Destroy();
        ((CAnimeSprite*)m_pAdmanChara)->Destroy();
        delete m_pAdmanChara;
        m_pAdmanChara = NULL;
    }
}

// FUNCTION: DK4HD 0x1401647a0
void CPlazaView::OnClickNpc() {
    SPlazaSpecialNpc* pNpc = m_pSylphid->GetSpecialNpc();
    int nSavedDir = pNpc->m_nDir;
    MoveHeroToNpc(m_pNpcButton);
    TalkNpc(pNpc->m_nPersonId);
    pNpc->m_bTalked = TRUE;
    if (pNpc->m_bTalked) {
        m_pNpcButton->Close();
    }
    pNpc->m_nDir = nSavedDir;
    m_pNpcButton->SetFlip((nSavedDir == 1) ? 1 : 0);
    m_pNpcButton->SetAction(0x12);
}

// FUNCTION: DK4HD 0x140164910
void CPlazaView::CheckRequestNpc() {
    CRequest* pReq = GetRequest(0x45);
    if (GetCrtRandMod(2) == 0 &&
        pReq->IsValid() &&
        reinterpret_cast<const CRequest*>(pReq)->GetKind() == 3 &&
        reinterpret_cast<const CRequest*>(pReq)->GetTownID() == GetCurrentTownID() &&
        !reinterpret_cast<const CPlayerPerson*>(GetPlayerPersonLocal())->IsTreasureMapFlag()) {
        POINT start = ScalePoint(AS_PT(MakeSize(-112, 0x1F4)), TRUE);
        POINT end = ScalePoint(AS_PT(MakeSize(0xC0, 0x1F4)), TRUE);
        int nCharaId = !GetRequestPerson((ERequestPerson)reinterpret_cast<const CRequest*>(pReq)->GetSubID())->IsFemale() ? 0x33 : 0x34;
        m_pNpcButton->Create(start, nCharaId, 4, 10, this);
        m_pNpcButton->SetAction(0x12);
        m_pNpcButton->SetFlip(1);
        SortPriority();
        MoveButton(m_pNpcButton, start, end, 30);
        m_pNpcButton->SetAction(0);
        reinterpret_cast<CPlayerPerson*>(GetPlayerPersonLocal())->SetTreasureMapFlag(1);
        ShowExtraMessageId(
            reinterpret_cast<const SExtraSpeaker*>(GetRequestPerson((ERequestPerson)reinterpret_cast<const CRequest*>(pReq)->GetSubID())),
            0xB4A,
            GetTownByID(pReq->GetOriginTownID())->GetName());
        m_pNpcButton->SetAction(0x12);
        m_pNpcButton->SetFlip(0);
        MoveButton(m_pNpcButton, end, start, 30);
        m_pNpcButton->Release();
    }
}

// FUNCTION: DK4HD 0x140164d90
void CPlazaView::TransformNpcToPirate() {
    POINT pos = m_pNpcButton->CModelFlatSprite::GetPos();
    int nFlip = m_pNpcButton->GetFlip();
    CCharacter* pOldChara = new CCharacter;
    pOldChara->Create(GetCharacterCharaID(reinterpret_cast<const CCharacter*>(reinterpret_cast<const uint8_t*>(m_pNpcButton) + 0x10)), 4);
    pOldChara->SetFlip(nFlip);
    pOldChara->ShowAt(pos);
    m_pNpcButton->Release();
    m_pNpcButton->Create(pos, 0x30, 4, 10, this);
    m_pNpcButton->SetFlip(nFlip);

    int i;
    for (i = 0; i <= 7; i++) {
        m_pNpcButton->SetVisible((i % 4 >= 2) ? TRUE : FALSE);
        g_ViewManager.PumpMessage();
    }
    for (i = 0; i <= 7; i++) {
        m_pNpcButton->SetVisible(i % 2);
        g_ViewManager.PumpMessage();
    }
    pOldChara->SetPriority(5);
    for (i = 0; i <= 7; i++) {
        pOldChara->SetVisible(i % 2);
        g_ViewManager.PumpMessage();
    }
    for (i = 0; i <= 7; i++) {
        pOldChara->SetVisible((i % 4 >= 2) ? TRUE : FALSE);
        g_ViewManager.PumpMessage();
    }
    pOldChara->SetVisible(FALSE);
    if (pOldChara) {
        pOldChara->Destroy();
        delete pOldChara;
        pOldChara = NULL;
    }
}

// FUNCTION: DK4HD 0x140165240
BOOL CPlazaView::DoAppeal() {
    ETradingItem eItem = GetAppealItem();
    const char* pszItemName = GetTradingItem(eItem)->GetName();
    const char* pszForceName = GetPlayerForce()->GetName();
    BOOL bFashionStarted = FALSE;

    if (ShowYesNoPostTable(3, c_anAppealConfirmMsg, pszItemName)) {
        MoveHeroToCenter();
        ShowPostMessageTable(3, c_anAppealSpeechMsg, pszForceName, pszItemName);
        fn_1400edc80(GetPlayerFleet(), eItem, 1, INVALID_TOWN, 0, -1);

        CTown* pTown = GetCurrentTown();
        ETradingItemKind eKind = GetTradingItem(eItem)->GetKind();
        pTown->SubMarketPrice(eKind, 2);

        CPerson* pPerson = reinterpret_cast<CPerson*>(pTown->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
        if (GetCrtRandMod(1000) < (pTown->GetMarketPrice(eKind) - 100) * 10 +
                           GetPlayerCrew()->GetPostPersonPtr((EPost)3)->GetSkill((ESkill)4) +
                           GetPlayerForce()->GetSeaPower(pTown->GetSeaArea()) / 10) {
            pTown->ChangeShare((EForce)GetPlayerForceIdHelper(), 1, 1, 1);
            m_pSylphid->GatherAll();
            ShowPersonMessageId(pPerson, 0x341, pszItemName);
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ShowNarrationMessageId(0x8F, pszForceName);
            m_pSylphid->DisperseCitizens();
        } else if (GetPlayerForce()->GetSeaPower(pTown->GetSeaArea()) < 1000) {
            ShowNarrationMessageId(0x90, pszForceName);
        } else {
            m_pSylphid->GatherHalf();
            ShowPersonMessageId(pPerson, 0x342, pszItemName);
            g_Sound.PlaySe(1, 2, 1, 0.0f);
            ShowNarrationMessageId(0x91, pTown->GetName(), pszItemName);
            m_pSylphid->DisperseCitizens();
            pTown->ResetFashionItem(eItem);
            pTown->SetFashionSecond(eItem, 1);
            bFashionStarted = TRUE;
        }
    }

    m_pTownScene->PassDays(1);
    return bFashionStarted;
}

// FUNCTION: DK4HD 0x1401689a0
static CPerson* SelectDuelFighter() {
    CPerson* pFighter = GetPlayerPersonLocal();
    CPerson* pCandidate = NULL;
    EPerson ePerson = GetPlayerCrew()->GetPostPerson((EPost)8);
    if (ePerson != INVALID_PERSON) {
        pCandidate = GetPerson(ePerson);
    } else {
        ePerson = GetPlayerCrew()->GetPostPerson((EPost)1);
        if (ePerson != INVALID_PERSON) {
            pCandidate = GetPerson(ePerson);
            if (!pCandidate->CanCommandSubFleet() || pCandidate->GetSkill((ESkill)5) <= pFighter->GetSkill((ESkill)5)) {
                pCandidate = NULL;
            }
        }
    }
    if (pCandidate) {
        pFighter = pCandidate;
    }
    return pFighter;
}

// FUNCTION: DK4HD 0x140166c80
static void RunDuelBattle(CCharacter* pChara1, CPerson* pPerson1, CCharacter* pChara2, CPerson* pPerson2) {
    CTown* pTown = GetCurrentTown();
    int nRewardFactor = (uint32_t)pTown->GetDevelop(TOWNDEVELOP_DEVELOP) / 50 + GetCrtRandMod(25);
    int nRound = 0;
    int nWins = 0;

    for (;;) {
        pChara1->SetAction(0x13);
        pChara2->SetAction(0x13);
        pChara1->Restart();
        pChara2->Restart();

        g_ViewManager.SetLocked(TRUE);
        int i;
        for (i = 0; i < 24; i++) {
            g_ViewManager.PumpMessage();
        }
        g_Sound.PlaySe(3, 2, 1, 0.0f);
        for (; i < 33; i++) {
            g_ViewManager.PumpMessage();
        }
        g_ViewManager.SetLocked(FALSE);

        nRound++;
        if (pPerson1->GetSkill((ESkill)5) + GetCrtRandMod(200) >= pTown->GetDevelop(TOWNDEVELOP_ARMAMENT) / 50 + GetCrtRandMod(100) + 100) {
            pChara1->StopAtFrame(8);
            pChara2->SetAction(0x16);
            g_ViewManager.SetLocked(TRUE);
            for (i = 0; i < 24; i++) {
                g_ViewManager.PumpMessage();
            }
            g_ViewManager.SetLocked(FALSE);
            g_Sound.PlaySe(0x19, 2, 1, 0.0f);

            nWins++;
            if (nWins >= 2) {
                ShowPersonMessageId(pPerson2, 0x35B);
                int nGold = nRewardFactor * 50;
                ShowNarrationMessageId(0x14A, LongToString(nGold));
                GetPlayerForce()->AddMoney(nGold);
                break;
            }
            if (nRound == 1) {
                ShowPersonMessageId(pPerson2, 0x357);
            } else {
                ShowPersonMessageId(pPerson2, 0x358);
            }
        } else {
            pChara1->SetAction(0x16);
            pChara2->StopAtFrame(8);
            g_ViewManager.SetLocked(TRUE);
            for (i = 0; i < 24; i++) {
                g_ViewManager.PumpMessage();
            }
            g_ViewManager.SetLocked(FALSE);
            g_Sound.PlaySe(0x19, 2, 1, 0.0f);

            pPerson1->AddHP(-30 - GetCrtRandMod(10));
            if (nRound - nWins >= 2) {
                ShowPersonMessageId(pPerson2, 0x35C);
                uint32_t dwLoss = MinUInt(nRewardFactor * 200, GetPlayerForce()->GetMoney());
                ShowNarrationMessageId(0x93, LongToString(dwLoss));
                GetPlayerForce()->SubMoney(dwLoss);
                if (pPerson1->GetCondition() == 0) {
                    pPerson1->SetCondition((ECondition)2);
                }
                break;
            }
            if (nRound == 1) {
                ShowPersonMessageId(pPerson2, 0x359);
            } else {
                ShowPersonMessageId(pPerson2, 0x35A);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1401656c0
void CPlazaView::DoDuel() {
    CDummyTopView* pDummy = new CDummyTopView;
    pDummy->Create(-1, NULL);

    SPlazaSpecialNpc* pNpc = m_pSylphid->GetSpecialNpc();
    pNpc->m_nDir = 4;

    CTown* pTown = GetCurrentTown();
    CPerson* pPirate = (CPerson*)pTown->GetGuildPerson(0x0D);
    TransformNpcToPirate();
    ShowPersonMessageId(pPirate, 0x34C);
    ShowPersonMessageId(pPirate, 0x34D);

    CCharacter* pChampChara = NULL;
    CPerson* pFighter = SelectDuelFighter();
    if (pFighter != GetPlayerPersonLocal()) {
        POINT start = m_pHeroChara->GetPos();
        POINT end = AS_PT(MakeSize(
            start.x + ScaleInt(static_cast<CCharacter*>(m_pHeroChara)->GetFlip() ? -64 : 64, TRUE),
            ScaleInt(0x1F4, TRUE)));
        LoadHeroWalkSurface(static_cast<CCharacter*>(m_pHeroChara)->GetFlip());
        MoveCharacter(m_pHeroChara, start, end, 8);
        m_pHeroChara->SetAction(0);

        POINT pos = m_pHeroChara->GetPos();
        (void)pos;
        end = start;
        end.x += ScaleInt(static_cast<CCharacter*>(m_pHeroChara)->GetFlip() ? 26 : -26, TRUE);
        start = ScalePoint(AS_PT(MakeSize(0x4BC, 0x1F4)), TRUE);

        pChampChara = new CCharacter;
        pChampChara->Create(PersonIDToCharaID(pFighter->GetID()), m_pHeroChara->GetPriority());
        pChampChara->SetAction(0x12);
        pChampChara->ShowAt(start);
        MoveCharacter(pChampChara, start, end, 30);
        pChampChara->SetFlip(static_cast<CCharacter*>(m_pHeroChara)->GetFlip());
        pChampChara->Pause();
        ShowPersonMessageTable(pFighter, c_anDuelChampionMsg);
    }

    CCharacter* pDuelChara = pChampChara ? pChampChara : m_pHeroChara;
    MoveDuelCharacters(pDuelChara, m_pNpcButton);
    if (pDuelChara != m_pHeroChara) {
        POINT start = m_pHeroChara->GetPos();
        POINT end = ScalePoint({ 0x233, 0x1E1 }, TRUE);
        MoveCharacter(m_pHeroChara, start, end, 7);
        m_pHeroChara->SetAction(0x0F);
    }

    SortPriority();
    pDuelChara->SetAction(0x13);
    pDuelChara->SetFlip(0);
    m_pNpcButton->SetAction(0x13);
    m_pNpcButton->SetFlip(1);
    pDuelChara->Pause();
    m_pNpcButton->Pause();
    m_pSylphid->GatherForDuel();
    SortPriority();

    RunDuelBattle(pDuelChara, pFighter, m_pNpcButton, pPirate);

    if (pDuelChara != m_pHeroChara) {
        POINT start = pDuelChara->GetPos();
        POINT end = ScalePoint({ 0x4BC, 0x1F4 }, TRUE);
        pDuelChara->SetAction(0x12);
        pDuelChara->SetFlip(1);
        MoveCharacter(pDuelChara, start, end, 15);
    }

    m_pHeroChara->SetAction(0);
    m_pSylphid->DisperseCitizens();
    if (pChampChara) {
        pChampChara->Destroy();
        delete pChampChara;
        pChampChara = NULL;
    }
    if (pDummy) {
        pDummy->Close();
        pDummy->Release();
        delete pDummy;
        pDummy = NULL;
    }
}

// FUNCTION: DK4HD 0x14016b8c0
static int GroupDistributeLoads(SDistributeData* pOut, const SShipLoad* pLoads, int nCount) {
    int nOut = 0;
    for (int i = 0; i < nCount; i++) {
        if (pLoads[i].GetTradingItem() != INVALID_TRADINGITEM) {
            BOOL bFound = FALSE;
            for (int j = 0; j < nOut; j++) {
                if (pOut[j].m_eItem == pLoads[i].GetTradingItem() &&
                    pOut[j].m_nRank == pLoads[i].GetRank()) {
                    pOut[j].m_nCount++;
                    bFound = TRUE;
                    break;
                }
            }
            if (!bFound) {
                pOut[nOut].m_eItem = (ETradingItem)pLoads[i].GetTradingItem();
                pOut[nOut].m_nRank = pLoads[i].GetRank();
                pOut[nOut].m_nCount = 1;
                nOut++;
            }
        }
    }
    return nOut;
}

// FUNCTION: DK4HD 0x14016baf0
static int GroupTradingItemCounts(STradingItemCount* pOut, const SShipLoad* pLoads, int nCount) {
    int nOut = 0;
    for (int i = 0; i < nCount; i++) {
        ETradingItem eItem = (ETradingItem)pLoads[i].GetTradingItem();
        BOOL bFound = FALSE;
        for (int j = 0; j < nOut; j++) {
            if (pOut[j].m_eItem == eItem) {
                pOut[j].m_nCount++;
                bFound = TRUE;
                break;
            }
        }
        if (!bFound) {
            pOut[nOut].m_eItem = eItem;
            pOut[nOut].m_nCount = 1;
            nOut++;
        }
    }
    return nOut;
}

// FUNCTION: DK4HD 0x140166190
void CPlazaView::ApplyDistributePrice(const SShipLoad* pLoads, int nCount) {
    CTown* pTown = GetCurrentTown();
    SDistributeData asDistributeData[25];
    int nGrouped = GroupDistributeLoads(asDistributeData, pLoads, nCount);

    for (ETradingItemKind eTradingItemKind = TRADINGITEMKIND_MIN; eTradingItemKind < NUM_TRADINGITEMKIND; ++eTradingItemKind) {
        uint32_t dwPriceSum = 0;
        uint32_t dwWeightedSum = 0;
        int nLots = 0;
        for (int i = 0; i < nGrouped; i++) {
            CTradingItem* pItem = GetTradingItem(asDistributeData[i].m_eItem);
            if (pItem->GetKind() == eTradingItemKind) {
                int nPrice = pTown->GetRegionalSellPrice(asDistributeData[i].m_eItem, asDistributeData[i].m_nRank);
                dwPriceSum += nPrice;
                dwWeightedSum += nPrice * asDistributeData[i].m_nCount;
                nLots += asDistributeData[i].m_nCount;

                CCulture* pCulture = GetCulture(pTown->GetCultureID());
                uint32_t dwCulturePrice = Culture_GetItemPrice(pCulture, asDistributeData[i].m_eItem);
                if (dwCulturePrice > 0) {
                    uint32_t dwBasePrice = reinterpret_cast<const CTradingItem*>(pItem)->GetBasePrice();
                    dwCulturePrice += (dwBasePrice - dwCulturePrice) * asDistributeData[i].m_nCount / 50;
                    Culture_SetItemPrice(
                        pCulture,
                        asDistributeData[i].m_eItem,
                        (dwBasePrice < dwCulturePrice) ? dwBasePrice : dwCulturePrice);
                }
            }
        }
        if (nLots > 0) {
            int nDelta = ((dwWeightedSum / nLots) * 200) / (dwPriceSum / nLots) * nLots / 100;
            nDelta = Clamp<int>(1, nDelta, 25);
            pTown->SubMarketPrice(eTradingItemKind, nDelta);
        }
    }
}

// FUNCTION: DK4HD 0x14016b380
void CPlazaView::CheckStateRecovery(const SShipLoad* pLoads, int nCount) {
    CTown* pTown = GetCurrentTown();
    int nNeedCount = pTown->GetDevelop(TOWNDEVELOP_DEVELOP) / 500 + 5;
    int nTargetKind = 20;
    BOOL bPlayReaction = FALSE;

    switch (pTown->GetState()) {
    case 1:
        nTargetKind = 14;
        bPlayReaction = TRUE;
        break;
    case 2:
        nTargetKind = 0;
        bPlayReaction = TRUE;
        break;
    case 5:
        nTargetKind = 1;
        break;
    case 6:
        nTargetKind = 3;
        break;
    case 7:
        nTargetKind = 4;
        break;
    case 8:
        nTargetKind = 5;
        break;
    case 9:
        nTargetKind = 8;
        break;
    case 10:
        nTargetKind = 15;
        break;
    case 11:
        nTargetKind = 17;
        break;
    }

    if (nTargetKind != 20) {
        int nMatched = 0;
        for (int i = 0; i < nCount; i++) {
            if (pLoads[i].GetTradingItem() != INVALID_TRADINGITEM) {
                CTradingItem* pItem = GetTradingItem(pLoads[i].GetTradingItem());
                if (pItem->GetKind() == nTargetKind) {
                    nMatched++;
                    if (nMatched >= nNeedCount) {
                        int nMsgId;
                        switch (nTargetKind) {
                        case 14:
                            nMsgId = 0x32B;
                            break;
                        case 0:
                            nMsgId = 0x32C;
                            break;
                        default:
                            nMsgId = 0x32D;
                            break;
                        }
                        ShowPersonMessageId(reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility())), nMsgId);
                        if (bPlayReaction) {
                            m_pSylphid->PlayStateReaction(TRUE);
                        }
                        GetCurrentTown()->ResetState();
                        break;
                    }
                }
            }
        }
    }

    if (bPlayReaction) {
        m_pSylphid->PlayStateReaction(FALSE);
    }
}

// FUNCTION: DK4HD 0x14016a320
BOOL CPlazaView::CheckDistributeFashion(const SShipLoad* pLoads, int nCount) {
    CTown* pCurTown = GetCurrentTown();
    ETown aeTownTable[NUM_TOWN];
    int nTownCount = 0;
    for (ETown eTown = TOWN_MIN; eTown < NUM_TOWN; ++eTown) {
        CTown* pTown = GetTownByID(eTown);
        if (pTown->IsValid() && pTown->GetCultureID() == pCurTown->GetCultureID()) {
            aeTownTable[nTownCount] = eTown;
            nTownCount++;
        }
    }
    for (ETown eTown = (ETown)nTownCount; eTown < NUM_TOWN; ++eTown) {
        aeTownTable[eTown] = INVALID_TOWN;
    }

    CPerson* pPerson = reinterpret_cast<CPerson*>(pCurTown->GetGuildPerson(reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->GetCurrentFacility()));
    STradingItemCount asTradingItem[25];
    int nItemTypes = GroupTradingItemCounts(asTradingItem, pLoads, nCount);
    BOOL bCurTownFashion = FALSE;

    for (int i = 0; i < nItemTypes; i++) {
        ETown eTarget = aeTownTable[GetCrtRandMod(nTownCount)];
        if (eTarget != INVALID_TOWN) {
            CTown* pTargetTown = GetTownByID(eTarget);
            if (!pTargetTown->GetFashion((ETownFashion)0)->IsValid() &&
                !pTargetTown->GetFashion((ETownFashion)1)->IsValid()) {
                if (GetCrtRandMod(25) <= asTradingItem[i].m_nCount + pCurTown->GetCultureFactor(0) +
                                  GetPlayerCrew()->GetPostPersonPtr((EPost)10)->GetSkill((ESkill)7) / 50) {
                    pTargetTown->SetFashionFirst(asTradingItem[i].m_eItem, asTradingItem[i].m_nCount);
                    ShowPersonMessageId(pPerson, 0x2F5, GetTradingItem(asTradingItem[i].m_eItem)->GetName(), pTargetTown->GetName());
                }
            }
            if (pTargetTown == pCurTown) {
                bCurTownFashion = TRUE;
            }
        }
    }

    return bCurTownFashion;
}

// FUNCTION: DK4HD 0x140168120
BOOL CPlazaView::DoDistribute() {
    CPerson* pOfficer = GetPlayerCrew()->GetPostPersonPtr((EPost)10);
    BOOL bFashion = FALSE;

    if (ShowYesNoPostTable(10, c_anDistributeConfirmMsg)) {
        MoveHeroToCenter();
        SShipLoad asShipLoad[25];
        int nLoadTotal;
        DistributeFleetLoad(asShipLoad, &nLoadTotal);
        if (nLoadTotal > 0) {
            ShowPostMessageTable(10, c_anDistributeSpeechMsg);
            m_pSylphid->GatherAll();
            ShowPersonMessageId(reinterpret_cast<CPerson*>(GetCurrentTown()->GetGuildPerson(0x0D)), 0x2EE);
            CheckStateRecovery(asShipLoad, nLoadTotal);
            pOfficer->AddPhysicalExp(50, 1);
            bFashion = CheckDistributeFashion(asShipLoad, nLoadTotal);
            ApplyDistributePrice(asShipLoad, nLoadTotal);
            m_pSylphid->DisperseCitizens();
        }
    }

    return bFashion;
}

// FUNCTION: DK4HD 0x140169220
static const char* GetJankenName(int nHand) {
    return c_apszJanken[nHand];
}

// FUNCTION: DK4HD 0x14016b7a0
static int SelectJankenHand() {
    const char* aszMenu[3];
    for (int i = 0; i < 3; i++) {
        aszMenu[i] = GetJankenName(i);
    }
    return ShowStringMenu(aszMenu, 3, NULL);
}

// FUNCTION: DK4HD 0x140169130
static int JudgeJanken(int nPlayerHand, int nNpcHand) {
    const int aeResult[3][3] = {
        { 2, 0, 1 },
        { 1, 2, 0 },
        { 0, 1, 2 },
    };
    return aeResult[nPlayerHand][nNpcHand];
}

// FUNCTION: DK4HD 0x140168320
static void PlayJanken(int nPersonId) {
    CPerson* pPerson = GetPerson(nPersonId);
    ShowPersonMessageId(pPerson, 0x360);
    ShowPersonMessageId(pPerson, 0x361);
    int nPlayerHand = SelectJankenHand();
    int nNpcHand = GetCrtRandMod(3);
    ShowPersonMessageId(pPerson, 0x362, GetJankenName(nNpcHand), GetJankenName(nPlayerHand));
    switch (JudgeJanken(nPlayerHand, nNpcHand)) {
    case 0:
        ShowPersonMessageId(pPerson, 0x363);
        break;
    case 1:
        ShowPersonMessageId(pPerson, 0x364);
        break;
    case 2:
        ShowPersonMessage(pPerson, "\x82\xa0\x82\xa2\x82\xb1\x82\xbe\x82\xcb\x81""B");
        break;
    }
}

// FUNCTION: DK4HD 0x140169560
static int GetNpcSpeechGroup(int nPersonId) {
    CPerson* pPerson = GetPerson(nPersonId);
    if (!pPerson->GetSex()) {
        if (nPersonId >= 0xA7 && nPersonId <= 0xAF) {
            return 2;
        }
        return 0;
    }
    return 1;
}

// FUNCTION: DK4HD 0x1401687e0
static void TalkAdmanRumor(int nPersonId) {
    const int aeAdmanMessage[3][3] = {
        { 0x343, 0x344, 0x345 },
        { 0x346, 0x347, 0x348 },
        { 0x371, 0x372, 0x373 },
    };
    CPerson* pPerson = GetPerson(nPersonId);
    int nGroup = GetNpcSpeechGroup(nPersonId);
    ETown eAdmanTown = (ETown)GetAdman()->GetTown();
    if (eAdmanTown != INVALID_TOWN) {
        if (eAdmanTown == GetCurrentTownID()) {
            ShowPersonMessageId(pPerson, aeAdmanMessage[2][nGroup]);
        } else {
            ShowPersonMessageId(pPerson, aeAdmanMessage[0][nGroup], GetTownByID(eAdmanTown)->GetName());
        }
    } else {
        ShowPersonMessageId(pPerson, aeAdmanMessage[1][nGroup]);
    }
}

// FUNCTION: DK4HD 0x140168c20
static void TalkForceRumor(int nPersonId) {
    EForce aeForce[NUM_FORCE];
    int nCount = GetForceElement()->GetSeaAreaForces(aeForce, GetCurrentTown()->GetSeaArea());
    for (int i = 0; i < nCount; i++) {
        if (aeForce[nCount] == GetPlayerForceIdHelper()) {
            aeForce[i] = aeForce[nCount - 1];
            nCount--;
            break;
        }
    }

    CPerson* pPerson = GetPerson(nPersonId);
    if (nCount > 0) {
        EForce eForce = aeForce[GetCrtRandMod(nCount)];
        if (eForce >= FORCE_MIN && eForce < NUM_FORCE) {
            CForce* pForce = GetForce(eForce);
            switch (pForce->GetPolicy()) {
            case FORCEPOLICY_EXPAND:
                ShowPersonMessageId(pPerson, 0x36D, pForce->GetName());
                return;
            case FORCEPOLICY_NORMAL:
                ShowPersonMessageId(pPerson, 0x370, pForce->GetName());
                return;
            case FORCEPOLICY_WAR: {
                EForce eTarget = pForce->GetPolicyTarget();
                if (eTarget != INVALID_FORCE) {
                    ShowPersonMessageId(pPerson, 0x36E, pForce->GetName(), GetForce(eTarget)->GetName());
                    return;
                }
                break;
            }
            }

            for (EForce _eForce = FORCE_MIN; _eForce < NUM_FORCE; ++_eForce) {
                if (pForce->GetRelation(_eForce) == FORCERELATION_ALLIANCE) {
                    EForce eTarget = pForce->GetPolicyTarget();
                    if (eTarget != INVALID_FORCE) {
                        ShowPersonMessageId(
                            pPerson,
                            0x36F,
                            pForce->GetName(),
                            GetForce(_eForce)->GetName(),
                            GetForce(eTarget)->GetName());
                        return;
                    }
                }
            }
        }
    }

    ShowPersonMessageId(pPerson, GetNpcSpeechGroup(nPersonId) + 0x349);
}

// FUNCTION: DK4HD 0x140169fc0
static EForce FindWarForce(const EForce* aeForce, int nCount) {
    CForce* pPlayerForce = GetPlayerForce();
    for (int i = 0; i < nCount; i++) {
        if (aeForce[i] != pPlayerForce->GetID()) {
            if (pPlayerForce->GetRelation(aeForce[i]) == FORCERELATION_WAR) {
                return aeForce[i];
            }
        }
    }
    return INVALID_FORCE;
}

// FUNCTION: DK4HD 0x140169240
static EForce FindHostileForce(const EForce* aeForce, int nCount) {
    CForce* pPlayerForce = GetPlayerForce();
    EForce eBestForce = INVALID_FORCE;
    int nMinAttitude = 100;
    for (int i = 0; i < nCount; i++) {
        if (aeForce[i] != pPlayerForce->GetID()) {
            int nAttitude = pPlayerForce->GetAttitude(aeForce[i]);
            if (nMinAttitude > nAttitude) {
                nMinAttitude = nAttitude;
                eBestForce = aeForce[i];
            }
        }
    }
    if (nMinAttitude <= 30) {
        return eBestForce;
    }
    return INVALID_FORCE;
}

// FUNCTION: DK4HD 0x14016c610
static void TalkInfoNpc(int nPersonId) {
    CPerson* pPerson = GetPerson(nPersonId);
    switch (pPerson->GetInfoLevel()) {
    case 0:
        ShowPersonMessageId(pPerson, 0x35D, pPerson->GetName());
        break;
    case 1:
        ShowPersonMessageId(pPerson, 0x35E);
        break;
    case 2:
        ShowPersonMessageId(pPerson, 0x35F);
        break;
    }
}

// FUNCTION: DK4HD 0x14016c6d0
static void TalkSailorNpc(int nPersonId) {
    CTown* pTown = GetCurrentTown();
    CForce* pPlayerForce = GetPlayerForce();
    CPerson* pPerson = GetPerson(nPersonId);
    EForce aeForce[NUM_FORCE];
    int nCount = GetForceElement()->GetSeaAreaForces(aeForce, pTown->GetSeaArea());

    if (nCount > 0) {
        if (nCount == 1 && aeForce[0] == GetPlayerForceIdHelper()) {
            ShowPersonMessageId(pPerson, 0x367);
            return;
        }
        EForce eForce = FindWarForce(aeForce, nCount);
        if (eForce != INVALID_FORCE) {
            ShowPersonMessageId(pPerson, 0x368, GetForce(eForce)->GetName());
            return;
        }
        eForce = FindHostileForce(aeForce, nCount);
        if (eForce != INVALID_FORCE) {
            ShowPersonMessageId(pPerson, 0x369, GetForce(eForce)->GetName());
            return;
        }

        int nShare = pTown->GetShare(pPlayerForce->GetID());
        if (nShare > 0) {
            int nChance = 30 - nShare / 5;
            BOOL bHome = FALSE;
            if (pTown->GetID() == pPlayerForce->GetHomeTownID()) {
                bHome = TRUE;
                nChance -= 5;
            }
            nChance = Clamp<int>(0, nChance, 30);
            if (GetCrtRandMod(nChance) == 0) {
                CFleet* pFleet = GetPlayerFleet();
                int nRecruit = 0;
                if (pFleet->GetCrew() < fn_1400f35c0(pFleet)) {
                    nRecruit = DeckMinInt((bHome ? 50 : 30) + GetCrtRandMod(10),
                                      fn_1400f35c0(pFleet) - pFleet->GetCrew() + GetCrtRandMod(10));
                } else if (GetCrtRandMod(4) == 0 && pFleet->GetCrew() < fn_1400f31e0(pFleet)) {
                    nRecruit = (bHome ? 50 : 30) + GetCrtRandMod(10);
                }
                if (nRecruit > 0) {
                    if (ShowYesNoPersonId(pPerson, 0x36A)) {
                        DivideCrew(nRecruit, 0x191);
                    } else {
                        ShowPersonMessageId(pPerson, 0x36B);
                    }
                    return;
                }
            }
        }
    }

    ShowPersonMessageId(pPerson, 0x36C);
}

// FUNCTION: DK4HD 0x14016cc20
static void TalkFemaleNpc(int nPersonId) {
    int nMsgId;
    if (GetCrtRandMod(2)) {
        nMsgId = 0x365;
    } else {
        nMsgId = 0x366;
    }
    ShowPersonMessageId(GetPerson(nPersonId), nMsgId);
}

// FUNCTION: DK4HD 0x140168470
void CPlazaView::TalkNpc(int nPersonId) {
    if (GetPersonKindByID((EPerson)nPersonId) == 5) {
        TalkInfoNpc(nPersonId);
    } else if (nPersonId == 0xB2) {
        PlayJanken(nPersonId);
    } else if (GetCrtRandMod(4) && nPersonId >= 0xA7 && nPersonId <= 0xAF) {
        if (GetCharacterCharaID(reinterpret_cast<const CCharacter*>(reinterpret_cast<const uint8_t*>(m_pNpcButton) + 0x10)) == 0x31) {
            TalkSailorNpc(nPersonId);
        } else {
            DoDuel();
        }
    } else if (GetCrtRandMod(5) == 0) {
        if (!GetPerson(nPersonId)->GetSex()) {
            DoDuel();
        } else {
            TalkFemaleNpc(nPersonId);
        }
    } else if (GetCrtRandMod(2) == 0) {
        TalkForceRumor(nPersonId);
    } else {
        TalkAdmanRumor(nPersonId);
    }
}

// ============================================================================
// Part 2: CPlazaScreen & CPlazaSylphid
// ============================================================================

// FUNCTION: DK4HD 0x14016cd50
CPlazaScreen::CPlazaScreen()
    : m_ptPos{ { 0x96, 0xDA }, { 0x8A, 0xBA } }
    , m_size{ { 0x3AB, 0x287 }, { 0x3C0, 0x316 } } {
    m_pBgSprite = NULL;
    m_pFrameSprite = NULL;
    m_pFgSprite = NULL;
    m_pHeroChara = NULL;
    m_pAdmanChara = NULL;
    m_pNpcButton = NULL;
}

// FUNCTION: DK4HD 0x14016cf70
CPlazaScreen::~CPlazaScreen() {
}

// FUNCTION: DK4HD 0x140170f00
CCharacterPushButton* CPlazaScreen::GetNpcButton() const {
    return m_pNpcButton;
}

// FUNCTION: DK4HD 0x14016d0e0
void CPlazaScreen::MoveCharacter(CCharacter* pChara, const POINT& start, const POINT& end, int nSteps) {
    g_ViewManager.SetLocked(TRUE);
    for (int i = 0; i <= nSteps; i++) {
        pChara->ShowAt(LerpPoint(start, end, i, nSteps));
        pChara->ForceNextFrame();
        g_ViewManager.PumpMessage();
    }
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x14016d1d0
void CPlazaScreen::MoveButton(CCharacterPushButton* pBtn, const POINT& start, const POINT& end, int nSteps) {
    g_ViewManager.SetLocked(TRUE);
    for (int i = 0; i <= nSteps; i++) {
        pBtn->Move(LerpPoint(start, end, i, nSteps));
        pBtn->ForceNextFrame();
        g_ViewManager.PumpMessage();
    }
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x14016d500
void CPlazaScreen::SortPriority() {
    int i;
    CCharacter* apCharacter[12];
    for (i = 0; i < 12; i++) {
        apCharacter[i] = NULL;
    }

    int nCount = m_pSylphid->GetNpcCount() + 1;
    if (!m_pHeroChara) {
        return;
    }
    apCharacter[0] = m_pHeroChara;

    CCharacterManager* pMgr = m_pSylphid->GetCharacterManager();
    for (i = 1; i < nCount; i++) {
        apCharacter[i] = pMgr->GetCharacterByIndex(i - 1);
    }

    if (m_pNpcButton && m_pNpcButton->CModelFlatSprite::IsVisible()) {
        apCharacter[nCount] = m_pNpcButton;
        nCount++;
    }

    for (i = 0; i < nCount - 1; i++) {
        for (int j = i + 1; j < nCount; j++) {
            if (apCharacter[i] && apCharacter[j]) {
                if (apCharacter[i]->GetPos().y > apCharacter[j]->GetPos().y) {
                    CCharacter* pTmp = apCharacter[i];
                    apCharacter[i] = apCharacter[j];
                    apCharacter[j] = pTmp;
                }
            }
        }
    }

    for (i = 0; i < nCount; i++) {
        if (apCharacter[i]) {
            apCharacter[i]->SetPriority(m_nPriority + i + 4);
        }
    }

    if (m_pAdmanChara) {
        m_pAdmanChara->SetPriority(m_pHeroChara->GetPriority());
    }
}

// FUNCTION: DK4HD 0x14016d930
void CPlazaScreen::LoadHeroWalkSurface(int nFlip) {
    m_pHeroChara->SetAction(0x12);
    m_pHeroChara->SetFlip(nFlip);
    CSurface_FillRectColor(static_cast<CSurface*>(m_pHeroChara->GetSurface()), NULL, 0xFF00FF);

    int nCharaId = PersonIDToCharaID(GetPlayerPersonIDLocal());
    char* pszPath = g_RingStringBuffer.Format("Chara%02d.DK4", nCharaId);
    CSurface* pTempSurf = new CSurface;
    pTempSurf->LoadFromFile(pszPath, 0x12, 0, 0);
    SIZE size = pTempSurf->GetSize();
    if (pTempSurf) {
        pTempSurf->Release();
        delete pTempSurf;
        pTempSurf = NULL;
    }

    RECT rcDest;
    if (nFlip) {
        rcDest = MakeRectLTRB(size.cx - 2, 0, 24, size.cy);
    } else {
        rcDest = MakeRectLTRB(0, 0, size.cx - 26, size.cy);
    }
    RECT rcSrc = MakeRectLTRB(26, 0, size.cx, size.cy);
    m_pHeroChara->GetSurface()->LoadG1TEx(pszPath, 0x12, &rcDest, &rcSrc, 0, 0);
}

// FUNCTION: DK4HD 0x14016dd70
BOOL CPlazaScreen::Create(CPlazaView* pPlazaView, int nPriority) {
    m_nPriority = nPriority;

    m_pFrameSprite = new CSurfaceSprite;
    m_pFrameSprite->Create((const CSize*)&(const SIZE&)GetRectSize(s_rcFullScreen));
    CSurface_FillRectColor(m_pFrameSprite, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(m_pFrameSprite, &c_ptZero2, -1);
    m_pFrameSprite->Attach(s_rcFullScreen, nPriority + 17, NULL);
    m_pFrameSprite->LoadG1TEx("CmScreen.dk4", 13, &s_rcFullScreen, NULL, 0, 0);

    int nBorder = 60;
    RECT rc;
    rc = ScaleRect(MakeRectWH(0, 0, nBorder, nBorder), TRUE);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 0x14, &rc, NULL, 0, 0);
    rc = ScaleRect(MakeRectWH(nBorder, 0, 1920 - nBorder * 2, nBorder), TRUE);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 0x15, &rc, NULL, 0, 0);
    rc = ScaleRect(MakeRectWH(1920 - nBorder, 0, nBorder, nBorder), TRUE);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 0x16, &rc, NULL, 0, 0);
    rc = ScaleRect(MakeRectWH(0, nBorder, nBorder, 1080 - nBorder * 2), TRUE);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 0x17, &rc, NULL, 0, 0);
    rc = ScaleRect(MakeRectWH(1920 - nBorder, nBorder, nBorder, 1080 - nBorder * 2), TRUE);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 0x18, &rc, NULL, 0, 0);
    rc = ScaleRect(MakeRectWH(0, 1080 - nBorder, nBorder, nBorder), TRUE);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 0x19, &rc, NULL, 0, 0);
    rc = ScaleRect(MakeRectWH(nBorder, 1080 - nBorder, 1920 - nBorder * 2, nBorder), TRUE);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 0x1A, &rc, NULL, 0, 0);
    rc = ScaleRect(MakeRectWH(1920 - nBorder, 1080 - nBorder, nBorder, nBorder), TRUE);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 0x1B, &rc, NULL, 0, 0);

    POINT pos = ScalePoint(m_ptPos[1], TRUE);
    POINT size = ScalePoint(reinterpret_cast<const POINT&>(m_size[1]), TRUE);
    rc = MakeRectSize(pos, size);
    CSurface_FillRectColor(m_pFrameSprite, &rc, 0xFF00FF);
    m_pFrameSprite->LoadG1TEx("Plaza.dk4", 6, &rc, NULL, 0, 0);

    RECT rcArea = ScaleRect(MakeRectSize(m_ptPos[0], reinterpret_cast<const POINT&>(m_size[0])), TRUE);
    int nStyle = GetCultureStyle();
    m_pBgSprite = new CSurfaceSprite;
    m_pBgSprite->LoadFromFile("Plaza.dk4", nStyle + 8, 0, 0);
    CSurfaceBase_SetColorKeyPoint(m_pBgSprite, &c_ptZero2, -1);
    m_pBgSprite->Attach(rcArea, nPriority + 2, NULL);

    m_pFgSprite = new CSurfaceSprite;
    m_pFgSprite->LoadFromFile("Plaza.dk4", 7, 0, 0);
    CSurfaceBase_SetColorKeyPoint(m_pFgSprite, &c_ptZero2, -1);
    m_pFgSprite->Attach(rcArea, nPriority + 16, NULL);

    int nCharaId = PersonIDToCharaID(GetPlayerPersonIDLocal());
    m_pHeroChara = new CCharacter;
    m_pHeroChara->Create(nCharaId, nPriority + 4);
    m_pHeroChara->ShowAt(ScalePoint(AS_PT(MakeSize(0x4BC, 0x1F4)), TRUE));

    m_pSylphid = new CPlazaSylphid(pPlazaView, this);
    m_pSylphid->Create();

    m_pNpcButton = new CCharacterPushButton;
    return TRUE;
}

// FUNCTION: DK4HD 0x14016f900
void CPlazaScreen::Release() {
    if (m_pFrameSprite) {
        m_pFrameSprite->Release();
        m_pFrameSprite->Detach();
        delete m_pFrameSprite;
        m_pFrameSprite = NULL;
    }
    if (m_pBgSprite) {
        m_pBgSprite->Release();
        m_pBgSprite->Detach();
        delete m_pBgSprite;
        m_pBgSprite = NULL;
    }
    if (m_pFgSprite) {
        m_pFgSprite->Release();
        m_pFgSprite->Detach();
        delete m_pFgSprite;
        m_pFgSprite = NULL;
    }
    if (m_pHeroChara) {
        m_pHeroChara->Destroy();
        delete m_pHeroChara;
        m_pHeroChara = NULL;
    }
    if (m_pAdmanChara) {
        m_pAdmanChara->Destroy();
        delete m_pAdmanChara;
        m_pAdmanChara = NULL;
    }
    if (m_pNpcButton) {
        m_pNpcButton->Release();
        delete m_pNpcButton;
        m_pNpcButton = NULL;
    }
    if (m_pSylphid) {
        m_pSylphid->Release();
        delete m_pSylphid;
        m_pSylphid = NULL;
    }
}

// FUNCTION: DK4HD 0x140171330
void CPlazaScreen::MoveDuelCharacters(CCharacter* pChara, CCharacterPushButton* pBtn) {
    g_ViewManager.SetLocked(TRUE);

    POINT end[2] = {
        ScalePoint({ 0x249, 0x1F4 }, TRUE),
        ScalePoint({ 0x219, 0x1F4 }, TRUE)
    };

    POINT start[2];
    start[0] = pChara->GetPos();
    start[1] = pBtn->CModelFlatSprite::GetPos();

    pChara->SetAction(0x12);
    pBtn->SetAction(0x12);
    pChara->SetFlip((start[0].x < end[0].x) ? 1 : 0);
    pBtn->SetFlip((start[1].x < end[1].x) ? 1 : 0);

    int nSteps = 15;
    for (int i = 0; i <= nSteps; i++) {
        pChara->ShowAt(LerpPoint(start[0], end[0], i, nSteps));
        pChara->ForceNextFrame();

        pBtn->Move(LerpPoint(start[1], end[1], i, nSteps));
        pBtn->ForceNextFrame();

        g_ViewManager.PumpMessage();
    }

    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x140171950
void CPlazaScreen::MoveHero(const POINT& start, const POINT& end, int nSteps) {
    int nFlip = (start.x < end.x) ? 1 : 0;
    if (start.x == end.x) {
        nFlip = static_cast<CCharacter*>(m_pHeroChara)->GetFlip();
    }
    LoadHeroWalkSurface(nFlip);
    MoveCharacter(m_pHeroChara, start, end, nSteps);
}

// FUNCTION: DK4HD 0x140171710
void CPlazaScreen::MoveHeroToCenter() {
    POINT center = GetShopBasePos(0);
    center.y = 0x1F4;
    center = ScalePoint(center, TRUE);

    POINT start = m_pHeroChara->GetPos();
    POINT end = start;
    if (start.y != center.y) {
        end.y = ScaleInt(0x1F4, TRUE);
        MoveHero(start, end, 7);
        SortPriority();
        start = end;
    }
    if (start != center) {
        MoveHero(start, center, 7);
    }
    m_pHeroChara->SetAction(0);
}

// FUNCTION: DK4HD 0x140171a30
void CPlazaScreen::MoveHeroToNpc(CCharacterPushButton* pBtn) {
    SPlazaSpecialNpc* pNpc = m_pSylphid->GetSpecialNpc();
    int nSavedDir = pNpc->m_nDir;
    pNpc->m_nDir = 4;
    pBtn->SetAction(0);

    POINT end = pBtn->CModelFlatSprite::GetPos();
    if (nSavedDir == 1) {
        end.x += 24;
    } else {
        end.x -= 24;
    }

    POINT start = m_pHeroChara->GetPos();
    if (start.y != end.y) {
        POINT pos = start;
        pos.y = end.y;
        MoveHero(start, pos, 7);
        start = pos;
    }
    MoveHero(start, end, 7);
    m_pHeroChara->SetFlip((nSavedDir == 3) ? 1 : 0);
    m_pHeroChara->SetAction(0);
}

// FUNCTION: DK4HD 0x140171c10
void CPlazaScreen::MoveHeroOut() {
    POINT start = m_pHeroChara->GetPos();
    POINT end = AS_PT(MakeSize(start.x, ScaleInt(0x1F4, TRUE)));
    if (start != end) {
        MoveHero(start, end, 7);
    }
    SortPriority();
    start = m_pHeroChara->GetPos();
    end = ScalePoint(AS_PT(MakeSize(-112, 0x1F4)), TRUE);
    MoveHero(start, end, 7);
}

// FUNCTION: DK4HD 0x140171f30
void CPlazaScreen::MoveHeroToShop(int nShopIdx) {
    POINT pos = GetShopBasePos(nShopIdx);
    pos.y = 0x1D1;
    pos = ScalePoint(pos, TRUE);

    POINT start = m_pHeroChara->GetPos();
    POINT end = start;
    if (pos != start) {
        end.y = ScaleInt(0x1F4, TRUE);
        if (start != end) {
            MoveHero(start, end, 7);
        }
        SortPriority();
        start = m_pHeroChara->GetPos();
        end = AS_PT(MakeSize(pos.x, ScaleInt(0x1F4, TRUE)));
        if (start != end) {
            MoveHero(start, end, 15);
        }
        start = m_pHeroChara->GetPos();
        end = AS_PT(MakeSize(pos.x, ScaleInt(0x1D1, TRUE)));
        MoveHero(start, end, 7);
        SortPriority();
        m_pHeroChara->SetAction(0);
    }
}

// FUNCTION: DK4HD 0x14016ce50
CPlazaSylphid::CPlazaSylphid(CPlazaView* pPlazaView, CPlazaScreen* pPlazaScreen)
    : m_pPlazaView(pPlazaView), m_pPlazaScreen(pPlazaScreen), m_bWalkable(TRUE), m_bAllowNpc(FALSE) {
    m_nNpcCount = 0;
    for (int i = 0; i < 10; i++) {
        m_aCitizen[i].m_nWait = 0;
    }
}

// FUNCTION: DK4HD 0x14016cf90
CPlazaSylphid::~CPlazaSylphid() {
}

// FUNCTION: DK4HD 0x14016bc50
void CPlazaSylphid::SetAllowNpc(BOOL bAllow) {
    m_bAllowNpc = bAllow;
}

// FUNCTION: DK4HD 0x140168bc0
SPlazaSpecialNpc* CPlazaSylphid::GetSpecialNpc() {
    return &m_SpecialNpc;
}

// FUNCTION: DK4HD 0x140170f20
CCharacterManager* CPlazaSylphid::GetCharacterManager() {
    return &m_CharaManager;
}

// FUNCTION: DK4HD 0x140170f40
int CPlazaSylphid::GetNpcCount() const {
    return m_nNpcCount;
}

// FUNCTION: DK4HD 0x1401710e0
static CFleet* GetPlayerFleet2() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x140170f60
static int GetNpcPersonId(int nCharaId) {
    int nPersonId = 0x59;
    CTown* pTown = GetCurrentTown();
    if (pTown) {
        switch (nCharaId) {
        case 0x33:
            if (GetCrtRandMod(5)) {
                nPersonId = ((CPerson*)pTown->GetGuildPerson(0x0D))->GetID();
            } else {
                nPersonId = 0xB2;
            }
            break;
        case 0x34: {
            const SBarmaid* pBarmaid = FindBarmaidByTown(pTown->GetID());
            if (pBarmaid && GetCrtRandMod(3) == 0) {
                nPersonId = pBarmaid->GetPersonID();
            } else {
                nPersonId = ((CPerson*)pTown->GetGuildPerson(8))->GetID();
            }
            break;
        }
        case 0x31:
            nPersonId = fn_1400f0ed0(GetPlayerFleet2());
            break;
        case 0x32:
            nPersonId = GetCabinTitleMsgId(pTown->GetCultureID());
            break;
        }
    }
    return nPersonId;
}

// FUNCTION: DK4HD 0x140171140
void CPlazaSylphid::Create() {
    m_nNpcCount = m_pPlazaView->GetShopCount();
    switch (GetCurrentTown()->GetState()) {
    case 1:
    case 2:
        m_bWalkable = FALSE;
        break;
    }
    if (GetCurrentTown()->GetFashionCount() > 0) {
        m_nNpcCount = 10;
    }

    m_CharaManager.Create(m_nNpcCount);
    for (int i = 0; i < m_nNpcCount; i++) {
        if (m_bWalkable) {
            InitCitizen(i);
            CCharacter* pChara = m_CharaManager.GetCharacterByIndex(i);
            POINT pos = pChara->GetPos();
            if (pos.y == m_aCitizen[i].m_ptTarget.y) {
                pos.x = GetCrtRandMod(ScaleInt(0x4BC, TRUE));
                pChara->ShowAt(pos);
            }
        } else {
            InitSickCitizen(i);
        }
    }
    Register();
}

// FUNCTION: DK4HD 0x1401728e0
void CPlazaSylphid::Release() {
    m_CharaManager.Destroy();
    Unregister();
}

// FUNCTION: DK4HD 0x14016d300
void CPlazaSylphid::PlayStateReaction(BOOL bPlaySound) {
    int nAction = 0;
    switch (GetCurrentTown()->GetState()) {
    case 1:
        nAction = bPlaySound ? 0x1B : 0x1C;
        break;
    case 2:
        nAction = bPlaySound ? 0x19 : 0x1A;
        break;
    default:
        return;
    }

    CCharacter* pChara = NULL;
    int i;
    for (i = 0; i < m_nNpcCount; i++) {
        pChara = m_CharaManager.GetCharacterByIndex(i);
        pChara->SetAction(nAction);
        pChara->Restart();
    }

    g_ViewManager.SetLocked(TRUE);
    pChara = m_CharaManager.GetCharacterByIndex(0);
    int nTotalFrames = pChara->GetFrameCount() * AnimeSprite_GetFrameInterval(pChara);
    for (i = 0; i < nTotalFrames; i++) {
        g_ViewManager.PumpMessage();
    }
    m_bWalkable = bPlaySound;
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x14016f010
void CPlazaSylphid::SpawnSpecialNpc() {
    m_SpecialNpc.m_bTalked = FALSE;
    POINT start;
    if (GetCrtRandMod(2) == 0) {
        m_SpecialNpc.m_nDir = 3;
        start = AS_PT(MakeSize(0x4BC, 0x1F4));
    } else {
        m_SpecialNpc.m_nDir = 1;
        start = AS_PT(MakeSize(-112, 0x1F4));
    }
    start = ScalePoint(start, TRUE);

    const int aeCharacter[4] = { 0x33, 0x34, 0x31, 0x32 };
    int nCharaId = aeCharacter[GetCrtRandMod(4)];
    m_SpecialNpc.m_nPersonId = GetNpcPersonId(nCharaId);

    CCharacterPushButton* pBtn = m_pPlazaView->GetNpcButton();
    pBtn->Create(start, nCharaId, 4, 10, m_pPlazaView);
    pBtn->SetAction(0x12);
    pBtn->SetFlip((m_SpecialNpc.m_nDir == 1) ? 1 : 0);
    pBtn->Open();
    m_pPlazaScreen->SortPriority();
}

// FUNCTION: DK4HD 0x14016f2e0
void CPlazaSylphid::InitSickCitizen(int nIndex) {
    int nAction = (GetCurrentTown()->GetState() == 1) ? 0x1C : 0x1A;
    m_aCitizen[nIndex].m_nDir = 4;

    int nShopIdx = nIndex + 1;
    if (nShopIdx >= 5) {
        nShopIdx = 0;
    }
    POINT start = GetShopBasePos(nShopIdx);
    if (nIndex % 2 == 0 && GetCrtRandMod(4)) {
        start.x += GetCrtRandMod(20) + 64;
        start.y = 0x1D1 - (GetCrtRandMod(5) * GetCrtRandMod(2) == 0 ? -1 : 1);
    } else {
        start.x += GetCrtRandMod(160);
        start.y = GetCrtRandMod(10) + 0x212;
    }
    start = ScalePoint(start, TRUE);
    m_aCitizen[nIndex].m_ptTarget = start;
    m_aCitizen[nIndex].m_nWait = 0;

    CCharacter* pChara = m_CharaManager.CreateAt(nIndex, GetCrtRandMod(2) ? 0x33 : 0x34, 4);
    pChara->SetAction(nAction);
    pChara->Pause();
    pChara->SetFlip((start.x < ScaleInt(0x269, TRUE)) ? 1 : 0);
    pChara->ShowAt(start);
}

// FUNCTION: DK4HD 0x14016f5f0
void CPlazaSylphid::InitCitizen(int nIndex) {
    int nCharaId = GetCrtRandMod(2) ? 0x33 : 0x34;
    int nDir = GetCrtRandMod(2) ? 3 : 1;
    m_aCitizen[nIndex].m_nDir = nDir;

    POINT start;
    start.x = (nDir == 3) ? 0x4BC : -112;
    start.y = GetCrtRandMod(100) + 0x1DB;

    POINT end;
    if (GetCrtRandMod(3) == 0) {
        end = GetShopBasePos(GetCrtRandMod(m_pPlazaView->GetShopCount()));
        end.y = 0x1D1;
    } else {
        end.x = (nDir == 3) ? -112 : 0x4BC;
        end.y = start.y;
    }

    start = ScalePoint(start, TRUE);
    end = ScalePoint(end, TRUE);
    m_aCitizen[nIndex].m_ptTarget = end;
    m_aCitizen[nIndex].m_nWait = 0;

    CCharacter* pChara = m_CharaManager.CreateAt(nIndex, nCharaId, 4);
    pChara->SetAction(0x12);
    pChara->SetFlip((nDir == 1) ? 1 : 0);
    pChara->ShowAt(start);
}

// FUNCTION: DK4HD 0x14016ff50
void CPlazaSylphid::UpdateSpecialNpc() {
    CCharacterPushButton* pBtn = m_pPlazaView->GetNpcButton();
    if (!pBtn->GetParent()) {
        if (m_bAllowNpc && GetCrtRandMod(1000) == 0) {
            SpawnSpecialNpc();
        }
        return;
    }

    CPoint pos = pBtn->GetPos();
    switch (m_SpecialNpc.m_nDir) {
    case 1:
        pos.x += 4;
        break;
    case 3:
        pos.x -= 4;
        break;
    case 4:
        return;
    }

    if (pos.x <= ScaleInt(-112, TRUE) || pos.x >= ScaleInt(0x4BC, TRUE)) {
        pBtn->Close();
        pBtn->Release();
    } else {
        pBtn->Move(pos);
        pBtn->ForceNextFrame();
    }
}

// FUNCTION: DK4HD 0x1401701b0
void CPlazaSylphid::Update() {
    BOOL bSort = FALSE;
    for (int i = 0; i < m_nNpcCount; i++) {
        CCharacter* pChara = m_CharaManager.GetCharacterByIndex(i);
        if (pChara) {
            if (m_aCitizen[i].m_nDir == 4) {
                continue;
            }
            if (m_aCitizen[i].m_nWait > 0) {
                if (--m_aCitizen[i].m_nWait <= 0) {
                    pChara->Resume();
                }
                continue;
            }

            POINT pos = pChara->GetPos();
            POINT end = m_aCitizen[i].m_ptTarget;
            switch (m_aCitizen[i].m_nDir) {
            case 0:
                pos.y -= 2;
                if (pos.y < end.y) {
                    pos.y = end.y;
                    m_aCitizen[i].m_nWait = GetCrtRandMod(10) + 10;
                    m_aCitizen[i].m_nDir = 2;
                    m_aCitizen[i].m_ptTarget.x = GetCrtRandMod(2) ? -112 : 0x4BC;
                    m_aCitizen[i].m_ptTarget.y = 0x1F4;
                    m_aCitizen[i].m_ptTarget = ScalePoint(m_aCitizen[i].m_ptTarget, TRUE);
                    pChara->Pause();
                    bSort = TRUE;
                }
                break;
            case 1:
                pos.x += 2;
                if (pos.x > end.x) {
                    m_aCitizen[i].m_nDir = (pos.y < end.y) ? 2 : 0;
                }
                break;
            case 2:
                pos.y += 2;
                if (pos.y > end.y) {
                    pos.y = end.y;
                    m_aCitizen[i].m_nDir = (pos.x > end.x) ? 3 : 1;
                    pChara->SetFlip((m_aCitizen[i].m_nDir == 1) ? 1 : 0);
                    bSort = TRUE;
                }
                break;
            case 3:
                pos.x -= 2;
                if (pos.x < end.x) {
                    m_aCitizen[i].m_nDir = (pos.y < end.y) ? 2 : 0;
                }
                break;
            }

            if (pos.x <= ScaleInt(-112, TRUE) || pos.x >= ScaleInt(0x4BC, TRUE)) {
                InitCitizen(i);
                m_aCitizen[i].m_nWait = GetCrtRandMod(20);
                bSort = TRUE;
            } else {
                pChara->ShowAt(pos);
                pChara->ForceNextFrame();
            }
        }
    }

    if (m_bAllowNpc) {
        UpdateSpecialNpc();
    }
    if (bSort) {
        m_pPlazaScreen->SortPriority();
    }
}

// FUNCTION: DK4HD 0x1401707a0
void CPlazaSylphid::GatherCitizens(const POINT* pTargets, BOOL bHalf) {
    int i;
    POINT astart[10];
    CCharacter* apCharacter[10];
    int nCount = m_nNpcCount;
    if (bHalf) {
        nCount = MaxInt(1, nCount / 2);
    }

    for (i = 0; i < nCount; i++) {
        apCharacter[i] = m_CharaManager.GetCharacterByIndex(i);
        astart[i] = apCharacter[i]->GetPos();
        apCharacter[i]->SetAction(0x12);
        apCharacter[i]->SetFlip((astart[i].x < pTargets[i].x) ? 1 : 0);
        m_aCitizen[i].m_nDir = 4;
        m_aCitizen[i].m_nWait = GetCrtRandMod(15) + 1;
    }

    for (int step = 0; step <= 15; step++) {
        for (i = 0; i < nCount; i++) {
            apCharacter[i]->ShowAt(LerpPoint(astart[i], pTargets[i], step, 15));
            apCharacter[i]->ForceNextFrame();
        }
        g_DisplayManager.Update();
    }

    for (i = 0; i < nCount; i++) {
        apCharacter[i]->SetFlip((i % 2) ? 0 : 1);
        apCharacter[i]->Pause();
    }
    g_DisplayManager.Update();
    m_pPlazaScreen->SortPriority();
}

// FUNCTION: DK4HD 0x140170ba0
const POINT* CPlazaSylphid::GetGatherPositions() {
    const int nCenterX = 0x233;
    static const POINT s_aPos[10] = {
        ScalePoint({ nCenterX - 0x24, 0x1EC }, TRUE),
        ScalePoint({ nCenterX + 0x28, 0x200 }, TRUE),
        ScalePoint({ nCenterX - 0x2C, 0x200 }, TRUE),
        ScalePoint({ nCenterX + 0x20, 0x1E4 }, TRUE),
        ScalePoint({ nCenterX - 0x14, 0x1E0 }, TRUE),
        ScalePoint({ nCenterX + 0x14, 0x1CC }, TRUE),
        ScalePoint({ nCenterX - 0x4C, 0x1F4 }, TRUE),
        ScalePoint({ nCenterX + 0x24, 0x21C }, TRUE),
        ScalePoint({ nCenterX - 0x14, 0x212 }, TRUE),
        ScalePoint({ nCenterX + 0x46, 0x1D6 }, TRUE),
    };
    return s_aPos;
}

// FUNCTION: DK4HD 0x140171890
void CPlazaSylphid::GatherAll() {
    if (!m_bWalkable) {
        return;
    }
    GatherCitizens(GetGatherPositions(), FALSE);
}

// FUNCTION: DK4HD 0x1401718f0
void CPlazaSylphid::GatherHalf() {
    if (!m_bWalkable) {
        return;
    }
    GatherCitizens(GetGatherPositions(), TRUE);
}

// FUNCTION: DK4HD 0x140171d80
void CPlazaSylphid::DisperseCitizens() {
    if (!m_bWalkable) {
        return;
    }
    for (int i = 0; i < m_nNpcCount; i++) {
        int nDir = GetCrtRandMod(2) ? 3 : 1;
        m_aCitizen[i].m_nDir = nDir;
        CCharacter* pChara = m_CharaManager.GetCharacterByIndex(i);
        pChara->SetAction(0x12);
        pChara->SetFlip((nDir == 1) ? 1 : 0);
        POINT pos = pChara->GetPos();
        pos.x = ScaleInt((nDir == 3) ? -112 : 0x4BC, TRUE);
        m_aCitizen[i].m_ptTarget = pos;
    }
}

// FUNCTION: DK4HD 0x1401721d0
void CPlazaSylphid::GatherForDuel() {
    if (!m_bWalkable) {
        return;
    }
    int nCenterX = 0x233;
    POINT aend[10] = {
        { nCenterX - 0x40, 0x1E9 },
        { nCenterX + 0x40, 0x1E1 },
        { nCenterX + 0x80, 0x1E9 },
        { nCenterX - 0x80, 0x1E1 },
        { nCenterX - 0xA0, 0x1F9 },
        { nCenterX + 0xA0, 0x1FC },
        { nCenterX - 0xC0, 0x204 },
        { nCenterX + 0xC0, 0x21C },
        { nCenterX - 0xE0, 0x20C },
        { nCenterX + 0xE0, 0x20C },
    };
    nCenterX = ScaleInt(nCenterX, TRUE);
    for (int i = 0; i < 10; i++) {
        aend[i] = ScalePoint(aend[i], TRUE);
    }
    GatherCitizens(aend, FALSE);
    for (int i = 0; i < m_nNpcCount; i++) {
        CCharacter* pChara = m_CharaManager.GetCharacterByIndex(i);
        pChara->SetAction(0x1D);
        pChara->SetFlip((aend[i].x < nCenterX) ? 1 : 0);
    }
}

// FUNCTION: DK4HD 0x140172520
void CPlazaSylphid::GatherForAdman() {
    if (!m_bWalkable) {
        return;
    }
    const int nCenterX = 0x201;
    POINT apos[10] = {
        ScalePoint({ nCenterX - 0x2C, 0x203 }, TRUE),
        ScalePoint({ nCenterX + 0x3C, 0x203 }, TRUE),
        ScalePoint({ nCenterX - 0x18, 0x1E0 }, TRUE),
        ScalePoint({ nCenterX + 0x34, 0x1E5 }, TRUE),
        ScalePoint({ nCenterX - 0x28, 0x1E5 }, TRUE),
        ScalePoint({ nCenterX + 0x14, 0x1D6 }, TRUE),
        ScalePoint({ nCenterX - 0x4C, 0x1F4 }, TRUE),
        ScalePoint({ nCenterX + 0x24, 0x21C }, TRUE),
        ScalePoint({ nCenterX - 0x14, 0x212 }, TRUE),
        ScalePoint({ nCenterX + 0x46, 0x1E0 }, TRUE),
    };
    GatherCitizens(apos, FALSE);
}

#pragma warning(pop)
