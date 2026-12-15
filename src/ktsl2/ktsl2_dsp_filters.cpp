#include "ktsl2_dsp_filters.h"

namespace ktsl2 {

struct SpeakerAngleTable {
    void CalcPanCoords(float angle, float radius, float* outX, float* outY, bool use51) const; // 0x1403dafd0 (ktsl2_dsp_effects)
};
static inline void ConvertPolarToXY(void* pannerObj, float angle, float radius, float* outX, float* outY, bool is71) {
    reinterpret_cast<const SpeakerAngleTable*>(pannerObj)->CalcPanCoords(angle, radius, outX, outY, is71);
}
class SpatialEmitterBase {
public:
    int32_t CalcMonoMixScaled(uint32_t idx, const void* panCfg, float* outMono, float unused5, float gain); // 0x1403f8780 (ktsl2_dsp_mixer)
};
static inline void SpatialCalc1ChDirect(void* calc, uint32_t bus, void* a3, float* out, float lfe, float trackDelay) {
    reinterpret_cast<SpatialEmitterBase*>(calc)->CalcMonoMixScaled(bus, a3, out, lfe, trackDelay);
}

// FUNCTION: KTSL2 0x1403949a0
VoiceTrackSlotA::VoiceTrackSlotA(void* buf, uint32_t count)
    : f00(0.0f), f04(0.0f), f08(1.0f), f0c(1.0f), f10(1.0f)
    , subs((TrackSub4C*)(((uintptr_t)buf + 7) & ~7ULL))
    , subCount((uint8_t)count), b21(0), b22(0), b23(0), u24(0), u28(0), u2c(0)
{
    for (uint32_t i = 0; i < count; ++i) {
        new (&subs[i]) TrackSub4C();
    }
}

// FUNCTION: KTSL2 0x140394a70
VoiceTrackSlotB::VoiceTrackSlotB(void* buf, uint32_t count)
    : f00(0.0f), f04(0.0f), f08(1.0f), f0c(1.0f), f10(1.0f)
    , subs((TrackSub4C*)(((uintptr_t)buf + 7) & ~7ULL))
    , subCount((uint8_t)count), b21(0), b22(0), b23(0), u24(0), u28(0), u2c(0)
{
    for (uint32_t i = 0; i < count; ++i) {
        new (&subs[i]) TrackSub4C();
    }
}

// ============================================================================
// Helper: ParamRamp::Step
// ============================================================================

// FUNCTION: KTSL2 0x1403b02d0
float ParamRamp::Step(uint32_t deltaSamples) {
    if (m_duration == 0) {
        return m_current;
    }
    m_elapsed += deltaSamples;
    if (m_elapsed >= m_duration) {
        m_current = m_target;
        m_start = m_target;
        m_curveType = 0;
        m_elapsed = 0;
        m_duration = 0;
        return m_target;
    }
    float t = (float)m_elapsed / (float)m_duration;
    if (m_curvePower != 0.0f) {
        if (m_curvePower > 0.0f) {
            t = powf(t, m_curvePower + 1.0f);
        } else {
            t = 1.0f - powf(1.0f - t, 1.0f - m_curvePower);
        }
    }
    switch (m_curveType) {
    case 1:
        t = sinf(t * 1.57079637f);
        break;
    case 2:
        t = t * t;
        break;
    case 3:
        t = (sinf((t - 0.5f) * 3.14159274f) + 1.0f) * 0.5f;
        break;
    default:
        break;
    }
    m_current = (m_target - m_start) * t + m_start;
    return m_current;
}

// ============================================================================
// Helper: SampleRangeTimer::CheckRange
// ============================================================================

// FUNCTION: KTSL2 0x1403a47e0
int32_t SampleRangeTimer::CheckRange(uint32_t curSample) const {
    if (m_length == 0) {
        return 1;
    }
    if (curSample - m_start > 0x7fffffffU) {
        return 3;
    }
    uint32_t end = m_start + m_length;
    if (m_start > end && curSample > m_start) {
        return 1;
    }
    return (curSample < end) ? 1 : 2;
}

// ============================================================================
// IntrusiveTree helpers
// ============================================================================

// FUNCTION: KTSL2 0x1403a7be0
template <>
bool IntrusiveTreeNode<SoundNodeBase>::HasDescendant(const SoundNodeBase* target) const {
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child == target || child->HasDescendant(target)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x1403a7c40
template <>
bool IntrusiveTree<SoundNodeBase>::Contains(const SoundNodeBase* target) const {
    for (SoundNodeBase* node = m_root; node != NULL; node = node->m_nextSibling) {
        if (node == target || node->HasDescendant(target)) {
            return true;
        }
    }
    return false;
}

// ============================================================================
// SoundNodeBase methods
// ============================================================================

// FUNCTION: KTSL2 0x1403a6fb0
float SoundNodeBase::vfn_07(void* a1) {
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6: {
        float total = 0.0f;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            float val = child->vfn_07(a1);
            if (val < 0.0f) {
                return -1.0f;
            }
            total += val;
        }
        return total;
    }
    default:
        return 0.0f;
    }
}

// FUNCTION: KTSL2 0x1403a70f0
bool SoundNodeBase::vfn_08() {
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_08()) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x140399a60
int32_t SoundNodeBase::vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6) {
    if (a6 == NULL) {
        if (m_state != 0) {
            return -4;
        }
    } else {
        if (m_state != 7) {
            return -4;
        }
        int32_t loopCnt = a6->loopCount;
        if (loopCnt >= 0 && loopCnt == m_field38) {
            return 0;
        }
        m_field38 = loopCnt;
    }
    bool anyActive = false;
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        int32_t err = child->vfn_09(a1, a2, a3, a4, a5, a6);
        if (err != 0) {
            return err;
        }
        if (child->GetState() != 7) {
            anyActive = true;
        }
    }
    m_field34 = 0.0f;
    m_state = anyActive ? 1 : 7;
    return 0;
}

// FUNCTION: KTSL2 0x1403a74d0
int32_t SoundNodeBase::vfn_10(void* a1) {
    int32_t ret = 0;
    if (m_state != 7) {
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_10(a1);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
    }
    m_state = 7;
    return ret;
}

// FUNCTION: KTSL2 0x1403b0220
int32_t SoundNodeBase::vfn_11(void* a1, uint32_t a2, uint32_t a3) {
    int32_t ret = 0;
    if (m_state != 7) {
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_11(a1, a2, a3);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403afc30
int32_t SoundNodeBase::vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        if (st != 3) {
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_12(a1, 1, 0.0f, 0) != 7) {
                    anyActive = true;
                }
            }
        } else {
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_12(a1, a2, a3, a4) != 7) {
                    anyActive = true;
                }
            }
        }
        if (!anyActive) {
            m_state = 7;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403af440
int32_t SoundNodeBase::vfn_15(float a1, float a2) {
    bool anyActive = false;
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_15(a1, a2) != 7) {
            anyActive = true;
        }
        float val = child->GetField34();
        if (val < 0.0f) {
            if (val < minNeg) {
                minNeg = val;
            }
        } else {
            if (val > maxPos) {
                maxPos = val;
            }
        }
    }
    m_field34 = (maxPos > 0.0f) ? maxPos : minNeg;
    if (!anyActive) {
        m_state = 7;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403aa1d0
int32_t SoundNodeBase::vfn_17(uint32_t a1, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_17(a1, a2, a3, a4) != 7) {
                anyActive = true;
            }
        }
        if (!anyActive) {
            m_state = 7;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403a9530
int32_t SoundNodeBase::vfn_18() {
    if (m_state == 0 || m_state == 7) {
        return m_state;
    }
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->GetState() != 7) {
            return m_state;
        }
    }
    m_state = 7;
    if (m_parent != NULL) {
        m_parent->vfn_18();
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403a5520
int32_t SoundNodeBase::vfn_19(void* a1, float a2) {
    if (m_state == 0 || m_state == 7) {
        return m_state;
    }
    bool anyActive = false;
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_19(a1, a2) != 7) {
            anyActive = true;
        }
        float val = child->GetField34();
        if (val < 0.0f) {
            if (val < minNeg) {
                minNeg = val;
            }
        } else {
            if (val > maxPos) {
                maxPos = val;
            }
        }
    }
    if (!anyActive) {
        m_field34 = (maxPos > 0.0f) ? maxPos : minNeg;
        m_state = 7;
    }
    return m_state;
}

// (SoundNodeBase::vfn_20 and SoundNodeBase::vfn_21 are defined below SoundNodeGroup::vfn_20/21)

// FUNCTION: KTSL2 0x1403a0740
int32_t SoundNodeBase::vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3: {
        int32_t ret = 0;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_22(a1, a2, a3, a4, a5, a6, a7, a8);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
        return ret;
    }
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403a3760
int32_t SoundNodeBase::vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3: {
        int32_t ret = 0;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_23(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
        return ret;
    }
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403a3d40
int32_t SoundNodeBase::vfn_24(float a1) {
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3:
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_24(a1);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403a46a0
int32_t SoundNodeBase::vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3:
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_25(a1, a2, a3, a4, a5, a6);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403b0cb0
int32_t SoundNodeBase::vfn_26(float a1, float a2) {
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3:
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_26(a1, a2);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403b08b0
int32_t SoundNodeBase::vfn_27(float a1, float a2, bool a3) {
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3:
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_27(a1, a2, a3);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140399ce0
void SoundNodeBase::vfn_28(uint32_t a1, void* a2) {
    if (m_state == 3) {
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_28(a1, a2);
        }
    }
}

// FUNCTION: KTSL2 0x14039a410
void SoundNodeBase::vfn_29(uint32_t a1, float a2, float a3, float a4) {
    if (m_state == 3) {
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_29(a1, a2, a3, a4);
        }
    }
}

// FUNCTION: KTSL2 0x1403a7da0
void SoundNodeBase::vfn_30(float a1) {
    if (m_state == 3) {
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_30(a1);
        }
    }
}

// FUNCTION: KTSL2 0x1403a7680
int32_t SoundNodeBase::vfn_35() {
    if (m_state != 7) {
        return -2;
    }
    int32_t ret = 0;
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        int32_t err = child->vfn_35();
        if (ret == 0 && err != 0) {
            ret = err;
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403ad6a0
void SoundNodeBase::vfn_37(uint32_t a1, float a2) {
    if (m_state != 7) {
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_37(a1, a2);
        }
    }
}

// FUNCTION: KTSL2 0x1403adaa0
int32_t SoundNodeBase::vfn_38(uint32_t a1) {
    if (m_state == 7) {
        return -46;
    }
    int32_t ret = 0;
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        int32_t err = child->vfn_38(a1);
        if (ret == 0 && err != 0) {
            ret = err;
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403a64f0
bool SoundNodeBase::vfn_39(float* out1, uint32_t* out2) {
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_39(out1, out2)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x1403a62f0
bool SoundNodeBase::vfn_40(uint32_t* out1) {
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_40(out1)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x1403a5f70
void SoundNodeBase::vfn_41(bool a1) {
    if (m_state != 7) {
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_41(a1);
        }
    }
}

// ============================================================================
// SoundNodeRoot methods
// ============================================================================

// FUNCTION: KTSL2 0x140397750
int32_t SoundNodeRoot::vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6) {
    bool canPlay = ((m_data->flags >> 2) & 1) == 0;
    if (m_condCount != 0) {
        canPlay = true;
        for (uint32_t i = 0; i < m_condCount; ++i) {
            if (!m_conds[i].active) {
                canPlay = false;
                break;
            }
        }
    }
    if (!canPlay) {
        IntrusiveList<VoiceSubItem> tmpList;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_10(&tmpList);
        }
        m_state = 7;
        return 0;
    }
    int32_t err = SoundNodeBase::vfn_09(a1, a2, a3, a4, a5, a6);
    if (err != 0) {
        return err;
    }
    if ((m_data->flags & 1) != 0 && m_data->loopEnd > 0.0f) {
        m_loopCount = 0;
        m_loopActive = true;
        uint64_t* rng = (uint64_t*)a2;
        uint64_t s = (*rng) * 0x343fdULL + 0x269ec3ULL;
        *rng = s;
        m_rngState = (s >> 16) & 0x7fff;
        *(uint32_t*)a5 = *(const uint32_t*)&m_data->loopEnd;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a7380
int32_t SoundNodeRoot::vfn_10(void* a1) {
    m_loopActive = false;
    return SoundNodeBase::vfn_10(a1);
}

// FUNCTION: KTSL2 0x1403af9a0
int32_t SoundNodeRoot::vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4) {
    m_loopActive = false;
    return SoundNodeBase::vfn_12(a1, a2, a3, a4);
}

// FUNCTION: KTSL2 0x1403aea80
int32_t SoundNodeRoot::vfn_15(float a1, float a2) {
    const RootNodeData* d = m_data;
    if ((d->flags & 1) != 0) {
        float loopLen = d->loopEnd - d->loopStart;
        while (a2 >= d->loopEnd) {
            a2 -= loopLen;
            ++m_loopCount;
        }
        m_loopCount %= 0xffff;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_15(a1, a2);
        }
        m_field34 = a2;
        return m_state;
    }
    return SoundNodeBase::vfn_15(a1, a2);
}

// FUNCTION: KTSL2 0x1403b1420
int32_t SoundNodeRoot::vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
    case 2:
        m_state = 3;
        break;
    default:
        break;
    }
    if (m_state == 3) {
        if ((m_data->flags & 1) != 0) {
            m_field34 += (float)a3 / (float)a1;
            float loopLen = m_data->loopEnd - m_data->loopStart;
            while (m_field34 >= m_data->loopEnd) {
                m_field34 -= loopLen;
                ++m_loopCount;
            }
            m_loopCount %= 0xffff;
            bool anyActive = false;
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_16(a1, a2, a3, a4, a5, outFlag, a7) != 7) {
                    anyActive = true;
                } else if (m_loopActive) {
                    PlayRestartParam rp;
                    rp.loopCount = m_loopCount;
                    rp.playTime = m_field34;
                    uint32_t dummy = 0;
                    if (child->vfn_09(a1, &m_rngState, a7, a5, &dummy, &rp) == 0 && child->GetState() == 1) {
                        child->vfn_16(a1, a2, 0, a4, a5, outFlag, a7);
                    }
                }
            }
            if (!m_loopActive && !anyActive) {
                m_state = 7;
            }
        } else {
            bool anyActive = false;
            float maxPos = -1.0f;
            float minNeg = 0.0f;
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_16(a1, a2, a3, a4, a5, outFlag, a7) != 7) {
                    anyActive = true;
                }
                float val = child->GetField34();
                if (val < 0.0f) {
                    if (val < minNeg) {
                        minNeg = val;
                    }
                } else {
                    if (val > maxPos) {
                        maxPos = val;
                    }
                }
            }
            if (!anyActive) {
                m_state = 7;
            }
            m_field34 = (maxPos > 0.0f) ? maxPos : minNeg;
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403a98f0
int32_t SoundNodeRoot::vfn_17(uint32_t a1, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_17(a1, a2, a3, a4) != 7) {
                anyActive = true;
            }
        }
        m_field34 = a2;
        int32_t res = anyActive ? 3 : 7;
        m_state = res;
        return res;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403a94f0
int32_t SoundNodeRoot::vfn_18() {
    if (m_loopActive) {
        return m_state;
    }
    return SoundNodeBase::vfn_18();
}

// FUNCTION: KTSL2 0x1403a4b10
int32_t SoundNodeRoot::vfn_19(void* a1, float a2) {
    if (m_state == 0 || m_state == 7) {
        return m_state;
    }
    if ((m_data->flags & 1) != 0) {
        bool anyActive = false;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_19(a1, a2) != 7) {
                anyActive = true;
            }
        }
        if (!m_loopActive && !anyActive) {
            m_state = 7;
        }
    } else {
        bool anyActive = false;
        float maxPos = -1.0f;
        float minNeg = 0.0f;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_19(a1, a2) != 7) {
                anyActive = true;
            }
            float val = child->GetField34();
            if (val < 0.0f) {
                if (val < minNeg) {
                    minNeg = val;
                }
            } else {
                if (val > maxPos) {
                    maxPos = val;
                }
            }
        }
        if (!anyActive) {
            m_field34 = (maxPos > 0.0f) ? maxPos : minNeg;
            m_state = 7;
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403ad520
void SoundNodeRoot::vfn_37(uint32_t a1, float a2) {
    for (uint32_t i = 0; i < m_condCount; ++i) {
        const RootCondData* cd = m_conds[i].data;
        if (cd->paramId == a1) {
            if (a2 > cd->minVal && a2 <= cd->maxVal) {
                m_conds[i].active = !cd->invert;
            } else {
                m_conds[i].active = cd->invert != 0;
            }
        }
    }
}

// ============================================================================
// Concrete Node constructors / destructors / small virtuals
// ============================================================================

// FUNCTION: KTSL2 0x140394b40
SoundNodeLayer::SoundNodeLayer(SoundOwner* owner, const Node1Data* data, RefCountedAsset* asset, void* workBuf, float fParam, uint32_t uParam)
    : SoundNodeBase(owner)
    , m_data(data)
    , m_asset(asset)
    , m_paramCount(data->paramCount)
    , m_params(data->paramCount > 0 ? (ParamEntry*)(((uintptr_t)workBuf + 7) & ~7ULL) : NULL)
    , m_f60(0)
    , m_f68(1.0f)
    , m_f6c(1.0f)
    , m_f70(0.0f)
    , m_f74(0)
    , m_f78(0)
    , m_f7c(0)
    , m_f80(0)
    , m_f84(fParam)
    , m_u88(uParam)
    , m_f8c(0)
    , m_f90(0)
    , m_f94(0)
    , m_f98(0)
    , m_f9c(0)
    , m_fa0(0)
    , m_fa4(1.0f)
    , m_env((IEnvelope*)((uint64_t*)0 + (((uintptr_t)(data->paramCount != 0 ? (uint8_t*)workBuf + (size_t)data->paramCount * sizeof(ParamEntry) + 8 : (uint8_t*)workBuf) + 7) >> 3)))
    , m_fb0(1.0f)
    , m_fb4(-1.0f)
    , m_fb8(0)
    , m_fc0(0)
    , m_fc8(1.0f)
    , m_fcc(1.0f)
    , m_fd0(1.0f)
    , m_fd4(0.0f)
    , m_fd8(0)
    , m_fe0(0)
    , m_fe4(false)
    , m_fe5(false)
    , m_fe6(0)
{
    if (asset != NULL) {
        InterlockedIncrement(&asset->m_refCount);
    }
    if ((data->flags & 0x4000) != 0) {
        new (m_env) EnvelopeB((const uint8_t*)data + data->envOffset);
    } else {
        new (m_env) EnvelopeA();
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        new (&m_params[i]) ParamEntry((const ParamCurveData*)((const uint8_t*)data + ((const uint32_t*)((const uint8_t*)data + data->paramTableOffset))[i]));
    }
}

// FUNCTION: KTSL2 0x140395900
SoundNodeLayer::~SoundNodeLayer() {
    if (m_env != NULL) {
        m_env->~IEnvelope();
    }
}

// FUNCTION: KTSL2 0x1403a7070
const void* SoundNodeLayer::GetData() const {
    return m_data;
}

// FUNCTION: KTSL2 0x1403a7700
RefCountedAsset* SoundNodeLayer::vfn_36() {
    RefCountedAsset* asset = m_asset;
    m_asset = NULL;
    if (asset != NULL && InterlockedDecrement(&asset->m_refCount) <= 0) {
        return asset;
    }
    return NULL;
}

// FUNCTION: KTSL2 0x140395210
SoundNodeGroup::SoundNodeGroup(SoundOwner* owner, const Node3Data* data, RefCountedAsset* asset, void* workBuf, float fParam)
    : SoundNodeBase(owner)
    , m_data(data)
    , m_asset(asset)
    , m_paramCount(data->paramCount)
    , m_params(data->paramCount > 0 ? (ParamEntry*)(((uintptr_t)workBuf + 7) & ~7ULL) : NULL)
    , m_f60(0)
    , m_f68(0)
    , m_f70(0)
    , m_f78(0)
    , m_f80(1.0f)
    , m_f84(0.0f)
    , m_f88(0)
    , m_f90(fParam)
    , m_f94(0)
    , m_f98(0)
    , m_f9c(0)
    , m_fa0(0)
    , m_fa4(0)
    , m_fa8(0)
    , m_fac(0)
    , m_fb0(0)
    , m_fb4(0)
    , m_fb8(false)
    , m_fb9(0)
{
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        new (&m_params[i]) ParamEntry((const ParamCurveData*)((const uint8_t*)data + ((const uint32_t*)((const uint8_t*)data + data->paramTableOffset))[i]));
    }
}

// FUNCTION: KTSL2 0x1403a7090
const void* SoundNodeGroup::GetData() const {
    return m_data;
}

// FUNCTION: KTSL2 0x1403a70b0
bool SoundNodeGroup::vfn_08() {
    return (m_data->flags & 0x401) != 0;
}

// FUNCTION: KTSL2 0x1403a7760
RefCountedAsset* SoundNodeGroup::vfn_36() {
    RefCountedAsset* asset = m_asset;
    m_asset = NULL;
    if (asset != NULL && InterlockedDecrement(&asset->m_refCount) <= 0) {
        return asset;
    }
    return NULL;
}

static __forceinline bool HasTrackDelayFlag(const SoundOwner* o) { return ((uint8_t)(o->m_flags >> 9) & 1) != 0; }
static __forceinline bool HasOwnerBit10(const SoundOwner* o) { return ((uint8_t)(o->m_flags >> 10) & 1) != 0; }
static __forceinline bool IsSpatialMode4To6(uint32_t mode) {
    switch (mode) {
    case 4:
    case 5:
    case 6:
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x140394e10
SoundNodeWave::SoundNodeWave(SoundOwner* owner, void* f40, const Node4Data* data, RefCountedAsset* refA, RefCountedAsset* refB, void* workBuf, uint32_t trackCount, uint32_t subCount)
    : SoundNodeBase(owner)
    , m_f40(f40)
    , m_data(data)
    , m_refA(refA)
    , m_f58(1.0f)
    , m_refB(refB)
    , m_releasedRefA(false)
    , m_b69(false)
    , m_b6a(false)
    , m_b6b(false)
    , m_uA0(0)
    , m_fA4(1.0f)
    , m_uA8(0)
    , m_uAC(0)
    , m_uB0(0)
    , m_uB4(0)
    , m_uB8(0)
    , m_uBC(0)
    , m_uC0(0)
    , m_uC4(0)
    , m_uC8(0)
    , m_uCC(0)
    , m_uD0(0)
    , m_fD4(0.0f)
    , m_uD8(0)
    , m_uDC(0)
    , m_uE0(0)
    , m_uE4(0)
    , m_trackCount(trackCount)
    , m_subCount(subCount)
    , m_trackStates(HasTrackDelayFlag(owner) ? (TrackDelayState*)(((uintptr_t)workBuf + 7) & ~7ULL) : NULL)
    , m_tracks((VoiceTrackSlotA*)((uint64_t*)0 + (((uintptr_t)(m_trackStates != NULL ? (void*)(m_trackStates + trackCount) : workBuf) + 7) >> 3)))
    , m_u100(0)
    , m_u108(0)
    , m_f110(1.0f)
    , m_f114(1.0f)
    , m_sub12((data->flags & 1) ? (SubEntry12*)(((uintptr_t)(m_tracks + trackCount) + 7) & ~7ULL) : NULL)
    , m_f120(-1.0f)
    , m_u124(0)
    , m_b128(false)
    , m_b129(false)
    , m_b12a(0)
{
    memset(&m_u6c, 0, 0x14);
    InterlockedIncrement(&m_refA->m_refCount);
    if (m_refB != NULL) {
        InterlockedIncrement(&m_refB->m_refCount);
    }
    uint32_t subStride = subCount * 0x4c + 8;
    uint8_t* slotBuf = (data->flags & 1)
        ? (uint8_t*)(m_sub12 + trackCount)
        : (uint8_t*)(m_tracks + trackCount);
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        if (m_trackStates != NULL) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0.0f;
        }
        new (&m_tracks[i]) VoiceTrackSlotA(slotBuf, subCount);
        slotBuf += subStride;
    }
    if ((data->flags & 1) != 0) {
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            new (&m_sub12[i]) SubEntry12();
        }
    }
    const uint8_t* assetData = m_refA->m_data;
    if (*(const uint32_t*)(assetData + 0x10) >= 1) {
        const uint32_t* tbl = (const uint32_t*)(assetData + *(const uint32_t*)(assetData + 0x14));
        const uint8_t* entry = assetData + tbl[0];
        switch (*(const uint32_t*)entry) {
        case 0x36686fce:
            m_f58 = *(const float*)(entry + 0x48);
            break;
        case 0x434b42ab:
            m_f58 = *(const float*)(entry + 0x38);
            break;
        default:
            break;
        }
    }
}

SoundNodeWave::~SoundNodeWave() {
    if (m_refA != NULL && !m_releasedRefA) {
        InterlockedDecrement(&m_refA->m_refCount);
    }
}

// FUNCTION: KTSL2 0x1403a7080
const void* SoundNodeWave::GetData() const {
    return m_data;
}

// FUNCTION: KTSL2 0x1403a61a0
uint32_t SoundNodeWave::vfn_04() const {
    return m_voiceList.m_count;
}

// FUNCTION: KTSL2 0x1403a7050
uint32_t SoundNodeWave::vfn_05() const {
    return m_uE0;
}

// FUNCTION: KTSL2 0x1403a6570
uint32_t SoundNodeWave::vfn_06() const {
    return m_uE4;
}

// FUNCTION: KTSL2 0x1403a9510
int32_t SoundNodeWave::vfn_18() {
    return m_state;
}

// FUNCTION: KTSL2 0x1403a7d60
void SoundNodeWave::vfn_30(float) {
    switch (m_state) {
    case 4:
    case 5:
        m_uDC |= 1;
        break;
    default:
        break;
    }
}

