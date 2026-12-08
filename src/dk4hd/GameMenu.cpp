#include "Base/UiLayout.h"

static const POINT s_basePanelPosition = { 652, 656 };
// GLOBAL: DK4HD 0x144298e98
static const POINT s_panelPosition = ScalePoint(s_basePanelPosition, TRUE);

#include "GameMenu.h"

#include "Base/Config.h"
#include "Base/D3DManager.h"
#include "Base/Surface.h"
#include "Base/SurfaceSprite.h"
#include "Base/TextArea.h"
#include "Dk4Game.h"
#include "SaveDataFile.h"
#include "ScreenEffect.h"
#include "SelectScenario.h"
#include "ViewManager.h"

#pragma warning(disable: 4250) // inherits via dominance

// =========================================================================
// Local enums & forward declarations (avoid conflicting headers)
// =========================================================================

enum EPerson {
    INVALID_PERSON = 0xEC,
};

enum EFleet {
    FLEET_MIN = 0,
    NUM_FLEET = 0x45,
};

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    NUM_FLEETSHIP = 5,
};

enum EItem {
    ITEM_MIN = 0,
    NUM_ITEM = 0xE7,
    INVALID_ITEM = 0xE8,
};

enum EItemKind {
    ITEMKIND_MIN = 0,
    ITEMKIND_COUNT = 13,
};

enum EItemOwnerType {
    ITEMOWNER_PLAYER = 0,
};

enum ECabinKind {
    CABINKIND_MAST = 0,
};

enum ERequest {
    REQUEST_MIN = 0,
};

enum EPersonEquip {
    PERSONEQUIP_MIN = 0,
    NUM_PERSONEQUIP = 5,
};

enum EShip {
    SHIP_MIN = 0,
    SHIP_PLAYER_END = 0x64,
};

enum ETown {
    TOWN_MIN = 0,
    NUM_TOWN = 0x61,
    INVALID_TOWN = 0x62,
};

enum ESeaArea {
    NUM_SEAAREA = 7,
    SEAAREA_CURRENT = 8,
};

struct SSpriteScreenState {
    SSpriteScreenState(BOOL bForceFull, BOOL bFillBg, DWORD dwBgColor);      // 0x140043c40
    virtual ~SSpriteScreenState();                                           // 0x140043f40

    BOOL m_bForceFullUpdate; // +0x08
    BOOL m_bFillBg;          // +0x0C
    DWORD m_dwBgColor;       // +0x10
};
static_assert(sizeof(SSpriteScreenState) == 0x18, "SSpriteScreenState size");

class CDisplayManager : public CD3DManager {
public:
    void PopSpriteScreen();                                                  // 0x140044bf0
    BOOL PushSpriteScreen(const SSpriteScreenState* pState);                 // 0x1400454a0
    CRect GetPrimaryRect();                                                  // 0x140035770
    CSize GetPrimarySize();                                                  // 0x140092900

    uint8_t m_abPad78[0x70];
};
static_assert(sizeof(CDisplayManager) == 0xE8, "CDisplayManager size");

class CSound {
public:
    BOOL IsSePlaying(int nSeId);                                             // 0x140241540
    signed char IsAnyNonLoopSePlaying();                                     // 0x140241750
    void PlayBgm(int nBgmId, int bForce, int bLoop, float fStartPos);        // 0x140241cc0
    void PlaySe(int nSeId, int nType, int nUnk, float fStartPos);            // 0x140241d80
    void StopBgm(int nFadeMs);                                               // 0x140243090
    void StopAllSe();                                                        // 0x140243320
    void StopEnv();                                                          // 0x1402434f0
    int GetCurrentBgm() const;                                               // 0x1400bef30

    uint8_t m_abPad00[0x50];
    int32_t m_nUnk50;                                                        // +0x50
    int32_t m_nUnk54;                                                        // +0x54
};
static_assert(offsetof(CSound, m_nUnk50) == 0x50, "CSound::m_nUnk50");

template <typename T>
struct TByteEnumB {
    uint8_t m_byVal;
    T Get() const;
};

struct SItemCollectFlags {
    uint8_t m_byFlags;
    static uint8_t BitMask(int nBit); // 0x14011bc50
    BOOL Test(int nBit) const;        // 0x14011b720
};

struct SItemOwner {
    SItemOwner(EItemOwnerType nType); // 0x140127080
    virtual ~SItemOwner();            // 0x1401271b0

    int m_eType;                      // +0x08
    int m_nID;                        // +0x0C
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size");

class CObject {
public:
    virtual ~CObject();               // +0x00
    virtual BOOL IsValid() const;     // +0x08
    virtual const char* GetName() const; // +0x10
    virtual BOOL vfunc_18() const;    // +0x18
    virtual BOOL IsActive() const;    // +0x20
};

class CItem : public CObject {
public:
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip); // 0x1401272d0
    ECabinKind GetCabinKind() const;  // 0x1401277d0
    int GetBonus() const;             // 0x140127820
    EItem GetID() const;              // 0x140127a00
    int GetKind() const;              // 0x140127bc0
    const char* GetKindName() const;  // 0x140127c20
    SItemOwner GetOwner() const;      // 0x140127d80
};

class CItemElement {
public:
    int CanPersonEquip(EItem eItem, EPerson ePerson); // 0x140128420
};

class CPlayerPerson {
public:
    const char* GetForceName() const;    // 0x14010a420 (Force.cpp)
    void SetFamilyName(const char* psz); // 0x1401e1050
    void SetFirstName(const char* psz);  // 0x1401e10c0
    void SetForceName(const char* psz);  // 0x1401e1130
    void SetMiddleName(const char* psz); // 0x1401e1270
};

class CPerson : public CObject {
public:
    virtual void vfunc_28();          // +0x28
    virtual void vfunc_30();          // +0x30
    virtual void vfunc_38();          // +0x38
    virtual const char* GetFirstName() const;  // +0x40
    virtual const char* GetFamilyName() const; // +0x48
    virtual const char* GetMiddleName() const; // +0x50
    virtual void vfunc_58();          // +0x58
    virtual BOOL IsHero() const;      // +0x60

    EItem GetEquipItemID(EPersonEquip eSlot) const; // 0x1401c8be0
    BOOL IsInPlayerMainFleet() const; // 0x1401ca500
    BOOL IsQualifiedForCabinWithoutEquip(ECabinKind eCabin, EPersonEquip eSlot) const; // 0x1401ca8f0
};

class CShip : public CObject {
public:
    int GetTownID() const;            // 0x1400a7a80
    int GetFigureHeadItem() const;    // 0x14022ff70
    BOOL IsCaptured() const;          // 0x14011db30

    uint8_t m_abPad08[0x46];          // +0x08..+0x4D
    uint16_t m_wEquipFlags;                // +0x4E
};
static_assert(offsetof(CShip, m_wEquipFlags) == 0x4E, "CShip::m_wEquipFlags");

class CTown : public CObject {
public:
    int GetCultureID() const;         // 0x1402603d0
    BOOL IsDiscovered() const;        // 0x140264660
};

class CPlayerFleetData {
public:
    ECabinKind GetPersonCabinKind(EPerson ePerson); // 0x1401dd530
    int CollectMemberPersons(uint8_t byMask, EPerson* peOut); // 0x1401dddb0
};

class CFleet : public CObject {
public:
    int GetShipIDs(void* paeShip, int bSkipFlagship, int bSkipBusy); // 0x1400f2310 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
    int IsPlayerForce() const;                          // 0x1400f92e0 (Fleet.cpp)
    int GetLeaderPersonId() const;    // 0x1400be480
    CShip* GetShip(EFleetShip eSlot); // 0x1400a7f00
};

class CFleetElement {
public:
    CPlayerFleetData* GetPlayerFleet(); // 0x140084870
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40
};

class CRequest : public CObject {
};

class CTradingItem {
public:
    int GetGoldRoadState() const;     // 0x14011bcd0

    uint8_t m_abPad00[0x18];          // +0x00..+0x17
    int m_nGoldRoadState;             // +0x18
};

class CTradingItemElement {
public:
    CTradingItem* Get(int nId);       // 0x1400bc550
};

class CWorldBasePad {
public:
    uint8_t m_pad00[0x184E8];
};

class CWorld : public CWorldBasePad, public CTradingItemElement {
};

class CWorldData {
public:
    ESeaArea GetCurSeaArea() const;   // 0x14011c100

    uint8_t m_abPad00[0x1E];          // +0x00..+0x1D
    TByteEnumB<ESeaArea> m_ePlayerSeaArea;   // +0x1E
};

struct SCabinKind {
    int GetSkill() const;             // 0x14009bea0 (DeckPersonnel.cpp)
};

struct SPostInfo {
    const char* GetName() const;      // 0x14009bcd0 (DeckPersonnel.cpp)
};

struct FixPersonName {
    const char* pszFirst;             // +0x00
    const char* pszFamily;              // +0x08
    const char* pszMiddle;            // +0x10
};

struct SOldMapData {
    int GetPieceCount();              // 0x14017cc60

    int m_nText1Idx;                  // +0x00
    int m_nText2Idx;                  // +0x04
    int m_nTreasureIdx;               // +0x08
    BOOL m_bCompleted;                // +0x0C
    BOOL m_abPiece[4];                // +0x10
};
static_assert(sizeof(SOldMapData) == 0x20, "SOldMapData size");

class COldMapManager {
public:
    SOldMapData m_aMap[20];           // +0x000
    int m_nDaysUntilNext;             // +0x280
    BOOL m_bHasActiveMap;             // +0x284
    int m_nActiveMapIdx;              // +0x288
    int m_nPieceGetCount;             // +0x28C
};
static_assert(offsetof(COldMapManager, m_nActiveMapIdx) == 0x288, "m_nActiveMapIdx");

class COldMapInfomationView : public CSurfaceSpriteView {
public:
    COldMapInfomationView();          // 0x1401790f0
    virtual ~COldMapInfomationView();

    BOOL Create(int nMapIdx, const BOOL* abPiece, int nPriority, intptr_t nId, CView* pParent); // 0x14017a090

    uint8_t m_abPadB0[0x488];         // +0xB0..+0x537
};
static_assert(sizeof(COldMapInfomationView) == 0x630, "COldMapInfomationView size");

class CGoldRoadInfomationView : public CSurfaceSpriteView {
public:
    CGoldRoadInfomationView();        // 0x1402238c0
    virtual ~CGoldRoadInfomationView();

    BOOL Create(int nPriority);       // 0x140226840

    uint8_t m_abPadB0[0x650];         // +0xB0..+0x6FF
};
static_assert(sizeof(CGoldRoadInfomationView) == 0x7F8, "CGoldRoadInfomationView size");

class CSelectShipPalam {
public:
    CSelectShipPalam(const EShip* paShip, int nCount, CTown* pTown, int nMode); // 0x140113f30

    const EShip* m_paeShip;            // +0x00
    int m_nShipCount;                 // +0x08
    void* m_pFleet;                   // +0x10
    CTown* m_pTown;                   // +0x18
    int m_nMode;                      // +0x20
    int m_nTag;                      // +0x24
};
static_assert(sizeof(CSelectShipPalam) == 0x28, "CSelectShipPalam size");

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...); // 0x140246230
};

class CDk4Mouse {
public:
    void SetState(int nState);        // 0x14003eaa0
    void SetShow(BOOL bShow);         // 0x14011f7a0

    uint8_t m_abPad00[0xA0];          // +0x00..+0x9F
    BOOL m_bVisible;                     // +0xA0
};


struct SPortraitEntry {
    int nPersonId;
    int nExtraCount;
    int nExtraBaseIdx;
};

// =========================================================================
// External globals & functions
// =========================================================================

extern CConfig g_Config;              // 0x144296780
extern CDisplayManager g_DisplayManager; // 0x1442967d0
extern CDk4Game g_Dk4Game;            // 0x1442988f0
extern CSystemData g_SystemData;      // 0x144298eb0
extern COldMapManager g_OldMap;       // 0x14429cc10
extern CScreenEffect g_ScreenEffect;  // 0x14429f040
extern CSound g_Sound;                // 0x14429f990
extern CRingStringBuffer g_RingStringBuffer; // 0x14429fac0
extern CViewManager g_ViewManager;    // 0x1442a9650
extern CWorld g_World;                // 0x1442a9f80

