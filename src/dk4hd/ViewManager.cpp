#include "Base/UiLayout.h"

#include "ViewManager.h"
#include "Base/App.h"
#include "Base/DisplayManager.h"
#include "Base/InputManager.h"
#include "Base/MainWindow.h"

extern HACCEL g_hAccel; // 0x140696708

class CDk4Game {
public:
    BOOL IsRunning() const; // 0x1400a8ba0
    void RequestQuit(); // 0x1400d6b80
};
extern CDk4Game g_Dk4Game; // 0x1442988f0

#define DK4GAME_IS_RUNNING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsRunning())

// The original's input accessors (CDInputManager, Base/DInputManager.h): IsLButtonDown 0x140084c90 (CombatCrew.cpp),
// IsRButtonDown 0x1400d6b10 (EventAnimation.cpp); GetMouseDelta, GetWheelDelta and IsAnyInputHeld are defined here
int fn_1401ab060(const void* self);                                  // 0x1401ab060 (OceanScene.cpp): key trigger
extern CInputManager g_DInputManager; // 0x1442968f0
#define Input_IsLButtonDown(p) (reinterpret_cast<const CDInputManager*>(p)->IsLButtonDown())
#define Input_IsRButtonDown(p) (reinterpret_cast<const CDInputManager*>(p)->IsRButtonDown())
#define Input_GetKeyTrig(p) ((DWORD)fn_1401ab060(p))

#define g_InputManager (*reinterpret_cast<CInputManager*>(&g_DInputManager))

// GLOBAL: DK4HD 0x1442a9650 (init 0x14002aa30, dtor 0x14051f260)
CViewManager g_ViewManager;

// FUNCTION: DK4HD 0x14029e6d0
CViewManager::CViewManager() {
    m_pCaptureView = NULL;
    m_pHoverView = NULL;
    m_bLocked = FALSE;
    m_bResetMouse = FALSE;
}

// FUNCTION: DK4HD 0x14029e920
CViewManager::~CViewManager() {
}

// FUNCTION: DK4HD 0x14029eb50
void CViewManager::Close() {
    if (m_bActive) {
        ResetMouseState();
        m_bActive = FALSE;
    }
    m_bLocked = TRUE;
}

// FUNCTION: DK4HD 0x14029ebc0
void CViewManager::OnCloseView(CView* pView) {
    if (IsFocusChild(pView)) {
        ResetFocus(TRUE);
    }
    if (IsCaptureView(pView)) {
        ReleaseCapture();
    }
    if (m_pHoverView == pView) {
        ReleaseHover();
    }
}

