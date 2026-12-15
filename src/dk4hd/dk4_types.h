#pragma once
// Shared scalar typedefs, ID enums, fixed-data PODs, and forward declarations
// for the DK4HD_jp.exe (x64) matching decompilation.
//
// IMPORTANT: Keep this header strictly 7-bit ASCII (DK4HD_jp compiles with
// /source-charset:.932 /execution-charset:.932).

#include <stddef.h>
#include <stdint.h>

// ---------------------------------------------------------------------------
// 1. Common scalar typedefs
// ---------------------------------------------------------------------------
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;

typedef float    f32;
typedef double   f64;

// ---------------------------------------------------------------------------
// 2. Canonical world counts (compatible with src/world/world_types.h)
// ---------------------------------------------------------------------------
#ifndef DK4_WORLD_COUNTS_DEFINED
#define DK4_WORLD_COUNTS_DEFINED
enum {
    NUM_FLEET        = 0x45, // 69 (0..6 protagonist, 62 monster, 63..68 local fleets)
    NUM_FORCE        = 0x19, // 25
    NUM_ITEM         = 0xE7, // 231
    NUM_PERSON       = 0xEB, // 235
    NUM_TOWN         = 0x61, // 97

    NUM_FLEETSHIP    = 5,
    NUM_SEAAREA      = 7,
    NUM_ABILITY      = 6,
    NUM_TOWN_MARKET  = 5,
    NUM_TOWNSHARE    = 3,
    NUM_TOWNDEVELOP  = 2,
    NUM_TOWNFASHION  = 2,
};
#endif

// Additional verified array counts across CWorld and game globals.
enum {
    NUM_SHIP         = 0xCF, // 207 (0..99 runtime instances, 100..206 predefined)
    NUM_SHIPTYPE     = 0x27, // 39
    NUM_CULTURE      = 0x15, // 21 trade/culture regions
    NUM_SCHEME       = 0x18, // 24 active scheme slots
    NUM_REMAINS      = 0x19, // 25 sights/remains
    NUM_REQUEST      = 0x46, // 70 guild request slots
    NUM_VILLAGE      = 0x18, // 24 supply villages
    NUM_MOBILESHIP   = 0x14, // 20 battle ship slots (4 fleets x 5 ships)
    NUM_BATTLEGUN    = 0x15, // 21 battle gun slots
    NUM_SHELL        = 0x64, // 100 battle shell slots
    NUM_CABINKIND    = 0x18, // 24 cabin kinds (g_CabinKind[24])
    NUM_SCENARIO     = 7,    // 7 scenarios (0..3 World0, 4..6 World1)
    NUM_ZODIAC       = 12,   // 12 zodiac signs
    NUM_COUNTRY      = 21,   // 21 nationality/origin codes (0..20)
    NUM_JUNCTION     = 0xA4, // 164 sea-lane junctions (g_Junctions[164])
    NUM_ROUTE        = 0xC8, // 200 sea-lane route segments (g_RouteArrays[200])
    NUM_FORCEFAILURE = 7,
    NUM_BATTLERESULT = 5,
    NUM_TICKS_PER_DAY = 48,  // 48 half-hour ticks per in-game day
};

// ---------------------------------------------------------------------------
// 3. Game ID types & enums (matching the 44 recovered World0.dll headers)
// ---------------------------------------------------------------------------

// FigureHeadID.h: ship figurehead identifier
typedef int32_t FigureHeadID;

// ItemID.h: 231 items (0..230; 232 = invalid)
enum EItem {
    ITEM_MIN     = 0,
    INVALID_ITEM = 232,
};

// MessageTypeID.h: message display / formatting kind
typedef int32_t MessageTypeID;

// SkillID.h: derived character skill identifier
typedef int32_t SkillID;

// TownID.h: 97 towns (0..96; 98 = at sea / none / invalid)
enum ETown {
    TOWN_MIN     = 0,
    INVALID_TOWN = 98,
};

