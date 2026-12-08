#pragma once

#include <stddef.h>
#include <stdint.h>
#include "WorldData.h"

class CSaveDataFile;
class CDllManager;
class CWorldData;
class CWorld;

// Enum types with custom prefix-increment operators in World.cpp
enum EFleet { NUM_FLEET = 0x45 };
enum EFleetShip { NUM_FLEETSHIP = 5 };
enum EForce { NUM_FORCE = 0x19 };
enum EItem { NUM_ITEM = 0xE7 };
enum ERemains { NUM_REMAINS = 0x19 };
enum EBattleResult : int;
enum ESeaArea : int;
enum EMobileShip : int;
enum EPerson : int;
enum ETown : int;
enum EInfoLevel : int;

EFleet& operator++(EFleet& rVal);
EFleetShip& operator++(EFleetShip& rVal);
EForce& operator++(EForce& rVal);
EItem& operator++(EItem& rVal);
ERemains& operator++(ERemains& rVal);

// The entity classes derive from CSaveObject and the element classes from CWorldElement, with the bases'
// signatures (Init(SGameSeed*), Save const, Update(const SCalendar&)), as the owning TUs declare them.

// Compact value wrappers used across World entity getters
struct SWorldByteValA {
    uint8_t m_byValue;
    int Get() const;
};

struct SWorldByteValB {
    uint8_t m_byValue;
    int Get() const;
};

struct SWorldByteValC {
    uint8_t m_byValue;
    int Get() const;
};

struct SWorldByteValD {
    uint8_t m_byValue;
    int Get() const;
};

struct SWorldByteValE {
    uint8_t m_byValue;
    int Get() const;
};

struct SWorldByteValF {
    uint8_t m_byValue;
    int Get() const;
};

struct SWorldByteValG {
    uint8_t m_byValue;
    int Get() const;
};

struct SWorldWordValA {
    uint16_t m_wValue;
    int Get() const;
};

struct SWorldWordValB {
    uint16_t m_wValue;
    int Get() const;
};

struct SWorldWordValC {
    uint16_t m_wValue;
    int Get() const;
};

struct SWorldWordValD {
    uint16_t m_wValue;
    int Get() const;
};

struct SWorldFlagByteA {
    uint8_t m_byFlags;
    static uint8_t BitMask(int nBit);
    int GetFlag(int nBit) const;
    void SetFlag(int nBit, int bVal);
};

struct SWorldFlagByteB {
    uint8_t m_byFlags;
    static uint8_t BitMask(int nBit);
    int GetFlag(int nBit) const;
};

// Base ship interfaces (defined in DeckRemodel / ShipType / Ship)
class CShipBase {
public:
    CShipBase() noexcept;
    virtual ~CShipBase();
    virtual int IsValid() const = 0;                  // [1]
    virtual const char* GetName() const = 0;          // [2]
    virtual int GetShipTypeID() const = 0;            // [3]
    virtual int GetPrice() const = 0;                 // [4]
    virtual uint8_t GetMastFlags(int nIdx) const = 0; // [5]
    virtual uint16_t GetEquipFlags() const = 0;       // [6]
    virtual int GetCabinKind(int nIdx) const = 0;     // [7]
    virtual int GetGunType() const = 0;               // [8]
    virtual int GetFigureHead() const;                // [9] 0x14023e850 (ShipType.cpp)
    virtual int GetDurability() const = 0;            // [10]
    virtual int GetCrew() const = 0;                  // [11]

    int GetMinCrew() const;
    int GetMaxCrew() const;
};

class CShipObject : public CShipBase {
public:
    CShipObject() noexcept;
    virtual ~CShipObject();
    virtual int GetShipTypeID() const;            // [3]
    virtual int GetPrice() const;                 // [4]
    virtual uint8_t GetMastFlags(int nIdx) const; // [5]
    virtual uint16_t GetEquipFlags() const;       // [6]
    virtual int GetCabinKind(int nIdx) const;     // [7]
    virtual int GetGunType() const;               // [8]
    virtual int GetFigureHead() const;            // [9]
    virtual int GetV12() const;                   // [12]
    virtual int GetV13() const;                   // [13]
    virtual void SetDurability(int nDur) = 0;     // [14]
    virtual void ClearShip() = 0;                 // [15]
    virtual void SetCrew(int nCrew) = 0;          // [16]
    virtual int GetShipID() const = 0;            // [17]

