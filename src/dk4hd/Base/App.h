#pragma once

#include "BaseTypes.h"

class CActiveManager {
public:
    CActiveManager();

    void Init();
    void ChangeActive(BOOL bActive);
    void SetInactive(BOOL bInactive);
    void SetIconic(BOOL bIconic);
    BOOL IsActive();
    void SetEnabled(BOOL bEnabled);

    BOOL m_bActive;   // +0x00
    BOOL m_bInactive; // +0x04
    BOOL m_bIconic;   // +0x08
    BOOL m_bEnabled;  // +0x0C
};
static_assert(sizeof(CActiveManager) == 0x10, "CActiveManager size");

extern HINSTANCE g_hInstance;       // 0x140696700
extern CActiveManager g_ActiveManager; // 0x140696720

INT_PTR CALLBACK AboutDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
INT_PTR CALLBACK ConfigDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
void OnActivateApp(BOOL bInactive);
void OnIconicApp(BOOL bIconic);
BOOL IsAppActive();
