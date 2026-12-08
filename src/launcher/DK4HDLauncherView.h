#pragma once

#include "BaseView.h"
#include "LauncherButton.h"
#include "TransparentStatic.h"
#include "OuterConfig.h"

class CDK4HDLauncherView : public CBaseView
{
    DECLARE_DYNCREATE(CDK4HDLauncherView)

public:
    CDK4HDLauncherView();
    virtual ~CDK4HDLauncherView();

    static const int WINDOW_WIDTH;
    static const int WINDOW_HEIGHT;

protected:
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs) override;
    virtual void DoDataExchange(CDataExchange* pDX) override;
    virtual void OnCancel() override;
    virtual void OnInitView() override;
    virtual UINT GetDialogID() const override;

    virtual void SetupControls();
    virtual void LoadBackBitmaps();

    void UpdateButtonEnable();
    void UpdateButtonVisibility();
    bool UpdateLangCombo();
    static bool LaunchMediaCenter();

    afx_msg void OnCbnSelchangeLang();
    afx_msg void OnBnClickedGameStart();
    afx_msg void OnBnClickedWebManual();
    afx_msg void OnBnClickedConfig();
    afx_msg void OnBnClickedSupport();
    afx_msg void OnBnClickedReadMe();
    afx_msg void OnBnClickedOfficialSite();
    afx_msg void OnBnClickedEnquete();
    afx_msg void OnBnClickedMyGC();
    afx_msg void OnBnClicked30th();
    afx_msg void OnBnClickedClose();
    afx_msg void OnBnClickedExitMenu();
    afx_msg void OnBnClickedDummy3081();

    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnCancelMode();
    afx_msg void OnCaptureChanged(CWnd* pWnd);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);

    DECLARE_MESSAGE_MAP()

protected:
    int m_nLang;
    BOOL m_bExecuting;
    CBitmap m_bmpBack[4];
    CLauncherButton m_btnGameStart[4];
    CLauncherButton m_btnReadMe[4];
    CLauncherButton m_btnConfig[4];
    CLauncherButton m_btnWebManual[4];
    CLauncherButton m_btnSupport[4];
    CLauncherButton m_btnEnquete;
    CLauncherButton m_btnMyGC;
    CLauncherButton m_btn30th;
    CLauncherButton m_btnOfficialSite[4];
    CLauncherButton m_btnClose;
    CTransparentStatic m_staticVersion;
    CFont m_font;
    BOOL m_bDragging;
    CPoint m_ptDrag;
    COuterConfig* m_pConfig;
    std::vector<UINT> m_vecLang;
    int m_nPad;
};
