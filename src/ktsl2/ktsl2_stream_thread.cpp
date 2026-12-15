#include "ktsl2_stream_thread.h"
#include <DirectXMath.h>
#include <process.h>
#include <string.h>

namespace ktsl2 {

#pragma pack(push, 8)
struct THREADNAME_INFO {
    DWORD dwType;
    LPCSTR szName;
    DWORD dwThreadID;
    DWORD dwFlags;
};
#pragma pack(pop)

// ============================================================================
// Ktsl2Thread (0x1404243c0 .. 0x1404246f5)
// ============================================================================

// FUNCTION: KTSL2 0x140424660
static void SetThreadNameInternal(DWORD dwThreadID, const char* szThreadName) {
    THREADNAME_INFO info;
    info.dwType = 0x1000;
    info.szName = szThreadName;
    info.dwThreadID = dwThreadID;
    info.dwFlags = 0;
    __try {
        RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), (ULONG_PTR*)&info);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
}

// FUNCTION: KTSL2 0x1404243c0
int Ktsl2Thread::Create(unsigned int (*func)(void*), void* arg, unsigned int flags, int priority, unsigned int stackSize, const wchar_t* name) {
    switch (priority) {
    case THREAD_PRIORITY_IDLE:
    case THREAD_PRIORITY_LOWEST:
    case THREAD_PRIORITY_BELOW_NORMAL:
    case THREAD_PRIORITY_NORMAL:
    case THREAD_PRIORITY_ABOVE_NORMAL:
    case THREAD_PRIORITY_HIGHEST:
    case THREAD_PRIORITY_TIME_CRITICAL:
        break;
    default:
        return -1;
    }

    if (stackSize != 0 && stackSize < 0x4000) {
        return -1;
    }

    if (m_hThread != NULL) {
        return -16;
    }

    m_arg = arg;
    m_func = func;
    unsigned int tid;
    HANDLE h = (HANDLE)_beginthreadex(NULL, stackSize, ThreadProc, this, CREATE_SUSPENDED, &tid);
    m_hThread = h;
    m_threadId = tid;
    SetThreadPriority(h, priority);

    if (name != NULL) {
        char* dst = m_name;
        unsigned int i = 0;
        for (; i < 31; ++i) {
            wchar_t c = name[dst - m_name];
            if (c == L'\0') {
                break;
            }
            if (c < 0x20 || c > 0x7e) {
                *dst = '_';
            } else {
                *dst = (char)c;
            }
            ++dst;
        }
        *dst = '\0';
    } else {
        strcpy_s(m_name, sizeof(m_name), "KTSL2_Noname");
    }

    if (!(flags & 1)) {
        ResumeThread(m_hThread);
    }

    return 0;
}

// FUNCTION: KTSL2 0x140424550
void Ktsl2Thread::Init() {
    memset(this, 0, sizeof(*this));
}

// FUNCTION: KTSL2 0x140424580
bool Ktsl2Thread::IsValid() const {
    return m_hThread != NULL;
}

// FUNCTION: KTSL2 0x140424590
int Ktsl2Thread::Join(unsigned int* outExitCode) {
    if (m_hThread == NULL) {
        return -27;
    }
    if (WaitForSingleObject(m_hThread, INFINITE) != WAIT_OBJECT_0) {
        return -5;
    }
    DWORD exitCode;
    GetExitCodeThread(m_hThread, &exitCode);
    CloseHandle(m_hThread);
    m_hThread = NULL;
    if (outExitCode != NULL) {
        *outExitCode = exitCode;
    }
    m_exitCode = exitCode;
    return 0;
}

// FUNCTION: KTSL2 0x140424630
int Ktsl2Thread::Resume() {
    return (ResumeThread(m_hThread) == (DWORD)-1) ? -5 : 0;
}

// FUNCTION: KTSL2 0x1404246b0
int Ktsl2Thread::SleepMs(unsigned int ms) {
    Sleep(ms);
    return 0;
}

// FUNCTION: KTSL2 0x1404246d0
unsigned int __stdcall Ktsl2Thread::ThreadProc(void* param) {
    Ktsl2Thread* self = (Ktsl2Thread*)param;
    SetThreadNameInternal((DWORD)-1, self->m_name);
    unsigned int ret = self->m_func(self->m_arg);
    self->m_exitCode = ret;
    return ret;
}

// ============================================================================
// XAPO #1: FilterXapo (0x140424700 .. 0x140424c50)
// ============================================================================

static XAPO_REGISTRATION_PROPERTIES s_filterXapoRegProps = {
    { 0xD4A10ECD, 0x3AD8, 0x407D, { 0x87, 0xC6, 0x54, 0x50, 0x3D, 0x07, 0xA2, 0x4F } },
    L"Ktsl2BiquadFilterAPO",
    L"Copyright (C)2014 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};
static XAPO_REGISTRATION_PROPERTIES s_envelopeXapoRegProps = {
    { 0x10003793, 0x82D8, 0x4A8E, { 0x9F, 0xCF, 0x85, 0xA2, 0x0B, 0xA9, 0x85, 0xCA } },
    L"Ktsl2VolumeFaderAPO",
    L"Copyright (C)2015-2019 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};
static XAPO_REGISTRATION_PROPERTIES s_meterXapoRegProps = {
    { 0xE23DE876, 0x8F7D, 0x4E04, { 0xBB, 0xB4, 0x96, 0xBB, 0xD9, 0x0C, 0x23, 0x0F } },
    L"Ktsl2LevelMeterAPO",
    L"Copyright (C)2014 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};

// FUNCTION: KTSL2 0x140424700
FilterXapo::FilterXapo()
    : CXAPOParametersBase(&s_filterXapoRegProps, (BYTE*)m_paramBlocks, sizeof(FilterParams), FALSE)
    , m_state()
    , m_processFn(NULL)
{
    memset(m_paramBlocks, 0, sizeof(m_paramBlocks));
}

// FUNCTION: KTSL2 0x1404248c0
HRESULT STDMETHODCALLTYPE FilterXapo::LockForProcess(
    UINT32 InputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
    UINT32 OutputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    m_processFn = NULL;
    HRESULT hr = CXAPOBase::LockForProcess(
        InputLockedParameterCount, pInputLockedParameters,
        OutputLockedParameterCount, pOutputLockedParameters);
    if (SUCCEEDED(hr)) {
        m_wfx = *pInputLockedParameters[0].pFormat;
        switch (m_wfx.nChannels) {
        case 1:  m_processFn = FilterProcessCh1;  break;
        case 2:  m_processFn = FilterProcessCh2;  break;
        case 4:  m_processFn = FilterProcessCh4;  break;
        case 6:  m_processFn = FilterProcessCh6;  break;
        case 8:  m_processFn = FilterProcessCh8;  break;
        case 12: m_processFn = FilterProcessCh12; break;
        default: break;
        }
    }
    return hr;
}

// FUNCTION: KTSL2 0x140424a00
void STDMETHODCALLTYPE FilterXapo::Process(
    UINT32 InputProcessParameterCount,
    const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
    UINT32 OutputProcessParameterCount,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
    BOOL IsEnabled)
{
    (void)InputProcessParameterCount;
    (void)OutputProcessParameterCount;
    (void)pOutputProcessParameters;

    if (!IsEnabled) {
        memset(m_state.history, 0, sizeof(m_state.history));
        return;
    }

    const FilterParams* p = (const FilterParams*)BeginProcess();
    FilterParams params = *p;
    m_state.params = *p;
    if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID && params.enabled != 0) {
        if (m_processFn != NULL) {
            m_processFn(&m_state, (float*)pInputProcessParameters[0].pBuffer, pInputProcessParameters[0].ValidFrameCount);
        } else if (m_wfx.nChannels <= 12) {
            FilterProcessChN(&m_state, m_wfx.nChannels, (float*)pInputProcessParameters[0].pBuffer, pInputProcessParameters[0].ValidFrameCount);
        }
    } else {
        memset(m_state.history, 0, sizeof(m_state.history));
    }
    EndProcess();
}

// FUNCTION: KTSL2 0x140424c10
ULONG STDMETHODCALLTYPE FilterXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~FilterXapo();
    }
    return r;
}

