#include "stdafx.h"
#include "Registry.h"

namespace Registry {

static LPCTSTR g_pszCompanyName = NULL;
static LPCTSTR g_pszAppName = NULL;

// FUNCTION: LAUNCHER 0x42eb30
LONG DeleteRegSubKey(HKEY hKeyParent, const std::wstring& strSubKey) {
    CRegKey key(hKeyParent);
    return key.RecurseDeleteKey(strSubKey.c_str());
}

// FUNCTION: LAUNCHER 0x42ec70
void OpenBaseKey(CRegKey& rKey) {
    CRegKey keySoftware;
    if (keySoftware.Open(HKEY_CURRENT_USER, _T("software")) == ERROR_SUCCESS) {
        CRegKey keyCompany;
        if (keyCompany.Create(keySoftware, g_pszCompanyName) == ERROR_SUCCESS) {
            rKey.Create(keyCompany, g_pszAppName);
        }
    }
}

static LONG GetValueSize(HKEY hKey, LPCTSTR lpszEntry, DWORD* pdwSize) {
    DWORD dwType = 0;
    return RegQueryValueExA(hKey, (LPCSTR)lpszEntry, NULL, &dwType, NULL, pdwSize);
}

// FUNCTION: LAUNCHER 0x42ed50
BOOL ReadBinary(HKEY hKeyParent, LPCTSTR lpszSubKey, LPCTSTR lpszEntry, void** ppData, DWORD* pBytes) {
    *ppData = NULL;
    *pBytes = 0;
    CRegKey key;

    if (key.Open(hKeyParent, lpszSubKey) != ERROR_SUCCESS) {
        return FALSE;
    }
    DWORD dwCount;
    LONG lResult = GetValueSize(hKeyParent, lpszEntry, &dwCount);
    *pBytes = dwCount;
    if (lResult == ERROR_SUCCESS) {
        *ppData = new BYTE[dwCount];
        if (key.QueryBinaryValue(lpszEntry, *ppData, &dwCount) == ERROR_SUCCESS) {
            return TRUE;
        }
    }
    delete[] *ppData;
    *ppData = NULL;
    return FALSE;
}

// FUNCTION: LAUNCHER 0x42ee90
BOOL ReadBinary(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, void** ppData, DWORD* pBytes) {
    *ppData = NULL;
    *pBytes = 0;
    CRegKey key;

    OpenSubKey(key, lpszSubKey);
    if (key != NULL) {
        DWORD dwCount;
        LONG lResult = GetValueSize(key, lpszEntry, &dwCount);
        *pBytes = dwCount;
        if (lResult == ERROR_SUCCESS) {
            *ppData = new BYTE[dwCount];
            if (key.QueryBinaryValue(lpszEntry, *ppData, &dwCount) == ERROR_SUCCESS) {
                return TRUE;
            }
        }
        delete[] *ppData;
        *ppData = NULL;
    }
    return FALSE;
}

// FUNCTION: LAUNCHER 0x42eff0
float ReadFloat(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, float fDefault) {
    CRegKey key;
    OpenSubKey(key, lpszSubKey);
    if (key != NULL) {
        DWORD dwValue;
        if (key.QueryDWORDValue(lpszEntry, dwValue) == ERROR_SUCCESS) {
            return (float)dwValue;
        }
    }
    return fDefault;
}

// FUNCTION: LAUNCHER 0x42f0e0
int ReadInt(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, int nDefault) {
    CRegKey key;
    OpenSubKey(key, lpszSubKey);
    if (key != NULL) {
        DWORD dwValue;
        if (key.QueryDWORDValue(lpszEntry, dwValue) == ERROR_SUCCESS) {
            return (int)dwValue;
        }
    }
    return nDefault;
}

// FUNCTION: LAUNCHER 0x42f1a0
CRect ReadRect(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, const CRect& rcDefault) {
    CRect rcResult(0, 0, 0, 0);
    std::wstring strName(lpszEntry);

    strName += _T("_L");
    rcResult.left = ReadInt(lpszSubKey, strName.c_str(), rcDefault.left);

    strName = lpszEntry;
    strName += _T("_T");
    rcResult.top = ReadInt(lpszSubKey, strName.c_str(), rcDefault.top);

    strName = lpszEntry;
    strName += _T("_R");
    rcResult.right = ReadInt(lpszSubKey, strName.c_str(), rcDefault.right);

    strName = lpszEntry;
    strName += _T("_B");
    rcResult.bottom = ReadInt(lpszSubKey, strName.c_str(), rcDefault.bottom);

    return rcResult;
}

// FUNCTION: LAUNCHER 0x42f420
void ReadString(HKEY hKeyParent, LPCTSTR lpszSubKey, LPCTSTR lpszEntry, LPCTSTR lpszDefault, std::wstring& rStr) {
    LPCTSTR pszDef = (lpszDefault != NULL) ? lpszDefault : _T("");
    CRegKey key;
    if (key.Open(hKeyParent, lpszSubKey) != ERROR_SUCCESS) {
        rStr = pszDef;
        return;
    }
    DWORD dwSize;
    if (GetValueSize(hKeyParent, lpszEntry, &dwSize) == ERROR_SUCCESS) {
        TCHAR* pBuf = new TCHAR[dwSize + 10];
        memset(pBuf, 0, (dwSize + 10) * sizeof(TCHAR));
        LONG lRes = key.QueryStringValue(lpszEntry, pBuf, &dwSize);
        rStr = pBuf;
        delete[] pBuf;
        if (lRes == ERROR_SUCCESS) {
            return;
        }
    }
    rStr = pszDef;
}

// FUNCTION: LAUNCHER 0x42f600
void ReadString(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, LPCTSTR lpszDefault, std::wstring& rStr) {
    LPCTSTR pszDef = (lpszDefault != NULL) ? lpszDefault : _T("");
    CRegKey key;
    OpenSubKey(key, lpszSubKey);
    if (key != NULL) {
        DWORD dwSize;
        if (GetValueSize(key, lpszEntry, &dwSize) == ERROR_SUCCESS) {
            TCHAR* pBuf = new TCHAR[dwSize + 10];
            memset(pBuf, 0, (dwSize + 10) * sizeof(TCHAR));
            LONG lRes = key.QueryStringValue(lpszEntry, pBuf, &dwSize);
            rStr = pBuf;
            delete[] pBuf;
            if (lRes == ERROR_SUCCESS) {
                return;
            }
        }
        rStr = pszDef;
    }
}

// FUNCTION: LAUNCHER 0x42f7f0
void OpenSubKey(CRegKey& rKey, LPCTSTR lpszSubKey) {
    CRegKey keyBase;
    OpenBaseKey(keyBase);
    if (keyBase != NULL) {
        rKey.Create(keyBase, lpszSubKey);
    }
}

// FUNCTION: LAUNCHER 0x42f860
void SetAppName(LPCTSTR lpszAppName) {
    g_pszAppName = lpszAppName;
}

// FUNCTION: LAUNCHER 0x42f870
void SetCompanyName(LPCTSTR lpszCompanyName) {
    g_pszCompanyName = lpszCompanyName;
}

// FUNCTION: LAUNCHER 0x42f880
BOOL WriteBinary(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, const void* pData, DWORD nBytes) {
    CRegKey key;
    OpenSubKey(key, lpszSubKey);
    if (key != NULL) {
        return key.SetBinaryValue(lpszEntry, pData, nBytes) == ERROR_SUCCESS;
    }
    return FALSE;
}

// FUNCTION: LAUNCHER 0x42f950
BOOL WriteFloat(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, float fValue) {
    CRegKey key;
    OpenSubKey(key, lpszSubKey);
    if (key != NULL) {
        return key.SetDWORDValue(lpszEntry, (DWORD)fValue) == ERROR_SUCCESS;
    }
    return FALSE;
}

// FUNCTION: LAUNCHER 0x42fa30
BOOL WriteInt(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, int nValue) {
    CRegKey key;
    OpenSubKey(key, lpszSubKey);
    if (key != NULL) {
        return key.SetDWORDValue(lpszEntry, (DWORD)nValue) == ERROR_SUCCESS;
    }
    return FALSE;
}

// FUNCTION: LAUNCHER 0x42fb00
BOOL WriteRect(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, const RECT& rcValue) {
    std::wstring strName(lpszEntry);

    strName += _T("_L");
    BOOL bL = WriteInt(lpszSubKey, strName.c_str(), rcValue.left);

    strName = lpszEntry;
    strName += _T("_T");
    BOOL bT = WriteInt(lpszSubKey, strName.c_str(), rcValue.top);

    strName = lpszEntry;
    strName += _T("_R");
    BOOL bR = WriteInt(lpszSubKey, strName.c_str(), rcValue.right);

    strName = lpszEntry;
    strName += _T("_B");
    BOOL bB = WriteInt(lpszSubKey, strName.c_str(), rcValue.bottom);

    return (bL && bT && bR && bB);
}

// FUNCTION: LAUNCHER 0x42fd60
BOOL WriteString(LPCTSTR lpszSubKey, LPCTSTR lpszEntry, LPCTSTR lpszValue) {
    LONG lResult;
    if (lpszEntry == NULL) {
        CRegKey key;
        OpenBaseKey(key);
        if (key == NULL) {
            return FALSE;
        }
        lResult = key.DeleteSubKey(lpszSubKey);
    } else if (lpszValue == NULL) {
        CRegKey key;
        OpenSubKey(key, lpszSubKey);
        if (key == NULL) {
            return FALSE;
        }
        lResult = key.DeleteValue(lpszEntry);
    } else {
        CRegKey key;
        OpenSubKey(key, lpszSubKey);
        if (key == NULL) {
            return FALSE;
        }
        lResult = key.SetStringValue(lpszEntry, lpszValue);
    }
    return lResult == ERROR_SUCCESS;
}

} // namespace Registry
