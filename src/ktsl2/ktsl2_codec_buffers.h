#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <xapobase.h>
#include "ktsl2_common.h"
#include "ktsl2_dsp.h"
#include "ktsl2_stream_thread.h"

namespace ktsl2 {

// ----------------------------------------------------------------------------
// Section 1: Channel Mix Matrix Builders (0x1404380e0 .. 0x14043f8ef)
// ----------------------------------------------------------------------------
void BuildChannelMixMatrixUnit(float* out, int32_t srcCh, int32_t dstCh);
void BuildChannelMixMatrixAlt(float* out, int32_t srcCh, int32_t dstCh, float gain);
void BuildChannelMixMatrixWin(float* out, int32_t srcCh, int32_t dstCh, float gain);
void BuildCenterOnlyMixMatrix(float* out, int32_t srcCh, int32_t dstCh, float gain);
void BuildStereoPanMixMatrix(float* out, int32_t srcCh, int32_t dstCh, float gainL, float gainR);

// ----------------------------------------------------------------------------
// Section 2: Interpolation, Attenuation, Panning & DSP Effect Parameter Lerp
// (0x14043f8f0 .. 0x1404454ff)
// ----------------------------------------------------------------------------
float LogLerpFreq(float a, float b, float t, float minVal);
float LerpMilliBel(float a, float b, float t);

struct AttenuationCurvePoint {
    float dist;
    float gain;
};

struct AttenuationCurveTable {
    uint32_t count;
    AttenuationCurvePoint points[1];
};

class DistanceAttenuationBase {
public:
    virtual float CalcVolume(float dist, float rolloff, int32_t mode, float maxDist, float factor) = 0;
    virtual void CalcAirAbsorption(float dist, float rolloff, int32_t mode, float maxDist, float factor, float airScale, float* outLow, float* outHigh) = 0;
};

class CurveAttenuation : public DistanceAttenuationBase {
    const AttenuationCurveTable* m_table; // +0x08

public:
    virtual float CalcVolume(float dist, float rolloff, int32_t mode, float maxDist, float factor);
    virtual void CalcAirAbsorption(float dist, float rolloff, int32_t mode, float maxDist, float factor, float airScale, float* outLow, float* outHigh);
};

class InverseAttenuation : public DistanceAttenuationBase {
    float m_minDist;    // +0x08
    float m_refDist;    // +0x0C
    float m_airRefDist; // +0x10
    float m_fadeStart;  // +0x14
    float m_fadeWidth;  // +0x18

public:
    virtual float CalcVolume(float dist, float rolloff, int32_t mode, float maxDist, float factor);
    virtual void CalcAirAbsorption(float dist, float rolloff, int32_t mode, float maxDist, float factor, float airScale, float* outLow, float* outHigh);
};

void CalcPan2Ch(float* out, float x);
void CalcPan2ChSpread(float* out, float x, float spread);
void CalcPan4Ch(float* out, float x, float y);
void CalcPan4ChSpread(float* out, float x, float y, float spread);
void CalcPan51(float* out, float x, float y, float centerLevel);
void CalcPan51Spread(float* out, float x, float y, float centerLevel, float spread);
void CalcPan71(float* out, float x, float y, float centerLevel);
void CalcPan71Spread(float* out, float x, float y, float centerLevel, float spread);
void CalcPan71From51ZeroSide(float* out, float x, float y, float centerLevel);
void CalcPan71From51ZeroSideSpread(float* out, float x, float y, float centerLevel, float spread);
void CalcPan71From51MoveRear(float* out, float x, float y, float centerLevel);
void CalcPan71From51MoveRearSpread(float* out, float x, float y, float centerLevel, float spread);

// DSP Effect interface & Parameter Lerp classes (0x140443b00 .. 0x1404454ff)
struct DspWireHeader;

struct IDspEffect {
    virtual void vfunc00() = 0;
    virtual void vfunc08() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc18() = 0;
    virtual int32_t GetParam(DspWireHeader* paramBlock) = 0;        // +0x20
    virtual int32_t SetParam(const DspWireHeader* paramBlock) = 0;  // +0x28
};

struct DspParamDataHeader {
    uint8_t pad00[0x14];
    uint32_t dataOffset; // +0x14
    uint32_t dataSize;   // +0x18
};

struct DspParamHolderSub {
    uint8_t pad00[0x38];
    const DspParamDataHeader* header; // +0x38
};

struct DspParamHolderOwner {
    uint8_t pad00[0x48];
    const DspParamHolderSub* sub; // +0x48
};

struct DspParamLerpBase {
    virtual void Interpolate() = 0;
    virtual int32_t GetFromEffect(IDspEffect* effect, void* outParams) = 0;
    virtual int32_t SetToEffect(IDspEffect* effect, const void* inParams) = 0;