extern const int g_anPersonUnequipCabinMsgTable[]; // 0x140560b20
extern const int g_anHeroUnequipCabinMsgTable[];   // 0x140560c38

extern POINT ScalePoint(POINT pt, BOOL bScale);         // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);            // 0x14002f050
extern CPerson* GetPerson(int nId);                     // 0x14002fdc0
extern RECT MakeRectLTRB(int l, int t, int r, int b);   // 0x1400307c0
extern RECT MakeRectSize(const POINT& pos, const POINT& size); // 0x1400308a0
extern void CView_EndModal(CView* pThis, intptr_t nResult, BOOL bStop); // 0x140031a40
extern void CDisplayManager_ShowSystemCursor(CDisplayManager* pThis); // 0x140032ba0
extern POINT operator/(const SIZE& a, int n);           // 0x140033f30
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor); // 0x140034dc0
extern SIZE GetRectSize(const RECT& rc);                // 0x140035c20
extern SIZE MakeSize(int cx, int cy);                   // 0x1400360c0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0
extern SCabinKind* GetCabinKind(int eCabin);            // 0x140069140
extern int GetCabinPost(int eCabin);                    // 0x140069320
extern CItem* GetItem(int nItemID);                     // 0x14006fe40
extern CPerson* GetPlayerPersonLocal();                 // 0x14009bde0
extern int GetPlayerPersonIDLocal();                    // 0x14009be20
extern CShip* GetShipByID(int eShip);                   // 0x1400a8110
extern CTown* GetTownByID(int eTown);                   // 0x1400a8330
extern CFleet* GetFleet(int eFleet);                    // 0x1400bbb60
extern CRequest* GetRequest(int nId);                   // 0x1400bc3c0
extern void LoadEventCgSurface(CSurfaceBase* pSurf, int nCgId); // 0x1400d4000
extern void Dk4GameSetTitle(CDk4Game* pGame);           // 0x1400e4620
extern const char* GetItemKindName(int nKind);          // 0x140127be0
extern void DeleteDeliverItem(EItem* peItem, int* pnCount); // 0x140130430
extern EItem DoItemInformation(const EItem* peItem, int nItemNum, BOOL bAllowEquip, const POINT* pPos, int nPriority); // 0x140130bd0
extern EItem SelectItem(const EItem* peItem, int nItemNum, int* pnTag, int nMode, int nPriority, int nUnk); // 0x140137090
extern void ShowFleetInformationView(int eFleet, BOOL bAllowCommand, const POINT* pPos, int nPriority); // 0x140104970
extern const char* FormatPersonFullName(const char* pszFirst, const char* pszMiddle, const char* pszFamily); // 0x1401c9700
extern void DoPersonInformation(EPerson* paPerson, int nCount, int nInitIdx, BOOL bAllowCommand, int nPriority); // 0x1401d4c80
extern const SPostInfo* GetPostInfo(int ePost);         // 0x1401ecb10
extern BOOL ShowRequestView(BOOL bConfirm, ERequest eRequest, const POINT* pPos, int nPriority); // 0x1401f1d20
extern int SelectFleet(const int* aeFleet, int nCount, int nPriority); // 0x14021c090
extern void ShowShipList(CSelectShipPalam* pParam);     // 0x14022d2b0
extern char* LongToString(int32_t nValue);              // 0x140246370
extern BOOL InputForceName(CString* pForceName, BOOL bConfirm, int nPriority); // 0x140255870
extern BOOL InputPlayerName(CString* pFirst, CString* pMiddle, CString* pFamily, BOOL bConfirm, int nScenario, int nPriority); // 0x140255a00
extern BOOL ShowVolumePad(int nType, int nPriority);    // 0x140293450
extern void WaitTimeOrTrigger(int nFrames, DWORD* pFlags); // 0x14029f790
extern void WaitInputRelease();                         // 0x14029ff20
extern CFleetElement* GetFleetElement();                // 0x1402a7c30
extern CItemElement* GetItemElement();                  // 0x1402a7e30
extern CWorldData* GetWorldData();                      // 0x1402a8d50
extern const FixPersonName* GetFixPersonName(int nID);  // 0x1402ac5f0

extern const char* GetMessageText(int nMsgId);          // 0x140146410
extern void ShowNarrationMessage(const char* pszFmt, ...); // 0x140147210
extern void ShowNarrationMessageId(int nMsgId, ...);    // 0x1401472a0
extern void ShowPersonMessageTable(CPerson* pPerson, const int* panMsgTable, ...); // 0x1401476c0
extern void ShowHeroMessageTable(const int* panMsgTable, ...); // 0x140147f80
extern BOOL ShowYesNoNarrationId(int nMsgId, ...);      // 0x1401484c0

#define CGame_IsRunning(p) (reinterpret_cast<const CDk4Game*>(p)->IsRunning())
#define GameIsPlaying(p) (reinterpret_cast<const CDk4Game*>(p)->IsPlaying())
#define CSound_GetCurrentBgm(p) ((p)->GetCurrentBgm())
#define GetPlayerPerson GetPlayerPersonLocal
#define GetPlayerPersonId GetPlayerPersonIDLocal
#define GetTown GetTownByID
#define ShowSelectShip(p) ShowShipList(p)

// =========================================================================
// Static tables & state
// =========================================================================

static int s_nInfoMenuSel = 0; // 0x144298ea4
static int s_nOptMenuSel = 0;  // 0x144298ea8
static int s_nSysMenuSel = 0;  // 0x144298eac

static const POINT s_ptZero = { 0, 0 }; // 0x1405528e8
static const SIZE s_szScreen = { 1920, 1080 }; // 0x140552638
static const RECT s_rcScreen = { 0, 0, 1920, 1080 }; // 0x1405529a8

static const SPortraitEntry s_aPortraitTable[70] = {
    { 0, 1, 0 },
    { 1, 1, 1 },
    { 2, 2, 2 },
    { 3, 2, 4 },
    { 4, 1, 6 },
    { 5, 1, 7 },
    { 6, 0, 0 },
    { 7, 0, 0 },
    { 8, 0, 0 },
    { 9, 0, 0 },
    { 10, 1, 8 },
    { 11, 0, 0 },
    { 12, 0, 0 },
    { 13, 0, 0 },
    { 14, 0, 0 },
    { 15, 0, 0 },
    { 16, 0, 0 },
    { 17, 0, 0 },
    { 18, 1, 9 },
    { 19, 0, 0 },
    { 20, 0, 0 },
    { 21, 0, 0 },
    { 22, 0, 0 },
    { 23, 0, 0 },
    { 24, 1, 10 },
    { 25, 0, 0 },
    { 26, 0, 0 },
    { 27, 0, 0 },
    { 28, 0, 0 },
    { 29, 0, 0 },
    { 30, 0, 0 },
    { 31, 0, 0 },
    { 32, 0, 0 },
    { 33, 0, 0 },
    { 34, 0, 0 },
    { 35, 0, 0 },
    { 36, 0, 0 },
    { 37, 0, 0 },
    { 38, 0, 0 },
    { 39, 1, 11 },
    { 40, 0, 0 },
    { 41, 0, 0 },
    { 42, 0, 0 },
    { 43, 0, 0 },
    { 44, 0, 0 },
    { 45, 0, 0 },
    { 46, 0, 0 },
    { 47, 0, 0 },
    { 48, 0, 0 },
    { 49, 0, 0 },
    { 50, 0, 0 },
    { 51, 0, 0 },
    { 52, 0, 0 },
    { 53, 0, 0 },
    { 54, 0, 0 },
    { 55, 0, 0 },
    { 60, 0, 0 },
    { 72, 1, 12 },
    { 86, 0, 0 },
    { 87, 0, 0 },
    { 89, 0, 0 },
    { 90, 0, 0 },
    { 91, 0, 0 },
    { 92, 1, 13 },
    { 93, 0, 0 },
    { 94, 0, 0 },
    { 95, 0, 0 },
    { 96, 0, 0 },
    { 97, 0, 0 },
    { 213, 0, 0 },
};

static const int s_anEndingBgm[7] = { 12, 4, 11, 23, 8, 7, 10 };

static const int s_anEndingCg0[46] = {
    0, 1, 2, 3, 4, 6, 7, 8, 9, 108, 107, 10, 11, 12, 13, 14, 15, 16, 18, 174, 175, 176, 177,
    178, 21, 19, 122, 22, 5, 182, 179, 180, 181, 23, 24, 25, 26, 27, 28, 29, 30, 31, 183, 184, 185, 186
};
static const int s_anEndingCg1[41] = {
    32, 33, 34, 35, 36, 37, 100, 101, 38, 39, 40, 41, 42, 43, 44, 14, 16, 17, 123, 187, 188, 67,
    45, 46, 20, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 189, 190, 191, 192
};
static const int s_anEndingCg2[39] = {
    59, 60, 61, 62, 63, 64, 65, 37, 117, 104, 105, 106, 194, 66, 67, 68, 69, 71, 114, 115, 193,
    205, 70, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 195, 196, 197, 198
};
static const int s_anEndingCg3[38] = {
    84, 85, 86, 87, 131, 200, 201, 88, 109, 89, 90, 91, 99, 202, 203, 204, 92, 124, 132, 102,
    103, 113, 116, 110, 111, 112, 118, 119, 120, 121, 45, 93, 94, 95, 96, 97, 98, 199
};
static const int s_anEndingCg4[45] = {
    334, 335, 281, 292, 283, 282, 284, 285, 286, 287, 293, 247, 288, 271, 290, 248, 291, 266,
    294, 296, 297, 329, 298, 250, 251, 252, 346, 255, 256, 361, 300, 330, 320, 301, 302, 303,
    304, 305, 306, 307, 308, 309, 310, 312, 313
};
static const int s_anEndingCg5[37] = {
    341, 342, 358, 314, 315, 316, 106, 317, 246, 349, 353, 243, 244, 359, 111, 112, 109, 103,
    231, 245, 202, 203, 360, 200, 201, 323, 348, 324, 325, 273, 22, 319, 314, 321, 355, 356, 357
};
static const int s_anEndingCg6[41] = {
    337, 338, 339, 365, 257, 258, 259, 260, 311, 261, 262, 326, 263, 264, 328, 265, 270, 269,
    250, 251, 252, 253, 327, 254, 266, 22, 267, 268, 299, 271, 322, 323, 249, 272, 274, 275,
    276, 277, 278, 279, 280
};

// Forward declarations of internal helpers
int GetDockedShips(EShip* aeShip, ETown eTown);
int GetTownDockedShips(EShip* aeShip, ETown eTown);
int GetInTowShips(EShip* aeShip);
int CollectPlayerItems(EItem* aeItem, BOOL* pbPersonEquip, BOOL* pbFigureHead, uint8_t byFlags);
CFleet* GetPlayerFleet();
CPlayerFleetData* GetPlayerMainFleet();
int GetEnvWaveId(int nEnvIdx);
int FindEnvMusicId(int nWaveId);
BOOL ShowFleetInfoMenu();
BOOL ShowGoldRoadInfo();
BOOL HasAnyGoldRoad();
BOOL ShowItemInfoMenu();
BOOL ShowOldMapInfo();
BOOL ShowPersonInfoMenu();
BOOL ShowShipInfoMenu();
CSurface* LoadPortraitSurface(int nIdx);
void RenameForce();
void RenameHero();
BOOL CompareItems(EItem eA, EItem eB);
void SortItems(EItem* paItems, int nCount);

// =========================================================================
// Inline / COMDAT helpers emitted in GameMenu.cpp
// =========================================================================

// FUNCTION: DK4HD 0x140115290
const char* CString_GetStr(const CString* pThis) {
    return pThis->m_pBuf;
}