    class CShip* GetShip() const;
};

// Sub-objects embedded in CFleet
class CFleetShip {
public:
    CFleetShip();
    virtual ~CFleetShip();
    uint8_t m_data[0x08];
};
static_assert(sizeof(CFleetShip) == 0x10, "CFleetShip size");

class CTownNavigator {
public:
    CTownNavigator();
    virtual ~CTownNavigator();
    uint8_t m_data[0x38];
};
static_assert(sizeof(CTownNavigator) == 0x40, "CTownNavigator size");

struct SWorldPos {
    SPoint ToCrustPos() const;
    uint8_t m_data[8];
};

// World entity classes
class CAdman : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_byTown;
    uint8_t m_byGoods;
    uint8_t m_pad0A[6];
};
static_assert(sizeof(CAdman) == 0x10, "CAdman size");

class CBattleGun : public CSaveObject {
public:
    CBattleGun();
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_pad08[8];
    CAngle  m_Angle;
    uint8_t m_pad11[7];
};
static_assert(sizeof(CBattleGun) == 0x18, "CBattleGun size");
static_assert(offsetof(CBattleGun, m_Angle) == 0x10, "CBattleGun::m_Angle");

class CBattleResult : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    EBattleResult GetID() const;

    uint8_t m_byForce;
    uint8_t m_pad09[7];
};
static_assert(sizeof(CBattleResult) == 0x10, "CBattleResult size");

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

    const char* m_pszName;
    uint8_t     m_pad10[0xD8];
};
static_assert(sizeof(CCulture) == 0xE8, "CCulture size");

class CPerson : public CSaveObject {
public:
    CPerson();
    ~CPerson();
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    EPerson GetID() const;
    void SetInfoLevel(EInfoLevel eLevel, int bVal);
    int IsPlayerForce() const;

    uint8_t m_pad08[0x28];
};
static_assert(sizeof(CPerson) == 0x30, "CPerson size");

class CPlayerPerson : public CPerson {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual const char* GetFirstName() const;
    virtual const char* GetFamilyName() const;
    virtual const char* GetMiddleName() const;
    virtual int GetZodiac() const;
    virtual int IsPlayer() const;

    char    m_szFirstName[17];  // +0x30
    char    m_szFamilyName[17]; // +0x41
    char    m_szMiddleName[17]; // +0x52
    uint8_t m_pad63[0x1D];      // +0x63..+0x7F
};
static_assert(sizeof(CPlayerPerson) == 0x80, "CPlayerPerson size");
static_assert(offsetof(CPlayerPerson, m_szFirstName) == 0x30, "CPlayerPerson::m_szFirstName");
static_assert(offsetof(CPlayerPerson, m_szFamilyName) == 0x41, "CPlayerPerson::m_szFamilyName");
static_assert(offsetof(CPlayerPerson, m_szMiddleName) == 0x52, "CPlayerPerson::m_szMiddleName");

class CFleet : public CSaveObject, public CLocator {
public:
    int Dissolve(int bFlag);                            // 0x1400ef0d0 (Fleet.cpp)
    int AddShip(int eShip, int eFleetShip);             // 0x1400ef810 (Fleet.cpp)
    void DetachShip(int eFleetShip, int eTown);         // 0x1400ef9c0 (Fleet.cpp)
    class CPerson* GetLeaderPerson() const;             // 0x1400f0b10 (Fleet.cpp)
    int GetTownID();                                    // 0x1400f0c30 (Fleet.cpp)
    int GetShipIDs(void* paeShip, int bSkipFlagship, int bSkipBusy); // 0x1400f2310 (Fleet.cpp)
    int GetID();                                        // 0x1400f2f20 (Fleet.cpp)
    int GetShipID(int eFleetShip) const;                // 0x1400f3300 (Fleet.cpp)
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual SPoint GetPos() const;
    virtual SPoint GetLocatePos() const;  // 0x1400f52e0 (Fleet.cpp)
    virtual int GetLocatorObject() const;