// FUNCTION: DK4HD 0x14029ec70
BOOL CViewManager::DispatchInput() {
    BOOL bOldLButton = Input_IsLButtonDown(&g_DInputManager);
    BOOL bOldRButton = Input_IsRButtonDown(&g_DInputManager);
    DWORD dwOldKeyTrig = Input_GetKeyTrig(&g_DInputManager);
    g_InputManager.Update();
    if (!IsActive() || m_bLocked) {
        return FALSE;
    }
    if (GetHeadChild()) {
        if (!m_pCaptureView) {
            if (m_pFocusChild) {
                DWORD dwKey = Input_GetKeyTrig(&g_DInputManager);
                if (dwKey || (dwOldKeyTrig ^ dwKey)) {
                    if (DispatchKey(m_pFocusChild, dwKey)) {
                        return TRUE;
                    }
                }
            }
            int nWheel = g_InputManager.GetWheelDelta();
            if (nWheel) {
                if (DispatchWheel(GetHeadChild(), nWheel)) {
                    return TRUE;
                }
            }
        }
        SMouseReactor sMouseReactor;
        BOOL bHit = FALSE;
        if (m_pCaptureView) {
            sMouseReactor.m_pView = m_pCaptureView;
            sMouseReactor.m_posLocal = g_InputManager.GetMousePos() - m_pCaptureView->GetScreenPos();
            bHit = TRUE;
        } else {
            bHit = HitTestView(GetHeadChild(), g_InputManager.GetMousePos(), &sMouseReactor);
            if (m_pHoverView != sMouseReactor.m_pView) {
                CView* pOldHover = m_pHoverView;
                m_pHoverView = sMouseReactor.m_pView;
                if (pOldHover) {
                    pOldHover->OnMouseOver(FALSE);
                }
                if (m_pHoverView) {
                    m_pHoverView->OnMouseOver(TRUE);
                }
            }
        }
        if (bHit) {
            if (g_InputManager.GetMouseDelta() != POS_ZERO) {
                sMouseReactor.m_pView->OnMouseMove(sMouseReactor.m_posLocal);
            }
            BOOL bLButton = Input_IsLButtonDown(&g_DInputManager);
            BOOL bRButton = Input_IsRButtonDown(&g_DInputManager);
            if (bLButton) {
                if (!bOldLButton) {
                    if (sMouseReactor.m_pView->OnLButtonDown(sMouseReactor.m_posLocal)) {
                        return TRUE;
                    }
                }
            } else {
                if (bOldLButton) {
                    if (sMouseReactor.m_pView->OnLButtonUp(sMouseReactor.m_posLocal)) {
                        return TRUE;
                    }
                }
            }
            if (m_pCaptureView) {
                sMouseReactor.m_pView->OnMouseHold(sMouseReactor.m_posLocal, bLButton, bRButton);
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029f160
BOOL CViewManager::PumpMessage() {
    const DWORD dwFrameMs = 33;
    do {
        while (DK4GAME_IS_RUNNING()) {
            MSG msg;
            while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) {
                    g_Dk4Game.RequestQuit();
                    g_MainWindow.Release();
                    break;
                }
                if (!g_hAccel || !TranslateAcceleratorA(g_MainWindow.GetHwnd(), g_hAccel, &msg)) {
                    TranslateMessage(&msg);
                    DispatchMessageA(&msg);
                }
            }
            if (GetElapsedTime(m_dwLastTick) > dwFrameMs) {
                break;
            }
        }
        m_dwLastTick = GetTick();
    } while (!IsAppActive() && DK4GAME_IS_RUNNING());
    BOOL bRet = FALSE;
    if (DK4GAME_IS_RUNNING()) {
        g_DisplayManager.Update();
        if (m_bResetMouse) {
            m_bResetMouse = FALSE;
            ResetMouseState();
        }
        bRet = DispatchInput();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x14029f390
CView* CViewManager::GetFocusView() {
    CView* pCur = m_pFocusChild;
    while (pCur) {
        if (pCur->m_pFocusChild) {
            pCur = pCur->m_pFocusChild;
        } else {
            return pCur;
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029f410
POINT CDInputManager::GetMouseDelta() {
    return m_ptMouseDelta;
}

// FUNCTION: DK4HD 0x14029f440
int CDInputManager::GetWheelDelta() {
    return m_nWheelDelta;
}

// FUNCTION: DK4HD 0x14029f460
BOOL CViewManager::HitTestView(CView* pRoot, POINT posScreen, SMouseReactor* pOut) {
    CView* pCur = pRoot;
    while (pCur) {
        if (pCur->IsActive()) {
            POINT posClient = posScreen - pCur->GetPos();
            if (pCur->HitTest(posClient)) {
                if (pCur->GetHeadChild() && HitTestView(pCur->GetHeadChild(), posClient, pOut)) {
                    return TRUE;
                }
                pOut->m_pView = pCur;
                pOut->m_posLocal = posClient;
                return TRUE;
            }
            if (pCur->IsModalBarrier()) {
                break;
            }
        }
        pCur = (CView*)CSimpleList::GetNext(pCur);
    }
    pOut->m_pView = NULL;
    return FALSE;
}

// FUNCTION: DK4HD 0x14029f630
BOOL CDInputManager::IsAnyInputHeld() {
    return (IsAnyKeyPressed(TRUE) || Input_IsLButtonDown(this) || Input_IsRButtonDown(this)) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14029f6d0
BOOL CViewManager::IsFocusTree(CView* pView) {
    CView* pCur = m_pFocusChild;
    while (pCur && pCur->IsActive()) {
        if (pCur == pView) {
            return TRUE;
        }
        pCur = pCur->m_pFocusChild;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029f790
void WaitTimeOrTrigger(int nFrames, DWORD* pFlags) {
    g_ViewManager.SetLocked(TRUE);
    DWORD dwMask = 0x0F;
    if (pFlags) {
        dwMask = *pFlags;
        *pFlags = 0;
    }
    BOOL bInfinite = (nFrames > 960) ? TRUE : FALSE;
    while (DK4GAME_IS_RUNNING()) {
        g_ViewManager.PumpMessage();
        DWORD dwInput = 0;
        if (Input_IsLButtonDown(&g_DInputManager)) {
            dwInput |= 1;
        }
        if (Input_IsRButtonDown(&g_DInputManager)) {
            dwInput |= 2;
        }
        if (g_InputManager.IsKeyPressed(0, FALSE)) {
            dwInput |= 4;
        }
        if (g_InputManager.IsKeyPressed(1, FALSE)) {
            dwInput |= 8;
        }
        if ((dwMask & dwInput) || (bInfinite && dwInput)) {
            if (pFlags) {
                *pFlags = dwInput;
            }
            break;
        } else if (!bInfinite) {
            if (nFrames-- <= 0) {
                break;
            }
        }
    }
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x14029f990
void CViewManager::Open() {
    if (!m_bActive) {
        m_pCaptureView = NULL;
        m_pHoverView = NULL;
        m_dwLastTick = GetTick();
        ResetRepeatKey();
        m_bActive = TRUE;
        g_InputManager.Update();
        g_InputManager.ResetState();
    }
    m_bLocked = FALSE;
}

// FUNCTION: DK4HD 0x14029fa60
void CViewManager::OnOpenView(CView* pView) {
    if (pView->m_pParent == this) {
        if (pView->CanFocus()) {
            ChangeFocus(pView, TRUE);
        }
        ResetMouseState();
    }
}

// FUNCTION: DK4HD 0x14029faf0
void CViewManager::Sleep(DWORD dwMs) {
    SetLocked(TRUE);
    DWORD dwStart = GetTick();
    while (GetElapsedTime(dwStart) < dwMs) {
        PumpMessage();
    }
    SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x14029fb80
BOOL CViewManager::DispatchKey(CView* pView, DWORD dwKey) {
    while (pView && pView->IsActive() && pView->CanFocus()) {
        if (pView->OnKey(&dwKey)) {
            return TRUE;
        }
        pView = pView->m_pFocusChild;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029fc30
BOOL CViewManager::DispatchWheel(CView* pView, DWORD dwWheel) {
    CView* pCur = pView;
    while (pCur) {
        if (pCur->IsActive()) {
            if (pCur->OnChar(dwWheel)) {
                return TRUE;
            }
            if (pCur->GetHeadChild() && DispatchWheel(pCur->GetHeadChild(), dwWheel)) {
                return TRUE;
            }
            if (pCur->IsModalBarrier()) {
                break;
            }
        }
        pCur = (CView*)CSimpleList::GetNext(pCur);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029fd50
void CViewManager::ReleaseCapture() {
    if (m_pCaptureView) {
        CView* pView = m_pCaptureView;
        m_pCaptureView = NULL;
        pView->OnLoseCapture();
    }
}

// FUNCTION: DK4HD 0x14029fdd0
void CViewManager::RequestResetMouse() {
    m_bResetMouse = TRUE;
}

// FUNCTION: DK4HD 0x14029fdf0
void CViewManager::ReleaseHover() {
    if (m_pHoverView) {
        CView* pView = m_pHoverView;
        m_pHoverView = NULL;
        pView->OnMouseOver(FALSE);
    }
}

// FUNCTION: DK4HD 0x14029fe70
void CViewManager::ResetMouseState() {
    ReleaseCapture();
    ReleaseHover();
}

// FUNCTION: DK4HD 0x14029fec0
void CViewManager::SetCapture(CView* pView) {
    ReleaseCapture();
    m_pCaptureView = pView;
}

// FUNCTION: DK4HD 0x14029ff20
void WaitInputRelease() {
    g_ViewManager.SetLocked(TRUE);
    while (DK4GAME_IS_RUNNING() && g_InputManager.IsAnyInputHeld()) {
        g_ViewManager.PumpMessage();
    }
    g_ViewManager.SetLocked(FALSE);
}

// FUNCTION: DK4HD 0x14029ffb0
void WaitTrigger() {
    CWaitTriggerView cWaitView;
    cWaitView.Create(g_DisplayManager.GetPrimaryRect(), -1, NULL);
    cWaitView.Open();
    cWaitView.Modal(-1);
    cWaitView.Close();
    cWaitView.Release();
}
