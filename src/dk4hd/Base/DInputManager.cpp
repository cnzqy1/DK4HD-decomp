#include "DInputManager.h"
#include "Config.h"
#include <dinput.h>
#include <string.h>

// External globals & canonical KTGL/Base functions
class CMainWindow {
public:
    HWND GetHwnd();                  // 0x140032c00
};
extern CMainWindow g_MainWindow;     // 0x1442969f8
extern HINSTANCE g_hInstance;        // 0x140696700
extern CConfig g_Config;             // 0x144296780

extern POINT operator-(const POINT& a, const POINT& b); // 0x14002c590

extern void* GetKtglContext(int nIdx); // 0x14003caf0

struct KtDiCreateParam;
struct KtMouseBounds;
class KtDx11RenderTarget {
public:
    void* GetBlock164();               // 0x1402f8d80
};
class KtPad {
public:
    static KtPad* Create(const KtDiCreateParam* param); // 0x1402b40c0
    bool Update();                                      // 0x1402b4570
};
class KtMouse {
public:
    static KtMouse* Create(const KtMouseBounds* bounds, const KtDiCreateParam* param); // 0x1402b5660
    bool Update();                                                                     // 0x1402b58e0
};

struct SKtglSystem {
    static SKtglSystem* GetInstance();
    void Lock();
    void Unlock();

    uint8_t pad_00[0x90];
    CRITICAL_SECTION m_cs; // +0x90
};
struct KtglContext;
extern KtglContext* g_ktgl; // 0x1442ce508 (canonical singleton in ktgl_core.cpp)

class CKtglContext {
public:
    void* GetDevice(int nIdx);

    uint8_t pad_00[0x30B8];
    void* m_pDevice; // +0x30B8
};

class CKtglRefObject {
public:
    virtual void vfunc_00() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_10() = 0;
    virtual void OnDestroy() = 0; // +0x18

    int Release();

    int m_nRefCount; // +0x08
};

class CKtglMouse : public CKtglRefObject {
public:
    int GetButtonState(int nButton);
    void GetDelta(int* px, int* py, int* pz, int* pt);
    void SetPos(int x, int y);
    char Update(); // 0x1402b58e0

    uint8_t pad_10[0x48];
    uint8_t m_prevButtons[8]; // +0x58
    uint8_t pad_60[0x04];     // +0x60
    int m_nDeltaX;            // +0x64
    int m_nDeltaY;            // +0x68
    int m_nDeltaZ;            // +0x6C
    uint8_t m_curButtons[8];  // +0x70
    uint8_t pad_78[0x04];     // +0x78
    int m_nMinX;              // +0x7C
    int m_nMinY;              // +0x80
    int m_nMaxX;              // +0x84
    int m_nMaxY;              // +0x88
    int m_nPosX;              // +0x8C
    int m_nPosY;              // +0x90
};
static_assert(offsetof(CKtglMouse, m_prevButtons) == 0x58, "m_prevButtons offset");
static_assert(offsetof(CKtglMouse, m_nDeltaX) == 0x64, "m_nDeltaX offset");
static_assert(offsetof(CKtglMouse, m_curButtons) == 0x70, "m_curButtons offset");
static_assert(offsetof(CKtglMouse, m_nMinX) == 0x7C, "m_nMinX offset");
static_assert(offsetof(CKtglMouse, m_nPosY) == 0x90, "m_nPosY offset");

class CKtglPad : public CKtglRefObject {
public:
    void GetLeftStick(float* pfX, float* pfY);
    char IsButtonDown(int nButton);
    char Update(); // 0x1402b4570

    uint8_t pad_10[0x14C];
    char m_bActive;           // +0x15C
    uint8_t pad_15D[0x03];    // +0x15D
    int m_nStickX;            // +0x160
    int m_nStickY;            // +0x164
    uint8_t pad_168[0x28];    // +0x168..+0x18F
    uint8_t m_byButtons[128]; // +0x190..+0x20F
    uint8_t pad_210[0x64];    // +0x210..+0x273
    int m_nDeadMinX;          // +0x274
    int m_nDeadMaxX;          // +0x278
    int m_nDeadMinY;          // +0x27C
    int m_nDeadMaxY;          // +0x280
};
static_assert(offsetof(CKtglPad, m_bActive) == 0x15C, "m_bActive offset");
static_assert(offsetof(CKtglPad, m_nStickX) == 0x160, "m_nStickX offset");
static_assert(offsetof(CKtglPad, m_byButtons) == 0x190, "m_byButtons offset");
static_assert(offsetof(CKtglPad, m_nDeadMinX) == 0x274, "m_nDeadMinX offset");

