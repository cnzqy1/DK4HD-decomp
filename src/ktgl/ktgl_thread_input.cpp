#include "ktgl_fs_internal.h"
#include <dinput.h>
#include <xinput.h>
#include <stdlib.h>
#include <wctype.h>

// ============================================================================
// KTGL 2.7.6 Input (Gamepad / Mouse), File Reader & FS Manager Part 1
// (`0x1402b4030 .. 0x1402b7fbe`)
// ============================================================================

template <typename T>
__forceinline T KtClamp(T val, T lo, T hi) {
    if (val >= hi) {
        return hi;
    }
    if (val <= lo) {
        return lo;
    }
    return val;
}

// ============================================================================
// DirectInput Shared Create Parameter & Enum Context
// ============================================================================

struct KtDiCreateParam {
    HWND hwnd;                  // +0x00
    IDirectInput8A* di;         // +0x08
    uint32_t coopLevel;         // +0x10
    uint32_t pad_14;            // +0x14
};
static_assert(sizeof(KtDiCreateParam) == 0x18, "KtDiCreateParam size");

struct KtDiEnumContext {
    KtDiCreateParam param;      // +0x00
    IDirectInputDevice8A* dev;  // +0x18
    DIDEVCAPS caps;             // +0x20 (size 0x2C -> +0x4C)
    GUID instanceGuid;          // +0x4C
    GUID productGuid;           // +0x5C
};
static_assert(sizeof(KtDiEnumContext) == 0x70, "KtDiEnumContext size");
static_assert(offsetof(KtDiEnumContext, dev) == 0x18, "KtDiEnumContext::dev");
static_assert(offsetof(KtDiEnumContext, caps) == 0x20, "KtDiEnumContext::caps");
static_assert(offsetof(KtDiEnumContext, instanceGuid) == 0x4C, "KtDiEnumContext::instanceGuid");
static_assert(offsetof(KtDiEnumContext, productGuid) == 0x5C, "KtDiEnumContext::productGuid");

// ============================================================================
// Gamepad (KtPad, size 0x2A8, vtable 0x1405bbaa0)
// ============================================================================

struct KtPadState {
    int16_t lx;                 // +0x00
    int16_t ly;                 // +0x02
    int16_t rx;                 // +0x04
    int16_t ry;                 // +0x06
    uint32_t buttons;           // +0x08

    __forceinline KtPadState() : lx(0), ly(0), rx(0), ry(0), buttons(0) {}
};
static_assert(sizeof(KtPadState) == 0x0C, "KtPadState size");

struct KtPadHook {
    virtual void vfunc_00() = 0;                                        // +0x00
    virtual bool Process(int32_t slot, KtPadState* st) = 0;     // +0x08

    KtCriticalSectionObj* m_cs; // +0x08
    void* m_enabled;            // +0x10

    __forceinline void* GetEnabled() {
        m_cs->Lock();
        void* e = m_enabled;
        m_cs->Unlock();
        return e;
    }
};

struct KtPadRawState {
    bool valid;                 // +0x00
    uint8_t pad_01[3];          // +0x01
    DIJOYSTATE2 joy;            // +0x04 (size 0x110 -> +0x114)
};
static_assert(sizeof(KtPadRawState) == 0x114, "KtPadRawState size");

typedef void (*KtPadRemapFn)(DIJOYSTATE2* st, int32_t xMin, int32_t yMin, int32_t xMax, int32_t yMax);

class KtPad : public KtSyncRefObject {
public:
    IDirectInputDevice8A* m_diDev;      // +0x010
    GUID m_instanceGuid;                // +0x018
    GUID m_productGuid;                 // +0x028
    KtPad* m_next;                  // +0x038
    KtPad* m_prev;                  // +0x040
    KtPadRawState m_prevState;             // +0x048 (size 0x114 -> +0x15C)
    KtPadRawState m_curState;              // +0x15C (size 0x114 -> +0x270)
    float m_deadzone;                   // +0x270
    int32_t m_xMin;                     // +0x274
    int32_t m_xMax;                     // +0x278
    int32_t m_yMin;                     // +0x27C
    int32_t m_yMax;                     // +0x280
    int32_t m_slot;                     // +0x284
    int32_t m_xinputSlot;               // +0x288
    uint16_t m_leftMotor;               // +0x28C
    uint16_t m_rightMotor;              // +0x28E
    KtPadHook* m_recordHook;            // +0x290
    KtPadHook* m_playbackHook;          // +0x298
    KtPadRemapFn m_remapFn;             // +0x2A0

    // External methods in ktgl_core.cpp
    KtPad(struct KtDInputDevice* dev, const GUID* instGuid, const GUID* prodGuid, uint32_t xinputSlot); // 0x1402b3740
    void FillPadState(KtPadState* out);                    // 0x1402b3980
    void DestroyImpl();                                                 // 0x1402b3d70

    // Inline XInput ctor mirroring 0x1402b3740 with dev == NULL
    __forceinline KtPad(int32_t xinputSlot);

    virtual void Destroy();                                             // 0x1402b40b0

    static KtPad* FindBySlot(int32_t slot);                         // 0x1402b4030
    static KtPad* Create(const KtDiCreateParam* param);             // 0x1402b40c0
    static KtPad* CreateInternal(const KtDiCreateParam* param);     // 0x1402b4120
    static KtPad* CreateXInput();                                   // 0x1402b4330

    bool Update();                                                      // 0x1402b4570
    void PollXInput();                                                  // 0x1402b4e70
    void ApplyPlaybackState(const KtPadState* st);              // 0x1402b5000
};
static_assert(sizeof(KtPad) == 0x2A8, "KtPad size");
static_assert(offsetof(KtPad, m_curState) == 0x15C, "KtPad::m_curState");
static_assert(offsetof(KtPad, m_slot) == 0x284, "KtPad::m_slot");
static_assert(offsetof(KtPad, m_remapFn) == 0x2A0, "KtPad::m_remapFn");

// External callbacks & globals in ktgl_core.cpp
struct KtDiDeviceObjectInstance;
struct KtDiDeviceInstance;
BOOL CALLBACK KtPad_EnumAxisCallback(const KtDiDeviceObjectInstance* obj, void* pvRef);       // 0x1402b3e90
BOOL CALLBACK KtPad_EnumDeviceCallback(const KtDiDeviceInstance* inst, void* pvRef);          // 0x1402b3f40

// GLOBAL: KTGL 0x1442ce518
extern KtPad* g_ktglPadTail;
// GLOBAL: KTGL 0x1442ce520
extern uint8_t g_ktglPadCount;
// GLOBAL: KTGL 0x1442ce521
extern uint8_t g_ktglXInputMask;
// GLOBAL: KTGL 0x1442ce522
extern uint16_t g_ktglPadIndexMask;

extern const GUID GUID_NULL;

__forceinline KtPad::KtPad(int32_t xinputSlot)
    : m_diDev(NULL),
      m_instanceGuid(GUID_NULL),
      m_productGuid(GUID_NULL),
      m_next(g_ktglPadTail),
      m_prev(NULL),
      m_xinputSlot(xinputSlot),
      m_recordHook(NULL),
      m_playbackHook(NULL),
      m_remapFn(NULL)
{
    if (g_ktglPadTail != NULL) {
        g_ktglPadTail->m_prev = this;
    }
    g_ktglPadTail = this;
    m_slot = -1;
    for (int32_t i = 0; i < 16; ++i) {
        if ((g_ktglPadIndexMask & (1 << i)) == 0) {
            m_slot = i;
            g_ktglPadIndexMask |= (1 << i);
            ++g_ktglPadCount;
            break;
        }
    }
    if (m_diDev == NULL) {
        g_ktglXInputMask |= (1 << m_xinputSlot);
    }
    m_deadzone = 0.3f;
    m_xMin = -38;
    m_xMax = 38;
    m_yMin = -37;
    m_yMax = 39;
}

// FUNCTION: KTGL 0x1402b4030
KtPad* KtPad::FindBySlot(int32_t slot) {
    EnterCriticalSection(&g_ktgl->refCountLock);
    KtPad* cur = g_ktglPadTail;
    while (cur != NULL) {
        if (cur->m_slot == slot) {
            break;
        }
        cur = cur->m_next;
    }
    LeaveCriticalSection(&g_ktgl->refCountLock);
    return cur;
}