// FUNCTION: KTSL2 0x1403a7b60
bool SoundNodeWave::vfn_34(uintptr_t start, uintptr_t end) {
    for (VoiceSubItem* item = m_voiceList.m_head; item != NULL; item = item->m_next) {
        if (item->m_active30 && item->m_addr28 >= start && item->m_addr28 < end) {
            return false;
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x1403a7620
int32_t SoundNodeWave::vfn_35() {
    if (m_state != 7) {
        return -2;
    }
    if (m_refA != NULL && !m_releasedRefA) {
        InterlockedDecrement(&m_refA->m_refCount);
        m_releasedRefA = true;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a7730
RefCountedAsset* SoundNodeWave::vfn_36() {
    RefCountedAsset* asset = m_refB;
    m_refB = NULL;
    if (asset != NULL && InterlockedDecrement(&asset->m_refCount) <= 0) {
        return asset;
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403ad8e0
int32_t SoundNodeWave::vfn_38(uint32_t a1) {
    switch (m_state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        m_b128 = true;
        m_b129 = true;
        m_u124 = a1;
        return 0;
    case 7:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403a6430
bool SoundNodeWave::vfn_39(float* out1, uint32_t* out2) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = ((float)(m_u74 - m_u78) / (float)m_u70) * m_fD4;
        }
        if (out2 != NULL) {
            *out2 = m_uD8;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403a6290
bool SoundNodeWave::vfn_40(uint32_t* out1) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = m_u100;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403953b0
SoundNodeWaveParam::SoundNodeWaveParam(SoundOwner* owner, const Node2Data* data, RefCountedAsset* refA, RefCountedAsset* refB, void* workBuf, uint32_t trackCount, uint32_t subCount, float fParam)
    : SoundNodeBase(owner)
    , m_data(data)
    , m_refA(refA)
    , m_f50(1.0f)
    , m_refB(refB)
    , m_releasedRefA(false)
    , m_b61(false)
    , m_b62(false)
    , m_b63(false)
    , m_paramCount(data->paramCount)
    , m_params(data->paramCount > 0 ? (ParamEntry*)(((uintptr_t)workBuf + 7) & ~7ULL) : NULL)
    , m_uA8(0)
    , m_uB0(0)
    , m_uB8(0)
    , m_fBC(1.0f)
    , m_uC0(0)
    , m_uC4(0)
    , m_uC8(0)
    , m_fCC(fParam)
    , m_uD0(0)
    , m_uD4(0)
    , m_uD8(0)
    , m_uDC(0)
    , m_uE0(0)
    , m_uE4(0)
    , m_uE8(0)
    , m_uEC(0)
    , m_uF0(0)
    , m_uF4(0)
    , m_uF8(0)
    , m_uFC(0)
    , m_u100(0)
    , m_f104(0.0f)
    , m_u108(0)
    , m_u10c(0)
    , m_u110(0)
    , m_u114(0)
    , m_trackCount(trackCount)
    , m_subCount(subCount)
    , m_trackStates(HasTrackDelayFlag(owner) ? (TrackDelayState*)(((uintptr_t)(data->paramCount != 0 ? (uint8_t*)workBuf + (size_t)data->paramCount * sizeof(ParamEntry) + 8 : (uint8_t*)workBuf) + 7) & ~7ULL) : NULL)
    , m_tracks((VoiceTrackSlotB*)((uint64_t*)0 + (m_trackStates != NULL ? (((uintptr_t)(m_trackStates + trackCount) + 7) >> 3) : (((uintptr_t)(data->paramCount != 0 ? (uint8_t*)workBuf + (size_t)data->paramCount * sizeof(ParamEntry) + 8 : (uint8_t*)workBuf) + 7) >> 3))))
    , m_u130(0)
    , m_f134(1.0f)
    , m_u138(0)
    , m_u13c(0)
    , m_f140(1.0f)
    , m_f144(1.0f)
    , m_sub12((data->flags & 1) ? (SubEntry12*)(((uintptr_t)(m_tracks + trackCount) + 7) & ~7ULL) : NULL)
    , m_f150(-1.0f)
    , m_u154(0)
    , m_b158(false)
    , m_b159(false)
    , m_b15a(0)
{
    memset(&m_u64, 0, 0x14);
    InterlockedIncrement(&refA->m_refCount);
    if (m_refB != NULL) {
        InterlockedIncrement(&m_refB->m_refCount);
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        new (&m_params[i]) ParamEntry((const ParamCurveData*)((const uint8_t*)data + ((const uint32_t*)((const uint8_t*)data + data->paramTableOffset))[i]));
    }
    uint32_t subStride = subCount * 0x4c + 8;
    uint8_t* slotBuf = (data->flags & 1)
        ? (uint8_t*)(m_sub12 + trackCount)
        : (uint8_t*)(m_tracks + trackCount);
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        if (m_trackStates != NULL) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0.0f;
        }
        new (&m_tracks[i]) VoiceTrackSlotB(slotBuf, subCount);
        slotBuf += subStride;
    }
    if ((data->flags & 1) != 0) {
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            new (&m_sub12[i]) SubEntry12();
        }
    }
    const uint8_t* assetData = m_refA->m_data;
    if (*(const uint32_t*)(assetData + 0x10) >= 1) {
        const uint32_t* tbl = (const uint32_t*)(assetData + *(const uint32_t*)(assetData + 0x14));
        const uint8_t* entry = assetData + tbl[0];
        switch (*(const uint32_t*)entry) {
        case 0x36686fce:
            m_f50 = *(const float*)(entry + 0x48);
            break;
        case 0x434b42ab:
            m_f50 = *(const float*)(entry + 0x38);
            break;
        default:
            break;
        }
    }
}

SoundNodeWaveParam::~SoundNodeWaveParam() {
    if (m_refA != NULL && !m_releasedRefA) {
        InterlockedDecrement(&m_refA->m_refCount);
    }
}

// FUNCTION: KTSL2 0x1403a70a0
const void* SoundNodeWaveParam::GetData() const {
    return m_data;
}

// FUNCTION: KTSL2 0x1403a61b0
uint32_t SoundNodeWaveParam::vfn_04() const {
    return m_voiceList.m_count;
}

// FUNCTION: KTSL2 0x1403a7060
uint32_t SoundNodeWaveParam::vfn_05() const {
    return m_u110;
}

// FUNCTION: KTSL2 0x1403a6580
uint32_t SoundNodeWaveParam::vfn_06() const {
    return m_u114;
}

// FUNCTION: KTSL2 0x1403a70d0
bool SoundNodeWaveParam::vfn_08() {
    return (m_data->flags & 0x401) != 0;
}

// FUNCTION: KTSL2 0x1403a9520
int32_t SoundNodeWaveParam::vfn_18() {
    return m_state;
}

// FUNCTION: KTSL2 0x1403a7d80
void SoundNodeWaveParam::vfn_30(float) {
    switch (m_state) {
    case 4:
    case 5:
        m_u10c |= 1;
        break;
    default:
        break;
    }
}

// FUNCTION: KTSL2 0x1403a7ba0
bool SoundNodeWaveParam::vfn_34(uintptr_t start, uintptr_t end) {
    for (VoiceSubItem* item = m_voiceList.m_head; item != NULL; item = item->m_next) {
        if (item->m_active30 && item->m_addr28 >= start && item->m_addr28 < end) {
            return false;
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x1403a7650
int32_t SoundNodeWaveParam::vfn_35() {
    if (m_state != 7) {
        return -2;
    }
    if (m_refA != NULL && !m_releasedRefA) {
        InterlockedDecrement(&m_refA->m_refCount);
        m_releasedRefA = true;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a7790
RefCountedAsset* SoundNodeWaveParam::vfn_36() {
    RefCountedAsset* asset = m_refB;
    m_refB = NULL;
    if (asset != NULL && InterlockedDecrement(&asset->m_refCount) <= 0) {
        return asset;
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403ad630
void SoundNodeWaveParam::vfn_37(uint32_t a1, float a2) {
    if (m_state == 7) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        const ParamCurveData* cd = m_params[i].data;
        if (cd->type == 0 && cd->paramId == a1) {
            m_params[i].value10 = a2;
        }
    }
}

// FUNCTION: KTSL2 0x1403ada60
int32_t SoundNodeWaveParam::vfn_38(uint32_t a1) {
    switch (m_state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        m_b158 = true;
        m_b159 = true;
        m_u154 = a1;
        return 0;
    case 7:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403a6490
bool SoundNodeWaveParam::vfn_39(float* out1, uint32_t* out2) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = ((float)(m_u6c - m_u70) / (float)m_u68) * m_f104;
        }
        if (out2 != NULL) {
            *out2 = m_u108;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403a62c0
bool SoundNodeWaveParam::vfn_40(uint32_t* out1) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = m_u130;
        }
        return true;
    default:
        return false;
    }
}

// ============================================================================
// Batch 2A: IntrusiveTree::Remove, SoundPlayerImpl, SoundOwner, small virtuals
// ============================================================================

// FUNCTION: KTSL2 0x1403a95b0
template <>
bool IntrusiveTree<SoundNodeBase>::Remove(SoundNodeBase* node) {
    if (node->m_firstChild != NULL) {
        return false;
    }
    if (node->m_parent != NULL) {
        if (node->m_parent->m_firstChild == node) {
            node->m_parent->m_firstChild = node->m_nextSibling;
            if (node->m_nextSibling != NULL) {
                node->m_nextSibling->m_prevSibling = NULL;
            }
        } else {
            if (node->m_prevSibling != NULL) {
                node->m_prevSibling->m_nextSibling = node->m_nextSibling;
            }
            if (node->m_nextSibling != NULL) {
                node->m_nextSibling->m_prevSibling = node->m_prevSibling;
            }
            node->m_prevSibling = NULL;
        }
        node->m_nextSibling = NULL;
        node->m_parent = NULL;
        return true;
    }
    if (m_root == node) {
        m_root = node->m_nextSibling;
        if (m_root != NULL) {
            m_root->m_prevSibling = NULL;
        }
        node->m_nextSibling = NULL;
        return true;
    }
    if (node->m_prevSibling != NULL) {
        node->m_prevSibling->m_nextSibling = node->m_nextSibling;
    }
    if (node->m_nextSibling != NULL) {
        node->m_nextSibling->m_prevSibling = node->m_prevSibling;
    }
    node->m_prevSibling = NULL;
    node->m_nextSibling = NULL;
    return true;
}

// FUNCTION: KTSL2 0x140399d40
void SoundOwner::ApplyCompressor(void** compressors) {
    if (m_state == 2) {
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            void* comp = compressors[m_trackBusMap[i]];
            if (comp != NULL) {
                for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                    node->vfn_28(i, comp);
                }
            }
        }
    }
}

// FUNCTION: KTSL2 0x1403a5fd0
bool SoundOwner::DestroyNodeSubtree(SoundNodeBase* node) {
    if (node->m_firstChild != NULL) {
        DestroyNodeSubtree(node->m_firstChild);
    }
    if (node->m_nextSibling != NULL) {
        DestroyNodeSubtree(node->m_nextSibling);
    }
    bool removed = m_tree.Remove(node);
    node->~SoundNodeBase();
    return removed;
}

// FUNCTION: KTSL2 0x1403a61c0
int32_t SfxSoundInstance::GetPlaybackSample(uint32_t* out1) {
    SoundNodeBase* node = m_tree.m_root;
    while (node != NULL) {
        if (node->vfn_40(out1)) {
            return 0;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            SoundNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                return -46;
            }
            node = p->m_nextSibling;
        }
    }
    return -46;
}

// FUNCTION: KTSL2 0x1403a6360
int32_t SfxSoundInstance::GetPlaybackPos(float* out1, uint32_t* out2) {
    SoundNodeBase* node = m_tree.m_root;
    while (node != NULL) {
        if (node->vfn_39(out1, out2)) {
            return 0;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            SoundNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                return -46;
            }
            node = p->m_nextSibling;
        }
    }
    return -46;
}

// FUNCTION: KTSL2 0x1403a6590
SoundNodeBase* SoundOwner::FindActiveVoiceNode() {
    SoundNodeBase* node = m_tree.m_root;
    while (node != NULL) {
        if (node->vfn_04() != 0) {
            return node;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            SoundNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                return NULL;
            }
            node = p->m_nextSibling;
        }
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403a6630
const SoundNodeBase* SoundOwner::FindActiveVoiceNode() const {
    const SoundNodeBase* node = m_tree.m_root;
    while (node != NULL) {
        if (node->vfn_04() != 0) {
            return node;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            const SoundNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                return NULL;
            }
            node = p->m_nextSibling;
        }
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403a6810
uint32_t SoundOwner::GetAssetId() const {
    if ((m_flags & 4) == 0 && m_asset != NULL) {
        return m_asset->m_id30;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a6830
int32_t SoundOwner::GetInfo(uint32_t* outA, bool* outB, uint32_t* outC) const {
    if (outA != NULL) {
        *outA = m_u7c;
    }
    if (outB != NULL) {
        *outB = ((m_flags78 >> 1) & 1) != 0;
    }
    if (outC != NULL) {
        *outC = m_u80;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a7590
int32_t SoundOwner::ReleaseAssets() {
    if ((m_flags & 4) != 0) {
        return 0;
    }
    if (m_state != 3 && m_state != 4) {
        return -2;
    }
    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        node->vfn_35();
    }
    if (m_asset != NULL) {
        InterlockedDecrement(&m_asset->m_refCount);
    }
    m_flags |= 4;
    return 0;
}

// FUNCTION: KTSL2 0x1403ad4c0
void SfxSoundInstance::SetParam(uint32_t id, float val) {
    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        node->vfn_37(id, val);
    }
}

// FUNCTION: KTSL2 0x1403ad850
int32_t SfxSoundInstance::DispatchVfn38(uint32_t a1) {
    switch (m_state) {
    case 3:
    case 4:
        return -46;
    default: {
        int32_t ret = 0;
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            int32_t err = node->vfn_38(a1);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
        return ret;
    }
    }
}

// FUNCTION: KTSL2 0x1403afd70
int32_t SoundOwner::DispatchVfn11All(void* a1, uint32_t a2, uint32_t a3) {
    int32_t ret = 0;
    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        int32_t err = node->vfn_11(a1, a2, a3);
        if (ret == 0 && err != 0) {
            ret = err;
        }
    }
    m_flags |= 2;
    return ret;
}

// FUNCTION: KTSL2 0x1403afe20
int32_t SoundOwner::DispatchVfn11Node(SoundNodeBase* node, void* a1, uint32_t a2, uint32_t a3) {
    if (!m_tree.Contains(node)) {
        return -4;
    }
    int32_t err = node->vfn_11(a1, a2, a3);
    m_flags |= 2;
    return err;
}

// FUNCTION: KTSL2 0x1403a7ce0
uint32_t SoundNodeLayer::GetEnvMode(const Node1Data* data) {
    switch (data->flags & 0x7000) {
    case 0x2000: return 1;
    case 0x4000: return 2;
    default:     return 0;
    }
}

// FUNCTION: KTSL2 0x1403a7d20
uint32_t SoundNodeWaveParam::GetEnvMode(const Node2Data* data) {
    switch (data->flags & 0x7000) {
    case 0x2000: return 1;
    case 0x4000: return 2;
    default:     return 0;
    }
}

// FUNCTION: KTSL2 0x1403a93b0
uint32_t SoundNodeLayer::GetWorkBufSize(const Node1Data* data) {
    uint32_t size = (data->paramCount != 0) ? (data->paramCount * (uint32_t)sizeof(ParamEntry) + 8u) : 0u;
    if ((data->flags & 0x4000) != 0) {
        return size + ((uint32_t)sizeof(EnvelopeB) + 8u);
    }
    return size + ((uint32_t)sizeof(EnvelopeA) + 8u);
}

// FUNCTION: KTSL2 0x1403a93e0
uint32_t SoundNodeWave::GetWorkBufSize(const Node4Data* data, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay) {
    uint32_t trackSz = trackCount * (uint32_t)sizeof(VoiceTrackSlotA) + 8u;
    uint32_t subSz = (subCount * (uint32_t)sizeof(TrackSub4C) + 8u) * trackCount;
    uint32_t delaySz = hasTrackDelay ? (trackCount * (uint32_t)sizeof(TrackDelayState) + 8u) : 0u;
    if ((data->flags & 1) != 0) {
        return delaySz + trackCount * (uint32_t)sizeof(SubEntry12) + subSz + trackSz + 8u;
    }
    return delaySz + subSz + trackSz;
}

// FUNCTION: KTSL2 0x1403a9440
uint32_t SoundNodeGroup::GetWorkBufSize(const Node3Data* data) {
    return (data->paramCount != 0) ? (data->paramCount * (uint32_t)sizeof(ParamEntry) + 8u) : 0u;
}

// FUNCTION: KTSL2 0x1403a9460
uint32_t SoundNodeWaveParam::GetWorkBufSize(const Node2Data* data, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay) {
    uint32_t trackSz = trackCount * (uint32_t)sizeof(VoiceTrackSlotB) + 8u;
    uint32_t subSz = (subCount * (uint32_t)sizeof(TrackSub4C) + 8u) * trackCount;
    uint32_t paramSz = (data->paramCount != 0) ? (data->paramCount * (uint32_t)sizeof(ParamEntry) + 8u) : 0u;
    uint32_t delaySz = hasTrackDelay ? (trackCount * (uint32_t)sizeof(TrackDelayState) + 8u) : 0u;
    if ((data->flags & 1) != 0) {
        return delaySz + trackCount * (uint32_t)sizeof(SubEntry12) + paramSz + subSz + trackSz + 8u;
    }
    return delaySz + paramSz + subSz + trackSz;
}

// FUNCTION: KTSL2 0x140399be0
void SoundNodeWave::vfn_28(uint32_t a1, void* a2) {
    if (a1 < m_trackCount && (m_data->flags & 1) != 0) {
        switch (m_state) {
        case 4:
        case 5:
            ((DynamicRangeCompressorFwd*)a2)->AddEntry(m_owner, this, m_sub12[a1].f04, m_sub12[a1].f00);
            break;
        default:
            break;
        }
    }
}

// FUNCTION: KTSL2 0x140399c60
void SoundNodeWaveParam::vfn_28(uint32_t a1, void* a2) {
    if (a1 < m_trackCount && (m_data->flags & 1) != 0) {
        switch (m_state) {
        case 4:
        case 5:
            ((DynamicRangeCompressorFwd*)a2)->AddEntry(m_owner, this, m_sub12[a1].f04, m_sub12[a1].f00);
            break;
        default:
            break;
        }
    }
}

// FUNCTION: KTSL2 0x14039a240
void SoundNodeWave::vfn_29(uint32_t a1, float a2, float, float a4) {
    if (a1 < m_trackCount && (m_data->flags & 1) != 0) {
        switch (m_state) {
        case 4:
        case 5: {
            float val;
            if (m_sub12[a1].f08 >= 4.76837158203125e-07f) {
                val = sqrtf(m_sub12[a1].f00 / m_sub12[a1].f08) * (a4 / a2) * m_fA4;
            } else {
                val = 0.0f;
            }
            VoiceTrackSlotA* slot = &m_tracks[a1];
            if (slot->f00 != val) {
                slot->f00 = val;
                m_uDC |= 1;
            }
            break;
        }
        default:
            break;
        }
    }
}

// FUNCTION: KTSL2 0x14039a330
void SoundNodeWaveParam::vfn_29(uint32_t a1, float a2, float, float a4) {
    if (a1 < m_trackCount && (m_data->flags & 1) != 0) {
        switch (m_state) {
        case 4:
        case 5: {
            float val;
            if (m_sub12[a1].f08 >= 4.76837158203125e-07f) {
                val = sqrtf(m_sub12[a1].f00 / m_sub12[a1].f08) * (a4 / a2);
            } else {
                val = 0.0f;
            }
            VoiceTrackSlotB* slot = &m_tracks[a1];
            if (slot->f00 != val) {
                slot->f00 = val;
                m_u10c |= 1;
            }
            break;
        }
        default:
            break;
        }
    }
}

// FUNCTION: KTSL2 0x1403a21b0
int32_t SoundNodeGroup::vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    if (a2 == NULL) {
        a2 = m_asset;
    }
    return SoundNodeBase::vfn_23(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13);
}

// FUNCTION: KTSL2 0x1403a3ab0
int32_t SoundNodeWave::vfn_24(float a1) {
    switch (m_state) {
    case 4:
    case 5:
        if (m_f104 != 1.0f) {
            m_uDC |= 2;
            m_f104 = 1.0f;
        }
        {
            float v = a1 + m_fA8;
            if (m_f100 != v) {
                m_uDC |= 2;
                m_f100 = v;
            }
        }
        break;
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a3c90
int32_t SoundNodeWaveParam::vfn_24(float a1) {
    switch (m_state) {
    case 4:
    case 5:
        if (m_f134 != 1.0f) {
            m_u10c |= 2;
            m_f134 = 1.0f;
        }
        {
            float v = a1 + m_fC4;
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                if (m_params[i].data->subType == 2) {
                    v += m_params[i].value0c;
                }
            }
            if (m_f130 != v) {
                m_u10c |= 2;
                m_f130 = v;
            }
        }
        break;
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a5670
int32_t SoundNodeWave::vfn_31(void* a1) {
    if ((m_uDC & 0x10) != 0) {
        return -41;
    }
    bool any = false;
    for (VoiceSubItem* item = m_voiceList.m_head; item != NULL; item = item->m_next) {
        if (item->m_active30) {
            item->SetStopFlag((uint8_t*)a1 + (size_t)item->m_trackIdx * 0x78);
            any = true;
        }
    }
    return any ? -2 : 0;
}

// FUNCTION: KTSL2 0x1403a56f0
int32_t SoundNodeWaveParam::vfn_31(void* a1) {
    if ((m_u10c & 0x10) != 0) {
        return -41;
    }
    bool any = false;
    for (VoiceSubItem* item = m_voiceList.m_head; item != NULL; item = item->m_next) {
        if (item->m_active30) {
            item->SetStopFlag((uint8_t*)a1 + (size_t)item->m_trackIdx * 0x78);
            any = true;
        }
    }
    return any ? -2 : 0;
}

// FUNCTION: KTSL2 0x1403a5c80
void SoundNodeWave::vfn_41(bool a1) {
    if (m_state != 7 && m_trackStates != NULL && a1) {
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0.0f;
        }
    }
}

// FUNCTION: KTSL2 0x1403a66d0
uint32_t SoundNodeWave::vfn_02() const {
    if (m_state != 3 && m_state != 6) {
        return 0;
    }
    if (m_voiceList.m_count != 0) {
        return 0;
    }
    const uint8_t* d = m_refA->m_data;
    if (*(const uint32_t*)(d + 0x10) < 1) {
        return 0;
    }
    const uint8_t* sub = d + *(const uint32_t*)(d + *(const uint32_t*)(d + 0x14));
    switch (*(const uint32_t*)sub) {
    case 0x4ebdfd41:
    case 0x27052510:
    case 0x2eb6ca6f:
    case 0x36686fce:
        return *(const uint32_t*)(sub + 0x0c);
    case 0x434b42ab:
    case 0x807fd1fb:
    case 0xe96fd86a:
    case 0xf973f26f:
        return *(const uint32_t*)(sub + 0x0c);
    case 0xfa3dd12b:
        return *(const uint32_t*)(sub + 0x0c);
    default:
        return 0;
    }
}

// FUNCTION: KTSL2 0x1403a6770
uint32_t SoundNodeWaveParam::vfn_02() const {
    if (m_state != 3 && m_state != 6) {
        return 0;
    }
    if (m_voiceList.m_count != 0) {
        return 0;
    }
    const uint8_t* d = m_refA->m_data;
    if (*(const uint32_t*)(d + 0x10) < 1) {
        return 0;
    }
    const uint8_t* sub = d + *(const uint32_t*)(d + *(const uint32_t*)(d + 0x14));
    switch (*(const uint32_t*)sub) {
    case 0x4ebdfd41:
    case 0x27052510:
    case 0x2eb6ca6f:
    case 0x36686fce:
        return *(const uint32_t*)(sub + 0x0c);
    case 0x434b42ab:
    case 0x807fd1fb:
    case 0xe96fd86a:
    case 0xf973f26f:
        return *(const uint32_t*)(sub + 0x0c);
    case 0xfa3dd12b:
        return *(const uint32_t*)(sub + 0x0c);
    default:
        return 0;
    }
}

// FUNCTION: KTSL2 0x1403a7390
int32_t SoundNodeWave::vfn_10(void* a1) {
    IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a1;
    while (VoiceSubItem* item = m_voiceList.PopFront()) {
        dst->PushBack(item);
    }
    m_state = 7;
    return 0;
}

// FUNCTION: KTSL2 0x1403a7430
int32_t SoundNodeWaveParam::vfn_10(void* a1) {
    IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a1;
    while (VoiceSubItem* item = m_voiceList.PopFront()) {
        dst->PushBack(item);
    }
    m_state = 7;
    return 0;
}

// FUNCTION: KTSL2 0x1403ad420
void SoundNodeLayer::vfn_37(uint32_t a1, float a2) {
    if (m_state == 7) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        const ParamCurveData* cd = m_params[i].data;
        if (cd->type == 0 && cd->paramId == a1) {
            m_params[i].value10 = a2;
        }
    }
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        child->vfn_37(a1, a2);
    }
}

// FUNCTION: KTSL2 0x1403ad590
void SoundNodeGroup::vfn_37(uint32_t a1, float a2) {
    if (m_state == 7) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        const ParamCurveData* cd = m_params[i].data;
        if (cd->type == 0 && cd->paramId == a1) {
            m_params[i].value10 = a2;
        }
    }
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        child->vfn_37(a1, a2);
    }
}

// FUNCTION: KTSL2 0x1403b05a0
int32_t SoundNodeWave::vfn_27(float a1, float a2, bool a3) {
    switch (m_state) {
    case 4:
    case 5:
        if (m_trackStates != NULL && a3) {
            float d = m_trackStates[0].f04;
            if (a1 > 0.0f) {
                if (d > 0.0f) {
                    if (d < a1) {
                        a1 = d;
                    }
                }
            } else {
                a1 = d;
            }
        }
        if (m_f108 != a1) {
            m_uDC |= 4;
            m_f108 = a1;
        }
        if (m_f10c != a2) {
            m_uDC |= 8;
            m_f10c = a2;
        }
        break;
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b0990
int32_t SoundNodeLayer::vfn_26(float a1, float a2) {
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 13:
            a1 *= p.value0c;
            break;
        case 14:
            a2 *= p.value0c;
            break;
        default:
            break;
        }
    }
    return SoundNodeBase::vfn_26(a1, a2);
}

// FUNCTION: KTSL2 0x1403b0a90
int32_t SoundNodeWave::vfn_26(float a1, float a2) {
    switch (m_state) {
    case 4:
    case 5:
        if (m_f110 != a1) {
            m_uDC |= 1;
            m_f110 = a1;
        }
        if (m_f114 != a2) {
            m_uDC |= 1;
            m_f114 = a2;
        }
        break;
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b0af0
int32_t SoundNodeGroup::vfn_26(float a1, float a2) {
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 13:
            a1 *= p.value0c;
            break;
        case 14:
            a2 *= p.value0c;
            break;
        default:
            break;
        }
    }
    return SoundNodeBase::vfn_26(a1, a2);
}

// FUNCTION: KTSL2 0x1403b0bf0
int32_t SoundNodeWaveParam::vfn_26(float a1, float a2) {
    switch (m_state) {
    case 4:
    case 5:
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 13:
                a1 *= p.value0c;
                break;
            case 14:
                a2 *= p.value0c;
                break;
            default:
                break;
            }
        }
        if (m_f140 != a1) {
            m_u10c |= 1;
            m_f140 = a1;
        }
        if (m_f144 != a2) {
            m_u10c |= 1;
            m_f144 = a2;
        }
        break;
    default:
        break;
    }
    return 0;
}

// ============================================================================
// Batch 2B (Part 1): Medium virtuals & SoundOwner methods
// ============================================================================

// FUNCTION: KTSL2 0x14039a4b0
bool SoundNodeWave::vfn_03(IntrusiveList<VoiceSubItem>* list, uint32_t a2, uint32_t a3) {
    if (m_voiceList.m_count > 0) {
        return false;
    }
    if (m_state != 3 && m_state != 6) {
        return false;
    }
    for (VoiceSubItem* item = list->PopFront(); item != NULL; item = list->PopFront()) {
        m_voiceList.PushBack(item);
    }
    if (m_trackStates != NULL && HasTrackDelayFlag(m_owner)) {
        if (HasOwnerBit10(m_owner) || (m_owner->m_p278 != NULL && IsSpatialMode4To6(m_owner->m_p278->m_mode48))) {
            for (uint32_t i = 0; i < m_trackCount; ++i) {
                m_trackStates[i].value = -1.0f;
            }
        }
    }
    if (m_uE4 == 0) {
        m_uE4 = a3;
    }
    m_uD8 = a2;
    m_state = 4;
    return true;
}

// FUNCTION: KTSL2 0x14039a620
bool SoundNodeWaveParam::vfn_03(IntrusiveList<VoiceSubItem>* list, uint32_t a2, uint32_t a3) {
    if (m_voiceList.m_count > 0) {
        return false;
    }
    if (m_state != 3 && m_state != 6) {
        return false;
    }
    for (VoiceSubItem* item = list->PopFront(); item != NULL; item = list->PopFront()) {
        m_voiceList.PushBack(item);
    }
    if (m_trackStates != NULL && HasTrackDelayFlag(m_owner)) {
        if (HasOwnerBit10(m_owner) || (m_owner->m_p278 != NULL && IsSpatialMode4To6(m_owner->m_p278->m_mode48))) {
            for (uint32_t i = 0; i < m_trackCount; ++i) {
                m_trackStates[i].value = -1.0f;
            }
        }
    }
    if (m_u114 == 0) {
        m_u114 = a3;
    }
    m_u108 = a2;
    m_state = 4;
    return true;
}

// FUNCTION: KTSL2 0x14039b4e0
int32_t SoundNodeGroup::vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    a3 *= m_f80;
    a5 *= m_f84;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->type == 1) {
            if (p.value08 != 0.0f) {
                p.value08 = 0.0f;
                p.value0c = p.data->Evaluate(0.0f);
            }
        }
        switch (p.data->subType) {
        case 0: a3 *= p.value0c; break;
        case 1: a5 *= p.value0c; break;
        default: break;
        }
    }
    if (a2 == NULL) {
        a2 = m_asset;
    }
    return SoundNodeBase::vfn_20(a1, a2, a3, a4, a5, a6, a7, out1, out2);
}

// FUNCTION: KTSL2 0x14039d060
int32_t SoundNodeGroup::vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    a3 *= m_f80;
    a5 *= m_f84;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->type == 1) {
            float x = ((const float*)a6)[2];
            if (p.value08 != x) {
                p.value08 = x;
                p.value0c = p.data->Evaluate(x);
            }
        }
        switch (p.data->subType) {
        case 0: a3 *= p.value0c; break;
        case 1: a5 *= p.value0c; break;
        default: break;
        }
    }
    if (a2 == NULL) {
        a2 = m_asset;
    }
    return SoundNodeBase::vfn_21(a1, a2, a3, a4, a5, a6, a7, out1, out2);
}

// FUNCTION: KTSL2 0x14039c020
__declspec(noinline) int32_t SoundNodeBase::vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3:
        if (out1 != NULL && out2 != NULL) {
            *out2 = 0.0f;
            *out1 = 0.0f;
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                float v1 = 0.0f;
                float v2 = 0.0f;
                child->vfn_20(a1, a2, a3, a4, a5, a6, a7, &v1, &v2);
                *out1 += v1;
                *out2 += v2;
            }
        } else {
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                child->vfn_20(a1, a2, a3, a4, a5, a6, a7, NULL, NULL);
            }
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x14039dc00
__declspec(noinline) int32_t SoundNodeBase::vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3:
        if (out1 != NULL && out2 != NULL) {
            *out2 = 0.0f;
            *out1 = 0.0f;
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                float v1 = 0.0f;
                float v2 = 0.0f;
                child->vfn_21(a1, a2, a3, a4, a5, a6, a7, &v1, &v2);
                *out1 += v1;
                *out2 += v2;
            }
        } else {
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                child->vfn_21(a1, a2, a3, a4, a5, a6, a7, NULL, NULL);
            }
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x14039def0
int32_t SoundNodeLayer::vfn_22(uint32_t a1, void* a2, void* a3, float, float, uint32_t a6, bool, bool a8) {
    bool dirty;
    if ((m_fe6 & (1u << a1)) != 0) {
        m_fe6 &= (uint8_t)~(1u << a1);
        dirty = true;
    } else {
        dirty = a8;
    }
    float x = m_fa0_f;
    float y = m_fa4;
    bool is3D = ((m_data->flags >> 25) & 1) != 0;
    if (is3D) {
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 7: x += p.value0c; break;
            case 8: y += p.value0c; break;
            default: break;
            }
        }
        if (x < -1.0f) x = -1.0f;
        else if (x > 1.0f) x = 1.0f;
        if (y < -1.0f) y = -1.0f;
        else if (y > 1.0f) y = 1.0f;
        if (a2 == NULL) {
            a2 = m_asset;
        }
        return SoundNodeBase::vfn_22(a1, a2, a3, x, y, a6, is3D, dirty);
    } else {
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 3: x += p.value0c; break;
            case 4: y *= p.value0c; break;
            default: break;
            }
        }
        if (x > 3.14159274f) x = 3.14159274f;
        else if (x < -3.14159274f) x = -3.14159274f;
        if (y < 0.0f) y = 0.0f;
        else if (y > 1.0f) y = 1.0f;
        if (a2 == NULL) {
            a2 = m_asset;
        }
        return SoundNodeBase::vfn_22(a1, a2, a3, x, y, a6, is3D, dirty);
    }
}

// FUNCTION: KTSL2 0x14039f200
int32_t SoundNodeGroup::vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    bool dirty;
    if ((m_fb9 & (1u << a1)) != 0) {
        m_fb9 &= (uint8_t)~(1u << a1);
        dirty = true;
    } else {
        dirty = a8;
    }
    float x = a4;
    float y = a5;
    if (a7) {
        if (m_data->magic == 0x80cbd2ea && (m_data->flags & 0x10000) != 0) {
            x += m_fa0_f;
            y += m_fa4_f;
        }
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 7: x += p.value0c; break;
            case 8: y += p.value0c; break;
            default: break;
            }
        }
        if (x < -1.0f) x = -1.0f;
        else if (x > 1.0f) x = 1.0f;
        if (y < -1.0f) y = -1.0f;
        else if (y > 1.0f) y = 1.0f;
        if (a2 == NULL) {
            a2 = m_asset;
        }
        return SoundNodeBase::vfn_22(a1, a2, a3, x, y, a6, a7, dirty);
    } else {
        if (m_data->magic == 0x80cbd2ea && (m_data->flags & 0x10000) == 0) {
            x += m_fa0_f;
            y += m_fa4_f;
        }
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 3: x += p.value0c; break;
            case 4: y *= p.value0c; break;
            default: break;
            }
        }
        if (x > 3.14159274f) x = 3.14159274f;
        else if (x < -3.14159274f) x = -3.14159274f;
        if (y < 0.0f) y = 0.0f;
        else if (y > 1.0f) y = 1.0f;
        if (a2 == NULL) {
            a2 = m_asset;
        }
        return SoundNodeBase::vfn_22(a1, a2, a3, x, y, a6, false, dirty);
    }
}

// FUNCTION: KTSL2 0x1403a3950
int32_t SoundNodeLayer::vfn_24(float a1) {
    a1 += m_f74_f;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->subType == 2) {
            a1 += p.value0c;
        }
    }
    return SoundNodeBase::vfn_24(a1);
}

// FUNCTION: KTSL2 0x1403a3b20
int32_t SoundNodeGroup::vfn_24(float a1) {
    a1 += m_f88_f;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->subType == 2) {
            a1 += p.value0c;
        }
    }
    return SoundNodeBase::vfn_24(a1);
}

// FUNCTION: KTSL2 0x1403a3de0
int32_t SoundNodeLayer::vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float) {
    float doppler = m_fb0;
    float v = a4 + m_f74_f;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 2: v += p.value0c; break;
        case 15: doppler = p.value0c; break;
        default: break;
        }
    }
    return SoundNodeBase::vfn_25(a1, a2, a3, v, a5, doppler);
}

// FUNCTION: KTSL2 0x1403a4020
int32_t SoundNodeWave::vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
    switch (m_state) {
    case 4:
    case 5: {
        float dopplerScale = 1.0f;
        if (a5) {
            ListenerData* ld = (ListenerData*)a1;
            ISpatialCalc* sc = (ISpatialCalc*)a2;
            if (!sc->vfn_a0(a3)) {
                float d = a6 / ld->m_f160;
                bool isZero = DirectX::XMVector4Equal(ld->m_v30, DirectX::g_XMZero);
                if (!sc->vfn_30(a3, d)) {
                    if (!isZero) {
                        sc->vfn_60(a3, &ld->m_vE0, &ld->m_vF0, &ld->m_v100, &ld->m_v120, d);
                    } else {
                        sc->vfn_58(a3, &ld->m_vE0, &ld->m_v120, d);
                    }
                }
                dopplerScale = sc->vfn_a8(a3, &ld->m_vE0, &ld->m_v110, ld->m_f174, ld->m_f170);
            } else {
                dopplerScale = sc->vfn_b0(a3, ld->m_f174, ld->m_f170);
            }
        }
        if (m_f104 != dopplerScale) {
            m_uDC |= 2;
            m_f104 = dopplerScale;
        }
        float v = a4 + m_fA8;
        if (m_f100 != v) {
            m_uDC |= 2;
            m_f100 = v;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a4240
int32_t SoundNodeGroup::vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
    float v = a4 + m_f88_f;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->subType == 2) {
            v += p.value0c;
        }
    }
    return SoundNodeBase::vfn_25(a1, a2, a3, v, a5, a6);
}

// FUNCTION: KTSL2 0x1403a4440
int32_t SoundNodeWaveParam::vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
    switch (m_state) {
    case 4:
    case 5: {
        float dopplerScale = 1.0f;
        if (a5) {
            ListenerData* ld = (ListenerData*)a1;
            ISpatialCalc* sc = (ISpatialCalc*)a2;
            if (!sc->vfn_a0(a3)) {
                float d = a6 / ld->m_f160;
                bool isZero = DirectX::XMVector4Equal(ld->m_v30, DirectX::g_XMZero);
                if (!sc->vfn_30(a3, d)) {
                    if (!isZero) {
                        sc->vfn_60(a3, &ld->m_vE0, &ld->m_vF0, &ld->m_v100, &ld->m_v120, d);
                    } else {
                        sc->vfn_58(a3, &ld->m_vE0, &ld->m_v120, d);
                    }
                }
                dopplerScale = sc->vfn_a8(a3, &ld->m_vE0, &ld->m_v110, ld->m_f174, ld->m_f170);
            } else {
                dopplerScale = sc->vfn_b0(a3, ld->m_f174, ld->m_f170);
            }
        }
        if (m_f134 != dopplerScale) {
            m_u10c |= 2;
            m_f134 = dopplerScale;
        }
        float v = a4 + m_fC4;
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            if (m_params[i].data->subType == 2) {
                v += m_params[i].value0c;
            }
        }
        if (m_f130 != v) {
            m_u10c |= 2;
            m_f130 = v;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a4830
int32_t SoundOwner::CheckFadeOutDone(void* a1) {
    if (m_state != 2) {
        return -4;
    }
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        if (node->vfn_19(a1, 0.0f) != 7) {
            return -2;
        }
        float val = node->GetField34();
        if (val < 0.0f) {
            if (val < minNeg) minNeg = val;
        } else {
            if (val > maxPos) maxPos = val;
        }
    }
    if (maxPos > 0.0f) {
        m_holder1d0.m_f10 = maxPos;
    } else {
        m_holder1d0.m_f10 = minNeg;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a4950
int32_t SoundNodeLayer::vfn_19(void* a1, float a2) {
    if (m_state == 0 || m_state == 7) {
        return m_state;
    }
    bool anyActive = false;
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_19(a1, a2 + m_f74_f) != 7) {
            anyActive = true;
        }
        float val = child->GetField34();
        if (val < 0.0f) {
            if (val < minNeg) minNeg = val;
        } else {
            if (val > maxPos) maxPos = val;
        }
    }
    if (!anyActive) {
        if (m_delayTotal != 0 && m_delayCur < m_delayTotal) {
            m_field34 = (float)m_delayCur * m_f80_f / (float)m_delayTotal;
        } else {
            m_field34 = m_f80_f;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_field34;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_field34;
        }
        m_state = 7;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403a5000
int32_t SoundNodeGroup::vfn_19(void* a1, float a2) {
    if (m_state == 0 || m_state == 7) {
        return m_state;
    }
    bool anyActive = false;
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_19(a1, a2 + m_f88_f) != 7) {
            anyActive = true;
        }
        float val = child->GetField34();
        if (val < 0.0f) {
            if (val < minNeg) minNeg = val;
        } else {
            if (val > maxPos) maxPos = val;
        }
    }
    if (!anyActive) {
        if (m_fa8 != 0 && m_fb0 < m_fa8) {
            m_field34 = (float)m_fb0 * m_f8c_f / (float)m_fa8;
        } else {
            m_field34 = m_f8c_f;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_field34;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_field34;
        }
        m_state = 7;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403a5ce0
void SoundNodeGroup::vfn_41(bool a1) {
    if (m_state == 7) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        const ParamCurveData* cd = p.data;
        if (cd->type == 0 && p.value08 != p.value10) {
            p.value08 = p.value10;
            p.value0c = cd->Evaluate(p.value10);
            switch (cd->subType) {
            case 3:
            case 4:
            case 7:
            case 8:
                m_fb9 = 0xf;
                break;
            default:
                break;
            }
        }
    }
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        child->vfn_41(a1);
    }
}

// FUNCTION: KTSL2 0x1403a5e00
void SoundNodeWaveParam::vfn_41(bool a1) {
    if (m_state == 7) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        const ParamCurveData* cd = p.data;
        if (cd->type == 0 && p.value08 != p.value10) {
            p.value08 = p.value10;
            p.value0c = cd->Evaluate(p.value10);
            switch (cd->subType) {
            case 3:
            case 4:
            case 7:
            case 8:
                m_b15a = 0;
                break;
            default:
                break;
            }
        }
    }
    if (m_trackStates != NULL && a1) {
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0.0f;
        }
    }
}

// FUNCTION: KTSL2 0x1403a6040
int32_t SoundOwner::Cleanup(RefCountedAsset** outAsset, RefCountedAsset** outP270, SoundOwnerSub278** outP278) {
    for (SoundNodeBase* cur = m_tree.m_root; cur != NULL; cur = m_tree.m_root) {
        DestroyNodeSubtree(cur);
    }
    if (m_holder1d0.m_asset != NULL) {
        if (InterlockedDecrement(&m_holder1d0.m_asset->m_refCount) == 0 && outP270 != NULL) {
            *outP270 = m_holder1d0.m_asset;
        }
        m_holder1d0.m_asset = NULL;
    }
    if (m_p278 != NULL) {
        if (InterlockedDecrement(&m_p278->m_refCount) == 0 && outP278 != NULL) {
            *outP278 = m_p278;
        }
        m_p278 = NULL;
    }
    if (outAsset != NULL && (((uint8_t)(m_flags >> 2)) & 1u) == 0) {
        *outAsset = m_asset;
    }
    return 0;
}



// FUNCTION: KTSL2 0x1403a6870
float SoundOwner::CalcPriority(CompressorBusInfo** buses) const {
    if (m_state != 2) {
        return 0.0f;
    }
    if (!m_b338 && ((uint8_t)(m_flags78_16 >> 4) & 1) == 0) {
        return -1.0f;
    }
    float weights[4];
    _mm_storeu_ps(weights, _mm_setzero_ps());
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        CompressorBusInfo* bus = buses[m_trackBusMap[i]];
        if (bus != NULL) {
            float r = bus->f84 / bus->f04;
            weights[i] = r * r;
        } else {
            weights[i] = 0.0f;
        }
    }
    if (m_f290 <= 0.0f) {
        return m_tree.m_root->vfn_07(weights) * 0.001f;
    }
    return m_tree.m_root->vfn_07(weights);
}

// FUNCTION: KTSL2 0x1403a69d0
float SoundOwner::CalcNodePriority(CompressorBusInfo** buses, SoundNodeBase* node) const {
    if (m_state != 2) {
        return 0.0f;
    }
    if (!m_b338 && ((uint8_t)(m_flags78_16 >> 4) & 1) == 0) {
        return -1.0f;
    }
    float weights[4];
    _mm_storeu_ps(weights, _mm_setzero_ps());
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        CompressorBusInfo* bus = buses[m_trackBusMap[i]];
        if (bus != NULL) {
            float r = bus->f84 / bus->f04;
            weights[i] = r * r;
        } else {
            weights[i] = 0.0f;
        }
    }
    if (m_f290 <= 0.0f) {
        return node->vfn_07(weights) * 0.001f;
    }
    return node->vfn_07(weights);
}

// ============================================================================
// Batch 2B (Part 2): Remaining 19 medium functions
// ============================================================================

// FUNCTION: KTSL2 0x1403a6b30
float SoundNodeWave::vfn_07(void* a1) {
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6:
        if (!m_b69) {
            m_b69 = true;
            uint32_t flags = m_data->flags;
            if ((flags & 1) != 0) {
                m_f120 = 0.0f;
                const float* weights = (const float*)a1;
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    if (m_sub12[i].f00 > 0.0f) {
                        m_f120 += m_sub12[i].f00 * weights[i];
                    }
                }
                if (m_f120 > 0.0f) {
                    const uint8_t* d = m_refA->m_data;
                    if (*(const uint32_t*)(d + 0x10) >= 1) {
                        const uint8_t* sub = d + *(const uint32_t*)(d + *(const uint32_t*)(d + 0x14));
                        uint32_t magic = *(const uint32_t*)sub;
                        if (magic == 0x2eb6ca6f || magic == 0x36686fce) {
                            m_f120 *= *(const float*)(sub + 0x44) / *(const float*)(sub + 0x38);
                        }
                    }
                }
            } else if ((flags & 4) != 0 && *(const uint32_t*)(m_refA->m_data + 0x10) >= 1) {
                const uint8_t* d = m_refA->m_data;
                m_f120 = 0.0f;
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    float v = m_tracks[i].f04 * m_tracks[i].f00;
                    m_f120 += v * v;
                }
                if (m_f120 > 0.0f) {
                    uint32_t off1 = *(const uint32_t*)(d + 0x14);
                    const uint8_t* sub = d + *(const uint32_t*)(d + off1);
                    float scale = 0.0f;
                    switch (*(const uint32_t*)sub) {
                    case 0x27052510:
                        scale = *(const float*)(sub + 0x38);
                        break;
                    case 0x2eb6ca6f:
                        scale = *(const float*)(sub + 0x44);
                        break;
                    case 0x36686fce:
                        scale = *(const float*)(sub + 0x44);
                        break;
                    case 0x4ebdfd41:
                        scale = *(const float*)(sub + 0x34);
                        break;
                    case 0xfa3dd12b:
                        scale = *(const float*)(sub + 0x34);
                        break;
                    }
                    m_f120 *= scale;
                }
            } else {
                m_f120 = -1.0f;
            }
        }
        return m_f120;
    default:
        return 0.0f;
    }
}