    uint8_t pad08[0x10];           // +0x08 .. +0x17
    DspParamHolderOwner* owner;    // +0x18
    uint8_t pad20[0x10];           // +0x20 .. +0x2F
};
static_assert(sizeof(DspParamLerpBase) == 0x30, "DspParamLerpBase size");

struct DspWireHeader {
    uint32_t typeId;
    uint32_t size;
    DspWireHeader* reserved;
};

struct DspEffect8005Params {
    float p0; // +0x00
    float p1; // +0x04
    float p2; // +0x08
    float p3; // +0x0C
    float p4; // +0x10
    float p5; // +0x14
    float p6; // +0x18
    float p7; // +0x1C
};
static_assert(sizeof(DspEffect8005Params) == 0x20, "DspEffect8005Params size");

struct DspEffect8002Params {
    float p0;      // +0x00
    float p1;      // +0x04
    float p2;      // +0x08
    float p3;      // +0x0C
    float p4;      // +0x10
    float p5;      // +0x14
    uint32_t mode; // +0x18
    float extra;   // +0x1C
};
static_assert(sizeof(DspEffect8002Params) == 0x20, "DspEffect8002Params size");

struct DspEffect8003Params {
    float p0; // +0x00
    float p1; // +0x04
};
static_assert(sizeof(DspEffect8003Params) == 0x08, "DspEffect8003Params size");

struct DspEffect4001Band {
    uint32_t type; // +0x00
    float freq;    // +0x04
    float q;       // +0x08
    float gain;    // +0x0C
};

struct DspEffect4001Params {
    DspEffect4001Band band[4];
};
static_assert(sizeof(DspEffect4001Params) == 0x40, "DspEffect4001Params size");

struct DspEffect8001Params {
    int32_t room;           // +0x00
    int32_t roomHF;         // +0x04
    float decayTime;        // +0x08
    float decayHFRatio;     // +0x0C
    int32_t reflections;    // +0x10
    float reflectionsDelay; // +0x14
    int32_t reverb;         // +0x18
    float reverbDelay;      // +0x1C
    float diffusion;        // +0x20
    float density;          // +0x24
    float hfRef;            // +0x28
};
static_assert(sizeof(DspEffect8001Params) == 0x2C, "DspEffect8001Params size");

struct DspEffect8000Slot {
    uint32_t busId;  // +0x00
    float sendLevel; // +0x04
};

struct DspEffect8000Params {
    DspEffect8000Slot slot[8];
};
static_assert(sizeof(DspEffect8000Params) == 0x40, "DspEffect8000Params size");

struct DspParamLerp8005 : public DspParamLerpBase {
    uint32_t pad30;
    uint32_t curStep;              // +0x34
    uint32_t totalSteps;           // +0x38
    DspEffect8005Params start;     // +0x3C
    DspEffect8005Params cur;       // +0x5C

    virtual void Interpolate();
    virtual int32_t GetFromEffect(IDspEffect* effect, void* outParams);
    virtual int32_t SetToEffect(IDspEffect* effect, const void* inParams);
};
static_assert(offsetof(DspParamLerp8005, start) == 0x3C, "DspParamLerp8005 start");
static_assert(offsetof(DspParamLerp8005, cur) == 0x5C, "DspParamLerp8005 cur");

struct DspParamLerp8002 : public DspParamLerpBase {
    uint32_t pad30;
    uint32_t curStep;              // +0x34
    uint32_t totalSteps;           // +0x38
    DspEffect8002Params start;     // +0x3C
    DspEffect8002Params cur;       // +0x5C

    virtual void Interpolate();
    virtual int32_t GetFromEffect(IDspEffect* effect, void* outParams);
    virtual int32_t SetToEffect(IDspEffect* effect, const void* inParams);
};
static_assert(offsetof(DspParamLerp8002, start) == 0x3C, "DspParamLerp8002 start");
static_assert(offsetof(DspParamLerp8002, cur) == 0x5C, "DspParamLerp8002 cur");

struct DspParamLerp8003 : public DspParamLerpBase {
    uint32_t pad30;
    uint32_t curStep;              // +0x34
    uint32_t totalSteps;           // +0x38
    DspEffect8003Params start;     // +0x3C
    DspEffect8003Params cur;       // +0x44

