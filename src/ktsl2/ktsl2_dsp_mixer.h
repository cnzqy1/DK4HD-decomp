#pragma once

#include "ktsl2_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <string.h>
#include <new>

namespace ktsl2 {

// External helpers in other KTSL2 TUs
struct Mat4x4;
extern const Mat4x4* GetDefaultEmitterMatrix() throw();    // 0x140345ae0 (ktsl2_engine_core)
extern const Mat4x4* GetDefaultListenerMatrix() throw();   // 0x140345ba0 (ktsl2_engine_core)
extern void CalcPan2ChSpread(float* out, float x, float spread);                                      // 0x1404400a0 (ktsl2_codec_buffers)
extern void CalcPan51Spread(float* out, float x, float y, float centerLevel, float spread);           // 0x140440e40 (ktsl2_codec_buffers)
extern void CalcPan71Spread(float* out, float x, float y, float centerLevel, float spread);           // 0x1404426c0 (ktsl2_codec_buffers)
extern void CalcPan71From51ZeroSideSpread(float* out, float x, float y, float centerLevel, float spread); // 0x140443940 (ktsl2_codec_buffers)
static inline const DirectX::XMMATRIX* Matrix_GetIdentity() throw() {
    return reinterpret_cast<const DirectX::XMMATRIX*>(GetDefaultEmitterMatrix());
}
static inline const DirectX::XMMATRIX* Matrix_GetIdentityTls() throw() {
    return reinterpret_cast<const DirectX::XMMATRIX*>(GetDefaultListenerMatrix());
}

// Vector constants used by Koei-written KTSL2 code. In the original these are named 16-byte .rdata
// objects distinct from DirectX::g_XMZero / g_XMIdentityR3 (which sit at 0x1405247xx and are only
// referenced from inside DirectXMath inlines): every explicit zero / (0,0,0,1) copy in this TU loads
// 0x1405c4730 / 0x1405c47b0 (also referenced by ktsl2_engine_core and ktsl2_dsp_effects). They must
// stay memory objects: a literal (XMVectorZero, _mm_setr_ps) changes the code (xorps, load hoisting).
extern const __declspec(selectany) DirectX::XMVECTORF32 g_VecZero = { 0.0f, 0.0f, 0.0f, 0.0f };      // 0x1405c4730
extern const __declspec(selectany) DirectX::XMVECTORF32 g_VecIdentityR3 = { 0.0f, 0.0f, 0.0f, 1.0f }; // 0x1405c47b0
static inline void CalcPan20(float* out2, float az, float spread) {
    CalcPan2ChSpread(out2, az, spread);
}
static inline void CalcPan51(float* out6, float az, float el, float spread, float lfe) {
    CalcPan51Spread(out6, az, el, spread, lfe);
}
static inline void CalcPan71(float* out8, float az, float el, float spread, float lfe) {
    CalcPan71From51ZeroSideSpread(out8, az, el, spread, lfe);
}
__declspec(noinline) void CalcAzimuthElevationFromDir(const DirectX::XMVECTOR* relDir,
                                                      float dist, float param,
                                                      float* outAz, float* outEl);        // 0x1403e2740

// ============================================================================
// Matrix & SIMD Math Helpers (0x1403fed20..0x1403ff660, 0x140402210)
// ============================================================================

DirectX::XMMATRIX* Matrix_Invert(DirectX::XMMATRIX* out, const DirectX::XMMATRIX* in); // 0x1403fed20
DirectX::XMMATRIX* Matrix_ComposeR(DirectX::XMMATRIX* out, const DirectX::XMVECTOR* rot); // 0x1403ff0e0
DirectX::XMMATRIX* Matrix_ComposeRS(DirectX::XMMATRIX* out, const DirectX::XMVECTOR* rot, const DirectX::XMVECTOR* scale); // 0x1403ff290
DirectX::XMMATRIX* Matrix_ComposeTR(DirectX::XMMATRIX* out, const DirectX::XMVECTOR* pos, const DirectX::XMVECTOR* rot); // 0x1403ff490
DirectX::XMMATRIX* Matrix_ComposeTRS(DirectX::XMMATRIX* out, const DirectX::XMVECTOR* pos, const DirectX::XMVECTOR* rot, const DirectX::XMVECTOR* scale); // 0x1403ff660
__declspec(noinline) void VecSinCos(DirectX::XMVECTOR* outSin, DirectX::XMVECTOR* outCos, DirectX::FXMVECTOR v); // 0x140402210

// ============================================================================
// M1: Spatial Emitter Support Structs
// ============================================================================

struct __declspec(align(16)) EmitterTransform {
    DirectX::XMVECTOR m_pos;            // +0x00
    DirectX::XMVECTOR m_rot;            // +0x10
    DirectX::XMVECTOR m_scale;          // +0x20
    DirectX::XMVECTOR m_extra30;        // +0x30
    float m_extra40;                    // +0x40
    uint8_t pad44[12];                  // +0x44..+0x4f
    bool m_dirty;                       // +0x50
    bool m_isIdentity;                  // +0x51
    uint8_t pad52[2];                   // +0x52..+0x53
    uint32_t m_hasPos;                  // +0x54 (0=zero, 1=nonzero, 2=unknown)
    uint32_t m_hasRot;                  // +0x58
    uint32_t m_hasScale;                // +0x5c
    DirectX::XMMATRIX m_mat;            // +0x60..+0x9f
    DirectX::XMMATRIX m_invMat;         // +0xa0..+0xdf
};
static_assert(sizeof(EmitterTransform) == 0xe0, "EmitterTransform size");

struct __declspec(align(16)) SinglePointCache {
    DirectX::XMVECTOR m_vec0;           // +0x00
    DirectX::XMVECTOR m_vec1;           // +0x10
    float m_dist;                       // +0x20
    float m_az;                         // +0x24
    float m_el;                         // +0x28
    uint32_t pad2c;                     // +0x2c

    SinglePointCache() {
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_vec0), _mm_castps_si128(g_VecIdentityR3));
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_vec1), _mm_castps_si128(g_VecIdentityR3));
        m_dist = 0.0f;
        m_az = 0.0f;
        m_el = 0.0f;
    }

    void UpdateRamp(struct ChannelRampState* ramp, uint32_t listenerIdx,
                    const void* listenerPos, const void* obstCtx,
                    uint32_t deltaSamples, uint32_t rampSamples); // 0x1403e1e80
    __declspec(noinline) void UpdatePan(const DirectX::XMMATRIX* listenerInvMat, float param); // 0x1403e3540
    __declspec(noinline) void UpdatePanWithOffset(const DirectX::XMVECTOR* offsetPos,
                                                  const DirectX::XMMATRIX* listenerInvMat,
                                                  float param);                                // 0x1403e35f0
};
static_assert(sizeof(SinglePointCache) == 0x30, "SinglePointCache size");

struct MultiPointCache {
    uint32_t m_pointCount;              // +0x00
    float m_minDist;                    // +0x04
    float m_scale08;                    // +0x08
    uint32_t pad0c;                     // +0x0c
    DirectX::XMVECTOR* m_worldPos;      // +0x10
    DirectX::XMVECTOR* m_relPos;        // +0x18
    DirectX::XMVECTOR m_vec20;          // +0x20
    float* m_dists;                     // +0x30
    float* m_vals38;                    // +0x38
    float* m_vals40;                    // +0x40
    uint32_t m_activeCount;             // +0x48
    uint32_t m_dirtyCount;              // +0x4c
    bool m_flag50;                      // +0x50
    uint8_t pad51[7];                   // +0x51..+0x57
    uint8_t* m_activeMask;              // +0x58
    uint8_t* m_dirtyMask;               // +0x60
    uint64_t pad68;                     // +0x68

    MultiPointCache(uint32_t pointCount, void* workBuf); // 0x1403dbaa0

