#include "stdafx.h"
#include "BaseView.h"

// FUNCTION: LAUNCHER 0x430be0
IMPLEMENT_DYNAMIC(CBaseView, CDialog)

// FUNCTION: LAUNCHER 0x430ab0
CBaseView::CBaseView()
    : CDialog() {
}

// FUNCTION: LAUNCHER 0x430ae0
CBaseView::~CBaseView() {
}

// FUNCTION: LAUNCHER 0x430bb0
void CBaseView::DoDataExchange(CDataExchange* pDX) {
    CDialog::DoDataExchange(pDX);
}

// FUNCTION: LAUNCHER 0x430bc0
BEGIN_MESSAGE_MAP(CBaseView, CDialog)
END_MESSAGE_MAP()

// FUNCTION: LAUNCHER 0x430b50
BOOL CBaseView::Create(CWnd* pParentWnd) {
    VERIFY(GetDialogID() != 0);
    return CDialog::Create(GetDialogID(), pParentWnd);
}

// FUNCTION: LAUNCHER 0x430c10
BOOL CBaseView::OnInitDialog() {
    CDialog::OnInitDialog();
    OnInitView();
    return TRUE;
}

// FUNCTION: LAUNCHER 0x430c40
void CBaseView::OnOK() {
}

// FUNCTION: LAUNCHER 0x430c00
void CBaseView::OnCancel() {
}

// FUNCTION: LAUNCHER 0x430c50
void CBaseView::PostNcDestroy() {
    delete this;
}

// FUNCTION: LAUNCHER 0x430c30
void CBaseView::OnInitView() {
}

// FUNCTION: LAUNCHER 0x430bd0
UINT CBaseView::GetDialogID() const {
    return 0;
}