// WallskyID.h: sky/backdrop wall identifier
typedef int32_t WallskyID;

// ---------------------------------------------------------------------------
// 4. Fixed scenario data PODs (byte-for-byte ABI match with World0/1.dll)
// ---------------------------------------------------------------------------
#ifndef DK4_WORLD_FIX_TYPES_DEFINED
#define DK4_WORLD_FIX_TYPES_DEFINED

// Fixed fleet initial data (24 bytes, GetFixFleetProc, copied by 0x1402ac9a0)
struct FixFleet {
    uint8_t  commander;              // +0x00 PersonID
    uint8_t  ships[NUM_FLEETSHIP];   // +0x01 Predefined ShipID (100..207, 208 = empty)
    // +0x06..+0x07 natural alignment padding
    uint32_t x;                      // +0x08 World X coordinate
    uint32_t y;                      // +0x0C World Y coordinate
    uint8_t  town;                   // +0x10 TownID (INVALID_TOWN 98 = at sea)
    uint8_t  fatigue;                // +0x11 Initial fatigue
    uint8_t  order;                  // +0x12 Initial FleetOrder
    uint8_t  destination;            // +0x13 Target TownID (INVALID_TOWN = none)
    uint8_t  targetPerson;           // +0x14 Target PersonID (236 = invalid)
    uint8_t  cargoGoods;             // +0x15 NPC cargo TradingItemID (106 = invalid)
    uint8_t  flags;                  // +0x16 Bit 0: dormant / inactive
    // +0x17 natural trailing padding
};
static_assert(sizeof(FixFleet) == 0x18, "FixFleet size must be 0x18");
static_assert(offsetof(FixFleet, x) == 0x08, "FixFleet::x offset");
static_assert(offsetof(FixFleet, town) == 0x10, "FixFleet::town offset");
static_assert(offsetof(FixFleet, flags) == 0x16, "FixFleet::flags offset");

// Fixed force initial data (88 bytes, GetFixForceProc, copied by 0x1402ace30)
struct FixForce {
    const char* name;                     // +0x00 Shift-JIS (CP932) force name
    uint8_t     leader;                   // +0x08 Leader PersonID
    uint8_t     kind;                     // +0x09 ForceKind (0..3)
    uint8_t     homeTown;                 // +0x0A Home TownID (INVALID_TOWN = none)
    // +0x0B natural alignment padding
    uint32_t    funds;                    // +0x0C Starting funds
    uint16_t    seaPower[NUM_SEAAREA];    // +0x10 Initial sea-area power values
    uint8_t     overlord;                 // +0x1E Overlord ForceID (26 = invalid)
    uint8_t     relation[NUM_FORCE];      // +0x1F Diplomatic state with each force
    uint8_t     attitude[NUM_FORCE];      // +0x38 Attitude toward each force
    // +0x51..+0x57 natural trailing padding
};
static_assert(sizeof(FixForce) == 0x58, "FixForce size must be 0x58");
static_assert(offsetof(FixForce, leader) == 0x08, "FixForce::leader offset");
static_assert(offsetof(FixForce, funds) == 0x0C, "FixForce::funds offset");
static_assert(offsetof(FixForce, seaPower) == 0x10, "FixForce::seaPower offset");
static_assert(offsetof(FixForce, overlord) == 0x1E, "FixForce::overlord offset");
static_assert(offsetof(FixForce, relation) == 0x1F, "FixForce::relation offset");
static_assert(offsetof(FixForce, attitude) == 0x38, "FixForce::attitude offset");