// FUNCTION: KTSL2 0x1403a6d70
float SoundNodeWaveParam::vfn_07(void* a1) {
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6:
        if (!m_b61) {
            m_b61 = true;
            uint32_t flags = m_data->flags;
            if ((flags & 1) != 0) {
                m_f150 = 0.0f;
                const float* weights = (const float*)a1;
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    if (m_sub12[i].f00 > 0.0f) {
                        m_f150 += m_sub12[i].f00 * weights[i];
                    }
                }
                if (m_f150 > 0.0f) {
                    const uint8_t* d = m_refA->m_data;
                    if (*(const uint32_t*)(d + 0x10) >= 1) {
                        const uint8_t* sub = d + *(const uint32_t*)(d + *(const uint32_t*)(d + 0x14));
                        uint32_t magic = *(const uint32_t*)sub;
                        if (magic == 0x2eb6ca6f || magic == 0x36686fce) {
                            m_f150 *= *(const float*)(sub + 0x44) / *(const float*)(sub + 0x38);
                        }
                    }
                }
            } else if ((flags & 0x10000) != 0 && *(const uint32_t*)(m_refA->m_data + 0x10) >= 1) {
                const uint8_t* d = m_refA->m_data;
                m_f150 = 0.0f;
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    float v = m_tracks[i].f04 * m_tracks[i].f00;
                    m_f150 += v * v;
                }
                if (m_f150 > 0.0f) {
                    uint32_t off1 = *(const uint32_t*)(d + 0x14);
                    const uint8_t* sub = d + *(const uint32_t*)(d + off1);
                    float scale = 0.0f;
                    switch (*(const uint32_t*)sub) {
                    case 0x27052510:
                        scale = *(const float*)(sub + 0x38);
                        break;
                    case 0x2eb6ca6f:
                        scale = *(const float*)(sub + 0x44);
                        break;
                    case 0x36686fce:
                        scale = *(const float*)(sub + 0x44);
                        break;
                    case 0x4ebdfd41:
                        scale = *(const float*)(sub + 0x34);
                        break;
                    case 0xfa3dd12b:
                        scale = *(const float*)(sub + 0x34);
                        break;
                    }
                    m_f150 *= scale;
                }
            } else {
                m_f150 = -1.0f;
            }
        }
        return m_f150;
    default:
        return 0.0f;
    }
}

// FUNCTION: KTSL2 0x1403a7140
int32_t SoundOwner::StopAll(void* a1, bool immediate) {
    if (m_state >= 0) {
        if (m_state <= 1) {
            immediate = true;
        } else if (m_state == 3) {
            return 0;
        } else if (m_state == 4) {
            return -4;
        }
    }
    if (immediate) {
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_10(a1);
        }
        return 0;
    }
    bool allDone = true;
    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        if (node->vfn_12(a1, 1, 0.1f, 0) != 7) {
            allDone = false;
        }
    }
    return allDone ? 0 : -2;
}

