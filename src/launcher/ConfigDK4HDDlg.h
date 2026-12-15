#pragma once

#include "stdafx.h"
#include "OuterConfig.h"

struct ST_MONITOR_INFO
{
    int m_nIndex;
    WCHAR m_szDevice[32];

    bool operator==(const ST_MONITOR_INFO& rhs) const
    {
        return m_nIndex == rhs.m_nIndex;
    }
};

struct ST_DISPLAY_MODE
{
    int m_nWidth;
    int m_nHeight;
    int m_nBpp;
    int m_nRefresh;

    bool operator==(const ST_DISPLAY_MODE rhs) const
    {
        return m_nWidth == rhs.m_nWidth &&
               m_nHeight == rhs.m_nHeight &&
               m_nBpp == rhs.m_nBpp &&
               m_nRefresh == rhs.m_nRefresh;
    }
};

class CConfigDK4HDDlg : public CDialog
{
    DECLARE_DYNAMIC(CConfigDK4HDDlg)

public:
    CConfigDK4HDDlg(CWnd* pParent = NULL);
    virtual ~CConfigDK4HDDlg();

    enum { IDD = 132 };

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    afx_msg void OnBnClickedOk();
    afx_msg void OnBnClickedCancel();
    afx_msg void OnBnClickedDefault();
    afx_msg void OnCbnSelchangeResolution();
    afx_msg void OnBnClickedRadio(UINT nID);

    DECLARE_MESSAGE_MAP()

public:
    void UpdateRadioButtons();
    bool UpdateDisplayModes();
    BOOL LoadConfig();
    void SetDefaultButtonText();
    void UpdateLanguage(int nLang);
    bool UpdateResolutionCombo();
    bool UpdateVersionAndSavePath();
    BOOL SaveConfig();

    static IDirect3D9* EnumDisplayModes(std::vector<ST_DISPLAY_MODE>* pVecMode, UINT uAdapter,
                                        bool bWindowMode, bool bBorderless, DWORD* pErrFlags);
    static bool IsValidResolution(int nWidth, int nHeight);
    static BOOL CALLBACK MonitorEnumProc(HMONITOR hMonitor, HDC hdcMonitor, LPRECT lprcMonitor, LPARAM dwData);

protected:
    COuterConfig* m_pConfig;
    std::vector<ST_MONITOR_INFO> m_vecMonitor;
    std::vector<ST_DISPLAY_MODE> m_vecDisplayMode;
    HRESULT m_hrCoInit;
    CFont m_font;
    CStatic m_static1;
    CStatic m_static2;
    bool m_bShader2Fail;
    bool m_bVramFail;
    bool m_bShader3Fail;
    char m_szPad[512];
    int m_nLang;
    bool m_bWindowModeEnable;
    bool m_bFullScreenEnable;
    CTabCtrl m_tabCtrl;
};
