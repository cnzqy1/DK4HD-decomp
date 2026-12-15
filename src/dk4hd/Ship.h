#pragma once

#include <stddef.h>
#include <stdint.h>
#include "ShipType.h"

class CFleet;
class CPerson;
class CItem;
class CTradingItemElement;

enum EShip {
    SHIP_MIN        = 0,
    SHIP_DOCK_END   = 8,
    SHIP_PLAYER_END = 0x64,
    SHIP_NPC_END    = 0xC2,
    NUM_SHIP        = 0xCF,
    INVALID_SHIP    = 0xD0,
};

enum EShipLoad {
    SHIPLOAD_MIN = 0,
    NUM_SHIPLOAD = 5,
};

struct SShipLoad {
    uint8_t m_byTradingItem; // +0x00
    uint8_t m_byRank;        // +0x01
    uint8_t m_byTown;        // +0x02
    uint8_t m_pad03;         // +0x03
    int32_t m_nPrice;        // +0x04

    void Clear();                                                  // 0x1400fce60
    int GetTradingItem() const;                                    // 0x1400f5010
    int GetRank()  const;                                          // 0x1400f4f80
    int IsValid() const;                                           // 0x1400f89b0
    int GetPrice() const;                                          // 0x1401ea990
    void Set(int eTradingItem, int nRank, int eTown, int nPrice);  // 0x1400fe8b0

    BOOL IsZeroPrice() const;                  // 0x140230860
    BOOL IsSpecial() const;                    // 0x1402308c0
    void CopyFrom(const SShipLoad* pSrc);      // 0x140231a20
};
static_assert(sizeof(SShipLoad) == 0x08, "SShipLoad size");

class CShip : public CShipObject, public CSaveObject {
public:
    // CShipBase / CShipObject virtuals
    virtual BOOL IsValid() const;
    virtual const char* GetName() const;
    virtual int GetShipTypeID() const;
    virtual int GetPrice() const;                     // 0x1402301b0
    virtual uint8_t GetMastFlags(int nMast) const;
    virtual uint16_t GetEquipFlags() const;
    virtual int GetCabinKind(int nCabin) const;
    virtual int GetGunType() const;
    virtual int GetFigureHead() const;
    virtual int GetDurability() const;
    virtual int GetCrew() const;
    virtual int GetV12() const;
    virtual int GetV13() const;
    virtual void SetDurability(int nDur);
    virtual void ClearShip();
    virtual void SetCrew(int nCrew);
    virtual int GetShipID() const;

    // CSaveObject virtuals
    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual int GetNameLength() const;
    virtual void Init(SGameSeed* pSeed);
    virtual int Save(CSaveDataFile* pFile) const;     // 0x140231370
    virtual int Load(CSaveDataFile* pFile);           // 0x140230b30

    // External methods
    BOOL IsPlayerShip() const;                        // 0x140135510
    int GetTownID() const;                            // 0x1400a7a80
    BOOL IsCaptured() const;                          // 0x14011db30

    // Ship.cpp methods
    BOOL Build(const CShipBase* pSrc, int eTown);     // 0x14022f590
    BOOL BuildCopy(int eSrcShip, int eTown);          // 0x14022f880
    BOOL BuildFromType(int eShipType, int eTown);     // 0x14022f950
    CPerson* GetCaptain() const;                      // 0x14022fad0
    int GetCaptainID() const;                         // 0x14022fb30
    int GetFigureHeadItem() const;                    // 0x14022ff70
    int GetGunSellPrice() const;                      // 0x14022ffc0
    int GetID() const;                                // 0x140230040
    int GetLoadCount() const;                         // 0x140230090
    void Destroy();                                   // 0x140230670
    int CompactLoads();                               // 0x1402309b0
    void ReleaseToTown(int eTown);                    // 0x140231010
    int RemoveFigureHead();                           // 0x140231250
    void ClearCapturedFlag();                         // 0x140231310
    void SetEquip(int eEquip, BOOL bSet);             // 0x1402317e0
    void SetCabinKind(int nCabin, int eCabinKind);    // 0x1402318e0
    void SetLoad(int nSlot, const SShipLoad* pLoad);     // 0x140231940
    void SetLoadValues(int nSlot, int eTradingItem, int nCount, int eTown, int nPrice); // 0x1402319a0
    void SetName(const char* pszName);                // 0x140231b30
    void SetMastLateen(int nMast, int nType);         // 0x140231be0
    void SetSquareTop(int nMast, BOOL bSet);          // 0x140231c60
    void SetLateenTop(int nMast, BOOL bSet);          // 0x140231cd0
    int GetSupply(int nType) const;                   // 0x1400a82c0
    void SetCaptainId(int nPersonId);                 // 0x1400e7b20
    SShipLoad* GetLoad(int nSlot);                    // 0x1400f2fc0 (Fleet.cpp)
    void ClearLoad(int nSlot);                        // 0x1400fce10 (Fleet.cpp)

