#include "ktsl2_codec_buffers.h"
#include <DirectXMath.h>
#include <math.h>
#include <string.h>

namespace ktsl2 {

// ============================================================================
// Section 1: Channel Mix Matrix Builders (0x1404380e0 .. 0x14043f8ef)
// ============================================================================

static const float kMixInvSqrt2 = 0.707106769f;

static const uint8_t s_winChannelFlags[8][8] = {
    { 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x12, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x12, 0x14, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x12, 0x14, 0x22, 0x24, 0x00, 0x00, 0x00, 0x00 },
    { 0x12, 0x14, 0x18, 0x22, 0x24, 0x00, 0x00, 0x00 },
    { 0x12, 0x14, 0x18, 0x01, 0x22, 0x24, 0x00, 0x00 },
    { 0x12, 0x14, 0x18, 0x01, 0x22, 0x24, 0x48, 0x00 },
    { 0x12, 0x14, 0x18, 0x01, 0x22, 0x24, 0x42, 0x44 },
};

static const uint8_t s_altChannelFlags[8][8] = {
    { 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x12, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x18, 0x12, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x18, 0x12, 0x14, 0x48, 0x00, 0x00, 0x00, 0x00 },
    { 0x18, 0x12, 0x14, 0x22, 0x24, 0x00, 0x00, 0x00 },
    { 0x18, 0x12, 0x14, 0x22, 0x24, 0x01, 0x00, 0x00 },
    { 0x18, 0x12, 0x14, 0x22, 0x24, 0x42, 0x44, 0x00 },
    { 0x18, 0x12, 0x14, 0x22, 0x24, 0x42, 0x44, 0x01 },
};

static __forceinline void MixFillZero(float*& out, int32_t count) {
    for (int32_t i = 0; i < count; ++i) {
        *out++ = 0.0f;
    }
}

static __forceinline void MixFillNonLfe(float*& out, const uint8_t table[8][8], int32_t srcCh, float gain) {
    for (int32_t i = 0; i < srcCh; ++i) {
        if (table[srcCh - 1][i] & 0x01) {
            *out++ = 0.0f;
        } else {
            *out++ = gain;
        }
    }
}

static __forceinline void MixFillLfe(float*& out, const uint8_t table[8][8], int32_t srcCh, float gain) {
    for (int32_t i = 0; i < srcCh; ++i) {
        if (table[srcCh - 1][i] & 0x01) {
            *out++ = gain;
        } else {
            *out++ = 0.0f;
        }
    }
}

static __forceinline void MixFillExact(float*& out, const uint8_t table[8][8], int32_t srcCh, uint8_t mask, float gain) {
    for (int32_t i = 0; i < srcCh; ++i) {
        if ((table[srcCh - 1][i] & mask) == mask) {
            *out++ = gain;
        } else {
            *out++ = 0.0f;
        }
    }
}

static __forceinline float* MixFillSideOrCenter(float* out, const uint8_t table[8][8], int32_t srcCh, uint8_t lrBit, float gain, float gainC) {
    for (int32_t i = 0; i < srcCh; ++i) {
        if (table[srcCh - 1][i] & lrBit) {
            *out++ = gain;
        } else if (table[srcCh - 1][i] & 0x08) {
            *out++ = gainC;
        } else {
            *out++ = 0.0f;
        }
    }
    return out;
}

static __forceinline void MixFillSideOrCenterRef(float*& out, const uint8_t table[8][8], int32_t srcCh, uint8_t lrBit, float gain, float gainC) {
    for (int32_t i = 0; i < srcCh; ++i) {
        if (table[srcCh - 1][i] & lrBit) {
            *out++ = gain;
        } else if (table[srcCh - 1][i] & 0x08) {
            *out++ = gainC;
        } else {
            *out++ = 0.0f;
        }
    }
}

template <uint8_t kBand, uint8_t kLr>
static __forceinline void MixFillBandDual(float*& out, const uint8_t table[8][8], int32_t srcCh, float gain, float gainC) {
    for (int32_t i = 0; i < srcCh; ++i) {
        switch (table[srcCh - 1][i] & (kBand | kLr | 0x08)) {
        case (kBand | kLr):
            *out++ = gain;
            break;
        case (kBand | 0x08):
            *out++ = gainC;
            break;
        default:
            *out++ = 0.0f;
            break;
        }
    }
}

static __forceinline void MixFillSurround(float*& out, const uint8_t table[8][8], int32_t srcCh, uint8_t lrBit, float gain, float gainC) {
    for (int32_t i = 0; i < srcCh; ++i) {
        if (table[srcCh - 1][i] & 0x60) {
            if (table[srcCh - 1][i] & lrBit) {
                *out++ = gain;
            } else if (table[srcCh - 1][i] & 0x08) {
                *out++ = gainC;
            } else {
                *out++ = 0.0f;
            }
        } else {
            *out++ = 0.0f;
        }
    }
}

static __forceinline void BuildChannelMixMatrixImpl(const uint8_t table[8][8], float* out, int32_t srcCh, int32_t dstCh, float gain) {
    switch (dstCh) {
    case 1:
        MixFillNonLfe(out, table, srcCh, gain);
        break;
    case 2: {
        float gainC = gain * kMixInvSqrt2;
        out = MixFillSideOrCenter(out, table, srcCh, 0x02, gain, gainC);
        out = MixFillSideOrCenter(out, table, srcCh, 0x04, gain, gainC);
        break;
    }
    case 3: {
        float gainC = gain * kMixInvSqrt2;
        out = MixFillSideOrCenter(out, table, srcCh, 0x02, gain, gainC);
        out = MixFillSideOrCenter(out, table, srcCh, 0x04, gain, gainC);
        MixFillLfe(out, table, srcCh, gain);
        break;
    }
    case 4: {
        float gainC = gain * kMixInvSqrt2;
        MixFillBandDual<0x10, 0x02>(out, table, srcCh, gain, gainC);
        MixFillBandDual<0x10, 0x04>(out, table, srcCh, gain, gainC);
        MixFillSurround(out, table, srcCh, 0x02, gain, gainC);
        MixFillSurround(out, table, srcCh, 0x04, gain, gainC);
        break;
    }
    case 5: {
        float gainC = gain * kMixInvSqrt2;
        MixFillExact(out, table, srcCh, 0x12, gain);
        MixFillExact(out, table, srcCh, 0x14, gain);
        MixFillExact(out, table, srcCh, 0x18, gain);
        MixFillSurround(out, table, srcCh, 0x02, gain, gainC);
        MixFillSurround(out, table, srcCh, 0x04, gain, gainC);
        break;
    }
    case 6: {
        float gainC = gain * kMixInvSqrt2;
        MixFillExact(out, table, srcCh, 0x12, gain);
        MixFillExact(out, table, srcCh, 0x14, gain);
        MixFillExact(out, table, srcCh, 0x18, gain);
        MixFillLfe(out, table, srcCh, gain);
        MixFillSurround(out, table, srcCh, 0x02, gain, gainC);
        MixFillSurround(out, table, srcCh, 0x04, gain, gainC);
        break;
    }
    case 7:
        MixFillExact(out, table, srcCh, 0x12, gain);
        MixFillExact(out, table, srcCh, 0x14, gain);
        MixFillExact(out, table, srcCh, 0x18, gain);
        MixFillLfe(out, table, srcCh, gain);
        MixFillExact(out, table, srcCh, 0x22, gain);
        MixFillExact(out, table, srcCh, 0x24, gain);
        for (int32_t i = 0; i < srcCh; ++i) {
            if ((table[srcCh - 1][i] & 0x40) && ((table[srcCh - 1][i] & 0x02) || (table[srcCh - 1][i] & 0x04) || (table[srcCh - 1][i] & 0x08))) {
                *out++ = gain;
            } else {
                *out++ = 0.0f;
            }
        }
        break;
    case 8: {
        float gainC = gain * kMixInvSqrt2;
        MixFillExact(out, table, srcCh, 0x12, gain);
        MixFillExact(out, table, srcCh, 0x14, gain);
        MixFillExact(out, table, srcCh, 0x18, gain);
        MixFillLfe(out, table, srcCh, gain);
        MixFillExact(out, table, srcCh, 0x22, gain);
        MixFillExact(out, table, srcCh, 0x24, gain);
        MixFillBandDual<0x40, 0x02>(out, table, srcCh, gain, gainC);
        MixFillBandDual<0x40, 0x04>(out, table, srcCh, gain, gainC);
        break;
    }
    default:
        MixFillZero(out, srcCh * dstCh);
        break;
    }
}

// FUNCTION: KTSL2 0x1404380e0
void BuildChannelMixMatrixUnit(float* out, int32_t srcCh, int32_t dstCh) {
    if (dstCh <= 6) {
        BuildChannelMixMatrixWin(out, srcCh, dstCh, 1.0f);
        return;
    }
    switch (dstCh) {
    case 7:
        MixFillExact(out, s_winChannelFlags, srcCh, 0x12, 1.0f);
        MixFillExact(out, s_winChannelFlags, srcCh, 0x14, 1.0f);
        MixFillExact(out, s_winChannelFlags, srcCh, 0x18, 1.0f);
        MixFillLfe(out, s_winChannelFlags, srcCh, 1.0f);
        MixFillSurround(out, s_winChannelFlags, srcCh, 0x02, 1.0f, kMixInvSqrt2);
        MixFillSurround(out, s_winChannelFlags, srcCh, 0x04, 1.0f, kMixInvSqrt2);
        MixFillZero(out, srcCh);
        break;
    case 8:
        MixFillExact(out, s_winChannelFlags, srcCh, 0x12, 1.0f);
        MixFillExact(out, s_winChannelFlags, srcCh, 0x14, 1.0f);
        MixFillExact(out, s_winChannelFlags, srcCh, 0x18, 1.0f);
        MixFillLfe(out, s_winChannelFlags, srcCh, 1.0f);
        MixFillSurround(out, s_winChannelFlags, srcCh, 0x02, 1.0f, kMixInvSqrt2);
        MixFillSurround(out, s_winChannelFlags, srcCh, 0x04, 1.0f, kMixInvSqrt2);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    default:
        MixFillZero(out, srcCh * dstCh);
        break;
    }
}

// FUNCTION: KTSL2 0x140438dc0
void BuildChannelMixMatrixAlt(float* out, int32_t srcCh, int32_t dstCh, float gain) {
    BuildChannelMixMatrixImpl(s_altChannelFlags, out, srcCh, dstCh, gain);
}

// FUNCTION: KTSL2 0x14043b1e0
void BuildChannelMixMatrixWin(float* out, int32_t srcCh, int32_t dstCh, float gain) {
    BuildChannelMixMatrixImpl(s_winChannelFlags, out, srcCh, dstCh, gain);
}

// FUNCTION: KTSL2 0x14043d600
void BuildCenterOnlyMixMatrix(float* out, int32_t srcCh, int32_t dstCh, float gain) {
    switch (dstCh) {
    case 1:
        MixFillNonLfe(out, s_winChannelFlags, srcCh, gain);
        break;
    case 2: {
        float gainC = gain * kMixInvSqrt2;
        out = MixFillSideOrCenter(out, s_winChannelFlags, srcCh, 0x02, gain, gainC);
        out = MixFillSideOrCenter(out, s_winChannelFlags, srcCh, 0x04, gain, gainC);
        break;
    }
    case 3: {
        float gainC = gain * kMixInvSqrt2;
        out = MixFillSideOrCenter(out, s_winChannelFlags, srcCh, 0x02, gain, gainC);
        out = MixFillSideOrCenter(out, s_winChannelFlags, srcCh, 0x04, gain, gainC);
        MixFillZero(out, srcCh);
        break;
    }
    case 4: {
        float gainC = gain * kMixInvSqrt2;
        out = MixFillSideOrCenter(out, s_winChannelFlags, srcCh, 0x02, gain, gainC);
        out = MixFillSideOrCenter(out, s_winChannelFlags, srcCh, 0x04, gain, gainC);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    }
    case 5:
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillNonLfe(out, s_winChannelFlags, srcCh, gain);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    case 6:
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillNonLfe(out, s_winChannelFlags, srcCh, gain);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    case 7:
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillNonLfe(out, s_winChannelFlags, srcCh, gain);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    case 8:
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillNonLfe(out, s_winChannelFlags, srcCh, gain);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    default:
        MixFillZero(out, srcCh * dstCh);
        break;
    }
}

// FUNCTION: KTSL2 0x14043e4c0
void BuildStereoPanMixMatrix(float* out, int32_t srcCh, int32_t dstCh, float gainL, float gainR) {
    switch (dstCh) {
    case 1: {
        float g = sqrtf(gainL * gainL + gainR * gainR);
        MixFillNonLfe(out, s_winChannelFlags, srcCh, g);
        break;
    }
    case 2: {
        float gLC = gainL * kMixInvSqrt2;
        float gRC = gainR * kMixInvSqrt2;
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x02, gainL, gLC);
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x04, gainR, gRC);
        break;
    }
    case 3: {
        float gLC = gainL * kMixInvSqrt2;
        float gRC = gainR * kMixInvSqrt2;
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x02, gainL, gLC);
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x04, gainR, gRC);
        MixFillZero(out, srcCh);
        break;
    }
    case 4: {
        float gLC = gainL * kMixInvSqrt2;
        float gRC = gainR * kMixInvSqrt2;
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x02, gainL, gLC);
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x04, gainR, gRC);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    }
    case 5: {
        float gLC = gainL * kMixInvSqrt2;
        float gRC = gainR * kMixInvSqrt2;
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x02, gainL, gLC);
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x04, gainR, gRC);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    }
    case 6: {
        float gLC = gainL * kMixInvSqrt2;
        float gRC = gainR * kMixInvSqrt2;
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x02, gainL, gLC);
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x04, gainR, gRC);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    }
    case 7: {
        float gLC = gainL * kMixInvSqrt2;
        float gRC = gainR * kMixInvSqrt2;
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x02, gainL, gLC);
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x04, gainR, gRC);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    }
    case 8: {
        float gLC = gainL * kMixInvSqrt2;
        float gRC = gainR * kMixInvSqrt2;
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x02, gainL, gLC);
        MixFillSideOrCenterRef(out, s_winChannelFlags, srcCh, 0x04, gainR, gRC);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        MixFillZero(out, srcCh);
        break;
    }
    default:
        MixFillZero(out, srcCh * dstCh);
        break;
    }
}

// ============================================================================
// Section 2: Interpolation, Attenuation, Panning & DSP Effect Param Lerp
// (0x14043f8f0 .. 0x1404454ff)
// ============================================================================

static inline bool IsNaNFloat(float x) {
    union {
        float f;
        uint32_t u;
    } bits;
    bits.f = x;
    return (bits.u & 0x7FFFFFFFu) > 0x7F800000u;
}

static inline float ClampVal(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

// FUNCTION: KTSL2 0x14043f8f0
float LogLerpFreq(float a, float b, float t, float minVal) {
    if (!(a > minVal)) {
        a = minVal;
    }
    if (!(b > minVal)) {
        b = minVal;
    }
    if (a == b) {
        return a;
    }
    float res = exp2f((log10f(b / a) / 0.30103f) * t) * a;
    if (a <= b) {
        return (res < a) ? a : ((b < res) ? b : res);
    } else {
        return (res < b) ? b : ((a < res) ? a : res);
    }
}

// FUNCTION: KTSL2 0x14043f9a0
float LerpMilliBel(float a, float b, float t) {
    float dbA = a / 100.0f;
    float dbB = b / 100.0f;
    float ratio = expf((dbB - dbA) * 0.11512925464970229f);
    float res = (log10f(ratio * t + (1.0f - t)) * 20.0f + dbA) * 100.0f;
    if (a <= b) {
        return (res < a) ? a : ((b < res) ? b : res);
    } else {
        return (res < b) ? b : ((a < res) ? a : res);
    }
}

// FUNCTION: KTSL2 0x14043faa0
float CurveAttenuation::CalcVolume(float dist, float rolloff, int32_t mode, float maxDist, float factor) {
    (void)rolloff;
    (void)maxDist;
    (void)factor;
    const AttenuationCurveTable* tbl = m_table;
    uint32_t count = tbl->count;
    if (count == 0) {
        return 1.0f;
    }
    float prevX = tbl->points[0].dist;
    float val;
    if (dist <= prevX) {
        val = tbl->points[0].gain;
        if (mode == 1) {
            return sqrtf(val);
        }
        return val;
    }
    float prevY = tbl->points[0].gain;
    const AttenuationCurvePoint* pt = &tbl->points[1];
    for (uint32_t i = 1; i < count; ++i, ++pt) {
        float curX = pt->dist;
        if (curX > dist) {
            prevY += ((dist - prevX) * (pt->gain - prevY)) / (curX - prevX);
            break;
        }
        prevY = pt->gain;
        prevX = curX;
    }
    if (mode == 1) {
        return sqrtf(prevY);
    }
    return prevY;
}

// FUNCTION: KTSL2 0x14043fb50
float InverseAttenuation::CalcVolume(float dist, float rolloff, int32_t mode, float maxDist, float factor) {
    float fade = 1.0f;
    if (m_fadeStart > 0.0f && dist > m_fadeStart) {
        if (m_fadeWidth <= 0.0f) {
            return 0.0f;
        }
        float over = dist - m_fadeStart;
        if (over >= m_fadeWidth) {
            return 0.0f;
        }
        fade = (m_fadeWidth - over) / m_fadeWidth;
    }
    if (rolloff != 1.0f) {
        dist = (dist - m_refDist) * rolloff + m_refDist;
    }
    float d = (m_minDist > dist) ? m_minDist : dist;
    if (mode == 1 && factor != 0.0f) {
        float limit;
        if (factor > 0.0f) {
            float scaled = factor * m_refDist;
            limit = (scaled < maxDist) ? scaled : maxDist;
        } else {
            limit = maxDist;
        }
        if (!(m_refDist >= limit)) {
            if (limit >= d) {
                return sqrtf(m_refDist / d) * fade;
            } else {
                return (sqrtf(m_refDist * limit) / d) * fade;
            }
        }
    }
    return (m_refDist / d) * fade;
}

// FUNCTION: KTSL2 0x14043fca0
void CurveAttenuation::CalcAirAbsorption(float dist, float rolloff, int32_t mode, float maxDist, float factor, float airScale, float* outLow, float* outHigh) {
    (void)dist;
    (void)rolloff;
    (void)mode;
    (void)maxDist;
    (void)factor;
    (void)airScale;
    *outLow = 1.0f;
    *outHigh = 1.0f;
}

// FUNCTION: KTSL2 0x14043fcc0
void InverseAttenuation::CalcAirAbsorption(float dist, float rolloff, int32_t mode, float maxDist, float factor, float airScale, float* outLow, float* outHigh) {
    float r = m_airRefDist;
    if (r <= 0.0f) {
        *outLow = 1.0f;
        *outHigh = 1.0f;
        return;
    }
    if (rolloff != 1.0f) {
        dist = (dist - r) * rolloff + r;
    }
    float d = (m_minDist > dist) ? m_minDist : dist;
    if (mode == 1 && factor != 0.0f) {
        float limit;
        if (factor > 0.0f) {
            float scaled = factor * m_refDist;
            limit = (scaled < maxDist) ? scaled : maxDist;
        } else {
            limit = maxDist;
        }
        if (!(m_refDist >= limit)) {
            if (limit >= d) {
                d *= d;
                float s2 = airScale * airScale;
                float r2 = r * r;
                float sd = s2 * d;
                float rd = r2 * d;
                float sr = s2 * r2;
                *outLow = sqrtf(sqrtf((sd * 4.0f + rd) / (sr * 4.0f + rd)));
                *outHigh = sqrtf(sqrtf((sd * 16.0f + rd) / (sr * 16.0f + rd)));
                return;
            } else {
                d *= d;
                float s2 = airScale * airScale;
                float r2 = r * r;
                float l2 = limit * limit;
                float rl2 = r * l2;
                float rl2_s2 = rl2 * s2;
                float s2_16 = s2 * 16.0f;
                float rl2_d2 = rl2 * d;
                float num = sqrtf((s2_16 + l2) * (s2_16 + r2)) * d;
                float den = rl2_s2 * 16.0f + rl2_d2;
                *outLow = sqrtf(num / den);
                return;
            }
        }
    }
    d *= d;
    float s2 = airScale * airScale;
    float r2 = r * r;
    float sd = s2 * d;
    float rd = r2 * d;
    float sr = s2 * r2;
    *outLow = sqrtf((sd * 4.0f + rd) / (sr * 4.0f + rd));
    *outHigh = sqrtf((sd * 16.0f + rd) / (sr * 16.0f + rd));
}

// ----------------------------------------------------------------------------
// Speaker Panning (0x140440000 .. 0x1404439e0)
// ----------------------------------------------------------------------------
static const float kPanPiOver4 = 0.785398185f;
static const float kPanPiOver2 = 1.57079637f;
static const float kPanSqrt2   = 1.41421354f;

// FUNCTION: KTSL2 0x140440000
void CalcPan2Ch(float* out, float x) {
    if (IsNaNFloat(x)) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        return;
    }
    float angle = (x + 1.0f) * kPanPiOver4;
    float c = cosf(angle);
    out[0] = c;
    if (c < 0.0f) {
        out[0] = 0.0f;
    }
    out[1] = sinf(angle);
}

