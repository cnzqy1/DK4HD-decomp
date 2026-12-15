#include "File.h"

// FUNCTION: DK4HD 0x140046f30
CreateFileParam::CreateFileParam(
    DWORD dwDesiredAccess,
    DWORD dwShareMode,
    LPSECURITY_ATTRIBUTES lpSecurityAttributes,
    DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes,
    HANDLE hTemplateFile) {
    m_dwDesiredAccess = dwDesiredAccess;
    m_dwShareMode = dwShareMode;
    m_lpSecurityAttributes = lpSecurityAttributes;
    m_dwCreationDisposition = dwCreationDisposition;
    m_dwFlagsAndAttributes = dwFlagsAndAttributes;
    m_hTemplateFile = hTemplateFile;
}

// FUNCTION: DK4HD 0x140046fb0
CreateFileMappingParam::CreateFileMappingParam(
    LPSECURITY_ATTRIBUTES lpFileMappingAttributes,
    DWORD flProtect,
    DWORD dwMaximumSizeHigh,
    DWORD dwMaximumSizeLow,
    LPCSTR lpName) {
    m_lpFileMappingAttributes = lpFileMappingAttributes;
    m_flProtect = flProtect;
    m_dwMaximumSizeHigh = dwMaximumSizeHigh;
    m_dwMaximumSizeLow = dwMaximumSizeLow;
    m_lpName = lpName;
}

// FUNCTION: DK4HD 0x140047030
CFile::CFile() {
    m_hFile = INVALID_HANDLE_VALUE;
}

// FUNCTION: DK4HD 0x140047070
MapViewOfFileParam::MapViewOfFileParam(
    DWORD dwDesiredAccess,
    DWORD dwFileOffsetHigh,
    DWORD dwFileOffsetLow,
    DWORD dwNumberOfBytesToMap) {
    m_dwDesiredAccess = dwDesiredAccess;
    m_dwFileOffsetHigh = dwFileOffsetHigh;
    m_dwFileOffsetLow = dwFileOffsetLow;
    m_dwNumberOfBytesToMap = dwNumberOfBytesToMap;
}

// FUNCTION: DK4HD 0x1400470d0
iMMFile::iMMFile()
    : m_createParam(GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL)
    , m_mapParam(NULL, PAGE_READWRITE, 0, 0, NULL)
    , m_viewParam(FILE_MAP_WRITE, 0, 0, 0) {
    m_dwFileSizeLow = 0;
    m_dwFileSizeHigh = 0;
    m_hFile = INVALID_HANDLE_VALUE;
    m_hFileMapping = NULL;
    m_pView = NULL;
}