    virtual void Interpolate();
    virtual int32_t GetFromEffect(IDspEffect* effect, void* outParams);
    virtual int32_t SetToEffect(IDspEffect* effect, const void* inParams);
};
static_assert(offsetof(DspParamLerp8003, start) == 0x3C, "DspParamLerp8003 start");
static_assert(offsetof(DspParamLerp8003, cur) == 0x44, "DspParamLerp8003 cur");

struct DspParamLerp4001 : public DspParamLerpBase {
    uint32_t pad30;
    uint32_t curStep;              // +0x34
    uint32_t totalSteps;           // +0x38
    DspEffect4001Params start;     // +0x3C
    DspEffect4001Params cur;       // +0x7C

    virtual void Interpolate();
    virtual int32_t GetFromEffect(IDspEffect* effect, void* outParams);
    virtual int32_t SetToEffect(IDspEffect* effect, const void* inParams);
};
static_assert(offsetof(DspParamLerp4001, start) == 0x3C, "DspParamLerp4001 start");
static_assert(offsetof(DspParamLerp4001, cur) == 0x7C, "DspParamLerp4001 cur");

struct DspParamLerp8001 : public DspParamLerpBase {
    uint32_t pad30;
    uint32_t curStep;              // +0x34
    uint32_t totalSteps;           // +0x38
    DspEffect8001Params start;     // +0x3C
    DspEffect8001Params cur;       // +0x68

    virtual void Interpolate();
    virtual int32_t GetFromEffect(IDspEffect* effect, void* outParams);
    virtual int32_t SetToEffect(IDspEffect* effect, const void* inParams);
};
static_assert(offsetof(DspParamLerp8001, start) == 0x3C, "DspParamLerp8001 start");
static_assert(offsetof(DspParamLerp8001, cur) == 0x68, "DspParamLerp8001 cur");

struct DspParamLerp8000 : public DspParamLerpBase {
    uint32_t pad30;
    uint32_t curStep;              // +0x34
    uint32_t totalSteps;           // +0x38
    DspEffect8000Params start;     // +0x3C
    DspEffect8000Params cur;       // +0x7C