// FUNCTION: KTGL 0x1402b40b0
void KtPad::Destroy() {
    DestroyImpl();
}

// FUNCTION: KTGL 0x1402b40c0
KtPad* KtPad::Create(const KtDiCreateParam* param) {
    EnterCriticalSection(&g_ktgl->refCountLock);
    KtPad* pad = CreateInternal(param);
    LeaveCriticalSection(&g_ktgl->refCountLock);
    return pad;
}

// FUNCTION: KTGL 0x1402b4120
KtPad* KtPad::CreateInternal(const KtDiCreateParam* param) {
    if (g_ktglPadCount >= 16) {
        return NULL;
    }
    if (param->di == NULL) {
        return CreateXInput();
    }

    KtDiEnumContext ctx;
    ctx.param = *param;
    ctx.dev = NULL;

    if (ctx.param.di->EnumDevices(DI8DEVCLASS_GAMECTRL, reinterpret_cast<LPDIENUMDEVICESCALLBACKA>(KtPad_EnumDeviceCallback), &ctx, DIEDFL_ATTACHEDONLY) != DI_OK) {
        return NULL;
    }
    if (ctx.dev == NULL) {
        return NULL;
    }
    if (ctx.dev->SetDataFormat(&c_dfDIJoystick2) != DI_OK) {
        return NULL;
    }
    if (ctx.dev->SetCooperativeLevel(ctx.param.hwnd, ctx.param.coopLevel) != DI_OK) {
        return NULL;
    }
    if (ctx.dev->EnumObjects(reinterpret_cast<LPDIENUMDEVICEOBJECTSCALLBACKA>(KtPad_EnumAxisCallback), ctx.dev, DIDFT_AXIS) != DI_OK) {
        return NULL;
    }

    DIPROPDWORD dipdw;
    dipdw.diph.dwSize = sizeof(DIPROPDWORD);
    dipdw.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    dipdw.diph.dwObj = 0;
    dipdw.diph.dwHow = DIPH_DEVICE;
    dipdw.dwData = DIPROPAXISMODE_ABS;

    if (ctx.dev->SetProperty(DIPROP_AXISMODE, &dipdw.diph) != DI_OK) {
        return NULL;
    }

    KtAllocator* alloc = g_ktgl->defaultAllocator;
    KtAllocHint hint(3, NULL);
    void* mem = alloc->Alloc2(sizeof(KtPad), hint);
    if (mem != NULL) {
        KtPad* pad = new (mem) KtPad(reinterpret_cast<struct KtDInputDevice*>(ctx.dev), &ctx.instanceGuid, &ctx.productGuid, static_cast<uint32_t>(-1));
        pad->AddRefSync();
        pad->m_diDev->Acquire();
        return pad;
    }
    ctx.dev->Release();
    return NULL;
}

// FUNCTION: KTGL 0x1402b4330
KtPad* KtPad::CreateXInput() {
    int32_t slot = -1;
    for (int32_t i = 0; i < 4; ++i) {
        if ((g_ktglXInputMask & (1 << i)) == 0) {
            slot = i;
            break;
        }
    }
    if (slot == -1) {
        return NULL;
    }

    XINPUT_STATE xstate;
    if (XInputGetState(slot, &xstate) == ERROR_DEVICE_NOT_CONNECTED) {
        return NULL;
    }

    KtAllocator* alloc = g_ktgl->defaultAllocator;
    KtAllocHint hint(3, NULL);
    void* mem = alloc->Alloc2(sizeof(KtPad), hint);
    if (mem == NULL) {
        return NULL;
    }

    KtPad* pad = new (mem) KtPad(slot);
    pad->AddRefSyncInline();
    return pad;
}

// FUNCTION: KTGL 0x1402b4570
bool KtPad::Update() {
    m_prevState = m_curState;
    m_curState.valid = false;

    if (m_playbackHook != NULL && m_playbackHook->GetEnabled() != NULL) {
        KtPadState st;
        m_curState.valid = m_playbackHook->Process(m_slot, &st);
        if (m_curState.valid == true) {
            ApplyPlaybackState(&st);
        }
    } else if (m_diDev == NULL) {
        PollXInput();
    } else {
        HRESULT hr = m_diDev->Poll();
        m_curState.valid = (static_cast<uint32_t>(hr) <= 1u);
        if (m_curState.valid) {
            m_curState.valid = (m_diDev->GetDeviceState(sizeof(DIJOYSTATE2), &m_curState.joy) == DI_OK);
        }
        if (m_curState.valid) {
            m_remapFn(&m_curState.joy, m_xMin, m_yMin, m_xMax, m_yMax);
        } else {
            m_diDev->Acquire();
        }
    }

    if (m_curState.valid && m_recordHook != NULL && m_recordHook->GetEnabled() != NULL) {
        KtPadState st;
        FillPadState(&st);
        m_recordHook->Process(m_slot, &st);
    }

    return m_curState.valid;
}

// FUNCTION: KTGL 0x1402b4800
void KtGamepad_RemapDefault(DIJOYSTATE2* st, int32_t xMin, int32_t yMin, int32_t xMax, int32_t yMax) {
    st->rgbButtons[21] = (st->lY < yMin) ? static_cast<int8_t>(st->lY) : 0;
    st->rgbButtons[22] = (st->lX > xMax) ? static_cast<int8_t>(st->lX) : 0;
    st->rgbButtons[23] = (st->lY > yMax) ? static_cast<int8_t>(st->lY) : 0;
    st->rgbButtons[24] = (st->lX < xMin) ? static_cast<int8_t>(st->lX) : 0;
}

struct KtPadButtons16 {
    uint8_t b[16];
};

__forceinline void KtDecodePovHat(DIJOYSTATE2* st) {
    if (LOWORD(st->rgdwPOV[0]) == 0xFFFF) {
        st->rgbButtons[21] = 0;
        st->rgbButtons[22] = 0;
        st->rgbButtons[23] = 0;
        st->rgbButtons[24] = 0;
    } else {
        uint32_t pov = KtClamp<uint32_t>(st->rgdwPOV[0], 0u, 35999u);
        st->rgbButtons[21] = (pov <= 4500u || pov >= 31500u);
        st->rgbButtons[22] = (pov >= 4500u && pov <= 13500u);
        st->rgbButtons[23] = (pov >= 13500u && pov <= 22500u);
        st->rgbButtons[24] = (pov >= 22500u && pov <= 31500u);
    }
}

// FUNCTION: KTGL 0x1402b4860
void KtGamepad_RemapElecom(DIJOYSTATE2* st, int32_t xMin, int32_t yMin, int32_t xMax, int32_t yMax) {
    uint8_t orig[32];
    memcpy(orig, st->rgbButtons, sizeof(orig));
    st->rgbButtons[2] = orig[0];
    st->rgbButtons[1] = orig[3];
    st->rgbButtons[3] = orig[1];
    st->rgbButtons[0] = orig[2];
    st->rgbButtons[10] = orig[8];
    st->rgbButtons[8] = orig[10];
    st->rgbButtons[9] = orig[11];
    st->rgbButtons[4] = orig[4];
    st->rgbButtons[5] = orig[5];
    st->rgbButtons[6] = orig[6];
    st->rgbButtons[11] = orig[9];
    st->rgbButtons[7] = orig[7];
    st->lZ = st->lRz;
    st->lRz = st->rglSlider[0];
    st->rgbButtons[21] = (st->lY < yMin) ? static_cast<int8_t>(st->lY) : 0;
    st->rgbButtons[22] = (st->lX > xMax) ? static_cast<int8_t>(st->lX) : 0;
    st->rgbButtons[23] = (st->lY > yMax) ? static_cast<int8_t>(st->lY) : 0;
    st->rgbButtons[24] = (st->lX < xMin) ? static_cast<int8_t>(st->lX) : 0;
}

