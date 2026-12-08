#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Village.h"

class CSaveDataFile;
class CShip;
class CShipObject;
class CPerson;
struct SCompanion;
enum EFleetShip;
enum EPost;
enum ECabinKind;
enum EPerson;
enum EWeather;
enum ESkill;
enum EFleetFlag;
enum EShipCabin;
enum ESeaArea;
enum ETown;
enum EForce;
struct SGameSeed;
struct SCalendar;

// 8-byte POD point returned directly in RAX (matches CPoint/POINT ABI).
struct SPoint2D {
    int x;
    int y;
    int LengthSq() const;
};
static_assert(sizeof(SPoint2D) == 8, "SPoint2D size must be 8");

// 1-byte angle wrapper with user-defined constructors (returned via hidden sret in MSVC x64).
class CAngle {
public:
    CAngle();
    CAngle(int nAngle);
    CAngle(const SPoint2D& vec);
    CAngle operator-(int nAngle) const;
    int Get() const;

    uint8_t m_byAngle;
};
static_assert(sizeof(CAngle) == 1, "CAngle size must be 1");

// 8-byte wind struct (returned via hidden sret in MSVC x64).
struct SWind {
    int m_nDir;
    int m_nPower;
    SWind() = default;
    SWind(int d, int p) : m_nDir(d), m_nPower(p) {}
};
static_assert(sizeof(SWind) == 8, "SWind size must be 8");

struct tagPOINT;

// Coordinate wrapper classes (8B non-POD, returned via hidden sret).
struct CCrustPos {
    int x;
    int y;
    CCrustPos() = default;
    CCrustPos(const SPoint2D& pt);
    CCrustPos& operator=(const SPoint& pt);
    operator tagPOINT() const;
    SPoint GetWorldPos() const;
};
static_assert(sizeof(CCrustPos) == 8, "CCrustPos size must be 8");

struct SWorldPos {
    int x;
    int y;
    SWorldPos() = default;
    SWorldPos(const CCrustPos& pos);
    SWorldPos& operator=(const CCrustPos& pos);
};
static_assert(sizeof(SWorldPos) == 8, "SWorldPos size must be 8");

class CSaveObject : public CObject {
public:
    virtual void Init(SGameSeed* pInfo) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
};
static_assert(sizeof(CSaveObject) == 8, "CSaveObject size must be 8");
static_assert(sizeof(CWorldElement) == 8, "CWorldElement size must be 8");

class CFleetShip {
public:
    CFleetShip();
    CFleetShip(const CFleetShip& rSrc);
    virtual ~CFleetShip();
    CFleetShip& operator=(const CFleetShip& rSrc);
    int GetShipId() const; // 0x1400bf010 (Event.cpp)
    CShip* GetShip() const;              // 0x1400f4830 (Fleet.cpp)
    CShipObject* GetShipObject() const;  // 0x1400f48b0 (Fleet.cpp): the mobile ship if any, else the ship
    int IsValid() const;                 // 0x1400f8890 (Fleet.cpp)

    uint8_t m_byShip;     // +0x08 ShipID (0xD0 = empty)
    uint8_t m_byMobileShip;  // +0x09 (0x15 = none)
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size must be 0x10");

// CTownNavigator (0x40, RTTI, derives CRouteNavigator; the full class is in RouteNavigator.h). This view declares
// the methods Fleet.cpp calls over the bytes, with no constructor, destructor or virtuals: CFleet's special members
// are World.cpp's (World.h view).
class CTownNavigator {
public:
    int AdvanceRoute();                              // 0x1401f3910 (RouteNavigator.cpp)
    int Load(class CSaveDataFile *);                 // 0x1401f59e0 (RouteNavigator.cpp)
    int Save(class CSaveDataFile *) const;           // 0x1401f5f00 (RouteNavigator.cpp)
    int Search(enum ETown, enum ETown, enum EForce); // 0x1401f4200 (RouteNavigator.cpp)

    uint8_t m_pad00[0x40]; // +0x00..+0x3F (+0x08 CRouteNavigator::m_byRoute, 0xC9 = INVALID_ROUTE)
};
static_assert(sizeof(CTownNavigator) == 0x40, "CTownNavigator size must be 0x40");

struct SLocalFleet {
    int32_t m_nVal00; // +0x00
    int32_t m_nVal04; // +0x04
    int32_t m_nVal08; // +0x08
    int32_t m_nVal0C; // +0x0C
    int32_t m_nVal10; // +0x10
    int32_t m_nVal14; // +0x14

