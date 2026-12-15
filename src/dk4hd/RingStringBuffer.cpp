#include "RingStringBuffer.h"
#include "dk4_globals.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// GLOBAL: DK4HD 0x14429fac0
CRingStringBuffer g_RingStringBuffer;

// FUNCTION: DK4HD 0x140246150
CRingStringBuffer::CRingStringBuffer() {
    m_nUnk08 = 0;
    m_nIndex = 0;
}

// FUNCTION: DK4HD 0x1402461a0
CRingStringBuffer::~CRingStringBuffer() {
}

// FUNCTION: DK4HD 0x140246230
char* CRingStringBuffer::Format(const char* pszFormat, ...) {
    char* pBuf = GetBuffer();
    va_list vl;
    va_start(vl, pszFormat);
    wvsprintfA(pBuf, pszFormat, vl);
    va_end(vl);
    return pBuf;
}

// FUNCTION: DK4HD 0x1402462e0
char* CRingStringBuffer::GetBuffer() {
    char* pBuf = m_aszBuf[m_nIndex];
    m_nIndex++;
    if (m_nIndex >= 128) {
        m_nIndex = 0;
    }
    return pBuf;
}

// FUNCTION: DK4HD 0x140246370
char* LongToString(int32_t nValue) {
    char* pBuf = g_RingStringBuffer.GetBuffer();
    memset(pBuf, 0, 256);
    int nLen = snprintf(pBuf, 255, "%ld", nValue);
    return pBuf;
}