// FUNCTION: KTSL2 0x1404400a0
void CalcPan2ChSpread(float* out, float x, float spread) {
    if (IsNaNFloat(x) || IsNaNFloat(spread)) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        return;
    }
    if (spread <= 0.0f) {
        float angle = (x + 1.0f) * kPanPiOver4;
        float c = cosf(angle);
        out[0] = c;
        if (c < 0.0f) {
            out[0] = 0.0f;
        }
        out[1] = sinf(angle);
        return;
    }
    float s = (spread + 1.0f) * x;
    float xL = s + spread;
    if (xL > 1.0f) xL = 1.0f;
    float c = cosf((xL + 1.0f) * kPanPiOver4);
    out[0] = c;
    if (c < 0.0f) {
        out[0] = 0.0f;
    }
    float xR = s - spread;
    if (xR < -1.0f) xR = -1.0f;
    out[1] = sinf((xR + 1.0f) * kPanPiOver4);
}

// FUNCTION: KTSL2 0x140440250
void CalcPan4Ch(float* out, float x, float y) {
    if (IsNaNFloat(x) || IsNaNFloat(y)) {
        out[0] = out[1] = out[2] = out[3] = 0.0f;
        return;
    }
    static const DirectX::XMVECTOR kScale = DirectX::XMVectorSet(-kPanPiOver4, kPanPiOver4, -kPanPiOver4, kPanPiOver4);
    static const DirectX::XMVECTOR kBias  = DirectX::XMVectorSet(kPanPiOver4, kPanPiOver4, kPanPiOver4, kPanPiOver4);
    DirectX::XMVECTOR v = DirectX::XMVectorSet(x, x, y, y);
    v = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(v, kScale), kBias);
    v = DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), v), DirectX::XMVectorReplicate(kPanPiOver2));
    DirectX::XMVECTOR s = DirectX::XMVectorSin(v);
    DirectX::XMVECTOR res = DirectX::XMVectorMax(
        DirectX::XMVectorMultiply(
            DirectX::XMVectorSet(DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s), DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s)),
            DirectX::XMVectorSet(DirectX::XMVectorGetZ(s), DirectX::XMVectorGetZ(s), DirectX::XMVectorGetW(s), DirectX::XMVectorGetW(s))),
        DirectX::g_XMZero);
    out[0] = DirectX::XMVectorGetX(res);
    out[1] = DirectX::XMVectorGetY(res);
    out[2] = DirectX::XMVectorGetZ(res);
    out[3] = DirectX::XMVectorGetW(res);
}

// FUNCTION: KTSL2 0x140440420
void CalcPan4ChSpread(float* out, float x, float y, float spread) {
    if (IsNaNFloat(x) || IsNaNFloat(y) || IsNaNFloat(spread)) {
        out[0] = out[1] = out[2] = out[3] = 0.0f;
        return;
    }
    static const DirectX::XMVECTOR kScale = DirectX::XMVectorSet(-kPanPiOver4, kPanPiOver4, -kPanPiOver4, kPanPiOver4);
    static const DirectX::XMVECTOR kBias  = DirectX::XMVectorSet(kPanPiOver4, kPanPiOver4, kPanPiOver4, kPanPiOver4);
    float xL = x;
    float xR = x;
    if (spread > 0.0f) {
        float s = (spread + 1.0f) * x;
        xL = s + spread;
        if (xL > 1.0f) xL = 1.0f;
        xR = s - spread;
        if (xR < -1.0f) xR = -1.0f;
    }
    DirectX::XMVECTOR v = DirectX::XMVectorSet(xL, xR, y, y);
    v = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(v, kScale), kBias);
    v = DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), v), DirectX::XMVectorReplicate(kPanPiOver2));
    DirectX::XMVECTOR s = DirectX::XMVectorSin(v);
    DirectX::XMVECTOR res = DirectX::XMVectorMax(
        DirectX::XMVectorMultiply(
            DirectX::XMVectorSet(DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s), DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s)),
            DirectX::XMVectorSet(DirectX::XMVectorGetZ(s), DirectX::XMVectorGetZ(s), DirectX::XMVectorGetW(s), DirectX::XMVectorGetW(s))),
        DirectX::g_XMZero);
    out[0] = DirectX::XMVectorGetX(res);
    out[1] = DirectX::XMVectorGetY(res);
    out[2] = DirectX::XMVectorGetZ(res);
    out[3] = DirectX::XMVectorGetW(res);
}

// FUNCTION: KTSL2 0x140440660
void CalcPan51(float* out, float x, float y, float centerLevel) {
    if (IsNaNFloat(x) || IsNaNFloat(y) || IsNaNFloat(centerLevel)) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        out[3] = 0.0f;
        out[4] = 0.0f;
        out[5] = 0.0f;
        return;
    }
    static const DirectX::XMVECTOR kScale = DirectX::XMVectorSet(-kPanPiOver4, kPanPiOver4, -kPanPiOver4, kPanPiOver4);
    static const DirectX::XMVECTOR kBias  = DirectX::XMVectorSet(kPanPiOver4, kPanPiOver4, kPanPiOver4, kPanPiOver4);
    DirectX::XMVECTOR zero = DirectX::XMVectorZero();
    DirectX::XMVECTOR angles = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x, x, y, y), kScale), kBias);
    if (centerLevel <= 0.0f) {
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(zero, angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        float s0 = DirectX::XMVectorGetX(s);
        float s1 = DirectX::XMVectorGetY(s);
        float s2 = DirectX::XMVectorGetZ(s);
        float s3 = DirectX::XMVectorGetW(s);
        DirectX::XMVECTOR res = DirectX::XMVectorMax(
            DirectX::XMVectorMultiply(DirectX::XMVectorSet(s2, s2, s3, s3), DirectX::XMVectorSet(s0, s1, s0, s1)),
            DirectX::g_XMZero);
        out[0] = DirectX::XMVectorGetX(res);
        out[1] = DirectX::XMVectorGetY(res);
        out[2] = 0.0f;
        out[3] = 0.0f;
        out[4] = DirectX::XMVectorGetZ(res);
        out[5] = DirectX::XMVectorGetW(res);
    } else if (centerLevel < 1.0f) {
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(zero, angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        float c2 = centerLevel * 2.0f - 1.0f;
        if (x <= 0.0f) {
            float s2 = DirectX::XMVectorGetZ(s);
            DirectX::XMVECTOR quad = DirectX::XMVectorMultiply(DirectX::XMVectorSet(s2, s2, DirectX::XMVectorGetW(s), DirectX::XMVectorGetW(s)), DirectX::XMVectorSet(DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s), DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s)));
            float x2 = x * 2.0f + 1.0f;
            DirectX::XMVECTOR a2 = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x2, x2, c2, c2), kScale), kBias);
            DirectX::XMVECTOR s2v = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(zero, a2), DirectX::XMVectorReplicate(kPanPiOver2)));
            DirectX::XMVECTOR quadC = DirectX::XMVectorMax(quad, DirectX::g_XMZero);
            float l2 = DirectX::XMVectorGetX(s2v);
            float r2 = DirectX::XMVectorGetY(s2v);
            float coff = DirectX::XMVectorGetZ(s2v);
            float con = DirectX::XMVectorGetW(s2v);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(
                    DirectX::XMVectorSet(coff, coff, con * s2, con * s2),
                    DirectX::XMVectorSet(DirectX::XMVectorGetX(quad), DirectX::XMVectorGetY(quad), l2, r2)),
                DirectX::g_XMZero);
            float vx = DirectX::XMVectorGetX(v);
            float vz = DirectX::XMVectorGetZ(v);
            out[0] = sqrtf(vz * vz + vx * vx);
            out[1] = DirectX::XMVectorGetY(v);
            out[2] = DirectX::XMVectorGetW(v);
            out[3] = 0.0f;
            out[4] = DirectX::XMVectorGetZ(quadC);
            out[5] = DirectX::XMVectorGetW(quadC);
        } else {
            float s2 = DirectX::XMVectorGetZ(s);
            DirectX::XMVECTOR quad = DirectX::XMVectorMultiply(DirectX::XMVectorSet(DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s), DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s)), DirectX::XMVectorSet(s2, s2, DirectX::XMVectorGetW(s), DirectX::XMVectorGetW(s)));
            float x2 = x * 2.0f - 1.0f;
            DirectX::XMVECTOR a2 = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x2, x2, c2, c2), kScale), kBias);
            DirectX::XMVECTOR s2v = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(zero, a2), DirectX::XMVectorReplicate(kPanPiOver2)));
            DirectX::XMVECTOR quadC = DirectX::XMVectorMax(quad, DirectX::g_XMZero);
            float l2 = DirectX::XMVectorGetX(s2v);
            float r2 = DirectX::XMVectorGetY(s2v);
            float coff = DirectX::XMVectorGetZ(s2v);
            float con = DirectX::XMVectorGetW(s2v);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(
                    DirectX::XMVectorSet(coff, coff, con * s2, con * s2),
                    DirectX::XMVectorSet(DirectX::XMVectorGetX(quad), DirectX::XMVectorGetY(quad), l2, r2)),
                DirectX::g_XMZero);
            float vy = DirectX::XMVectorGetY(v);
            float vw = DirectX::XMVectorGetW(v);
            out[0] = DirectX::XMVectorGetX(v);
            out[1] = sqrtf(vw * vw + vy * vy);
            out[2] = DirectX::XMVectorGetZ(v);
            out[3] = 0.0f;
            out[4] = DirectX::XMVectorGetZ(quadC);
            out[5] = DirectX::XMVectorGetW(quadC);
        }
    } else {
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(zero, angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        if (x <= 0.0f) {
            float a = ClampVal(x * kPanPiOver2 + kPanPiOver2, 0.0f, kPanPiOver2);
            float sn = sinf(a);
            float cs = cosf(a);
            DirectX::XMVECTOR res = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(cs, sn, DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s)), DirectX::XMVectorSet(DirectX::XMVectorGetZ(s), DirectX::XMVectorGetZ(s), DirectX::XMVectorGetW(s), DirectX::XMVectorGetW(s))),
                DirectX::g_XMZero);
            out[0] = DirectX::XMVectorGetX(res);
            out[1] = 0.0f;
            out[2] = DirectX::XMVectorGetY(res);
            out[3] = 0.0f;
            out[4] = DirectX::XMVectorGetZ(res);
            out[5] = DirectX::XMVectorGetW(res);
        } else {
            float a = ClampVal(x * kPanPiOver2, 0.0f, kPanPiOver2);
            float sn = sinf(a);
            float cs = cosf(a);
            DirectX::XMVECTOR res = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(cs, sn, DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s)), DirectX::XMVectorSet(DirectX::XMVectorGetZ(s), DirectX::XMVectorGetZ(s), DirectX::XMVectorGetW(s), DirectX::XMVectorGetW(s))),
                DirectX::g_XMZero);
            out[0] = 0.0f;
            out[1] = DirectX::XMVectorGetY(res);
            out[2] = DirectX::XMVectorGetX(res);
            out[3] = 0.0f;
            out[4] = DirectX::XMVectorGetZ(res);
            out[5] = DirectX::XMVectorGetW(res);
        }
    }
}

// FUNCTION: KTSL2 0x140440e40
void CalcPan51Spread(float* out, float x, float y, float centerLevel, float spread) {
    if (IsNaNFloat(x) || IsNaNFloat(y) || IsNaNFloat(centerLevel) || IsNaNFloat(spread)) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        out[3] = 0.0f;
        out[4] = 0.0f;
        out[5] = 0.0f;
        return;
    }
    static const DirectX::XMVECTOR kScale = DirectX::XMVectorSet(-kPanPiOver4, kPanPiOver4, -kPanPiOver4, kPanPiOver4);
    static const DirectX::XMVECTOR kBias  = DirectX::XMVectorSet(kPanPiOver4, kPanPiOver4, kPanPiOver4, kPanPiOver4);
    float xL = x;
    float xR = x;
    if (spread > 0.0f) {
        float s = (spread + 1.0f) * x;
        xL = s + spread;
        if (xL > 1.0f) xL = 1.0f;
        xR = s - spread;
        if (xR < -1.0f) xR = -1.0f;
    }
    DirectX::XMVECTOR angles = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(xL, xR, y, y), kScale), kBias);
    if (centerLevel <= 0.0f) {
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        float s0 = DirectX::XMVectorGetX(s);
        float s1 = DirectX::XMVectorGetY(s);
        float s2 = DirectX::XMVectorGetZ(s);
        float s3 = DirectX::XMVectorGetW(s);
        DirectX::XMVECTOR res = DirectX::XMVectorMax(
            DirectX::XMVectorMultiply(DirectX::XMVectorSet(s0, s1, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
            DirectX::g_XMZero);
        out[0] = DirectX::XMVectorGetX(res);
        out[1] = DirectX::XMVectorGetY(res);
        out[2] = 0.0f;
        out[3] = 0.0f;
        out[4] = DirectX::XMVectorGetZ(res);
        out[5] = DirectX::XMVectorGetW(res);
    } else if (centerLevel < 1.0f) {
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        float c2 = centerLevel * 2.0f - 1.0f;
        if (x <= 0.0f) {
            float s2 = DirectX::XMVectorGetZ(s);
            DirectX::XMVECTOR quad = DirectX::XMVectorMultiply(DirectX::XMVectorSet(DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s), DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s)), DirectX::XMVectorSet(s2, s2, DirectX::XMVectorGetW(s), DirectX::XMVectorGetW(s)));
            float x2 = x * 2.0f + 1.0f;
            DirectX::XMVECTOR a2 = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x2, x2, c2, c2), kScale), kBias);
            DirectX::XMVECTOR s2v = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), a2), DirectX::XMVectorReplicate(kPanPiOver2)));
            DirectX::XMVECTOR quadC = DirectX::XMVectorMax(quad, DirectX::g_XMZero);
            float l2 = DirectX::XMVectorGetX(s2v);
            float r2 = DirectX::XMVectorGetY(s2v);
            float coff = DirectX::XMVectorGetZ(s2v);
            float con = DirectX::XMVectorGetW(s2v);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(
                    DirectX::XMVectorSet(coff, coff, s2 * con, s2 * con),
                    DirectX::XMVectorSet(DirectX::XMVectorGetX(quad), DirectX::XMVectorGetY(quad), l2, r2)),
                DirectX::g_XMZero);
            float vx = DirectX::XMVectorGetX(v);
            float vz = DirectX::XMVectorGetZ(v);
            out[0] = sqrtf(vx * vx + vz * vz);
            out[1] = DirectX::XMVectorGetY(v);
            out[2] = (spread < 1.0f) ? (DirectX::XMVectorGetW(v) * (1.0f - spread)) : 0.0f;
            out[3] = 0.0f;
            out[4] = DirectX::XMVectorGetZ(quadC);
            out[5] = DirectX::XMVectorGetW(quadC);
        } else {
            float s2 = DirectX::XMVectorGetZ(s);
            DirectX::XMVECTOR quad = DirectX::XMVectorMultiply(DirectX::XMVectorSet(DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s), DirectX::XMVectorGetX(s), DirectX::XMVectorGetY(s)), DirectX::XMVectorSet(s2, s2, DirectX::XMVectorGetW(s), DirectX::XMVectorGetW(s)));
            float x2 = x * 2.0f - 1.0f;
            DirectX::XMVECTOR a2 = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x2, x2, c2, c2), kScale), kBias);
            DirectX::XMVECTOR s2v = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), a2), DirectX::XMVectorReplicate(kPanPiOver2)));
            DirectX::XMVECTOR quadC = DirectX::XMVectorMax(quad, DirectX::g_XMZero);
            float l2 = DirectX::XMVectorGetX(s2v);
            float r2 = DirectX::XMVectorGetY(s2v);
            float coff = DirectX::XMVectorGetZ(s2v);
            float con = DirectX::XMVectorGetW(s2v);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(
                    DirectX::XMVectorSet(coff, coff, con * s2, con * s2),
                    DirectX::XMVectorSet(DirectX::XMVectorGetX(quad), DirectX::XMVectorGetY(quad), l2, r2)),
                DirectX::g_XMZero);
            float vy = DirectX::XMVectorGetY(v);
            float vw = DirectX::XMVectorGetW(v);
            out[0] = DirectX::XMVectorGetX(v);
            out[1] = sqrtf(vw * vw + vy * vy);
            out[2] = (spread < 1.0f) ? (DirectX::XMVectorGetZ(v) * (1.0f - spread)) : 0.0f;
            out[3] = 0.0f;
            out[4] = DirectX::XMVectorGetZ(quadC);
            out[5] = DirectX::XMVectorGetW(quadC);
        }
    } else {
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        float s0 = DirectX::XMVectorGetX(s);
        float s1 = DirectX::XMVectorGetY(s);
        float s2 = DirectX::XMVectorGetZ(s);
        float s3 = DirectX::XMVectorGetW(s);
        if (x <= 0.0f) {
            float a = ClampVal(x * kPanPiOver2 + kPanPiOver2, 0.0f, kPanPiOver2);
            float sn = sinf(a);
            float cs = cosf(a);
            DirectX::XMVECTOR res = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(cs, sn, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
                DirectX::g_XMZero);
            float lrScale = sqrtf(s0 * s0 + s1 * s1);
            out[0] = DirectX::XMVectorGetX(res) * lrScale;
            out[1] = 0.0f;
            out[2] = DirectX::XMVectorGetY(res) * lrScale;
            out[3] = 0.0f;
            out[4] = DirectX::XMVectorGetZ(res);
            out[5] = DirectX::XMVectorGetW(res);
        } else {
            float a = ClampVal(x * kPanPiOver2, 0.0f, kPanPiOver2);
            float sn = sinf(a);
            float cs = cosf(a);
            DirectX::XMVECTOR res = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(cs, sn, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
                DirectX::g_XMZero);
            float lrScale = sqrtf(s0 * s0 + s1 * s1);
            out[0] = 0.0f;
            out[1] = DirectX::XMVectorGetY(res) * lrScale;
            out[2] = DirectX::XMVectorGetX(res) * lrScale;
            out[3] = 0.0f;
            out[4] = DirectX::XMVectorGetZ(res);
            out[5] = DirectX::XMVectorGetW(res);
        }
    }
}

static inline float AbsFloat(float v) {
    return (v < 0.0f) ? -v : v;
}