// Fixed item data (32 bytes, GetFixItemProc, copied by 0x1402ad100)
struct FixItem {
    const char* name;         // +0x00 Shift-JIS (CP932) item name
    uint32_t    price;        // +0x08 Base price
    uint32_t    searchX;      // +0x0C Search spot X (0xFFFFFFFF = none)
    uint32_t    searchY;      // +0x10 Search spot Y (0xFFFFFFFF = none)
    uint8_t     category;     // +0x14 ItemCategory
    uint8_t     seaArea;      // +0x15 SeaAreaID (8 = invalid)
    uint8_t     cabinKind;    // +0x16 CabinID for stat bonus (24 = invalid)
    uint8_t     bonus;        // +0x17 Stat/skill bonus or rank
    uint8_t     shopTown;     // +0x18 Guild shop TownID (INVALID_TOWN = none)
    uint8_t     flags;        // +0x19 Item flags
    // +0x1A..+0x1F natural trailing padding
};
static_assert(sizeof(FixItem) == 0x20, "FixItem size must be 0x20");
static_assert(offsetof(FixItem, price) == 0x08, "FixItem::price offset");
static_assert(offsetof(FixItem, searchX) == 0x0C, "FixItem::searchX offset");
static_assert(offsetof(FixItem, category) == 0x14, "FixItem::category offset");
static_assert(offsetof(FixItem, flags) == 0x19, "FixItem::flags offset");

// Fixed person initial data (56 bytes, GetFixPersonProc, copied by 0x1402ad2e0)
struct FixPerson {
    const char* name;                    // +0x00 Shift-JIS first name
    const char* family;                  // +0x08 Shift-JIS family name (or nullptr)
    const char* middle;                  // +0x10 Shift-JIS middle name (or nullptr)
    uint32_t    exp1;                    // +0x18 Experience track 1
    uint32_t    exp2;                    // +0x1C Experience track 2
    uint8_t     params[NUM_ABILITY];     // +0x20 Six base character parameters
    uint8_t     sex;                     // +0x26 SexID
    uint8_t     country;                 // +0x27 CountryID (0..20)
    uint8_t     charType;                // +0x28 character type (0..8): CPerson +0x0A, picks the dialogue variant
    uint8_t     zodiac;                  // +0x29 ZodiacID (13 = id % 12)
    uint8_t     force;                   // +0x2A ForceID (25/26 = none)
    uint8_t     bustup;                  // +0x2B Portrait / bustup ID
    uint8_t     faceLocation;            // +0x2C FaceLocation / style (0..6)
    // +0x2D..+0x2F natural alignment padding
    uint32_t    flags;                   // +0x30 Bit 0: hidden from guild hunt/wake
    // +0x34..+0x37 natural trailing padding
};
static_assert(sizeof(FixPerson) == 0x38, "FixPerson size must be 0x38");
static_assert(offsetof(FixPerson, exp1) == 0x18, "FixPerson::exp1 offset");
static_assert(offsetof(FixPerson, params) == 0x20, "FixPerson::params offset");
static_assert(offsetof(FixPerson, sex) == 0x26, "FixPerson::sex offset");
static_assert(offsetof(FixPerson, faceLocation) == 0x2C, "FixPerson::faceLocation offset");
static_assert(offsetof(FixPerson, flags) == 0x30, "FixPerson::flags offset");

struct FixTownGoodsSpec {
    uint16_t goods;          // TradingItemID (106 = invalid)
    uint16_t devThreshold;   // Required development threshold
    uint16_t baseStock;      // Base supply stock
};
static_assert(sizeof(FixTownGoodsSpec) == 6, "FixTownGoodsSpec size must be 6");

struct FixTownShare {
    uint8_t force;           // ForceID (26 = invalid)
    uint8_t share;           // Share percentage (0..100)
};
static_assert(sizeof(FixTownShare) == 2, "FixTownShare size must be 2");

struct FixTownMarketSlot {
    uint8_t  flags;          // Bit 0: locked until origin item is used
    uint8_t  reserved;       // Always 0
    uint16_t price;          // Initial market price
    uint16_t stock;          // Initial market stock
};
static_assert(sizeof(FixTownMarketSlot) == 6, "FixTownMarketSlot size must be 6");