// FUNCTION: KTSL2 0x1403a7260
int32_t SoundOwner::StopNode(SoundNodeBase* node, void* a1, bool immediate) {
    if (m_state >= 0) {
        if (m_state > 1) {
            if (m_state == 3) {
                return 0;
            }
            if (m_state == 4) {
                return -4;
            }
        } else {
            immediate = true;
        }
    }
    if (!m_tree.Contains(node)) {
        return -4;
    }
    if (immediate) {
        node->vfn_10(a1);
    } else if (node->vfn_12(a1, 1, 0.1f, 0) != 7) {
        if (node->m_parent != NULL) {
            node->m_parent->vfn_18();
        }
        return -2;
    }
    if (node->m_parent != NULL) {
        node->m_parent->vfn_18();
    }
    for (SoundNodeBase* root = m_tree.m_root; root != NULL; root = root->m_nextSibling) {
        if (root->GetState() != 7) {
            return -2;
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a77c0
int32_t SoundOwner::ReleaseUnusedBanks(AssetBankMap* bankMap, AssetFreeList* freeList) {
    if (m_state == 2) {
        return -2;
    }
    SoundNodeBase* node = m_tree.m_root;
    while (node != NULL) {
        RefCountedAsset* asset = node->vfn_36();
        if (asset != NULL) {
            uint32_t key = asset->m_id30;
            RefCountedAsset* parent = NULL;
            RefCountedAsset* cur = bankMap->m_root;
            while (cur != NULL) {
                if (cur->m_id30 == key) {
                    RefCountedAsset* dup = cur;
                    while (dup != NULL) {
                        if (dup == asset) {
                            bankMap->RemoveNode(parent, cur, dup);
                            break;
                        }
                        dup = dup->m_dupNext;
                    }
                    break;
                }
                parent = cur;
                if (cur->m_id30 > key) {
                    cur = cur->m_left;
                } else {
                    cur = cur->m_right;
                }
            }
            freeList->FreeAsset(asset, true);
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            SoundNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                break;
            }
            node = p->m_nextSibling;
        }
    }
    if (m_state == 4) {
        RefCountedAsset* a1 = m_holder120.SetAsset(NULL);
        if (a1 != NULL) {
            bankMap->RemoveByPtr(a1);
            freeList->FreeAsset(a1, true);
        }
        RefCountedAsset* a2 = m_holder178.SetAsset(NULL);
        if (a2 != NULL) {
            bankMap->RemoveByPtr(a2);
            freeList->FreeAsset(a2, true);
        }
        RefCountedAsset* a3 = m_holder1d0.SetAsset(NULL);
        if (a3 != NULL) {
            bankMap->RemoveByPtr(a3);
            freeList->FreeAsset(a3, true);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403a79f0
bool SoundOwner::CheckMemorySafe(uintptr_t start, uintptr_t end) const {
    const SoundNodeBase* node = FindActiveVoiceNode();
    while (node != NULL) {
        if (node->GetState() == 4 && !((SoundNodeBase*)node)->vfn_34(start, end)) {
            return false;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            const SoundNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                return true;
            }
            node = p->m_nextSibling;
        }
        while (node != NULL) {
            if (node->vfn_04() != 0) {
                break;
            }
            if (node->m_firstChild != NULL) {
                node = node->m_firstChild;
            } else if (node->m_nextSibling != NULL) {
                node = node->m_nextSibling;
            } else {
                const SoundNodeBase* p = node->m_parent;
                while (p != NULL && p->m_nextSibling == NULL) {
                    p = p->m_parent;
                }
                if (p == NULL) {
                    return true;
                }
                node = p->m_nextSibling;
            }
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x1403a96a0
int32_t SoundNodeLayer::vfn_17(uint32_t a1, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        float childTime = a2;
        float sampleRate = (float)a1;
        uint32_t samplePos = (uint32_t)(sampleRate * a2);
        if (samplePos < m_delayTotal) {
            m_delayCur = samplePos;
            m_state = 2;
        } else {
            m_delayCur = m_delayTotal;
            m_state = 3;
            childTime = (float)(samplePos - m_delayTotal) / sampleRate;
        }
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_17(a1, childTime, a3, a4) != 7) {
                anyActive = true;
            }
        }
        if (anyActive) {
            m_f64 = a2;
            m_u60 = 0;
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                if (p.data->type == 2) {
                    float curTime = m_f64;
                    if (p.value08 != curTime) {
                        p.value08 = curTime;
                        p.value0c = p.data->Evaluate(curTime);
                    }
                    switch (p.data->subType) {
                    case 3:
                    case 4:
                        if ((m_data->flags & 0x2000000) == 0) {
                            m_fe6 = 0xf;
                        }
                        break;
                    case 7:
                    case 8:
                        if ((m_data->flags & 0x2000000) != 0) {
                            m_fe6 = 0xf;
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
        } else {
            m_state = 7;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403a9cc0
int32_t SoundNodeGroup::vfn_17(uint32_t a1, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        float childTime = a2;
        float sampleRate = (float)a1;
        uint32_t samplePos = (uint32_t)(sampleRate * a2);
        if (samplePos < m_fa8) {
            m_fb0 = samplePos;
            m_state = 2;
        } else {
            m_fb0 = m_fa8;
            m_state = 3;
            childTime = (float)(samplePos - m_fa8) / sampleRate;
        }
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_17(a1, childTime, a3, a4) != 7) {
                anyActive = true;
            }
        }
        if (anyActive) {
            m_f64 = a2;
            m_u60 = 0;
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                if (p.data->type == 2) {
                    float curTime = m_f64;
                    if (p.value08 != curTime) {
                        p.value08 = curTime;
                        p.value0c = p.data->Evaluate(curTime);
                    }
                    switch (p.data->subType) {
                    case 3:
                    case 4:
                    case 7:
                    case 8:
                        m_fb9 = 0xf;
                        break;
                    default:
                        break;
                    }
                }
            }
        } else {
            m_state = 7;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403aa2d0
int32_t SoundOwner::ProcessVoices(void* a1, void* a2, void* a3, uint32_t a4, bool a5) {
    SoundNodeBase* node = FindActiveVoiceNode();
    while (node != NULL) {
        switch (node->GetState()) {
        case 4: {
            int32_t err = node->vfn_31(a2);
            if (err == 0) {
                err = node->vfn_32(m_trackCount, a1, a2, a4, m_frameCounter, a5);
                if (err != 0) {
                    node->vfn_10(a3);
                } else if ((m_flags & 2) == 0 && node->GetState() == 5) {
                    m_flags |= 2;
                }
            } else if (err != -2) {
                node->vfn_10(a3);
            }
            break;
        }
        case 5: {
            if (node->vfn_33(m_trackCount, a1, a2, a5) != 0) {
                node->vfn_10(a3);
            }
            break;
        }
        default:
            break;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            SoundNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                break;
            }
            node = p->m_nextSibling;
        }
        while (node != NULL) {
            if (node->vfn_04() != 0) {
                break;
            }
            if (node->m_firstChild != NULL) {
                node = node->m_firstChild;
            } else if (node->m_nextSibling != NULL) {
                node = node->m_nextSibling;
            } else {
                SoundNodeBase* p = node->m_parent;
                while (p != NULL && p->m_nextSibling == NULL) {
                    p = p->m_parent;
                }
                if (p == NULL) {
                    node = NULL;
                    break;
                }
                node = p->m_nextSibling;
            }
        }
    }
    ++m_frameCounter;
    return 0;
}

// FUNCTION: KTSL2 0x1403ad710
int32_t SoundNodeLayer::vfn_38(uint32_t a1) {
    switch (m_state) {
    case 0:
        m_fe0 = a1;
        m_fe4 = true;
        m_fe5 = true;
        return 0;
    case 1:
    case 2:
    case 3: {
        int32_t ret = 0;
        uint32_t childDelay = (m_delayTotal > m_uBC) ? (m_delayTotal - m_uBC + a1) : a1;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_38(childDelay);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
        m_fe0 = a1;
        m_fe4 = true;
        m_fe5 = false;
        return ret;
    }
    case 7:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403ad920
int32_t SoundNodeGroup::vfn_38(uint32_t a1) {
    switch (m_state) {
    case 0:
        m_fb4 = a1;
        m_fb8 = true;
        return 0;
    case 1:
    case 2:
    case 3: {
        int32_t ret = 0;
        uint32_t childDelay = (m_fa8 > m_fac) ? (m_fa8 - m_fac + a1) : a1;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_38(childDelay);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
        m_fb4 = a1;
        m_fb8 = false;
        return ret;
    }
    case 7:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403aeb80
int32_t SoundNodeWave::vfn_15(float a1, float a2) {
    if (m_fAC > 0.0f) {
        m_uBC = (uint32_t)((a2 / m_fAC) * (float)m_uB8);
        if (m_fAC > a2) {
            m_fC4 = a2;
            m_field34 = a2;
            return m_state;
        }
        m_fC4 = m_fAC;
        a2 -= m_fAC;
        m_field34 = m_fAC;
    } else {
        m_field34 = 0.0f;
    }
    if (!(a2 > 0.0f)) {
        return m_state;
    }
    bool alive = true;
    float pitch = a1 + m_fA8;
    float ratio = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
    float sr = (float)m_u70;
    m_uD0 = m_uC8 + (uint32_t)(sr * a2 * ratio);
    uint32_t len = m_u74 - m_u78;
    float elapsed;
    if (m_u7c == 0xffffffffu) {
        if (m_uD0 >= len) {
            m_uD0 = len;
            elapsed = -((float)(len - m_uC8) / sr);
            alive = false;
        } else {
            elapsed = (float)(m_uD0 - m_uC8) / sr;
        }
    } else {
        uint32_t loopStart = m_u7c - m_u78;
        if (m_uD0 > len) {
            m_uD0 = (m_uD0 - loopStart) % (len - loopStart) + loopStart;
        }
        if (m_uD0 >= m_uC8) {
            elapsed = (float)(m_uD0 - m_uC8) / sr;
        } else {
            elapsed = (float)(m_uD0 - m_uC8 - loopStart + len) / sr;
        }
    }
    elapsed /= ratio;
    m_fD4 = (m_uD0 != 0) ? ((float)m_uD0 / (float)len) : 0.0f;
    m_fCC = elapsed;
    if (elapsed < 0.0f) {
        m_field34 = elapsed - m_field34;
    } else {
        m_field34 = elapsed + m_field34;
    }
    if (!alive) {
        m_state = 7;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403af9b0
int32_t SoundNodeWave::vfn_12(void* a1, uint32_t a2, float a3, uint32_t) {
    IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a1;
    switch (m_state) {
    case 1:
    case 2:
    case 3:
    case 6:
        while (VoiceSubItem* item = m_voiceList.PopFront()) {
            dst->PushBack(item);
        }
        m_state = 7;
        return 7;
    case 4:
    case 5:
        switch (a2) {
        case 0:
        case 6:
            break;
        case 1:
            if (m_state != 5) {
                a3 = 0.0f;
            }
            // fallthrough
        default:
            m_fB0 = a3;
            break;
        }
        m_uDC |= 0x10;
        m_b6b = true;
        return m_state;
    case 7:
        return m_state;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403afaf0
int32_t SoundNodeWaveParam::vfn_12(void* a1, uint32_t a2, float a3, uint32_t) {
    IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a1;
    switch (m_state) {
    case 1:
    case 2:
    case 3:
    case 6:
        while (VoiceSubItem* item = m_voiceList.PopFront()) {
            dst->PushBack(item);
        }
        m_state = 7;
        return 7;
    case 4:
    case 5:
        switch (a2) {
        case 0:
        case 6:
            break;
        case 1:
            if (m_state != 5) {
                a3 = 0.0f;
            }
            // fallthrough
        default:
            m_fD0 = a3;
            break;
        }
        m_u10c |= 0x10;
        m_b63 = true;
        return m_state;
    case 7:
        return m_state;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403afea0
int32_t SoundNodeWave::vfn_11(void* a1, uint32_t a2, uint32_t a3) {
    IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a1;
    while (VoiceSubItem* item = m_voiceList.PopFront()) {
        dst->PushBack(item);
    }
    switch (m_state) {
    case 3:
    case 4:
        m_uB4 = 0;
        if (m_uE4 == 0) {
            m_uE4 = a3;
        }
        m_uD8 = a2;
        m_state = m_b6b ? 7 : 6;
        break;
    case 5: {
        uint32_t len = m_u74 - m_u78;
        if (len != 0) {
            uint32_t pos = (uint32_t)((float)len * m_fD4);
            m_uD0 = pos;
            if (m_u7c != 0xffffffffu && m_uC8 != 0) {
                uint32_t loopStart = m_u7c - m_u78;
                if (m_uC8 >= loopStart) {
                    if (pos < loopStart) {
                        m_uD0 = loopStart;
                    }
                } else if (pos < m_uC8) {
                    m_uD0 = m_uC8;
                }
            }
        }
        m_uB4 = 0;
        m_state = m_b6b ? 7 : 6;
        break;
    }
    case 1:
    case 2:
    case 6:
    case 7:
        break;
    default:
        return m_state;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b0060
int32_t SoundNodeWaveParam::vfn_11(void* a1, uint32_t a2, uint32_t a3) {
    IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a1;
    while (VoiceSubItem* item = m_voiceList.PopFront()) {
        dst->PushBack(item);
    }
    switch (m_state) {
    case 3:
    case 4:
        m_uD4 = 0;
        if (m_u114 == 0) {
            m_u114 = a3;
        }
        m_u108 = a2;
        m_state = m_b63 ? 7 : 6;
        break;
    case 5: {
        uint32_t len = m_u6c - m_u70;
        if (len != 0) {
            uint32_t pos = (uint32_t)((float)len * m_f104);
            m_u100 = pos;
            if (m_u74 != 0xffffffffu && m_uF8 != 0) {
                uint32_t loopStart = m_u74 - m_u70;
                if (m_uF8 >= loopStart) {
                    if (pos < loopStart) {
                        m_u100 = loopStart;
                    }
                } else if (pos < m_uF8) {
                    m_u100 = m_uF8;
                }
            }
        }
        m_uD4 = 0;
        m_state = m_b63 ? 7 : 6;
        break;
    }
    case 1:
    case 2:
    case 6:
    case 7:
        break;
    default:
        return m_state;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b0440
int32_t SoundNodeLayer::vfn_27(float a1, float a2, bool a3) {
    if (m_f78_f > 0.0f && (a1 <= 0.0f || a1 > m_f78_f)) {
        a1 = m_f78_f;
    }
    if (m_f7c_f > 0.0f && (a2 <= 0.0f || m_f7c_f > a2)) {
        a2 = m_f7c_f;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 5:
            if (p.value0c > 0.0f && (a1 <= 0.0f || a1 > p.value0c)) {
                a1 = p.value0c;
            }
            break;
        case 6:
            if (p.value0c > 0.0f && (a2 <= 0.0f || p.value0c > a2)) {
                a2 = p.value0c;
            }
            break;
        default:
            break;
        }
    }
    switch (m_state) {
    case 1:
    case 2:
    case 7:
        return 0;
    case 3:
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_27(a1, a2, a3);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403b0640
int32_t SoundNodeGroup::vfn_27(float a1, float a2, bool a3) {
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 5:
            if (p.value0c > 0.0f && (a1 <= 0.0f || a1 > p.value0c)) {
                a1 = p.value0c;
            }
            break;
        case 6:
            if (p.value0c > 0.0f && (a2 <= 0.0f || p.value0c > a2)) {
                a2 = p.value0c;
            }
            break;
        default:
            break;
        }
    }
    return SoundNodeBase::vfn_27(a1, a2, a3);
}

// FUNCTION: KTSL2 0x1403b0790
int32_t SoundNodeWaveParam::vfn_27(float a1, float a2, bool a3) {
    switch (m_state) {
    case 4:
    case 5:
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 5:
                if (p.value0c > 0.0f && (a1 <= 0.0f || a1 > p.value0c)) {
                    a1 = p.value0c;
                }
                break;
            case 6:
                if (p.value0c > 0.0f && (a2 <= 0.0f || p.value0c > a2)) {
                    a2 = p.value0c;
                }
                break;
            default:
                break;
            }
        }
        if (m_trackStates != NULL && a3) {
            float d = m_trackStates[0].f04;
            if (a1 > 0.0f) {
                if (d > 0.0f && d < a1) {
                    a1 = d;
                }
            } else {
                a1 = d;
            }
        }
        if (m_f138 != a1) {
            m_u10c |= 4;
            m_f138 = a1;
        }
        if (m_f13c != a2) {
            m_u10c |= 8;
            m_f13c = a2;
        }
        break;
    default:
        break;
    }
    return 0;
}

// ============================================================================
// Batch 3A: 16 medium-large functions (500B..900B)
// ============================================================================

// FUNCTION: KTSL2 0x140399e00
int32_t SoundOwner::CommitAudioParams(uint32_t sampleRate, RefCountedAsset** outP270, SoundOwnerSub278** outP278, uint32_t busMask, bool flag1, bool flag2) {
    switch (m_state) {
    case 2: {
        bool sub278Changed = false;
        if (m_holder178.m_dirty != 0) {
            if ((m_holder178.m_dirty & 1) != 0) {
                m_holder1d0.Set01(m_holder178.m_u04, m_holder178.m_f08);
            }
            if ((m_holder178.m_dirty & 2) != 0) {
                m_holder1d0.Set02(m_holder178.m_f0c, (uint32_t)((float)sampleRate * m_holder178.m_f10));
            }
            if ((m_holder178.m_dirty & 4) != 0) {
                m_holder1d0.Set04(m_holder178.m_f14, (uint32_t)((float)sampleRate * m_holder178.m_f18));
            }
            if ((m_holder178.m_dirty & 8) != 0) {
                m_holder1d0.Set08(m_holder178.m_f1c, (uint32_t)((float)sampleRate * m_holder178.m_f20));
            }
            if ((m_holder178.m_dirty & 0x10) != 0) {
                m_holder1d0.Set10(m_holder178.m_f24, (uint32_t)((float)sampleRate * m_holder178.m_f28));
            }
            if ((m_holder178.m_dirty & 0x20) != 0) {
                *outP270 = m_holder1d0.SetAsset(m_holder178.m_p30);
                m_flags &= 0xff0fffffu;
            }
            if ((m_holder178.m_dirty & 0x40) != 0) {
                sub278Changed = (m_p278 != m_holder178.m_p38);
                *outP278 = m_holder1d0.SetSub278(m_holder178.m_p38);
                m_flags &= 0xff0fffffu;
            }
            if ((m_holder178.m_dirty & 0x400) != 0) {
                m_i2bc = -1;
                m_i2b8 = (int32_t)((float)sampleRate * m_holder178.m_f40);
            }
            if ((m_holder178.m_dirty & 0x80) != 0) {
                m_holder1d0.Set80(m_holder178.m_p48);
            }
            if ((m_holder178.m_dirty & 0x100) != 0) {
                m_holder1d0.Set100((uint32_t)((float)sampleRate * m_holder178.m_f50));
            } else if ((m_holder178.m_dirty & 0x200) != 0) {
                m_holder1d0.Set200((uint32_t)((float)sampleRate * m_holder178.m_f50));
            }
            if ((m_holder178.m_dirty & 0x800) != 0) {
                m_holder1d0.Set800(m_holder178.m_f54);
            }
            m_holder178.m_dirty = 0;
        }
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_41(sub278Changed);
        }
        if ((m_flags & 0x500) == 0x500) {
            if (flag2) {
                m_flags &= 0xf0ffffffu;
            } else if (busMask != 0) {
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    uint8_t bus = m_trackBusMap[i];
                    if ((busMask & (1u << bus)) != 0) {
                        m_flags &= (0xfeffffffu << bus);
                    }
                }
            }
        }
        if (flag1) {
            m_flags &= 0xff0fffffu;
        } else if (flag2 && (m_flags & 0x200) != 0) {
            m_flags &= 0xff0fffffu;
        }
        if (busMask != 0) {
            for (uint32_t i = 0; i < m_trackCount; ++i) {
                uint8_t bus = m_trackBusMap[i];
                if ((busMask & (1u << bus)) != 0) {
                    m_flags &= ~(0x100000u << bus);
                }
            }
        }
        return 0;
    }
    case 3:
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x14039a790
int32_t SoundNodeLayer::vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    float g = a3 * m_f68;
    float aux = a5 * m_f70;
    float envParam = m_fb4;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->type == 1) {
            if (p.value08 != 0.0f) {
                p.value08 = 0.0f;
                p.value0c = p.data->Evaluate(0.0f);
            }
            switch (p.data->subType) {
            case 9:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f08 = p.value0c;
                break;
            case 10:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f0c = p.value0c;
                break;
            case 12:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f10 = p.value0c;
                break;
            case 16:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f14 = p.value0c;
                break;
            case 17:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f18 = p.value0c;
                break;
            default:
                break;
            }
        }
        switch (p.data->subType) {
        case 0: g *= p.value0c; break;
        case 1: aux *= p.value0c; break;
        case 11: envParam = p.value0c; break;
        default: break;
        }
    }
    const LayerEnvCtx* srcCtx = (const LayerEnvCtx*)a6;
    LayerEnvCtx ctx;
    ctx.env = m_env;
    ctx.f08 = envParam;
    ctx.f0c = srcCtx->f0c;
    ctx.f10 = srcCtx->f10;
    ctx.u14 = srcCtx->u14;
    ctx.f18 = srcCtx->f18;
    ctx.f1c = srcCtx->f1c;
    ctx.f20 = (envParam >= 0.0f) ? srcCtx->f20 : 0.0f;
    if (a2 == NULL) {
        a2 = m_asset;
    }
    float vol = m_fc8;
    return SoundNodeBase::vfn_20(a1, a2, vol * g, a4 * m_f6c, aux, &ctx, a7, out1, out2);
}

// FUNCTION: KTSL2 0x14039c310
int32_t SoundNodeLayer::vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    a3 *= m_f68;
    a5 *= m_f70;
    const LayerEnvCtx* srcCtx = (const LayerEnvCtx*)a6;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->type == 1) {
            float x = srcCtx->f08;
            if (p.value08 != x) {
                p.value08 = x;
                p.value0c = p.data->Evaluate(x);
            }
            switch (p.data->subType) {
            case 9:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f08 = p.value0c;
                break;
            case 10:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f0c = p.value0c;
                break;
            case 12:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f10 = p.value0c;
                break;
            case 16:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f14 = p.value0c;
                break;
            case 17:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f18 = p.value0c;
                break;
            default:
                break;
            }
        }
        switch (p.data->subType) {
        case 0: a3 *= p.value0c; break;
        case 1: a5 *= p.value0c; break;
        default: break;
        }
    }
    LayerEnvCtx ctx;
    ctx.env = m_env;
    ctx.f08 = srcCtx->f08;
    ctx.f0c = srcCtx->f0c;
    ctx.f10 = srcCtx->f10;
    ctx.u14 = srcCtx->u14;
    ctx.f18 = srcCtx->f18;
    ctx.f1c = srcCtx->f1c;
    ctx.f20 = srcCtx->f20;
    if (a2 == NULL) {
        a2 = m_asset;
    }
    float vol = m_fc8;
    return SoundNodeBase::vfn_21(a1, a2, vol * a3, a4 * m_f6c, a5, &ctx, a7, out1, out2);
}

// FUNCTION: KTSL2 0x1403a08d0
int32_t SoundNodeLayer::vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    float doppler = m_fb0;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->subType == 15) {
            doppler = p.value0c;
        }
    }
    return SoundNodeBase::vfn_23(a1, a2 != NULL ? a2 : m_asset, a3, a4, a5, a6, a7, doppler, a9, a10, a11, a12, a13);
}

// FUNCTION: KTSL2 0x1403a4ce0
int32_t SoundNodeWave::vfn_19(void* a1, float a2) {
    if (m_state != 5) {
        return m_state;
    }
    for (VoiceSubItem* item = m_voiceList.m_head; item != NULL; item = item->m_next) {
        if (item->m_active30) {
            m_fD4 = item->m_progress34;
            m_uD8 = item->m_u38;
            m_uB4 = item->m_u3c;
            return 5;
        }
    }
    IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a1;
    VoiceSubItem* item = m_voiceList.PopFront();
    if (item != NULL) {
        m_fD4 = item->m_progress34;
        m_uD8 = item->m_u38;
        m_uB4 = item->m_u3c;
        do {
            dst->PushBack(item);
            item = m_voiceList.PopFront();
        } while (item != NULL);
    }
    float pitch = a2 + m_fA8;
    float ratio = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
    uint32_t len = m_u74 - m_u78;
    if (m_u7c == 0xffffffffu) {
        if (m_fD4 >= 1.0f) {
            m_field34 = -((float)(len - m_uC8) / (float)m_u70 / ratio);
        } else {
            uint32_t pos = (uint32_t)((float)len * m_fD4);
            if (pos >= m_uC8) {
                m_field34 = (float)(pos - m_uC8) / (float)m_u70 / ratio;
            } else {
                m_field34 = 0.0f;
            }
        }
    } else {
        uint32_t pos = (uint32_t)((float)len * m_fD4);
        uint32_t samples;
        if (pos >= m_uC8) {
            samples = pos - m_uC8;
        } else {
            uint32_t loopStart = m_u7c - m_u78;
            if (pos > loopStart) {
                samples = pos - m_uC8 - loopStart + len;
            } else {
                samples = len - m_uC8;
            }
        }
        m_field34 = (float)samples / (float)m_u70 / ratio;
    }
    if (m_fC4 < m_fAC) {
        if (m_field34 < 0.0f) {
            m_field34 -= m_fC4;
        } else {
            m_field34 += m_fC4;
        }
    } else {
        if (m_field34 < 0.0f) {
            m_field34 -= m_fAC;
        } else {
            m_field34 += m_fAC;
        }
    }
    m_state = 7;
    return 7;
}

// FUNCTION: KTSL2 0x1403a51c0
int32_t SoundNodeWaveParam::vfn_19(void* a1, float a2) {
    if (m_state != 5) {
        return m_state;
    }
    for (VoiceSubItem* item = m_voiceList.m_head; item != NULL; item = item->m_next) {
        if (item->m_active30) {
            m_f104 = item->m_progress34;
            m_u108 = item->m_u38;
            m_uD4 = item->m_u3c;
            return 5;
        }
    }
    IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a1;
    VoiceSubItem* item = m_voiceList.PopFront();
    if (item != NULL) {
        m_f104 = item->m_progress34;
        m_u108 = item->m_u38;
        m_uD4 = item->m_u3c;
        do {
            dst->PushBack(item);
            item = m_voiceList.PopFront();
        } while (item != NULL);
    }
    float pitch = a2 + m_fC4;
    float ratio = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
    uint32_t len = m_u6c - m_u70;
    if (m_u74 == 0xffffffffu) {
        if (m_f104 >= 1.0f) {
            m_field34 = -((float)(len - m_uF8) / (float)m_u68 / ratio);
        } else {
            uint32_t pos = (uint32_t)((float)len * m_f104);
            if (pos >= m_uF8) {
                m_field34 = (float)(pos - m_uF8) / (float)m_u68 / ratio;
            } else {
                m_field34 = 0.0f;
            }
        }
    } else {
        uint32_t pos = (uint32_t)((float)len * m_f104);
        uint32_t samples;
        if (pos >= m_uF8) {
            samples = pos - m_uF8;
        } else {
            uint32_t loopStart = m_u74 - m_u70;
            if (pos > loopStart) {
                samples = pos - m_uF8 - loopStart + len;
            } else {
                samples = len - m_uF8;
            }
        }
        m_field34 = (float)samples / (float)m_u68 / ratio;
    }
    if (m_uF4 < m_uE8) {
        float cur = m_field34;
        float delay = (float)m_uF4 * m_fC8 / (float)m_uE8;
        if (cur < 0.0f) {
            m_field34 = cur - delay;
        } else {
            m_field34 = delay + cur;
        }
    } else {
        if (m_field34 < 0.0f) {
            m_field34 -= m_fC8;
        } else {
            m_field34 += m_fC8;
        }
    }
    m_state = 7;
    return 7;
}

// FUNCTION: KTSL2 0x1403a5770
void SoundNodeLayer::vfn_41(bool a1) {
    if (m_state == 7) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        const ParamCurveData* cd = p.data;
        if (cd->type == 0 && p.value08 != p.value10) {
            p.value08 = p.value10;
            float val = cd->Evaluate(p.value10);
            p.value0c = val;
            switch (cd->subType) {
            case 3:
            case 4:
                if ((m_data->flags & 0x2000000) == 0) {
                    m_fe6 = 0xf;
                }
                break;
            case 7:
            case 8:
                if ((m_data->flags & 0x2000000) != 0) {
                    m_fe6 = 0xf;
                }
                break;
            case 10:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f0c = val;
                break;
            case 9:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f08 = val;
                break;
            case 12:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f10 = val;
                break;
            case 16:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f14 = val;
                break;
            case 17:
                if ((m_data->flags & 0x4000) == 0) ((EnvelopeA*)m_env)->m_f18 = val;
                break;
            default:
                break;
            }
        }
    }
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        child->vfn_41(a1);
    }
}

// FUNCTION: KTSL2 0x1403a59f0
int32_t SoundOwner::FlushPendingParams(RefCountedAsset** out1, SoundOwnerSub278** out2) {
    switch (m_state) {
    case 1:
    case 2:
        if (m_holder120.m_dirty != 0) {
            if ((m_holder120.m_dirty & 1) != 0) {
                m_holder178.Set01(m_holder120.m_u04, m_holder120.m_f08);
            }
            if ((m_holder120.m_dirty & 2) != 0) {
                m_holder178.Set02(m_holder120.m_f0c, m_holder120.m_f10);
            }
            if ((m_holder120.m_dirty & 4) != 0) {
                m_holder178.Set04(m_holder120.m_f14, m_holder120.m_f18);
            }
            if ((m_holder120.m_dirty & 8) != 0) {
                m_holder178.Set08(m_holder120.m_f1c, m_holder120.m_f20);
            }
            if ((m_holder120.m_dirty & 0x10) != 0) {
                m_holder178.Set10(m_holder120.m_f24, m_holder120.m_f28);
            }
            if ((m_holder120.m_dirty & 0x20) != 0) {
                *out1 = m_holder178.SetAsset(m_holder120.m_p30);
            }
            if ((m_holder120.m_dirty & 0x40) != 0) {
                *out2 = m_holder178.SetSub278(m_holder120.m_p38);
            }
            if ((m_holder120.m_dirty & 0x400) != 0) {
                m_holder178.Set400(m_holder120.m_f40, true);
            }
            if ((m_holder120.m_dirty & 0x80) != 0) {
                m_holder178.Set80(m_holder120.m_p48);
            }
            if ((m_holder120.m_dirty & 0x100) != 0) {
                m_holder178.Set100(m_holder120.m_f50);
            } else if ((m_holder120.m_dirty & 0x200) != 0) {
                m_holder178.Set200(m_holder120.m_f50);
            }
            if ((m_holder120.m_dirty & 0x800) != 0) {
                m_holder178.Set800(m_holder120.m_f54);
            }
            m_holder120.m_dirty = 0;
        }
        return 0;
    case 3:
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403a99f0
int32_t SoundNodeWave::vfn_17(uint32_t, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 6) {
        IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a3;
        while (VoiceSubItem* item = m_voiceList.PopFront()) {
            dst->PushBack(item);
        }
        m_uB4 = 0;
        if (m_b6b) {
            m_state = 7;
        } else {
            m_uD8 = 0;
            m_state = 1;
            if (m_fAC > 0.0f) {
                if (m_fAC > a2) {
                    m_uD0 = m_uC8;
                    m_fC4 = a2;
                    m_field34 = a2;
                    m_fD4 = 0.0f;
                    m_state = 2;
                } else {
                    m_fC4 = m_fAC;
                    a2 -= m_fAC;
                    m_field34 = m_fAC;
                }
            }
            if (m_state == 1) {
                uint32_t pos = (a2 > 0.0f) ? ((uint32_t)((float)m_u70 * a2) + m_uC8) : m_uC8;
                m_uD0 = pos;
                float pitch = a4 + m_fA8;
                float ratio = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
                uint32_t len = m_u74 - m_u78;
                if (m_u7c == 0xffffffffu) {
                    if (m_uD0 >= len) {
                        m_uD0 = len;
                        m_field34 = ((float)(len - m_uC8) / (float)m_u70) / ratio;
                        m_fD4 = 1.0f;
                        m_state = 7;
                    } else {
                        m_fD4 = (m_uD0 != 0) ? ((float)m_uD0 / (float)len) : 0.0f;
                        m_field34 = ((float)(m_uD0 - m_uC8) / (float)m_u70) / ratio;
                        m_state = 1;
                    }
                } else {
                    uint32_t loopStart = m_u7c - m_u78;
                    if (m_uD0 >= len) {
                        m_uD0 = (m_uD0 - loopStart) % (len - loopStart) + loopStart;
                    }
                    m_fD4 = (m_uD0 != 0) ? ((float)m_uD0 / (float)len) : 0.0f;
                    m_field34 = ((float)(m_uD0 - m_uC8) / (float)m_u70) / ratio;
                    m_state = 1;
                }
                m_field34 = m_field34 + m_fAC;
            }
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403a9ed0
int32_t SoundNodeWaveParam::vfn_17(uint32_t, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 6) {
        IntrusiveList<VoiceSubItem>* dst = (IntrusiveList<VoiceSubItem>*)a3;
        while (VoiceSubItem* item = m_voiceList.PopFront()) {
            dst->PushBack(item);
        }
        m_uD4 = 0;
        if (m_b63) {
            m_state = 7;
        } else {
            m_u108 = 0;
            m_state = 1;
            if (m_fC8 > 0.0f) {
                uint32_t delaySamples = (uint32_t)((a2 / m_fC8) * (float)m_uE8);
                m_uEC = delaySamples;
                if (m_fC8 > a2) {
                    m_u100 = m_uF8;
                    m_field34 = a2;
                    m_uF4 = delaySamples;
                    m_f104 = 0.0f;
                    m_state = 2;
                } else {
                    m_field34 = m_fC8;
                    a2 -= m_fC8;
                    m_uF4 = m_uE8;
                }
            }
            if (m_state == 1) {
                uint32_t pos = (a2 > 0.0f) ? ((uint32_t)((float)m_u68 * a2) + m_uF8) : m_uF8;
                m_u100 = pos;
                float pitch = a4 + m_fC4;
                float ratio = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
                uint32_t len = m_u6c - m_u70;
                if (m_u74 == 0xffffffffu) {
                    if (m_u100 >= len) {
                        m_u100 = len;
                        m_field34 = ((float)(len - m_uF8) / (float)m_u68) / ratio;
                        m_f104 = 1.0f;
                        m_state = 7;
                    } else {
                        m_f104 = (m_u100 != 0) ? ((float)m_u100 / (float)len) : 0.0f;
                        m_field34 = ((float)(m_u100 - m_uF8) / (float)m_u68) / ratio;
                        m_state = 1;
                    }
                } else {
                    uint32_t loopStart = m_u74 - m_u70;
                    if (m_u100 >= len) {
                        m_u100 = (m_u100 - loopStart) % (len - loopStart) + loopStart;
                    }
                    m_f104 = (m_u100 != 0) ? ((float)m_u100 / (float)len) : 0.0f;
                    m_field34 = ((float)(m_u100 - m_uF8) / (float)m_u68) / ratio;
                    m_state = 1;
                }
                m_field34 = m_field34 + m_fC8;
            }
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403ae7a0
int32_t SoundNodeLayer::vfn_15(float a1, float a2) {
    if (m_f80_f > 0.0f) {
        uint32_t delaySamples = (uint32_t)((a2 / m_f80_f) * (float)m_delayTotal);
        m_uBC = delaySamples;
        if (m_f80_f > a2) {
            m_field34 = a2;
            m_delayCur = delaySamples;
            return m_state;
        }
        m_field34 = m_f80_f;
        a2 -= m_f80_f;
        m_delayCur = m_delayTotal;
    } else {
        m_field34 = 0.0f;
    }
    if (a2 > 0.0f) {
        bool anyActive = false;
        float minNeg = 0.0f;
        float maxPos = -1.0f;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_15(a1 + m_f74_f, a2) != 7) {
                anyActive = true;
            }
            float val = child->GetField34();
            if (val < 0.0f) {
                if (val < minNeg) minNeg = val;
            } else {
                if (val > maxPos) maxPos = val;
            }
        }
        if (!anyActive) {
            m_state = 7;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_field34;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_field34;
        }
        m_f64 = a2;
        m_u60 = 0;
        if (m_state != 7) {
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                if (p.data->type == 2) {
                    float curTime = m_f64;
                    if (p.value08 != curTime) {
                        p.value08 = curTime;
                        p.value0c = p.data->Evaluate(curTime);
                    }
                    switch (p.data->subType) {
                    case 3:
                    case 4:
                        if ((m_data->flags & 0x2000000) == 0) {
                            m_fe6 = 0xf;
                        }
                        break;
                    case 7:
                    case 8:
                        if ((m_data->flags & 0x2000000) != 0) {
                            m_fe6 = 0xf;
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403aedd0
int32_t SoundNodeGroup::vfn_15(float a1, float a2) {
    if (m_f8c_f > 0.0f) {
        uint32_t delaySamples = (uint32_t)((a2 / m_f8c_f) * (float)m_fa8);
        m_fac = delaySamples;
        if (m_f8c_f > a2) {
            m_field34 = a2;
            m_fb0 = delaySamples;
            return m_state;
        }
        m_field34 = m_f8c_f;
        a2 -= m_f8c_f;
        m_fb0 = m_fa8;
    } else {
        m_field34 = 0.0f;
    }
    if (a2 > 0.0f) {
        bool alive = true;
        if (m_f78_f > 0.0f) {
            if (m_f78_f > a2) {
                m_u7c -= (uint32_t)((a2 / m_f78_f) * (float)m_u7c);
            } else {
                a2 = m_f78_f + m_f94_f;
                alive = false;
            }
        }
        bool anyActive = false;
        float minNeg = 0.0f;
        float maxPos = -1.0f;
        for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_15(a1 + m_f88_f, a2) != 7) {
                anyActive = true;
            }
            float val = child->GetField34();
            if (val < 0.0f) {
                if (val < minNeg) minNeg = val;
            } else {
                if (val > maxPos) maxPos = val;
            }
        }
        if (!anyActive || !alive) {
            m_state = 7;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_field34;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_field34;
        }
        m_f64 = a2;
        m_u60 = 0;
        if (m_state != 7) {
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                if (p.data->type == 2) {
                    float curTime = m_f64;
                    if (p.value08 != curTime) {
                        p.value08 = curTime;
                        p.value0c = p.data->Evaluate(curTime);
                    }
                    switch (p.data->subType) {
                    case 3:
                    case 4:
                    case 7:
                    case 8:
                        m_fb9 = 0xf;
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403af0d0
int32_t SoundNodeWaveParam::vfn_15(float a1, float a2) {
    if (m_fC8 > 0.0f) {
        uint32_t delaySamples = (uint32_t)((a2 / m_fC8) * (float)m_uE8);
        m_uEC = delaySamples;
        if (m_fC8 > a2) {
            m_field34 = a2;
            m_uF4 = delaySamples;
            return m_state;
        }
        m_field34 = m_fC8;
        a2 -= m_fC8;
        m_uF4 = m_uE8;
    } else {
        m_field34 = 0.0f;
    }
    if (!(a2 > 0.0f)) {
        return m_state;
    }
    bool alive = true;
    if (m_fB4 > 0.0f) {
        if (m_fB4 > a2) {
            m_uB8 -= (uint32_t)((a2 / m_fB4) * (float)m_uB8);
        } else {
            a2 = m_fB4 + m_fD0;
            alive = false;
        }
    }
    float pitch = a1 + m_fC4;
    float ratio = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
    float sr = (float)m_u68;
    m_u100 = m_uF8 + (uint32_t)(sr * a2 * ratio);
    uint32_t len = m_u6c - m_u70;
    float elapsed;
    if (m_u74 == 0xffffffffu) {
        if (m_u100 >= len) {
            m_u100 = len;
            elapsed = -((float)(len - m_uF8) / sr);
            alive = false;
        } else {
            elapsed = (float)(m_u100 - m_uF8) / sr;
        }
    } else {
        uint32_t loopStart = m_u74 - m_u70;
        if (m_u100 > len) {
            m_u100 = (m_u100 - loopStart) % (len - loopStart) + loopStart;
        }
        if (m_u100 >= m_uF8) {
            elapsed = (float)(m_u100 - m_uF8) / sr;
        } else {
            elapsed = (float)(m_u100 - m_uF8 - loopStart + len) / sr;
        }
    }
    elapsed /= ratio;
    m_f104 = (m_u100 != 0) ? ((float)m_u100 / (float)len) : 0.0f;
    m_fFC = elapsed;
    if (elapsed < 0.0f) {
        m_field34 = elapsed - m_field34;
    } else {
        m_field34 = elapsed + m_field34;
    }
    if (!alive) {
        m_state = 7;
    }
    m_fAC = a2;
    m_uA8_lo = 0;
    if (m_state != 7) {
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            if (p.data->type == 2) {
                float curTime = m_fAC;
                if (p.value08 != curTime) {
                    p.value08 = curTime;
                    p.value0c = p.data->Evaluate(curTime);
                }
                switch (p.data->subType) {
                case 3:
                case 4:
                case 7:
                case 8:
                    m_b15a = 0;
                    break;
                default:
                    break;
                }
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403af580
int32_t SoundNodeLayer::vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st > 3) {
        return st;
    }
    bool anyActive = false;
    if (st == 3) {
        if (a2 == 1) {
            if (a3 != 0.0f) {
                for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                    if (child->vfn_12(a1, 1, a3, 0) != 7) {
                        anyActive = true;
                    }
                }
                if (!anyActive) {
                    m_state = 7;
                }
                return m_state;
            }
        } else if (a2 == 0 || a2 == 6) {
            uint32_t dur = m_f98;
            if (dur != 0) {
                if (m_fd0 > 0.0f) {
                    uint32_t mode = m_data->flags & 0xc00000;
                    m_rampPow = m_f9c_f;
                    m_rampDur = dur;
                    m_fd0 = 0.0f;
                    m_fd4 = 0.0f;
                    m_fcc = m_fc8;
                    switch (mode) {
                    case 0x400000:
                        m_rampType = 1;
                        break;
                    case 0x800000:
                        m_rampType = 2;
                        break;
                    case 0xc00000:
                        m_rampType = 3;
                        break;
                    default:
                        m_rampType = 0;
                        break;
                    }
                }
                goto done;
            }
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_12(a1, 1, 0.0f, 0) != 7) {
                    anyActive = true;
                }
            }
            if (!anyActive) {
                m_state = 7;
            }
            goto done;
        } else {
            uint32_t dur = (a3 > 0.0f) ? (uint32_t)((float)a4 * a3) : 0u;
            if (dur != 0) {
                if (m_fd0 > 0.0f) {
                    switch ((int32_t)a2) {
                    case 3:
                    case 8:
                        m_rampType = 1;
                        m_rampPow = 0.0f;
                        m_rampDur = dur;
                        m_fd0 = 0.0f;
                        m_fd4 = 0.0f;
                        m_fcc = m_fc8;
                        break;
                    case 4:
                    case 9:
                        m_rampType = 2;
                        m_rampPow = 0.0f;
                        m_rampDur = dur;
                        m_fd0 = 0.0f;
                        m_fd4 = 0.0f;
                        m_fcc = m_fc8;
                        break;
                    case 5:
                    case 10:
                        m_rampType = 3;
                        m_rampPow = 0.0f;
                        m_rampDur = dur;
                        m_fd0 = 0.0f;
                        m_fd4 = 0.0f;
                        m_fcc = m_fc8;
                        break;
                    default:
                        m_rampType = 0;
                        m_rampPow = 0.0f;
                        m_rampDur = dur;
                        m_fd0 = 0.0f;
                        m_fd4 = 0.0f;
                        m_fcc = m_fc8;
                        break;
                    }
                }
                goto done;
            }
            for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_12(a1, 1, 0.0f, 0) != 7) {
                    anyActive = true;
                }
            }
            if (!anyActive) {
                m_state = 7;
            }
            goto done;
        }
    }
    for (SoundNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_12(a1, 1, 0.0f, 0) != 7) {
            anyActive = true;
        }
    }
    if (!anyActive) {
        m_state = 7;
    }
done:
    return m_state;
}

static const float s_invSqrtN[3] = {
    0.7071067690849304f,
    0.5773502588272095f,
    0.5f,
};

// FUNCTION: KTSL2 0x1403b2990
int32_t SoundNodeWave::vfn_33(uint32_t a1, void* a2, void* a3, bool a4) {
    uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
    VoiceSubItem* item = m_voiceList.m_head;
    if (item == NULL) {
        return -4;
    }
    float gain = m_owner->m_f290;
    if ((m_b6a && !a4) || (!m_b6a && a4)) {
        m_uDC |= 1;
    }
    float scale1 = 1.0f;
    float scale2 = 1.0f;
    if ((m_data->flags & 1) == 0 && tracks > 1) {
        const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
        float diff = 1.0f - s_invSqrtN[tracks - 2];
        scale1 = 1.0f - diff * cfg->m_fA84;
        scale2 = 1.0f - diff * cfg->m_fA88;
    }
    VoiceCmdSlot* cmdBase = (VoiceCmdSlot*)a3;
    bool anyActive = false;
    uint32_t voiceIdx = 0;
    while (item != NULL) {
        VoiceCmdSlot* cmd = &cmdBase[item->m_trackIdx];
        if ((m_uDC & 0x10) != 0) {
            if (m_fB0 <= 0.0f) {
                item->SetStopFlag(cmd);
            } else {
                item->SetFadeStop(cmd, m_fB0);
            }
        }
        if (item->m_active30) {
            anyActive = true;
            if ((m_uDC & 1) != 0) {
                if (BuildMixMatrix(tracks, cmd, voiceIdx, gain, a4, scale1, scale2) != 0) {
                    cmd->flags |= 0x200;
                }
            }
            if ((m_uDC & 2) != 0) {
                float pitchRatio = exp2f(m_f100) * m_f104;
                cmd->flags |= 0x80;
                cmd->pitchRatio = pitchRatio;
            }
            if ((m_uDC & 4) != 0) {
                cmd->lpf = m_f108;
                cmd->flags |= 0x400;
            }
            if ((m_uDC & 8) != 0) {
                cmd->hpf = m_f10c;
                cmd->flags |= 0x800;
            }
            if (item->m_paused31) {
                if (gain > 0.0f) {
                    item->SetResume(cmd);
                }
            } else if (gain == 0.0f) {
                item->SetPause(cmd);
            }
        }
        item = item->m_next;
        ++voiceIdx;
    }
    m_uDC = 0;
    m_b6a = a4;
    if (!anyActive) {
        return -46;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b2cc0
int32_t SoundNodeWaveParam::vfn_33(uint32_t a1, void* a2, void* a3, bool a4) {
    uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
    VoiceSubItem* item = m_voiceList.m_head;
    if (item == NULL) {
        return -4;
    }
    float gain = m_owner->m_f290;
    if ((m_b62 && !a4) || (!m_b62 && a4)) {
        m_u10c |= 1;
    }
    float scale1 = 1.0f;
    float scale2 = 1.0f;
    if ((m_data->flags & 1) == 0 && tracks > 1) {
        const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
        float diff = 1.0f - s_invSqrtN[tracks - 2];
        scale1 = 1.0f - diff * cfg->m_fA84;
        scale2 = 1.0f - diff * cfg->m_fA88;
    }
    VoiceCmdSlot* cmdBase = (VoiceCmdSlot*)a3;
    bool anyActive = false;
    uint32_t voiceIdx = 0;
    while (item != NULL) {
        VoiceCmdSlot* cmd = &cmdBase[item->m_trackIdx];
        if ((m_u10c & 0x10) != 0) {
            if (m_fD0 <= 0.0f) {
                item->SetStopFlag(cmd);
            } else {
                item->SetFadeStop(cmd, m_fD0);
            }
        }
        if (item->m_active30) {
            anyActive = true;
            if ((m_u10c & 1) != 0) {
                if (BuildMixMatrix(tracks, cmd, voiceIdx, gain, a4, scale1, scale2) != 0) {
                    cmd->flags |= 0x200;
                }
            }
            if ((m_u10c & 2) != 0) {
                float pitchRatio = exp2f(m_f130) * m_f134;
                cmd->flags |= 0x80;
                cmd->pitchRatio = pitchRatio;
            }
            if ((m_u10c & 4) != 0) {
                cmd->lpf = m_f138;
                cmd->flags |= 0x400;
            }
            if ((m_u10c & 8) != 0) {
                cmd->hpf = m_f13c;
                cmd->flags |= 0x800;
            }
            if (item->m_paused31) {
                if (gain > 0.0f) {
                    item->SetResume(cmd);
                }
            } else if (gain == 0.0f) {
                item->SetPause(cmd);
            }
        }
        item = item->m_next;
        ++voiceIdx;
    }
    m_u10c = 0;
    m_b62 = a4;
    if (!anyActive) {
        return -46;
    }
    return 0;
}

// ============================================================================
// Batch 3B-1: 6 functions (vfn_16 x4, vfn_32 x2)
// ============================================================================

// FUNCTION: KTSL2 0x1403b0d70
int32_t SoundNodeLayer::vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        if (m_delayCur < m_delayTotal) {
            m_state = 2;
            m_field34 = (float)m_delayCur * m_f80_f / (float)m_delayTotal;
        } else {
            m_field34 = m_f80_f;
            m_state = 3;
        }
        break;
    case 2:
        m_delayCur += a3;
        if (m_delayCur < m_delayTotal) {
            m_field34 = (float)m_delayCur * m_f80_f / (float)m_delayTotal;
        } else {
            m_field34 = m_f80_f;
            m_state = 3;
        }
        break;
    default:
        break;
    }
    if (m_fe4 && m_fe5) {
        uint32_t t = (m_delayTotal > m_uBC) ? (m_fe0 - m_uBC + m_delayTotal) : m_fe0;
        for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
            c->vfn_38(t);
        }
        m_fe5 = false;
    }
    if (m_state == 3) {
        bool hasDelta = (a3 != 0);
        if ((!m_fe4 || (uint32_t)(m_fe0 - a2) >= 0x7fffffffu) && hasDelta && m_rampDur > 0) {
            reinterpret_cast<ParamRamp*>(&m_rampType)->Step(a3);
        }
        if (m_rampDur <= 0 && m_fc8 == 0.0f) {
            for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
                c->vfn_12(a4, 1, 0.0f, 0);
            }
        }
        bool anyAlive = false;
        float maxPos = -1.0f;
        bool anyFlag = false;
        float minNeg = 0.0f;
        for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
            bool childFlag = false;
            if (c->vfn_16(a1, a2, a3, a4, a5 + m_f74_f, &childFlag, a7) != 7) {
                anyAlive = true;
            }
            if (childFlag) {
                anyFlag = true;
                if (outFlag != NULL) {
                    *outFlag = true;
                }
            }
            float val = c->GetField34();
            if (val < 0.0f) {
                if (val < minNeg) {
                    minNeg = val;
                }
            } else {
                if (val > maxPos) {
                    maxPos = val;
                }
            }
        }
        if (!anyAlive) {
            m_state = 7;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_f80_f;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_f80_f;
        }
        if (hasDelta && m_state != 7) {
            if (anyFlag || m_u60 != 0) {
                if (m_u60 == 0) {
                    m_u60 = (uint32_t)(m_f64 * (float)a1);
                }
                if (~m_u60 > a3) {
                    m_u60 += a3;
                } else {
                    m_u60 = 0xffffffffu;
                }
                m_f64 = (float)m_u60 / (float)a1;
            }
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                if (p.data->type != 2) {
                    continue;
                }
                float curTime = m_f64;
                if (p.value08 != curTime) {
                    p.value08 = curTime;
                    p.value0c = p.data->Evaluate(curTime);
                }
                switch (p.data->subType) {
                case 3:
                case 4:
                    if ((m_data->flags & 0x2000000) == 0) {
                        m_fe6 = 0xf;
                    }
                    break;
                case 7:
                case 8:
                    if ((m_data->flags & 0x2000000) != 0) {
                        m_fe6 = 0xf;
                    }
                    break;
                case 10:
                    if ((m_data->flags & 0x4000) == 0) {
                        static_cast<EnvelopeA*>(m_env)->m_f0c = p.value0c;
                    }
                    break;
                case 9:
                    if ((m_data->flags & 0x4000) == 0) {
                        static_cast<EnvelopeA*>(m_env)->m_f08 = p.value0c;
                    }
                    break;
                case 12:
                    if ((m_data->flags & 0x4000) == 0) {
                        static_cast<EnvelopeA*>(m_env)->m_f10 = p.value0c;
                    }
                    break;
                case 16:
                    if ((m_data->flags & 0x4000) == 0) {
                        static_cast<EnvelopeA*>(m_env)->m_f14 = p.value0c;
                    }
                    break;
                case 17:
                    if ((m_data->flags & 0x4000) == 0) {
                        static_cast<EnvelopeA*>(m_env)->m_f18 = p.value0c;
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403b1840
int32_t SoundNodeWave::vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void*, float a5, bool* outFlag, void*) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        m_field34 = m_fCC;
        m_state = (m_fAC > 0.0f) ? 2 : 3;
        break;
    case 2:
        if (m_fAC > 0.0f) {
            if (a3 != 0) {
                float rate = (a5 == 0.0f) ? 1.0f : exp2f(a5);
                m_fC4 += ((float)a3 / (float)a1) * rate;
            }
            if (m_fC4 < m_fAC) {
                m_field34 = m_fC4 + m_fCC;
            } else {
                m_field34 = m_fAC + m_fCC;
                m_state = 3;
            }
        } else {
            m_state = 3;
        }
        break;
    case 5: {
        float pitch = a5 + m_fA8;
        m_uC0 += a3;
        float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
        uint32_t len = m_u74 - m_u78;
        if (m_u7c == 0xffffffffu) {
            if (m_fD4 >= 1.0f) {
                m_field34 = -((float)(len - m_uC8) / (float)m_u70 / rate);
            } else {
                uint32_t pos = (uint32_t)((float)len * m_fD4);
                if (pos >= m_uC8) {
                    m_field34 = (float)(pos - m_uC8) / (float)m_u70 / rate;
                } else {
                    m_field34 = 0.0f;
                }
            }
        } else {
            uint32_t pos = (uint32_t)((float)len * m_fD4);
            uint32_t samples;
            if (pos >= m_uC8) {
                samples = pos - m_uC8;
            } else {
                uint32_t loopStart = m_u7c - m_u78;
                if (pos > loopStart) {
                    samples = pos - m_uC8 - loopStart + len;
                } else {
                    samples = len - m_uC8;
                }
            }
            m_field34 = (float)samples / (float)m_u70 / rate;
        }
        if (m_field34 < 0.0f) {
            m_field34 -= m_fAC;
        } else {
            m_field34 += m_fAC;
        }
        if (m_voiceList.m_count == 0) {
            m_state = 7;
        } else if (outFlag != NULL) {
            *outFlag = true;
        }
        break;
    }
    case 6: {
        if (a3 != 0) {
            float pitch = a5 + m_fA8;
            m_uC0 += a3;
            float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
            uint32_t len = m_u74 - m_u78;
            uint32_t adv = (uint32_t)((float)(m_u70 * a3) * rate / (float)a1);
            m_uD0 += adv;
            if (m_u7c == 0xffffffffu) {
                if (m_uD0 >= len) {
                    m_uD0 = len;
                    m_fD4 = 1.0f;
                    m_field34 = -((float)(len - m_uC8) / (float)m_u70 / rate);
                } else {
                    m_fD4 = (float)m_uD0 / (float)len;
                    m_field34 = (float)(m_uD0 - m_uC8) / (float)m_u70 / rate;
                }
            } else {
                uint32_t loopStart = m_u7c - m_u78;
                if (m_uD0 >= len) {
                    m_uD0 = loopStart + (m_uD0 - loopStart) % (len - loopStart);
                }
                m_fD4 = (float)m_uD0 / (float)len;
                if (m_uD0 >= m_uC8) {
                    m_field34 = (float)(m_uD0 - m_uC8) / (float)m_u70 / rate;
                } else {
                    m_field34 = (float)(len + (m_uD0 - m_uC8 - loopStart)) / (float)m_u70 / rate;
                }
            }
            m_uD8 = a2;
            if (m_field34 < 0.0f) {
                m_field34 -= m_fAC;
                m_state = 7;
                break;
            }
            m_field34 += m_fAC;
        }
        if (outFlag != NULL) {
            *outFlag = false;
        }
        break;
    }
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403b1d80
int32_t SoundNodeGroup::vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        if (m_fb0 < m_fa8) {
            m_state = 2;
            m_field34 = (float)m_fb0 * m_f8c_f / (float)m_fa8;
        } else {
            m_field34 = m_f8c_f;
            m_state = 3;
        }
        break;
    case 2:
        m_fb0 += a3;
        if (m_fb0 < m_fa8) {
            m_field34 = (float)m_fb0 * m_f8c_f / (float)m_fa8;
        } else {
            m_field34 = m_f8c_f;
            m_state = 3;
        }
        break;
    default:
        break;
    }
    if (m_fb8) {
        uint32_t t = (m_fa8 > m_fac) ? (m_fb4 - m_fac + m_fa8) : m_fb4;
        for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
            c->vfn_38(t);
        }
        m_fb8 = false;
    }
    if (m_state == 3) {
        if (m_u7c != 0) {
            m_fb0 += a3;
            if (m_fb0 >= m_u7c + m_fa8) {
                m_u7c = 0;
                for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
                    c->vfn_12(a4, 2, m_f94_f, a1);
                }
            }
        }
        bool anyFlag = false;
        bool anyAlive = false;
        float maxPos = -1.0f;
        float minNeg = 0.0f;
        for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
            bool childFlag = false;
            if (c->vfn_16(a1, a2, a3, a4, a5 + m_f88_f, &childFlag, a7) != 7) {
                anyAlive = true;
            }
            if (childFlag) {
                anyFlag = true;
                if (outFlag != NULL) {
                    *outFlag = true;
                }
            }
            float val = c->GetField34();
            if (val < 0.0f) {
                if (val < minNeg) {
                    minNeg = val;
                }
            } else {
                if (val > maxPos) {
                    maxPos = val;
                }
            }
        }
        if (!anyAlive) {
            m_state = 7;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_f8c_f;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_f8c_f;
        }
        if (a3 != 0 && m_state != 7) {
            if (anyFlag || m_u60 != 0) {
                if (m_u60 == 0) {
                    m_u60 = (uint32_t)(m_f64 * (float)a1);
                }
                if (~m_u60 > a3) {
                    m_u60 += a3;
                } else {
                    m_u60 = 0xffffffffu;
                }
                m_f64 = (float)m_u60 / (float)a1;
            }
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                if (p.data->type != 2) {
                    continue;
                }
                float curTime = m_f64;
                if (p.value08 != curTime) {
                    p.value08 = curTime;
                    p.value0c = p.data->Evaluate(curTime);
                }
                switch (p.data->subType) {
                case 3:
                case 4:
                case 7:
                case 8:
                    m_fb9 = 0xf;
                    break;
                default:
                    break;
                }
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403b2270
int32_t SoundNodeWaveParam::vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void*, float a5, bool* outFlag, void*) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        if (m_uF4 < m_uE8) {
            m_state = 2;
            m_field34 = (float)m_uF4 * m_fC8 / (float)m_uE8 + m_fFC;
        } else {
            m_state = 3;
            m_field34 = m_fFC + m_fC8;
        }
        break;
    case 2:
        m_uF4 += a3;
        if (m_uF4 < m_uE8) {
            m_field34 = (float)m_uF4 * m_fC8 / (float)m_uE8 + m_fFC;
        } else {
            m_state = 3;
            m_field34 = m_fFC + m_fC8;
        }
        break;
    case 5: {
        if (a3 != 0) {
            m_uF0 += a3;
            if (m_uA8_lo == 0) {
                m_uA8_lo = (uint32_t)(m_fAC * (float)a1);
            }
            if (~m_uA8_lo > a3) {
                m_uA8_lo += a3;
            } else {
                m_uA8_lo = 0xffffffffu;
            }
            m_fAC = (float)m_uA8_lo / (float)a1;
        }
        float pitch = a5 + m_fC4;
        float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
        uint32_t len = m_u6c - m_u70;
        if (m_u74 == 0xffffffffu) {
            if (m_f104 >= 1.0f) {
                m_field34 = -((float)(len - m_uF8) / (float)m_u68 / rate);
            } else {
                uint32_t pos = (uint32_t)((float)len * m_f104);
                if (pos >= m_uF8) {
                    m_field34 = (float)(pos - m_uF8) / (float)m_u68 / rate;
                } else {
                    m_field34 = 0.0f;
                }
            }
        } else {
            uint32_t pos = (uint32_t)((float)len * m_f104);
            uint32_t samples;
            if (pos >= m_uF8) {
                samples = pos - m_uF8;
            } else {
                uint32_t loopStart = m_u74 - m_u70;
                if (pos > loopStart) {
                    samples = pos - m_uF8 - loopStart + len;
                } else {
                    samples = len - m_uF8;
                }
            }
            m_field34 = (float)samples / (float)m_u68 / rate;
        }
        if (m_field34 < 0.0f) {
            m_field34 -= m_fC8;
        } else {
            m_field34 += m_fC8;
        }
        if (m_voiceList.m_count == 0) {
            m_state = 7;
        } else {
            if (outFlag != NULL) {
                *outFlag = true;
            }
            if (m_uB8 != 0) {
                m_uF4 += a3;
                if (m_uF4 >= m_uB8 + m_uE8) {
                    m_u10c |= 0x10;
                    m_uB8 = 0;
                    m_b63 = true;
                }
            }
        }
        break;
    }
    case 6: {
        if (a3 != 0) {
            m_uF0 += a3;
            if (m_uA8_lo == 0) {
                m_uA8_lo = (uint32_t)(m_fAC * (float)a1);
            }
            if (~m_uA8_lo > a3) {
                m_uA8_lo += a3;
            } else {
                m_uA8_lo = 0xffffffffu;
            }
            m_fAC = (float)m_uA8_lo / (float)a1;
            float pitch = a5 + m_fC4;
            float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
            uint32_t len = m_u6c - m_u70;
            uint32_t adv = (uint32_t)((float)(m_u68 * a3) * rate / (float)a1);
            m_u100 += adv;
            if (m_u74 == 0xffffffffu) {
                if (m_u100 >= len) {
                    m_u100 = len;
                    m_f104 = 1.0f;
                    m_field34 = -((float)(len - m_uF8) / (float)m_u68 / rate);
                } else {
                    m_f104 = (float)m_u100 / (float)len;
                    m_field34 = (float)(m_u100 - m_uF8) / (float)m_u68 / rate;
                }
            } else {
                uint32_t loopStart = m_u74 - m_u70;
                if (m_u100 >= len) {
                    m_u100 = loopStart + (m_u100 - loopStart) % (len - loopStart);
                }
                m_f104 = (float)m_u100 / (float)len;
                if (m_u100 >= m_uF8) {
                    m_field34 = (float)(m_u100 - m_uF8) / (float)m_u68 / rate;
                } else {
                    m_field34 = (float)(len + (m_u100 - m_uF8 - loopStart)) / (float)m_u68 / rate;
                }
            }
            m_u108 = a2;
            if (m_field34 < 0.0f) {
                m_field34 -= m_fC8;
                m_state = 7;
                break;
            }
            m_field34 += m_fC8;
        }
        if (outFlag != NULL) {
            *outFlag = false;
        }
        if (m_uB8 != 0) {
            m_uF4 += a3;
            if (m_uF4 >= m_uB8 + m_uE8) {
                m_uB8 = 0;
                m_state = 7;
            }
        }
        break;
    }
    default:
        break;
    }
    if (a3 != 0 && m_state != 7) {
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            if (p.data->type != 2) {
                continue;
            }
            float curTime = m_fAC;
            if (p.value08 != curTime) {
                p.value08 = curTime;
                p.value0c = p.data->Evaluate(curTime);
            }
            switch (p.data->subType) {
            case 3:
            case 4:
            case 7:
            case 8:
                m_b15a = 0;
                break;
            default:
                break;
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403adb20
int32_t SoundNodeWave::vfn_32(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6) {
    if (m_refA == NULL) {
        return -4;
    }
    const uint8_t* assetBase = m_refA->m_data;
    if (*(const uint32_t*)(assetBase + 0x10) == 0) {
        return -4;
    }
    uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
    const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
    if (hdr == NULL) {
        return -4;
    }
    uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
    VoiceSubItem* item = m_voiceList.m_head;
    if (item == NULL) {
        return -4;
    }
    uint32_t curPos = m_uD0;
    uint32_t magic = *(const uint32_t*)hdr;
    switch (magic) {
    case 0x4ebdfd41u:
    case 0x27052510u:
    case 0x2eb6ca6fu:
    case 0x36686fceu:
    case 0x434b42abu:
    case 0xe96fd86au:
    case 0xf973f26fu:
    case 0xfa3dd12bu:
        break;
    default:
        return -37;
    }
    uint32_t codec = *(const uint32_t*)(hdr + 0x10);
    uint32_t sampleRate = *(const uint32_t*)(hdr + 0x14);
    uint32_t totalSamples = *(const uint32_t*)(hdr + 0x18);
    uint32_t startOffset = *(const uint32_t*)(hdr + 0x1c);
    uint32_t loopStart = *(const uint32_t*)(hdr + 0x20);
    float gain = m_owner->m_f290;
    uint32_t delay = 0;
    if (m_b128) {
        delay = m_u124 + m_uC0;
        if (m_uB8 > m_uBC) {
            delay = delay - m_uBC + m_uB8;
        }
    }
    float scale1 = 1.0f;
    float scale2 = 1.0f;
    if ((m_data->flags & 1) == 0 && tracks > 1) {
        const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
        float diff = 1.0f - s_invSqrtN[tracks - 2];
        scale1 = 1.0f - diff * cfg->m_fA84;
        scale2 = 1.0f - diff * cfg->m_fA88;
    }
    VoiceCmdSlot* cmdBase = (VoiceCmdSlot*)a3;
    uint32_t voiceIdx = 0;
    while (item != NULL) {
        VoiceCmdSlot* cmd = &cmdBase[item->m_trackIdx];
        cmd->codec = codec;
        cmd->u0c = 1;
        cmd->sampleRate = sampleRate;
        cmd->totalSamples = totalSamples;
        cmd->startOffset = startOffset;
        cmd->curPos = curPos;
        cmd->loopStart = loopStart;
        cmd->u34 = *(const uint32_t*)((const uint8_t*)m_f40 + 0x90);
        cmd->u38 = 0;
        cmd->delaySamples = 0;
        const uint8_t* extra = NULL;
        switch (*(const uint32_t*)hdr) {
        case 0x27052510u:
        case 0x2eb6ca6fu:
        case 0x36686fceu:
        case 0x434b42abu:
        case 0xe96fd86au: {
            uint32_t offArr = *(const uint32_t*)(hdr + 0x30);
            uint32_t szArr = *(const uint32_t*)(hdr + 0x34);
            cmd->dataPtr = hdr + *(const int32_t*)(hdr + offArr + voiceIdx * 4);
            cmd->dataSize = *(const uint32_t*)(hdr + szArr + voiceIdx * 4);
            uint32_t extraOff = *(const uint32_t*)(hdr + 0x28);
            extra = (extraOff != 0) ? hdr + extraOff : NULL;
            break;
        }
        case 0x4ebdfd41u:
        case 0xf973f26fu:
        case 0xfa3dd12bu: {
            uint32_t offArr = *(const uint32_t*)(hdr + 0x2c);
            uint32_t szArr = *(const uint32_t*)(hdr + 0x30);
            cmd->dataPtr = hdr + *(const int32_t*)(hdr + offArr + voiceIdx * 4);
            cmd->dataSize = *(const uint32_t*)(hdr + szArr + voiceIdx * 4);
            uint32_t extraOff = *(const uint32_t*)(hdr + 0x28);
            extra = (extraOff != 0) ? hdr + extraOff : NULL;
            break;
        }
        default:
            break;
        }
        if (codec == 0x1000) {
            cmd->extra46 = *(const uint16_t*)extra;
            cmd->extra44 = *(const uint16_t*)(extra + 2);
        }
        cmd->u50 = m_uB0;
        cmd->pitchRatio = exp2f(m_f100) * m_f104;
        cmd->lpf = m_f108;
        cmd->hpf = m_f10c;
        if (BuildMixMatrix(tracks, cmd, voiceIdx, gain, a6, scale1, scale2) != 0) {
            if (curPos + startOffset < totalSamples) {
                item->m_f3c = m_fB4;
                item->m_progress34 = (float)curPos / (float)(totalSamples - startOffset);
            } else if (loopStart == 0xffffffffu) {
                item->m_f3c = m_fB4;
                item->m_progress34 = 1.0f;
            } else {
                uint32_t rem = (startOffset + curPos - totalSamples) % (totalSamples - loopStart);
                item->m_f3c = m_fB4;
                item->m_progress34 = (float)(loopStart + rem - startOffset) / (float)(totalSamples - startOffset);
            }
            item->m_u38 = a4;
            item->m_addr28 = (uintptr_t)assetBase;
            item->m_flags30 = 1;
            cmd->flags = 1;
            if (m_b128) {
                cmd->delaySamples = delay;
                cmd->flags = 0x100001;
            }
            if (gain <= 0.0f) {
                item->SetPause(cmd);
            }
        }
        item = item->m_next;
        ++voiceIdx;
    }
    m_uE0 = a5;
    m_b6a = a6;
    m_uDC = 0;
    m_uD8 = a4;
    m_fD4 = m_voiceList.m_head->m_progress34;
    m_state = 5;
    return 0;
}

// FUNCTION: KTSL2 0x1403ae160
int32_t SoundNodeWaveParam::vfn_32(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6) {
    if (m_refA == NULL) {
        return -4;
    }
    const uint8_t* assetBase = m_refA->m_data;
    if (*(const uint32_t*)(assetBase + 0x10) == 0) {
        return -4;
    }
    uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
    const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
    if (hdr == NULL) {
        return -4;
    }
    uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
    VoiceSubItem* item = m_voiceList.m_head;
    if (item == NULL) {
        return -4;
    }
    uint32_t curPos = m_u100;
    uint32_t magic = *(const uint32_t*)hdr;
    switch (magic) {
    case 0x4ebdfd41u:
    case 0x27052510u:
    case 0x2eb6ca6fu:
    case 0x36686fceu:
    case 0x434b42abu:
    case 0xe96fd86au:
    case 0xf973f26fu:
    case 0xfa3dd12bu:
        break;
    default:
        return -37;
    }
    uint32_t codec = *(const uint32_t*)(hdr + 0x10);
    uint32_t sampleRate = *(const uint32_t*)(hdr + 0x14);
    uint32_t totalSamples = *(const uint32_t*)(hdr + 0x18);
    uint32_t startOffset = *(const uint32_t*)(hdr + 0x1c);
    uint32_t loopStart = *(const uint32_t*)(hdr + 0x20);
    float gain = m_owner->m_f290;
    uint32_t delay = 0;
    if (m_b158) {
        delay = m_u154 + m_uF0;
        if (m_uE8 > m_uEC) {
            delay = delay - m_uEC + m_uE8;
        }
    }
    float scale1 = 1.0f;
    float scale2 = 1.0f;
    if ((m_data->flags & 1) == 0 && tracks > 1) {
        const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
        float diff = 1.0f - s_invSqrtN[tracks - 2];
        scale1 = 1.0f - diff * cfg->m_fA84;
        scale2 = 1.0f - diff * cfg->m_fA88;
    }
    VoiceCmdSlot* cmdBase = (VoiceCmdSlot*)a3;
    uint32_t voiceIdx = 0;
    while (item != NULL) {
        VoiceCmdSlot* cmd = &cmdBase[item->m_trackIdx];
        cmd->sampleRate = sampleRate;
        cmd->loopStart = loopStart;
        cmd->codec = codec;
        cmd->u0c = 1;
        cmd->totalSamples = totalSamples;
        cmd->startOffset = startOffset;
        cmd->curPos = curPos;
        cmd->u34 = *(const uint32_t*)&m_fCC;
        cmd->u38 = 0;
        cmd->delaySamples = 0;
        const uint8_t* extra = NULL;
        switch (*(const uint32_t*)hdr) {
        case 0x27052510u:
        case 0x2eb6ca6fu:
        case 0x36686fceu:
        case 0x434b42abu:
        case 0xe96fd86au: {
            uint32_t offArr = *(const uint32_t*)(hdr + 0x30);
            uint32_t szArr = *(const uint32_t*)(hdr + 0x34);
            cmd->dataPtr = hdr + *(const int32_t*)(hdr + offArr + voiceIdx * 4);
            cmd->dataSize = *(const uint32_t*)(hdr + szArr + voiceIdx * 4);
            uint32_t extraOff = *(const uint32_t*)(hdr + 0x28);
            extra = (extraOff != 0) ? hdr + extraOff : NULL;
            break;
        }
        case 0x4ebdfd41u:
        case 0xf973f26fu:
        case 0xfa3dd12bu: {
            uint32_t offArr = *(const uint32_t*)(hdr + 0x2c);
            uint32_t szArr = *(const uint32_t*)(hdr + 0x30);
            cmd->dataPtr = hdr + *(const int32_t*)(hdr + offArr + voiceIdx * 4);
            cmd->dataSize = *(const uint32_t*)(hdr + szArr + voiceIdx * 4);
            uint32_t extraOff = *(const uint32_t*)(hdr + 0x28);
            extra = (extraOff != 0) ? hdr + extraOff : NULL;
            break;
        }
        default:
            break;
        }
        if (codec == 0x1000) {
            cmd->extra46 = *(const uint16_t*)extra;
            cmd->extra44 = *(const uint16_t*)(extra + 2);
        } else if (codec == 0x1001) {
            cmd->extra48 = *(const uint16_t*)extra;
            cmd->extra4a = *(const uint16_t*)(extra + 2);
            cmd->extra4c = *(const uint32_t*)(extra + 4);
        }
        cmd->u50 = m_uD0;
        cmd->pitchRatio = exp2f(m_f130) * m_f134;
        cmd->lpf = m_f138;
        cmd->hpf = m_f13c;
        if (BuildMixMatrix(tracks, cmd, voiceIdx, gain, a6, scale1, scale2) != 0) {
            if (curPos + startOffset < totalSamples) {
                item->m_f3c = m_fD4;
                item->m_progress34 = (float)curPos / (float)(totalSamples - startOffset);
            } else if (loopStart == 0xffffffffu) {
                item->m_f3c = m_fD4;
                item->m_progress34 = 1.0f;
            } else {
                uint32_t rem = (startOffset + curPos - totalSamples) % (totalSamples - loopStart);
                item->m_f3c = m_fD4;
                item->m_progress34 = (float)(loopStart + rem - startOffset) / (float)(totalSamples - startOffset);
            }
            item->m_u38 = a4;
            item->m_addr28 = (uintptr_t)assetBase;
            item->m_flags30 = 1;
            cmd->flags = 1;
            if (m_b158) {
                cmd->delaySamples = delay;
                cmd->flags = 0x100001;
            }
            if (gain <= 0.0f) {
                item->SetPause(cmd);
            }
        }
        item = item->m_next;
        ++voiceIdx;
    }
    m_u110 = a5;
    m_b62 = a6;
    m_u10c = 0;
    m_u108 = a4;
    m_f104 = m_voiceList.m_head->m_progress34;
    m_state = 5;
    return 0;
}

// ============================================================================
// Batch 3B-2: 7 functions (vfn_09 x4, SoundOwner x3)
// ============================================================================

static inline RefCountedAsset* FindNodeOverride(RefCountedAsset* list, uint32_t nodeId, uint32_t paramHash) {
    for (RefCountedAsset* cur = list; cur != NULL; cur = cur->m_dupNext) {
        const uint8_t* d = cur->m_data;
        if (*(const uint32_t*)(d + 0x0c) == nodeId && *(const uint32_t*)(d + 0x10) == paramHash) {
            return cur;
        }
    }
    return NULL;
}

static inline RefCountedAsset* FindBankAssetById(AssetBankMap* bank, uint32_t id) {
    RefCountedAsset* cur = bank->m_root;
    while (cur != NULL) {
        if (cur->m_id30 == id) {
            return cur;
        }
        cur = (id < cur->m_id30) ? cur->m_left : cur->m_right;
    }
    return NULL;
}

static inline int32_t CheckBudgetRange(const EnvBudget* budget, uint32_t cur) {
    if (budget->windowLen == 0) {
        return 1;
    }
    uint32_t start = budget->windowStart;
    if ((uint32_t)(cur - start) > 0x7fffffffu) {
        return 3;
    }
    uint32_t end = start + budget->windowLen;
    if (start > end && cur > start) {
        return 1;
    }
    return (cur < end) ? 1 : 2;
}

static inline void StartRampCurve(ParamRamp* r, int32_t type, uint32_t dur, float power, float target) {
    r->m_curveType = type;
    r->m_start = r->m_current;
    r->m_curvePower = power;
    r->m_target = target;
    r->m_elapsed = 0;
    r->m_duration = dur;
}

// FUNCTION: KTSL2 0x140395c60
int32_t SoundNodeLayer::vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6) {
    if (a6 == NULL) {
        if (m_state != 0) {
            return -4;
        }
    } else {
        if (m_state != 7) {
            return -4;
        }
        if (a6->loopCount >= 0 && a6->loopCount == m_field38) {
            return 0;
        }
        m_field38 = a6->loopCount;
    }
    RefCountedAsset* ovrList = (RefCountedAsset*)a3;
    RefCountedAsset* ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xb7216660u);
    const uint8_t* raw;
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f74_f)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x10) != 0) {
            m_f74_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x28), a2);
        } else {
            m_f74_f = *(const float*)(raw + 0x28);
        }
    }
    PlayRestartParam localRestart;
    localRestart.loopCount = 0;
    localRestart.playTime = 0.0f;
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4d07a3f0u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f80_f)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x20) != 0) {
            m_f80_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x2c), a2);
        } else {
            m_f80_f = *(const float*)(raw + 0x2c);
        }
    }
    if (a6 != NULL && m_f80_f > 0.0f) {
        localRestart.loopCount = a6->loopCount;
        if (m_f80_f > localRestart.playTime) {
            m_f80_f -= localRestart.playTime;
            localRestart.playTime = 0.0f;
        } else {
            localRestart.playTime -= m_f80_f;
            m_f80_f = 0.0f;
        }
        a6 = &localRestart;
    }
    float* outDur = (float*)a5;
    if (m_f80_f > 0.0f) {
        m_delayTotal = (uint32_t)((float)a1 * m_f80_f);
        *outDur += m_f80_f;
    } else {
        m_delayTotal = 0;
        *outDur = 0.0f;
    }
    bool anyAlive = false;
    for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
        float childDur = 0.0f;
        int32_t rc = c->vfn_09(a1, a2, a3, a4 + m_f74_f, &childDur, a6);
        if (rc != 0) {
            return rc;
        }
        if (childDur > *outDur) {
            *outDur = childDur;
        }
        if (c->GetState() != 7) {
            anyAlive = true;
        }
    }
    uint32_t volMode = m_data->flags & 0x1000001u;
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), (volMode == 1) ? 0x0023c291u : 0x063f491fu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f68)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x02) != 0) {
            m_f68 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x1c), a2);
        } else {
            m_f68 = *(const float*)(raw + 0x1c);
        }
    }
    ovr = (volMode == 1) ? FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xdbc0391fu) : NULL;
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f6c)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x04) != 0) {
            m_f6c = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x20), a2);
        } else {
            m_f6c = *(const float*)(raw + 0x20);
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xfed46f3bu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f70)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x08) != 0) {
            m_f70 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x24), a2);
        } else {
            m_f70 = *(const float*)(raw + 0x24);
        }
    }
    if (m_f84 >= 0.0f) {
        m_f94 = 0;
        m_f8c = (uint32_t)((float)a1 * m_f84);
        m_f90 = m_u88;
    } else {
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xe4b15bceu);
        float fadeIn;
        {
            float tmp = 0.0f;
            if (ovr != NULL && ovr->EvalOverride(a2, &tmp)) {
                fadeIn = tmp;
            } else {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x40) != 0) {
                    fadeIn = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x30), a2);
                } else {
                    fadeIn = *(const float*)(raw + 0x30);
                }
            }
        }
        if (fadeIn > 0.0f) {
            m_f8c = (uint32_t)((float)a1 * fadeIn);
        }
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x12e4058au);
        if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_f94)) {
            raw = (const uint8_t*)m_data;
            uint32_t magic = *(const uint32_t*)raw;
            if ((magic == 0x0bdc8302u || magic == 0xedba4ca1u) && (raw[0x70] & 1) != 0) {
                m_f94 = *(const uint32_t*)(raw + 0x74);
            } else {
                m_f94 = 0;
            }
        }
        switch (m_data->flags & 0x300000u) {
        case 0x100000u: m_f90 = 1; break;
        case 0x200000u: m_f90 = 2; break;
        case 0x300000u: m_f90 = 3; break;
        default:        m_f90 = 0; break;
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x12d89f21u);
    float fadeOut;
    {
        float tmp = 0.0f;
        if (ovr != NULL && ovr->EvalOverride(a2, &tmp)) {
            fadeOut = tmp;
        } else {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x80) != 0) {
                fadeOut = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x34), a2);
            } else {
                fadeOut = *(const float*)(raw + 0x34);
            }
        }
    }
    if (fadeOut > 0.0f) {
        m_f98 = (uint32_t)((float)a1 * fadeOut);
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xaafb2ce5u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f9c_f)) {
        raw = (const uint8_t*)m_data;
        uint32_t magic = *(const uint32_t*)raw;
        if ((magic == 0x0bdc8302u || magic == 0xedba4ca1u) && (raw[0x70] & 2) != 0) {
            m_f9c = *(const uint32_t*)(raw + 0x78);
        } else {
            m_f9c = 0;
        }
    }
    if ((m_data->flags & 0x2000000u) != 0) {
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xfd9ba16bu);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_fa0_f)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x100) != 0) {
                m_fa0_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x38), a2);
            } else {
                m_fa0_f = *(const float*)(raw + 0x38);
            }
        }
        if (m_fa0_f < -1.0f) {
            m_fa0_f = -1.0f;
        } else if (m_fa0_f > 1.0f) {
            m_fa0_f = 1.0f;
        }
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x3d0ae7b0u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_fa4)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x200) != 0) {
                m_fa4 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x3c), a2);
            } else {
                m_fa4 = *(const float*)(raw + 0x3c);
            }
        }
        if (m_fa4 < -1.0f) {
            m_fa4 = -1.0f;
        } else if (m_fa4 > 1.0f) {
            m_fa4 = 1.0f;
        }
    } else {
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xb27bd82du);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_fa0_f)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x100) != 0) {
                m_fa0_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x38), a2);
            } else {
                m_fa0_f = *(const float*)(raw + 0x38);
            }
        }
        if (m_fa0_f > 3.1415927410125732f) {
            m_fa0_f = 3.1415927410125732f;
        } else if (m_fa0_f < -3.1415927410125732f) {
            m_fa0_f = -3.1415927410125732f;
        }
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x756d4b45u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_fa4)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x200) != 0) {
                m_fa4 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x3c), a2);
            } else {
                m_fa4 = *(const float*)(raw + 0x3c);
            }
        }
        if (m_fa4 < 0.0f) {
            m_fa4 = 0.0f;
        } else if (m_fa4 > 1.0f) {
            m_fa4 = 1.0f;
        }
    }
    if ((m_data->flags & 0x4000) == 0) {
        float envMin = 0.0f;
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4f97a8d9u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &envMin)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x1000) != 0) {
                envMin = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x40), a2);
            } else {
                envMin = *(const float*)(raw + 0x40);
            }
        }
        float envMax = 0.0f;
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4f93f778u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &envMax)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x2000) != 0) {
                envMax = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x44), a2);
            } else {
                envMax = *(const float*)(raw + 0x44);
            }
        }
        float envF14 = 0.0f;
        float envF18 = 0.0f;
        raw = (const uint8_t*)m_data;
        uint32_t magic = *(const uint32_t*)raw;
        if (magic == 0x0bdc8302u || magic == 0x29feb963u || magic == 0xedba4ca1u) {
            ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0xdab0ecf1u);
            if (ovr == NULL || !ovr->EvalOverride(a2, &envF14)) {
                if ((m_data->flags & 0x4000000u) != 0) {
                    envF14 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x68), a2);
                } else {
                    envF14 = *(const float*)(raw + 0x68);
                }
            }
            if (envF14 > 0.0f) {
                ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x8284968cu);
                if (ovr == NULL || !ovr->EvalOverride(a2, &envF18)) {
                    if ((m_data->flags & 0x8000000u) != 0) {
                        envF18 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x6c), a2);
                    } else {
                        envF18 = *(const float*)(raw + 0x6c);
                    }
                }
            }
        } else {
            ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0xdab0ecf1u);
            if (ovr != NULL && ovr->EvalOverride(a2, &envF14)) {
                if (envF14 > 0.0f) {
                    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x8284968cu);
                    if (ovr == NULL || !ovr->EvalOverride(a2, &envF18)) {
                        envF18 = 0.0f;
                    }
                }
            } else {
                envF14 = 0.0f;
            }
        }
        float envF10 = 0.0f;
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x0cdc11eau);
        if (ovr == NULL || !ovr->EvalOverride(a2, &envF10)) {
            raw = (const uint8_t*)m_data;
            if (*(const uint32_t*)raw == 0xedba4ca1u) {
                if ((m_data->flags & 0x20000000u) != 0) {
                    envF10 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x88), a2);
                } else {
                    envF10 = *(const float*)(raw + 0x88);
                }
            }
        }
        EnvelopeA* env = static_cast<EnvelopeA*>(m_env);
        env->m_f08 = envMin;
        env->m_f0c = envMax;
        env->m_f10 = (envF10 > 0.0f) ? envF10 : envMax;
        env->m_f14 = envF14;
        env->m_f18 = envF18;
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x491258a5u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fb0)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x8000) != 0) {
            m_fb0 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x4c), a2);
        } else {
            m_fb0 = *(const float*)(raw + 0x4c);
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xd7e43007u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fb4)) {
        raw = (const uint8_t*)m_data;
        if (*(const uint32_t*)raw == 0xedba4ca1u) {
            if ((m_data->flags & 0x10000000u) != 0) {
                m_fb4 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x84), a2);
            } else {
                m_fb4 = *(const float*)(raw + 0x84);
            }
        } else {
            m_fb4 = -1.0f;
        }
    }
    raw = (const uint8_t*)m_data;
    uint32_t magic = *(const uint32_t*)raw;
    if (magic == 0x0bdc8302u || magic == 0x29feb963u || magic == 0x4820efc4u || magic == 0xedba4ca1u) {
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x3ade31f1u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f78_f)) {
            if ((m_data->flags & 0x400) != 0) {
                m_f78_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x60), a2);
            } else {
                m_f78_f = *(const float*)(raw + 0x60);
            }
        }
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x3ade3175u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f7c_f)) {
            if ((m_data->flags & 0x800) != 0) {
                m_f7c_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x64), a2);
            } else {
                m_f7c_f = *(const float*)(raw + 0x64);
            }
        }
    } else {
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x3ade31f1u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f78_f)) {
            m_f78 = 0;
        }
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x3ade3175u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f7c_f)) {
            m_f7c = 0;
        }
    }
    m_fd4 = 0.0f;
    m_rampDur = 0;
    if (m_f8c > 0) {
        ParamRamp* ramp = reinterpret_cast<ParamRamp*>(&m_rampType);
        ramp->m_curveType = 0;
        ramp->m_current = 0.0f;
        ramp->m_start = 0.0f;
        ramp->m_target = 0.0f;
        StartRampCurve(reinterpret_cast<ParamRamp*>(&m_rampType), (int32_t)m_f90, m_f8c, *(const float*)&m_f94, 1.0f);
    } else {
        m_rampType = 0;
        m_fd0 = 1.0f;
        m_fcc = 1.0f;
        m_fc8 = 1.0f;
    }
    m_field34 = 0.0f;
    m_uBC = 0;
    m_delayCur = 0;
    m_state = anyAlive ? 1 : 7;
    m_fe0 = 0;
    m_fe4 = false;
    m_fe5 = false;
    return 0;
}