// FUNCTION: KTSL2 0x1404416f0
void CalcPan71(float* out, float x, float y, float centerLevel) {
    if (IsNaNFloat(x) || IsNaNFloat(y) || IsNaNFloat(centerLevel)) {
        out[0] = 0.0f; out[1] = 0.0f; out[2] = 0.0f; out[3] = 0.0f;
        out[4] = 0.0f; out[5] = 0.0f; out[6] = 0.0f; out[7] = 0.0f;
        return;
    }
    static const DirectX::XMVECTOR kScale  = DirectX::XMVectorSet(-kPanPiOver4, kPanPiOver4, -kPanPiOver4, kPanPiOver4);
    static const DirectX::XMVECTOR kBias   = DirectX::XMVectorSet(kPanPiOver4, kPanPiOver4, kPanPiOver4, kPanPiOver4);
    static const DirectX::XMVECTOR kUnused = DirectX::XMVectorSet(0.0f, kPanPiOver2, 0.0f, kPanPiOver2);
    (void)kUnused;
    DirectX::XMVECTOR angles = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x, x, y, y), kScale), kBias);
    DirectX::XMVECTOR halfPiVec = DirectX::XMVectorReplicate(kPanPiOver2);
    if (centerLevel <= 0.0f) {
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), halfPiVec));
        float s0 = DirectX::XMVectorGetX(s);
        float s1 = DirectX::XMVectorGetY(s);
        float s2 = DirectX::XMVectorGetZ(s);
        float s3 = DirectX::XMVectorGetW(s);
        DirectX::XMVECTOR quad = DirectX::XMVectorMax(
            DirectX::XMVectorMultiply(DirectX::XMVectorSet(s2, s2, s3, s3), DirectX::XMVectorSet(s0, s1, s0, s1)),
            DirectX::g_XMZero);
        if (AbsFloat(y) >= AbsFloat(x)) {
            out[0] = DirectX::XMVectorGetX(quad);
            out[1] = DirectX::XMVectorGetY(quad);
            out[2] = 0.0f; out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
            out[6] = DirectX::XMVectorGetZ(quad);
            out[7] = DirectX::XMVectorGetW(quad);
        } else if (x < 0.0f) {
            float d = (y >= 0.0f) ? (-x - y) : (y - x);
            float cs = cosf(d * kPanPiOver4 + kPanPiOver4);
            out[1] = DirectX::XMVectorGetY(quad);
            out[2] = 0.0f; out[3] = 0.0f; out[5] = 0.0f;
            out[7] = DirectX::XMVectorGetW(quad);
            if (y > 0.0f) {
                out[0] = DirectX::XMVectorGetX(quad) * cs * kPanSqrt2;
                out[6] = s1 * s0;
            } else {
                out[0] = s1 * s0;
                out[6] = DirectX::XMVectorGetZ(quad) * cs * kPanSqrt2;
            }
            float rem = s0 * s0 - out[0] * out[0] - out[6] * out[6];
            out[4] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
        } else {
            float d = (y >= 0.0f) ? (x - y) : (x + y);
            float cs = cosf(d * kPanPiOver4 + kPanPiOver4);
            out[0] = DirectX::XMVectorGetX(quad);
            out[2] = 0.0f; out[3] = 0.0f; out[4] = 0.0f;
            out[6] = DirectX::XMVectorGetZ(quad);
            if (y > 0.0f) {
                out[1] = DirectX::XMVectorGetY(quad) * cs * kPanSqrt2;
                out[7] = s1 * s0;
            } else {
                out[1] = s1 * s0;
                out[7] = DirectX::XMVectorGetW(quad) * cs * kPanSqrt2;
            }
            float rem = s1 * s1 - out[1] * out[1] - out[7] * out[7];
            out[5] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
        }
    } else if (centerLevel < 1.0f) {
        float c2 = centerLevel * 2.0f - 1.0f;
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), halfPiVec));
        if (x <= 0.0f) {
            float s0 = DirectX::XMVectorGetX(s);
            float s1 = DirectX::XMVectorGetY(s);
            float s2 = DirectX::XMVectorGetZ(s);
            float s3 = DirectX::XMVectorGetW(s);
            DirectX::XMVECTOR quad = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(s0, s1, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
                DirectX::g_XMZero);
            float x2 = x * 2.0f + 1.0f;
            DirectX::XMVECTOR a2 = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x2, x2, c2, c2), kScale), kBias);
            DirectX::XMVECTOR s2v = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), a2), halfPiVec));
            float l2 = DirectX::XMVectorGetX(s2v);
            float r2 = DirectX::XMVectorGetY(s2v);
            float coff = DirectX::XMVectorGetZ(s2v);
            float con = DirectX::XMVectorGetW(s2v);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(
                    DirectX::XMVectorSet(coff, coff, con * s2, con * s2),
                    DirectX::XMVectorSet(DirectX::XMVectorGetX(quad), DirectX::XMVectorGetY(quad), l2, r2)),
                DirectX::g_XMZero);
            if (AbsFloat(y) >= AbsFloat(x)) {
                float vx = DirectX::XMVectorGetX(v);
                float vz = DirectX::XMVectorGetZ(v);
                out[0] = sqrtf(vz * vz + vx * vx);
                out[1] = DirectX::XMVectorGetY(v);
                out[2] = DirectX::XMVectorGetW(v);
                out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
                out[6] = DirectX::XMVectorGetZ(quad);
                out[7] = DirectX::XMVectorGetW(quad);
            } else {
                float d = (y >= 0.0f) ? (-x - y) : (y - x);
                float cs = cosf(d * kPanPiOver4 + kPanPiOver4);
                float vy = DirectX::XMVectorGetY(v);
                float vw = DirectX::XMVectorGetW(v);
                float qw = DirectX::XMVectorGetW(quad);
                out[1] = vy;
                out[2] = vw;
                out[3] = 0.0f; out[5] = 0.0f;
                out[7] = qw;
                if (y > 0.0f) {
                    float vx = DirectX::XMVectorGetX(v);
                    float vz = DirectX::XMVectorGetZ(v);
                    out[0] = sqrtf(vz * vz + vx * vx) * cs * kPanSqrt2;
                    out[6] = s0 * s1;
                } else {
                    float a = l2 * s1 * con;
                    float b = s0 * s1 * coff;
                    out[0] = sqrtf(a * a + b * b);
                    out[6] = DirectX::XMVectorGetZ(quad) * cs * kPanSqrt2;
                }
                float rem = 1.0f - out[0] * out[0] - vy * vy - vw * vw - out[6] * out[6] - qw * qw;
                out[4] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
            }
        } else {
            float s0 = DirectX::XMVectorGetX(s);
            float s1 = DirectX::XMVectorGetY(s);
            float s2 = DirectX::XMVectorGetZ(s);
            float s3 = DirectX::XMVectorGetW(s);
            DirectX::XMVECTOR quad = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(s0, s1, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
                DirectX::g_XMZero);
            float x2 = x * 2.0f - 1.0f;
            DirectX::XMVECTOR a2 = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x2, x2, c2, c2), kScale), kBias);
            DirectX::XMVECTOR s2v = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), a2), halfPiVec));
            float l2 = DirectX::XMVectorGetX(s2v);
            float r2 = DirectX::XMVectorGetY(s2v);
            float coff = DirectX::XMVectorGetZ(s2v);
            float con = DirectX::XMVectorGetW(s2v);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(
                    DirectX::XMVectorSet(coff, coff, con * s2, con * s2),
                    DirectX::XMVectorSet(DirectX::XMVectorGetX(quad), DirectX::XMVectorGetY(quad), l2, r2)),
                DirectX::g_XMZero);
            if (AbsFloat(y) >= AbsFloat(x)) {
                float vy = DirectX::XMVectorGetY(v);
                float vw = DirectX::XMVectorGetW(v);
                out[0] = DirectX::XMVectorGetX(v);
                out[1] = sqrtf(vw * vw + vy * vy);
                out[2] = DirectX::XMVectorGetZ(v);
                out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
                out[6] = DirectX::XMVectorGetZ(quad);
                out[7] = DirectX::XMVectorGetW(quad);
            } else {
                float d = (y >= 0.0f) ? (x - y) : (x + y);
                float cs = cosf(d * kPanPiOver4 + kPanPiOver4);
                float vx = DirectX::XMVectorGetX(v);
                float vz = DirectX::XMVectorGetZ(v);
                float qz = DirectX::XMVectorGetZ(quad);
                out[0] = vx;
                out[2] = vz;
                out[3] = 0.0f; out[4] = 0.0f;
                out[6] = qz;
                if (y > 0.0f) {
                    float vy = DirectX::XMVectorGetY(v);
                    float vw = DirectX::XMVectorGetW(v);
                    out[1] = sqrtf(vw * vw + vy * vy) * cs * kPanSqrt2;
                    out[7] = s0 * s1;
                } else {
                    float a = s0 * r2 * coff;
                    float b = s0 * s1 * con;
                    out[1] = sqrtf(a * a + b * b);
                    out[7] = DirectX::XMVectorGetW(quad) * cs * kPanSqrt2;
                }
                float rem = 1.0f - vx * vx - out[1] * out[1] - vz * vz - qz * qz - out[7] * out[7];
                out[5] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
            }
        }
    } else {
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), halfPiVec));
        float s0 = DirectX::XMVectorGetX(s);
        float s1 = DirectX::XMVectorGetY(s);
        float s2 = DirectX::XMVectorGetZ(s);
        float s3 = DirectX::XMVectorGetW(s);
        if (x <= 0.0f) {
            float a = ClampVal(x * kPanPiOver2 + kPanPiOver2, 0.0f, kPanPiOver2);
            float cs = cosf(a);
            float sn = sinf(a);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(cs, sn, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
                DirectX::g_XMZero);
            if (AbsFloat(y) >= AbsFloat(x)) {
                out[0] = DirectX::XMVectorGetX(v);
                out[1] = 0.0f;
                out[2] = DirectX::XMVectorGetY(v);
                out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
                out[6] = DirectX::XMVectorGetZ(v);
                out[7] = DirectX::XMVectorGetW(v);
            } else {
                float d = (y >= 0.0f) ? (-x - y) : (y - x);
                float cSide = cosf(d * kPanPiOver4 + kPanPiOver4);
                float vy = DirectX::XMVectorGetY(v);
                float vw = DirectX::XMVectorGetW(v);
                out[1] = 0.0f;
                out[2] = vy;
                out[3] = 0.0f; out[5] = 0.0f;
                out[7] = vw;
                if (y > 0.0f) {
                    out[0] = DirectX::XMVectorGetX(v) * cSide * kPanSqrt2;
                    out[6] = s0 * s1;
                } else {
                    out[0] = s1 * cs;
                    out[6] = DirectX::XMVectorGetZ(v) * cSide * kPanSqrt2;
                }
                float rem = 1.0f - out[0] * out[0] - vy * vy - out[6] * out[6] - vw * vw;
                out[4] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
            }
        } else {
            float a = ClampVal(x * kPanPiOver2, 0.0f, kPanPiOver2);
            float sn = sinf(a);
            float cs = cosf(a);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(cs, sn, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
                DirectX::g_XMZero);
            if (AbsFloat(y) >= AbsFloat(x)) {
                out[0] = 0.0f;
                out[1] = DirectX::XMVectorGetY(v);
                out[2] = DirectX::XMVectorGetX(v);
                out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
                out[6] = DirectX::XMVectorGetZ(v);
                out[7] = DirectX::XMVectorGetW(v);
            } else {
                float d = (y >= 0.0f) ? (x - y) : (x + y);
                float cSide = cosf(d * kPanPiOver4 + kPanPiOver4);
                float vx = DirectX::XMVectorGetX(v);
                float vz = DirectX::XMVectorGetZ(v);
                out[0] = 0.0f;
                out[2] = vx;
                out[3] = 0.0f; out[4] = 0.0f;
                out[6] = vz;
                if (y > 0.0f) {
                    out[1] = DirectX::XMVectorGetY(v) * cSide * kPanSqrt2;
                    out[7] = s0 * s1;
                } else {
                    out[1] = s0 * sn;
                    out[7] = DirectX::XMVectorGetW(v) * cSide * kPanSqrt2;
                }
                float rem = 1.0f - out[1] * out[1] - vx * vx - vz * vz - out[7] * out[7];
                out[5] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
            }
        }
    }
}

// FUNCTION: KTSL2 0x1404426c0
void CalcPan71Spread(float* out, float x, float y, float centerLevel, float spread) {
    if (IsNaNFloat(x) || IsNaNFloat(y) || IsNaNFloat(centerLevel) || IsNaNFloat(spread)) {
        out[0] = 0.0f; out[1] = 0.0f; out[2] = 0.0f; out[3] = 0.0f;
        out[4] = 0.0f; out[5] = 0.0f; out[6] = 0.0f; out[7] = 0.0f;
        return;
    }
    static const DirectX::XMVECTOR kScale = DirectX::XMVectorSet(-kPanPiOver4, kPanPiOver4, -kPanPiOver4, kPanPiOver4);
    static const DirectX::XMVECTOR kBias  = DirectX::XMVectorSet(kPanPiOver4, kPanPiOver4, kPanPiOver4, kPanPiOver4);
    float xL = x;
    float xR = x;
    if (spread > 0.0f) {
        float s = (spread + 1.0f) * x;
        xL = s + spread;
        if (xL > 1.0f) xL = 1.0f;
        xR = s - spread;
        if (xR < -1.0f) xR = -1.0f;
    }
    DirectX::XMVECTOR baseVec = DirectX::XMVectorSet(xL, xR, y, y);
    if (centerLevel <= 0.0f) {
        DirectX::XMVECTOR angles = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(baseVec, kScale), kBias);
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        float s0 = DirectX::XMVectorGetX(s);
        float s1 = DirectX::XMVectorGetY(s);
        float s2 = DirectX::XMVectorGetZ(s);
        float s3 = DirectX::XMVectorGetW(s);
        DirectX::XMVECTOR quad = DirectX::XMVectorMax(
            DirectX::XMVectorMultiply(DirectX::XMVectorSet(s0, s1, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
            DirectX::g_XMZero);
        if (AbsFloat(y) >= AbsFloat(x)) {
            out[0] = DirectX::XMVectorGetX(quad);
            out[1] = DirectX::XMVectorGetY(quad);
            out[2] = 0.0f; out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
            out[6] = DirectX::XMVectorGetZ(quad);
            out[7] = DirectX::XMVectorGetW(quad);
        } else if (x < 0.0f) {
            float d = (y >= 0.0f) ? (-x - y) : (y - x);
            DirectX::XMVECTOR td = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x, x, d, d), kScale), kBias);
            DirectX::XMVECTOR tv = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), td), DirectX::XMVectorReplicate(kPanPiOver2)));
            float t1 = DirectX::XMVectorGetY(tv);
            float t2 = DirectX::XMVectorGetZ(tv);
            out[1] = DirectX::XMVectorGetY(quad);
            out[2] = 0.0f; out[3] = 0.0f; out[5] = 0.0f;
            out[7] = DirectX::XMVectorGetW(quad);
            if (y > 0.0f) {
                out[0] = DirectX::XMVectorGetX(quad) * t2 * kPanSqrt2;
                out[6] = t1 * s0;
            } else {
                out[0] = t1 * s0;
                out[6] = DirectX::XMVectorGetZ(quad) * t2 * kPanSqrt2;
            }
            float rem = s0 * s0 - out[0] * out[0] - out[6] * out[6];
            out[4] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
        } else {
            float d = (y >= 0.0f) ? (x - y) : (x + y);
            DirectX::XMVECTOR td = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x, x, d, d), kScale), kBias);
            DirectX::XMVECTOR tv = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), td), DirectX::XMVectorReplicate(kPanPiOver2)));
            float t0 = DirectX::XMVectorGetX(tv);
            float t2 = DirectX::XMVectorGetZ(tv);
            out[0] = DirectX::XMVectorGetX(quad);
            out[2] = 0.0f; out[3] = 0.0f; out[4] = 0.0f;
            out[6] = DirectX::XMVectorGetZ(quad);
            if (y > 0.0f) {
                out[1] = DirectX::XMVectorGetY(quad) * t2 * kPanSqrt2;
                out[7] = t0 * s1;
            } else {
                out[1] = t0 * s1;
                out[7] = DirectX::XMVectorGetW(quad) * t2 * kPanSqrt2;
            }
            float rem = s1 * s1 - out[1] * out[1] - out[7] * out[7];
            out[5] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
        }
    } else if (centerLevel < 1.0f) {
        DirectX::XMVECTOR angles = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(baseVec, kScale), kBias);
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        float s0 = DirectX::XMVectorGetX(s);
        float s1 = DirectX::XMVectorGetY(s);
        float s2 = DirectX::XMVectorGetZ(s);
        float s3 = DirectX::XMVectorGetW(s);
        DirectX::XMVECTOR quad = DirectX::XMVectorMax(
            DirectX::XMVectorMultiply(DirectX::XMVectorSet(s2, s2, s3, s3), DirectX::XMVectorSet(s0, s1, s0, s1)),
            DirectX::g_XMZero);
        float c2 = centerLevel * 2.0f - 1.0f;
        if (x <= 0.0f) {
            float x2 = x * 2.0f + 1.0f;
            DirectX::XMVECTOR a2 = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x2, x2, c2, c2), kScale), kBias);
            DirectX::XMVECTOR s2v = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), a2), DirectX::XMVectorReplicate(kPanPiOver2)));
            float l2 = DirectX::XMVectorGetX(s2v);
            float r2 = DirectX::XMVectorGetY(s2v);
            float coff = DirectX::XMVectorGetZ(s2v);
            float con = DirectX::XMVectorGetW(s2v);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(
                    DirectX::XMVectorSet(coff, coff, con * s2, con * s2),
                    DirectX::XMVectorSet(DirectX::XMVectorGetX(quad), DirectX::XMVectorGetY(quad), l2, r2)),
                DirectX::g_XMZero);
            float lrSq = s0 * s0 + s1 * s1;
            float lrScale = sqrtf(lrSq);
            if (AbsFloat(y) >= AbsFloat(x)) {
                float vx = DirectX::XMVectorGetX(v);
                float vz = DirectX::XMVectorGetZ(v);
                out[0] = sqrtf(vz * vz * lrSq + vx * vx);
                out[1] = DirectX::XMVectorGetY(v);
                out[2] = DirectX::XMVectorGetW(v) * lrScale;
                out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
                out[6] = DirectX::XMVectorGetZ(quad);
                out[7] = DirectX::XMVectorGetW(quad);
            } else {
                float d = (y >= 0.0f) ? (-x - y) : (y - x);
                float cs = cosf(d * kPanPiOver4 + kPanPiOver4);
                float vy = DirectX::XMVectorGetY(v);
                float vw = DirectX::XMVectorGetW(v) * lrScale;
                float qw = DirectX::XMVectorGetW(quad);
                out[1] = vy;
                out[2] = vw;
                out[3] = 0.0f; out[5] = 0.0f;
                out[7] = qw;
                if (y > 0.0f) {
                    float vx = DirectX::XMVectorGetX(v);
                    float vz = DirectX::XMVectorGetZ(v);
                    out[0] = sqrtf(vz * vz * lrSq + vx * vx) * cs * kPanSqrt2;
                    out[6] = s0 * s1;
                } else {
                    float a = l2 * s1 * con * lrScale;
                    float b = s0 * s1 * coff;
                    out[0] = sqrtf(a * a + b * b);
                    out[6] = DirectX::XMVectorGetZ(quad) * cs * kPanSqrt2;
                }
                float rem = lrSq - out[0] * out[0] - vy * vy - vw * vw - out[6] * out[6] - qw * qw;
                out[4] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
            }
        } else {
            float x2 = x * 2.0f - 1.0f;
            DirectX::XMVECTOR a2 = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x2, x2, c2, c2), kScale), kBias);
            DirectX::XMVECTOR s2v = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), a2), DirectX::XMVectorReplicate(kPanPiOver2)));
            float l2 = DirectX::XMVectorGetX(s2v);
            float r2 = DirectX::XMVectorGetY(s2v);
            float coff = DirectX::XMVectorGetZ(s2v);
            float con = DirectX::XMVectorGetW(s2v);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(
                    DirectX::XMVectorSet(coff, coff, con * s2, con * s2),
                    DirectX::XMVectorSet(DirectX::XMVectorGetX(quad), DirectX::XMVectorGetY(quad), l2, r2)),
                DirectX::g_XMZero);
            float lrSq = s0 * s0 + s1 * s1;
            float lrScale = sqrtf(lrSq);
            if (AbsFloat(y) >= AbsFloat(x)) {
                float vy = DirectX::XMVectorGetY(v);
                float vw = DirectX::XMVectorGetW(v);
                out[0] = DirectX::XMVectorGetX(v);
                out[1] = sqrtf(vw * vw + vy * vy);
                out[2] = (spread < 1.0f) ? (DirectX::XMVectorGetZ(v) * (1.0f - spread)) : 0.0f;
                out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
                out[6] = DirectX::XMVectorGetZ(quad);
                out[7] = DirectX::XMVectorGetW(quad);
            } else {
                float d = (y >= 0.0f) ? (x - y) : (x + y);
                float cs = cosf(d * kPanPiOver4 + kPanPiOver4);
                float vx = DirectX::XMVectorGetX(v);
                float vz = DirectX::XMVectorGetZ(v) * lrScale;
                float qz = DirectX::XMVectorGetZ(quad);
                out[0] = vx;
                out[2] = vz;
                out[3] = 0.0f; out[4] = 0.0f;
                out[6] = qz;
                if (y > 0.0f) {
                    float vy = DirectX::XMVectorGetY(v);
                    float vw = DirectX::XMVectorGetW(v);
                    out[1] = sqrtf(vw * vw * lrSq + vy * vy) * cs * kPanSqrt2;
                    out[7] = s0 * s1;
                } else {
                    float a = s0 * r2 * coff * lrScale;
                    float b = s0 * s1 * con;
                    out[1] = sqrtf(a * a + b * b);
                    out[7] = DirectX::XMVectorGetW(quad) * cs * kPanSqrt2;
                }
                float rem = lrSq - vx * vx - out[1] * out[1] - vz * vz - qz * qz - out[7] * out[7];
                out[5] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
            }
        }
    } else {
        DirectX::XMVECTOR angles = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(baseVec, kScale), kBias);
        DirectX::XMVECTOR s = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), angles), DirectX::XMVectorReplicate(kPanPiOver2)));
        float s0 = DirectX::XMVectorGetX(s);
        float s1 = DirectX::XMVectorGetY(s);
        float s2 = DirectX::XMVectorGetZ(s);
        float s3 = DirectX::XMVectorGetW(s);
        if (x <= 0.0f) {
            float a = ClampVal(x * kPanPiOver2 + kPanPiOver2, 0.0f, kPanPiOver2);
            float cs = cosf(a);
            float sn = sinf(a);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(cs, sn, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
                DirectX::g_XMZero);
            float lrSq = s0 * s0 + s1 * s1;
            float lrScale = sqrtf(lrSq);
            if (AbsFloat(y) >= AbsFloat(x)) {
                out[0] = DirectX::XMVectorGetX(v) * lrScale;
                out[1] = 0.0f;
                out[2] = DirectX::XMVectorGetY(v) * lrScale;
                out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
                out[6] = DirectX::XMVectorGetZ(v);
                out[7] = DirectX::XMVectorGetW(v);
            } else {
                float d = (y >= 0.0f) ? (-x - y) : (y - x);
                DirectX::XMVECTOR td = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x, x, d, d), kScale), kBias);
                DirectX::XMVECTOR tv = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), td), DirectX::XMVectorReplicate(kPanPiOver2)));
                float t1 = DirectX::XMVectorGetY(tv);
                float t2 = DirectX::XMVectorGetZ(tv);
                float vy = DirectX::XMVectorGetY(v) * lrScale;
                float vw = DirectX::XMVectorGetW(v);
                out[1] = 0.0f;
                out[2] = vy;
                out[3] = 0.0f; out[5] = 0.0f;
                out[7] = vw;
                if (y > 0.0f) {
                    out[0] = DirectX::XMVectorGetX(v) * t2 * kPanSqrt2;
                    out[6] = t1 * s0;
                } else {
                    out[0] = t1 * cs * lrScale;
                    out[6] = DirectX::XMVectorGetZ(v) * t2 * kPanSqrt2;
                }
                float rem = lrSq - out[0] * out[0] - vy * vy - out[6] * out[6] - vw * vw;
                out[4] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
            }
        } else {
            float a = ClampVal(x * kPanPiOver2, 0.0f, kPanPiOver2);
            float sn = sinf(a);
            float cs = cosf(a);
            DirectX::XMVECTOR v = DirectX::XMVectorMax(
                DirectX::XMVectorMultiply(DirectX::XMVectorSet(cs, sn, s0, s1), DirectX::XMVectorSet(s2, s2, s3, s3)),
                DirectX::g_XMZero);
            float lrSq = s0 * s0 + s1 * s1;
            float lrScale = sqrtf(lrSq);
            if (AbsFloat(y) >= AbsFloat(x)) {
                out[0] = 0.0f;
                out[1] = DirectX::XMVectorGetY(v) * lrScale;
                out[2] = DirectX::XMVectorGetX(v) * lrScale;
                out[3] = 0.0f; out[4] = 0.0f; out[5] = 0.0f;
                out[6] = DirectX::XMVectorGetZ(v);
                out[7] = DirectX::XMVectorGetW(v);
            } else {
                float d = (y >= 0.0f) ? (x - y) : (x + y);
                DirectX::XMVECTOR td = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(DirectX::XMVectorSet(x, x, d, d), kScale), kBias);
                DirectX::XMVECTOR tv = DirectX::XMVectorSin(DirectX::XMVectorMin(DirectX::XMVectorMax(DirectX::XMVectorZero(), td), DirectX::XMVectorReplicate(kPanPiOver2)));
                float t0 = DirectX::XMVectorGetX(tv);
                float t2 = DirectX::XMVectorGetZ(tv);
                float vx = DirectX::XMVectorGetX(v) * lrScale;
                float vz = DirectX::XMVectorGetZ(v);
                out[0] = 0.0f;
                out[2] = vx;
                out[3] = 0.0f; out[4] = 0.0f;
                out[6] = vz;
                if (y > 0.0f) {
                    out[1] = DirectX::XMVectorGetY(v) * t2 * kPanSqrt2 * lrScale;
                    out[7] = t0 * s1;
                } else {
                    out[1] = t0 * sn * lrScale;
                    out[7] = DirectX::XMVectorGetW(v) * t2 * kPanSqrt2;
                }
                float rem = lrSq - out[1] * out[1] - vx * vx - vz * vz - out[7] * out[7];
                out[5] = (rem > 0.0f) ? sqrtf(rem) : 0.0f;
            }
        }
    }
}

