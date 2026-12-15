#pragma once

#include "BaseTypes.h"

struct CreateFileParam {
    CreateFileParam(
        DWORD dwDesiredAccess,
        DWORD dwShareMode,
        LPSECURITY_ATTRIBUTES lpSecurityAttributes,
        DWORD dwCreationDisposition,
        DWORD dwFlagsAndAttributes,
        HANDLE hTemplateFile);

    void Set(
        DWORD dwDesiredAccess,
        DWORD dwShareMode,
        LPSECURITY_ATTRIBUTES lpSecurityAttributes,
        DWORD dwCreationDisposition,
        DWORD dwFlagsAndAttributes,
        HANDLE hTemplateFile);

    DWORD m_dwDesiredAccess;                     // +0x00
    DWORD m_dwShareMode;                         // +0x04
    LPSECURITY_ATTRIBUTES m_lpSecurityAttributes;// +0x08
    DWORD m_dwCreationDisposition;               // +0x10
    DWORD m_dwFlagsAndAttributes;                // +0x14
    HANDLE m_hTemplateFile;                      // +0x18
};
static_assert(sizeof(CreateFileParam) == 0x20, "CreateFileParam size");

struct CreateFileMappingParam {
    CreateFileMappingParam(
        LPSECURITY_ATTRIBUTES lpFileMappingAttributes,
        DWORD flProtect,
        DWORD dwMaximumSizeHigh,
        DWORD dwMaximumSizeLow,
        LPCSTR lpName);

    void Set(
        LPSECURITY_ATTRIBUTES lpFileMappingAttributes,
        DWORD flProtect,
        DWORD dwMaximumSizeHigh,
        DWORD dwMaximumSizeLow,
        LPCSTR lpName);

    LPSECURITY_ATTRIBUTES m_lpFileMappingAttributes; // +0x00
    DWORD m_flProtect;                               // +0x08
    DWORD m_dwMaximumSizeHigh;                       // +0x0C
    DWORD m_dwMaximumSizeLow;                        // +0x10
    LPCSTR m_lpName;                                 // +0x18
};
static_assert(sizeof(CreateFileMappingParam) == 0x20, "CreateFileMappingParam size");

struct MapViewOfFileParam {
    MapViewOfFileParam(
        DWORD dwDesiredAccess,
        DWORD dwFileOffsetHigh,
        DWORD dwFileOffsetLow,
        DWORD dwNumberOfBytesToMap);

    void Set(
        DWORD dwDesiredAccess,
        DWORD dwFileOffsetHigh,
        DWORD dwFileOffsetLow,
        DWORD dwNumberOfBytesToMap);

    DWORD m_dwDesiredAccess;      // +0x00
    DWORD m_dwFileOffsetHigh;     // +0x04
    DWORD m_dwFileOffsetLow;      // +0x08
    DWORD m_dwNumberOfBytesToMap; // +0x0C
};
static_assert(sizeof(MapViewOfFileParam) == 0x10, "MapViewOfFileParam size");

class CFile {
public:
    CFile();
    virtual ~CFile();

    BOOL Close();
    FILETIME GetLastWriteTime();
    DWORD GetSize();
    BOOL OpenRead(const char* pszFileName, BOOL bFlag = FALSE);
    BOOL OpenReadWrite(const char* pszFileName, BOOL bFlag = FALSE);
    BOOL OpenWrite(const char* pszFileName, BOOL bFlag = FALSE);
    UINT_PTR Read(void* pBuf, DWORD dwSize, DWORD* pdwResult = NULL);
    BOOL OpenReadDirect(const char* pszFileName);
    BOOL OpenWriteDirect(const char* pszFileName);
    DWORD Seek(LONG lOffset);
    UINT_PTR Write(const void* pBuf, DWORD dwSize, DWORD* pdwResult = NULL);

    HANDLE m_hFile; // +0x08
};
static_assert(sizeof(CFile) == 0x10, "CFile size");

class iMMFile {
public:
    iMMFile();
    virtual ~iMMFile();

    BOOL IsOpen();
    void Close();
    void CopyTo(HANDLE hFile);
    BOOL Open(const char* pszFileName, DWORD dwMaxSizeHigh, DWORD dwMaxSizeLow);

    CreateFileParam m_createParam;       // +0x08
    CreateFileMappingParam m_mapParam;   // +0x28
    MapViewOfFileParam m_viewParam;      // +0x48
    DWORD m_dwFileSizeLow;               // +0x58
    DWORD m_dwFileSizeHigh;              // +0x5C
    HANDLE m_hFile;                      // +0x60
    HANDLE m_hFileMapping;               // +0x68
    void* m_pView;                       // +0x70
};
static_assert(sizeof(iMMFile) == 0x78, "iMMFile size");

class iReadFile : public iMMFile {
public:
    iReadFile();
    virtual ~iReadFile();

    BOOL Open(const char* pszFileName);
};
static_assert(sizeof(iReadFile) == 0x78, "iReadFile size");

class iWriteFile : public iMMFile {
public:
    iWriteFile();
    virtual ~iWriteFile();

    BOOL Open(const char* pszFileName, DWORD dwMaxSizeHigh, DWORD dwMaxSizeLow);
};
static_assert(sizeof(iWriteFile) == 0x78, "iWriteFile size");

const char* ConvertFileName(const char* pszFileName);
