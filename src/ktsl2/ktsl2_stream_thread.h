#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <xapobase.h>
#include "ktsl2_dsp.h"

namespace ktsl2 {

// Ktsl2Thread and ThreadWrapper are defined in ktsl2_dsp.h

// External filter routines (in ktsl2_codec_buffers.cpp)
struct FilterParams {
    uint32_t enabled;       // +0x00
    float coeff[5];         // +0x04 .. +0x17
};
static_assert(sizeof(FilterParams) == 0x18, "FilterParams size");

struct __declspec(align(16)) FilterState {
    uint8_t history[0xC0];  // +0x00 .. +0xBF
    FilterParams params;    // +0xC0 .. +0xD7 (+0xD8 .. +0xDF alignment padding)

    FilterState(); // 0x14044d490
    // FUNCTION: KTSL2 0x140446c90
    ~FilterState() {}
};
static_assert(sizeof(FilterState) == 0xE0, "FilterState size");

void FilterProcessCh1(FilterState* state, float* buf, uint32_t frames);
void FilterProcessCh2(FilterState* state, float* buf, uint32_t frames);
void FilterProcessCh4(FilterState* state, float* buf, uint32_t frames);
void FilterProcessCh6(FilterState* state, float* buf, uint32_t frames);
void FilterProcessCh8(FilterState* state, float* buf, uint32_t frames);
void FilterProcessCh12(FilterState* state, float* buf, uint32_t frames);
void FilterProcessChN(FilterState* state, uint32_t channels, float* buf, uint32_t frames);

class FilterXapo : public CXAPOParametersBase {
    FilterParams m_paramBlocks[3]; // +0x60 .. +0xA7
    WAVEFORMATEX m_wfx;            // +0xA8 .. +0xB9
    uint8_t m_padBA[6];            // +0xBA .. +0xBF
    FilterState m_state;           // +0xC0 .. +0x19F
    void (*m_processFn)(FilterState*, float*, uint32_t); // +0x1A0
    uint8_t m_pad1A8[8];           // +0x1A8 .. +0x1AF

public:
    FilterXapo();
    virtual ~FilterXapo() {}

    STDMETHOD_(ULONG, Release)();
    STDMETHOD(LockForProcess)(
        UINT32 InputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
        UINT32 OutputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters);
    STDMETHOD_(void, Process)(
        UINT32 InputProcessParameterCount,
        const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
        UINT32 OutputProcessParameterCount,
        XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
        BOOL IsEnabled);
};
static_assert(sizeof(FilterXapo) == 0x1B0, "FilterXapo size");

struct EnvelopePointIn {
    float durationSec;      // +0x00
    float gain;             // +0x04
};

struct EnvelopeParam {
    uint32_t mode;                  // +0x00 (0=fade-in, 1=fade-out)
    uint32_t count;                 // +0x04
    const EnvelopePointIn* points;  // +0x08
};
static_assert(sizeof(EnvelopeParam) == 0x10, "EnvelopeParam size");

struct EnvelopeNode {
    uint32_t sampleTime;    // +0x00
    float gain;             // +0x04
};

class EnvelopeXapo : public CXAPOParametersBase {
    EnvelopeParam m_paramBlocks[3];             // +0x60 .. +0x8F
    float* m_outGainPtr;                        // +0x90
    void (*m_stateCb)(void*, uint32_t);         // +0x98
    void* m_stateCbCtx;                         // +0xA0
    uint32_t m_state;                           // +0xA8
    WAVEFORMATEX m_wfx;                         // +0xAC .. +0xBD
    uint8_t m_padBE[2];                         // +0xBE .. +0xBF
    EnvelopeNode m_nodes[17];                   // +0xC0 .. +0x147
    uint32_t m_nodeCount;                       // +0x148
    uint32_t m_curNode;                         // +0x14C
    uint32_t m_curSample;                       // +0x150
    float m_curGain;                            // +0x154

    float CalcCurrentGain() const;
    bool UpdateEnvelope(const EnvelopeParam* param);

public:
    EnvelopeXapo(float* outGainPtr, void (*stateCb)(void*, uint32_t), void* stateCbCtx);
    virtual ~EnvelopeXapo() {}

    STDMETHOD_(ULONG, Release)();
    STDMETHOD(LockForProcess)(
        UINT32 InputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
        UINT32 OutputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters);
    STDMETHOD_(void, Process)(
        UINT32 InputProcessParameterCount,
        const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
        UINT32 OutputProcessParameterCount,
        XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
        BOOL IsEnabled);
};
static_assert(sizeof(EnvelopeXapo) == 0x158, "EnvelopeXapo size");

struct MeterParams {
    float peak[8];          // +0x00 .. +0x1F
    float rms[8];           // +0x20 .. +0x3F
    uint32_t channels;      // +0x40
};
static_assert(sizeof(MeterParams) == 0x44, "MeterParams size");

class MeterXapo : public CXAPOParametersBase {
    MeterParams m_paramBlocks[3];   // +0x60 .. +0x12B
    uint8_t m_pad12C[4];            // +0x12C .. +0x12F
    __m128 m_peak[2];               // +0x130 .. +0x14F
    __m128 m_rmsHistory[30][2];     // +0x150 .. +0x50F
    WAVEFORMATEX m_wfx;             // +0x510 .. +0x521
    uint8_t m_pad522[2];            // +0x522 .. +0x523
    uint32_t m_historyIdx;          // +0x524
    uint32_t m_resetPeak;           // +0x528
    uint32_t m_pad52C;              // +0x52C

public:
    MeterXapo();
    virtual ~MeterXapo() {}

    STDMETHOD_(ULONG, Release)();
    STDMETHOD_(void, GetParameters)(void* pParameters, UINT32 ParameterByteSize);
    STDMETHOD(LockForProcess)(
        UINT32 InputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
        UINT32 OutputLockedParameterCount,
        const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters);
    STDMETHOD_(void, Process)(
        UINT32 InputProcessParameterCount,
        const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
        UINT32 OutputProcessParameterCount,
        XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
        BOOL IsEnabled);
};
static_assert(sizeof(MeterXapo) == 0x530, "MeterXapo size");

int CreateFileCacher(const Ktsl2FileCacherConfig* cfg, void* objMem, uint32_t objMemSize, void* cacheBuf, uint32_t cacheBufSize, Ktsl2FileCacher** outCacher);
int DestroyMemCacher(Ktsl2MemCacher* cacher, void** outMem);
int DestroyFileCacher(Ktsl2FileCacher* cacher, void** outMem);

} // namespace ktsl2