// Fixed town data (132 bytes, GetFixTownProc, copied by 0x1402ae420)
struct FixTown {
    char              name[20];                       // +0x00 Shift-JIS town name (NUL-padded)
    uint32_t          x;                              // +0x14 Block top-left X
    uint32_t          y;                              // +0x18 Block top-left Y
    uint32_t          harbourX;                       // +0x1C Harbour X
    uint32_t          harbourY;                       // +0x20 Harbour Y
    uint8_t           isCapital;                      // +0x24 1 = 3x3 capital, 0 = 2x2 town
    uint8_t           region;                         // +0x25 CultureID (0..20)
    uint8_t           sight;                          // +0x26 RemainsID (26 = invalid)
    // +0x27 natural alignment padding
    FixTownGoodsSpec  goodsSpec[NUM_TOWN_MARKET];     // +0x28 Five trade-goods definitions
    uint16_t          flags;                          // +0x46 Bit 0: town exists at start
    uint32_t          facilities;                     // +0x48 Facility bitmask (bits 0..11)
    FixTownShare      shares[NUM_TOWNSHARE];          // +0x4C Three (force, share%) pairs
    uint16_t          develop[NUM_TOWNDEVELOP];       // +0x52 [0] development, [1] armament
    // +0x56..+0x57 natural alignment padding
    uint32_t          invest[NUM_TOWNDEVELOP];        // +0x58 Initial investment totals
    FixTownMarketSlot market[NUM_TOWN_MARKET];        // +0x60 Initial market state (5 slots)
    uint16_t          fashionGoods[NUM_TOWNFASHION];  // +0x7E Initial fashion goods (106 = none)
    uint16_t          state;                          // +0x82 initial town state (12 = normal) and its month count: CTown +0x74
};
static_assert(sizeof(FixTown) == 0x84, "FixTown size must be 0x84");
static_assert(offsetof(FixTown, x) == 0x14, "FixTown::x offset");
static_assert(offsetof(FixTown, isCapital) == 0x24, "FixTown::isCapital offset");
static_assert(offsetof(FixTown, goodsSpec) == 0x28, "FixTown::goodsSpec offset");
static_assert(offsetof(FixTown, flags) == 0x46, "FixTown::flags offset");
static_assert(offsetof(FixTown, facilities) == 0x48, "FixTown::facilities offset");
static_assert(offsetof(FixTown, shares) == 0x4C, "FixTown::shares offset");
static_assert(offsetof(FixTown, develop) == 0x52, "FixTown::develop offset");
static_assert(offsetof(FixTown, invest) == 0x58, "FixTown::invest offset");
static_assert(offsetof(FixTown, market) == 0x60, "FixTown::market offset");
static_assert(offsetof(FixTown, fashionGoods) == 0x7E, "FixTown::fashionGoods offset");
static_assert(offsetof(FixTown, state) == 0x82, "FixTown::state offset");

// Static exe trade goods table entry (16 bytes, VA 0x14068a580, 105 entries)
struct FixTradingItem {
    const char* name;         // +0x00 Shift-JIS goods name
    uint16_t    basePrice;    // +0x08 Base market price
    uint8_t     category;     // +0x0A Goods category (0..18)
    uint8_t     originItem;   // +0x0B Origin ItemID (232 = none)
    uint16_t    devPerGrade;  // +0x0C Development per grade step
    uint8_t     flags;        // +0x0E Bit 0: on market at scenario start
    uint8_t     pad0F;        // +0x0F
};
static_assert(sizeof(FixTradingItem) == 0x10, "FixTradingItem size must be 0x10");

#endif // DK4_WORLD_FIX_TYPES_DEFINED

// ---------------------------------------------------------------------------
// 5. Verified shared polymorphic value structs (SDate, SCalendar, etc.)
// ---------------------------------------------------------------------------

