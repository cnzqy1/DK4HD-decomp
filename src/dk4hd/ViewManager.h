#pragma once

#include "View.h"

struct SMouseReactor {
    CView* m_pView;     // +0x00
    POINT m_posLocal;   // +0x08
};

class CViewManager : public CView {
public:
    CViewManager();                                                         // 0x14029e6d0
    virtual ~CViewManager();                                                // 0x14029e920

    void Close();                                                           // 0x14029eb50
    void OnCloseView(CView* pView);                                         // 0x14029ebc0
    BOOL DispatchInput();                                                   // 0x14029ec70
    BOOL PumpMessage();                                                     // 0x14029f160
    CView* GetFocusView();                                                  // 0x14029f390
    BOOL HitTestView(CView* pRoot, POINT posScreen, SMouseReactor* pOut);   // 0x14029f460
    BOOL IsFocusTree(CView* pView);                                         // 0x14029f6d0
    void Open();                                                            // 0x14029f990
    void OnOpenView(CView* pView);                                          // 0x14029fa60
    void Sleep(DWORD dwMs);                                                 // 0x14029faf0
    BOOL DispatchKey(CView* pView, DWORD dwKey);                            // 0x14029fb80
    BOOL DispatchWheel(CView* pView, DWORD dwWheel);                        // 0x14029fc30
    void ReleaseCapture();                                                  // 0x14029fd50
    void RequestResetMouse();                                               // 0x14029fdd0
    void ReleaseHover();                                                    // 0x14029fdf0
    void ResetMouseState();                                                 // 0x14029fe70
    void SetCapture(CView* pView);                                          // 0x14029fec0

    void SetLocked(BOOL bLock) { m_bLocked = bLock; }                       // 0x14008ca60

    DWORD GetTick() {                                                       // 0x1400d6330
        return (DWORD)(GetTickCount64() % 0x100000000ULL);
    }
    DWORD GetElapsedTime(DWORD dwStart) {                                   // 0x1401ee2a0
        DWORD dwNow = GetTick();
        if (dwStart <= dwNow) {
            return dwNow - dwStart;
        } else {
            return dwNow + (0xFFFFFFFF - dwStart);
        }
    }
    BOOL IsCaptureView(const CView* pView) { return pView == m_pCaptureView; } // 0x14013d570
    BOOL IsHoverView(const CView* pView) { return pView == m_pHoverView; }     // 0x14009c170

    CView* m_pCaptureView;  // +0x80
    CView* m_pHoverView;    // +0x88
    DWORD m_dwLastTick;     // +0x90
    BOOL m_bLocked;         // +0x94
    BOOL m_bResetMouse;     // +0x98
};
static_assert(sizeof(CViewManager) == 0xA0, "CViewManager size");
static_assert(offsetof(CViewManager, m_pCaptureView) == 0x80, "CViewManager::m_pCaptureView");
static_assert(offsetof(CViewManager, m_pHoverView) == 0x88, "CViewManager::m_pHoverView");
static_assert(offsetof(CViewManager, m_dwLastTick) == 0x90, "CViewManager::m_dwLastTick");
static_assert(offsetof(CViewManager, m_bLocked) == 0x94, "CViewManager::m_bLocked");
static_assert(offsetof(CViewManager, m_bResetMouse) == 0x98, "CViewManager::m_bResetMouse");

extern CViewManager g_ViewManager; // 0x1442a9650

void WaitTimeOrTrigger(int nFrames, DWORD* pFlags); // 0x14029f790
void WaitInputRelease();                            // 0x14029ff20
void WaitTrigger();                                 // 0x14029ffb0