    virtual void Interpolate();
    virtual int32_t GetFromEffect(IDspEffect* effect, void* outParams);
    virtual int32_t SetToEffect(IDspEffect* effect, const void* inParams);
};
static_assert(offsetof(DspParamLerp8000, start) == 0x3C, "DspParamLerp8000 start");
static_assert(offsetof(DspParamLerp8000, cur) == 0x7C, "DspParamLerp8000 cur");

// ----------------------------------------------------------------------------
// Biquad Filter Coefficient Calculators (0x140445640 .. 0x1404469d0)
// ----------------------------------------------------------------------------
bool CalcAllPassFilter(FilterParams* out, float freq, float q);
bool CalcBandPassFilterPeak(FilterParams* out, float freq, float q);
bool CalcBandPassFilterZero(FilterParams* out, float freq, float q);
bool CalcBandPassFilterGain(FilterParams* out, float freq, float gain);
bool CalcHighPassFilter2(FilterParams* out, float freq, float q);
bool CalcHighPassFilter1(FilterParams* out, float freq);
bool CalcHighShelfFilter(FilterParams* out, float freq, float q, float gain);
bool CalcLowPassFilter2(FilterParams* out, float freq, float q);
bool CalcLowPassFilter2Norm(FilterParams* out, float freq, float q);
bool CalcLowPassFilter1(FilterParams* out, float freq);
bool CalcLowShelfFilter(FilterParams* out, float freq, float q, float gain);
bool CalcNotchFilter(FilterParams* out, float freq, float q);
bool CalcPeakingEqFilter(FilterParams* out, float freq, float q, float gain);

// ----------------------------------------------------------------------------
// XAPO 1: MuteXapo (0x140445500 .. 0x14044563f)
// ----------------------------------------------------------------------------
class MuteXapo : public CXAPOBase {
    volatile uint32_t* m_pMuteFlag; // +0x30

public:
    explicit MuteXapo(volatile uint32_t* pMuteFlag);
    virtual ~MuteXapo();
    static void operator delete(void*) {}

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
static_assert(sizeof(MuteXapo) == 0x38, "MuteXapo size");

// ----------------------------------------------------------------------------
// XAPO 2: FourBandEqXapo (0x140446bc0 .. 0x14044718f)
// ----------------------------------------------------------------------------
struct FourBandEqParams {
    FilterParams band[4]; // +0x00 .. +0x5F
};
static_assert(sizeof(FourBandEqParams) == 0x60, "FourBandEqParams size");


class FourBandEqXapo : public CXAPOParametersBase {
    FourBandEqParams m_paramBlocks[3]; // +0x60 .. +0x17F
    WAVEFORMATEX m_wfx;                // +0x180 .. +0x191
    uint8_t m_pad192[14];              // +0x192 .. +0x19F
    FilterState m_filters[4];          // +0x1A0 .. +0x51F
    void (*m_processFn)(FilterState*, float*, uint32_t); // +0x520
    uint8_t m_pad528[8];               // +0x528 .. +0x52F

public:
    FourBandEqXapo();
    virtual ~FourBandEqXapo();
    static void operator delete(void*) {}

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
static_assert(sizeof(FourBandEqXapo) == 0x530, "FourBandEqXapo size");

// ----------------------------------------------------------------------------
// XAPO 3: CopyBufferXapo (0x140447190 .. 0x14044735f)
// ----------------------------------------------------------------------------
class CopyBufferXapo : public CXAPOBase {
    WAVEFORMATEX m_wfx;    // +0x30 .. +0x41
    uint8_t m_pad42[6];    // +0x42 .. +0x47
    void* m_pDstBuf;       // +0x48

public:
    explicit CopyBufferXapo(void* pDstBuf);
    virtual ~CopyBufferXapo() {}
    static void operator delete(void*) {}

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
static_assert(sizeof(CopyBufferXapo) == 0x50, "CopyBufferXapo size");

// External helper in ktsl2_platform_audio (0x14041bb90)
uint32_t GetMaxBlockFrames(uint32_t sampleRate);

// ----------------------------------------------------------------------------
// XAPO 4: DynamicsXapo (0x140447360 .. 0x14044baaf)
// ----------------------------------------------------------------------------
struct DynamicsParams {
    uint32_t modeFlags;     // +0x00
    float invRatio;         // +0x04
    float kneeDb;           // +0x08
    float threshold;        // +0x0C
    float attackSec;        // +0x10
    float releaseSec;       // +0x14
    float reserved18;       // +0x18
    float makeupGain;       // +0x1C
    FilterParams filterA;   // +0x20 .. +0x37
    FilterParams filterB;   // +0x38 .. +0x4F
};
static_assert(sizeof(DynamicsParams) == 0x50, "DynamicsParams size");

struct MonoBiquadHist {
    float x[16]; // +0x00 .. +0x3F
    float y[16]; // +0x40 .. +0x7F
};
static_assert(sizeof(MonoBiquadHist) == 0x80, "MonoBiquadHist size");

class DynamicsXapo : public CXAPOParametersBase {
    DynamicsParams m_paramBlocks[3];    // +0x60 .. +0x14F
    void* m_workBuf;                    // +0x150
    uint32_t m_workBufSize;             // +0x158
    uint32_t m_pad15C;                  // +0x15C
    const float* m_sidechainBuf;        // +0x160
    float* m_outGainPtr;                // +0x168
    float* m_msWorkBuf;                 // +0x170
    WAVEFORMATEX m_wfx;                 // +0x178 .. +0x189
    uint8_t m_pad18A[2];                // +0x18A .. +0x18B
    uint32_t m_maxFrameCount;           // +0x18C
    MonoBiquadHist m_filterHist[5][2];  // +0x190 .. +0x68F
    float m_envGain;                    // +0x690
    float m_curGain;                    // +0x694
    float* m_lookaheadBuf;              // +0x698
    uint32_t m_lookaheadCapacity;       // +0x6A0
    float m_targetGain;                 // +0x6A4
    float m_gainSlope;                  // +0x6A8
    uint32_t m_ringPos;                 // +0x6AC
    bool m_inAttack;                    // +0x6B0
    uint8_t m_pad6B1[3];                // +0x6B1 .. +0x6B3
    uint32_t m_activeMode;              // +0x6B4
    bool m_enableLookahead;             // +0x6B8
    bool m_enableMidSide;               // +0x6B9
    uint8_t m_pad6BA[6];                // +0x6BA .. +0x6BF

