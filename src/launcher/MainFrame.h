#pragma once

#include "BaseView.h"

class CMainFrame : public CFrameWnd
{
public:
    CMainFrame();
    virtual ~CMainFrame();

    DECLARE_DYNCREATE(CMainFrame)

public:
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
    virtual BOOL LoadFrame(UINT nIDResource, DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE,
                           CWnd* pParentWnd = NULL, CCreateContext* pContext = NULL);

    void AdjustWindowSize(BOOL bCaption);
    BOOL ChangeView(CRuntimeClass* pViewClass, BOOL bUnused);
    void EnableCloseButton(BOOL bEnable);
    void SetActiveView(CBaseView* pView);
    void OnIdle();

protected:
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg void OnViewMain();
    afx_msg void OnAppExit();

    DECLARE_MESSAGE_MAP()

protected:
    CBaseView* m_pActiveView;
};