    uint32_t CollectAndSortActive(uint32_t* outIndices, uint32_t maxCount); // 0x1403fccd0
    bool MarkActive(uint32_t idx);                                          // 0x1403fcf00
    void MarkDirtyAndReset(uint32_t idx);                                   // 0x1403fcf50
    bool IsActive(uint32_t idx) const;                                      // 0x1403fcfd0
    int32_t FindPivot(uint32_t* indices, int32_t lo, int32_t hi);           // 0x1403ff880
    void ResetDirty();                                                      // 0x1403ffb90
    __declspec(noinline) void ResetAll();                                   // 0x1403e7210
    float SetPointDistance(uint32_t ptIdx, const DirectX::XMVECTOR* worldPos,
                           const DirectX::XMVECTOR* listenerPos); // 0x1403df0d0
    void QuickSort(uint32_t* indices, int32_t lo, int32_t hi);              // 0x1403ffc70
    const DirectX::XMVECTOR* ComputeAverageDirSubset(const uint32_t* indices, uint32_t count); // 0x1403e9450
    const DirectX::XMVECTOR* ComputeAverageDir();                                              // 0x1403e9630
    void UpdateRamp(struct ChannelRampState* ramp, uint32_t listenerIdx,
                    const void* listenerPos, const void* obstCtx,
                    uint32_t deltaSamples, uint32_t rampSamples);                              // 0x1403e1950
    void UpdateRampSubset(struct ChannelRampState* ramp, uint32_t listenerIdx,
                          const void* listenerPos, const void* obstCtx,
                          uint32_t deltaSamples, uint32_t rampSamples,
                          const uint32_t* indices, uint32_t count);                            // 0x1403e1af0
    __declspec(noinline) void UpdatePanAll(const DirectX::XMMATRIX* listenerInvMat,
                                           float param);                                       // 0x1403e44b0
    __declspec(noinline) void UpdatePanSubset(const uint32_t* indices, uint32_t count,
                                              const DirectX::XMMATRIX* listenerInvMat,
                                              float param);                                    // 0x1403e2270
    __declspec(noinline) bool UpdatePointPanWithOffset(uint32_t ptIdx,
                                                       const DirectX::XMVECTOR* worldPos,
                                                       const DirectX::XMVECTOR* offsetPos,
                                                       const DirectX::XMMATRIX* listenerInvMat,
                                                       float param);                           // 0x1403e49f0

    static uint32_t CalcBufferSize(uint32_t pointCount);                    // 0x1403ff960
};
static_assert(sizeof(MultiPointCache) == 0x70, "MultiPointCache size");

struct ChannelRampState {
    uint32_t m_listenerCount;           // +0x00
    uint32_t m_channelCount;            // +0x04
    float* m_curGain;                   // +0x08
    float* m_curCutoff;                 // +0x10
    float* m_targetGain;                // +0x18
    float* m_targetCutoff;              // +0x20
    uint32_t m_activeMask;              // +0x28
    uint32_t m_initMask;                // +0x2c
    uint32_t m_gainRampMask;            // +0x30
    uint32_t m_cutoffRampMask;          // +0x34
    bool m_dirty;                       // +0x38
    uint8_t pad39[7];                   // +0x39..+0x3f

    __declspec(noinline) void SnapListener(uint32_t listenerIdx);                       // 0x1403ffab0
    void Update(uint32_t deltaSamples, uint32_t rampSamples);      // 0x1404000e0
};
static_assert(sizeof(ChannelRampState) == 0x40, "ChannelRampState size");

struct EmitterListenerInfo {
    uint32_t m_count;                   // +0x00
    uint32_t pad04;                     // +0x04
    float* m_arr08;                     // +0x08
    float* m_arr10;                     // +0x10
    uint32_t m_bitmask18;               // +0x18

    __declspec(noinline) void Update(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* listenerVel,
                                     const DirectX::XMVECTOR* emitterPos,
                                     const DirectX::XMVECTOR* emitterVel);              // 0x1403e1000
    __declspec(noinline) float CalcAttenuation(uint32_t idx, float dist, float maxDist);// 0x1403e9130
};

// M3 helper called by UpdateRamp (0x14040dc00)
void ObstructionEvaluate(const void* obstCtx, const DirectX::XMVECTOR* point,
                         const void* listenerPos, float* outGain, float* outCutoff);

// Size-calc helpers for the 8 emitter types (0x1403ff920..0x1403ffa60)
uint32_t CalcEmitterBoxWorkSize(uint32_t maxListeners);                                         // 0x1403ff920
uint32_t CalcEmitterPolyLineWorkSize(uint32_t maxListeners, uint32_t segCount);                 // 0x1403ff930
uint32_t CalcEmitterPointCloudWorkSize(uint32_t maxListeners, uint32_t ptCount, uint32_t sort); // 0x1403ff980
uint32_t CalcEmitterPointWorkSize(uint32_t maxListeners);                                       // 0x1403ff9c0
uint32_t CalcEmitterPolygonWorkSize(uint32_t maxListeners, uint32_t unused, uint32_t segCount); // 0x1403ff9d0
uint32_t CalcEmitterSphereWorkSize(uint32_t maxListeners);                                      // 0x1403ffa00
uint32_t CalcEmitterGrid2DWorkSize(uint32_t maxListeners, uint32_t cellCount, uint32_t sort);   // 0x1403ffa10
uint32_t CalcEmitterVoxelGridWorkSize(uint32_t maxListeners, uint32_t cellCount, uint32_t sort);// 0x1403ffa60

// ============================================================================
// M1: SpatialEmitterBase & 8 Shape Subclasses (vtable 0x1405cca40..0x1405cd440)
// ============================================================================

class EmitterBaseRoot {
public:
    uint64_t m_a08;                     // +0x08
    uint64_t m_a10;                     // +0x10
    uint64_t m_a18;                     // +0x18
    uint32_t m_a20;                     // +0x20
    uint32_t pad24;                     // +0x24

    virtual ~EmitterBaseRoot() {}
};
static_assert(sizeof(EmitterBaseRoot) == 0x28, "EmitterBaseRoot size");

class EmitterBaseA : public EmitterBaseRoot {
public:
    uint32_t m_id;                      // +0x28
    uint32_t pad2c;                     // +0x2c

    virtual ~EmitterBaseA() {}
};
static_assert(sizeof(EmitterBaseA) == 0x30, "EmitterBaseA size");

class EmitterBaseB {
public:
    uint64_t m_b08;                     // +0x08 (object +0x38)
    uint64_t m_b10;                     // +0x10 (object +0x40)

    virtual ~EmitterBaseB() {}
};
static_assert(sizeof(EmitterBaseB) == 0x18, "EmitterBaseB size");

class __declspec(align(16)) SpatialEmitterBase : public EmitterBaseA, public EmitterBaseB {
public:
    uint32_t m_shapeType;               // +0x48
    uint32_t m_maxListeners;            // +0x4c
    uint32_t m_flags50;                 // +0x50
    uint32_t m_dirtyFlags;              // +0x54
    uint8_t pad58[8];                   // +0x58..+0x5f
    DirectX::XMVECTOR m_baseVec60;      // +0x60
    DirectX::XMVECTOR m_baseVec70;      // +0x70
    DirectX::XMVECTOR m_baseVec80;      // +0x80
    DirectX::XMVECTOR m_baseVec90;      // +0x90
    float m_baseFloatA0;                // +0xa0
    uint8_t padA4[12];                  // +0xa4..+0xaf
    uint32_t m_activeListenerMask;      // +0xb0
    uint32_t m_cachedListenerMask;      // +0xb4
    float m_cachedParam;                // +0xb8
    float m_minDist;                    // +0xbc
    float* m_distCache;                 // +0xc0
    EmitterListenerInfo* m_listenerInfo;// +0xc8
    ChannelRampState* m_rampState;      // +0xd0
    bool m_enabled;                     // +0xd8
    uint8_t padD9[7];                   // +0xd9..+0xdf

