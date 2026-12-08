#pragma once

#include <stddef.h>
#include <stdint.h>

enum {
    NUM_FLEET        = 0x45, // 69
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

// Fixed fleet initial data (24 bytes, copied by DK4HD sub_1402AC9A0 / sub_1402AED10).
struct FixFleet {
    uint8_t  commander;              // +0x00 PersonID
    uint8_t  ships[NUM_FLEETSHIP];   // +0x01 Predefined ShipID (100..207, 208 = empty)
    // +0x06..+0x07 natural alignment padding (0)
    uint32_t x;                      // +0x08 World X coordinate (0 unless spawned at sea)
    uint32_t y;                      // +0x0C World Y coordinate
    uint8_t  town;                   // +0x10 TownID (98 = at sea)
    uint8_t  fatigue;                // +0x11 Initial fatigue
    uint8_t  order;                  // +0x12 Initial fleet order / aim kind
    uint8_t  destination;            // +0x13 Target TownID (98 = none)
    uint8_t  targetPerson;           // +0x14 Target PersonID (236 = INVALID_PERSON)
    uint8_t  cargoGoods;             // +0x15 NPC cargo TradingItemID (106 = INVALID_TRADINGITEM)
    uint8_t  flags;                  // +0x16 Bit 0: dormant / inactive
    // +0x17 natural trailing padding (0)
};
static_assert(sizeof(FixFleet) == 0x18, "FixFleet size must be 0x18");
static_assert(offsetof(FixFleet, x) == 0x08, "FixFleet::x offset");
static_assert(offsetof(FixFleet, town) == 0x10, "FixFleet::town offset");
static_assert(offsetof(FixFleet, flags) == 0x16, "FixFleet::flags offset");

// Fixed force initial data (88 bytes, copied by DK4HD sub_1402ACE30).
struct FixForce {
    const char* name;                     // +0x00 Shift-JIS (CP932) force name
    uint8_t     leader;                   // +0x08 Leader PersonID
    uint8_t     kind;                     // +0x09 ForceKind (0..3)
    uint8_t     homeTown;                 // +0x0A Home TownID (98 = none / not yet active)
    // +0x0B natural alignment padding (0)
    uint32_t    funds;                    // +0x0C Starting money
    uint16_t    seaPower[NUM_SEAAREA];    // +0x10 Initial sea-area power values
    uint8_t     overlord;                 // +0x1E Overlord ForceID (26 = INVALID_FORCE)
    uint8_t     relation[NUM_FORCE];      // +0x1F Diplomatic relation with each force
    uint8_t     attitude[NUM_FORCE];      // +0x38 Attitude toward each force (default 50)
    // +0x51..+0x57 natural trailing padding (0)
};
static_assert(sizeof(FixForce) == 0x58, "FixForce size must be 0x58");
static_assert(offsetof(FixForce, leader) == 0x08, "FixForce::leader offset");
static_assert(offsetof(FixForce, funds) == 0x0C, "FixForce::funds offset");
static_assert(offsetof(FixForce, seaPower) == 0x10, "FixForce::seaPower offset");
static_assert(offsetof(FixForce, overlord) == 0x1E, "FixForce::overlord offset");
static_assert(offsetof(FixForce, relation) == 0x1F, "FixForce::relation offset");
static_assert(offsetof(FixForce, attitude) == 0x38, "FixForce::attitude offset");

// Fixed item data (32 bytes, copied by DK4HD sub_1402AD100).
struct FixItem {
    const char* name;         // +0x00 Shift-JIS (CP932) item name (max 24 bytes)
    uint32_t    price;        // +0x08 Base price
    uint32_t    searchX;      // +0x0C Search spot X (0xFFFFFFFF = none)
    uint32_t    searchY;      // +0x10 Search spot Y (0xFFFFFFFF = none)
    uint8_t     category;     // +0x14 ItemKind
    uint8_t     seaArea;      // +0x15 SeaAreaID (8 = INVALID_SEAAREA)
    uint8_t     cabinKind;    // +0x16 CabinKind for stat bonus (24 = INVALID_CABINKIND)
    uint8_t     bonus;        // +0x17 Stat/skill bonus value
    uint8_t     shopTown;     // +0x18 Guild shop TownID (98 = INVALID_TOWN)
    uint8_t     flags;        // +0x19 Item flags
    // +0x1A..+0x1F natural trailing padding (0)
};
static_assert(sizeof(FixItem) == 0x20, "FixItem size must be 0x20");
static_assert(offsetof(FixItem, price) == 0x08, "FixItem::price offset");
static_assert(offsetof(FixItem, searchX) == 0x0C, "FixItem::searchX offset");
static_assert(offsetof(FixItem, category) == 0x14, "FixItem::category offset");
static_assert(offsetof(FixItem, flags) == 0x19, "FixItem::flags offset");

// Fixed person initial data (56 bytes, copied by DK4HD sub_1402AD2E0).
struct FixPerson {
    const char* name;                    // +0x00 Shift-JIS first name
    const char* family;                  // +0x08 Shift-JIS family name (or nullptr)
    const char* middle;                  // +0x10 Shift-JIS middle name (or nullptr)
    uint32_t    exp1;                    // +0x18 Experience track 1
    uint32_t    exp2;                    // +0x1C Experience track 2
    uint8_t     params[NUM_ABILITY];     // +0x20 Six base character parameters
    uint8_t     sex;                     // +0x26 SexID
    uint8_t     country;                 // +0x27 CountryID / origin (0..20)
    uint8_t     charType;                // +0x28 character type (0..8): CPerson +0x0A, picks the dialogue variant
    uint8_t     zodiac;                  // +0x29 ZodiacID (13 = id % 12)
    uint8_t     force;                   // +0x2A ForceID (25/26 = none)
    uint8_t     bustup;                  // +0x2B Bustup / portrait ID
    uint8_t     faceLocation;            // +0x2C FaceLocation / style (0..6)
    // +0x2D..+0x2F natural alignment padding (0)
    uint32_t    flags;                   // +0x30 Bit 0: hidden from guild hunt / half-yearly wake
    // +0x34..+0x37 natural trailing padding (0)
};
static_assert(sizeof(FixPerson) == 0x38, "FixPerson size must be 0x38");
static_assert(offsetof(FixPerson, exp1) == 0x18, "FixPerson::exp1 offset");
static_assert(offsetof(FixPerson, params) == 0x20, "FixPerson::params offset");
static_assert(offsetof(FixPerson, sex) == 0x26, "FixPerson::sex offset");
static_assert(offsetof(FixPerson, faceLocation) == 0x2C, "FixPerson::faceLocation offset");
static_assert(offsetof(FixPerson, flags) == 0x30, "FixPerson::flags offset");

struct FixTownGoodsSpec {
    uint16_t goods;          // TradingItemID (106 = INVALID_TRADINGITEM)
    uint16_t devThreshold;   // Required development threshold
    uint16_t baseStock;      // Base supply stock
};
static_assert(sizeof(FixTownGoodsSpec) == 6, "FixTownGoodsSpec size must be 6");

struct FixTownShare {
    uint8_t force;           // ForceID (26 = INVALID_FORCE)
    uint8_t share;           // Share percentage (0..100)
};
static_assert(sizeof(FixTownShare) == 2, "FixTownShare size must be 2");

struct FixTownMarketSlot {
    uint8_t  flags;          // Bit 0: locked until origin item is used
    uint8_t  reserved;       // Padding / always 0
    uint16_t price;          // Initial market price
    uint16_t stock;          // Initial market stock
};
static_assert(sizeof(FixTownMarketSlot) == 6, "FixTownMarketSlot size must be 6");

// Fixed town data (132 bytes, copied by DK4HD sub_1402AE420 / sub_1402AED50).
struct FixTown {
    char              name[20];                       // +0x00 Inline Shift-JIS town name (NUL-padded)
    uint32_t          x;                              // +0x14 Block top-left X
    uint32_t          y;                              // +0x18 Block top-left Y
    uint32_t          harbourX;                       // +0x1C Harbour X
    uint32_t          harbourY;                       // +0x20 Harbour Y
    uint8_t           isCapital;                      // +0x24 1 = 3x3 region capital, 0 = 2x2 town
    uint8_t           region;                         // +0x25 Trade region / culture area (0..20)
    uint8_t           sight;                          // +0x26 RemainsID (26 = INVALID_REMAINS)
    // +0x27 natural alignment padding (0)
    FixTownGoodsSpec  goodsSpec[NUM_TOWN_MARKET];     // +0x28 Five trade-goods definitions
    uint16_t          flags;                          // +0x46 Bit 0: town exists at scenario start
    uint32_t          facilities;                     // +0x48 Facility bitmask (bits 0..11)
    FixTownShare      shares[NUM_TOWNSHARE];          // +0x4C Three (force, share%) pairs
    uint16_t          develop[NUM_TOWNDEVELOP];       // +0x52 [0] development, [1] armament
    // +0x56..+0x57 natural alignment padding (0)
    uint32_t          invest[NUM_TOWNDEVELOP];        // +0x58 Initial investment totals (0)
    FixTownMarketSlot market[NUM_TOWN_MARKET];        // +0x60 Initial market state for 5 slots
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
