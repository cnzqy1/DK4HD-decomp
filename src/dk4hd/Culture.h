#pragma once

#include <stdint.h>
#include "Village.h"

struct SGameSeed;
class CSaveDataFile;

enum ETradingItem {
    TRADINGITEM_MIN = 0,
    NUM_TRADINGITEM = 0x69,
};

class CCulture : public CObject {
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
    int GetOfficerCount(int nArg) const;
    int GetSeaArea() const;                                                     // 0x1400c63f0 (EventScript.cpp)
    int GetFactor(int nKind) const;                                             // 0x1402608a0 (Town.cpp)

    uint8_t  m_pad08[0x09];          // +0x08..+0x10
    uint8_t  m_abyFactor[3];         // +0x11..+0x13
    uint16_t m_awPrice[0x69];        // +0x14..+0xE5
    uint8_t  m_padE6[2];             // +0xE6..+0xE7
};
static_assert(sizeof(CCulture) == 0xE8, "CCulture size must be 0xE8");

class CCultureElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetID(const CCulture* pCulture) const;

    CCulture m_aCulture[0x15];       // +0x08
};

const char* GetCountryName(int eCountry);