// FUNCTION: KTSL2 0x140396fe0
int32_t SoundOwner::StartPlay(uint32_t sampleRate, void* rng, RefCountedAsset** outP270, SoundOwnerSub278** outP278, AssetBankMap* overrideBank) {
    if (m_state != 0) {
        return -4;
    }
    if ((m_holder120.m_dirty & 1) != 0) {
        IntrusiveList<VoiceSubItem> dummyList;
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_10(&dummyList);
        }
        return -46;
    }
    uint32_t bankId;
    if ((m_flags & 4) == 0 && m_asset != NULL) {
        bankId = m_asset->m_id30;
    } else {
        bankId = 0;
    }
    RefCountedAsset* ovr = FindBankAssetById(overrideBank, bankId);
    bool anyAlive = false;
    float maxDur = 0.0f;
    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        float dur = 0.0f;
        int32_t rc = node->vfn_09(sampleRate, rng, ovr, 0.0f, &dur, NULL);
        if (rc != 0) {
            IntrusiveList<VoiceSubItem> dummyList;
            for (SoundNodeBase* n2 = m_tree.m_root; n2 != NULL; n2 = n2->m_nextSibling) {
                n2->vfn_10(&dummyList);
            }
            return -46;
        }
        if (dur > maxDur) {
            maxDur = dur;
        }
        if (node->GetState() != 7) {
            anyAlive = true;
        }
    }
    if (!anyAlive) {
        return -46;
    }
    m_holder1d0.m_f0c = maxDur;
    AssetHolderA8* h1 = &m_holder1d0;
    h1->m_f14 = 0.0f;
    h1->m_f18 = 0.0f;
    float seekTime = 0.0f;
    if ((m_holder120.m_dirty & 0x800) != 0) {
        m_holder178.Set800(m_holder120.m_f54);
        seekTime = m_holder120.m_f54;
    } else {
        seekTime = m_f100;
        if (seekTime > 0.0f && (m_flags & 0x80) == 0) {
            seekTime *= maxDur;
        }
    }
    if (seekTime > 0.0f) {
        bool seekAlive = false;
        float minNeg = 0.0f;
        float maxPos = -1.0f;
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            if (node->vfn_15(0.0f, seekTime) != 7) {
                seekAlive = true;
            }
            float val = node->GetField34();
            if (val < 0.0f) {
                if (val < minNeg) {
                    minNeg = val;
                }
            } else {
                if (val > maxPos) {
                    maxPos = val;
                }
            }
        }
        if (maxPos > 0.0f) {
            m_holder1d0.m_f10 = maxPos;
        } else {
            m_holder1d0.m_f10 = minNeg;
        }
        if (!seekAlive) {
            return -46;
        }
    } else {
        m_holder1d0.m_f10 = 0.0f;
    }
    if ((m_holder120.m_dirty & 2) != 0) {
        m_holder178.Set02(m_holder120.m_f0c, m_holder120.m_f10);
        h1->Set02(m_holder120.m_f0c, (m_holder120.m_f10 > 0.0f) ? (uint32_t)((float)sampleRate * m_holder120.m_f10) : 0);
    }
    if ((m_holder120.m_dirty & 4) != 0) {
        m_holder178.Set04(m_holder120.m_f14, m_holder120.m_f18);
        h1->Set04(m_holder120.m_f14, (m_holder120.m_f18 > 0.0f) ? (uint32_t)((float)sampleRate * m_holder120.m_f18) : 0);
    }
    if ((m_holder120.m_dirty & 8) != 0) {
        m_holder178.Set08(m_holder120.m_f1c, m_holder120.m_f20);
        h1->Set08(m_holder120.m_f1c, (m_holder120.m_f20 > 0.0f) ? (uint32_t)((float)sampleRate * m_holder120.m_f20) : 0);
    }
    if ((m_holder120.m_dirty & 0x10) != 0) {
        m_holder178.Set10(m_holder120.m_f24, m_holder120.m_f28);
        h1->Set10(m_holder120.m_f24, (m_holder120.m_f28 > 0.0f) ? (uint32_t)((float)sampleRate * m_holder120.m_f28) : 0);
    }
    if ((m_holder120.m_dirty & 0x20) != 0) {
        m_holder178.SetAsset(m_holder120.m_p30);
        *outP270 = h1->SetAsset(m_holder120.m_p30);
    }
    if ((m_holder120.m_dirty & 0x40) != 0) {
        m_holder178.SetSub278(m_holder120.m_p38);
        *outP278 = h1->SetSub278(m_holder120.m_p38);
    }
    if ((m_holder120.m_dirty & 0x400) != 0) {
        m_holder178.Set400(m_holder120.m_f40, true);
        m_i2b8 = (int32_t)((float)sampleRate * m_holder120.m_f40);
        m_i2bc = -1;
    }
    if ((m_holder120.m_dirty & 0x80) != 0) {
        m_holder178.Set80(m_holder120.m_p48);
        h1->Set80(m_holder120.m_p48);
    }
    if ((m_holder120.m_dirty & 0x100) != 0) {
        m_holder178.Set100(m_holder120.m_f50);
        h1->Set100((uint32_t)((float)sampleRate * m_holder120.m_f50));
    } else if ((m_holder120.m_dirty & 0x200) != 0) {
        m_holder178.Set200(m_holder120.m_f50);
        h1->Set200((uint32_t)((float)sampleRate * m_holder120.m_f50));
    }
    m_holder120.m_dirty = 0;
    m_holder178.m_dirty = 0;
    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        if (node->vfn_08()) {
            m_b338 = true;
            break;
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403978f0
int32_t SoundNodeWave::vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6) {
    if (a6 == NULL) {
        if (m_state != 0) {
            return -4;
        }
    } else {
        if (m_state != 7) {
            return -4;
        }
        if (a6->loopCount >= 0 && a6->loopCount == m_field38) {
            return 0;
        }
        m_field38 = a6->loopCount;
    }
    int32_t rc = ParseWaveInfo(m_refA->m_data, &m_u6c);
    if (rc != 0) {
        return rc;
    }
    RefCountedAsset* ovrList = (RefCountedAsset*)a3;
    const uint8_t* raw = (const uint8_t*)m_data;
    RefCountedAsset* ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x77da1d12u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fA4)) {
        m_fA4 = *(const float*)((const uint8_t*)m_data + 0x1c);
    }
    const uint8_t* aux = (const uint8_t*)m_f40;
    m_uB0 = *(const uint32_t*)(aux + 0x94);
    m_fB4 = (*(const float*)(aux + 0x90) > 0.0f) ? 0.0f : 1.0f;
    float startSec = *(const float*)(aux + 0x74);
    if (startSec > 0.0f) {
        m_uC8 = (uint32_t)((float)m_u70 * startSec);
    } else {
        m_uC8 = 0;
    }
    uint32_t len = m_u74 - m_u78;
    float* outDur = (float*)a5;
    if (m_u7c == 0xffffffffu) {
        if (len > m_uC8) {
            *outDur = (float)(len - m_uC8) / (float)m_u70;
        } else {
            *outDur = 0.0f;
        }
    } else {
        uint32_t loopStart = m_u7c - m_u78;
        uint32_t samples;
        if (m_uC8 <= loopStart) {
            samples = len - m_uC8;
        } else {
            if (m_uC8 >= len) {
                m_uC8 = loopStart + (m_uC8 - loopStart) % (len - loopStart);
            }
            samples = len - loopStart;
        }
        *outDur = (float)samples / (float)m_u70;
    }
    m_uD0 = m_uC8;
    m_fD4 = (m_uC8 != 0) ? ((float)m_uC8 / (float)len) : 0.0f;
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x78e110cdu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fA8)) {
        raw = (const uint8_t*)m_data;
        if (*(const uint32_t*)raw == 0x308e2d83u) {
            m_fA8 = *(const float*)(raw + 0x24);
        } else {
            m_fA8 = 0.0f;
        }
    }
    float pitch = a4 + m_fA8;
    if (pitch != 0.0f) {
        *outDur /= exp2f(pitch);
    }
    aux = (const uint8_t*)m_f40;
    float maxLen = *(const float*)(aux + 0x78);
    if (maxLen > 0.0f) {
        maxLen += *(const float*)(aux + 0x94);
        if (*outDur > maxLen) {
            *outDur = maxLen;
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x778f05a0u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fAC)) {
        m_fAC = *(const float*)((const uint8_t*)m_data + 0x20);
    }
    if (m_fAC > 0.0f) {
        m_uB8 = (uint32_t)((float)a1 * m_fAC);
        *outDur += m_fAC;
    } else {
        m_uB8 = 0;
        m_fAC = 0.0f;
    }
    m_field34 = 0.0f;
    m_uBC = 0;
    m_uC0 = 0;
    m_fC4 = 0.0f;
    m_uCC = 0;
    m_uD8 = 0;
    m_uDC = 0;
    m_uE0 = 0;
    m_uE4 = 0;
    m_u124 = 0;
    m_b128 = false;
    m_b129 = false;
    m_uA0 = 0;
    if (m_sub12 != NULL) {
        const uint8_t* assetBase = m_refA->m_data;
        if (*(const uint32_t*)(assetBase + 0x10) >= 1) {
            uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
            const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
            switch (*(const uint32_t*)hdr) {
            case 0x27052510u: {
                float denom = *(const float*)((const uint8_t*)m_f40 + 0x68);
                if (denom > 4.76837158203125e-07f) {
                    *(float*)&m_uA0 = m_fA4 * *(const float*)(hdr + 0x38) * m_fA4 / denom;
                }
                break;
            }
            case 0x2eb6ca6fu: {
                float denom = *(const float*)((const uint8_t*)m_f40 + 0x68);
                if (denom > 4.76837158203125e-07f) {
                    *(float*)&m_uA0 = m_fA4 * *(const float*)(hdr + 0x38) * m_fA4 / denom;
                }
                break;
            }
            case 0x36686fceu: {
                float denom = *(const float*)((const uint8_t*)m_f40 + 0x68);
                if (denom > 4.76837158203125e-07f) {
                    *(float*)&m_uA0 = m_fA4 * *(const float*)(hdr + 0x38) * m_fA4 / denom;
                }
                break;
            }
            case 0x4ebdfd41u: {
                float denom = *(const float*)((const uint8_t*)m_f40 + 0x68);
                if (denom > 4.76837158203125e-07f) {
                    *(float*)&m_uA0 = m_fA4 * *(const float*)(hdr + 0x34) * m_fA4 / denom;
                }
                break;
            }
            case 0xfa3dd12bu: {
                float denom = *(const float*)((const uint8_t*)m_f40 + 0x68);
                if (denom > 4.76837158203125e-07f) {
                    *(float*)&m_uA0 = m_fA4 * *(const float*)(hdr + 0x34) * m_fA4 / denom;
                }
                break;
            }
            default:
                break;
            }
        }
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            m_sub12[i].f00 = 0.0f;
            m_sub12[i].f04 = 0.0f;
        }
    }
    m_b69 = false;
    if (*outDur <= 0.0f) {
        m_state = 7;
        return 0;
    }
    m_state = 1;
    return 0;
}

// FUNCTION: KTSL2 0x140397ec0
int32_t SoundNodeGroup::vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6) {
    if (a6 == NULL) {
        if (m_state != 0) {
            return -4;
        }
    } else {
        if (m_state != 7) {
            return -4;
        }
        if (a6->loopCount >= 0 && a6->loopCount == m_field38) {
            return 0;
        }
        m_field38 = a6->loopCount;
        if ((m_data->flags & 0x800) == 0) {
            return 0;
        }
    }
    RefCountedAsset* ovrList = (RefCountedAsset*)a3;
    const uint8_t* raw = (const uint8_t*)m_data;
    uint32_t volMode = m_data->flags & 0x401u;
    RefCountedAsset* ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x4372f8d5u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f74_f)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x200) != 0) {
            m_f74_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x40), a2);
        } else {
            m_f74_f = *(const float*)(raw + 0x40);
        }
    }
    if (m_f74_f < 0.0f) {
        m_f74_f = 0.0f;
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xaf0f7b91u);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_f9c)) {
        m_f9c = *(const uint32_t*)((const uint8_t*)m_data + 0x3c);
    }
    raw = (const uint8_t*)m_data;
    float durLim = ((m_data->flags & 0x100) != 0) ? EvalRandomRange(raw + *(const uint32_t*)(raw + 0x1c), a2) : *(const float*)(raw + 0x1c);
    m_f78_f = durLim;
    if (durLim > 0.0f) {
        m_u7c = (uint32_t)((float)a1 * durLim);
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), (volMode == 1) ? 0xa0b5243eu : 0x77da1d12u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f80)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x02) != 0) {
            m_f80 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x20), a2);
        } else {
            m_f80 = *(const float*)(raw + 0x20);
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xfed46f3bu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f84)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x04) != 0) {
            m_f84 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x24), a2);
        } else {
            m_f84 = *(const float*)(raw + 0x24);
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x78e110cdu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f88_f)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x08) != 0) {
            m_f88_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x28), a2);
        } else {
            m_f88_f = *(const float*)(raw + 0x28);
        }
    }
    if (m_f90 < 0.0f) {
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x722bd8d5u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f90)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x20) != 0) {
                m_f90 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x30), a2);
            } else {
                m_f90 = *(const float*)(raw + 0x30);
            }
        }
        if (m_f90 < 0.0f) {
            m_f90 = 0.0f;
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xb195762cu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f94_f)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x40) != 0) {
            m_f94_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x34), a2);
        } else {
            m_f94_f = *(const float*)(raw + 0x34);
        }
    }
    if (m_f94_f < 0.0f) {
        m_f94_f = 0.0f;
    }
    PlayRestartParam localRestart;
    localRestart.loopCount = 0;
    localRestart.playTime = 0.0f;
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4d07a3f0u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f8c_f)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x10) != 0) {
            m_f8c_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x2c), a2);
        } else {
            m_f8c_f = *(const float*)(raw + 0x2c);
        }
    }
    if (a6 != NULL && m_f8c_f > 0.0f) {
        localRestart.loopCount = a6->loopCount;
        if (m_f8c_f > localRestart.playTime) {
            m_f8c_f -= localRestart.playTime;
            localRestart.playTime = 0.0f;
        } else {
            localRestart.playTime -= m_f8c_f;
            m_f8c_f = 0.0f;
        }
        a6 = &localRestart;
    }
    if (m_f8c_f > 0.0f) {
        m_fa8 = (uint32_t)((float)a1 * m_f8c_f);
    } else {
        m_fa8 = 0;
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xce9fba6au);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_f98)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x80) != 0) {
            *(float*)&m_f98 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x38), a2);
        } else {
            m_f98 = *(const uint32_t*)(raw + 0x38);
        }
    }
    if (*(float*)&m_f98 < 0.0f) {
        *(float*)&m_f98 = 0.0f;
    } else if (*(float*)&m_f98 > 1.0f) {
        *(float*)&m_f98 = 1.0f;
    }
    if (m_data->magic == 0x80cbd2eau) {
        if ((m_data->flags & 0x10000u) != 0) {
            ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x29764d58u);
            if (ovr == NULL || !ovr->EvalOverride(a2, &m_fa0_f)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x20000u) != 0) {
                    m_fa0_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x4c), a2);
                } else {
                    m_fa0_f = *(const float*)(raw + 0x4c);
                }
            }
            if (m_fa0_f < -2.0f) {
                m_fa0_f = -2.0f;
            } else if (m_fa0_f > 2.0f) {
                m_fa0_f = 2.0f;
            }
            ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x68e5939du);
            if (ovr == NULL || !ovr->EvalOverride(a2, &m_fa4_f)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x40000u) != 0) {
                    m_fa4_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x50), a2);
                } else {
                    m_fa4_f = *(const float*)(raw + 0x50);
                }
            }
            if (m_fa4_f < -2.0f) {
                m_fa4_f = -2.0f;
            } else if (m_fa4_f > 2.0f) {
                m_fa4_f = 2.0f;
            }
        } else {
            ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x743b829au);
            if (ovr == NULL || !ovr->EvalOverride(a2, &m_fa0_f)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x20000u) != 0) {
                    m_fa0_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x4c), a2);
                } else {
                    m_fa0_f = *(const float*)(raw + 0x4c);
                }
            }
            if (m_fa0_f > 6.2831854820251465f) {
                m_fa0_f = 6.2831854820251465f;
            } else if (m_fa0_f < -6.2831854820251465f) {
                m_fa0_f = -6.2831854820251465f;
            }
            ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x9b0638b2u);
            if (ovr == NULL || !ovr->EvalOverride(a2, &m_fa4_f)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x40000u) != 0) {
                    m_fa4_f = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x50), a2);
                } else {
                    m_fa4_f = *(const float*)(raw + 0x50);
                }
            }
            if (m_fa4_f < -1.0f) {
                m_fa4_f = -1.0f;
            } else if (m_fa4_f > 1.0f) {
                m_fa4_f = 1.0f;
            }
        }
    } else {
        m_fa0 = 0;
        m_fa4 = 0;
    }
    bool skipMask = ((m_owner->m_flags >> 5) & 1) != 0;
    m_u6c = 0;
    m_u70 = 0;
    m_f68_f = 0.0f;
    for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
        const uint8_t* cd = (const uint8_t*)c->GetData();
        if (cd == NULL) {
            continue;
        }
        uint32_t cm = *(const uint32_t*)cd;
        if (cm != 0x51ca6808u && cm != 0x308e2d83u) {
            continue;
        }
        SoundNodeWave* w = static_cast<SoundNodeWave*>(c);
        if ((*(const uint32_t*)(cd + 0x0c) & 1) != 0) {
            const uint8_t* ab = w->m_refA->m_data;
            if (*(const uint32_t*)(ab + 0x10) >= 1) {
                uint32_t to = *(const uint32_t*)(ab + 0x14);
                const uint8_t* hdr = ab + *(const uint32_t*)(ab + to);
                switch (*(const uint32_t*)hdr) {
                case 0x27052510u:
                    m_f68_f += w->m_fA4 * *(const float*)(hdr + 0x38) * w->m_fA4;
                    break;
                case 0x2eb6ca6fu:
                    m_f68_f += w->m_fA4 * *(const float*)(hdr + 0x38) * w->m_fA4;
                    break;
                case 0x36686fceu:
                    m_f68_f += w->m_fA4 * *(const float*)(hdr + 0x38) * w->m_fA4;
                    break;
                case 0x4ebdfd41u:
                    m_f68_f += w->m_fA4 * *(const float*)(hdr + 0x34) * w->m_fA4;
                    break;
                case 0xfa3dd12bu:
                    m_f68_f += w->m_fA4 * *(const float*)(hdr + 0x34) * w->m_fA4;
                    break;
                default:
                    break;
                }
            }
        }
        if (!skipMask) {
            const uint8_t* ab = w->m_refA->m_data;
            const uint8_t* hdr;
            if (*(const uint32_t*)(ab + 0x10) > 0) {
                uint32_t to = *(const uint32_t*)(ab + 0x14);
                hdr = ab + *(const uint32_t*)(ab + to);
            } else {
                hdr = NULL;
            }
            uint32_t chMask = cd[0x18];
            if (chMask == 0 && hdr != NULL) {
                switch (*(const uint32_t*)hdr) {
                case 0x4ebdfd41u:
                case 0x27052510u:
                case 0x2eb6ca6fu:
                case 0x36686fceu:
                    chMask = hdr[0x24];
                    break;
                case 0x434b42abu:
                case 0xe96fd86au:
                case 0xf973f26fu:
                case 0xfa3dd12bu:
                    chMask = hdr[0x24];
                    break;
                default:
                    chMask = 0;
                    break;
                }
            }
            if ((*(const uint32_t*)(cd + 0x0c) & 0x7000u) != 0x1000u) {
                m_u6c |= chMask;
            }
            uint32_t cf = *(const uint32_t*)(cd + 0x0c) & 0x7000u;
            if (cf != 0x1000u && cf != 0x3000u) {
                m_u70 |= chMask;
            }
        }
    }
    float* outDur = (float*)a5;
    *outDur = 0.0f;
    bool anyAlive = false;
    for (SoundNodeBase* c = m_firstChild; c != NULL; c = c->m_nextSibling) {
        float childDur = 0.0f;
        int32_t rc = c->vfn_09(a1, a2, a3, a4 + m_f88_f, &childDur, a6);
        if (rc != 0) {
            return rc;
        }
        if (childDur > *outDur) {
            *outDur = childDur;
        }
        if (c->GetState() != 7) {
            anyAlive = true;
        }
    }
    if (m_f78_f > 0.0f) {
        float lim = m_f78_f + m_f94_f;
        if (*outDur > lim) {
            *outDur = lim;
        }
    }
    m_field34 = 0.0f;
    m_fac = 0;
    m_fb0 = 0;
    m_fb4 = 0;
    m_state = anyAlive ? 1 : 7;
    m_fb8 = false;
    return 0;
}

