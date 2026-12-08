#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"
#include "Village.h"

class CSaveDataFile;
class COceanMapData;
class CTown;
class CItem;
class CPerson;
class CFleet;
class CFleetElement;
class CForce;
class CShip;
struct SGameSeed;

enum EMobileFleet {
    MOBILEFLEET_MIN = 0,
    NUM_MOBILEFLEET = 4,
};

enum EMobileShip {
    MOBILESHIP_MIN     = 0,
    NUM_MOBILESHIP     = 0x14,
    INVALID_MOBILESHIP = 0x15,
};

enum EShell {
    SHELL_MIN = 0,
    NUM_SHELL = 0x64,
};

enum ESkill {
    SKILL_MIN = 0,
    NUM_SKILL = 10,
};

enum EFleet {
    FLEET_MIN     = 0,
    NUM_FLEET     = 0x45,
    INVALID_FLEET = 0x46,
};

enum EShip {
    SHIP_MIN     = 0,
    NUM_SHIP     = 0xCF,
    INVALID_SHIP = 0xD0,
};

enum ETown {
    TOWN_MIN     = 0,
    NUM_TOWN     = 0x61,
    INVALID_TOWN = 0x62,
};

enum EItem {
    ITEM_MIN     = 0,
    NUM_ITEM     = 0xE7,
    INVALID_ITEM = 0xE8,
};

struct SPoint2D {
    int x;
    int y;
};
static_assert(sizeof(SPoint2D) == 8, "SPoint2D size must be 8");

struct CCrustPos;

void AddWorldPos(SPoint2D* pPos, const SPoint2D& rDelta);              // 0x14013f740
SPoint2D GetWorldDelta(const SPoint2D& rPosA, const SPoint2D& rPosB);  // 0x140140140
int VecWorldLengthSq(const SPoint2D& rVec);                            // 0x140140300

struct SWorldPos {
    int x;
    int y;

    SWorldPos& operator=(const CCrustPos& rPt); // 0x1400ea5c0 (Fleet.cpp)
    SPoint ToCrustPos() const;                  // 0x140149a00
};
static_assert(sizeof(SWorldPos) == 8, "SWorldPos size must be 8");

class CAngle {
public:
    CAngle() = default;
    CAngle(int nAngle);

    int Get() const; // 0x1400b2b70

    uint8_t m_byAngle;
};
static_assert(sizeof(CAngle) == 1, "CAngle size must be 1");

CAngle VectorToAngle(const SPoint2D& rVec); // 0x140140550

struct SLocus {
    uint8_t   m_byAngle; // +0x00
    uint8_t   m_pad01[3];
    SWorldPos m_Pos;     // +0x04..+0x0B
};
static_assert(sizeof(SLocus) == 0x0C, "SLocus size must be 0x0C");

struct SByteFleet {
    uint8_t m_byVal;
    EFleet Get() const; // 0x140149830
};
static_assert(sizeof(SByteFleet) == 1, "SByteFleet size must be 1");

struct SByteMobileFleet {
    uint8_t m_byVal;
    EMobileFleet Get() const; // 0x14014b670
};
static_assert(sizeof(SByteMobileFleet) == 1, "SByteMobileFleet size must be 1");

struct SByteMobileShip {
    uint8_t m_byVal;
    EMobileShip Get() const; // 0x14014b690
};
static_assert(sizeof(SByteMobileShip) == 1, "SByteMobileShip size must be 1");

struct SByteMode {
    uint8_t m_byVal;
    int Get() const; // 0x14014b720
};
static_assert(sizeof(SByteMode) == 1, "SByteMode size must be 1");

struct SByteShip {
    uint8_t m_byVal;
    EShip Get() const; // 0x14014ca60
};
static_assert(sizeof(SByteShip) == 1, "SByteShip size must be 1");

struct SByteTown {
    uint8_t m_byVal;
    ETown Get() const; // 0x14014cb20
};
static_assert(sizeof(SByteTown) == 1, "SByteTown size must be 1");

struct SWordCrew {
    uint16_t m_wVal;
    int Get() const; // 0x14014cac0
};
static_assert(sizeof(SWordCrew) == 2, "SWordCrew size must be 2");

struct SWordDurability {
    uint16_t m_wVal;
    int Get() const; // 0x14014cb00
};
static_assert(sizeof(SWordDurability) == 2, "SWordDurability size must be 2");

struct CBitFlags8 {
    uint8_t m_byFlags;

    static uint8_t BitMask(int nBit);     // 0x14014b6d0
    int GetFlag(int nBit) const;          // 0x14014a030
    void SetFlag(int nBit, BOOL bVal);    // 0x14014c780
};
static_assert(sizeof(CBitFlags8) == 1, "CBitFlags8 size must be 1");