// FUNCTION: DK4HD 0x1401152b0
static EFleet& operator++(EFleet& e) {
    e = (EFleet)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x1401152e0
static EFleetShip& operator++(EFleetShip& e) {
    e = (EFleetShip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140115310
static EItem& operator++(EItem& e) {
    e = (EItem)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140115340
static EItemKind& operator++(EItemKind& e) {
    e = (EItemKind)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140115370
static EPersonEquip& operator++(EPersonEquip& e) {
    e = (EPersonEquip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14011cd30
static EScenario& operator++(EScenario& e) {
    e = (EScenario)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14011cd60
static EShip& operator++(EShip& e) {
    e = (EShip)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x14011cd90
static ETown& operator++(ETown& e) {
    e = (ETown)((int)e + 1);
    return e;
}

// FUNCTION: DK4HD 0x140115810
static void CTextArea_AddPos(CTextArea* pThis, int dx, int dy) {
    pThis->m_ptPos.x += dx;
    pThis->m_ptPos.y += dy;
}

// FUNCTION: DK4HD 0x140115d90
static void CDk4Game_SetLoadState(CDk4Game* pThis) {
    pThis->m_eState = 2;
}

// FUNCTION: DK4HD 0x14011a150
static void CSound_SetUnk54(CSound* pThis, int nVal) {
    pThis->m_nUnk54 = nVal;
}

// FUNCTION: DK4HD 0x14011b4f0
static uint16_t CSystemData_GetUnk40(const CSystemData* pThis) {
    return pThis->m_wUnk40;
}

// FUNCTION: DK4HD 0x14011b720
BOOL SItemCollectFlags::Test(int nBit) const {
    return (int)m_byFlags & (int)BitMask(nBit);
}

// FUNCTION: DK4HD 0x14011bc50
uint8_t SItemCollectFlags::BitMask(int nBit) {
    return (uint8_t)(1 << nBit);
}

// FUNCTION: DK4HD 0x14011bca0
CPoint CTextArea::GetPos() const {
    return m_ptPos;
}

// FUNCTION: DK4HD 0x14011bcd0
int CTradingItem::GetGoldRoadState() const {
    return m_nGoldRoadState;
}

// FUNCTION: DK4HD 0x14011bdc0
static BOOL CSystemData_HasExtraPortrait(const CSystemData* pThis, int nIdx) {
    return (int)pThis->m_abPad42[nIdx / 8] & (1 << (nIdx % 8));
}

// FUNCTION: DK4HD 0x14011be50
CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x14011be90
CPlayerFleetData* GetPlayerMainFleet() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x14011bed0
static BOOL CSystemData_HasPortrait(const CSystemData* pThis, int nIdx) {
    return (int)pThis->m_abPortrait[nIdx / 8] & (1 << (nIdx % 8));
}

// FUNCTION: DK4HD 0x14011c100
ESeaArea CWorldData::GetCurSeaArea() const {
    return m_ePlayerSeaArea.Get();
}

// FUNCTION: DK4HD 0x14011db30
BOOL CShip::IsCaptured() const {
    return IsValid() && ((m_wEquipFlags & 0x8000u) > 0);
}

// FUNCTION: DK4HD 0x14011e7a0
static void CSound_SetUnk50(CSound* pThis, int nVal) {
    pThis->m_nUnk50 = nVal;
}

// FUNCTION: DK4HD 0x14011ed00
template <>
EPerson TByteEnumB<EPerson>::Get() const {
    return (EPerson)m_byVal;
}

// FUNCTION: DK4HD 0x14011f4b0
template <>
ESeaArea TByteEnumB<ESeaArea>::Get() const {
    return (ESeaArea)m_byVal;
}

// FUNCTION: DK4HD 0x140120c40
template <>
EShip TByteEnumB<EShip>::Get() const {
    return (EShip)m_byVal;
}

// FUNCTION: DK4HD 0x140120f70
template <>
ETown TByteEnumB<ETown>::Get() const {
    return (ETown)m_byVal;
}

// FUNCTION: DK4HD 0x14011f500
void CDDrawManager_SetMouseState(CDDrawManager* pThis, int nState) {
    if (pThis->m_pMouse != NULL) {
        pThis->m_pMouse->SetState(nState);
    }
}

// FUNCTION: DK4HD 0x14011f560
void CDDrawManager_ShowMouseCursor(CDDrawManager* pThis, BOOL bShow) {
    if (pThis->m_pMouse != NULL) {
        pThis->m_pMouse->SetShow(bShow);
    }
    if (pThis->m_hCursor != NULL) {
        pThis->m_bShowSystemCursor = bShow;
        ::ShowCursor(bShow);
    }
}

// FUNCTION: DK4HD 0x14011f5f0
static void CSystemData_SetExtraPortraitFlag(CSystemData* pThis, int nIdx) {
    pThis->m_abPad42[nIdx / 8] |= 1 << (nIdx % 8);
}

// FUNCTION: DK4HD 0x14011f6b0
void CSystemData_SetPortraitFlag(CSystemData* pThis, int nIdx) {
    pThis->m_abPortrait[nIdx / 8] |= 1 << (nIdx % 8);
}

// FUNCTION: DK4HD 0x14011f7a0
void CDk4Mouse::SetShow(BOOL bShow) {
    m_bVisible = bShow;
}

// FUNCTION: DK4HD 0x140120f90
static void CSound_ResetUnk50(CSound* pThis) {
    pThis->m_nUnk50 = 0x69;
}

// =========================================================================
// CBackupMusic
// =========================================================================

// FUNCTION: DK4HD 0x140113d20
CBackupMusic::CBackupMusic() {
    m_nMusicId = 0x2B;
    m_nMusicId = GetCurrentMusicId();
}

// FUNCTION: DK4HD 0x140114e30
CBackupMusic::~CBackupMusic() {
    if (m_nMusicId != 0x2B) {
        if (m_nMusicId >= 0 && m_nMusicId < 0x18) {
            g_Sound.StopEnv();
            g_Sound.PlayBgm(m_nMusicId, 0, 1, 0.0f);
        } else if (m_nMusicId >= 0x18 && m_nMusicId < 0x2A) {
            g_Sound.StopBgm(0);
            g_Sound.PlaySe(m_nMusicId - 0x18, 2, 1, 0.0f);
        }
    }
    m_nMusicId = 0x2B;
}

// FUNCTION: DK4HD 0x14011bcf0
int CBackupMusic::GetCurrentMusicId() {
    int nResult = 0x2B;
    int nBgm = CSound_GetCurrentBgm(&g_Sound);
    if (nBgm != 0x1B) {
        nResult = nBgm;
    } else {
        const int nCount = 0x14;
        for (int i = 0; i < nCount; i++) {
            int nSe = i + 0x3A;
            if (g_Sound.IsSePlaying(nSe)) {
                nResult = FindEnvMusicId(nSe);
                break;
            }
        }
    }
    return nResult;
}

// =========================================================================
// CEventAnimOP
// =========================================================================

// FUNCTION: DK4HD 0x140113d90
CEventAnimOP::CEventAnimOP() {
    m_nFieldA8 = 1;
    m_nFieldAC = 1;
}

// =========================================================================
// CItemKindMenuData
// =========================================================================

// FUNCTION: DK4HD 0x140113e10
CItemKindMenuData::CItemKindMenuData(const int* paItems, int nCount)
    : CMenuData(NULL) {
    for (EItemKind eItemKind = ITEMKIND_MIN; eItemKind < ITEMKIND_COUNT; ++eItemKind) {
        m_abExist[eItemKind] = FALSE;
    }
    for (int i = 0; i < nCount; i++) {
        m_abExist[GetItem(paItems[i])->GetKind()] = TRUE;
    }
}

// FUNCTION: DK4HD 0x14011b710
int CItemKindMenuData::GetCount() {
    return 15;
}

// FUNCTION: DK4HD 0x14011c370
const char* CItemKindMenuData::GetText(int nIdx) {
    if (nIdx == 0) {
        return "\x91S\x82\xc4";
    } else if (nIdx >= 1 && nIdx < 14) {
        return GetItemKindName(nIdx - 1);
    } else {
        return "\x83L\x83\x83\x83\x93\x83Z\x83\x8b";
    }
}

// FUNCTION: DK4HD 0x14011dbf0
BOOL CItemKindMenuData::IsVisible(int nIdx) {
    if (nIdx >= 1 && nIdx < 14) {
        return m_abExist[nIdx - 1];
    }
    return TRUE;
}

// =========================================================================
// CSelectShipPalam
// =========================================================================

// FUNCTION: DK4HD 0x140113f30
CSelectShipPalam::CSelectShipPalam(const EShip* paShip, int nCount, CTown* pTown, int nMode) {
    m_paeShip = paShip;
    m_nShipCount = nCount;
    m_pFleet = NULL;
    m_pTown = pTown;
    m_nMode = nMode;
    m_nTag = 0;
}

// =========================================================================
// CShowPortrait
// =========================================================================

// FUNCTION: DK4HD 0x140113fc0
CShowPortrait::CShowPortrait() {
    m_nExtraIdx = -1;
    m_pPortraitSprite = NULL;
    m_pFrameSprite = NULL;
}

// FUNCTION: DK4HD 0x140114fb0
CShowPortrait::~CShowPortrait() {
}

// FUNCTION: DK4HD 0x140115db0
BOOL CShowPortrait::Create(int nStart, int nEnd) {
    m_nStartIdx = nStart;
    m_nEndIdx = nEnd - 1;
    m_nCurIdx = nStart;

    CSize sizePrimary = g_DisplayManager.GetPrimarySize();
    BOOL bResult = CSurfaceSpriteView::Create(1, MakeRectSize(s_ptZero, *(const POINT*)&sizePrimary), -1, NULL);
    if (bResult) {
        CSurface_FillRectColor(this, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(this, &s_ptZero, -1);

        POINT pos = ScalePoint(m_aptPos[8], TRUE);
        POINT size = ScalePoint(m_aptSize[8], TRUE);
        RECT rc = MakeRectSize(pos, size);
        CSurface_FillRectColor(this, &rc, 0xFFFFFF);

        m_pPortraitSprite = new CSurfaceSprite;
        m_pPortraitSprite->Create(reinterpret_cast<const CSize*>(&size));
        CSurface_FillRectColor(m_pPortraitSprite, NULL, 0xFF00FF);
        CSurfaceBase_SetColorKeyPoint(m_pPortraitSprite, &s_ptZero, -1);
        m_pPortraitSprite->Attach(rc, 1, NULL);

        pos = ScalePoint(m_aptPos[9], TRUE);
        size = ScalePoint(m_aptSize[9], TRUE);
        rc = MakeRectSize(pos, size);

        m_pFrameSprite = new CSurfaceSprite;
        m_pFrameSprite->Create(reinterpret_cast<const CSize*>(&size));
        m_pFrameSprite->Attach(rc, 0x191, NULL);
        m_pFrameSprite->LoadG1TEx("FirstGrp.dk4", 1, NULL, NULL, 0, 0);

        CStandardGraphicalButton* pPrevBtn = new CStandardGraphicalButton;
        pos = ScalePoint(m_aptPos[3], TRUE);
        size = ScalePoint(m_aptSize[3], TRUE);
        pPrevBtn->Create(1, MakeRectSize(pos, size), 0, this, "InfoBox.dk4", 0x59, NULL, TRUE, NULL, FALSE);
        pPrevBtn->Open();

        CStandardGraphicalButton* pNextBtn = new CStandardGraphicalButton;
        pos = ScalePoint(m_aptPos[4], TRUE);
        size = ScalePoint(m_aptSize[4], TRUE);
        pNextBtn->Create(1, MakeRectSize(pos, size), 1, this, "InfoBox.dk4", 0x5C, NULL, TRUE, NULL, FALSE);
        pNextBtn->Open();

        CStandardGraphicalButton* pExtraBtn;
        pos = ScalePoint(m_aptPos[2], TRUE);
        size = ScalePoint(m_aptSize[2], TRUE);
        SIZE sizeFont = { 12, 30 };

        pExtraBtn = new CStandardGraphicalButton;
        pExtraBtn->Create(1, MakeRectSize(pos, size), 3, this, "InfoBox.dk4", 0x32,
            "\x83v\x83\x8d\x83t\x83""B\x81[\x83\x8b\x95\\\x8e\xa6", TRUE, &sizeFont, FALSE);

        pExtraBtn = new CStandardGraphicalButton;
        pExtraBtn->Create(1, MakeRectSize(pos, size), 4, this, "InfoBox.dk4", 0x32,
            "\x83G\x83N\x83X\x83g\x83\x89\x83t\x83H\x83g", TRUE, &sizeFont, FALSE);

        pExtraBtn = new CStandardGraphicalButton;
        pExtraBtn->Create(1, MakeRectSize(pos, size), 5, this, "InfoBox.dk4", 0x32,
            "\x95\\\x8e\xa6\x90\xd8\x91\xd6", TRUE, NULL, FALSE);

        CStandardGraphicalButton* pCloseBtn = new CStandardGraphicalButton;
        pos = ScalePoint(m_aptPos[1], TRUE);
        size = ScalePoint(m_aptSize[1], TRUE);
        pCloseBtn->Create(1, MakeRectSize(pos, size), 2, this, "InfoBox.dk4", 0x32,
            "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, FALSE);
        pCloseBtn->Open();

        DrawPortrait();
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140119130
void CShowPortrait::Release() {
    if (m_pPortraitSprite != NULL) {
        m_pPortraitSprite->Release();
        m_pPortraitSprite->Detach();
        delete m_pPortraitSprite;
        m_pPortraitSprite = NULL;
    }
    if (m_pFrameSprite != NULL) {
        m_pFrameSprite->Release();
        m_pFrameSprite->Detach();
        delete m_pFrameSprite;
        m_pFrameSprite = NULL;
    }
    DestroyChildren();
    CSurfaceSpriteView::Release();
}

// FUNCTION: DK4HD 0x1401193b0
void CShowPortrait::DrawPortrait() {
    int nCurIdx = m_nCurIdx;
    const SPortraitEntry* pEntry = &s_aPortraitTable[nCurIdx];

    if (!CSystemData_HasPortrait(&g_SystemData, nCurIdx)) {
        GetChild(3)->Open();
        GetChild(4)->Close();
        GetChild(5)->Close();
    } else if (pEntry->nExtraCount > 0) {
        if (!CSystemData_HasExtraPortrait(&g_SystemData, nCurIdx)) {
            GetChild(3)->Close();
            GetChild(4)->Open();
            GetChild(5)->Close();
        } else {
            GetChild(3)->Close();
            GetChild(4)->Close();
            GetChild(5)->Open();
        }
    } else {
        GetChild(3)->Close();
        GetChild(4)->Close();
        GetChild(5)->Close();
    }

    CSurface* pSurf = NULL;
    if (m_nExtraIdx >= 0 && m_nExtraIdx < pEntry->nExtraCount) {
        pSurf = LoadPortraitSurface(pEntry->nExtraBaseIdx + m_nExtraIdx + 0x46);
    } else {
        m_nExtraIdx = -1;
        pSurf = LoadPortraitSurface(nCurIdx);
    }

    CSurface_FillRectColor(m_pPortraitSprite, NULL, 0xFF00FF);
    m_pPortraitSprite->CopyFrom(pSurf, NULL, NULL);
    if (pSurf != NULL) {
        pSurf->Release();
        delete pSurf;
        pSurf = NULL;
    }

    int nPersonId = pEntry->nPersonId;
    const FixPersonName* pName = GetFixPersonName(nPersonId);

    RECT rc = ScaleRect(MakeRectSize(m_aptPos[0], m_aptSize[0]), TRUE);
    CSurface_FillRectColor(this, &rc, 0xFF00FF);
    LoadG1TEx("InfoBox2.dk4", 0x46, &rc, NULL, 0, 0);

    CSurfaceTextArea cWriter(this);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 20, 40 }, TRUE))));
    rc = ScaleRect(MakeRectSize(m_aptPos[6], m_aptSize[6]), TRUE);
    cWriter.SetRect(rc);
    cWriter.DrawTextCenter(FormatPersonFullName(pName->pszFirst, pName->pszMiddle, pName->pszFamily),
        FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);

    if (CSystemData_HasPortrait(&g_SystemData, nCurIdx)) {
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 16, 32 }, TRUE))));
        rc = ScaleRect(MakeRectSize(m_aptPos[7], m_aptSize[7]), TRUE);
        cWriter.SetRect(rc);
        cWriter.DrawTextCenter(GetMessageText(nCurIdx + 0xFD4),
            FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);

        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 13, 26 }, TRUE))));
        cWriter.SetMargin(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(MakeSize(0, 26))));
        rc = ScaleRect(MakeRectSize(m_aptPos[5], m_aptSize[5]), TRUE);
        cWriter.SetRect(rc);
        cWriter.DrawText(GetMessageText(nCurIdx + 0xF8E), FALSE, NULL);
    }

    cWriter.InitArea();
    Invalidate();
}