    void AddMoney(int); // 0x1400ea900 (Fleet.cpp)
};
static_assert(sizeof(SLocalFleet) == 0x18, "SLocalFleet size must be 0x18");

struct SMobileFleet {
    uint8_t m_byFleet; // +0x00
    uint8_t m_bySide;  // +0x01
    uint8_t m_byUnk02; // +0x02
    uint8_t m_byUnk03; // +0x03

    int GetFleetID() const;   // 0x1400f2100 (Fleet.cpp)
    int GetSide() const;      // 0x1400f3440 (Fleet.cpp)
    int IsValid() const;      // 0x1400f88f0 (Fleet.cpp)
    int IsPlayerSide() const; // 0x1400f9420 (Fleet.cpp)
};
static_assert(sizeof(SMobileFleet) == 4, "SMobileFleet size must be 4");

class CPlayerFleetData : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    int AddExpToFirstPost(enum EPost, unsigned int, unsigned int);
    void AddExpToLookouts(unsigned int, unsigned int);
    void AddExpToPost(enum EPost, unsigned int, unsigned int);
    int CollectMemberPairs(unsigned char, struct SCompanion *);
    void ConsumeSupply(int *);
    int GetCabinPersons(enum ECabinKind, enum EPerson *);
    int GetMastSkillSum(enum ESkill);
    enum EPerson GetPostPerson(enum EPost);
    class CPerson * GetPostPersonPtr(enum EPost);
    int GetPostSkill(enum EPost, enum ESkill, int);
    class CPerson * GetPostSpeakerPtr(enum EPost);
    unsigned int GetSeaAreaElapsedPeriods();
    enum EWeather GetWeather();
    int GetWeatherTime() const;
    void ResetCabins();
    void ResetWeather();
    void SetCabinPerson(enum EShipCabin, enum EPerson);
    void SetSeaArea(enum ESeaArea);
    void SetWeather(enum EWeather);
    int TestFlag(enum EFleetFlag);

    uint8_t m_pad08[0x130]; // +0x08..+0x137
};
static_assert(sizeof(CPlayerFleetData) == 0x138, "CPlayerFleetData size must be 0x138");

class CFleet : public CSaveObject, public CLocator {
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
    virtual SPoint GetLocatePos() const;
    virtual int GetLocatorObject() const;
    CShipObject* GetShipObject(EFleetShip); // 0x1400ba4f0 (DivideCrew.cpp): the slot's mobile ship if any, else the ship
    CShip* GetShip(EFleetShip); // 0x1400a7f00 (DeckRemodel.cpp)
    int GetLeaderPersonId() const;
    int GetFlagshipId() const;
    CAngle GetCourse() const;       // 0x1400f1100 (Fleet.cpp)
    void OnBattleEnd(int bWin);                         // 0x1400ed190 (Fleet.cpp)
    void OnTownBattleEnd(int bWin, int eTown);          // 0x1400ed560 (Fleet.cpp)
    int CompactShips();                                 // 0x1400ee370 (Fleet.cpp)
    int Dissolve(int bFlag);                            // 0x1400ef0d0 (Fleet.cpp)
    void RemoveShip(int eFleetShip);                    // 0x1400ef370 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    void DetachShip(int eFleetShip, int eTown);         // 0x1400ef9c0 (Fleet.cpp)
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    const char* GetOrderName() const;                   // 0x1400f0b70 (Fleet.cpp)
    int GetDestTown() const;                            // 0x1400f0be0 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetCrew();                                      // 0x1400f0fd0 (Fleet.cpp)
    int GetShipIDs(void* paeShip, int bSkipFlagship, int bSkipBusy); // 0x1400f2310 (Fleet.cpp)
    int GetLoadList(void* pasShipLoad);                 // 0x1400f2450 (Fleet.cpp)
    class CForce* GetForce() const;                     // 0x1400f2770 (Fleet.cpp)
    int GetForceID() const;                             // 0x1400f2b90 (Fleet.cpp)
    int GetID();                                        // 0x1400f2f20 (Fleet.cpp)
    class CMobileShip* GetMobileShip(int eFleetShip);   // 0x1400f32a0 (Fleet.cpp)
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    struct SLocalFleet* GetLocalFleet();                // 0x1400f3fc0 (Fleet.cpp)
    int GetSupplies(void* panSupply);                   // 0x1400f4b60 (Fleet.cpp)
    int GetSupplyCapacity();                            // 0x1400f4d20 (Fleet.cpp)
    int IsPlayerVassalForce() const;                    // 0x1400f9210 (Fleet.cpp)
    int IsPlayerFleet();                                // 0x1400f9270 (Fleet.cpp)
    int IsPlayerForce() const;                          // 0x1400f92e0 (Fleet.cpp)
    int IsSpecialFleet() const;                         // 0x1400f9480 (Fleet.cpp)
    void RemoveCargo(int nCount);                       // 0x1400fc230 (Fleet.cpp)
    void SetSupplies(int nFood, int nWater, int bAddCurrent); // 0x1400fed90 (Fleet.cpp)
    CShip* GetFlagShip();           // 0x14009bc20 (DeckPersonnel.cpp)
    int GetFlag(int nBit) const;    // 0x1400c4f30 (EventScript.cpp)
    int GetOrder() const;           // 0x1400c4dc0 (EventScript.cpp)
    int GetFatigue() const;         // 0x1400c54f0 (EventScript.cpp)
    int GetLastTown() const;        // 0x1400e3880 (EventUpdate.cpp)
    void SetFlag(int nBit, int bVal); // 0x1400e7ac0 (EventSeeker.cpp)

