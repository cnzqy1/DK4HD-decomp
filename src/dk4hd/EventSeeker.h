#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"
#include "Event.h"
#include "EventUpdate.h"

class CSaveDataFile;
struct SGameSeed;

int ResolveEventFleet(int nTargetKind, int nTargetId);
BOOL CheckCompareResult(int nCmpResult, int nCmpOp);

template <typename Tag>
struct TByteField {
    int Get() const;
    uint8_t m_byVal;
};

struct SAdmanTownTag {};
struct SAdmanGoodsTag {};

class CAdman {
public:
    virtual int GetObjectType() const;   // slot 0, 0x1402a86a0 (World.cpp)
    virtual int GetObjectID() const;     // slot 1, 0x1402a8320
    virtual const char* GetName() const; // slot 2, 0x1402a80b0
    virtual int GetNameLength() const;   // slot 3, 0x1402a8210
    virtual int IsValid() const;         // slot 4, 0x1402aa170
    virtual void Init(SGameSeed* pInfo);
    virtual BOOL Save(CSaveDataFile* pFile) const;
    virtual BOOL Load(CSaveDataFile* pFile);

    BOOL Apply(int nProgress);
    int GetTown() const;
    int GetGoods() const;

    TByteField<SAdmanTownTag>  m_byTown;  // +0x08
    TByteField<SAdmanGoodsTag> m_byGoods; // +0x09
    uint8_t m_abPad0A[6];
};
static_assert(sizeof(CAdman) == 0x10, "CAdman size must be 0x10");

uint32_t MaxUint32(uint32_t dwA, uint32_t dwB);
int ClampInt(int nMin, int nVal, int nMax);
