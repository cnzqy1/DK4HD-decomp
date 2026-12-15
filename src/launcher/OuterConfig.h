#pragma once

#include "stdafx.h"

class COuterConfig {
public:
    enum E_CONFIG {
        CONFIG_LANG_MODE = 0,
        CONFIG_SCREEN_MODE = 1,
        CONFIG_SCREEN_W = 2,
        CONFIG_SCREEN_H = 3,
        CONFIG_BGM_MODE = 4,
        CONFIG_SE_MODE = 5,
        CONFIG_MAX = 6
    };

    struct ST_CONFIG {
        LPCTSTR m_pszSubKey;
        LPCTSTR m_pszValue;

        virtual ~ST_CONFIG();
        virtual void Init() = 0;
        virtual void Load() = 0;
        virtual void Save() = 0;
    };

    struct ST_CONFIG_INT : public ST_CONFIG {
        int m_nDefault;
        int m_nValue;

        ST_CONFIG_INT(LPCTSTR pszSubKey, LPCTSTR pszValue, int nDefault, int nValue) {
            m_pszSubKey = pszSubKey;
            m_pszValue = pszValue;
            m_nDefault = nDefault;
            m_nValue = nValue;
        }
        virtual ~ST_CONFIG_INT();
        virtual void Init() override;
        virtual void Load() override;
        virtual void Save() override;
    };

    struct ST_CONFIG_STR : public ST_CONFIG {
        LPCTSTR m_pszDefault;
        TCHAR m_szValue[260];

        virtual ~ST_CONFIG_STR() {}
        virtual void Init() override {}
        virtual void Load() override;
        virtual void Save() override;
    };

    void Exit();
    void Init();
    BOOL Load();
    BOOL Save();

    int GetInt(int idx);
    LPCTSTR GetStr(int idx);
    BOOL SetInt(int idx, int nVal);
    BOOL SetStr(int idx, LPCTSTR pszVal);

protected:
    ST_CONFIG* GetConfig(int idx);
};

__declspec(selectany) COuterConfig g_OuterConfig;

struct ST_RES_DEF {
    SIZE szMin;
    SIZE szDefault;
    int nReserved;
};

static ST_RES_DEF s_ResDef = { { 1280, 720 }, { 1920, 1080 }, 0 };
static SIZE g_InitRes = s_ResDef.szDefault;
