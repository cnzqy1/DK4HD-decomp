#include "stdafx.h"
#include <afxpriv.h>
#include "MainFrame.h"
#include "DK4HDLauncherView.h"

// FUNCTION: LAUNCHER 0x434bf0
IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

// FUNCTION: LAUNCHER 0x434cf0
BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
    ON_WM_CREATE()
    ON_WM_SYSCOMMAND()
    ON_WM_ERASEBKGND()
    ON_COMMAND(32771, &CMainFrame::OnViewMain)
    ON_COMMAND(32779, &CMainFrame::OnAppExit)
END_MESSAGE_MAP()

// FUNCTION: LAUNCHER 0x434720
CMainFrame::CMainFrame()
    : m_pActiveView(NULL)
{
}

// FUNCTION: LAUNCHER 0x434750
CMainFrame::~CMainFrame()
{
}

// FUNCTION: LAUNCHER 0x434930
void CMainFrame::AdjustWindowSize(BOOL bCaption)
{
    CRect rcView(0, 0, 0, 0);
    m_pActiveView->GetWindowRect(&rcView);

    if (bCaption)
    {
        ModifyStyle(0, WS_CAPTION, SWP_FRAMECHANGED);
    }
    else
    {
        ModifyStyle(WS_CAPTION, 0, SWP_FRAMECHANGED);
    }

    ::AdjustWindowRectEx(&rcView, GetStyle(), FALSE, GetExStyle());

    CRect rcWnd(0, 0, 0, 0);
    GetWindowRect(&rcWnd);
    if (rcWnd.IsRectEmpty())
    {
        SetWindowPos(NULL, 0, 0, rcView.Width(), rcView.Height(), SWP_NOMOVE | SWP_NOZORDER);
        return;
    }

    CRect rcWork(0, 0, 0, 0);
    ::SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0);

    int x = rcWnd.left + (rcWnd.Width() - rcView.Width()) / 2;
    int y = rcWnd.top + (rcWnd.Height() - rcView.Height()) / 2;

    if (x < rcWork.left)
    {
        x = rcWork.left;
    }
    else if (x + rcView.Width() > rcWork.right)
    {
        x = rcWork.right - (rcView.right - rcView.left);
    }

    if (y < rcWork.top)
    {
        y = rcWork.top;
    }
    else if (y + rcView.Height() > rcWork.bottom)
    {
        y = rcWork.bottom - (rcView.bottom - rcView.top);
    }

    SetWindowPos(NULL, x, y, rcView.Width(), rcView.Height(), SWP_NOZORDER);
}

// FUNCTION: LAUNCHER 0x434b00
BOOL CMainFrame::ChangeView(CRuntimeClass* pViewClass, BOOL bUnused)
{
    CBaseView* pOldView = m_pActiveView;
    if (pOldView != NULL && pOldView->IsKindOf(pViewClass))
    {
        return TRUE;
    }

    CWaitCursor wait;
    CBaseView* pNewView = (CBaseView*)pViewClass->CreateObject();
    if (pNewView == NULL)
    {
        return FALSE;
    }

    if (!pNewView->Create(this))
    {
        return FALSE;
    }

    SetActiveView(pNewView);
    if (pOldView != NULL)
    {
        pOldView->DestroyWindow();
    }

    return TRUE;
}

// FUNCTION: LAUNCHER 0x434c90
void CMainFrame::EnableCloseButton(BOOL bEnable)
{
    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL)
    {
        if (bEnable)
        {
            pSysMenu->EnableMenuItem(SC_CLOSE, MF_BYCOMMAND | MF_ENABLED);
        }
        else
        {
            pSysMenu->EnableMenuItem(SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);
        }
    }
}