// In-game date breakdown (24 bytes; vftable 0x1405b06d0, ddtor verified 0x18B)
struct SDate {
    virtual ~SDate() {}
    int32_t m_nYear;  // +0x08 (0-based year)
    int32_t m_nMonth; // +0x0C (0..11)
    int32_t m_nDay;   // +0x10 (0..30)
    int32_t m_nTick;  // +0x14 (0..47 half-hour ticks/day)
};
static_assert(sizeof(SDate) == 0x18, "SDate size must be 0x18");
static_assert(offsetof(SDate, m_nYear) == 0x08, "SDate::m_nYear");
static_assert(offsetof(SDate, m_nTick) == 0x14, "SDate::m_nTick");

// Global calendar state (40 bytes; vftable 0x1405b06e8, ddtor verified 0x28B)
struct SCalendar : public SDate {
    virtual ~SCalendar() {}
    uint32_t m_dwTotalTicks; // +0x18 Elapsed half-hour ticks since game start
    int32_t  m_nMonthPhase;    // +0x1C 0 = first tick of the month, 2 = last tick of the month, 1 otherwise
    uint32_t m_dwUnk20;      // +0x20
    uint32_t m_dwUnk24;      // +0x24
};
static_assert(sizeof(SCalendar) == 0x28, "SCalendar size must be 0x28");
static_assert(offsetof(SCalendar, m_dwTotalTicks) == 0x18, "SCalendar::m_dwTotalTicks");
static_assert(offsetof(SCalendar, m_nMonthPhase) == 0x1C, "SCalendar::m_nMonthPhase");

// Input/button trigger state (24 bytes; vftable 0x1405accd0, ddtor verified 0x18B)
struct STriggerState {
    virtual ~STriggerState() {}
    int32_t m_nState;    // +0x08 Trigger state code
    int32_t m_nSeId; // +0x0C SE id played on trigger (0x4F = none)
    int32_t m_nX;        // +0x10 Pointer X (copied as 64-bit POINT)
    int32_t m_nY;        // +0x14 Pointer Y
};
static_assert(sizeof(STriggerState) == 0x18, "STriggerState size must be 0x18");
static_assert(offsetof(STriggerState, m_nState) == 0x08, "STriggerState::m_nState");
static_assert(offsetof(STriggerState, m_nX) == 0x10, "STriggerState::m_nX");

// Ship cabin descriptor (24 bytes; vftable 0x14052f570, ddtor verified 0x18B)
struct SCabinKind {
    virtual ~SCabinKind() {}
    const char* m_pszName; // +0x08 Shift-JIS cabin name
    uint8_t     m_bySkill; // +0x10 Skill the cabin's officer uses (ESkill, 0x0B = none)
    uint8_t     m_pad11;   // +0x11
    uint16_t    m_wPrice;  // +0x12 Price
    uint32_t    m_pad14;   // +0x14
};
static_assert(sizeof(SCabinKind) == 0x18, "SCabinKind size must be 0x18");
static_assert(offsetof(SCabinKind, m_pszName) == 0x08, "SCabinKind::m_pszName");
static_assert(offsetof(SCabinKind, m_bySkill) == 0x10, "SCabinKind::m_bySkill");
static_assert(offsetof(SCabinKind, m_wPrice) == 0x12, "SCabinKind::m_wPrice");

// Scene transition descriptor (40 bytes; vftable 0x140543d50, ctor 0x1401fedd0)
struct SSceneDesc {
    virtual ~SSceneDesc() {}
    int32_t m_eScene;      // +0x08 Scene kind (0 ocean, 1 sea area, 2 town, 4 none)
    int32_t m_anParam[5]; // +0x0C..+0x1F Scene arguments (town/place/fleet/force/...)
    int32_t m_bFromEvent;     // +0x20 1 when CEvent set this scene (SetFromEvent 0x1400c12f0)
    int32_t m_pad24;      // +0x24
};
static_assert(sizeof(SSceneDesc) == 0x28, "SSceneDesc size must be 0x28");
static_assert(offsetof(SSceneDesc, m_eScene) == 0x08, "SSceneDesc::m_eScene");
static_assert(offsetof(SSceneDesc, m_bFromEvent) == 0x20, "SSceneDesc::m_bFromEvent");