// FUNCTION: KTGL 0x1402b4990
void KtGamepad_RemapGenericHat(DIJOYSTATE2* st, int32_t, int32_t, int32_t, int32_t) {
    uint8_t orig[32];
    memcpy(orig, st->rgbButtons, sizeof(orig));
    st->rgbButtons[1] = orig[0];
    st->rgbButtons[3] = orig[1];
    st->rgbButtons[2] = orig[2];
    st->rgbButtons[0] = orig[3];
    st->rgbButtons[10] = orig[8];
    st->rgbButtons[8] = orig[10];
    st->rgbButtons[9] = orig[11];
    st->rgbButtons[4] = orig[6];
    st->rgbButtons[5] = orig[7];
    st->rgbButtons[6] = orig[4];
    st->rgbButtons[11] = orig[9];
    st->rgbButtons[7] = orig[5];
    LONG tmp = st->lZ;
    st->lZ = st->lRz;
    st->lRz = tmp;
    KtDecodePovHat(st);
}

// FUNCTION: KTGL 0x1402b4af0
void KtGamepad_RemapXbox360DI(DIJOYSTATE2* st, int32_t, int32_t, int32_t, int32_t) {
    uint8_t orig[32];
    memcpy(orig, st->rgbButtons, sizeof(orig));
    st->rgbButtons[2] = orig[0];
    st->rgbButtons[1] = orig[3];
    st->rgbButtons[3] = orig[1];
    st->rgbButtons[0] = orig[2];
    st->rgbButtons[8] = orig[8];
    st->rgbButtons[9] = orig[9];
    st->rgbButtons[10] = orig[6];
    st->rgbButtons[11] = orig[7];
    st->rgbButtons[4] = orig[4];
    st->rgbButtons[5] = orig[5];
    st->rgbButtons[6] = (st->lZ > 30);
    st->rgbButtons[7] = (st->lZ < -30);
    st->lZ = st->lRx;
    st->lRz = st->lRy;
    st->lRx = 0;
    st->lRy = 0;
    KtDecodePovHat(st);
}

// FUNCTION: KTGL 0x1402b4c40
void KtGamepad_RemapPS3(DIJOYSTATE2* st, int32_t, int32_t, int32_t, int32_t) {
    uint8_t orig[32];
    memcpy(orig, st->rgbButtons, sizeof(orig));
    st->rgbButtons[6] = orig[8];
    st->rgbButtons[1] = orig[12];
    st->rgbButtons[3] = orig[13];
    st->rgbButtons[2] = orig[14];
    st->rgbButtons[0] = orig[15];
    st->rgbButtons[10] = orig[0];
    st->rgbButtons[21] = orig[4];
    st->rgbButtons[22] = orig[5];
    st->rgbButtons[23] = orig[6];
    st->rgbButtons[24] = orig[7];
    st->rgbButtons[8] = orig[1];
    st->rgbButtons[9] = orig[2];
    st->rgbButtons[4] = orig[10];
    st->rgbButtons[11] = orig[3];
    st->rgbButtons[5] = orig[11];
    st->rgbButtons[7] = orig[9];
}

// FUNCTION: KTGL 0x1402b4d30
void KtGamepad_RemapPS4(DIJOYSTATE2* st, int32_t, int32_t, int32_t, int32_t) {
    uint8_t orig[32];
    memcpy(orig, st->rgbButtons, sizeof(orig));
    st->rgbButtons[0] = orig[0];
    st->rgbButtons[1] = orig[3];
    st->rgbButtons[3] = orig[2];
    st->rgbButtons[2] = orig[1];
    KtDecodePovHat(st);
    st->rgbButtons[10] = orig[8];
    st->rgbButtons[8] = orig[10];
    st->rgbButtons[9] = orig[11];
    st->rgbButtons[4] = orig[4];
    st->rgbButtons[5] = orig[5];
    st->rgbButtons[11] = orig[9];
    st->rgbButtons[6] = orig[6];
    st->rgbButtons[7] = orig[7];
}

struct KtXInputButtonMap {
    int32_t buttonIdx;
    uint16_t mask;
};

static const KtXInputButtonMap kXInputButtonMap[14] = {
    { 10, XINPUT_GAMEPAD_BACK },
    { 11, XINPUT_GAMEPAD_START },
    { 21, XINPUT_GAMEPAD_DPAD_UP },
    { 22, XINPUT_GAMEPAD_DPAD_RIGHT },
    { 23, XINPUT_GAMEPAD_DPAD_DOWN },
    { 24, XINPUT_GAMEPAD_DPAD_LEFT },
    { 4,  XINPUT_GAMEPAD_LEFT_SHOULDER },
    { 5,  XINPUT_GAMEPAD_RIGHT_SHOULDER },
    { 1,  XINPUT_GAMEPAD_Y },
    { 3,  XINPUT_GAMEPAD_B },
    { 2,  XINPUT_GAMEPAD_A },
    { 0,  XINPUT_GAMEPAD_X },
    { 8,  XINPUT_GAMEPAD_LEFT_THUMB },
    { 9,  XINPUT_GAMEPAD_RIGHT_THUMB },
};

// FUNCTION: KTGL 0x1402b4e70
void KtPad::PollXInput() {
    XINPUT_VIBRATION vib;
    vib.wLeftMotorSpeed = m_leftMotor;
    vib.wRightMotorSpeed = m_rightMotor;
    XInputSetState(m_xinputSlot, &vib);

    XINPUT_STATE st;
    m_curState.valid = (XInputGetState(m_xinputSlot, &st) == ERROR_SUCCESS);
    if (m_curState.valid) {
        for (uint32_t i = 0; i < 14; ++i) {
            m_curState.joy.rgbButtons[kXInputButtonMap[i].buttonIdx] =
                (st.Gamepad.wButtons & kXInputButtonMap[i].mask) != 0;
        }
        m_curState.joy.rgbButtons[6] = (st.Gamepad.bLeftTrigger > 30);
        m_curState.joy.rgbButtons[7] = (st.Gamepad.bRightTrigger > 30);
        m_curState.joy.lX = st.Gamepad.sThumbLX >> 8;
        m_curState.joy.lY = ~(st.Gamepad.sThumbLY >> 8);
        m_curState.joy.lZ = st.Gamepad.sThumbRX >> 8;
        m_curState.joy.lRz = ~(st.Gamepad.sThumbRY >> 8);
    } else {
        memset(m_curState.joy.rgbButtons, 0, sizeof(m_curState.joy.rgbButtons));
        m_curState.joy.lY = 0;
        m_curState.joy.lZ = 0;
        m_curState.joy.lX = 0;
        m_curState.joy.lRz = 0;
    }
}

// FUNCTION: KTGL 0x1402b5000
void KtPad::ApplyPlaybackState(const KtPadState* st) {
    m_curState.joy.rgbButtons[10] = (st->buttons & 1) != 0;
    m_curState.joy.rgbButtons[11] = (st->buttons >> 1) & 1;
    m_curState.joy.rgbButtons[21] = (st->buttons >> 2) & 1;
    m_curState.joy.rgbButtons[22] = (st->buttons >> 3) & 1;
    m_curState.joy.rgbButtons[23] = (st->buttons >> 4) & 1;
    m_curState.joy.rgbButtons[24] = (st->buttons >> 5) & 1;
    m_curState.joy.rgbButtons[6] = (st->buttons >> 6) & 1;
    m_curState.joy.rgbButtons[7] = (st->buttons >> 7) & 1;
    m_curState.joy.rgbButtons[4] = (st->buttons >> 8) & 1;
    m_curState.joy.rgbButtons[5] = (st->buttons >> 9) & 1;
    m_curState.joy.rgbButtons[1] = (st->buttons >> 10) & 1;
    m_curState.joy.rgbButtons[3] = (st->buttons >> 11) & 1;
    m_curState.joy.rgbButtons[2] = (st->buttons >> 12) & 1;
    m_curState.joy.rgbButtons[0] = (st->buttons >> 13) & 1;
    m_curState.joy.rgbButtons[8] = (st->buttons >> 14) & 1;
    m_curState.joy.rgbButtons[9] = (st->buttons >> 15) & 1;
    m_curState.joy.lX = st->lx;
    m_curState.joy.lY = 1 - st->ly;
    m_curState.joy.lZ = st->rx;
    m_curState.joy.lRz = 1 - st->ry;
}

// ============================================================================
// Mouse (KtMouse, size 0x98, vtable 0x1405bbb60)
// Compiler-synthesized scalar deleting dtor: KTGL 0x1402b52d0 (55B)
// ============================================================================

struct KtMouseBounds {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};
static_assert(sizeof(KtMouseBounds) == 0x10, "KtMouseBounds size");

