#pragma once

#include "stdafx.h"

class CBaseView : public CDialog {
    DECLARE_DYNAMIC(CBaseView)

public:
    CBaseView();
    virtual ~CBaseView();

    BOOL Create(CWnd* pParentWnd);

protected:
    virtual void DoDataExchange(CDataExchange* pDX) override;
    virtual BOOL OnInitDialog() override;
    virtual void OnOK() override;
    virtual void OnCancel() override;
    virtual void PostNcDestroy() override;

    virtual void OnInitView();
    virtual UINT GetDialogID() const;

    DECLARE_MESSAGE_MAP()
};