// FUNCTION: KTSL2 0x140443920
void CalcPan71From51ZeroSide(float* out, float x, float y, float centerLevel) {
    CalcPan51(out, x, y, centerLevel);
    out[6] = 0.0f;
    out[7] = 0.0f;
}

// FUNCTION: KTSL2 0x140443940
void CalcPan71From51ZeroSideSpread(float* out, float x, float y, float centerLevel, float spread) {
    CalcPan51Spread(out, x, y, centerLevel, spread);
    out[6] = 0.0f;
    out[7] = 0.0f;
}

// FUNCTION: KTSL2 0x140443970
void CalcPan71From51MoveRear(float* out, float x, float y, float centerLevel) {
    CalcPan51(out, x, y, centerLevel);
    out[6] = out[4];
    out[7] = out[5];
    out[4] = 0.0f;
    out[5] = 0.0f;
}

// FUNCTION: KTSL2 0x1404439a0
void CalcPan71From51MoveRearSpread(float* out, float x, float y, float centerLevel, float spread) {
    CalcPan51Spread(out, x, y, centerLevel, spread);
    out[6] = out[4];
    out[7] = out[5];
    out[4] = 0.0f;
    out[5] = 0.0f;
}

// ----------------------------------------------------------------------------
// 6 DSP Effect Parameter Lerp / Get / Set Classes (0x140443b00 .. 0x1404454ff)
// ----------------------------------------------------------------------------

struct DspWire8005 : public DspWireHeader {
    uint32_t flags;    // +0x10
    float f0;          // +0x14
    float f1;          // +0x18
    float f7;          // +0x1C
    float f2;          // +0x20
    float f3;          // +0x24
    float f4;          // +0x28
    float unused2C;    // +0x2C
    float f5;          // +0x30
    float f6;          // +0x34
};
static_assert(sizeof(DspWire8005) == 0x38, "DspWire8005 size");

struct DspWire8002 : public DspWireHeader {
    uint32_t flags;    // +0x10
    float f0;          // +0x14
    float f1;          // +0x18
    float f5;          // +0x1C
    float f2;          // +0x20
    float f3;          // +0x24
    float f4;          // +0x28
    float pad2C;       // +0x2C
};
static_assert(sizeof(DspWire8002) == 0x30, "DspWire8002 size");

struct DspWire8003 : public DspWireHeader {
    float f0;          // +0x10
    float f1;          // +0x14
};
static_assert(sizeof(DspWire8003) == 0x18, "DspWire8003 size");

struct DspWire4001 : public DspWireHeader {
    DspEffect4001Band band[4]; // +0x10 .. +0x4F
};
static_assert(sizeof(DspWire4001) == 0x50, "DspWire4001 size");

struct DspWire8001 : public DspWireHeader {
    int32_t room;           // +0x10
    int32_t roomHF;         // +0x14
    float decayTime;        // +0x18
    float decayHFRatio;     // +0x1C
    int32_t reflections;    // +0x20
    float reflectionsDelay; // +0x24
    int32_t reverb;         // +0x28
    float reverbDelay;      // +0x2C
    float diffusion;        // +0x30
    float density;          // +0x34
    float hfRef;            // +0x38
    float pad3C;            // +0x3C
};
static_assert(sizeof(DspWire8001) == 0x40, "DspWire8001 size");

struct DspWire8000 : public DspWireHeader {
    DspEffect8000Slot slot[8]; // +0x10 .. +0x4F
};
static_assert(sizeof(DspWire8000) == 0x50, "DspWire8000 size");

// FUNCTION: KTSL2 0x140443b00
int32_t DspParamLerp8005::GetFromEffect(IDspEffect* effect, void* outParams) {
    DspWire8005 wire;
    wire.typeId = 0x8005;
    wire.size = sizeof(DspWire8005);
    wire.reserved = 0;
    wire.flags = 0;
    wire.f0 = 1.0f;
    wire.f1 = 1.0f;
    wire.f7 = 0.0f;
    wire.f2 = 0.0f;
    wire.f3 = 0.0f;
    wire.f4 = 1.0f;
    wire.f5 = 300.0f;
    wire.f6 = 3000.0f;
    int32_t err = effect->GetParam(&wire);
    if (err != 0) {
        return err;
    }
    DspEffect8005Params* out = static_cast<DspEffect8005Params*>(outParams);
    out->p0 = wire.f0;
    out->p1 = wire.f1;
    out->p2 = wire.f2;
    out->p3 = wire.f3;
    out->p4 = wire.f4;
    out->p5 = wire.f5;
    out->p6 = wire.f6;
    out->p7 = wire.f7;
    return 0;
}

// FUNCTION: KTSL2 0x140443c10
int32_t DspParamLerp8002::GetFromEffect(IDspEffect* effect, void* outParams) {
    DspWire8002 wire;
    wire.typeId = 0x8002;
    wire.size = sizeof(DspWire8002);
    wire.reserved = 0;
    wire.flags = 0;
    wire.f0 = 1.0f;
    wire.f1 = 1.0f;
    wire.f5 = 0.0f;
    wire.f2 = 0.0f;
    wire.f3 = 0.0f;
    wire.f4 = 1.0f;
    int32_t err = effect->GetParam(&wire);
    if (err != 0) {
        return err;
    }
    DspEffect8002Params* out = static_cast<DspEffect8002Params*>(outParams);
    out->p0 = wire.f0;
    out->p1 = wire.f1;
    out->p2 = wire.f2;
    out->p3 = wire.f3;
    out->p4 = wire.f4;
    out->p5 = wire.f5;
    out->mode = 0u;
    switch (wire.flags & 0xF000u) {
    case 0x1000u:
        out->mode = 0x10u;
        break;
    case 0x2000u:
        out->mode = 0x20u;
        break;
    default:
        out->mode = 0u;
        break;
    }
    out->extra = 1.0f;
    return 0;
}

// FUNCTION: KTSL2 0x140443d30
int32_t DspParamLerp8003::GetFromEffect(IDspEffect* effect, void* outParams) {
    DspWire8003 wire;
    wire.typeId = 0x8003;
    wire.size = sizeof(DspWire8003);
    wire.reserved = 0;
    wire.f0 = 1.0f;
    wire.f1 = 0.0f;
    int32_t err = effect->GetParam(&wire);
    if (err != 0) {
        return err;
    }
    DspEffect8003Params* out = static_cast<DspEffect8003Params*>(outParams);
    out->p0 = wire.f0;
    out->p1 = wire.f1;
    return 0;
}

