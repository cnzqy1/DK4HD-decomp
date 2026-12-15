#pragma once

#include "BaseTypes.h"

class CString {
public:
    CString(const CString& src);
    CString(int nSize, const char* psz = NULL);
    CString(const char* psz);
    virtual ~CString();

    CString& operator=(const CString& src);

    char* GetString() const;
    const char* GetBuffer() const;    // 0x1400a82a0 (DeckRemodel.cpp)
    const char* GetConstPtr() const;  // 0x14025bf40 (TextPad.cpp)
    BOOL Set(const char* psz);
    BOOL Create(int nSize);
    BOOL Create(const char* psz);
    void Release();
    void Format(const char* fmt, ...);
    int GetSize() const;
    void Clear();

    char* m_pBuf;  // +0x08
    int m_nSize;   // +0x10
};
static_assert(sizeof(CString) == 0x18, "CString size");