    uint8_t         m_byCommander;  // +0x10 PersonID
    uint8_t         m_pad11[7];     // +0x11..+0x17
    CFleetShip      m_aShip[5];     // +0x18..+0x67
    SPoint          m_Pos;          // +0x68..+0x6F
    uint8_t         m_byTown;       // +0x70 TownID (INVALID_TOWN 0x62 = at sea)
    uint8_t         m_byFatigue;    // +0x71 Fatigue (0..100)
    uint8_t         m_byOrder;      // +0x72 Order code
    uint8_t         m_byDestTown;   // +0x73 Destination TownID
    uint8_t         m_byCargoGoods; // +0x74 TradingItemID
    uint8_t         m_byUnk75;      // +0x75 (init 5)
    uint8_t         m_pad76[6];     // +0x76..+0x7B
    uint8_t         m_byCargoLoads; // +0x7C loads of the cargo +0x74..+0x7B (an SShipLoad) the fleet carries (init 1)
    uint8_t         m_pad7D[3];     // +0x7D..+0x7F
    uint8_t         m_byFlags;      // +0x80 Bit 0: dormant
    uint8_t         m_pad81[7];     // +0x81..+0x87
    CTownNavigator  m_RouteNav;     // +0x88..+0xC7
};
static_assert(sizeof(CFleet) == 0xC8, "CFleet size must be 0xC8");
static_assert(offsetof(CFleet, m_byCommander) == 0x10, "CFleet::m_byCommander offset");
static_assert(offsetof(CFleet, m_aShip) == 0x18, "CFleet::m_aShip offset");
static_assert(offsetof(CFleet, m_Pos) == 0x68, "CFleet::m_Pos offset");
static_assert(offsetof(CFleet, m_byTown) == 0x70, "CFleet::m_byTown offset");
static_assert(offsetof(CFleet, m_byFlags) == 0x80, "CFleet::m_byFlags offset");
static_assert(offsetof(CFleet, m_RouteNav) == 0x88, "CFleet::m_RouteNav offset");

class CFleetElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int GetElementCount() const;
    virtual void Update(const SCalendar& rCal);
    CPlayerFleetData* GetPlayerFleet();
    CFleet* Get(int);
    int GetPlayerFleetID() const;           // 0x1400f3e00 (Fleet.cpp)
    SMobileFleet* GetMobileFleet(int);      // 0x1400f3360 (Fleet.cpp)
    int GetPlayerDeckSkill(int, int);       // 0x1400f3ef0 (Fleet.cpp)
    SLocalFleet* GetLocalFleet(int);        // 0x1400f4020 (Fleet.cpp)
    CFleet* GetPlayerFleetRaw();    // 0x14009bd40 (DeckPersonnel.cpp)

    CFleet           m_aFleet[0x45];      // +0x0008..+0x35EF
    SMobileFleet     m_aMobileFleet[4];   // +0x35F0..+0x35FF
    CPlayerFleetData m_PlayerData;        // +0x3600..+0x3737
    SLocalFleet      m_aLocalFleet[6];    // +0x3738..+0x37C7
};
static_assert(sizeof(CFleetElement) == 0x37C8, "CFleetElement size must be 0x37C8");
static_assert(offsetof(CFleetElement, m_aFleet) == 0x0008, "CFleetElement::m_aFleet offset");
static_assert(offsetof(CFleetElement, m_aMobileFleet) == 0x35F0, "CFleetElement::m_aMobileFleet offset");
static_assert(offsetof(CFleetElement, m_PlayerData) == 0x3600, "CFleetElement::m_PlayerData offset");
static_assert(offsetof(CFleetElement, m_aLocalFleet) == 0x3738, "CFleetElement::m_aLocalFleet offset");