    // Base ctor defined in ktsl2_dsp_filters (0x1403db5a0)
    SpatialEmitterBase(uint32_t id, uint32_t shapeType, uint32_t maxListeners,
                       EmitterListenerInfo* listenerInfo, ChannelRampState* rampState, float* distCache);
    float GetDistCache(uint32_t idx); // 0x1403e93f0
    void ResetDistCache();            // 0x1403e7360
    int32_t CalcMonoMixScaled(uint32_t idx, const void* panCfg, float* outMono,
                              float unused5, float gain); // 0x1403f8780

    virtual ~SpatialEmitterBase() {}                                                  // [0]  +0x00
    virtual void CommitDirtyParams() = 0;                                             // [1]  +0x08
    virtual bool SyncCommittedParams(uint32_t invalidateMask) = 0;                    // [2]  +0x10
    virtual int32_t GetBoundingSphere(float* outCenter3, float* outRadius) = 0;       // [3]  +0x18
    virtual const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx) = 0;         // [4]  +0x20
    virtual bool IsListenerActive(uint32_t idx);                                      // [5]  +0x28 (0x1403fcfc0)
    virtual bool IsListenerCached(uint32_t idx, float param);                         // [6]  +0x30 (0x1403fd060)
    virtual float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos) = 0; // [7] +0x38
    virtual float GetListenerMinDist(uint32_t idx) = 0;                               // [8]  +0x40
    virtual void CopyListenerDistances() = 0;                                         // [9]  +0x48
    virtual int32_t GetSpreadRadius(float* out) = 0;                                  // [10] +0x50
    virtual void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMMATRIX* listenerInvMat,
                                   float param) = 0;                                  // [11] +0x58
    virtual void UpdateListenerPanWithOffset(uint32_t idx,
                                             const DirectX::XMVECTOR* listenerPos,
                                             const DirectX::XMVECTOR* closestListenerPos,
                                             const DirectX::XMVECTOR* offsetPos,
                                             const DirectX::XMMATRIX* listenerInvMat,
                                             float param) = 0;                        // [12] +0x60
    virtual int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono,
                                float unused5, bool useRamp) = 0;                     // [13] +0x68
    virtual int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2,
                                        float spread, float gain, bool flatEl) = 0;   // [14] +0x70
    virtual int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2,
                                  float spread, bool useRamp, bool flatEl) = 0;       // [15] +0x78
    virtual int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread,
                                    float* out6, float lfe, float gain,
                                    bool flatEl) = 0;                                 // [16] +0x80
    virtual int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread,
                              float* out6, float lfe, bool useRamp, bool flatEl) = 0; // [17] +0x88
    virtual int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread,
                                    float* out8, float lfe, float gain, bool use71,
                                    bool flatEl) = 0;                                 // [18] +0x90
    virtual int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread,
                              float* out8, float lfe, bool useRamp, bool use71,
                              bool flatEl) = 0;                                       // [19] +0x98
    virtual bool IsListenerInfoBitSet(uint32_t idx);                                  // [20] +0xa0 (0x1403fd010)
    virtual float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                           const DirectX::XMVECTOR* listenerVel,
                                           float dist, float maxDist) = 0;            // [21] +0xa8
    virtual float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) = 0; // [22] +0xb0
    virtual bool IsRampActiveBitSet(uint32_t idx);                                    // [23] +0xb8 (0x1403fd040)
    virtual void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                                   uint32_t deltaSamples, uint32_t rampSamples) = 0;  // [24] +0xc0
    virtual int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff,
                                         bool useCurrent) = 0;                        // [25] +0xc8
    virtual void UpdateRamps(uint32_t deltaSamples, uint32_t rampSamples);            // [26] +0xd0 (0x140400550)
    virtual float GetTransformExtra40() = 0;                                          // [27] +0xd8
    virtual void Enable();                                                            // [28] +0xe0 (0x1403fed10)
    virtual void Disable();                                                           // [29] +0xe8 (0x1404000d0)
    virtual bool IsEnabled();                                                         // [30] +0xf0 (0x1403fd030)

    static void operator delete(void*) {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(SpatialEmitterBase) == 0xe0, "SpatialEmitterBase size");

// Type 1: Point Emitter (size 0x130, vtable 0x1405ccb80)
class __declspec(align(16)) EmitterPoint : public SpatialEmitterBase {
public:
    DirectX::XMVECTOR m_ptE0;           // +0xe0
    DirectX::XMVECTOR m_ptF0;           // +0xf0
    DirectX::XMVECTOR m_pt100;          // +0x100
    DirectX::XMVECTOR m_pt110;          // +0x110
    float m_pt120;                      // +0x120
    float m_pt124;                      // +0x124
    SinglePointCache* m_caches;         // +0x128

    EmitterPoint(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                 ChannelRampState* rampState, void* workBuf);                                 // 0x1403dc040
    void CommitDirtyParams();                                                                 // 0x1403e7790
    bool SyncCommittedParams(uint32_t invalidateMask);                                        // 0x1403de1b0
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);                           // 0x1403e83f0
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);                             // 0x1403e9870
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);         // 0x1403df3c0
    float GetListenerMinDist(uint32_t idx);                                                   // 0x1403e8f90
    void CopyListenerDistances();                                                             // 0x1403ffef0
    int32_t GetSpreadRadius(float* out);                                                      // 0x1403e9080
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);             // 0x1403e28b0
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);   // 0x1403e5020
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp); // 0x1403f8ff0
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl); // 0x1403fb060
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl); // 0x1403faf40
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl); // 0x1403edce0
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl); // 0x1403edb80
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl); // 0x1403f41f0
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl); // 0x1403f4080
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);                                // 0x1403e1410
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);                   // 0x1403e9230
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);                      // 0x1403e1dc0
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent); // 0x1403ea8a0
    float GetTransformExtra40();                                                              // 0x1403e93a0
};
static_assert(sizeof(EmitterPoint) == 0x130, "EmitterPoint size");

// Type 2: Sphere Emitter (size 0x230, vtable 0x1405cccc0)
class __declspec(align(16)) EmitterSphere : public SpatialEmitterBase {
public:
    float m_radius;                     // +0xe0
    uint8_t padE4[12];                  // +0xe4..+0xef
    DirectX::XMVECTOR m_prevPos;        // +0xf0
    DirectX::XMVECTOR m_prevRot;        // +0x100
    DirectX::XMVECTOR m_prevScale;      // +0x110
    DirectX::XMVECTOR m_prevExtra;      // +0x120
    float m_prevFloat;                  // +0x130
    uint8_t pad134[12];                 // +0x134..+0x13f
    EmitterTransform m_transform;       // +0x140..+0x21f
    SinglePointCache* m_caches;         // +0x220
    float m_radiusDivPi;                // +0x228
    uint32_t pad22c;                    // +0x22c

    EmitterSphere(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                  ChannelRampState* rampState, void* workBuf, float radius);                  // 0x1403dc620
    void CommitDirtyParams();                                                                 // 0x1403e79b0
    bool SyncCommittedParams(uint32_t invalidateMask);                                        // 0x1403de530
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);                           // 0x1403e88b0
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);                             // 0x1403e98b0
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);         // 0x1403e0260
    float GetListenerMinDist(uint32_t idx);                                                   // 0x1403e8fd0
    void CopyListenerDistances();                                                             // 0x1403fffb0
    int32_t GetSpreadRadius(float* out);                                                      // 0x1403e90b0
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);             // 0x1403e36f0
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);   // 0x1403e5d00
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp); // 0x1403f93d0
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl); // 0x1403fb960
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl); // 0x1403fb840
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl); // 0x1403eec50
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl); // 0x1403eeaf0
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl); // 0x1403f54b0
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl); // 0x1403f5340
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);                                // 0x1403e15a0
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);                   // 0x1403e92b0
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);                      // 0x1403e1f70
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent); // 0x1403eac40
    float GetTransformExtra40();                                                              // 0x1403e93c0
    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1403fe0d0
    DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1404015c0
    __declspec(noinline) DirectX::XMVECTOR* CalcClosestPoint(DirectX::XMVECTOR* outWorld,
                                                             const DirectX::XMVECTOR* listenerPos); // 0x1403e9ca0
};
static_assert(sizeof(EmitterSphere) == 0x230, "EmitterSphere size");