// FUNCTION: KTSL2 0x140443db0
int32_t DspParamLerp4001::GetFromEffect(IDspEffect* effect, void* outParams) {
    DspWire4001 wire;
    wire.typeId = 0x4001;
    wire.size = sizeof(DspWire4001);
    wire.reserved = 0;
    for (int i = 0; i < 4; ++i) {
        wire.band[i].type = 0;
        wire.band[i].freq = 1000.0f;
        wire.band[i].q = 1.0f;
        wire.band[i].gain = 1.0f;
    }
    int32_t err = effect->GetParam(&wire);
    if (err != 0) {
        return err;
    }
    DspEffect4001Params* out = static_cast<DspEffect4001Params*>(outParams);
    for (int i = 0; i < 4; ++i) {
        out->band[i].type = wire.band[i].type;
        out->band[i].freq = wire.band[i].freq;
        out->band[i].q = wire.band[i].q;
        out->band[i].gain = wire.band[i].gain;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140443f60
int32_t DspParamLerp8001::GetFromEffect(IDspEffect* effect, void* outParams) {
    DspWire8001 wire;
    wire.typeId = 0x8001;
    wire.size = sizeof(DspWire8001);
    wire.reserved = 0;
    wire.room = -10000;
    wire.roomHF = 0;
    wire.decayTime = 1.0f;
    wire.decayHFRatio = 0.5f;
    wire.reflections = -10000;
    wire.reflectionsDelay = 0.02f;
    wire.reverb = -10000;
    wire.reverbDelay = 0.04f;
    wire.diffusion = 100.0f;
    wire.density = 100.0f;
    wire.hfRef = 5000.0f;
    wire.pad3C = 0.0f;
    int32_t err = effect->GetParam(&wire);
    if (err != 0) {
        return err;
    }
    DspEffect8001Params* out = static_cast<DspEffect8001Params*>(outParams);
    out->room = wire.room;
    out->roomHF = wire.roomHF;
    out->decayTime = wire.decayTime;
    out->decayHFRatio = wire.decayHFRatio;
    out->reflections = wire.reflections;
    out->reflectionsDelay = wire.reflectionsDelay;
    out->reverb = wire.reverb;
    out->reverbDelay = wire.reverbDelay;
    out->diffusion = wire.diffusion;
    out->density = wire.density;
    out->hfRef = wire.hfRef;
    return 0;
}

// FUNCTION: KTSL2 0x140444070
int32_t DspParamLerp8000::GetFromEffect(IDspEffect* effect, void* outParams) {
    DspWire8000 wire;
    wire.typeId = 0x8000;
    wire.size = sizeof(DspWire8000);
    wire.reserved = 0;
    for (int i = 0; i < 8; ++i) {
        wire.slot[i].busId = 0;
        wire.slot[i].sendLevel = 0.0f;
    }
    int32_t err = effect->GetParam(&wire);
    if (err != 0) {
        return err;
    }
    DspEffect8000Params* out = static_cast<DspEffect8000Params*>(outParams);
    for (int i = 0; i < 8; ++i) {
        out->slot[i].busId = wire.slot[i].busId;
        out->slot[i].sendLevel = wire.slot[i].sendLevel;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1404441c0
int32_t DspParamLerp8005::SetToEffect(IDspEffect* effect, const void* inParams) {
    const DspEffect8005Params* in = static_cast<const DspEffect8005Params*>(inParams);
    DspWire8005 wire;
    wire.typeId = 0x8005;
    wire.size = sizeof(DspWire8005);
    wire.reserved = 0;
    wire.flags = 0;
    wire.f0 = in->p0;
    wire.f1 = in->p1;
    wire.f7 = in->p7;
    wire.f2 = in->p2;
    wire.f3 = in->p3;
    wire.f4 = in->p4;
    wire.f5 = in->p5;
    wire.f6 = in->p6;
    return effect->SetParam(&wire);
}

// FUNCTION: KTSL2 0x140444280
int32_t DspParamLerp8002::SetToEffect(IDspEffect* effect, const void* inParams) {
    const DspEffect8002Params* in = static_cast<const DspEffect8002Params*>(inParams);
    uint32_t flags = 0;
    switch (in->mode & 0xFFu) {
    case 0x10u:
        flags = 0x1000u;
        break;
    case 0x20u:
        flags = 0x2000u;
        break;
    default:
        break;
    }
    DspWire8002 wire;
    wire.typeId = 0x8002;
    wire.size = sizeof(DspWire8002);
    wire.reserved = 0;
    wire.flags = flags;
    wire.f0 = in->p0;
    wire.f1 = in->p1;
    wire.f5 = in->p5;
    wire.f2 = in->p2;
    wire.f3 = in->p3;
    wire.f4 = in->p4;
    return effect->SetParam(&wire);
}

// FUNCTION: KTSL2 0x140444350
int32_t DspParamLerp8003::SetToEffect(IDspEffect* effect, const void* inParams) {
    const DspEffect8003Params* in = static_cast<const DspEffect8003Params*>(inParams);
    DspWire8003 wire;
    wire.typeId = 0x8003;
    wire.size = sizeof(DspWire8003);
    wire.reserved = 0;
    wire.f0 = in->p0;
    wire.f1 = in->p1;
    return effect->SetParam(&wire);
}

// FUNCTION: KTSL2 0x1404443b0
int32_t DspParamLerp4001::SetToEffect(IDspEffect* effect, const void* inParams) {
    const DspEffect4001Params* in = static_cast<const DspEffect4001Params*>(inParams);
    DspWire4001 wire;
    wire.typeId = 0x4001;
    wire.size = sizeof(DspWire4001);
    wire.reserved = 0;
    for (int i = 0; i < 4; ++i) {
        DspEffect4001Band& b = wire.band[i];
        const DspEffect4001Band& s = in->band[i];
        float gain = ClampVal(s.gain, 1.0e-5f, 16.0f);
        float q    = ClampVal(s.q, 0.05f, 20.0f);
        float freq = ClampVal(s.freq, 1.0f, 23990.0f);
        b.type = s.type;
        b.freq = freq;
        b.q = q;
        b.gain = gain;
    }
    return effect->SetParam(&wire);
}

// FUNCTION: KTSL2 0x140444670
int32_t DspParamLerp8001::SetToEffect(IDspEffect* effect, const void* inParams) {
    const DspEffect8001Params* in = static_cast<const DspEffect8001Params*>(inParams);
    DspWire8001 wire;
    wire.typeId = 0x8001;
    wire.size = sizeof(DspWire8001);
    wire.reserved = 0;
    wire.room = in->room;
    wire.roomHF = in->roomHF;
    wire.decayTime = in->decayTime;
    wire.decayHFRatio = in->decayHFRatio;
    wire.reflections = in->reflections;
    wire.reflectionsDelay = in->reflectionsDelay;
    wire.reverb = in->reverb;
    wire.reverbDelay = in->reverbDelay;
    wire.diffusion = in->diffusion;
    wire.density = in->density;
    wire.hfRef = in->hfRef;
    wire.pad3C = 0.0f;
    return effect->SetParam(&wire);
}

// FUNCTION: KTSL2 0x140444720
int32_t DspParamLerp8000::SetToEffect(IDspEffect* effect, const void* inParams) {
    const DspEffect8000Params* in = static_cast<const DspEffect8000Params*>(inParams);
    DspWire8000 wire;
    wire.typeId = 0x8000;
    wire.size = sizeof(DspWire8000);
    wire.reserved = 0;
    for (int i = 0; i < 8; ++i) {
        wire.slot[i].busId = in->slot[i].busId;
        wire.slot[i].sendLevel = in->slot[i].sendLevel;
    }
    return effect->SetParam(&wire);
}

// FUNCTION: KTSL2 0x140444850
void DspParamLerp8005::Interpolate() {
    const DspParamDataHeader* hdr = owner->sub->header;
    const DspEffect8005Params* target = reinterpret_cast<const DspEffect8005Params*>(
        reinterpret_cast<const uint8_t*>(hdr) + hdr->dataOffset);
    if (hdr->dataSize >= sizeof(DspEffect8005Params)) {
        if (curStep >= totalSteps) {
            cur = *target;
            return;
        }
        float t = static_cast<float>(curStep) / static_cast<float>(totalSteps);
        cur.p0 = (target->p0 - start.p0) * t + start.p0;
        cur.p1 = (target->p1 - start.p1) * t + start.p1;
        cur.p2 = (target->p2 - start.p2) * t + start.p2;
        cur.p3 = (target->p3 - start.p3) * t + start.p3;
        cur.p4 = (target->p4 - start.p4) * t + start.p4;
        cur.p5 = LogLerpFreq(start.p5, target->p5, t, 1.0f);
        cur.p6 = LogLerpFreq(start.p6, target->p6, t, 1.0f);
        cur.p7 = (target->p7 - start.p7) * t + start.p7;
    } else {
        if (curStep >= totalSteps) {
            cur.p0 = target->p0;
            cur.p1 = target->p1;
            cur.p2 = target->p2;
            cur.p3 = target->p3;
            cur.p4 = target->p4;
            cur.p5 = target->p5;
            cur.p6 = target->p6;
            cur.p7 = 0.0f;
            return;
        }
        float t = static_cast<float>(curStep) / static_cast<float>(totalSteps);
        cur.p0 = (target->p0 - start.p0) * t + start.p0;
        cur.p1 = (target->p1 - start.p1) * t + start.p1;
        cur.p2 = (target->p2 - start.p2) * t + start.p2;
        cur.p3 = (target->p3 - start.p3) * t + start.p3;
        cur.p4 = (target->p4 - start.p4) * t + start.p4;
        cur.p5 = LogLerpFreq(start.p5, target->p5, t, 1.0f);
        cur.p6 = LogLerpFreq(start.p6, target->p6, t, 1.0f);
        cur.p7 = 0.0f;
    }
}

// FUNCTION: KTSL2 0x140444b40
void DspParamLerp8002::Interpolate() {
    const DspParamDataHeader* hdr = owner->sub->header;
    uint32_t total = totalSteps;
    uint32_t sz = hdr->dataSize;
    if (sz >= 0x20u) {
        const DspEffect8002Params* target = reinterpret_cast<const DspEffect8002Params*>(
            reinterpret_cast<const uint8_t*>(hdr) + hdr->dataOffset);
        if (curStep >= total) {
            cur = *target;
            return;
        }
        float t = static_cast<float>(curStep) / static_cast<float>(total);
        cur.p0 = (target->p0 - start.p0) * t + start.p0;
        cur.p1 = (target->p1 - start.p1) * t + start.p1;
        cur.p2 = (target->p2 - start.p2) * t + start.p2;
        cur.p3 = (target->p3 - start.p3) * t + start.p3;
        cur.p4 = (target->p4 - start.p4) * t + start.p4;
        cur.p5 = (target->p5 - start.p5) * t + start.p5;
        cur.mode = target->mode;
        cur.extra = (target->extra - start.extra) * t + start.extra;
    } else if (sz >= 0x18u) {
        const DspEffect8002Params* target = reinterpret_cast<const DspEffect8002Params*>(
            reinterpret_cast<const uint8_t*>(hdr) + hdr->dataOffset);
        if (curStep >= total) {
            memcpy(&cur, target, 0x18);
            cur.mode = 0;
            cur.extra = 1.0f;
            return;
        }
        float t = static_cast<float>(curStep) / static_cast<float>(total);
        cur.p0 = (target->p0 - start.p0) * t + start.p0;
        cur.p1 = (target->p1 - start.p1) * t + start.p1;
        cur.p2 = (target->p2 - start.p2) * t + start.p2;
        cur.p3 = (target->p3 - start.p3) * t + start.p3;
        cur.p4 = (target->p4 - start.p4) * t + start.p4;
        cur.p5 = (target->p5 - start.p5) * t + start.p5;
        cur.mode = 0;
        cur.extra = 1.0f;
    } else {
        const DspEffect8002Params* target = reinterpret_cast<const DspEffect8002Params*>(
            reinterpret_cast<const uint8_t*>(hdr) + hdr->dataOffset);
        if (curStep >= total) {
            memcpy(&cur, target, 0x14);
            cur.p5 = 0.0f;
            cur.mode = 0;
            cur.extra = 1.0f;
            return;
        }
        float t = static_cast<float>(curStep) / static_cast<float>(total);
        cur.p0 = (target->p0 - start.p0) * t + start.p0;
        cur.p1 = (target->p1 - start.p1) * t + start.p1;
        cur.p2 = (target->p2 - start.p2) * t + start.p2;
        cur.p3 = (target->p3 - start.p3) * t + start.p3;
        cur.p4 = (target->p4 - start.p4) * t + start.p4;
        cur.p5 = 0.0f;
        cur.mode = 0;
        cur.extra = 1.0f;
    }
}

// FUNCTION: KTSL2 0x140444e90
void DspParamLerp8003::Interpolate() {
    const DspParamDataHeader* hdr = owner->sub->header;
    const DspEffect8003Params* target = reinterpret_cast<const DspEffect8003Params*>(
        reinterpret_cast<const uint8_t*>(hdr) + hdr->dataOffset);
    if (curStep >= totalSteps) {
        cur = *target;
        return;
    }
    float t = static_cast<float>(curStep) / static_cast<float>(totalSteps);
    cur.p0 = (target->p0 - start.p0) * t + start.p0;
    cur.p1 = (target->p1 - start.p1) * t + start.p1;
}

#pragma inline_depth(0)
// FUNCTION: KTSL2 0x140444f20
void DspParamLerp4001::Interpolate() {
    const DspParamDataHeader* hdr = owner->sub->header;
    const DspEffect4001Params* target = reinterpret_cast<const DspEffect4001Params*>(
        reinterpret_cast<const uint8_t*>(hdr) + hdr->dataOffset);
    if (curStep >= totalSteps) {
        cur = *target;
        return;
    }
    float t = static_cast<float>(curStep) / static_cast<float>(totalSteps);
    for (int i = 0; i < 4; ++i) {
        cur.band[i].type = target->band[i].type;
        cur.band[i].freq = LogLerpFreq(start.band[i].freq, target->band[i].freq, t, 1.0f);
        cur.band[i].q = (target->band[i].q - start.band[i].q) * t + start.band[i].q;
        cur.band[i].gain = (target->band[i].gain - start.band[i].gain) * t + start.band[i].gain;
    }
}
#pragma inline_depth()

// FUNCTION: KTSL2 0x140445080
void DspParamLerp8001::Interpolate() {
    const DspParamDataHeader* hdr = owner->sub->header;
    const DspEffect8001Params* target = reinterpret_cast<const DspEffect8001Params*>(
        reinterpret_cast<const uint8_t*>(hdr) + hdr->dataOffset);
    if (curStep >= totalSteps) {
        cur = *target;
        return;
    }
    float t = static_cast<float>(curStep) / static_cast<float>(totalSteps);
    cur.room = static_cast<int32_t>(LerpMilliBel(static_cast<float>(start.room), static_cast<float>(target->room), t));
    cur.roomHF = static_cast<int32_t>(LerpMilliBel(static_cast<float>(start.roomHF), static_cast<float>(target->roomHF), t));
    cur.decayTime = (target->decayTime - start.decayTime) * t + start.decayTime;
    cur.decayHFRatio = (target->decayHFRatio - start.decayHFRatio) * t + start.decayHFRatio;
    cur.reflections = static_cast<int32_t>(LerpMilliBel(static_cast<float>(start.reflections), static_cast<float>(target->reflections), t));
    cur.reflectionsDelay = (target->reflectionsDelay - start.reflectionsDelay) * t + start.reflectionsDelay;
    cur.reverb = static_cast<int32_t>(LerpMilliBel(static_cast<float>(start.reverb), static_cast<float>(target->reverb), t));
    cur.reverbDelay = (target->reverbDelay - start.reverbDelay) * t + start.reverbDelay;
    cur.diffusion = (target->diffusion - start.diffusion) * t + start.diffusion;
    cur.density = (target->density - start.density) * t + start.density;
    cur.hfRef = LogLerpFreq(start.hfRef, target->hfRef, t, 20.0f);
}

static inline void UpsertAuxSendSlot(DspEffect8000Params& dst, uint32_t busId, float level) {
    int emptyIdx = -1;
    for (uint32_t j = 0; j < 8; ++j) {
        uint32_t id = dst.slot[j].busId;
        if (id == busId) {
            dst.slot[j].sendLevel = level;
            return;
        }
        if (emptyIdx < 0 && id == 0) {
            emptyIdx = static_cast<int>(j);
        }
    }
    if (emptyIdx >= 0) {
        dst.slot[emptyIdx].busId = busId;
        dst.slot[emptyIdx].sendLevel = level;
    }
}

// FUNCTION: KTSL2 0x1404452b0
void DspParamLerp8000::Interpolate() {
    const DspParamDataHeader* hdr = owner->sub->header;
    const DspEffect8000Params* target = reinterpret_cast<const DspEffect8000Params*>(
        reinterpret_cast<const uint8_t*>(hdr) + hdr->dataOffset);
    cur = start;
    if (curStep >= totalSteps) {
        for (uint32_t i = 0; i < 8; ++i) {
            uint32_t busId = target->slot[i].busId;
            if (busId != 0) {
                UpsertAuxSendSlot(cur, busId, target->slot[i].sendLevel);
            }
        }
    } else {
        float t = static_cast<float>(curStep) / static_cast<float>(totalSteps);
        for (uint32_t i = 0; i < 8; ++i) {
            uint32_t busId = target->slot[i].busId;
            if (busId != 0) {
                int foundIdx = -1;
                for (uint32_t j = 0; j < 8; ++j) {
                    if (start.slot[j].busId == busId) {
                        foundIdx = static_cast<int>(j);
                        break;
                    }
                }
                if (foundIdx < 0) {
                    UpsertAuxSendSlot(cur, busId, target->slot[i].sendLevel);
                } else {
                    float level = (target->slot[i].sendLevel - start.slot[foundIdx].sendLevel) * t + start.slot[foundIdx].sendLevel;
                    UpsertAuxSendSlot(cur, busId, level);
                }
            }
        }
    }
}

// ============================================================================
// XAPO Registration Properties (static .data)
// ============================================================================

static XAPO_REGISTRATION_PROPERTIES s_muteXapoRegProps = {
    { 0x9C9D084E, 0xB75A, 0x4079, { 0xB9, 0xF1, 0xCA, 0xD7, 0x03, 0xDD, 0xA3, 0xB3 } },
    L"Ktsl2SilencerAPO",
    L"Copyright (C)2018 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};

static XAPO_REGISTRATION_PROPERTIES s_fourBandEqXapoRegProps = {
    { 0xC547F0BF, 0x9914, 0x4C43, { 0xAC, 0xBF, 0xFF, 0x3B, 0x6B, 0xC1, 0xD5, 0xC7 } },
    L"Ktsl2ParametricEqualizerAPO",
    L"Copyright (C)2014 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};

static XAPO_REGISTRATION_PROPERTIES s_copyBufferXapoRegProps = {
    { 0x9EC5F733, 0x09ED, 0x4D53, { 0x80, 0xF6, 0x4B, 0x75, 0x43, 0x5B, 0x69, 0x97 } },
    L"Ktsl2SidechainBufferAPO",
    L"Copyright (C)2020 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};

static XAPO_REGISTRATION_PROPERTIES s_dynamicsXapoRegProps = {
    { 0x62844ED5, 0xFBB2, 0x406A, { 0x99, 0x62, 0x71, 0x81, 0x73, 0x58, 0x65, 0x88 } },
    L"Ktsl2MSFilterCompressorAPO",
    L"Copyright (C)2017-2020 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};

static XAPO_REGISTRATION_PROPERTIES s_peakHoldXapoRegProps = {
    { 0xDE533F46, 0x2A4B, 0x41E9, { 0xAE, 0xCE, 0x89, 0x56, 0x8A, 0x9C, 0xE0, 0x42 } },
    L"Ktsl2LevelDetectorAPO",
    L"Copyright (C)2014-2019 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};

static XAPO_REGISTRATION_PROPERTIES s_ringCaptureXapoRegProps = {
    { 0x346D1A03, 0x7464, 0x4238, { 0xA3, 0xAE, 0x22, 0x63, 0xE7, 0x03, 0x13, 0xB9 } },
    L"Ktsl2CaptureAPO",
    L"Copyright (C)2015 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};

static XAPO_REGISTRATION_PROPERTIES s_callbackXapoRegProps = {
    { 0xE62FDC6F, 0xCC79, 0x4913, { 0x8C, 0x22, 0xF0, 0xC2, 0xCF, 0xED, 0x0B, 0xE9 } },
    L"Ktsl2UserFxAPO",
    L"Copyright (C)2019 KOEI TECMO GAMES CO., LTD.",
    1, 0,
    0x3F,
    1, 1, 1, 1
};

// ============================================================================
// XAPO 1: MuteXapo (0x140445500 .. 0x14044563f)
// ============================================================================

// FUNCTION: KTSL2 0x140445550
MuteXapo::~MuteXapo() {
}

// FUNCTION: KTSL2 0x140445500
MuteXapo::MuteXapo(volatile uint32_t* pMuteFlag)
    : CXAPOBase(&s_muteXapoRegProps)
    , m_pMuteFlag(pMuteFlag)
{
}

// FUNCTION: KTSL2 0x1404455d0
HRESULT STDMETHODCALLTYPE MuteXapo::LockForProcess(
    UINT32 InputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
    UINT32 OutputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    return CXAPOBase::LockForProcess(
        InputLockedParameterCount, pInputLockedParameters,
        OutputLockedParameterCount, pOutputLockedParameters);
}

// FUNCTION: KTSL2 0x1404455e0
void STDMETHODCALLTYPE MuteXapo::Process(
    UINT32 InputProcessParameterCount,
    const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
    UINT32 OutputProcessParameterCount,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
    BOOL IsEnabled)
{
    (void)InputProcessParameterCount;
    (void)pInputProcessParameters;
    (void)OutputProcessParameterCount;
    if (IsEnabled && *m_pMuteFlag != 0) {
        pOutputProcessParameters[0].BufferFlags = XAPO_BUFFER_SILENT;
        pOutputProcessParameters[0].ValidFrameCount = 0;
    }
}

// FUNCTION: KTSL2 0x140445610
ULONG STDMETHODCALLTYPE MuteXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~MuteXapo();
    }
    return r;
}

// ============================================================================
// Biquad Filter Coefficient Calculators (0x140445640 .. 0x1404469d0)
// ============================================================================

static const float kBiquadMaxFreq = 23990.0f / 48000.0f;
static const float kBiquadTwoPi = 6.2831854820251465f;

// FUNCTION: KTSL2 0x140445640
bool CalcAllPassFilter(FilterParams* out, float freq, float q) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float alpha = sinf(w) / (2.0f * q);
    float a0 = alpha + 1.0f;
    float b0 = (1.0f - alpha) / a0;
    float b1 = (-2.0f * cosf(w)) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b1;
    out->coeff[2] = 1.0f;
    out->coeff[3] = -b1;
    out->coeff[4] = -b0;
    return true;
}

// FUNCTION: KTSL2 0x1404457a0
bool CalcBandPassFilterPeak(FilterParams* out, float freq, float q) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float alpha = sinf(w) / (2.0f * q);
    float a0 = alpha + 1.0f;
    float b0 = (alpha * q) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = 0.0f;
    out->coeff[2] = -b0;
    out->coeff[3] = -((-2.0f * cosf(w)) / a0);
    out->coeff[4] = -((1.0f - alpha) / a0);
    return true;
}

// FUNCTION: KTSL2 0x140445940
bool CalcBandPassFilterZero(FilterParams* out, float freq, float q) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float alpha = sinf(w) / (2.0f * q);
    float a0 = alpha + 1.0f;
    float b0 = alpha / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = 0.0f;
    out->coeff[2] = -b0;
    out->coeff[3] = -((-2.0f * cosf(w)) / a0);
    out->coeff[4] = -((1.0f - alpha) / a0);
    return true;
}

// FUNCTION: KTSL2 0x140445ae0
bool CalcBandPassFilterGain(FilterParams* out, float freq, float gain) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(gain > 0.0f && gain <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float sq = sqrtf(gain);
    float s = sinf(w);
    float t = s / sq;
    float a0 = t + 2.0f;
    float b0 = (s * sq) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = 0.0f;
    out->coeff[2] = -b0;
    out->coeff[3] = -((-4.0f * cosf(w)) / a0);
    out->coeff[4] = -((2.0f - t) / a0);
    return true;
}

// FUNCTION: KTSL2 0x140445c80
bool CalcHighPassFilter2(FilterParams* out, float freq, float q) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float alpha = sinf(w) / (2.0f * q);
    float c = cosf(w);
    float a0 = alpha + 1.0f;
    float b0 = ((c + 1.0f) * 0.5f) / a0;
    float b1 = (-1.0f - c) / a0;
    float a1 = (-2.0f * c) / a0;
    float a2 = (1.0f - alpha) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b1;
    out->coeff[2] = b0;
    out->coeff[3] = -a1;
    out->coeff[4] = -a2;
    return true;
}

// FUNCTION: KTSL2 0x140445e10
bool CalcHighPassFilter1(FilterParams* out, float freq) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float s = sinf(w);
    float c1 = cosf(w) + 1.0f;
    float a0 = c1 + s;
    float b0 = c1 / a0;
    float a1 = (s - c1) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = -b0;
    out->coeff[2] = 0.0f;
    out->coeff[3] = -a1;
    out->coeff[4] = -0.0f;
    return true;
}

// FUNCTION: KTSL2 0x140445f20
bool CalcHighShelfFilter(FilterParams* out, float freq, float q, float gain) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    if (!(gain > 0.0f && gain <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float A = sqrtf(gain);
    float cs = cosf(w);
    float alpha = sinf(w) / (2.0f * q);
    float beta = alpha * (2.0f * sqrtf(A));
    float Ap1 = A + 1.0f;
    float Am1 = A - 1.0f;
    float Am1_cs = Am1 * cs;
    float Ap1_m = Ap1 - Am1_cs;
    float Ap1_p = Am1_cs + Ap1;
    float Ap1_cs = Ap1 * cs;
    float a0 = Ap1_m + beta;
    float b0 = (A * (Ap1_p + beta)) / a0;
    float b1 = ((-2.0f * A) * (Ap1_cs + Am1)) / a0;
    float b2 = (A * (Ap1_p - beta)) / a0;
    float a1 = (2.0f * (Am1 - Ap1_cs)) / a0;
    float a2 = (Ap1_m - beta) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b1;
    out->coeff[2] = b2;
    out->coeff[3] = -a1;
    out->coeff[4] = -a2;
    return true;
}

// FUNCTION: KTSL2 0x140446160
bool CalcLowPassFilter2(FilterParams* out, float freq, float q) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float alpha = sinf(w) / (2.0f * q);
    float c = cosf(w);
    float a0 = alpha + 1.0f;
    float omc = 1.0f - c;
    float b0 = (omc * 0.5f) / a0;
    float b1 = omc / a0;
    float a1 = (-2.0f * c) / a0;
    float a2 = (1.0f - alpha) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b1;
    out->coeff[2] = b0;
    out->coeff[3] = -a1;
    out->coeff[4] = -a2;
    return true;
}

// FUNCTION: KTSL2 0x1404462e0
bool CalcLowPassFilter2Norm(FilterParams* out, float freq, float q) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    float scale;
    if (q > 0.70710677f) {
        scale = 1.0f / sqrtf(sqrtf(q / 0.7f));
    } else {
        scale = 1.0f;
    }
    float w = freq * kBiquadTwoPi;
    float alpha = sinf(w) / (2.0f * q);
    float c = cosf(w);
    float omc = (1.0f - c) * scale;
    float a0 = alpha + 1.0f;
    float b0 = (omc * 0.5f) / a0;
    float b1 = omc / a0;
    float a1 = (-2.0f * c) / a0;
    float a2 = (1.0f - alpha) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b1;
    out->coeff[2] = b0;
    out->coeff[3] = -a1;
    out->coeff[4] = -a2;
    return true;
}

// FUNCTION: KTSL2 0x1404464e0
bool CalcLowPassFilter1(FilterParams* out, float freq) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float s = sinf(w);
    float c1 = cosf(w) + 1.0f;
    float a0 = c1 + s;
    float b0 = s / a0;
    float a1 = (s - c1) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b0;
    out->coeff[2] = 0.0f;
    out->coeff[3] = -a1;
    out->coeff[4] = -0.0f;
    return true;
}

// FUNCTION: KTSL2 0x1404465e0
bool CalcLowShelfFilter(FilterParams* out, float freq, float q, float gain) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    if (!(gain > 0.0f && gain <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float A = sqrtf(gain);
    float cs = cosf(w);
    float alpha = sinf(w) / (2.0f * q);
    float beta = alpha * (2.0f * sqrtf(A));
    float Am1 = A - 1.0f;
    float Ap1 = A + 1.0f;
    float a0 = (Ap1 + Am1 * cs) + beta;
    float b0 = (A * ((Ap1 - Am1 * cs) + beta)) / a0;
    float b1 = ((2.0f * A) * (Am1 - Ap1 * cs)) / a0;
    float b2 = (A * ((Ap1 - Am1 * cs) - beta)) / a0;
    float a1 = (-2.0f * (Am1 + Ap1 * cs)) / a0;
    float a2 = ((Ap1 + Am1 * cs) - beta) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b1;
    out->coeff[2] = b2;
    out->coeff[3] = -a1;
    out->coeff[4] = -a2;
    return true;
}

// FUNCTION: KTSL2 0x140446830
bool CalcNotchFilter(FilterParams* out, float freq, float q) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float alpha = sinf(w) / (2.0f * q);
    float a0 = alpha + 1.0f;
    float b0 = 1.0f / a0;
    float b1 = (-2.0f * cosf(w)) / a0;
    float a2 = (1.0f - alpha) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b1;
    out->coeff[2] = b0;
    out->coeff[3] = -b1;
    out->coeff[4] = -a2;
    return true;
}

// FUNCTION: KTSL2 0x1404469d0
bool CalcPeakingEqFilter(FilterParams* out, float freq, float q, float gain) {
    if (freq > kBiquadMaxFreq && freq <= 0.5f) {
        freq = kBiquadMaxFreq;
    } else if (!(freq > 0.0f && freq < 0.5f)) {
        return false;
    }
    if (!(q >= 0.05f && q <= 20.0f)) {
        return false;
    }
    if (!(gain > 0.0f && gain <= 20.0f)) {
        return false;
    }
    float w = freq * kBiquadTwoPi;
    float A = sqrtf(gain);
    float alpha = sinf(w) / (2.0f * q);
    float alphaOverA = alpha / A;
    float a0 = alphaOverA + 1.0f;
    float b1 = (-2.0f * cosf(w)) / a0;
    float alphaA = alpha * A;
    float b0 = (alphaA + 1.0f) / a0;
    float b2 = (1.0f - alphaA) / a0;
    float a2 = (1.0f - alphaOverA) / a0;
    out->enabled = 1;
    out->coeff[0] = b0;
    out->coeff[1] = b1;
    out->coeff[2] = b2;
    out->coeff[3] = -b1;
    out->coeff[4] = -a2;
    return true;
}

// ============================================================================
// XAPO 2: FourBandEqXapo (0x140446bc0 .. 0x14044718f)
// ============================================================================

// 0x140446c90 is FilterState's empty dtor (ktsl2_stream_thread.h), which m_filters' vector dtor calls

// FUNCTION: KTSL2 0x140446ca0
FourBandEqXapo::~FourBandEqXapo() {
}

// FUNCTION: KTSL2 0x140446bc0
FourBandEqXapo::FourBandEqXapo()
    : CXAPOParametersBase(&s_fourBandEqXapoRegProps, (BYTE*)m_paramBlocks, sizeof(FourBandEqParams), FALSE)
    , m_processFn(NULL)
{
    memset(m_paramBlocks, 0, sizeof(m_paramBlocks));
}

// FUNCTION: KTSL2 0x140446db0
HRESULT STDMETHODCALLTYPE FourBandEqXapo::LockForProcess(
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
        case 1:
            m_processFn = FilterProcessCh1;
            break;
        case 2:
            m_processFn = FilterProcessCh2;
            break;
        case 4:
            m_processFn = FilterProcessCh4;
            break;
        case 6:
            m_processFn = FilterProcessCh6;
            break;
        case 8:
            m_processFn = FilterProcessCh8;
            break;
        case 12:
            m_processFn = FilterProcessCh12;
            break;
        default:
            break;
        }
    }
    return hr;
}