    void FilterMidSide2Ch(const FilterParams* fA, const FilterParams* fB, uint32_t frames, float gain);
    void FilterMidSide6Ch(const FilterParams* fA, const FilterParams* fB, uint32_t frames, float gain);
    void FilterMidSide8Ch(const FilterParams* fA, const FilterParams* fB, uint32_t frames, float gain);
    void DecodeMidSide2Ch(float* out, uint32_t frames);
    void DecodeMidSide6Ch(float* out, uint32_t frames);
    void DecodeMidSide8Ch(float* out, uint32_t frames);
    void EncodeMidSide2Ch(const float* in, uint32_t frames);
    void EncodeMidSide6Ch(const float* in, uint32_t frames);
    void EncodeMidSide8Ch(const float* in, uint32_t frames);
    void ProcessLookahead1(uint32_t channels, uint32_t frames, uint32_t sampleRate, const float* sidechain, float* buf, const DynamicsParams* params, BOOL isEnabled);
    void ProcessLookahead2(uint32_t channels, uint32_t frames, uint32_t sampleRate, const float* sidechain, float* buf, const DynamicsParams* params, BOOL isEnabled);

public:
    DynamicsXapo(bool enableLookahead, bool enableMidSide, void* workBuf, uint32_t workBufSize, const float* sidechainBuf, float* outGainPtr);
    virtual ~DynamicsXapo() {}
    static void operator delete(void*) {}

    static uint32_t CalcWorkBufSize(bool enableLookahead, bool enableMidSide, uint32_t channels, uint32_t sampleRate);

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
static_assert(sizeof(DynamicsXapo) == 0x6C0, "DynamicsXapo size");

// ----------------------------------------------------------------------------
// XAPO 5: PeakHoldXapo (0x14044bcc0 .. 0x14044c03f)
// ----------------------------------------------------------------------------
struct PeakHoldParams {
    float threshold; // +0x00
    float holdSec;   // +0x04
};
static_assert(sizeof(PeakHoldParams) == 0x08, "PeakHoldParams size");

class PeakHoldXapo : public CXAPOParametersBase {
    PeakHoldParams m_paramBlocks[3]; // +0x60 .. +0x77
    float* m_outLevel;               // +0x78
    WAVEFORMATEX m_wfx;              // +0x80 .. +0x91
    uint8_t m_pad92[2];              // +0x92 .. +0x93
    uint32_t m_maxFrameCount;        // +0x94
    int32_t m_holdSamples;           // +0x98
    uint32_t m_pad9C;                // +0x9C

public:
    explicit PeakHoldXapo(float* outLevel);
    virtual ~PeakHoldXapo() {}
    static void operator delete(void*) {}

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
static_assert(sizeof(PeakHoldXapo) == 0xA0, "PeakHoldXapo size");

// ----------------------------------------------------------------------------
// XAPO 6: RingCaptureXapo (0x14044c040 .. 0x14044c28f)
// ----------------------------------------------------------------------------
struct RingCaptureBuffer {
    uint8_t* buffer;     // +0x00
    uint32_t maxSlots;   // +0x08
    uint32_t slotBytes;  // +0x0C
    volatile LONG count; // +0x10
    uint16_t writeIdx;   // +0x14
    uint16_t pad16;      // +0x16
};
static_assert(sizeof(RingCaptureBuffer) == 0x18, "RingCaptureBuffer size");

class RingCaptureXapo : public CXAPOBase {
    WAVEFORMATEX m_wfx;          // +0x30 .. +0x41
    uint8_t m_pad42[6];          // +0x42 .. +0x47
    RingCaptureBuffer* m_pRing;  // +0x48
    uint32_t m_seqNum;           // +0x50
    uint32_t m_pad54;            // +0x54

public:
    explicit RingCaptureXapo(RingCaptureBuffer* pRing);
    virtual ~RingCaptureXapo() {}
    static void operator delete(void*) {}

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
static_assert(sizeof(RingCaptureXapo) == 0x58, "RingCaptureXapo size");

// ----------------------------------------------------------------------------
// XAPO 7: CallbackXapo (0x14044c290 .. 0x14044c51f)
// ----------------------------------------------------------------------------
struct CallbackXapoParams {
    uint8_t data[0x40];
};
static_assert(sizeof(CallbackXapoParams) == 0x40, "CallbackXapoParams size");

typedef void (*CallbackXapoFn)(void* ctx, float* buf, uint32_t channels, uint32_t frames, const void* params);

class CallbackXapo : public CXAPOParametersBase {
    CallbackXapoParams m_paramBlocks[3]; // +0x60 .. +0x11F
    CallbackXapoFn m_callback;           // +0x120
    void* m_ctx;                         // +0x128
    WAVEFORMATEX m_wfx;                  // +0x130 .. +0x141
    uint8_t m_pad142[6];                 // +0x142 .. +0x147

public:
    CallbackXapo(CallbackXapoFn callback, void* ctx);
    virtual ~CallbackXapo() {}
    static void operator delete(void*) {}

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
static_assert(sizeof(CallbackXapo) == 0x148, "CallbackXapo size");

} // namespace ktsl2