// FUNCTION: KTSL2 0x140398c50
int32_t SoundNodeWaveParam::vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6) {
    if (a6 == NULL) {
        if (m_state != 0) {
            return -4;
        }
    } else {
        if (m_state != 7) {
            return -4;
        }
        if (a6->loopCount >= 0 && a6->loopCount == m_field38) {
            return 0;
        }
        m_field38 = a6->loopCount;
        if ((m_data->flags & 0x800) == 0) {
            return 0;
        }
    }
    uint32_t volMode = m_data->flags & 0x401u;
    int32_t rc = ParseWaveInfo(m_refA->m_data, &m_u64);
    if (rc != 0) {
        return rc;
    }
    RefCountedAsset* ovrList = (RefCountedAsset*)a3;
    const uint8_t* raw = (const uint8_t*)m_data;
    uint32_t magic = *(const uint32_t*)raw;
    if (magic == 0x941ecc07u || magic == 0x82a1d288u) {
        RefCountedAsset* ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x4372f8d5u);
        if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uB0_lo)) {
            if ((m_data->flags & 0x200) != 0) {
                *(float*)&m_uB0_lo = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x48), a2);
            } else {
                m_uB0_lo = *(const uint32_t*)(raw + 0x48);
            }
        }
        if (*(float*)&m_uB0_lo < 0.0f) {
            m_uB0_lo = 0;
        }
        if (*(float*)&m_uB0_lo > 0.0f) {
            m_uF8 = (uint32_t)((float)m_u68 * *(float*)&m_uB0_lo);
        } else {
            m_uF8 = 0;
        }
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xaf0f7b91u);
        if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uDC)) {
            m_uDC = *(const uint32_t*)(raw + 0x44);
        }
    } else {
        RefCountedAsset* ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x4372f8d5u);
        if (ovr != NULL && ovr->EvalOverride(a2, (float*)&m_uB0_lo)) {
            if (*(float*)&m_uB0_lo < 0.0f) {
                m_uB0_lo = 0;
            }
            if (*(float*)&m_uB0_lo > 0.0f) {
                m_uF8 = (uint32_t)((float)m_u68 * *(float*)&m_uB0_lo);
            } else {
                m_uF8 = 0;
            }
        } else {
            m_uB0_lo = 0;
            m_uF8 = 0;
        }
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xaf0f7b91u);
        if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uDC)) {
            m_uDC = 0;
        }
    }
    raw = (const uint8_t*)m_data;
    if (*(const uint32_t*)raw == 0x82a1d288u) {
        if ((m_data->flags & 0x100000u) != 0) {
            RefCountedAsset* ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x29764d58u);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uE0)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x200000u) != 0) {
                    *(float*)&m_uE0 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x4c), a2);
                } else {
                    m_uE0 = *(const uint32_t*)(raw + 0x4c);
                }
            }
            if (*(float*)&m_uE0 < -2.0f) {
                *(float*)&m_uE0 = -2.0f;
            } else if (*(float*)&m_uE0 > 2.0f) {
                *(float*)&m_uE0 = 2.0f;
            }
            ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x68e5939du);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uE4)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x400000u) != 0) {
                    *(float*)&m_uE4 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x50), a2);
                } else {
                    m_uE4 = *(const uint32_t*)(raw + 0x50);
                }
            }
            if (*(float*)&m_uE4 < -2.0f) {
                *(float*)&m_uE4 = -2.0f;
            } else if (*(float*)&m_uE4 > 2.0f) {
                *(float*)&m_uE4 = 2.0f;
            }
        } else {
            RefCountedAsset* ovr = FindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x743b829au);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uE0)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x200000u) != 0) {
                    *(float*)&m_uE0 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x4c), a2);
                } else {
                    m_uE0 = *(const uint32_t*)(raw + 0x4c);
                }
            }
            if (*(float*)&m_uE0 > 6.2831854820251465f) {
                *(float*)&m_uE0 = 6.2831854820251465f;
            } else if (*(float*)&m_uE0 < -6.2831854820251465f) {
                *(float*)&m_uE0 = -6.2831854820251465f;
            }
            ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x9b0638b2u);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uE4)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x400000u) != 0) {
                    *(float*)&m_uE4 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x50), a2);
                } else {
                    m_uE4 = *(const uint32_t*)(raw + 0x50);
                }
            }
            if (*(float*)&m_uE4 < -1.0f) {
                *(float*)&m_uE4 = -1.0f;
            } else if (*(float*)&m_uE4 > 1.0f) {
                *(float*)&m_uE4 = 1.0f;
            }
        }
    } else {
        m_uE0 = 0;
        m_uE4 = 0;
    }
    uint32_t len = m_u6c - m_u70;
    float* outDur = (float*)a5;
    if (m_u74 == 0xffffffffu) {
        if (len > m_uF8) {
            *outDur = (float)(len - m_uF8) / (float)m_u68;
        } else {
            *outDur = 0.0f;
        }
    } else {
        uint32_t loopStart = m_u74 - m_u70;
        uint32_t samples;
        if (m_uF8 <= loopStart) {
            samples = len - m_uF8;
        } else {
            if (m_uF8 >= len) {
                m_uF8 = loopStart + (m_uF8 - loopStart) % (len - loopStart);
            }
            samples = len - loopStart;
        }
        *outDur = (float)samples / (float)m_u68;
    }
    m_u100 = m_uF8;
    m_f104 = (m_uF8 != 0) ? ((float)m_uF8 / (float)len) : 0.0f;
    raw = (const uint8_t*)m_data;
    float durLim = ((m_data->flags & 0x100) != 0) ? EvalRandomRange(raw + *(const uint32_t*)(raw + 0x1c), a2) : *(const float*)(raw + 0x1c);
    m_fB4 = durLim;
    if (durLim > 0.0f) {
        m_uB8 = (uint32_t)((float)a1 * durLim);
    }
    RefCountedAsset* ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), (volMode == 1) ? 0xa0b5243eu : 0x77da1d12u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fBC)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x02) != 0) {
            m_fBC = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x20), a2);
        } else {
            m_fBC = *(const float*)(raw + 0x20);
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xfed46f3bu);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uC0)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x04) != 0) {
            *(float*)&m_uC0 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x24), a2);
        } else {
            m_uC0 = *(const uint32_t*)(raw + 0x24);
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x78e110cdu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fC4)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x08) != 0) {
            m_fC4 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x28), a2);
        } else {
            m_fC4 = *(const float*)(raw + 0x28);
        }
    }
    float pitch = a4 + m_fC4;
    if (pitch != 0.0f) {
        *outDur /= exp2f(pitch);
    }
    if (m_fCC < 0.0f) {
        ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x722bd8d5u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_fCC)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x20) != 0) {
                m_fCC = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x30), a2);
            } else {
                m_fCC = *(const float*)(raw + 0x30);
            }
        }
        if (m_fCC < 0.0f) {
            m_fCC = 0.0f;
        }
    }
    m_fD4 = (m_fCC > 0.0f) ? 0.0f : 1.0f;
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xb195762cu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fD0)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x40) != 0) {
            m_fD0 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x34), a2);
        } else {
            m_fD0 = *(const float*)(raw + 0x34);
        }
    }
    if (m_fD0 < 0.0f) {
        m_fD0 = 0.0f;
    }
    if (m_fB4 > 0.0f) {
        float lim = m_fB4 + m_fD0;
        if (*outDur > lim) {
            *outDur = lim;
        }
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4d07a3f0u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fC8)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x10) != 0) {
            m_fC8 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x2c), a2);
        } else {
            m_fC8 = *(const float*)(raw + 0x2c);
        }
    }
    if (a6 != NULL) {
        if (m_fC8 > a6->playTime) {
            m_fC8 -= a6->playTime;
        } else {
            m_fC8 = 0.0f;
        }
    }
    if (m_fC8 > 0.0f) {
        m_uE8 = (uint32_t)((float)a1 * m_fC8);
        *outDur += m_fC8;
    } else {
        m_uE8 = 0;
    }
    ovr = FindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xce9fba6au);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uD8)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x80) != 0) {
            *(float*)&m_uD8 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x38), a2);
        } else {
            m_uD8 = *(const uint32_t*)(raw + 0x38);
        }
    }
    if (*(float*)&m_uD8 < 0.0f) {
        *(float*)&m_uD8 = 0.0f;
    } else if (*(float*)&m_uD8 > 1.0f) {
        *(float*)&m_uD8 = 1.0f;
    }
    m_field34 = 0.0f;
    m_uEC = 0;
    m_uF0 = 0;
    m_uF4 = 0;
    m_uFC = 0;
    m_u108 = 0;
    m_u10c = 0;
    m_u110 = 0;
    m_u114 = 0;
    m_u154 = 0;
    m_b158 = false;
    m_b159 = false;
    if (m_sub12 != NULL) {
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            m_sub12[i].f00 = 0.0f;
            m_sub12[i].f04 = 0.0f;
        }
    }
    m_b61 = false;
    if (0.0f >= *outDur) {
        m_state = 7;
        return 0;
    }
    m_state = 1;
    return 0;
}

// FUNCTION: KTSL2 0x1403a7e00
void SoundOwner::ApplySpatialAndFilters(const ListenerData* listeners, CompressorBusInfo** buses, void* a4, void* a5, void* a6, uint32_t deltaSamples, uint32_t a8, uint32_t a9) {
    if (m_state != 2) {
        return;
    }
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        uint8_t bus = m_trackBusMap[i];
        CompressorBusInfo* info = buses[bus];
        if (info != NULL) {
            float f04 = info->f04;
            float ratio = f04 / info->f80;
            float f84 = info->f84;
            for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                node->vfn_29(i, f04, ratio, f84);
            }
        }
        SoundOwnerSub278* sub = m_p278;
        const ListenerData* listener = &listeners[bus];
        bool busDirty = (m_flags & (0x100000u << bus)) == 0;
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            if (sub != NULL) {
                node->vfn_23(i, m_holder1d0.m_asset, a6, (void*)listener, sub, bus, a4, 0.0f, a5, a9, busDirty, deltaSamples, a8);
            } else {
                node->vfn_22(i, m_holder1d0.m_asset, a6, 0.0f, 0.0f, a9, false, busDirty);
            }
        }
    }
    m_flags |= 0xf00000u;
    if (m_trackCount > 0) {
        SoundOwnerSub278* sub = m_p278;
        if (sub != NULL) {
            bool flag12 = ((m_flags >> 12) & 1) != 0;
            uint8_t bus0 = m_trackBusMap[0];
            const ListenerData* listener0 = &listeners[bus0];
            for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                node->vfn_25((void*)listener0, sub, m_trackBusMap[0], m_holder1d0.m_ramp40.m_cur, flag12, 0.0f);
                node->vfn_26(1.0f, 1.0f);
            }
        } else {
            for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                node->vfn_24(m_holder1d0.m_ramp40.m_cur);
                node->vfn_26(1.0f, 1.0f);
            }
        }
    }
    uint16_t flags78 = m_flags78_16;
    if (((flags78 >> 5) & 1) != 0) {
        SoundOwnerSub278* sub = m_p278;
        bool flag9 = false;
        float lpf = 0.0f;
        if (sub != NULL) {
            if (((uint8_t)(flags78 >> 3) & 1) != 0) {
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    uint8_t bus = m_trackBusMap[i];
                    float scale = listeners[bus].m_f164;
                    float dist = sub->vfn_40(bus);
                    float freq = 210000.0f / (dist * scale * 0.3499999940395355f + 11.0f) + 700.0f;
                    if (lpf <= 0.0f) {
                        lpf = freq;
                    } else {
                        lpf = (freq > lpf) ? freq : lpf;
                    }
                }
            }
            if ((m_flags & 0x200) != 0) {
                flag9 = true;
            }
        }
        if (m_holder1d0.m_f68 > 0.0f) {
            if (lpf <= 0.0f || m_holder1d0.m_f68 < lpf) {
                lpf = m_holder1d0.m_f68;
            }
        }
        if (m_trackCount == 1 && (m_flags & 0x100) != 0 && m_f118 > 0.0f) {
            if (lpf <= 0.0f || m_f118 < lpf) {
                lpf = m_f118;
            }
        }
        if (lpf > 0.0f) {
            if (lpf < 20.0f) {
                lpf = 20.0f;
            } else if (lpf > 23500.0f) {
                lpf = 23500.0f;
            }
        }
        float hpf = m_holder1d0.m_f88;
        if (hpf > 0.0f) {
            if (hpf < 20.0f) {
                hpf = 20.0f;
            } else if (hpf > 23500.0f) {
                hpf = 23500.0f;
            }
        }
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_27(lpf, hpf, flag9);
        }
    }
    if (deltaSamples != 0) {
        if (m_ramp298.m_dur > 0) {
            m_ramp298.Step(deltaSamples);
        }
        if (m_ramp298.m_cur > 0.0f) {
            if (m_holder1d0.m_ramp20.m_dur > 0) {
                m_holder1d0.m_ramp20.Step(deltaSamples);
            }
            if (m_holder1d0.m_ramp40.m_dur > 0) {
                m_holder1d0.m_ramp40.Step(deltaSamples);
            }
        }
    }
}

// FUNCTION: KTSL2 0x1403a8500
int32_t SoundOwner::Update(uint32_t sampleRate, const ListenerData* listeners, EnvBudget* budget, void* envObj, uint32_t curSample, uint32_t deltaSamples, float a7, float a8, void* a9, AssetBankMap* overrideBank) {
    if (m_state != 2) {
        return -4;
    }
    bool allEnded = false;
    float gain = m_ramp298.m_cur;
    if ((m_holder1d0.m_dirty & 2) != 0) {
        allEnded = true;
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            if (node->vfn_17(sampleRate, m_f2c0, a9, 0.0f) != 7) {
                allEnded = false;
            }
        }
    }
    if (!allEnded) {
        if ((m_holder1d0.m_dirty & 1) != 0) {
            uint32_t stopMode = m_holder1d0.m_u04;
            if (stopMode >= 6 && stopMode <= 10) {
                m_b339 = true;
            }
            if (m_b339 && gain <= 0.0f) {
                stopMode = 1;
            }
            allEnded = true;
            for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                float fade = (stopMode != 1) ? m_holder1d0.m_f08 : 0.0f;
                if (node->vfn_12(a9, stopMode, fade, sampleRate) != 7) {
                    allEnded = false;
                }
            }
        } else if (gain > 0.0f) {
            if (m_i2b8 >= 0 && m_i2bc < m_i2b8) {
                if (m_i2bc < 0) {
                    m_i2bc = (int32_t)deltaSamples;
                } else {
                    m_i2bc += (int32_t)deltaSamples;
                }
                if (m_i2bc >= m_i2b8) {
                    allEnded = true;
                    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        if (node->vfn_12(a9, 0, 0.0f, sampleRate) != 7) {
                            allEnded = false;
                        }
                    }
                }
            }
        } else if (m_b339) {
            allEnded = true;
            for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                if (node->vfn_12(a9, 1, 0.0f, sampleRate) != 7) {
                    allEnded = false;
                }
            }
        }
    }
    m_holder1d0.m_dirty = 0;
    if (m_f290 != gain) {
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_30(gain);
        }
        m_f290 = gain;
    }
    if (!allEnded && gain > 0.0f) {
        float minNeg = 0.0f;
        float maxPos = -1.0f;
        uint32_t bankId;
        if ((m_flags & 4) == 0 && m_asset != NULL) {
            bankId = m_asset->m_id30;
        } else {
            bankId = 0;
        }
        RefCountedAsset* ovr = FindBankAssetById(overrideBank, bankId);
        allEnded = true;
        for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            if (node->vfn_16(sampleRate, curSample, deltaSamples, a9, 0.0f, NULL, ovr) != 7) {
                allEnded = false;
            }
            float val = node->GetField34();
            if (val < 0.0f) {
                if (val < minNeg) {
                    minNeg = val;
                }
            } else {
                if (val > maxPos) {
                    maxPos = val;
                }
            }
        }
        if (maxPos > 0.0f) {
            m_holder1d0.m_f10 = maxPos;
        } else {
            m_holder1d0.m_f10 = minNeg;
        }
    }
    SoundOwnerSub278* p278 = m_p278;
    bool envUpdated = false;
    int32_t budgetStatus = ((m_flags & 0x4100u) == 0x100u) ? 1 : 0;
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        uint8_t bus = m_trackBusMap[i];
        if ((m_flags & 0x100) != 0) {
            uint32_t busBit = 0x1000000u << bus;
            if ((m_flags & busBit) == 0) {
                if (budgetStatus == 0) {
                    budgetStatus = CheckBudgetRange(budget, m_u2cc);
                    if (budgetStatus == 3) {
                        uint32_t cur = budget->curCount;
                        budget->curCount = cur + 1;
                        m_u2cc = cur;
                        budgetStatus = CheckBudgetRange(budget, cur);
                    }
                    if (budgetStatus == 1) {
                        if ((uint32_t)(m_u2cc - budget->maxSeen) <= 0x7fffffffu) {
                            budget->maxSeen = m_u2cc;
                        }
                        ++budget->hits;
                        uint32_t cur = budget->curCount;
                        budget->curCount = cur + 1;
                        m_u2cc = cur;
                    }
                }
                if (budgetStatus == 1) {
                    float cutoff = 0.0f;
                    m_f108[i] = (m_u104 != 0) ? 0.0f : 1.0f;
                    CalcEnvRay(envObj, m_u104, &listeners[bus].m_vE0, &m_f108[i], &cutoff);
                    if (i == 0) {
                        m_f118 = cutoff;
                    }
                    m_flags |= busBit;
                    envUpdated = true;
                }
            }
        }
        float trackGain = m_f108[i] * m_holder1d0.m_ramp20.m_cur;
        bool captureStats = ((m_flags & 0x40) != 0 && i == 0);
        float sum1 = 0.0f;
        float sum2 = 0.0f;
        if (p278 != NULL) {
            const ListenerData* listener = &listeners[bus];
            float dist;
            if (!p278->vfn_28(bus)) {
                dist = p278->vfn_38(bus, &listener->m_vE0);
            } else {
                dist = p278->vfn_40(bus);
            }
            dist *= listener->m_f160;
            float paramOut = 0.0f;
            uint32_t envU14 = p278->vfn_50(&paramOut);
            if (paramOut > 0.0f) {
                paramOut *= listener->m_f160;
            }
            float d8Val = p278->vfn_d8();
            if (((uint8_t)(m_flags >> 4) & 1) != 0) {
                LayerEnvCtx ctx;
                ctx.env = NULL;
                ctx.f08 = dist;
                ctx.f0c = listener->m_f168;
                ctx.f10 = listener->m_f16c;
                ctx.u14 = envU14;
                ctx.f18 = paramOut;
                ctx.f1c = listener->m_f17c;
                ctx.f20 = (d8Val >= 0.0f) ? d8Val : a7;
                if (captureStats) {
                    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        float out1 = 0.0f;
                        float out2 = 0.0f;
                        node->vfn_20(i, m_holder1d0.m_asset, trackGain, 1.0f, 1.0f, &ctx, a8, &out1, &out2);
                        sum1 += out1;
                        sum2 += out2;
                    }
                    m_holder1d0.m_f14 = sum1;
                    m_holder1d0.m_f18 = sum2;
                } else {
                    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        node->vfn_20(i, m_holder1d0.m_asset, trackGain, 1.0f, 1.0f, &ctx, a8, NULL, NULL);
                    }
                }
            } else {
                LayerEnvCtx ctx;
                ctx.env = NULL;
                ctx.f08 = dist;
                ctx.f0c = listener->m_f168;
                ctx.f10 = listener->m_f16c;
                ctx.u14 = envU14;
                ctx.f18 = paramOut;
                ctx.f1c = listener->m_f17c;
                ctx.f20 = (d8Val >= 0.0f) ? d8Val : a7;
                if (captureStats) {
                    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        float out1 = 0.0f;
                        float out2 = 0.0f;
                        node->vfn_21(i, m_holder1d0.m_asset, trackGain, 1.0f, 1.0f, &ctx, a8, &out1, &out2);
                        sum1 += out1;
                        sum2 += out2;
                    }
                    m_holder1d0.m_f14 = sum1;
                    m_holder1d0.m_f18 = sum2;
                } else {
                    for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        node->vfn_21(i, m_holder1d0.m_asset, trackGain, 1.0f, 1.0f, &ctx, a8, NULL, NULL);
                    }
                }
            }
        } else {
            const ListenerData* listener = &listeners[bus];
            LayerEnvCtx ctx;
            ctx.env = NULL;
            ctx.f08 = 0.0f;
            ctx.f0c = listener->m_f168;
            ctx.f10 = listener->m_f16c;
            ctx.u14 = 0;
            ctx.f18 = 0.0f;
            ctx.f1c = listener->m_f17c;
            ctx.f20 = a7;
            if (captureStats) {
                for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                    float out1 = 0.0f;
                    float out2 = 0.0f;
                    node->vfn_20(i, m_holder1d0.m_asset, trackGain, 1.0f, 1.0f, &ctx, a8, &out1, &out2);
                    sum1 += out1;
                    sum2 += out2;
                }
                m_holder1d0.m_f14 = sum1;
                m_holder1d0.m_f18 = sum2;
            } else {
                for (SoundNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                    node->vfn_20(i, m_holder1d0.m_asset, trackGain, 1.0f, 1.0f, &ctx, a8, NULL, NULL);
                }
            }
        }
    }
    if (envUpdated) {
        m_flags |= 0x4000u;
    }
    return allEnded ? -46 : 0;
}

// ============================================================================
// Batch 3C: Final 10 functions (Wave/WaveParam vfn_20..23, BuildMixMatrix)
// ============================================================================

struct EnergyCurvePt {
    float x;
    float y;
};

static __forceinline void EvalEnergyCurve(const uint8_t* curveTbl, float progress, float* out) {
    const EnergyCurvePt* pts = (const EnergyCurvePt*)(curveTbl + 4);
    EnergyCurvePt prev;
    prev.x = 0.0f;
    prev.y = 0.0f;
    for (uint32_t i = 0; i < *(const uint32_t*)curveTbl; ++i) {
        if (pts[i].x > prev.x && pts[i].x >= progress) {
            *out = (pts[i].y - prev.y) * (progress - prev.x) / (pts[i].x - prev.x) + prev.y;
            return;
        }
        *out = pts[i].y;
        prev = pts[i];
    }
}

static inline bool IsEnvBits13(uint32_t flags) {
    switch (flags & 0x7000u) {
    case 0x1000u:
    case 0x3000u:
        return true;
    default:
        return false;
    }
}

static inline uint32_t EnvModeOfFlags(uint32_t flags) {
    switch (flags & 0x7000u) {
    case 0x2000u: return 1;
    case 0x4000u: return 2;
    default:      return 0;
    }
}

static __forceinline int32_t GetWaveActiveChannels(const uint8_t* hdr, uint32_t nodeChMask) {
    uint32_t magic = *(const uint32_t*)hdr;
    int32_t ch = 1;
    if (nodeChMask != 0) {
        if (magic == 0x27052510u || magic == 0x2eb6ca6fu || magic == 0x36686fceu || magic == 0x4ebdfd41u || magic == 0xfa3dd12bu) {
            ch = *(const int32_t*)(hdr + 0x0c);
        }
        if ((nodeChMask & 8) != 0) {
            --ch;
        }
    } else {
        uint32_t hdrMask = 0;
        if (magic == 0x27052510u || magic == 0x2eb6ca6fu || magic == 0x36686fceu || magic == 0x4ebdfd41u || magic == 0xfa3dd12bu) {
            uint32_t m = *(const uint32_t*)(hdr + 0x24);
            if (m != 0) {
                ch = *(const int32_t*)(hdr + 0x0c);
                hdrMask = m;
            }
        }
        if ((hdrMask & 8) != 0) {
            --ch;
        }
    }
    return ch;
}

static inline uint32_t MapBusMode(uint8_t rawMode) {
    switch (rawMode) {
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    default: return 0;
    }
}

static inline uint8_t MapBusChCount(uint8_t rawCh) {
    switch (rawCh) {
    case 1: return 1;
    case 2: return 2;
    case 6: return 6;
    case 8: return 8;
    default: return 0;
    }
}