// FUNCTION: KTSL2 0x140446ee0
void STDMETHODCALLTYPE FourBandEqXapo::Process(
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
        for (int i = 0; i < 4; ++i) {
            memset(m_filters[i].history, 0, sizeof(m_filters[i].history));
        }
        return;
    }

    FourBandEqParams params = *(const FourBandEqParams*)BeginProcess();
    for (int i = 0; i < 4; ++i) {
        memcpy(&m_filters[i].params, &params.band[i], sizeof(FilterParams));
    }

    if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID) {
        if (m_processFn != NULL) {
            for (int i = 0; i < 4; ++i) {
                if (params.band[i].enabled != 0) {
                    m_processFn(&m_filters[i], (float*)pInputProcessParameters[0].pBuffer, pInputProcessParameters[0].ValidFrameCount);
                }
            }
        } else if (m_wfx.nChannels <= 12) {
            for (int i = 0; i < 4; ++i) {
                if (params.band[i].enabled != 0) {
                    FilterProcessChN(&m_filters[i], m_wfx.nChannels, (float*)pInputProcessParameters[0].pBuffer, pInputProcessParameters[0].ValidFrameCount);
                }
            }
        }
    } else {
        for (int i = 0; i < 4; ++i) {
            memset(m_filters[i].history, 0, sizeof(m_filters[i].history));
        }
    }
    EndProcess();
}

// FUNCTION: KTSL2 0x140447150
ULONG STDMETHODCALLTYPE FourBandEqXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~FourBandEqXapo();
    }
    return r;
}

// ============================================================================
// XAPO 3: CopyBufferXapo (0x140447190 .. 0x14044735f)
// ============================================================================

// FUNCTION: KTSL2 0x140447190
CopyBufferXapo::CopyBufferXapo(void* pDstBuf)
    : CXAPOBase(&s_copyBufferXapoRegProps)
    , m_pDstBuf(pDstBuf)
{
}

// FUNCTION: KTSL2 0x140447260
HRESULT STDMETHODCALLTYPE CopyBufferXapo::LockForProcess(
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

// FUNCTION: KTSL2 0x1404472b0
void STDMETHODCALLTYPE CopyBufferXapo::Process(
    UINT32 InputProcessParameterCount,
    const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
    UINT32 OutputProcessParameterCount,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
    BOOL IsEnabled)
{
    (void)InputProcessParameterCount;
    (void)OutputProcessParameterCount;
    if (IsEnabled && m_pDstBuf != NULL) {
        uint32_t bytes = m_wfx.nChannels * pInputProcessParameters[0].ValidFrameCount * sizeof(float);
        if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID) {
            memcpy(m_pDstBuf, pInputProcessParameters[0].pBuffer, bytes);
        } else {
            memset(m_pDstBuf, 0, bytes);
        }
        pOutputProcessParameters[0].BufferFlags = XAPO_BUFFER_SILENT;
    }
}

// FUNCTION: KTSL2 0x140447330
ULONG STDMETHODCALLTYPE CopyBufferXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~CopyBufferXapo();
    }
    return r;
}

// ============================================================================
// XAPO 4: DynamicsXapo (0x140447360 .. 0x14044baaf)
// ============================================================================

static const float kLn10Over20 = 0.115129254758358f;

void UpdateSlidingMin(const float* ringBuf, uint32_t newIdx, uint32_t startIdx, uint32_t* pAge, float* pMinVal, uint32_t windowLen, uint32_t ringCapacity);

// FUNCTION: KTSL2 0x140447910
void DualBiquadBlendMono(float* buf, uint32_t frames, const FilterParams* fA, const FilterParams* fB, MonoBiquadHist* hA, MonoBiquadHist* hB, float dryGain) {
    float a0 = fA->coeff[0], a1 = fA->coeff[1], a2 = fA->coeff[2], a3 = fA->coeff[3], a4 = fA->coeff[4];
    float ax1 = hA->x[0], ax2 = hA->x[1], ay1 = hA->y[0], ay2 = hA->y[1];
    float b0 = fB->coeff[0], b1 = fB->coeff[1], b2 = fB->coeff[2], b3 = fB->coeff[3], b4 = fB->coeff[4];
    float bx1 = hB->x[0], bx2 = hB->x[1], by1 = hB->y[0], by2 = hB->y[1];

    for (uint32_t i = 0; i < frames; ++i) {
        float x0 = *buf;
        float ya = x0 * a0 + ax1 * a1 + ax2 * a2 + ay1 * a3 + ay2 * a4;
        ax2 = ax1; ax1 = x0;
        ay2 = ay1; ay1 = ya;

        float yb = x0 * b0 + bx1 * b1 + bx2 * b2 + by1 * b3 + by2 * b4;
        bx2 = bx1; bx1 = x0;
        by2 = by1; by1 = yb;

        *buf++ = x0 * dryGain + (ya + yb) * (1.0f - dryGain);
    }

    hA->x[0] = ax1; hA->x[1] = ax2; hA->y[0] = ay1; hA->y[1] = ay2;
    hB->x[0] = bx1; hB->x[1] = bx2; hB->y[0] = by1; hB->y[1] = by2;
}

// FUNCTION: KTSL2 0x140448010
void UpdateAttackSlope(float* pSlope, float* pTargetGain, const float* gainRing, uint32_t* pPeakIdx, float curGain, uint32_t* pWriteIdx, uint32_t* pReadIdx, bool* pInAttack, uint32_t lookaheadLen, uint32_t ringCap) {
    float slope = *pSlope;
    float target = *pTargetGain;
    uint32_t peakIdx = *pPeakIdx;
    uint32_t writeIdx = *pWriteIdx;
    uint32_t readIdx = *pReadIdx;
    bool inAttack = *pInAttack;

    bool needRescan = false;
    uint32_t idx;
    if (inAttack) {
        uint32_t dist = (readIdx <= peakIdx) ? (peakIdx - readIdx) : (peakIdx - readIdx + ringCap);
        idx = peakIdx;
        if (dist != 0) {
            float g = gainRing[writeIdx];
            float newSlope = (g - curGain) / (float)lookaheadLen;
            if (newSlope < slope) {
                slope = newSlope;
                target = g;
            }
        } else {
            needRescan = true;
        }
    } else {
        idx = readIdx;
        inAttack = true;
        needRescan = true;
    }

    if (needRescan) {
        slope = 0.0f;
        target = curGain;
        float proj = curGain;
        peakIdx = idx + lookaheadLen;
        if (peakIdx > ringCap) {
            peakIdx = idx - ringCap + lookaheadLen;
        }
        ++idx;
        idx = (idx < ringCap) ? idx : 0;
        for (uint32_t step = 1; step < lookaheadLen; ++step) {
            proj += slope;
            float g = gainRing[idx];
            if (g < proj) {
                slope = (g - curGain) / (float)step;
                target = g;
                peakIdx = idx;
                proj = g;
            }
            ++idx;
            idx = (idx < ringCap) ? idx : 0;
        }
    }

    *pSlope = slope;
    *pTargetGain = target;
    *pPeakIdx = peakIdx;
    *pWriteIdx = writeIdx;
    *pReadIdx = readIdx;
    *pInAttack = inAttack;
}

// FUNCTION: KTSL2 0x140448330
uint32_t DynamicsXapo::CalcWorkBufSize(bool enableLookahead, bool enableMidSide, uint32_t channels, uint32_t sampleRate) {
    uint32_t total = 0;
    if (enableLookahead) {
        uint32_t laFrames = (sampleRate * 20) / 1000;
        total = ((laFrames * (channels + 1) * sizeof(float)) + 15) & ~15u;
    }
    if (enableMidSide) {
        uint32_t maxFrames = GetMaxBlockFrames(sampleRate);
        total += ((maxFrames * channels * sizeof(float)) + 15) & ~15u;
    }
    return (total != 0) ? (total + 16) : 0;
}

// FUNCTION: KTSL2 0x140447360
DynamicsXapo::DynamicsXapo(bool enableLookahead, bool enableMidSide, void* workBuf, uint32_t workBufSize, const float* sidechainBuf, float* outGainPtr)
    : CXAPOParametersBase(&s_dynamicsXapoRegProps, (BYTE*)m_paramBlocks, sizeof(DynamicsParams), FALSE)
    , m_workBuf(workBuf)
    , m_workBufSize(workBufSize)
    , m_sidechainBuf(sidechainBuf)
    , m_outGainPtr(outGainPtr)
    , m_msWorkBuf(NULL)
    , m_envGain(1.0f)
    , m_curGain(1.0f)
    , m_lookaheadBuf(NULL)
    , m_lookaheadCapacity(0)
    , m_targetGain(1.0f)
    , m_gainSlope(0.0f)
    , m_ringPos(0)
    , m_inAttack(false)
    , m_activeMode(0)
    , m_enableLookahead(enableLookahead)
    , m_enableMidSide(enableMidSide)
{
    memset(m_paramBlocks, 0, sizeof(m_paramBlocks));
    memset(m_filterHist, 0, sizeof(m_filterHist));
}

// FUNCTION: KTSL2 0x140447550
void DynamicsXapo::FilterMidSide2Ch(const FilterParams* fA, const FilterParams* fB, uint32_t frames, float gain) {
    DualBiquadBlendMono(m_msWorkBuf, frames, fA, fB, &m_filterHist[0][0], &m_filterHist[0][1], gain);
}

// FUNCTION: KTSL2 0x1404475b0
void DynamicsXapo::FilterMidSide6Ch(const FilterParams* fA, const FilterParams* fB, uint32_t frames, float gain) {
    float* p = m_msWorkBuf;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[0][0], &m_filterHist[0][1], gain);
    p += m_maxFrameCount * 2;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[1][0], &m_filterHist[1][1], gain);
    p += m_maxFrameCount;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[2][0], &m_filterHist[2][1], gain);
    p += m_maxFrameCount;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[3][0], &m_filterHist[3][1], gain);
}

// FUNCTION: KTSL2 0x140447740
void DynamicsXapo::FilterMidSide8Ch(const FilterParams* fA, const FilterParams* fB, uint32_t frames, float gain) {
    float* p = m_msWorkBuf;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[0][0], &m_filterHist[0][1], gain);
    p += m_maxFrameCount * 2;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[1][0], &m_filterHist[1][1], gain);
    p += m_maxFrameCount;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[2][0], &m_filterHist[2][1], gain);
    p += m_maxFrameCount;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[3][0], &m_filterHist[3][1], gain);
    p += m_maxFrameCount * 2;
    DualBiquadBlendMono(p, frames, fA, fB, &m_filterHist[4][0], &m_filterHist[4][1], gain);
}

// FUNCTION: KTSL2 0x1404483c0
HRESULT STDMETHODCALLTYPE DynamicsXapo::LockForProcess(
    UINT32 InputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
    UINT32 OutputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    HRESULT hr = CXAPOBase::LockForProcess(
        InputLockedParameterCount, pInputLockedParameters,
        OutputLockedParameterCount, pOutputLockedParameters);
    if (SUCCEEDED(hr)) {
        m_maxFrameCount = pInputLockedParameters[0].MaxFrameCount;
        m_wfx = *pInputLockedParameters[0].pFormat;
        uint32_t needed = CalcWorkBufSize(m_enableLookahead, m_enableMidSide, m_wfx.nChannels, m_wfx.nSamplesPerSec);
        if (m_workBufSize < needed) {
            m_enableLookahead = false;
            m_enableMidSide = false;
        }
        if (m_enableMidSide) {
            switch (m_wfx.nChannels) {
            case 2:
            case 6:
            case 8:
                break;
            default:
                m_enableMidSide = false;
                break;
            }
        }
        uintptr_t ptr = (uintptr_t)m_workBuf;
        if (ptr != 0) {
            ptr = (ptr + 15) & ~(uintptr_t)15;
        }
        if (m_enableLookahead) {
            uint32_t laFrames = (m_wfx.nSamplesPerSec * 20) / 1000;
            uint32_t totalBytes = laFrames * (m_wfx.nChannels + 1) * sizeof(float);
            m_lookaheadBuf = (float*)ptr;
            m_lookaheadCapacity = laFrames;
            ptr += (totalBytes + 15) & ~15u;
            float* pGain = m_lookaheadBuf;
            for (uint32_t i = 0; i < m_lookaheadCapacity; ++i) {
                *pGain++ = 1.0f;
            }
            memset(pGain, 0, totalBytes - (size_t)m_lookaheadCapacity * sizeof(float));
        }
        if (m_enableMidSide) {
            m_msWorkBuf = (float*)ptr;
        }
    }
    return hr;
}

// FUNCTION: KTSL2 0x140448580
void DynamicsXapo::DecodeMidSide2Ch(float* out, uint32_t frames) {
    float* pM = m_msWorkBuf;
    float* pS = pM + m_maxFrameCount;
    while (frames > 0) {
        float m = *pM++;
        float s = *pS++;
        out[0] = (s + m) * 0.5f;
        out[1] = (m - s) * 0.5f;
        out += 2;
        frames--;
    }
}

// FUNCTION: KTSL2 0x1404486f0
void DynamicsXapo::DecodeMidSide6Ch(float* out, uint32_t frames) {
    uint32_t stride = m_maxFrameCount;
    float* p0 = m_msWorkBuf;
    float* p1 = p0 + stride;
    float* p2 = p1 + stride;
    float* p3 = p2 + stride;
    float* p4 = p3 + stride;
    float* p5 = p4 + stride;
    while (frames > 0) {
        float m0 = *p0++;
        float s0 = *p1++;
        *out++ = (s0 + m0) * 0.5f;
        *out++ = (m0 - s0) * 0.5f;
        *out++ = *p2++;
        *out++ = *p3++;
        float m1 = *p4++;
        float s1 = *p5++;
        *out++ = (s1 + m1) * 0.5f;
        *out++ = (m1 - s1) * 0.5f;
        frames--;
    }
}

// FUNCTION: KTSL2 0x140448a00
void DynamicsXapo::DecodeMidSide8Ch(float* out, uint32_t frames) {
    uint32_t stride = m_maxFrameCount;
    float* p0 = m_msWorkBuf;
    float* p1 = p0 + stride;
    float* p2 = p1 + stride;
    float* p3 = p2 + stride;
    float* p4 = p3 + stride;
    float* p5 = p4 + stride;
    float* p6 = p5 + stride;
    float* p7 = p6 + stride;
    while (frames > 0) {
        float m0 = *p0++;
        float s0 = *p1++;
        *out++ = (s0 + m0) * 0.5f;
        *out++ = (m0 - s0) * 0.5f;
        *out++ = *p2++;
        *out++ = *p3++;
        float m1 = *p4++;
        float s1 = *p5++;
        *out++ = (s1 + m1) * 0.5f;
        *out++ = (m1 - s1) * 0.5f;
        float m2 = *p6++;
        float s2 = *p7++;
        *out++ = (s2 + m2) * 0.5f;
        *out++ = (m2 - s2) * 0.5f;
        frames--;
    }
}

// FUNCTION: KTSL2 0x140448e40
void DynamicsXapo::EncodeMidSide2Ch(const float* in, uint32_t frames) {
    float* pM = m_msWorkBuf;
    float* pS = pM + m_maxFrameCount;
    while (frames > 0) {
        float l = in[0];
        float r = in[1];
        *pM++ = r + l;
        *pS++ = l - r;
        in += 2;
        frames--;
    }
}

// FUNCTION: KTSL2 0x140448f80
void DynamicsXapo::EncodeMidSide6Ch(const float* in, uint32_t frames) {
    uint32_t stride = m_maxFrameCount;
    float* p0 = m_msWorkBuf;
    float* p1 = p0 + stride;
    float* p2 = p1 + stride;
    float* p3 = p2 + stride;
    float* p4 = p3 + stride;
    float* p5 = p4 + stride;
    while (frames > 0) {
        float l0 = *in++;
        float r0 = *in++;
        *p0++ = r0 + l0;
        *p1++ = l0 - r0;
        *p2++ = *in++;
        *p3++ = *in++;
        float l1 = *in++;
        float r1 = *in++;
        *p4++ = r1 + l1;
        *p5++ = l1 - r1;
        frames--;
    }
}

// FUNCTION: KTSL2 0x140449220
void DynamicsXapo::EncodeMidSide8Ch(const float* in, uint32_t frames) {
    uint32_t stride = m_maxFrameCount;
    float* p0 = m_msWorkBuf;
    float* p1 = p0 + stride;
    float* p2 = p1 + stride;
    float* p3 = p2 + stride;
    float* p4 = p3 + stride;
    float* p5 = p4 + stride;
    float* p6 = p5 + stride;
    float* p7 = p6 + stride;
    while (frames > 0) {
        float l0 = *in++;
        float r0 = *in++;
        *p0++ = r0 + l0;
        *p1++ = l0 - r0;
        *p2++ = *in++;
        *p3++ = *in++;
        float l1 = *in++;
        float r1 = *in++;
        *p4++ = r1 + l1;
        *p5++ = l1 - r1;
        float l2 = *in++;
        float r2 = *in++;
        *p6++ = r2 + l2;
        *p7++ = l2 - r2;
        frames--;
    }
}