// FUNCTION: DK4HD 0x14011a180
void CShowPortrait::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
        if (--m_nCurIdx < m_nStartIdx) {
            m_nCurIdx = m_nEndIdx;
        }
        m_nExtraIdx = -1;
        DrawPortrait();
        break;
    case 1:
        if (++m_nCurIdx > m_nEndIdx) {
            m_nCurIdx = m_nStartIdx;
        }
        m_nExtraIdx = -1;
        DrawPortrait();
        break;
    case 2:
        m_nExtraIdx = -1;
        EndModal(nId, TRUE);
        break;
    case 3:
        if (CSystemData_GetUnk40(&g_SystemData) > 0) {
            if (ShowYesNoNarrationId(0x7E, LongToString(CSystemData_GetUnk40(&g_SystemData)))) {
                CSystemData_SetPortraitFlag(&g_SystemData, m_nCurIdx);
                g_SystemData.SubUnk40(1);
                DrawPortrait();
            }
        } else {
            g_Sound.PlaySe(2, 2, 1, 0.0f);
        }
        break;
    case 4: {
        const SPortraitEntry* pEntry = &s_aPortraitTable[m_nCurIdx];
        int nCost = pEntry->nExtraCount + 1;
        if (pEntry->nExtraCount > 0 && CSystemData_GetUnk40(&g_SystemData) >= nCost) {
            if (ShowYesNoNarrationId(0x7F, LongToString(nCost), LongToString(CSystemData_GetUnk40(&g_SystemData)))) {
                CSystemData_SetExtraPortraitFlag(&g_SystemData, m_nCurIdx);
                g_SystemData.SubUnk40((uint16_t)nCost);
                m_nExtraIdx++;
                DrawPortrait();
            }
        } else {
            g_Sound.PlaySe(2, 2, 1, 0.0f);
        }
        break;
    }
    case 5:
        m_nExtraIdx++;
        DrawPortrait();
        break;
    }
}

// FUNCTION: DK4HD 0x140120690
void CShowPortrait::Show(int nStart, int nEnd) {
    if (Create(nStart, nEnd)) {
        Open();
        Modal(-1);
        Close();
    }
    Release();
}

// =========================================================================
// CSilentButton
// =========================================================================

// FUNCTION: DK4HD 0x14011ec50
void CSilentButton::OnTrigger(const STriggerState* pState) {
    NotifyParent(GetId(), pState);
}

// =========================================================================
// CSoundBoard
// =========================================================================

// FUNCTION: DK4HD 0x140114790
CSoundBoard::CSoundBoard() {
    m_nBgmIdx = 0;
    m_nSeIdx = 0;
    m_bPlaying = FALSE;
    m_pBgBgm = NULL;
    m_pBgSe = NULL;
    m_pBtnStopNormal = NULL;
    m_pBtnStopOver = NULL;
    m_pBtnStopPressed = NULL;
    m_pBtnPlayNormal = NULL;
    m_pBtnPlayOver = NULL;
    m_pBtnPlayPressed = NULL;
}

// FUNCTION: DK4HD 0x140115140
CSoundBoard::~CSoundBoard() {
}

// FUNCTION: DK4HD 0x140115860
void CSoundBoard::ChangeBgm(int nDelta) {
    m_nBgmIdx += nDelta;
    if (m_nBgmIdx < 0) {
        m_nBgmIdx = 0x29;
    } else if (m_nBgmIdx >= 0x2A) {
        m_nBgmIdx = 0;
    }
    DrawBgmTitle();
    if (m_bPlaying) {
        PlayBgm();
    }
}

// FUNCTION: DK4HD 0x140115930
void CSoundBoard::OnPlayBgm() {
    PlayBgm();
    UpdateStopButton();
}

// FUNCTION: DK4HD 0x140115980
void CSoundBoard::ChangeSe(int nDelta) {
    m_nSeIdx += nDelta;
    if (m_nSeIdx < 0) {
        m_nSeIdx = 0x3B;
    } else if (m_nSeIdx >= 0x3C) {
        m_nSeIdx = 0;
    }
    DrawSeNumber();
}

// FUNCTION: DK4HD 0x1401170e0
void CSoundBoard::Create() {
    m_nBgmIdx = 0;
    m_nSeIdx = 0;
    m_bPlaying = FALSE;
    CSound_SetUnk54(&g_Sound, 1);

    POINT pos = ScalePoint(m_aptPos[0], TRUE);
    POINT size = ScalePoint(m_aptSize[0], TRUE);
    BOOL bUnused = TRUE;
    (void)bUnused;
    CSurfaceSpriteView::Create(1, MakeRectSize(pos, size), -1, NULL);

    LoadG1TEx("InfoBox2.dk4", 0x47, NULL, NULL, 0, 0);
    CSurfaceBase_SetColorKeyPoint(this, &s_ptZero, -1);

    m_pBgBgm = new CSurface;
    m_pBgBgm->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(GetBgmRect()))));
    RECT rectBGM = GetBgmRect();
    m_pBgBgm->CopyFrom(this, NULL, &rectBGM);

    m_pBgSe = new CSurface;
    m_pBgSe->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(GetSeRect()))));
    RECT rectSe = GetSeRect();
    m_pBgSe->CopyFrom(this, NULL, &rectSe);

    {
        CSurfaceTextArea cWriter(this);
        cWriter.SetTextColor(0xFFB0E2F5);
        cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 12, 24 }, TRUE))));
        cWriter.SetPos(ScalePoint(m_aptPos[11] - m_aptPos[0], TRUE));
        cWriter.DrawText("\x82""a\x82""f\x82l", FALSE, NULL);
        cWriter.SetPos(ScalePoint(m_aptPos[12] - m_aptPos[0], TRUE));
        cWriter.DrawText("\x82r\x82""d", FALSE, NULL);
    }

    m_pBtnStopNormal = new CSurface;
    m_pBtnStopNormal->LoadFromFile("InfoBox.dk4", 0x11, 0, 0);
    m_pBtnStopOver = new CSurface;
    m_pBtnStopOver->LoadFromFile("InfoBox.dk4", 0x12, 0, 0);
    m_pBtnStopPressed = new CSurface;
    m_pBtnStopPressed->LoadFromFile("InfoBox.dk4", 0x13, 0, 0);
    m_pBtnPlayNormal = new CSurface;
    m_pBtnPlayNormal->LoadFromFile("InfoBox.dk4", 0x14, 0, 0);
    m_pBtnPlayOver = new CSurface;
    m_pBtnPlayOver->LoadFromFile("InfoBox.dk4", 0x15, 0, 0);
    m_pBtnPlayPressed = new CSurface;
    m_pBtnPlayPressed->LoadFromFile("InfoBox.dk4", 0x16, 0, 0);

    POINT sizeButtonFont = ScalePoint(POINT{ 11, 22 }, TRUE);

    CStandardGraphicalButton* pBtn0 = new CStandardGraphicalButton;
    pos = ScalePoint(m_aptPos[5] - m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[5], TRUE);
    pBtn0->Create(1, MakeRectSize(pos, size), 0, this, "InfoBox.dk4", 0x59, NULL, TRUE, NULL, FALSE);
    pBtn0->Open();

    CStandardGraphicalButton* pBtn1 = new CStandardGraphicalButton;
    pos = ScalePoint(m_aptPos[6] - m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[6], TRUE);
    pBtn1->Create(1, MakeRectSize(pos, size), 1, this, "InfoBox.dk4", 0x5C, NULL, TRUE, NULL, FALSE);
    pBtn1->Open();

    CSilentButton* pBtn2 = new CSilentButton;
    pos = ScalePoint(m_aptPos[9] - m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[9], TRUE);
    pBtn2->Create(1, MakeRectSize(pos, size), m_pBtnPlayNormal, m_pBtnPlayOver, m_pBtnPlayPressed,
        2, this, "\x89\x89\x91t", TRUE, reinterpret_cast<const SIZE*>(&sizeButtonFont));
    pBtn2->Open();

    CSilentButton* pBtn3 = new CSilentButton;
    pos = ScalePoint(m_aptPos[10] - m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[10], TRUE);
    pBtn3->Create(1, MakeRectSize(pos, size), m_pBtnStopNormal, m_pBtnStopOver, m_pBtnStopPressed,
        3, this, "\x92\xe2\x8e~", TRUE, reinterpret_cast<const SIZE*>(&sizeButtonFont));
    pBtn3->Open();

    CStandardGraphicalButton* pBtn4 = new CStandardGraphicalButton;
    pos = ScalePoint(m_aptPos[3] - m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[3], TRUE);
    pBtn4->Create(1, MakeRectSize(pos, size), 4, this, "InfoBox.dk4", 0x59, NULL, TRUE, NULL, FALSE);
    pBtn4->Open();

    CStandardGraphicalButton* pBtn5 = new CStandardGraphicalButton;
    pos = ScalePoint(m_aptPos[4] - m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[4], TRUE);
    pBtn5->Create(1, MakeRectSize(pos, size), 5, this, "InfoBox.dk4", 0x5C, NULL, TRUE, NULL, FALSE);
    pBtn5->Open();

    CSilentButton* pBtn6 = new CSilentButton;
    pos = ScalePoint(m_aptPos[8] - m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[8], TRUE);
    pBtn6->Create(1, MakeRectSize(pos, size), m_pBtnPlayNormal, m_pBtnPlayOver, m_pBtnPlayPressed,
        6, this, "\x89\x89\x91t", TRUE, reinterpret_cast<const SIZE*>(&sizeButtonFont));
    pBtn6->Open();

    CStandardGraphicalButton* pBtn7 = new CStandardGraphicalButton;
    pos = ScalePoint(m_aptPos[7] - m_aptPos[0], TRUE);
    size = ScalePoint(m_aptSize[7], TRUE);
    pBtn7->Create(1, MakeRectSize(pos, size), 7, this, "InfoBox.dk4", 0x11,
        "\x95\xc2\x82\xb6\x82\xe9", TRUE, NULL, FALSE);
    pBtn7->Open();

    DrawBgmTitle();
    DrawSeNumber();
    UpdateStopButton();
    Open();
}

