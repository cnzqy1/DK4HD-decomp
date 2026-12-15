#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/Surface.h"

class CSaveDataFile;
class CShip;
class CShipElement;
class CShipType;
class CShipTypeElement;
class CMobileShip;
struct SGameSeed;

enum EShipCabin {
    SHIPCABIN_MIN = 0,
    NUM_SHIPCABIN = 0x1F,
};

enum EShipMast {
    SHIPMAST_MIN = 0,
    NUM_SHIPMAST = 3,
};

enum EShipType {
    SHIPTYPE_MIN     = 0,
    NUM_SHIPTYPE     = 0x27,
    INVALID_SHIPTYPE = 0x28,
};

EShipCabin& operator++(EShipCabin& rVal); // 0x14023fcd0
EShipMast& operator++(EShipMast& rVal);   // 0x14023fd00
EShipType& operator++(EShipType& rVal);   // 0x140240400

struct SShipEquipFlags {
    uint16_t m_wFlags;

    static uint16_t BitMask(int nBit); // 0x14023dff0
    int IsFlag(int nBit) const;        // 0x14023e2a0
};
static_assert(sizeof(SShipEquipFlags) == 2, "SShipEquipFlags size");

struct SShipMastFlags {
    uint8_t m_byFlags;

    static uint8_t BitMask(int nBit); // 0x14023ff90
    int IsFlag(int nBit) const;       // 0x14023ef80
};
static_assert(sizeof(SShipMastFlags) == 1, "SShipMastFlags size");

struct SShipAreaFlags {
    uint8_t m_byFlags;

    static uint8_t BitMask(int nBit); // 0x1402406d0
    int IsFlag(int nBit) const; // 0x140240250
};
static_assert(sizeof(SShipAreaFlags) == 1, "SShipAreaFlags size");

struct SShipWordVal {
    uint16_t m_wVal;

    int Get() const; // 0x1402401c0
};
static_assert(sizeof(SShipWordVal) == 2, "SShipWordVal size");

struct SShipByteVal {
    uint8_t m_byVal;

    int Get() const; // 0x1402401e0
};
static_assert(sizeof(SShipByteVal) == 1, "SShipByteVal size");

class CObject {
public:
    virtual int GetObjectType() const = 0;
    virtual int GetObjectID() const = 0;
    virtual const char* GetName() const = 0;
    virtual int GetNameLength() const = 0;
    virtual int IsValid() const = 0;
};

class CSaveObject : public CObject {
public:
    virtual void Init(SGameSeed* pSeed) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
};

class CWorldElement {
public:
    virtual void Init(SGameSeed* pSeed) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
    virtual int Clear() = 0;
    virtual void Update(const void* pCal) = 0;
};

class CShipBase {
public:
    virtual ~CShipBase();
    virtual BOOL IsValid() const = 0;
    virtual const char* GetName() const = 0;
    virtual int GetShipTypeID() const = 0;
    virtual int GetPrice() const = 0;
    virtual uint8_t GetMastFlags(int nMast) const = 0;
    virtual uint16_t GetEquipFlags() const = 0;
    virtual int GetCabinKind(int nCabin) const = 0;
    virtual int GetGunType() const = 0;
    virtual int GetFigureHead() const;  // 0x14023e850
    virtual int GetDurability() const = 0;
    virtual int GetCrew() const = 0;

    BOOL CanInstallCabin(int eCabinKind, int nSlot) const; // 0x14023e040
    int GetRowSpeed() const;                               // 0x14023e220
    int GetEquipBack() const;                              // 0x14023e380
    int GetBaseDurability() const;                         // 0x14023e400
    int GetCabinCount(int eCabinKind) const;               // 0x14023e530
    int GetHullWeight() const;                             // 0x14023e650
    int GetSquareSailPower(int nMast) const;               // 0x14023e790
    int GetEquipFront() const;                             // 0x14023e8e0
    int GetGrade() const;                                  // 0x14023e980
    int GetExtraCrewCapacity() const;                      // 0x14023ea50
    int GetGunAttack() const;                              // 0x14023eb00
    int GetGunCount() const;                               // 0x14023eb80
    int GetGunPowerUnit() const;                           // 0x14023ec20
    int GetGunCrew() const;                                // 0x14023edb0
    int GetGunCountMax() const;                            // 0x14023ee60
    int GetMastCount() const;                              // 0x14023f060
    int GetMainSquareSpeed() const;                        // 0x14023f100
    int GetMainLateenSpeed() const;                        // 0x14023f1b0
    int GetMaxCrew() const;                                // 0x14023f260
    int GetMaxDurability() const;                          // 0x14023f2e0
    int GetMinCrew() const;                                // 0x14023f3e0
    int GetRowCrew() const;                                // 0x14023f520
    int IsLateenMast(int nMast) const;                     // 0x14023f570
    int GetSailCrew() const;                               // 0x14023f610
    CShipType* GetShipType() const;                        // 0x14023f930
    int GetSpeed() const;                                  // 0x14023fa10
    int GetSubSquareSpeed() const;                         // 0x14023fa60
    int GetSubLateenSpeed() const;                         // 0x14023faf0
    int GetLateenSailPower(int nMast) const;               // 0x14023fb80
    int GetTotalSailSpeed() const;                         // 0x14023fc40
    BOOL HasEquip(int eEquip) const;                       // 0x14023fd30
    BOOL HasMast(int nMast) const;                         // 0x14023fdb0
    BOOL HasSquareTop(int nMast) const;                    // 0x14023fe50
    BOOL HasLateenTop(int nMast) const;                    // 0x14023fef0
    CSurface* MakeStillSurface() const;                    // 0x14023ffe0
};
static_assert(sizeof(CShipBase) == 8, "CShipBase size");