struct SJoyEnumContext {
    IDirectInputA* pDI;           // +0x00
    IDirectInputDevice2A* pDev2;  // +0x08
};

static const POINT c_ptZero = { 0, 0 };
static int s_nMouseProbeCount = 0; // 0x1442967c4
static int s_nPadProbeCount = 0;   // 0x1442967c8

static DWORD KeyBit(int nKey);
static BOOL CheckKeyBit(DWORD dwMask, int nKey);
HRESULT SetDIDwordProperty(LPDIRECTINPUTDEVICEA pdev, REFGUID guidProperty, DWORD dwObject, DWORD dwHow, DWORD dwValue);

// FUNCTION: DK4HD 0x140040f40
CDInputManager::CDInputManager()
    : m_pDirectInput(NULL)
    , m_bInitialized(0)
    , m_nField14(0)
    , m_pMouse(NULL)
    , m_mouseDesc(NULL, NULL, 5)
    , m_nField38(0)
    , m_bSwapMouseButton(0)
    , m_pPad(NULL)
    , m_padDesc(NULL, NULL, 6)
    , m_dwKeyTrig(0)
    , m_dwKeyHold(0) {
}

// FUNCTION: DK4HD 0x140041060
SKtglMouseDesc::SKtglMouseDesc(HWND hWnd, IDirectInput8A* pDI, DWORD dwFlags) {
    m_hWnd = hWnd;
    m_pDI = pDI;
    m_dwFlags = dwFlags;
}

// FUNCTION: DK4HD 0x1400410c0
SKtglPadDesc::SKtglPadDesc(HWND hWnd, IDirectInput8A* pDI, DWORD dwFlags) {
    m_hWnd = hWnd;
    m_pDI = pDI;
    m_dwFlags = dwFlags;
}

// FUNCTION: DK4HD 0x140041120
CDInputManager::~CDInputManager() {
    Release();
}

// FUNCTION: DK4HD 0x1400411f0
void CDInputManager::CheckSwapMouseButton() {
    m_bSwapMouseButton = SwapMouseButton(FALSE);
    SwapMouseButton(m_bSwapMouseButton);
}

// FUNCTION: DK4HD 0x140041250
BOOL CDInputManager::Init() {
    HWND hWnd = g_MainWindow.GetHwnd();
    m_nField14 = g_Config.m_nFullScreen;
    HRESULT hr = DirectInput8Create(g_hInstance, DIRECTINPUT_VERSION, IID_IDirectInput8A, (void**)&m_pDirectInput, NULL);
    if (hr != DI_OK) {
        return FALSE;
    }
    m_padDesc = SKtglPadDesc(hWnd, m_pDirectInput, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);
    m_mouseDesc = SKtglMouseDesc(hWnd, m_pDirectInput, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);
    m_bInitialized = TRUE;
    m_bOrigNumLock = GetKeyState(VK_NUMLOCK) & 1;
    BYTE abyKey[256];
    if (GetKeyboardState(abyKey)) {
        abyKey[VK_NUMLOCK] |= 1;
        SetKeyboardState(abyKey);
    }
    ResetState();
    return TRUE;
}

// FUNCTION: DK4HD 0x140041480
void CDInputManager::Release() {
    if (m_pMouse != NULL) {
        m_pMouse->Release();
        m_pMouse = NULL;
    }
    if (m_pPad != NULL) {
        m_pPad->Release();
        m_pPad = NULL;
    }
    if (m_pDirectInput != NULL) {
        m_pDirectInput->Release();
        m_pDirectInput = NULL;
    }
    m_bInitialized = 0;
    m_nField14 = 0;
    m_nField38 = 0;
    m_dwKeyTrig = 0;
    m_dwKeyHold = 0;
    if (!m_bOrigNumLock) {
        BYTE abyKey[256];
        if (GetKeyboardState(abyKey)) {
            abyKey[VK_NUMLOCK] &= ~1;
            SetKeyboardState(abyKey);
        }
    }
}

// FUNCTION: DK4HD 0x140041690
void SKtglSystem::Lock() {
    EnterCriticalSection(&m_cs);
}