// FUNCTION: DK4HD 0x14011a5b0
void CSoundBoard::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    switch (nId) {
    case 0:
        ChangeBgm(-1);
        break;
    case 1:
        ChangeBgm(1);
        break;
    case 4:
        ChangeSe(-1);
        break;
    case 5:
        ChangeSe(1);
        break;
    case 2:
        OnPlayBgm();
        break;
    case 3:
        StopBgm();
        UpdateStopButton();
        break;
    case 6:
        PlaySe();
        break;
    case 7:
        EndModal(0, TRUE);
        break;
    }
}

// FUNCTION: DK4HD 0x14011b350
RECT CSoundBoard::GetBgmRect() {
    POINT pos = ScalePoint(m_aptPos[1] - m_aptPos[0], TRUE);
    POINT size = ScalePoint(m_aptSize[1], TRUE);
    return MakeRectSize(pos, size);
}

// FUNCTION: DK4HD 0x14011bf60
RECT CSoundBoard::GetSeRect() {
    POINT pos = ScalePoint(m_aptPos[2] - m_aptPos[0], TRUE);
    POINT size = ScalePoint(m_aptSize[2], TRUE);
    return MakeRectSize(pos, size);
}

// FUNCTION: DK4HD 0x14011c600
void CSoundBoard::Destroy() {
    Close();
    DestroyChildren();
    CSurfaceSpriteView::Release();

    if (m_pBgBgm != NULL) {
        m_pBgBgm->Release();
        delete m_pBgBgm;
        m_pBgBgm = NULL;
    }
    if (m_pBgSe != NULL) {
        m_pBgSe->Release();
        delete m_pBgSe;
        m_pBgSe = NULL;
    }
    if (m_pBtnStopNormal != NULL) {
        m_pBtnStopNormal->Release();
        delete m_pBtnStopNormal;
        m_pBtnStopNormal = NULL;
    }
    if (m_pBtnStopOver != NULL) {
        m_pBtnStopOver->Release();
        delete m_pBtnStopOver;
        m_pBtnStopOver = NULL;
    }
    if (m_pBtnStopPressed != NULL) {
        m_pBtnStopPressed->Release();
        delete m_pBtnStopPressed;
        m_pBtnStopPressed = NULL;
    }
    if (m_pBtnPlayNormal != NULL) {
        m_pBtnPlayNormal->Release();
        delete m_pBtnPlayNormal;
        m_pBtnPlayNormal = NULL;
    }
    if (m_pBtnPlayOver != NULL) {
        m_pBtnPlayOver->Release();
        delete m_pBtnPlayOver;
        m_pBtnPlayOver = NULL;
    }
    if (m_pBtnPlayPressed != NULL) {
        m_pBtnPlayPressed->Release();
        delete m_pBtnPlayPressed;
        m_pBtnPlayPressed = NULL;
    }

    CSound_SetUnk54(&g_Sound, 0);
    CSound_ResetUnk50(&g_Sound);
}

// FUNCTION: DK4HD 0x14011e7c0
intptr_t CSoundBoard::Modal(intptr_t nDefaultResult) {
    m_nModalResult = nDefaultResult;
    m_bModal = TRUE;
    while (CGame_IsRunning(&g_Dk4Game) && m_bModal) {
        CSilentButton* pBtn = dynamic_cast<CSilentButton*>(GetChild(6));
        pBtn->SetEnabled(!g_Sound.IsAnyNonLoopSePlaying());
        pBtn->UpdateSurface();
        g_ViewManager.PumpMessage();
    }
    return m_nModalResult;
}

// FUNCTION: DK4HD 0x14011ed20
void CSoundBoard::PlayBgm() {
    StopBgm();
    if (m_nBgmIdx >= 0 && m_nBgmIdx < 0x18) {
        g_Sound.PlayBgm(m_nBgmIdx + 2, 0, 1, 0.0f);
        CSound_SetUnk50(&g_Sound, m_nBgmIdx + 2);
    } else if (m_nBgmIdx >= 0x18 && m_nBgmIdx < 0x2A) {
        g_Sound.PlaySe(GetEnvWaveId(m_nBgmIdx - 0x18), 1, 1, 0.0f);
        CSound_SetUnk50(&g_Sound, GetEnvWaveId(m_nBgmIdx - 0x18) + 0x1A);
    }
    m_bPlaying = TRUE;
}

// FUNCTION: DK4HD 0x14011ee90
void CSoundBoard::PlaySe() {
    if (g_Sound.IsAnyNonLoopSePlaying()) {
        return;
    }
    switch (m_nSeIdx) {
    case 0x3A:
        g_Sound.PlaySe(0x47, 2, 1, 0.0f);
        break;
    case 0x3B:
        g_Sound.PlaySe(0x4C, 2, 1, 0.0f);
        break;
    default:
        g_Sound.PlaySe(m_nSeIdx, 2, 1, 0.0f);
        break;
    }
}

// FUNCTION: DK4HD 0x14011efa0
void CSoundBoard::DrawBgmTitle() {
    RECT rcArea = GetBgmRect();
    CSurfaceTextArea cWriter(this);
    cWriter.SetRect(rcArea);
    CopyFrom(m_pBgBgm, &rcArea, NULL);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 16, 32 }, TRUE))));
    cWriter.DrawTextCenter(GetMessageText(m_nBgmIdx + 0x101A),
        FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    cWriter.InitArea();
    Invalidate();
}

// FUNCTION: DK4HD 0x14011f1c0
void CSoundBoard::UpdateStopButton() {
    CSilentButton* pBtn = dynamic_cast<CSilentButton*>(GetChild(3));
    if (pBtn != NULL) {
        pBtn->SetEnabled(m_bPlaying);
        pBtn->UpdateSurface();
    }
}

// FUNCTION: DK4HD 0x14011f290
void CSoundBoard::DrawSeNumber() {
    RECT rcArea = GetSeRect();
    CSurfaceTextArea cWriter(this);
    cWriter.SetRect(rcArea);
    CopyFrom(m_pBgSe, &rcArea, NULL);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 16, 32 }, TRUE))));
    cWriter.DrawTextCenter(LongToString(m_nSeIdx + 1),
        FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    cWriter.InitArea();
    Invalidate();
}

// FUNCTION: DK4HD 0x140120c60
void CSoundBoard::StopBgm() {
    g_Sound.StopBgm(0);
    g_Sound.StopEnv();
    m_bPlaying = FALSE;
    CSound_SetUnk50(&g_Sound, 0x69);
}

// =========================================================================
// Free functions
// =========================================================================

// FUNCTION: DK4HD 0x140115a30
BOOL ConfirmQuitGame(HWND hWnd) {
    BOOL bResult = TRUE;
    if (GameIsPlaying(&g_Dk4Game)) {
        int nMsgId = 0x155;
        if (hWnd != NULL) {
            UINT uType = MB_YESNO;
            CDisplayManager_ShowSystemCursor(&g_DisplayManager);
            if (g_Config.m_uCodePage == 936) {
                bResult = (::MessageBoxA(hWnd,
                    "\xc8\xb7\xb6\xa8\xbd\xe1\xca\xf8\xd3\xce\xcf\xb7\xc2\xf0\xa3\xbf",
                    "\xb4\xf3\xba\xbd\xba\xa3\xca\xb1\xb4\xfa\xa2\xf4 \xcd\xfe\xc1\xa6\xbc\xd3\xc7\xbf\xb0\xe6\xcc\xd7\xd7\xb0 HD Version",
                    uType) == IDYES) ? TRUE : FALSE;
            } else if (g_Config.m_uCodePage == 950) {
                bResult = (::MessageBoxA(hWnd,
                    "\xb5\xb2\xa7\xf4\xb9""C\xc0\xb8\xa1""A\xa5i\xa5H\xb6\xdc\xa1H",
                    "\xa4j\xaf\xe8\xae\xfc\xae\xc9\xa5N\xa2\xbc with \xab\xc2\xa4O\xa5[\xb1j\xaa\xa9 HD Version",
                    uType) == IDYES) ? TRUE : FALSE;
            } else if (g_Config.m_uCodePage == 949) {
                bResult = (::MessageBoxA(hWnd,
                    "\xb0\xd4\xc0\xd3\xc0\xbb\xa1\xa1\xc1\xdf\xb4\xdc\xc7\xcf\xb0\xda\xbd\xc0\xb4\xcf\xb4\xd9\xa3\xae\n\xc1\xc1\xbd\xc0\xb4\xcf\xb1\xee\xa3\xbf",
                    "\xb4\xeb\xc7\xd7\xc7\xd8\xbd\xc3\xb4\xeb""4 with \xc6\xc4\xbf\xf6\xbe\xf7\xc5\xb0\xc6\xae HD Version",
                    uType) == IDYES) ? TRUE : FALSE;
            } else if (g_Config.m_uCodePage == 932) {
                bResult = (::MessageBoxA(hWnd,
                    "\x83Q\x81[\x83\x80\x82\xf0\x92\x86\x92""f\x82\xb5\x82\xdc\x82\xb7\x81""B\n\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81H",
                    "\x91\xe5\x8dq\x8a""C\x8e\x9e\x91\xe3\x87W with \x83p\x83\x8f\x81[\x83""A\x83""b\x83v\x83L\x83""b\x83g HD Version",
                    uType) == IDYES) ? TRUE : FALSE;
            } else {
                bResult = TRUE;
            }
            g_DisplayManager.Present();
        } else {
            bResult = ShowYesNoNarrationId(nMsgId);
        }
    }
    return bResult;
}

