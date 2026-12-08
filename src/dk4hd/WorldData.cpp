#include "WorldData.h"
#include <windows.h>

enum EForce : int;
enum EItem : int;
enum ETown : int;
enum EPerson : int;
enum EPersonKind : int;
enum EWeather : int;
extern void fn_1400ef9a0(void*);
extern int fn_1400f3db0(int);
extern void fn_1400ed120(void*, int, int);
extern void fn_1400fe1b0(void*, const SPoint&);
extern void fn_1400ef940(void*, int);

// ---------------------------------------------------------------------------
// External engine / world declarations used by WorldData.cpp
// ---------------------------------------------------------------------------

class CSaveDataFile {
public:
    template <typename T> BOOL Read(T* pVal, DWORD nOpt);
    template <typename T> BOOL Write(const T* pVal, DWORD nOpt);
    uint64_t ReadByte(uint8_t* pVal, DWORD nOpt);
    uint64_t WriteByte(const uint8_t* pVal, DWORD nOpt);
};

class CDllManager {
public:
    CDllManager(int nDllID);
    virtual ~CDllManager();

    const FixFleet* GetFixFleet(int nID);
    const FixForce* GetFixForce(int nID);
    const FixItem* GetFixItem(int nID);
    const FixPerson* GetFixPerson(int nID);
    const FixTown* GetFixTown(int nID);
    void Free();

    void* m_hModule; // +0x08
};
static_assert(sizeof(CDllManager) == 0x10, "CDllManager size must be 0x10");

class CFleetShip {
public:
    void SetShip(int nShipID);
    void Clear();

    uint8_t m_pad00[0x10];
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size must be 0x10");

// CTownNavigator (0x40, RTTI, derives CRouteNavigator; the full class is in RouteNavigator.h): bytes only.
class CTownNavigator {
public:
    uint8_t m_pad00[0x40]; // +0x00..+0x3F
};
static_assert(sizeof(CTownNavigator) == 0x40, "CTownNavigator size must be 0x40");
class CRouteNavigator {
public:
    void Reset(); // 0x1400fccb0 (Fleet.cpp)
};

class CPerson : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    EPerson GetID() const;
    EPersonKind GetPersonKind() const;
    int GetMaxHP() const;

    void Init(const FixPerson* pFix);
    void Init(int nPersonID);

    uint8_t  m_bySex;          // +0x08
    uint8_t  m_byCountry;      // +0x09
    uint8_t  m_byCharType;     // +0x0A
    uint8_t  m_byZodiac;       // +0x0B
    uint8_t  m_byForce;        // +0x0C
    uint8_t  m_byCondition;    // +0x0D
    uint8_t  m_byMood;         // +0x0E
    uint8_t  m_abyAbility[6];   // +0x0F..+0x14
    uint8_t  m_pad15[3];       // +0x15..+0x17
    uint32_t m_dwPhysicalExp;         // +0x18
    uint32_t m_dwMentalExp;         // +0x1C
    uint16_t m_wHP;         // +0x20
    uint8_t  m_byUnk22;        // +0x22
    uint8_t  m_abyEquip[5];    // +0x23..+0x27
    uint8_t  m_byBustup;       // +0x28
    uint8_t  m_byFaceLocation; // +0x29
    uint8_t  m_pad2A[2];       // +0x2A..+0x2B
    uint32_t m_dwFlags;        // +0x2C
};
static_assert(sizeof(CPerson) == 0x30, "CPerson size must be 0x30");

class CPlayerPerson : public CPerson {
public:
    virtual void Init(SGameSeed* pInfo);

    char     m_szFirstName[17];    // +0x30..+0x40
    char     m_szFamilyName[17];    // +0x41..+0x51
    char     m_szMiddleName[17];    // +0x52..+0x62
    uint8_t  m_byBirthMonth;   // +0x63
    uint8_t  m_byBirthDay;     // +0x64
    char     m_szForceName[19];    // +0x65..+0x77
    uint32_t m_dwPersonFlags;        // +0x78
    uint8_t  m_byWaterRate;        // +0x7C
    uint8_t  m_byTreasureMapItem;        // +0x7D
};
static_assert(offsetof(CPlayerPerson, m_byBirthMonth) == 0x63, "CPlayerPerson::m_byBirthMonth");
static_assert(offsetof(CPlayerPerson, m_dwPersonFlags) == 0x78, "CPlayerPerson::m_dwPersonFlags");

class CFleet : public CSaveObject, public CLocator {
public:
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetID();                                        // 0x1400f2f20 (Fleet.cpp)
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    virtual SPoint GetPos() const;
    virtual int GetLocatorObject() const;

    uint8_t     m_byCommander;  // +0x10
    uint8_t     m_pad11[7];     // +0x11..+0x17
    CFleetShip  m_aShip[5];    // +0x18..+0x67
    SPoint      m_Pos;          // +0x68..+0x6F
    uint8_t     m_byTown;       // +0x70
    uint8_t     m_byFatigue;    // +0x71
    uint8_t     m_byOrder;      // +0x72
    uint8_t     m_byDestTown;   // +0x73
    uint8_t     m_byCargoGoods; // +0x74
    uint8_t     m_byUnk75;      // +0x75
    uint8_t     m_pad76[6];     // +0x76..+0x7B
    uint8_t     m_byCargoLoads; // +0x7C
    uint8_t     m_pad7D[3];     // +0x7D..+0x7F
    uint8_t     m_byFlags;      // +0x80
    uint8_t     m_pad81[7];     // +0x81..+0x87
    CTownNavigator m_RouteNav;     // +0x88..+0xC7
};
static_assert(offsetof(CFleet, m_Pos) == 0x68, "CFleet::m_Pos");
static_assert(offsetof(CFleet, m_RouteNav) == 0x88, "CFleet::m_RouteNav");
static_assert(sizeof(CFleet) == 0xC8, "CFleet size must be 0xC8");

class CPlayerFleetData {
public:
    EWeather GetWeather();
};

class CFleetElement {
public:
    int GetPlayerFleetID() const;           // 0x1400f3e00 (Fleet.cpp)
    CPlayerFleetData* GetPlayerFleet();
    CFleet* GetPlayerFleetRaw(); // 0x14009bd40 [DeckPersonnel.cpp]
};

class CDk4Game {
public:
    int GetCurSceneType() const;
};

class CCulture : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetID() const;

    const char* m_pszName;         // +0x08
    uint8_t     m_bySeaArea;       // +0x10
    uint8_t     m_abyUnk11[2];     // +0x11..+0x12
    uint8_t     m_pad13;           // +0x13
    uint16_t    m_awPrice[105];// +0x14..+0xE5
};
static_assert(offsetof(CCulture, m_awPrice) == 0x14, "CCulture::m_awPrice");

class CForce : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    EForce GetID() const;

    uint8_t  m_byLeader;       // +0x08
    uint8_t  m_byKind;         // +0x09
    uint8_t  m_byHomeTown;     // +0x0A
    uint8_t  m_pad0B;          // +0x0B
    uint32_t m_dwMoney;        // +0x0C
    uint16_t m_awSeaPower[7];  // +0x10..+0x1D
    uint8_t  m_byOverlord;     // +0x1E
    uint8_t  m_abyRelation[25];// +0x1F..+0x37
    uint8_t  m_abyAttitude[25];// +0x38..+0x50
    uint8_t  m_byUnk51;        // +0x51
    uint8_t  m_byUnk52;        // +0x52
    uint8_t  m_byUnk53;        // +0x53
};
static_assert(offsetof(CForce, m_byUnk53) == 0x53, "CForce::m_byUnk53");

class CItem : public CSaveObject, public CLocator {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    virtual SPoint GetPos() const;
    virtual int GetLocatorObject() const;

    EItem GetID() const;

    char     m_szName[25];   // +0x10..+0x28
    uint8_t  m_byKind;   // +0x29
    uint8_t  m_pad2A[2];     // +0x2A..+0x2B
    uint32_t m_dwPrice;      // +0x2C
    SPoint   m_SearchPos;    // +0x30..+0x37
    uint8_t  m_bySeaArea;    // +0x38
    uint8_t  m_byCabinKind;  // +0x39
    uint8_t  m_byBonus;      // +0x3A
    uint8_t  m_byShopTown;   // +0x3B
    uint8_t  m_byFlags;      // +0x3C
};
static_assert(offsetof(CItem, m_byFlags) == 0x3C, "CItem::m_byFlags");

class CRemains : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetID() const;

    uint8_t m_byFlags; // +0x08
};

class CShipBase {
public:
    virtual void DummyShipBase();
    int GetMaxCrew() const;
    int GetMinCrew() const;
    int GetMaxDurability() const;
};

class CShipObject : public CShipBase {
public:
};

struct SShipLoad {
    void Clear(); // 0x1400fce60 (Fleet.cpp)
    uint64_t m_qwUnk00;
};
static_assert(sizeof(SShipLoad) == 8, "SShipLoad size must be 8");

class CShip : public CShipObject, public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetID() const;

    char       m_szName[19];    // +0x10 (CSaveObject + 0x08)
    uint8_t    m_abyMastFlags[3];   // +0x23 (CSaveObject + 0x1B)
    uint8_t    m_abyCabinKind[31]; // +0x26 (CSaveObject + 0x1E)
    uint8_t    m_pad45;         // +0x45 (CSaveObject + 0x3D)
    uint16_t   m_awSupply[2];    // +0x46 (CSaveObject + 0x3E)
    uint16_t   m_wDurability;   // +0x4A (CSaveObject + 0x42)
    uint16_t   m_wCrew;         // +0x4C (CSaveObject + 0x44)
    uint16_t   m_wEquipFlags;        // +0x4E (CSaveObject + 0x46)
    uint8_t    m_byCaptain;       // +0x50 (CSaveObject + 0x48)
    uint8_t    m_byShipType;    // +0x51 (CSaveObject + 0x49)
    uint8_t    m_byGunType;       // +0x52 (CSaveObject + 0x4A)
    uint8_t    m_byFigureHead;       // +0x53 (CSaveObject + 0x4B)
    uint8_t    m_byTown;       // +0x54 (CSaveObject + 0x4C)
    uint8_t    m_pad55[3];      // +0x55..+0x57
    SShipLoad  m_asLoad[5];     // +0x58 (CSaveObject + 0x50)
};
static_assert(offsetof(CShip, m_szName) == 0x10, "CShip::m_szName");
static_assert(offsetof(CShip, m_asLoad) == 0x58, "CShip::m_asLoad");

class CShipType : public CShipBase, public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetID() const;

    const char* m_pszName;       // +0x10 (CSaveObject + 0x08)
    uint8_t     m_byGrade;       // +0x18 (CSaveObject + 0x10)
    uint8_t     m_pad19;         // +0x19 (CSaveObject + 0x11)
    uint16_t    m_wBaseDurability;   // +0x1A (CSaveObject + 0x12)
    uint32_t    m_dwPrice;       // +0x1C (CSaveObject + 0x14)
    uint8_t     m_abyMastFlags[3];   // +0x20 (CSaveObject + 0x18)
    uint8_t     m_pad23;         // +0x23 (CSaveObject + 0x1B)
    uint16_t    m_wEquipFlags;        // +0x24 (CSaveObject + 0x1C)
    uint8_t     m_abyCabinKind[31]; // +0x26 (CSaveObject + 0x1E)
    uint8_t     m_byGunType;       // +0x45 (CSaveObject + 0x3D)
    uint16_t    m_wRequiredDevelop;        // +0x46 (CSaveObject + 0x3E)
    uint8_t     m_byAreaFlags;       // +0x48 (CSaveObject + 0x40)
};
static_assert(offsetof(CShipType, m_pszName) == 0x10, "CShipType::m_pszName");
static_assert(offsetof(CShipType, m_byAreaFlags) == 0x48, "CShipType::m_byAreaFlags");

enum ETown : int;

class CTown : public CSaveObject, public CLocator {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    virtual SPoint GetPos() const;
    virtual int GetLocatorObject() const;

    ETown GetID() const;

    uint16_t          m_wFlags;             // +0x10
    uint16_t          m_pad12;              // +0x12
    uint32_t          m_dwFacilities;       // +0x14
    FixTownShare      m_aShares[3];         // +0x18..+0x1D
    uint16_t          m_awDevelop[2];       // +0x1E..+0x21
    uint16_t          m_pad22;              // +0x22
    uint32_t          m_adwInvest[2];       // +0x24..+0x2B
    FixTownMarketSlot m_aMarket[5];         // +0x2C..+0x49
    uint16_t          m_awPriceRate[19];// +0x4A..+0x6F
    STownFashion      m_aFashion[2];   // +0x70..+0x73
    uint16_t          m_wState;      // +0x74 state kind (12 = normal), +0x75 its month count
};
static_assert(offsetof(CTown, m_aMarket) == 0x2C, "CTown::m_aMarket");
static_assert(offsetof(CTown, m_wState) == 0x74, "CTown::m_wState");

class CTradingItem : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    void Init(SGameSeed* pInfo);
    int Save(CSaveDataFile* pFile) const;
    int Load(CSaveDataFile* pFile);

    int GetID() const;

    const char* m_pszName;      // +0x08
    uint16_t    m_wBasePrice;   // +0x10
    uint16_t    m_wDevPerGrade; // +0x12
    uint8_t     m_byCategory;   // +0x14
    uint8_t     m_byOriginItem; // +0x15
    uint8_t     m_byFlags;      // +0x16
    uint8_t     m_pad17;        // +0x17
    uint32_t    m_dwUnk18;      // +0x18
    uint32_t    m_dwUnk1C;      // +0x1C
    int         m_nUnk20;       // +0x20
    int         m_nUnk24;       // +0x24
    uint32_t    m_dwUnk28;      // +0x28
    uint32_t    m_dwUnk2C;      // +0x2C
    uint32_t    m_dwUnk30;      // +0x30
};
static_assert(offsetof(CTradingItem, m_dwUnk30) == 0x30, "CTradingItem::m_dwUnk30");

struct SZodiac {
    int GetAbility(int nAbility) const;

    const char* pszName;
    int         anAbility[6];
};

enum EAbility { ABILITY_BODY = 0 };
enum EFleet { FLEET_MIN = 0 };
enum ETown { TOWN_MIN = 0 };

extern CFleetElement* GetFleetElement();
extern CDk4Game* GetDk4Game();
extern int GetCrtRandMod(int nMax);
template <typename T> T Clamp(T nMin, T nVal, T nMax);  // 0x14007eeb0 (CombatCrew.cpp)
extern int GetWorldDllID(int nScenario);

extern int ScenarioToPerson(int nScenario);
extern int DayToIndex(int nDay);
extern const char* FormatPersonFullName(const char* pszFirst, const char* pszMiddle, const char* pszFamily);
extern int GetSeaAreaFromPos(const POINT& rPos);

// ---------------------------------------------------------------------------
// Static / global world tables
// ---------------------------------------------------------------------------