    int GetLeaderPersonId() const;
    int IsSailing() const;              // 0x1400c8c60 (EventScript.cpp)
    void SetFlag(int nBit, int bVal);   // 0x1400e7ac0 (EventSeeker.cpp)

    uint8_t        m_byCommander; // +0x10
    uint8_t        m_pad11[7];    // +0x11..+0x17
    CFleetShip     m_aShip[5];   // +0x18..+0x67
    SPoint         m_Pos;         // +0x68..+0x6F
    uint8_t        m_pad70[0x18]; // +0x70..+0x87
    CTownNavigator m_RouteNav;         // +0x88..+0xC7
};
static_assert(sizeof(CFleet) == 0xC8, "CFleet size");
static_assert(offsetof(CFleet, m_aShip) == 0x18, "CFleet::m_aShip");
static_assert(offsetof(CFleet, m_Pos) == 0x68, "CFleet::m_Pos");
static_assert(offsetof(CFleet, m_RouteNav) == 0x88, "CFleet::m_RouteNav");

class CPlayerFleetData : public CSaveObject {
public:
    CPlayerFleetData();
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    void SetSeaArea(ESeaArea eArea);

    uint8_t m_byUnk08;
    CAngle  m_cSailAngle;
    uint8_t m_pad0A[0x12E]; // +0x0A..+0x137 (the class ends at +0x134, padded to 8)
};
static_assert(sizeof(CPlayerFleetData) == 0x138, "CPlayerFleetData size");
static_assert(offsetof(CPlayerFleetData, m_cSailAngle) == 0x09, "CPlayerFleetData::m_cSailAngle");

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
    CPerson* GetLeader() const;
    void UpdatePolicy();

    uint8_t m_byLeader;
    uint8_t m_byKind;
    uint8_t m_byHomeTown;
    uint8_t m_pad0B[0x4D];
};
static_assert(sizeof(CForce) == 0x58, "CForce size");

class CForceFailure : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    ESeaArea GetID() const;

    uint8_t m_byForce;
    uint8_t m_pad09[7];
};
static_assert(sizeof(CForceFailure) == 0x10, "CForceFailure size");

struct SItemOwner {
    SItemOwner(EPerson ePerson);
    virtual ~SItemOwner();
    int m_eType;
    int m_nID;
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size");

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
    SItemOwner GetOwner() const;
    int ChangeOwner(const SItemOwner& rOwner, int nArg2, int nArg3);

    uint8_t m_pad10[0x20];
    SPoint  m_SearchPos; // +0x30
    uint8_t m_pad38[8];
};
static_assert(sizeof(CItem) == 0x40, "CItem size");
static_assert(offsetof(CItem, m_SearchPos) == 0x30, "CItem::m_SearchPos");

class CMobileShip : public CShipObject, public CLocator, public CSaveObject {
public:
    virtual int IsValid() const;
    virtual const char* GetName() const;
    virtual int GetDurability() const;
    virtual int GetCrew() const;
    virtual int GetV12() const;
    virtual int GetV13() const;
    virtual void SetDurability(int nDur);
    virtual void ClearShip();
    virtual void SetCrew(int nCrew);
    virtual int GetShipID() const;

    virtual SPoint GetPos() const;
    virtual int GetLocatorObject() const;

    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual int GetNameLength() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    EMobileShip GetID() const;