// ---------------------------------------------------------------------------
// 6. Forward declarations for core Base/ and Source/ classes
// ---------------------------------------------------------------------------

// Geometry helpers (defined in Base/BaseTypes.h and Junction.h)
struct CPoint;
struct CSize;
struct CRect;
struct SPoint;

// Base/ engine classes (src/dk4hd/Base/)
class CActiveManager;
class CConfig;
class CSimpleLink;
class CSimpleList;
class CString;
class CFile;
class iMMFile;
class iReadFile;
class iWriteFile;
class CSprite;
class CSpriteManager;
class CFlatSprite;
class CFlatSimpleSprite;
class CModelFlatSprite;
class CSimpleFlatSprite;
class CSolidSprite;
class CSolidLineSprite;
class CSurfaceBase;
class CSurfaceBaseManager;
class CSurface;
class CSurfaceSprite;
class CTextArea;
class CSurfaceTextArea;
class CTexture;
class CTextureSurface;
class CSquareTextureSprite;
class CQuadTextureSprite;
class CDDrawManager;
class CD3DManager;
class CUpdateRectList;
class CRenderTarget;
class CSpriteScreenManager;
class CDisplayManager;
class CDInputManager;
class CInputManager;
class CDk4Mouse;
class CMainWindow;
class CKanjiManager;
class CDk4KanjiManager;
class CBalloon;
class CMesBalloon;
class CIndicateMarker;
class CSmokeSprite;
class CSmokeManager;
class CKtglWrapper;
class CRenderQueue;

// Core UI / view / scene / audio / event framework (src/dk4hd/)
class CViewSeeker;
class CView;
class CRectView;
class CButton;
class CPushButton;
class CRepeatButton;
class CSlideButton;
class CViewManager;
class CWaitTriggerView;
class CModelFlatSpriteView;
class CSurfaceSpriteView;
class CSurfaceSpriteModelButton;
class CSurfaceSpriteButton;
class CSurfaceSpritePushButton;
class CStandardGraphicalButton;
class CTagButtonManager;
class CListBox;
class CObjectListBox;
class CListView;
class CSurfaceSpriteListView;
class CScrollBar;
class CScrollBarView;
class CMenuBaseView;
class CMenuData;
class CScene;
class CSceneManager;
class CDk4Game;
class CScreenEffect;
class CRingStringBuffer;
class CScreenMasker;
class CSimpleScreenMasker;
class CDllManager;
class CSaveDataFile;
class CSound;
class CMessage;
class COldMapManager;
class CTownRoute;
class CRouteNavigator;
class CTownNavigator;
struct SJunction;
struct SRouteArray;
struct STownAccess;
class CEventData;
class CEventSeeker;
class CEventStillManager;
class CEventScriptBuffer;
class CEvent;
class CEventAnimation;
struct SMemorySeeker;
struct SEventFlags;

// Core world & entity classes (src/dk4hd/)
class CObject;
class CSaveObject;
class CLocator;
class CWorldElement;
class CClimate;
class CWorldData;
class CWorld;
class CFleet;
class CFleetShip;
class CPlayerFleetData;
class CFleetElement;
class CMobileShip;
class CBattleGun;
class CShell;
class CMobileShipElement;
class CItem;
class CItemElement;
class CPerson;
class CPlayerPerson;
class CPersonElement;
class CTown;
class CAdman;
class CTownElement;
class CRemains;
class CRemainsElement;
class CForce;
class CForceFailure;
class CBattleResult;
class CForceElement;
class CShipBase;
class CShipObject;
class CShipType;
class CShipTypeElement;
class CShip;
class CShipElement;
class CCulture;
class CCultureElement;
class CScheme;
class CSchemeElement;
class CTradingItem;
class CTradingItemElement;
class CVillage;
class CVillageElement;
class CRequest;
class CRequestElement;

// Major scene / screen classes
class COceanMapData;
class COceanScene;
class CTownScene;
class CSeaAreaScene;
class CRouteMap;
class CTrade;
class CTradingView;