// Type 3: Box Emitter (size 0x230, vtable 0x1405cce00)
class __declspec(align(16)) EmitterBox : public SpatialEmitterBase {
public:
    DirectX::XMVECTOR m_halfExtents;    // +0xe0
    DirectX::XMVECTOR m_prevPos;        // +0xf0
    DirectX::XMVECTOR m_prevRot;        // +0x100
    DirectX::XMVECTOR m_prevScale;      // +0x110
    DirectX::XMVECTOR m_prevExtra;      // +0x120
    float m_prevFloat;                  // +0x130
    uint8_t pad134[12];                 // +0x134..+0x13f
    EmitterTransform m_transform;       // +0x140..+0x21f
    SinglePointCache* m_caches;         // +0x220
    float m_diagDivPi;                  // +0x228
    uint32_t pad22c;                    // +0x22c

    void CommitDirtyParams();                                                                 // 0x1403e73a0
    bool SyncCommittedParams(uint32_t invalidateMask);                                        // 0x1403dda60
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);                           // 0x1403e7da0
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);                             // 0x1403e9410
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);         // 0x1403deca0
    float GetListenerMinDist(uint32_t idx);                                                   // 0x1403e8f30
    void CopyListenerDistances();                                                             // 0x1403ffdd0
    int32_t GetSpreadRadius(float* out);                                                      // 0x1403e9030
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);             // 0x1403e2190
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);   // 0x1403e46a0
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp); // 0x1403f8720
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl); // 0x1403f9e50
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl); // 0x1403f9d30
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl); // 0x1403eb9b0
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl); // 0x1403eb850
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl); // 0x1403f16e0
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl); // 0x1403f1570
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);                                // 0x1403e1150
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);                   // 0x1403e90f0
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);                      // 0x1403e1890
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent); // 0x1403e9f50
    float GetTransformExtra40();                                                              // 0x1403e9370
    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1403fd090
    DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x140400570
    __declspec(noinline) DirectX::XMVECTOR* CalcClosestPoint(DirectX::XMVECTOR* outWorld,
                                                             const DirectX::XMVECTOR* listenerPos); // 0x1403e9970
};
static_assert(sizeof(EmitterBox) == 0x230, "EmitterBox size");

// Type 4: PolyLine Emitter (size 0x280, vtable 0x1405ccf40)
class __declspec(align(16)) EmitterPolyLine : public SpatialEmitterBase {
public:
    uint32_t m_vertexCount;             // +0xe0
    uint32_t padE4;                     // +0xe4
    const DirectX::XMVECTOR* m_vertices;// +0xe8
    uint32_t m_segmentCount;            // +0xf0
    uint32_t padF4;                     // +0xf4
    const void* m_segments;             // +0xf8
    const float* m_extra100;            // +0x100
    uint64_t pad108;                    // +0x108
    DirectX::XMVECTOR m_prevPos;        // +0x110
    DirectX::XMVECTOR m_prevRot;        // +0x120
    DirectX::XMVECTOR m_prevScale;      // +0x130
    DirectX::XMVECTOR m_prevExtra;      // +0x140
    float m_prevFloat;                  // +0x150
    uint8_t pad154[12];                 // +0x154..+0x15f
    EmitterTransform m_transform;       // +0x160..+0x23f
    MultiPointCache* m_caches;          // +0x240
    uint64_t pad248;                    // +0x248
    DirectX::XMVECTOR m_boundsMin;      // +0x250
    DirectX::XMVECTOR m_boundsSize;     // +0x260
    float m_diagDivPi;                  // +0x270
    uint8_t pad274[12];                 // +0x274..+0x27f

    EmitterPolyLine(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                    ChannelRampState* rampState, void* workBuf, uint32_t vertexCount,
                    const DirectX::XMVECTOR* vertices, uint32_t segmentCount,
                    const void* segments, const float* extra100);                             // 0x1403db6d0
    void CommitDirtyParams();                                                                 // 0x1403e74f0
    bool SyncCommittedParams(uint32_t invalidateMask);                                        // 0x1403ddcd0
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);                           // 0x1403e7e50
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);                             // 0x1403e9430
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);         // 0x1403deda0
    float GetListenerMinDist(uint32_t idx);                                                   // 0x1403e8f50
    void CopyListenerDistances();                                                             // 0x1403ffe30
    int32_t GetSpreadRadius(float* out);                                                      // 0x1403e9050
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);             // 0x1403e21f0
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);   // 0x1403e4750
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp); // 0x1403f87f0
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl); // 0x1403fa540
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl); // 0x1403f9fa0
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl); // 0x1403ec690
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl); // 0x1403ebb50
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl); // 0x1403f26d0
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl); // 0x1403f18b0
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);                                // 0x1403e1200
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);                   // 0x1403e91b0
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);                      // 0x1403e18f0
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent); // 0x1403ea000
    float GetTransformExtra40();                                                              // 0x1403e9380
    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1403fd4d0
    DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1404009c0
};
static_assert(sizeof(EmitterPolyLine) == 0x280, "EmitterPolyLine size");

// Type 5: Extruded Polygon Emitter (size 0x280, vtable 0x1405cd080)
class __declspec(align(16)) EmitterPolygon : public SpatialEmitterBase {
public:
    float m_height;                     // +0xe0
    uint32_t m_vertexCount;             // +0xe4
    const float* m_vertices2D;          // +0xe8
    uint32_t m_segmentCount;            // +0xf0
    uint32_t padF4;                     // +0xf4
    const void* m_segments;             // +0xf8
    const float* m_extra100;            // +0x100
    uint64_t pad108;                    // +0x108
    DirectX::XMVECTOR m_prevPos;        // +0x110
    DirectX::XMVECTOR m_prevRot;        // +0x120
    DirectX::XMVECTOR m_prevScale;      // +0x130
    DirectX::XMVECTOR m_prevExtra;      // +0x140
    float m_prevFloat;                  // +0x150
    uint8_t pad154[12];                 // +0x154..+0x15f
    EmitterTransform m_transform;       // +0x160..+0x23f
    MultiPointCache* m_caches;          // +0x240
    uint64_t pad248;                    // +0x248
    DirectX::XMVECTOR m_boundsMin;      // +0x250
    DirectX::XMVECTOR m_boundsSize;     // +0x260
    float m_diagDivPi;                  // +0x270
    uint8_t pad274[12];                 // +0x274..+0x27f

    EmitterPolygon(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                   ChannelRampState* rampState, void* workBuf, float height,
                   uint32_t vertexCount, const float* vertices2D, uint32_t segmentCount,
                   const void* segments, const float* extra100);                              // 0x1403dc1b0
    void CommitDirtyParams();                                                                 // 0x1403e7860
    bool SyncCommittedParams(uint32_t invalidateMask);                                        // 0x1403de2c0
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);                           // 0x1403e8440
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);                             // 0x1403e9890
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);         // 0x1403df490
    float GetListenerMinDist(uint32_t idx);                                                   // 0x1403e8fb0
    void CopyListenerDistances();                                                             // 0x1403fff50
    int32_t GetSpreadRadius(float* out);                                                      // 0x1403e9090
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);             // 0x1403e2930
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);   // 0x1403e50a0
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp); // 0x1403f9050
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl); // 0x1403fb750
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl); // 0x1403fb1b0
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl); // 0x1403ee9c0
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl); // 0x1403ede80
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl); // 0x1403f51e0
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl); // 0x1403f43c0
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);                                // 0x1403e14b0
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);                   // 0x1403e9270
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);                      // 0x1403e1e20
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent); // 0x1403ea950
    float GetTransformExtra40();                                                              // 0x1403e93b0
    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1403fdcd0
    DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1404011c0
};
static_assert(sizeof(EmitterPolygon) == 0x280, "EmitterPolygon size");