class CSaveObject : public CObject {
public:
    virtual void Init(SGameSeed* pInfo) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
};
static_assert(sizeof(CSaveObject) == 8, "CSaveObject size must be 8");

class CShipBase {
public:
    virtual ~CShipBase();
    virtual int IsValid() const = 0;
    virtual const char* GetName() const = 0;
    virtual int GetShipTypeID() const = 0;
    virtual int GetPrice() const = 0;
    virtual uint8_t GetMastFlags(int nIdx) const = 0;
    virtual uint16_t GetEquipFlags() const = 0;
    virtual int GetCabinKind(int nIdx) const = 0;
    virtual int GetGunType() const = 0;
    virtual int GetFigureHead() const = 0;
    virtual int GetDurability() const = 0;
    virtual int GetCrew() const = 0;

    int GetMinCrew() const;            // 0x14023f3e0
    int GetMaxCrew() const;            // 0x14023f260
    int GetMaxDurability() const;      // 0x14023f2e0
    int GetCabinCount(int nIdx) const; // 0x14023e530
};

class CShipObject : public CShipBase {
public:
    virtual ~CShipObject();
    virtual int GetShipTypeID() const;
    virtual int GetPrice() const;
    virtual uint8_t GetMastFlags(int nIdx) const;
    virtual uint16_t GetEquipFlags() const;
    virtual int GetCabinKind(int nIdx) const;
    virtual int GetGunType() const;
    virtual int GetFigureHead() const;
    virtual int GetV12() const;
    virtual int GetV13() const;
    virtual void SetDurability(int nDur);
    virtual void ClearShip();
    virtual void SetCrew(int nCrew);
    virtual EShip GetShipID() const;

    CShip* GetShip() const;          // 0x14023f760
};
static_assert(sizeof(CShipObject) == 8, "CShipObject size must be 8");

class CBattleGun;
class CMobileShip;
class CShell;
struct SMobileFleet;

class CBattleGun : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);            // 0x14014a860
    virtual int Save(CSaveDataFile* pFile) const;   // 0x14014bc40
    virtual int Load(CSaveDataFile* pFile);         // 0x14014afc0

    BOOL CanFire() const;                           // 0x140149420
    void Clear();                                   // 0x140149480
    CMobileShip* GetMobileShip() const;             // 0x140149f30
    EMobileShip GetMobileShipID() const;            // 0x14014a090
    BOOL IsActive() const;                          // 0x14014ade0
    void ResetReload();                             // 0x14014b8b0
    void SetFired(const CAngle& rAngle);            // 0x14014c6b0
    void SetReloadMax();                            // 0x14014c890
    void Update();                                  // 0x14014cb60

    uint16_t m_wReloadCount; // +0x08
    uint16_t m_wReloadMax;   // +0x0A
    BOOL     m_bFired;       // +0x0C
    CAngle   m_Angle;        // +0x10
    uint8_t  m_pad11[7];     // +0x11..+0x17
};
static_assert(sizeof(CBattleGun) == 0x18, "CBattleGun size must be 0x18");
static_assert(offsetof(CBattleGun, m_wReloadCount) == 0x08, "CBattleGun::m_wReloadCount");
static_assert(offsetof(CBattleGun, m_wReloadMax) == 0x0A, "CBattleGun::m_wReloadMax");
static_assert(offsetof(CBattleGun, m_bFired) == 0x0C, "CBattleGun::m_bFired");
static_assert(offsetof(CBattleGun, m_Angle) == 0x10, "CBattleGun::m_Angle");

class CMobileShip : public CShipObject, public CLocator, public CSaveObject {
public:
    virtual int IsValid() const;
    virtual const char* GetName() const;
    virtual int GetDurability() const;
    virtual int GetCrew() const;
    virtual int GetV12() const;
    virtual int GetV13() const;
    virtual void SetDurability(int nDur);           // 0x14014c580
    virtual void ClearShip();                       // 0x1401494a0
    virtual void SetCrew(int nCrew);                // 0x14014c480
    virtual EShip GetShipID() const;

    virtual SPoint GetPos() const;
    virtual int GetLocatorObject() const;

    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual int GetNameLength() const;
    virtual void Init(SGameSeed* pInfo);            // 0x14014a8b0
    virtual int Save(CSaveDataFile* pFile) const;   // 0x14014bcc0
    virtual int Load(CSaveDataFile* pFile);         // 0x14014b040