// ============================================================================
// XAPO #2: EnvelopeXapo (0x140424c60 .. 0x140425f40)
// ============================================================================

// FUNCTION: KTSL2 0x1404259c0
static void ScaleBufferGain(float* buf, float gain, uint32_t count) {
    if (((uintptr_t)buf & 3) == 0) {
        uintptr_t align = ((uintptr_t)buf >> 2) & 3;
        if (align != 0) {
            uint32_t head = 4 - (uint32_t)align;
            if (head > count) {
                head = count;
            }
            for (uint32_t i = 0; i < head; ++i) {
                *buf++ *= gain;
            }
            count -= head;
        }
        uint32_t vecCount = count >> 2;
        if (vecCount != 0) {
            __m128 g = _mm_set1_ps(gain);
            float* vp = buf;
            for (uint32_t i = 0; i < vecCount; ++i) {
                _mm_store_ps(vp, _mm_mul_ps(_mm_load_ps(vp), g));
                vp += 4;
            }
            buf += vecCount * 4;
            count -= vecCount * 4;
        }
        if (count != 0) {
            for (uint32_t i = 0; i < count; ++i) {
                *buf++ *= gain;
            }
        }
    } else {
        for (; count > 0; --count) {
            *buf *= gain;
        }
    }
}

// FUNCTION: KTSL2 0x140424c60
EnvelopeXapo::EnvelopeXapo(float* outGainPtr, void (*stateCb)(void*, uint32_t), void* stateCbCtx)
    : CXAPOParametersBase(&s_envelopeXapoRegProps, (BYTE*)m_paramBlocks, sizeof(EnvelopeParam), FALSE)
    , m_outGainPtr(outGainPtr)
    , m_stateCb(stateCb)
    , m_stateCbCtx(stateCbCtx)
    , m_state(0)
    , m_curSample(0)
    , m_curGain(1.0f)
{
    memset(m_paramBlocks, 0, sizeof(m_paramBlocks));
}

// FUNCTION: KTSL2 0x140424de0
float EnvelopeXapo::CalcCurrentGain() const {
    uint32_t last = m_nodeCount - 1;
    uint32_t idx = m_curNode;
    if (idx >= last) {
        return m_nodes[last].gain;
    }
    uint32_t t0 = m_nodes[idx].sampleTime;
    float g0 = m_nodes[idx].gain;
    float dt = (float)(m_curSample - t0);
    uint32_t t1 = m_nodes[idx + 1].sampleTime;
    float g1 = m_nodes[idx + 1].gain;
    return (dt / (float)(t1 - t0)) * (g1 - g0) + g0;
}

// FUNCTION: KTSL2 0x140424e70
HRESULT STDMETHODCALLTYPE EnvelopeXapo::LockForProcess(
    UINT32 InputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
    UINT32 OutputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    HRESULT hr = CXAPOBase::LockForProcess(
        InputLockedParameterCount, pInputLockedParameters,
        OutputLockedParameterCount, pOutputLockedParameters);
    if (SUCCEEDED(hr)) {
        m_wfx = *pInputLockedParameters[0].pFormat;
        m_state = 0;
        m_nodeCount = 0;
        m_curGain = 1.0f;
    }
    return hr;
}

// FUNCTION: KTSL2 0x140425cc0
bool EnvelopeXapo::UpdateEnvelope(const EnvelopeParam* param) {
    if (m_wfx.nSamplesPerSec < 1000 || m_wfx.nSamplesPerSec > 200000) {
        return false;
    }
    const EnvelopePointIn* pts = param->points;
    if (pts == NULL) {
        return false;
    }
    float baseGain;
    switch (param->mode) {
    case 0:
        baseGain = 1.0f;
        break;
    case 1:
        baseGain = m_curGain;
        break;
    default:
        return false;
    }

    uint32_t count = param->count;
    if (count != 0) {
        if (count > 16) {
            return false;
        }

        EnvelopeNode tmp[16];
        uint32_t accum = 0;
        for (uint32_t i = 0; i < count; ++i) {
            float dur = pts[i].durationSec;
            uint32_t samples = (uint32_t)((float)m_wfx.nSamplesPerSec * dur);
            if (dur < 0.001f || dur > 100.0f || samples < 1) {
                return false;
            }
            float g = pts[i].gain;
            if (g < 0.0f || g > 1.0f) {
                return false;
            }
            accum += samples;
            tmp[i].sampleTime = accum;
            tmp[i].gain = g * baseGain;
        }

        memcpy(&m_nodes[1], tmp, count * sizeof(EnvelopeNode));
        m_nodeCount = param->count + 1;
        m_nodes[0].sampleTime = 0;
        if (param->mode == 0) {
            m_nodes[0].gain = 0.0f;
            m_curGain = 0.0f;
            if (m_state != 1) {
                m_state = 1;
                if (m_stateCb != NULL) {
                    m_stateCb(m_stateCbCtx, 1);
                }
            }
        } else {
            m_nodes[0].gain = m_curGain;
            if (m_state != 2) {
                m_state = 2;
                if (m_stateCb != NULL) {
                    m_stateCb(m_stateCbCtx, 2);
                }
            }
        }
        m_curNode = 0;
        m_curSample = 0;
    } else {
        m_nodeCount = 0;
    }
    return true;
}