    char          m_szName[0x13];       // +0x10..+0x22
    uint8_t       m_abyMastFlags[3];    // +0x23..+0x25
    uint8_t       m_abyCabinKind[0x1F]; // +0x26..+0x44
    uint8_t       m_pad45;              // +0x45
    uint16_t      m_awSupply[2];        // +0x46..+0x49
    uint16_t      m_wDurability;        // +0x4A..+0x4B
    uint16_t      m_wCrew;              // +0x4C..+0x4D
    uint16_t      m_wEquipFlags;        // +0x4E..+0x4F
    uint8_t       m_byCaptain;          // +0x50
    uint8_t       m_byShipType;         // +0x51
    uint8_t       m_byGunType;          // +0x52
    uint8_t       m_byFigureHead;       // +0x53
    uint8_t       m_byTown;             // +0x54
    uint8_t       m_pad55[3];           // +0x55..+0x57
    SShipLoad     m_asLoad[5];          // +0x58..+0x7F
};
static_assert(sizeof(CShip) == 0x80, "CShip size");
static_assert(offsetof(CShip, m_szName) == 0x10, "CShip::m_szName");
static_assert(offsetof(CShip, m_abyMastFlags) == 0x23, "CShip::m_abyMastFlags");
static_assert(offsetof(CShip, m_abyCabinKind) == 0x26, "CShip::m_abyCabinKind");
static_assert(offsetof(CShip, m_awSupply) == 0x46, "CShip::m_awSupply");
static_assert(offsetof(CShip, m_wDurability) == 0x4A, "CShip::m_wDurability");
static_assert(offsetof(CShip, m_wCrew) == 0x4C, "CShip::m_wCrew");
static_assert(offsetof(CShip, m_wEquipFlags) == 0x4E, "CShip::m_wEquipFlags");
static_assert(offsetof(CShip, m_byCaptain) == 0x50, "CShip::m_byCaptain");
static_assert(offsetof(CShip, m_byShipType) == 0x51, "CShip::m_byShipType");
static_assert(offsetof(CShip, m_byGunType) == 0x52, "CShip::m_byGunType");
static_assert(offsetof(CShip, m_byFigureHead) == 0x53, "CShip::m_byFigureHead");
static_assert(offsetof(CShip, m_byTown) == 0x54, "CShip::m_byTown");
static_assert(offsetof(CShip, m_asLoad) == 0x58, "CShip::m_asLoad");

class CShipElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pSeed);              // 0x140230780
    virtual int Save(CSaveDataFile* pFile) const;     // 0x1402316e0
    virtual int Load(CSaveDataFile* pFile);           // 0x140230ea0
    virtual int Clear();
    virtual void Update(const void* pCal);

    CShip* GetShip(int eShip);                        // 0x1400a8150

    int GetDockedShipsByTown(int* paOut, int eTown);          // 0x14022fba0
    CShip* FindFreeShip();                                    // 0x14022fca0
    int GetNpcShipsByType(int eShipType, int* paOut);         // 0x14022fd70
    intptr_t FindShipByFigureHead(int eFigureHead);           // 0x14022fe60
    intptr_t FindShipByCaptain(int ePerson);                  // 0x1402303b0
    int GetIndex(const CShip* pShip) const;                   // 0x1402304a0
    CShip* GetShipDirect(int eShip);                          // 0x140230500
    BOOL ReleaseCapturedShipsToTown(int eTown);               // 0x140231070
    BOOL DestroyCapturedShips();                              // 0x140231150
    void ClearDockShip(int nDockSlot);                        // 0x140231340
    void SetDockShip(int nDockSlot, int eShip);               // 0x140231b80

    CShip   m_aShip[NUM_SHIP]; // +0x08..+0x6787
    uint8_t m_abyDockShip[8];  // +0x6788..+0x678F
};
static_assert(offsetof(CShipElement, m_aShip) == 0x08, "CShipElement::m_aShip");
static_assert(offsetof(CShipElement, m_abyDockShip) == 0x6788, "CShipElement::m_abyDockShip");
static_assert(sizeof(CShipElement) == 0x6790, "CShipElement size");

const char* GetSupplyName(int eSupply); // 0x140230530