// FUNCTION: DK4HD 0x140115c70
BOOL CheckUnequipCabinQualify(EPerson ePerson, EPersonEquip eSlot) {
    CPerson* pPerson = GetPerson(ePerson);
    EItem eItem = pPerson->GetEquipItemID(eSlot);
    CItem* pItem = GetItem(eItem);
    (void)pItem;

    ECabinKind eCabin = GetPlayerMainFleet()->GetPersonCabinKind(ePerson);
    if (eCabin != 0x18) {
        SCabinKind* pCabinKind = GetCabinKind(eCabin);
        int nAbility = pCabinKind->GetSkill();
        if (nAbility != 0xB && !pPerson->IsQualifiedForCabinWithoutEquip(eCabin, eSlot)) {
            if (pPerson->IsHero()) {
                ShowHeroMessageTable(g_anHeroUnequipCabinMsgTable);
            } else {
                ShowPersonMessageTable(pPerson, g_anPersonUnequipCabinMsgTable);
            }
            return FALSE;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14011a7a0
void ShowSystemMenu(int nUnk) {
    (void)nUnk;
    SElementalMenuItem asMenu[5] = {
        { "\x83Z\x81[\x83u\x82\xb7\x82\xe9", TRUE, TRUE, 0 },
        { "\x83\x8d\x81[\x83h\x82\xb7\x82\xe9", TRUE, TRUE, 0 },
        { "\x83Q\x81[\x83\x80\x82\xcc\x8fI\x97\xb9", TRUE, TRUE, 0 },
        { "\x83I\x83v\x83V\x83\x87\x83\x93", TRUE, TRUE, 0 },
        { "\x96\xdf\x82\xe9", TRUE, TRUE, 0 },
    };

    SMenuOption sMenuOption(0, 0);

    BOOL bContinue = TRUE;
    do {
        s_nSysMenuSel = ShowElementalMenu(asMenu, 5, &sMenuOption);
        switch (s_nSysMenuSel) {
        case 0: {
            BOOL bRestart = FALSE;
            if (g_Dk4Game.SaveGame(&bRestart) && bRestart) {
                Dk4GameSetTitle(&g_Dk4Game);
            }
            break;
        }
        case 1:
            if (g_Dk4Game.SelectLoadSlot()) {
                s_nSysMenuSel = 0;
                CDk4Game_SetLoadState(&g_Dk4Game);
            }
            break;
        case 2:
            if (ConfirmQuitGame(NULL)) {
                s_nSysMenuSel = 0;
                Dk4GameSetTitle(&g_Dk4Game);
            }
            break;
        case 3:
            ShowOptionMenu();
            break;
        default:
            bContinue = FALSE;
            s_nSysMenuSel = 0;
            break;
        }
    } while (bContinue && GameIsPlaying(&g_Dk4Game));
}

// FUNCTION: DK4HD 0x14011aaa0
void ShowInfoMenu() {
    SElementalMenuItem asMenu[10] = {
        { "\x8dq\x8a""C\x8em", TRUE, TRUE, 0 },
        { "\x91""D\x8f\xee\x95\xf1", TRUE, TRUE, 0 },
        { "\x83h\x83""b\x83N\x82\xcc\x91""D", FALSE, TRUE, 0 },
        { "\x89g\x8dq\x92\x86\x82\xcc\x91""D", FALSE, TRUE, 0 },
        { "\x8a\xcd\x91\xe0\x8f\xee\x95\xf1", TRUE, TRUE, 0 },
        { "\x8f\x8a\x8e\x9d\x83""A\x83""C\x83""e\x83\x80", TRUE, TRUE, 0 },
        { "\x88\xcb\x97\x8a\x8f\xee\x95\xf1", FALSE, TRUE, 0 },
        { "\x89\xa9\x8b\xe0\x8dq\x98H", FALSE, TRUE, 0 },
        { "\x8c\xc3\x82\xcc\x92n\x90}", FALSE, TRUE, 0 },
        { "\x96\xdf\x82\xe9", TRUE, TRUE, 1 },
    };

    EShip aeDockShip[100];
    int nDockCount = GetDockedShips(aeDockShip, INVALID_TOWN);
    if (nDockCount > 0) {
        asMenu[2].bVisible = TRUE;
    }

    asMenu[6].bVisible = GetRequest(0x45)->IsActive();

    EShip aeInTowShip[100];
    int nInTowCount = GetInTowShips(aeInTowShip);
    if (nInTowCount > 0) {
        asMenu[3].bVisible = TRUE;
    }

    if (HasAnyGoldRoad()) {
        asMenu[7].bVisible = TRUE;
    }

    if (g_OldMap.m_nActiveMapIdx >= 0 && g_OldMap.m_aMap[g_OldMap.m_nActiveMapIdx].GetPieceCount() > 0) {
        asMenu[8].bVisible = TRUE;
    }

    SMenuOption sMenuOption(0, 0);

    BOOL bContinue = TRUE;
    while (bContinue && GameIsPlaying(&g_Dk4Game)) {
        s_nInfoMenuSel = ShowElementalMenu(asMenu, 10, &sMenuOption);
        BOOL bHasData = TRUE;
        switch (s_nInfoMenuSel) {
        case 0:
            bHasData = ShowPersonInfoMenu();
            break;
        case 1:
            bHasData = ShowShipInfoMenu();
            break;
        case 2: {
            CSelectShipPalam cSelectShipPalam(aeDockShip, nDockCount, NULL, 0);
            ShowSelectShip(&cSelectShipPalam);
            bHasData = TRUE;
            break;
        }
        case 3: {
            CSelectShipPalam cSelectShipPalam(aeInTowShip, nInTowCount, NULL, 0);
            ShowSelectShip(&cSelectShipPalam);
            bHasData = TRUE;
            break;
        }
        case 4:
            bHasData = ShowFleetInfoMenu();
            break;
        case 5:
            bHasData = ShowItemInfoMenu();
            break;
        case 6:
            ShowRequestView(FALSE, (ERequest)0x45, NULL, 0x191);
            break;
        case 7:
            bHasData = ShowGoldRoadInfo();
            break;
        case 8:
            bHasData = ShowOldMapInfo();
            break;
        default:
            bContinue = FALSE;
            s_nInfoMenuSel = 0;
            break;
        }
        if (!bHasData) {
            asMenu[s_nInfoMenuSel].bEnabled = FALSE;
        }
    }
}

// FUNCTION: DK4HD 0x14011b0e0
void ShowOptionMenu() {
    SElementalMenuItem asOptMenu[5] = {
        { "\x82""a\x82""f\x82l", TRUE, TRUE, 0 },
        { "\x8c\xf8\x89\xca\x89\xb9", TRUE, TRUE, 0 },
        { "\x8e\xe5\x90l\x8c\xf6\x96\xbc\x95\xcf\x8dX", TRUE, TRUE, 0 },
        { "\x90\xa8\x97\xcd\x96\xbc\x95\xcf\x8dX", TRUE, TRUE, 0 },
        { "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, TRUE, 0 },
    };

    SMenuOption sMenuOption(0, 0);

    BOOL bContinue = TRUE;
    do {
        s_nOptMenuSel = ShowElementalMenu(asOptMenu, 5, &sMenuOption);
        switch (s_nOptMenuSel) {
        case 0:
            ShowVolumePad(0, 0x191);
            break;
        case 1:
            ShowVolumePad(1, 0x191);
            break;
        case 2:
            RenameHero();
            break;
        case 3:
            RenameForce();
            break;
        default:
            bContinue = FALSE;
            s_nOptMenuSel = 0;
            break;
        }
    } while (bContinue && GameIsPlaying(&g_Dk4Game));
}

// FUNCTION: DK4HD 0x14011b510
int GetDockedShips(EShip* aeShip, ETown eTown) {
    if (eTown != INVALID_TOWN) {
        return GetTownDockedShips(aeShip, eTown);
    }
    int nCount = 0;
    for (ETown eTown2 = TOWN_MIN; eTown2 < NUM_TOWN; ++eTown2) {
        CTown* pTown = GetTown(eTown2);
        if (pTown->IsActive() && pTown->IsDiscovered()) {
            nCount += GetTownDockedShips(&aeShip[nCount], eTown2);
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14011b620
int GetTownDockedShips(EShip* aeShip, ETown eTown) {
    int nCount = 0;
    for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; ++eShip) {
        CShip* pShip = GetShipByID(eShip);
        if (pShip->IsValid()) {
            ETown eDockTown = (ETown)pShip->GetTownID();
            if (eDockTown == eTown) {
                aeShip[nCount] = eShip;
                nCount++;
            }
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14011b780
int GetInTowShips(EShip* aeShip) {
    int nCount = 0;
    for (EShip eShip = SHIP_MIN; eShip < SHIP_PLAYER_END; ++eShip) {
        CShip* pShip = GetShipByID(eShip);
        if (pShip->IsValid() && pShip->IsCaptured()) {
            aeShip[nCount] = eShip;
            nCount++;
        }
    }
    return nCount;
}

// FUNCTION: DK4HD 0x14011b860
int CollectPlayerItems(EItem* aeItem, BOOL* pbPersonEquip, BOOL* pbFigureHead, uint8_t byFlags) {
    *pbPersonEquip = FALSE;
    *pbFigureHead = FALSE;
    int nCount = 0;

    if (reinterpret_cast<const SItemCollectFlags*>(&byFlags)->Test(0)) {
        for (EPersonEquip eEquip = PERSONEQUIP_MIN; eEquip < NUM_PERSONEQUIP; ++eEquip) {
            if (GetPlayerPerson()->GetEquipItemID(eEquip) != INVALID_ITEM) {
                aeItem[nCount] = GetPlayerPerson()->GetEquipItemID(eEquip);
                nCount++;
                *pbPersonEquip = TRUE;
            }
        }
    }

    if (reinterpret_cast<const SItemCollectFlags*>(&byFlags)->Test(1)) {
        for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
            SItemOwner sItemOwner = GetItem(eItem)->GetOwner();
            if (sItemOwner.m_eType == 2) {
                int nPersonId = sItemOwner.m_nID;
                if (nPersonId != GetPlayerPersonId() && GetPerson(nPersonId)->IsInPlayerMainFleet()) {
                    aeItem[nCount] = eItem;
                    nCount++;
                    *pbPersonEquip = TRUE;
                }
            }
        }
    }

    if (reinterpret_cast<const SItemCollectFlags*>(&byFlags)->Test(2)) {
        for (EFleetShip eFleetShip = FLEETSHIP_MIN; eFleetShip < NUM_FLEETSHIP; ++eFleetShip) {
            CShip* pShip = reinterpret_cast<CFleet*>(GetPlayerFleet())->GetShip((EFleetShip)eFleetShip);
            if (pShip != NULL) {
                EItem eFigure = (EItem)pShip->GetFigureHeadItem();
                if (eFigure != INVALID_ITEM) {
                    aeItem[nCount] = eFigure;
                    nCount++;
                    *pbFigureHead = TRUE;
                }
            }
        }
    }

    if (reinterpret_cast<const SItemCollectFlags*>(&byFlags)->Test(3)) {
        for (EItem eItem = ITEM_MIN; eItem < NUM_ITEM; ++eItem) {
            SItemOwner sItemOwner = GetItem(eItem)->GetOwner();
            if (sItemOwner.m_eType == 0) {
                aeItem[nCount] = eItem;
                nCount++;
            }
        }
    }

    return nCount;
}

// FUNCTION: DK4HD 0x14011c150
int GetSeaAreaBgm(ESeaArea eSeaArea) {
    if (eSeaArea == SEAAREA_CURRENT) {
        eSeaArea = GetWorldData()->GetCurSeaArea();
    }
    if (eSeaArea >= 0 && eSeaArea < NUM_SEAAREA) {
        return (int)eSeaArea + 4;
    }
    return 4;
}

// FUNCTION: DK4HD 0x14011c1c0
int GetEnvWaveId(int nEnvIdx) {
    int aeSoundWave[18] = {
        0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
        0x40, 0x41, 0x42, 0x43, 0x44, 0x45,
        0x46, 0x48, 0x49, 0x4A, 0x4B, 0x4D,
    };
    if (nEnvIdx >= 0 && nEnvIdx < 18) {
        return aeSoundWave[nEnvIdx];
    }
    return 0x4F;
}

// FUNCTION: DK4HD 0x14011c3f0
int GetTownBgm(ETown eTown) {
    CTown* pTown = GetTown(eTown);
    int nCulture = 0x16;
    if (eTown != INVALID_TOWN) {
        nCulture = pTown->GetCultureID();
    }
    int nBgm = 0xB;
    switch (nCulture) {
    case 0:
    case 1:
    case 2:
    case 3:
        nBgm = 0xB;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        nBgm = 0xC;
        break;
    case 8:
    case 9:
    case 12:
        nBgm = 0xD;
        break;
    case 10:
    case 11:
        nBgm = 0xE;
        break;
    case 13:
        nBgm = 0xF;
        break;
    case 14:
    case 15:
        nBgm = 0x10;
        break;
    case 16:
    case 17:
        nBgm = 0x11;
        break;
    case 18:
        nBgm = 0x12;
        break;
    case 19:
    case 20:
        nBgm = 0x13;
        break;
    }
    return nBgm;
}

// FUNCTION: DK4HD 0x14011c570
int FindEnvMusicId(int nWaveId) {
    (void)nWaveId;
    for (int i = 0; i < 18; i++) {
        if (g_Sound.IsSePlaying(GetEnvWaveId(i))) {
            return i + 0x18;
        }
    }
    return 0x2B;
}

// FUNCTION: DK4HD 0x14011cdc0
BOOL ShowFleetInfoMenu() {
    int nCount = 0;
    EFleet aeFleet[69];
    for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
        CFleet* pFleet = GetFleet(eFleet);
        if (pFleet->IsActive() && pFleet->IsPlayerForce()) {
            aeFleet[nCount] = eFleet;
            nCount++;
        }
    }
    if (nCount > 0) {
        do {
            int nSel = SelectFleet(reinterpret_cast<const int*>(aeFleet), nCount, 0x191);
            if (nSel != -1) {
                ShowFleetInformationView(aeFleet[nSel], TRUE, NULL, 0x191);
            } else {
                break;
            }
        } while (GameIsPlaying(&g_Dk4Game));
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14011cf60
BOOL ShowGoldRoadInfo() {
    g_DisplayManager.PushSpriteScreen(NULL);
    CGoldRoadInfomationView* pView = new CGoldRoadInfomationView;
    pView->Create(0x191);
    pView->Open();
    pView->Modal(-1);
    pView->Close();
    if (pView != NULL) {
        pView->Release();
        pView->Detach();
        delete pView;
        pView = NULL;
    }
    g_DisplayManager.PopSpriteScreen();
    return TRUE;
}

// FUNCTION: DK4HD 0x14011d1a0
BOOL HasAnyGoldRoad() {
    for (int i = 0; i < 0x69; i++) {
        CTradingItem* pItem = g_World.Get(i);
        if (pItem->GetGoldRoadState() >= 4) {
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14011d230
BOOL ShowItemInfoMenu() {
    EItem aeItem[231];
    BOOL bTakeAwayPersonEquip = FALSE;
    BOOL bTakeAwayFigureHead = FALSE;
    int nOrgTotal = CollectPlayerItems(aeItem, &bTakeAwayPersonEquip, &bTakeAwayFigureHead, 0xF);
    DeleteDeliverItem(aeItem, &nOrgTotal);
    int nCount = nOrgTotal;
    if (nCount <= 0) {
        ShowNarrationMessageId(0x15C);
        return FALSE;
    }

    SortItems(aeItem, nCount);

    EItem eSel = INVALID_ITEM;
    int eItemTag = 7;
    while (GameIsPlaying(&g_Dk4Game)) {
        eSel = SelectItem(aeItem, nCount, &eItemTag, 0, 0x191, 0);
        if (eSel != INVALID_ITEM) {
            int nInitIdx = 0;
            for (int i = 0; i < nCount; i++) {
                if (aeItem[i] == eSel) {
                    nInitIdx = i;
                    break;
                }
            }
            DoItemInformation(aeItem, nCount, nInitIdx, NULL, 0x191);

            EItem aeTmpItem[231];
            BOOL _bTakeAwayPersonEquip = FALSE;
            BOOL _bTakeAwayFigureHead = FALSE;
            if (nOrgTotal != CollectPlayerItems(aeTmpItem, &_bTakeAwayPersonEquip, &_bTakeAwayFigureHead, 0xF)) {
                break;
            }
        } else {
            break;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14011d4e0
BOOL ShowOldMapInfo() {
    g_DisplayManager.PushSpriteScreen(NULL);
    SOldMapData* pData = &g_OldMap.m_aMap[g_OldMap.m_nActiveMapIdx];
    COldMapInfomationView* pView = new COldMapInfomationView;
    pView->Create(g_OldMap.m_nActiveMapIdx, pData->m_abPiece, 0x65, -1, NULL);
    pView->Open();
    pView->Modal(-1);
    pView->Close();
    if (pView != NULL) {
        pView->Release();
        pView->Detach();
        delete pView;
        pView = NULL;
    }
    g_DisplayManager.PopSpriteScreen();
    return TRUE;
}

// FUNCTION: DK4HD 0x14011d780
BOOL ShowPersonInfoMenu() {
    EPerson aePerson[235];
    int nCount = GetPlayerMainFleet()->CollectMemberPersons(0x1F, aePerson);

    for (EFleet eFleet = FLEET_MIN; eFleet < NUM_FLEET; ++eFleet) {
        CFleet* pFleet = GetFleet(eFleet);
        if (pFleet->IsActive() && pFleet->IsPlayerForce() && !pFleet->IsPlayerFleet()) {
            EPerson eLeader = (EPerson)pFleet->GetLeaderPersonId();
            if (eLeader != INVALID_PERSON && eLeader < 0x27) {
                aePerson[nCount] = eLeader;
                nCount++;
            }
        }
    }

    if (nCount > 0) {
        DoPersonInformation(aePerson, nCount, 0, TRUE, 0x191);
        return TRUE;
    } else {
        ShowNarrationMessage("\x92\x87\x8a\xd4\x82\xaa\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81I");
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x14011d970
BOOL ShowShipInfoMenu() {
    EShip aeShip[5];
    int nCount = GetPlayerFleet()->GetShipIDs(aeShip, FALSE, TRUE);
    if (nCount > 0) {
        CSelectShipPalam cSelectShipPalam(aeShip, nCount, NULL, 0);
        ShowSelectShip(&cSelectShipPalam);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14011dc50
void DrawItemListEntry(CObject* pObj, CSurfaceTextArea* pWriter) {
    CItem* pItem = dynamic_cast<CItem*>(pObj);
    if (pItem != NULL) {
        CTextArea_AddPos(pWriter, 6, 2);
        CPoint pos = reinterpret_cast<const CTextArea*>(pWriter)->GetPos();
        pWriter->DrawText(pItem->GetName(), FALSE, NULL);

        SItemOwner sItemOwner = pItem->GetOwner();
        const char* pszOwner = NULL;
        BOOL bWarnColor = FALSE;
        int eCabin = pItem->GetCabinKind();

        switch (sItemOwner.m_eType) {
        case 2: {
            EPerson ePerson = (EPerson)sItemOwner.m_nID;
            pszOwner = g_RingStringBuffer.Format("%s", GetPerson(ePerson)->GetFirstName());
            if (!GetItemElement()->CanPersonEquip(pItem->GetID(), ePerson)) {
                bWarnColor = TRUE;
            }
            break;
        }
        case 3:
            pszOwner = g_RingStringBuffer.Format("%s", GetShipByID((EShip)sItemOwner.m_nID)->GetName());
            break;
        default: {
            int ePost = GetCabinPost(eCabin);
            if (ePost != 0x11) {
                const SPostInfo* pPost = GetPostInfo(ePost);
                pszOwner = g_RingStringBuffer.Format("\x81i%s\x81j", pPost->GetName());
            }
            break;
        }
        }

        if (pszOwner == NULL) {
            pszOwner = g_RingStringBuffer.Format("\x81\x83%s\x81\x84", pItem->GetKindName());
        }

        const char* pszBonus = NULL;
        int nBonus = pItem->GetBonus();
        if (nBonus > 0) {
            pszBonus = LongToString(nBonus);
        }

        pos.x += 0xC0;
        pWriter->SetPos(pos);
        if (bWarnColor) {
            pWriter->SetTextColor(0xFF0000FF);
        }
        if (pszBonus != NULL) {
            pWriter->Printf("%-16s\x81i%4s\x81j", pszOwner, pszBonus);
        } else {
            pWriter->Printf("%-16s", pszOwner);
        }
        pWriter->SetTextColor(0xFFEAEAEA);
    }
}

// FUNCTION: DK4HD 0x14011e0b0
void ShowMuseumItems(const char* pszTitle, const int* paItems, int nCount) {
    CSurfaceSprite cBackSprite;
    RECT rc = MakeRectLTRB(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight);
    cBackSprite.Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
    cBackSprite.Attach(rc, 1, NULL);
    cBackSprite.LoadG1TEx("InfoBox2.dk4", 8, NULL, NULL, 0, 0);

    RECT rcHead1 = ScaleRect(RECT{ 0x4E, 0x3E3, 0x287, 0x40F }, TRUE);
    cBackSprite.LoadG1TEx("InfoBox2.dk4", 0x44, &rcHead1, NULL, 0, 0);

    RECT rcHead2 = ScaleRect(RECT{ 0x297, 0x3E3, 0x409, 0x40F }, TRUE);
    cBackSprite.LoadG1TEx("InfoBox2.dk4", 0x45, &rcHead2, NULL, 0, 0);

    CSurfaceTextArea cWriter(&cBackSprite);
    cWriter.SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const POINT&>(ScalePoint(POINT{ 13, 26 }, TRUE))));

    const char* pszText = NULL;
    if (nCount < 0xE7) {
        pszText = g_RingStringBuffer.Format("%s  \x8c\xbb\x8d\xdd%s\x83""A\x83""C\x83""e\x83\x80",
            pszTitle, LongToString(nCount));
        cWriter.SetRect(rcHead1);
        cWriter.DrawTextCenter(pszText, FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);

        pszText = g_RingStringBuffer.Format("\x8e""c\x82\xe8%s\x83""A\x83""C\x83""e\x83\x80",
            LongToString(0xE7 - nCount));
        cWriter.SetRect(rcHead2);
        cWriter.DrawTextCenter(pszText, FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    } else {
        pszText = g_RingStringBuffer.Format("%s  \x91S%s\x83""A\x83""C\x83""e\x83\x80",
            pszTitle, LongToString(nCount));
        cWriter.SetRect(rcHead1);
        cWriter.DrawTextCenter(pszText, FALSE, reinterpret_cast<const CPoint&>(static_cast<const POINT&>(POINT{ 0, 0 })), NULL);
    }

    cWriter.InitArea();
    int eItemTag = 7;
    SelectItem(reinterpret_cast<const EItem*>(paItems), nCount, &eItemTag, 3, 0x191, 0);
    cBackSprite.Detach();
}

// FUNCTION: DK4HD 0x14011e980
void ShowSoundBoard() {
    CBackupMusic cBackupMusic;
    g_Sound.StopBgm(0);
    g_Sound.StopAllSe();
    g_Sound.StopEnv();

    CSoundBoard cSoundBoard;
    cSoundBoard.Create();
    cSoundBoard.Modal(-1);
    cSoundBoard.Destroy();
}

// FUNCTION: DK4HD 0x14011ea90
CSurface* LoadPortraitSurface(int nIdx) {
    CSurface* pSurf = new CSurface;
    pSurf->LoadFromFile("Portrait.dk4", nIdx, 0, 0);
    return pSurf;
}

// FUNCTION: DK4HD 0x14011f7d0
void ShowOpeningMovie(BOOL bShowTitleLogo) {
    g_ScreenEffect.FadeOut(TRUE, 25);
    SSpriteScreenState sScreenState(FALSE, TRUE, 0);
    g_DisplayManager.PushSpriteScreen(&sScreenState);
    CDDrawManager_SetMouseState(&g_DisplayManager, 0);
    CDDrawManager_ShowMouseCursor(&g_DisplayManager, FALSE);
    g_Sound.StopEnv();
    g_Sound.StopAllSe();
    g_Sound.StopBgm(0);

    CSurfaceSprite cBackSurface;
    RECT rcPrimary = { 0, 0, 1920, 1080 };
    SIZE sSize = { 1920, 1080 };
    cBackSurface.Create(reinterpret_cast<const CSize*>(&sSize));
    CSurface_FillRectColor(&cBackSurface, NULL, 0);
    cBackSurface.Attach(ScaleRect(rcPrimary, TRUE), 1, NULL);

    CEventAnimOP cEventAnimOP;
    cEventAnimOP.SetFieldAC(0);
    if (!cEventAnimOP.Create(&cBackSurface, g_Dk4Game.GetScenario() + 10)) {
        return;
    }

    cEventAnimOP.Play();
    cEventAnimOP.Release();
    cBackSurface.Detach();
    cBackSurface.Release();

    g_ScreenEffect.FadeIn(TRUE, 0, NULL);
    DWORD dwCancel = 0;
    if (!bShowTitleLogo) {
        WaitTimeOrTrigger(90, &dwCancel);
    }
    CDDrawManager_ShowMouseCursor(&g_DisplayManager, TRUE);
    g_DisplayManager.PopSpriteScreen();
    if (bShowTitleLogo) {
        ShowTitleLogo();
    }
}

// FUNCTION: DK4HD 0x14011fbb0
void ShowGameOver() {
    g_Sound.StopBgm(0);
    DWORD dwCancel = 0xF;
    g_Sound.PlaySe(0x39, 2, 1, 0.0f);
    g_ScreenEffect.FadeOut(TRUE, 25);

    SSpriteScreenState sScreenState(FALSE, TRUE, 0);
    g_DisplayManager.PushSpriteScreen(&sScreenState);

    CSurfaceSprite cGameOverStill;
    cGameOverStill.LoadFromFile("TitleJP.dk4", 5, 0, 0);
    RECT rc = MakeRectLTRB(0, 0, 1920, 1080);
    cGameOverStill.Attach(ScaleRect(rc, TRUE), 1, NULL);

    CSurfaceSprite cGameOverSurfaceSprite;
    cGameOverSurfaceSprite.LoadFromFile("TitleJP.dk4", 4, 0, 0);
    SIZE sizePrimary = MakeSize(1920, 1080);
    SIZE sizeGameOver = cGameOverSurfaceSprite.GetSize();
    POINT posGameOver = *reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(*reinterpret_cast<const POINT*>(&sizePrimary) - *reinterpret_cast<const POINT*>(&sizeGameOver))) / 2;
    RECT rcGameOver = MakeRectSize(posGameOver, reinterpret_cast<const POINT&>(sizeGameOver));
    cGameOverSurfaceSprite.Attach(ScaleRect(rcGameOver, TRUE), -3, NULL);

    g_ScreenEffect.FadeIn(TRUE, -1, NULL);
    WaitTimeOrTrigger(90, &dwCancel);
    g_ScreenEffect.FadeOut(TRUE, 25);

    cGameOverStill.Detach();
    cGameOverSurfaceSprite.Detach();
    g_ScreenEffect.FadeIn(TRUE, 0, NULL);
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x1401200e0
void ShowTitleLogo() {
    SSpriteScreenState sScreenState(FALSE, TRUE, 0);
    g_DisplayManager.PushSpriteScreen(&sScreenState);
    g_ScreenEffect.FadeOut(TRUE, 25);

    CSurfaceSprite* pSprite = new CSurfaceSprite;
    pSprite->LoadFromFile("TitleJP.dk4", 7, 0, 0);
    CRect rcPrimary = g_DisplayManager.GetPrimaryRect();
    pSprite->Attach(rcPrimary, 1, NULL);

    g_ScreenEffect.FadeIn(TRUE, -1, NULL);
    DWORD dwCancel = 0xF;
    WaitTimeOrTrigger(90, &dwCancel);
    if (dwCancel == 0) {
        g_ScreenEffect.FadeOut(TRUE, 25);
    }

    pSprite->Detach();
    pSprite->Release();
    delete pSprite;

    if (dwCancel == 0) {
        g_ScreenEffect.FadeIn(TRUE, 0, NULL);
    }
    g_DisplayManager.PopSpriteScreen();
}

// FUNCTION: DK4HD 0x140120410
void ShowPortraitGallery(const BOOL* pbScenarioClear) {
    EScenario eScenario;
    for (eScenario = SCENARIO_MIN; eScenario < SCENARIO_PK_START; ++eScenario) {
        if (pbScenarioClear[eScenario]) {
            CSystemData_SetPortraitFlag(&g_SystemData, 0x3E);
            break;
        }
    }
    for (eScenario = SCENARIO_PK_START; eScenario < NUM_SCENARIO; ++eScenario) {
        if (pbScenarioClear[eScenario]) {
            CSystemData_SetPortraitFlag(&g_SystemData, 0x25);
            CSystemData_SetPortraitFlag(&g_SystemData, 0x30);
            CSystemData_SetPortraitFlag(&g_SystemData, 0x37);
            CSystemData_SetPortraitFlag(&g_SystemData, 0x45);
            break;
        }
    }

    const char* aszMenu[3] = {
        "\x92\x87\x8a\xd4\x95\xd2",
        "\x82\xbb\x82\xcc\x91\xbc\x95\xd2",
        "\x83L\x83\x83\x83\x93\x83Z\x83\x8b",
    };

    CShowPortrait cShowPortrait;
    BOOL bQuit = FALSE;
    while (CGame_IsRunning(&g_Dk4Game) && !bQuit) {
        switch (ShowStringMenu(aszMenu, 3, NULL)) {
        case 0:
            cShowPortrait.Show(0, 0x27);
            break;
        case 1:
            cShowPortrait.Show(0x27, 0x46);
            break;
        default:
            bQuit = TRUE;
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140120790
void ShowEndingGallery(const BOOL* pbScenarioClear) {
    while (CGame_IsRunning(&g_Dk4Game)) {
        if (CSound_GetCurrentBgm(&g_Sound) != 0x16) {
            g_Sound.PlayBgm(0x16, 0, 1, 0.0f);
        }
        EScenario eScenario = ShowScenarioMenu(pbScenarioClear);
        if (eScenario == SCENARIO_NONE) {
            break;
        }
        g_Sound.PlayBgm(s_anEndingBgm[eScenario], 0, 1, 0.0f);

        const int* panCg = NULL;
        int nCount = 0;
        switch (eScenario) {
        case 0:
            panCg = s_anEndingCg0;
            nCount = 46;
            break;
        case 1:
            panCg = s_anEndingCg1;
            nCount = 41;
            break;
        case 2:
            panCg = s_anEndingCg2;
            nCount = 39;
            break;
        case 3:
            panCg = s_anEndingCg3;
            nCount = 38;
            break;
        case 4:
            panCg = s_anEndingCg4;
            nCount = 45;
            break;
        case 5:
            panCg = s_anEndingCg5;
            nCount = 37;
            break;
        case 6:
            panCg = s_anEndingCg6;
            nCount = 41;
            break;
        }

        CSurfaceSprite cSurfaceSprite;
        cSurfaceSprite.Create(reinterpret_cast<const CSize*>(&s_szScreen));
        cSurfaceSprite.Attach(ScaleRect(s_rcScreen, TRUE), 0x65, NULL);

        BOOL bLoop = TRUE;
        while (bLoop && CGame_IsRunning(&g_Dk4Game)) {
            for (int i = 0; CGame_IsRunning(&g_Dk4Game) && i < nCount; i++) {
                LoadEventCgSurface(&cSurfaceSprite, panCg[i]);
                cSurfaceSprite.Invalidate();
                DWORD dwCancel = 0xF;
                WaitTimeOrTrigger(150, &dwCancel);
                if (dwCancel != 0) {
                    WaitInputRelease();
                }
                if ((dwCancel & 0xA) != 0) {
                    bLoop = FALSE;
                    break;
                }
            }
        }

        cSurfaceSprite.Detach();
        cSurfaceSprite.Release();
    }
}

// FUNCTION: DK4HD 0x140120ce0
BOOL UnequipFigureHead(EShip eShip, BOOL* pbLost) {
    *pbLost = FALSE;
    CShip* pShip = GetShipByID(eShip);
    if (pShip != NULL) {
        EItem eItem = (EItem)pShip->GetFigureHeadItem();
        if (eItem != INVALID_ITEM) {
            CItem* pItem = GetItem(eItem);
            BOOL bResult = FALSE;
            if (eItem == 0x79) {
                BOOL bYes = ShowYesNoNarrationId(0x15B);
                if (bYes) {
                    ShowNarrationMessageId(0x158, pItem->GetName());
                    ShowNarrationMessageId(0x15A);
                    pItem->ChangeOwner((EItemOwnerType)6, 6, FALSE);
                    bResult = TRUE;
                    *pbLost = TRUE;
                }
            } else {
                ShowNarrationMessageId(0x158, pItem->GetName());
                pItem->ChangeOwner((EItemOwnerType)0, 6, FALSE);
                bResult = TRUE;
            }
            return bResult;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140120ec0
void UnequipItem(EItem eItem) {
    GetItem(eItem)->ChangeOwner((EItemOwnerType)0, 6, FALSE);
    ShowNarrationMessageId(0x158, GetItem(eItem)->GetName());
}

// FUNCTION: DK4HD 0x140120fb0
void RenameForce() {
    CString cForceName(0x13, reinterpret_cast<const CPlayerPerson*>(GetPlayerPerson())->GetForceName());
    if (InputForceName(&cForceName, TRUE, 0x191)) {
        reinterpret_cast<CPlayerPerson*>(GetPlayerPerson())->SetForceName(CString_GetStr(&cForceName));
        GetDk4Game()->OnTick(1);
    }
}

// FUNCTION: DK4HD 0x140121090
void RenameHero() {
    CString cFirstName(0x11, GetPlayerPerson()->GetFirstName());
    CString cMiddleName(0x11, GetPlayerPerson()->GetMiddleName());
    CString cFamilyName(0x11, GetPlayerPerson()->GetFamilyName());
    if (InputPlayerName(&cFirstName, &cMiddleName, &cFamilyName, TRUE, 8, 0x191)) {
        reinterpret_cast<CPlayerPerson*>(GetPlayerPerson())->SetFirstName(CString_GetStr(&cFirstName));
        reinterpret_cast<CPlayerPerson*>(GetPlayerPerson())->SetFamilyName(CString_GetStr(&cFamilyName));
        reinterpret_cast<CPlayerPerson*>(GetPlayerPerson())->SetMiddleName(CString_GetStr(&cMiddleName));
        GetDk4Game()->OnTick(0);
    }
}

// FUNCTION: DK4HD 0x1401212d0
BOOL CompareItems(EItem eA, EItem eB) {
    CItem* pA = GetItem(eA);
    CItem* pB = GetItem(eB);
    int nDiff = 0;

    nDiff = pA->GetKind() - pB->GetKind();
    if (nDiff != 0) {
        return nDiff > 0;
    }

    nDiff = pA->GetCabinKind() - pB->GetCabinKind();
    if (nDiff != 0) {
        return nDiff > 0;
    }

    nDiff = pA->GetBonus() - pB->GetBonus();
    if (nDiff != 0) {
        return nDiff < 0;
    }

    return FALSE;
}

// FUNCTION: DK4HD 0x140121450
void SortItems(EItem* paItems, int nCount) {
    for (int i = 0; i < nCount - 1; i++) {
        for (int j = i + 1; j < nCount; j++) {
            if (CompareItems(paItems[i], paItems[j])) {
                EItem eTmp = paItems[i];
                paItems[i] = paItems[j];
                paItems[j] = eTmp;
            }
        }
    }
}
