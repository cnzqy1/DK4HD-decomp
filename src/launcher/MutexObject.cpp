#include "stdafx.h"
#include "MutexObject.h"

// FUNCTION: LAUNCHER 0x42fef0
CMutexObject::CMutexObject()
    : m_hMutex(NULL) {
}

// FUNCTION: LAUNCHER 0x42ff10
CMutexObject::~CMutexObject() {
    if (m_hMutex != NULL) {
        CloseHandle(m_hMutex);
        m_hMutex = NULL;
    }
}

// FUNCTION: LAUNCHER 0x42ff90
void CMutexObject::Close() {
    if (m_hMutex != NULL) {
        CloseHandle(m_hMutex);
        m_hMutex = NULL;
    }
}

// FUNCTION: LAUNCHER 0x42ffb0
BOOL CMutexObject::Create(LPCTSTR lpszName) {
    m_hMutex = CreateMutexW(NULL, FALSE, lpszName);
    return m_hMutex != NULL;
}

// FUNCTION: LAUNCHER 0x42ffe0
BOOL CMutexObject::CheckDuplicate(LPCTSTR lpszName, LPCTSTR lpszClassName) {
    HANDLE hMutex = OpenMutexW(MUTEX_ALL_ACCESS, FALSE, lpszName);
    if (hMutex != NULL) {
        if (lpszClassName != NULL) {
            CWnd* pPrevWnd = CWnd::FindWindow(lpszClassName, NULL);
            if (pPrevWnd != NULL) {
                CWnd* pChildWnd = pPrevWnd->GetLastActivePopup();
                if (pPrevWnd->IsIconic()) {
                    pPrevWnd->ShowWindow(SW_RESTORE);
                }
                pChildWnd->SetForegroundWindow();
            }
        }
        CloseHandle(hMutex);
        return TRUE;
    }
    return FALSE;
}
