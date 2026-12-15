#pragma once

#include "BaseTypes.h"

struct IDirectInput8A;
class CKtglMouse;
class CKtglPad;

struct SKtglMouseDesc {
    SKtglMouseDesc(HWND hWnd, IDirectInput8A* pDI, DWORD dwFlags);

    HWND m_hWnd;             // +0x00
    IDirectInput8A* m_pDI;   // +0x08
    DWORD m_dwFlags;         // +0x10
};
static_assert(sizeof(SKtglMouseDesc) == 0x18, "SKtglMouseDesc size");

struct SKtglPadDesc {
    SKtglPadDesc(HWND hWnd, IDirectInput8A* pDI, DWORD dwFlags);

    HWND m_hWnd;             // +0x00
    IDirectInput8A* m_pDI;   // +0x08
    DWORD m_dwFlags;         // +0x10
};
static_assert(sizeof(SKtglPadDesc) == 0x18, "SKtglPadDesc size");

class CDInputManager {
public:
    CDInputManager();
    virtual ~CDInputManager();

    void CheckSwapMouseButton();
    BOOL Init();
    void Release();
    BOOL IsAnyKeyPressed(BOOL bHold);
    BOOL IsKeyPressed(int nKey, BOOL bHold);
    void ResetState();
    void ClearKeyState();
    void ResetMousePos();
    void ResetMouse();
    void SetKeyState2(int nKey1, int nKey2, SHORT sState);
    void SetKeyState(int nKey, SHORT sState);
    void OnActivate();
    void SetActive(BOOL bActive);
    void Update();
    void UpdateKeyAndPad();
    void UpdateKeyboard();
    void UpdatePad();
    void UpdateMouse();
    BOOL IsLButtonDown() const; // 0x140084c90 (CombatCrew.cpp)
    BOOL IsRButtonDown() const; // 0x1400d6b10 (EventAnimation.cpp)
    POINT GetMousePos(); // 0x140045870
    POINT GetMouseDelta();      // 0x14029f410 (ViewManager.cpp)
    int GetWheelDelta();        // 0x14029f440 (ViewManager.cpp)
    BOOL IsAnyInputHeld();      // 0x14029f630 (ViewManager.cpp)

    IDirectInput8A* m_pDirectInput; // +0x08
    BOOL m_bInitialized;            // +0x10
    int m_nField14;                 // +0x14
    CKtglMouse* m_pMouse;           // +0x18
    SKtglMouseDesc m_mouseDesc;     // +0x20..+0x37
    int m_nField38;                 // +0x38
    uint8_t pad_3C[0x08];           // +0x3C..+0x43
    BOOL m_bSwapMouseButton;        // +0x44
    POINT m_ptMousePos;             // +0x48
    POINT m_ptMouseDelta;           // +0x50
    int m_nWheelTotal;              // +0x58
    int m_nWheelDelta;              // +0x5C
    BOOL m_bLButton;                // +0x60
    BOOL m_bRButton;                // +0x64
    CKtglPad* m_pPad;               // +0x68
    SKtglPadDesc m_padDesc;         // +0x70..+0x87
    DWORD m_dwKeyTrig;              // +0x88
    DWORD m_dwKeyHold;              // +0x8C
    int m_bOrigNumLock;             // +0x90
};
static_assert(sizeof(CDInputManager) == 0x98, "CDInputManager size");
static_assert(offsetof(CDInputManager, m_pDirectInput) == 0x08, "m_pDirectInput offset");
static_assert(offsetof(CDInputManager, m_pMouse) == 0x18, "m_pMouse offset");
static_assert(offsetof(CDInputManager, m_mouseDesc) == 0x20, "m_mouseDesc offset");
static_assert(offsetof(CDInputManager, m_bSwapMouseButton) == 0x44, "m_bSwapMouseButton offset");
static_assert(offsetof(CDInputManager, m_ptMousePos) == 0x48, "m_ptMousePos offset");
static_assert(offsetof(CDInputManager, m_pPad) == 0x68, "m_pPad offset");
static_assert(offsetof(CDInputManager, m_padDesc) == 0x70, "m_padDesc offset");
static_assert(offsetof(CDInputManager, m_dwKeyTrig) == 0x88, "m_dwKeyTrig offset");
static_assert(offsetof(CDInputManager, m_bOrigNumLock) == 0x90, "m_bOrigNumLock offset");