// FUNCTION: DK4HD 0x140047210
iReadFile::iReadFile() {
    m_createParam.Set(GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    m_mapParam.Set(NULL, PAGE_READONLY, 0, 0, NULL);
    m_viewParam.Set(FILE_MAP_READ, 0, 0, 0);
}

// FUNCTION: DK4HD 0x140047320
iWriteFile::iWriteFile() {
    m_createParam.Set(GENERIC_READ | GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    m_mapParam.Set(NULL, PAGE_READWRITE, 0, 0, NULL);
    m_viewParam.Set(FILE_MAP_WRITE, 0, 0, 0);
}

// FUNCTION: DK4HD 0x140047430
CFile::~CFile() {
    if (m_hFile != INVALID_HANDLE_VALUE) {
        Close();
    }
}

// FUNCTION: DK4HD 0x1400474a0
iMMFile::~iMMFile() {
    if (m_pView != NULL) {
        Close();
    }
}

// FUNCTION: DK4HD 0x140047510
iReadFile::~iReadFile() {
}

// FUNCTION: DK4HD 0x140047560
iWriteFile::~iWriteFile() {
}

// FUNCTION: DK4HD 0x140047770
BOOL iMMFile::IsOpen() {
    return (m_pView != NULL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1400477d0
BOOL CFile::Close() {
    BOOL bRet = CloseHandle(m_hFile);
    m_hFile = INVALID_HANDLE_VALUE;
    return bRet;
}

// FUNCTION: DK4HD 0x140047830
void iMMFile::Close() {
    UnmapViewOfFile(m_pView);
    m_pView = NULL;
    CloseHandle(m_hFileMapping);
    m_hFileMapping = NULL;
    CloseHandle(m_hFile);
    m_hFile = INVALID_HANDLE_VALUE;
}

// FUNCTION: DK4HD 0x1400478d0
void iMMFile::CopyTo(HANDLE hFile) {
    if (m_pView != NULL) {
        DWORD dwWrited;
        DWORD dwLow = m_dwFileSizeLow;
        DWORD dwHigh = m_dwFileSizeHigh;
        void* pBuf = m_pView;
        while (dwLow != 0 || dwHigh != 0) {
            WriteFile(hFile, pBuf, dwLow, &dwWrited, NULL);
            dwLow -= dwWrited;
            if (dwLow == 0 && dwHigh != 0) {
                dwHigh--;
                dwLow = 0x10000000;
                WriteFile(hFile, pBuf, dwLow, &dwWrited, NULL);
                if (dwLow == dwWrited) {
                    dwLow = 0xF0000000;
                } else {
                    break;
                }
            }
        }
    }
}

// FUNCTION: DK4HD 0x140047a30
FILETIME CFile::GetLastWriteTime() {
    FILETIME sFileTime = { 0 };
    GetFileTime(m_hFile, NULL, NULL, &sFileTime);
    return sFileTime;
}

// FUNCTION: DK4HD 0x140047ae0
DWORD CFile::GetSize() {
    return GetFileSize(m_hFile, NULL);
}

// FUNCTION: DK4HD 0x140047b30
const char* ConvertFileName(const char* pszFileName) {
    return pszFileName;
}

// FUNCTION: DK4HD 0x140047b40
BOOL iMMFile::Open(const char* pszFileName, DWORD dwMaxSizeHigh, DWORD dwMaxSizeLow) {
    m_mapParam.m_dwMaximumSizeHigh = dwMaxSizeHigh;
    m_mapParam.m_dwMaximumSizeLow = dwMaxSizeLow;
    pszFileName = ConvertFileName(pszFileName);
    m_hFile = CreateFileA(
        pszFileName,
        m_createParam.m_dwDesiredAccess,
        m_createParam.m_dwShareMode,
        m_createParam.m_lpSecurityAttributes,
        m_createParam.m_dwCreationDisposition,
        m_createParam.m_dwFlagsAndAttributes,
        m_createParam.m_hTemplateFile);
    if (m_hFile == INVALID_HANDLE_VALUE) {
        return FALSE;
    }
    m_dwFileSizeLow = GetFileSize(m_hFile, &m_dwFileSizeHigh);
    if (m_dwFileSizeLow == INVALID_FILE_SIZE) {
        CloseHandle(m_hFile);
        return FALSE;
    }
    m_hFileMapping = CreateFileMappingA(
        m_hFile,
        m_mapParam.m_lpFileMappingAttributes,
        m_mapParam.m_flProtect,
        m_mapParam.m_dwMaximumSizeHigh,
        m_mapParam.m_dwMaximumSizeLow,
        m_mapParam.m_lpName);
    if (m_hFileMapping == NULL) {
        CloseHandle(m_hFile);
        return FALSE;
    }
    m_pView = MapViewOfFile(
        m_hFileMapping,
        m_viewParam.m_dwDesiredAccess,
        m_viewParam.m_dwFileOffsetHigh,
        m_viewParam.m_dwFileOffsetLow,
        m_viewParam.m_dwNumberOfBytesToMap);
    if (m_pView == NULL) {
        CloseHandle(m_hFileMapping);
        CloseHandle(m_hFile);
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140047da0
BOOL iReadFile::Open(const char* pszFileName) {
    return iMMFile::Open(pszFileName, 0, 0);
}

// FUNCTION: DK4HD 0x140047df0
BOOL iWriteFile::Open(const char* pszFileName, DWORD dwMaxSizeHigh, DWORD dwMaxSizeLow) {
    return iMMFile::Open(pszFileName, dwMaxSizeHigh, dwMaxSizeLow);
}

// FUNCTION: DK4HD 0x140047e50
BOOL CFile::OpenRead(const char* pszFileName, BOOL bFlag) {
    pszFileName = ConvertFileName(pszFileName);
    m_hFile = CreateFileA(
        pszFileName,
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);
    if (m_hFile != INVALID_HANDLE_VALUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x140047f10
BOOL CFile::OpenReadWrite(const char* pszFileName, BOOL bFlag) {
    pszFileName = ConvertFileName(pszFileName);
    m_hFile = CreateFileA(
        pszFileName,
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);
    if (m_hFile != INVALID_HANDLE_VALUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x140047fc0
BOOL CFile::OpenWrite(const char* pszFileName, BOOL bFlag) {
    pszFileName = ConvertFileName(pszFileName);
    m_hFile = CreateFileA(
        pszFileName,
        GENERIC_WRITE,
        0,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL);
    if (m_hFile != INVALID_HANDLE_VALUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x140048070
UINT_PTR CFile::Read(void* pBuf, DWORD dwSize, DWORD* pdwResult) {
    if (m_hFile != INVALID_HANDLE_VALUE) {
        DWORD dwResult = 0;
        DWORD bRet = ReadFile(m_hFile, pBuf, dwSize, &dwResult, NULL);
        if (pdwResult != NULL) {
            *pdwResult = dwResult;
        }
        return bRet;
    }
    return 0;
}

// FUNCTION: DK4HD 0x140048140
BOOL CFile::OpenReadDirect(const char* pszFileName) {
    m_hFile = CreateFileA(
        pszFileName,
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL);
    if (m_hFile != INVALID_HANDLE_VALUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x1400481e0
BOOL CFile::OpenWriteDirect(const char* pszFileName) {
    m_hFile = CreateFileA(
        pszFileName,
        GENERIC_WRITE,
        0,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL);
    if (m_hFile != INVALID_HANDLE_VALUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

// FUNCTION: DK4HD 0x140048280
void CreateFileParam::Set(
    DWORD dwDesiredAccess,
    DWORD dwShareMode,
    LPSECURITY_ATTRIBUTES lpSecurityAttributes,
    DWORD dwCreationDisposition,
    DWORD dwFlagsAndAttributes,
    HANDLE hTemplateFile) {
    m_dwDesiredAccess = dwDesiredAccess;
    m_dwShareMode = dwShareMode;
    m_lpSecurityAttributes = lpSecurityAttributes;
    m_dwCreationDisposition = dwCreationDisposition;
    m_dwFlagsAndAttributes = dwFlagsAndAttributes;
    m_hTemplateFile = hTemplateFile;
}

// FUNCTION: DK4HD 0x140048300
void CreateFileMappingParam::Set(
    LPSECURITY_ATTRIBUTES lpFileMappingAttributes,
    DWORD flProtect,
    DWORD dwMaximumSizeHigh,
    DWORD dwMaximumSizeLow,
    LPCSTR lpName) {
    m_lpFileMappingAttributes = lpFileMappingAttributes;
    m_flProtect = flProtect;
    m_dwMaximumSizeHigh = dwMaximumSizeHigh;
    m_dwMaximumSizeLow = dwMaximumSizeLow;
    m_lpName = lpName;
}

// FUNCTION: DK4HD 0x140048370
void MapViewOfFileParam::Set(
    DWORD dwDesiredAccess,
    DWORD dwFileOffsetHigh,
    DWORD dwFileOffsetLow,
    DWORD dwNumberOfBytesToMap) {
    m_dwDesiredAccess = dwDesiredAccess;
    m_dwFileOffsetHigh = dwFileOffsetHigh;
    m_dwFileOffsetLow = dwFileOffsetLow;
    m_dwNumberOfBytesToMap = dwNumberOfBytesToMap;
}

// FUNCTION: DK4HD 0x1400483d0
DWORD CFile::Seek(LONG lOffset) {
    return SetFilePointer(m_hFile, lOffset, NULL, FILE_BEGIN);
}

// FUNCTION: DK4HD 0x140048430
UINT_PTR CFile::Write(const void* pBuf, DWORD dwSize, DWORD* pdwResult) {
    if (m_hFile != INVALID_HANDLE_VALUE) {
        DWORD dwResult = 0;
        DWORD bRet = WriteFile(m_hFile, pBuf, dwSize, &dwResult, NULL);
        if (pdwResult != NULL) {
            *pdwResult = dwResult;
        }
        return bRet;
    }
    return 0;
}