static const int g_anDaysInMonth[12] = {
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

static int g_anMonthStartDay[12];
static int g_anDayToMonth[365];

static FixFleet g_aFixFleet[69];
static FixTown  g_aFixTown[97];

static int g_anZodiacAbility[12][6] = {
    { 1, 1, 0, 1, 2, 1 },
    { 1, 1, 1, 1, 0, 2 },
    { 0, 1, 2, 1, 1, 1 },
    { 2, 1, 1, 1, 1, 0 },
    { 1, 0, 2, 1, 2, 0 },
    { 1, 1, 1, 0, 1, 2 },
    { 1, 1, 1, 2, 1, 0 },
    { 2, 0, 1, 0, 1, 2 },
    { 0, 2, 1, 2, 0, 1 },
    { 2, 1, 0, 1, 1, 1 },
    { 0, 1, 1, 1, 2, 1 },
    { 1, 2, 1, 1, 0, 1 },
};

static int g_anZodiacBoundaryDay[12] = {
    20, 18, 20, 20, 21, 21, 22, 22, 23, 23, 22, 21
};

static const FixCulture g_aFixCulture[21] = {
    { "\x83""C\x83M\x83\x8a\x83X", 0, { 7, 4 }, { 800,1230,1550,910,1250,700,1150,1400,1250,1400,1500,1550,1700,1300,720,700,3100,1400,1480,520,3000,1900,8750,8900,6800,8600,3450,3100,1750,3500,3300,3650,6200,3450,3680,1550,1400,1280,2000,9000,4500,9500,1750,4500,3300,2350,2900,850,1400,4000,1050,1550,1500,5800,1350,5150,6000,2200,4650,2100,4800,4750,5650,4300,2900,2800,4200,4500,4200,3950,3000,2800,3150,5750,9100,8050,7750,7850,4300,3400,4600,4600,1650,4500,2800,3200,2500,3050,1600,2950,2100,3500,1000,1250,1600,2150,1700,3200,2350,1350,1500,1950,1400,2100,1850 } },
    { "\x83t\x83\x89\x83\x93\x83h\x83\x8b", 0, { 5, 7 }, { 750,1200,1350,850,1140,700,1250,1450,1150,1400,1520,1600,1750,1200,1200,850,3000,1400,1480,500,2950,1900,8550,8700,6600,8450,3600,3100,1650,3500,3250,3500,6000,3400,3600,980,1500,1270,2000,9000,4500,9450,1500,4200,3300,2250,2800,1450,1400,4000,900,1750,1500,5600,1320,5050,5950,2150,4850,2150,4700,4600,5500,4300,2850,2700,4200,4400,4250,3900,3000,2750,3100,5550,9100,8100,7650,7900,4100,3400,4400,4550,1550,4500,2750,3000,2600,3000,1500,2850,2100,3550,1350,1300,1750,2000,2100,3200,2350,1350,1500,1850,1400,2050,1800 } },
    { "\x83h\x83""C\x83""c", 0, { 1, 2 }, { 1000,1200,1450,770,1220,600,1150,1200,1280,1450,1450,1680,1830,1350,870,750,3100,1400,1500,430,3000,1900,8800,8800,6800,8650,3550,3150,1800,3600,3400,3550,5750,3550,3700,1400,1000,1350,2000,9000,4450,9500,1900,4300,3350,2350,3000,1750,1400,4150,1150,1800,1550,6050,1300,5200,6050,2250,4550,2050,4650,4600,5450,4400,3000,2800,4200,4550,4400,3950,2700,2800,3300,5800,9150,8000,7800,7900,4300,3400,4450,4650,1750,4500,2750,2950,2500,3050,1600,3050,2150,3700,1200,1300,1250,1800,2300,3300,2400,1400,1400,1900,1250,2150,1750 } },
    { "\x96k\x89\xa2", 0, { 2, 1 }, { 950,1250,1500,720,1280,600,1250,1400,1250,1450,1450,1700,1850,1400,850,700,3200,1450,1550,450,3100,2000,8850,9000,6900,8700,3700,3200,1900,3800,3450,3600,5850,3620,3500,1650,1250,1450,2000,9000,4500,9600,1800,4400,3300,2450,3300,1600,1300,4000,1100,2000,1600,6300,1300,5350,6050,2400,4600,1850,4750,4620,5600,4450,3100,2800,4200,4620,4400,4000,2450,2850,3150,5800,9250,8300,7900,8100,4300,3400,4700,4750,1800,4500,2700,3020,2600,3150,1550,2920,2400,3500,1400,1150,1750,1250,2100,3250,2450,1500,1250,1950,1100,2250,1900 } },
    { "\x83|\x83\x8b\x83g\x83K\x83\x8b", 1, { 3, 3 }, { 1200,1500,1450,830,1000,740,1250,1300,1200,1400,1420,1350,1650,800,640,550,2900,1300,1400,370,2800,1700,7550,7550,5450,7400,3300,2700,1550,3350,3200,3400,4600,3300,3600,1200,1580,1250,1900,9000,4500,9200,2000,4450,3220,2050,2500,1650,1100,3900,1000,1950,1400,5220,1210,4650,5100,1950,4750,2300,4400,4350,5250,4100,2500,2650,4200,4300,4000,3850,3000,2750,3050,5450,9150,8150,7450,8000,4020,3300,4000,4300,1550,4500,2550,2970,2350,2950,1600,2950,2100,3600,1450,1350,1750,2000,2100,3050,1950,1550,1700,1450,1550,1950,1500 } },
    { "\x83X\x83y\x83""C\x83\x93", 1, { 2, 1 }, { 1150,1550,1450,850,950,770,1280,1320,1200,1350,1400,1400,1450,820,600,850,2900,1300,1400,550,2700,1700,7600,7600,5350,7350,3150,2700,1650,3300,3100,3450,4580,3280,3600,1300,1600,1220,1900,9000,4450,9300,1950,4300,2980,1900,2450,1700,1150,3850,950,1850,1300,5220,1100,4600,5050,1800,4750,2350,4350,4150,5200,4100,2450,2600,4200,4320,4050,3850,3000,2700,3050,5450,9000,8000,7200,7750,4020,3300,4380,4200,1750,4200,2600,2980,2600,2950,1500,2850,2100,3700,1550,1250,1750,2000,2100,3000,1850,1600,1700,1500,1600,1900,1300 } },
    { "\x83""C\x83^\x83\x8a\x83""A", 1, { 6, 6 }, { 750,1450,1400,960,820,870,1450,1400,1350,1350,1350,1550,1500,1370,630,900,3000,1350,1400,450,2600,1700,7500,7700,5500,7200,3350,2950,1750,3550,3250,3500,4900,3500,3650,1250,1750,1100,2000,9000,4500,9400,1700,4400,2950,1500,2400,1800,1450,4100,1050,1550,1300,4850,1190,4450,5000,1900,4980,2500,4550,4100,5350,4200,2550,2700,4200,4370,4200,4050,3050,2650,3250,5550,9050,8050,7300,7800,4100,3300,4400,4250,1750,4400,2650,3100,2630,2950,1400,2950,2200,3800,1600,1250,2100,1900,2350,2900,1650,1700,1600,2050,1880,1950,2000 } },
    { "\x83M\x83\x8a\x83V\x83\x83", 1, { 2, 4 }, { 700,1350,1400,1100,860,840,1350,1450,1350,1400,1400,1450,1650,1420,1220,800,2900,1400,1480,370,2500,1700,7500,7650,5450,7300,3300,3000,1750,3600,3350,3450,4400,3500,3300,1500,1700,1050,1900,9000,4500,9500,1750,4300,3000,1650,2200,1550,1220,3850,1130,1850,1500,5000,1150,3400,4400,2100,4450,2100,4650,4750,5250,4200,2300,2600,4200,4350,4150,3900,3200,2600,3100,5500,9100,8100,7400,7900,4100,3300,4000,4200,1800,4500,2650,3050,2700,2900,1500,3000,2700,4500,1700,1350,2000,1950,2300,2850,1350,1850,1550,1800,1800,1900,2000 } },
    { "\x83g\x83\x8b\x83R", 1, { 4, 3 }, { 880,1400,1450,1130,750,800,1300,1420,1200,1350,1500,1640,1700,1370,1150,840,2900,1400,1450,550,2500,1700,7200,7650,4600,7000,3400,3050,1800,3750,3100,3700,3300,3550,3850,950,50,50,50,9000,4500,9450,1800,4100,3050,1800,2100,1400,1050,3550,1050,1600,1500,4800,1200,3150,4050,2200,4250,2200,4200,3850,5400,4300,2700,2700,4200,4200,2650,3900,3000,2850,3100,5250,9000,8000,7600,7700,3850,3250,4350,4300,1850,4450,2600,2950,2700,2950,1500,2900,2300,4650,1800,1650,2200,1940,2150,2400,1250,2000,1650,1800,1750,2000,2150 } },
    { "\x83G\x83W\x83v\x83g", 1, { 3, 2 }, { 1250,1350,1420,1150,1220,700,1250,1400,1100,1400,1350,1660,1750,1070,1200,860,2800,1350,1350,450,2000,1700,6850,6950,4400,6550,2900,2800,1770,3350,2500,3550,2950,3450,3500,1050,750,700,600,8900,4500,9300,1750,4200,3000,1900,1800,1100,620,3450,700,1550,1550,4750,1300,2850,3900,2300,4550,2050,4250,3950,5300,3150,2600,2700,4200,3200,2800,3850,2900,2880,2950,5300,9000,8000,7500,7700,3850,2350,4050,3900,1600,4450,2450,2850,2500,2900,1650,2850,2850,4600,1750,1600,1950,2100,2350,2250,1650,2100,1600,1650,1650,1850,2200 } },
    { "\x90\xbc\x83""A\x83t\x83\x8a\x83J", 2, { 2, 1 }, { 1600,1750,1850,1750,1800,1080,1600,1900,1550,1450,1350,1550,1900,1100,1050,550,2600,1040,1250,700,1500,1650,3400,3500,3000,3250,2300,1600,1850,2900,2250,1850,2200,2800,3000,1300,1240,1300,1200,6100,3900,6500,2750,3700,2450,2100,2000,900,950,2750,1220,1450,1900,3600,1550,2500,2800,2500,2350,1950,2000,1850,3450,2350,2100,2600,4400,2450,1950,3050,2250,3450,2650,4650,6600,6500,5950,6050,3250,2000,4200,2900,1750,4400,2020,2050,2000,1800,1650,2450,2950,4400,1850,1750,1850,1900,1600,1650,1550,2000,1500,1100,1700,1450,2100 } },
    { "\x93\x8c\x83""A\x83t\x83\x8a\x83J", 2, { 3, 2 }, { 1700,1650,1900,1800,1850,1100,1700,1950,1550,1500,1300,2100,2100,1600,1000,880,2400,1000,1250,850,1600,1650,2800,2950,2700,2720,2100,1700,2450,2200,2600,1780,2270,3250,2950,1400,700,800,700,6100,4350,7000,2800,3500,2350,2300,2400,950,1050,2700,1170,1550,1950,3400,1600,2400,2600,3000,2400,1750,2050,1850,2950,2300,2150,2500,4600,2250,1800,3000,2400,3520,2400,4550,6600,6400,5750,5800,3150,2200,4000,2800,1920,4420,1900,1900,2200,1700,1670,2350,3100,4600,1900,1850,1950,2000,1550,1650,1500,2100,1350,1050,2000,1400,2400 } },
    { "\x83""A\x83\x89\x83u", 3, { 1, 3 }, { 1250,950,1600,1500,1400,1020,1400,1600,1370,1550,1280,1700,1420,1360,1150,360,2200,1000,1170,750,1700,2000,2350,2450,2150,2220,2400,1400,2960,1750,3400,2800,2300,3750,3150,950,50,50,50,9000,4400,9500,2650,3400,2200,2500,3000,1000,1100,2600,1120,1750,1400,3050,1200,2200,2400,3500,3250,2150,3800,4350,3000,2500,2500,2400,4900,3200,1900,2700,2500,2500,2400,4250,8100,7000,6800,6700,3500,3600,4400,2400,2550,4550,1850,1900,3000,1600,2000,2350,3900,5850,2000,1950,2120,2150,1850,1500,1450,2400,1400,1850,2300,1150,2900 } },
    { "\x83""C\x83\x93\x83h", 3, { 4, 1 }, { 1350,770,1700,1550,1400,780,70,1500,1370,1550,1250,1520,1720,1500,1200,500,1900,820,1150,780,1750,2600,1650,1700,1500,1600,2700,1200,3100,1300,4050,2350,2250,4000,3250,1150,750,850,800,8900,4350,9200,2950,3250,2100,2550,3400,1400,650,2400,1100,1650,1200,2950,1320,2450,1850,4000,2700,2250,3550,4100,2800,3000,2100,2300,5450,2500,1700,2500,2800,1950,2100,3950,7500,6500,7000,6400,2100,4100,4600,2200,2650,4550,1550,1600,3000,1250,1600,2300,4000,6200,2150,2200,2150,2200,1750,1450,1800,2600,1050,1900,2450,1050,2800 } },
    { "\x83""C\x83\x93\x83h\x83V\x83i", 4, { 2, 0 }, { 1400,750,1880,1700,1150,1000,850,1210,1400,1500,880,2120,2300,1620,1200,700,1000,700,1000,750,1800,2500,1400,1400,1300,1350,2850,800,3200,1250,4450,1750,2350,4250,3400,1200,1500,1600,1800,8950,3700,9400,3700,2900,1970,2600,3600,1200,720,2300,1050,2050,1400,2800,1400,2800,2300,4300,2450,2150,2600,3750,3000,3000,2400,1500,5250,2700,1550,2550,2900,2100,2450,3300,7600,6700,7100,6600,2200,4450,4300,2000,3050,4450,1250,1650,3200,1200,1250,1300,4350,7200,2400,2350,1900,2100,1550,1960,2050,2600,900,1700,2700,700,2900 } },
    { "\x83""C\x83\x93\x83h\x83l\x83V\x83""A", 4, { 0, 2 }, { 1500,850,1900,1720,1250,980,950,1300,1400,1550,800,2350,2500,1600,1200,750,1200,600,1000,750,1800,2500,1300,1300,1200,1250,2900,950,3200,1200,4550,1650,1950,4150,3400,1300,1000,1150,1700,8850,3650,9300,3800,2850,1750,2550,3600,900,780,2200,1100,2100,1700,2750,1400,3000,2400,4500,2500,2150,2600,2850,2500,3300,2000,1350,5050,2600,1500,2650,3200,2200,2750,3400,7700,6800,7200,6600,2450,3850,4450,1800,3060,4300,1200,1620,3200,1100,1300,1000,4400,7300,2600,2700,1700,1920,1550,2020,2050,2600,800,1600,2800,700,3000 } },
    { "\x92\x86\x8d\x91", 5, { 2, 1 }, { 1600,920,1980,1800,910,1100,1550,1300,1400,1400,1200,3050,3100,1380,1200,800,1800,900,800,720,2000,2600,1600,1500,1350,1450,3080,1700,3320,1450,4800,1760,1900,4260,3750,1580,2100,2000,1600,9000,3400,9550,4050,2500,1600,1940,3700,1250,785,2100,1120,2900,1650,2300,1500,4400,3400,5000,4450,2550,2650,3700,2200,3750,2400,2200,4650,4050,2150,2820,3450,2750,3600,3350,9000,7200,8000,7100,2650,5700,4200,1900,3520,4100,1400,1900,3400,1250,1500,1250,5350,8600,2900,2900,1750,2150,1600,2350,2650,2800,1350,1700,3150,750,3200 } },
    { "\x92\xa9\x91N", 5, { 3, 2 }, { 1650,1200,2000,1900,1000,1150,1650,1350,1400,1400,1320,3300,3350,1480,1200,800,2000,880,500,720,2000,2650,1600,1530,1350,1500,3100,1720,3245,1450,5600,1750,2100,4250,3700,1700,2100,2050,1700,9000,3300,9500,4150,2100,1550,1900,3800,1200,950,1600,1160,3400,1650,2100,1550,4350,3600,5300,3650,2500,2700,3800,2450,3550,2350,2400,4850,4200,2400,2850,3400,2800,3650,3600,8000,7400,8000,7300,2700,5950,4550,1950,3550,4420,1450,2150,3400,1350,1600,1100,5450,8900,3200,3250,1750,2120,1600,2550,3150,2800,1350,1850,3200,700,3100 } },
    { "\x93\xfa\x96{", 5, { 4, 5 }, { 1650,900,2030,1950,1300,1170,350,1400,1200,1400,1300,3400,3450,1530,1200,800,2000,820,800,720,2000,2650,1600,1520,1350,1550,3200,1630,3220,1450,4900,1740,2450,4230,3800,1600,2000,1950,1800,9000,2850,9500,4400,2800,1400,1700,4000,1000,980,2150,1150,3200,1700,2700,1550,4300,3700,5500,3500,2500,2700,3500,2650,3450,2400,2300,4950,4360,2650,2650,3500,2800,3650,3350,7500,7400,8200,7300,2700,5700,4100,1950,3550,4300,1450,2250,3400,1450,1550,1050,5500,9150,3350,3400,1800,1950,1700,2600,3100,2800,1400,1800,3200,750,3100 } },
    { "\x83J\x83\x8a\x83u\x8a""C", 6, { 2, 2 }, { 1500,1400,1200,840,1540,700,1450,850,1570,800,1020,1000,2370,1820,1350,650,3500,1500,1500,800,3200,1500,7700,7700,5650,7550,1350,3200,2460,1400,1050,1800,2020,1550,1250,2100,2000,1050,1700,7000,3000,8300,2750,5550,3050,2750,3500,1350,1220,4100,1280,1700,1950,5900,1650,5100,6250,2900,3900,1900,4600,4750,5700,4350,2500,2900,4600,4470,1400,3520,3250,2950,4500,3150,8800,8200,6800,8000,4500,4350,4100,3000,1950,4650,3200,3450,1600,3250,2250,3100,3150,4980,2000,2050,1700,1500,1300,3300,3150,2000,1050,1250,2200,750,1050 } },
    { "\x83\x81\x83L\x83V\x83R", 6, { 0, 1 }, { 1550,1350,750,870,1590,900,1400,800,1600,750,1020,1300,2500,1850,1450,600,3600,1500,1550,850,3100,1500,7650,7700,5620,7600,1150,3320,2600,1050,1000,1750,2200,1400,1600,2350,2050,1150,1700,6500,2900,8200,2950,5650,3100,2850,3600,1650,1250,4200,1280,1900,1950,6000,1800,5300,6400,3100,4000,2200,4650,4950,5750,4450,2600,2900,4900,4600,1450,3650,3300,3080,4800,3400,9100,8400,6600,8200,4500,4300,4200,2950,2000,4720,3250,3500,1300,3350,2350,3150,3550,5600,2050,2100,2050,1700,1600,3550,3250,2000,1000,1200,2200,750,1000 } },
};

static const char* const g_apszFixForceName[25] = {
    "\x83J\x83X\x83g\x81[\x83\x8b\x8f\xa4\x89\xef",
    "\x83""A\x81[\x83S\x83""b\x83g\x8f\xa4\x89\xef",
    "\x83x\x83\x8b\x83O\x83X\x83g\x83\x8d\x83\x93\x8cR",
    "\x83\x8a\x81[\x89\xc6",
    "\x83N\x83\x8a\x83t\x83H\x81[\x83h\x8cR",
    "\x83V\x83\x85\x83p\x83""C\x83\x84\x81[\x8f\xa4\x89\xef",
    "\x83""A\x83\x8b\x83u\x83P\x83\x8b\x83P\x8cR",
    "\x83o\x83\x8b\x83""f\x83X\x8cR",
    "\x83`\x83""F\x83\x93\x83g\x83\x8a\x83I\x83l\x8f\xa4\x89\xef",
    "\x83p\x83V\x83\x83\x8cR",
    "\x83n\x83""C\x83\x8c\x83""f\x83""B\x83\x93\x88\xea\x89\xc6",
    "\x83V\x83\x8b\x83\x94\x83""F\x83""C\x83\x89\x8f\xa4\x89\xef",
    "\x83G\x83X\x83s\x83m\x83T\x8f\xa4\x89\xef",
    "\x83""E\x83""b\x83""f\x83""B\x81[\x83\x93\x8f\xa4\x89\xef",
    "\x83i\x83K\x83\x8b\x83v\x83\x8b\x8f\xa4\x89\xef",
    "\x83y\x83\x8c\x83""C\x83\x89\x8f\xa4\x89\xef",
    "\x83N\x81[\x83\x93\x8f\xa4\x89\xef",
    "\x83N\x83\x8b\x83V\x83}\x89\xc6",
    "\x83}\x83\x8b\x83h\x83i\x81[\x83h\x8cR",
    "\x83G\x83X\x83J\x83\x93\x83""e\x8cR",
    "\x83T\x83""C\x83L\x89\xc6",
    "\x83N\x83\x93\x83""e\x83""B\x83\x8f\x83""C\x83\x89\x83X",
    "\x83g\x83\x8b\x81[\x83\x94\x83""B\x83\x93\x91\xe0",
    "\x92\xa9\x91N\x90\x85\x8et",
    "\x8e\x84\x90\xdd\x8a\xcd\x91\xe0",
};

static const FixPersonName g_aFixPersonName[235] = {
    { "\x83\x89\x83t\x83@\x83G\x83\x8b", "\x83J\x83X\x83g\x81[\x83\x8b", 0 },
    { "\x83z\x83h\x83\x89\x83\x80", "\x83x\x83\x8b\x83O\x83X\x83g\x83\x8d\x83\x93", "\x83\x88\x83""A\x83L\x83\x80" },
    { "\x83\x8a\x83\x8b", "\x83""A\x81[\x83S\x83""b\x83g", 0 },
    { "\x83}\x83\x8a\x83""A", "\x83\x8a\x81[", "\x83z\x83""A\x83\x81\x83""C" },
    { "\x83L\x83\x87\x81[\x83^\x83\x8d\x81[", "\x83T\x83""C\x83L", 0 },
    { "\x83""A\x83u\x83\x89\x83n\x83\x93", "\x83""E\x83""b\x83""f\x83""B\x81[\x83\x93", "\x83""C\x83u\x83\x93" },
    { "\x83""e\x83""B\x83""A\x83\x8b", "\x83`\x83\x83\x83X\x83J", "\x83\x8f\x83}\x83\x93" },
    { "\x83W\x83""F\x83i\x83X", "\x83p\x83T\x81[", 0 },
    { "\x83N\x83\x89\x83""E\x83""f\x83""B\x83I", "\x83}\x83i\x83""E\x83X", 0 },
    { "\x83t\x83\x8a\x83I", "\x83G\x83\x8b\x83l\x83R", 0 },
    { "\x83N\x83\x8a\x83X\x83""e\x83""B\x83i", "\x83G\x83\x8b\x83l\x83R", 0 },
    { "\x83""A\x83\x8b\x83J\x83""f\x83""B\x83""E\x83X", "\x83G\x83""E\x83h\x83V\x83I\x83X", "\x83G\x83""C\x83\x8c\x83l" },
    { "\x83J\x83~\x83\x8b", "\x83I\x81[\x83t\x83""F\x83\x8b\x83""A\x83""C\x83Z\x83\x8b", "\x83}\x83\x8a\x83k\x83X" },
    { "\x83V\x83G\x83\x93", "\x83\x84\x83\x93", 0 },
    { "\x83W\x83\x83\x83\x80", "\x83\x8b\x83h\x83\x8f\x83""C\x83\x84\x83\x93", "\x83W\x83\x83\x83""b\x83N" },
    { "\x83\x86\x83L\x83q\x83T", "\x83V\x83\x89\x83L", "\x83Q\x83\x93\x83W\x83\x87\x83""E" },
    { "\x83`\x83""F\x83U\x81[\x83\x8c", "\x83g\x81[\x83j", 0 },
    { "\x83G\x83~\x83\x8a\x83I", "\x83t\x83""F\x83\x8d\x81[\x83O", 0 },
    { "\x83""A\x83\x93\x83W\x83""F\x83\x8d", "\x83v\x83""b\x83`\x81[\x83j", 0 },
    { "\x83Q\x83\x8b\x83n\x83\x8b\x83g", "\x83""A\x81[\x83""f\x83\x8b\x83\x93\x83J\x83""b\x83""c", 0 },
    { "\x83""A\x83\x8b", "\x83V\x83\x93", "\x83t\x83""F\x83\x8a\x83h" },
    { "\x83V\x83\x83\x83\x8b\x83\x8b", "\x83\x8d\x83V\x83\x85\x83t\x83H\x81[\x83\x8b", "\x83W\x83\x83\x83\x93" },
    { "\x83J\x83\x8b\x83\x8d", "\x83V\x83i\x81[\x83g", 0 },
    { "\x83t\x83""F\x83\x8b\x83i\x83\x93\x83h", "\x83""f\x83""B\x83""A\x83X", 0 },
    { "\x83""C\x83""A\x83\x93", "\x83h\x83""D\x81[\x83R\x83t", 0 },
    { "\x83T\x83\x80\x83""E\x83""F\x83\x8b", "\x83J\x81[\x83\x93", "\x83_" },
    { "\x83}\x83k\x83G\x83\x8b", "\x83""A\x83\x8b\x83\x81\x83""C\x83_", 0 },
    { "\x83Z\x83\x89", "\x83V\x83\x83\x83\x8b\x83o\x83\x89\x81[\x83Y", "\x83""A\x83\x8b\x83g\x83X" },
    { "\x83""C\x83t\x83@", "\x83\x5c\x83\x8b", 0 },
    { "\x83\x86\x83\x8a\x83""A\x83\x93", "\x83\x8d\x83y\x83X", 0 },
    { "\x83""A\x83Y\x83""B\x81[\x83U", "\x83k\x83\x8c\x83\x93\x83i\x83n\x81[\x83\x8b", 0 },
    { "\x83\x8a\x83\x93", "\x83V\x83G", 0 },
    { "\x83""A\x83~\x81[\x83i", "\x83""A\x83\x93\x83i\x83t\x83\x8b", 0 },
    { "\x83h\x83j\x83""A", "\x83""C\x83""b\x83""e\x83""B\x83n\x81[\x83h", 0 },
    { "\x83t\x83@\x81[\x83""e\x83""B\x83}", "\x83n\x81[\x83l", 0 },
    { "\x83n\x83V\x83\x80", "\x83""A\x83\x8b\x83i\x81[\x83""f\x83""B\x83\x8b", 0 },
    { "\x83\x8a\x83\x87\x83P", "\x83V\x83T", 0 },
    { "\x83V\x83""F\x81[\x83\x8b", "\x83l\x83""f\x83""B\x83\x80", "\x83""A\x83\x8a" },
    { "\x83Z\x83V\x83\x8a\x83""A", "\x83\x81\x83\x8b\x83J\x81[\x83h", "\x83""f" },
    { "\x83W\x83""F\x81[\x83\x80\x83Y", "\x83N\x83\x8a\x83t\x83H\x81[\x83h", 0 },
    { "\x83}\x83\x8b\x83""e\x83""B\x83\x93", "\x83V\x83\x85\x83p\x83""C\x83\x84\x81[", 0 },
    { "\x83""f\x83""B\x83j\x83X", "\x83""A\x83\x8b\x83u\x83P\x83\x8b\x83P", "\x83""f" },
    { "\x83y\x83h\x83\x8d", "\x83o\x83\x8b\x83""f\x83X", "\x83""f" },
    { "\x83p\x83I\x83\x8d", "\x83`\x83""F\x83\x93\x83g\x83\x8a\x83I\x83l", 0 },
    { "\x83n\x81[\x83h\x83""D\x83\x80", "\x83p\x83V\x83\x83", "\x83""A\x83t\x83\x81\x83g" },
    { "\x83o\x83\x8b\x83o\x83\x8d\x83""b\x83T", "\x83n\x83""C\x83\x8c\x83""f\x83""B\x83\x93", "\x83t\x83@\x81[\x83Y\x83\x8b" },
    { "\x83t\x83""F\x83\x8b\x83i\x83\x93", "\x83V\x83\x8b\x83\x94\x83""F\x83""C\x83\x89", 0 },
    { "\x83W\x83""F\x83\x8d\x83j\x83\x82", "\x83G\x83X\x83s\x83m\x83T", "\x83""f" },
    { "\x83O\x83\x8a\x83S\x81[\x83\x8a", "\x83g\x83\x8b\x81[\x83\x94\x83""B\x83\x93", 0 },
    { "\x83U\x83\x82\x83\x8a\x83\x93", "\x83i\x83K\x83\x8b\x83v\x83\x8b", "\x83""A\x83t\x83}\x83h" },
    { "\x83h\x83""D\x83""A\x83\x8b\x83""e", "\x83y\x83\x8c\x83""C\x83\x89", "\x83\x8d\x83y\x83X\x81""E\x83""f" },
    { "\x83""A\x83\x93\x83g\x83j\x81[", "\x83N\x81[\x83\x93", "\x83t\x83H\x83\x93" },
    { "\x83\x5c\x83""E\x83W\x83\x93", "\x83N\x83\x8b\x83V\x83}", 0 },
    { "\x83o\x83X\x83P\x83X", "\x83}\x83\x8b\x83h\x83i\x81[\x83h", "\x83""f" },
    { "\x83""f\x83""B\x83I\x83S", "\x83G\x83X\x83J\x83\x93\x83""e", "\x83""f" },
    { "\x83\x86", "\x83\x80\x83\x93", 0 },
    { "\x83\x8d\x83o\x81[\x83g", "\x83X\x83g\x81[\x83N", 0 },
    { "\x83`\x83\x83\x81[\x83\x8b\x83Y", "\x83M\x83\x8b\x83o\x83\x93", 0 },
    { "\x83p\x83""E\x83\x8d", "\x83\x82\x83\x89\x83""C\x83X", 0 },
    { "\x83W\x83""E\x83x\x83\x8b\x83g", "\x83O\x83\x89\x83""E\x83X", 0 },
    { "\x83V\x83\x82\x83\x93", "\x83\x8a\x83i\x83\x8c\x83X", 0 },
    { "\x83""A\x83\x8d\x83\x93\x83\x5c", "\x83\x8d\x81[\x83T", "\x83""f" },
    { "\x83G\x83\x93\x83""c\x83H", "\x83\x8c\x83W\x83I\x81[\x83j", 0 },
    { "\x83T\x83\x8a\x83h", "\x83""A\x83W\x83\x83\x81[\x83\x8b", 0 },
    { "\x83\x80\x83V\x83\x83\x83\x8a", "\x83V\x83h\x83\x89", "\x83G\x83X" },
    { "\x83""A\x83\x8b\x83i\x83W\x83\x85\x81[\x83h", "\x83W\x83\x83\x83""E\x83~\x81[", 0 },
    { "\x83""C\x83u\x83\x93", "\x83j\x83\x84\x81[\x83""f\x83""B\x81[", 0 },
    { "\x83_\x83\x94\x83""B\x83""b\x83g", "\x83t\x83\x89\x81[\x83t\x83""F\x83\x93", 0 },
    { "\x83Q\x83I\x83\x8b\x83O", "\x83U\x83\x8b\x83""c\x83M\x83""b\x83^\x81[", 0 },
    { "\x83i\x83K\x83\x88\x83V", "\x83J\x83\x80\x83\x8d", 0 },
    { "\x83z\x83\x8b\x83w", "\x83""A\x83\x8b\x83o\x83Z\x83""e", 0 },
    { "\x83K\x83\x8b\x83V\x83""A", "\x83I\x83r\x83G\x83h", "\x83""f" },
    { "\x83t\x83""A\x83\x93", "\x83u\x83\x89\x83\x93\x83R", 0 },
    { "\x83\x94\x83""F\x83\x8b\x83X", "\x83O\x83\x89\x83i\x81[\x83g", "\x83\x94\x83""B\x83\x8b\x83w\x83\x8b\x83\x80" },
    { "\x83W\x83\x83\x83""b\x83N\x83X", "\x83u\x83\x8b\x81[\x83\x80", 0 },
    { "\x83W\x83\x85\x83\x8a\x83""A\x83\x93", "\x83t\x83""F\x83\x8b\x83\x81\x81[\x83\x8b", 0 },
    { "\x83\x86\x83\x8a\x83X", "\x83q\x83\x85\x83""C\x83Q\x83\x93", 0 },
    { "\x83v\x83\x8c\x83""b\x83g", "\x83y\x83\x8d\x81[", 0 },
    { "\x83W\x83\x83\x83\x93", "\x83\x89\x83\x80\x83W\x83I", 0 },
    { "\x83K\x83u\x83\x8a\x83G\x83\x8b", "\x83J\x83\x8b\x83h\x83""b\x83`", 0 },
    { "\x83W\x83\x83\x83R\x83u", "\x83|\x83\x8b\x83g\x83""D\x83\x93\x83g", 0 },
    { "\x83y\x83\x89\x83\x8d\x83\x93\x83\x5c", "\x83""A\x83M\x81[\x83\x8c", 0 },
    { "\x83U\x83K\x83m\x83X", "\x83x\x83""C", 0 },
    { "\x83""E\x83""B\x83\x8a\x83""A\x83\x80", "\x83N\x83\x89\x83""C\x83u", 0 },
    { "\x83G\x83\x8b\x83i\x83\x93", "\x83x\x83\x8a\x83I", 0 },
    { "\x83""C\x83X\x83J\x83\x8b", "\x83\x84\x83T\x81[\x83\x8b", 0 },
    { "\x83\x8a\x83`\x83\x83\x81[\x83h", "\x83^\x83""E\x83\x93\x83[\x83\x93\x83g", 0 },
    { "\x83n\x83\x93\x83X", "\x83\x8c\x83""b\x83""c\x83""F\x83\x8b", 0 },
    { "\x83~\x83n\x83""C\x83\x8b", "\x83\x8c\x83""b\x83""c\x83""F\x83\x8b", "\x83t\x83H\x83\x8b\x83N" },
    { "\x83""A\x83J\x83u\x81[", "\x83_\x81[\x83}\x83""C\x81[", 0 },
    { "\x83V\x83\x8b\x83""E\x83h", "\x83G\x83\x81", 0 },
    { "\x83~\x83\x94\x83H\x81[\x83\x8b", "\x83Q\x83\x93\x83""c", 0 },
    { "\x83V\x83\x83\x83\x8b\x83\x8d\x83""b\x83g", "\x83~\x83\x8c\x81[\x83\x8b", 0 },
    { "\x83T\x83\x93\x83q\x83\x87\x83\x93", "\x83J\x83\x93", 0 },
    { "\x83N\x83\x8c\x83""A", "\x83{\x81[\x83t\x83H\x81[\x83g", 0 },
    { "\x83G\x83X\x83""e\x83t\x83@\x83j\x83""A", "\x83\x81\x83\x8b\x83J\x81[\x83h", "\x83""f" },
    { "\x83""e\x83I\x83x\x83\x8b\x83h", "\x83\x81\x83\x8b\x83J\x81[\x83h", "\x83""f" },
    { "\x83\x5c\x81[\x83N\x83\x8d\x81[", "\x83^\x83L\x83^", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x83\x88\x81[\x83\x8d\x83""b\x83p\x92j", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x83\x88\x81[\x83\x8d\x83""b\x83p\x8f\x97", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x83""A\x83t\x83\x8a\x83J", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x83""C\x83\x93\x83h", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x93\x8c\x93\xec\x83""A\x83W\x83""A", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x92\x86\x8d\x91", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x8a\xd8\x8d\x91", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x93\xfa\x96{", 0 },
    { "\x8dL\x8f\xea\x82\xcc\x93X\x8e\xe5", "\x83""C\x83\x93\x83""f\x83""B\x83I", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x90""e\x95\x83", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x90""e\x95\x83", "\x92\x86\x8d\x91", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x90""e\x95\x83", "\x93\xfa\x96{", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x83""A\x83t\x83\x8a\x83J", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x83""C\x83\x93\x83h", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x93\x8c\x93\xec\x83""A\x83W\x83""A", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x92\x86\x8d\x91", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x8a\xd8\x8d\x91", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x93\xfa\x96{", 0 },
    { "\x8e\xf0\x8f\xea\x82\xcc\x8bq", "\x83""C\x83\x93\x83""f\x83""B\x83I", 0 },
    { "\x8c\xf0\x88\xd5\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x8c\xf0\x88\xd5\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x8c\xf0\x88\xd5\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x92\x86\x8d\x91", 0 },
    { "\x8c\xf0\x88\xd5\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x93\xfa\x96{", 0 },
    { "\x8c\xf0\x88\xd5\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x83""C\x83\x93\x83""f\x83""B\x83I", 0 },
    { "\x91\xa2\x91""D\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x91\xa2\x91""D\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x91\xa2\x91""D\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x92\x86\x8d\x91", 0 },
    { "\x91\xa2\x91""D\x8f\x8a\x82\xcc\x90""e\x95\x83", "\x93\xfa\x96{", 0 },
    { "\x8fo\x8d`\x8f\x8a\x82\xcc\x8cZ\x8bM", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x8fo\x8d`\x8f\x8a\x82\xcc\x8cZ\x8bM", "\x83""A\x83t\x83\x8a\x83J", 0 },
    { "\x8fo\x8d`\x8f\x8a\x82\xcc\x8cZ\x8bM", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x8fo\x8d`\x8f\x8a\x82\xcc\x8cZ\x8bM", "\x93\x8c\x93\xec\x83""A\x83W\x83""A", 0 },
    { "\x8fo\x8d`\x8f\x8a\x82\xcc\x8cZ\x8bM", "\x92\x86\x8d\x91", 0 },
    { "\x8fo\x8d`\x8f\x8a\x82\xcc\x8cZ\x8bM", "\x93\xfa\x96{", 0 },
    { "\x8fo\x8d`\x8f\x8a\x82\xcc\x8cZ\x8bM", "\x83""C\x83\x93\x83""f\x83""B\x83I", 0 },
    { "\x89q\x95\xba", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x89q\x95\xba", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x89q\x95\xba", "\x93\x8c\x93\xec\x83""A\x83W\x83""A", 0 },
    { "\x89q\x95\xba", "\x92\x86\x8d\x91", 0 },
    { "\x89q\x95\xba", "\x93\xfa\x96{", 0 },
    { "\x8d\x91\x89\xa4", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x92n\x95\xfb\x97\xcc\x8e\xe5", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x8d\x91\x89\xa4", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x92n\x95\xfb\x89\xa4", "\x83""C\x83\x93\x83h", 0 },
    { "\x8c\xa7\x97\xdf", "\x92\x86\x8d\x91", 0 },
    { "\x91\xe5\x96\xbc", "\x93\xfa\x96{", 0 },
    { "\x91\x8d\x93\xc2", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x83""E\x83\x89\x83}\x81[", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x8b""F\x93\x98\x8et", "\x83""A\x83t\x83\x8a\x83J", 0 },
    { "\x8d\x82\x91m", "\x83""C\x83\x93\x83h", 0 },
    { "\x8d\xd5\x8e\xe5", "\x93\x8c\x93\xec\x83""A\x83W\x83""A", 0 },
    { "\x8d\x82\x91m", "\x92\x86\x8d\x91", 0 },
    { "\x8d\x82\x91m", "\x93\xfa\x96{", 0 },
    { "\x8b""F\x93\x98\x8et", "\x83""C\x83\x93\x83""f\x83""B\x83I", 0 },
    { "\x90_\x95\x83", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x8fh\x89\xae\x82\xcc\x82\xa8\x82\xce\x82\xb3\x82\xf1", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x8fh\x89\xae\x82\xcc\x82\xa8\x82\xce\x82\xb3\x82\xf1", "\x83""A\x83t\x83\x8a\x83J", 0 },
    { "\x8fh\x89\xae\x82\xcc\x82\xa8\x82\xce\x82\xb3\x82\xf1", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x8fh\x89\xae\x82\xcc\x82\xa8\x82\xce\x82\xb3\x82\xf1", "\x93\x8c\x93\xec\x83""A\x83W\x83""A", 0 },
    { "\x8fh\x89\xae\x82\xcc\x82\xa8\x82\xce\x82\xb3\x82\xf1", "\x92\x86\x8d\x91", 0 },
    { "\x8fh\x89\xae\x82\xcc\x82\xa8\x82\xce\x82\xb3\x82\xf1", "\x93\xfa\x96{", 0 },
    { "\x8fh\x89\xae\x82\xcc\x82\xa8\x82\xce\x82\xb3\x82\xf1", "\x83""C\x83\x93\x83""f\x83""B\x83I", 0 },
    { "\x83M\x83\x8b\x83h\x82\xcc\x8c\xb3\x92\xf7\x82\xdf", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x83M\x83\x8b\x83h\x82\xcc\x8c\xb3\x92\xf7\x82\xdf", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x83M\x83\x8b\x83h\x82\xcc\x8c\xb3\x92\xf7\x82\xdf", "\x92\x86\x8d\x91", 0 },
    { "\x83M\x83\x8b\x83h\x82\xcc\x8c\xb3\x92\xf7\x82\xdf", "\x93\xfa\x96{", 0 },
    { "\x94z\x89\xba", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x94z\x89\xba", "\x83""A\x83t\x83\x8a\x83J", 0 },
    { "\x94z\x89\xba", "\x83""C\x83X\x83\x89\x83\x80", 0 },
    { "\x94z\x89\xba", "\x83""C\x83\x93\x83h", 0 },
    { "\x94z\x89\xba", "\x93\x8c\x93\xec\x83""A\x83W\x83""A", 0 },
    { "\x94z\x89\xba", "\x92\x86\x8d\x91", 0 },
    { "\x94z\x89\xba", "\x8a\xd8\x8d\x91", 0 },
    { "\x94z\x89\xba", "\x93\xfa\x96{", 0 },
    { "\x94z\x89\xba", "\x83""C\x83\x93\x83""f\x83""B\x83I", 0 },
    { "\x91\xba\x96\xaf", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x91\xba\x96\xaf", "\x83""A\x83W\x83""A", 0 },
    { "\x92j\x82\xcc\x8eq", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x92j\x82\xcc\x8eq", "\x92\x86\x8d\x91", 0 },
    { "\x83J\x83""b\x83v\x83\x8b\x92j", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x83J\x83""b\x83v\x83\x8b\x8f\x97", "\x83\x88\x81[\x83\x8d\x83""b\x83p", 0 },
    { "\x8bM\x95w\x90l", "\x83\x88\x81[\x83\x8d\x83""b\x83p\x82P", 0 },
    { "\x8bM\x95w\x90l", "\x83\x88\x81[\x83\x8d\x83""b\x83p\x82Q", 0 },
    { "\x8bM\x95w\x90l", "\x83\x88\x81[\x83\x8d\x83""b\x83p\x82R", 0 },
    { "\x97""d\x89\x90\x82\xc8\x8f\x97", "\x83""C\x83\x93\x83h", 0 },
    { "\x93\xe4\x82\xcc\x98V\x90l", "\x8d\x91\x90\xd0\x95s\x96\xbe", 0 },
    { "\x8c\xa4\x8b\x86\x90\xb6", "\x83I\x83\x89\x83\x93\x83_", 0 },
    { "\x8ds\x82\xab\x93|\x82\xea", "\x83""A\x83t\x83\x8a\x83J\x90\x85\x95v", 0 },
    { "\x89\xf6\x82\xb5\x82\xa2\x90l", "\x83""A\x83\x89\x83u\x90\x85\x95v", 0 },
    { "\x83I\x81[\x83i\x81[", "\x8bM\x95w\x90l\x82R", 0 },
    { "\x83R\x83""b\x83N", "\x8e\xf0\x8f\xea\x90""e\x95\x83", 0 },
    { "\x8e\x84\x97\xa9\x8a\xcd\x91\xe0", 0, 0 },
    { "\x8b\xb3\x91""c", "\x83""C\x83x\x83\x93\x83g\x97p", 0 },
    { "\x90M\x93k", "\x83""C\x83x\x83\x93\x83g\x97p", 0 },
    { "\x91\xba\x96\xaf", "\x83""A\x83\x81\x83\x8a\x83J", 0 },
    { "\x96\xec\x93\x90", "\x83""A\x83t\x83\x8a\x83J", 0 },
    { "\x89\xf6\x95\xa8", "\x97m\x8f\xe3\x83""C\x83x\x83\x93\x83g", 0 },
    { "\x92T\x8c\x9f\x89\xc6", "\x83""C\x83x\x83\x93\x83g\x97p", 0 },
    { "\x83G\x83\x93\x83W\x83""F\x83\x8b", 0, 0 },
    { "\x83X\x83l\x81[\x83N", 0, 0 },
    { "\x83_\x83\x93\x83""f\x83""B\x81[", 0, 0 },
    { "\x92\xb7\x98V", 0, 0 },
    { "\x90\x85\x95v", "\x82P", 0 },
    { "\x90\x85\x95v", "\x82Q", 0 },
    { "\x90\x85\x95v", "\x82R", 0 },
    { "\x8bM\x91\xb0\x8f\x97", "\x82P", 0 },
    { "\x8bM\x91\xb0\x8f\x97", "\x82Q", 0 },
    { "\x97\xb7\x82\xcc\x8e\x8d\x90l", "\x83""C\x83\x93\x83h", 0 },
    { "\x8e\xe1\x82\xa2\x91m\x97\xb5", "\x82P", 0 },
    { "\x8e\xe1\x82\xa2\x91m\x97\xb5", "\x82Q", 0 },
    { "\x91\xba\x96\xaf", "\x93\x8c\x93\xec\x83""A\x83W\x83""A", 0 },
    { "\x8e\xe1\x82\xa2\x92j", "\x83""A\x83t\x83\x8a\x83J", 0 },
    { "\x83r\x83""A\x83\x93\x83J", "\x83v\x83""b\x83`\x81[\x83j", 0 },
    { "\x83t\x83\x89\x83\x93\x83V\x83X\x83J", "\x83X\x83g\x83""b\x83N\x83z\x83\x8b\x83\x80", 0 },
    { "\x83}\x83\x8a\x81[", "\x83\x8d\x83\x93\x83h\x83\x93", 0 },
    { "\x83}\x83\x8b\x83O\x83\x8c\x81[\x83""e", "\x83n\x83\x93\x83u\x83\x8b\x83N", 0 },
    { "\x83\x8f\x83\x93\x83_", "\x83""A\x83\x80\x83X\x83""e\x83\x8b\x83_\x83\x80", 0 },
    { "\x83W\x83\x85\x83\x8a\x83""A", "\x83\x8a\x83X\x83{\x83\x93", 0 },
    { "\x83h\x83i", "\x83Z\x83r\x83\x8a\x83""A", 0 },
    { "\x83}\x83`\x83\x8b\x83_", "\x83W\x83""F\x83m\x83\x94\x83@", 0 },
    { "\x83~\x83\x85\x83\x8a\x83l\x81[", "\x83""A\x83""e\x83l", 0 },
    { "\x83t\x83@\x83""e\x83""B\x83V\x83""A", "\x83""C\x83X\x83^\x83\x93\x83v\x81[\x83\x8b", 0 },
    { "\x83l\x83\x8a\x81[", "\x83""A\x83\x8c\x83L\x83T\x83\x93\x83h\x83\x8a\x83""A", 0 },
    { "\x83n\x83g\x83\x89", "\x83\x5c\x83t\x83@\x83\x89", 0 },
    { "\x83T\x83t\x83""B\x83""A", "\x83o\x83X\x83\x89", 0 },
    { "\x83x\x83i\x83W\x81[\x83\x8b", "\x83J\x83\x8a\x83J\x83""b\x83g", 0 },
    { "\x83\x8b\x83V\x83""A", "\x83}\x83\x89\x83""b\x83J", 0 },
    { "\x83""e\x83""B\x83""e\x83""B\x83X", "\x83W\x83\x83\x83J\x83\x8b\x83^", 0 },
    { "\x94\xfc\x89\xd8", "\x8dR\x8f""B", 0 },
    { "\x97\xed\x95P", "\x8a\xbf\x8f\xe9", 0 },
    { "\x82\xb3\x82\xad\x82\xe7", "\x91\xe5\x8d\xe2", 0 },
    { "\x83\x94\x83""F\x83\x8a\x81[\x83T", "\x83T\x83\x93\x81\x81\x83W\x83\x87\x83\x8b\x83W\x83""F", 0 },
    { "\x83V\x83\x8b\x83r\x83""A", "\x83\x94\x83""F\x83\x89\x83N\x83\x8b\x83X", 0 },
    { "\x83""C\x83T\x83x\x83\x8b", "\x83o\x83n\x83}", 0 },
};

static const FixRemains g_aFixRemains[25] = {
    { "\x83X\x83g\x81[\x83\x93\x83w\x83\x93\x83W" },
    { "\x83|\x83""A\x83`\x83""F\x91\xe5\x90\xb9\x93\xb0" },
    { "\x90\xb9\x83}\x83\x8b\x83`\x83\x93\x8b\xb3\x89\xef" },
    { "\x83X\x83""e\x81[\x83\x94\x8b\xb3\x89\xef" },
    { "\x8a\xe2\x82\xcc\x83h\x81[\x83\x80" },
    { "\x83T\x83\x93\x83`\x83\x83\x83S\x91\xe5\x90\xb9\x93\xb0" },
    { "\x83R\x83\x8d\x83""b\x83Z\x83""E\x83\x80" },
    { "\x83p\x83\x8b\x83""e\x83m\x83\x93\x90_\x93""a" },
    { "\x83J\x83""b\x83p\x83h\x83L\x83""A" },
    { "\x83s\x83\x89\x83~\x83""b\x83h\x81\x95\x83X\x83t\x83""B\x83\x93\x83N\x83X" },
    { "\x93""D\x82\xcc\x83\x82\x83X\x83N" },
    { "\x83W\x83\x93\x83o\x83u\x83""E\x83""F\x90_\x93""a" },
    { "\x83}\x83X\x83W\x83""b\x83g\x81\x81\x83""C\x81\x81\x83V\x83\x83\x81[" },
    { "\x83^\x81[\x83W\x83}\x83n\x83\x8b\x95_" },
    { "\x83""A\x83\x93\x83R\x81[\x83\x8b\x83\x8f\x83""b\x83g" },
    { "\x83{\x83\x8d\x83u\x83h\x81[\x83\x8b" },
    { "\x8e\x87\x8b\xd6\x8f\xe9" },
    { "\x95\x90\x94J\x89\xa4\x97\xcb" },
    { "\x8b\xe0\x8at\x8e\x9b" },
    { "\x83g\x83""D\x81[\x83\x89\x82\xcc\x90\xed\x8em\x91\x9c" },
    { "\x91\xbe\x97z\x82\xc6\x8c\x8e\x82\xcc\x83s\x83\x89\x83~\x83""b\x83h" },
    { "\x83}\x83`\x83\x85\x83s\x83`\x83\x85" },
    { "\x83""e\x83""B\x83J\x83\x8b" },
    { "\x83X\x83g\x83""D\x81[\x83p" },
    { "\x83""A\x83\x86\x83^\x83\x84" },
};

static const FixShip g_aFixShip[107] = {
    { "\x83n\x83\x93\x83U\x83R\x83O", 236, { 0 }, 0, { 0, 3, 0 }, { 23,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x83\x89\x83""e\x83""B\x81[\x83i", 236, { 1 }, 0, { 1, 1, 0 }, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x83\x8c\x83g\x83\x93\x83_", 236, { 2 }, 0, { 3, 1, 0 }, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x83i\x83I", 236, { 3 }, 0, { 7, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 1 },
    { "\x83L\x83\x83\x83\x89\x83""b\x83N", 236, { 4 }, 0, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,10,8,7,12,13,5,6,10,10,9,20,14,15,10,9,21,9,9,9,16,17,22 }, 1 },
    { "\x8cy\x83K\x83\x8c\x83I\x83\x93", 236, { 5 }, 1, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2 },
    { "\x83K\x83\x8c\x83I\x83\x93", 236, { 6 }, 129, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,7,12,13,5,6,9,7,10,20,14,15,10,10,21,9,9,9,16,19,22 }, 3 },
    { "\x83t\x83\x8a\x83\x85\x81[\x83g", 236, { 7 }, 1, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,9,12,13,5,6,10,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2 },
    { "\x83s\x83\x93\x83l\x81[\x83X", 236, { 8 }, 1, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,7,8,10,20,14,15,9,9,21,10,9,9,16,19,22 }, 3 },
    { "\x83X\x83\x8b\x81[\x83v", 236, { 9 }, 0, { 0, 5, 0 }, { 23,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1 },
    { "\x83P\x83""b\x83`", 236, { 10 }, 0, { 5, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2 },
    { "\x83u\x83\x8a\x83K\x83\x93\x83""e\x83""B\x83\x93", 236, { 11 }, 0, { 15, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2 },
    { "\x83u\x83\x8a\x83O", 236, { 12 }, 0, { 15, 15, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2 },
    { "\x83R\x83\x8b\x83x\x83""b\x83g", 236, { 13 }, 0, { 15, 5, 0 }, { 0,0,23,1,23,2,2,3,4,10,8,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1 },
    { "\x83t\x83\x8a\x83Q\x81[\x83g", 236, { 14 }, 1, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,8,7,12,13,5,6,8,9,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2 },
    { "\x90\xed\x97\xf1\x8a\xcd", 236, { 15 }, 66, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,8,7,7,12,13,5,6,8,8,10,20,14,15,9,10,21,9,9,9,16,19,22 }, 4 },
    { "\x83X\x83N\x81[\x83i\x81[", 236, { 16 }, 2, { 5, 5, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,9,20,14,15,10,10,21,9,9,9,16,17,22 }, 4 },
    { "\x83o\x81[\x83P\x83\x93\x83""e\x83""B\x83\x93", 236, { 17 }, 2, { 15, 5, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,9,20,14,15,10,10,21,9,9,9,16,17,22 }, 4 },
    { "\x83o\x81[\x83N", 236, { 18 }, 2, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,9,20,14,15,10,10,21,9,9,9,16,17,22 }, 4 },
    { "\x83V\x83""b\x83v", 236, { 19 }, 2, { 15, 15, 15 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,9,20,14,15,10,10,21,9,9,9,16,17,22 }, 4 },
    { "\x8f\xac\x8c^\x83K\x83\x8c\x81[", 236, { 20 }, 0, { 0, 1, 0 }, { 23,0,23,1,23,2,2,3,4,10,9,23,12,13,5,6,11,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1 },
    { "\x83K\x83\x8c\x81[", 236, { 21 }, 0, { 0, 1, 0 }, { 23,0,23,1,2,2,2,3,4,10,10,8,12,13,5,6,9,7,23,20,14,15,9,11,21,23,23,23,23,23,23 }, 2 },
    { "\x91\xe5\x8c^\x83K\x83\x8c\x81[", 236, { 22 }, 0, { 1, 1, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,8,12,13,5,6,7,7,10,20,14,15,9,9,21,9,11,11,16,17,22 }, 3 },
    { "\x83K\x83\x8c\x83""A\x83X", 236, { 23 }, 192, { 1, 1, 1 }, { 0,0,0,1,2,2,2,3,4,10,8,8,12,13,5,6,7,7,10,20,14,15,9,9,21,11,11,9,16,19,22 }, 4 },
    { "\x83_\x83""E", 236, { 24 }, 0, { 1, 1, 0 }, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x83T\x83\x80\x83u\x81[\x83N", 236, { 25 }, 0, { 1, 1, 1 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,7,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 1 },
    { "\x83W\x81[\x83x\x83""b\x83N", 236, { 26 }, 0, { 1, 1, 1 }, { 0,0,0,1,2,2,2,3,4,7,7,8,12,13,5,6,10,8,10,20,14,15,10,10,21,9,9,9,16,19,22 }, 2 },
    { "\x8f\xac\x8c^\x83W\x83\x83\x83\x93\x83N", 236, { 27 }, 0, { 0, 3, 0 }, { 23,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x83W\x83\x83\x83\x93\x83N", 236, { 28 }, 0, { 3, 1, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,7,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 1 },
    { "\x91\xe5\x8c^\x83W\x83\x83\x83\x93\x83N", 236, { 29 }, 0, { 3, 3, 1 }, { 0,0,0,1,2,2,2,3,4,7,7,8,12,13,5,6,10,7,10,20,14,15,9,9,21,10,10,9,16,17,22 }, 3 },
    { "\x8a\xd6\x91""D", 236, { 30 }, 0, { 0, 3, 0 }, { 23,0,23,1,23,2,2,3,4,10,9,23,12,13,5,6,11,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x88\xc0\x91\xee\x91""D", 236, { 31 }, 0, { 0, 3, 0 }, { 23,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,9,11,23,20,14,15,10,9,21,23,23,23,23,23,23 }, 1 },
    { "\x96\x96\x8e\x9f\x91""D", 236, { 32 }, 0, { 3, 1, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,10,10,9,20,14,15,9,10,21,9,11,11,16,17,22 }, 2 },
    { "\x93S\x8d""b\x91""D", 236, { 33 }, 196, { 0, 3, 0 }, { 23,0,23,1,2,2,2,3,4,10,8,8,12,13,5,6,7,7,10,20,14,15,9,9,21,11,11,9,16,19,22 }, 4 },
    { "\x8f\xa4\x97p\x83L\x83\x83\x83\x89\x83""b\x83N", 236, { 4 }, 51, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,9,12,13,5,6,9,10,9,20,14,15,7,9,9,9,9,9,16,17,10 }, 1 },
    { "\x8f\xa4\x97p\x8cy\x83K\x83\x8c\x83I\x83\x93", 236, { 5 }, 17, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,10,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 2 },
    { "\x8f\xa4\x97p\x83K\x83\x8c\x83I\x83\x93", 236, { 6 }, 241, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,9,10,7,20,14,15,8,9,9,9,9,10,16,19,10 }, 3 },
    { "\x8f\xa4\x97p\x83s\x83\x93\x83l\x81[\x83X", 236, { 8 }, 49, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,10,10,20,14,15,9,9,9,7,9,9,16,19,9 }, 3 },
    { "\x8f\xa4\x97p\x88\xc0\x91\xee\x91""D", 236, { 31 }, 17, { 0, 15, 0 }, { 23,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,9,10,23,20,14,15,11,9,10,23,23,23,23,23,23 }, 1 },
    { "\x8f\xa4\x97p\x96\x96\x8e\x9f\x91""D", 236, { 32 }, 51, { 15, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,10,10,9,20,14,15,9,10,9,9,11,11,16,17,9 }, 2 },
    { "\x8f\xa4\x97p\x83u\x83\x8a\x83O", 236, { 12 }, 17, { 15, 15, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 2 },
    { "\x8f\xa4\x97p\x83u\x83\x8a\x83K\x83\x93\x83""e\x83""B\x83\x93", 236, { 11 }, 17, { 15, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 2 },
    { "\x8f\xa4\x97p\x83P\x83""b\x83`", 236, { 10 }, 17, { 5, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 2 },
    { "\x95\x90\x91\x95\x8a\xd6\x91""D", 236, { 30 }, 196, { 0, 3, 0 }, { 23,0,23,1,23,2,2,3,4,8,9,23,12,13,5,6,11,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x95\x90\x91\x95\x88\xc0\x91\xee\x91""D", 236, { 31 }, 212, { 0, 3, 0 }, { 23,0,23,1,2,2,2,3,4,8,10,9,12,13,5,6,9,10,23,20,14,15,11,9,7,23,23,23,23,23,23 }, 1 },
    { "\x95\x90\x91\x95\x96\x96\x8e\x9f\x91""D", 236, { 32 }, 244, { 3, 1, 0 }, { 0,0,23,1,2,2,2,3,4,8,8,9,12,13,5,6,10,9,9,20,14,15,9,10,7,9,11,11,16,17,7 }, 2 },
    { "\x8cR\x97p\x93S\x8d""b\x91""D", 236, { 33 }, 252, { 0, 3, 0 }, { 23,0,23,1,2,2,2,3,4,8,8,8,12,13,5,6,7,7,8,20,14,15,9,9,7,11,11,9,16,19,9 }, 4 },
    { "\x8f\xa4\x97p\x83t\x83\x8a\x83\x85\x81[\x83g", 236, { 7 }, 17, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,9,12,13,5,6,10,10,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 2 },
    { "\x8f\xa4\x97p\x83i\x83I", 236, { 3 }, 17, { 15, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,9,10,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 1 },
    { "\x97""A\x91\x97\x97p\x83R\x83\x8b\x83x\x83""b\x83g", 236, { 13 }, 0, { 15, 5, 0 }, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1 },
    { "\x97""A\x91\x97\x97p\x83t\x83\x8a\x83Q\x81[\x83g", 236, { 14 }, 17, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,7,12,13,5,6,9,8,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 2 },
    { "\x97""A\x91\x97\x97p\x90\xed\x97\xf1\x8a\xcd", 236, { 15 }, 243, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,7,12,13,5,6,10,8,10,20,14,15,9,8,9,9,9,9,16,19,10 }, 4 },
    { "\x8f\xa4\x97p\x83X\x83N\x81[\x83i\x81[", 236, { 16 }, 51, { 5, 5, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,10,9,20,14,15,8,10,9,9,9,9,16,17,9 }, 4 },
    { "\x8f\xa4\x97p\x83o\x81[\x83P\x83\x93\x83""e\x83""B\x83\x93", 236, { 17 }, 51, { 15, 5, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,10,9,20,14,15,8,10,9,9,9,9,16,17,9 }, 4 },
    { "\x8f\xa4\x97p\x83o\x81[\x83N", 236, { 18 }, 51, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,10,9,20,14,15,8,10,9,9,9,9,16,17,9 }, 4 },
    { "\x8f\xa4\x97p\x83V\x83""b\x83v", 236, { 19 }, 51, { 15, 15, 15 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,10,9,20,14,15,8,10,9,9,9,9,16,17,9 }, 4 },
    { "\x97""A\x91\x97\x97p\x83K\x83\x8c\x81[", 236, { 21 }, 17, { 0, 5, 0 }, { 23,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,7,23,20,14,15,11,9,10,23,23,23,23,23,23 }, 2 },
    { "\x97""A\x91\x97\x97p\x91\xe5\x8c^\x83K\x83\x8c\x81[", 236, { 22 }, 51, { 5, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,10,20,14,15,9,9,9,7,11,11,16,17,9 }, 3 },
    { "\x97""A\x91\x97\x97p\x83K\x83\x8c\x83""A\x83X", 236, { 23 }, 243, { 5, 5, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,7,10,8,20,14,15,9,9,10,11,11,9,16,19,10 }, 4 },
    { "\x8f\xa4\x97p\x83T\x83\x80\x83u\x81[\x83N", 236, { 25 }, 17, { 5, 5, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,10,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 1 },
    { "\x8f\xa4\x97p\x83W\x81[\x83x\x83""b\x83N", 236, { 26 }, 51, { 5, 5, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,10,12,13,5,6,10,10,8,20,14,15,7,9,9,9,9,9,16,19,9 }, 2 },
    { "\x8f\xa4\x97p\x83W\x83\x83\x83\x93\x83N", 236, { 28 }, 17, { 15, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 1 },
    { "\x8f\xa4\x97p\x91\xe5\x8c^\x83W\x83\x83\x83\x93\x83N", 236, { 29 }, 51, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,10,10,20,14,15,9,9,9,7,7,9,16,17,9 }, 3 },
    { "\x97""A\x91\x97\x97p\x93S\x8d""b\x91""D", 236, { 33 }, 247, { 0, 7, 0 }, { 23,0,23,1,2,2,2,3,4,10,10,8,12,13,5,6,7,10,8,20,14,15,9,9,10,11,11,9,16,19,10 }, 4 },
    { "\x95\x90\x91\x95\x83n\x83\x93\x83U\x83R\x83O", 236, { 0 }, 196, { 0, 3, 0 }, { 23,0,23,1,23,2,2,3,4,10,8,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x95\x90\x91\x95\x83\x89\x83""e\x83""B\x81[\x83i", 236, { 1 }, 196, { 1, 1, 0 }, { 0,0,23,1,23,2,2,3,4,7,8,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x95\x90\x91\x95\x83\x8c\x83g\x83\x93\x83_", 236, { 2 }, 196, { 7, 1, 0 }, { 0,0,23,1,23,2,2,3,4,7,8,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x95\x90\x91\x95\x83i\x83I", 236, { 3 }, 212, { 7, 5, 0 }, { 0,0,23,1,2,2,2,3,4,7,8,9,12,13,5,6,9,8,23,20,14,15,9,9,10,23,23,23,23,23,23 }, 1 },
    { "\x95\x90\x91\x95\x83L\x83\x83\x83\x89\x83""b\x83N", 236, { 4 }, 244, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,9,12,13,5,6,10,10,9,20,14,15,7,8,7,9,9,9,16,17,7 }, 1 },
    { "\x8cR\x97p\x8cy\x83K\x83\x8c\x83I\x83\x93", 236, { 5 }, 213, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,7,8,8,12,13,5,6,8,9,23,20,14,15,9,9,7,23,23,23,23,23,23 }, 2 },
    { "\x8cR\x97p\x83K\x83\x8c\x83I\x83\x93", 236, { 6 }, 245, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,7,12,13,5,6,9,9,7,20,14,15,8,8,7,9,9,9,16,19,7 }, 3 },
    { "\x95\x90\x91\x95\x83t\x83\x8a\x83\x85\x81[\x83g", 236, { 7 }, 213, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,9,12,13,5,6,8,10,23,20,14,15,9,9,7,23,23,23,23,23,23 }, 2 },
    { "\x95\x90\x91\x95\x83s\x83\x93\x83l\x81[\x83X", 236, { 8 }, 245, { 7, 7, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,8,12,13,5,6,10,10,8,20,14,15,9,9,7,7,9,9,16,19,9 }, 3 },
    { "\x95\x90\x91\x95\x83X\x83\x8b\x81[\x83v", 236, { 9 }, 196, { 0, 5, 0 }, { 23,0,23,1,23,2,2,3,4,7,8,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1 },
    { "\x95\x90\x91\x95\x83P\x83""b\x83`", 236, { 10 }, 212, { 5, 5, 0 }, { 0,0,23,1,2,2,2,3,4,8,8,7,12,13,5,6,9,10,23,20,14,15,9,9,7,23,23,23,23,23,23 }, 2 },
    { "\x95\x90\x91\x95\x83u\x83\x8a\x83K\x83\x93\x83""e\x83""B\x83\x93", 236, { 11 }, 212, { 15, 5, 0 }, { 0,0,23,1,2,2,2,3,4,8,8,7,12,13,5,6,9,10,23,20,14,15,9,9,7,23,23,23,23,23,23 }, 2 },
    { "\x95\x90\x91\x95\x83u\x83\x8a\x83O", 236, { 12 }, 212, { 15, 15, 0 }, { 0,0,23,1,2,2,2,3,4,8,8,7,12,13,5,6,9,10,23,20,14,15,9,9,7,23,23,23,23,23,23 }, 2 },
    { "\x8cR\x97p\x83R\x83\x8b\x83x\x83""b\x83g", 236, { 13 }, 196, { 15, 5, 0 }, { 0,0,23,1,23,2,2,3,4,7,8,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1 },
    { "\x8cR\x97p\x83t\x83\x8a\x83Q\x81[\x83g", 236, { 14 }, 213, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,7,12,13,5,6,9,8,23,20,14,15,9,9,7,23,23,23,23,23,23 }, 2 },
    { "\x8cR\x97p\x90\xed\x97\xf1\x8a\xcd", 236, { 15 }, 246, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,8,7,7,12,13,5,6,8,8,7,20,14,15,9,8,9,9,9,9,16,19,9 }, 4 },
    { "\x95\x90\x91\x95\x83X\x83N\x81[\x83i\x81[", 236, { 16 }, 246, { 5, 5, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,8,12,13,5,6,7,10,9,20,14,15,8,10,7,9,9,9,16,17,7 }, 4 },
    { "\x95\x90\x91\x95\x83o\x81[\x83P\x83\x93\x83""e\x83""B\x83\x93", 236, { 17 }, 246, { 15, 5, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,8,12,13,5,6,7,10,9,20,14,15,8,10,7,9,9,9,16,17,7 }, 4 },
    { "\x95\x90\x91\x95\x83o\x81[\x83N", 236, { 18 }, 246, { 15, 15, 5 }, { 0,0,0,1,2,2,2,3,4,8,8,8,12,13,5,6,7,10,9,20,14,15,8,10,7,9,9,9,16,17,7 }, 4 },
    { "\x95\x90\x91\x95\x83V\x83""b\x83v", 236, { 19 }, 246, { 15, 15, 15 }, { 0,0,0,1,2,2,2,3,4,8,8,8,12,13,5,6,7,10,9,20,14,15,8,10,7,9,9,9,16,17,7 }, 4 },
    { "\x95\x90\x91\x95\x8f\xac\x8c^\x83K\x83\x8c\x81[", 236, { 20 }, 196, { 0, 1, 0 }, { 23,0,23,1,23,2,2,3,4,8,9,23,12,13,5,6,11,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1 },
    { "\x95\x90\x91\x95\x83K\x83\x8c\x81[", 236, { 21 }, 212, { 0, 1, 0 }, { 23,0,23,1,2,2,2,3,4,8,10,8,12,13,5,6,9,7,23,20,14,15,11,9,7,23,23,23,23,23,23 }, 2 },
    { "\x95\x90\x91\x95\x91\xe5\x8c^\x83K\x83\x8c\x81[", 236, { 22 }, 244, { 1, 1, 0 }, { 0,0,23,1,2,2,2,3,4,8,8,8,12,13,5,6,9,10,7,20,14,15,9,9,8,7,11,11,16,17,7 }, 3 },
    { "\x8cR\x97p\x83K\x83\x8c\x83""A\x83X", 236, { 23 }, 244, { 1, 1, 1 }, { 0,0,0,1,2,2,2,3,4,8,8,8,12,13,5,6,7,7,8,20,14,15,9,9,7,11,11,9,16,19,7 }, 4 },
    { "\x95\x90\x91\x95\x83_\x83""E", 236, { 24 }, 196, { 1, 1, 0 }, { 0,0,23,1,23,2,2,3,4,8,8,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x95\x90\x91\x95\x83T\x83\x80\x83u\x81[\x83N", 236, { 25 }, 212, { 1, 1, 1 }, { 0,0,0,1,2,2,2,3,4,8,7,8,12,13,5,6,7,10,23,20,14,15,9,9,7,23,23,23,23,23,23 }, 1 },
    { "\x95\x90\x91\x95\x83W\x81[\x83x\x83""b\x83N", 236, { 26 }, 244, { 1, 1, 1 }, { 0,0,0,1,2,2,2,3,4,8,8,8,12,13,5,6,10,10,8,20,14,15,7,7,7,9,9,9,16,19,7 }, 2 },
    { "\x95\x90\x91\x95\x8f\xac\x8c^\x83W\x83\x83\x83\x93\x83N", 236, { 27 }, 196, { 0, 3, 0 }, { 23,0,23,1,23,2,2,3,4,7,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x95\x90\x91\x95\x83W\x83\x83\x83\x93\x83N", 236, { 28 }, 212, { 3, 1, 0 }, { 0,0,23,1,2,2,2,3,4,8,8,7,12,13,5,6,9,10,23,20,14,15,9,9,7,23,23,23,23,23,23 }, 1 },
    { "\x95\x90\x91\x95\x91\xe5\x8c^\x83W\x83\x83\x83\x93\x83N", 236, { 29 }, 244, { 3, 3, 1 }, { 0,0,0,1,2,2,2,3,4,8,8,8,12,13,5,6,10,10,7,20,14,15,9,9,9,7,7,9,16,17,9 }, 3 },
    { "\x83J\x83\x8b\x83""e\x83""C\x83\x89", 0, { 1 }, 0, { 1, 1, 0 }, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1 },
    { "\x83\x94\x83""F\x83X\x83^\x83\x8d\x83X", 1, { 11 }, 0, { 5, 5, 0 }, { 0,0,23,1,2,2,2,3,4,8,7,9,12,13,5,6,10,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 1 },
    { "\x83""A\x83\x8b\x83\x93\x83w\x83\x80", 2, { 1 }, 0, { 1, 1, 0 }, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x8ft\x90\x5c", 3, { 28 }, 0, { 3, 1, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,7,12,13,5,6,9,10,23,12,14,15,9,9,21,23,23,23,23,23,23 }, 1 },
    { "\x89\xd8\x8f\xb9", 236, { 28 }, 0, { 3, 1, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,7,12,13,5,6,9,10,23,12,14,15,9,9,21,23,23,23,23,23,23 }, 1 },
    { "\x83G\x83X\x83y\x83\x89\x83\x93\x83T", 4, { 3 }, 0, { 7, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 3 },
    { "\x83""A\x83\x93\x83i\x83V\x83\x8a\x83""A", 5, { 26 }, 51, { 5, 5, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,10,12,13,5,6,10,10,8,20,14,15,7,9,21,9,9,9,16,19,22 }, 1 },
    { "\x83\x89\x83""E\x83J", 6, { 3 }, 0, { 7, 5, 0 }, { 0,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 1 },
    { "\x89\xbb\x8b\x9b", 197, { 34 }, 0, { 0, 0, 0 }, { 23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x91\xe5\x83""C\x83J", 197, { 35 }, 0, { 0, 0, 0 }, { 23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x83T\x83\x81", 197, { 36 }, 0, { 0, 0, 0 }, { 23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x94\x92\x8c~", 197, { 37 }, 0, { 0, 0, 0 }, { 23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0 },
    { "\x97H\x97\xec\x91""D", 197, { 38 }, 241, { 15, 7, 5 }, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,10,8,8,20,14,15,7,7,8,7,9,9,16,19,7 }, 1 },
};

static const FixShipType g_aFixShipType[39] = {
    { "\x83n\x83\x93\x83U\x83R\x83O", 0, 30, 1300, { 0, 3, 0 }, 0, { 23,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 100, 1 },
    { "\x83\x89\x83""e\x83""B\x81[\x83i", 0, 25, 2400, { 1, 1, 0 }, 0, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 200, 15 },
    { "\x83\x8c\x83g\x83\x93\x83_", 0, 25, 2400, { 3, 1, 0 }, 0, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 200, 7 },
    { "\x83i\x83I", 1, 50, 12000, { 7, 5, 0 }, 0, { 0,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 1, 500, 86 },
    { "\x83L\x83\x83\x83\x89\x83""b\x83N", 2, 60, 65000, { 7, 7, 5 }, 0, { 0,0,0,1,2,2,2,3,4,10,8,7,12,13,5,6,10,10,9,20,14,15,10,9,21,9,9,9,16,17,22 }, 1, 600, 71 },
    { "\x8cy\x83K\x83\x8c\x83I\x83\x93", 1, 70, 27000, { 7, 7, 5 }, 1, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2, 800, 3 },
    { "\x83K\x83\x8c\x83I\x83\x93", 2, 80, 95000, { 7, 7, 5 }, 129, { 0,0,0,1,2,2,2,3,4,8,8,7,12,13,5,6,9,7,10,20,14,15,10,10,21,9,9,9,16,19,22 }, 3, 900, 67 },
    { "\x83t\x83\x8a\x83\x85\x81[\x83g", 1, 55, 21000, { 7, 7, 5 }, 1, { 0,0,0,1,2,2,2,3,4,10,10,9,12,13,5,6,10,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2, 600, 17 },
    { "\x83s\x83\x93\x83l\x81[\x83X", 2, 70, 72000, { 7, 7, 5 }, 1, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,7,8,10,20,14,15,9,9,21,10,9,9,16,19,22 }, 3, 700, 1 },
    { "\x83X\x83\x8b\x81[\x83v", 0, 40, 3200, { 0, 5, 0 }, 0, { 23,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1, 1000, 1 },
    { "\x83P\x83""b\x83`", 1, 60, 18000, { 5, 5, 0 }, 0, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2, 1600, 67 },
    { "\x83u\x83\x8a\x83K\x83\x93\x83""e\x83""B\x83\x93", 1, 60, 18000, { 15, 5, 0 }, 0, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2, 1600, 67 },
    { "\x83u\x83\x8a\x83O", 1, 60, 18000, { 15, 15, 0 }, 0, { 0,0,23,1,2,2,2,3,4,10,10,10,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2, 1600, 67 },
    { "\x83R\x83\x8b\x83x\x83""b\x83g", 0, 50, 4500, { 15, 5, 0 }, 0, { 0,0,23,1,23,2,2,3,4,10,8,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1, 2400, 1 },
    { "\x83t\x83\x8a\x83Q\x81[\x83g", 1, 75, 30000, { 15, 15, 5 }, 1, { 0,0,0,1,2,2,2,3,4,10,8,7,12,13,5,6,8,9,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 2, 2400, 1 },
    { "\x90\xed\x97\xf1\x8a\xcd", 2, 90, 160000, { 15, 15, 5 }, 66, { 0,0,0,1,2,2,2,3,4,8,7,7,12,13,5,6,8,8,10,20,14,15,9,10,21,9,9,9,16,19,22 }, 4, 2500, 1 },
    { "\x83X\x83N\x81[\x83i\x81[", 2, 85, 120000, { 5, 5, 5 }, 2, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,9,20,14,15,10,10,21,9,9,9,16,17,22 }, 4, 2800, 1 },
    { "\x83o\x81[\x83P\x83\x93\x83""e\x83""B\x83\x93", 2, 85, 120000, { 15, 5, 5 }, 2, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,9,20,14,15,10,10,21,9,9,9,16,17,22 }, 4, 2800, 1 },
    { "\x83o\x81[\x83N", 2, 85, 120000, { 15, 15, 5 }, 2, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,9,20,14,15,10,10,21,9,9,9,16,17,22 }, 4, 2800, 1 },
    { "\x83V\x83""b\x83v", 2, 85, 120000, { 15, 15, 15 }, 2, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,8,10,9,20,14,15,10,10,21,9,9,9,16,17,22 }, 4, 3000, 1 },
    { "\x8f\xac\x8c^\x83K\x83\x8c\x81[", 0, 40, 1400, { 0, 1, 0 }, 0, { 23,0,23,1,23,2,2,3,4,10,9,23,12,13,5,6,11,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 1, 200, 11 },
    { "\x83K\x83\x8c\x81[", 1, 65, 8000, { 0, 1, 0 }, 0, { 23,0,23,1,2,2,2,3,4,10,10,8,12,13,5,6,9,11,23,20,14,15,7,9,21,23,23,23,23,23,23 }, 2, 200, 11 },
    { "\x91\xe5\x8c^\x83K\x83\x8c\x81[", 2, 80, 44000, { 1, 1, 0 }, 0, { 0,0,23,1,2,2,2,3,4,10,10,8,12,13,5,6,7,7,10,20,14,15,9,9,21,9,11,11,16,17,22 }, 3, 300, 11 },
    { "\x83K\x83\x8c\x83""A\x83X", 2, 60, 100000, { 1, 1, 1 }, 192, { 0,0,0,1,2,2,2,3,4,10,8,8,12,13,5,6,7,7,10,20,14,15,9,9,21,11,11,9,16,19,22 }, 4, 1200, 10 },
    { "\x83_\x83""E", 0, 30, 1800, { 1, 1, 0 }, 0, { 0,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 200, 24 },
    { "\x83T\x83\x80\x83u\x81[\x83N", 1, 50, 15000, { 1, 1, 1 }, 0, { 0,0,0,1,2,2,2,3,4,10,10,8,12,13,5,6,7,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 1, 400, 8 },
    { "\x83W\x81[\x83x\x83""b\x83N", 2, 70, 74000, { 1, 1, 1 }, 0, { 0,0,0,1,2,2,2,3,4,7,7,8,12,13,5,6,10,8,10,20,14,15,10,10,21,9,9,9,16,19,22 }, 2, 600, 8 },
    { "\x8f\xac\x8c^\x83W\x83\x83\x83\x93\x83N", 0, 30, 1500, { 0, 3, 0 }, 0, { 23,0,23,1,23,2,2,3,4,10,10,23,12,13,5,6,9,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 400, 48 },
    { "\x83W\x83\x83\x83\x93\x83N", 1, 50, 14000, { 3, 1, 0 }, 0, { 0,0,23,1,2,2,2,3,4,10,10,7,12,13,5,6,9,10,23,20,14,15,9,9,21,23,23,23,23,23,23 }, 1, 400, 32 },
    { "\x91\xe5\x8c^\x83W\x83\x83\x83\x93\x83N", 2, 80, 68000, { 3, 3, 1 }, 0, { 0,0,0,1,2,2,2,3,4,7,7,8,12,13,5,6,10,7,10,20,14,15,9,9,21,10,10,9,16,17,22 }, 3, 400, 32 },
    { "\x8a\xd6\x91""D", 0, 25, 1200, { 0, 3, 0 }, 0, { 23,0,23,1,23,2,2,3,4,10,9,23,12,13,5,6,11,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 350, 32 },
    { "\x88\xc0\x91\xee\x91""D", 1, 45, 9000, { 0, 3, 0 }, 0, { 23,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,9,11,23,20,14,15,10,9,21,23,23,23,23,23,23 }, 1, 350, 32 },
    { "\x96\x96\x8e\x9f\x91""D", 2, 65, 27000, { 3, 1, 0 }, 0, { 0,0,23,1,2,2,2,3,4,10,10,9,12,13,5,6,10,10,9,20,14,15,9,10,21,9,11,11,16,17,22 }, 2, 350, 32 },
    { "\x93S\x8d""b\x91""D", 2, 100, 150000, { 0, 3, 0 }, 196, { 23,0,23,1,2,2,2,3,4,10,8,8,12,13,5,6,7,7,10,20,14,15,9,9,21,11,11,9,16,19,22 }, 4, 2000, 32 },
    { "\x89\xbb\x8b\x9b", 2, 800, 0, { 0, 0, 0 }, 0, { 23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 0, 0 },
    { "\x91\xe5\x83""C\x83J", 2, 600, 0, { 0, 0, 0 }, 0, { 23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 0, 0 },
    { "\x83T\x83\x81", 2, 500, 0, { 0, 0, 0 }, 0, { 23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 0, 0 },
    { "\x8c~", 2, 999, 0, { 0, 0, 0 }, 0, { 23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23,23 }, 0, 0, 0 },
    { "\x97H\x97\xec\x91""D", 2, 400, 0, { 15, 7, 5 }, 241, { 0,0,0,1,2,2,2,3,4,7,8,8,12,13,5,6,8,7,9,20,14,15,9,9,9,9,9,9,16,19,7 }, 1, 0, 0 },
};

static const char* const g_apszFixTownName[97] = {
    "\x83\x8d\x83\x93\x83h\x83\x93",
    "\x83u\x83\x8a\x83X\x83g\x83\x8b",
    "\x83""A\x83\x80\x83X\x83""e\x83\x8b\x83_\x83\x80",
    "\x83u\x83\x8b\x81[\x83W\x83\x85",
    "\x83i\x83\x93\x83g",
    "\x83n\x83\x93\x83u\x83\x8b\x83N",
    "\x83\x8a\x83\x85\x81[\x83x\x83""b\x83N",
    "\x83X\x83g\x83""b\x83N\x83z\x83\x8b\x83\x80",
    "\x83I\x83X\x83\x8d",
    "\x83R\x83y\x83\x93\x83n\x81[\x83Q\x83\x93",
    "\x83\x8a\x83K",
    "\x83\x8a\x83X\x83{\x83\x93",
    "\x83Z\x83""E\x83^",
    "\x83Z\x83r\x83\x8a\x83""A",
    "\x83o\x83\x8c\x83\x93\x83V\x83""A",
    "\x83W\x83""F\x83m\x83\x94\x83@",
    "\x83}\x83\x8b\x83Z\x83""C\x83\x86",
    "\x83V\x83\x89\x83N\x83T",
    "\x83\x94\x83""F\x83l\x83""c\x83""B\x83""A",
    "\x83""A\x83""e\x83l",
    "\x83N\x83\x8c\x83^",
    "\x83L\x83v\x83\x8d\x83X",
    "\x83""C\x83X\x83^\x83\x93\x83u\x81[\x83\x8b",
    "\x83\x89\x83O\x81[\x83T",
    "\x83x\x83""C\x83\x8b\x81[\x83g",
    "\x83""A\x83\x8c\x83L\x83T\x83\x93\x83h\x83\x8a\x83""A",
    "\x83g\x83\x8a\x83|\x83\x8a",
    "\x83""A\x83\x8b\x83W\x83""F",
    "\x83`\x83\x85\x83j\x83X",
    "\x83T\x83\x93\x81\x81\x83W\x83\x87\x83\x8b\x83W\x83""F",
    "\x83}\x83""f\x83""B\x83\x89",
    "\x83\x89\x83X\x83p\x83\x8b\x83}\x83X",
    "\x83\x94\x83""F\x83\x8b\x83""f",
    "\x83\x8b\x83""A\x83\x93\x83_",
    "\x83\x5c\x83t\x83@\x83\x89",
    "\x83P\x81[\x83v\x83^\x83""E\x83\x93",
    "\x83\x82\x83U\x83\x93\x83r\x81[\x83N",
    "\x83\x82\x83K\x83""f\x83""B\x83V\x83I",
    "\x83o\x83X\x83\x89",
    "\x83""A\x83""f\x83\x93",
    "\x83}\x83X\x83J\x83""b\x83g",
    "\x83z\x83\x8b\x83\x80\x83Y",
    "\x83J\x83\x8a\x83J\x83""b\x83g",
    "\x83S\x83""A",
    "\x83Z\x83""C\x83\x8d\x83\x93",
    "\x83J\x83\x8b\x83J\x83""b\x83^",
    "\x83""A\x83\x94\x83@",
    "\x83}\x83\x89\x83""b\x83J",
    "\x83u\x83\x8b\x83l\x83""C",
    "\x83}\x83j\x83\x89",
    "\x83o\x83^\x83\x94\x83""B\x83""A",
    "\x83p\x83\x8c\x83\x93\x83o\x83\x93",
    "\x83""e\x83\x8b\x83i\x81[\x83""e",
    "\x83""A\x83\x93\x83{\x83""C\x83i",
    "\x8dY\x8f""B",
    "\x90\xf2\x8f""B",
    "\x83}\x83J\x83I",
    "\x8a\xbf\x8f\xe9",
    "\x92\xb7\x8d\xe8",
    "\x91\xe5\x8d\xe2",
    "\x93\xdf\x94""e",
    "\x83n\x83o\x83i",
    "\x83T\x83\x93\x83g\x81\x81\x83h\x83~\x83\x93\x83S",
    "\x83T\x83\x93\x81\x81\x83t\x83@\x83\x93",
    "\x83W\x83\x83\x83}\x83""C\x83J",
    "\x83\x94\x83""F\x83\x89\x83N\x83\x8b\x83X",
    "\x83\x81\x83\x8a\x83_",
    "\x83|\x83\x8b\x83g\x83x\x83\x8d",
    "\x83}\x83\x89\x83J\x83""C\x83{",
    "\x83y\x83\x8b\x83i\x83\x93\x83v\x81[\x83S",
    "\x83g\x83\x8b\x83q\x81[\x83\x88",
    "\x83J\x83G\x83\x93\x83k",
    "\x83V\x83G\x83\x89\x81\x81\x83\x8c\x83I\x83l",
    "\x83T\x83\x93\x81\x81\x83g\x83\x81",
    "\x83}\x83_\x83K\x83X\x83J\x83\x8b",
    "\x83\x82\x83\x93\x83o\x83T",
    "\x83\x5c\x83R\x83g\x83\x89",
    "\x83""f\x83""B\x83\x94",
    "\x83}\x83h\x83\x89\x83X",
    "\x83}\x83X\x83\x8a\x83p\x83^\x83\x80",
    "\x83""A\x83`\x83\x93",
    "\x83M\x83""A\x83""f\x83""C\x83\x93",
    "\x83o\x83\x93\x83W\x83""F\x83\x8b\x83}\x83V\x83\x93",
    "\x83}\x83J\x83""b\x83T\x83\x8b",
    "\x83X\x83\x89\x83o\x83\x84",
    "\x9f\x8b\x8f""B",
    "\x83y\x83\x93\x83T\x83R\x83\x89",
    "\x83""A\x83u\x83n\x81[\x83Y",
    "\x83\x8c\x83\x8a\x81[\x83X\x83^\x83""b\x83g",
    "\x92W\x90\x85",
    "\x83T\x83\x93\x81\x81\x83}\x83\x8d",
    "\x83i\x83|\x83\x8a",
    "\x83x\x83\x93\x83K\x83W",
    "\x83\x81\x83i\x83h",
    "\x8a\x98\x8eR",
    "\x8d]\x8c\xcb",
    "\x83J\x83\x89\x83J\x83X",
};

static FixTradingItem g_aFixTradingItem[105] = {
    { "\x8f\xac\x94\x9e", 1100, 0, 232, 500, 1 },
    { "\x95\xc4", 1200, 0, 232, 300, 1 },
    { "\x83g\x83""E\x83\x82\x83\x8d\x83R\x83V", 1100, 0, 232, 400, 1 },
    { "\x83W\x83\x83\x83K\x83""C\x83\x82", 1000, 0, 232, 300, 1 },
    { "\x91\xe5\x93\xa4", 1000, 0, 232, 500, 1 },
    { "\x8b\x9b\x93\xf7", 1100, 0, 232, 600, 1 },
    { "\x8b\x8d\x93\xf7", 1200, 0, 232, 700, 1 },
    { "\x93\xec\x89Z", 1300, 0, 0, 500, 1 },
    { "\x83`\x81[\x83Y", 1200, 0, 232, 600, 1 },
    { "\x83g\x83}\x83g", 1300, 0, 1, 800, 1 },
    { "\x83o\x83i\x83i", 1400, 0, 2, 700, 1 },
    { "\x8d\xbb\x93\x9c", 1700, 1, 232, 900, 1 },
    { "\x96I\x96\xa8", 1800, 1, 3, 1000, 0 },
    { "\x89\x96", 1600, 1, 232, 800, 1 },
    { "\x83I\x83\x8a\x81[\x83u\x96\xfb", 1200, 1, 232, 900, 1 },
    { "\x83\x84\x83V\x96\xfb", 1100, 1, 232, 600, 1 },
    { "\x90\xb6\x9bI", 2000, 1, 232, 600, 1 },
    { "\x83\x89\x83""C\x83`\x81[", 2000, 2, 232, 1000, 1 },
    { "\x83n\x83V\x83o\x83~", 1600, 2, 232, 800, 1 },
    { "\x83T\x83\x8b\x83^\x83i", 1200, 2, 232, 300, 1 },
    { "\x83L\x83\x83\x83r\x83""A", 5200, 2, 4, 1000, 0 },
    { "\x83t\x83J\x83q\x83\x8c", 5200, 2, 4, 1000, 0 },
    { "\x83R\x83V\x83\x87\x83""E", 4200, 3, 5, 700, 1 },
    { "\x83`\x83\x87\x83""E\x83W", 4200, 3, 6, 900, 1 },
    { "\x83i\x83""c\x83\x81\x83O", 3500, 3, 232, 800, 1 },
    { "\x83V\x83i\x83\x82\x83\x93", 4200, 3, 7, 700, 1 },
    { "\x83s\x83\x81\x83\x93\x83g", 3500, 3, 8, 800, 1 },
    { "\x83^\x83}\x83\x8a\x83\x93\x83h", 2500, 3, 232, 600, 0 },
    { "\x83T\x83t\x83\x89\x83\x93", 2400, 3, 232, 700, 1 },
    { "\x83o\x83j\x83\x89", 3200, 3, 232, 700, 1 },
    { "\x83g\x83""E\x83K\x83\x89\x83V", 3800, 3, 232, 600, 1 },
    { "\x83R\x81[\x83q\x81[", 3500, 4, 9, 600, 1 },
    { "\x92\x83", 3500, 4, 10, 700, 1 },
    { "\x83J\x83J\x83I", 3300, 4, 11, 700, 1 },
    { "\x83^\x83o\x83R", 4000, 4, 12, 500, 1 },
    { "\x83\x8f\x83""C\x83\x93", 1900, 5, 232, 1000, 1 },
    { "\x83u\x83\x89\x83\x93\x83""f\x81[", 2100, 5, 232, 1100, 1 },
    { "\x83\x89\x83\x80\x8e\xf0", 1750, 5, 232, 600, 1 },
    { "\x90\xb4\x8e\xf0", 2000, 5, 232, 900, 1 },
    { "\x8b\xe0", 9000, 6, 232, 1800, 1 },
    { "\x8b\xe2", 5200, 6, 232, 1300, 1 },
    { "\x94\x92\x8b\xe0", 9500, 6, 13, 1900, 0 },
    { "\x83K\x83\x89\x83X", 2600, 7, 14, 900, 1 },
    { "\x93\xa9\x8e\xa5\x8a\xed", 4200, 7, 232, 1200, 1 },
    { "\x8e\xbd\x8a\xed", 2700, 7, 232, 800, 1 },
    { "\x8f\xdb\x8a\xe1\x8d\xd7\x8dH", 2200, 7, 232, 600, 1 },
    { "\x92\xa4\x8b\xe0\x8d\xd7\x8dH", 3000, 7, 232, 800, 0 },
    { "\x97r\x96\xd1", 1500, 8, 232, 600, 1 },
    { "\x96\xc8\x89\xd4", 1400, 8, 232, 500, 1 },
    { "\x90\xb6\x8e\x85", 3500, 8, 15, 900, 1 },
    { "\x96\x83", 1100, 8, 232, 300, 1 },
    { "\x96\xd1\x90""D\x95\xa8", 2200, 9, 16, 800, 1 },
    { "\x96\xc8\x90""D\x95\xa8", 2100, 9, 16, 600, 1 },
    { "\x8c\xa6\x90""D\x95\xa8", 5000, 9, 16, 1100, 1 },
    { "\x96\x83\x90""D\x95\xa8", 1600, 9, 16, 400, 1 },
    { "\xe3O\x9f~", 4200, 9, 232, 900, 1 },
    { "\x8dX\x8e\xd1", 3500, 9, 232, 500, 1 },
    { "\x83x\x83\x8b\x83x\x83""b\x83g", 3200, 9, 232, 700, 1 },
    { "\x8d\x9c\x93\x9f\x95i", 5500, 10, 232, 1400, 1 },
    { "\x96\xd1\x94\xe7", 2900, 10, 232, 1000, 1 },
    { "\x8aG\x89\xe6", 6000, 10, 232, 1200, 1 },
    { "\x92\xa4\x8d\x8f", 5900, 10, 232, 1300, 1 },
    { "\xeal\x8d\x81", 3500, 11, 232, 900, 0 },
    { "\x93\xfb\x8d\x81", 3800, 11, 232, 800, 1 },
    { "\x97\xb3\x9f\xb5\x8d\x81", 4000, 11, 232, 1000, 0 },
    { "\x94\x92\x92h", 3400, 11, 232, 800, 1 },
    { "\xe3\xc5\x90\x89", 4000, 12, 232, 1000, 1 },
    { "\x8f\xdb\x89\xe5", 4400, 12, 232, 900, 1 },
    { "\x8eX\x8c\xe8", 3200, 12, 232, 700, 1 },
    { "\xea\x88\x8d""b", 2750, 12, 232, 900, 1 },
    { "\xe0\xe6\xe0\xdf", 3400, 12, 232, 700, 1 },
    { "\x90\x85\x8f\xbb", 2600, 12, 232, 1000, 1 },
    { "\x83l\x83t\x83\x89\x83""C\x83g", 2000, 12, 232, 700, 1 },
    { "\x90^\x8e\xec", 5200, 13, 17, 1200, 1 },
    { "\x83_\x83""C\x83\x84\x83\x82\x83\x93\x83h", 9500, 13, 232, 1800, 0 },
    { "\x83T\x83t\x83@\x83""C\x83""A", 7500, 13, 232, 1500, 1 },
    { "\x83G\x83\x81\x83\x89\x83\x8b\x83h", 6900, 13, 232, 1400, 1 },
    { "\x83\x8b\x83r\x81[", 7200, 13, 232, 1300, 1 },
    { "\x83\x89\x83s\x83X\x83\x89\x83Y\x83\x8a", 3400, 13, 232, 700, 1 },
    { "\x8d\xd2\x8ap", 4300, 14, 232, 900, 1 },
    { "\x92\xa9\x91N\x90l\x8eQ", 5200, 14, 232, 600, 1 },
    { "\x83L\x83j\x81[\x83l", 3100, 14, 232, 500, 1 },
    { "\x83""A\x81[\x83\x82\x83\x93\x83h", 2000, 14, 232, 300, 1 },
    { "\x93~\x92\x8e\x89\xc4\x91\x90", 6100, 14, 18, 1300, 0 },
    { "\x83""E\x83R\x83\x93", 2300, 15, 232, 500, 1 },
    { "\x83""C\x83\x93\x83""f\x83""B\x83S", 3400, 15, 232, 600, 1 },
    { "\x83R\x83`\x83j\x81[\x83\x8b", 2300, 15, 232, 500, 1 },
    { "\x83r\x83\x93\x83\x8d\x83""E", 2300, 15, 232, 500, 1 },
    { "\x83_\x83""C\x83I\x83""E", 2200, 15, 232, 800, 1 },
    { "\x83}\x83\x93\x83S\x83X\x83`\x83\x93", 2200, 15, 19, 700, 0 },
    { "\x93S\x96""C", 3400, 16, 232, 1000, 1 },
    { "\x91\xe5\x96""C", 5200, 16, 232, 1200, 1 },
    { "\x93\x81\x8c\x95", 1700, 16, 232, 700, 1 },
    { "\x8d""b\x99h", 1900, 16, 232, 800, 1 },
    { "\x93S\x8dz\x90\xce", 2100, 17, 232, 600, 1 },
    { "\x93\xba\x8dz\x90\xce", 1750, 17, 232, 500, 1 },
    { "\x8e\xe0\x8dz\x90\xce", 1750, 17, 232, 400, 1 },
    { "\x8f\xc9\x90\xce", 2100, 17, 232, 400, 1 },
    { "\x97\xb0\x89\xa9", 2500, 17, 232, 300, 1 },
    { "\x90\xce\x92Y", 2000, 17, 232, 700, 1 },
    { "\x96\xd8\x8d\xde", 1550, 18, 232, 400, 1 },
    { "\x94\xe7\x8av", 1700, 18, 232, 300, 1 },
    { "\x83\x8f\x83""b\x83N\x83X", 1700, 18, 3, 500, 1 },
    { "\x83`\x83N\x83\x8b", 1700, 18, 232, 400, 1 },
    { "\x83O\x83""A\x83m", 4800, 18, 232, 300, 0 },
};


// ---------------------------------------------------------------------------
// Internal static helpers
// ---------------------------------------------------------------------------

static void InitCalendarTable();
static CFleet* GetPlayerFleet();
static CPlayerFleetData* GetPlayerFleetData();
static int SelectRandomWeather();
static int GetPlayerFleetID();
static void SetFixFleet(int nID, const FixFleet* pFix);
static void SetFixTown(int nID, const FixTown* pFix);

// FUNCTION: DK4HD 0x1402ac4b0
static uint8_t ToByteWeather(const int& rVal) {
    return (uint8_t)(*(const uint8_t*)&rVal);
}

// FUNCTION: DK4HD 0x1402ac4d0
static uint8_t ToByteWindDir(const int& rVal) {
    return (uint8_t)(*(const uint8_t*)&rVal);
}

// FUNCTION: DK4HD 0x1402ac4f0
static int FromByteWindDir(const uint8_t* pVal) {
    return *pVal;
}

// FUNCTION: DK4HD 0x1402ac510
static int FromByteWindStrength(const uint8_t* pVal) {
    return *pVal;
}

// FUNCTION: DK4HD 0x1402ac530
static uint8_t ToByteParam(const int& rVal) {
    return (uint8_t)(*(const uint8_t*)&rVal);
}

// FUNCTION: DK4HD 0x1402ac550
static int FromByteCulture(const uint8_t* pVal) {
    return *pVal;
}

// FUNCTION: DK4HD 0x1402aecd0
static uint8_t ToBytePersonUnk22(const int& rVal) {
    return (uint8_t)(*(const uint8_t*)&rVal);
}

// FUNCTION: DK4HD 0x1402aecf0
static uint8_t ToByteSeaArea(const int& rVal) {
    return (uint8_t)(*(const uint8_t*)&rVal);
}

// FUNCTION: DK4HD 0x1402aede0
static int FromByteShip(const uint8_t* pVal) {
    return *pVal;
}

// FUNCTION: DK4HD 0x1402aee00
static uint16_t ToWordDurability(const int& rVal) {
    return *(const uint16_t*)&rVal;
}

// FUNCTION: DK4HD 0x1402aee20
static int FromByteShipType(const uint8_t* pVal) {
    return *pVal;
}

// FUNCTION: DK4HD 0x1402aee40
static int FromByteTown(const uint8_t* pVal) {
    return *pVal;
}

// FUNCTION: DK4HD 0x1402aee60
int FromByteUnused(const uint8_t* pVal) {
    return *pVal;
}

// FUNCTION: DK4HD 0x1402ac800
static EAbility& operator++(EAbility& rVal) {
    rVal = (EAbility)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1402ac830
static EFleet& operator++(EFleet& rVal) {
    rVal = (EFleet)((int)rVal + 1);
    return rVal;
}

// FUNCTION: DK4HD 0x1402ac860
static ETown& operator++(ETown& rVal) {
    rVal = (ETown)((int)rVal + 1);
    return rVal;
}

// ---------------------------------------------------------------------------
// CWorldData / SDate / SCalendar
// ---------------------------------------------------------------------------

// FUNCTION: DK4HD 0x1402ab2c0
CWorldData::CWorldData() {
    InitCalendarTable();
}

// FUNCTION: DK4HD 0x1402ab350
SCalendar::SCalendar(uint32_t dwTime) : SDate(dwTime) {
    m_dwTotalTicks = dwTime;
    m_nMonthPhase = 1;
    if (m_nTick == 0 && m_nDay == 0) {
        m_nMonthPhase = 0;
    } else if (m_nTick == 47 && m_nDay == GetDaysInMonth(m_nMonth) - 1) {
        m_nMonthPhase = 2;
    }
}

// FUNCTION: DK4HD 0x1402ab440
SCalendar::SCalendar() : SDate() {
}

// FUNCTION: DK4HD 0x1402ab4a0
SDate::SDate(int nYear, int nMonth, int nDay, int nTick) {
    m_nYear = nYear;
    m_nMonth = nMonth;
    m_nDay = nDay;
    m_nTick = nTick;
}

// FUNCTION: DK4HD 0x1402ab510
SDate::SDate(uint32_t dwTime) {
    int nTotalDays = dwTime / 48;
    m_nYear = nTotalDays / 365;
    m_nTick = dwTime - nTotalDays * 48;
    int nDayOfYear = nTotalDays % 365;
    int nMonth = g_anDayToMonth[nDayOfYear];
    m_nMonth = nMonth;
    m_nDay = nDayOfYear - g_anMonthStartDay[nMonth];
}

// FUNCTION: DK4HD 0x1402ab610
SDate::SDate() {
}

// FUNCTION: DK4HD 0x1402ab640
CWorldData::~CWorldData() {
}

// FUNCTION: DK4HD 0x1402ab670
SCalendar::~SCalendar() {
}

// FUNCTION: DK4HD 0x1402ab6c0
SDate::~SDate() {
}

// FUNCTION: DK4HD 0x1402ab830
SCalendar CWorldData::GetCalendar() const {
    return SCalendar(m_dwTime);
}

// FUNCTION: DK4HD 0x1402ab8a0
void CWorldData::GetStream(CAngle* pAngle, int* pnPower) const {
    SClimateStream sClimateStreamWind = GetCurrent(*(const POINT*)&GetPlayerFleet()->GetLocatePos());
    *pAngle = sClimateStreamWind.m_Angle;
    *pnPower = sClimateStreamWind.m_nPower;
}

// FUNCTION: DK4HD 0x1402ab950
SDate CWorldData::GetDate() const {
    return SDate(m_dwTime);
}

// FUNCTION: DK4HD 0x1402ab9c0
int GetDaysInMonth(int nMonth) {
    return g_anDaysInMonth[nMonth];
}

// FUNCTION: DK4HD 0x1402ab9e0
int CWorldData::GetMonth() const {
    return g_anDayToMonth[(m_dwTime / 48) % 365];
}

// FUNCTION: DK4HD 0x1402aba20
void CWorldData::GetMonthDayTick(int* pnMonth, int* pnDay, int* pnTick) const {
    int nTotalDays = m_dwTime / 48;
    *pnTick = m_dwTime - nTotalDays * 48;
    int nDayOfYear = nTotalDays % 365;
    int nMonth = g_anDayToMonth[nDayOfYear];
    *pnMonth = nMonth;
    *pnDay = nDayOfYear - g_anMonthStartDay[nMonth];
}

// FUNCTION: DK4HD 0x1402abb00
static CFleet* GetPlayerFleet() {
    return GetFleetElement()->GetPlayerFleetRaw();
}

// FUNCTION: DK4HD 0x1402abb40
static CPlayerFleetData* GetPlayerFleetData() {
    return GetFleetElement()->GetPlayerFleet();
}

// FUNCTION: DK4HD 0x1402abb80
static int SelectRandomWeather() {
    int nWeather = 0;
    int r = GetCrtRandMod(100);
    if (r < 30) {
        nWeather = 0;
    } else if (r < 50) {
        nWeather = 1;
    } else if (r < 70) {
        nWeather = 2;
    } else if (r < 80) {
        nWeather = 3;
    } else if (r < 87) {
        nWeather = 4;
    } else if (r < 96) {
        nWeather = 5;
    } else {
        int r2 = GetCrtRandMod(20);
        if (r2 < 4) {
            nWeather = 6;
        } else if (r2 < 7) {
            nWeather = 7;
        } else if (r2 < 10) {
            nWeather = 8;
        } else if (r2 < 13) {
            nWeather = 9;
        } else if (r2 < 16) {
            nWeather = 10;
        } else if (r2 < 18) {
            nWeather = 11;
        } else {
            nWeather = 12;
        }
    }
    return nWeather;
}

// FUNCTION: DK4HD 0x1402abcf0
void CWorldData::GetWind(CAngle* pAngle, int* pnPower) const {
    SClimateStream sClimateStreamWind = CClimate::GetWind(*(const POINT*)&GetPlayerFleet()->GetLocatePos(), GetMonth());
    *pAngle = sClimateStreamWind.m_Angle + GetWindDir();
    if (GetPlayerFleetData()->GetWeather() != 0x18) {
        *pnPower = sClimateStreamWind.m_nPower + GetWindStrength() + 3;
    } else {
        *pnPower = 0;
    }
}

// FUNCTION: DK4HD 0x1402abe30
int CWorldData::GetWindDir() const {
    return FromByteWindDir(&m_byWindDir.m_byValue);
}

// FUNCTION: DK4HD 0x1402abe80
int CWorldData::GetWindStrength() const {
    return FromByteWindStrength(&m_byWindStrength.m_byValue);
}

// FUNCTION: DK4HD 0x1402abed0
static void InitCalendarTable() {
    int nDay = 0;
    for (int nMonth = 0; nMonth < 12; ++nMonth) {
        g_anMonthStartDay[nMonth] = nDay;
        for (int i = 0; i < g_anDaysInMonth[nMonth]; ++i) {
            g_anDayToMonth[nDay] = nMonth;
            ++nDay;
        }
    }
}

// FUNCTION: DK4HD 0x1402abf90
int CWorldData::Load(CSaveDataFile* pFile) {
    pFile->Read<int>((int*)&m_dwTime, 0);
    pFile->ReadByte(&m_byWeather, 0);
    pFile->Read<int>((int*)&m_dwNextWeatherTime, 0);
    pFile->ReadByte(&m_byWindDir.m_byValue, 0);
    pFile->ReadByte(&m_byWindStrength.m_byValue, 0);
    pFile->ReadByte(&m_byPlayerSeaArea, 0);
    return 1;
}

// FUNCTION: DK4HD 0x1402ac0a0
int CWorldData::Save(CSaveDataFile* pFile) const {
    pFile->Write<int>((const int*)&m_dwTime, 0);
    pFile->WriteByte(&m_byWeather, 0);
    pFile->Write<int>((const int*)&m_dwNextWeatherTime, 0);
    pFile->WriteByte(&m_byWindDir.m_byValue, 0);
    pFile->WriteByte(&m_byWindStrength.m_byValue, 0);
    pFile->WriteByte(&m_byPlayerSeaArea, 0);
    return 1;
}

// FUNCTION: DK4HD 0x1402ac1a0
void CWorldData::SetWeather(int eWeather, int nDuration) {
    m_byWeather = ToByteWeather(eWeather);
    if (nDuration == -1) {
        nDuration = (GetCrtRandMod(5) + 10) * 48;
    }
    m_dwNextWeatherTime = m_dwTime + nDuration;
}

// FUNCTION: DK4HD 0x1402ac230
void CWorldData::Update(const SCalendar& rCal) {
    int nState = GetPlayerFleetData()->GetWeather();
    if ((nState == 0x1B || (nState == 4 && GetCrtRandMod(5) == 0)) && m_dwNextWeatherTime < rCal.m_dwTotalTicks) {
        SetWeather(SelectRandomWeather(), (GetCrtRandMod(5) + 10) * 48);
    }
    if (GetDk4Game()->GetCurSceneType() == 0) {
        SClimateStream sClimateStreamWind = CClimate::GetWind(*(const POINT*)&GetPlayerFleet()->GetLocatePos(), rCal.m_nMonth);
        const int& rnPower = sClimateStreamWind.m_nPower;
        if (GetCrtRandMod(10) < rnPower) {
            m_byWindDir.m_byValue = ToByteWindDir(Clamp<int>(0, FromByteWindDir(&m_byWindDir.m_byValue) + GetCrtRandMod(rnPower + 1) - GetCrtRandMod(rnPower + 1), 20));
        }
        if (GetWindStrength() > 0) {
            if (rnPower < GetCrtRandMod(10)) {
                m_byWindStrength.m_byValue = 0;
            }
        } else {
            if (GetCrtRandMod(20) < rnPower) {
                m_byWindStrength.m_byValue = 1;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// GetFix* table accessors & helpers
// ---------------------------------------------------------------------------

// FUNCTION: DK4HD 0x1402ac570
const FixCulture* GetFixCulture(int nID) {
    return &g_aFixCulture[nID];
}

// FUNCTION: DK4HD 0x1402ac5a0
const FixFleet* GetFixFleet(int nID) {
    return &g_aFixFleet[nID];
}

// FUNCTION: DK4HD 0x1402ac5d0
const char* GetFixForceName(int nID) {
    return g_apszFixForceName[nID];
}

// FUNCTION: DK4HD 0x1402ac5f0
const FixPersonName* GetFixPersonName(int nID) {
    return &g_aFixPersonName[nID];
}

// FUNCTION: DK4HD 0x1402ac620
const FixRemains* GetFixRemains(int nID) {
    return &g_aFixRemains[nID];
}

// FUNCTION: DK4HD 0x1402ac640
const FixShip* GetFixShip(int nID) {
    return &g_aFixShip[nID - 100];
}

// FUNCTION: DK4HD 0x1402ac670
const FixShipType* GetFixShipType(int nID) {
    return &g_aFixShipType[nID];
}

// FUNCTION: DK4HD 0x1402ac6a0
const FixTown* GetFixTown(int nID) {
    return &g_aFixTown[nID];
}

// FUNCTION: DK4HD 0x1402ac6d0
const char* GetFixTownName(int nID) {
    return g_apszFixTownName[nID];
}

// FUNCTION: DK4HD 0x1402ac6f0
const FixTradingItem* GetFixTradingItem(int nID) {
    return &g_aFixTradingItem[nID];
}

// FUNCTION: DK4HD 0x1402ac720
const char* FixPersonName::GetFullName() const {
    return FormatPersonFullName(first, middle, family);
}

// FUNCTION: DK4HD 0x1402ac780
static int GetPlayerFleetID() {
    return GetFleetElement()->GetPlayerFleetID();
}

// FUNCTION: DK4HD 0x1402ac7c0
int SGameSeed::GetPlayerPersonID() const {
    return ScenarioToPerson(m_nScenario);
}

// ---------------------------------------------------------------------------
// Entity Init methods
// ---------------------------------------------------------------------------

// FUNCTION: DK4HD 0x1402ac890
void CCulture::Init(SGameSeed* pInfo) {
    const FixCulture* pFix = GetFixCulture(GetID());
    m_pszName = pFix->name;
    m_bySeaArea = pFix->seaArea;
    for (int i = 0; i < 2; ++i) {
        m_abyUnk11[i] = pFix->unk09[i];
    }
    for (int i = 0; i < 105; ++i) {
        m_awPrice[i] = pFix->priceRate[i];
    }
}

// FUNCTION: DK4HD 0x1402ac9a0
void CFleet::Init(SGameSeed* pInfo) {
    FixFleet r_sFixFleet;
    if (pInfo->m_pDllMgr != 0) {
        r_sFixFleet = *pInfo->m_pDllMgr->GetFixFleet(GetID());
    } else {
        CDllManager cDllMgr(GetWorldDllID(pInfo->m_nScenario));
        r_sFixFleet = *cDllMgr.GetFixFleet(GetID());
    }
    m_byCommander = r_sFixFleet.commander;
    for (int i = 0; i < 5; ++i) {
        fn_1400ef9a0(&m_aShip[i]);
        int nShip = FromByteShip(&r_sFixFleet.ships[i].m_byValue);
        if (nShip != 0xD0) {
            fn_1400ef940(&m_aShip[i], nShip);
        }
    }
    m_Pos = r_sFixFleet.pos;
    m_byTown = r_sFixFleet.town.m_byValue;
    m_byFatigue = r_sFixFleet.fatigue;
    m_byOrder = r_sFixFleet.order;
    m_byDestTown = r_sFixFleet.destination;
    m_byCargoGoods = r_sFixFleet.cargoGoods;
    m_byUnk75 = 5;
    m_byCargoLoads = 1;
    m_byFlags = r_sFixFleet.flags;
    ((CRouteNavigator*)&m_RouteNav)->Reset();
    int nTown = GetTownID();
    if (nTown != 0x62) {
        if (GetID() == GetPlayerFleetID() && GetPos().x != 0 && GetPos().y != 0) {
            return;
        }
        const FixTown* pFixTown = GetFixTown(nTown);
        fn_1400fe1b0(this, pFixTown->harbourPos);
        if (GetID() != GetPlayerFleetID()) {
            CPerson* pCommander = (CPerson*)GetLeaderPerson();
            if (pCommander != 0 && pCommander->GetPersonKind() == 2) {
                fn_1400ed120(this, 8, nTown);
            } else {
                fn_1400ed120(this, 3, nTown);
            }
        }
    }
}

// FUNCTION: DK4HD 0x1402ace30
void CForce::Init(SGameSeed* pInfo) {
    FixForce r_sFixForce;
    if (pInfo->m_pDllMgr != 0) {
        r_sFixForce = *pInfo->m_pDllMgr->GetFixForce(GetID());
    } else {
        CDllManager cDllMgr(GetWorldDllID(pInfo->m_nScenario));
        r_sFixForce = *cDllMgr.GetFixForce(GetID());
    }
    m_byLeader = r_sFixForce.leader;
    m_byKind = r_sFixForce.kind;
    m_byHomeTown = r_sFixForce.homeTown;
    m_dwMoney = r_sFixForce.funds;
    for (int i = 0; i < 7; ++i) {
        m_awSeaPower[i] = r_sFixForce.seaPower[i];
    }
    m_byOverlord = r_sFixForce.overlord;
    for (int i = 0; i < 25; ++i) {
        m_abyRelation[i] = r_sFixForce.relation[i];
        m_abyAttitude[i] = r_sFixForce.attitude[i];
    }
    m_byUnk51 = 0x1A;
    m_byUnk52 = 4;
    m_byUnk53 = 0x1A;
}

// FUNCTION: DK4HD 0x1402ad100
void CItem::Init(SGameSeed* pInfo) {
    FixItem r_sFixItem;
    if (pInfo->m_pDllMgr != 0) {
        r_sFixItem = *pInfo->m_pDllMgr->GetFixItem(GetID());
    } else {
        CDllManager cDllMgr(GetWorldDllID(pInfo->m_nScenario));
        r_sFixItem = *cDllMgr.GetFixItem(GetID());
    }
    lstrcpyA(m_szName, r_sFixItem.name);
    m_byKind = r_sFixItem.category;
    m_dwPrice = r_sFixItem.price;
    m_SearchPos = r_sFixItem.searchPos;
    m_bySeaArea = r_sFixItem.seaArea;
    m_byCabinKind = r_sFixItem.cabinKind;
    m_byBonus = r_sFixItem.bonus;
    m_byShopTown = r_sFixItem.shopTown;
    m_byFlags = r_sFixItem.flags;
}

// FUNCTION: DK4HD 0x1402ad2e0
void CPerson::Init(const FixPerson* pFix) {
    m_bySex = pFix->sex;
    m_byCountry = pFix->country;
    m_byCharType = pFix->charType;
    m_byZodiac = pFix->zodiac;
    if (m_byZodiac == 13) {
        m_byZodiac = (uint8_t)(GetID() % 12);
    }
    m_byForce = pFix->force;
    for (int i = 0; i < 6; ++i) {
        m_abyAbility[i] = pFix->params[i];
    }
    m_dwPhysicalExp = pFix->exp1;
    m_dwMentalExp = pFix->exp2;
    m_byCondition = 0;
    m_byMood = 3;
    m_byUnk22 = 0;
    for (int i = 0; i < 5; ++i) {
        m_abyEquip[i] = 0xE8;
    }
    m_byBustup = pFix->bustup;
    m_byFaceLocation = pFix->faceLocation;
    m_dwFlags = pFix->flags;
    m_wHP = (uint16_t)GetMaxHP();
}

// FUNCTION: DK4HD 0x1402ad4e0
void CPerson::Init(int nPersonID) {
    CDllManager cDllMgr(GetWorldDllID(nPersonID));
    const FixPerson* pFix = cDllMgr.GetFixPerson(nPersonID);
    Init(pFix);
}

// FUNCTION: DK4HD 0x1402ad590
void CPerson::Init(SGameSeed* pInfo) {
    FixPerson r_sFixPerson;
    if (pInfo->m_pDllMgr != 0) {
        r_sFixPerson = *pInfo->m_pDllMgr->GetFixPerson(GetID());
    } else {
        CDllManager cDllMgr(GetWorldDllID(pInfo->m_nScenario));
        r_sFixPerson = *cDllMgr.GetFixPerson(GetID());
    }
    Init(&r_sFixPerson);
}

// FUNCTION: DK4HD 0x1402ad6f0
void CPlayerPerson::Init(SGameSeed* pInfo) {
    CPerson::Init(pInfo->GetPlayerPersonID());
    lstrcpyA(m_szFirstName, pInfo->m_szName1);
    lstrcpyA(m_szMiddleName, pInfo->m_szName2);
    lstrcpyA(m_szFamilyName, pInfo->m_szName3);
    lstrcpyA(m_szForceName, pInfo->m_szName4);
    int nMonth = pInfo->m_nBirthMonth;
    int nDay = pInfo->m_nBirthDay;
    if (nMonth == 1 && nDay == DayToIndex(29)) {
        nMonth = 2;
        nDay = DayToIndex(1);
    }
    m_byBirthMonth = (uint8_t)nMonth;
    m_byBirthDay = (uint8_t)nDay;
    m_dwPersonFlags = 0;
    m_byWaterRate = 50;
    m_byTreasureMapItem = 0xE8;
    for (EAbility eAbility = (EAbility)0; eAbility < 6; ++eAbility) {
        int nSub = 0;
        switch (pInfo->m_nScenario) {
        case 0:
            nSub = GetCrtRandMod(3);
            break;
        case 1:
            nSub = GetCrtRandMod(3) + 2;
            break;
        case 2:
            nSub = GetCrtRandMod(3) + 1;
            break;
        case 3:
            nSub = GetCrtRandMod(3) + 3;
            break;
        }
        m_abyAbility[eAbility] = ToByteParam(m_abyAbility[eAbility] - nSub);
    }
    if (pInfo->m_nScenario == 0) {
        m_dwPhysicalExp = 0;
        m_dwMentalExp = 0;
    } else {
        m_dwPhysicalExp /= 2;
        m_dwMentalExp /= 2;
    }
    for (int i = 0; i < 3; ++i) {
        switch (pInfo->m_anAnswer[i]) {
        case 0:
            m_abyAbility[0] += 15;
            m_abyAbility[4] += 3;
            break;
        case 1:
            m_abyAbility[2] += 15;
            m_abyAbility[4] += 3;
            break;
        case 2:
            m_abyAbility[1] += 10;
            m_abyAbility[4] += 8;
            break;
        case 3:
            m_abyAbility[1] += 9;
            m_abyAbility[3] += 9;
            break;
        case 4:
            m_abyAbility[3] += 7;
            m_abyAbility[4] += 11;
            break;
        case 5:
            m_abyAbility[0] += 15;
            m_abyAbility[1] += 3;
            break;
        case 6:
            m_abyAbility[1] += 8;
            m_abyAbility[5] += 10;
            break;
        case 7:
            m_abyAbility[2] += 15;
            m_abyAbility[3] += 3;
            break;
        case 8:
            m_abyAbility[3] += 11;
            m_abyAbility[5] += 7;
            break;
        case 9:
            m_abyAbility[4] += 5;
            m_abyAbility[5] += 13;
            break;
        }
    }
    m_wHP = (uint16_t)GetMaxHP();
    m_byUnk22 = ToBytePersonUnk22(2);
}

// FUNCTION: DK4HD 0x1402adee0
void CRemains::Init(SGameSeed* pInfo) {
    const FixRemains* pFix = GetFixRemains(GetID());
    (void)pFix;
    m_byFlags = 0;
}

// FUNCTION: DK4HD 0x1402adf40
void CShip::Init(SGameSeed* pInfo) {
    m_byFigureHead = 0x0D;
    if (GetID() < 100) {
        m_byShipType = 0x28;
        return;
    }
    const FixShip* pFixShip = GetFixShip(GetID());
    const FixShipType* pFixShipType = GetFixShipType(FromByteShipType(&pFixShip->shipType.m_byValue));
    lstrcpyA(m_szName, pFixShip->name);
    m_byCaptain = pFixShip->captain;
    m_byShipType = pFixShip->shipType.m_byValue;
    for (int i = 0; i < 3; ++i) {
        m_abyMastFlags[i] = pFixShip->mastFlags[i];
    }
    m_wEquipFlags = pFixShip->equipFlags;
    for (int i = 0; i < 31; ++i) {
        m_abyCabinKind[i] = pFixShip->cabins[i];
        if (m_abyCabinKind[i] == 0x17) {
            m_abyCabinKind[i] = 0x18;
        }
    }
    m_byGunType = pFixShip->gunType;
    m_wDurability = pFixShipType->durability;
    for (int i = 0; i < 2; ++i) {
        m_awSupply[i] = 0;
    }
    for (int i = 0; i < 5; ++i) {
        m_asLoad[i].Clear();
    }
    m_wCrew = (uint8_t)((GetMinCrew() + GetMaxCrew()) / 2);
    m_byTown = 0x62;
    m_wDurability = ToWordDurability(GetMaxDurability());
}

// FUNCTION: DK4HD 0x1402ae250
void CShipType::Init(SGameSeed* pInfo) {
    const FixShipType* pFix = GetFixShipType(GetID());
    m_pszName = pFix->name;
    m_byGrade = pFix->grade;
    m_wBaseDurability = pFix->durability;
    m_dwPrice = pFix->price;
    for (int i = 0; i < 3; ++i) {
        m_abyMastFlags[i] = pFix->mastFlags[i];
    }
    m_wEquipFlags = pFix->equipFlags;
    for (int i = 0; i < 31; ++i) {
        m_abyCabinKind[i] = pFix->cabins[i];
        if (m_abyCabinKind[i] == 0x17) {
            m_abyCabinKind[i] = 0x18;
        }
    }
    m_byGunType = pFix->gunType;
    m_wRequiredDevelop = pFix->requiredDevelop;
    m_byAreaFlags = pFix->areaFlags;
}

// FUNCTION: DK4HD 0x1402ae420
void CTown::Init(SGameSeed* pInfo) {
    FixTown r_sFixTown;
    if (pInfo->m_pDllMgr != 0) {
        r_sFixTown = *pInfo->m_pDllMgr->GetFixTown(GetID());
    } else {
        CDllManager cDllMgr(GetWorldDllID(pInfo->m_nScenario));
        r_sFixTown = *cDllMgr.GetFixTown(GetID());
    }
    m_wFlags = r_sFixTown.flags;
    m_dwFacilities = r_sFixTown.facilities;
    for (int i = 0; i < 3; ++i) {
        if (r_sFixTown.shares[i].share > 0) {
            m_aShares[i] = r_sFixTown.shares[i];
        } else {
            m_aShares[i].force = 0x1A;
            m_aShares[i].share = 0;
        }
    }
    for (int i = 0; i < 2; ++i) {
        m_awDevelop[i] = r_sFixTown.develop[i];
        m_adwInvest[i] = r_sFixTown.invest[i];
    }
    for (int i = 0; i < 5; ++i) {
        m_aMarket[i] = r_sFixTown.market[i];
    }
    for (int i = 0; i < 19; ++i) {
        m_awPriceRate[i] = 100;
    }
    for (int i = 0; i < 2; ++i) {
        m_aFashion[i] = r_sFixTown.fashionGoods[i];
    }
    m_wState = r_sFixTown.state;
}

// FUNCTION: DK4HD 0x1402ae820
void CTradingItem::Init(SGameSeed* pInfo) {
    const FixTradingItem* pFix = GetFixTradingItem(GetID());
    m_pszName = pFix->name;
    m_byCategory = pFix->category;
    m_wBasePrice = pFix->basePrice;
    m_byOriginItem = pFix->originItem;
    m_wDevPerGrade = pFix->devPerGrade;
    m_byFlags = pFix->flags;
    m_dwUnk18 = 0;
    m_dwUnk1C = 0;
    m_nUnk20 = 0x62;
    m_nUnk24 = 0x62;
    m_dwUnk28 = 0;
    m_dwUnk2C = 0;
    m_dwUnk30 = 0;
}

// FUNCTION: DK4HD 0x1402ae960
void CWorldData::Init(SGameSeed* pInfo) {
    CDllManager* pDllMgr = pInfo->m_pDllMgr;
    if (pDllMgr == 0) {
        pDllMgr = new CDllManager(GetWorldDllID(pInfo->m_nScenario));
    }
    for (EFleet eFleet = (EFleet)0; eFleet < 0x45; ++eFleet) {
        const FixFleet* pFixFleet = pDllMgr->GetFixFleet(eFleet);
        SetFixFleet(eFleet, pFixFleet);
    }
    for (ETown eTown = (ETown)0; eTown < 0x61; ++eTown) {
        const FixTown* pFixTown = pDllMgr->GetFixTown(eTown);
        SetFixTown(eTown, pFixTown);
    }
    if (pDllMgr != pInfo->m_pDllMgr) {
        pDllMgr->Free();
        delete pDllMgr;
    }
    m_dwTime = 0;
    m_byWeather = 0;
    m_dwNextWeatherTime = 0;
    m_byWindDir.m_byValue = 10;
    m_byWindStrength.m_byValue = 0;
    const FixFleet* pPlayerFixFleet = GetFixFleet(fn_1400f3db0(pInfo->m_nScenario));
    if (pPlayerFixFleet->town.m_byValue != 0x62) {
        const FixTown* pPlayerFixTown = GetFixTown(FromByteTown(&pPlayerFixFleet->town.m_byValue));
        const FixCulture* pFixCulture = GetFixCulture(FromByteCulture(&pPlayerFixTown->region.m_byValue));
        m_byPlayerSeaArea = pFixCulture->seaArea;
    } else {
        m_byPlayerSeaArea = ToByteSeaArea(GetSeaAreaFromPos(*(const POINT*)&pPlayerFixFleet->pos));
    }
}

// FUNCTION: DK4HD 0x1402aed10
static void SetFixFleet(int nID, const FixFleet* pFix) {
    g_aFixFleet[nID] = *pFix;
}

// FUNCTION: DK4HD 0x1402aed50
static void SetFixTown(int nID, const FixTown* pFix) {
    g_aFixTown[nID] = *pFix;
    lstrcpyA(g_aFixTown[nID].name, pFix->name);
}

// ---------------------------------------------------------------------------
// Zodiac helpers
// ---------------------------------------------------------------------------

// FUNCTION: DK4HD 0x1402aee80
int GetZodiacAbility(int nZodiac, int nAbility) {
    return g_anZodiacAbility[nZodiac][nAbility];
}

// FUNCTION: DK4HD 0x1402aeec0
int SZodiac::GetAbility(int nAbility) const {
    if (nAbility >= 0 && nAbility < 6) {
        return anAbility[nAbility];
    }
    return 0;
}

// FUNCTION: DK4HD 0x1402aef00
int GetZodiacFromDate(int nMonth, int nDay) {
    if (nDay < g_anZodiacBoundaryDay[nMonth]) {
        return nMonth;
    }
    if (nMonth < 11) {
        return nMonth + 1;
    } else {
        return 0;
    }
}