// FUNCTION: KTSL2 0x140424ef0
void STDMETHODCALLTYPE EnvelopeXapo::Process(
    UINT32 InputProcessParameterCount,
    const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
    UINT32 OutputProcessParameterCount,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
    BOOL IsEnabled)
{
    (void)InputProcessParameterCount;
    (void)OutputProcessParameterCount;

    if (ParametersChanged()) {
        EnvelopeParam p = *(const EnvelopeParam*)BeginProcess();
        UpdateEnvelope(&p);
        EndProcess();
    }

    if (!IsEnabled) {
        return;
    }

    if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID) {
        if (m_state == 1 || m_state == 2) {
            uint32_t totalFrames = pInputProcessParameters[0].ValidFrameCount;
            float* buf = (float*)pInputProcessParameters[0].pBuffer;
            uint32_t processed = 0;
            while (processed < totalFrames) {
                uint32_t segEnd = m_nodes[m_curNode + 1].sampleTime;
                uint32_t remain = totalFrames - processed;
                uint32_t toSegEnd = segEnd - m_curSample;
                uint32_t step = (toSegEnd <= remain) ? toSegEnd : remain;
                uint32_t t0 = m_nodes[m_curNode].sampleTime;
                float denom = (float)(m_nodes[m_curNode + 1].sampleTime - t0);
                float g0 = m_nodes[m_curNode].gain;
                float dg = m_nodes[m_curNode + 1].gain - g0;
                float curGain = m_curGain;

                switch (m_wfx.nChannels) {
                case 1:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        buf[0] *= curGain;
                        buf += 1;
                    }
                    break;
                case 2:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        __m128 v = _mm_unpacklo_ps(_mm_load_ss(&buf[0]), _mm_load_ss(&buf[1]));
                        v = _mm_mul_ps(v, _mm_set1_ps(curGain));
                        _mm_store_ss(&buf[0], v);
                        _mm_store_ss(&buf[1], _mm_shuffle_ps(v, v, 0x55));
                        buf += 2;
                    }
                    break;
                case 3:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        __m128 v = _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(&buf[0]), _mm_load_ss(&buf[1])), _mm_load_ss(&buf[2]));
                        v = _mm_mul_ps(v, _mm_set1_ps(curGain));
                        _mm_store_ss(&buf[0], v);
                        _mm_store_ss(&buf[1], _mm_shuffle_ps(v, v, 0x55));
                        _mm_store_ss(&buf[2], _mm_shuffle_ps(v, v, 0xAA));
                        buf += 3;
                    }
                    break;
                case 4:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        __m128 v = _mm_loadu_ps(buf);
                        v = _mm_mul_ps(v, _mm_set1_ps(curGain));
                        _mm_storeu_ps(buf, v);
                        buf += 4;
                    }
                    break;
                case 5:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        __m128 v = _mm_loadu_ps(buf);
                        v = _mm_mul_ps(v, _mm_set1_ps(curGain));
                        _mm_storeu_ps(buf, v);
                        buf[4] *= curGain;
                        buf += 5;
                    }
                    break;
                case 6:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        __m128 g = _mm_set1_ps(curGain);
                        __m128 v0 = _mm_mul_ps(_mm_loadu_ps(buf), g);
                        _mm_storeu_ps(buf, v0);
                        buf += 4;
                        __m128 v1 = _mm_unpacklo_ps(_mm_load_ss(&buf[0]), _mm_load_ss(&buf[1]));
                        v1 = _mm_mul_ps(v1, g);
                        _mm_store_ss(&buf[0], v1);
                        _mm_store_ss(&buf[1], _mm_shuffle_ps(v1, v1, 0x55));
                        buf += 2;
                    }
                    break;
                case 7:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        __m128 g = _mm_set1_ps(curGain);
                        __m128 v0 = _mm_mul_ps(_mm_loadu_ps(buf), g);
                        _mm_storeu_ps(buf, v0);
                        buf += 4;
                        __m128 v1 = _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(&buf[0]), _mm_load_ss(&buf[1])), _mm_load_ss(&buf[2]));
                        v1 = _mm_mul_ps(v1, g);
                        _mm_store_ss(&buf[0], v1);
                        _mm_store_ss(&buf[1], _mm_shuffle_ps(v1, v1, 0x55));
                        _mm_store_ss(&buf[2], _mm_shuffle_ps(v1, v1, 0xAA));
                        buf += 3;
                    }
                    break;
                case 8:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        __m128 g = _mm_set1_ps(curGain);
                        _mm_storeu_ps(buf, _mm_mul_ps(_mm_loadu_ps(buf), g));
                        _mm_storeu_ps(buf + 4, _mm_mul_ps(_mm_loadu_ps(buf + 4), g));
                        buf += 8;
                    }
                    break;
                default:
                    for (uint32_t i = 0; i < step; ++i) {
                        curGain = ((float)(m_curSample - t0 + i) / denom) * dg + g0;
                        for (uint32_t c = 0; c < m_wfx.nChannels; ++c) {
                            *buf++ *= curGain;
                        }
                    }
                    break;
                }

                m_curSample += step;
                processed += step;
                m_curGain = curGain;

                if (m_curSample >= segEnd) {
                    ++m_curNode;
                    if (m_curNode >= m_nodeCount - 1) {
                        m_curGain = m_nodes[m_nodeCount - 1].gain;
                        if (m_state == 2) {
                            m_state = 4;
                            if (m_stateCb != NULL) {
                                m_stateCb(m_stateCbCtx, 4);
                            }
                        } else if (m_state != 3) {
                            m_state = 3;
                            if (m_stateCb != NULL) {
                                m_stateCb(m_stateCbCtx, 3);
                            }
                        }
                        if (processed < totalFrames && m_curGain < 1.0f) {
                            uint32_t tailSamples = (totalFrames - processed) * m_wfx.nChannels;
                            if (m_curGain > 0.0f) {
                                ScaleBufferGain(buf, m_curGain, tailSamples);
                            } else {
                                memset(buf, 0, tailSamples * sizeof(float));
                            }
                        }
                        break;
                    }
                }
            }
        } else if (m_state == 3 || m_state == 4) {
            if (m_curGain < 1.0f) {
                if (m_curGain > 0.0f) {
                    ScaleBufferGain((float*)pInputProcessParameters[0].pBuffer, m_curGain, pInputProcessParameters[0].ValidFrameCount * m_wfx.nChannels);
                } else {
                    pOutputProcessParameters[0].BufferFlags = XAPO_BUFFER_SILENT;
                }
            }
        }
    } else if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_SILENT) {
        pOutputProcessParameters[0].BufferFlags = XAPO_BUFFER_SILENT;
        if (m_state == 1 || m_state == 2) {
            uint32_t nextSample = m_curSample + pInputProcessParameters[0].ValidFrameCount;
            uint32_t last = m_nodeCount - 1;
            while (m_curNode < last) {
                if (nextSample < m_nodes[m_curNode + 1].sampleTime) {
                    break;
                }
                ++m_curNode;
            }
            if (m_curNode >= last) {
                m_curSample = m_nodes[last].sampleTime;
                m_curGain = m_nodes[last].gain;
                if (m_state == 2) {
                    m_state = 4;
                    if (m_stateCb != NULL) {
                        m_stateCb(m_stateCbCtx, 4);
                    }
                } else if (m_state != 3) {
                    m_state = 3;
                    if (m_stateCb != NULL) {
                        m_stateCb(m_stateCbCtx, 3);
                    }
                }
            } else {
                m_curSample = nextSample;
                m_curGain = CalcCurrentGain();
            }
        }
    }

    if (m_outGainPtr != NULL) {
        *m_outGainPtr = m_curGain;
    }
}

// FUNCTION: KTSL2 0x140425980
ULONG STDMETHODCALLTYPE EnvelopeXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~EnvelopeXapo();
    }
    return r;
}

// ============================================================================
// XAPO #3: MeterXapo (0x140425f50 .. 0x1404267d0)
// ============================================================================

static inline DirectX::XMVECTOR SelectZeroByMask(DirectX::FXMVECTOR val, uint32_t c0, uint32_t c1, uint32_t c2, uint32_t c3) {
    DirectX::XMVECTOR ctrl = DirectX::XMVectorSelectControl(c0, c1, c2, c3);
    return DirectX::XMVectorSelect(val, DirectX::XMVectorZero(), ctrl);
}

// FUNCTION: KTSL2 0x140425f50
MeterXapo::MeterXapo()
    : CXAPOParametersBase(&s_meterXapoRegProps, (BYTE*)m_paramBlocks, sizeof(MeterParams), TRUE)
{
    m_historyIdx = 0;
    m_resetPeak = 0;
    memset(m_paramBlocks, 0, sizeof(m_paramBlocks));
    memset(m_peak, 0, sizeof(m_peak) + sizeof(m_rmsHistory));
}

// FUNCTION: KTSL2 0x140426070
void STDMETHODCALLTYPE MeterXapo::GetParameters(void* pParameters, UINT32 ParameterByteSize) {
    CXAPOParametersBase::GetParameters(pParameters, ParameterByteSize);
    m_resetPeak = 1;
}

// FUNCTION: KTSL2 0x1404260a0
HRESULT STDMETHODCALLTYPE MeterXapo::LockForProcess(
    UINT32 InputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
    UINT32 OutputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    HRESULT hr = CXAPOBase::LockForProcess(
        InputLockedParameterCount, pInputLockedParameters,
        OutputLockedParameterCount, pOutputLockedParameters);
    if (SUCCEEDED(hr)) {
        m_wfx = *pInputLockedParameters[0].pFormat;
    }
    return hr;
}