class CShipObject : public CShipBase {
public:
    virtual int GetShipTypeID() const;                  // 0x14023f990
    virtual int GetPrice() const;                       // 0x14023f480
    virtual uint8_t GetMastFlags(int nMast) const; // 0x14023efe0
    virtual uint16_t GetEquipFlags() const;        // 0x14023e300
    virtual int GetCabinKind(int nCabin) const;         // 0x14023e4b0
    virtual int GetGunType() const;                     // 0x14023ed30
    virtual int GetFigureHead() const;                  // 0x14023e860
    virtual int GetV12() const = 0;
    virtual int GetV13() const = 0;
    virtual void SetDurability(int nDur) = 0;
    virtual void ClearShip() = 0;
    virtual void SetCrew(int nCrew) = 0;
    virtual int GetShipID() const = 0;

    void AddCrew(int nDelta);       // 0x14023de30
    void AddDurability(int nDelta); // 0x14023df50
    CShip* GetShip() const;         // 0x14023f760
};
static_assert(sizeof(CShipObject) == 8, "CShipObject size");

class CShipType : public CShipBase, public CSaveObject {
public:
    virtual BOOL IsValid() const;
    virtual const char* GetName() const;
    virtual int GetShipTypeID() const;
    virtual int GetPrice() const;
    virtual uint8_t GetMastFlags(int nMast) const;
    virtual uint16_t GetEquipFlags() const;
    virtual int GetCabinKind(int nCabin) const;
    virtual int GetGunType() const;
    // GetFigureHead: CShipBase's (0x14023e850)
    virtual int GetDurability() const;
    virtual int GetCrew() const;

    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual int GetNameLength() const;
    virtual void Init(SGameSeed* pSeed);
    virtual int Save(CSaveDataFile* pFile) const; // 0x1402405d0
    virtual int Load(CSaveDataFile* pFile);       // 0x1402404d0

    int GetBaseDurability() const; // 0x14023e460
    int GetGrade() const;          // 0x14023e9e0
    int GetID() const;             // 0x140240200
    BOOL IsInArea(int eArea) const;

    const char*    m_pszName;         // +0x10
    SShipByteVal   m_byGrade;         // +0x18
    uint8_t        m_pad19;           // +0x19
    SShipWordVal   m_wBaseDurability; // +0x1A
    int            m_nPrice;          // +0x1C
    uint8_t        m_pad20[0x28];     // +0x20..+0x47
    SShipAreaFlags m_AreaFlags;       // +0x48
    uint8_t        m_pad49[7];        // +0x49..+0x4F
};
static_assert(sizeof(CShipType) == 0x50, "CShipType size");
static_assert(offsetof(CShipType, m_byGrade) == 0x18, "CShipType::m_byGrade");
static_assert(offsetof(CShipType, m_wBaseDurability) == 0x1A, "CShipType::m_wBaseDurability");
static_assert(offsetof(CShipType, m_AreaFlags) == 0x48, "CShipType::m_AreaFlags");

class CShipTypeElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pSeed);          // 0x140240430
    virtual int Save(CSaveDataFile* pFile) const; // 0x140240630
    virtual int Load(CSaveDataFile* pFile);       // 0x140240530
    virtual int Clear();
    virtual void Update(const void* pCal);

    CShipType* GetShipType(int eShipType);
    int GetShipTypesByArea(int eArea, int* paOut) const; // 0x1402402b0
    int GetIndex(const CShipType* pType) const;          // 0x1402403a0

    CShipType m_aShipType[0x27]; // +0x08..+0xC37
};
static_assert(sizeof(CShipTypeElement) == 0xC38, "CShipTypeElement size");

int GetCabinTypeFromGrade(int eGrade);                           // 0x14023e5e0
int GetGradeUnit(int eGrade);                                    // 0x14023ea30
int GetGunPower(int eGunType, int nGunRoomCount);                // 0x14023eaa0
int GetGunCountFromRooms(int nRooms);                            // 0x14023eb60
int GetGunUnitPower(int eGunType);                               // 0x14023ebd0
int GetGunPrice(int eGunType, int nGunRoomCount, BOOL bHalf);    // 0x14023eca0
int GetMaxCabinsFromGrade(int eGrade);                           // 0x14023ef10
uint32_t MakeShipObjectID(int eKind, int nIndex);                // 0x14023f7d0
int GetShipObjectIndex(uint32_t dwID);                           // 0x14023f870
int GetShipObjectKind(uint32_t dwID);                            // 0x14023f890
CShipObject* GetShipObject(uint32_t dwID);                       // 0x14023f8b0
