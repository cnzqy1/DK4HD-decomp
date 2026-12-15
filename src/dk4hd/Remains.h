#pragma once

#include <stddef.h>
#include <stdint.h>
#include "WorldData.h"

class CSaveDataFile;
class CSurface;
struct SGameSeed;

enum ERemains { NUM_REMAINS = 0x19 };

struct SRemainsFlagByte {
    uint8_t m_byFlags;

    static uint8_t BitMask(int nBit);
    int GetFlag(int nBit) const;
    void SetFlag(int nBit, int bVal);
};
static_assert(sizeof(SRemainsFlagByte) == 1, "SRemainsFlagByte size must be 1");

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

    int Discover(int eTown, int nDifficulty);
    int GetID() const;
    int IsFlag0Set() const;

    SRemainsFlagByte m_Flags;   // +0x08
    uint8_t          m_pad09[7]; // +0x09..+0x0F
};
static_assert(sizeof(CRemains) == 0x10, "CRemains size must be 0x10");

class CRemainsElement : public CWorldElement {
public:
    virtual void Init(SGameSeed* pInfo);
    virtual int Save(CSaveDataFile* pFile) const;
    virtual int Load(CSaveDataFile* pFile);

    int GetID(const CRemains* pRemains) const;

    CRemains m_aRemains[NUM_REMAINS]; // +0x08..+0x197
};
static_assert(sizeof(CRemainsElement) == 0x198, "CRemainsElement size must be 0x198");

void DrawRemainsImage(CSurface* pSurface, int nRemainsIdx, int bDrawFrame);
