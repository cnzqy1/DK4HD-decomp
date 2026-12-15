#pragma once

#include "stdafx.h"

class CTransparentStatic : public CStatic {
public:
    CTransparentStatic();
    virtual ~CTransparentStatic();

protected:
    afx_msg LRESULT OnSetText(WPARAM wParam, LPARAM lParam);
    DECLARE_MESSAGE_MAP()
};