// FUNCTION: DK4HD 0x1400416e0
BOOL CALLBACK EnumJoysticksCallback(LPCDIDEVICEINSTANCEA pdidInstance, LPVOID pvRef) {
    SJoyEnumContext* pCtx = (SJoyEnumContext*)pvRef;
    IDirectInputA* pdi = pCtx->pDI;
    LPDIRECTINPUTDEVICEA pdev;

    if (pdi->CreateDevice(pdidInstance->guidInstance, &pdev, NULL) != DI_OK) {
        OutputDebugStringA("IDirectInput::CreateDevice FAILED\n");
        return DIENUM_CONTINUE;
    }

    if (pdev->SetDataFormat(&c_dfDIJoystick) != DI_OK) {
        OutputDebugStringA("IDirectInputDevice::SetDataFormat FAILED\n");
        pdev->Release();
        return DIENUM_CONTINUE;
    }

    if (pdev->SetCooperativeLevel(g_MainWindow.GetHwnd(), DISCL_FOREGROUND | DISCL_NONEXCLUSIVE) != DI_OK) {
        OutputDebugStringA("IDirectInputDevice::SetCooperativeLevel FAILED\n");
        pdev->Release();
        return DIENUM_CONTINUE;
    }

    DIPROPRANGE diprg;
    memset(&diprg, 0, sizeof(diprg));
    diprg.diph.dwSize = sizeof(diprg);
    diprg.diph.dwHeaderSize = sizeof(diprg.diph);
    diprg.diph.dwObj = DIJOFS_X;
    diprg.diph.dwHow = DIPH_BYOFFSET;
    diprg.lMin = -1000;
    diprg.lMax = 1000;

    if (pdev->SetProperty(DIPROP_RANGE, &diprg.diph) != DI_OK) {
        OutputDebugStringA("IDirectInputDevice::SetProperty(DIPH_RANGE) FAILED\n");
        pdev->Release();
        return DIENUM_CONTINUE;
    }

    diprg.diph.dwObj = DIJOFS_Y;
    if (pdev->SetProperty(DIPROP_RANGE, &diprg.diph) != DI_OK) {
        OutputDebugStringA("IDirectInputDevice::SetProperty(DIPH_RANGE) FAILED\n");
        pdev->Release();
        return DIENUM_CONTINUE;
    }

    if (SetDIDwordProperty(pdev, DIPROP_DEADZONE, DIJOFS_X, DIPH_BYOFFSET, 5000) != DI_OK) {
        OutputDebugStringA("IDirectInputDevice::SetProperty(DIPH_DEADZONE) FAILED\n");
        pdev->Release();
        return DIENUM_CONTINUE;
    }

    if (SetDIDwordProperty(pdev, DIPROP_DEADZONE, DIJOFS_Y, DIPH_BYOFFSET, 5000) != DI_OK) {
        OutputDebugStringA("IDirectInputDevice::SetProperty(DIPH_DEADZONE) FAILED\n");
        pdev->Release();
        return DIENUM_CONTINUE;
    }

    if (pdev->QueryInterface(IID_IDirectInputDevice2A, (void**)&pCtx->pDev2) != DI_OK) {
        OutputDebugStringA("QueryInterface(IID_IDirectInputDevice2) FAILED\n");
        pdev->Release();
        return DIENUM_CONTINUE;
    }

    pdev->Release();
    return DIENUM_STOP;
}

// FUNCTION: DK4HD 0x140041b00
void* CKtglContext::GetDevice(int nIdx) {
    return (nIdx == 0) ? m_pDevice : NULL;
}

// FUNCTION: DK4HD 0x140041b60
static DWORD KeyBit(int nKey) {
    return 1 << nKey;
}

// FUNCTION: DK4HD 0x140041bb0
int CKtglMouse::GetButtonState(int nButton) {
    return m_prevButtons[nButton]
        ? (m_curButtons[nButton] ? 2 : 1)
        : (m_curButtons[nButton] ? 3 : 0);
}

// FUNCTION: DK4HD 0x140041c70
void CKtglPad::GetLeftStick(float* pfX, float* pfY) {
    if (m_bActive) {
        *pfX = (float)((m_nDeadMinX <= m_nStickX && m_nStickX <= m_nDeadMaxX) ? 0 : m_nStickX) / 128.0f;
        *pfY = (float)((m_nDeadMinY <= m_nStickY && m_nStickY <= m_nDeadMaxY) ? 0 : (-1 - m_nStickY)) / 128.0f;
    } else {
        *pfX = 0.0f;
        *pfY = 0.0f;
    }
}