    SWorldByteValF m_byShip;     // +0x18
    uint8_t        m_pad19[3];   // +0x19..+0x1B
    SWorldPos      m_Pos;        // +0x1C..+0x23
    uint8_t        m_pad24[2];   // +0x24..+0x25
    SWorldWordValD m_wUnk26;     // +0x26..+0x27
    SWorldWordValB m_wUnk28;     // +0x28..+0x29
    uint8_t        m_pad2A[6];   // +0x2A..+0x2F
};
static_assert(sizeof(CMobileShip) == 0x30, "CMobileShip size");
static_assert(offsetof(CMobileShip, m_byShip) == 0x18, "CMobileShip::m_byShip");
static_assert(offsetof(CMobileShip, m_Pos) == 0x1C, "CMobileShip::m_Pos");
static_assert(offsetof(CMobileShip, m_wUnk26) == 0x26, "CMobileShip::m_wUnk26");
static_assert(offsetof(CMobileShip, m_wUnk28) == 0x28, "CMobileShip::m_wUnk28");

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
    int IsFlag0Set() const;

    uint8_t m_pad08[8];
};
static_assert(sizeof(CRemains) == 0x10, "CRemains size");

class CRequest : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_byUnk08;
    uint8_t m_byKind;
    uint8_t m_pad0A[0x0E];
};
static_assert(sizeof(CRequest) == 0x18, "CRequest size");

class CScheme : public CSaveObject {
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

    uint8_t m_byKind;
    uint8_t m_pad09[0x0F];
};
static_assert(sizeof(CScheme) == 0x18, "CScheme size");

class CShell : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    uint8_t m_pad08[0x28];
};
static_assert(sizeof(CShell) == 0x30, "CShell size");

class CShip : public CShipObject, public CSaveObject {
public:
    CShip() noexcept;
    virtual ~CShip();
    virtual int IsValid() const;
    virtual const char* GetName() const;
    virtual int GetDurability() const;
    virtual int GetCrew() const;
    virtual void SetDurability(int nDur);
    virtual void ClearShip();
    virtual void SetCrew(int nCrew);
    virtual int GetShipID() const;

    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual int GetNameLength() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetID() const;
    int BuildCopy(int nFixShipID, int nTown);
    void SetCaptainId(int nVal);
    int IsPlayerShip() const;

    uint8_t m_pad10[0x70];
};
static_assert(sizeof(CShip) == 0x80, "CShip size");

class CShipType : public CShipBase, public CSaveObject {
public:
    virtual int IsValid() const;
    virtual const char* GetName() const;
    virtual int GetShipTypeID() const;
    virtual int GetPrice() const;
    virtual uint8_t GetMastFlags(int nIdx) const;
    virtual uint16_t GetEquipFlags() const;
    virtual int GetCabinKind(int nIdx) const;
    virtual int GetGunType() const;
    // GetFigureHead: CShipBase's (0x14023e850)
    virtual int GetDurability() const;
    virtual int GetCrew() const;

    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual int GetNameLength() const;
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetID() const;

    const char*    m_pszName;      // +0x10
    uint8_t        m_pad18[2];     // +0x18..+0x19
    SWorldWordValD m_wBaseDurability;       // +0x1A..+0x1B
    int            m_nPrice;       // +0x1C..+0x1F
    uint8_t        m_abyMastFlags[4]; // +0x20..+0x22 per mast, +0x23 padding
    uint16_t       m_wEquipFlags;  // +0x24..+0x25
    SWorldByteValA m_aCabinKind[31];   // +0x26..+0x44
    SWorldByteValC m_byGunType;      // +0x45
    uint8_t        m_pad46[10];    // +0x46..+0x4F
};
static_assert(sizeof(CShipType) == 0x50, "CShipType size");
static_assert(offsetof(CShipType, m_wBaseDurability) == 0x1A, "CShipType::m_wBaseDurability");
static_assert(offsetof(CShipType, m_nPrice) == 0x1C, "CShipType::m_nPrice");
static_assert(offsetof(CShipType, m_wEquipFlags) == 0x24, "CShipType::m_wEquipFlags");
static_assert(offsetof(CShipType, m_aCabinKind) == 0x26, "CShipType::m_aCabinKind");
static_assert(offsetof(CShipType, m_byGunType) == 0x45, "CShipType::m_byGunType");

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
    virtual SPoint GetHarbourPos() const;  // 0x14025ffc0 (Town.cpp)
    virtual int GetLocatorObject() const;

    ETown GetID() const;
    int IsExists() const;
    void SetDiscovered(int bVisited);

    uint8_t m_pad10[0x68];
};
static_assert(sizeof(CTown) == 0x78, "CTown size");

