#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Village.h"

struct SGameSeed;
struct SCalendar;
class CSaveDataFile;
class CSurface;

enum EItem {
    ITEM_MIN = 0,
    NUM_ITEM = 0xE7,
    INVALID_ITEM = 0xE8,
};

enum EItemOwnerType {
    ITEMOWNER_PLAYER = 0,
    ITEMOWNER_DEPOSIT = 1,
    ITEMOWNER_PERSON = 2,
    ITEMOWNER_SHIP = 3,
    ITEMOWNER_TOWN = 4,
    ITEMOWNER_DISCOVER = 5,
    ITEMOWNER_NONE = 6,
};

enum EPerson {
    INVALID_PERSON = 0xEC,
};

enum EShip {
    INVALID_SHIP = 0xD0,
};

enum ETown {
    INVALID_TOWN = 0x62,
};

enum ESeaArea {
    NUM_SEAAREA = 7,
};

enum ECabinKind {
    INVALID_CABINKIND = 0x18,
};

enum EFigureHead {
    INVALID_FIGUREHEAD = 0x0D,
};

enum EFleetShip {
    FLEETSHIP_MIN = 0,
    FLEETSHIP_SECOND = 1,
    NUM_FLEETSHIP = 5,
};

struct SItemOwner {
    SItemOwner(EItemOwnerType eType);
    SItemOwner(EPerson ePerson);
    SItemOwner(EShip eShip);
    SItemOwner(ETown eTown);
    virtual ~SItemOwner();

    int m_eType;  // +0x08
    int m_nID;    // +0x0C
};
static_assert(sizeof(SItemOwner) == 0x10, "SItemOwner size must be 0x10");

template <typename T>
struct TByteEnum {
    uint8_t m_byValue;
    T Get() const;
    void Set(uint8_t v) { m_byValue = v; }
};

struct CBitFlags8 {
    uint8_t m_byFlags;
    int Get(int nBit) const;
    void Set(int nBit, int bFlag);
};

class CItem : public CObject, public CLocator {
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

    int CanDiscover() const;
    int ChangeOwner(const SItemOwner& rOwner, int nEquipSlot, int bAutoEquip);
    void Discover();
    void SetDeposited(int bFlag);
    ECabinKind GetCabinKind() const;
    int GetBonus() const;
    EItem GetID() const;
    int GetKind() const;
    const char* GetKindName() const;
    SItemOwner GetOwner() const;
    uint32_t GetPrice() const;
    ETown GetShopTown() const;
    ESeaArea GetSeaArea() const;
    int GetIconIndex() const;
    int IsDiscovered() const;
    int IsDeposited() const;
    int IsFlag3() const;
    int IsOwnedByPlayer() const;
    int IsFlag5() const;
    CSurface* CreateSurface32() const;
    CSurface* CreateSurface56() const;
    void SetOwnedByPlayer(int bFlag);
    void ReleaseOwner();
    void SetDiscoverable(int bFlag);
    void SetFlag5(int bFlag);
    void SetShopTown(ETown eTown);

    char                  m_szName[25];   // +0x10..+0x28
    uint8_t               m_byKind;       // +0x29
    uint8_t               m_pad2A[2];     // +0x2A..+0x2B
    uint32_t              m_dwPrice;      // +0x2C
    SPoint                m_SearchPos;    // +0x30
    TByteEnum<ESeaArea>   m_eSeaArea;     // +0x38
    TByteEnum<ECabinKind> m_eCabinKind;   // +0x39
    TByteEnum<int>        m_byBonus;      // +0x3A
    TByteEnum<ETown>      m_eShopTown;    // +0x3B
    CBitFlags8            m_Flags;        // +0x3C
    uint8_t               m_pad3D[3];     // +0x3D..+0x3F
};
static_assert(sizeof(CItem) == 0x40, "CItem size must be 0x40");

class CItemElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual void Clear();
    virtual void Update(const SCalendar& rCal);

    EItem GetID(const CItem* pItem) const;
    CItem* GetAt(EItem eItem);
    CItem* GetItem(int nIndex);
    int GetProofPosIndex(ESeaArea eSeaArea) const;
    int CanPersonEquip(EItem eItem, EPerson ePerson);
    int IsPersonCaptainOrMain(EPerson ePerson);
    void SetupProofPositions();

    CItem              m_aItem[NUM_ITEM];       // +0x08..+0x39C7
    TByteEnum<int>     m_abyProofPos[7];        // +0x39C8..+0x39CE
    uint8_t            m_pad39CF;
};
static_assert(offsetof(CItemElement, m_abyProofPos) == 0x39C8, "m_abyProofPos offset");

EFigureHead GetFigureHeadFromItem(EItem eItem);
EItem GetItemFromFigureHead(EFigureHead eFigureHead);
const char* GetItemKindName(int nKind);
