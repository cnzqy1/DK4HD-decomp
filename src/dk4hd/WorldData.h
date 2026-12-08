#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Junction.h"
#include "Village.h"

class CSaveDataFile;
class CDllManager;
class CFleet;
class CPlayerFleetData;

// Compact byte-stored enum/integer helper matching MSVC /Od codegen
template <typename T>
struct TByteEnum {
    uint8_t m_byValue;
    T Get() const;
};

class CAngle {
public:
    uint8_t m_byAngle;
    CAngle();
    CAngle(int nAngle);
    CAngle operator+(int nDelta) const;
};

struct SClimateStream {
    CAngle m_Angle;
    int    m_nPower;
    SClimateStream();
};
static_assert(sizeof(SClimateStream) == 8, "SClimateStream size must be 8");

// Base classes matching RTTI hierarchy
class CSaveObject : public CObject {
public:
    CSaveObject() noexcept;
    virtual void Init(struct SGameSeed* pInfo) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
};

class CClimate {
public:
    SClimateStream GetCurrent(const struct tagPOINT& rPos) const;
    SClimateStream GetWind(const struct tagPOINT& rPos, int nMonth) const;
};

// Polymorphic date / calendar structs
struct SDate {
    SDate();
    SDate(uint32_t dwTime);
    SDate(int nYear, int nMonth, int nDay, int nTick);
    virtual ~SDate();

    int m_nYear;   // +0x08
    int m_nMonth;  // +0x0C
    int m_nDay;    // +0x10
    int m_nTick;   // +0x14
};
static_assert(sizeof(SDate) == 0x18, "SDate size must be 0x18");

struct SCalendar : public SDate {
    SCalendar();
    SCalendar(uint32_t dwTime);
    virtual ~SCalendar();

    int IsNewYear() const;
    int IsMonthStart() const; // 0x14010c040 (Force.cpp)
    int IsDayStart() const; // 0x1400f87e0 (Fleet.cpp)
    int IsMonthEnd() const; // 0x1400f8a10 (Fleet.cpp)
    int IsHalfYearStart() const; // 0x1400f8ce0 (Fleet.cpp)

    uint32_t m_dwTotalTicks; // +0x18
    int      m_nMonthPhase;    // +0x1C
    uint32_t m_dwUnk20;      // +0x20
};
static_assert(sizeof(SCalendar) == 0x28, "SCalendar size must be 0x28");

// Scenario initialization descriptor passed to Init()
struct SGameSeed {
    virtual ~SGameSeed();
    int GetPlayerPersonID() const;

    int          m_bFairData;        // +0x08
    int          m_nScenario;     // +0x0C
    char         m_szName1[17];   // +0x10..+0x20
    char         m_szName2[17];   // +0x21..+0x31
    char         m_szName3[17];   // +0x32..+0x42
    char         m_szName4[19];   // +0x43..+0x55
    int          m_nBirthMonth;   // +0x58
    int          m_nBirthDay;     // +0x5C
    int          m_anAnswer[3];   // +0x60..+0x6B
    CDllManager* m_pDllMgr;       // +0x70
};
static_assert(sizeof(SGameSeed) == 0x78, "SGameSeed size must be 0x78");
static_assert(offsetof(SGameSeed, m_nScenario) == 0x0C, "SGameSeed::m_nScenario");
static_assert(offsetof(SGameSeed, m_nBirthMonth) == 0x58, "SGameSeed::m_nBirthMonth");
static_assert(offsetof(SGameSeed, m_pDllMgr) == 0x70, "SGameSeed::m_pDllMgr");

// Static / dynamic world fixed-data structures
struct FixCulture {
    const char* name;           // +0x00
    uint8_t     seaArea;        // +0x08
    uint8_t     unk09[2];       // +0x09
    uint16_t    priceRate[105]; // +0x0C
};
static_assert(sizeof(FixCulture) == 0xE0, "FixCulture size must be 0xE0");