// FUNCTION: KTSL2 0x140426100
void STDMETHODCALLTYPE MeterXapo::Process(
    UINT32 InputProcessParameterCount,
    const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
    UINT32 OutputProcessParameterCount,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
    BOOL IsEnabled)
{
    (void)InputProcessParameterCount;
    (void)OutputProcessParameterCount;
    (void)pOutputProcessParameters;

    if (!IsEnabled) {
        return;
    }

    using namespace DirectX;
    MeterParams* out = (MeterParams*)BeginProcess();
    uint32_t resetPeak = m_resetPeak;
    m_resetPeak = 0;
    uint32_t channels = m_wfx.nChannels;

    XMVECTOR zero = XMVectorZero();
    XMVECTOR peak0 = zero;
    XMVECTOR peak1 = zero;
    XMVECTOR sq0 = zero;
    XMVECTOR sq1 = zero;

    if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID && pInputProcessParameters[0].ValidFrameCount != 0) {
        uint32_t frames = pInputProcessParameters[0].ValidFrameCount;
        switch (channels) {
        case 8: {
            const XMFLOAT4A* p = (const XMFLOAT4A*)pInputProcessParameters[0].pBuffer;
            for (uint32_t i = 0; i < frames; ++i) {
                XMVECTOR v0 = XMLoadFloat4A(p++);
                peak0 = XMVectorMax(peak0, XMVectorAbs(v0));
                sq0 = XMVectorAdd(sq0, XMVectorMultiply(v0, v0));
                XMVECTOR v1 = XMLoadFloat4A(p++);
                peak1 = XMVectorMax(peak1, XMVectorAbs(v1));
                sq1 = XMVectorAdd(sq1, XMVectorMultiply(v1, v1));
            }
            break;
        }
        case 7: {
            const float* p = (const float*)pInputProcessParameters[0].pBuffer;
            for (uint32_t i = 0; i < frames; ++i) {
                XMVECTOR v0 = XMLoadFloat4((const XMFLOAT4*)p);
                peak0 = XMVectorMax(peak0, XMVectorAbs(v0));
                sq0 = XMVectorAdd(sq0, XMVectorMultiply(v0, v0));
                XMVECTOR v1 = _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(p + 4), _mm_load_ss(p + 5)), _mm_load_ss(p + 6));
                p += 7;
                peak1 = XMVectorMax(peak1, XMVectorAbs(v1));
                sq1 = XMVectorAdd(sq1, XMVectorMultiply(v1, v1));
            }
            XMVECTOR ctrl = XMVectorSelectControl(0, 0, 0, 1);
            peak1 = XMVectorSelect(peak1, XMVectorZero(), ctrl);
            sq1 = XMVectorSelect(sq1, zero, ctrl);
            break;
        }
        case 6: {
            const float* p = (const float*)pInputProcessParameters[0].pBuffer;
            for (uint32_t i = 0; i < frames; ++i) {
                XMVECTOR v0 = XMLoadFloat4((const XMFLOAT4*)p);
                peak0 = XMVectorMax(peak0, XMVectorAbs(v0));
                sq0 = XMVectorAdd(sq0, XMVectorMultiply(v0, v0));
                XMVECTOR v1 = XMLoadFloat2((const XMFLOAT2*)(p + 4));
                p += 6;
                peak1 = XMVectorMax(peak1, XMVectorAbs(v1));
                sq1 = XMVectorAdd(sq1, XMVectorMultiply(v1, v1));
            }
            XMVECTOR ctrl = XMVectorSelectControl(0, 0, 1, 1);
            peak1 = XMVectorSelect(peak1, XMVectorZero(), ctrl);
            sq1 = XMVectorSelect(sq1, zero, ctrl);
            break;
        }
        case 5: {
            const float* p = (const float*)pInputProcessParameters[0].pBuffer;
            for (uint32_t i = 0; i < frames; ++i) {
                XMVECTOR v0 = XMLoadFloat4((const XMFLOAT4*)p);
                peak0 = XMVectorMax(peak0, XMVectorAbs(v0));
                sq0 = XMVectorAdd(sq0, XMVectorMultiply(v0, v0));
                XMVECTOR v1 = XMLoadFloat(p + 4);
                p += 5;
                peak1 = XMVectorMax(peak1, XMVectorAbs(v1));
                sq1 = XMVectorAdd(sq1, XMVectorMultiply(v1, v1));
            }
            XMVECTOR ctrl = XMVectorSelectControl(0, 1, 1, 1);
            peak1 = XMVectorSelect(peak1, XMVectorZero(), ctrl);
            sq1 = XMVectorSelect(sq1, zero, ctrl);
            break;
        }
        case 4: {
            const XMFLOAT4A* p = (const XMFLOAT4A*)pInputProcessParameters[0].pBuffer;
            for (uint32_t i = 0; i < frames; ++i) {
                XMVECTOR v = XMLoadFloat4A(p++);
                peak0 = XMVectorMax(peak0, XMVectorAbs(v));
                sq0 = XMVectorAdd(sq0, XMVectorMultiply(v, v));
            }
            break;
        }
        case 3: {
            const float* p = (const float*)pInputProcessParameters[0].pBuffer;
            for (uint32_t i = 0; i < frames; ++i) {
                XMVECTOR v = XMLoadFloat3((const XMFLOAT3*)p);
                p += 3;
                peak0 = XMVectorMax(peak0, XMVectorAbs(v));
                sq0 = XMVectorAdd(sq0, XMVectorMultiply(v, v));
            }
            XMVECTOR ctrl = XMVectorSelectControl(0, 0, 0, 1);
            peak0 = XMVectorSelect(peak0, XMVectorZero(), ctrl);
            sq0 = XMVectorSelect(sq0, zero, ctrl);
            break;
        }
        case 2: {
            const float* p = (const float*)pInputProcessParameters[0].pBuffer;
            for (uint32_t i = 0; i < frames; ++i) {
                XMVECTOR v = XMLoadFloat2((const XMFLOAT2*)p);
                p += 2;
                peak0 = XMVectorMax(peak0, XMVectorAbs(v));
                sq0 = XMVectorAdd(sq0, XMVectorMultiply(v, v));
            }
            XMVECTOR ctrl = XMVectorSelectControl(0, 0, 1, 1);
            peak0 = XMVectorSelect(peak0, XMVectorZero(), ctrl);
            sq0 = XMVectorSelect(sq0, zero, ctrl);
            break;
        }
        case 1: {
            const float* p = (const float*)pInputProcessParameters[0].pBuffer;
            for (uint32_t i = 0; i < frames; ++i) {
                XMVECTOR v = XMLoadFloat(p++);
                peak0 = XMVectorMax(peak0, XMVectorAbs(v));
                sq0 = XMVectorAdd(sq0, XMVectorMultiply(v, v));
            }
            XMVECTOR ctrl = XMVectorSelectControl(0, 1, 1, 1);
            peak0 = XMVectorSelect(peak0, XMVectorZero(), ctrl);
            sq0 = XMVectorSelect(sq0, zero, ctrl);
            break;
        }
        default:
            break;
        }

        XMVECTOR vf = _mm_cvtepi32_ps(_mm_cvtsi32_si128((int)frames));
        vf = _mm_shuffle_ps(vf, vf, 0);
        sq0 = XMVectorDivide(sq0, vf);
        sq1 = XMVectorDivide(sq1, vf);
    }

    if (resetPeak == 0) {
        peak0 = XMVectorMax(m_peak[0], peak0);
        peak1 = XMVectorMax(m_peak[1], peak1);
    }

    m_peak[0] = peak0;
    m_peak[1] = peak1;

    m_rmsHistory[m_historyIdx][0] = sq0;
    m_rmsHistory[m_historyIdx][1] = sq1;

    XMVECTOR eps = XMVectorReplicate(1e-5f);
    XMVECTOR mp0 = XMVectorGreater(peak0, eps);
    XMVECTOR mp1 = XMVectorGreater(peak1, eps);
    peak0 = XMVectorSelect(zero, peak0, mp0);
    peak1 = XMVectorSelect(zero, peak1, mp1);

    XMVECTOR sum0 = m_rmsHistory[0][0];
    XMVECTOR sum1 = m_rmsHistory[0][1];
    for (int i = 1; i < 30; ++i) {
        sum0 = XMVectorAdd(sum0, m_rmsHistory[i][0]);
        sum1 = XMVectorAdd(sum1, m_rmsHistory[i][1]);
    }

    ++m_historyIdx;
    if (m_historyIdx >= 30) {
        m_historyIdx = 0;
    }

    XMVECTOR div30 = XMVectorReplicate(30.0f);
    sum0 = XMVectorDivide(sum0, div30);
    sum1 = XMVectorDivide(sum1, div30);

    XMVECTOR r0 = XMVectorSelect(zero, XMVectorSqrt(sum0), XMVectorGreater(sum0, eps));
    XMVECTOR r1 = XMVectorSelect(zero, XMVectorSqrt(sum1), XMVectorGreater(sum1, eps));

    MeterParams tmp;
    memset(&tmp, 0, sizeof(tmp));
    XMStoreFloat4((XMFLOAT4*)&tmp.peak[0], peak0);
    XMStoreFloat4((XMFLOAT4*)&tmp.peak[4], peak1);
    XMStoreFloat4((XMFLOAT4*)&tmp.rms[0], r0);
    XMStoreFloat4((XMFLOAT4*)&tmp.rms[4], r1);
    tmp.channels = channels;
    *out = tmp;

    EndProcess();
}