// FUNCTION: KTSL2 0x140449f50
void DynamicsXapo::ProcessLookahead1(uint32_t channels, uint32_t frames, uint32_t sampleRate, const float* sidechain, float* buf, const DynamicsParams* params, BOOL isEnabled) {
    uint32_t ringCap = m_lookaheadCapacity;
    float invRatio = params->invRatio;
    float thresh = params->threshold;
    uint32_t attackSamples = (uint32_t)((float)sampleRate * params->attackSec);
    if (attackSamples < 1) {
        attackSamples = 1;
    } else if (attackSamples > ringCap) {
        attackSamples = ringCap;
    }
    uint32_t releaseSamples = (uint32_t)((float)sampleRate * params->releaseSec);
    uint32_t writeIdx = m_ringPos;
    float makeup = params->makeupGain;
    float targetGain = m_targetGain;
    float gainSlope = m_gainSlope;
    float kneeDb = params->kneeDb;
    float curGain = m_curGain;
    uint32_t readIdx = (writeIdx < attackSamples - 1) ? (ringCap + 1 + writeIdx - attackSamples) : (writeIdx - attackSamples + 1);
    uint32_t peakIdx = readIdx;
    bool inAttack = m_inAttack;
    bool attackFlag = inAttack;

    float kneeLowDb;
    float kneeLow;
    float kneeHigh;
    float kneeSlope;
    if (kneeDb > 0.0f) {
        float threshDb = (thresh > 1e-5f) ? (20.0f * log10f(thresh)) : -100.0f;
        float halfKnee = kneeDb * 0.5f;
        kneeLowDb = threshDb - halfKnee;
        kneeLow = expf(kneeLowDb * kLn10Over20);
        kneeHigh = expf((threshDb + halfKnee) * kLn10Over20);
        kneeSlope = (invRatio - 1.0f) / kneeDb;
    } else {
        kneeLowDb = (thresh > 1e-5f) ? (20.0f * log10f(thresh)) : -100.0f;
        kneeLow = thresh;
        kneeHigh = thresh;
        kneeSlope = 0.0f;
    }

    float* gainRing = m_lookaheadBuf;
    float* sampleRing = gainRing + ringCap;
    float* out = buf;
    const float* in = buf;
    const float* sc = sidechain;

    if (!isEnabled) {
        for (uint32_t f = 0; f < frames; ++f) {
            float* dst = sampleRing + writeIdx * channels;
            float peak = 0.0f;
            for (uint32_t c = 0; c < channels; ++c) {
                *dst++ = *in++;
                float a = (float)fabs((double)*sc++);
                if (a > peak) {
                    peak = a;
                }
            }
            if (peak < kneeLow) {
                gainRing[writeIdx] = 1.0f;
            } else if (peak < kneeHigh) {
                float d = 20.0f * log10f(peak) - kneeLowDb;
                float t = expf((d * 0.5f + kneeLowDb) * kLn10Over20);
                gainRing[writeIdx] = ((d * kneeSlope + 1.0f) * (peak - t) + t) / peak;
            } else {
                gainRing[writeIdx] = ((peak - thresh) * invRatio + thresh) / peak;
            }
            const float* src = sampleRing + readIdx * channels;
            for (uint32_t c = 0; c < channels; ++c) {
                *out++ = *src++;
            }
            ++writeIdx;
            writeIdx = (writeIdx < ringCap) ? writeIdx : 0;
            ++readIdx;
            readIdx = (readIdx < ringCap) ? readIdx : 0;
        }
        inAttack = false;
        attackFlag = false;
        targetGain = 1.0f;
        curGain = 1.0f;
        gainSlope = 0.0f;
    } else {
        uint32_t activeRemain = 0;
        for (uint32_t f = 0; f < frames; ++f) {
            float* dst = sampleRing + writeIdx * channels;
            float peak = 0.0f;
            for (uint32_t c = 0; c < channels; ++c) {
                *dst++ = *in++;
                float a = (float)fabs((double)*sc++);
                if (a > peak) {
                    peak = a;
                }
            }
            if (peak < kneeLow) {
                gainRing[writeIdx] = 1.0f;
            } else if (peak < kneeHigh) {
                float d = 20.0f * log10f(peak) - kneeLowDb;
                float t = expf((d * 0.5f + kneeLowDb) * kLn10Over20);
                gainRing[writeIdx] = ((d * kneeSlope + 1.0f) * (peak - t) + t) / peak;
            } else {
                gainRing[writeIdx] = ((peak - thresh) * invRatio + thresh) / peak;
            }

            bool hasActive = false;
            if (inAttack) {
                if (activeRemain != 0) {
                    --activeRemain;
                    hasActive = true;
                } else {
                    uint32_t idx = readIdx;
                    for (uint32_t k = 0; k < attackSamples; ++k) {
                        if (gainRing[idx] < 1.0f) {
                            hasActive = true;
                            activeRemain = k;
                            break;
                        }
                        ++idx;
                        if (idx >= ringCap) {
                            idx = 0;
                        }
                    }
                }
            } else {
                if (gainRing[writeIdx] < 1.0f) {
                    hasActive = true;
                }
                activeRemain = 0;
            }

            if (hasActive) {
                if (f == 0) {
                    attackFlag = false;
                }
                UpdateAttackSlope(&gainSlope, &targetGain, gainRing, &peakIdx, curGain, &writeIdx, &readIdx, &attackFlag, attackSamples, ringCap);
                curGain += gainSlope;
                inAttack = attackFlag;
                if (curGain <= targetGain) {
                    gainSlope = 0.0f;
                    curGain = targetGain;
                }
            } else {
                if (inAttack) {
                    targetGain = 1.0f;
                    inAttack = false;
                    attackFlag = false;
                    gainSlope = (1.0f - curGain) / (float)releaseSamples;
                }
                curGain += gainSlope;
                if (curGain >= targetGain) {
                    gainSlope = 0.0f;
                    curGain = targetGain;
                }
            }

            float g = curGain * makeup;
            const float* src = sampleRing + readIdx * channels;
            for (uint32_t c = 0; c < channels; ++c) {
                *out++ = *src++ * g;
            }
            ++writeIdx;
            writeIdx = (writeIdx < ringCap) ? writeIdx : 0;
            ++readIdx;
            readIdx = (readIdx < ringCap) ? readIdx : 0;
        }
    }

    m_targetGain = targetGain;
    m_gainSlope = gainSlope;
    m_ringPos = writeIdx;
    m_curGain = curGain;
    m_inAttack = inAttack;
    if (m_outGainPtr != NULL) {
        *m_outGainPtr = curGain * makeup;
    }
}

// FUNCTION: KTSL2 0x14044acb0
void DynamicsXapo::ProcessLookahead2(uint32_t channels, uint32_t frames, uint32_t sampleRate, const float* sidechain, float* buf, const DynamicsParams* params, BOOL isEnabled) {
    uint32_t ringCap = m_lookaheadCapacity;
    float invRatio = params->invRatio;
    float thresh = params->threshold;
    uint32_t attackSamples = (uint32_t)((float)sampleRate * params->attackSec);
    if (attackSamples < 1) {
        attackSamples = 1;
    } else if (attackSamples > ringCap) {
        attackSamples = ringCap;
    }
    float invRelease = 1.0f / ((float)sampleRate * params->releaseSec);
    uint32_t writeIdx = m_ringPos;
    float makeup = params->makeupGain;
    float targetGain = m_targetGain;
    float gainSlope = m_gainSlope;
    float kneeDb = params->kneeDb;
    float curGain = m_curGain;
    uint32_t readIdx = (writeIdx < attackSamples - 1) ? (ringCap + 1 + writeIdx - attackSamples) : (writeIdx - attackSamples + 1);
    uint32_t peakIdx = readIdx;
    bool inAttack = m_inAttack;

    float kneeLowDb;
    float kneeLow;
    float kneeHigh;
    float kneeSlope;
    if (kneeDb > 0.0f) {
        float threshDb = (thresh > 1e-5f) ? (20.0f * log10f(thresh)) : -100.0f;
        float halfKnee = kneeDb * 0.5f;
        kneeLowDb = threshDb - halfKnee;
        kneeLow = expf(kneeLowDb * kLn10Over20);
        kneeHigh = expf((threshDb + halfKnee) * kLn10Over20);
        kneeSlope = (invRatio - 1.0f) / kneeDb;
    } else {
        kneeLowDb = (thresh > 1e-5f) ? (20.0f * log10f(thresh)) : -100.0f;
        kneeLow = thresh;
        kneeHigh = thresh;
        kneeSlope = 0.0f;
    }

    float* gainRing = m_lookaheadBuf;
    float* sampleRing = gainRing + ringCap;
    float* out = buf;
    const float* in = buf;
    const float* sc = sidechain;

    if (!isEnabled) {
        for (uint32_t f = 0; f < frames; ++f) {
            float* dst = sampleRing + writeIdx * channels;
            float peak = 0.0f;
            for (uint32_t c = 0; c < channels; ++c) {
                *dst++ = *in++;
                float a = (float)fabs((double)*sc++);
                if (a > peak) {
                    peak = a;
                }
            }
            if (peak < 1e-5f) {
                gainRing[writeIdx] = expf((kneeLowDb - (-100.0f)) * kLn10Over20);
            } else if (peak < kneeLow) {
                gainRing[writeIdx] = kneeLow / peak;
            } else if (peak < kneeHigh) {
                float d = 20.0f * log10f(peak) - kneeLowDb;
                float t = expf((d * 0.5f + kneeLowDb) * kLn10Over20);
                gainRing[writeIdx] = ((d * kneeSlope + 1.0f) * (peak - t) + t) / peak;
            } else {
                gainRing[writeIdx] = ((peak - thresh) * invRatio + thresh) / peak;
            }
            const float* src = sampleRing + readIdx * channels;
            for (uint32_t c = 0; c < channels; ++c) {
                *out++ = *src++;
            }
            ++writeIdx;
            if (writeIdx >= ringCap) {
                writeIdx = 0;
            }
            ++readIdx;
            if (readIdx >= ringCap) {
                readIdx = 0;
            }
        }
        inAttack = false;
        targetGain = 1.0f;
        curGain = 1.0f;
        gainSlope = 0.0f;
    } else {
        float windowMin = 1.0f;
        uint32_t minAge = 0;
        for (uint32_t f = 0; f < frames; ++f) {
            float* dst = sampleRing + writeIdx * channels;
            float peak = 0.0f;
            for (uint32_t c = 0; c < channels; ++c) {
                *dst++ = *in++;
                float a = (float)fabs((double)*sc++);
                if (a > peak) {
                    peak = a;
                }
            }
            if (peak < 1e-5f) {
                gainRing[writeIdx] = expf((kneeLowDb - (-100.0f)) * kLn10Over20);
            } else if (peak < kneeLow) {
                gainRing[writeIdx] = kneeLow / peak;
            } else if (peak < kneeHigh) {
                float d = 20.0f * log10f(peak) - kneeLowDb;
                float t = expf((d * 0.5f + kneeLowDb) * kLn10Over20);
                gainRing[writeIdx] = ((d * kneeSlope + 1.0f) * (peak - t) + t) / peak;
            } else {
                gainRing[writeIdx] = ((peak - thresh) * invRatio + thresh) / peak;
            }

            UpdateSlidingMin(gainRing, writeIdx, readIdx, &minAge, &windowMin, attackSamples, ringCap);
            if (curGain > windowMin) {
                if (f == 0) {
                    inAttack = false;
                }
                UpdateAttackSlope(&gainSlope, &targetGain, gainRing, &peakIdx, curGain, &writeIdx, &readIdx, &inAttack, attackSamples, ringCap);
                curGain += gainSlope;
                if (curGain <= targetGain) {
                    gainSlope = 0.0f;
                    curGain = targetGain;
                }
            } else {
                if (inAttack) {
                    inAttack = false;
                    targetGain = 1.0f;
                }
                gainSlope = (windowMin - curGain) * invRelease;
                curGain += gainSlope;
                if (curGain >= targetGain) {
                    gainSlope = 0.0f;
                    curGain = targetGain;
                }
            }

            float g = curGain * makeup;
            const float* src = sampleRing + readIdx * channels;
            for (uint32_t c = 0; c < channels; ++c) {
                *out++ = *src++ * g;
            }
            ++writeIdx;
            writeIdx = (writeIdx < ringCap) ? writeIdx : 0;
            ++readIdx;
            readIdx = (readIdx < ringCap) ? readIdx : 0;
        }
    }

    m_targetGain = targetGain;
    m_gainSlope = gainSlope;
    m_ringPos = writeIdx;
    m_curGain = curGain;
    m_inAttack = inAttack;
    if (m_outGainPtr != NULL) {
        *m_outGainPtr = curGain * makeup;
    }
}

static inline float MaxF(float a, float b) {
    return (a > b) ? a : b;
}

// FUNCTION: KTSL2 0x1404495c0
void STDMETHODCALLTYPE DynamicsXapo::Process(
    UINT32 InputProcessParameterCount,
    const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
    UINT32 OutputProcessParameterCount,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
    BOOL IsEnabled)
{
    (void)InputProcessParameterCount;
    (void)OutputProcessParameterCount;

    DynamicsParams params = *(const DynamicsParams*)BeginProcess();
    uint32_t reqMode = params.modeFlags & 0xF000;
    if (reqMode != 0) {
        if ((reqMode != 0x1000 && reqMode != 0x2000) || !m_enableLookahead) {
            reqMode = m_activeMode;
        }
    }

    if (m_activeMode != reqMode) {
        m_activeMode = reqMode;
        m_envGain = 1.0f;
        m_curGain = 1.0f;
        m_targetGain = 1.0f;
        m_gainSlope = 0.0f;
        m_ringPos = 0;
        m_inAttack = false;
        if ((reqMode == 0x1000 || reqMode == 0x2000) && m_lookaheadBuf != NULL) {
            uint32_t totalBytes = m_lookaheadCapacity * (m_wfx.nChannels + 1) * sizeof(float);
            float* pGain = m_lookaheadBuf;
            for (uint32_t i = 0; i < m_lookaheadCapacity; ++i) {
                *pGain++ = 1.0f;
            }
            memset(pGain, 0, totalBytes - (size_t)m_lookaheadCapacity * sizeof(float));
        }
    }

    if (m_activeMode == 0x1000 || m_activeMode == 0x2000) {
        float* buf = (float*)pInputProcessParameters[0].pBuffer;
        const float* sc = (m_sidechainBuf != NULL) ? m_sidechainBuf : buf;
        uint32_t channels = m_wfx.nChannels;
        uint32_t sampleRate = m_wfx.nSamplesPerSec;
        uint32_t frames = pInputProcessParameters[0].ValidFrameCount;
        if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_SILENT) {
            memset(buf, 0, (size_t)(frames * channels) * sizeof(float));
            pOutputProcessParameters[0].BufferFlags = XAPO_BUFFER_VALID;
        }
        if (m_activeMode == 0x2000) {
            ProcessLookahead2(channels, frames, sampleRate, sc, buf, &params, IsEnabled);
        } else {
            ProcessLookahead1(channels, frames, sampleRate, sc, buf, &params, IsEnabled);
        }
    } else if (!IsEnabled) {
        m_envGain = 1.0f;
        if (m_outGainPtr != NULL) {
            *m_outGainPtr = 1.0f;
        }
        if (m_enableMidSide) {
            memset(m_filterHist, 0, sizeof(m_filterHist));
        }
    } else {
        float targetGain = 1.0f;
        if (params.invRatio < 1.0f) {
            const float* src = m_sidechainBuf;
            if (src != NULL || (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID && (src = (const float*)pInputProcessParameters[0].pBuffer) != NULL)) {
                uint32_t totalSamples = m_wfx.nChannels * pInputProcessParameters[0].ValidFrameCount;
                uint32_t vecCount = totalSamples >> 2;
                __m128 vmax = DirectX::XMVectorZero();
                for (uint32_t i = 0; i < vecCount; ++i) {
                    const float* q = src;
                    src += 4;
                    __m128 v = _mm_loadu_ps(q);
                    vmax = DirectX::XMVectorMax(vmax, DirectX::XMVectorAbs(v));
                }
                float peak = DirectX::XMVectorGetX(vmax);
                peak = MaxF(peak, DirectX::XMVectorGetY(vmax));
                peak = MaxF(peak, DirectX::XMVectorGetZ(vmax));
                peak = MaxF(peak, DirectX::XMVectorGetW(vmax));
                uint32_t rem = totalSamples & 3;
                while (rem != 0) {
                    float a = (float)fabs((double)*src++);
                    peak = MaxF(peak, a);
                    --rem;
                }
                if (peak >= 0.0f) {
                    float peakDb = (peak > 1e-5f) ? (20.0f * log10f(peak)) : -100.0f;
                    float threshDb = (params.threshold > 1e-5f) ? (20.0f * log10f(params.threshold)) : -100.0f;
                    float ratio = params.invRatio;
                    if (params.kneeDb > 0.0f) {
                        float halfKnee = params.kneeDb * 0.5f;
                        float lowDb = threshDb - halfKnee;
                        if (peakDb > lowDb && peakDb < threshDb + halfKnee) {
                            float over = peakDb - lowDb;
                            threshDb = over * 0.5f + lowDb;
                            ratio = ((ratio - 1.0f) * over) / params.kneeDb + 1.0f;
                        }
                    }
                    if (peakDb > threshDb) {
                        targetGain = expf((threshDb - peakDb) * (1.0f - ratio) * kLn10Over20);
                    }
                }
            }
        }

        float dt = ((float)m_maxFrameCount * 2.0f) / (float)m_wfx.nSamplesPerSec;
        float envGain = m_envGain;
        float diff = targetGain - envGain;
        if (diff < -0.001f) {
            if (params.attackSec > dt) {
                targetGain = (diff * dt) / params.attackSec + envGain;
            }
        } else if (diff > 0.001f) {
            if (params.releaseSec > dt) {
                targetGain = (diff * dt) / params.releaseSec + envGain;
            }
        }
        m_envGain = targetGain;
        targetGain *= params.makeupGain;

        if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID) {
            float* buf = (float*)pInputProcessParameters[0].pBuffer;
            uint32_t channels = m_wfx.nChannels;
            if (m_enableMidSide) {
                uint32_t frames = pInputProcessParameters[0].ValidFrameCount;
                switch (channels) {
                case 2:
                    EncodeMidSide2Ch(buf, frames);
                    DualBiquadBlendMono(m_msWorkBuf, frames, &params.filterA, &params.filterB, &m_filterHist[0][0], &m_filterHist[0][1], targetGain);
                    DecodeMidSide2Ch(buf, frames);
                    break;
                case 6:
                    EncodeMidSide6Ch(buf, frames);
                    FilterMidSide6Ch(&params.filterA, &params.filterB, frames, targetGain);
                    DecodeMidSide6Ch(buf, frames);
                    break;
                case 8:
                    EncodeMidSide8Ch(buf, frames);
                    FilterMidSide8Ch(&params.filterA, &params.filterB, frames, targetGain);
                    DecodeMidSide8Ch(buf, frames);
                    break;
                }
            } else {
                uint32_t totalSamples = pInputProcessParameters[0].ValidFrameCount * channels;
                float curGain = m_curGain;
                if (curGain == targetGain) {
                    if (targetGain == 0.0f) {
                        memset(buf, 0, (size_t)totalSamples * sizeof(float));
                    } else if (targetGain != 1.0f) {
                        uint32_t vecCount = totalSamples >> 2;
                        if (vecCount != 0) {
                            __m128 vg = _mm_set1_ps(targetGain);
                            do {
                                _mm_storeu_ps(buf, _mm_mul_ps(_mm_loadu_ps(buf), vg));
                                buf += 4;
                            } while (--vecCount != 0);
                        }
                        uint32_t rem = totalSamples & 3;
                        while (rem != 0) {
                            *buf++ *= targetGain;
                            --rem;
                        }
                    }
                } else {
                    uint32_t rampFrames = m_wfx.nSamplesPerSec / 1000;
                    float delta = targetGain - curGain;
                    for (uint32_t f = 0; f < rampFrames; ++f) {
                        float g = ((float)f * delta) / (float)rampFrames + curGain;
                        for (uint32_t c = 0; c < m_wfx.nChannels; ++c) {
                            *buf++ *= g;
                        }
                    }
                    if (targetGain == 0.0f) {
                        memset(buf, 0, (size_t)(totalSamples - rampFrames * m_wfx.nChannels) * sizeof(float));
                    } else if (targetGain != 1.0f) {
                        uint32_t rem = totalSamples - rampFrames * m_wfx.nChannels;
                        while (rem != 0) {
                            *buf++ *= targetGain;
                            --rem;
                        }
                    }
                    m_curGain = targetGain;
                }
            }
        } else if (m_enableMidSide) {
            memset(m_filterHist, 0, sizeof(m_filterHist));
        }

        if (m_outGainPtr != NULL) {
            *m_outGainPtr = targetGain;
        }
    }
    EndProcess();
}

// FUNCTION: KTSL2 0x14044ba70
ULONG STDMETHODCALLTYPE DynamicsXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~DynamicsXapo();
    }
    return r;
}

// ============================================================================
// Sliding Minimum Helper (0x14044bab0)
// ============================================================================

// FUNCTION: KTSL2 0x14044bab0
void UpdateSlidingMin(const float* ringBuf, uint32_t newIdx, uint32_t startIdx, uint32_t* pAge, float* pMinVal, uint32_t windowLen, uint32_t ringCapacity) {
    uint32_t age = *pAge;
    float curMin = *pMinVal;
    if (age != 0) {
        --age;
        float v = ringBuf[newIdx];
        if (v < curMin) {
            *pAge = windowLen - 1;
            *pMinVal = v;
            return;
        }
        *pAge = age;
        *pMinVal = curMin;
        return;
    }
    uint32_t idx = startIdx;
    float minVal = ringBuf[startIdx];
    uint32_t minAge = 0;
    for (uint32_t i = 0; i < windowLen; ++i) {
        float v = ringBuf[idx];
        if (v < minVal) {
            minVal = v;
            minAge = (idx >= startIdx) ? (idx - startIdx) : (idx - startIdx + ringCapacity);
        }
        ++idx;
        idx = (idx < ringCapacity) ? idx : 0;
    }
    *pAge = minAge;
    *pMinVal = minVal;
}

