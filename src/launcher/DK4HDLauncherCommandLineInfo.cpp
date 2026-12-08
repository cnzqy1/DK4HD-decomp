#include "stdafx.h"
#include "DK4HDLauncherCommandLineInfo.h"

// FUNCTION: LAUNCHER 0x430080
CDK4HDLauncherCommandLineInfo::CDK4HDLauncherCommandLineInfo()
    : m_nMode(0)
    , m_bMediaCenter(false) {
}

// FUNCTION: LAUNCHER 0x4300b0
CDK4HDLauncherCommandLineInfo::~CDK4HDLauncherCommandLineInfo() {
}

// FUNCTION: LAUNCHER 0x430110
void CDK4HDLauncherCommandLineInfo::ParseParam(const TCHAR* pszParam, BOOL bFlag, BOOL bLast) {
    if (bFlag) {
        TCHAR ch = *pszParam++;
        if (*pszParam == _T('\0')) {
            if (ch == _T('s') || ch == _T('S')) {
                m_nMode = 1;
            } else if (ch == _T('u') || ch == _T('U')) {
                m_nMode = 2;
            } else if (ch == _T('e') || ch == _T('E')) {
                m_nMode = 3;
            } else if (ch == _T('m') || ch == _T('M')) {
                m_bMediaCenter = true;
            }
        } else if (ch == _T('b') || ch == _T('B')) {
            switch (_ttoi(pszParam)) {
            case 1:
                m_nMode = 1;
                break;
            case 2:
                m_nMode = 2;
                break;
            case 3:
                m_nMode = 3;
                break;
            default:
                m_nMode = 0;
                break;
            }
            return;
        }
    }
    CCommandLineInfo::ParseParam(pszParam, bFlag, bLast);
}