struct KtMouseState {
    bool valid;                 // +0x00
    uint8_t pad_01[3];          // +0x01
    DIMOUSESTATE2 mouse;        // +0x04 (size 0x14 -> +0x18)

    bool IsZero() const;        // 0x1402b5620
};
static_assert(sizeof(KtMouseState) == 0x18, "KtMouseState size");

class KtMouse : public KtSyncRefObject {
public:
    IDirectInputDevice8A* m_diDev;      // +0x10
    GUID m_instanceGuid;                // +0x18
    GUID m_productGuid;                 // +0x28
    KtMouse* m_next;                    // +0x38
    KtMouse* m_prev;                    // +0x40
    KtMouseState m_prevState;           // +0x48 (size 0x18 -> +0x60)
    KtMouseState m_curState;            // +0x60 (size 0x18 -> +0x78)
    int32_t m_slot;                     // +0x78
    int32_t m_minX;                     // +0x7C
    int32_t m_minY;                     // +0x80
    int32_t m_maxX;                     // +0x84
    int32_t m_maxY;                     // +0x88
    int32_t m_posX;                     // +0x8C
    int32_t m_posY;                     // +0x90
    uint32_t pad_94;                    // +0x94

    __declspec(noinline) KtMouse(IDirectInputDevice8A* dev, const GUID* instGuid,
                                 const GUID* prodGuid, const KtMouseBounds* bounds); // 0x1402b5170
    // SDD 0x1402b52d0 (55B)
    virtual void Destroy();                                             // 0x1402b5610

    void ClampPosition();                                               // 0x1402b5320
    __declspec(noinline) void DestroyImpl();                            // 0x1402b53b0
    static KtMouse* FindBySlot(int32_t slot);                           // 0x1402b5590
    static KtMouse* Create(const KtMouseBounds* bounds, const KtDiCreateParam* param);         // 0x1402b5660
    static KtMouse* CreateInternal(const KtMouseBounds* bounds, const KtDiCreateParam* param); // 0x1402b56d0
    bool Update();                                                      // 0x1402b58e0
};
static_assert(sizeof(KtMouse) == 0x98, "KtMouse size");
static_assert(offsetof(KtMouse, m_curState) == 0x60, "KtMouse::m_curState");
static_assert(offsetof(KtMouse, m_slot) == 0x78, "KtMouse::m_slot");
static_assert(offsetof(KtMouse, m_posX) == 0x8C, "KtMouse::m_posX");

// GLOBAL: KTGL 0x1442ce528
KtMouse* g_ktglMouseList = NULL;
// GLOBAL: KTGL 0x1442ce530
uint8_t g_ktglMouseCount = 0;
// GLOBAL: KTGL 0x1442ce532
uint16_t g_ktglMouseSlotMask = 0;

// FUNCTION: KTGL 0x1402b5170
KtMouse::KtMouse(IDirectInputDevice8A* dev, const GUID* instGuid,
                 const GUID* prodGuid, const KtMouseBounds* bounds)
    : m_diDev(dev),
      m_instanceGuid(*instGuid),
      m_productGuid(*prodGuid),
      m_next(g_ktglMouseList),
      m_prev(NULL)
{
    if (g_ktglMouseList != NULL) {
        g_ktglMouseList->m_prev = this;
    }
    g_ktglMouseList = this;
    m_slot = -1;
    for (int32_t i = 0; i < 16; ++i) {
        if ((g_ktglMouseSlotMask & (1 << i)) == 0) {
            m_slot = i;
            g_ktglMouseSlotMask |= (1 << i);
            ++g_ktglMouseCount;
            break;
        }
    }
    m_minX = bounds->x;
    m_minY = bounds->y;
    m_maxX = bounds->x + bounds->w;
    m_maxY = bounds->y + bounds->h;
    int32_t cy = bounds->h / 2 + bounds->y;
    int32_t cx = bounds->w / 2 + bounds->x;
    m_posX = (cx >= m_maxX) ? m_maxX : ((cx <= m_minX) ? m_minX : cx);
    m_posY = (cy >= m_maxY) ? m_maxY : ((cy <= m_minY) ? m_minY : cy);
}

// FUNCTION: KTGL 0x1402b5320
void KtMouse::ClampPosition() {
    int32_t nx = m_curState.mouse.lX + m_posX;
    if (nx > m_maxX) {
        m_curState.mouse.lX += m_maxX - nx;
    } else if (nx < m_minX) {
        m_curState.mouse.lX += m_minX - nx;
    }

    int32_t ny = m_curState.mouse.lY + m_posY;
    if (ny > m_maxY) {
        m_curState.mouse.lY += m_maxY - ny;
    } else if (ny < m_minY) {
        m_curState.mouse.lY += m_minY - ny;
    }

    m_posX += m_curState.mouse.lX;
    m_posY += m_curState.mouse.lY;
}

// FUNCTION: KTGL 0x1402b53b0
void KtMouse::DestroyImpl() {
    EnterCriticalSection(&g_ktgl->refCountLock);
    m_diDev->Unacquire();
    m_diDev->Release();
    if (m_next != NULL) {
        m_next->m_prev = m_prev;
    }
    if (m_prev != NULL) {
        m_prev->m_next = m_next;
    } else if (this == g_ktglMouseList) {
        g_ktglMouseList = m_next;
    }
    g_ktglMouseSlotMask &= ~(1 << m_slot);
    --g_ktglMouseCount;
    delete this;
    g_ktgl->defaultAllocator->Free(this);
    LeaveCriticalSection(&g_ktgl->refCountLock);
}

// FUNCTION: KTGL 0x1402b54a0
BOOL CALLBACK KtMouse_EnumDevicesCallback(LPCDIDEVICEINSTANCEA lpddi, LPVOID pvRef) {
    if (static_cast<uint8_t>(lpddi->dwDevType) != DI8DEVTYPE_MOUSE) {
        return DIENUM_CONTINUE;
    }
    KtMouse* cur = g_ktglMouseList;
    while (cur != NULL) {
        if (memcmp(&cur->m_instanceGuid, &lpddi->guidInstance, sizeof(GUID)) == 0) {
            return DIENUM_CONTINUE;
        }
        cur = cur->m_next;
    }
    KtDiEnumContext* ctx = static_cast<KtDiEnumContext*>(pvRef);
    ctx->instanceGuid = lpddi->guidInstance;
    ctx->productGuid = lpddi->guidProduct;
    if (ctx->param.di->CreateDevice(lpddi->guidInstance, &ctx->dev, NULL) == DI_OK) {
        ctx->caps.dwSize = sizeof(DIDEVCAPS);
        if (ctx->dev->GetCapabilities(&ctx->caps) != DI_OK) {
            ctx->dev->Release();
            return DIENUM_CONTINUE;
        }
        return DIENUM_STOP;
    }
    return DIENUM_CONTINUE;
}

// FUNCTION: KTGL 0x1402b5590
KtMouse* KtMouse::FindBySlot(int32_t slot) {
    EnterCriticalSection(&g_ktgl->refCountLock);
    KtMouse* cur = g_ktglMouseList;
    while (cur != NULL) {
        if (cur->m_slot == slot) {
            break;
        }
        cur = cur->m_next;
    }
    LeaveCriticalSection(&g_ktgl->refCountLock);
    return cur;
}

// FUNCTION: KTGL 0x1402b5610
void KtMouse::Destroy() {
    DestroyImpl();
}

// FUNCTION: KTGL 0x1402b5620
bool KtMouseState::IsZero() const {
    return mouse.lX == 0 &&
           mouse.lY == 0 &&
           mouse.lZ == 0 &&
           mouse.rgbButtons[0] == 0 &&
           mouse.rgbButtons[1] == 0 &&
           mouse.rgbButtons[2] == 0;
}

// FUNCTION: KTGL 0x1402b5660
KtMouse* KtMouse::Create(const KtMouseBounds* bounds, const KtDiCreateParam* param) {
    EnterCriticalSection(&g_ktgl->refCountLock);
    KtMouse* mouse = CreateInternal(bounds, param);
    LeaveCriticalSection(&g_ktgl->refCountLock);
    return mouse;
}

