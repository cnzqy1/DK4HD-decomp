#include "String.h"
#include <stdarg.h>

// FUNCTION: DK4HD 0x14005e070
CString::CString(const CString& src) {
    m_pBuf = NULL;
    m_nSize = 0;
    if (Create(src.GetSize()) && m_pBuf) {
        lstrcpyA(m_pBuf, src.GetString());
    }
}

// FUNCTION: DK4HD 0x14005e130
CString::CString(int nSize, const char* psz) {
    m_pBuf = NULL;
    m_nSize = 0;
    if (Create(nSize) && psz) {
        Set(psz);
    }
}

// FUNCTION: DK4HD 0x14005e1e0
CString::CString(const char* psz) {
    m_pBuf = NULL;
    m_nSize = 0;
    Create(psz);
}

// FUNCTION: DK4HD 0x14005e260
CString::~CString() {
    Release();
}

// FUNCTION: DK4HD 0x14005e2c0
CString& CString::operator=(const CString& src) {
    if (Create(src.GetSize())) {
        lstrcpyA(m_pBuf, src.GetString());
    }
    return *this;
}

// FUNCTION: DK4HD 0x14005e340
char* CString::GetString() const {
    return m_pBuf;
}

// FUNCTION: DK4HD 0x14005e3d0
BOOL CString::Set(const char* psz) {
    if (m_pBuf) {
        if (lstrlenA(psz) < m_nSize) {
            lstrcpyA(m_pBuf, psz);
            return TRUE;
        } else {
            char* pDst = m_pBuf;
            const char* pSrc = psz;
            for (int i = 0; i < m_nSize - 1; ++i) {
                *pDst = *pSrc;
                ++pDst;
                ++pSrc;
            }
            *pDst = '\0';
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005e4f0
BOOL CString::Create(int nSize) {
    Release();
    if (nSize > 0) {
        m_pBuf = new char[nSize];
        if (m_pBuf) {
            m_nSize = nSize;
            *m_pBuf = '\0';
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005e5a0
BOOL CString::Create(const char* psz) {
    Release();
    if (psz) {
        m_nSize = lstrlenA(psz) + 1;
        if (Create(m_nSize)) {
            Set(psz);
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005e640
void CString::Release() {
    delete[] m_pBuf;
    m_pBuf = NULL;
    m_nSize = 0;
}

// FUNCTION: DK4HD 0x14005e6b0
void CString::Format(const char* fmt, ...) {
    va_list vl;
    va_start(vl, fmt);
    wvsprintfA(m_pBuf, fmt, vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x14005e740
int CString::GetSize() const {
    return m_nSize;
}

// FUNCTION: DK4HD 0x14005e760
void CString::Clear() {
    *m_pBuf = '\0';
}
