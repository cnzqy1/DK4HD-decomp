#pragma once

#include "stdafx.h"

class CMutexObject {
public:
    CMutexObject();
    virtual ~CMutexObject();

    void Close();
    BOOL Create(LPCTSTR lpszName);
    static BOOL CheckDuplicate(LPCTSTR lpszName, LPCTSTR lpszClassName);

protected:
    HANDLE m_hMutex;
};