// FUNCTION: KTGL 0x1402b56d0
KtMouse* KtMouse::CreateInternal(const KtMouseBounds* bounds, const KtDiCreateParam* param) {
    if (g_ktglMouseCount >= 16) {
        return NULL;
    }

    KtDiEnumContext ctx;
    ctx.param = *param;
    ctx.dev = NULL;

    if (ctx.param.di->EnumDevices(DI8DEVCLASS_POINTER, KtMouse_EnumDevicesCallback, &ctx, DIEDFL_ATTACHEDONLY) != DI_OK) {
        return NULL;
    }
    if (ctx.dev == NULL) {
        return NULL;
    }
    if (ctx.dev->SetDataFormat(&c_dfDIMouse2) != DI_OK) {
        return NULL;
    }
    if (ctx.dev->SetCooperativeLevel(param->hwnd, param->coopLevel) != DI_OK) {
        return NULL;
    }

    DIPROPDWORD dipdw;
    dipdw.diph.dwSize = sizeof(DIPROPDWORD);
    dipdw.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    dipdw.diph.dwObj = 0;
    dipdw.diph.dwHow = DIPH_DEVICE;
    dipdw.dwData = DIPROPAXISMODE_REL;

    if (ctx.dev->SetProperty(DIPROP_AXISMODE, &dipdw.diph) != DI_OK) {
        return NULL;
    }

    KtAllocator* alloc = g_ktgl->defaultAllocator;
    KtAllocHint hint(3, NULL);
    void* mem = alloc->Alloc2(sizeof(KtMouse), hint);
    if (mem != NULL) {
        KtMouse* mouse = new (mem) KtMouse(ctx.dev, &ctx.instanceGuid, &ctx.productGuid, bounds);
        mouse->AddRefSync();
        mouse->m_diDev->Acquire();
        return mouse;
    }
    ctx.dev->Release();
    return NULL;
}

// FUNCTION: KTGL 0x1402b58e0
bool KtMouse::Update() {
    HRESULT hr = m_diDev->Poll();
    m_curState.valid = (static_cast<uint32_t>(hr) <= 1u);
    if (m_curState.valid) {
        KtMouseState saved = m_curState;
        if (hr == DI_NOEFFECT && m_prevState.IsZero()) {
            if (m_diDev->GetDeviceState(sizeof(DIMOUSESTATE2), &m_curState.mouse) == DI_OK) {
                m_curState.valid = !m_curState.IsZero();
            } else {
                m_curState.valid = false;
            }
        } else {
            m_curState.valid = (m_diDev->GetDeviceState(sizeof(DIMOUSESTATE2), &m_curState.mouse) == DI_OK);
        }
        if (m_curState.valid) {
            m_prevState = saved;
            ClampPosition();
        }
    }
    if (!m_curState.valid) {
        m_diDev->Acquire();
    }
    return m_curState.valid;
}

// ============================================================================
// File Reader Hierarchy
// - KtFileReaderBase (size 0x08, vtable 0x1405bbbb8, SDD 0x1402b6410)
// - KtFsFileReader   (size 0x10, vtable 0x1405bbb88, SDD 0x1402b5a70)
// ============================================================================

class KtFileReaderBase {
public:
    __declspec(noinline) KtFileReaderBase();                                            // 0x1402b63e0
    virtual ~KtFileReaderBase();                                                        // 0x1402b6400 (SDD 0x1402b6410)
    virtual void Close();                                                               // 0x1402b6450
    virtual uint64_t Skip(uint64_t count);                                              // 0x1402b64f0
    virtual uint64_t ReadByte(uint8_t* dst) = 0;                                        // _purecall
    virtual uint64_t Read(void* dst, uint64_t offset, uint64_t size);                   // 0x1402b6460
};
static_assert(sizeof(KtFileReaderBase) == 0x08, "KtFileReaderBase size");

class KtFsFileReader : public KtFileReaderBase {
public:
    void* m_handle;             // +0x08

    KtFsFileReader();                                                                   // 0x1402b5a10
    virtual ~KtFsFileReader();                                                          // 0x1402b5a50 (SDD 0x1402b5a70)
    virtual void Close();                                                               // 0x1402b5ac0
    virtual uint64_t Skip(uint64_t delta);                                              // 0x1402b5d60
    virtual uint64_t ReadByte(uint8_t* dst);                                            // 0x1402b5cb0
    virtual uint64_t Read(void* dst, uint64_t offset, uint64_t size);                   // 0x1402b5d10

    uint64_t GetSize();                                                                 // 0x1402b5b30
    bool Open(const char* path, uint32_t flags, uint32_t mode, void* ext);              // 0x1402b5b50
    bool OpenSub(void* parentHandle, uint64_t offset, uint64_t size,
                 uint32_t flags, uint32_t mode);                                        // 0x1402b5c00
    uint64_t Seek(uint64_t pos);                                                        // 0x1402b5e10
};
static_assert(sizeof(KtFsFileReader) == 0x10, "KtFsFileReader size");

#pragma inline_depth(1)
// FUNCTION: KTGL 0x1402b5a10
KtFsFileReader::KtFsFileReader() : m_handle(NULL) {
}
#pragma inline_depth()

#pragma inline_depth(0)
// FUNCTION: KTGL 0x1402b5a50
KtFsFileReader::~KtFsFileReader() {
}
#pragma inline_depth()

// FUNCTION: KTGL 0x1402b5ac0
void KtFsFileReader::Close() {
    if (m_handle != NULL) {
        g_ktgl->fsManager->Close(&m_handle, 0);
        m_handle = NULL;
    }
}

// FUNCTION: KTGL 0x1402b5b30
uint64_t KtFsFileReader::GetSize() {
    return KtGetFsManager()->GetFileSize(m_handle);
}

// FUNCTION: KTGL 0x1402b5b50
bool KtFsFileReader::Open(const char* path, uint32_t flags, uint32_t mode, void* ext) {
    Close();
    if (KtGetFsManager()->Open(path, flags | 1, mode, &m_handle, ext, false) == 0) {
        return true;
    }
    m_handle = NULL;
    return false;
}

// FUNCTION: KTGL 0x1402b5c00
bool KtFsFileReader::OpenSub(void* parentHandle, uint64_t offset, uint64_t size,
                             uint32_t flags, uint32_t mode) {
    Close();
    if (static_cast<KtFsManagerExt*>(KtGetFsManager())->OpenSub(parentHandle, offset, size, flags | 1, mode, &m_handle) == 0) {
        return true;
    }
    m_handle = NULL;
    return false;
}

