#pragma once

#include "stdafx.h"

class CDK4HDLauncherCommandLineInfo : public CCommandLineInfo {
public:
    CDK4HDLauncherCommandLineInfo();
    virtual ~CDK4HDLauncherCommandLineInfo();

    virtual void ParseParam(const TCHAR* pszParam, BOOL bFlag, BOOL bLast) override;

    int m_nMode;
    bool m_bMediaCenter;
};
