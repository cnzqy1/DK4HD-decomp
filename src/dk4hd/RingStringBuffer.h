#pragma once

#include "dk4_types.h"

class CRingStringBuffer {
public:
    CRingStringBuffer();
    virtual ~CRingStringBuffer();

    char* Format(const char* pszFormat, ...);
    char* GetBuffer();

    int32_t m_nUnk08;           // +0x08
    int32_t m_nIndex;           // +0x0C
    char m_aszBuf[128][256];    // +0x10
};
static_assert(sizeof(CRingStringBuffer) == 0x8010, "CRingStringBuffer size");
static_assert(offsetof(CRingStringBuffer, m_nIndex) == 0x0C, "CRingStringBuffer::m_nIndex");
static_assert(offsetof(CRingStringBuffer, m_aszBuf) == 0x10, "CRingStringBuffer::m_aszBuf");

char* LongToString(int32_t nValue);