// FUNCTION: KTSL2 0x14039ab10
int32_t SoundNodeWave::vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (m_state < 3 || m_state > 6) {
        return 0;
    }
    const uint8_t* assetBase = m_refA->m_data;
    if (*(const uint32_t*)(assetBase + 0x10) < 1) {
        return 0;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            return 0;
        }
    }
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    float gain = catGain * a3;
    float auxGain = catGain * a5;
    VoiceTrackSlotA* slot = &m_tracks[a1];
    if (m_sub12 != NULL) {
        uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
        const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
        uint32_t magic = *(const uint32_t*)hdr;
        if (magic != 0x4ebdfd41u && magic != 0xfa3dd12bu && magic != 0x27052510u && magic != 0x2eb6ca6fu && magic != 0x36686fceu) {
            if (slot->f00 != 0.0f) {
                slot->f00 = 0.0f;
                m_uDC |= 1;
            }
            return 0;
        }
        float sqGain = gain * gain;
        const uint8_t* curveTbl = NULL;
        float energyPeak = 1.0f;
        float energyBlend = 0.0f;
        switch (magic) {
        case 0x27052510u:
        case 0x2eb6ca6fu:
        case 0x36686fceu:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x40);
            energyPeak = *(const float*)(hdr + 0x38);
            energyBlend = *(const float*)(hdr + 0x3c);
            break;
        case 0x4ebdfd41u:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x38);
            energyPeak = *(const float*)(hdr + 0x34);
            break;
        case 0xfa3dd12bu:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x3c);
            energyPeak = *(const float*)(hdr + 0x34);
            energyBlend = *(const float*)(hdr + 0x38);
            break;
        default:
            break;
        }
        if ((m_data->flags & 0x400) != 0) {
            sqGain *= energyPeak * a7;
        }
        float curVal = 0.0f;
        float weightedSq;
        if (*(const uint32_t*)curveTbl != 0 && energyPeak >= 4.76837158203125e-07f) {
            float prog = m_fD4;
            if (m_state == 5) {
                prog = m_voiceList.m_head->m_progress34;
            }
            EvalEnergyCurve(curveTbl, prog, &curVal);
            if (out1 != NULL && out2 != NULL) {
                *out1 = energyPeak * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
                *out2 = curVal * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
            }
            if (energyBlend > 0.0f) {
                curVal += (energyPeak - curVal) * energyBlend;
            }
            weightedSq = (curVal / energyPeak) * sqGain;
        } else {
            if (out1 != NULL && out2 != NULL) {
                float v = energyPeak * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
                *out2 = v;
                *out1 = v;
            }
            weightedSq = sqGain;
        }
        if (out1 != NULL && out2 != NULL) {
            *out1 *= m_fB4;
            *out2 *= m_fB4;
        }
        weightedSq *= m_fB4;
        SubEntry12* subs = m_sub12;
        subs[a1].f00 = sqGain;
        float a0 = *(const float*)&m_uA0;
        subs[a1].f04 = (a0 > 0.0f) ? (a0 * weightedSq) : 0.0f;
        subs[a1].f08 = *(const float*)((const uint8_t*)m_f40 + 0x68);
        m_b69 = false;
        if (((uint8_t)(m_owner->m_flags >> 5) & 1) != 0 || (m_data->flags & 0x7000) != 0x1000) {
            if (((uint8_t)(m_owner->m_flags >> 5) & 1) == 0 && (int32_t)SoundNodeLayer::GetEnvMode((const Node1Data*)m_data) > 0) {
                int32_t ch = GetWaveActiveChannels(hdr, *(const uint32_t*)((const uint8_t*)m_data + 0x18));
                if (ch > 1) {
                    float fch = (float)ch;
                    subs[a1].f00 /= fch;
                    subs[a1].f04 /= fch;
                    subs[a1].f08 /= fch;
                }
            }
        }
    } else {
        if (out1 != NULL && out2 != NULL) {
            uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
            const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
            const uint8_t* curveTbl = NULL;
            float energyPeak = 1.0f;
            switch (*(const uint32_t*)hdr) {
            case 0x27052510u:
            case 0x2eb6ca6fu:
            case 0x36686fceu:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x40);
                energyPeak = *(const float*)(hdr + 0x38);
                break;
            case 0x4ebdfd41u:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x38);
                energyPeak = *(const float*)(hdr + 0x34);
                break;
            case 0xfa3dd12bu:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x3c);
                energyPeak = *(const float*)(hdr + 0x34);
                break;
            default:
                break;
            }
            if (curveTbl != NULL) {
                if (*(const uint32_t*)curveTbl > 0) {
                    float prog = m_fD4;
                    if (m_state == 5) {
                        prog = m_voiceList.m_head->m_progress34;
                    }
                    *out2 = 0.0f;
                    EvalEnergyCurve(curveTbl, prog, out2);
                    *out1 = energyPeak * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
                    *out2 = *(const float*)((const uint8_t*)m_f40 + 0x80) * m_fA4 * *out2;
                } else {
                    float v = energyPeak * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
                    *out2 = v;
                    *out1 = v;
                }
                *out1 *= m_fB4;
                *out2 *= m_fB4;
            } else {
                *out2 = 0.0f;
                *out1 = 0.0f;
            }
        }
        gain *= m_fA4;
        if (slot->f00 != gain) {
            slot->f00 = gain;
            m_uDC |= 1;
            m_b69 = false;
        }
    }
    if (slot->f04 != a4) {
        slot->f04 = a4;
        m_uDC |= 1;
        m_b69 = false;
    }
    if (slot->f08 != auxGain) {
        slot->f08 = auxGain;
        m_uDC |= 1;
    }
    const LayerEnvCtx* ctx = (const LayerEnvCtx*)a6;
    float lfe0 = 1.0f;
    float lfe1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &lfe0, &lfe1);
    }
    lfe0 *= auxGain;
    lfe1 *= auxGain;
    if (slot->f0c != lfe0) {
        slot->f0c = lfe0;
        m_uDC |= 1;
    }
    if (slot->f10 != lfe1) {
        slot->f10 = lfe1;
        m_uDC |= 1;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14039b660
int32_t SoundNodeWaveParam::vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    default:
        return 0;
    }
    const uint8_t* assetBase = m_refA->m_data;
    if (*(const uint32_t*)(assetBase + 0x10) < 1) {
        return 0;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            return 0;
        }
    }
    float gain = a3 * m_fBC;
    float auxGain = a5 * *(const float*)&m_uC0;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->type == 1 && p.value08 != 0.0f) {
            p.value08 = 0.0f;
            p.value0c = p.data->Evaluate(0.0f);
        }
        switch (p.data->subType) {
        case 0:
            gain *= p.value0c;
            break;
        case 1:
            auxGain *= p.value0c;
            break;
        default:
            break;
        }
    }
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    gain *= catGain;
    auxGain *= catGain;
    VoiceTrackSlotB* slot = &m_tracks[a1];
    if (m_sub12 != NULL) {
        uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
        const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
        uint32_t magic = *(const uint32_t*)hdr;
        if (magic != 0x4ebdfd41u && magic != 0xfa3dd12bu && magic != 0x27052510u && magic != 0x2eb6ca6fu && magic != 0x36686fceu) {
            if (slot->f00 != 0.0f) {
                slot->f00 = 0.0f;
                m_u10c |= 1;
            }
            return 0;
        }
        float sqGain = gain * gain;
        const uint8_t* curveTbl = NULL;
        float energyPeak = 1.0f;
        float energyBlend = 0.0f;
        switch (magic) {
        case 0x27052510u:
        case 0x2eb6ca6fu:
        case 0x36686fceu:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x40);
            energyPeak = *(const float*)(hdr + 0x38);
            energyBlend = *(const float*)(hdr + 0x3c);
            break;
        case 0x4ebdfd41u:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x38);
            energyPeak = *(const float*)(hdr + 0x34);
            break;
        case 0xfa3dd12bu:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x3c);
            energyPeak = *(const float*)(hdr + 0x34);
            energyBlend = *(const float*)(hdr + 0x38);
            break;
        default:
            break;
        }
        if ((m_data->flags & 0x400) != 0) {
            sqGain *= energyPeak * a7;
        }
        float curVal = 0.0f;
        float weightedSq;
        if (*(const uint32_t*)curveTbl != 0 && energyPeak >= 4.76837158203125e-07f) {
            float prog = m_f104;
            if (m_state == 5) {
                prog = m_voiceList.m_head->m_progress34;
            }
            EvalEnergyCurve(curveTbl, prog, &curVal);
            if (out1 != NULL && out2 != NULL) {
                *out1 = energyPeak * m_fBC;
                *out2 = curVal * m_fBC;
            }
            if (energyBlend > 0.0f) {
                curVal += (energyPeak - curVal) * energyBlend;
            }
            weightedSq = (curVal / energyPeak) * sqGain;
        } else {
            if (out1 != NULL && out2 != NULL) {
                float v = energyPeak * m_fBC;
                *out2 = v;
                *out1 = v;
            }
            weightedSq = sqGain;
        }
        if (out1 != NULL && out2 != NULL) {
            *out1 *= m_fD4;
            *out2 *= m_fD4;
        }
        weightedSq *= m_fD4;
        SubEntry12* subs = m_sub12;
        subs[a1].f00 = sqGain;
        subs[a1].f04 = weightedSq;
        subs[a1].f08 = energyPeak;
        m_b61 = false;
        if (((uint8_t)(m_owner->m_flags >> 5) & 1) != 0 || (m_data->flags & 0x7000) != 0x1000) {
            if (((uint8_t)(m_owner->m_flags >> 5) & 1) == 0 && EnvModeOfFlags(m_data->flags) > 0) {
                int32_t ch = GetWaveActiveChannels(hdr, *(const uint32_t*)((const uint8_t*)m_data + 0x18));
                if (ch > 1) {
                    float fch = (float)ch;
                    subs[a1].f00 /= fch;
                    subs[a1].f04 /= fch;
                    subs[a1].f08 /= fch;
                }
            }
        }
    } else {
        if (out1 != NULL && out2 != NULL) {
            uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
            const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
            const uint8_t* curveTbl = NULL;
            float energyPeak = 1.0f;
            switch (*(const uint32_t*)hdr) {
            case 0x27052510u:
            case 0x2eb6ca6fu:
            case 0x36686fceu:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x40);
                energyPeak = *(const float*)(hdr + 0x38);
                break;
            case 0x4ebdfd41u:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x38);
                energyPeak = *(const float*)(hdr + 0x34);
                break;
            case 0xfa3dd12bu:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x3c);
                energyPeak = *(const float*)(hdr + 0x34);
                break;
            default:
                break;
            }
            if (curveTbl != NULL) {
                if (*(const uint32_t*)curveTbl > 0) {
                    float prog = m_f104;
                    if (m_state == 5) {
                        prog = m_voiceList.m_head->m_progress34;
                    }
                    *out2 = 0.0f;
                    EvalEnergyCurve(curveTbl, prog, out2);
                    *out1 = energyPeak * m_fBC;
                    *out2 = *out2 * m_fBC;
                } else {
                    float v = energyPeak * m_fBC;
                    *out2 = v;
                    *out1 = v;
                }
                *out1 *= m_fD4;
                *out2 *= m_fD4;
            } else {
                *out2 = 0.0f;
                *out1 = 0.0f;
            }
        }
        if (slot->f00 != gain) {
            slot->f00 = gain;
            m_u10c |= 1;
            m_b61 = false;
        }
    }
    if (slot->f04 != a4) {
        slot->f04 = a4;
        m_u10c |= 1;
        m_b61 = false;
    }
    if (slot->f08 != auxGain) {
        slot->f08 = auxGain;
        m_u10c |= 1;
    }
    const LayerEnvCtx* ctx = (const LayerEnvCtx*)a6;
    float lfe0 = 1.0f;
    float lfe1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &lfe0, &lfe1);
    }
    lfe0 *= auxGain;
    lfe1 *= auxGain;
    if (slot->f0c != lfe0) {
        slot->f0c = lfe0;
        m_u10c |= 1;
    }
    if (slot->f10 != lfe1) {
        slot->f10 = lfe1;
        m_u10c |= 1;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14039c650
int32_t SoundNodeWave::vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    default:
        return 0;
    }
    const uint8_t* assetBase = m_refA->m_data;
    if (*(const uint32_t*)(assetBase + 0x10) < 1) {
        return 0;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            return 0;
        }
    }
    const LayerEnvCtx* ctx = (const LayerEnvCtx*)a6;
    float atten;
    if (ctx->env != NULL) {
        atten = ctx->env->Eval(ctx->f08, ctx->f0c, ctx->u14, ctx->f18, ctx->f1c);
    } else {
        atten = 1.0f;
    }
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    float gain = atten * a3 * catGain;
    float auxGain = catGain * a5;
    VoiceTrackSlotA* slot = &m_tracks[a1];
    if (m_sub12 != NULL) {
        uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
        const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
        uint32_t magic = *(const uint32_t*)hdr;
        if (magic != 0x4ebdfd41u && magic != 0xfa3dd12bu && magic != 0x27052510u && magic != 0x2eb6ca6fu && magic != 0x36686fceu) {
            if (slot->f00 != 0.0f) {
                slot->f00 = 0.0f;
                m_uDC |= 1;
            }
            return 0;
        }
        float sqGain = gain * gain;
        const uint8_t* curveTbl = NULL;
        float energyPeak = 1.0f;
        float energyBlend = 0.0f;
        switch (magic) {
        case 0x27052510u:
        case 0x2eb6ca6fu:
        case 0x36686fceu:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x40);
            energyPeak = *(const float*)(hdr + 0x38);
            energyBlend = *(const float*)(hdr + 0x3c);
            break;
        case 0x4ebdfd41u:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x38);
            energyPeak = *(const float*)(hdr + 0x34);
            break;
        case 0xfa3dd12bu:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x3c);
            energyPeak = *(const float*)(hdr + 0x34);
            energyBlend = *(const float*)(hdr + 0x38);
            break;
        default:
            break;
        }
        if ((m_data->flags & 0x400) != 0) {
            sqGain *= energyPeak * a7;
        }
        float curVal = 0.0f;
        float weightedSq;
        if (*(const uint32_t*)curveTbl != 0 && energyPeak >= 4.76837158203125e-07f) {
            float prog = m_fD4;
            if (m_state == 5) {
                prog = m_voiceList.m_head->m_progress34;
            }
            EvalEnergyCurve(curveTbl, prog, &curVal);
            if (out1 != NULL && out2 != NULL) {
                *out1 = energyPeak * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
                *out2 = curVal * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
            }
            if (energyBlend > 0.0f) {
                curVal += (energyPeak - curVal) * energyBlend;
            }
            weightedSq = (curVal / energyPeak) * sqGain;
        } else {
            if (out1 != NULL && out2 != NULL) {
                float v = energyPeak * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
                *out2 = v;
                *out1 = v;
            }
            weightedSq = sqGain;
        }
        if (out1 != NULL && out2 != NULL) {
            *out1 *= m_fB4;
            *out2 *= m_fB4;
        }
        weightedSq *= m_fB4;
        SubEntry12* subs = m_sub12;
        subs[a1].f00 = sqGain;
        float a0 = *(const float*)&m_uA0;
        subs[a1].f04 = (a0 > 0.0f) ? (a0 * weightedSq) : 0.0f;
        subs[a1].f08 = *(const float*)((const uint8_t*)m_f40 + 0x68);
        m_b69 = false;
        if (((uint8_t)(m_owner->m_flags >> 5) & 1) != 0 || !IsEnvBits13(m_data->flags)) {
            if (((uint8_t)(m_owner->m_flags >> 5) & 1) == 0 && (int32_t)SoundNodeLayer::GetEnvMode((const Node1Data*)m_data) > 0) {
                int32_t ch = GetWaveActiveChannels(hdr, *(const uint32_t*)((const uint8_t*)m_data + 0x18));
                if (ch > 1) {
                    float fch = (float)ch;
                    subs[a1].f00 /= fch;
                    subs[a1].f04 /= fch;
                    subs[a1].f08 /= fch;
                }
            }
        }
    } else {
        if (out1 != NULL && out2 != NULL) {
            uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
            const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
            const uint8_t* curveTbl = NULL;
            float energyPeak = 1.0f;
            switch (*(const uint32_t*)hdr) {
            case 0x27052510u:
            case 0x2eb6ca6fu:
            case 0x36686fceu:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x40);
                energyPeak = *(const float*)(hdr + 0x38);
                break;
            case 0x4ebdfd41u:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x38);
                energyPeak = *(const float*)(hdr + 0x34);
                break;
            case 0xfa3dd12bu:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x3c);
                energyPeak = *(const float*)(hdr + 0x34);
                break;
            default:
                break;
            }
            if (curveTbl != NULL) {
                if (*(const uint32_t*)curveTbl > 0) {
                    float prog = m_fD4;
                    if (m_state == 5) {
                        prog = m_voiceList.m_head->m_progress34;
                    }
                    *out2 = 0.0f;
                    EvalEnergyCurve(curveTbl, prog, out2);
                    *out1 = energyPeak * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
                    *out2 = *(const float*)((const uint8_t*)m_f40 + 0x80) * m_fA4 * *out2;
                } else {
                    float v = energyPeak * m_fA4 * *(const float*)((const uint8_t*)m_f40 + 0x80);
                    *out2 = v;
                    *out1 = v;
                }
                *out1 *= m_fB4;
                *out2 *= m_fB4;
            } else {
                *out2 = 0.0f;
                *out1 = 0.0f;
            }
        }
        gain *= m_fA4;
        if (slot->f00 != gain) {
            slot->f00 = gain;
            m_uDC |= 1;
            m_b69 = false;
        }
    }
    if (slot->f04 != a4) {
        slot->f04 = a4;
        m_uDC |= 1;
        m_b69 = false;
    }
    if (slot->f08 != auxGain) {
        slot->f08 = auxGain;
        m_uDC |= 1;
    }
    float lfe0 = 1.0f;
    float lfe1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &lfe0, &lfe1);
    }
    lfe0 *= auxGain;
    lfe1 *= auxGain;
    if (slot->f0c != lfe0) {
        slot->f0c = lfe0;
        m_uDC |= 1;
    }
    if (slot->f10 != lfe1) {
        slot->f10 = lfe1;
        m_uDC |= 1;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14039d1d0
int32_t SoundNodeWaveParam::vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    default:
        return 0;
    }
    const uint8_t* assetBase = m_refA->m_data;
    if (*(const uint32_t*)(assetBase + 0x10) < 1) {
        return 0;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            return 0;
        }
    }
    const LayerEnvCtx* ctx = (const LayerEnvCtx*)a6;
    float atten;
    if (ctx->env != NULL) {
        atten = ctx->env->Eval(ctx->f08, ctx->f0c, ctx->u14, ctx->f18, ctx->f1c);
    } else {
        atten = 1.0f;
    }
    float gain = a3 * m_fBC * atten;
    float auxGain = a5 * *(const float*)&m_uC0;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->type == 1 && p.value08 != 0.0f) {
            p.value08 = 0.0f;
            p.value0c = p.data->Evaluate(0.0f);
        }
        switch (p.data->subType) {
        case 0:
            gain *= p.value0c;
            break;
        case 1:
            auxGain *= p.value0c;
            break;
        default:
            break;
        }
    }
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    gain *= catGain;
    auxGain *= catGain;
    VoiceTrackSlotB* slot = &m_tracks[a1];
    if (m_sub12 != NULL) {
        uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
        const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
        uint32_t magic = *(const uint32_t*)hdr;
        if (magic != 0x4ebdfd41u && magic != 0xfa3dd12bu && magic != 0x27052510u && magic != 0x2eb6ca6fu && magic != 0x36686fceu) {
            if (slot->f00 != 0.0f) {
                slot->f00 = 0.0f;
                m_u10c |= 1;
            }
            return 0;
        }
        float sqGain = gain * gain;
        const uint8_t* curveTbl = NULL;
        float energyPeak = 1.0f;
        float energyBlend = 0.0f;
        switch (magic) {
        case 0x27052510u:
        case 0x2eb6ca6fu:
        case 0x36686fceu:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x40);
            energyPeak = *(const float*)(hdr + 0x38);
            energyBlend = *(const float*)(hdr + 0x3c);
            break;
        case 0x4ebdfd41u:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x38);
            energyPeak = *(const float*)(hdr + 0x34);
            break;
        case 0xfa3dd12bu:
            curveTbl = hdr + *(const uint32_t*)(hdr + 0x3c);
            energyPeak = *(const float*)(hdr + 0x34);
            energyBlend = *(const float*)(hdr + 0x38);
            break;
        default:
            break;
        }
        if ((m_data->flags & 0x400) != 0) {
            sqGain *= energyPeak * a7;
        }
        float curVal = 0.0f;
        float weightedSq;
        if (*(const uint32_t*)curveTbl != 0 && energyPeak >= 4.76837158203125e-07f) {
            float prog = m_f104;
            if (m_state == 5) {
                prog = m_voiceList.m_head->m_progress34;
            }
            EvalEnergyCurve(curveTbl, prog, &curVal);
            if (out1 != NULL && out2 != NULL) {
                *out1 = energyPeak * m_fBC;
                *out2 = curVal * m_fBC;
            }
            if (energyBlend > 0.0f) {
                curVal += (energyPeak - curVal) * energyBlend;
            }
            weightedSq = (curVal / energyPeak) * sqGain;
        } else {
            if (out1 != NULL && out2 != NULL) {
                float v = energyPeak * m_fBC;
                *out2 = v;
                *out1 = v;
            }
            weightedSq = sqGain;
        }
        if (out1 != NULL && out2 != NULL) {
            *out1 *= m_fD4;
            *out2 *= m_fD4;
        }
        weightedSq *= m_fD4;
        SubEntry12* subs = m_sub12;
        subs[a1].f00 = sqGain;
        subs[a1].f04 = weightedSq;
        subs[a1].f08 = energyPeak;
        m_b61 = false;
        if (((uint8_t)(m_owner->m_flags >> 5) & 1) != 0 || !IsEnvBits13(m_data->flags)) {
            if (((uint8_t)(m_owner->m_flags >> 5) & 1) == 0 && EnvModeOfFlags(m_data->flags) > 0) {
                int32_t ch = GetWaveActiveChannels(hdr, *(const uint32_t*)((const uint8_t*)m_data + 0x18));
                if (ch > 1) {
                    float fch = (float)ch;
                    subs[a1].f00 /= fch;
                    subs[a1].f04 /= fch;
                    subs[a1].f08 /= fch;
                }
            }
        }
    } else {
        if (out1 != NULL && out2 != NULL) {
            uint32_t tblOff = *(const uint32_t*)(assetBase + 0x14);
            const uint8_t* hdr = assetBase + *(const uint32_t*)(assetBase + tblOff);
            const uint8_t* curveTbl = NULL;
            float energyPeak = 1.0f;
            switch (*(const uint32_t*)hdr) {
            case 0x27052510u:
            case 0x2eb6ca6fu:
            case 0x36686fceu:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x40);
                energyPeak = *(const float*)(hdr + 0x38);
                break;
            case 0x4ebdfd41u:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x38);
                energyPeak = *(const float*)(hdr + 0x34);
                break;
            case 0xfa3dd12bu:
                curveTbl = hdr + *(const uint32_t*)(hdr + 0x3c);
                energyPeak = *(const float*)(hdr + 0x34);
                break;
            default:
                break;
            }
            if (curveTbl != NULL) {
                if (*(const uint32_t*)curveTbl > 0) {
                    float prog = m_f104;
                    if (m_state == 5) {
                        prog = m_voiceList.m_head->m_progress34;
                    }
                    *out2 = 0.0f;
                    EvalEnergyCurve(curveTbl, prog, out2);
                    *out1 = energyPeak * m_fBC;
                    *out2 = *out2 * m_fBC;
                } else {
                    float v = energyPeak * m_fBC;
                    *out2 = v;
                    *out1 = v;
                }
                *out1 *= m_fD4;
                *out2 *= m_fD4;
            } else {
                *out2 = 0.0f;
                *out1 = 0.0f;
            }
        }
        if (slot->f00 != gain) {
            slot->f00 = gain;
            m_u10c |= 1;
            m_b61 = false;
        }
    }
    if (slot->f04 != a4) {
        slot->f04 = a4;
        m_u10c |= 1;
        m_b61 = false;
    }
    if (slot->f08 != auxGain) {
        slot->f08 = auxGain;
        m_u10c |= 1;
    }
    float lfe0 = 1.0f;
    float lfe1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &lfe0, &lfe1);
    }
    lfe0 *= auxGain;
    lfe1 *= auxGain;
    if (slot->f0c != lfe0) {
        slot->f0c = lfe0;
        m_u10c |= 1;
    }
    if (slot->f10 != lfe1) {
        slot->f10 = lfe1;
        m_u10c |= 1;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14039e100
int32_t SoundNodeWave::vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a8) {
        if ((m_b12a & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b12a &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotA* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_uDC |= 1;
        }
        return 0;
    }
    if ((slot->f00 <= 0.0f || slot->f04 <= 0.0f) && slot->b21 > 0) {
        return 0;
    }
    if (m_refA == NULL || *(const uint32_t*)(m_refA->m_data + 0x10) == 0) {
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_uDC |= 1;
        }
        return -4;
    }
    const uint8_t* ab = m_refA->m_data;
    const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
    if (hdr == NULL) {
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_uDC |= 1;
        }
        return -4;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            if (slot->b21 != 0) {
                slot->b21 = 0;
                m_uDC |= 1;
            }
            return -57;
        }
    }
    const uint8_t* catData = *(const uint8_t* const*)((const uint8_t*)a2 + 0x38);
    uint32_t busCount = *(const uint32_t*)(catData + 0x0c);
    if (busCount > m_subCount) {
        busCount = m_subCount;
    }
    bool directOnly = ((m_owner->m_flags >> 5) & 1) != 0;
    if (!directOnly && (m_data->flags & 0x7000) == 0x1000) {
        directOnly = true;
    }
    uint32_t chMask = 0;
    if (!directOnly) {
        chMask = ((const uint8_t*)m_data)[0x18];
        if (chMask == 0) {
            switch (*(const uint32_t*)hdr) {
            case 0x4ebdfd41u:
            case 0x27052510u:
            case 0x2eb6ca6fu:
            case 0x36686fceu:
            case 0x434b42abu:
            case 0xe96fd86au:
            case 0xf973f26fu:
            case 0xfa3dd12bu:
                chMask = hdr[0x24];
                break;
            default:
                chMask = 0;
                break;
            }
        }
    }
    const float* busGains = (const float*)(catData + *(const uint32_t*)(catData + 0x14));
    const uint8_t* busModes = catData + *(const uint32_t*)(catData + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    int32_t envMode = directOnly ? 0 : (int32_t)SoundNodeLayer::GetEnvMode((const Node1Data*)m_data);
    float f28 = (chMask != 0) ? 1.0f : 0.0f;
    float f2c = 0.0f;
    if (chMask != 0 && envMode == 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busId = busIds[i];
            uint32_t mode = MapBusMode(busModes[i]);
            float g = busGains[i];
            uint8_t ch = MapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b21 || dst->busIdx != busId || dst->gain08 != g || dst->chCount != ch || dst->f04 != mode) {
                dst->f04 = mode;
                dst->gain08 = g;
                dst->busIdx = busId;
                dst->chCount = ch;
                float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = ones[k];
                }
                if ((chMask & 8) == 0) {
                    dst->weights[3] = *(const float*)((const uint8_t*)m_f40 + 0x9c);
                }
                m_uDC |= 1;
            }
            ++outCount;
        }
    } else {
        float x = a4;
        float y = a5;
        float radius = a5;
        if (a7) {
            float ax = (x < 0.0f) ? -x : x;
            float ay = (y < 0.0f) ? -y : y;
            radius = (ax > ay) ? ax : ay;
        } else {
            bool is71 = (a6 < 8) || ((*(const uint32_t*)((const uint8_t*)m_f40 + 0x6c) != 0) && ((*(const uint32_t*)((const uint8_t*)m_f40 + 0x6c) & 0xc0) == 0));
            ConvertPolarToXY(a3, a4, a5, &x, &y, is71);
        }
        if (chMask != 0 && envMode == 2 && radius > 0.5f) {
            if (radius >= 1.0f) {
                f28 = 0.0f;
                f2c = 1.0f;
            } else {
                float c = cosf((radius - 0.5f) * 3.1415927410125732f);
                f28 = c;
                f2c = 1.0f - c;
            }
        }
        float spread = *(const float*)((const uint8_t*)m_f40 + 0x98);
        bool hasLfe = (chMask & 8) != 0;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub4C tmp;
            tmp.busIdx = busIds[i];
            uint32_t mode;
            switch (busModes[i]) {
            case 0: mode = 0; break;
            case 1: mode = 1; break;
            case 2: mode = 2; break;
            case 3: mode = 3; break;
            default: mode = 0; break;
            }
            tmp.f04 = mode;
            tmp.gain08 = busGains[i];
            switch (busChs[i]) {
            case 8:
                tmp.chCount = 8;
                if ((a6 < 8) || ((*(const uint32_t*)((const uint8_t*)m_f40 + 0x6c) != 0) && ((*(const uint32_t*)((const uint8_t*)m_f40 + 0x6c) & 0xc0) == 0))) {
                    Pan8ChAlt(tmp.weights, x, y, spread, *(const float*)((const uint8_t*)a2 + 0x58));
                    if (f2c > 0.0f) {
                        Pan8ChAltSpread(&tmp.weights[8], x / radius, y / radius, spread);
                    }
                } else {
                    Pan8Ch(tmp.weights, x, y, spread, *(const float*)((const uint8_t*)a2 + 0x58));
                    if (f2c > 0.0f) {
                        Pan8ChSpread(&tmp.weights[8], x / radius, y / radius, spread);
                    }
                }
                if (hasLfe) {
                    tmp.weights[3] = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? (1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) : 0.0f;
                } else {
                    float lv = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? ((1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) * *(const float*)((const uint8_t*)m_f40 + 0x9c)) : 0.0f;
                    tmp.weights[3] = lv;
                    if (envMode > 0 && lv > 0.0f) {
                        float sq = tmp.weights[0]*tmp.weights[0] + tmp.weights[1]*tmp.weights[1] + tmp.weights[2]*tmp.weights[2]
                                 + tmp.weights[4]*tmp.weights[4] + tmp.weights[5]*tmp.weights[5] + tmp.weights[6]*tmp.weights[6] + tmp.weights[7]*tmp.weights[7];
                        float norm = sqrtf(sq);
                        if (norm > 0.0f) {
                            float sum = tmp.weights[0] + tmp.weights[1] + tmp.weights[2] + tmp.weights[4] + tmp.weights[5] + tmp.weights[6] + tmp.weights[7];
                            tmp.weights[3] = lv * (norm / sum);
                        } else {
                            tmp.weights[3] = 0.0f;
                        }
                    }
                }
                break;
            case 6:
                tmp.chCount = 6;
                Pan6Ch(tmp.weights, x, y, spread, *(const float*)((const uint8_t*)a2 + 0x58));
                if (f2c > 0.0f) {
                    Pan6ChSpread(&tmp.weights[8], x / radius, y / radius, spread);
                }
                if (hasLfe) {
                    tmp.weights[3] = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? (1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) : 0.0f;
                } else {
                    float lv = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? ((1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) * *(const float*)((const uint8_t*)m_f40 + 0x9c)) : 0.0f;
                    tmp.weights[3] = lv;
                    if (envMode > 0 && lv > 0.0f) {
                        float sq = tmp.weights[0]*tmp.weights[0] + tmp.weights[1]*tmp.weights[1] + tmp.weights[2]*tmp.weights[2]
                                 + tmp.weights[4]*tmp.weights[4] + tmp.weights[5]*tmp.weights[5];
                        float norm = sqrtf(sq);
                        if (norm > 0.0f) {
                            float sum = tmp.weights[0] + tmp.weights[1] + tmp.weights[2] + tmp.weights[4] + tmp.weights[5];
                            tmp.weights[3] = lv * (norm / sum);
                        } else {
                            tmp.weights[3] = 0.0f;
                        }
                    }
                }
                break;
            case 2:
                tmp.chCount = 2;
                Pan2Ch(tmp.weights, x, *(const float*)((const uint8_t*)a2 + 0x58));
                if (f2c > 0.0f) {
                    Pan2ChSpread(&tmp.weights[8], x / radius);
                }
                break;
            case 1:
                tmp.chCount = 1;
                if (envMode > 0) {
                    if (*(const float*)((const uint8_t*)m_f40 + 0x98) > 0.0f) {
                        tmp.weights[2] = 1.0f;
                    } else {
                        tmp.weights[0] = 0.7071067690849304f;
                        tmp.weights[1] = 0.7071067690849304f;
                    }
                } else {
                    tmp.weights[0] = 1.0f;
                }
                break;
            default:
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b21) {
                dst->busIdx = tmp.busIdx;
                dst->f04 = tmp.f04;
                dst->gain08 = tmp.gain08;
                dst->chCount = tmp.chCount;
                if (envMode > 0) {
                    for (uint32_t k = 0; k < 16; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                } else {
                    for (uint32_t k = 0; k < dst->chCount; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                }
                m_uDC |= 1;
            } else {
                if (dst->busIdx != tmp.busIdx || dst->gain08 != tmp.gain08 || dst->chCount != tmp.chCount || dst->f04 != tmp.f04) {
                    dst->busIdx = tmp.busIdx;
                    dst->f04 = tmp.f04;
                    dst->gain08 = tmp.gain08;
                    dst->chCount = tmp.chCount;
                    m_uDC |= 1;
                }
                if (envMode > 0) {
                    if (memcmp(dst->weights, tmp.weights, sizeof(tmp.weights)) != 0) {
                        for (uint32_t k = 0; k < 16; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_uDC |= 1;
                    }
                } else {
                    if (memcmp(dst->weights, tmp.weights, (size_t)dst->chCount * 4) != 0) {
                        for (uint32_t k = 0; k < dst->chCount; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_uDC |= 1;
                    }
                }
            }
            ++outCount;
        }
    }
    if (slot->b21 != outCount) {
        slot->b21 = outCount;
        m_uDC |= 1;
    }
    if (slot->u24 != chMask) {
        slot->u24 = chMask;
        m_uDC |= 1;
    }
    if (chMask != 0) {
        if (slot->b22 == 0) {
            if (envMode > 0) {
                slot->b22 = 1;
                m_uDC |= 1;
            }
        } else if (envMode == 0) {
            slot->b22 = 0;
            m_uDC |= 1;
        }
        if (slot->f28 != f28) {
            slot->f28 = f28;
            m_uDC |= 1;
        }
        if (slot->f2c != f2c) {
            slot->f2c = f2c;
            m_uDC |= 1;
        }
    } else {
        slot->b22 = 0;
    }
    m_b12a |= (uint8_t)(1u << a1);
    return 0;
}

// FUNCTION: KTSL2 0x14039f460
int32_t SoundNodeWaveParam::vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a8) {
        if ((m_b15a & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b15a &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotB* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_u10c |= 1;
        }
        return 0;
    }
    if ((slot->f00 <= 0.0f || slot->f04 <= 0.0f) && slot->b21 > 0) {
        return 0;
    }
    if (m_refA == NULL || *(const uint32_t*)(m_refA->m_data + 0x10) == 0) {
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_u10c |= 1;
        }
        return -4;
    }
    const uint8_t* ab = m_refA->m_data;
    const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
    if (hdr == NULL) {
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_u10c |= 1;
        }
        return -4;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            if (slot->b21 != 0) {
                slot->b21 = 0;
                m_u10c |= 1;
            }
            return -57;
        }
    }
    const uint8_t* catData = *(const uint8_t* const*)((const uint8_t*)a2 + 0x38);
    uint32_t busCount = *(const uint32_t*)(catData + 0x0c);
    if (busCount > m_subCount) {
        busCount = m_subCount;
    }
    bool directOnly = ((m_owner->m_flags >> 5) & 1) != 0;
    if (!directOnly && (m_data->flags & 0x7000) == 0x1000) {
        directOnly = true;
    }
    uint32_t chMask = 0;
    if (!directOnly) {
        chMask = ((const uint8_t*)m_data)[0x18];
        if (chMask == 0) {
            switch (*(const uint32_t*)hdr) {
            case 0x4ebdfd41u:
            case 0x27052510u:
            case 0x2eb6ca6fu:
            case 0x36686fceu:
            case 0x434b42abu:
            case 0xe96fd86au:
            case 0xf973f26fu:
            case 0xfa3dd12bu:
                chMask = hdr[0x24];
                break;
            default:
                chMask = 0;
                break;
            }
        }
    }
    const float* busGains = (const float*)(catData + *(const uint32_t*)(catData + 0x14));
    const uint8_t* busModes = catData + *(const uint32_t*)(catData + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    int32_t envMode = directOnly ? 0 : (int32_t)SoundNodeWaveParam::GetEnvMode(m_data);
    float f28 = (chMask != 0) ? 1.0f : 0.0f;
    float f2c = 0.0f;
    if (chMask != 0 && envMode == 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busId = busIds[i];
            uint32_t mode = MapBusMode(busModes[i]);
            float g = busGains[i];
            uint8_t ch = MapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b21 || dst->busIdx != busId || dst->gain08 != g || dst->chCount != ch || dst->f04 != mode) {
                dst->f04 = mode;
                dst->gain08 = g;
                dst->busIdx = busId;
                dst->chCount = ch;
                float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = ones[k];
                }
                if ((chMask & 8) == 0) {
                    dst->weights[3] = *(const float*)&m_uDC;
                }
                m_u10c |= 1;
            }
            ++outCount;
        }
    } else {
        float x = a4;
        float y = a5;
        float radius;
        if (a7) {
            if (*(const uint32_t*)m_data == 0x82a1d288u && (m_data->flags & 0x100000u) != 0) {
                x += *(const float*)&m_uE0;
                y += *(const float*)&m_uE4;
            }
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                uint16_t st = p.data->subType;
                if (st == 7) {
                    x += p.value0c;
                } else if (st == 8) {
                    y += p.value0c;
                }
            }
            if (x < -1.0f) x = -1.0f;
            else if (x > 1.0f) x = 1.0f;
            if (y < -1.0f) y = -1.0f;
            else if (y > 1.0f) y = 1.0f;
            float ax = (x < 0.0f) ? -x : x;
            float ay = (y < 0.0f) ? -y : y;
            radius = (ax > ay) ? ax : ay;
        } else {
            if (*(const uint32_t*)m_data == 0x82a1d288u && (m_data->flags & 0x100000u) == 0) {
                x += *(const float*)&m_uE0;
                y += *(const float*)&m_uE4;
            }
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                uint16_t st = p.data->subType;
                if (st == 3) {
                    x += p.value0c;
                } else if (st == 4) {
                    y *= p.value0c;
                }
            }
            float angle = (x > 3.1415927410125732f) ? 3.1415927410125732f : ((x < -3.1415927410125732f) ? -3.1415927410125732f : x);
            radius = (y < 0.0f) ? 0.0f : ((y > 1.0f) ? 1.0f : y);
            bool is71 = (a6 < 8) || (chMask != 0 && (chMask & 0xc0) == 0);
            ConvertPolarToXY(a3, angle, radius, &x, &y, is71);
        }
        if (chMask != 0 && envMode == 2 && radius > 0.5f) {
            if (radius >= 1.0f) {
                f28 = 0.0f;
                f2c = 1.0f;
            } else {
                float c = cosf((radius - 0.5f) * 3.1415927410125732f);
                f28 = c;
                f2c = 1.0f - c;
            }
        }
        float spread = *(const float*)&m_uD8;
        bool hasLfe = (chMask & 8) != 0;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub4C tmp;
            tmp.busIdx = busIds[i];
            uint32_t mode;
            switch (busModes[i]) {
            case 0: mode = 0; break;
            case 1: mode = 1; break;
            case 2: mode = 2; break;
            case 3: mode = 3; break;
            default: mode = 0; break;
            }
            tmp.f04 = mode;
            tmp.gain08 = busGains[i];
            switch (busChs[i]) {
            case 8:
                tmp.chCount = 8;
                if ((a6 < 8) || (chMask != 0 && (chMask & 0xc0) == 0)) {
                    Pan8ChAlt(tmp.weights, x, y, spread, *(const float*)((const uint8_t*)a2 + 0x58));
                    if (f2c > 0.0f) {
                        Pan8ChAltSpread(&tmp.weights[8], x / radius, y / radius, spread);
                    }
                } else {
                    Pan8Ch(tmp.weights, x, y, spread, *(const float*)((const uint8_t*)a2 + 0x58));
                    if (f2c > 0.0f) {
                        Pan8ChSpread(&tmp.weights[8], x / radius, y / radius, spread);
                    }
                }
                if (hasLfe) {
                    tmp.weights[3] = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? (1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) : 0.0f;
                } else {
                    float lv = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? ((1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) * *(const float*)&m_uDC) : 0.0f;
                    tmp.weights[3] = lv;
                    if (envMode > 0 && lv > 0.0f) {
                        float sq = tmp.weights[0]*tmp.weights[0] + tmp.weights[1]*tmp.weights[1] + tmp.weights[2]*tmp.weights[2]
                                 + tmp.weights[4]*tmp.weights[4] + tmp.weights[5]*tmp.weights[5] + tmp.weights[6]*tmp.weights[6] + tmp.weights[7]*tmp.weights[7];
                        float norm = sqrtf(sq);
                        if (norm > 0.0f) {
                            float sum = tmp.weights[0] + tmp.weights[1] + tmp.weights[2] + tmp.weights[4] + tmp.weights[5] + tmp.weights[6] + tmp.weights[7];
                            tmp.weights[3] = lv * (norm / sum);
                        } else {
                            tmp.weights[3] = 0.0f;
                        }
                    }
                }
                break;
            case 6:
                tmp.chCount = 6;
                Pan6Ch(tmp.weights, x, y, spread, *(const float*)((const uint8_t*)a2 + 0x58));
                if (f2c > 0.0f) {
                    Pan6ChSpread(&tmp.weights[8], x / radius, y / radius, spread);
                }
                if (hasLfe) {
                    tmp.weights[3] = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? (1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) : 0.0f;
                } else {
                    float lv = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? ((1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) * *(const float*)&m_uDC) : 0.0f;
                    tmp.weights[3] = lv;
                    if (envMode > 0 && lv > 0.0f) {
                        float sq = tmp.weights[0]*tmp.weights[0] + tmp.weights[1]*tmp.weights[1] + tmp.weights[2]*tmp.weights[2]
                                 + tmp.weights[4]*tmp.weights[4] + tmp.weights[5]*tmp.weights[5];
                        float norm = sqrtf(sq);
                        if (norm > 0.0f) {
                            float sum = tmp.weights[0] + tmp.weights[1] + tmp.weights[2] + tmp.weights[4] + tmp.weights[5];
                            tmp.weights[3] = lv * (norm / sum);
                        } else {
                            tmp.weights[3] = 0.0f;
                        }
                    }
                }
                break;
            case 2:
                tmp.chCount = 2;
                Pan2Ch(tmp.weights, x, *(const float*)((const uint8_t*)a2 + 0x58));
                if (f2c > 0.0f) {
                    Pan2ChSpread(&tmp.weights[8], x / radius);
                }
                break;
            case 1:
                tmp.chCount = 1;
                if (envMode > 0) {
                    if (*(const float*)&m_uD8 > 0.0f) {
                        tmp.weights[2] = 1.0f;
                    } else {
                        tmp.weights[0] = 0.7071067690849304f;
                        tmp.weights[1] = 0.7071067690849304f;
                    }
                } else {
                    tmp.weights[0] = 1.0f;
                }
                break;
            default:
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b21) {
                dst->busIdx = tmp.busIdx;
                dst->f04 = tmp.f04;
                dst->gain08 = tmp.gain08;
                dst->chCount = tmp.chCount;
                if (envMode > 0) {
                    for (uint32_t k = 0; k < 16; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                } else {
                    for (uint32_t k = 0; k < dst->chCount; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                }
                m_u10c |= 1;
            } else {
                if (dst->busIdx != tmp.busIdx || dst->gain08 != tmp.gain08 || dst->chCount != tmp.chCount || dst->f04 != tmp.f04) {
                    dst->busIdx = tmp.busIdx;
                    dst->f04 = tmp.f04;
                    dst->gain08 = tmp.gain08;
                    dst->chCount = tmp.chCount;
                    m_u10c |= 1;
                }
                if (envMode > 0) {
                    if (memcmp(dst->weights, tmp.weights, sizeof(tmp.weights)) != 0) {
                        for (uint32_t k = 0; k < 16; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_u10c |= 1;
                    }
                } else {
                    if (memcmp(dst->weights, tmp.weights, (size_t)dst->chCount * 4) != 0) {
                        for (uint32_t k = 0; k < dst->chCount; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_u10c |= 1;
                    }
                }
            }
            ++outCount;
        }
    }
    if (slot->b21 != outCount) {
        slot->b21 = outCount;
        m_u10c |= 1;
    }
    if (slot->u24 != chMask) {
        slot->u24 = chMask;
        m_u10c |= 1;
    }
    if (chMask != 0) {
        if (slot->b22 == 0) {
            if (envMode > 0) {
                slot->b22 = 1;
                m_u10c |= 1;
            }
        } else if (envMode == 0) {
            slot->b22 = 0;
            m_u10c |= 1;
        }
        if (slot->f28 != f28) {
            slot->f28 = f28;
            m_u10c |= 1;
        }
        if (slot->f2c != f2c) {
            slot->f2c = f2c;
            m_u10c |= 1;
        }
    } else {
        slot->b22 = 0;
    }
    m_b15a |= (uint8_t)(1u << a1);
    return 0;
}

// FUNCTION: KTSL2 0x1403a0ba0
int32_t SoundNodeWave::vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a11) {
        if ((m_b12a & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b12a &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotA* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_uDC |= 1;
        }
        return 0;
    }
    if ((slot->f00 <= 0.0f || slot->f04 <= 0.0f) && slot->b21 > 0) {
        return 0;
    }
    if (m_refA == NULL || *(const uint32_t*)(m_refA->m_data + 0x10) == 0) {
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_uDC |= 1;
        }
        return -4;
    }
    const uint8_t* ab = m_refA->m_data;
    const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
    if (hdr == NULL) {
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_uDC |= 1;
        }
        return -4;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            if (slot->b21 != 0) {
                slot->b21 = 0;
                m_uDC |= 1;
            }
            return -57;
        }
    }
    const uint8_t* catData = *(const uint8_t* const*)((const uint8_t*)a2 + 0x38);
    uint32_t busCount = *(const uint32_t*)(catData + 0x0c);
    if (busCount > m_subCount) {
        busCount = m_subCount;
    }
    bool directOnly = ((m_owner->m_flags >> 5) & 1) != 0;
    if (!directOnly) {
        uint32_t df = m_data->flags & 0x7000;
        if (df == 0x1000 || df == 0x3000) {
            directOnly = true;
        }
    }
    uint32_t chMask = 0;
    if (!directOnly) {
        chMask = ((const uint8_t*)m_data)[0x18];
        if (chMask == 0) {
            switch (*(const uint32_t*)hdr) {
            case 0x4ebdfd41u:
            case 0x27052510u:
            case 0x2eb6ca6fu:
            case 0x36686fceu:
            case 0x434b42abu:
            case 0xe96fd86au:
            case 0xf973f26fu:
            case 0xfa3dd12bu:
                chMask = hdr[0x24];
                break;
            default:
                chMask = 0;
                break;
            }
        }
    }
    const float* busGains = (const float*)(catData + *(const uint32_t*)(catData + 0x14));
    const uint8_t* busModes = catData + *(const uint32_t*)(catData + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    int32_t envMode = directOnly ? 0 : (int32_t)SoundNodeLayer::GetEnvMode((const Node1Data*)m_data);
    float f28 = (chMask != 0) ? 1.0f : 0.0f;
    float f2c = 0.0f;
    if (chMask != 0 && envMode == 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busId = busIds[i];
            uint32_t mode = MapBusMode(busModes[i]);
            float g = busGains[i];
            uint8_t ch = MapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b21 || dst->busIdx != busId || dst->gain08 != g || dst->chCount != ch || dst->f04 != mode) {
                dst->f04 = mode;
                dst->gain08 = g;
                dst->busIdx = busId;
                dst->chCount = ch;
                float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = ones[k];
                }
                if ((chMask & 8) == 0) {
                    dst->weights[3] = *(const float*)((const uint8_t*)m_f40 + 0x9c);
                }
                m_uDC |= 1;
            }
            ++outCount;
        }
    } else {
        const ListenerData* listener = (const ListenerData*)a4;
        ISpatialCalc* calc = (ISpatialCalc*)a5;
        SampleRangeTimer* timer = (SampleRangeTimer*)a7;
        float dopplerRadius = a8 / listener->m_f160;
        bool hasVel = (_mm_movemask_ps(_mm_cmpeq_ps(listener->m_v30, _mm_setzero_ps())) != 0xf);
        if (!calc->vfn_30(a6, dopplerRadius)) {
            if (hasVel) {
                calc->vfn_60(a6, &listener->m_vE0, &listener->m_vF0, &listener->m_v100, &listener->m_v120, dopplerRadius);
            } else {
                calc->vfn_58(a6, &listener->m_vE0, &listener->m_v120, dopplerRadius);
            }
        }
        if (chMask != 0 && envMode == 2 && dopplerRadius > 0.0f) {
            float r = calc->vfn_40(a6) / dopplerRadius;
            if (r > 0.5f) {
                if (r >= 1.0f) {
                    f28 = 0.0f;
                    f2c = 1.0f;
                } else {
                    f28 = cosf((r - 0.5f) * 3.1415927410125732f);
                    f2c = 1.0f - f28;
                }
            }
        }
        bool flag9 = ((m_owner->m_flags >> 9) & 1) != 0;
        bool useDelayMode = false;
        if (flag9) {
            if (((m_owner->m_flags >> 10) & 1) != 0 || (calc->m_mode48 >= 4 && calc->m_mode48 <= 6)) {
                useDelayMode = true;
            }
        }
        float trackDelayVal = 1.0f;
        if (m_trackStates != NULL && flag9) {
            TrackDelayState* td = &m_trackStates[a1];
            if (!useDelayMode) {
                if (td->value < 0.0f) {
                    if (!calc->vfn_b8(a6)) {
                        calc->vfn_c0(a6, hasVel ? &listener->m_vF0 : &listener->m_vE0, a9, a12, a13);
                    }
                    calc->vfn_c8(a6, &td->value, &td->f04, false);
                    m_owner->m_u2d0 = timer->m_curCount++;
                }
            } else {
                int32_t ok = (td->value < 0.0f) ? 1 : 0;
                if (ok == 0) {
                    uint32_t cur = m_owner->m_u2d0;
                    ok = timer->CheckRange(cur);
                    if (ok == 3) {
                        m_owner->m_u2d0 = timer->m_curCount++;
                        cur = m_owner->m_u2d0;
                        ok = timer->CheckRange(cur);
                    }
                    if (ok == 1) {
                        if ((uint32_t)(cur - timer->m_maxSeen) <= 0x7fffffffu) {
                            timer->m_maxSeen = cur;
                        }
                        ++timer->m_hits;
                        m_owner->m_u2d0 = timer->m_curCount++;
                    }
                }
                if (ok == 1) {
                    if (!calc->vfn_b8(a6)) {
                        calc->vfn_c0(a6, hasVel ? &listener->m_vF0 : &listener->m_vE0, a9, a12, a13);
                    }
                    calc->vfn_c8(a6, &td->value, &td->f04, true);
                    m_owner->m_u2d0 = timer->m_curCount++;
                }
            }
            trackDelayVal = td->value;
        }
        float spread = *(const float*)((const uint8_t*)m_f40 + 0x98);
        bool hasLfe = ((chMask >> 3) & 1) != 0;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub4C tmp;
            tmp.busIdx = busIds[i];
            tmp.gain08 = busGains[i];
            tmp.f04 = MapBusMode(busModes[i]);
            switch (busChs[i]) {
            case 8:
                tmp.chCount = 8;
                if (useDelayMode) {
                    calc->vfn_98(a6, a3, spread, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), flag9, (a10 < 8) || (*(const uint32_t*)((const uint8_t*)m_f40 + 0x70) != 0 && (*(const uint32_t*)((const uint8_t*)m_f40 + 0x70) & 0xc0) == 0), false);
                } else {
                    calc->vfn_90(a6, a3, spread, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), trackDelayVal, (a10 < 8) || (*(const uint32_t*)((const uint8_t*)m_f40 + 0x70) != 0 && (*(const uint32_t*)((const uint8_t*)m_f40 + 0x70) & 0xc0) == 0), false);
                }
                if (f2c > 0.0f) {
                    calc->vfn_90(a6, a3, spread, &tmp.weights[8], 0.0f, 1.0f, (a10 < 8) || (*(const uint32_t*)((const uint8_t*)m_f40 + 0x70) != 0 && (*(const uint32_t*)((const uint8_t*)m_f40 + 0x70) & 0xc0) == 0), true);
                }
                if (hasLfe) {
                    tmp.weights[3] = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? (1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) : 0.0f;
                } else {
                    float lv = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? ((1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) * *(const float*)((const uint8_t*)m_f40 + 0x9c)) : 0.0f;
                    tmp.weights[3] = lv;
                    if (envMode > 0 && lv > 0.0f) {
                        float sq = tmp.weights[0]*tmp.weights[0] + tmp.weights[1]*tmp.weights[1] + tmp.weights[2]*tmp.weights[2]
                                 + tmp.weights[4]*tmp.weights[4] + tmp.weights[5]*tmp.weights[5] + tmp.weights[6]*tmp.weights[6]
                                 + tmp.weights[7]*tmp.weights[7];
                        float norm = sqrtf(sq);
                        if (norm > 0.0f) {
                            float sum = tmp.weights[0] + tmp.weights[1] + tmp.weights[2] + tmp.weights[4] + tmp.weights[5] + tmp.weights[6] + tmp.weights[7];
                            tmp.weights[3] = lv * (norm / sum);
                        } else {
                            tmp.weights[3] = 0.0f;
                        }
                    }
                }
                break;
            case 6:
                tmp.chCount = 6;
                if (useDelayMode) {
                    calc->vfn_88(a6, a3, spread, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), flag9, false);
                } else {
                    calc->vfn_80(a6, a3, spread, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), trackDelayVal, false);
                }
                if (f2c > 0.0f) {
                    calc->vfn_80(a6, a3, spread, &tmp.weights[8], 0.0f, 1.0f, true);
                }
                if (hasLfe) {
                    tmp.weights[3] = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? (1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) : 0.0f;
                } else {
                    float lv = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? ((1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) * *(const float*)((const uint8_t*)m_f40 + 0x9c)) : 0.0f;
                    tmp.weights[3] = lv;
                    if (envMode > 0 && lv > 0.0f) {
                        float sq = tmp.weights[0]*tmp.weights[0] + tmp.weights[1]*tmp.weights[1] + tmp.weights[2]*tmp.weights[2]
                                 + tmp.weights[4]*tmp.weights[4] + tmp.weights[5]*tmp.weights[5];
                        float norm = sqrtf(sq);
                        if (norm > 0.0f) {
                            float sum = tmp.weights[0] + tmp.weights[1] + tmp.weights[2] + tmp.weights[4] + tmp.weights[5];
                            tmp.weights[3] = lv * (norm / sum);
                        } else {
                            tmp.weights[3] = 0.0f;
                        }
                    }
                }
                break;
            case 2:
                tmp.chCount = 2;
                if (useDelayMode) {
                    calc->vfn_78(a6, a3, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), flag9, false);
                } else {
                    calc->vfn_70(a6, a3, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), trackDelayVal, false);
                }
                if (f2c > 0.0f) {
                    calc->vfn_70(a6, a3, &tmp.weights[8], 0.0f, 1.0f, true);
                }
                break;
            case 1: {
                tmp.chCount = 1;
                float mono = 0.0f;
                if (useDelayMode) {
                    calc->vfn_68(a6, a3, &mono, *(const float*)((const uint8_t*)a2 + 0x58), flag9);
                } else {
                    SpatialCalc1ChDirect(calc, a6, a3, &mono, *(const float*)((const uint8_t*)a2 + 0x58), trackDelayVal);
                }
                if (envMode > 0) {
                    if (*(const float*)((const uint8_t*)m_f40 + 0x98) > 0.0f) {
                        tmp.weights[2] = mono;
                    } else {
                        tmp.weights[0] = mono * 0.7071067690849304f;
                        tmp.weights[1] = mono * 0.7071067690849304f;
                    }
                } else {
                    tmp.weights[0] = mono;
                }
                break;
            }
            default:
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b21) {
                dst->busIdx = tmp.busIdx;
                dst->f04 = tmp.f04;
                dst->gain08 = tmp.gain08;
                dst->chCount = tmp.chCount;
                if (envMode > 0) {
                    for (uint32_t k = 0; k < 16; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                } else {
                    for (uint32_t k = 0; k < dst->chCount; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                }
                m_uDC |= 1;
            } else {
                if (dst->busIdx != tmp.busIdx || dst->gain08 != tmp.gain08 || dst->chCount != tmp.chCount || dst->f04 != tmp.f04) {
                    dst->busIdx = tmp.busIdx;
                    dst->f04 = tmp.f04;
                    dst->gain08 = tmp.gain08;
                    dst->chCount = tmp.chCount;
                    m_uDC |= 1;
                }
                if (envMode > 0) {
                    if (memcmp(dst->weights, tmp.weights, sizeof(tmp.weights)) != 0) {
                        for (uint32_t k = 0; k < 16; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_uDC |= 1;
                    }
                } else {
                    if (memcmp(dst->weights, tmp.weights, (size_t)dst->chCount * 4) != 0) {
                        for (uint32_t k = 0; k < dst->chCount; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_uDC |= 1;
                    }
                }
            }
            ++outCount;
        }
    }
    if (slot->b21 != outCount) {
        slot->b21 = outCount;
        m_uDC |= 1;
    }
    if (slot->u24 != chMask) {
        slot->u24 = chMask;
        m_uDC |= 1;
    }
    if (chMask != 0) {
        if (slot->b22 == 0) {
            if (envMode > 0) {
                slot->b22 = 1;
                m_uDC |= 1;
            }
        } else if (envMode == 0) {
            slot->b22 = 0;
            m_uDC |= 1;
        }
        if (slot->f28 != f28) {
            slot->f28 = f28;
            m_uDC |= 1;
        }
        if (slot->f2c != f2c) {
            slot->f2c = f2c;
            m_uDC |= 1;
        }
    } else {
        slot->b22 = 0;
    }
    m_b12a |= (uint8_t)(1u << a1);
    return 0;
}

// FUNCTION: KTSL2 0x1403a21d0
int32_t SoundNodeWaveParam::vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a11) {
        if ((m_b15a & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b15a &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotB* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_u10c |= 1;
        }
        return 0;
    }
    if ((slot->f00 <= 0.0f || slot->f04 <= 0.0f) && slot->b21 > 0) {
        return 0;
    }
    if (m_refA == NULL || *(const uint32_t*)(m_refA->m_data + 0x10) == 0) {
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_u10c |= 1;
        }
        return -4;
    }
    const uint8_t* ab = m_refA->m_data;
    const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
    if (hdr == NULL) {
        if (slot->b21 != 0) {
            slot->b21 = 0;
            m_u10c |= 1;
        }
        return -4;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            if (slot->b21 != 0) {
                slot->b21 = 0;
                m_u10c |= 1;
            }
            return -57;
        }
    }
    const uint8_t* catData = *(const uint8_t* const*)((const uint8_t*)a2 + 0x38);
    uint32_t busCount = *(const uint32_t*)(catData + 0x0c);
    if (busCount > m_subCount) {
        busCount = m_subCount;
    }
    bool directOnly = ((m_owner->m_flags >> 5) & 1) != 0;
    if (!directOnly) {
        uint32_t df = m_data->flags & 0x7000;
        if (df == 0x1000 || df == 0x3000) {
            directOnly = true;
        }
    }
    uint32_t chMask = 0;
    if (!directOnly) {
        chMask = ((const uint8_t*)m_data)[0x18];
        if (chMask == 0) {
            switch (*(const uint32_t*)hdr) {
            case 0x4ebdfd41u:
            case 0x27052510u:
            case 0x2eb6ca6fu:
            case 0x36686fceu:
            case 0x434b42abu:
            case 0xe96fd86au:
            case 0xf973f26fu:
            case 0xfa3dd12bu:
                chMask = hdr[0x24];
                break;
            default:
                chMask = 0;
                break;
            }
        }
    }
    const float* busGains = (const float*)(catData + *(const uint32_t*)(catData + 0x14));
    const uint8_t* busModes = catData + *(const uint32_t*)(catData + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    int32_t envMode = directOnly ? 0 : (int32_t)SoundNodeWaveParam::GetEnvMode(m_data);
    float f28 = (chMask != 0) ? 1.0f : 0.0f;
    float f2c = 0.0f;
    if (chMask != 0 && envMode == 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busId = busIds[i];
            uint32_t mode = MapBusMode(busModes[i]);
            float g = busGains[i];
            uint8_t ch = MapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b21 || dst->busIdx != busId || dst->gain08 != g || dst->chCount != ch || dst->f04 != mode) {
                dst->f04 = mode;
                dst->gain08 = g;
                dst->busIdx = busId;
                dst->chCount = ch;
                float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = ones[k];
                }
                if ((chMask & 8) == 0) {
                    dst->weights[3] = *(const float*)&m_uDC;
                }
                m_u10c |= 1;
            }
            ++outCount;
        }
    } else {
        const ListenerData* listener = (const ListenerData*)a4;
        ISpatialCalc* calc = (ISpatialCalc*)a5;
        SampleRangeTimer* timer = (SampleRangeTimer*)a7;
        float dopplerRadius = a8 / listener->m_f160;
        bool hasVel = (_mm_movemask_ps(_mm_cmpeq_ps(listener->m_v30, _mm_setzero_ps())) != 0xf);
        if (!calc->vfn_30(a6, dopplerRadius)) {
            if (hasVel) {
                calc->vfn_60(a6, &listener->m_vE0, &listener->m_vF0, &listener->m_v100, &listener->m_v120, dopplerRadius);
            } else {
                calc->vfn_58(a6, &listener->m_vE0, &listener->m_v120, dopplerRadius);
            }
        }
        if (chMask != 0 && envMode == 2 && dopplerRadius > 0.0f) {
            float r = calc->vfn_40(a6) / dopplerRadius;
            if (r > 0.5f) {
                if (r >= 1.0f) {
                    f28 = 0.0f;
                    f2c = 1.0f;
                } else {
                    f28 = cosf((r - 0.5f) * 3.1415927410125732f);
                    f2c = 1.0f - f28;
                }
            }
        }
        bool flag9 = ((m_owner->m_flags >> 9) & 1) != 0;
        bool useDelayMode = false;
        if (flag9) {
            if (((m_owner->m_flags >> 10) & 1) != 0 || (calc->m_mode48 >= 4 && calc->m_mode48 <= 6)) {
                useDelayMode = true;
            }
        }
        float trackDelayVal = 1.0f;
        if (m_trackStates != NULL && flag9) {
            TrackDelayState* td = &m_trackStates[a1];
            if (!useDelayMode) {
                if (td->value < 0.0f) {
                    if (!calc->vfn_b8(a6)) {
                        calc->vfn_c0(a6, hasVel ? &listener->m_vF0 : &listener->m_vE0, a9, a12, a13);
                    }
                    calc->vfn_c8(a6, &td->value, &td->f04, false);
                    m_owner->m_u2d0 = timer->m_curCount++;
                }
            } else {
                int32_t ok = (td->value < 0.0f) ? 1 : 0;
                if (ok == 0) {
                    uint32_t cur = m_owner->m_u2d0;
                    ok = timer->CheckRange(cur);
                    if (ok == 3) {
                        m_owner->m_u2d0 = timer->m_curCount++;
                        cur = m_owner->m_u2d0;
                        ok = timer->CheckRange(cur);
                    }
                    if (ok == 1) {
                        if ((uint32_t)(cur - timer->m_maxSeen) <= 0x7fffffffu) {
                            timer->m_maxSeen = cur;
                        }
                        ++timer->m_hits;
                        m_owner->m_u2d0 = timer->m_curCount++;
                    }
                }
                if (ok == 1) {
                    if (!calc->vfn_b8(a6)) {
                        calc->vfn_c0(a6, hasVel ? &listener->m_vF0 : &listener->m_vE0, a9, a12, a13);
                    }
                    calc->vfn_c8(a6, &td->value, &td->f04, true);
                    m_owner->m_u2d0 = timer->m_curCount++;
                }
            }
            trackDelayVal = td->value;
        }
        float spread = *(const float*)&m_uD8;
        bool hasLfe = ((chMask >> 3) & 1) != 0;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub4C tmp;
            tmp.busIdx = busIds[i];
            tmp.gain08 = busGains[i];
            tmp.f04 = MapBusMode(busModes[i]);
            switch (busChs[i]) {
            case 8:
                tmp.chCount = 8;
                if (useDelayMode) {
                    calc->vfn_98(a6, a3, spread, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), flag9, (a10 < 8) || (chMask != 0 && (chMask & 0xc0) == 0), false);
                } else {
                    calc->vfn_90(a6, a3, spread, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), trackDelayVal, (a10 < 8) || (chMask != 0 && (chMask & 0xc0) == 0), false);
                }
                if (f2c > 0.0f) {
                    calc->vfn_90(a6, a3, spread, &tmp.weights[8], 0.0f, 1.0f, (a10 < 8) || (chMask != 0 && (chMask & 0xc0) == 0), true);
                }
                if (hasLfe) {
                    tmp.weights[3] = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? (1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) : 0.0f;
                } else {
                    float lv = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? ((1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) * *(const float*)&m_uDC) : 0.0f;
                    tmp.weights[3] = lv;
                    if (envMode > 0 && lv > 0.0f) {
                        float sq = tmp.weights[0]*tmp.weights[0] + tmp.weights[1]*tmp.weights[1] + tmp.weights[2]*tmp.weights[2]
                                 + tmp.weights[4]*tmp.weights[4] + tmp.weights[5]*tmp.weights[5] + tmp.weights[6]*tmp.weights[6]
                                 + tmp.weights[7]*tmp.weights[7];
                        float norm = sqrtf(sq);
                        if (norm > 0.0f) {
                            float sum = tmp.weights[0] + tmp.weights[1] + tmp.weights[2] + tmp.weights[4] + tmp.weights[5] + tmp.weights[6] + tmp.weights[7];
                            tmp.weights[3] = lv * (norm / sum);
                        } else {
                            tmp.weights[3] = 0.0f;
                        }
                    }
                }
                break;
            case 6:
                tmp.chCount = 6;
                if (useDelayMode) {
                    calc->vfn_88(a6, a3, spread, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), flag9, false);
                } else {
                    calc->vfn_80(a6, a3, spread, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), trackDelayVal, false);
                }
                if (f2c > 0.0f) {
                    calc->vfn_80(a6, a3, spread, &tmp.weights[8], 0.0f, 1.0f, true);
                }
                if (hasLfe) {
                    tmp.weights[3] = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? (1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) : 0.0f;
                } else {
                    float lv = (*(const float*)((const uint8_t*)a2 + 0x58) < 1.0f) ? ((1.0f - *(const float*)((const uint8_t*)a2 + 0x58)) * *(const float*)&m_uDC) : 0.0f;
                    tmp.weights[3] = lv;
                    if (envMode > 0 && lv > 0.0f) {
                        float sq = tmp.weights[0]*tmp.weights[0] + tmp.weights[1]*tmp.weights[1] + tmp.weights[2]*tmp.weights[2]
                                 + tmp.weights[4]*tmp.weights[4] + tmp.weights[5]*tmp.weights[5];
                        float norm = sqrtf(sq);
                        if (norm > 0.0f) {
                            float sum = tmp.weights[0] + tmp.weights[1] + tmp.weights[2] + tmp.weights[4] + tmp.weights[5];
                            tmp.weights[3] = lv * (norm / sum);
                        } else {
                            tmp.weights[3] = 0.0f;
                        }
                    }
                }
                break;
            case 2:
                tmp.chCount = 2;
                if (useDelayMode) {
                    calc->vfn_78(a6, a3, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), flag9, false);
                } else {
                    calc->vfn_70(a6, a3, tmp.weights, *(const float*)((const uint8_t*)a2 + 0x58), trackDelayVal, false);
                }
                if (f2c > 0.0f) {
                    calc->vfn_70(a6, a3, &tmp.weights[8], 0.0f, 1.0f, true);
                }
                break;
            case 1: {
                tmp.chCount = 1;
                float mono = 0.0f;
                if (useDelayMode) {
                    calc->vfn_68(a6, a3, &mono, *(const float*)((const uint8_t*)a2 + 0x58), flag9);
                } else {
                    SpatialCalc1ChDirect(calc, a6, a3, &mono, *(const float*)((const uint8_t*)a2 + 0x58), trackDelayVal);
                }
                if (envMode > 0) {
                    if (*(const float*)&m_uD8 > 0.0f) {
                        tmp.weights[2] = mono;
                    } else {
                        tmp.weights[0] = mono * 0.7071067690849304f;
                        tmp.weights[1] = mono * 0.7071067690849304f;
                    }
                } else {
                    tmp.weights[0] = mono;
                }
                break;
            }
            default:
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b21) {
                dst->busIdx = tmp.busIdx;
                dst->f04 = tmp.f04;
                dst->gain08 = tmp.gain08;
                dst->chCount = tmp.chCount;
                if (envMode > 0) {
                    for (uint32_t k = 0; k < 16; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                } else {
                    for (uint32_t k = 0; k < dst->chCount; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                }
                m_u10c |= 1;
            } else {
                if (dst->busIdx != tmp.busIdx || dst->gain08 != tmp.gain08 || dst->chCount != tmp.chCount || dst->f04 != tmp.f04) {
                    dst->busIdx = tmp.busIdx;
                    dst->f04 = tmp.f04;
                    dst->gain08 = tmp.gain08;
                    dst->chCount = tmp.chCount;
                    m_u10c |= 1;
                }
                if (envMode > 0) {
                    if (memcmp(dst->weights, tmp.weights, sizeof(tmp.weights)) != 0) {
                        for (uint32_t k = 0; k < 16; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_u10c |= 1;
                    }
                } else {
                    if (memcmp(dst->weights, tmp.weights, (size_t)dst->chCount * 4) != 0) {
                        for (uint32_t k = 0; k < dst->chCount; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_u10c |= 1;
                    }
                }
            }
            ++outCount;
        }
    }
    if (slot->b21 != outCount) {
        slot->b21 = outCount;
        m_u10c |= 1;
    }
    if (slot->u24 != chMask) {
        slot->u24 = chMask;
        m_u10c |= 1;
    }
    if (chMask != 0) {
        if (slot->b22 == 0) {
            if (envMode > 0) {
                slot->b22 = 1;
                m_u10c |= 1;
            }
        } else if (envMode == 0) {
            slot->b22 = 0;
            m_u10c |= 1;
        }
        if (slot->f28 != f28) {
            slot->f28 = f28;
            m_u10c |= 1;
        }
        if (slot->f2c != f2c) {
            slot->f2c = f2c;
            m_u10c |= 1;
        }
    } else {
        slot->b22 = 0;
    }
    m_b15a |= (uint8_t)(1u << a1);
    return 0;
}

#define KTSL2_SOUND_FILL_MIX(DST, CH2_SPREAD_DST, CH2_SCALE_ORDER, CH6_LFE_6, CH6_LFE_7, CH8_SQ_EXTRA) \
    do { \
        int32_t chIdx = GetChannelIndex(slot->u24, voiceIdx); \
        if (out->chCount == 1) { \
            if (slot->b22 != 0) { \
                switch (chIdx) { \
                case 0: \
                case 1: \
                    (DST)[0] = g * sub->weights[chIdx]; \
                    break; \
                case 2: \
                    (DST)[0] = g * sub->weights[2]; \
                    break; \
                default: \
                    break; \
                } \
            } else { \
                switch (chIdx) { \
                case 0: \
                case 1: \
                case 2: \
                case 4: \
                case 5: \
                case 6: \
                case 7: \
                    (DST)[0] = g; \
                    break; \
                default: \
                    break; \
                } \
            } \
        } else if (out->chCount == 2) { \
            if (slot->b22 != 0) { \
                if ((uint32_t)chIdx <= 1 && !(sub->weights[chIdx] <= 0.0f)) { \
                    if (slot->f2c > 0.0f && sub->weights[chIdx + 8] > 0.0f) { \
                        if (slot->f28 <= 0.0f) { \
                            float s = g * sub->weights[chIdx]; \
                            (CH2_SPREAD_DST)[0] = s * sub->weights[8]; \
                            (CH2_SPREAD_DST)[1] = s * sub->weights[9]; \
                        } else { \
                            (CH2_SPREAD_DST)[chIdx] = slot->f28; \
                            (CH2_SPREAD_DST)[0] += sub->weights[8] * slot->f2c; \
                            (CH2_SPREAD_DST)[1] += sub->weights[9] * slot->f2c; \
                            float norm = sqrtf((CH2_SPREAD_DST)[0] * (CH2_SPREAD_DST)[0] + (CH2_SPREAD_DST)[1] * (CH2_SPREAD_DST)[1]); \
                            float scale = (g * sub->weights[chIdx]) / norm; \
                            CH2_SCALE_ORDER \
                        } \
                    } else { \
                        (DST)[chIdx] = g * sub->weights[chIdx]; \
                    } \
                } \
            } else { \
                switch (chIdx) { \
                case 0: (DST)[0] = g; break; \
                case 1: (DST)[1] = g; break; \
                case 2: \
                    (DST)[1] = g * 0.7071067690849304f; \
                    (DST)[0] = g * 0.7071067690849304f; \
                    break; \
                case 4: \
                case 6: \
                    (DST)[0] = g * 0.7071067690849304f; \
                    break; \
                case 5: \
                case 7: \
                    (DST)[1] = g * 0.7071067690849304f; \
                    break; \
                default: \
                    break; \
                } \
            } \
        } else if (out->chCount == 6) { \
            if (slot->b22 != 0) { \
                switch (chIdx) { \
                case 0: \
                case 1: \
                case 2: \
                case 4: \
                case 5: \
                    if (!(sub->weights[chIdx] <= 0.0f)) { \
                        if (slot->f2c > 0.0f && sub->weights[chIdx + 8] > 0.0f) { \
                            if (slot->f28 <= 0.0f) { \
                                float s = g * sub->weights[chIdx]; \
                                (DST)[0] = s * sub->weights[8]; \
                                (DST)[1] = s * sub->weights[9]; \
                                (DST)[2] = s * sub->weights[10]; \
                                (DST)[4] = s * sub->weights[12]; \
                                (DST)[5] = s * sub->weights[13]; \
                            } else { \
                                (DST)[chIdx] = slot->f28; \
                                (DST)[0] += sub->weights[8] * slot->f2c; \
                                (DST)[1] += sub->weights[9] * slot->f2c; \
                                (DST)[2] += sub->weights[10] * slot->f2c; \
                                (DST)[4] += sub->weights[12] * slot->f2c; \
                                (DST)[5] += sub->weights[13] * slot->f2c; \
                                float norm = sqrtf((DST)[0]*(DST)[0] + (DST)[1]*(DST)[1] \
                                                 + (DST)[2]*(DST)[2] + (DST)[4]*(DST)[4] \
                                                 + (DST)[5]*(DST)[5]); \
                                float scale = (g * sub->weights[chIdx]) / norm; \
                                (DST)[0] *= scale; \
                                (DST)[1] *= scale; \
                                (DST)[2] *= scale; \
                                (DST)[4] *= scale; \
                                (DST)[5] *= scale; \
                            } \
                            if ((slot->u24 & 8) == 0) { \
                                (DST)[3] = sub->weights[3] * sub->weights[chIdx] * g; \
                            } \
                        } else { \
                            float s = g * sub->weights[chIdx]; \
                            (DST)[chIdx] = s; \
                            if ((slot->u24 & 8) == 0) { \
                                (DST)[3] = s * sub->weights[3]; \
                            } \
                        } \
                    } \
                    break; \
                case 3: \
                    (DST)[3] = g * sub->weights[3]; \
                    break; \
                default: \
                    break; \
                } \
            } else { \
                switch (chIdx) { \
                case 0: \
                case 1: \
                case 2: \
                case 4: \
                case 5: \
                    (DST)[chIdx] = g; \
                    if ((slot->u24 & 8) == 0) { \
                        (DST)[3] = g * sub->weights[3]; \
                    } \
                    break; \
                case 3: \
                    (DST)[3] = g; \
                    break; \
                case 6: \
                    (DST)[4] = g; \
                    if ((slot->u24 & 8) == 0) { \
                        (DST)[3] = CH6_LFE_6; \
                    } \
                    break; \
                case 7: \
                    (DST)[5] = g; \
                    if ((slot->u24 & 8) == 0) { \
                        (DST)[3] = CH6_LFE_7; \
                    } \
                    break; \
                default: \
                    break; \
                } \
            } \
        } else if (out->chCount == 8) { \
            if (slot->b22 != 0) { \
                switch (chIdx) { \
                case 0: \
                case 1: \
                case 2: \
                case 4: \
                case 5: \
                case 6: \
                case 7: \
                    if (!(sub->weights[chIdx] <= 0.0f)) { \
                        if (slot->f2c > 0.0f && sub->weights[chIdx + 8] > 0.0f) { \
                            if (slot->f28 <= 0.0f) { \
                                float s = g * sub->weights[chIdx]; \
                                (DST)[0] = s * sub->weights[8]; \
                                (DST)[1] = s * sub->weights[9]; \
                                (DST)[2] = s * sub->weights[10]; \
                                (DST)[4] = s * sub->weights[12]; \
                                (DST)[5] = s * sub->weights[13]; \
                                (DST)[6] = s * sub->weights[14]; \
                                (DST)[7] = s * sub->weights[15]; \
                            } else { \
                                (DST)[chIdx] = slot->f28; \
                                (DST)[0] += sub->weights[8] * slot->f2c; \
                                (DST)[1] += sub->weights[9] * slot->f2c; \
                                (DST)[2] += sub->weights[10] * slot->f2c; \
                                (DST)[4] += sub->weights[12] * slot->f2c; \
                                (DST)[5] += sub->weights[13] * slot->f2c; \
                                (DST)[6] += sub->weights[14] * slot->f2c; \
                                (DST)[7] += sub->weights[15] * slot->f2c; \
                                float norm = sqrtf((DST)[0]*(DST)[0] + (DST)[1]*(DST)[1] \
                                                 + (DST)[2]*(DST)[2] + (DST)[4]*(DST)[4] \
                                                 + (DST)[5]*(DST)[5] CH8_SQ_EXTRA); \
                                float scale = (g * sub->weights[chIdx]) / norm; \
                                (DST)[0] *= scale; \
                                (DST)[1] *= scale; \
                                (DST)[2] *= scale; \
                                (DST)[4] *= scale; \
                                (DST)[5] *= scale; \
                                (DST)[6] *= scale; \
                                (DST)[7] *= scale; \
                            } \
                            if ((slot->u24 & 8) == 0) { \
                                (DST)[3] = sub->weights[3] * sub->weights[chIdx] * g; \
                            } \
                        } else { \
                            float s = g * sub->weights[chIdx]; \
                            (DST)[chIdx] = s; \
                            if ((slot->u24 & 8) == 0) { \
                                (DST)[3] = s * sub->weights[3]; \
                            } \
                        } \
                    } \
                    break; \
                case 3: \
                    (DST)[3] = g * sub->weights[3]; \
                    break; \
                default: \
                    break; \
                } \
            } else { \
                switch (chIdx) { \
                case 0: \
                case 1: \
                case 2: \
                case 4: \
                case 5: \
                case 6: \
                case 7: \
                    (DST)[chIdx] = g; \
                    if ((slot->u24 & 8) == 0) { \
                        (DST)[3] = g * sub->weights[3]; \
                    } \
                    break; \
                case 3: \
                    (DST)[3] = g; \
                    break; \
                default: \
                    break; \
                } \
            } \
        } \
    } while (0)

// FUNCTION: KTSL2 0x1403aa500
int32_t SoundNodeWave::BuildMixMatrix(uint32_t trackCount, VoiceCmdSlot* cmd, uint32_t voiceIdx, float gain, bool flag, float scale1, float scale2) {
    cmd->busCount = 0;
    for (uint32_t subIdx = 0; subIdx < m_subCount; ++subIdx) {
        if (cmd->busCount >= cmd->maxBuses) {
            break;
        }
        MixBusOut* out = &cmd->buses[cmd->busCount];
        out->busIdx = -1;
        bool squared = false;
        for (uint32_t tr = 0; tr < trackCount; ++tr) {
            const VoiceTrackSlotA* slot = &m_tracks[tr];
            if (subIdx >= slot->b21) {
                continue;
            }
            const TrackSub4C* sub = &slot->subs[subIdx];
            float prod = slot->f04 * slot->f00;
            float clamped = (4.0f < prod) ? 4.0f : prod;
            float g = clamped * (gain * sub->gain08);
            if (scale1 < 1.0f || scale2 < 1.0f) {
                if (g >= 1.0f) {
                    g *= scale2;
                } else {
                    g *= (scale2 - scale1) * g + scale1;
                }
            }
            g *= m_f58;
            if (sub->f04 == 1) {
                g *= m_f114 * slot->f08;
            } else if (sub->f04 == 2) {
                g *= m_f114 * slot->f0c;
            } else if (sub->f04 == 3) {
                g *= m_f114 * slot->f10;
            } else {
                g *= m_f110;
            }
            if (out->busIdx == -1) {
                out->busIdx = (int8_t)sub->busIdx;
                out->chCount = sub->chCount;
                out->f08 = 1.0f;
                if (flag || g <= 0.0f) {
                    for (uint32_t z = 0; z < 8; ++z) { out->gains[z] = 0.0f; }
                } else if (slot->u24 != 0) {
                    for (uint32_t z = 0; z < 8; ++z) { out->gains[z] = 0.0f; }
                    KTSL2_SOUND_FILL_MIX(
                        out->gains,
                        out->gains,
                        out->gains[0] *= scale; out->gains[1] *= scale;,
                        sub->weights[3] * out->gains[6],
                        sub->weights[3] * out->gains[7],
                        );
                } else {
                    for (uint32_t k = 0; k < out->chCount; ++k) {
                        out->gains[k] = g * sub->weights[k];
                    }
                    for (uint32_t k = out->chCount; k < 8; ++k) {
                        out->gains[k] = 0.0f;
                    }
                }
            } else if (!(flag || g <= 0.0f)) {
                if (!squared) {
                    for (uint32_t k = 0; k < out->chCount; ++k) {
                        out->gains[k] *= out->gains[k];
                    }
                    squared = true;
                }
                float tmp[8] = { 0.0f };
                if (slot->u24 != 0) {
                    KTSL2_SOUND_FILL_MIX(
                        tmp,
                        out->gains,
                        out->gains[1] *= scale; out->gains[0] *= scale;,
                        g * sub->weights[3],
                        g * sub->weights[3],
                        + tmp[6]*tmp[6] + tmp[7]*tmp[7]);
                } else {
                    for (uint32_t k = 0; k < out->chCount; ++k) {
                        tmp[k] = g * sub->weights[k];
                    }
                }
                for (uint32_t k = 0; k < out->chCount; ++k) {
                    out->gains[k] += tmp[k] * tmp[k];
                }
            }
        }
        if (squared) {
            for (uint32_t k = 0; k < out->chCount; ++k) {
                if (out->gains[k] != 0.0f) {
                    out->gains[k] = sqrtf(out->gains[k]);
                }
            }
        }
        if (out->busIdx >= 0) {
            ++cmd->busCount;
        }
    }
    return (int32_t)cmd->busCount;
}

// FUNCTION: KTSL2 0x1403abc90
int32_t SoundNodeWaveParam::BuildMixMatrix(uint32_t trackCount, VoiceCmdSlot* cmd, uint32_t voiceIdx, float gain, bool flag, float scale1, float scale2) {
    cmd->busCount = 0;
    for (uint32_t subIdx = 0; subIdx < m_subCount; ++subIdx) {
        if (cmd->busCount >= cmd->maxBuses) {
            break;
        }
        MixBusOut* out = &cmd->buses[cmd->busCount];
        out->busIdx = -1;
        bool squared = false;
        for (uint32_t tr = 0; tr < trackCount; ++tr) {
            const VoiceTrackSlotB* slot = &m_tracks[tr];
            if (subIdx >= slot->b21) {
                continue;
            }
            const TrackSub4C* sub = &slot->subs[subIdx];
            float prod = slot->f04 * slot->f00;
            float clamped = (4.0f < prod) ? 4.0f : prod;
            float g = clamped * (gain * sub->gain08);
            if (scale1 < 1.0f || scale2 < 1.0f) {
                if (g >= 1.0f) {
                    g *= scale2;
                } else {
                    g *= (scale2 - scale1) * g + scale1;
                }
            }
            g *= m_f50;
            if (sub->f04 == 1) {
                g *= m_f144 * slot->f08;
            } else if (sub->f04 == 2) {
                g *= m_f144 * slot->f0c;
            } else if (sub->f04 == 3) {
                g *= m_f144 * slot->f10;
            } else {
                g *= m_f140;
            }
            if (out->busIdx == -1) {
                out->busIdx = (int8_t)sub->busIdx;
                out->chCount = sub->chCount;
                out->f08 = 1.0f;
                if (flag || g <= 0.0f) {
                    for (uint32_t z = 0; z < 8; ++z) { out->gains[z] = 0.0f; }
                } else if (slot->u24 != 0) {
                    for (uint32_t z = 0; z < 8; ++z) { out->gains[z] = 0.0f; }
                    KTSL2_SOUND_FILL_MIX(
                        out->gains,
                        out->gains,
                        out->gains[0] *= scale; out->gains[1] *= scale;,
                        sub->weights[3] * out->gains[6],
                        sub->weights[3] * out->gains[7],
                        );
                } else {
                    for (uint32_t k = 0; k < out->chCount; ++k) {
                        out->gains[k] = g * sub->weights[k];
                    }
                    for (uint32_t k = out->chCount; k < 8; ++k) {
                        out->gains[k] = 0.0f;
                    }
                }
            } else if (!(flag || g <= 0.0f)) {
                if (!squared) {
                    for (uint32_t k = 0; k < out->chCount; ++k) {
                        out->gains[k] *= out->gains[k];
                    }
                    squared = true;
                }
                float tmp[8] = { 0.0f };
                if (slot->u24 != 0) {
                    KTSL2_SOUND_FILL_MIX(
                        tmp,
                        out->gains,
                        out->gains[1] *= scale; out->gains[0] *= scale;,
                        g * sub->weights[3],
                        g * sub->weights[3],
                        + tmp[6]*tmp[6] + tmp[7]*tmp[7]);
                } else {
                    for (uint32_t k = 0; k < out->chCount; ++k) {
                        tmp[k] = g * sub->weights[k];
                    }
                }
                for (uint32_t k = 0; k < out->chCount; ++k) {
                    out->gains[k] += tmp[k] * tmp[k];
                }
            }
        }
        if (squared) {
            for (uint32_t k = 0; k < out->chCount; ++k) {
                if (out->gains[k] != 0.0f) {
                    out->gains[k] = sqrtf(out->gains[k]);
                }
            }
        }
        if (out->busIdx >= 0) {
            ++cmd->busCount;
        }
    }
    return (int32_t)cmd->busCount;
}
#undef KTSL2_SOUND_FILL_MIX

} // namespace ktsl2