// FUNCTION: KTSL2 0x1404267a0
ULONG STDMETHODCALLTYPE MeterXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~MeterXapo();
    }
    return r;
}

// ============================================================================
// Ktsl2MemCacher & Ktsl2FileCacher (0x1404267e0 .. 0x140428118)
// ============================================================================

// FUNCTION: KTSL2 0x1404269b0
void Ktsl2MemCacher::CancelRead() {
}

// FUNCTION: KTSL2 0x1404267f0
int Ktsl2MemCacher::AttachMemory(void* ptr, uint64_t size) {
    if (m_base != NULL && m_size != 0) {
        return -16;
    }
    if (ptr == NULL || size == 0) {
        return -1;
    }
    m_base = ptr;
    m_size = size;
    m_rangeBase = ptr;
    m_rangeLen = size;
    m_loopPos = (uint64_t)-1;
    m_curPos = 0;
    return 0;
}

// FUNCTION: KTSL2 0x140426c60
void* Ktsl2MemCacher::DetachMemory(uint64_t* outSize) {
    void* base = m_base;
    if (base == NULL || m_size == 0) {
        return NULL;
    }
    if (outSize != NULL) {
        *outSize = m_size;
    }
    m_loopPos = (uint64_t)-1;
    m_base = NULL;
    m_size = 0;
    m_rangeBase = NULL;
    m_rangeLen = 0;
    m_curPos = 0;
    return base;
}

// FUNCTION: KTSL2 0x140426f30
uint64_t Ktsl2MemCacher::GetBufferCapacity() {
    return m_size;
}

// FUNCTION: KTSL2 0x140426fa0
void* Ktsl2MemCacher::GetBufferPtr(uint32_t* outSize) {
    if (outSize != NULL) {
        *outSize = (uint32_t)(m_rangeLen - m_curPos);
    }
    return (uint8_t*)m_rangeBase + m_curPos;
}

// FUNCTION: KTSL2 0x1404271c0
uint64_t Ktsl2MemCacher::GetAvailableSize() {
    if (m_loopPos == (uint64_t)-1) {
        return m_rangeLen - m_curPos;
    }
    return (m_curPos <= m_loopPos) ? (m_rangeLen - m_curPos) : (m_rangeLen - m_loopPos);
}