// Type 6: PointCloud Emitter (size 0x270, vtable 0x1405cd1c0)
class __declspec(align(16)) EmitterPointCloud : public SpatialEmitterBase {
public:
    uint32_t m_pointCount;              // +0xe0
    uint32_t m_sortCount;               // +0xe4
    uint32_t m_sortedActive;            // +0xe8
    uint32_t padEc;                     // +0xec
    const DirectX::XMVECTOR* m_points;  // +0xf0
    uint32_t* m_sortIndices;            // +0xf8
    DirectX::XMVECTOR m_prevPos;        // +0x100
    DirectX::XMVECTOR m_prevRot;        // +0x110
    DirectX::XMVECTOR m_prevScale;      // +0x120
    DirectX::XMVECTOR m_prevExtra;      // +0x130
    float m_prevFloat;                  // +0x140
    uint8_t pad144[12];                 // +0x144..+0x14f
    EmitterTransform m_transform;       // +0x150..+0x22f
    MultiPointCache* m_caches;          // +0x230
    uint64_t pad238;                    // +0x238
    DirectX::XMVECTOR m_boundsMin;      // +0x240
    DirectX::XMVECTOR m_boundsSize;     // +0x250
    float m_diagDivPi;                  // +0x260
    uint8_t pad264[12];                 // +0x264..+0x26f

    EmitterPointCloud(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                      ChannelRampState* rampState, void* workBuf, uint32_t pointCount,
                      const DirectX::XMVECTOR* points, uint32_t sortCount);                   // 0x1403dbc30
    void CommitDirtyParams();                                                                 // 0x1403e7640
    bool SyncCommittedParams(uint32_t invalidateMask);                                        // 0x1403ddf40
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);                           // 0x1403e8120
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);                             // 0x1403e9820
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);         // 0x1403df1d0
    float GetListenerMinDist(uint32_t idx);                                                   // 0x1403e8f70
    void CopyListenerDistances();                                                             // 0x1403ffe90
    int32_t GetSpreadRadius(float* out);                                                      // 0x1403e9070
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);             // 0x1403e24a0
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);   // 0x1403e4bf0
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp); // 0x1403f8b70
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl); // 0x1403fae50
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl); // 0x1403fa630
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl); // 0x1403eda50
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl); // 0x1403ec7c0
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl); // 0x1403f3f20
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl); // 0x1403f2830
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);                                // 0x1403e12f0
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);                   // 0x1403e91f0
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);                      // 0x1403e1ce0
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent); // 0x1403ea2f0
    float GetTransformExtra40();                                                              // 0x1403e9390
    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1403fd8d0
    DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x140400dc0
};
static_assert(sizeof(EmitterPointCloud) == 0x270, "EmitterPointCloud size");

// Type 7: Grid2D Emitter (size 0x2a0, vtable 0x1405cd300)
class __declspec(align(16)) EmitterGrid2D : public SpatialEmitterBase {
public:
    DirectX::XMVECTOR m_cellSize;       // +0xe0
    uint32_t m_gridW;                   // +0xf0
    uint32_t m_gridH;                   // +0xf4
    uint32_t m_cellCount;               // +0xf8
    uint32_t padFc;                     // +0xfc
    uint32_t* m_cells;                  // +0x100
    uint32_t m_minU;                    // +0x108
    uint32_t m_minV;                    // +0x10c
    uint32_t m_maxU;                    // +0x110
    uint32_t m_maxV;                    // +0x114
    float m_cellParam;                  // +0x118
    uint32_t m_sortCount;               // +0x11c
    uint32_t m_sortedActive;            // +0x120
    uint32_t pad124;                    // +0x124
    uint32_t* m_sortIndices;            // +0x128
    DirectX::XMVECTOR m_prevPos;        // +0x130
    DirectX::XMVECTOR m_prevRot;        // +0x140
    DirectX::XMVECTOR m_prevScale;      // +0x150
    DirectX::XMVECTOR m_prevExtra;      // +0x160
    float m_prevFloat;                  // +0x170
    uint8_t pad174[12];                 // +0x174..+0x17f
    EmitterTransform m_transform;       // +0x180..+0x25f
    MultiPointCache* m_caches;          // +0x260
    uint64_t pad268;                    // +0x268
    DirectX::XMVECTOR m_boundsMin;      // +0x270
    DirectX::XMVECTOR m_boundsSize;     // +0x280
    float m_diagDivPi;                  // +0x290
    uint8_t pad294[12];                 // +0x294..+0x29f

    EmitterGrid2D(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                  ChannelRampState* rampState, void* workBuf, const float* cellSize3,
                  uint32_t gridW, uint32_t gridH, uint32_t cellCount, const uint32_t* cells,
                  float cellParam, uint32_t sortCount);                                       // 0x1403dc8b0
    void CommitDirtyParams();                                                                 // 0x1403e7b00
    bool SyncCommittedParams(uint32_t invalidateMask);                                        // 0x1403de7c0
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);                           // 0x1403e8960
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);                             // 0x1403e98d0
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);         // 0x1403e0360
    float GetListenerMinDist(uint32_t idx);                                                   // 0x1403e8ff0
    void CopyListenerDistances();                                                             // 0x140400010
    int32_t GetSpreadRadius(float* out);                                                      // 0x1403e90d0
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);             // 0x1403e3750
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);   // 0x1403e5db0
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp); // 0x1403f9430
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl); // 0x1403fc2d0
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl); // 0x1403fbab0
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl); // 0x1403f0080
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl); // 0x1403eedf0
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl); // 0x1403f6d70
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl); // 0x1403f5680
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);                                // 0x1403e1650
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);                   // 0x1403e92f0
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);                      // 0x1403e1fd0
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent); // 0x1403eacf0
    float GetTransformExtra40();                                                              // 0x1403e93d0
    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1403fe510
    DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x140401a10
};
static_assert(sizeof(EmitterGrid2D) == 0x2a0, "EmitterGrid2D size");

// Type 8: VoxelGrid3D Emitter (size 0x2b0, vtable 0x1405cd440)
class __declspec(align(16)) EmitterVoxelGrid3D : public SpatialEmitterBase {
public:
    DirectX::XMVECTOR m_cellSize;       // +0xe0
    uint32_t m_gridW;                   // +0xf0
    uint32_t m_gridH;                   // +0xf4
    uint32_t m_gridD;                   // +0xf8
    uint32_t m_cellCount;               // +0xfc
    uint32_t* m_cells;                  // +0x100
    uint32_t m_minU;                    // +0x108
    uint32_t m_minV;                    // +0x10c
    uint32_t m_minW;                    // +0x110
    uint32_t m_maxU;                    // +0x114
    uint32_t m_maxV;                    // +0x118
    uint32_t m_maxW;                    // +0x11c
    float m_cellParam;                  // +0x120
    uint32_t m_sortCount;               // +0x124
    uint32_t m_sortedActive;            // +0x128
    uint32_t pad12c;                    // +0x12c
    uint32_t* m_sortIndices;            // +0x130
    uint64_t pad138;                    // +0x138
    DirectX::XMVECTOR m_prevPos;        // +0x140
    DirectX::XMVECTOR m_prevRot;        // +0x150
    DirectX::XMVECTOR m_prevScale;      // +0x160
    DirectX::XMVECTOR m_prevExtra;      // +0x170
    float m_prevFloat;                  // +0x180
    uint8_t pad184[12];                 // +0x184..+0x18f
    EmitterTransform m_transform;       // +0x190..+0x26f
    MultiPointCache* m_caches;          // +0x270
    uint64_t pad278;                    // +0x278
    DirectX::XMVECTOR m_boundsMin;      // +0x280
    DirectX::XMVECTOR m_boundsSize;     // +0x290
    float m_diagDivPi;                  // +0x2a0
    uint8_t pad2a4[12];                 // +0x2a4..+0x2af