    BOOL Attach(EFleet eFleet, int nSlot);                  // 0x140148f00
    CItem* CaptureFigureHead();                             // 0x1401492e0
    BOOL Commit();                                          // 0x1401494e0
    CBattleGun* GetBattleGun() const;                       // 0x140149870
    EFleet GetFleetID() const;                              // 0x140149bd0
    EMobileShip GetID() const;                              // 0x140149d50
    SMobileFleet* GetMobileFleet() const;                   // 0x140149e80
    EMobileFleet GetMobileFleetID() const;                  // 0x140149ee0
    int GetPostAbility(int nPost, int nAbility) const;      // 0x14014a3e0
    CPerson* GetPostPerson(int nPost) const;                // 0x14014a4e0
    int GetPostSkill(int nPost, int nSkill) const;          // 0x14014a610
    void Invalidate();                                      // 0x14014a7f0
    BOOL IsActive() const;                                  // 0x14014ab10
    int GetMode() const;                                    // 0x1400f49e0 (Fleet.cpp)
    BOOL IsFlag(int nBit) const;                            // 0x14014acd0
    BOOL IsNormalShip() const;                              // 0x14014ad40
    BOOL IsPlayerSide() const;                              // 0x14014aea0
    void RestoreStats();                                    // 0x14014b900
    void ResetBattleState();                                // 0x14014bb20
    void SetFlag(int nBit, BOOL bVal);                      // 0x14014c720
    void SetAngle(CAngle cAng);                             // 0x1401b7170 (OceanScene.cpp)

    SByteShip       m_byShip;      // +0x18
    uint8_t         m_pad19[3];    // +0x19..+0x1B
    SWorldPos       m_Pos;         // +0x1C..+0x23
    uint8_t         m_byAngle;     // +0x24
    uint8_t         m_pad25;       // +0x25
    SWordDurability m_wDurability; // +0x26..+0x27
    SWordCrew       m_wCrew;       // +0x28..+0x29
    SByteMode       m_byMode;      // +0x2A
    CBitFlags8      m_Flags;       // +0x2B
    uint8_t         m_pad2C[4];    // +0x2C..+0x2F
};
static_assert(sizeof(CMobileShip) == 0x30, "CMobileShip size must be 0x30");
static_assert(offsetof(CMobileShip, m_byShip) == 0x18, "CMobileShip::m_byShip");
static_assert(offsetof(CMobileShip, m_Pos) == 0x1C, "CMobileShip::m_Pos");
static_assert(offsetof(CMobileShip, m_byAngle) == 0x24, "CMobileShip::m_byAngle");
static_assert(offsetof(CMobileShip, m_wDurability) == 0x26, "CMobileShip::m_wDurability");
static_assert(offsetof(CMobileShip, m_wCrew) == 0x28, "CMobileShip::m_wCrew");
static_assert(offsetof(CMobileShip, m_byMode) == 0x2A, "CMobileShip::m_byMode");
static_assert(offsetof(CMobileShip, m_Flags) == 0x2B, "CMobileShip::m_Flags");

class CShell : public CSaveObject {
public:
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;
    virtual void Init(SGameSeed* pInfo);            // 0x14014aad0
    virtual int Save(CSaveDataFile* pFile) const;   // 0x14014c190
    virtual int Load(CSaveDataFile* pFile);         // 0x14014b510

    void Create(CBattleGun* pGun, int nDamage, SWorldPos ptStart, SWorldPos ptTarget); // 0x1401495c0
    int GetHeight() const;                          // 0x140149c20
    CMobileShip* GetMobileShip() const;             // 0x140149fd0
    EMobileShip GetMobileShipID() const;            // 0x14014a1a0
    BOOL IsFinished() const;                        // 0x14014ac00
    BOOL IsFlying() const;                          // 0x14014ac70
    BOOL IsValidShell() const;                      // 0x14014aef0
    void Clear();                                   // 0x14014c820
    void Update();                                  // 0x14014cbd0

    SByteMobileShip m_byShooter; // +0x08
    uint8_t         m_pad09[3];  // +0x09..+0x0B
    SWorldPos       m_TargetPos; // +0x0C..+0x13
    SWorldPos       m_Pos;       // +0x14..+0x1B
    SPoint2D        m_Vel;       // +0x1C..+0x23
    uint16_t        m_wTime;     // +0x24..+0x25
    uint16_t        m_wTimeMax;  // +0x26..+0x27
    uint16_t        m_wDamage;   // +0x28..+0x29
    uint8_t         m_pad2A[6];  // +0x2A..+0x2F
};
static_assert(sizeof(CShell) == 0x30, "CShell size must be 0x30");
static_assert(offsetof(CShell, m_byShooter) == 0x08, "CShell::m_byShooter");
static_assert(offsetof(CShell, m_TargetPos) == 0x0C, "CShell::m_TargetPos");
static_assert(offsetof(CShell, m_Pos) == 0x14, "CShell::m_Pos");
static_assert(offsetof(CShell, m_Vel) == 0x1C, "CShell::m_Vel");
static_assert(offsetof(CShell, m_wTime) == 0x24, "CShell::m_wTime");
static_assert(offsetof(CShell, m_wTimeMax) == 0x26, "CShell::m_wTimeMax");
static_assert(offsetof(CShell, m_wDamage) == 0x28, "CShell::m_wDamage");

class CMobileShipElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);            // 0x14014a900
    virtual int Save(CSaveDataFile* pFile) const;   // 0x14014be00
    virtual int Load(CSaveDataFile* pFile);         // 0x14014b180
    virtual int Clear();

    void AddLocus(EMobileFleet eMobileFleet, const SLocus& rLocus); // 0x1401490f0
    void AddFloatPos(const SWorldPos& rPos);                        // 0x140149200
    CBattleGun* GetBattleGun(int nIdx);                             // 0x1401498d0
    int GetBattleGunID(const CBattleGun* pGun) const;               // 0x140149900
    CTown* GetBattleTown() const;                                   // 0x140149970
    EMobileShip GetEmptyMobileShip(EMobileFleet eMobileFleet);      // 0x140149aa0
    EFleet GetFixedTargetFleet() const;                             // 0x140149b80
    const SLocus* GetLocus(EMobileFleet eMobileFleet, int nSlot) const; // 0x140149da0
    CMobileShip* GetMobileShip(EMobileShip eID);                    // 0x140149f90
    EMobileShip GetID(const CMobileShip* pShip) const;              // 0x14014a140
    CShell* GetEmptyShell();                                        // 0x14014a1f0
    EFleet GetTargetFleet(BOOL bAllowEnemy) const;                  // 0x14014a710
    BOOL IsFloatPosActive(int nIdx) const;                          // 0x14014ab90
    BOOL HasFixedTargetFleet() const;                               // 0x14014af50
    void MoveFloatPos(int nPower, COceanMapData* pMap);             // 0x14014b760
    void ResetBattleTown();                                         // 0x14014bb80
    void SetAllLocus(EMobileFleet eMobileFleet, const SLocus& rLocus); // 0x14014c2f0
    void SetBattleTown(ETown eTown);                                // 0x14014c390

    CMobileShip m_aMobileShip[NUM_MOBILESHIP]; // +0x0008..+0x03C7
    SLocus      m_aLocus[NUM_MOBILEFLEET][0x41]; // +0x03C8..+0x0FF7
    SByteTown   m_byTown;                      // +0x0FF8
    uint8_t     m_pad0FF9;                     // +0x0FF9
    uint16_t    m_wTownDurability;             // +0x0FFA..+0x0FFB
    uint8_t     m_byItemFlags;                 // +0x0FFC
    uint8_t     m_pad0FFD[3];                  // +0x0FFD..+0x0FFF
    SWorldPos   m_aFloatPos[6];                // +0x1000..+0x102F
    SByteFleet  m_byTargetFleet;               // +0x1030
    uint8_t     m_pad1031[7];                  // +0x1031..+0x1037
    CBattleGun  m_aBattleGun[0x15];            // +0x1038..+0x122F
    CShell      m_aShell[NUM_SHELL];           // +0x1230..+0x24EF
};
static_assert(sizeof(CMobileShipElement) == 0x24F0, "CMobileShipElement size must be 0x24F0");
static_assert(offsetof(CMobileShipElement, m_aMobileShip) == 0x0008, "m_aMobileShip offset");
static_assert(offsetof(CMobileShipElement, m_aLocus) == 0x03C8, "m_aLocus offset");
static_assert(offsetof(CMobileShipElement, m_byTown) == 0x0FF8, "m_byTown offset");
static_assert(offsetof(CMobileShipElement, m_wTownDurability) == 0x0FFA, "m_wTownDurability offset");
static_assert(offsetof(CMobileShipElement, m_byItemFlags) == 0x0FFC, "m_byItemFlags offset");
static_assert(offsetof(CMobileShipElement, m_aFloatPos) == 0x1000, "m_aFloatPos offset");
static_assert(offsetof(CMobileShipElement, m_byTargetFleet) == 0x1030, "m_byTargetFleet offset");
static_assert(offsetof(CMobileShipElement, m_aBattleGun) == 0x1038, "m_aBattleGun offset");
static_assert(offsetof(CMobileShipElement, m_aShell) == 0x1230, "m_aShell offset");

BOOL IsNormalShipType(int nType); // 0x14014ad90
BOOL IsValidShellID(int nID);     // 0x14014ae40