// FUNCTION: LAUNCHER 0x434d30
BOOL CMainFrame::LoadFrame(UINT nIDResource, DWORD dwDefaultStyle, CWnd* pParentWnd, CCreateContext* pContext)
{
    dwDefaultStyle &= ~FWS_ADDTOTITLE;
    if (!CFrameWnd::LoadFrame(nIDResource, dwDefaultStyle, pParentWnd, pContext))
    {
        return FALSE;
    }

    SetMenu(NULL);
    ::DestroyMenu(m_hMenuDefault);
    m_hMenuDefault = NULL;

    CMenu* pSysMenu = GetSystemMenu(FALSE);
    if (pSysMenu != NULL)
    {
        pSysMenu->RemoveMenu(SC_SIZE, MF_BYCOMMAND);
        pSysMenu->RemoveMenu(SC_MINIMIZE, MF_BYCOMMAND);
        pSysMenu->RemoveMenu(SC_MAXIMIZE, MF_BYCOMMAND);
        pSysMenu->RemoveMenu(SC_RESTORE, MF_BYCOMMAND);

        for (int i = pSysMenu->GetMenuItemCount(); i >= 0; --i)
        {
            if (pSysMenu->GetMenuItemID(i) == 0)
            {
                pSysMenu->RemoveMenu(i, MF_BYPOSITION);
            }
        }
    }

    ModifyStyle(WS_CAPTION, 0);
    OnViewMain();

    CRect rcClient(0, 0, CDK4HDLauncherView::WINDOW_WIDTH, CDK4HDLauncherView::WINDOW_HEIGHT);
    CBaseView* pView = (CBaseView*)GetDlgItem(AFX_IDW_PANE_FIRST);
    if (pView != NULL)
    {
        SetActiveView(pView);
        ::AdjustWindowRectEx(&rcClient, pView->GetStyle(), FALSE, pView->GetExStyle());
    }

    ::AdjustWindowRectEx(&rcClient, GetStyle(), FALSE, GetExStyle());
    SetWindowPos(NULL, 0, 0, rcClient.Width(), rcClient.Height(), SWP_NOMOVE | SWP_NOZORDER);
    CenterWindow();
    SendMessageToDescendants(WM_INITIALUPDATE, 0, 0, TRUE, TRUE);
    return TRUE;
}

// FUNCTION: LAUNCHER 0x434ff0
void CMainFrame::OnAppExit()
{
    CDK4HDLauncherView* pView = DYNAMIC_DOWNCAST(CDK4HDLauncherView, m_pActiveView);
    if (pView != NULL)
    {
        pView->PostMessage(WM_COMMAND, 0x800b, 0);
    }
}

// FUNCTION: LAUNCHER 0x435030
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
    {
        return -1;
    }
    return 0;
}

// FUNCTION: LAUNCHER 0x435050
BOOL CMainFrame::OnEraseBkgnd(CDC* /*pDC*/)
{
    return TRUE;
}

// FUNCTION: LAUNCHER 0x435060
void CMainFrame::OnViewMain()
{
    if (ChangeView(RUNTIME_CLASS(CDK4HDLauncherView), TRUE))
    {
        AdjustWindowSize(FALSE);
        EnableCloseButton(TRUE);
    }
}

// FUNCTION: LAUNCHER 0x4350c0
void CMainFrame::OnIdle()
{
}

// FUNCTION: LAUNCHER 0x4350d0
void CMainFrame::OnSysCommand(UINT nID, LPARAM lParam)
{
    if ((nID & 0xFFF0) == SC_CLOSE)
    {
        if (GetSystemMenu(FALSE)->GetMenuState(SC_CLOSE, MF_BYCOMMAND) & (MF_DISABLED | MF_GRAYED))
        {
            return;
        }
        CFrameWnd::OnSysCommand(nID, lParam);
    }
    else
    {
        CFrameWnd::OnSysCommand(nID, lParam);
    }
}

// FUNCTION: LAUNCHER 0x435140
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CFrameWnd::PreCreateWindow(cs))
    {
        return FALSE;
    }
    cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
    cs.style = WS_SYSMENU;
    cs.lpszClass = _T("KT_DK4HD_LAUNCHER_WINDOW");
    return TRUE;
}

// FUNCTION: LAUNCHER 0x435190
void CMainFrame::SetActiveView(CBaseView* pView)
{
    if (m_pActiveView != NULL)
    {
        m_pActiveView->ShowWindow(SW_HIDE);
        m_pActiveView->SetDlgCtrlID(AFX_IDW_PANE_FIRST + 100);
    }
    m_pActiveView = pView;
    m_pActiveView->SetDlgCtrlID(AFX_IDW_PANE_FIRST);
    m_pActiveView->ShowWindow(SW_SHOW);
}