    EmitterVoxelGrid3D(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                       ChannelRampState* rampState, void* workBuf, const float* cellSize3,
                       uint32_t gridW, uint32_t gridH, uint32_t gridD, uint32_t cellCount,
                       const uint32_t* cells, float cellParam, uint32_t sortCount);           // 0x1403dce90
    void CommitDirtyParams();                                                                 // 0x1403e7c50
    bool SyncCommittedParams(uint32_t invalidateMask);                                        // 0x1403dea30
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);                           // 0x1403e8c40
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);                             // 0x1403e9920
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);         // 0x1403e0970
    float GetListenerMinDist(uint32_t idx);                                                   // 0x1403e9010
    void CopyListenerDistances();                                                             // 0x140400070
    int32_t GetSpreadRadius(float* out);                                                      // 0x1403e90e0
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);             // 0x1403e3dd0
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);   // 0x1403e6780
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp); // 0x1403f98b0
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl); // 0x1403fcbe0
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl); // 0x1403fc3c0
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl); // 0x1403f1440
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl); // 0x1403f01b0
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl); // 0x1403f85c0
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl); // 0x1403f6ed0
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);                                // 0x1403e1770
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);                   // 0x1403e9330
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);                      // 0x1403e20b0
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent); // 0x1403eb2a0
    float GetTransformExtra40();                                                              // 0x1403e93e0
    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x1403fe910
    DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x140401e10
};
static_assert(sizeof(EmitterVoxelGrid3D) == 0x2b0, "EmitterVoxelGrid3D size");

// ============================================================================
// M2 & M3: SoundZoneBase/Box, ObstructionShape Hierarchy, Geometry & Budget
//          (0x1404023c0..0x14040ff25)
// ============================================================================

__declspec(noinline) void ClosestPointOnSegment2D(float* out2, float ax, float ay, float bx, float by,
                             float px, float py); // 0x14040dd30
float DistPointToSegment3D(const DirectX::XMVECTOR* a, const DirectX::XMVECTOR* b,
                           const DirectX::XMVECTOR* p); // 0x140402c20
float DistSqPointToSegment3D(const DirectX::XMVECTOR* a, const DirectX::XMVECTOR* b,
                             const DirectX::XMVECTOR* p); // 0x140402d70
float DistSqPointToSegment2D(float ax, float ay, float bx, float by,
                             float px, float py); // 0x140402ec0

struct VoiceBudgetTracker {
    uint32_t m_capA;                    // +0x00
    uint32_t m_capB;                    // +0x04
    uint32_t m_curA;                    // +0x08
    uint32_t m_curB;                    // +0x0c
    uint32_t m_peakA;                   // +0x10
    uint32_t m_peakB;                   // +0x14
    uint32_t m_outA;                    // +0x18
    uint32_t m_outB;                    // +0x1c
    uint32_t m_stepA;                   // +0x20
    uint32_t m_stepB;                   // +0x24
    uint32_t m_calmTicks;               // +0x28

    void Update(bool overloaded, uint32_t limitA, uint32_t limitB); // 0x14040eac0
};

// vtable 0x1405c69e8 (7 slots)
class __declspec(align(16)) SoundZoneBase {
public:
    uint8_t pad10[0x40];                // +0x10..+0x4f (vptr at +0x00, align(16) pad +0x08..+0x0f)
    uint32_t m_refCount;                // +0x50
    uint8_t pad54[0x0c];                // +0x54..+0x5f
    uint32_t m_pendingFlags;            // +0x60
    uint32_t m_pendingFadeSamples;      // +0x64
    float m_pendingParamA;              // +0x68
    float m_pendingParamB;              // +0x6c
    DirectX::XMVECTOR m_pendingPos;     // +0x70
    DirectX::XMVECTOR m_pendingRot;     // +0x80
    DirectX::XMVECTOR m_pendingScale;   // +0x90
    uint32_t m_committedFlags;          // +0xa0
    uint32_t m_committedFadeSamples;    // +0xa4
    float m_committedParamA;            // +0xa8
    float m_committedParamB;            // +0xac
    DirectX::XMVECTOR m_committedPos;   // +0xb0
    DirectX::XMVECTOR m_committedRot;   // +0xc0
    DirectX::XMVECTOR m_committedScale; // +0xd0
    uint64_t padE0;                     // +0xe0
    float m_curFade;                    // +0xe8
    float m_startFade;                  // +0xec
    float m_targetFade;                 // +0xf0
    uint32_t m_fadeElapsed;             // +0xf4
    uint32_t m_fadeRemaining;           // +0xf8
    uint8_t padFc[8];                   // +0xfc..+0x103
    float m_activeParamA;               // +0x104
    float m_activeParamB;               // +0x108
    uint32_t pad10c;                    // +0x10c
    DirectX::XMVECTOR m_pos;            // +0x110
    DirectX::XMVECTOR m_rot;            // +0x120
    DirectX::XMVECTOR m_scale;          // +0x130
    uint8_t pad140[0x10];               // +0x140..+0x14f

    virtual ~SoundZoneBase() {}                                                  // [0] +0x00
    virtual void CommitDirtyParams();                                            // [1] +0x08 (0x14040f9d0)
    virtual void ApplyTransformParams();                                         // [2] +0x10 (0x14040f6d0)
    virtual bool UpdateFadeAndParams();                                          // [3] +0x18 (0x14040f490)
    virtual void vfn_04() = 0;                                                   // [4] +0x20
    virtual bool GetBoundingSphere(DirectX::XMVECTOR* outCenter, float* outRad) = 0; // [5] +0x28
    virtual float CalcDistanceToPoint(const DirectX::XMVECTOR* pt) = 0;          // [6] +0x30
};

// vtable 0x1405c6a40 (7 slots)
class __declspec(align(16)) SoundZoneBox : public SoundZoneBase {
public:
    DirectX::XMVECTOR m_halfExtents;    // +0x150
    bool m_dirty;                       // +0x160
    bool m_isIdentity;                  // +0x161
    uint8_t pad162[2];                  // +0x162..+0x163
    uint32_t m_hasPos;                  // +0x164
    uint32_t m_hasRot;                  // +0x168
    uint32_t m_hasScale;                // +0x16c
    DirectX::XMMATRIX m_mat;            // +0x170..+0x1af
    DirectX::XMMATRIX m_invMat;         // +0x1b0..+0x1ef
    float m_boundRadius;                // +0x1f0
    uint8_t pad1f4[12];                 // +0x1f4..+0x1ff

    void ApplyTransformParams();                                                 // [2] +0x10 (0x14040f600)
    bool GetBoundingSphere(DirectX::XMVECTOR* outCenter, float* outRad);         // [5] +0x28 (0x14040fb20)
    float CalcDistanceToPoint(const DirectX::XMVECTOR* pt);                      // [6] +0x30 (0x14040f730)

    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x14040fbc0
    DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // external 0x140410000
};
static_assert(offsetof(SoundZoneBase, m_refCount) == 0x50, "SoundZoneBase::m_refCount");
static_assert(sizeof(SoundZoneBase) == 0x150, "SoundZoneBase size");
static_assert(sizeof(SoundZoneBox) == 0x200, "SoundZoneBox size");

struct RefObjSlot {
    SoundZoneBase* m_ptr;               // +0x00
    bool m_flag;                        // +0x08
    uint8_t pad09[7];                   // +0x09..+0x0f