class CTradingItem : public CObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    int GetID() const;

    const char* m_pszName;
    uint8_t     m_pad10[0x30];
};
static_assert(sizeof(CTradingItem) == 0x40, "CTradingItem size");

// 14 World Element containers (bases of CWorld alongside CWorldData)
class CFleetElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    CPlayerFleetData* GetPlayerFleet();
    CFleet* Get(int eFleet);
    CFleet* GetPlayerFleetRaw();        // 0x14009bd40 (DeckPersonnel.cpp)

    CFleet           m_aFleet[0x45];      // +0x0008..+0x35EF
    uint8_t          m_pad35F0[0x10];     // +0x35F0..+0x35FF
    CPlayerFleetData m_PlayerData;   // +0x3600..+0x3737
    uint8_t          m_pad3738[0x90];    // +0x3738..+0x37C7 the six local fleets (Fleet.h m_aLocalFleet)
};
static_assert(sizeof(CFleetElement) == 0x37C8, "CFleetElement size");
static_assert(offsetof(CFleetElement, m_PlayerData) == 0x3600, "CFleetElement::m_PlayerData");

class CMobileShipElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();

    CMobileShip m_aMobileShip[0x14]; // +0x0008..+0x03C7
    uint8_t     m_pad03C8[0xC70];    // +0x03C8..+0x1037
    CBattleGun  m_aBattleGun[0x15];  // +0x1038..+0x122F
    CShell      m_aShell[0x64];      // +0x1230..+0x24EF
};
static_assert(sizeof(CMobileShipElement) == 0x24F0, "CMobileShipElement size");
static_assert(offsetof(CMobileShipElement, m_aBattleGun) == 0x1038, "CMobileShipElement::m_aBattleGun");
static_assert(offsetof(CMobileShipElement, m_aShell) == 0x1230, "CMobileShipElement::m_aShell");

class CItemElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    CItem* GetItem(int eItem);

    CItem m_aItem[0xE7]; // +0x0008..+0x39C7
    uint8_t m_pad39C8[8];
};
static_assert(sizeof(CItemElement) == 0x39D0, "CItemElement size");

class CPersonElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    CPerson* GetPerson(int ePerson);

    CPerson       m_aPerson[0xEB]; // +0x0008..+0x2C17
    CPlayerPerson m_PlayerPerson;  // +0x2C18..+0x2C97
};
static_assert(sizeof(CPersonElement) == 0x2C98, "CPersonElement size");
static_assert(offsetof(CPersonElement, m_PlayerPerson) == 0x2C18, "CPersonElement::m_PlayerPerson");

class CTownElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    CTown* GetTown(int eTown);

    CTown  m_aTown[0x61]; // +0x0008..+0x2D7F
    CAdman m_Adman;       // +0x2D80..+0x2D8F
};
static_assert(sizeof(CTownElement) == 0x2D90, "CTownElement size");
static_assert(offsetof(CTownElement, m_Adman) == 0x2D80, "CTownElement::m_Adman");

class CRemainsElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();

    CRemains m_aRemains[0x19]; // +0x0008..+0x0197
};
static_assert(sizeof(CRemainsElement) == 0x198, "CRemainsElement size");

class CForceElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    CForce* Get(int eForce);

    CForce        m_aForce[0x19];       // +0x0008..+0x089F
    CForceFailure m_aForceFailure[7];   // +0x08A0..+0x090F
    CBattleResult m_aBattleResult[5];   // +0x0910..+0x095F
};
static_assert(sizeof(CForceElement) == 0x960, "CForceElement size");
static_assert(offsetof(CForceElement, m_aForceFailure) == 0x8A0, "CForceElement::m_aForceFailure");
static_assert(offsetof(CForceElement, m_aBattleResult) == 0x910, "CForceElement::m_aBattleResult");

class CShipTypeElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();

    CShipType m_aShipType[0x27]; // +0x0008..+0x0C37
};
static_assert(sizeof(CShipTypeElement) == 0xC38, "CShipTypeElement size");

class CShipElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();

    CShip* GetShip(int eShip);

    CShip   m_aShip[0xCF]; // +0x0008..+0x6787
    uint8_t m_pad6788[8];
};
static_assert(sizeof(CShipElement) == 0x6790, "CShipElement size");

class CCultureElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();

    CCulture m_aCulture[0x15]; // +0x0008..+0x130F
};
static_assert(sizeof(CCultureElement) == 0x1310, "CCultureElement size");

class CSchemeElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    CScheme m_aScheme[0x18]; // +0x0008..+0x0247
};
static_assert(sizeof(CSchemeElement) == 0x248, "CSchemeElement size");

class CTradingItemElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    void UpdateGoldRoadRewards(const SCalendar* pCal);

    CTradingItem m_aTradingItem[0x69]; // +0x0008..+0x1A47
    uint8_t      m_pad1A48[8];
};
static_assert(sizeof(CTradingItemElement) == 0x1A50, "CTradingItemElement size");

class CRequestElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Clear();
    virtual void Update(const SCalendar& rCal);

    CRequest m_aRequest[0x46]; // +0x0008..+0x0697
};
static_assert(sizeof(CRequestElement) == 0x698, "CRequestElement size");

// Master 15-way MI world container
class CWorld :
    public CWorldData,
    public CFleetElement,
    public CMobileShipElement,
    public CItemElement,
    public CPersonElement,
    public CTownElement,
    public CRemainsElement,
    public CForceElement,
    public CShipTypeElement,
    public CShipElement,
    public CCultureElement,
    public CSchemeElement,
    public CTradingItemElement,
    public CVillageElement,
    public CRequestElement
{
public:
    CWorld();
    virtual ~CWorld();

    virtual void Init(SGameSeed* pInfo);
    virtual int Load(CSaveDataFile* pFile);

    int SaveWorld(CSaveDataFile* pFile) const;

    int AdvanceTick();
    void Update();
    void UpdateIfTickZero();
};
static_assert(sizeof(CWorld) == 0x1A5E0, "CWorld size must be 0x1A5E0");

// The system save data (savedata.dk4; SaveDataFile.h has the full class): its discovery flags
class CSystemData {
public:
    int HasItem(int eItem) const;                // 0x140112200 (Dk4Game.cpp)
    void SetObtained(EItem eItem);               // 0x140128e70 (Item.cpp)
    int IsRemainsDiscovered(int eRemains) const; // 0x1402a8850
    void SetRemainsDiscovered(int eRemains);     // 0x1402aac60
    void UpdateDiscoveries();                    // 0x1402ab060

    uint8_t m_pad00[0x34];
    uint8_t m_abRemainsFlags[4]; // +0x34 (25 remains)
};

// Global world instance & element accessors
extern SCalendar g_Calendar;
extern CWorld g_World;

int AdvanceWorld();
int GetWorldDllID(int nScenario);
int IsValidShellID(int nID);

CCultureElement* GetCultureElement();
CFleetElement* GetFleetElement();
CForceElement* GetForceElement();
CItemElement* GetItemElement();
CMobileShipElement* GetMobileShipElement();
CPersonElement* GetPersonElement();
CRemainsElement* GetRemainsElement();
CRequestElement* GetRequestElement();
CSchemeElement* GetSchemeElement();
CShipElement* GetShipElement();
CShipTypeElement* GetShipTypeElement();
CTownElement* GetTownElement();
CTradingItemElement* GetTradingItemElement();
CVillageElement* GetVillageElement();
CWorldData* GetWorldData();