// FUNCTION: DK4HD 0x140041de0
SKtglSystem* SKtglSystem::GetInstance() {
    return reinterpret_cast<SKtglSystem*>(g_ktgl);
}

// FUNCTION: DK4HD 0x140041df0
void CKtglMouse::GetDelta(int* px, int* py, int* pz, int* pt) {
    *px = m_nDeltaX;
    *py = m_nDeltaY;
    *pz = m_nDeltaZ;
    *pt = 0;
}

// FUNCTION: DK4HD 0x140041e60
BOOL CDInputManager::IsAnyKeyPressed(BOOL bHold) {
    if (bHold) {
        return (m_dwKeyHold > 0) ? TRUE : FALSE;
    } else {
        return (m_dwKeyTrig > 0) ? TRUE : FALSE;
    }
}

// FUNCTION: DK4HD 0x140041f00
static BOOL CheckKeyBit(DWORD dwMask, int nKey) {
    return ((dwMask & KeyBit(nKey)) > 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140041f70
BOOL CDInputManager::IsKeyPressed(int nKey, BOOL bHold) {
    if (bHold) {
        return CheckKeyBit(m_dwKeyHold, nKey);
    } else {
        return CheckKeyBit(m_dwKeyTrig, nKey);
    }
}

// FUNCTION: DK4HD 0x140041ff0
char CKtglPad::IsButtonDown(int nButton) {
    return (m_bActive && nButton < 128) ? (m_byButtons[nButton] != 0) : 0;
}

// FUNCTION: DK4HD 0x140042090
void SKtglSystem::Unlock() {
    LeaveCriticalSection(&m_cs);
}

// FUNCTION: DK4HD 0x1400420e0
int CKtglRefObject::Release() {
    SKtglSystem::GetInstance()->Lock();
    int nRef = --m_nRefCount;
    SKtglSystem::GetInstance()->Unlock();
    if (nRef == 0) {
        OnDestroy();
    }
    return nRef;
}

// FUNCTION: DK4HD 0x140042180
void CDInputManager::ResetState() {
    ClearKeyState();
    ResetMouse();
}

// FUNCTION: DK4HD 0x1400421d0
void CDInputManager::ClearKeyState() {
    m_dwKeyTrig = 0;
    m_dwKeyHold = 0;
}

// FUNCTION: DK4HD 0x140042200
void CDInputManager::ResetMousePos() {
    GetCursorPos(&m_ptMousePos);
    ScreenToClient(g_MainWindow.GetHwnd(), &m_ptMousePos);
    m_ptMouseDelta = c_ptZero;
    m_nWheelTotal = 0;
    m_nWheelDelta = 0;
}

// FUNCTION: DK4HD 0x1400422b0
void CDInputManager::ResetMouse() {
    ResetMousePos();
    m_bLButton = 0;
    m_bRButton = 0;
    CheckSwapMouseButton();
}

// FUNCTION: DK4HD 0x140042320
void CKtglMouse::SetPos(int x, int y) {
    m_nPosX = (x >= m_nMaxX) ? m_nMaxX : ((x <= m_nMinX) ? m_nMinX : x);
    m_nPosY = (y >= m_nMaxY) ? m_nMaxY : ((y <= m_nMinY) ? m_nMinY : y);
}

// FUNCTION: DK4HD 0x140042450
HRESULT SetDIDwordProperty(LPDIRECTINPUTDEVICEA pdev, REFGUID guidProperty, DWORD dwObject, DWORD dwHow, DWORD dwValue) {
    DIPROPDWORD dipdw;
    dipdw.diph.dwSize = sizeof(dipdw);
    dipdw.diph.dwHeaderSize = sizeof(dipdw.diph);
    dipdw.diph.dwObj = dwObject;
    dipdw.diph.dwHow = dwHow;
    dipdw.dwData = dwValue;
    return pdev->SetProperty(guidProperty, &dipdw.diph);
}

// FUNCTION: DK4HD 0x140042530
void CDInputManager::SetKeyState2(int nKey1, int nKey2, SHORT sState) {
    if (sState != 0) {
        DWORD dwBit1 = 1 << nKey1;
        DWORD dwBit2 = 1 << nKey2;
        if (sState & 0x8000) {
            m_dwKeyHold |= dwBit1;
            m_dwKeyHold |= dwBit2;
        }
        m_dwKeyTrig |= dwBit1;
        m_dwKeyTrig |= dwBit2;
    }
}

// FUNCTION: DK4HD 0x140042660
void CDInputManager::SetKeyState(int nKey, SHORT sState) {
    if (sState != 0) {
        DWORD dwBit = 1 << nKey;
        if (sState & 0x8000) {
            m_dwKeyHold |= dwBit;
        }
        m_dwKeyTrig |= dwBit;
    }
}

// FUNCTION: DK4HD 0x140042720
void CDInputManager::OnActivate() {
}

// FUNCTION: DK4HD 0x140042730
void CDInputManager::Update() {
    if (m_bInitialized) {
        UpdateKeyAndPad();
        UpdateMouse();
        if (m_bRButton) {
            m_dwKeyHold |= 2;
            m_dwKeyTrig |= 2;
        }
    }
}

// FUNCTION: DK4HD 0x1400427d0
void CDInputManager::UpdateKeyAndPad() {
    ClearKeyState();
    UpdatePad();
    UpdateKeyboard();
}

// FUNCTION: DK4HD 0x140042830
void CDInputManager::UpdateKeyboard() {
    SHORT sTab = GetAsyncKeyState(VK_TAB);
    SHORT sShift = GetAsyncKeyState(VK_SHIFT);
    SHORT sShiftTab = 0;
    if (sShift & 0x8000) {
        sShiftTab = sTab;
        sTab = 0;
    }

    SHORT sNumLock = GetKeyState(VK_NUMLOCK);
    if ((sNumLock & 0x8000) || !(sNumLock & 1)) {
        BYTE abyKey[256];
        if (GetKeyboardState(abyKey)) {
            abyKey[VK_NUMLOCK] |= 1;
            SetKeyboardState(abyKey);
        }
    }

    SetKeyState(0, GetAsyncKeyState(VK_RETURN) | GetAsyncKeyState(VK_SPACE));
    SetKeyState(1, GetAsyncKeyState(VK_ESCAPE) | GetAsyncKeyState(VK_NUMPAD0));
    SetKeyState(2, GetAsyncKeyState(VK_ADD) | sTab);
    SetKeyState(3, GetAsyncKeyState(VK_SUBTRACT) | sShiftTab);
    SetKeyState(7, GetAsyncKeyState(VK_NUMPAD4));
    SetKeyState(5, GetAsyncKeyState(VK_NUMPAD6));
    SetKeyState(4, GetAsyncKeyState(VK_NUMPAD8) | GetAsyncKeyState(VK_UP));
    SetKeyState(6, GetAsyncKeyState(VK_NUMPAD2) | GetAsyncKeyState(VK_DOWN));
    SetKeyState(8, GetAsyncKeyState(VK_LEFT));
    SetKeyState(9, GetAsyncKeyState(VK_RIGHT));
    SetKeyState2(7, 4, GetAsyncKeyState(VK_NUMPAD7));
    SetKeyState2(5, 4, GetAsyncKeyState(VK_NUMPAD9));
    SetKeyState2(5, 6, GetAsyncKeyState(VK_NUMPAD3));
    SetKeyState2(7, 6, GetAsyncKeyState(VK_NUMPAD1));
    SetKeyState(10, GetAsyncKeyState(VK_F1));
    SetKeyState(11, GetAsyncKeyState(VK_F2));
    SetKeyState(12, GetAsyncKeyState(VK_F3));
    SetKeyState(13, GetAsyncKeyState(VK_F4));
    SetKeyState(14, GetAsyncKeyState(VK_F5));
}

// FUNCTION: DK4HD 0x140042d60
void CDInputManager::UpdatePad() {
    CKtglPad* pPad = NULL;
    if (m_pPad == NULL) {
        if (s_nPadProbeCount == 60) {
            m_pPad = reinterpret_cast<CKtglPad*>(KtPad::Create(reinterpret_cast<const KtDiCreateParam*>(&m_padDesc)));
            s_nPadProbeCount = 0;
        } else {
            ++s_nPadProbeCount;
        }
    }
    pPad = m_pPad;
    if (pPad != NULL && (signed char)reinterpret_cast<KtPad*>(pPad)->Update()) {
        struct SButtonMap {
            int nKey;
            int nButton;
        };
        SButtonMap buttons[15] = {
            { 4, 0x15 },
            { 5, 0x16 },
            { 6, 0x17 },
            { 7, 0x18 },
            { 1, 2 },
            { 0, 3 },
            { 3, 0 },
            { 2, 1 },
            { 8, 4 },
            { 9, 5 },
            { 10, 6 },
            { 11, 7 },
            { 12, 11 },
            { 13, 10 },
            { 14, 8 },
        };

        if (pPad != NULL) {
            for (unsigned int i = 0; i < sizeof(buttons) / sizeof(buttons[0]); ++i) {
                if (pPad->IsButtonDown(buttons[i].nButton)) {
                    m_dwKeyHold |= (1 << buttons[i].nKey);
                }
            }

            float posx;
            float posy;
            pPad->GetLeftStick(&posx, &posy);

            struct SStickMap {
                int nKey;
                float fVal;
            };
            SStickMap sticks[4] = {
                { 4, posy },
                { 5, posx },
                { 6, -posy },
                { 7, -posx },
            };

            for (unsigned int i = 0; i < sizeof(sticks) / sizeof(sticks[0]); ++i) {
                if (sticks[i].fVal >= 0.3f) {
                    m_dwKeyHold |= (1 << sticks[i].nKey);
                }
            }
        }
        m_dwKeyTrig = m_dwKeyHold;
    }
}

// FUNCTION: DK4HD 0x140043240
void CDInputManager::UpdateMouse() {
    if (m_pMouse == NULL) {
        if (s_nMouseProbeCount == 60) {
            m_pMouse = reinterpret_cast<CKtglMouse*>(KtMouse::Create(
                reinterpret_cast<const KtMouseBounds*>(reinterpret_cast<KtDx11RenderTarget*>(reinterpret_cast<CKtglContext*>(GetKtglContext(0))->GetDevice(0))->GetBlock164()),
                reinterpret_cast<const KtDiCreateParam*>(&m_mouseDesc)));
            s_nMouseProbeCount = 0;
        } else {
            ++s_nMouseProbeCount;
        }
        return;
    }

    int x, y, w, t;
    m_pMouse->GetDelta(&x, &y, &w, &t);
    m_nWheelDelta = w;
    m_nWheelTotal += w;

    if ((signed char)reinterpret_cast<KtMouse*>(m_pMouse)->Update()) {
        POINT pos;
        GetCursorPos(&pos);
        if (g_Config.m_nScreenMode == 1) {
            SIZE sizeScreen;
            sizeScreen.cx = GetSystemMetrics(SM_CXSCREEN);
            sizeScreen.cy = GetSystemMetrics(SM_CYSCREEN);
            pos.x = (LONG)(pos.x * (1.0f * g_Config.m_nScreenWidth / sizeScreen.cx));
            pos.y = (LONG)(pos.y * (1.0f * g_Config.m_nScreenHeight / sizeScreen.cy));
        }
        ScreenToClient(g_MainWindow.GetHwnd(), &pos);
        m_pMouse->SetPos(pos.x, pos.y);
        m_ptMouseDelta = pos - m_ptMousePos;
        m_ptMousePos = pos;

        switch (m_pMouse->GetButtonState(0)) {
        case 0:
            if (m_bSwapMouseButton) {
                if (m_bRButton) {
                    m_bRButton = 0;
                }
            } else {
                if (m_bLButton) {
                    m_bLButton = 0;
                }
            }
            break;
        case 1:
            if (m_bSwapMouseButton) {
                m_bRButton = 0;
            } else {
                m_bLButton = 0;
            }
            break;
        case 2:
            break;
        case 3:
            if (m_bSwapMouseButton) {
                m_bRButton = 1;
            } else {
                m_bLButton = 1;
            }
            break;
        }

        switch (m_pMouse->GetButtonState(1)) {
        case 0:
            if (m_bSwapMouseButton) {
                if (m_bLButton) {
                    m_bLButton = 0;
                }
            } else {
                if (m_bRButton) {
                    m_bRButton = 0;
                }
            }
            break;
        case 1:
            if (m_bSwapMouseButton) {
                m_bLButton = 0;
            } else {
                m_bRButton = 0;
            }
            break;
        case 2:
            break;
        case 3:
            if (m_bSwapMouseButton) {
                m_bLButton = 1;
            } else {
                m_bRButton = 1;
            }
            break;
        }
    }
}