    __declspec(noinline) void Assign(SoundZoneBase* obj, bool flag); // 0x14040e920

    __forceinline void AssignInline(SoundZoneBase* obj, bool flag) {
        if (m_ptr != obj) {
            if (m_ptr != NULL) {
                --m_ptr->m_refCount;
                m_ptr = NULL;
            }
            if (obj != NULL) {
                ++obj->m_refCount;
                m_ptr = obj;
            }
        }
        m_flag = flag;
    }

    __forceinline void ClearInline() {
        if (m_ptr != NULL) {
            --m_ptr->m_refCount;
            m_ptr = NULL;
        }
        m_flag = false;
    }
};
static_assert(sizeof(RefObjSlot) == 0x10, "RefObjSlot size");

struct __declspec(align(16)) ObstructionParamSet {
    uint32_t m_flags;                   // +0x00
    uint32_t m_fadeSamples;             // +0x04
    uint32_t m_categoryMask;            // +0x08
    float m_gain;                       // +0x0c
    float m_cutoff;                     // +0x10
    float m_param144;                   // +0x14
    uint8_t pad18[8];                   // +0x18..+0x1f
    DirectX::XMVECTOR m_pos;            // +0x20
    DirectX::XMVECTOR m_rot;            // +0x30
    DirectX::XMVECTOR m_scale;          // +0x40
    RefObjSlot* m_zones;                // +0x50
    uint32_t m_zoneCap;                 // +0x58
    uint32_t pad5c;                     // +0x5c

    int32_t AddOrUpdateSlot(SoundZoneBase* obj, bool flag); // 0x140402b10
    void ClearSlots();                                      // 0x1404045b0
    __declspec(noinline) int32_t RemoveSlot(SoundZoneBase* obj); // 0x140404940
};
static_assert(sizeof(ObstructionParamSet) == 0x60, "ObstructionParamSet size");

class ObstructionFadeRamp {
public:
    float m_curFade;                    // +0x08
    float m_startFade;                  // +0x0c
    float m_targetFade;                 // +0x10
    uint32_t m_fadeElapsed;             // +0x14
    uint32_t m_fadeRemaining;           // +0x18
    uint32_t pad1c;                     // +0x1c

    virtual ~ObstructionFadeRamp() {}
};
static_assert(sizeof(ObstructionFadeRamp) == 0x20, "ObstructionFadeRamp size");

// The obstruction shapes are ktsl2_engine_core's emitters (one class each in the original): ObstructionShapeBase =
// Emitter3DBase, ObstructionBox = Emitter3DPoint, ObstructionGroup = Emitter3DAmbient. Their constructors are in
// ktsl2_engine_core.cpp, the shape methods (their vtable entries) here; the dsp_mixer names stay as typedefs.
class Emitter3DBase;
class Emitter3DPoint;
class Emitter3DAmbient;
typedef Emitter3DBase ObstructionShapeBase;
typedef Emitter3DPoint ObstructionBox;
typedef Emitter3DAmbient ObstructionGroup;

// vtable 0x1405c67c0 (13 slots)
class __declspec(align(16)) Emitter3DBase : public EmitterBaseA, public EmitterBaseB {
public:
    uint64_t pad48;                     // +0x48..+0x4f
    ObstructionParamSet m_pending;      // +0x50..+0xaf
    ObstructionParamSet m_committed;    // +0xb0..+0x10f
    ObstructionFadeRamp m_fade;         // +0x110..+0x12f
    uint32_t m_shapeType130;            // +0x130
    uint32_t m_refCount;                // +0x134
    uint32_t m_categoryMask;            // +0x138
    float m_obstGain;                   // +0x13c
    float m_obstCutoff;                 // +0x140
    float m_param144;                   // +0x144
    uint64_t pad148;                    // +0x148..+0x14f
    DirectX::XMVECTOR m_pos;            // +0x150
    DirectX::XMVECTOR m_rot;            // +0x160
    DirectX::XMVECTOR m_scale;          // +0x170
    uint8_t m_flag180;                  // +0x180
    bool m_isActiveInGroup;             // +0x181
    uint8_t pad182[2];                  // +0x182..+0x183
    uint32_t m_zoneCap;                 // +0x184
    RefObjSlot* m_activeZones;          // +0x188
    ObstructionShapeBase* m_parent;     // +0x190
    ObstructionShapeBase* m_prev;       // +0x198
    ObstructionShapeBase* m_next;       // +0x1a0
    uint64_t pad1a8;                    // +0x1a8..+0x1af

    // 0x1403065d0 (ktsl2_engine_core.cpp)
    Emitter3DBase(uint32_t id, uint32_t shapeType, void* workBuf,
                         uint32_t param4, uint32_t param5);

    ObstructionShapeBase* NextInContext() const {
        return reinterpret_cast<ObstructionShapeBase*>(m_b10);
    }

    int32_t RemoveZone(SoundZoneBase* obj, bool immediate); // 0x1404047a0

    virtual ~Emitter3DBase() {}                                                                   // [0]  +0x00
    virtual void CommitDirtyParams();                                                             // [1]  +0x08 (0x140404370)
    virtual void ApplyTransformParams();                                                          // [2]  +0x10 (0x1404028f0)
    virtual bool UpdateFadeAndParams();                                                           // [3]  +0x18 (0x1404025e0)
    virtual void UpdateFlag130();                                                                 // [4]  +0x20 (0x140341ac0, ktsl2_engine_core.cpp)
    virtual void ComputeGainAndCutoff(float factor, float* outGain, float* outCutoff);            // [5]  +0x28 (0x140405630)
    virtual bool EvalPointInShape(uint32_t mask, const DirectX::XMVECTOR* pt, float weight,
                                  float* outGain, float* outCutoff, bool* outMatch) = 0;          // [6]  +0x30
    virtual bool EvalObstructionSplit(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                                      float weight, float* g0, float* c0, float* g1, float* c1,
                                      float* g2, float* c2, float* outD0, float* outD1,
                                      float* outT0, float* outT1) = 0;                            // [7]  +0x38
    virtual bool EvalObstruction(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                                 float weight, float* outGain, float* outCutoff) = 0;             // [8]  +0x40
    virtual void EvalZoneAttenuation(const DirectX::XMVECTOR* pt, float* outAll,
                                     float* outUnflagged);                                        // [9]  +0x48 (0x140405210)
    virtual float EvalZoneSpread(const DirectX::XMVECTOR* pt);                                    // [10] +0x50 (0x140405480)
    virtual bool GetBoundingSphere(DirectX::XMVECTOR* outCenter, float* outRad) = 0;              // [11] +0x58
    virtual float CalcDistanceToPoint(const DirectX::XMVECTOR* pt) = 0;                           // [12] +0x60

    static void operator delete(void*) {}
};
static_assert(offsetof(ObstructionShapeBase, m_pending) == 0x50, "ObstructionShapeBase::m_pending");
static_assert(offsetof(ObstructionShapeBase, m_committed) == 0xb0, "ObstructionShapeBase::m_committed");
static_assert(offsetof(ObstructionShapeBase, m_fade) == 0x110, "ObstructionShapeBase::m_fade");
static_assert(offsetof(ObstructionShapeBase, m_pos) == 0x150, "ObstructionShapeBase::m_pos");
static_assert(offsetof(ObstructionShapeBase, m_parent) == 0x190, "ObstructionShapeBase::m_parent");
static_assert(sizeof(ObstructionShapeBase) == 0x1b0, "ObstructionShapeBase size");

struct ObstructionContext {
    uint64_t pad00;                     // +0x00
    ObstructionShapeBase* m_head;       // +0x08
};

void ObstructionEvaluatePoint(const ObstructionContext* ctx, uint32_t mask,
                              const DirectX::XMVECTOR* pt, float* outGain,
                              float* outCutoff); // 0x140405000

