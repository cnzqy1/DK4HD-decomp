#pragma once

#include <stdint.h>
#include "Junction.h"

class CSaveDataFile;

class CObject {
public:
    CObject() noexcept;
    virtual int GetObjectType() const = 0;
    virtual int GetObjectID() const = 0;
    virtual const char* GetName() const = 0;
    virtual int GetNameLength() const = 0;
    virtual int IsValid() const = 0;
};
static_assert(sizeof(CObject) == 8, "CObject size must be 8");

enum ESeaArea;

struct SVillageArea {
    SPoint minPos;
    SPoint maxPos;
};

class CVillage : public CObject, public CLocator {
public:
    CVillage();
    virtual ~CVillage();

    virtual int GetObjectType() const;
    virtual int GetObjectID() const;
    virtual const char* GetName() const;
    virtual int GetNameLength() const;
    virtual int IsValid() const;

    virtual SPoint GetPos() const;
    virtual int GetLocatorObject() const;

    int GetAreaRect(int nIndex, SPoint* pMin, SPoint* pMax) const;
    int GetID() const;
    int IsDiscovered() const;
    void SetDiscovered(int bFlag);
    ESeaArea GetSeaArea() const;    // 0x140159580 (MpGuild.cpp)
    uint8_t GetDifficulty() const;  // 0x140158ff0 (MpGuild.cpp)

    const char*  m_pszName;      // +0x10
    SPoint       m_Pos;          // +0x18
    SVillageArea m_Area0;        // +0x20
    SVillageArea m_Area1;        // +0x30
    uint8_t      m_bySeaArea;    // +0x40
    uint8_t      m_byDifficulty; // +0x41
    uint8_t      m_pad42[6];     // +0x42..+0x47
};
static_assert(sizeof(CVillage) == 0x48, "CVillage size must be 0x48");

class CWorldElement {
public:
    CWorldElement() noexcept;
    virtual void Init(struct SGameSeed* pInfo) = 0;
    virtual int Save(CSaveDataFile* pFile) const = 0;
    virtual int Load(CSaveDataFile* pFile) = 0;
    virtual int Clear() = 0;
    virtual void Update(const struct SCalendar& rCal);
};

class CVillageElement : public CWorldElement {
public:
    CVillage* GetAt(int eVillage);
    int GetID(const CVillage* pVillage) const;
    virtual void Init(struct SGameSeed* pInfo);
    int IsDiscovered(int eVillage) const;
    virtual int Load(CSaveDataFile* pFile);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Clear();
    void SetDiscovered(int eVillage, int bFlag);

    uint32_t m_dwDiscoveredFlags; // +0x08
    uint32_t m_pad0C;             // +0x0C
};
static_assert(sizeof(CVillageElement) == 0x10, "CVillageElement size must be 0x10");

void InitVillages();
