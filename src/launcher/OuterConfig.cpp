#include "stdafx.h"
#include "OuterConfig.h"
#include "Registry.h"

static LPCTSTR s_pszRegPath = _T("SOFTWARE\\KoeiTecmo\\DK4HD\\System Config");

static COuterConfig::ST_CONFIG_INT s_ConfigTable[COuterConfig::CONFIG_MAX] = {
    COuterConfig::ST_CONFIG_INT(s_pszRegPath, _T("LANG_MODE"),   0,    0),
    COuterConfig::ST_CONFIG_INT(s_pszRegPath, _T("SCREEN_MODE"), 1,    1),
    COuterConfig::ST_CONFIG_INT(s_pszRegPath, _T("SCREEN_W"),    1920, 1920),
    COuterConfig::ST_CONFIG_INT(s_pszRegPath, _T("SCREEN_H"),    1080, 1080),
    COuterConfig::ST_CONFIG_INT(s_pszRegPath, _T("BGM_MODE"),    1,    1),
    COuterConfig::ST_CONFIG_INT(s_pszRegPath, _T("SE_MODE"),     1,    1),
};

// FUNCTION: LAUNCHER 0x430460
COuterConfig::ST_CONFIG::~ST_CONFIG() {
}

// FUNCTION: LAUNCHER 0x430470
COuterConfig::ST_CONFIG_INT::~ST_CONFIG_INT() {
}

// FUNCTION: LAUNCHER 0x430420
void COuterConfig::ST_CONFIG_INT::Init() {
    m_nValue = m_nDefault;
}

// FUNCTION: LAUNCHER 0x430330
void COuterConfig::ST_CONFIG_INT::Load() {
    CRegKey key;
    if (key.Open(HKEY_CURRENT_USER, m_pszSubKey) == ERROR_SUCCESS) {
        DWORD dwVal;
        if (key.QueryDWORDValue(m_pszValue, dwVal) == ERROR_SUCCESS) {
            m_nValue = (int)dwVal;
            return;
        }
    }
    Init();
}

// FUNCTION: LAUNCHER 0x430280
void COuterConfig::ST_CONFIG_INT::Save() {
    CRegKey key;
    if (key.Open(HKEY_CURRENT_USER, m_pszSubKey) != ERROR_SUCCESS) {
        key.Create(HKEY_CURRENT_USER, m_pszSubKey);
    }
    key.SetDWORDValue(m_pszValue, (DWORD)m_nValue);
}

// FUNCTION: LAUNCHER 0x4305e0
void COuterConfig::ST_CONFIG_STR::Load() {
    std::wstring str;
    str.clear();
    Registry::ReadString(HKEY_CURRENT_USER, m_pszSubKey, m_pszValue, m_pszDefault, str);
    wcscpy(m_szValue, str.c_str());
}

// FUNCTION: LAUNCHER 0x430730
void COuterConfig::ST_CONFIG_STR::Save() {
    CRegKey key;
    if (key.Open(HKEY_CURRENT_USER, m_pszSubKey) != ERROR_SUCCESS) {
        key.Create(HKEY_CURRENT_USER, m_pszSubKey);
    }
    if (m_szValue == NULL) {
        key.DeleteValue(m_pszValue);
    } else {
        key.SetStringValue(m_pszValue, m_szValue);
    }
}

// FUNCTION: LAUNCHER 0x430480
void COuterConfig::Exit() {
}

// FUNCTION: LAUNCHER 0x430490
COuterConfig::ST_CONFIG* COuterConfig::GetConfig(int idx) {
    if (idx >= 0 && idx < CONFIG_MAX) {
        return &s_ConfigTable[idx];
    }
    return NULL;
}

// FUNCTION: LAUNCHER 0x4304c0
int COuterConfig::GetInt(int idx) {
    ST_CONFIG_INT* p = (ST_CONFIG_INT*)GetConfig(idx);
    if (p != NULL) {
        return p->m_nValue;
    }
    return 0;
}

// FUNCTION: LAUNCHER 0x4304f0
LPCTSTR COuterConfig::GetStr(int idx) {
    ST_CONFIG_STR* p = (ST_CONFIG_STR*)GetConfig(idx);
    if (p != NULL) {
        return p->m_szValue;
    }
    return NULL;
}

// FUNCTION: LAUNCHER 0x430520
void COuterConfig::Init() {
    for (int i = 0; i < CONFIG_MAX; ++i) {
        if (i != CONFIG_LANG_MODE) {
            GetConfig(i)->Init();
        }
    }
}

// FUNCTION: LAUNCHER 0x430560
BOOL COuterConfig::Load() {
    Registry::SetCompanyName(_T("KoeiTecmo"));
    Registry::SetAppName(_T("DK4HD"));
    if (Registry::ReadInt(_T("System Config"), _T("REG_VER"), 0) != 1) {
        return FALSE;
    }
    for (int i = 0; i < CONFIG_MAX; ++i) {
        GetConfig(i)->Load();
    }
    return TRUE;
}

// FUNCTION: LAUNCHER 0x4306c0
BOOL COuterConfig::Save() {
    Registry::SetCompanyName(_T("KoeiTecmo"));
    Registry::SetAppName(_T("DK4HD"));
    Registry::WriteInt(_T("System Config"), _T("REG_VER"), 1);
    for (int i = 0; i < CONFIG_MAX; ++i) {
        GetConfig(i)->Save();
    }
    return TRUE;
}

// FUNCTION: LAUNCHER 0x430810
BOOL COuterConfig::SetInt(int idx, int nVal) {
    ST_CONFIG_INT* p = (ST_CONFIG_INT*)GetConfig(idx);
    if (p != NULL) {
        p->m_nValue = nVal;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: LAUNCHER 0x430850
BOOL COuterConfig::SetStr(int idx, LPCTSTR pszVal) {
    ST_CONFIG_STR* p = (ST_CONFIG_STR*)GetConfig(idx);
    if (p != NULL) {
        ptrdiff_t off = (const char*)p->m_szValue - (const char*)pszVal;
        TCHAR c;
        do {
            c = *pszVal;
            *(TCHAR*)((char*)pszVal + off) = c;
            ++pszVal;
        } while (c != 0);
        return TRUE;
    }
    return FALSE;
}