// vtable 0x1405c6848 (13 slots)
class __declspec(align(16)) Emitter3DPoint : public Emitter3DBase {
public:
    DirectX::XMVECTOR m_halfExtents;    // +0x1b0
    bool m_dirty;                       // +0x1c0
    bool m_boundDirty;                  // +0x1c1
    bool m_isIdentity;                  // +0x1c2
    uint8_t pad1c3;                     // +0x1c3
    uint32_t m_hasPos;                  // +0x1c4
    uint32_t m_hasRot;                  // +0x1c8
    uint32_t m_hasScale;                // +0x1cc
    DirectX::XMMATRIX m_mat;            // +0x1d0..+0x20f
    DirectX::XMMATRIX m_invMat;         // +0x210..+0x24f
    float m_boundRad;                   // +0x250
    float m_boundRadSq;                 // +0x254
    uint64_t pad258;                    // +0x258..+0x25f

    void ApplyTransformParams();                                                                  // [2]  +0x10 (0x140402820)
    bool EvalPointInShape(uint32_t mask, const DirectX::XMVECTOR* pt, float weight,
                          float* outGain, float* outCutoff, bool* outMatch);                      // [6]  +0x30 (0x140404a60)
    bool EvalObstructionSplit(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                              float weight, float* g0, float* c0, float* g1, float* c1,
                              float* g2, float* c2, float* outD0, float* outD1,
                              float* outT0, float* outT1);                                        // [7]  +0x38 (0x140405a80)
    bool EvalObstruction(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                         float weight, float* outGain, float* outCutoff);                         // [8]  +0x40 (0x140405c40)
    bool GetBoundingSphere(DirectX::XMVECTOR* outCenter, float* outRad);                          // [11] +0x58 (0x140405770)
    float CalcDistanceToPoint(const DirectX::XMVECTOR* pt);                                       // [12] +0x60 (0x140403060)

    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x14040de40
    __declspec(noinline) DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x14040ec40
    __declspec(noinline) bool CalcObstructionFactors(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                                                     float* outF0, float* outF1, float* outF2,
                                                     float* outD0, float* outD1, float* outT0, float* outT1); // 0x1404065b0
};
static_assert(offsetof(ObstructionBox, m_mat) == 0x1d0, "ObstructionBox::m_mat");
static_assert(offsetof(ObstructionBox, m_boundRad) == 0x250, "ObstructionBox::m_boundRad");
static_assert(sizeof(ObstructionBox) == 0x260, "ObstructionBox size");

// vtable 0x1405c68e0 (13 slots)
class __declspec(align(16)) Emitter3DAmbient : public Emitter3DBase {
public:
    ObstructionShapeBase* m_listAHead;  // +0x1b0
    ObstructionShapeBase* m_listATail;  // +0x1b8
    ObstructionShapeBase* m_listBHead;  // +0x1c0
    ObstructionShapeBase* m_listBTail;  // +0x1c8

    int32_t AddChild(ObstructionShapeBase* child);        // 0x140402a20
    int32_t RemoveChild(ObstructionShapeBase* child);     // 0x140404650
    int32_t MoveNodeToListB(ObstructionShapeBase* node);  // 0x14040e950

    bool EvalPointInShape(uint32_t mask, const DirectX::XMVECTOR* pt, float weight,
                          float* outGain, float* outCutoff, bool* outMatch);                      // [6]  +0x30 (0x140404bf0)
    bool EvalObstructionSplit(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                              float weight, float* g0, float* c0, float* g1, float* c1,
                              float* g2, float* c2, float* outD0, float* outD1,
                              float* outT0, float* outT1);                                        // [7]  +0x38 (0x140405d80)
    bool EvalObstruction(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                         float weight, float* outGain, float* outCutoff);                         // [8]  +0x40 (0x1404060b0)
    float EvalZoneSpread(const DirectX::XMVECTOR* pt);                                            // [10] +0x50 (0x1404053f0)
    bool GetBoundingSphere(DirectX::XMVECTOR* outCenter, float* outRad);                          // [11] +0x58 (external 0x140331220)
    float CalcDistanceToPoint(const DirectX::XMVECTOR* pt);                                       // [12] +0x60 (external 0x140313e80)
};
static_assert(sizeof(ObstructionGroup) == 0x1d0, "ObstructionGroup size");

// vtable 0x1405cd5a8 (13 slots)
class __declspec(align(16)) ObstructionPolygon : public ObstructionShapeBase {
public:
    float m_height;                     // +0x1b0
    uint32_t m_vertCount;               // +0x1b4
    const float* m_verts2D;             // +0x1b8
    uint32_t m_triCount;                // +0x1c0
    uint32_t pad1c4;                    // +0x1c4
    const uint32_t* m_tris;             // +0x1c8
    bool m_dirty;                       // +0x1d0
    bool m_boundDirty;                  // +0x1d1
    bool m_isIdentity;                  // +0x1d2
    uint8_t pad1d3;                     // +0x1d3
    uint32_t m_hasPos;                  // +0x1d4
    uint32_t m_hasRot;                  // +0x1d8
    uint32_t m_hasScale;                // +0x1dc
    DirectX::XMMATRIX m_mat;            // +0x1e0..+0x21f
    DirectX::XMMATRIX m_invMat;         // +0x220..+0x25f
    DirectX::XMVECTOR m_boundCenter;    // +0x260
    float m_boundRad;                   // +0x270
    float m_boundRadSq;                 // +0x274
    uint64_t pad278;                    // +0x278..+0x27f

    ObstructionPolygon(uint32_t id, void* workBuf, float height,
                       uint32_t vertCount, const float* verts2D,
                       uint32_t triCount, const uint32_t* tris,
                       uint32_t param8, uint32_t param9); // 0x1404023c0
    virtual ~ObstructionPolygon() {}                      // [0]  +0x00 (SDD 0x140402580, thunk 0x140402570)

    void ApplyTransformParams();                                                                  // [2]  +0x10 (0x140402950)
    bool EvalPointInShape(uint32_t mask, const DirectX::XMVECTOR* pt, float weight,
                          float* outGain, float* outCutoff, bool* outMatch);                      // [6]  +0x30 (0x140404e20)
    bool EvalObstructionSplit(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                              float weight, float* g0, float* c0, float* g1, float* c1,
                              float* g2, float* c2, float* outD0, float* outD1,
                              float* outT0, float* outT1);                                        // [7]  +0x38 (0x1404062b0)
    bool EvalObstruction(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                         float weight, float* outGain, float* outCutoff);                         // [8]  +0x40 (0x140406470)
    bool GetBoundingSphere(DirectX::XMVECTOR* outCenter, float* outRad);                          // [11] +0x58 (0x140405820)
    float CalcDistanceToPoint(const DirectX::XMVECTOR* pt);                                       // [12] +0x60 (0x140403300)

    __declspec(noinline) DirectX::XMVECTOR* TransformLocalToWorld(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x14040e280
    __declspec(noinline) DirectX::XMVECTOR* TransformWorldToLocal(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in); // 0x14040f090
    __declspec(noinline) bool ContainsPoint2D(float px, float pz) const;                                                // 0x14040e680
    __declspec(noinline) bool CalcObstructionFactors(const DirectX::XMVECTOR* pA, const DirectX::XMVECTOR* pB,
                                                     float* outF0, float* outF1, float* outF2,
                                                     float* outD0, float* outD1, float* outT0, float* outT1); // 0x140409940
};
static_assert(offsetof(ObstructionPolygon, m_mat) == 0x1e0, "ObstructionPolygon::m_mat");
static_assert(offsetof(ObstructionPolygon, m_boundCenter) == 0x260, "ObstructionPolygon::m_boundCenter");
static_assert(sizeof(ObstructionPolygon) == 0x280, "ObstructionPolygon size");

} // namespace ktsl2
