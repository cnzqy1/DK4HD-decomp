#pragma once

#include "stdafx.h"
#include "MutexObject.h"
#include "OuterConfig.h"

class CDK4HDLauncherApp : public CWinApp
{
public:
    CDK4HDLauncherApp();

    virtual BOOL InitInstance() override;
    virtual BOOL OnIdle(LONG lCount) override;
    virtual int ExitInstance() override;

    virtual BOOL OnIdleMain(LONG lCount);

    CWnd* GetMainWindow();

    static int ExecGame(LPCTSTR lpszParam);
    static int ExecGame2(LPCTSTR lpszParam);
    static int ExecApp(LPCTSTR lpszExeName, LPCTSTR lpszParam);
    static int ExecSysView(LPCTSTR lpszParam);
    static int GetDefaultLanguage();
    static BOOL GetInstallPath(CString& rStrPath);
    static BOOL IsOfficialSiteEnabled();
    static UINT GetSteamAccountId();
    static BOOL IsFileExist(LPCTSTR lpszPath);
    static BOOL IsGameInstalled();
    static BOOL HasSavedResolution();
    static BOOL OpenFileOrURL(LPCTSTR lpszPath);

    bool IsMediaCenter() const { return m_bMediaCenter; }

    DECLARE_MESSAGE_MAP()

public:
    bool m_bMediaCenter;
    CMutexObject m_mutex;
    int m_nPad;
};

CDK4HDLauncherApp* GetApp();