// FUNCTION: KTGL 0x1402b5cb0
uint64_t KtFsFileReader::ReadByte(uint8_t* dst) {
    uint64_t bytesRead;
    if (static_cast<KtFsManagerExt*>(KtGetFsManager())->ReadSequential(m_handle, dst, 1, &bytesRead, false) == 0) {
        return bytesRead;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402b5d10
uint64_t KtFsFileReader::Read(void* dst, uint64_t offset, uint64_t size) {
    uint64_t bytesRead;
    if (static_cast<KtFsManagerExt*>(KtGetFsManager())->ReadSequential(m_handle,
                                   static_cast<uint8_t*>(dst) + offset, size, &bytesRead, false) == 0) {
        return bytesRead;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402b5d60
uint64_t KtFsFileReader::Skip(uint64_t delta) {
    uint64_t newPos;
    uint64_t oldPos = static_cast<KtFsManagerExt*>(KtGetFsManager())->GetPosition(m_handle);
    if (static_cast<KtFsManagerExt*>(KtGetFsManager())->Seek(m_handle, static_cast<int64_t>(delta), 1, &newPos, false) == 0) {
        return newPos - oldPos;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402b5e10
uint64_t KtFsFileReader::Seek(uint64_t pos) {
    uint64_t oldPos = static_cast<KtFsManagerExt*>(KtGetFsManager())->GetPosition(m_handle);
    if (oldPos == pos) {
        return pos;
    }
    uint64_t newPos;
    if (static_cast<KtFsManagerExt*>(KtGetFsManager())->Seek(m_handle, static_cast<int64_t>(pos), 0, &newPos, false) == 0) {
        return newPos - oldPos;
    }
    return 0;
}

// ============================================================================
// KtFsManager Public Facade Wrappers (`0x1402b5ef0 .. 0x1402b62f0`)
// ============================================================================

// The one-line KtFsManager wrappers (0x1402b5ef0, 0x1402b6100 .. 0x1402b62f0) are in ktgl_fs_cache.cpp: the
// original compiled them apart from KtFsFileReader, which calls them out of line.

// FUNCTION: KTGL 0x1402b5f30
int32_t KtFsManager_Create(KtFsCore** outFs, const KtFsConfig* cfg, void* mem, uint32_t memSize) {
    if (outFs == NULL) {
        return -1;
    }
    if (mem == NULL) {
        return -1;
    }
    if (memSize < KtFsCore::CalcRequiredMemory(cfg) + 0x100) {
        return -1;
    }
    *outFs = NULL;
    uintptr_t aligned = (reinterpret_cast<uintptr_t>(mem) + 0x3F) & ~static_cast<uintptr_t>(0x3F);
    KtFsCore* fs = aligned != 0 ? new (reinterpret_cast<void*>(aligned)) KtFsCore(mem) : NULL;
    int32_t err = fs->Initialize(cfg, reinterpret_cast<void*>(aligned + sizeof(KtFsCore)));
    if (err != 0) {
        fs->Shutdown();
        fs->~KtFsCore();
        return err;
    }
    *outFs = fs;
    return 0;
}

// FUNCTION: KTGL 0x1402b6020
void* KtFsManager_Destroy(KtFsCore* fs) {
    if (fs != NULL) {
        void* rawMem = fs->m_rawMem;
        fs->Shutdown();
        fs->~KtFsCore();
        return rawMem;
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402b60b0
uint32_t KtFsManager_GetRequiredMemorySize(const KtFsConfig* cfg) {
    return KtFsCore::CalcRequiredMemory(cfg) + 0x100;
}

// FUNCTION: KTGL 0x1402b6370
void KtArrayDestruct(void* ptr, size_t size, size_t count, void (*dtor)(void*)) {
    char* p = static_cast<char*>(ptr) + size * count;
    while (count > 0) {
        p -= size;
        dtor(p);
        --count;
    }
}

// ============================================================================
// KtFileReaderBase Implementation (`0x1402b63e0 .. 0x1402b653d`)
// ============================================================================

// FUNCTION: KTGL 0x1402b63e0
KtFileReaderBase::KtFileReaderBase() {
}

// FUNCTION: KTGL 0x1402b6400
KtFileReaderBase::~KtFileReaderBase() {
}

// FUNCTION: KTGL 0x1402b6450
void KtFileReaderBase::Close() {
}

// FUNCTION: KTGL 0x1402b6460
uint64_t KtFileReaderBase::Read(void* dst, uint64_t offset, uint64_t size) {
    uint8_t* p = static_cast<uint8_t*>(dst) + offset;
    uint8_t* end = p + size;
    while (end > p) {
        uint8_t ch;
        if (ReadByte(&ch) == 0) {
            break;
        }
        *p = ch;
        ++p;
    }
    return static_cast<uint64_t>(p - static_cast<uint8_t*>(dst) - offset);
}

// FUNCTION: KTGL 0x1402b64f0
uint64_t KtFileReaderBase::Skip(uint64_t count) {
    uint64_t n = 0;
    while (n < count) {
        uint8_t ch;
        ++n;
        if (ReadByte(&ch) == 0) {
            break;
        }
    }
    return n;
}

// ============================================================================
// KTGL FS Engine Core Part 1 (`0x1402b6570 .. 0x1402b7fbe`)
// ============================================================================

// GLOBAL: KTGL 0x1442ce53c
uint32_t g_ktglFsCodePage = 0;

// FUNCTION: KTGL 0x1402b6570
KtFsDevice::KtFsDevice(KtFsCore* fs, int32_t type)
    : m_fs(fs),
      m_type(type),
      m_defaultMount(-1),
      m_unk1268(0),
      m_chunkSize0(0),
      m_chunkSize1(0),
      m_unk1280(NULL),
      m_unk1288(NULL),
      m_threadHandle(NULL),
      m_threadId(0),
      m_unk12A8(NULL),
      m_unk12B0(NULL)
{
    m_event = CreateEventA(NULL, FALSE, FALSE, NULL);
    InitializeCriticalSection(&m_cs);
    for (int32_t i = 0; i < 8; ++i) {
        m_queues[i] = NULL;
    }
}

// FUNCTION: KTGL 0x1402b6670
KtFsHandle::KtFsHandle(int32_t id)
    : m_id(id),
      m_handleValue(0),
      m_unk10(-1),
      m_unk14(0),
      m_unk18(NULL),
      m_priority(2),
      m_unk78(0),
      m_unk80(NULL),
      m_unk88(NULL),
      m_unk90(NULL),
      m_unk98(NULL)
{
    InitializeCriticalSection(&m_cs1);
    InitializeCriticalSection(&m_cs2);
    m_event1 = CreateEventA(NULL, TRUE, FALSE, NULL);
    m_event2 = CreateEventA(NULL, FALSE, FALSE, NULL);
    memset(m_unk28, 0, sizeof(m_unk28));
}

// FUNCTION: KTGL 0x1402b6750
KtFsFileEntry::KtFsFileEntry() {
    InitializeCriticalSection(&m_cs);
    m_unk8F0 = -1;
    m_state = 0;
    m_unk8E8 = NULL;
}

// FUNCTION: KTGL 0x1402b6790
KtFsCore::KtFsCore(void* rawMem)
    : m_state(0),
      m_fileEntries(NULL),
      m_maxFiles(0),
      m_handles(NULL),
      m_maxHandles(0),
      m_mounts(NULL),
      m_maxMounts(0),
      m_freeMounts(NULL),
      m_activeMounts(NULL),
      m_unixPathMode(0),
      m_allowFullPath(0),
      m_currentMount(NULL),
      m_blockCache(NULL),
      m_cache2(NULL),
      m_rawMem(rawMem)
{
    InitializeCriticalSection(&m_cs);
    m_devices[0] = NULL;
    m_devices[1] = NULL;
    m_devices[2] = NULL;
}

// FUNCTION: KTGL 0x1402b6820
KtFsBlockCache::KtFsBlockCache()
    : m_unk08(NULL),
      m_unk10(NULL),
      m_unk18(NULL),
      m_unk20(NULL)
{
    InitializeCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402b6860
KtFsCore::~KtFsCore() {
    Shutdown();
    DeleteCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402b6890
int32_t KtFsCore::Cancel(uint64_t handle, bool async) {
    EnterCriticalSection(&m_cs);
    int32_t err;
    if (m_state == 0) {
        err = -12;
    } else {
        KtFsHandle* h = KtFsDecodeHandle(handle);
        if (h != NULL && h->GetHandleValue() == handle) {
            err = h->Cancel();
            if (err == 0 && !async) {
                LeaveCriticalSection(&m_cs);
                h->WaitComplete();
                err = 0;
                goto done;
            }
        } else {
            err = -16;
        }
    }
    LeaveCriticalSection(&m_cs);
done:
    return err;
}

// FUNCTION: KTGL 0x1402b6980
int32_t KtFsCore::Close(void** pHandle, uint8_t async) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    uint64_t val = reinterpret_cast<uint64_t>(*pHandle);
    KtFsHandle* h = KtFsDecodeHandle(val);
    if (h == NULL || h->GetHandleValue() != val) {
        return -16;
    }
    uint64_t nextHandle;
    int32_t err = h->RequestClose(&nextHandle);
    if (err != 0) {
        return err;
    }
    if (nextHandle != 0 && async == 0) {
        LeaveCriticalSection(&m_cs);
        h->WaitComplete();
        EnterCriticalSection(&m_cs);
        nextHandle = 0;
    }
    *pHandle = reinterpret_cast<void*>(nextHandle);
    return 0;
}

// FUNCTION: KTGL 0x1402b6a80
int32_t KtFsCore::CloseDir(void** pHandle, uint8_t async) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    uint64_t val = reinterpret_cast<uint64_t>(*pHandle);
    KtFsHandle* h = KtFsDecodeHandle(val);
    if (h == NULL || h->GetHandleValue() != val) {
        return -16;
    }
    uint64_t nextHandle;
    int32_t err = h->RequestCloseDir(&nextHandle);
    if (err != 0) {
        return err;
    }
    if (nextHandle != 0 && async == 0) {
        LeaveCriticalSection(&m_cs);
        h->WaitComplete();
        EnterCriticalSection(&m_cs);
        nextHandle = 0;
    }
    *pHandle = reinterpret_cast<void*>(nextHandle);
    return 0;
}

// FUNCTION: KTGL 0x1402b6b80
int32_t KtFsCore::ForceCloseDir(uint64_t handle) {
    EnterCriticalSection(&m_cs);
    int32_t err;
    if (m_state == 0) {
        err = -12;
    } else {
        KtFsHandle* h = KtFsDecodeHandle(handle);
        if (h != NULL && h->GetHandleValue() == handle) {
            uint64_t nextHandle;
            int32_t rc;
            do {
                if (h->Cancel() != -9) {
                    LeaveCriticalSection(&m_cs);
                    h->WaitComplete();
                    EnterCriticalSection(&m_cs);
                }
                rc = h->RequestCloseDir(&nextHandle);
            } while (rc == -8);

            if (rc == 0) {
                if (nextHandle != 0) {
                    LeaveCriticalSection(&m_cs);
                    h->WaitComplete();
                    EnterCriticalSection(&m_cs);
                }
                err = 0;
            } else {
                h->Reset(false);
                err = 0;
            }
        } else {
            err = -16;
        }
    }
    LeaveCriticalSection(&m_cs);
    return err;
}

// FUNCTION: KTGL 0x1402b6cb0
int32_t KtFsCore::ForceClose(uint64_t handle) {
    EnterCriticalSection(&m_cs);
    int32_t err;
    if (m_state == 0) {
        err = -12;
    } else {
        KtFsHandle* h = KtFsDecodeHandle(handle);
        if (h != NULL && h->GetHandleValue() == handle) {
            uint64_t nextHandle;
            int32_t rc;
            do {
                if (h->Cancel() != -9) {
                    LeaveCriticalSection(&m_cs);
                    h->WaitComplete();
                    EnterCriticalSection(&m_cs);
                }
                rc = h->RequestClose(&nextHandle);
            } while (rc == -8);

            if (rc == 0) {
                if (nextHandle != 0) {
                    LeaveCriticalSection(&m_cs);
                    h->WaitComplete();
                    EnterCriticalSection(&m_cs);
                }
                err = 0;
            } else {
                h->Reset(false);
                err = 0;
            }
        } else {
            err = -16;
        }
    }
    LeaveCriticalSection(&m_cs);
    return err;
}

// FUNCTION: KTGL 0x1402b6de0
int32_t KtFsCore::MountA(const char* src, const char* dst, bool flag) {
    wchar_t wDst[0x400];
    wchar_t wSrc[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, src, -1, wSrc, 0x400) != 0 &&
        MultiByteToWideChar(g_ktglFsCodePage, 0, dst, -1, wDst, 0x400) != 0) {
        return MountW(wSrc, wDst, flag);
    }
    return -15;
}

// FUNCTION: KTGL 0x1402b6ee0
int32_t KtFsCore::MountW(const wchar_t* src, const wchar_t* dst, bool flag) {
    KtFsAutoLock lock(this);
    if (m_state != 1) {
        return -12;
    }
    const wchar_t* colon = KtFsStrChrW(src + 1, L':');
    if (colon == NULL) {
        return -6;
    }
    int32_t driveLen = static_cast<int32_t>(colon - src);
    if (driveLen < 1) {
        return -6;
    }
    int32_t dstLen = KtFsStrLenW(dst);
    if (dstLen < 2) {
        return -1;
    }
    int32_t devIdx = 0;
    if (m_unixPathMode != 0) {
        if (dst[0] != L'/') {
            return -1;
        }
        for (int32_t i = 0; i < dstLen; ++i) {
            if (dst[i] == L'/') {
                if (++i == dstLen) {
                    return -1;
                }
            } else if (i == 0) {
                return -1;
            }
            if (!iswalnum(dst[i]) && dst[i] != L'_') {
                return -1;
            }
        }
        for (KtFsMount* m = m_activeMounts; m != NULL; m = m->m_next) {
            if (wcscmp(m->m_mountName, dst) == 0) {
                return -7;
            }
        }
    } else {
        for (int32_t i = 0; i < dstLen; ++i) {
            if (dst[i] == L':') {
                if (i + 1 != dstLen) {
                    return -1;
                }
                break;
            }
            if (!iswalnum(dst[i]) && dst[i] != L'_') {
                return -1;
            }
        }
        for (KtFsMount* m = m_activeMounts; m != NULL; m = m->m_next) {
            if (_wcsicmp(m->m_mountName, dst) == 0) {
                return -7;
            }
        }
    }

    if (driveLen == 1) {
        wchar_t rootBuf[4];
        swprintf_s(rootBuf, 4, L"%c:\\", src[0]);
        UINT driveType = GetDriveTypeW(rootBuf);
        if (driveType == DRIVE_CDROM) {
            devIdx = 0;
        } else if (driveType == DRIVE_FIXED) {
            devIdx = 1;
        } else if (driveType == DRIVE_REMOTE) {
            devIdx = 2;
        } else if (driveType == DRIVE_REMOVABLE || driveType == DRIVE_RAMDISK) {
            devIdx = 1;
        } else {
            return -6;
        }

        if (m_devices[devIdx] == NULL) {
            return -10;
        }
        KtFsMount* mount = m_freeMounts;
        if (mount != NULL) {
            EnterCriticalSection(&mount->m_cs);
            int32_t err = mount->Setup(m_devices[devIdx], src, dst, flag);
            if (err == 0) {
                if (m_freeMounts == mount) {
                    m_freeMounts = mount->m_next;
                }
                mount->Unlink();
                if (m_activeMounts != NULL) {
                    m_activeMounts->InsertBefore(mount);
                }
                m_activeMounts = mount;
                if (m_unixPathMode == 0 && m_currentMount == NULL) {
                    m_currentMount = mount;
                }
            }
            LeaveCriticalSection(&mount->m_cs);
            return err;
        }
        return -4;
    }
    return -6;
}

// FUNCTION: KTGL 0x1402b7290
int32_t KtFsCore::FindFirstA(const char* path, uint32_t flags, uint32_t mode,
                             void* findData, void** outHandle, bool async) {
    wchar_t wPath[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, wPath, 0x400) == 0) {
        return -15;
    }
    return FindFirstW(wPath, flags, mode, findData, outHandle, async);
}

// FUNCTION: KTGL 0x1402b7370
int32_t KtFsCore::FindFirstW(const wchar_t* path, uint32_t flags, uint32_t mode,
                             void* findData, void** outHandle, bool async) {
    KtFsAutoLock lock(this);
    if (m_state != 1) {
        return -12;
    }

    const wchar_t* fileName = KtFsFindFileNameW(path);
    if (fileName != NULL) {
        wchar_t dirPart[0x400];
        if (fileName == path) {
            dirPart[0] = L'\0';
        } else {
            KtFsCopyW(dirPart, path, static_cast<int32_t>(fileName - path));
        }

        KtFsMount* resolvedMount = NULL;
        KtFsMount* mount = NULL;
        wchar_t fullPath[0x400];
        int32_t rc = -1;
        if ((flags & 0x1000) == 0) {
            rc = ResolvePath(dirPart, &resolvedMount, fullPath, 0x400, false);
            if (rc != 0 && (flags & 0x2000) != 0) {
                return rc;
            }
        }

        if (rc != 0) {
            if (m_allowFullPath == 0 && (flags & 0x1000) == 0) {
                return -6;
            }

            if (wcsncmp(path, L"\\\\", 2) == 0) {
                if (m_devices[2] != NULL) {
                    mount = &m_devices[2]->m_defaultMount;
                }
                wcscpy_s(fullPath, 0x400, path);
                KtFsReplaceCharW(fullPath + 2, L'\\', L'/');
            } else {
                if (_wfullpath(fullPath, path, 0x400) == NULL) {
                    return -6;
                }
                wchar_t drive[0x100];
                _wsplitpath_s(fullPath, drive, 0x100, NULL, 0, NULL, 0, NULL, 0);
                wcscat_s(drive, 0x100, L"\\");
                switch (GetDriveTypeW(drive)) {
                case DRIVE_REMOVABLE:
                    if (m_devices[1] != NULL) {
                        mount = &m_devices[1]->m_defaultMount;
                    }
                    break;
                case DRIVE_FIXED:
                    if (m_devices[1] != NULL) {
                        mount = &m_devices[1]->m_defaultMount;
                    }
                    break;
                case DRIVE_REMOTE:
                    if (m_devices[2] != NULL) {
                        mount = &m_devices[2]->m_defaultMount;
                    }
                    break;
                case DRIVE_CDROM:
                    if (m_devices[0] != NULL) {
                        mount = &m_devices[0]->m_defaultMount;
                    }
                    break;
                case DRIVE_RAMDISK:
                    if (m_devices[1] != NULL) {
                        mount = &m_devices[1]->m_defaultMount;
                    }
                    break;
                default:
                    break;
                }
                KtFsReplaceCharW(fullPath, L'\\', L'/');
            }

            if (mount == NULL) {
                return -6;
            }
        } else {
            int32_t len = KtFsStrLenW(fullPath);
            if (fullPath[len - 1] != L'/' && fullPath[len - 1] != L'\\') {
                fullPath[len] = L'/';
                wcscpy_s(&fullPath[1] + len, static_cast<size_t>(0x3FF) - len, fileName);
            } else {
                wcscpy_s(fullPath + len, static_cast<size_t>(0x400) - len, fileName);
            }

            mount = resolvedMount;
            if (mount == NULL) {
                KtFsFileEntry* fe = NULL;
                for (int32_t i = 0; i < m_maxFiles; ++i) {
                    if (!m_fileEntries[i].IsInUse()) {
                        fe = &m_fileEntries[i];
                        break;
                    }
                }
                if (fe == NULL) {
                    return -5;
                }
                KtFsHandle* h = NULL;
                for (int32_t i = 0; i < m_maxHandles; ++i) {
                    if (m_handles[i].GetHandleValue() == 0) {
                        h = &m_handles[i];
                        break;
                    }
                }
                if (h == NULL) {
                    return -5;
                }
                int32_t r2 = fe->OpenForFind(NULL, fullPath);
                if (r2 != 0) {
                    return r2;
                }
                r2 = h->BindFile(fe, mode);
                if (r2 != 0) {
                    fe->Release();
                    return r2;
                }
                int32_t r3 = h->FindFirstVirtual(findData, m_activeMounts);
                if (r3 != 0) {
                    h->Reset(false);
                    return r3;
                }
                *outHandle = reinterpret_cast<void*>(h->GetHandleValue());
                return 0;
            }
        }

        KtFsFileEntry* fe = NULL;
        for (int32_t i = 0; i < m_maxFiles; ++i) {
            if (!m_fileEntries[i].IsInUse()) {
                fe = &m_fileEntries[i];
                break;
            }
        }
        if (fe == NULL) {
            return -5;
        }
        KtFsHandle* h = NULL;
        for (int32_t i = 0; i < m_maxHandles; ++i) {
            if (m_handles[i].GetHandleValue() == 0) {
                h = &m_handles[i];
                break;
            }
        }
        if (h == NULL) {
            return -5;
        }

        int32_t err = fe->OpenForFind(mount, fullPath);
        if (err != 0) {
            return err;
        }
        err = h->BindFile(fe, mode);
        if (err != 0) {
            fe->Release();
            return err;
        }
        err = h->RequestFindFirst(findData);
        if (err != 0) {
            h->Reset(false);
            return err;
        }
        if (!async) {
            LeaveCriticalSection(&m_cs);
            h->WaitComplete();
            EnterCriticalSection(&m_cs);
            switch (h->GetAsyncState(&err)) {
            case 1:
                break;
            case 8:
                h->Reset(false);
                return err;
            default:
                h->Reset(false);
                return -14;
            }
        }
        *outHandle = reinterpret_cast<void*>(h->GetHandleValue());
        return 0;
    }

    return -6;
}

// FUNCTION: KTGL 0x1402b7a70
int32_t KtFsCore::FindNext(uint64_t handle, void* findData, bool async) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    KtFsHandle* h = KtFsDecodeHandle(handle);
    if (h == NULL || h->GetHandleValue() != handle) {
        return -16;
    }
    if (h->GetMount() == NULL) {
        return h->FindNextVirtual(findData, m_activeMounts);
    }
    int32_t asyncErr = h->RequestFindNext(findData);
    if (asyncErr != 0) {
        return asyncErr;
    }
    if (async) {
        return 0;
    }
    LeaveCriticalSection(&m_cs);
    h->WaitComplete();
    EnterCriticalSection(&m_cs);
    switch (h->GetAsyncState(&asyncErr)) {
    case 1:
        return 0;
    case 8:
        return asyncErr;
    default:
        return -14;
    }
}

// FUNCTION: KTGL 0x1402b7bd0
int32_t KtFsCore::Flush(uint64_t handle, bool async) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    KtFsHandle* h = KtFsDecodeHandle(handle);
    if (h == NULL || h->GetHandleValue() != handle) {
        return -16;
    }
    int32_t asyncErr = h->RequestFlush();
    if (asyncErr != 0) {
        return asyncErr;
    }
    if (async) {
        return 0;
    }
    LeaveCriticalSection(&m_cs);
    h->WaitComplete();
    EnterCriticalSection(&m_cs);
    switch (h->GetAsyncState(&asyncErr)) {
    case 1:
        return 0;
    case 8:
        return asyncErr;
    default:
        return -14;
    }
}

// FUNCTION: KTGL 0x1402b7ce0
uint32_t KtFsCore::CalcRequiredMemory(const KtFsConfig* cfg) {
    uint32_t total = 0;
    if (cfg->maxFiles > 0) {
        total = static_cast<uint32_t>(cfg->maxFiles * (sizeof(KtFsFileEntry) + sizeof(KtFsHandle)));
    }
    if (cfg->maxMounts > 0) {
        total += static_cast<uint32_t>(cfg->maxMounts * sizeof(KtFsMount));
    }
    uint32_t flags = cfg->flags;
    if (flags & 1) {
        total += sizeof(KtFsDevice);
    }
    if (flags & 2) {
        total += sizeof(KtFsDevice);
    }
    if (flags & 4) {
        total += sizeof(KtFsDevice);
    }
    if (flags & 0x20000) {
        total += sizeof(KtFsMount);
    }
    if (flags & 0x80000) {
        total += static_cast<uint32_t>(((cfg->blockCacheSize + 0x3F) / 0x40 + 2) * 0x40);
    }
    if (flags & 0x100000) {
        total += static_cast<uint32_t>(((KtFsCache2_CalcSize(cfg->cache2Param) + 0x3F) / 0x40 + 3) * 0x40);
    }
    return total;
}

// FUNCTION: KTGL 0x1402b7dc0
int32_t KtFsCore::GetCurrentDirA(char* buf, int32_t size) {
    wchar_t wBuf[0x400];
    int32_t rc = GetCurrentDirW(wBuf, 0x400);
    if (rc >= 0) {
        if (WideCharToMultiByte(g_ktglFsCodePage, 0, wBuf, -1, buf, size, NULL, NULL) == 0) {
            rc = -15;
        }
    }
    return rc;
}

// FUNCTION: KTGL 0x1402b7e70
int32_t KtFsCore::GetCurrentDirW(wchar_t* buf, int32_t size) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -12;
    } else if (m_currentMount == NULL) {
        if (m_unixPathMode != 0) {
            if (static_cast<uint32_t>(size) < 2u) {
                ret = -15;
            } else {
                wcscpy_s(buf, size, L"/");
                ret = 1;
            }
        } else {
            ret = -13;
        }
    } else {
        CRITICAL_SECTION* mcs = &m_currentMount->m_cs;
        EnterCriticalSection(mcs);
        const wchar_t* mountName = m_currentMount->m_mountName;
        ret = KtFsStrLenW(mountName);
        if (ret < size) {
            swprintf_s(buf, size, L"%s", mountName);
            const wchar_t* curDir = m_currentMount->m_curDir;
            int32_t dirLen = KtFsStrLenW(curDir);
            if (dirLen <= 0) {
                if (m_unixPathMode == 0) {
                    if (ret + 1 < size) {
                        wcscpy_s(buf + ret, size - ret, L"/");
                        ret += 1;
                    } else {
                        ret = -15;
                    }
                }
            } else {
                if (ret + dirLen < size) {
                    KtFsCopyW(buf + ret, curDir, dirLen);
                    ret += dirLen;
                } else {
                    ret = -15;
                }
            }
        } else {
            ret = -15;
        }
        LeaveCriticalSection(mcs);
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}