struct FixFleet {
    uint8_t             commander;  // +0x00
    TByteEnum<int>      ships[5];   // +0x01
    SPoint              pos;        // +0x08
    TByteEnum<int>      town;       // +0x10
    uint8_t             fatigue;    // +0x11
    uint8_t             order;      // +0x12
    uint8_t             destination;// +0x13
    uint8_t             targetPerson;// +0x14
    uint8_t             cargoGoods; // +0x15
    uint8_t             flags;      // +0x16
};
static_assert(sizeof(FixFleet) == 0x18, "FixFleet size must be 0x18");
static_assert(offsetof(FixFleet, pos) == 0x08, "FixFleet::pos");
static_assert(offsetof(FixFleet, town) == 0x10, "FixFleet::town");

struct FixForce {
    const char* name;          // +0x00
    uint8_t     leader;        // +0x08
    uint8_t     kind;          // +0x09
    uint8_t     homeTown;      // +0x0A
    uint32_t    funds;         // +0x0C
    uint16_t    seaPower[7];   // +0x10
    uint8_t     overlord;      // +0x1E
    uint8_t     relation[25];  // +0x1F
    uint8_t     attitude[25];  // +0x38
};
static_assert(sizeof(FixForce) == 0x58, "FixForce size must be 0x58");

struct FixItem {
    const char* name;       // +0x00
    uint32_t    price;      // +0x08
    SPoint      searchPos;  // +0x0C
    uint8_t     category;   // +0x14
    uint8_t     seaArea;    // +0x15
    uint8_t     cabinKind;  // +0x16
    uint8_t     bonus;      // +0x17
    uint8_t     shopTown;   // +0x18
    uint8_t     flags;      // +0x19
};
static_assert(sizeof(FixItem) == 0x20, "FixItem size must be 0x20");

struct FixPersonName {
    const char* GetFullName() const;

    const char* first;   // +0x00
    const char* family; // +0x08
    const char* middle; // +0x10
};
static_assert(sizeof(FixPersonName) == 0x18, "FixPersonName size must be 0x18");

struct FixPerson {
    const char* name;         // +0x00
    const char* family;       // +0x08
    const char* middle;       // +0x10
    uint32_t    exp1;         // +0x18
    uint32_t    exp2;         // +0x1C
    uint8_t     params[6];    // +0x20
    uint8_t     sex;          // +0x26
    uint8_t     country;      // +0x27
    uint8_t     charType;     // +0x28
    uint8_t     zodiac;       // +0x29
    uint8_t     force;        // +0x2A
    uint8_t     bustup;       // +0x2B
    uint8_t     faceLocation; // +0x2C
    uint32_t    flags;        // +0x30
};
static_assert(sizeof(FixPerson) == 0x38, "FixPerson size must be 0x38");

struct FixRemains {
    const char* name; // +0x00
};
static_assert(sizeof(FixRemains) == 0x08, "FixRemains size must be 0x08");

struct FixShip {
    const char*        name;       // +0x00
    uint8_t            captain;      // +0x08
    TByteEnum<int>     shipType;   // +0x09
    uint16_t           equipFlags;      // +0x0A
    uint8_t            mastFlags[3];   // +0x0C
    uint8_t            cabins[31]; // +0x0F
    uint8_t            gunType;      // +0x2E
};
static_assert(sizeof(FixShip) == 0x30, "FixShip size must be 0x30");

struct FixShipType {
    const char* name;       // +0x00
    uint8_t     grade;      // +0x08
    uint16_t    durability; // +0x0A
    uint32_t    price;      // +0x0C
    uint8_t     mastFlags[3];   // +0x10
    uint16_t    equipFlags;      // +0x14
    uint8_t     cabins[31]; // +0x16
    uint8_t     gunType;      // +0x35
    uint16_t    requiredDevelop;      // +0x36
    uint8_t     areaFlags;      // +0x38
};
static_assert(sizeof(FixShipType) == 0x40, "FixShipType size must be 0x40");

struct FixTownGoodsSpec {
    uint16_t goods;
    uint16_t devThreshold;
    uint16_t baseStock;
};
static_assert(sizeof(FixTownGoodsSpec) == 6, "FixTownGoodsSpec size must be 6");