// ============================================================================
// XAPO 5: PeakHoldXapo (0x14044bcc0 .. 0x14044c03f)
// ============================================================================

// FUNCTION: KTSL2 0x14044bcc0
PeakHoldXapo::PeakHoldXapo(float* outLevel)
    : CXAPOParametersBase(&s_peakHoldXapoRegProps, (BYTE*)m_paramBlocks, sizeof(PeakHoldParams), FALSE)
    , m_outLevel(outLevel)
    , m_holdSamples(0)
{
    memset(m_paramBlocks, 0, sizeof(m_paramBlocks));
}

// FUNCTION: KTSL2 0x14044bde0
HRESULT STDMETHODCALLTYPE PeakHoldXapo::LockForProcess(
    UINT32 InputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pInputLockedParameters,
    UINT32 OutputLockedParameterCount,
    const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* pOutputLockedParameters)
{
    HRESULT hr = CXAPOBase::LockForProcess(
        InputLockedParameterCount, pInputLockedParameters,
        OutputLockedParameterCount, pOutputLockedParameters);
    if (SUCCEEDED(hr)) {
        m_maxFrameCount = pInputLockedParameters[0].MaxFrameCount;
        m_wfx = *pInputLockedParameters[0].pFormat;
    }
    return hr;
}

// FUNCTION: KTSL2 0x14044be50
void STDMETHODCALLTYPE PeakHoldXapo::Process(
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
        m_holdSamples = 0;
        if (m_outLevel != NULL) {
            *m_outLevel = -0.0f;
        }
        return;
    }

    const PeakHoldParams* params = (const PeakHoldParams*)BeginProcess();
    float peak = 0.0f;
    if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID) {
        uint32_t totalSamples = m_wfx.nChannels * pInputProcessParameters[0].ValidFrameCount;
        const float* p = (const float*)pInputProcessParameters[0].pBuffer;
        __m128 vmax = _mm_setzero_ps();
        uint32_t vecCount = totalSamples >> 2;
        if (vecCount != 0) {
            __m128 vzero = _mm_setzero_ps();
            for (uint32_t i = 0; i < vecCount; ++i) {
                const float* q = p;
                p += 4;
                __m128 v = _mm_loadu_ps(q);
                __m128 vabs = _mm_max_ps(_mm_sub_ps(vzero, v), v);
                vmax = _mm_max_ps(vmax, vabs);
            }
            float f[4];
            _mm_storeu_ps(f, vmax);
            float m0 = (f[0] > f[1]) ? f[0] : f[1];
            float m1 = (f[2] > m0) ? f[2] : m0;
            peak = (f[3] > m1) ? f[3] : m1;
        }
        uint32_t rem = totalSamples & 3;
        while (rem != 0) {
            float a = (float)fabs((double)*p++);
            if (a > peak) {
                peak = a;
            }
            --rem;
        }
    }
    if (peak > params->threshold) {
        m_holdSamples = (int32_t)((float)m_wfx.nSamplesPerSec * params->holdSec);
    } else {
        m_holdSamples -= (int32_t)m_maxFrameCount;
        if (m_holdSamples <= 0) {
            peak = -peak;
            m_holdSamples = 0;
        }
    }
    if (m_outLevel != NULL) {
        *m_outLevel = peak;
    }
    EndProcess();
}

// FUNCTION: KTSL2 0x14044c000
ULONG STDMETHODCALLTYPE PeakHoldXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~PeakHoldXapo();
    }
    return r;
}

// ============================================================================
// XAPO 6: RingCaptureXapo (0x14044c040 .. 0x14044c28f)
// ============================================================================

// FUNCTION: KTSL2 0x14044c040
RingCaptureXapo::RingCaptureXapo(RingCaptureBuffer* pRing)
    : CXAPOBase(&s_ringCaptureXapoRegProps)
    , m_pRing(pRing)
    , m_seqNum(0)
{
}

// FUNCTION: KTSL2 0x14044c110
HRESULT STDMETHODCALLTYPE RingCaptureXapo::LockForProcess(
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

static inline bool IsRingNotFull(RingCaptureBuffer* ring) {
    return (uint32_t)InterlockedExchangeAdd(&ring->count, 0) < ring->maxSlots;
}

// FUNCTION: KTSL2 0x14044c160
void STDMETHODCALLTYPE RingCaptureXapo::Process(
    UINT32 InputProcessParameterCount,
    const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
    UINT32 OutputProcessParameterCount,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
    BOOL IsEnabled)
{
    (void)InputProcessParameterCount;
    (void)OutputProcessParameterCount;
    if (!IsEnabled || m_pRing == NULL || m_pRing->buffer == NULL) {
        return;
    }
    ++m_seqNum;
    if (IsRingNotFull(m_pRing)) {
        uint32_t frames = pInputProcessParameters[0].ValidFrameCount;
        uint32_t dataBytes = m_wfx.nChannels * frames * sizeof(float);
        if ((uint64_t)dataBytes + 0x10 <= (uint64_t)m_pRing->slotBytes) {
            uint32_t offset = (uint32_t)m_pRing->writeIdx * m_pRing->slotBytes;
            uint8_t* slot = m_pRing->buffer + offset;
            uint32_t* hdr = (uint32_t*)slot;
            hdr[0] = m_seqNum;
            hdr[2] = m_wfx.nChannels;
            hdr[3] = frames;
            if (pInputProcessParameters[0].BufferFlags == XAPO_BUFFER_VALID) {
                hdr[1] = dataBytes;
                memcpy(slot + 0x10, pInputProcessParameters[0].pBuffer, dataBytes);
            } else {
                pOutputProcessParameters[0].BufferFlags = XAPO_BUFFER_SILENT;
                hdr[1] = 0;
            }
            RingCaptureBuffer* r2 = m_pRing;
            ++r2->writeIdx;
            if ((uint32_t)r2->writeIdx >= r2->maxSlots) {
                r2->writeIdx = 0;
            }
            InterlockedIncrement(&r2->count);
        }
    }
}

// FUNCTION: KTSL2 0x14044c260
ULONG STDMETHODCALLTYPE RingCaptureXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~RingCaptureXapo();
    }
    return r;
}

// ============================================================================
// XAPO 7: CallbackXapo (0x14044c290 .. 0x14044c51f)
// ============================================================================

// FUNCTION: KTSL2 0x14044c290
CallbackXapo::CallbackXapo(CallbackXapoFn callback, void* ctx)
    : CXAPOParametersBase(&s_callbackXapoRegProps, (BYTE*)m_paramBlocks, sizeof(CallbackXapoParams), FALSE)
    , m_callback(callback)
    , m_ctx(ctx)
{
    memset(m_paramBlocks, 0, sizeof(m_paramBlocks));
}

// FUNCTION: KTSL2 0x14044c3c0
HRESULT STDMETHODCALLTYPE CallbackXapo::LockForProcess(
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

// FUNCTION: KTSL2 0x14044c420
void STDMETHODCALLTYPE CallbackXapo::Process(
    UINT32 InputProcessParameterCount,
    const XAPO_PROCESS_BUFFER_PARAMETERS* pInputProcessParameters,
    UINT32 OutputProcessParameterCount,
    XAPO_PROCESS_BUFFER_PARAMETERS* pOutputProcessParameters,
    BOOL IsEnabled)
{
    (void)InputProcessParameterCount;
    (void)OutputProcessParameterCount;
    if (IsEnabled && m_callback != NULL) {
        const void* params = BeginProcess();
        if (pInputProcessParameters[0].BufferFlags != XAPO_BUFFER_VALID) {
            memset(pInputProcessParameters[0].pBuffer, 0, (size_t)(m_wfx.nChannels * pInputProcessParameters[0].ValidFrameCount) * sizeof(float));
            pOutputProcessParameters[0].BufferFlags = XAPO_BUFFER_VALID;
        }
        m_callback(m_ctx, (float*)pInputProcessParameters[0].pBuffer, m_wfx.nChannels, pInputProcessParameters[0].ValidFrameCount, params);
        EndProcess();
    }
}

// FUNCTION: KTSL2 0x14044c4e0
ULONG STDMETHODCALLTYPE CallbackXapo::Release() {
    ULONG r = (ULONG)InterlockedDecrement(&m_lReferenceCount);
    if (r == 0) {
        this->~CallbackXapo();
    }
    return r;
}

// ============================================================================
// FilterState & FilterProcessCh* (0x14044d490 .. 0x14044e45e)
// ============================================================================

// FUNCTION: KTSL2 0x14044d490
FilterState::FilterState() {
    memset(history, 0, sizeof(history));
}

// FUNCTION: KTSL2 0x14044d4c0
void FilterProcessCh12(FilterState* state, float* buf, uint32_t frames) {
    __m128* h = (__m128*)state->history;
    __m128 c0 = _mm_set1_ps(state->params.coeff[0]);
    __m128 c1 = _mm_set1_ps(state->params.coeff[1]);
    __m128 c2 = _mm_set1_ps(state->params.coeff[2]);
    __m128 c3 = _mm_set1_ps(state->params.coeff[3]);
    __m128 c4 = _mm_set1_ps(state->params.coeff[4]);

    __m128 x1_0 = h[0], x1_1 = h[2], x1_2 = h[4];
    __m128 x2_0 = h[1], x2_1 = h[3], x2_2 = h[5];
    __m128 y1_0 = h[6], y1_1 = h[8], y1_2 = h[10];
    __m128 y2_0 = h[7], y2_1 = h[9], y2_2 = h[11];

    for (uint32_t i = 0; i < frames; ++i) {
        __m128 x0 = _mm_load_ps(buf);
        __m128 y0 = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x0, c0), _mm_add_ps(_mm_mul_ps(x1_0, c1), _mm_mul_ps(x2_0, c2))), _mm_mul_ps(y2_0, c4)), _mm_mul_ps(y1_0, c3));
        _mm_store_ps(buf, y0);
        x2_0 = x1_0; x1_0 = x0;
        y2_0 = y1_0; y1_0 = y0;
        buf += 4;

        __m128 x1 = _mm_load_ps(buf);
        __m128 y1 = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x1, c0), _mm_add_ps(_mm_mul_ps(x1_1, c1), _mm_mul_ps(x2_1, c2))), _mm_mul_ps(y2_1, c4)), _mm_mul_ps(y1_1, c3));
        _mm_store_ps(buf, y1);
        x2_1 = x1_1; x1_1 = x1;
        y2_1 = y1_1; y1_1 = y1;
        buf += 4;

        __m128 x2 = _mm_load_ps(buf);
        __m128 y2 = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x2, c0), _mm_add_ps(_mm_mul_ps(x1_2, c1), _mm_mul_ps(x2_2, c2))), _mm_mul_ps(y2_2, c4)), _mm_mul_ps(y1_2, c3));
        _mm_store_ps(buf, y2);
        x2_2 = x1_2; x1_2 = x2;
        y2_2 = y1_2; y1_2 = y2;
        buf += 4;
    }

    h[4] = x1_2;
    h[0] = x1_0;
    h[2] = x1_1;
    h[1] = x2_0;
    h[3] = x2_1;
    h[5] = x2_2;
    h[7] = y2_0;
    h[9] = y2_1;
    h[11] = y2_2;
    h[10] = y1_2;
    h[6] = y1_0;
    h[8] = y1_1;
}

// FUNCTION: KTSL2 0x14044d7b0
void FilterProcessCh1(FilterState* state, float* buf, uint32_t frames) {
    float* hx = (float*)state->history;
    float* hy = (float*)(state->history + 0x60);
    float c0 = state->params.coeff[0];
    float c1 = state->params.coeff[1];
    float c2 = state->params.coeff[2];
    float c3 = state->params.coeff[3];
    float c4 = state->params.coeff[4];
    float x1 = hx[0];
    float x2 = hx[1];
    float y1 = hy[0];
    float y2 = hy[1];

    for (uint32_t i = 0; i < frames; ++i) {
        float x0 = *buf;
        float y0 = x0 * c0 + x1 * c1 + x2 * c2 + y1 * c3 + y2 * c4;
        *buf = y0;
        x2 = x1; x1 = x0;
        y2 = y1; y1 = y0;
        buf += 1;
    }

    hx[0] = x1;
    hx[1] = x2;
    hy[0] = y1;
    hy[1] = y2;
}

// FUNCTION: KTSL2 0x14044da80
void FilterProcessCh2(FilterState* state, float* buf, uint32_t frames) {
    __m128* h = (__m128*)state->history;
    __m128 c0 = _mm_set1_ps(state->params.coeff[0]);
    __m128 c1 = _mm_set1_ps(state->params.coeff[1]);
    __m128 c2 = _mm_set1_ps(state->params.coeff[2]);
    __m128 c3 = _mm_set1_ps(state->params.coeff[3]);
    __m128 c4 = _mm_set1_ps(state->params.coeff[4]);

    __m128 x1 = h[0];
    __m128 x2 = h[1];
    __m128 y1 = h[6];
    __m128 y2 = h[7];

    for (uint32_t i = 0; i < frames; ++i) {
        __m128 x = _mm_unpacklo_ps(_mm_load_ss(buf), _mm_load_ss(buf + 1));
        __m128 y = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_add_ps(_mm_mul_ps(x1, c1), _mm_mul_ps(x2, c2))), _mm_mul_ps(y2, c4)), _mm_mul_ps(y1, c3));
        _mm_store_ss(buf, y);
        _mm_store_ss(buf + 1, _mm_shuffle_ps(y, y, 0x55));
        x2 = x1; x1 = x;
        y2 = y1; y1 = y;
        buf += 2;
    }

    h[0] = x1;
    h[6] = y1;
    h[7] = y2;
    h[1] = x2;
}

// FUNCTION: KTSL2 0x14044dbe0
void FilterProcessCh4(FilterState* state, float* buf, uint32_t frames) {
    __m128* h = (__m128*)state->history;
    __m128 c0 = _mm_set1_ps(state->params.coeff[0]);
    __m128 c1 = _mm_set1_ps(state->params.coeff[1]);
    __m128 c2 = _mm_set1_ps(state->params.coeff[2]);
    __m128 c3 = _mm_set1_ps(state->params.coeff[3]);
    __m128 c4 = _mm_set1_ps(state->params.coeff[4]);

    __m128 x1 = h[0];
    __m128 x2 = h[1];
    __m128 y1 = h[6];
    __m128 y2 = h[7];

    for (uint32_t i = 0; i < frames; ++i) {
        __m128 x = _mm_load_ps(buf);
        __m128 y = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_add_ps(_mm_mul_ps(x1, c1), _mm_mul_ps(x2, c2))), _mm_mul_ps(y2, c4)), _mm_mul_ps(y1, c3));
        _mm_store_ps(buf, y);
        x2 = x1; x1 = x;
        y2 = y1; y1 = y;
        buf += 4;
    }

    h[0] = x1;
    h[6] = y1;
    h[7] = y2;
    h[1] = x2;
}

// FUNCTION: KTSL2 0x14044dd20
void FilterProcessCh6(FilterState* state, float* buf, uint32_t frames) {
    __m128* h = (__m128*)state->history;
    __m128 c0 = _mm_set1_ps(state->params.coeff[0]);
    __m128 c1 = _mm_set1_ps(state->params.coeff[1]);
    __m128 c2 = _mm_set1_ps(state->params.coeff[2]);
    __m128 c3 = _mm_set1_ps(state->params.coeff[3]);
    __m128 c4 = _mm_set1_ps(state->params.coeff[4]);

    __m128 x1_0 = h[0], x2_0 = h[1];
    __m128 x1_1 = h[2], x2_1 = h[3];
    __m128 y1_0 = h[6], y2_0 = h[7];
    __m128 y1_1 = h[8], y2_1 = h[9];

    for (uint32_t i = 0; i < frames; ++i) {
        __m128 x0 = _mm_loadu_ps(buf);
        float* p2 = buf + 4;
        __m128 x1 = _mm_unpacklo_ps(_mm_load_ss(p2), _mm_load_ss(p2 + 1));

        __m128 y0 = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x0, c0), _mm_add_ps(_mm_mul_ps(x1_0, c1), _mm_mul_ps(x2_0, c2))), _mm_mul_ps(y2_0, c4)), _mm_mul_ps(y1_0, c3));
        __m128 y1 = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x1, c0), _mm_add_ps(_mm_mul_ps(x1_1, c1), _mm_mul_ps(x2_1, c2))), _mm_mul_ps(y2_1, c4)), _mm_mul_ps(y1_1, c3));
        _mm_storeu_ps(buf, y0);
        _mm_store_ss(p2, y1);
        _mm_store_ss(p2 + 1, _mm_shuffle_ps(y1, y1, 0x55));

        x2_0 = x1_0; x1_0 = x0;
        y2_0 = y1_0; y1_0 = y0;
        x2_1 = x1_1; x1_1 = x1;
        buf += 6;
        y2_1 = y1_1; y1_1 = y1;
    }

    h[0] = x1_0;
    h[2] = x1_1;
    h[1] = x2_0;
    h[3] = x2_1;
    h[7] = y2_0;
    h[9] = y2_1;
    h[6] = y1_0;
    h[8] = y1_1;
}

// FUNCTION: KTSL2 0x14044df80
void FilterProcessCh8(FilterState* state, float* buf, uint32_t frames) {
    __m128* h = (__m128*)state->history;
    __m128 c0 = _mm_set1_ps(state->params.coeff[0]);
    __m128 c1 = _mm_set1_ps(state->params.coeff[1]);
    __m128 c2 = _mm_set1_ps(state->params.coeff[2]);
    __m128 c3 = _mm_set1_ps(state->params.coeff[3]);
    __m128 c4 = _mm_set1_ps(state->params.coeff[4]);

    __m128 x1_0 = h[0], x2_0 = h[1];
    __m128 x1_1 = h[2], x2_1 = h[3];
    __m128 y1_0 = h[6], y2_0 = h[7];
    __m128 y1_1 = h[8], y2_1 = h[9];

    for (uint32_t i = 0; i < frames; ++i) {
        __m128 x0 = _mm_load_ps(buf);
        __m128 y0 = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x0, c0), _mm_add_ps(_mm_mul_ps(x1_0, c1), _mm_mul_ps(x2_0, c2))), _mm_mul_ps(y2_0, c4)), _mm_mul_ps(y1_0, c3));
        _mm_store_ps(buf, y0);
        x2_0 = x1_0; x1_0 = x0;
        y2_0 = y1_0; y1_0 = y0;

        __m128 x1 = _mm_load_ps(buf + 4);
        __m128 y1 = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(x1, c0), _mm_add_ps(_mm_mul_ps(x1_1, c1), _mm_mul_ps(x2_1, c2))), _mm_mul_ps(y2_1, c4)), _mm_mul_ps(y1_1, c3));
        _mm_store_ps(buf + 4, y1);
        x2_1 = x1_1; x1_1 = x1;
        y2_1 = y1_1; y1_1 = y1;

        buf += 8;
    }

    h[0] = x1_0;
    h[2] = x1_1;
    h[6] = y1_0;
    h[8] = y1_1;
    h[7] = y2_0;
    h[9] = y2_1;
    h[1] = x2_0;
    h[3] = x2_1;
}

// FUNCTION: KTSL2 0x14044e1b0
void FilterProcessChN(FilterState* state, uint32_t channels, float* buf, uint32_t frames) {
    struct FilterHist {
        float x[12][2];
        float y[12][2];
    };
    FilterHist* h = (FilterHist*)state->history;
    float c0 = state->params.coeff[0];
    float c1 = state->params.coeff[1];
    float c2 = state->params.coeff[2];
    float c3 = state->params.coeff[3];
    float c4 = state->params.coeff[4];

    for (uint32_t c = 0; c < channels; ++c) {
        float x1 = h->x[c][0];
        float x2 = h->x[c][1];
        float y1 = h->y[c][0];
        float y2 = h->y[c][1];
        float* p = buf + c;
        for (uint32_t i = 0; i < frames; ++i) {
            float x0 = *p;
            float y0 = x0 * c0 + x1 * c1 + x2 * c2 + y1 * c3 + y2 * c4;
            *p = y0;
            x2 = x1; x1 = x0;
            y2 = y1; y1 = y0;
            p += channels;
        }
        h->x[c][0] = x1;
        h->x[c][1] = x2;
        h->y[c][0] = y1;
        h->y[c][1] = y2;
    }
}

} // namespace ktsl2