// FUNCTION: KTSL2 0x1404273b0
int Ktsl2MemCacher::GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoop) {
    uint64_t startOff = (uint8_t*)m_rangeBase - (uint8_t*)m_base;
    if (outStart != NULL) {
        *outStart = startOff;
    }
    if (outEnd != NULL) {
        *outEnd = m_rangeLen + startOff;
    }
    if (outLoop != NULL) {
        *outLoop = (m_loopPos != (uint64_t)-1) ? (m_loopPos + startOff) : (uint64_t)-1;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1404274e0
uint64_t Ktsl2MemCacher::GetSize() {
    return m_size;
}

// FUNCTION: KTSL2 0x140427550
uint64_t Ktsl2MemCacher::GetPos() {
    return m_curPos;
}

// FUNCTION: KTSL2 0x140427700
bool Ktsl2MemCacher::IsCached() {
    return m_rangeBase != NULL;
}

// FUNCTION: KTSL2 0x140427850
bool Ktsl2MemCacher::IsEof() {
    if (m_rangeBase == NULL) {
        return true;
    }
    if (m_loopPos != (uint64_t)-1) {
        return false;
    }
    return m_curPos >= m_rangeLen;
}

// FUNCTION: KTSL2 0x140427910
int Ktsl2MemCacher::PollRead() {
    return 0;
}

// FUNCTION: KTSL2 0x1404279c0
int Ktsl2MemCacher::Advance(uint64_t delta) {
    if (delta == 0) {
        return 0;
    }
    uint64_t next = m_curPos + delta;
    if (next > m_rangeLen) {
        if (m_loopPos == (uint64_t)-1) {
            return -40;
        }
        m_curPos = next;
        while (m_curPos >= m_rangeLen) {
            m_curPos -= m_rangeLen;
            m_curPos += m_loopPos;
        }
        return 0;
    }
    m_curPos = next;
    if (next == m_rangeLen) {
        if (m_loopPos != (uint64_t)-1) {
            next = m_loopPos;
        }
        m_curPos = next;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140427d20
int Ktsl2MemCacher::RequestRead(uint32_t size, uint32_t flags) {
    (void)size;
    (void)flags;
    if (m_cb != NULL) {
        m_cb(0, m_cbCtx);
    }
    return 0;
}

// FUNCTION: KTSL2 0x140426850
int Ktsl2FileCacher::AttachFile(Ktsl2FileStream* file, uint64_t offset, uint64_t size) {
    DspScopedLock lock(&m_lock);
    if (m_file != NULL) {
        return -38;
    }
    if (file == NULL) {
        return -1;
    }
    uint64_t totalSize = file->GetSize();
    if (offset >= totalSize) {
        return -1;
    }
    if (size != 0) {
        if (offset + size > totalSize) {
            return -1;
        }
    } else {
        size = totalSize - offset;
    }
    m_file = file;
    m_baseOffset = offset;
    m_fileSize = size;
    m_rangeStart = 0;
    m_rangeEnd = size;
    m_loopPoint = (uint64_t)-1;
    m_bufCapacity = GetMaxBufferSize();
    m_bufReadPos = 0;
    m_bufValidLen = 0;
    m_curPos = 0;
    m_reqPos = 0;
    m_reqLen = 0;
    m_reqFlags = 0;
    m_status = 0;
    OnAttach();
    return 0;
}

// 0x1404269b0 is Ktsl2MemCacher::CancelRead (above); 0x1404267e0 is its placement operator delete (ktsl2_dsp.h)

// FUNCTION: KTSL2 0x1404269c0
void Ktsl2FileCacher::CancelRead() {
    DspScopedLock lock(&m_lock);
    if (m_reqLen > 0) {
        m_reqPos = 0;
        m_reqLen = 0;
        m_reqFlags = 0;
        m_status = -41;
    }
}

// FUNCTION: KTSL2 0x140426ac0
int CreateFileCacher(const Ktsl2FileCacherConfig* cfg, void* objMem, uint32_t objMemSize, void* cacheBuf, uint32_t cacheBufSize, Ktsl2FileCacher** outCacher) {
    if (objMem == NULL || objMemSize == 0 || outCacher == NULL || cacheBuf == NULL || cacheBufSize == 0) {
        return -1;
    }
    uint8_t* origBuf = (uint8_t*)cacheBuf;
    cacheBuf = (void*)(((uintptr_t)cacheBuf + 15) & ~(uintptr_t)15);
    if ((uint8_t*)cacheBuf >= origBuf + cacheBufSize) {
        return -1;
    }
    uintptr_t rem = cacheBufSize - ((uint8_t*)cacheBuf - origBuf);
    uint32_t alignedSize = (uint32_t)rem & ~15u;
    if (alignedSize == 0) {
        return -1;
    }
    void* alignedObj = (void*)(((uintptr_t)objMem + 7) & ~(uintptr_t)7);
    Ktsl2FileCacher* p = new (alignedObj) Ktsl2FileCacher(objMem, cfg, cacheBuf, alignedSize);
    int ret = p->Init(cfg);
    if (ret == 0) {
        *outCacher = p;
    }
    return ret;
}

// FUNCTION: KTSL2 0x140426ba0
int DestroyMemCacher(Ktsl2MemCacher* cacher, void** outMem) {
    if (cacher == NULL) {
        return -1;
    }
    if (outMem != NULL) {
        *outMem = cacher->m_mem;
    }
    cacher->~Ktsl2MemCacher();
    return 0;
}

// FUNCTION: KTSL2 0x140426be0
int DestroyFileCacher(Ktsl2FileCacher* cacher, void** outMem) {
    if (cacher == NULL) {
        return -1;
    }
    void* mem = cacher->m_mem;
    int ret = cacher->Term();
    if (ret == 0) {
        cacher->~Ktsl2FileCacher();
        if (outMem != NULL) {
            *outMem = mem;
        }
        return 0;
    }
    return ret;
}

// FUNCTION: KTSL2 0x140426cb0
Ktsl2FileStream* Ktsl2FileCacher::DetachFile() {
    DspScopedLock lock(&m_lock);
    if (m_file == NULL) {
        return NULL;
    }
    if (m_doneEvent.Poll() != 0) {
        m_reqLen = 0;
        lock.Unlock();
        m_doneEvent.Wait(0);
        lock.Lock();
    }
    Ktsl2FileStream* file = m_file;
    m_file = NULL;
    m_baseOffset = 0;
    m_fileSize = 0;
    m_rangeStart = 0;
    m_rangeEnd = 0;
    m_loopPoint = (uint64_t)-1;
    m_bufCapacity = 0;
    m_bufReadPos = 0;
    m_bufValidLen = 0;
    m_curPos = 0;
    m_reqPos = 0;
    m_reqLen = 0;
    m_reqFlags = 0;
    OnDetach();
    return file;
}

// FUNCTION: KTSL2 0x140426e00
int Ktsl2FileCacher::Term() {
    DspScopedLock lock(&m_lock);
    if (m_thread.IsValid()) {
        m_stopFlag = true;
        lock.Unlock();
        m_wakeEvent.Signal();
        unsigned int exitCode;
        m_thread.Join(&exitCode);
    }
    m_baseOffset = 0;
    m_fileSize = 0;
    m_rangeStart = 0;
    m_rangeEnd = 0;
    m_loopPoint = (uint64_t)-1;
    m_bufCapacity = 0;
    m_bufReadPos = 0;
    m_bufValidLen = 0;
    m_curPos = 0;
    m_reqPos = 0;
    m_reqLen = 0;
    m_reqFlags = 0;
    return 0;
}

// FUNCTION: KTSL2 0x140426f40
uint64_t Ktsl2FileCacher::GetBufferCapacity() {
    DspScopedLock lock(&m_lock);
    return m_bufCapacity;
}

// FUNCTION: KTSL2 0x140426fc0
void* Ktsl2FileCacher::GetBufferPtr(uint32_t* outSize) {
    DspScopedLock lock(&m_lock);
    uint32_t validLen = m_bufValidLen;
    if (validLen == 0) {
        return NULL;
    }
    uint64_t rangeEnd = m_rangeEnd;
    uint64_t rangeStart = m_rangeStart;
    uint64_t rangeLen = rangeEnd - rangeStart;
    uint64_t curPos = m_curPos;
    if (curPos >= rangeLen) {
        return NULL;
    }
    uint32_t cap = m_bufCapacity;
    if (rangeEnd > cap) {
        uint32_t readPos = m_bufReadPos;
        uint32_t avail;
        if (readPos + validLen > cap) {
            avail = cap - readPos;
        } else {
            avail = validLen;
        }
        if (avail == 0) {
            return NULL;
        }
        if (outSize != NULL) {
            *outSize = avail;
        }
        return m_buf + m_bufReadPos;
    }
    uint64_t readPos = m_bufReadPos;
    uint64_t bufStartRel = (uint64_t)readPos - rangeStart;
    if (m_loopPoint != (uint64_t)-1) {
        if (curPos >= bufStartRel) {
            uint64_t off = curPos - bufStartRel;
            uint64_t toEnd = rangeEnd - readPos;
            uint64_t lim = (validLen <= toEnd) ? validLen : toEnd;
            if (lim < off) {
                return NULL;
            }
            uint32_t avail = (uint32_t)(lim - off);
            if (avail == 0) {
                return NULL;
            }
            if (outSize != NULL) {
                *outSize = avail;
            }
            return m_buf + m_curPos + m_rangeStart;
        }
        if (validLen < rangeEnd - readPos) {
            return NULL;
        }
        uint64_t loopRel = m_loopPoint - m_rangeStart;
        if (curPos < loopRel) {
            return NULL;
        }
        uint64_t loopLen = rangeEnd - m_loopPoint;
        if (loopLen + curPos > bufStartRel + validLen) {
            return NULL;
        }
        uint64_t wrapped = (uint32_t)(validLen + readPos) - rangeEnd + loopRel;
        uint32_t avail = (uint32_t)(wrapped - curPos);
        if (avail == 0) {
            return NULL;
        }
        if (outSize != NULL) {
            *outSize = avail;
        }
        return m_buf + m_curPos + m_rangeStart;
    }
    if (curPos < bufStartRel) {
        return NULL;
    }
    uint64_t off = curPos - bufStartRel;
    if (off > validLen) {
        return NULL;
    }
    uint32_t avail = validLen - (uint32_t)off;
    if (avail == 0) {
        return NULL;
    }
    if (outSize != NULL) {
        *outSize = avail;
    }
    return m_buf + m_curPos + m_rangeStart;
}

// FUNCTION: KTSL2 0x1404271f0
uint64_t Ktsl2FileCacher::GetAvailableSize() {
    DspScopedLock lock(&m_lock);
    uint32_t validLen = m_bufValidLen;
    if (validLen == 0) {
        return 0;
    }
    uint64_t rangeEnd = m_rangeEnd;
    uint64_t rangeStart = m_rangeStart;
    uint64_t rangeLen = rangeEnd - rangeStart;
    uint64_t curPos = m_curPos;
    if (curPos > rangeLen) {
        return 0;
    }
    if (rangeEnd > m_bufCapacity) {
        return validLen;
    }
    uint64_t readPos = m_bufReadPos;
    uint64_t bufStartRel = (uint64_t)readPos - rangeStart;
    uint64_t loopPt = m_loopPoint;
    if (loopPt != (uint64_t)-1) {
        uint64_t loopRel = loopPt - rangeStart;
        if (bufStartRel < loopRel) {
            if ((uint32_t)(validLen + readPos) < rangeEnd) {
                if (curPos < bufStartRel) {
                    return 0;
                }
                uint64_t off = curPos - bufStartRel;
                if (off > validLen) {
                    return 0;
                }
                return validLen - off;
            }
            if (curPos < bufStartRel) {
                return 0;
            }
            if (curPos < loopRel) {
                return rangeLen - curPos;
            }
            return rangeEnd - loopPt;
        }
        uint64_t loopLen = rangeEnd - loopPt;
        if (validLen < loopLen) {
            if (curPos >= bufStartRel) {
                uint64_t off = curPos - bufStartRel;
                if (off > validLen) {
                    return 0;
                }
                return validLen - off;
            }
            if (curPos < loopRel || validLen < rangeEnd - readPos) {
                return 0;
            }
            uint64_t wrapEnd = loopRel + ((bufStartRel + (validLen - loopRel)) % loopLen);
            if (curPos > wrapEnd) {
                return 0;
            }
            return wrapEnd - curPos;
        }
        if (curPos < loopRel) {
            return 0;
        }
        return loopLen;
    } else {
        if (curPos < bufStartRel) {
            return 0;
        }
        uint64_t off = curPos - bufStartRel;
        if (off > validLen) {
            return 0;
        }
        return validLen - off;
    }
}

// FUNCTION: KTSL2 0x140427410
int Ktsl2FileCacher::GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoop) {
    DspScopedLock lock(&m_lock);
    if (m_file == NULL) {
        return -39;
    }
    if (outStart != NULL) {
        *outStart = m_rangeStart;
    }
    if (outEnd != NULL) {
        *outEnd = m_rangeEnd;
    }
    if (outLoop != NULL) {
        *outLoop = m_loopPoint;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1404274f0
uint64_t Ktsl2FileCacher::GetSize() {
    DspScopedLock lock(&m_lock);
    return m_fileSize;
}

// FUNCTION: KTSL2 0x140427560
uint64_t Ktsl2FileCacher::GetPos() {
    DspScopedLock lock(&m_lock);
    return m_curPos;
}

// FUNCTION: KTSL2 0x1404275c0
int Ktsl2FileCacher::Init(const Ktsl2FileCacherConfig* cfg) {
    DspScopedLock lock(&m_lock);
    int ret = m_thread.Create(ThreadEntry, this, cfg->flags | 1, cfg->priority, L"Ktsl2FileCacher");
    if (ret != 0) {
        return ret;
    }
    m_stopFlag = false;
    m_baseOffset = 0;
    m_fileSize = 0;
    m_rangeStart = 0;
    m_rangeEnd = 0;
    m_loopPoint = (uint64_t)-1;
    m_bufCapacity = 0;
    m_bufReadPos = 0;
    m_bufValidLen = 0;
    m_curPos = 0;
    m_reqPos = 0;
    m_reqLen = 0;
    m_reqFlags = 0;
    m_status = 0;
    m_doneEvent.Signal();
    m_thread.Resume();
    return 0;
}

// FUNCTION: KTSL2 0x140427710
bool Ktsl2FileCacher::IsCached() {
    DspScopedLock lock(&m_lock);
    if (m_file == NULL) {
        return false;
    }
    uint64_t rangeEnd = m_rangeEnd;
    uint64_t pos;
    if (rangeEnd > m_bufCapacity) {
        if (m_loopPoint != (uint64_t)-1) {
            return false;
        }
        pos = (uint64_t)m_bufValidLen + m_curPos + m_rangeStart;
    } else {
        uint64_t loopPt = m_loopPoint;
        if (loopPt != (uint64_t)-1) {
            uint64_t readPos = m_bufReadPos;
            pos = m_curPos + m_rangeStart;
            if (readPos < loopPt) {
                if (pos < readPos) {
                    return false;
                }
                pos = (uint32_t)(m_bufValidLen + readPos);
            } else {
                if (pos < loopPt) {
                    return false;
                }
                rangeEnd -= loopPt;
                pos = m_bufValidLen;
            }
        } else {
            uint32_t readPos = m_bufReadPos;
            if (m_curPos < (uint64_t)readPos - m_rangeStart) {
                return false;
            }
            if ((uint32_t)(m_bufValidLen + readPos) < rangeEnd) {
                return false;
            }
            return true;
        }
    }
    if (pos >= rangeEnd) {
        return true;
    }
    return false;
}

// FUNCTION: KTSL2 0x140427880
bool Ktsl2FileCacher::IsEof() {
    DspScopedLock lock(&m_lock);
    if (m_file == NULL) {
        return true;
    }
    if (m_loopPoint != (uint64_t)-1) {
        return false;
    }
    return m_curPos >= m_rangeEnd - m_rangeStart;
}

// FUNCTION: KTSL2 0x140427920
int Ktsl2FileCacher::PollRead() {
    DspScopedLock lock(&m_lock);
    if (m_reqLen <= 0) {
        int ret = m_doneEvent.Poll();
        if (ret != 0) {
            return ret;
        }
        return m_status;
    }
    return -2;
}

// FUNCTION: KTSL2 0x140427a40
int Ktsl2FileCacher::Advance(uint64_t delta) {
    DspScopedLock lock(&m_lock);
    if (delta == 0) {
        return 0;
    }
    uint64_t rangeEnd = m_rangeEnd;
    uint64_t rangeStart = m_rangeStart;
    uint64_t rangeLen = rangeEnd - rangeStart;
    uint64_t curPos = m_curPos;
    uint64_t newPos = curPos + delta;
    if (newPos > rangeLen) {
        uint64_t loopPt = m_loopPoint;
        if (loopPt == (uint64_t)-1) {
            return -40;
        }
        uint64_t loopRel = loopPt - rangeStart;
        uint64_t loopLen = rangeEnd - loopPt;
        newPos = loopRel + ((newPos - loopRel) % loopLen);
    } else if (newPos == rangeLen && m_loopPoint != (uint64_t)-1) {
        newPos = m_loopPoint - rangeStart;
    }

    uint32_t cap = m_bufCapacity;
    bool reset = false;
    if (rangeEnd > cap) {
        uint64_t loopPt = m_loopPoint;
        if (loopPt != (uint64_t)-1) {
            if (newPos >= curPos) {
                uint64_t diff = newPos - curPos;
                if (diff <= m_bufValidLen) {
                    m_bufValidLen -= (uint32_t)diff;
                    m_bufReadPos = (uint32_t)((m_bufReadPos + diff) % cap);
                } else {
                    reset = true;
                }
            } else {
                uint64_t validLen = m_bufValidLen;
                uint64_t validEnd = validLen + curPos;
                if (validEnd > rangeLen) {
                    uint64_t loopLen = rangeEnd - loopPt;
                    uint64_t loopRel = loopPt - rangeStart;
                    uint64_t wrappedEnd = loopRel + ((validEnd - loopRel) % loopLen);
                    if (newPos >= loopRel && newPos <= wrappedEnd) {
                        uint64_t diff = newPos - curPos - loopRel + rangeLen;
                        m_bufValidLen = (uint32_t)(validLen - diff);
                        m_bufReadPos = (uint32_t)((m_bufReadPos + diff) % cap);
                    } else {
                        reset = true;
                    }
                } else {
                    reset = true;
                }
            }
        } else if (newPos >= curPos) {
            uint64_t diff = newPos - curPos;
            if (diff <= m_bufValidLen) {
                m_bufValidLen -= (uint32_t)diff;
                m_bufReadPos = (uint32_t)((m_bufReadPos + diff) % cap);
            } else {
                reset = true;
            }
        } else {
            reset = true;
        }
        if (reset) {
            m_bufReadPos = 0;
            m_bufValidLen = 0;
        }
    } else {
        uint64_t loopPt = m_loopPoint;
        if (loopPt != (uint64_t)-1) {
            uint64_t readPos = m_bufReadPos;
            uint64_t bufStartRel = (uint64_t)readPos - rangeStart;
            if (newPos >= bufStartRel) {
                if (newPos - bufStartRel > m_bufValidLen) {
                    reset = true;
                }
            } else if (rangeStart + newPos < loopPt) {
                reset = true;
            } else {
                uint32_t validLen = m_bufValidLen;
                if ((uint32_t)(readPos + validLen) <= rangeEnd) {
                    reset = true;
                } else if (newPos > ((uint64_t)validLen - rangeStart - rangeEnd + readPos + loopPt)) {
                    reset = true;
                }
            }
        } else {
            uint64_t bufStartRel = (uint64_t)m_bufReadPos - rangeStart;
            uint64_t bufEndRel = bufStartRel + m_bufValidLen;
            if (newPos < bufStartRel || newPos > bufEndRel) {
                reset = true;
            }
        }
        if (reset) {
            m_bufReadPos = (uint32_t)(newPos + rangeStart);
            m_bufValidLen = 0;
        }
    }
    if (reset) {
        m_status = 0;
        m_reqLen = 0;
        m_reqFlags = 0;
        m_reqPos = 0;
    }
    m_curPos = newPos;
    return 0;
}

// FUNCTION: KTSL2 0x140427d50
int Ktsl2FileCacher::RequestRead(uint32_t size, uint32_t flags) {
    DspScopedLock lock(&m_lock);
    uint64_t rangeEnd = m_rangeEnd;
    uint64_t rangeStart = m_rangeStart;
    uint64_t rangeLen = rangeEnd - rangeStart;
    uint64_t curPos = m_curPos;
    if (curPos >= rangeLen) {
        return -4;
    }

    uint32_t cap = m_bufCapacity;
    if (rangeEnd > cap) {
        uint32_t validLen = m_bufValidLen;
        if (validLen >= size) {
            goto notify;
        }
        size -= validLen;
        uint64_t loopPt = m_loopPoint;
        uint64_t startPos = curPos + validLen;
        if (loopPt != (uint64_t)-1) {
            uint32_t space = cap - validLen;
            m_reqLen = space;
            if (startPos < rangeLen) {
                m_reqPos = startPos;
                if (space > size) {
                    m_reqLen = size;
                }
            } else {
                uint64_t loopLen = rangeEnd - loopPt;
                uint64_t loopRel = loopPt - rangeStart;
                m_reqPos = loopRel + ((startPos - loopRel) % loopLen);
                if (space > size) {
                    m_reqLen = size;
                }
            }
        } else {
            if (startPos < rangeLen) {
                m_reqPos = startPos;
                uint32_t rem = (uint32_t)(rangeLen - startPos);
                uint32_t space = cap - validLen;
                if (rem > space) {
                    rem = space;
                }
                m_reqLen = rem;
                if (rem > size) {
                    m_reqLen = size;
                }
            }
        }
    } else {
        uint64_t absPos = curPos + rangeStart;
        uint64_t loopPt = m_loopPoint;
        if (loopPt != (uint64_t)-1) {
            uint32_t readPos = m_bufReadPos;
            bool needReset = false;
            if (absPos >= readPos) {
                uint64_t off = absPos - readPos;
                uint64_t validLen = m_bufValidLen;
                if (off > validLen) {
                    m_reqPos = curPos;
                    needReset = true;
                } else {
                    uint64_t avail = validLen - off;
                    if (size <= avail) {
                        goto notify;
                    }
                    size -= (uint32_t)validLen - (uint32_t)off;
                    uint64_t loopLen = rangeEnd - loopPt;
                    uint64_t endAbs = (uint32_t)(readPos + validLen);
                    if (endAbs < rangeEnd) {
                        m_reqPos = endAbs;
                    } else {
                        m_reqPos = loopPt + ((endAbs - loopPt) % loopLen);
                    }
                    m_reqPos -= rangeStart;
                    if (readPos >= loopPt) {
                        m_reqLen = (uint32_t)loopLen - (uint32_t)validLen;
                    } else {
                        m_reqLen = (uint32_t)m_rangeEnd - readPos - (uint32_t)validLen;
                    }
                }
            } else {
                uint64_t loopLen = rangeEnd - loopPt;
                uint32_t validLen = m_bufValidLen;
                uint64_t endAbs = (uint64_t)(readPos + validLen);
                if (endAbs >= rangeEnd) {
                    endAbs = loopPt + ((endAbs - loopPt) % loopLen);
                }
                if (absPos >= loopPt && absPos <= endAbs) {
                    uint64_t avail = endAbs - absPos;
                    if (size <= avail) {
                        goto notify;
                    }
                    size -= (uint32_t)endAbs - (uint32_t)absPos;
                    m_reqPos = endAbs - rangeStart;
                    if (readPos >= loopPt) {
                        m_reqLen = (uint32_t)loopLen - validLen;
                    } else {
                        m_reqLen = (uint32_t)m_rangeEnd - readPos - validLen;
                    }
                } else {
                    m_reqPos = absPos;
                    needReset = true;
                }
            }
            if (needReset) {
                m_bufValidLen = 0;
                m_bufReadPos = (uint32_t)absPos;
                if (absPos >= loopPt) {
                    m_reqLen = (uint32_t)m_rangeEnd - (uint32_t)m_loopPoint;
                } else {
                    m_reqLen = (uint32_t)m_rangeEnd - (uint32_t)absPos;
                }
            }
            if (m_reqLen > size) {
                m_reqLen = size;
            }
        } else {
            uint32_t readPos = m_bufReadPos;
            if (absPos < readPos) {
                m_bufReadPos = (uint32_t)absPos;
                m_bufValidLen = 0;
                m_reqPos = curPos;
                uint32_t rem = (uint32_t)m_rangeEnd - (uint32_t)absPos;
                m_reqLen = rem;
                if (rem > size) {
                    m_reqLen = size;
                }
            } else {
                uint64_t off = absPos - readPos;
                uint64_t validLen = m_bufValidLen;
                if (off > validLen) {
                    m_bufReadPos = (uint32_t)absPos;
                    m_bufValidLen = 0;
                    m_reqPos = curPos;
                    uint32_t rem = (uint32_t)m_rangeEnd - (uint32_t)absPos;
                    m_reqLen = rem;
                    if (rem > size) {
                        m_reqLen = size;
                    }
                } else {
                    uint64_t avail = validLen - off;
                    if (size <= avail) {
                        goto notify;
                    }
                    size -= (uint32_t)validLen - (uint32_t)off;
                    uint64_t reqPos = (uint64_t)(uint32_t)(validLen + readPos) - rangeStart;
                    m_reqPos = reqPos;
                    uint32_t rem = (uint32_t)(rangeLen - reqPos);
                    if (rem > size) {
                        rem = size;
                    }
                    m_reqLen = rem;
                }
            }
        }
    }

    if (m_reqLen > 0) {
        m_status = -2;
        m_reqFlags = flags;
        m_doneEvent.Reset();
        m_wakeEvent.Signal();
    }
    return 0;
notify:
    if (m_cb != NULL) {
        m_cb(0, m_cbCtx);
    }
    return 0;
}

} // namespace ktsl2