struct FixTownShare {
    uint8_t force;
    uint8_t share;
};
static_assert(sizeof(FixTownShare) == 2, "FixTownShare size must be 2");

struct FixTownMarketSlot {
    uint8_t  flags;
    uint8_t  reserved;
    uint16_t price;
    uint16_t stock;
};
static_assert(sizeof(FixTownMarketSlot) == 6, "FixTownMarketSlot size must be 6");

struct STownFashion {
    uint8_t goods;
    uint8_t progress;
};
static_assert(sizeof(STownFashion) == 2, "STownFashion size must be 2");

struct FixTown {
    char               name[20];        // +0x00
    SPoint             pos;             // +0x14
    SPoint             harbourPos;      // +0x1C
    uint8_t            isCapital;       // +0x24
    TByteEnum<int>     region;          // +0x25
    uint8_t            sight;           // +0x26
    FixTownGoodsSpec   goodsSpec[5];    // +0x28
    uint16_t           flags;           // +0x46
    uint32_t           facilities;      // +0x48
    FixTownShare       shares[3];       // +0x4C
    uint16_t           develop[2];      // +0x52
    uint32_t           invest[2];       // +0x58
    FixTownMarketSlot  market[5];       // +0x60
    STownFashion       fashionGoods[2]; // +0x7E
    uint16_t           state;           // +0x82
};
static_assert(sizeof(FixTown) == 0x84, "FixTown size must be 0x84");

struct FixTradingItem {
    const char* name;        // +0x00
    uint16_t    basePrice;   // +0x08
    uint8_t     category;    // +0x0A
    uint8_t     originItem;  // +0x0B
    uint16_t    devPerGrade; // +0x0C
    uint8_t     flags;       // +0x0E
};
static_assert(sizeof(FixTradingItem) == 0x10, "FixTradingItem size must be 0x10");

// Core world state / calendar / weather / wind controller
class CWorldData : public CSaveObject, public CWorldElement, public CClimate {
public:
    CWorldData();
    virtual ~CWorldData();

    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    SCalendar GetCalendar() const;
    SDate GetDate() const;
    int GetMonth() const;
    void GetMonthDayTick(int* pnMonth, int* pnDay, int* pnTick) const;
    void GetStream(CAngle* pAngle, int* pnPower) const;
    void GetWind(CAngle* pAngle, int* pnPower) const;
    int GetWindDir() const;
    int GetWindStrength() const;
    void SetWeather(int eWeather, int nDuration);

    uint32_t           m_dwTime;            // +0x10
    uint8_t            m_byWeather;         // +0x14
    uint8_t            m_pad15[3];          // +0x15..+0x17
    uint32_t           m_dwNextWeatherTime; // +0x18
    TByteEnum<int>     m_byWindDir;         // +0x1C
    TByteEnum<int>     m_byWindStrength;    // +0x1D
    uint8_t            m_byPlayerSeaArea;   // +0x1E
    uint8_t            m_pad1F;             // +0x1F
};
static_assert(sizeof(CWorldData) == 0x20, "CWorldData size must be 0x20");
static_assert(offsetof(CWorldData, m_dwTime) == 0x10, "CWorldData::m_dwTime");
static_assert(offsetof(CWorldData, m_dwNextWeatherTime) == 0x18, "CWorldData::m_dwNextWeatherTime");
static_assert(offsetof(CWorldData, m_byWindDir) == 0x1C, "CWorldData::m_byWindDir");

int GetDaysInMonth(int nMonth);
const FixCulture* GetFixCulture(int nID);
const FixFleet* GetFixFleet(int nID);
const char* GetFixForceName(int nID);
const FixPersonName* GetFixPersonName(int nID);
const FixRemains* GetFixRemains(int nID);
const FixShip* GetFixShip(int nID);
const FixShipType* GetFixShipType(int nID);
const FixTown* GetFixTown(int nID);
const char* GetFixTownName(int nID);
const FixTradingItem* GetFixTradingItem(int nID);
int GetZodiacAbility(int nZodiac, int nAbility);
int GetZodiacFromDate(int nMonth, int nDay);
